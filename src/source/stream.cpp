// stream.cpp -- plays a streamed scene: the threads that read, unzip and decode it

#include "source/stream.h"
#include "source/effect.h"
#include "source/particle.h"
#include "source/sdmng.h"
#include "source/sndSYS.h"
#include "source/sndlib.h"
#include "source/strdemo.h"
#include "source/strtbl.h"
#include "source/strtblp.h"
#include <string.h>
#include "sdk/libcdvd.h"
#include "sdk/sce.h"
#include "sdk/eekernel.h"
#include "system/cdvd.h"
#include "system/sysmem.h"
#include "system/syspcm.h"
#include "system/thread.h"

ccStreamLoadPlay *strPtr;
static int streamEndFlag;

// invented name: names a thread (retail loads the thread before the name, as ccTscb::SetParam's callers do
// their value: a setter's two arguments)
inline void SetThreadName( ccTscb *tsm, char *name ) { tsm->name = name; }

static void ccLoadStreamOnMemDelete( ccStreamLoadOnmTbl *onm );
static void ccLoadStreamOnMemReadTh( ccTscb *tsm );
static void ccLoadStreamOnMemGzipTh( ccTscb *tsm );
static void ccReadThread( ccTscb *tsm );
static void ccGzipThread( ccTscb *tsm );
static void ccDecodeThread( ccTscb *tsm );

/*
================
ccCheckReadBlock
================
*/
static short ccCheckReadBlock()
{
    return 0;
}

/*
================
ccStreamLoadPlay::ccStreamLoadPlay
================
*/
ccStreamLoadPlay::ccStreamLoadPlay()
{
    ccsNum = readNum = sceneNum = decodeNum = 0;
    blocksize = 0x8000;
    blocknum = 4;
    hsync = 200;
    adrs = 0;
    adrs2 = 0;
    pri = 23;
    exitScene = 0;
    tsm0 = 0;
    tsm1 = 0;
    tsm2 = 0;
    onmNum = 0;
    pauseFlag = 0;
    canselFlag = 0;
    readFlag = 0;
    readStop = 0;
    testFlag = 0;
    stPause = 0;
    gateHackTown = -1;
    frameStart = 0;
    for ( int i = 0; i < 16; i++ )
    {
        ccsTbl[i].adrs = 0;
    }
    // the first four were cleared by the loop above
    for ( int i = 0; i < 4; i++ )
    {
        ccsTbl[i].adrs = 0;
    }
    for ( int i = 0; i < 16; i++ )
    {
        fileSize[i] = 0;
    }
}

/*
================
ccStreamLoadPlay::WaitEnd
================
*/
void ccStreamLoadPlay::WaitEnd()
{
    while ( !IsEnd() )
    {
        if ( game->status == 7 )
        {
            if ( ( ccSys->pad[0].push & 0x20 ) && frameStart == 1 )
            {
                goto cancel;
            }
            static const short spdTbl[4] = { 256, 512, 768, 1024 };
            static short spdNum = 0;

            if ( ccSys->pad[0].push & 0x10 )
            {
                if ( ++spdNum >= sizeof( spdTbl ) / sizeof( spdTbl[0] ) )
                {
                    spdNum = 0;
                }
                ccsTbl[readNum].adrs->frameSpd = spdTbl[spdNum];
            }
        }
        else if ( game->status == 2 && DESKTOP_FLG == 1 )
        {
            if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && frameStart == 1 )
            {
                goto cancel;
            }
        }
        else if ( CheckPause() )
        {
            while ( ccsTbl[readNum].flag & 0x20 )
            {
                ccBreathThread( 1 );
            }
            goto cancel;
        }
        else if ( !( ccsTbl[decodeNum].flag & 0x80 ) && frameStart == 1 &&
                  ( ( ( ~ccsTbl[decodeNum].flag & 0x40 ) && ( ccSys->pad[0].push & saveData->assignPADcancel ) ) ||
                    ( ( ccsTbl[decodeNum].flag & 0x40 ) && ( ccSys->pad[0].push & 0x800 ) ) ) )
        {
        cancel:
            canselFlag = 1;
            if ( decodeNum == readNum )
            {
                ResetPause();
            }
            ExitScene();
            eventMsg = -1;
            strEffectStopFlag = 1;
        }
        PrtBlock( 5, 6 );
        ccBreathThread( 1 );
    }
}

/*
================
ccStreamLoadPlay::ResetPause
================
*/
void ccStreamLoadPlay::ResetPause()
{
    ccsTbl[readNum].flag &= ~0x20;
}

/*
================
ccStreamLoadPlay::CheckPause
================
*/
ccStream *ccStreamLoadPlay::CheckPause()
{
    if ( ( ccsTbl[readNum].flag & 0x20 ) && readNum == sceneNum )
    {
        return ccsTbl[sceneNum].adrs;
    }
    return 0;
}

/*
================
ccStreamLoadPlay::PrtBlock
================
*/
void ccStreamLoadPlay::PrtBlock( int , int  )
{

}

/*
================
ccStreamLoadPlay::ExitScene
================
*/
void ccStreamLoadPlay::ExitScene()
{
    // the test decides nothing: exitScene is set either way
    if ( ccsTbl[sceneNum].type == -2 )
    {
        exitScene = 1;
    }
    exitScene = 1;
}

/*
================
ccReadThread
================
*/
static void ccReadThread( ccTscb *tsm )
{
    ( (ccStreamLoadPlay *)tsm->GetParam( 0 ) )->ReadThread( tsm );
}

/*
================
ccStreamLoadPlay::ReadThread
================
*/
void ccStreamLoadPlay::ReadThread( ccTscb *tsm )
{
    unsigned int rsize;
    char *radrs;
    ccStreamReader *rp;
    unsigned int lsn;
    unsigned int sect;
    int rest;
    // the debug info records these three; nothing reads them
    int filesize = 0;
    int loopNum = 0;
    char *readBuff = 0;

    while ( readNum < ccsNum )
    {
        tsm->mask &= ~4;
        if ( ccsTbl[readNum].flag & 1 )
        {
            ccsTbl[readNum].flag |= 0x20;
            while ( ccsTbl[readNum].flag & 0x20 )
            {
                tsm->Breath( 1 );
            }
        }
        tsm->mask |= 4;
        if ( ccsTbl[readNum].type == -2 )
        {
            readNum++;
            continue;
        }
        if ( !saveData->parodyFlag )
        {
            if ( !saveData->voice )
            {
                lsn = ccCd->fpStream[sd->type].lsn + ( binOfs + 2047 ) / 2048;
            }
            else
            {
                lsn = ccCd->fpStreamP[sd->type].lsn + ( binOfs + 2047 ) / 2048;
            }
        }
        else
        {
            lsn = ccCd->fpStreamP[sd->type].lsn + ( binOfs + 2047 ) / 2048;
        }
        lsn += ( ccsTbl[readNum].ofs + 2047 ) / 2048;
        ccCd->StStart( lsn );
        if ( ccsTbl[readNum].gzip )
        {
            rp = &reader2;
        }
        else
        {
            rp = &reader;
        }
        rest = ccsTbl[readNum].size;
        fileSize[readNum] = rest;
        while ( rest )
        {
            if ( rp->CheckCancelWriteBlock() )
            {
                break;
            }
            rsize = rp->CheckWriteBlock( &radrs );
            if ( rsize )
            {
                ccASSERT( blocksize == rsize );
                rsize = rsize < rest ? rsize : rest;
                sect = ( rsize + 2047 ) / 2048;
                if ( !testFlag )
                {
                    ccCd->Read2( lsn, sect, radrs );
                }
                else
                {
                    ccCd->ReadSt( sect, radrs );
                }
                rp->SetWriteBlock( rsize );
                rest -= rsize;
            }
        }
        rp->EndWriteBlock();
        readNum++;
        if ( testFlag )
        {
            sceCdStStop();
        }
    }
    if ( testFlag )
    {
        sceCdStStop();
    }
    tsm->mask &= ~4;
    rp->EndWriteBlock();
    tsm->param[1] = 1;
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}

/*
================
ccGzipThread
================
*/
static void ccGzipThread( ccTscb *tsm )
{
    ( (ccStreamLoadPlay *)tsm->GetParam( 0 ) )->GzipDecodeThread( tsm );
}

/*
================
ccStreamLoadPlay::GzipDecodeThread
================
*/
void ccStreamLoadPlay::GzipDecodeThread( ccTscb *tsm )
{
    int rest;
    int rnum;

    rnum = 0;
    ungzip.SetBuffer( &reader2, &reader );
    while ( rnum < ccsNum )
    {
        if ( ccsTbl[rnum].type == -2 )
        {
            rnum++;
            continue;
        }
        if ( !ccsTbl[rnum].gzip )
        {
            rnum++;
            continue;
        }
        while ( !( rest = fileSize[rnum] ) )
        {
            tsm->Breath( 1 );
        }
        ungzip.Decode( rest );
        rnum++;
    }
    ccDeleteThread( tsm );
    tsm->Breath( 1 );
}

/*
================
ccDecodeThread
================
*/
static void ccDecodeThread( ccTscb *tsm )
{
    ( (ccStreamLoadPlay *)tsm->GetParam( 0 ) )->DecodeThread( tsm );
}

/*
================
ccStreamLoadPlay::DecodeThread
================
*/
#ifdef NON_MATCHING // 00198830 DecodeThread__16ccStreamLoadPlayFP6ccTscb OPEN: 4 of 347 words, register/schedule: the element pointer before strcpy is in a1, ours in a0
void ccStreamLoadPlay::DecodeThread( ccTscb *tsm )
{
    int i;
    ccStream *ccsadrs;
    char name[32];
    unsigned int sceneFlag;
    ccTscb *t;
    int onmem;

    tsm->mask |= 0x10;
    onmem = 0;
    sceneFlag = 0;
    ccInitStreamDemoThread();
    while ( decodeNum < ccsNum )
    {
        if ( ccsTbl[decodeNum].type != -2 )
        {
            ccsTbl[decodeNum].adrs = new ccStream( &reader );
            tsm->mask |= 4;
            ccsTbl[decodeNum].adrs->DecodeSetup();
            tsm->mask &= ~4;
            if ( onmem )
            {
                while ( !exitScene && !( ccsTbl[sceneNum].adrs->state & 0x20 ) )
                {
                    tsm->Breath( 1 );
                }
            }
            onmem = 0;
        }
        else
        {
            strcpy( name, ccsTbl[decodeNum].name );
            ccsTbl[decodeNum].adrs = ccStream::GetCCSAdrs( name );
            onmem = 1;
            if ( gateHackTown != -1 )
            {
                ccLoadStreamOnMemDelete( onmTbl[gateHackTown] );
                delete onmTbl[gateHackTown];
                onmTbl[gateHackTown] = 0;
            }
        }
        if ( exitScene )
        {
            frameStart = 0;
            ccEndStreamDemoThread();
            ccsTbl[sceneNum].adrs->EndScene();
        }
        else if ( sceneFlag & 4 )
        {
            frameStart = 0;
            ccEndStreamDemoThread();
            ccsTbl[sceneNum].adrs->EndScene();
            while ( !( ccsTbl[sceneNum].adrs->state & 0x20 ) )
            {
                tsm->Breath( 1 );
            }
        }
        sceneFlag = ( !ccsTbl[decodeNum].type || decodeNum + 1 >= ccsNum ) ? 0 : 4;
        ccsTbl[decodeNum].adrs->InitScene( &sysLayer, 0 );
        t = ccsTbl[decodeNum].adrs->PlayScene( pri + 1, 0, sceneFlag );
        ccSetStreamDemoThread( ccsTbl[decodeNum].adrs );
        sceneNum = decodeNum;
        exitScene = 0;
        ccDrawEnv::active = ccsTbl[decodeNum].adrs->drawEnv;
        frameStart = 1;
        pauseFlag = 0;
        canselFlag = 0;
        ccsadrs = ccsTbl[decodeNum].adrs;
        while ( !( ccsadrs->state & 0x20 ) )
        {
            if ( ( sceneFlag & 4 ) && ( ccsadrs->state & 0x10 ) )
            {
                ccsadrs->reader->EndReadBlock();
                goto release;
            }
            if ( ( ccsTbl[decodeNum].type == -2 && pauseFlag ) || canselFlag )
            {
                ccsadrs->EndScene();
                while ( !( ccsadrs->state & 0x20 ) )
                {
                    tsm->Breath( 1 );
                }
                ccsadrs->reader->CancelReadBlock();
                break;
            }
            tsm->Breath( 1 );
        }
        frameStart = 0;
        ccsadrs->reader->EndReadBlock();
        ccEndStreamDemoThread();
    release:
        for ( i = 0; i <= decodeNum; i++ )
        {
            if ( ccsTbl[i].type == 0 )
            {
                delete ccsTbl[i].adrs;
                ccsTbl[i].type = -3;
            }
            else if ( ccsTbl[i].type > 0 )
            {
                ccsTbl[i].type--;
            }
        }
        canselFlag = 0;
        decodeNum++;
    }
    tsm->Breath( 1 );
    tsm->param[1] = 1;
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}
#endif

/*
================
ccRequestLoadStream
================
*/
void ccRequestLoadStream( int code )
{
    ccStreamLoadPlay *slp;

    ccPcmSound::active->Open();
    strPtr = 0;
    slp = ccStreamInit( code );
    ccSndStreamCtrl( code, slp->sd, 0 );
    slp->RequestStrPlay( 0 );
    ccSndStreamCtrl( code, slp->sd, 1 );
    ccSnd->strSeEnd();
    ccPcmSound::active->Close();
    ccBreathThread( 1 );
    delete slp;
    strPtr = 0;
}

/*
================
ccStreamInit
================
*/
ccStreamLoadPlay *ccStreamInit( int code )
{
    STREAMDATA *sdata;

    ccCd->SetSpindle( 0 );
    // BUG: sdata is left unset in parody mode
    if ( !saveData->parodyFlag )
    {
        if ( !saveData->voice )
        {
            sdata = streamTbl[code];
        }
        else
        {
            sdata = streamTblE[code];
        }
    }
    ccSnd->strSeInit( code );
    strPtr = new ccStreamLoadPlay;
    strPtr->sd = sdata;
    streamEndFlag = 1;
    strPtr->testFlag = 1;
    ccCd->StInit();
    return strPtr;
}

/*
================
ccStreamLoadPlay::RequestStrPlay
================
*/
void ccStreamLoadPlay::RequestStrPlay( int param )
{
    int i;
    STREAMDATA *strtbl;
    ccTscb *effTscb1;
    ccTscb *effTscb2;
    ccLayer *saveLayer;
    ccDrawEnv *saveDrawEnv;

    skip = param;
    flag = 1;
    adrs = ccMemalignB( 128, 0x20000 );
    adrs2 = ccMemalignB( 128, 0x20000 );
    reader.SetStreamBuffer( adrs, 0x8000, 4, ccCheckReadBlock, 0 );
    reader2.SetStreamBuffer( adrs2, 0x8000, 4, ccCheckReadBlock, 0 );
    searchPreLoad();
    strtbl = sd + 1;
    while ( strtbl->name )
    {
        if ( strtbl->flag == 2 )
        {
            strtbl += skip;
            AddTbl( strtbl );
            strtbl++;
            while ( strtbl->flag == 4 )
            {
                strtbl++;
            }
        }
        else if ( strtbl->flag != 16 )
        {
            AddTbl( strtbl );
            strtbl++;
        }
        else
        {
            strtbl++;
        }
    }
    strEffLayer = new ccLayer( 20, sysLayer.view );
    effTscb1 = ccStartThread( ccThEffectStr, 80, 4096 );
    effTscb2 = ccStartThread( ccThParticle, 98, 2048 );
    effTscb2->SetParam( 0, 1 );
    saveLayer = ccLayer::active;
    saveDrawEnv = ccDrawEnv::active;
    tsm0 = ccStartThread( (void ( * )( void * ))ccReadThread, pri + 2, 2048 );
    SetThreadName( tsm0, "Read" );
    tsm0->SetParam( 0, (int)this );
    tsm0->SetParam( 1, 0 );
    tsm2 = ccStartThread( (void ( * )( void * ))ccGzipThread, pri + 3, 0x10000 );
    SetThreadName( tsm2, "Gzip" );
    tsm2->SetParam( 0, (int)this );
    tsm1 = ccStartThread( (void ( * )( void * ))ccDecodeThread, pri + 4, 4096 );
    SetThreadName( tsm1, "Decode" );
    tsm1->SetParam( 0, (int)this );
    tsm1->SetParam( 1, 0 );
    WaitEnd();
    if ( effTscb1 )
    {
        ccDeleteThread( effTscb1 );
    }
    if ( effTscb2 )
    {
        ccDeleteThread( effTscb2 );
    }
    while ( !tsm1->GetParam( 1 ) )
    {
        ccBreathThread( 1 );
    }
    ccLayer::active = saveLayer;
    ccDrawEnv::active = saveDrawEnv;
    for ( i = 0; i < ccsNum; i++ )
    {
        if ( ccsTbl[i].type == -1 )
        {
            delete ccsTbl[i].adrs;
        }
    }
    for ( i = 0; i < onmNum; i++ )
    {
        if ( onmTbl[i] )
        {
            ccLoadStreamOnMemDelete( onmTbl[i] );
            delete onmTbl[i];
            onmTbl[i] = 0;
        }
    }
    do
    {
        ccBreathThread( 1 );
    } while ( !tsm0->GetParam( 1 ) || !tsm1->GetParam( 1 ) );
    if ( strEffLayer )
    {
        delete strEffLayer;
        strEffLayer = 0;
    }
    streamEndFlag = 0;
}

/*
================
ccStreamLoadPlay::searchPreLoad
================
*/
void ccStreamLoadPlay::searchPreLoad()
{
    int *param;
    STREAMDATA *data;

    binOfs = sd->ofs;
    param = (int *)&binOfs;
    for ( data = sd + 1; data->name; data++ )
    {
        if ( data->type == -2 )
        {
            ccLoadStreamOnMem( data, param );
        }
    }
    for ( data = sd + 1; data->name; data++ )
    {
        if ( data->flag == 16 )
        {
            ccLoadStreamOnMem( data, param );
        }
    }
}

/*
================
ccLoadStreamOnMemReadTh
================
*/
static void ccLoadStreamOnMemReadTh( ccTscb *tsm )
{
    unsigned int rsize;
    char *radrs;
    unsigned int rest;
    unsigned int lsn;
    unsigned int sect;
    ccRingBufferTh *rp;
    int *param;
    STREAMDATA *sdata;
    ccStreamLoadOnmTbl *onm;
    unsigned int blocksize;

    onm = (ccStreamLoadOnmTbl *)tsm->GetParam( 0 );
    sdata = onm->sd;
    param = onm->param;
    if ( sdata->gzip )
    {
        rp = onm->rb0;
    }
    else
    {
        rp = onm->rb1;
    }
    tsm->mask |= 4;
    tsm->name = "StreamRead";
    blocksize = rp->blockSize;
    if ( !saveData->parodyFlag )
    {
        if ( !saveData->voice )
        {
            lsn = ccCd->fpStream[strPtr->sd->type].lsn + ( *param + 2047 ) / 2048;
        }
        else
        {
            lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + ( *param + 2047 ) / 2048;
        }
    }
    else
    {
        lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + ( *param + 2047 ) / 2048;
    }
    lsn += ( sdata->ofs + 2047 ) / 2048;
    ccCd->StStart( lsn );
    rest = sdata->size;
    while ( rest )
    {
        rsize = rp->CheckWriteBlock( &radrs );
        if ( rsize )
        {
            ccASSERT( blocksize == rsize );
            sect = rsize < rest ? rsize : rest;
            ccCd->ReadSt( ( sect + 2047 ) / 2048, radrs );
            rp->SetWriteBlock( sect );
            rest -= sect;
        }
    }
    rp->EndWriteBlock();
    sceCdStStop();
    onm->rend = 1;
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}

/*
================
ccLoadStreamOnMemGzipTh
================
*/
static void ccLoadStreamOnMemGzipTh( ccTscb *tsm )
{
    ccStreamLoadOnmTbl *onm;

    onm = (ccStreamLoadOnmTbl *)tsm->GetParam( 0 );
    tsm->mask |= 4;
    tsm->name = "StreamGzip";
    onm->ungzip->Decode( 0 );
    onm->gend = 1;
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}

/*
================
ccLoadStreamOnMemDelete
================
*/
static void ccLoadStreamOnMemDelete( ccStreamLoadOnmTbl *onm )
{
    if ( onm )
    {
        if ( onm->ccs )
        {
            delete onm->ccs;
        }
        if ( onm->rb0 )
        {
            delete onm->rb0;
        }
        if ( onm->rb1 )
        {
            delete onm->rb1;
        }
        if ( onm->ungzip )
        {
            delete onm->ungzip;
        }
        if ( onm->ungzipTscb )
        {
            ccDeleteThread( onm->ungzipTscb );
        }
        if ( onm->buff )
        {
            ccFree( onm->buff );
        }
        // BUG: rb1 is left set
        onm->rb0 = 0;
        onm->rb0 = 0;
        onm->ungzip = 0;
        onm->ungzipTscb = 0;
        onm->rend = 0;
        onm->gend = 0;
    }
}

/*
================
ccStreamLoadPlay::ccLoadStreamOnMem
================
*/
void ccStreamLoadPlay::ccLoadStreamOnMem( STREAMDATA *sd, int *param )
{
    unsigned int bsize;
    ccStreamLoadOnmTbl *onm;
    unsigned int blnum;
    unsigned int buffnum;
    unsigned int buffsize;
    ccTscb *tsm2;
    ccTscb *tsm1;

    buffsize = 0x8000;
    buffnum = 4;
    ccASSERT( onmNum <= 4 );
    blnum = ( sd->size + 32767u ) / 32768;
    bsize = blnum * 32768;
    onm = new ccStreamLoadOnmTbl;
    onm->param = param;
    onm->sd = sd;
    onm->rend = 0;
    onm->rb0 = 0;
    onm->rb1 = 0;
    onm->ungzip = 0;
    onm->ungzipTscb = 0;
    onm->ccs = 0;
    onmTbl[onmNum++] = onm;
    if ( sd->gzip )
    {
        if ( sd->type == -2 )
        {
            blnum = ( sd->gzip + 32767 ) / 32768;
            bsize = blnum * 32768;
            onm->buff = ccMemalignB( 128, bsize );
            onm->rb0 = new ccRingBufferTh;
            onm->rb1 = new ccStreamReader;
            onm->rb0->OpenBuffer( buffsize, buffnum );
            onm->rb1->OpenBufferData( onm->buff, bsize, 0x8000 );
        }
        else
        {
            onm->buff = ccMemalignB( 128, 0x20000 );
            onm->rb0 = new ccRingBufferTh;
            onm->rb1 = new ccStreamReader;
            onm->rb0->OpenBuffer( onm->buff, buffsize, buffnum );
            onm->rb1->OpenBuffer( buffsize, buffnum );
        }
        onm->ungzip = new ccUngzip;
        onm->ungzip->SetBuffer( onm->rb0, onm->rb1 );
        tsm2 = ccStartThread( (void ( * )( void * ))ccLoadStreamOnMemGzipTh, 17, 0x10000 );
        tsm2->SetParam( 0, (int)onm );
        onm->ungzipTscb = tsm2;
    }
    else
    {
        onm->buff = ccMemalignB( 128, bsize );
        onm->rb1 = new ccStreamReader;
        onm->rb1->OpenBufferData( onm->buff, bsize, 0x8000 );
    }
    tsm1 = ccStartThread( (void ( * )( void * ))ccLoadStreamOnMemReadTh, 16, 4096 );
    tsm1->SetParam( 0, (int)onm );
    ccBreathThread( 1 );
    onm->ccs = new ccStream( onm->rb1 );
    onm->ccs->DecodeSetup();
    while ( !onm->rend )
    {
        ccBreathThread( 1 );
    }
    ccDeleteThread( tsm1 );
    if ( sd->type != -2 )
    {
        ccFree( onm->buff );
        delete onm->rb1;
        onm->buff = 0;
        onm->rb1 = 0;
        if ( sd->gzip )
        {
            while ( !onm->gend )
            {
                ccBreathThread( 1 );
            }
            ccDeleteThread( onm->ungzipTscb );
            delete onm->ungzip;
            delete onm->rb0;
            onm->ungzipTscb = 0;
            onm->ungzip = 0;
            onm->rb0 = 0;
        }
    }
}

/*
================
ccRequestLoadStreamGateHack
================
*/
void ccRequestLoadStreamGateHack( int code, int nowArea, int afterArea )
{
    STREAMDATA *sdata;

    ccPcmSound::active->Open();
    strPtr = 0;
    if ( !saveData->voice )
    {
        sdata = streamTbl[code];
    }
    else
    {
        sdata = streamTblE[code];
    }
    ccSnd->strSeInit( code );
    strPtr = new ccStreamLoadPlay;
    strPtr->sd = sdata;
    streamEndFlag = 1;
    strPtr->testFlag = 1;
    ccCd->StInit();
    ccSndStreamCtrl( code, sdata, 0 );
    strPtr->RequestStrPlayGH( nowArea, afterArea );
    ccSndStreamCtrl( code, sdata, 1 );
    ccSnd->strSeEnd();
    ccPcmSound::active->Close();
    delete strPtr;
    strPtr = 0;
}

/*
================
ccStreamLoadPlay::RequestStrPlayGH
================
*/
void ccStreamLoadPlay::RequestStrPlayGH( int nowArea, int afterArea )
{
    ccLayer *saveLayer;
    STREAMDATA *data;
    ccDrawEnv *saveDrawEnv;
    ccTscb *tsm01;
    ccGateHackOut *outTbl;
    int offset;
    STREAMDATA *afterEventArea;
    STREAMDATA *nowtown;
    STREAMDATA *strtbl;
    int i;

    flag = 1;
    adrs = ccMemalignB( 128, 0x20000 );
    adrs2 = ccMemalignB( 128, 0x20000 );
    reader.SetStreamBuffer( adrs, 0x8000, 4, ccCheckReadBlock, 0 );
    reader2.SetStreamBuffer( adrs2, 0x8000, 4, ccCheckReadBlock, 0 );
    if ( nowArea < 0 )
    {
        nowArea = 0;
    }
    if ( !saveData->voice )
    {
        strtbl = str7000TblPre;
    }
    else
    {
        strtbl = str7000TblPreE;
    }
    ccsPreRead[0] = *strtbl;
    if ( !saveData->crisis )
    {
        if ( !saveData->voice )
        {
            nowtown = &str7000TblTown[nowArea * 2];
        }
        else
        {
            nowtown = &str7000TblTownE[nowArea * 2];
        }
    }
    else
    {
        if ( !saveData->voice )
        {
            nowtown = &str7000TblTownC[nowArea * 2];
        }
        else
        {
            nowtown = &str7000TblTownCE[nowArea * 2];
        }
    }
    ccsPreRead[1] = nowtown[0];
    strPtr->gateHackTown = 1;
    AddTbl( &nowtown[1] );
    if ( !saveData->voice )
    {
        afterEventArea = str7000TblAfter;
    }
    else
    {
        afterEventArea = str7000TblAfterE;
    }
    outTbl = str7000Out;
    while ( 1 )
    {
        if ( outTbl->areaNum < 0 )
        {
            offset = 0;
            break;
        }
        if ( outTbl->areaNum == afterArea )
        {
            offset = outTbl->tblNum * 2;
            break;
        }
        outTbl++;
    }
    afterEventArea += offset;
    ccsPreRead[2] = afterEventArea[0];
    ccsPreRead[3].name = 0;
    tsm01 = ccCheckThreadMoving( GetThreadId() );
    tsm01->mask |= 0x10;
    data = ccsPreRead;
    binOfs = sd->ofs;
    for ( ; data->name; data++ )
    {
        ccLoadStreamOnMem( data, (int *)&binOfs );
    }
    searchPreLoad();
    tsm01->mask &= ~0x10;
    for ( strtbl = sd + 1; strtbl->name; strtbl++ )
    {
        AddTbl( strtbl );
    }
    AddTbl( &afterEventArea[1] );
    saveLayer = ccLayer::active;
    saveDrawEnv = ccDrawEnv::active;
    tsm0 = ccStartThread( (void ( * )( void * ))ccReadThread, pri + 2, 2048 );
    SetThreadName( tsm0, "Read" );
    tsm0->SetParam( 0, (int)this );
    tsm0->SetParam( 1, 0 );
    tsm2 = ccStartThread( (void ( * )( void * ))ccGzipThread, pri + 3, 0x10000 );
    SetThreadName( tsm2, "Gzip" );
    tsm2->SetParam( 0, (int)this );
    tsm1 = ccStartThread( (void ( * )( void * ))ccDecodeThread, pri + 4, 4096 );
    SetThreadName( tsm1, "Decode" );
    tsm1->SetParam( 0, (int)this );
    tsm1->SetParam( 1, 0 );
    WaitEnd();
    while ( !tsm1->GetParam( 1 ) )
    {
        ccBreathThread( 1 );
    }
    ccLayer::active = saveLayer;
    ccDrawEnv::active = saveDrawEnv;
    for ( i = 0; i < ccsNum; i++ )
    {
        if ( ccsTbl[i].type == -1 )
        {
            delete ccsTbl[i].adrs;
        }
    }
    for ( i = 0; i < onmNum; i++ )
    {
        if ( onmTbl[i] )
        {
            ccLoadStreamOnMemDelete( onmTbl[i] );
            delete onmTbl[i];
            onmTbl[i] = 0;
        }
    }
    do
    {
        ccBreathThread( 1 );
    } while ( !tsm0->GetParam( 1 ) || !tsm1->GetParam( 1 ) );
    if ( testFlag )
    {
        sceCdStStop();
    }
    streamEndFlag = 0;
}

/*
================
ccGetStreamFrame
================
*/
unsigned int ccGetStreamFrame()
{
    if ( strPtr )
    {
        if ( strPtr->frameStart )
        {
            return strPtr->ccsTbl[strPtr->decodeNum].adrs->frameNow;
        }
        return 0;
    }
    return 0;
}

/*
================
ccGetStreamNum
================
*/
short ccGetStreamNum()
{
    if ( strPtr )
    {
        return strPtr->sceneNum;
    }
    return 0;
}

/*
================
ccGetStreamAdrs
================
*/
ccStream *ccGetStreamAdrs()
{
    if ( strPtr && streamEndFlag && strPtr->ccsTbl[strPtr->decodeNum].adrs )
    {
        return strPtr->ccsTbl[strPtr->decodeNum].adrs;
    }
    return 0;
}

/*
================
ccGetStreamCode
================
*/
int ccGetStreamCode()
{
    if ( strPtr )
    {
        return strPtr->strcode;
    }
    return -1;
}


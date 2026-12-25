// stream.cpp -- plays a streamed scene: the threads that read, unzip and decode it

#include "source/stream.h"
#include "source/sdmng.h"
#include "source/sndSYS.h"
#include "source/sndlib.h"
#include "source/strdemo.h"
#include "source/strtbl.h"
#include "source/strtblp.h"
#include "system/cdvd.h"
#include "system/sysmem.h"
#include "system/syspcm.h"
#include "system/thread.h"

ccStreamLoadPlay *strPtr;
static int streamEndFlag;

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
#ifdef NON_MATCHING // 00197f40 WaitEnd__16ccStreamLoadPlayFv
void ccStreamLoadPlay::WaitEnd()
{
    static short spdTbl[4];                         // 0x0034f4f0
    static short spdNum;                            // 0x00378a70
    // (MW's init guard for a function static: compiler-made)
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00198330 ReadThread__16ccStreamLoadPlayFP6ccTscb
void ccStreamLoadPlay::ReadThread( ccTscb *tsm )
{
    unsigned int rsize;                      // v0
    char *radrs;                             // sp+124
    ccStreamReader *rp;                      // s0
    unsigned int lsn;                        // s5
    unsigned int sect;                       // v0
    int filesize;                            // v0
    char *readBuff;                          // v0
    int rest;                                // v0
    int loopNum;                             // v0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00198700 GzipDecodeThread__16ccStreamLoadPlayFP6ccTscb
void ccStreamLoadPlay::GzipDecodeThread( ccTscb *tsm )
{
    int rest;                                // v0
    int rnum;                                // s0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00198830 DecodeThread__16ccStreamLoadPlayFP6ccTscb
void ccStreamLoadPlay::DecodeThread( ccTscb *tsm )
{
    ccStream *ccsadrs;                       // s0
    char name[32];                           // sp+112
    unsigned int sceneFlag;                  // v0
    ccTscb *t;                               // v0
    int onmem;                               // s1
    int i;                                   // s0
    // TODO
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
#ifdef NON_MATCHING // 00198fc0 RequestStrPlay__16ccStreamLoadPlayFi
void ccStreamLoadPlay::RequestStrPlay( int param )
{
    ccDrawEnv *saveDrawEnv;                  // s4
    ccLayer *saveLayer;                      // s3
    ccTscb *effTscb2;                        // s2
    ccTscb *effTscb1;                        // s1
    STREAMDATA *strtbl;                      // v0
    int i;                                   // s1
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00199770 ccLoadStreamOnMemReadTh__FP6ccTscb
static void ccLoadStreamOnMemReadTh( ccTscb *tsm )
{
    unsigned int rsize;                      // v0
    char *radrs;                             // sp+124
    unsigned int blocksize;                  // v0
    unsigned int rest;                       // s0
    unsigned int lsn;                        // v0
    unsigned int sect;                       // v0
    ccRingBufferTh *rp;                      // v0
    int *param;                              // v0
    STREAMDATA *sdata;                       // s0
    ccStreamLoadOnmTbl *onm;                 // v0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00199b10 ccLoadStreamOnMem__16ccStreamLoadPlayFP10STREAMDATAPi
void ccStreamLoadPlay::ccLoadStreamOnMem( STREAMDATA *sd, int *param )
{
    ccStreamLoadOnmTbl *onm;                 // s1
    unsigned int bsize;                      // s0
    unsigned int blnum;                      // v0
    unsigned int buffnum;                    // v0
    unsigned int buffsize;                   // v0
    ccTscb *tsm2;                            // v0
    ccTscb *tsm1;                            // v0
    // TODO
}
#endif

/*
================
ccRequestLoadStreamGateHack
================
*/
#ifdef NON_MATCHING // 00199f00 ccRequestLoadStreamGateHack__Fiii
void ccRequestLoadStreamGateHack( int code, int nowArea, int afterArea )
{
    STREAMDATA *sdata;                       // s3
    // TODO
}
#endif

/*
================
ccStreamLoadPlay::RequestStrPlayGH
================
*/
#ifdef NON_MATCHING // 0019a0e0 RequestStrPlayGH__16ccStreamLoadPlayFii
void ccStreamLoadPlay::RequestStrPlayGH( int nowArea, int afterArea )
{
    ccDrawEnv *saveDrawEnv;                  // s2
    ccLayer *saveLayer;                      // s1
    ccTscb *tsm01;                           // s2
    ccGateHackOut *outTbl;                   // v1
    int offset;                              // v1
    STREAMDATA *data;                        // s1
    STREAMDATA *afterEventArea;              // v0
    STREAMDATA *nowtown;                     // v0
    STREAMDATA *strtbl;                      // v0
    int i;                                   // s1
    // TODO
}
#endif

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


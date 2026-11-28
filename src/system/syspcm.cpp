// syspcm.cpp -- streamed PCM playback: a ring of blocks fed to the IOP by a play thread

#include "system/syspcm.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/sysmem.h"
#include "source/sndSYS.h"


/*
================
ccPcmSound::Open
================
*/
// parked: byte-exact once the shared headers declare pcmSetData and pcmTransStream (system.h),
// CreateSema (sdk/sce.h), and make ccMemalign the inline wrapper of _ccMalloc (sysmem.h)
#ifdef NON_MATCHING // 001092f0 Open__10ccPcmSoundFv
void ccPcmSound::Open()
{
    SemaParam semaParam;

    pcmSetData = 0;
    pcmTransStream = 0;
    pcmBuffCnt = 0;
    pcmBuffWNum = 0;
    pcmBuffRNum = 0;
    pcmBuffCntNext = -1;
    pcmErr0 = 0;
    pcmBuff = (char *)ccMemalign( 128, PCM_BLOCK_SIZE * PCM_BLOCK_NUM );
    semaParam.initCount = 0;
    semaParam.maxCount = 0;
    pcmSema = CreateSema( &semaParam );
    tscb = ccStartThread( (void (*)(void *))ccPsmSoundPlayTh, thPri, 2048 );
    tscb->name = "PCM";
    tscb->param[0] = (int)this;
    tscb->param[1] = 0;
    tscb->param[2] = 0;
    tscb->mask |= 0x40;
}
#endif

/*
================
ccPcmSound::StartPlay
================
*/
// parked: byte-exact once system.h declares pcmSetData and sdk/sce.h SignalSema
#ifdef NON_MATCHING // 001093b0 StartPlay__10ccPcmSoundFv
void ccPcmSound::StartPlay()
{
    if ( pcmSetData )
    {
        pcmSetData = 0;
    }
    if ( tscb )
    {
        tscb->param[1] |= PCM_CMD_START;
        SignalSema( pcmSema );
    }
}
#endif

/*
================
ccPcmSound::NextData
================
*/
// parked: byte-exact once system.h declares pcmSetData and sdk/sce.h DIntr/EIntr
#ifdef NON_MATCHING // 00109400 NextData__10ccPcmSoundFv
void ccPcmSound::NextData()
{
    int f;

    if ( pcmSetData )
    {
        pcmSetData = 0;
    }
    if ( tscb )
    {
        f = DIntr();
        if ( pcmBuffCntNext < 0 )
        {
            pcmBuffCntNext = pcmBuffCnt;
        }
        if ( f )
        {
            EIntr();
        }
    }
}
#endif

/*
================
ccPcmSound::EndPlay
================
*/
// parked: byte-exact once system.h declares pcmSetData and sdk/sce.h SignalSema
#ifdef NON_MATCHING // 00109470 EndPlay__10ccPcmSoundFv
void ccPcmSound::EndPlay()
{
    if ( pcmSetData )
    {
        pcmSetData = 0;
    }
    if ( tscb )
    {
        tscb->param[1] |= PCM_CMD_END;
        SignalSema( pcmSema );
    }
}
#endif

/*
================
ccPcmSound::~ccPcmSound
================
*/
// parked: retail's deleting destructor calls _ccFree directly, so sysmem.h's operator delete
// must be the inline wrapper of _ccFree; otherwise exact
#ifdef NON_MATCHING // 001094c0 __dt__10ccPcmSoundFv
ccPcmSound::~ccPcmSound()
{
    Close();
}
#endif

/*
================
ccPcmSound::Close
================
*/
// parked: byte-exact once system.h declares pcmTransStream and sdk/sce.h SignalSema
#ifdef NON_MATCHING // 00109520 Close__10ccPcmSoundFv
void ccPcmSound::Close()
{
    pcmTransStream = 0;
    if ( tscb )
    {
        tscb->param[1] |= PCM_CMD_CLOSE;
        tscb = 0;
        SignalSema( pcmSema );
    }
}
#endif

/*
================
ccPcmSound::GetWriteBlock
================
*/
char *ccPcmSound::GetWriteBlock()
{
    if ( !tscb )
    {
        return 0;
    }
    if ( !pcmBuff || pcmBuffCnt == PCM_BLOCK_NUM )
    {
        pcmErr0++;
        return 0;
    }
    return pcmBuff + pcmBuffWNum * PCM_BLOCK_SIZE;
}

/*
================
ccPcmSound::SetWriteBlock
================
*/
// parked: byte-exact once system.h declares pcmSetData and sdk/sce.h DIntr/EIntr/SignalSema
#ifdef NON_MATCHING // 001095c0 SetWriteBlock__10ccPcmSoundFv
void ccPcmSound::SetWriteBlock()
{
    int f;

    if ( tscb )
    {
        pcmSetData++;
        f = DIntr();
        pcmBuffWNum = ( pcmBuffWNum + 1 ) % PCM_BLOCK_NUM;
        pcmBuffCnt++;
        if ( f )
        {
            EIntr();
        }
        SignalSema( pcmSema );
    }
}
#endif

/*
================
ccPcmSound::PlayThread
================
*/
// parked: needs rpc3called (system.h), WaitSema/DeleteSema/DIntr/EIntr (sdk/sce.h) and an
// inline ccFree over _ccFree (sysmem.h). Open even then: retail reloads pcmBuffCntNext after
// testing it (one lh), this reuses the loaded value; everything else exact
#ifdef NON_MATCHING // 00109640 PlayThread__10ccPcmSoundFP6ccTscb
void ccPcmSound::PlayThread( ccTscb *tsm )
{
    int f;
    void *data;
    int playflag;

    while ( rpc3called == 1 )
    {
        tsm->Breath( 1 );
    }
    sewordCmd( 0x120, 0 );
    sbuff[0] = PCM_BLOCK_NUM;
    sbuff[1] = 8;
    sewordCmd2( 0x200, sbuff, sizeof( sbuff ) );
    playflag = 0;
    while ( 1 )
    {
        WaitSema( pcmSema );
        f = tsm->param[1];
        tsm->param[1] = 0;
        if ( tsm->param[2] )
        {
            data = (void *)tsm->param[2];
            tsm->param[2] = 0;
            sewordCmd2a( 0x250, (int)data );
        }
        if ( playflag )
        {
            if ( f & PCM_CMD_END )
            {
                playflag = 0;
                sewordCmd2( 0x240, sbuff, sizeof( sbuff ) );
            }
            else if ( f & PCM_CMD_CLOSE )
            {
                pcmBuffWNum = 0;
                pcmBuffRNum = 0;
                pcmBuffCnt = 0;
                sewordCmd2( 0x240, sbuff, sizeof( sbuff ) );
                break;
            }
        }
        else
        {
            if ( f & PCM_CMD_CLOSE )
            {
                break;
            }
            if ( f & PCM_CMD_START )
            {
                playflag = 1;
                sewordCmd2( 0x230, sbuff, sizeof( sbuff ) );
            }
        }
        while ( pcmBuffCnt )
        {
            if ( !pcmBuffCntNext )
            {
                sewordCmd2a( 0x260, 0 );
            }
            sewordCmd2( 0x220, pcmBuff + pcmBuffRNum * PCM_BLOCK_SIZE, PCM_BLOCK_SIZE );
            f = DIntr();
            pcmBuffRNum = ( pcmBuffRNum + 1 ) % PCM_BLOCK_NUM;
            pcmBuffCnt--;
            if ( pcmBuffCntNext >= 0 )
            {
                pcmBuffCntNext--;
            }
            if ( f )
            {
                EIntr();
            }
        }
    }
    sewordCmd2a( 0x210, 0 );
    DeleteSema( pcmSema );
    pcmSema = -1;
    ccFree( pcmBuff );
    pcmBuff = 0;
    ccDeleteThread( tsm );
    tsm->Breath( 1 );
}
#endif

/*
================
ccPsmSoundPlayTh
================
*/
void ccPsmSoundPlayTh( ccTscb *tsm )
{
    ((ccPcmSound *)tsm->param[0])->PlayThread( tsm );
}


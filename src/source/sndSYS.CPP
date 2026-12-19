// sndSYS.CPP -- the sound system: the ccSound object, the SIF command queue to the IOP sound driver,
// the sequence and sound-effect loads, and the SPU and CSL setup.

#include "source/sndSYS.h"
#include "system/thread.h"
#include "sdk/sifrpc.h"
#include "sdk/libsd.h"
#include "sdk/sifdev.h"
#include <string.h>
#include "source/camera.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/sndtbl.h"
#include "source/party.h"
#include "source/world_man.h"
#include "source/stream.h"
#include "source/sdmng.h"
#include "system/cdvd.h"

static sceCslBuffGrp msinBfGrp[2];
static sceCslBuffCtx msinBfCtx[1];
static sceCslCtx msinCtx;
static char msinBf[256];
static int wait;
static int sbuff[16];
static sceSifDmaData transData;
static int seNum;
static int sifDmaFalse;
static int cmdOld;
static int sifFlag;
static int sifRpcFalse;
static int cmdNum;
static int cmdBuff[16];
static int loopid;
static int loopFlag;
static _sif_client_data gCd;
static _sif_client_data gCd2;
static _sif_client_data gCd3;
static _sif_client_data gCd4;
static unsigned int sbuff2[16];
static unsigned int sbuff3[16];
static unsigned int sbuff4[16];
static SND_STATUS mStatus;
static CCSND_LOAD dataLoad;
static CCSND_BANK gBank;

static int rpcInit();
static int rpcInit2();
static int rpcInit3();
static void spuInit();
static int ccSetCSL();

// invented name: inline helper over gCd (retail computes the buffer addresses before the client)
static inline int ccSndCallRpc( unsigned int command, int mode, void *sendBuf, int sendSize, void *recvBuf, int recvSize )
{
    return sceSifCallRpc( &gCd, command, mode, sendBuf, sendSize, recvBuf, recvSize, 0, 0 );
}

// invented name: inline helper over gCd2 (retail computes the buffer addresses before the client)
static inline int ccSndCallRpc2( unsigned int command, int mode, void *sendBuf, int sendSize, void *recvBuf, int recvSize )
{
    return sceSifCallRpc( &gCd2, command, mode, sendBuf, sendSize, recvBuf, recvSize, 0, 0 );
}
// invented name: inline helper over gCd3 (retail computes the buffer addresses before the client)
static inline int ccSndCallRpc3( unsigned int command, void *sendBuf, int sendSize )
{
    return sceSifCallRpc( &gCd3, command, 0, sendBuf, sendSize, sbuff3, 64, 0, 0 );
}

// invented name: inline helper over gCd4 (retail computes the buffer addresses before the client)
static inline int ccSndCallRpc4( unsigned int command, int mode, void *sendBuf, int sendSize, void *recvBuf, int recvSize )
{
    return sceSifCallRpc( &gCd4, command, mode, sendBuf, sendSize, recvBuf, recvSize, 0, 0 );
}
static void main_loop( int iopMSINBuffAddr );
static void sqStatusGet();
static int ccTransToIOP( void *iopAddr, void *eeAddr, int size );

/*
================
ccLoad_SndModules
================
*/
void ccLoad_SndModules()
{
    sceSifInitRpc( 0 );
    ccLoadModule( (char *)"modmidi.irx", 0, 0 );
    ccLoadModule( (char *)"modhsyn.irx", 0, 0 );
    ccLoadModule( (char *)"sndbase.irx", 0, 0 );
    ccLoadModule( (char *)"sewords.irx", 0, 0 );
}

/*
================
ccSound::ccSound
================
*/
ccSound::ccSound()
{
    int i;

    mainVol = 256;
    bgmVol = 256;
    seVol = 256;
    outputMode = 1;
    standby = 0;
    gameStart = 0;
    for ( i = 0; i < 8; i++ )
    {
        sdRemote[i] = 0;
        sdData[i] = 0;
    }
    fade[2].fadeSw = 0;
    fade[1].fadeSw = 0;
    fade[0].fadeSw = 0;
    sqNum = 0;
    iopSQAddrOld = -1;
    loadFlag = 0;
    for ( i = 0; i < 8; i++ )
    {
        loopID[i] = -1;
    }
    sndDebugFlag = 0;
    fieldNum = 0;
    fieldType = 0;
    battleField = 0;
    bgmChangeFlag = 0;
    bgmStopFlag = 0;
    changeBgmVol = 0;
    changeSeVol = 0;
    strtbl = 0;
    rpcCmd = 0;
    rpcCmd3 = 0;
    waterFlag = 0;
    tobjFlag = 0;
    playtype = 0;
    stageParam = 0;
    for ( i = 0; i < 4; i++ )
    {
        selWordsBuf[i].charType = -1;
        selWordsBuf[i].skillID = -1;
    }
    skillVoiceNum = 0;
    soundOffFlag = 0;
    bgmWavFlag = 0;
    evVoiceFlag = 0;
    sqReadyFlag = 0;
    gateHackFlag = 0;
    moviePlayerFlag = 0;
    staffRollFlag = 0;
    voiceCmdBuf[1] = -1;
    voiceCmdBuf[0] = -1;
}

/*
================
ccSoundMain
================
*/
void ccSoundMain( void *data )
{
    ccSound *snd;
    ccTscb *tsm;
    int iopMSINBuffAddr;

    tsm = (ccTscb *)data;
    tsm->name = "SOUND";
    tsm->mask |= 3;
    snd = new ccSound();
    ccSnd = snd;
    iopMSINBuffAddr = ccSndCmd( 0x8010, 0x4000 );
    ccSnd->SetOutputMode( 1 );
    ccSndCmd( 0x100, 1 );
    sewordCmd( 0x130, 2 );
    sewordCmd( 0x140, 1 );
    ccSndCommSeLoad();
    snd->standby = 1;
    ccStartThread( ccSoundRpc, 113, 4096 );
    wait = 0;
    seNum = 0;
    sifDmaFalse = 0;
    loopid = -1;
    loopFlag = 0;
    while ( 1 )
    {
        tsm->Breath( 1 );
        main_loop( iopMSINBuffAddr );
        if ( ccSnd->gameStart != 0 )
        {
            switch ( ccSnd->stageParam )
            {
            case 1:
                waterTest();
                break;
            case 2:
                bgmChurch();
                break;
            case 3:
                bgmBreed();
                break;
            }
        }
    }
}

/*
================
main_loop
================
*/
static void main_loop( int iopMSINBuffAddr )
{
    if ( ( (int *)msinBf )[ 1 ] != 0 )
    {
        ccTransToIOP( (void *)iopMSINBuffAddr, msinBf, 256 );
        ( (int *)msinBf )[ 1 ] = 0;
        seNum++;
        seNum = (unsigned char)seNum;
    }
}

/*
================
ccSound::gameInterrupt
================
*/
void ccSound::gameInterrupt()
{
    if ( ccSnd->stageParam == 2 )
    {
        if ( game->CheckSceneReplace() )
        {
            gameStart = 0;
        }
    }
    else
    {
        gameStart = 0;
    }
}

/*
================
ccSound::ccFade
================
*/
void ccSound::ccFade()
{
    if ( fade[0].fadeSw )
    {
        if ( fade[0].time == 0 )
        {
            hdSynPortVol[1] = fade[0].endVol;
            ccPortVolSet( 1, hdSynPortVol[1] );
            if ( ( fade[0].fadeSw & 2 ) && fade[0].rate >= 0 )
            {
                ccSqStop( 0 );
            }
            fade[0].fadeSw = 0;
        }
        else
        {
            fade[0].volume -= fade[0].rate;
            if ( fade[0].volume < 0 )
            {
                fade[0].volume = 0;
            }
            if ( fade[0].volume > 0x10000 )
            {
                fade[0].volume = 0x10000;
            }
            hdSynPortVol[1] = fade[0].volume >> 8;
            if ( fade[0].time & 1 )
            {
                ccPortVolSet( 1, hdSynPortVol[1] );
            }
            fade[0].time--;
        }
    }
    if ( sqNum >= 2 && fade[1].fadeSw )
    {
        if ( fade[1].time == 0 )
        {
            hdSynPortVol[2] = fade[1].endVol;
            ccPortVolSet( 2, hdSynPortVol[2] );
            if ( ( fade[1].fadeSw & 2 ) && fade[1].rate >= 0 )
            {
                ccSqStop( 1 );
            }
            fade[1].fadeSw = 0;
        }
        else
        {
            fade[1].volume -= fade[1].rate;
            if ( fade[1].volume < 0 )
            {
                fade[1].volume = 0;
            }
            if ( fade[1].volume > 0x10000 )
            {
                fade[1].volume = 0x10000;
            }
            hdSynPortVol[2] = fade[1].volume >> 8;
            if ( !( fade[1].time & 1 ) )
            {
                ccPortVolSet( 2, hdSynPortVol[2] );
            }
            fade[1].time--;
        }
    }
}

/*
================
ccSound::ccSceneFade
================
*/
void ccSound::ccSceneFade()
{
    if ( fade[0].fadeSw )
    {
        if ( fade[0].time == 0 )
        {
            hdSynPortVol[1] = fade[0].endVol;
            ccPortVolSet( 1, hdSynPortVol[1] );
            if ( ( fade[0].fadeSw & 2 ) && fade[0].rate > 0 )
            {
                ccSqStop( 0 );
            }
            fade[0].fadeSw = 0;
        }
        else
        {
            fade[0].volume -= fade[0].rate;
            if ( fade[0].volume < 0 )
            {
                fade[0].volume = 0;
            }
            if ( fade[0].volume > 0x10000 )
            {
                fade[0].volume = 0x10000;
            }
            hdSynPortVol[1] = fade[0].volume >> 8;
            ccPortVolSet( 1, hdSynPortVol[1] );
            fade[0].time--;
        }
    }
    if ( sqNum >= 2 )
    {
        if ( fade[1].fadeSw )
        {
            if ( fade[1].time == 0 )
            {
                hdSynPortVol[2] = fade[1].endVol;
                ccPortVolSet( 2, hdSynPortVol[2] );
                if ( ( fade[1].fadeSw & 2 ) && fade[1].rate > 0 )
                {
                    ccSqStop( 1 );
                }
                fade[1].fadeSw = 0;
            }
            else
            {
                fade[1].volume -= fade[1].rate;
                if ( fade[1].volume < 0 )
                {
                    fade[1].volume = 0;
                }
                if ( fade[1].volume > 0x10000 )
                {
                    fade[1].volume = 0x10000;
                }
                hdSynPortVol[2] = fade[1].volume >> 8;
                ccPortVolSet( 2, hdSynPortVol[2] );
                fade[1].time--;
            }
        }
        if ( sqNum >= 3 && fade[2].fadeSw )
        {
            if ( fade[2].time == 0 )
            {
                hdSynPortVol[3] = fade[2].endVol;
                ccPortVolSet( 3, hdSynPortVol[3] );
                if ( ( fade[2].fadeSw & 2 ) && fade[2].rate > 0 )
                {
                    ccSqStop( 2 );
                }
                fade[2].fadeSw = 0;
            }
            else
            {
                fade[2].volume -= fade[2].rate;
                if ( fade[2].volume < 0 )
                {
                    fade[2].volume = 0;
                }
                if ( fade[2].volume > 0x10000 )
                {
                    fade[2].volume = 0x10000;
                }
                hdSynPortVol[3] = fade[2].volume >> 8;
                ccPortVolSet( 3, hdSynPortVol[3] );
                fade[2].time--;
            }
        }
    }
}

/*
================
ccSound::sdCommand
================
*/
void ccSound::sdCommand()
{
    unsigned short mvolR;
    unsigned short mvolL;
    int num;
    int i;
    sceSdEffectAttr r_attr;
    int command;

    for ( i = 0; i < 8; i++ )
    {
        command = sdRemote[i];
        switch ( command )
        {
        case 1:
            sceSdRemote( 1, 0x8010, 0x981, sdData[i] );
            sceSdRemote( 1, 0x8010, 0xa81, sdData[i] );
            if ( sdData[i] == 0 )
            {
                mvolL = sceSdRemote( 1, 0x8020, 0x1181 );
                if ( mvolL != 0 )
                {
                    sceSdRemote( 1, 0x8010, 0x981, 0 );
                }
                mvolR = sceSdRemote( 1, 0x8020, 0x1281 );
                if ( mvolR != 0 )
                {
                    sceSdRemote( 1, 0x8010, 0xa81, 0 );
                }
            }
            break;
        case 2:
            sceSdRemote( 1, 0x8010, 0xf80, sdData[i] );
            sceSdRemote( 1, 0x8010, 0x1080, sdData[i] );
            break;
        case 3:
            ccSndCmd( 0x100, sdData[i] );
            break;
        case 4:
            r_attr.depth_L = 0;
            r_attr.depth_R = 0;
            r_attr.delay = 0;
            r_attr.mode = 256;
            sceSdRemote( 1, 0x8130, 0, &r_attr );
            sceSdRemote( 1, 0x8130, 1, &r_attr );
            for ( num = 0; num < 2; num++ )
            {
                sceSdRemote( 1, 0x8010, num | 0xb80, 0 );
                sceSdRemote( 1, 0x8010, num | 0xc80, 0 );
            }
            sceSdRemote( 1, 0x8070, 2, 0 );
            sceSdRemote( 1, 0x8070, 3, 0 );
            break;
        case 5:
            r_attr.depth_L = 0x7fff;
            r_attr.depth_R = 0x7fff;
            r_attr.delay = 127;
            r_attr.mode = 261;
            sceSdRemote( 1, 0x8130, 0, &r_attr );
            sceSdRemote( 1, 0x8130, 1, &r_attr );
            for ( num = 0; num < 2; num++ )
            {
                sceSdRemote( 1, 0x8010, num | 0xb80, 16383 );
                sceSdRemote( 1, 0x8010, num | 0xc80, 16383 );
            }
            sceSdRemote( 1, 0x8070, 2, 1 );
            sceSdRemote( 1, 0x8070, 3, 1 );
            break;
        }
        sdRemote[i] = 0;
        sdData[i] = 0;
    }
}

/*
================
ccSndCmd
================
*/
#ifdef NON_MATCHING // 00181a60 ccSndCmd__Fii OPEN: 31 of 112 words, register/schedule: command takes v0 here and a2 in retail (the temporaries shift down one register)
int ccSndCmd( int command, int data )
{
    int rsize;
    unsigned int mode;
    int sifCheck;

    rsize = 0;
    if ( ccSnd->loadFlag != 0 )
    {
        return -1;
    }
    if ( ccSnd->rpcCmd == 1 )
    {
        return -1;
    }
    ccSnd->rpcCmd = 1;
    if ( (unsigned int)( command - 0x40 ) < 2 || command == 0x8090 || command == 0x80c0
        || (unsigned int)( command - 0xb0 ) < 4 || command == 0x110 || command == 0x111 )
    {
        mode = 1;
    }
    else
    {
        mode = 0;
    }
    if ( command & 0x8000 )
    {
        rsize = 64;
    }
    if ( command == 0x80c0 )
    {
        rsize = 96;
    }
    if ( command & 0x1000 )
    {
        ccSndCallRpc( command, mode, (void *)data, 64, sbuff, rsize );
    }
    else
    {
        sbuff[0] = data;
        ccSndCallRpc( command, mode, sbuff, 16, sbuff, rsize );
    }
    if ( mode == 1 )
    {
        wait = 0;
        while ( 1 )
        {
            sifCheck = sceSifCheckStatRpc( &gCd );
            if ( sifCheck == 0 )
            {
                break;
            }
            wait++;
            wait = (unsigned short)wait;
        }
    }
    ccSnd->rpcCmd = 0;
    return sbuff[0];
}
#endif

/*
================
ccTransToIOP
================
*/
static int ccTransToIOP( void *iopAddr, void *eeAddr, int size )
{
    unsigned int did;
    int wait;
    int sifDma;
    transData.data = (unsigned int)eeAddr;
    transData.addr = (unsigned int)iopAddr;
    transData.size = size;
    transData.mode = 0;
    FlushCache( 0 );
    did = sceSifSetDma( &transData, 1 );
    wait = 0;
    do
    {
        sifDma = sceSifDmaStat( did );
        if ( sifDma < 0 )
        {
            goto done;
        }
        wait++;
    } while ( wait <= 10000 );
    sifDmaFalse = 1;
done:
    if ( did == 0 )
    {
        return -1;
    }
    return 0;
}

/*
================
ccSndInit
================
*/
void ccSndInit()
{
    int i;
    rpcInit();
    rpcInit2();
    rpcInit3();
    spuInit();
    for ( i = 0; i < 4; i++ )
    {
        hdSynPortVol[ i ] = 256;
        hdSynPortVolR[ i ] = 256;
    }
}

/*
================
rpcInit
================
*/

static int rpcInit()
{
    int i;
    sceSifInitRpc( 0 );
    do
    {
        if ( sceSifBindRpc( &gCd.rpcd, 0x12346, 0 ) < 0 )
        {
            while ( 1 )
            {
            }
        }
        for ( i = 10000; i--; )
        {
        }
    } while ( gCd.serve == 0 );
    return 1;
}

/*
================
rpcInit3
================
*/

static int rpcInit3()
{
    int i;
    sceSifInitRpc( 0 );
    do
    {
        if ( sceSifBindRpc( &gCd3.rpcd, 0x12348, 0 ) < 0 )
        {
            while ( 1 )
            {
            }
        }
        for ( i = 10000; i--; )
        {
        }
    } while ( gCd3.serve == 0 );
    do
    {
        if ( sceSifBindRpc( &gCd4.rpcd, 0x12349, 0 ) < 0 )
        {
            while ( 1 )
            {
            }
        }
        for ( i = 10000; i--; )
        {
        }
    } while ( gCd4.serve == 0 );
    return 1;
}

/*
================
spuInit
================
*/
static void spuInit()
{
    sceSdEffectAttr r_attr;
    int i;
    sceSdRemoteInit();
    sceSdRemote( 1, 0x8000, 0 );
    for ( i = 0; i < 2; i++ )
    {
        sceSdRemote( 1, 0x8050, i | 0x1d00, 0x1fffff - ( i << 17 ) );
        r_attr.depth_L = 0x7fff;
        r_attr.depth_R = 0x7fff;
        r_attr.delay = 127;
        r_attr.mode = 261;
        sceSdRemote( 1, 0x8130, i, &r_attr );
        sceSdRemote( 1, 0x8010, i | 0xb80, 16383 );
        sceSdRemote( 1, 0x8010, i | 0xc80, 16383 );
        sceSdRemote( 1, 0x8010, i | 0x980, 16383 );
        sceSdRemote( 1, 0x8010, i | 0xa80, 16383 );
    }
    sceSdRemote( 1, 0x8010, 2048, 4032 );
    sceSdRemote( 1, 0x8010, 2049, 4044 );
    sceSdRemote( 1, 0x8070, 2, 1 );
    sceSdRemote( 1, 0x8070, 3, 1 );
}

/*
================
ccSndCommSeLoad
================
*/
int ccSndCommSeLoad()
{
    int seHDaddrTop;
    unsigned int *data;

    sceSifInitIopHeap();
    data = commseTbl;
    seHDaddrTop = (int)sceSifAllocIopHeap( data[1] );
    if ( seHDaddrTop < 0 )
    {
        return -1;
    }
    strcpy( dataLoad.fileName, "\\DATA\\SNDDATA.BIN;1" );
    dataLoad.iopAddr = seHDaddrTop;
    dataLoad.ofs = data[0];
    dataLoad.hdSize = data[1];
    dataLoad.bdSize = data[2];
    dataLoad.spuAddr = 0x5010;
    ccSndCmd( 0x9210, (int)&dataLoad );
    ccSnd->SetLoadFlag( 1 );
    while ( 1 )
    {
        if ( sbuff[0] == dataLoad.bdSize )
        {
            break;
        }
        ccBreathThread( 1 );
    }
    ccSnd->loadFlag = 0;
    ccSetCSL();
    gBank.hdAddr = dataLoad.iopAddr;
    gBank.spuAddr = 0x5010;
    sndAddr.hdAddr = gBank.hdAddr;
    sndAddr.spuAddr = gBank.spuAddr;
    ccSndCmd( 0x9050, (int)&sndAddr );
    ccSndCmd( 0xa0, 0x1040 );
    ccSndCmd( 0xb0, 0x100 );
    return 0;
}

/*
================
ccSndSQLoad
================
*/
int ccSndSQLoad( int param )
{
    char *playType;
    SQTBL *sq;
    SQ_LOAD *sqData;
    int i;
    unsigned int heapSize;
    int sqHDaddrTop;

    ccSnd->initBeforeLoad();
    do
    {
        ccBreathThread( 1 );
    } while ( ccSnd->soundOffFlag );
    ccSndCmd3( 0x200, param );
    ccSnd->stageParam = 0;
    switch ( param )
    {
    case 3:
        if ( checkPartyMenberNum( 8 ) != -1 )
        {
            sqData = sqDataField[11];
            playType = playTypeTbl[11];
        }
        else
        {
            sqData = sqDataField[worldman->GetFieldType()];
            if ( sqData == 0 )
            {
                break;
            }
            sqData += worldman->GetBG();
            playType = playTypeTbl[worldman->GetFieldType()];
            playType += worldman->GetBG();
        }
        ccSnd->battleField = 1;
        ccSnd->playtype = *playType;
        break;
    case 4:
        sqData = &sqDataDungeon[worldman->GetDungeonType()];
        playType = &dungeonPlayType[worldman->GetDungeonType()];
        ccSnd->battleField = 1;
        ccSnd->playtype = *playType;
        break;
    case 2:
        if ( saveData->crisis == 0 )
        {
            sqData = &sqDataTown[worldman->GetTownType()];
        }
        else
        {
            sqData = &sqDataTown[worldman->GetTownType() + 5];
        }
        ccSnd->battleField = 0;
        ccSnd->playtype = 0;
        if ( worldman->GetTownType() == 0 )
        {
            ccSnd->stageParam = 1;
        }
        else if ( worldman->GetTownType() > 0 )
        {
            ccSnd->stageParam = 3;
            for ( i = 0; i < 4; i++ )
            {
                ccSnd->free[i] = 0;
            }
        }
        break;
    case 1:
        sqData = sqDataDesktop;
        ccSnd->battleField = 0;
        ccSnd->playtype = 0;
        break;
    case 5:
        sqData = &sqDataEvent[game->field];
        playType = &eventPlayType[game->field];
        if ( *playType == 4 )
        {
            ccSnd->battleField = 1;
            ccSnd->playtype = 0;
        }
        else
        {
            ccSnd->playtype = *playType;
            ccSnd->battleField = 0;
        }
        if ( game->field == 15 )
        {
            ccSnd->stageParam = 2;
            for ( i = 0; i < 4; i++ )
            {
                ccSnd->free[i] = 0;
            }
        }
        if ( game->field == 48 )
        {
            ccSnd->playtype = 0;
        }
        else if ( game->areaPrev == 2 )
        {
            ccSnd->playtype = 1;
        }
        break;
    case 0:
        sqData = sqDataToppage;
        ccSnd->battleField = 0;
        ccSnd->playtype = 0;
        break;
    case 6:
        sqData = &sqDataStream[ccGetStreamCode()];
        ccSnd->battleField = 0;
        ccSnd->playtype = 0;
        break;
    case 7:
        sqData = sqDataTitle;
        ccSnd->battleField = 0;
        ccSnd->playtype = 0;
        break;
    default:
        return -1;
    }
    ccSndCmd3( 0x300, ccSnd->playtype );
    if ( sqData == 0 )
    {
        for ( i = 0; i < 60; i++ )
        {
            ccSnd->sqNum = 0;
            ccBreathThread( 1 );
        }
        ccPortVolSet( 0, hdSynPortVol[0] );
        ccSnd->initAfterLoad();
        return -1;
    }
    if ( sqData->ofs == -1 )
    {
        for ( i = 0; i < 60; i++ )
        {
            ccSnd->sqNum = 0;
            ccBreathThread( 1 );
        }
        ccPortVolSet( 0, hdSynPortVol[0] );
        ccSnd->initAfterLoad();
        return -1;
    }
    heapSize = sqData->hdSize + sqData->sqSize1 + sqData->sqSize2 + sqData->sqSize3;
    ccSnd->fade[1].fadeSw = 0;
    ccSnd->fade[0].fadeSw = 0;
    if ( ccSnd->iopSQAddrOld )
    {
        sceSifFreeIopHeap( (void *)ccSnd->iopSQAddrOld );
    }
    sqHDaddrTop = (int)sceSifAllocIopHeap( heapSize );
    if ( sqHDaddrTop < 0 )
    {
        return -1;
    }
    strcpy( dataLoad.fileName, "\\DATA\\SNDDATA.BIN;1" );
    dataLoad.iopAddr = sqHDaddrTop;
    dataLoad.ofs = sqData->ofs;
    dataLoad.hdSize = sqData->hdSize;
    dataLoad.sqSize = sqData->sqSize1 + sqData->sqSize2 + sqData->sqSize3;
    dataLoad.bdSize = sqData->bdSize;
    dataLoad.spuAddr = commseTbl[2] + 0x5020;
    ccSndCmd( 0x9310, (int)&dataLoad );
    ccSnd->SetLoadFlag( 1 );
    while ( 1 )
    {
        if ( sbuff[0] == dataLoad.bdSize )
        {
            break;
        }
        ccBreathThread( 1 );
    }
    ccSnd->loadFlag = 0;
    sndAddr.hdAddr = sqHDaddrTop;
    sndAddr.spuAddr = dataLoad.spuAddr;
    ccSndCmd( 0x9051, (int)&sndAddr );
    ccSndCmd( 0xa1, 0x2010 );
    ccSndCmd( 0x40, sqHDaddrTop + dataLoad.hdSize );
    ccSnd->sqNum = 1;
    if ( sqData->sqSize2 )
    {
        ccSndCmd( 0x9052, (int)&sndAddr );
        ccSndCmd( 0xa2, 0x2010 );
        ccSndCmd( 0x41, sqData->sqSize1 + ( sqHDaddrTop + dataLoad.hdSize ) );
        ccSnd->sqNum = 2;
    }
    if ( sqData->sqSize3 )
    {
        ccSndCmd( 0x9053, (int)&sndAddr );
        ccSndCmd( 0xa3, 0x2010 );
        ccSndCmd( 0x42, sqData->sqSize2 + ( sqData->sqSize1 + ( sqHDaddrTop + dataLoad.hdSize ) ) );
        ccSnd->sqNum = 3;
    }
    switch ( param )
    {
    case 3:
        if ( checkPartyMenberNum( 8 ) != -1 )
        {
            sq = sqVolTblField[11];
        }
        else
        {
            sq = sqVolTblField[worldman->GetFieldType()];
            sq += worldman->GetBG() * 3;
        }
        break;
    case 2:
        if ( saveData->crisis == 0 )
        {
            sq = sqVolTblTown[worldman->GetTownType()];
        }
        else
        {
            sq = sqVolTblTown[worldman->GetTownType() + 5];
        }
        break;
    case 4:
        sq = sqVolTblDungeon[worldman->GetDungeonType()];
        break;
    case 1:
        sq = sqVolTblDesktop[0];
        break;
    case 0:
        sq = sqVolTblToppage[0];
        break;
    case 5:
        sq = sqVolTblEvent[game->field];
        break;
    case 6:
        sq = sqVolTblStream[ccGetStreamCode()];
        break;
    case 7:
        sq = sqVolTblTitle[0];
        break;
    }
    for ( i = 0; i < 3; i++, sq++ )
    {
        ccSnd->sqtbl[i].midiPort = sq->midiPort;
        ccSnd->sqtbl[i].hdPort = sq->hdPort;
        ccSnd->sqtbl[i].vol = sq->vol;
    }
    for ( i = 1; i < 4; i++ )
    {
        if ( i == 2 && param == 3 )
        {
            hdSynPortVol[i] = 0;
        }
        else
        {
            hdSynPortVol[i] = ccSnd->sqtbl[i - 1].vol;
        }
    }
    ccPortVolSet( 0, hdSynPortVol[0] );
    ccPortVolSet( 1, hdSynPortVol[1] );
    ccPortVolSet( 2, hdSynPortVol[2] );
    ccPortVolSet( 3, hdSynPortVol[3] );
    for ( i = 0; i < 3; i++ )
    {
        sqStatus[i] = -1;
    }
    ccSnd->iopSQAddrOld = sqHDaddrTop;
    ccSnd->initAfterLoad();
    ccSnd->bgmChangeFlag = 0;
    ccSnd->bgmStopFlag = 0;
    ccSnd->sqLoadParam = param;
    return 0;
}

/*
================
ccSetCSL
================
*/
static int ccSetCSL()
{
    msinCtx.extmod = 0;
    msinCtx.callBack = 0;
    msinCtx.conf = 0;
    msinCtx.buffGrpNum = 2;
    msinCtx.buffGrp = msinBfGrp;
    msinBfGrp[ 0 ].buffNum = 0;
    msinBfGrp[ 0 ].buffCtx = 0;
    msinBfGrp[ 1 ].buffNum = 1;
    msinBfGrp[ 1 ].buffCtx = msinBfCtx;
    msinBfCtx[ 0 ].sema = 0;
    msinBfCtx[ 0 ].buff = msinBf;
    ( (int *)msinBf )[ 0 ] = 244;
    ( (int *)msinBf )[ 1 ] = 0;
    ( (int *)msinBf )[ 63 ] = 1;
    if ( sceMSIn_Init( &msinCtx ) != 0 )
    {
        return 1;
    }
    msinCtxPtr = &msinCtx;
    sceMSIn_PutMsg( &msinCtx, 0, 192 );
    return 0;
}

/*
================
ccSndSysWait
================
*/
void ccSndSysWait()
{
    while ( !ccSnd->standby )
    {
        ccBreathThread( 1 );
    }
}

/*
================
ccSoundRpc
================
*/
void ccSoundRpc( void *data )
{
    ccTscb *tsm;
    int i;

    tsm = (ccTscb *)data;
    tsm->name = "SND_RPC";
    tsm->mask |= 3;
    sqStFlag = 0;
    voiceStFlag = 0;
    while ( !ccSnd->standby )
    {
        tsm->Breath( 1 );
    }
    cmdOld = -1;
    sifFlag = 0;
    sifRpcFalse = 0;
    sceSifInitRpc( 0 );
    cmdNum = 0;
    while ( 1 )
    {
        tsm->Breath( 1 );
        for ( i = 0; i < 16; i++ )
        {
            cmdBuff[i] = -1;
        }
        cmdNum = 0;
        if ( sqStFlag )
        {
            sqStatusGet();
        }
        if ( voiceStFlag )
        {
            ccSndGetStatus();
        }
        if ( !ccSnd->bgmStopFlag && ccSnd->gameStart )
        {
            ccSnd->bgmChange();
            ccSnd->ccFade();
        }
        if ( !ccSnd->gameStart )
        {
            ccSnd->ccSceneFade();
        }
        if ( ccSnd->gateHackFlag )
        {
            ccSndGateHackCtrl();
        }
        if ( ccSnd->gameStart )
        {
            if ( game->area == 1 || game->area == 2 )
            {
                skillVoicePlay();
            }
        }
        if ( ccSnd->bgmWavFlag )
        {
            wavPlay();
        }
        evVoicePlay();
        ccSndChangeOption();
        ccSnd->sdCommand();
        if ( ccSnd->soundOffFlag )
        {
            ccSndCmd( 0x140, 0 );
            ccSnd->soundOffFlag = 0;
        }
    }
}

/*
================
sqStatusGet
================
*/
static void sqStatusGet()
{
    int sqPortStatus;
    int i;
    sqPortStatus = ccSndCmd3( 0x8090, 0 );
    for ( i = 0; i < 3; i++ )
    {
        if ( sqStatus[ i ] == 2 )
        {
            sqStatus[ i ] = 2;
        }
        else if ( sqStatus[ i ] != 1 )
        {
            if ( !( sqPortStatus & ( 1 << i ) ) && sqStatus[ i ] == 3 )
            {
                sqStatus[ i ] = 0;
            }
        }
        else
        {
            sqStatus[ i ] = 3;
        }
    }
}

/*
================
ccSound::initBeforeLoad
================
*/
void ccSound::initBeforeLoad()
{
    fade[ 1 ].fadeSw = 0;
    fade[ 0 ].fadeSw = 0;
    bgmStopFlag = 1;
    ccSnd->fade[ 0 ].fadeSw = 0;
    ccSnd->fade[ 1 ].fadeSw = 0;
    ccSnd->soundOffFlag = 1;
    tobjFlag = 0;
    sqReadyFlag = 0;
}

/*
================
ccSound::initAfterLoad
================
*/
void ccSound::initAfterLoad()
{
    int i;
    for ( i = 0; i < 8; i++ )
    {
        loopID[ i ] = -1;
    }
}

/*
================
rpcInit2
================
*/

static int rpcInit2()
{
    int i;
    sceSifInitRpc( 0 );
    do
    {
        if ( sceSifBindRpc( &gCd2.rpcd, 0x12347, 0 ) < 0 )
        {
            while ( 1 )
            {
            }
        }
        for ( i = 10000; i--; )
        {
        }
    } while ( gCd2.serve == 0 );
    return 1;
}

/*
================
ccSndCmd3
================
*/
int ccSndCmd3( int command, int data )
{
    int test;
    int waitCnt;
    int sifCheck;
    int mode;
    int rsize;

    rsize = 0;
    waitCnt = 0;
    if ( ccSnd->loadFlag != 0 )
    {
        return -1;
    }
    if ( ccSnd->rpcCmd3 == 1 )
    {
        return -1;
    }
    if ( sifFlag < 0 )
    {
        sifFlag = 0;
        return -1;
    }
    ccSnd->rpcCmd3 = 1;
    mode = 1;
    if ( command & 0x8000 )
    {
        rsize = 64;
    }
    if ( command == 0x80c0 )
    {
        rsize = 96;
    }
    if ( command & 0x1000 )
    {
        ccSndCallRpc2( command, mode, (void *)data, 64, sbuff2, rsize );
    }
    else
    {
        sbuff2[0] = data;
        test = ccSndCallRpc2( command, mode, sbuff2, 16, sbuff2, rsize );
    }
    cmdBuff[cmdNum] = command;
    cmdNum = cmdNum + 1;
    if ( cmdNum > 15 )
    {
        cmdNum = 0;
    }
    if ( test < 0 )
    {
        sifRpcFalse = 1;
        return -1;
    }
    while ( 1 )
    {
        sifFlag = -1;
        sifCheck = sceSifCheckStatRpc( &gCd2 );
        if ( sifCheck == 0 )
        {
            sifFlag = 0;
            break;
        }
        waitCnt++;
    }
    ccSnd->rpcCmd3 = 0;
    cmdOld = command;
    return sbuff2[0];
}

/*
================
ccSound::bgmChange
================
*/
void ccSound::bgmChange()
{
    if ( sqReadyFlag && battleField && sqNum >= 2 && pgRideFlag != 1 )
    {
        if ( bgmChangeFlag == 0 && game->inBattle != 0 )
        {
            ccSndCmd3( 0x130, 0 );
            bgmChangeFlag = 1;
            sqStatus[1] = 1;
            if ( playtype != 2 )
            {
                ccSqFade( 0, 0, 30, 3 );
            }
            ccSqFade( 1, 256, 30, 1 );
        }
        else if ( bgmChangeFlag == 1 && game->inBattle == 0 )
        {
            ccSndCmd3( 0x130, 0 );
            bgmChangeFlag = 0;
            sqStatus[0] = 1;
            ccSqFade( 1, 0, 30, 3 );
            if ( playtype != 2 )
            {
                ccSqFade( 0, 256, 30, 1 );
            }
        }
    }
}

/*
================
ccSndChangeData
================
*/
void ccSndChangeData( WaveData *wave, int oldNum )
{
    SQ_LOAD *sqData;
    SQTBL *sq;
    int i;
    unsigned int heapSize;
    int sqHDaddrTop;

    switch ( oldNum )
    {
    case -1:
        ccSnd->initBeforeLoad();
        while ( 1 )
        {
            ccBreathThread( 1 );
            if ( !ccSnd->soundOffFlag )
            {
                break;
            }
        }
        break;
    case 7:
    case 27:
    case 47:
        ccSqFade( 1, 0, 10, 3 );
        ccBreathThread( 10 );
        ccPortVolSet( 2, 0 );
        ccSqStop( 1 );
        break;
    default:
        ccSqFade( 0, 0, 10, 3 );
        ccBreathThread( 10 );
        ccPortVolSet( 1, 0 );
        ccSqStop( 0 );
        break;
    }
    ccSnd->sdRemote[3] = 4;
    ccSnd->sdData[3] = 0;
    switch ( wave->category )
    {
    case 3:
        sqData = sqDataField[wave->fieldType];
        sqData += wave->bgNum;
        break;
    case 4:
        sqData = &sqDataDungeon[wave->bgNum];
        break;
    case 2:
        sqData = &sqDataTown[wave->bgNum];
        break;
    case 6:
        sqData = &sqDataStream[wave->bgNum];
        break;
    case 1:
        sqData = &sqDataDesktop[wave->bgNum];
        break;
    case 7:
        sqData = &sqDataTitle[wave->bgNum];
        break;
    case 5:
        sqData = &sqDataEvent[wave->bgNum];
        break;
    default:
        return;
    }
    heapSize = sqData->hdSize + sqData->sqSize1 + sqData->sqSize2 + sqData->sqSize3;
    if ( ccSnd->iopSQAddrOld )
    {
        sceSifFreeIopHeap( (void *)ccSnd->iopSQAddrOld );
    }
    sqHDaddrTop = (int)sceSifAllocIopHeap( heapSize );
    if ( sqHDaddrTop < 0 )
    {
        return;
    }
    strcpy( dataLoad.fileName, "\\DATA\\SNDDATA.BIN;1" );
    dataLoad.iopAddr = sqHDaddrTop;
    dataLoad.ofs = sqData->ofs;
    dataLoad.hdSize = sqData->hdSize;
    dataLoad.sqSize = sqData->sqSize1 + sqData->sqSize2 + sqData->sqSize3;
    dataLoad.bdSize = sqData->bdSize;
    dataLoad.spuAddr = commseTbl[2] + 0x5020;
    ccSndCmd( 0x9310, (int)&dataLoad );
    ccSnd->SetLoadFlag( 1 );
    while ( 1 )
    {
        if ( sbuff[0] == dataLoad.bdSize )
        {
            break;
        }
        ccBreathThread( 1 );
    }
    ccSnd->sdRemote[4] = 5;
    ccSnd->sdData[4] = 0;
    ccSnd->loadFlag = 0;
    ccBreathThread( 1 );
    ccSndCmd( 0x140, 0 );
    sndAddr.hdAddr = sqHDaddrTop;
    sndAddr.spuAddr = dataLoad.spuAddr;
    ccSndCmd( 0x9051, (int)&sndAddr );
    ccSndCmd( 0xa1, 0x2010 );
    ccSndCmd( 0x40, sqHDaddrTop + dataLoad.hdSize );
    ccSnd->sqNum = 1;
    if ( sqData->sqSize2 )
    {
        ccSndCmd( 0x9052, (int)&sndAddr );
        ccSndCmd( 0xa2, 0x2010 );
        ccSndCmd( 0x41, sqData->sqSize1 + ( sqHDaddrTop + dataLoad.hdSize ) );
        ccSnd->sqNum = 2;
    }
    if ( sqData->sqSize3 )
    {
        ccSndCmd( 0x9053, (int)&sndAddr );
        ccSndCmd( 0xa3, 0x2010 );
        ccSndCmd( 0x42, sqData->sqSize2 + ( sqData->sqSize1 + ( sqHDaddrTop + dataLoad.hdSize ) ) );
        ccSnd->sqNum = 3;
    }
    ccBreathThread( 1 );
    ccPortVolSet( 0, hdSynPortVol[0] );
    switch ( wave->category )
    {
    case 3:
        sq = sqVolTblField[wave->fieldType];
        sq += wave->bgNum * 3;
        break;
    case 2:
        sq = sqVolTblTown[wave->bgNum];
        break;
    case 4:
        sq = sqVolTblDungeon[wave->bgNum];
        break;
    case 1:
        sq = sqVolTblDesktop[wave->bgNum];
        break;
    case 0:
        sq = sqVolTblToppage[0];
        break;
    case 5:
        sq = sqVolTblEvent[wave->bgNum];
        break;
    case 6:
        sq = sqVolTblStream[wave->bgNum];
        break;
    case 7:
        sq = sqVolTblTitle[0];
        break;
    }
    for ( i = 0; i < 3; i++, sq++ )
    {
        ccSnd->sqtbl[i].midiPort = sq->midiPort;
        ccSnd->sqtbl[i].hdPort = sq->hdPort;
        ccSnd->sqtbl[i].vol = sq->vol;
    }
    for ( i = 1; i < 4; i++ )
    {
        hdSynPortVol[i] = ccSnd->sqtbl[i - 1].vol;
    }
    ccBreathThread( 1 );
    ccPortVolSet( 1, hdSynPortVol[1] );
    ccPortVolSet( 2, hdSynPortVol[2] );
    ccPortVolSet( 3, hdSynPortVol[3] );
    for ( i = 0; i < 3; i++ )
    {
        sqStatus[i] = -1;
    }
    ccSnd->iopSQAddrOld = sqHDaddrTop;
    ccSnd->initAfterLoad();
    ccSnd->bgmChangeFlag = 0;
    ccSnd->bgmStopFlag = 0;
    ccSnd->sqLoadParam = 1;
    if ( oldNum != -1 )
    {
        switch ( wave->NO )
        {
        case 7:
        case 27:
        case 47:
            ccSqPlay( 1 );
            break;
        default:
            ccSqPlay( 0 );
            break;
        }
    }
}

/*
================
sewordCmd
================
*/
#ifdef NON_MATCHING // 00183d00 sewordCmd__Fii OPEN: 47 of 62 words, register/schedule: retail loads li t2,64 in the entry block before the rpc3called test (every later word shifts by one)
int sewordCmd( int command, int data )
{
    int rsize;

    if ( rpc3called != 0 )
    {
        rsize = sbuff3[ 0 ];
        return rsize;
    }
    if ( ( command & 0xfff0 ) == 0x8020 || ( command & 0xfff0 ) == 0x80e0 || ( command & 0xfff0 ) == 0x80f0 )
    {
        rpc3called = 1;
        ccSndCallRpc3( command, (void *)data, 64 );
    }
    else
    {
        sbuff3[ 0 ] = data;
        rpc3called = 1;
        ccSndCallRpc3( command, sbuff3, 16 );
    }
    rpc3called = 0;
    rsize = sbuff3[ 0 ];
    return rsize;
}
#endif

/*
================
sewordCmd2
================
*/
int sewordCmd2( int command, void *dataAdrs, int dataSize )
{
    int waitCnt = 0; // the debug info records it; nothing reads it
    int sifCheck;

    if ( rpc4called != 0 )
    {
        return sbuff4[ 0 ];
    }
    rpc4called = 1;
    ccSndCallRpc4( command, 1, dataAdrs, dataSize, sbuff4, 0 );
    do
    {
        sifCheck = sceSifCheckStatRpc( &gCd4 );
    } while ( sifCheck != 0 );
    rpc4called = 0;
    return sbuff4[ 0 ];
}

/*
================
sewordCmd2a
================
*/
int sewordCmd2a( int command, int data )
{
    sbuff4[ 0 ] = data;
    if ( rpc4called != 0 )
    {
        return sbuff4[ 0 ];
    }
    rpc4called = 1;
    ccSndCallRpc4( command, 0, sbuff4, 16, sbuff4, 64 );
    rpc4called = 0;
    return sbuff4[ 0 ];
}

/*
================
ccSound::strSeInit
================
*/
void ccSound::strSeInit( int code )
{
    int i;
    strsndtbl = strSndTbl[ code ];
    for ( i = 0; i < 4; i++ )
    {
        loopNum[ i ][ 0 ] = -1;
        loopNum[ i ][ 1 ] = -1;
    }
}

/*
================
ccSound::strSeEnd
================
*/
void ccSound::strSeEnd()
{
    int i;
    for ( i = 0; i < 4; i++ )
    {
        if ( loopNum[ i ][ 0 ] >= 0 )
        {
            ccSeOffLoop( loopNum[ i ][ 1 ], loopNum[ i ][ 0 ] );
            loopNum[ i ][ 0 ] = -1;
            loopNum[ i ][ 1 ] = -1;
        }
    }
}

/*
================
ccSndGetStatus
================
*/
#ifdef NON_MATCHING // 00184050 ccSndGetStatus__Fv OPEN: 71 of 79 words, control flow
void ccSndGetStatus()
{
    char *src;                               // invented: the byte-copy cursors have no debug-info locals
    char *dst;
    int i;

    ccSndCmd3( 0x80c0, 0 );
    src = (char *)sbuff2;
    dst = (char *)&mStatus;
    i = 24;
    do
    {
        dst[ 0 ] = src[ 0 ];
        dst[ 1 ] = src[ 1 ];
        src += 2;
        dst += 2;
    } while ( --i > 0 );
    src = (char *)sbuff2 + 48;
    dst = (char *)&mStatus + 48;
    i = 24;
    do
    {
        dst[ 0 ] = src[ 0 ];
        dst[ 1 ] = src[ 1 ];
        src += 2;
        dst += 2;
    } while ( --i > 0 );
    sSt = mStatus;
    src = (char *)&mStatus + 48;
    dst = (char *)&sSt + 48;
    i = 24;
    do
    {
        dst[ 0 ] = src[ 0 ];
        dst[ 1 ] = src[ 1 ];
        src += 2;
        dst += 2;
    } while ( --i > 0 );
}
#endif

// __sinit_sndSYS.CPP: the compiler's static initializer for this unit's globals


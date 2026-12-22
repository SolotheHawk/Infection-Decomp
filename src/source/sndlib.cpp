// sndlib.cpp -- TODO: one-line purpose

#include "source/sndlib.h"
#include "sdk/sce.h"
#include "source/town01.h"
#include "source/mother.h"
#include "source/stream.h"
#include "source/player.h"
#include "source/town01.h"
#include "system/system.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "system/font.h"
#include "source/sndSYS.h"
#include "source/sndtbl.h"
#include "source/camera.h"
#include "system/libccs.h"
#include "source/calc.h"
#include "source/evmng.h"
#include "source/seWavTbl.h"
#include "source/evWav1.h"
#include "source/evWav2.h"
#include <string.h>
#include "source/sdmng.h"
#include "source/world_man.h"
#include "source/mother.h"
#include "source/stream.h"
#include "source/player.h"
#include "source/town01.h"
#include "system/system.h"
#include "system/libccs2.h"
#include "source/common.h"
#include <math.h>

// the command ccBgmPlay and ccBgmStop leave for the sound thread
static int bgmWavCmd;
// the voice the sound thread reads next, and its file
static VOICE_DATA *vdRequest;
static int voiceFile;
// the sound of the loop tobjSeLoopStart began
static int looptest;
// each party member's skill calls: the table and the file they are in
static VOICE_DATA *voiceData[18] = {
    voiceKiteTbl,
    voiceMiaTbl,
    voiceOrkaTbl,
    voiceMerlawTbl,
    voiceSunaTbl,
    voiceUsagiTbl,
    voiceValTbl,
    voiceGettyouTbl,
    voicePiroTbl,
    voiceWaizTbl,
    voiceElkuTbl,
    voiceNatumeTbl,
    voiceReichelTbl,
    voiceGaruTbl,
    voiceRyoukoTbl,
    voiceBlackTbl,
    voiceMistTbl,
    voiceHerubaTbl,
};
static VOICE_DATA *voiceDataE[18] = {
    voiceKiteTblE,
    voiceMiaTblE,
    voiceOrkaTblE,
    voiceMerlawTblE,
    voiceSunaTblE,
    voiceUsagiTblE,
    voiceValTblE,
    voiceGettyouTblE,
    voicePiroTblE,
    voiceWaizTblE,
    voiceElkuTblE,
    voiceNatumeTblE,
    voiceReichelTblE,
    voiceGaruTblE,
    voiceRyoukoTblE,
    voiceBlackTblE,
    voiceMistTblE,
    voiceHerubaTblE,
};
static char *spcVoiceData[19] = {
    "cdrom0:\\VOICE\\SPC00.BIN",
    "cdrom0:\\VOICE\\SPC01.BIN",
    "cdrom0:\\VOICE\\SPC02.BIN",
    "cdrom0:\\VOICE\\SPC03.BIN",
    "cdrom0:\\VOICE\\SPC04.BIN",
    "cdrom0:\\VOICE\\SPC05.BIN",
    "cdrom0:\\VOICE\\SPC06.BIN",
    "cdrom0:\\VOICE\\SPC07.BIN",
    "cdrom0:\\VOICE\\SPC08.BIN",
    "cdrom0:\\VOICE\\SPC09.BIN",
    "cdrom0:\\VOICE\\SPC10.BIN",
    "cdrom0:\\VOICE\\SPC11.BIN",
    "cdrom0:\\VOICE\\SPC12.BIN",
    "cdrom0:\\VOICE\\SPC13.BIN",
    "cdrom0:\\VOICE\\SPC14.BIN",
    "cdrom0:\\VOICE\\SPC15.BIN",
    "cdrom0:\\VOICE\\SPC16.BIN",
    "cdrom0:\\VOICE\\SPC17.BIN",
    0
};
static char *spcVoiceDataE[19] = {
    "cdrom0:\\VOICE_E\\SPC00_E.BIN",
    "cdrom0:\\VOICE_E\\SPC01_E.BIN",
    "cdrom0:\\VOICE_E\\SPC02_E.BIN",
    "cdrom0:\\VOICE_E\\SPC03_E.BIN",
    "cdrom0:\\VOICE_E\\SPC04_E.BIN",
    "cdrom0:\\VOICE_E\\SPC05_E.BIN",
    "cdrom0:\\VOICE_E\\SPC06_E.BIN",
    "cdrom0:\\VOICE_E\\SPC07_E.BIN",
    "cdrom0:\\VOICE_E\\SPC08_E.BIN",
    "cdrom0:\\VOICE_E\\SPC09_E.BIN",
    "cdrom0:\\VOICE_E\\SPC10_E.BIN",
    "cdrom0:\\VOICE_E\\SPC11_E.BIN",
    "cdrom0:\\VOICE_E\\SPC12_E.BIN",
    "cdrom0:\\VOICE_E\\SPC13_E.BIN",
    "cdrom0:\\VOICE_E\\SPC14_E.BIN",
    "cdrom0:\\VOICE_E\\SPC15_E.BIN",
    "cdrom0:\\VOICE_E\\SPC16_E.BIN",
    "cdrom0:\\VOICE_E\\SPC17_E.BIN",
    0
};
// the volume of the sequence-less background stream: parameter and volumes
// (left in the high half, right in the low)
static int bgmParam[2][2] = {
    { 2, 0x7fff7fff },
    { 0, 0x7fff7fff }
};
static char *evVoiceFile[20] = {
    "cdrom0:\\VOICE\\PGUSO.BIN",
    "cdrom0:\\VOICE\\FOUNTAIN.BIN",
    "cdrom0:\\VOICE\\PARTY.BIN",
    "cdrom0:\\VOICE\\SPCTALK.BIN",
    "cdrom0:\\VOICE\\PRESENT.BIN",
    "cdrom0:\\VOICE\\INU.BIN",
    "cdrom0:\\VOICE\\EVVOL1.BIN",
    "cdrom0:\\VOICE\\EVVOL1S.BIN",
    "cdrom0:\\VOICE\\EVVOL1P.BIN",
    "cdrom0:\\VOICE\\EVVOL2.BIN",
    "cdrom0:\\VOICE\\EVVOL2S.BIN",
    "cdrom0:\\VOICE\\EVVOL2P.BIN",
    "cdrom0:\\VOICE\\EVVOL3.BIN",
    "cdrom0:\\VOICE\\EVVOL3S.BIN",
    "cdrom0:\\VOICE\\EVVOL3P.BIN",
    "cdrom0:\\VOICE\\EVVOL4.BIN",
    "cdrom0:\\VOICE\\EVVOL4S.BIN",
    "cdrom0:\\VOICE\\EVVOL4P.BIN",
    "cdrom0:\\VOICE\\FOOD.BIN",
    "cdrom0:\\VOICE\\BOSSTALK.BIN",
};
static char *evVoiceFileE[20] = {
    "cdrom0:\\VOICE_E\\PGUSO_E.BIN",
    "cdrom0:\\VOICE_E\\FOUNT_E.BIN",
    "cdrom0:\\VOICE_E\\PARTY_E.BIN",
    "cdrom0:\\VOICE_E\\SPCTALKE.BIN",
    "cdrom0:\\VOICE_E\\PRESENTE.BIN",
    "cdrom0:\\VOICE_E\\INU_E.BIN",
    "cdrom0:\\VOICE_E\\EVVOL1_E.BIN",
    "cdrom0:\\VOICE_E\\EVVOL1SE.BIN",
    "cdrom0:\\VOICE_E\\EVVOL1P.BIN",
    "cdrom0:\\VOICE_E\\EVVOL2.BIN",
    "cdrom0:\\VOICE_E\\EVVOL2S.BIN",
    "cdrom0:\\VOICE_E\\EVVOL2P.BIN",
    "cdrom0:\\VOICE_E\\EVVOL3.BIN",
    "cdrom0:\\VOICE_E\\EVVOL3S.BIN",
    "cdrom0:\\VOICE_E\\EVVOL3P.BIN",
    "cdrom0:\\VOICE_E\\EVVOL4.BIN",
    "cdrom0:\\VOICE_E\\EVVOL4S.BIN",
    "cdrom0:\\VOICE_E\\EVVOL4P.BIN",
    "cdrom0:\\VOICE_E\\FOOD_E.BIN",
    "cdrom0:\\VOICE_E\\BOSSTALK.BIN",
};
// the request the sound processor reads
static VOICE_BANK vBank;

static void ccSndStreamBGM( int );
static int calcVel( float *pos, SETBL *se );
static int calcPan( float *pos );
static int seHitAttr( int hitAttr );

/*
================
ccSetMainVol
================
*/
void ccSetMainVol( int vol )
{
    int mainVol;
    int volume;

    mainVol = ccSnd->mainVol;
    if ( mainVol != vol )
    {
        volume = vol * 0x3fff >> 8;
        ccSnd->mainVol = vol;
        ccSnd->sdRemote[0] = 1;
        ccSnd->sdData[0] = volume;
    }
}

/*
================
ccSetBgmVol
================
*/
void ccSetBgmVol( int vol )
{
    int volume;

    volume = vol;
    if ( vol < 0 )
    {
        volume = 0;
    }
    if ( vol > 256 )
    {
        volume = 256;
    }
    if ( vol != ccSnd->GetBgmVol() )
    {
        ccSnd->bgmVol = volume;
        ccSnd->changeBgmVol = 1;
    }
}

/*
================
ccSetSeVol
================
*/
void ccSetSeVol( int vol )
{
    int volume;

    volume = vol;
    if ( vol < 0 )
    {
        volume = 0;
    }
    if ( vol > 256 )
    {
        volume = 256;
    }
    if ( vol != ccSnd->GetSeVol() )
    {
        ccSnd->seVol = volume;
        ccSnd->changeSeVol = 1;
    }
}

/*
================
ccSetInputVol
================
*/
void ccSetInputVol( int vol )
{
    sceSdRemote( 1, 0x8010, 0xf80, vol );
    sceSdRemote( 1, 0x8010, 0x1080, vol );
}

/*
================
ccSetOutputMode
================
*/
void ccSetOutputMode( int mode )
{
    if ( mode != ccSnd->outputMode )
    {
        // 0 or 1
        if ( (unsigned int)mode < 2 )
        {
            ccSnd->outputMode = mode;
            ccSnd->sdRemote[2] = 3;
            ccSnd->sdData[2] = mode;
        }
    }
}

/*
================
ccSndChangeOption
================
*/
void ccSndChangeOption()
{
    if ( ccSnd->changeBgmVol )
    {
        if ( game->status == 5 )
        {
            switch ( game->area )
            {
            case 0:
                if ( ccSnd->stageParam == 3 )
                {
                    if ( ccSnd->free[0] == 0 )
                    {
                        ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
                        ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
                    }
                    else
                    {
                        ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                        ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
                    }
                }
                else
                {
                    ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
                    ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                    ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
                }
                break;

            case 1:
            case 2:
                if ( ccSnd->stageParam == 2 )
                {
                    if ( ccSnd->free[1] != 1 )
                    {
                        ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                    }
                    else
                    {
                        ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
                        ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                    }
                }
                else
                {
                    switch ( ccSnd->playtype )
                    {
                    case 1:
                    case 2:
                        ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
                        ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                        ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
                        break;

                    default:
                        ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
                        ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                        ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
                        break;
                    }
                }
                break;

            default:
                ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
                ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
                ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
                break;
            }
        }
        else
        {
            ccPortVolSet( 1, ccSnd->sqtbl[0].vol );
            ccPortVolSet( 2, ccSnd->sqtbl[1].vol );
            ccPortVolSet( 3, ccSnd->sqtbl[2].vol );
        }
        ccSnd->changeBgmVol = 0;
    }
    if ( ccSnd->changeSeVol )
    {
        ccPortVolSet( 0, 256 );
        ccSnd->changeSeVol = 0;
    }
}

/*
================
ccSqPlay
================
*/
void ccSqPlay( int sqId )
{
    int midiport;
    int hdport;

    if ( sqId < ccSnd->sqNum )
    {
        if ( sqStatus[sqId] == 1 || sqStatus[sqId] == 3 )
        {
            return;
        }
        hdport = ccSnd->sqtbl[sqId].hdPort;
        midiport = ccSnd->sqtbl[sqId].midiPort;
        hdSynPortVol[hdport] = ccSnd->sqtbl[sqId].vol;
        ccPortVolSet( hdport, hdSynPortVol[hdport] );
        ccSndCmd3( midiport + 272, 0 );
        sqStatus[sqId] = 1;
    }
}

/*
================
ccSqPlayVol
================
*/
void ccSqPlayVol( int sqId, unsigned short vol )
{
    int midiport;
    int hdport;

    // the early return keeps -inline auto from expanding it, as retail does
    if ( sqId >= ccSnd->sqNum )
    {
        return;
    }
    if ( sqStatus[sqId] == 1 || sqStatus[sqId] == 3 )
    {
        return;
    }
    hdport = ccSnd->sqtbl[sqId].hdPort;
    midiport = ccSnd->sqtbl[sqId].midiPort;
    if ( vol < 0 )
    {
        vol = 0;
    }
    if ( vol > ccSnd->sqtbl[sqId].vol )
    {
        vol = ccSnd->sqtbl[sqId].vol;
    }
    hdSynPortVol[hdport] = vol;
    ccPortVolSet( hdport, hdSynPortVol[hdport] );
    ccSndCmd3( midiport + 272, 0 );
    sqStatus[sqId] = 1;
}

/*
================
ccSqStop
================
*/
void ccSqStop( int sqId )
{
    int midiport;

    if ( sqId < ccSnd->sqNum )
    {
        midiport = ccSnd->sqtbl[sqId].midiPort;
        if ( sqStatus[sqId] == 1 || sqStatus[sqId] == 3 )
        {
            ccSndCmd3( midiport + 32, 0 );
            ccSnd->fade[midiport].fadeSw = 0;
            sqStatus[sqId] = 0;
        }
    }
}

/*
================
ccSqFade
================
*/
void ccSqFade( int sqId, unsigned short per, int t, unsigned char sw )
{
    int hdport;
    int midiport;
    int nowVol;
    int endVol;

    if ( sqId < ccSnd->sqNum )
    {
        hdport = ccSnd->sqtbl[sqId].hdPort;
        midiport = ccSnd->sqtbl[sqId].midiPort;
        ccSnd->fade[midiport].fadeSw = sw;
        ccSnd->fade[midiport].time = t;
        nowVol = hdSynPortVol[hdport] << 8;
        endVol = ( ccSnd->sqtbl[sqId].vol * per ) & 0x1ff00;
        ccSnd->fade[midiport].rate = ( nowVol - endVol ) / t;
        ccSnd->fade[midiport].volume = nowVol;
        ccSnd->fade[midiport].endVol = endVol >> 8;
    }
}

/*
================
ccSeOn
================
*/
#ifdef NON_MATCHING // 00179c10 ccSeOn__Fi MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the casts stand in for it
void ccSeOn( int code )
{
    SETBL *se;

    se = &seData[code];
    if ( sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                          (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 ) )
    {
        return;
    }
    sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                    (unsigned char)( se->ch | 0x90 ) | ( se->note & 0x7f ) << 8 | ( se->velocity & 0x7f ) << 16 );
}
#endif

/*
================
ccSeOnNote
================
*/
#ifdef NON_MATCHING // 00179cb0 ccSeOnNote__Fic MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the casts stand in for it
void ccSeOnNote( int code, char note )
{
    SETBL *se;

    if ( note < 0 )
    {
        note = 0;
    }
    if ( note > 127 )
    {
        note = 127;
    }
    se = &seData[code];
    if ( sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                          (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 ) )
    {
        return;
    }
    sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                    (unsigned char)( se->ch | 0x90 ) | ( note & 0x7f ) << 8 | ( se->velocity & 0x7f ) << 16 );
}
#endif

/*
================
ccSeOn3D
================
*/
#ifdef NON_MATCHING // 00179d90 ccSeOn3D__FiPf MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the cast stands in for it
void ccSeOn3D( int code, float *pos )
{
    SETBL *se;
    sceMSInHsMsg hsMsg;
    int velocity;
    int panpot;
    unsigned short cdeg;

    se = &seData[code];
    velocity = calcVel( pos, se );
    if ( velocity > se->velocity )
    {
        velocity = se->velocity;
    }
    ccSnd->testVelocity = velocity;
    if ( velocity >= 0 )
    {
        panpot = calcPan( pos );
        cdeg = panpot & 0xffff;
        sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                        (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 );
        hsMsg.d[0] = 0xf9;
        hsMsg.d[1] = 1;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = panpot >> 16;
        hsMsg.d[4] = 0;
        sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
        if ( cdeg > 16384 && cdeg < 0xc000 )
        {
            hsMsg.d[0] = 0xf9;
            hsMsg.d[1] = 2;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = 120;
            hsMsg.d[4] = 63;
            sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
        }
        hsMsg.d[0] = 0xfd;
        hsMsg.d[1] = 16;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = se->note;
        hsMsg.d[4] = 0;
        hsMsg.d[5] = velocity;
        hsMsg.d[6] = 0;
        sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    }
}
#endif

/*
================
ccSeOn3DNote
================
*/
#ifdef NON_MATCHING // 00179f50 ccSeOn3DNote__FiPfc MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the cast stands in for it
void ccSeOn3DNote( int code, float *pos, char note )
{
    SETBL *se;
    sceMSInHsMsg hsMsg;
    int velocity;
    int panpot;
    unsigned short cdeg;

    se = &seData[code];
    if ( note < 0 || note > 127 )
    {
        return;
    }
    velocity = calcVel( pos, se );
    if ( velocity > se->velocity )
    {
        velocity = se->velocity;
    }
    if ( velocity >= 0 )
    {
        panpot = calcPan( pos );
        cdeg = panpot & 0xffff;
        sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                        (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 );
        hsMsg.d[0] = 0xf9;
        hsMsg.d[1] = 1;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = panpot >> 16;
        hsMsg.d[4] = 0;
        sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
        if ( cdeg > 16384 && cdeg < 0xc000 )
        {
            hsMsg.d[0] = 0xf9;
            hsMsg.d[1] = 2;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = 120;
            hsMsg.d[4] = 63;
            sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
        }
        hsMsg.d[0] = 0xfd;
        hsMsg.d[1] = 16;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = note;
        hsMsg.d[4] = 0;
        hsMsg.d[5] = velocity;
        hsMsg.d[6] = 0;
        sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    }
}
#endif

/*
================
ccSeOn3DLoop
================
*/
#ifdef NON_MATCHING // 0017a140 ccSeOn3DLoop__FiPf MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the cast stands in for it
int ccSeOn3DLoop( int code, float *pos )
{
    SETBL *se;
    sceMSInHsMsg hsMsg;
    int velocity;
    int panpot;
    unsigned short cdeg;
    int id;
    int i;

    se = &seData[code];
    velocity = calcVel( pos, se );
    if ( velocity == -1 )
    {
        return -1;
    }
    panpot = calcPan( pos );
    cdeg = panpot & 0xffff;
    for ( i = 0; i < 8; i++ )
    {
        if ( ccSnd->loopID[i] == -1 )
        {
            ccSnd->loopID[i] = i;
            id = i;
            break;
        }
        if ( i == 7 )
        {
            return -1;
        }
    }
    sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                    (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 );
    hsMsg.d[0] = 0xf9;
    hsMsg.d[1] = 1;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = panpot >> 16;
    hsMsg.d[4] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    if ( cdeg > 16384 && cdeg < 0xc000 )
    {
        hsMsg.d[0] = 0xf9;
        hsMsg.d[1] = 2;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = 120;
        hsMsg.d[4] = 63;
        sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    }
    hsMsg.d[0] = 0xfd;
    hsMsg.d[1] = 16;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = id;
    hsMsg.d[5] = velocity;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    return id;
}
#endif

/*
================
calcVel
================
*/
static int calcVel( float *pos, SETBL *se )
{
    float cpos[4];
    float dist;
    float x;
    float y;
    float z;
    int velocity;
    float per;
    float decay;

    // retail tests the pointer as a signed word (bgtz)
    if ( (int)activeCamPtr <= 0 )
    {
        return 127;
    }
    sceVu0CopyVector( cpos, activeCamPtr->pos );
    x = pos[0] - cpos[0];
    y = pos[1] - cpos[1];
    z = pos[2] - cpos[2];
    dist = sqrtf( x * x + y * y + z * z );
    decay = 5500.0f * se->decay / 256.0f;
    dist = decay - dist;
    if ( dist < 0.0f )
    {
        dist = 0.0f;
    }
    per = dist / 10.0f;
    velocity = se->velocity * per / 100.0f;
    if ( velocity <= 0 )
    {
        velocity = -1;
    }
    else if ( velocity > 127 )
    {
        velocity = 127;
    }
    return velocity;
}

/*
================
calcPan
================
*/
static int calcPan( float *pos )
{
    float cpos[4];
    float viewPos[4];
    float deg;
    short deg2;
    float x;
    float y;
    float z;
    unsigned short cdeg;
    float degCam;
    short degCam2;
    float pandeg;
    int panpot;
    int param;

    // retail tests the pointer as a signed word (bgtz)
    if ( (int)activeCamPtr <= 0 )
    {
        return 0x3f0000;
    }
    sceVu0CopyVector( cpos, activeCamPtr->pos );
    sceVu0CopyVector( viewPos, activeCamPtr->view );
    y = pos[1] - cpos[1];
    x = pos[0] - cpos[0];
    deg = atan2f( y, x );
    if ( deg == 0.0f && checkCameraType() == 1 )
    {
        return 0x3f0000;
    }
    deg2 = RAD2DEG( deg );
    x = viewPos[0] - cpos[0];
    y = viewPos[1] - cpos[1];
    degCam = atan2f( y, x );
    degCam2 = RAD2DEG( degCam );
    cdeg = deg2 - degCam2;
    pandeg = DEG2RAD( cdeg );
    panpot = 63.0f - 63.0f * sinf( pandeg );
    param = ( panpot << 16 ) + cdeg;
    return param;
}

/*
================
ccSeOffLoop
================
*/
void ccSeOffLoop( int code, int id )
{
    SETBL *se;
    sceMSInHsMsg hsMsg;

    se = &seData[code];
    hsMsg.d[0] = 0xfd;
    hsMsg.d[1] = 0x10;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = id;
    hsMsg.d[5] = 0;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    ccSnd->loopID[id] = -1;
}

/*
================
ccSeOnPCStep
================
*/
void ccSeOnPCStep( ccChar *pc )
{
    float pos[4];
    ccCharBaseParam *bp;
    int name;
    int type;
    int area;
    int hitAttr;
    int code;
    char note;

    hitAttr = pc->hitAttribute;
    sceVu0CopyVector( pos, pc->pos );
    bp = pc->GetBaseParam();
    name = bp->id;
    code = seHitAttr( hitAttr );
    if ( code == 202 )
    {
        note = 67;
        ccSeOn3DNote( code, pos, note );
    }
    else
    {
        switch ( name )
        {
        case 0:
            note = 60;
            break;

        case 1:
            note = 62;
            break;

        case 2:
        case 8:
        case 3:
            note = 58;
            break;

        case 6:
            note = 64;
            break;

        case 10:
            note = 61;
            break;

        case 15:
            note = 63;
            break;

        default:
            note = 61;
            break;
        }
        ccSeOn3DNote( code, pos, note );
    }
}

/*
================
seHitAttr
================
*/
static int seHitAttr( int hitAttr )
{
    int code;

    switch ( hitAttr & 0xf0f0f0 )
    {
    case 0xc000:
        code = 21;
        break;

    case 0x606060:
        code = 22;
        break;

    case 0x505050:
        code = 23;
        break;

    case 0x404040:
        code = 23;
        break;

    case 0xe0e0e0:
        code = 28;
        break;

    case 0xd0d0d0:
        code = 22;
        break;

    case 0xc0c0c0:
        code = 28;
        break;

    case 0x70c0e0:
        code = 25;
        break;

    case 0x60b0d0:
        code = 26;
        break;

    case 0x4080:
    case 0x6040:
    case 0x5030:
        code = 24;
        break;

    case 0x3060:
        code = 24;
        break;

    case 0x2040:
        code = 24;
        break;

    case 0x90b0c0:
        code = 27;
        break;

    case 0x20f0:
        code = 24;
        break;

    case 0x405060:
        code = 24;
        break;

    case 0x304050:
        code = 24;
        break;

    case 0xc0d000:
        code = 55;
        break;

    case 0xb06010:
        code = 49;
        break;

    case 0x8080f0:
        code = 50;
        break;

    default:
        code = 202;
        break;
    }
    return code;
}

/*
================
ccSeSetParamSPC
================
*/
void ccSeSetParamSPC( unsigned int param, ccChar *ch )
{
    float pos[4];
    ccCharBaseParam *bp;
    SE_NT *setbl;

    bp = ch->GetBaseParam();
    sceVu0CopyVector( pos, ch->pos );
    setbl = spcSeTbl[bp->id];
    if ( setbl )
    {
        setbl += param;
        if ( setbl->code >= 0 )
        {
            if ( !param )
            {
                ccSeOnPCStep( ch );
            }
            else if ( setbl->note )
            {
                ccSeOn3DNote( setbl->code, pos, setbl->note );
            }
            else
            {
                ccSeOn3D( setbl->code, pos );
            }
        }
    }
}

// invented name: a party member's footstep; ccSeSetParamInu has it too, at
// the same steps
static inline void ccSeStepPC( ccChar *ch, int ccstype )
{
    float pos[4];
    int hitAttr;
    int code;
    char note;

    hitAttr = ch->hitAttribute;
    sceVu0CopyVector( pos, ch->pos );
    code = seHitAttr( hitAttr );
    if ( code == 202 )
    {
        note = 67;
        ccSeOn3DNote( code, pos, note );
    }
    else
    {
        switch ( ccstype )
        {
        case 0:
            note = 60;
            break;

        case 1:
            note = 65;
            break;

        case 2:
            note = 58;
            break;

        default:
            note = 61;
            break;
        }
        ccSeOn3DNote( code, pos, note );
    }
}

/*
================
ccSeSetParamPC
================
*/
void ccSeSetParamPC( unsigned int param, ccChar *ch, int ccstype )
{
    ccCharBaseParam *bp;

    bp = ch->GetBaseParam();    // the debug info records it; nothing reads it
    if ( param == 0 )
    {
        ccSeStepPC( ch, ccstype );
    }
}

/*
================
ccSeSetParamEnemy
================
*/
void ccSeSetParamEnemy( unsigned int param, ccChar *ch, int category )
{
    float pos[4];
    ccCharBaseParam *bp;
    SE_NT *setbl;

    sceVu0CopyVector( pos, ch->pos );
    bp = ch->GetBaseParam();
    setbl = enemySeTbl[category];
    if ( setbl )
    {
        setbl += param;
        if ( setbl->code >= 0 )
        {
            if ( setbl->note )
            {
                ccSeOn3DNote( setbl->code, pos, setbl->note );
            }
            else
            {
                ccSeOn3D( setbl->code, pos );
            }
        }
    }
}

/*
================
ccSeSetParamInu
================
*/
void ccSeSetParamInu( unsigned int param, ccChar *ch )
{
    float pos[4];
    ccCharBaseParam *bp;
    SE_NT *setbl;

    sceVu0CopyVector( pos, ch->pos );
    bp = ch->GetBaseParam();    // the debug info records it; nothing reads it
    setbl = &inuSeData[param];
    if ( setbl->code >= 0 )
    {
        if ( param < 2 )
        {
            ccSeStepPC( ch, 0 );
            return;
        }
        if ( setbl->note )
        {
            ccSeOn3DNote( setbl->code, pos, setbl->note );
        }
        else
        {
            ccSeOn3D( setbl->code, pos );
        }
    }
}

/*
================
ccPortVolSet
================
*/
void ccPortVolSet( int port, unsigned short vol )
{
    int volume;
    int portParam;

    portParam = port + 176;
    switch ( port )
    {
    case 0:
        volume = ccSnd->seVol * 256 >> 8;
        break;

    case 1:
    case 2:
    case 3:
        volume = vol * ccSnd->GetBgmVol() >> 8;
        break;
    }
    hdSynPortVol[port] = volume;
    ccSndCmd( portParam, volume );
}

/*
================
ccAllSoundOff
================
*/
void ccAllSoundOff()
{
    if ( ccSnd->stageParam != 2 )
    {
        ccSnd->fade[0].fadeSw = 0;
        ccSnd->fade[1].fadeSw = 0;
        ccSnd->soundOffFlag = 1;
        ccEvVoiceStop();
    }
}

/*
================
ccSoundFadeOut
================
*/
void ccSoundFadeOut()
{
    ccSqFade( 0, 0, 8, 3 );
    ccSqFade( 1, 0, 8, 3 );
    ccSqFade( 2, 0, 8, 3 );
}

/*
================
ccSndBgmCtrl
================
*/
#ifdef NON_MATCHING // 0017b020 ccSndBgmCtrl__Fv OPEN: 40 of 677 words, register/schedule: registers ignored it is exact; retail keeps a0 reserved through the town and playtype cases and colors the expanded sequence volume first
void ccSndBgmCtrl()
{
    switch ( ccSnd->sqLoadParam )
    {
    case 2:
        switch ( worldman->GetTownType() )
        {
        case 0:
            ccSnd->stageParam = 1;
            ccSnd->waterFlag = 0;
            if ( saveData->crisis == 1 )
            {
                ccSqPlay( 2 );
            }
            break;

        case 2:
            if ( saveData->crisis == 1 )
            {
                ccSqPlay( 2 );
            }
            break;

        case 1:
        case 3:
            ccSqPlay( 2 );
            break;

        case 4:
            break;
        }
        ccSqPlay( 0 );
        break;

    case 4:
        if ( !game->CheckSceneReplace() )
        {
            return;
        }
    case 3:
    case 5:
        if ( ccSnd->staffRollFlag == 1 )
        {
            ccSnd->staffRollFlag = 0;
            break;
        }
        switch ( ccSnd->playtype )
        {
        case 0:
            ccSqPlay( 0 );
            break;

        case 1:
            ccSqPlay( 0 );
            ccSqPlay( 2 );
            break;

        case 2:
            ccSqPlay( 2 );
            break;

        case 3:
            break;
        }
        break;

    case 1:
        if ( ccSnd->staffRollFlag == 1 )
        {
            ccSnd->staffRollFlag = 0;
            break;
        }
        switch ( saveData->dtBgm )
        {
        case 7:
        case 27:
            ccSqPlay( 1 );
            break;

        default:
            ccSqPlay( 0 );
            break;
        }
        break;

    case 0:
    default:
        ccSqPlay( 0 );
        break;

    case 6:
    case 7:
        break;
    }
    ccSnd->sqReadyFlag = 1;
}
#endif

/*
================
waterTest
================
*/
#ifdef NON_MATCHING // 0017bac0 waterTest__Fv MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the cast stands in for it
void waterTest()
{
    SETBL *se;
    sceMSInHsMsg hsMsg;
    float pos1[4];
    float pos2[4];
    float dist;
    int velocity;
    unsigned short vol;
    int i;
    int id;
    float per;
    float decay;
    float xpos;
    int areaFlag;
    ROOTTOWN01 *rt;

    areaFlag = 0;
    rt = (ROOTTOWN01 *)worldman->roottown;
    if ( rt && worldman->GetTownType() == 0 && (int)activeCamPtr > 0 )
    {
        pos1[0] = 0.0f;
        pos1[1] = 0.0f;
        pos1[2] = 0.0f;
        pos1[2] = 1.0f;    // retail stores this element twice
        sceVu0CopyVector( pos2, activeCamPtr->pos );
        xpos = pos2[0];
        pos2[0] = 0.0f;
        pos2[2] = 0.0f;
        se = &seData[42];
        decay = 3000.0f * se->decay / 256.0f;
        dist = ccGetDist( pos1, pos2 );
        if ( dist < 1700.0f )
        {
            dist = 0.0f;
            areaFlag = 1;
        }
        else
        {
            dist = dist - 1700.0f;
        }
        dist = decay - dist;
        if ( dist < 0.0f )
        {
            dist = 0.0f;
        }
        per = dist / 10.0f;
        velocity = se->velocity * per / 100.0f;
        if ( velocity <= 0 )
        {
            velocity = 0;
        }
        if ( velocity > 127 )
        {
            velocity = 127;
        }
        if ( xpos < -3000.0f && !areaFlag && velocity < 48 )
        {
            velocity = 48;
        }
        if ( pos2[1] < -6300.0f && xpos < 0.0f && !areaFlag )
        {
            velocity = 48;
        }
        if ( velocity > se->velocity )
        {
            velocity = se->velocity;
        }
        vol = velocity;
        if ( !ccSnd->waterFlag )
        {
            for ( i = 0; i < 8; i++ )
            {
                if ( ccSnd->loopID[i] == -1 )
                {
                    ccSnd->loopID[i] = i;
                    id = i;
                    break;
                }
                if ( i == 7 )
                {
                    return;
                }
            }
            sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                            (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 );
            hsMsg.d[0] = 0xfd;
            hsMsg.d[1] = 16;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = id;
            hsMsg.d[5] = 127;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
            hsMsg.d[0] = 0xfd;
            hsMsg.d[1] = 0;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = id;
            hsMsg.d[5] = 0;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
            ccSnd->waterFlag = 1;
            looptest = id;
        }
        else
        {
            se = &seData[42];    // retail loads the address again here
            hsMsg.d[0] = 0xfd;
            hsMsg.d[1] = 1;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = looptest;
            hsMsg.d[5] = 60;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
            hsMsg.d[0] = 0xfd;
            hsMsg.d[1] = 0;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = looptest;
            hsMsg.d[5] = vol;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
        }
    }
}
#endif

/*
================
tobjSeLoopStart
================
*/
#ifdef NON_MATCHING // 0017bf20 tobjSeLoopStart__FPf MATCH-PENDING: R1, sceMSIn_PutMsg in sdk/libmsin.h must be declared ( ctx, int port, unsigned int msg ); the cast stands in for it
void tobjSeLoopStart( float *pos )
{
    SETBL *se;
    sceMSInHsMsg hsMsg;
    int id;
    int i;

    if ( ccSnd->tobjFlag )
    {
        return;
    }
    se = &seData[44];
    for ( i = 0; i < 8; i++ )
    {
        if ( ccSnd->loopID[i] == -1 )
        {
            ccSnd->loopID[i] = i;
            id = i;
            break;
        }
        if ( i == 7 )
        {
            return;
        }
    }
    sceMSIn_PutMsg( msinCtxPtr, (void *)se->port,
                    (unsigned char)( se->ch | 0xc0 ) | ( se->progNo & 0x7f ) << 8 );
    hsMsg.d[0] = 0xfd;
    hsMsg.d[1] = 16;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = id;
    hsMsg.d[5] = 127;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    hsMsg.d[0] = 0xfd;
    hsMsg.d[1] = 0;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = id;
    hsMsg.d[5] = 0;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    looptest = id;
    if ( id > -1 )
    {
        ccSnd->tobjFlag = 1;
    }
}
#endif

/*
================
tobjSeLoop
================
*/
void tobjSeLoop( float *pos, float alpha )
{
    float cpos[4];
    sceMSInHsMsg hsMsg;
    float dist;
    float x;
    float y;
    float z;
    int velocity;
    float per;
    float decay;
    SETBL *se;
    int panpot;
    unsigned short cdeg;

    if ( !ccSnd->tobjFlag )
    {
        return;
    }
    if ( looptest > -1 )
    {
        ccSnd->tobjFlag = 1;
    }
    se = &seData[44];
    sceVu0CopyVector( cpos, activeCamPtr->pos );
    x = pos[0] - cpos[0];
    y = pos[1] - cpos[1];
    z = pos[2] - cpos[2];
    dist = sqrtf( x * x + y * y + z * z );
    decay = 15000.0f * se->decay / 256.0f;
    dist = decay - dist;
    if ( dist < 0.0f )
    {
        dist = 0.0f;
    }
    per = dist / 10.0f;
    velocity = se->velocity * per / 100.0f;
    if ( velocity <= 0 )
    {
        velocity = 0;
    }
    if ( velocity > 127 )
    {
        velocity = 127;
    }
    velocity = velocity * alpha;
    panpot = calcPan( pos );
    cdeg = panpot & 0xffff;
    hsMsg.d[0] = 0xfd;
    hsMsg.d[1] = 1;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = looptest;
    hsMsg.d[5] = panpot >> 16;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    if ( cdeg > 16384 && cdeg < 0xc000 )
    {
        hsMsg.d[0] = 0xfd;
        hsMsg.d[1] = 2;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = se->note;
        hsMsg.d[4] = looptest;
        hsMsg.d[5] = 120;
        hsMsg.d[6] = 63;
        sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
    }
    hsMsg.d[0] = 0xfd;
    hsMsg.d[1] = 0;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = looptest;
    hsMsg.d[5] = velocity;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg( msinCtxPtr, se->port, &hsMsg );
}

/*
================
bgmChurch
================
*/
void bgmChurch()
{
    float pos1[4];
    float pos2[4];
    float dist;
    unsigned short vol;
    float per;
    float xpos;
    int block;
    int volume;

    block = game->block;
    if ( ccSnd->free[0] == 0 )
    {
        ccSqPlayVol( 0, 0 );
        ccSnd->free[0] = 1;
        ccSnd->free[1] = block;
        ccSndCmd3( 768, 0 );
    }
    if ( ccSnd->free[1] != block )
    {
        if ( block == 1 )
        {
            hdSynPortVol[2] = 256;
            ccPortVolSet( 2, hdSynPortVol[2] );
            ccSndCmd3( 304, 0 );
            sqStatus[1] = 1;
            ccSqFade( 0, 0, 30, 3 );
        }
        else
        {
            ccSndCmd3( 304, 0 );
            sqStatus[0] = 1;
            ccSqFade( 1, 0, 30, 3 );
        }
    }
    if ( block != 1 )
    {
        pos1[0] = 0.0f;
        pos1[1] = 3500.0f;
        pos1[2] = 0.0f;
        sceVu0CopyVector( pos2, activeCamPtr->pos );
        pos2[0] = 0.0f;
        pos2[2] = 0.0f;
        dist = ccGetDist( pos1, pos2 );
        per = 3500.0f - dist;
        if ( per < 0.0f )
        {
            per = 0.0f;
        }
        per = per / 35.0f;
        vol = (unsigned int)( 2.56f * per );
        volume = vol * ccSnd->bgmVol >> 8;
        if ( hdSynPortVol[1] != volume )
        {
            ccPortVolSet( 1, vol );
        }
    }
    ccSnd->free[1] = block;
}

/*
================
bgmBreed
================
*/
void bgmBreed()
{
    ccDummyPosRotChunk *dmy;
    float ppos[4];
    float dist;

    if ( ccSnd->free[3] == 0 )
    {
        dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( "DMY_merchant6" );
        sceVu0CopyVector( ccSnd->freeVec, dmy->pos );
        ccSnd->free[3] = 1;
    }
    sceVu0CopyVector( ppos, plw.pw->pos );
    dist = ccGetDist( ccSnd->freeVec, ppos );
    if ( ccSnd->free[0] == 0 )
    {
        if ( dist < 1000.0f )
        {
            ccSqFade( 0, 0, 30, 3 );
            ccSqPlayVol( 1, 0 );
            ccSqFade( 1, 256, 30, 1 );
            ccSnd->free[0] = 1;
        }
    }
    else if ( dist > 1200.0f )
    {
        ccSqFade( 1, 0, 30, 3 );
        ccSqPlayVol( 0, 0 );
        ccSqFade( 0, 256, 30, 1 );
        ccSnd->free[0] = 0;
    }
}

/*
================
ccSndStreamSE
================
*/
void ccSndStreamSE( ccAnmNote *note )
{
    if ( !ccSnd->moviePlayerFlag )
    {
        switch ( note->event )
        {
        case 1:
        case 2:
        case 3:
            break;

        case 4:
            if ( ccSnd->strsndtbl.strbgm )
            {
                ccSndStreamBGM( note->param );
            }
            break;
        }
    }
}

// invented names: retail reads the fade time, level and sequence out of the
// stream entry before it tests the sequence, as arguments of inline calls
static inline void ccSqFadeIn( int sqId, unsigned short per, int t )
{
    if ( sqId < 3 )
    {
        ccSqPlayVol( sqId, 0 );
        ccSqFade( sqId, per, t, 1 );
    }
}

static inline void ccSqCrossFade( int outId, int inId, int t )
{
    ccSqFade( outId, 0, t, 3 );
    ccSqFadeIn( inId, 256, t );
}

/*
================
ccSndStreamBGM
================
*/
static void ccSndStreamBGM( int param )
{
    CCSND_STR_BGM *bgm;

    bgm = ccSnd->strsndtbl.strbgm;
    if ( bgm->bgm1 < 0 )
    {
        if ( bgm->param != 5 )
        {
            ccSnd->strsndtbl.strbgm++;
            return;
        }
        return;
    }
    switch ( bgm->param )
    {
    case 0:
        ccSqPlay( bgm->bgm1 );
        break;

    case 1:
        ccSqStop( bgm->bgm1 );
        if ( bgm->vol1 != -1 )
        {
            ccPortVolSet( bgm->bgm1 + 1, bgm->vol1 );
        }
        if ( bgm->bgm2 != -1 )
        {
            ccSqStop( bgm->bgm2 );
        }
        break;

    case 2:
        ccSqFadeIn( bgm->bgm1, bgm->vol1, bgm->fadeTime );
        break;

    case 3:
        ccSqFade( bgm->bgm1, bgm->vol1, bgm->fadeTime, 3 );
        break;

    case 4:
        ccSqCrossFade( bgm->bgm1, bgm->bgm2, bgm->fadeTime );
        break;
    }
    ccSnd->strsndtbl.strbgm++;
}

/*
================
ccSndStreamCtrl
================
*/
void ccSndStreamCtrl( int code, STREAMDATA *sdata, int param )
{
    int i;
    int sflag;

    sflag = sdata->size;
    if ( ccSnd->moviePlayerFlag )
    {
        return;
    }
    strPtr->strcode = code;
    if ( !param )
    {
        if ( !( sflag & 1 ) )
        {
            return;
        }
        switch ( code )
        {
        case 8:
        case 58:
            ccSnd->stageParam = 0;
            hdSynPortVol[2] = 256;
            ccPortVolSet( 2, hdSynPortVol[2] );
            ccSndCmd3( 304, 0 );
            sqStatus[1] = 1;
            ccSqFade( 0, 0, 30, 3 );
            break;

        case 25:
        case 26:
            ccSqFade( 0, 0, 30, 1 );
            break;

        case 56:
            ccSnd->battleField = 0;
            ccSndCmd3( 304, 0 );
            ccSqFade( 0, 0, 30, 3 );
            ccSqFade( 1, 256, 30, 1 );
            break;

        case 57:
            ccSqFade( 1, 0, 30, 3 );
            break;

        case 112:
        case 113:
        case 114:
        case 115:
        case 116:
        case 117:
        case 118:
        case 119:
            ccSqFade( 0, 128, 30, 1 );
            break;
        }
    }
    else
    {
        if ( ( sflag & 2 ) && game->status != 7 )
        {
            switch ( code )
            {
            case 3:
                ccSqPlayVol( 0, 0 );
                ccSqFade( 0, 256, 30, 1 );
                break;

            case 8:
                ccSqStop( 0 );
                ccSqStop( 1 );
                break;

            case 9:
                break;

            case 12:
                ccSqPlay( 1 );
                break;

            case 13:
                ccSnd->stageParam = 0;
                for ( i = 0; i < 8; i++ )
                {
                    if ( ccSnd->loopID[i] != -1 )
                    {
                        ccSeOffLoop( 42, ccSnd->loopID[i] );
                        break;
                    }
                }
                break;

            case 25:
            case 26:
                ccSqPlayVol( 0, 0 );
                ccSqFade( 0, 256, 30, 1 );
                break;

            case 107:
                if ( game->field == 16 )
                {
                    ccSqPlay( 0 );
                    ccSqPlay( 2 );
                }
                break;

            case 112:
            case 113:
            case 114:
            case 115:
            case 116:
            case 117:
            case 118:
            case 119:
                ccSqFade( 0, 256, 30, 1 );
                break;
            }
        }
    }
}

/*
================
ccSndEvRequest
================
*/
#ifdef NON_MATCHING // 0017de80 ccSndEvRequest__Fiiii OPEN: 104 of 257 words, control flow: retail expanded ccSeOn and ccSeOnNote leave a second jump after the retried message; no form of their exits gives it without losing their own match
void ccSndEvRequest( int cmd, int param1, int param2, int param3 )
{
    switch ( cmd )
    {
    case 0:
        ccSqPlay( param1 );
        break;

    case 2:
        ccSqFade( param1, param2, param3, 3 );
        break;

    case 4:
        if ( param2 == -1 )
        {
            ccSeOn( param1 );
        }
        else
        {
            ccSeOnNote( param1, param2 );
        }
        break;

    case 7:
        ccEvVoiceStop();
        break;

    case 8:
        ccPortVolSet( param1, param2 );
        break;

    case 10:
        ccSnd->staffRollFlag = 1;
        break;

    case 1:
    case 3:
    case 5:
    case 6:
    case 9:
        break;
    }
}
#endif

/*
================
ccWordsPlay
================
*/
int ccWordsPlay( int code, ccChar *cp )
{
    ccCharBaseParam *bp;

    if ( eventMng->puppetShow )
    {
        return -1;
    }
    bp = cp->GetBaseParam();
    if ( !( bp->type & 5 ) )
    {
        return -1;
    }
    if ( code >= 304 )
    {
        return -1;
    }
    ccSnd->selWordsBuf[ccSnd->skillVoiceNum].charType = bp->id;
    ccSnd->selWordsBuf[ccSnd->skillVoiceNum].skillID = code;
    ccSnd->skillVoiceNum++;
    if ( ccSnd->skillVoiceNum > 3 )
    {
        ccSnd->skillVoiceNum = 3;
    }
    return 0;
}

// invented names: a queued skill call's speaker and skill (retail keeps both
// across the string copy, and records no local for them)
static inline int ccSelWordsChar( int n )
{
    return ccSnd->selWordsBuf[n].charType;
}

static inline int ccSelWordsSkill( int n )
{
    return ccSnd->selWordsBuf[n].skillID;
}

/*
================
skillVoicePlay
================
*/
#ifdef NON_MATCHING // 0017e350 skillVoicePlay__Fv OPEN: 5 of 204 words, register/schedule: the skill type flag takes a0 and a1 in each other's place and one addu has its operands swapped; MATCH-PENDING: census, chr and skill are recorded in ours and not in retail
void skillVoicePlay()
{
    int playFlag;
    int i;
    char *openfile;
    int selNum;
    VOICE_DATA *vdata;
    int skillNum;
    unsigned char skillType;

    playFlag = 0;
    if ( !ccSnd->skillVoiceNum )
    {
        return;
    }
    for ( i = 0; i < 4; i++ )
    {
        if ( ccSnd->selWordsBuf[i].charType != -1 )
        {
            playFlag = 1;
            selNum = i;
            break;
        }
    }
    if ( !playFlag )
    {
        return;
    }
    short chr = ccSelWordsChar( selNum );
    short skill = ccSelWordsSkill( selNum );
    if ( saveData->voice == 0 )
    {
        openfile = spcVoiceData[chr];
    }
    else
    {
        openfile = spcVoiceDataE[chr];
    }
    if ( !openfile )
    {
        return;
    }
    strcpy( vBank.fName, openfile );
    if ( !saveData->voice )
    {
        vdata = voiceData[chr];
    }
    else
    {
        vdata = voiceDataE[chr];
    }
    skillType = ( ccGetSkillParam( skill )->type & 1 ) ? 0 : 1;
    switch ( chr )
    {
    case 0:
    case 7:
    case 11:
        if ( !skillType )
        {
            skillNum = skill - 6;
        }
        else
        {
            skillNum = skill - 123;
        }
        break;

    case 1:
    case 2:
    case 3:
    case 6:
    case 12:
        if ( !skillType )
        {
            skillNum = skill - 33;
        }
        else
        {
            skillNum = skill - 123;
        }
        break;

    case 5:
    case 13:
        if ( !skillType )
        {
            skillNum = skill - 123;
        }
        else
        {
            skillNum = skill - 123;
        }
        break;

    case 8:
    case 14:
        if ( !skillType )
        {
            skillNum = skill - 96;
        }
        else
        {
            skillNum = skill - 123;
        }
        break;

    case 4:
    case 15:
        if ( !skillType )
        {
            skillNum = skill - 60;
        }
        else
        {
            skillNum = skill - 114;
        }
        break;

    case 9:
    case 10:
    case 16:
    case 17:
        if ( !skillType )
        {
            skillNum = 0;
        }
        else
        {
            skillNum = skill - 150;
        }
        break;

    default:
        skillNum = skill - 6;
        break;
    }
    vdata = &vdata[skillNum];
    if ( vdata->ofs == -1 )
    {
        return;
    }
    vBank.ofs = vdata->ofs;
    vBank.siz = vdata->siz;
    vBank.vol = 0x6fff6fff;
    sewordCmd( 0x80e0, (int)&vBank );
    for ( i = 0; i < 4; i++ )
    {
        ccSnd->selWordsBuf[i].charType = -1;
        ccSnd->selWordsBuf[i].skillID = -1;
    }
    ccSnd->skillVoiceNum = 0;
}
#endif

/*
================
ccBgmPlay
================
*/
void ccBgmPlay( int code )
{
    if ( ccSnd->bgmWavFlag != 1 )
    {
        ccSnd->wavCode = code;
        ccSnd->bgmWavFlag = 1;
        bgmWavCmd = 0x8020;
    }
}

/*
================
ccBgmStop
================
*/
void ccBgmStop()
{
    if ( ccSnd->bgmWavFlag != 1 )
    {
        ccSnd->bgmWavFlag = 1;
        bgmWavCmd = 288;
    }
}

/*
================
wavPlay
================
*/
void wavPlay()
{
    int volL;
    int volume;
    int volR;
    VOICE_DATA *vdata;

    switch ( bgmWavCmd )
    {
    case 0x8020:
        vdata = &bgmWavTbl[ccSnd->wavCode];
        vBank.ofs = vdata->ofs;
        vBank.siz = vdata->siz;
        vBank.mode = bgmParam[ccSnd->wavCode][0];
        volume = bgmParam[ccSnd->wavCode][1];
        volL = volume >> 16;
        volR = volume & 0x7fff;
        volL = volL * ccSnd->bgmVol >> 8;
        volR = volR * ccSnd->bgmVol >> 8;
        vBank.vol = ( volL << 16 ) + volR;
        strcpy( vBank.fName, "cdrom0:\\VOICE\\" );
        strcat( vBank.fName, "BGM.BIN" );
        sewordCmd( 0x80f0, (int)&vBank );
        break;

    case 288:
        sewordCmd( 288, 0 );
        break;
    }
    ccSnd->bgmWavFlag = 0;
}

/*
================
ccEvVoiceRequest
================
*/
void ccEvVoiceRequest( int evNum, int mesNum )
{
    int volNum;

    if ( evNum < -1 )
    {
        ccVoiceRequest( evNum, mesNum );
    }
    else
    {
        volNum = evNum / 100 + 1;
        switch ( volNum )
        {
        case 1:
            if ( evNum < 50 )
            {
                if ( !saveData->parodyFlag )
                {
                    if ( !saveData->voice )
                    {
                        vdRequest = evVoiceDataVol1M[evNum];
                    }
                    else
                    {
                        vdRequest = evVoiceDataVol1ME[evNum];
                    }
                    voiceFile = 6;
                }
                else
                {
                    return;
                }
            }
            else
            {
                if ( !saveData->voice )
                {
                    vdRequest = evVoiceDataVol1S[evNum - 50];
                }
                else
                {
                    vdRequest = evVoiceDataVol1SE[evNum - 50];
                }
                voiceFile = 7;
            }
            if ( vdRequest )
            {
                vdRequest = &vdRequest[mesNum];
                if ( vdRequest->ofs != -1 )
                {
                    ccMesVoicePlay();
                }
            }
            break;

        case 2:
            if ( evNum < 150 )
            {
                if ( !saveData->parodyFlag )
                {
                    vdRequest = evVoiceDataVol2M[evNum - 100];
                    voiceFile = 9;
                }
                else
                {
                    vdRequest = evVoiceDataVol2P[evNum - 100];
                    voiceFile = 11;
                }
            }
            else
            {
                vdRequest = evVoiceDataVol2S[evNum - 150];
                voiceFile = 10;
            }
            if ( vdRequest )
            {
                vdRequest = &vdRequest[mesNum];
                if ( vdRequest->ofs != -1 )
                {
                    ccMesVoicePlay();
                }
            }
            break;

        case 3:
            if ( evNum < 250 )
            {
                if ( !saveData->parodyFlag )
                {
                    vdRequest = evVoiceDataVol3M[evNum - 200];
                    voiceFile = 12;
                }
                else
                {
                    vdRequest = evVoiceDataVol3P[evNum - 200];
                    voiceFile = 14;
                }
            }
            else
            {
                vdRequest = evVoiceDataVol3S[evNum - 250];
                voiceFile = 13;
            }
            if ( vdRequest )
            {
                vdRequest = &vdRequest[mesNum];
                if ( vdRequest->ofs != -1 )
                {
                    ccMesVoicePlay();
                }
            }
            break;

        case 4:
            if ( evNum < 350 )
            {
                if ( !saveData->parodyFlag )
                {
                    vdRequest = evVoiceDataVol4M[evNum - 300];
                    voiceFile = 15;
                }
                else
                {
                    vdRequest = evVoiceDataVol4P[evNum - 300];
                    voiceFile = 17;
                }
            }
            else
            {
                vdRequest = evVoiceDataVol4S[evNum - 350];
                voiceFile = 16;
            }
            if ( vdRequest )
            {
                vdRequest = &vdRequest[mesNum];
                if ( vdRequest->ofs != -1 )
                {
                    ccMesVoicePlay();
                }
            }
            break;
        }
    }
}

/*
================
ccMesVoicePlay
================
*/
void ccMesVoicePlay()
{
    int i;

    ccSnd->evVoiceFlag = 1;
    for ( i = 0; i < 2; i++ )
    {
        if ( ccSnd->voiceCmdBuf[i] == -1 )
        {
            ccSnd->voiceCmdBuf[i] = 0x80e0;
            break;
        }
    }
}

/*
================
evVoicePlay
================
*/
void evVoicePlay()
{
    int i;

    if ( !ccSnd->evVoiceFlag )
    {
        return;
    }
    for ( i = 0; i < 2; i++ )
    {
        switch ( ccSnd->voiceCmdBuf[i] )
        {
        case 0x80e0:
            vBank.ofs = vdRequest->ofs;
            vBank.siz = vdRequest->siz;
            vBank.mode = 0;
            vBank.vol = 0x6fff6fff;
            if ( !saveData->voice )
            {
                strcpy( vBank.fName, evVoiceFile[voiceFile] );
            }
            else
            {
                strcpy( vBank.fName, evVoiceFileE[voiceFile] );
            }
            sewordCmd( 0x80e0, (int)&vBank );
            ccSnd->evVoiceFlag = 0;
            ccSnd->voiceCmdBuf[i] = -1;
            break;

        case 288:
            sewordCmd( 288, 0 );
            ccSnd->evVoiceFlag = 0;
            ccSnd->voiceCmdBuf[i] = -1;
            break;

        case -1:
            break;
        }
    }
}

/*
================
ccEvVoiceStop
================
*/
void ccEvVoiceStop()
{
    int i;

    ccSnd->evVoiceFlag = 1;
    for ( i = 0; i < 2; i++ )
    {
        if ( ccSnd->voiceCmdBuf[i] == -1 )
        {
            ccSnd->voiceCmdBuf[i] = 288;
            break;
        }
    }
}

/*
================
ccVoiceRequest
================
*/
void ccVoiceRequest( int id, int mesNum )
{
    switch ( id )
    {
    case -2:
        if ( !saveData->voice )
        {
            vdRequest = &chibigusoTbl[mesNum];
        }
        else
        {
            vdRequest = &chibigusoTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -3:
        if ( !saveData->voice )
        {
            vdRequest = &gusoponTbl[mesNum];
        }
        else
        {
            vdRequest = &gusoponTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -4:
        if ( !saveData->voice )
        {
            vdRequest = &kizokuTbl[mesNum];
        }
        else
        {
            vdRequest = &kizokuTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -5:
        if ( !saveData->voice )
        {
            vdRequest = &ironTbl[mesNum];
        }
        else
        {
            vdRequest = &ironTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -6:
        if ( !saveData->voice )
        {
            vdRequest = &poisonTbl[mesNum];
        }
        else
        {
            vdRequest = &poisonTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -7:
        if ( !saveData->voice )
        {
            vdRequest = &boneTbl[mesNum];
        }
        else
        {
            vdRequest = &boneTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -8:
        if ( !saveData->voice )
        {
            vdRequest = &suneTbl[mesNum];
        }
        else
        {
            vdRequest = &suneTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -9:
        if ( !saveData->voice )
        {
            vdRequest = &aquaTbl[mesNum];
        }
        else
        {
            vdRequest = &aquaTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -10:
        if ( !saveData->voice )
        {
            vdRequest = &milkTbl[mesNum];
        }
        else
        {
            vdRequest = &milkTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -11:
        if ( !saveData->voice )
        {
            vdRequest = &rockerTbl[mesNum];
        }
        else
        {
            vdRequest = &rockerTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -12:
        if ( !saveData->voice )
        {
            vdRequest = &woodTbl[mesNum];
        }
        else
        {
            vdRequest = &woodTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;

    case -13:
        if ( !saveData->voice )
        {
            vdRequest = &inu0VoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &inu0VoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;

    case -14:
        if ( !saveData->voice )
        {
            vdRequest = &inu1VoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &inu1VoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;

    case -15:
        if ( !saveData->voice )
        {
            vdRequest = &inu2VoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &inu2VoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;

    case -16:
        if ( !saveData->voice )
        {
            vdRequest = &inu3VoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &inu3VoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;

    case -20:
        if ( !saveData->voice )
        {
            vdRequest = &fountainVoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &fountainVoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 1;
            ccMesVoicePlay();
        }
        break;

    case -30:
        if ( !saveData->voice )
        {
            vdRequest = &partyInOutVoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &partyInOutVoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 2;
            ccMesVoicePlay();
        }
        break;

    case -31:
        if ( !saveData->voice )
        {
            vdRequest = &spcTalkVoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &spcTalkVoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 3;
            ccMesVoicePlay();
        }
        break;

    case -32:
        if ( !saveData->voice )
        {
            vdRequest = &presentVoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &presentVoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 4;
            ccMesVoicePlay();
        }
        break;

    case -40:
        if ( !saveData->voice )
        {
            vdRequest = &fidhellVoiceTbl[mesNum];
        }
        else
        {
            vdRequest = &fidhellVoiceTblE[mesNum];
        }
        if ( vdRequest && vdRequest->ofs != -1 )
        {
            voiceFile = 19;
            ccMesVoicePlay();
        }
        break;
    }
}

/*
================
ccCheckVoiceGrp
================
*/
int ccCheckVoiceGrp( int id )
{
    switch ( id )
    {
    case 154:
    case 155:
        return -2;

    case 156:
    case 157:
        return -3;

    case 145:
        return -4;

    case 146:
        return -5;

    case 147:
        return -6;

    case 148:
        return -7;

    case 149:
        return -8;

    case 150:
        return -9;

    case 151:
        return -10;

    case 152:
        return -11;

    case 153:
        return -12;

    case 141:
        return -13;

    case 142:
        return -14;

    case 143:
        return -15;

    case 144:
        return -16;

    default:
        return -1;
    }
}

/*
================
ccVoicePgFood
================
*/
void ccVoicePgFood( int id )
{
    if ( game->inBattle )
    {
        return;
    }
    if ( !saveData->voice )
    {
        vdRequest = &voiceFoodTbl[id];
    }
    else
    {
        vdRequest = &voiceFoodTblE[id];
    }
    if ( !vdRequest )
    {
        return;
    }
    if ( vdRequest->ofs == -1 )
    {
        return;
    }
    voiceFile = 18;
    ccMesVoicePlay();
}

/*
================
ccPgBgmInit
================
*/
void ccPgBgmInit()
{
    ccEvVoiceStop();
    ccSqFade( 0, 0, 8, 3 );
    ccSqFade( 1, 0, 8, 3 );
}

/*
================
ccPgBgmEnd
================
*/
void ccPgBgmEnd( int param )
{
    ccBgmStop();
    if ( param == 0 )
    {
        switch ( ccSnd->playtype )
        {
        case 0:
            ccSqPlayVol( 0, 0 );
            ccSqFade( 0, 256, 10, 1 );
            break;

        case 1:
            ccSqPlayVol( 0, 0 );
            ccSqFade( 0, 256, 10, 1 );
            break;

        case 2:
        case 3:
            break;
        }
    }
    ccSnd->bgmChangeFlag = 0;
}

/*
================
ccSndGameOver
================
*/
void ccSndGameOver()
{
    ccSnd->gameInterrupt();
    ccSqFade( 0, 0, 20, 3 );
    ccSqFade( 1, 0, 20, 3 );
    ccSqFade( 2, 0, 20, 3 );
}

/*
================
ccSndGateHack
================
*/
void ccSndGateHack( int sw )
{
    switch ( sw )
    {
    case 0:
        ccSnd->gateHackFlag = 1;
        ccSqFade( 0, 0, 20, 3 );
        ccSqFade( 2, 0, 20, 3 );
        break;

    case 1:
        ccSnd->gateHackFlag = 2;
        break;

    case 2:
        ccSnd->gateHackFlag = 0;
        break;
    }
}

/*
================
ccSndGateHackCtrl
================
*/
void ccSndGateHackCtrl()
{
    switch ( ccSnd->gateHackFlag )
    {
    case 0:
        break;

    case 1:
        ccSnd->ccSceneFade();
        break;

    case 2:
        ccSqPlayVol( 0, 0 );
        ccSqFade( 0, 256, 20, 1 );
        ccSqPlayVol( 2, 0 );
        ccSqFade( 2, 256, 20, 1 );
        ccSnd->gateHackFlag++;
        break;

    case 3:
        ccSnd->ccSceneFade();
        break;
    }
}

/*
================
ccSndMoviePlayer
================
*/
void ccSndMoviePlayer( int sw, int playNum )
{
    if ( !sw )
    {
        switch ( playNum )
        {
        case 7:
        case 27:
            ccSqStop( 1 );
            break;

        default:
            ccSqStop( 0 );
            break;
        }
        ccSnd->moviePlayerFlag = 1;
    }
    else
    {
        switch ( playNum )
        {
        case 7:
        case 27:
            ccSqPlay( 1 );
            break;

        default:
            ccSqPlay( 0 );
            break;
        }
        ccSnd->moviePlayerFlag = 0;
    }
}


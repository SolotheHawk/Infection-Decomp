// sndlib.cpp -- TODO: one-line purpose

#include "source/sndlib.h"
#include "sdk/sce.h"
#include "source/town01.h"
#include "source/mother.h"
#include "system/system.h"
#include "system/font.h"

/*
================
ccSetMainVol
================
*/
#ifdef NON_MATCHING // 001794b0 ccSetMainVol__Fi
void ccSetMainVol( int vol )
{
    int mainVol;                             // v0
    int volume;                              // v0
    // TODO
}
#endif

/*
================
ccSetBgmVol
================
*/
#ifdef NON_MATCHING // 001794f0 ccSetBgmVol__Fi
void ccSetBgmVol( int vol )
{
    int volume;                              // v1
    // TODO
}
#endif

/*
================
ccSetSeVol
================
*/
#ifdef NON_MATCHING // 00179540 ccSetSeVol__Fi
void ccSetSeVol( int vol )
{
    int volume;                              // v1
    // TODO
}
#endif

/*
================
ccSetInputVol
================
*/
#ifdef NON_MATCHING // 00179590 ccSetInputVol__Fi
void ccSetInputVol( int vol )
{
    // TODO
}
#endif

/*
================
ccSetOutputMode
================
*/
#ifdef NON_MATCHING // 001795f0 ccSetOutputMode__Fi
void ccSetOutputMode( int mode )
{
    // TODO
}
#endif

/*
================
ccSndChangeOption
================
*/
#ifdef NON_MATCHING // 00179630 ccSndChangeOption__Fv
void ccSndChangeOption()
{
    // TODO
}
#endif

/*
================
ccSqPlay
================
*/
#ifdef NON_MATCHING // 001798f0 ccSqPlay__Fi
void ccSqPlay( int sqId )
{
    int midiport;                            // s1
    int hdport;                              // v0
    // TODO
}
#endif

/*
================
ccSqPlayVol
================
*/
#ifdef NON_MATCHING // 001799b0 ccSqPlayVol__FiUs
void ccSqPlayVol( int sqId, unsigned short vol )
{
    int midiport;                            // s0
    int hdport;                              // v0
    // TODO
}
#endif

/*
================
ccSqStop
================
*/
#ifdef NON_MATCHING // 00179aa0 ccSqStop__Fi
void ccSqStop( int sqId )
{
    int midiport;                            // s0
    // TODO
}
#endif

/*
================
ccSqFade
================
*/
#ifdef NON_MATCHING // 00179b50 ccSqFade__FiUsiUc
void ccSqFade( int sqId, unsigned short per, int t, unsigned char sw )
{
    int midiport;                            // a0
    int hdport;                              // t0
    int endVol;                              // a3
    int nowVol;                              // t0
    // TODO
}
#endif

/*
================
ccSeOn
================
*/
#ifdef NON_MATCHING // 00179c10 ccSeOn__Fi
void ccSeOn( int code )
{
    SETBL *se;                               // s0
    // TODO
}
#endif

/*
================
ccSeOnNote
================
*/
#ifdef NON_MATCHING // 00179cb0 ccSeOnNote__Fic
void ccSeOnNote( int code, char note )
{
    SETBL *se;                               // s0
    // TODO
}
#endif

/*
================
ccSeOn3D
================
*/
#ifdef NON_MATCHING // 00179d90 ccSeOn3D__FiPf
void ccSeOn3D( int code, float *pos )
{
    unsigned short cdeg;                     // s2
    int panpot;                              // s3
    int velocity;                            // s1
    SETBL *se;                               // s0
    sceMSInHsMsg hsMsg;                      // sp+136
    // TODO
}
#endif

/*
================
ccSeOn3DNote
================
*/
#ifdef NON_MATCHING // 00179f50 ccSeOn3DNote__FiPfc
void ccSeOn3DNote( int code, float *pos, char note )
{
    unsigned short cdeg;                     // s2
    int panpot;                              // s3
    int velocity;                            // s1
    SETBL *se;                               // s0
    sceMSInHsMsg hsMsg;                      // sp+152
    // TODO
}
#endif

/*
================
ccSeOn3DLoop
================
*/
#ifdef NON_MATCHING // 0017a140 ccSeOn3DLoop__FiPf
int ccSeOn3DLoop( int code, float *pos )
{
    int i;                                   // a0
    int id;                                  // s3
    unsigned short cdeg;                     // s2
    int panpot;                              // s4
    int velocity;                            // s1
    SETBL *se;                               // s0
    sceMSInHsMsg hsMsg;                      // sp+152
    // TODO
}
#endif

/*
================
calcVel
================
*/
#ifdef NON_MATCHING // 0017a370 calcVel__FPfP5SETBL
static int calcVel( float *pos, SETBL *se )
{
    float decay;                             // sp+64
    float per;                               // sp+64
    int velocity;                            // v0
    float z;                                 // $f4
    float y;                                 // $f3
    float x;                                 // $f2
    float dist;                              // sp+64
    float cpos[4];                           // sp+48
    // TODO
}
#endif

/*
================
calcPan
================
*/
#ifdef NON_MATCHING // 0017a4c0 calcPan__FPf
static int calcPan( float *pos )
{
    int param;                               // v0
    int panpot;                              // v0
    float pandeg;                            // sp+96
    short degCam2;                           // v0
    float degCam;                            // sp+96
    unsigned short cdeg;                     // s0
    float z;                                 // sp+96
    float y;                                 // sp+96
    float x;                                 // sp+96
    short deg2;                              // s0
    float deg;                               // $f20
    float viewPos[4];                        // sp+80
    float cpos[4];                           // sp+64
    // TODO
}
#endif

/*
================
ccSeOffLoop
================
*/
#ifdef NON_MATCHING // 0017a620 ccSeOffLoop__Fii
void ccSeOffLoop( int code, int id )
{
    SETBL *se;                               // v1
    sceMSInHsMsg hsMsg;                      // sp+40
    // TODO
}
#endif

/*
================
ccSeOnPCStep
================
*/
#ifdef NON_MATCHING // 0017a6b0 ccSeOnPCStep__FP6ccChar
void ccSeOnPCStep( ccChar *pc )
{
    int hitAttr;                             // v0
    ccCharBaseParam *bp;                     // v0
    float pos[4];                            // sp+48
    char note;                               // v0
    int name;                                // s0
    int type;                                // v0
    int area;                                // v0
    int code;                                // v0
    // TODO
}
#endif

/*
================
seHitAttr
================
*/
#ifdef NON_MATCHING // 0017a7f0 seHitAttr__Fi
static int seHitAttr( int hitAttr )
{
    int code;                                // v0
    // TODO
}
#endif

/*
================
ccSeSetParamSPC
================
*/
#ifdef NON_MATCHING // 0017aa20 ccSeSetParamSPC__FUiP6ccChar
void ccSeSetParamSPC( unsigned int param, ccChar *ch )
{
    float pos[4];                            // sp+64
    SE_NT *setbl;                            // a1
    ccCharBaseParam *bp;                     // v0
    // TODO
}
#endif

/*
================
ccSeSetParamPC
================
*/
#ifdef NON_MATCHING // 0017aaf0 ccSeSetParamPC__FUiP6ccChari
void ccSeSetParamPC( unsigned int param, ccChar *ch, int ccstype )
{
    char note;                               // v0
    int code;                                // v0
    int hitAttr;                             // v0
    float pos[4];                            // sp+48
    ccCharBaseParam *bp;                     // v0
    // TODO
}
#endif

/*
================
ccSeSetParamEnemy
================
*/
#ifdef NON_MATCHING // 0017abd0 ccSeSetParamEnemy__FUiP6ccChari
void ccSeSetParamEnemy( unsigned int param, ccChar *ch, int category )
{
    float pos[4];                            // sp+48
    SE_NT *setbl;                            // a1
    ccCharBaseParam *bp;                     // v0
    // TODO
}
#endif

/*
================
ccSeSetParamInu
================
*/
#ifdef NON_MATCHING // 0017ac70 ccSeSetParamInu__FUiP6ccChar
void ccSeSetParamInu( unsigned int param, ccChar *ch )
{
    float pos[4];                            // sp+48
    SE_NT *setbl;                            // v1
    ccCharBaseParam *bp;                     // v0
    // TODO
}
#endif

/*
================
ccPortVolSet
================
*/
#ifdef NON_MATCHING // 0017ad70 ccPortVolSet__FiUs
void ccPortVolSet( int port, unsigned short vol )
{
    int volume;                              // v0
    int portParam;                           // a2
    // TODO
}
#endif

/*
================
ccAllSoundOff
================
*/
#ifdef NON_MATCHING // 0017ae10 ccAllSoundOff__Fv
void ccAllSoundOff()
{
    // TODO
}
#endif

/*
================
ccSoundFadeOut
================
*/
#ifdef NON_MATCHING // 0017ae60 ccSoundFadeOut__Fv
void ccSoundFadeOut()
{
    // TODO
}
#endif

/*
================
ccSndBgmCtrl
================
*/
#ifdef NON_MATCHING // 0017b020 ccSndBgmCtrl__Fv
void ccSndBgmCtrl()
{
    // TODO
}
#endif

/*
================
waterTest
================
*/
#ifdef NON_MATCHING // 0017bac0 waterTest__Fv
void waterTest()
{
    ROOTTOWN01 *rt;                          // v0
    int areaFlag;                            // s1
    float xpos;                              // $f20
    float decay;                             // $f21
    float per;                               // sp+208
    int id;                                  // s2
    int i;                                   // a1
    unsigned short vol;                      // s1
    int velocity;                            // a0
    float dist;                              // sp+208
    float pos2[4];                           // sp+176
    float pos1[4];                           // sp+160
    SETBL *se;                               // s0
    sceMSInHsMsg hsMsg;                      // sp+200
    // TODO
}
#endif

/*
================
tobjSeLoopStart
================
*/
#ifdef NON_MATCHING // 0017bf20 tobjSeLoopStart__FPf
void tobjSeLoopStart( float * )
{
    int id;                                  // s1
    int i;                                   // a1
    SETBL *se;                               // s0
    sceMSInHsMsg hsMsg;                      // sp+152
    // TODO
}
#endif

/*
================
tobjSeLoop
================
*/
#ifdef NON_MATCHING // 0017c0d0 tobjSeLoop__FPff
void tobjSeLoop( float *pos, float alpha )
{
    unsigned short cdeg;                     // s2
    int panpot;                              // v0
    SETBL *se;                               // s1
    float decay;                             // sp+208
    float per;                               // sp+208
    int velocity;                            // s0
    float z;                                 // $f4
    float y;                                 // $f3
    float x;                                 // $f2
    float dist;                              // sp+208
    float cpos[4];                           // sp+176
    sceMSInHsMsg hsMsg;                      // sp+200
    // TODO
}
#endif

/*
================
bgmChurch
================
*/
#ifdef NON_MATCHING // 0017c3c0 bgmChurch__Fv
void bgmChurch()
{
    int volume;                              // v0
    int block;                               // v0
    float xpos;                              // sp+64
    float per;                               // $f1
    unsigned short vol;                      // v1
    float dist;                              // sp+64
    float pos2[4];                           // sp+48
    float pos1[4];                           // sp+32
    // TODO
}
#endif

/*
================
bgmBreed
================
*/
#ifdef NON_MATCHING // 0017c6d0 bgmBreed__Fv
void bgmBreed()
{
    ccDummyPosRotChunk *dmy;                 // v0
    float dist;                              // sp+32
    float ppos[4];                           // sp+16
    // TODO
}
#endif

/*
================
ccSndStreamSE
================
*/
#ifdef NON_MATCHING // 0017caa0 ccSndStreamSE__FP9ccAnmNote
void ccSndStreamSE( ccAnmNote *note )
{
    // TODO
}
#endif

/*
================
ccSndStreamBGM
================
*/
#ifdef NON_MATCHING // 0017cb20 ccSndStreamBGM__Fi
static void ccSndStreamBGM( int  )
{
    CCSND_STR_BGM *bgm;                      // s1
    // TODO
}
#endif

/*
================
ccSndStreamCtrl
================
*/
#ifdef NON_MATCHING // 0017d190 ccSndStreamCtrl__FiP10STREAMDATAi
void ccSndStreamCtrl( int code, STREAMDATA *sdata, int param )
{
    int i;                                   // a0
    int sflag;                               // a3
    // TODO
}
#endif

/*
================
ccSndEvRequest
================
*/
#ifdef NON_MATCHING // 0017de80 ccSndEvRequest__Fiiii
void ccSndEvRequest( int cmd, int param1, int param2, int param3 )
{
    // TODO
}
#endif

/*
================
ccWordsPlay
================
*/
#ifdef NON_MATCHING // 0017e290 ccWordsPlay__FiP6ccChar
int ccWordsPlay( int code, ccChar *cp )
{
    ccCharBaseParam *bp;                     // v0
    // TODO
}
#endif

/*
================
skillVoicePlay
================
*/
#ifdef NON_MATCHING // 0017e350 skillVoicePlay__Fv
void skillVoicePlay()
{
    unsigned char skillType;                 // a1
    int skillNum;                            // v1
    VOICE_DATA *vdata;                       // s0
    int selNum;                              // a3
    char *openfile;                          // v0
    int i;                                   // a2
    int playFlag;                            // a1
    // TODO
}
#endif

/*
================
ccBgmPlay
================
*/
#ifdef NON_MATCHING // 0017e680 ccBgmPlay__Fi
void ccBgmPlay( int code )
{
    // TODO
}
#endif

/*
================
ccBgmStop
================
*/
#ifdef NON_MATCHING // 0017e6b0 ccBgmStop__Fv
void ccBgmStop()
{
    // TODO
}
#endif

/*
================
wavPlay
================
*/
#ifdef NON_MATCHING // 0017e6e0 wavPlay__Fv
void wavPlay()
{
    int volume;                              // v0
    int volR;                                // a0
    int volL;                                // v1
    VOICE_DATA *vdata;                       // v1
    // TODO
}
#endif

/*
================
ccEvVoiceRequest
================
*/
#ifdef NON_MATCHING // 0017e810 ccEvVoiceRequest__Fii
void ccEvVoiceRequest( int evNum, int mesNum )
{
    int volNum;                              // v0
    // TODO
}
#endif

/*
================
ccMesVoicePlay
================
*/
#ifdef NON_MATCHING // 0017ec30 ccMesVoicePlay__Fv
void ccMesVoicePlay()
{
    int i;                                   // a1
    // TODO
}
#endif

/*
================
evVoicePlay
================
*/
#ifdef NON_MATCHING // 0017eca0 evVoicePlay__Fv
void evVoicePlay()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccEvVoiceStop
================
*/
#ifdef NON_MATCHING // 0017ee40 ccEvVoiceStop__Fv
void ccEvVoiceStop()
{
    int i;                                   // a1
    // TODO
}
#endif

/*
================
ccVoiceRequest
================
*/
#ifdef NON_MATCHING // 0017eeb0 ccVoiceRequest__Fii
void ccVoiceRequest( int id, int mesNum )
{
    // TODO
}
#endif

/*
================
ccCheckVoiceGrp
================
*/
#ifdef NON_MATCHING // 0017fff0 ccCheckVoiceGrp__Fi
int ccCheckVoiceGrp( int id )
{
    // TODO
}
#endif

/*
================
ccVoicePgFood
================
*/
#ifdef NON_MATCHING // 001800e0 ccVoicePgFood__Fi
void ccVoicePgFood( int id )
{
    // TODO
}
#endif

/*
================
ccPgBgmInit
================
*/
#ifdef NON_MATCHING // 001801d0 ccPgBgmInit__Fv
void ccPgBgmInit()
{
    // TODO
}
#endif

/*
================
ccPgBgmEnd
================
*/
#ifdef NON_MATCHING // 00180360 ccPgBgmEnd__Fi
void ccPgBgmEnd( int param )
{
    // TODO
}
#endif

/*
================
ccSndGameOver
================
*/
#ifdef NON_MATCHING // 00180580 ccSndGameOver__Fv
void ccSndGameOver()
{
    // TODO
}
#endif

/*
================
ccSndGateHack
================
*/
#ifdef NON_MATCHING // 00180780 ccSndGateHack__Fi
void ccSndGateHack( int sw )
{
    // TODO
}
#endif

/*
================
ccSndGateHackCtrl
================
*/
#ifdef NON_MATCHING // 00180910 ccSndGateHackCtrl__Fv
void ccSndGateHackCtrl()
{
    // TODO
}
#endif

/*
================
ccSndMoviePlayer
================
*/
#ifdef NON_MATCHING // 00180b30 ccSndMoviePlayer__Fii
void ccSndMoviePlayer( int sw, int playNum )
{
    // TODO
}
#endif


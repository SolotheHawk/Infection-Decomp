// sndlib.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SNDLIB_H
#define SNDLIB_H

// sdk/libmsin.h does not declare it yet: a high-level MIDI message
extern "C" int sceMSIn_PutHsMsg( struct sceCslCtx *ctx, int port, struct sceMSInHsMsg *msg );

class ccChar;
class ccAnmNote;
struct STREAMDATA;

struct VOICE_DATA
{   // size 0x8
    int ofs;                                     // 0x00
    int siz;                                     // 0x04
};

struct SE_NT
{   // size 0x8
    int code;                                    // 0x00
    char note;                                   // 0x04
    char velocity;                               // 0x05
    short dummy;                                 // 0x06
};

struct SETBL
{   // size 0x8
    char progNo;                                 // 0x00
    char port;                                   // 0x01
    char ch;                                     // 0x02
    char note;                                   // 0x03
    char velocity;                               // 0x04
    char dummy;                                  // 0x05
    short decay;                                 // 0x06
};

struct VOICE_BANK
{   // size 0x40
    unsigned int ofs;                            // 0x00
    unsigned int siz;                            // 0x04
    unsigned int mode;                           // 0x08
    unsigned int vol;                            // 0x0c
    char fName[48];                              // 0x10
};
// defined by setbl.cpp; declared here until its header carries them
extern SE_NT *spcSeTbl[];
extern SE_NT *enemySeTbl[];
extern SE_NT inuSeData[];

// the voice tables: defined by voicetbl.cpp; declared here until its header
// carries them
extern VOICE_DATA chibigusoTbl[];
extern VOICE_DATA chibigusoTblE[];
extern VOICE_DATA gusoponTbl[];
extern VOICE_DATA gusoponTblE[];
extern VOICE_DATA kizokuTbl[];
extern VOICE_DATA kizokuTblE[];
extern VOICE_DATA ironTbl[];
extern VOICE_DATA ironTblE[];
extern VOICE_DATA poisonTbl[];
extern VOICE_DATA poisonTblE[];
extern VOICE_DATA boneTbl[];
extern VOICE_DATA boneTblE[];
extern VOICE_DATA suneTbl[];
extern VOICE_DATA suneTblE[];
extern VOICE_DATA aquaTbl[];
extern VOICE_DATA aquaTblE[];
extern VOICE_DATA milkTbl[];
extern VOICE_DATA milkTblE[];
extern VOICE_DATA rockerTbl[];
extern VOICE_DATA rockerTblE[];
extern VOICE_DATA woodTbl[];
extern VOICE_DATA woodTblE[];
extern VOICE_DATA inu0VoiceTbl[];
extern VOICE_DATA inu0VoiceTblE[];
extern VOICE_DATA inu1VoiceTbl[];
extern VOICE_DATA inu1VoiceTblE[];
extern VOICE_DATA inu2VoiceTbl[];
extern VOICE_DATA inu2VoiceTblE[];
extern VOICE_DATA inu3VoiceTbl[];
extern VOICE_DATA inu3VoiceTblE[];
extern VOICE_DATA fountainVoiceTbl[];
extern VOICE_DATA fountainVoiceTblE[];
extern VOICE_DATA partyInOutVoiceTbl[];
extern VOICE_DATA partyInOutVoiceTblE[];
extern VOICE_DATA spcTalkVoiceTbl[];
extern VOICE_DATA spcTalkVoiceTblE[];
extern VOICE_DATA presentVoiceTbl[];
extern VOICE_DATA presentVoiceTblE[];
extern VOICE_DATA fidhellVoiceTbl[];
extern VOICE_DATA fidhellVoiceTblE[];

void ccAllSoundOff();
void ccSetOutputMode( int mode );
int ccSeOn3DLoop( int code, float *pos );
void ccSeOn3DNote( int code, float *pos, char note );
void ccSeOn( int code );
void ccSqFade( int sqId, unsigned short per, int t, unsigned char sw );
void ccSeSetParamEnemy( unsigned int param, ccChar *ch, int category );
void ccEvVoiceStop();
void ccPortVolSet( int port, unsigned short vol );
void ccSndGateHackCtrl();
void ccSndGateHack( int sw );
void ccPgBgmEnd( int param );
void ccEvVoiceRequest( int evNum, int mesNum );
void ccSoundFadeOut();
void ccSndBgmCtrl();
void waterTest();
void ccSndEvRequest( int cmd, int param1, int param2, int param3 );
void ccPgBgmInit();
void ccSeSetParamInu( unsigned int param, ccChar *ch );
void wavPlay();
void ccSetBgmVol( int vol );
void ccVoiceRequest( int id, int mesNum );
void ccSeSetParamSPC( unsigned int param, ccChar *ch );
void ccSqPlayVol( int sqId, unsigned short vol );
void ccSeOffLoop( int code, int id );
int ccCheckVoiceGrp( int id );
int ccWordsPlay( int code, ccChar *cp );
void ccSndMoviePlayer( int sw, int playNum );
void ccBgmPlay( int code );
void skillVoicePlay();
void ccMesVoicePlay();
void ccSqPlay( int sqId );
void ccSeOnPCStep( ccChar *pc );
void ccSeSetParamPC( unsigned int param, ccChar *ch, int ccstype );
void ccSeOn3D( int code, float *pos );
void ccVoicePgFood( int id );
void tobjSeLoopStart( float * );
void ccSetInputVol( int vol );
void ccBgmStop();
void ccSndChangeOption();
void ccSndGameOver();
void ccSetMainVol( int vol );
void bgmBreed();
void ccSndStreamSE( ccAnmNote *note );
void evVoicePlay();
void bgmChurch();
void ccSetSeVol( int vol );
void ccSeOnNote( int code, char note );
void ccSndStreamCtrl( int code, STREAMDATA *sdata, int param );
void ccSqStop( int sqId );
void tobjSeLoop( float *pos, float alpha );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern VOICE_DATA *evVoiceDataVol2M[];
extern VOICE_DATA *evVoiceDataVol2P[];
extern VOICE_DATA *evVoiceDataVol3M[];
extern VOICE_DATA *evVoiceDataVol3S[];
extern VOICE_DATA *evVoiceDataVol3P[];
extern VOICE_DATA *evVoiceDataVol4M[];
extern VOICE_DATA *evVoiceDataVol4S[];
extern VOICE_DATA *evVoiceDataVol4P[];

#endif // SNDLIB_H

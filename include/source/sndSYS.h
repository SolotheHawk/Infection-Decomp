// sndSYS.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SNDSYS_H
#define SNDSYS_H

#include "source/mother.h"
#include "sdk/sce.h"
#include "sdk/sifrpc.h"
#include "sdk/libsd.h"
#include "sdk/libmsin.h"

struct CCSND_STR;
struct _sif_serve_data;
struct _sif_queue_data;
struct _sif_client_data;
struct WaveData;

class ccSound
{   // size 0x150
public:
    void strSeEnd();
    void ccSceneFade();
    void initBeforeLoad();
    void gameInterrupt();
    ccSound();
    void ccFade();
    void sdCommand();
    void bgmChange();
    void initAfterLoad();
    void strSeInit( int code );

    // invented names: inline setters (retail loads ccSnd before the constant, as an inlined call does) and
    // inline getters (ccSaveData::Init reads each volume as a word before narrowing it)
    void SetLoadFlag( unsigned char flg ) { loadFlag = flg; }
    void SetOutputMode( int mode ) { outputMode = mode; }
    int GetMainVol() { return mainVol; }
    int GetBgmVol() { return bgmVol; }
    int GetSeVol() { return seVol; }
    int GetOutputMode() { return outputMode; }

    int mainVol;                                 // 0x00
    int bgmVol;                                  // 0x04
    int seVol;                                   // 0x08
    int outputMode;                              // 0x0c
    int iopSQAddrOld;                            // 0x10
    unsigned char standby;                       // 0x14
    unsigned char loadFlag;                      // 0x15
    unsigned char sndDebugFlag;                  // 0x16
    unsigned char gameStart;                     // 0x17
    int fieldNum;                                // 0x18
    int sdRemote[8];                             // 0x1c
    int sdData[8];                               // 0x3c
    unsigned char changeBgmVol;                  // 0x5c
    unsigned char changeSeVol;                   // 0x5d
    unsigned char fieldType;                     // 0x5e
    unsigned char battleField;                   // 0x5f
    unsigned char bgmChangeFlag;                 // 0x60
    unsigned char bgmStopFlag;                   // 0x61
    unsigned char moviePlayerFlag;               // 0x62
    unsigned char gateHackFlag;                  // 0x63
    unsigned char sqNum;                         // 0x64
    char loopID[8];                              // 0x65
    SQTBL sqtbl[3];                              // 0x70
    SQ_FADE fade[3];                             // 0x94
    SELECTSE selWordsBuf[4];                     // 0xd0
    CCSND_STR *strtbl;                           // 0xe0
    ccSndStrTbl strsndtbl;                       // 0xe4
    int skillVoiceNum;                           // 0xec
    int sqLoadParam;                             // 0xf0
    short loopNum[4][2];                         // 0xf4
    char playtype;                               // 0x104
    char stageParam;                             // 0x105
    int free[4];                                 // 0x108
    sceVu0FVECTOR freeVec;                       // 0x120
    unsigned char rpcCmd;                        // 0x130
    unsigned char rpcCmd3;                       // 0x131
    unsigned char waterFlag;                     // 0x132
    unsigned char tobjFlag;                      // 0x133
    unsigned char soundOffFlag;                  // 0x134
    unsigned char bgmWavFlag;                    // 0x135
    unsigned char evVoiceFlag;                   // 0x136
    unsigned char sqReadyFlag;                   // 0x137
    unsigned char staffRollFlag;                 // 0x138
    int wavCode;                                 // 0x13c
    int voiceCmdBuf[2];                          // 0x140
    int testVelocity;                            // 0x148
};

struct _sif_queue_data
{   // size 0x18
    int key;                                     // 0x00
    int active;                                  // 0x04
    _sif_serve_data *link;                       // 0x08
    _sif_serve_data *start;                      // 0x0c
    _sif_serve_data *end;                        // 0x10
    _sif_queue_data *next;                       // 0x14
};

struct SQ_LOAD
{   // size 0x18
    int ofs;                                     // 0x00
    int hdSize;                                  // 0x04
    int sqSize1;                                 // 0x08
    int sqSize2;                                 // 0x0c
    int sqSize3;                                 // 0x10
    int bdSize;                                  // 0x14
};

struct _sif_rpc_data
{   // size 0x10
    void *paddr;                                 // 0x00 (named so in the retail debug info)
    unsigned int pid;                            // 0x04
    int tid;                                     // 0x08
    unsigned int mode;                           // 0x0c
};

struct _sif_client_data
{   // size 0x28
    _sif_rpc_data rpcd;                          // 0x00
    unsigned int command;                        // 0x10
    void *buff;                                  // 0x14
    void *cbuff;                                 // 0x18
    void (*func)(void *);                        // 0x1c
    void *para;                                  // 0x20
    _sif_serve_data *serve;                      // 0x24
};

struct CCSND_LOAD
{   // size 0x40
    unsigned int iopAddr;                        // 0x00
    unsigned int ofs;                            // 0x04
    unsigned int hdSize;                         // 0x08
    unsigned int bdSize;                         // 0x0c
    unsigned int sqSize;                         // 0x10
    unsigned int spuAddr;                        // 0x14
    char fileName[40];                           // 0x18
};

struct CCSND_BANK
{   // size 0x40
    unsigned int hdAddr;                         // 0x00
    unsigned int bdAddr;                         // 0x04
    unsigned int bdSize;                         // 0x08
    unsigned int bdOfs;                          // 0x0c
    unsigned int spuAddr;                        // 0x10
    char bdName[44];                             // 0x14
};

struct CCSND_ADD
{   // size 0x8
    unsigned int hdAddr;                         // 0x00
    unsigned int spuAddr;                        // 0x04
};

struct _sif_serve_data
{   // size 0x44
    unsigned int command;                        // 0x00
    void * (*func)(unsigned int, void *, int);   // 0x04
    void *buff;                                  // 0x08
    int size;                                    // 0x0c
    void * (*cfunc)(unsigned int, void *, int);  // 0x10
    void *cbuff;                                 // 0x14
    int csize;                                   // 0x18
    _sif_client_data *client;                    // 0x1c
    void *paddr;                                 // 0x20 (named so in the retail debug info)
    unsigned int fno;                            // 0x24
    void *receive;                               // 0x28
    int rsize;                                   // 0x2c
    int rmode;                                   // 0x30
    unsigned int rid;                            // 0x34
    _sif_serve_data *link;                       // 0x38
    _sif_serve_data *next;                       // 0x3c
    _sif_queue_data *base;                       // 0x40
};

struct SND_STATUS
{   // size 0x60
    sceHSynChStat cSt[3];                        // 0x00
    unsigned char voice_state[2][24];            // 0x30
};

int sewordCmd( int command, int data );
void ccSoundMain( void *data );
int sewordCmd2a( int command, int data );
void ccSoundRpc( void *data );
int sewordCmd2( int command, void *dataAdrs, int dataSize );
int ccSndSQLoad( int param );
void ccLoad_SndModules();
int ccSndCmd3( int command, int data );
void ccSndChangeData( WaveData *wave, int oldNum );
int ccSndCmd( int command, int data );
void ccSndInit();
int ccSndCommSeLoad();
void ccSndSysWait();
void ccSndGetStatus();

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern CCSND_ADD sndAddr;
extern ccSound *ccSnd;
extern sceCslCtx *msinCtxPtr;
extern unsigned short hdSynPortVol[4];
extern unsigned short hdSynPortVolR[4];
extern int sqStFlag;
extern int voiceStFlag;
extern unsigned char rpc3called;
extern unsigned char rpc4called;
extern int sqStatus[3];
extern SND_STATUS sSt;
// defined by snddtbl.cpp; declared here until its header carries it
extern unsigned int commseTbl[];
// sequence-load tables, defined by snddtbl.cpp and declared in sndSYS.CPP in the retail debug info
extern SQ_LOAD *sqDataField[];
extern char *playTypeTbl[];
extern SQ_LOAD sqDataDungeon[];
extern char dungeonPlayType[];
extern SQ_LOAD sqDataTown[];
extern SQ_LOAD sqDataDesktop[];
extern SQ_LOAD sqDataEvent[];
extern char eventPlayType[];
extern SQ_LOAD sqDataToppage[];
extern SQ_LOAD sqDataStream[];
extern SQ_LOAD sqDataTitle[];

#endif // SNDSYS_H

// mother.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MOTHER_H
#define MOTHER_H

#include "system/font.h"
#include "sdk/sce.h"
#include "system/system.h"
#include "system/fade.h"
#include "system/syslayer.h"
#include "system/thread.h"

/* play time counts 60 ticks a second: PLAYTIME_MAX is 99:59:59 (name invented) */
#define PLAYTIME_MAX 215999940

class ccLayer;
class ccScFade;
class ccStreamLoadPlay;
struct ROOMDATA;
struct GIMMICKDATA;
class ccStream;
struct STREAMDATA;
class ccRingBufferTh;
class ccStreamReader;
class ccUngzip;
class ccTscb;
class ccSpcChar;
class ccEff;
struct ROOM_INFO;
struct CCSND_STR;
struct CCSND_STR_BGM;

class ccGame
{   // size 0x88
public:
    // retail expands the constructor in ccThMother (no out-of-line copy): the layer, the fade on it, Init
    ccGame()
    {
        layer = new ccLayer( 254, 0 );
        fade = new ccScFade;
        fade->SetLayer( layer );
        Init();
    }
    // invented name: retail reads area through an inline accessor (merchan setMerchant, dfcomplete ccDfComp::Init)
    int GetArea() { return area; }
    // invented name: retail keeps the status in a register across ccThEvent's two tests
    int GetStatus() { return status; }
    // invented name: inline accessor (ccThSpc reads inBattle as a word before narrowing it)
    int GetInBattle() { return inBattle; }
    // invented names: retail reads the three as inline accessors' results (WORLD_MAN::GoPrevRoom)
    int GetTown() { return town; }
    int GetField() { return field; }
    int GetFieldPrev() { return fieldPrev; }     // invented name
    int GetDungeon() { return dungeon; }
    // invented name: inline accessor (WORLD_MAN::GO loads block before lastRoom and compares lastRoom first)
    int GetBlock() { return block; }
    // invented names: retail loads the floor before the object it is passed to,
    // and the game before the constants
    int GetFloor() { return floor; }
    void SetPauseFlag( int f ) { pauseFlag = f; }
    void SetInBattleDist( float d ) { inBattleDist = d; }
    // invented name: retail loads the server before the event area's (ccCheckEventAreaNum)
    int GetServer() { return server; }
    // invented names: retail adds the frame rate to a play-time counter through inline members
    void AddCnt( int i )
    {
        gameCnt[i] += ccSys->GetFrameRate();
        if ( gameCnt[i] > PLAYTIME_MAX )
        {
            gameCnt[i] = PLAYTIME_MAX;
        }
    }
    void AddCntTotal()
    {
        gameCntTotal += ccSys->GetFrameRate();
        if ( gameCntTotal > PLAYTIME_MAX )
        {
            gameCntTotal = PLAYTIME_MAX;
        }
    }
    // invented name: retail deletes the fade, the layer and the game itself through an inline member
    void Release()
    {
        delete fade;
        delete layer;
        delete this;
    }
    // invented name: retail turns the page flip on for the font and the layers through an inline member
    void OnFlip()
    {
        fontOnFlip();
        layer->OnFlipExcept();
    }
    // invented name: retail sets the status through an inline member
    void SetEnableReset( int f )
    {
        enableReset = f;
    }
    void SetStatus( int s )
    {
        status = s;
    }
    // invented name: retail takes the first request and shifts the queue up through an inline member
    int PopRequest()
    {
        int r = request[0];
        request[0] = request[1];
        request[1] = request[2];
        request[2] = request[3];
        request[3] = 0;
        return r;
    }
    // invented name: retail turns the page flip off for the font and the layers through an inline member
    void OffFlip()
    {
        fontOffFlip();
        layer->OffFlipExcept();
    }
    // invented name: retail stops the page flip and sleeps the no-sleep threads through an inline member
    // (ChangeRequest and ccThMother)
    void StopFlip()
    {
        OffFlip();
        DecFlipFlag( &ccSys->stillLayer );
        ccSleepNoSleepThread( 1, 1 );
    }
    // invented name: retail ends the fade, wakes the threads and turns the page flip on through an inline member
    // (it keeps the game in a saved register across the calls)
    void CloseFade()
    {
        ccWakeAllThread();
        ccBreathThread( 1 );
        OnFlip();
    }
    // invented name: the scene test as ccSetupGameCtrl expands it (it ends in an if, unlike CheckSceneReplace)
    int SceneChanged()
    {
        if ( CompArea() == 0 )
        {
            return 1;
        }
        if ( CompTown() == 0 )
        {
            return 1;
        }
        if ( CompField() == 0 )
        {
            return 1;
        }
        if ( CompDungeon() == 0 )
        {
            return 1;
        }
        return 0;
    }
    void SetInBattle( int n );
    int CompTown();
    void InitScene();
    int CompArea();
    int CompDungeon();
    void ChangeRequest( int num, int sf );
    void ChangeScene( int a, int t, int fd, int d, int f, int b );
    void ChangeArea( int a, int n );
    void Init();
    int CompField();
    int CheckSceneReplace();

    int status;                                  // 0x00
    int request[4];                              // 0x04
    int area;                                    // 0x14
    int areaPrev;                                // 0x18
    int server;                                  // 0x1c
    int town;                                    // 0x20
    int field;                                   // 0x24
    int dungeon;                                 // 0x28
    int floor;                                   // 0x2c
    int block;                                   // 0x30
    int serverPrev;                              // 0x34
    int townPrev;                                // 0x38
    int fieldPrev;                               // 0x3c
    int dungeonPrev;                             // 0x40
    int floorPrev;                               // 0x44
    int blockPrev;                               // 0x48
    int enableReset;                             // 0x4c
    int setupMode;                               // 0x50
    int gametype;                                // 0x54
    int inBattle;                                // 0x58
    int inBattleCnt;                             // 0x5c
    float inBattleDist;                          // 0x60
    int gameCnt[3];                              // 0x64
    int gameCntTotal;                            // 0x70
    int gameCntStop;                             // 0x74
    int areaLevel;                               // 0x78
    int pauseFlag;                               // 0x7c
    ccLayer *layer;                              // 0x80
    ccScFade *fade;                              // 0x84
};

struct CCSND_STR_BGM
{   // size 0xc
    short bgm1;                                  // 0x00
    short bgm2;                                  // 0x02
    short fadeTime;                              // 0x04
    short vol1;                                  // 0x06
    short vol2;                                  // 0x08
    short param;                                 // 0x0a
};

struct CCSND_STR
{   // size 0xc
    unsigned int code;                           // 0x00
    char note;                                   // 0x04
    char velocity;                               // 0x05
    char pan;                                    // 0x06
    char loopnum;                                // 0x07
    unsigned short param[2];                     // 0x08
};

struct SQTBL
{   // size 0xc
    int midiPort;                                // 0x00
    int hdPort;                                  // 0x04
    unsigned short vol;                          // 0x08
};

struct ROOMDATA
{   // size 0x4c
    int floor;                                   // 0x00
    int index;                                   // 0x04
    int x;                                       // 0x08
    int y;                                       // 0x0c
    int type;                                    // 0x10
    int size;                                    // 0x14
    int modelIndex;                              // 0x18
    int tpFlag;                                  // 0x1c
    int eventFlag;                               // 0x20
    int dirc;                                    // 0x24
    int nFlag;                                   // 0x28
    int sFlag;                                   // 0x2c
    int eFlag;                                   // 0x30
    int wFlag;                                   // 0x34
    int next0;                                   // 0x38
    int next1;                                   // 0x3c
    int next2;                                   // 0x40
    int next3;                                   // 0x44
    int itemID;                                  // 0x48
};

struct EDITDUNGEON
{   // size 0x18
    int evNumber;                                // 0x00
    int index;                                   // 0x04
    ROOMDATA *roomname;                          // 0x08
    int roomnum;                                 // 0x0c
    GIMMICKDATA *gimname;                        // 0x10
    int gimnum;                                  // 0x14
};

struct WaveData
{   // size 0x18
    char *title;                                 // 0x00
    int category;                                // 0x04
    int fieldType;                               // 0x08
    int bgNum;                                   // 0x0c
    char *comment;                               // 0x10
    int NO;                                      // 0x14
};

struct SQ_FADE
{   // size 0x14
    unsigned char fadeSw;                        // 0x00
    unsigned short per;                          // 0x02
    unsigned short endVol;                       // 0x04
    int rate;                                    // 0x08
    int time;                                    // 0x0c
    int volume;                                  // 0x10
};

struct tagNSPLINEDATA
{   // size 0x1c
    float val;                                   // 0x00
    float a;                                     // 0x04
    float b;                                     // 0x08
    float c;                                     // 0x0c
    float d;                                     // 0x10
    float framespan;                             // 0x14
    int frameno;                                 // 0x18
};

struct SMOKE2D
{   // size 0x10
    int x;                                       // 0x00
    int y;                                       // 0x04
    int speedX;                                  // 0x08
    int speedY;                                  // 0x0c
};

struct ROOM_INFO
{   // size 0x10
    char * *roomobj;                             // 0x00
    unsigned int num;                            // 0x04
    unsigned char exit;                          // 0x08
    float r;                                     // 0x0c
};

struct EVENTAREA_INFO
{   // size 0x54
    int code;                                    // 0x00
    char *wordA;                                 // 0x04
    char *wordB;                                 // 0x08
    char *wordC;                                 // 0x0c
    int server;                                  // 0x10
    int circle;                                  // 0x14
    int enemy;                                   // 0x18
    int item;                                    // 0x1c
    int model;                                   // 0x20
    int flag;                                    // 0x24
    int type;                                    // 0x28
    int bgnum;                                   // 0x2c
    int dungeonNum;                              // 0x30
    int protect[8];                              // 0x34
};

struct MAP_INFO
{   // size 0x3
    unsigned char d;                             // 0x00
    unsigned char next;                          // 0x01
    unsigned char here;                          // 0x02
};

struct ccStreamLoadTbl
{   // size 0x18
    char *name;                                  // 0x00
    ccStream *adrs;                              // 0x04
    short type;                                  // 0x08
    short flag;                                  // 0x0a
    unsigned int gzip;                           // 0x0c
    int ofs;                                     // 0x10
    int size;                                    // 0x14
};

struct GIMMICKDATA
{   // size 0x20
    int floor;                                   // 0x00
    int index;                                   // 0x04
    int x;                                       // 0x08
    int y;                                       // 0x0c
    int type;                                    // 0x10
    int kind;                                    // 0x14
    int flag;                                    // 0x18
    int direc;                                   // 0x1c
};

struct MINIMAP_INFO
{   // size 0x3
    unsigned char size;                          // 0x00
    unsigned char direc;                         // 0x01
    unsigned char flag;                          // 0x02
};

struct ccStreamLoadOnmTbl
{   // size 0x24
    int *param;                                  // 0x00
    STREAMDATA *sd;                              // 0x04
    ccRingBufferTh *rb0;                         // 0x08
    ccStreamReader *rb1;                         // 0x0c
    ccUngzip *ungzip;                            // 0x10
    ccTscb *ungzipTscb;                          // 0x14
    void *buff;                                  // 0x18
    unsigned char rend;                          // 0x1c
    unsigned char gend;                          // 0x1d
    ccStream *ccs;                               // 0x20
};

struct ccSPCRegistry
{   // size 0x2c
    int id;                                      // 0x00
    int partyFlag;                               // 0x04
    int bootParam;                               // 0x08
    short reserveWeapon;                         // 0x0c
    short oldWeapon;                             // 0x0e
    ccEquipment equip;                           // 0x10
    ccSpcChar *charPtr;                          // 0x1c
    ccStream *body;                              // 0x20
    ccStream *weapon;                            // 0x24
    ccStream *weaponNew;                         // 0x28
};

struct STREAMDATA
{   // size 0x14
    char *name;                                  // 0x00
    int ofs;                                     // 0x04
    int size;                                    // 0x08
    short type;                                  // 0x0c
    short flag;                                  // 0x0e
    unsigned int gzip;                           // 0x10
};

struct RAIN
{   // size 0x40
    ccEff *eff;                                  // 0x00
    ccEff *mark;                                 // 0x04
    sceVu0FVECTOR pos;                           // 0x10
    float pos2[4];                               // 0x20
    int anum;                                    // 0x30
    int anum2;                                   // 0x34
    int state;                                   // 0x38
    int flag;                                    // 0x3c
};

struct WORDPARAM
{   // size 0x30
    char *word;                                  // 0x00
    int ID;                                      // 0x04
    int pri;                                     // 0x08
    int fieldType;                               // 0x0c
    int dungeonSize;                             // 0x10
    int weather;                                 // 0x14
    int ground;                                  // 0x18
    int object;                                  // 0x1c
    int areaLevel;                               // 0x20
    int enemyOfs;                                // 0x24
    int itemOfs;                                 // 0x28
    int circleOfs;                               // 0x2c
};

struct GIMPOS
{   // size 0x30
    sceVu0FVECTOR pos;                           // 0x00
    sceVu0FVECTOR dirc;                          // 0x10
    char floor;                                  // 0x20
    char room;                                   // 0x21
    char type;                                   // 0x22
};

struct WARP
{   // size 0x20
    sceVu0FVECTOR pos;                           // 0x00
    int block;                                   // 0x10
};

struct tagQUAD
{   // size 0x60
    float pos[4][4];                             // 0x00
    float face[2][4];                            // 0x40
};

struct ANIM_INFO
{   // size 0x8
    char k;                                      // 0x00
    char r;                                      // 0x01
    unsigned char size;                          // 0x02
    ROOM_INFO *info;                             // 0x04
};

struct SELECTSE
{   // size 0x4
    short charType;                              // 0x00
    short skillID;                               // 0x02
};

struct ccSndStrTbl
{   // size 0x8
    CCSND_STR *strse;                            // 0x00
    CCSND_STR_BGM *strbgm;                       // 0x04
};

struct THUNDER
{   // size 0x18
    ccEff * eff[4];                              // 0x00
    int cnt;                                     // 0x10
    int type;                                    // 0x14
};
void ccThMother( void *data );
void ccSetFileListTown();
void ccSetFileListGcmn();
void ccThExecuteStream( ccTscb *tscb );
void ccSetFileListFieldDel();
void ccSetFileListDungeonDel();
void ccSetFileListCmn();
void ccAddPlayTime();
void ccResetPlayTime();
void ccSetFileListTownDel();
int ccLoadOverlay( int num, char *fn );
void ccSetFileListDungeon();
void ccSetFileListField();
void ccSetFileListDemo();
void ccSetFileListDesktop();
void ccSetFileListToppage();
void ccThDtMenu( void *data );     // retail's SDK image holds it (config/functions.tsv); no header declares it

extern WaveData Wave[];          // wavetbl.cpp
extern unsigned char ResetOpFlg;  // mother.cpp
class WORLD_MAN;
extern WORLD_MAN *worldman;      // mother.cpp
extern ccStreamLoadPlay *strPtr;  // stream.cpp

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern void *overlay_tbl[2];
struct ccFileList;
extern ccFileList happyakuyujunFileList;
extern void *overlay_loadaddr_1;
extern void *overlay_loadaddr_2;

#endif // MOTHER_H

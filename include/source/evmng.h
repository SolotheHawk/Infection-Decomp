// evmng.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef EVMNG_H
#define EVMNG_H

#include "source/sdmng.h"

#include "source/camera.h"
#include "system/font.h"
#include "source/menuwin.h"
#include "sdk/sce.h"

class ccEntryObj;
struct ccEvCamz;
class ccSpcChar;
struct ccEvAreaCode;
struct ccEvEntry;
struct ccEvEntryMc;
struct ccEvTarget;
class ccChar;
class ccTscb;
struct ccSkillParam;
class ccLayer;
class ccMenuWindow;
class ccSprite;
class ccKanji;
class ccFont;
class ccScFade;
class ccNoiz;

class ccEvent
{   // size 0x7e0
public:
    void AddOperate( int num, int except, int sf );
    ccEntryObj *GetNpc( int code );
    short *SetCurrentOpen( short *tbl );
    int Execute( short * &eot, int grp, int ev, int lv );
    void SetEventPos( int floor, int block, int posnum, float dirc, float *pos );
    void Init();
    void CamzInpMain( ccEvCamz *lzp );
    void MenuClr();
    ccSpcChar *GetSpc( int code );
    void CamCtrl();
    ccEntryObj *GetEnemy( int code );
    void ClearCurrentOpen();
    ccEvent();
    void AddAreaCode( ccEvAreaCode *e );
    int CheckOpen( short * &eot, int grp, int ev, int lv );
    void MenuBan();
    void CamzCtrl();
    int CheckOperate( int num, int flag );
    int CheckCurrentOpen( int grp );
    void CamzMovMain( ccEvCamz *lzp );
    void SetEventPoint( int floor, int block, int evnum );
    int AddEntry( ccEvEntry *e );
    void DelOperate( int num, int except, int sf );
    int AddEntryMc( ccEvEntryMc *e );
    int AddTarget( ccEvTarget *e );
    void DelTarget( ccEvTarget *e );
    void DelAreaCode( ccEvAreaCode *e );
    int CheckAreaCode( short c0, short c1, short c2 );
    void CamzInpCtrl();
    void DispInfo( char *str0, char *str1, char *str2 );

    // invented name: retail loads the manager before a constant phase (ccDisableThEvent, ccThEvent)
    void SetEnablePhase( int ph ) { enablePhase = ph; }
    // invented name: retail loads the manager again for it (ccThEvHold)
    int GetBossEntry() { return bossEntry; }
    void SetBossEntry( int n ) { bossEntry = n; }
    // invented name: retail loads the manager and the fade before the counts
    int GetFadeNum() { return fadeNum; }
    // invented name: retail loads the manager before the value (ccRegisterRandomNpc)
    void SetRegistNpc( int n, int code ) { registNpc[n] = code; }
    // invented names: retail loads the manager before the index (ccEntryEventMng)
    ccEvEntry *GetEntry( int n ) { return &entry[n]; }
    ccEvEntryMc *GetEntryMc( int n ) { return &entryMc[n]; }
    ccEvPos *GetEvPos( int n ) { return &evPos[n]; }
    ccEvTarget *GetTarget( int n ) { return &target[n]; }
    void DelEntry( int n ) { entry[n].type = -1; }
    void DelEntryMc( int n ) { entryMc[n].type = -1; }
    // invented name: retail loads the manager before the count (ccRegisterEventMng)
    void AddRegistNpcNum( int n ) { registNpcNum += n; }
    // invented names: retail loads the manager once for each group of stores (ccThEvent)
    void ResetOperateSet()
    {
        operateSet = -1;
        operateTarget = 0;
    }
    void ResetAreaCodeSet()
    {
        areaCodeSet[0] = -1;
        areaCodeSet[1] = -1;
        areaCodeSet[2] = -1;
    }

    int actEvent;                                // 0x00
    int status;                                  // 0x04
    int bossEntry;                               // 0x08
    int enablePhase;                             // 0x0c
    int msgSelect;                               // 0x10
    int msgNum;                                  // 0x14
    int entryNpcNum;                             // 0x18
    int registNpcNum;                            // 0x1c
    short registNpc[16];                         // 0x20
    ccEvTarget target[16];                       // 0x40
    ccEvEntry entry[16];                         // 0x80
    ccEvEntryMc entryMc[16];                     // 0x100
    ccEvAreaCode areaCode[16];                   // 0x180
    ccEvPos evPos[16];                           // 0x1c0
    ccEvPoint evPoint[16];                       // 0x3c0
    ccEvCamCtrl cam;                             // 0x440
    ccEvCurrentOpen currentOpen;                 // 0x750
    unsigned long operate;                       // 0x770
    short operateSet;                            // 0x778
    short areaCodeSet[3];                        // 0x77a
    ccChar *operateTarget;                       // 0x780
    int crisis;                                  // 0x784
    int fadeNum;                                 // 0x788
    int puppetShow;                              // 0x78c
    int entWorldType;                            // 0x790
    int entServer;                               // 0x794
    int entWorldRank;                            // 0x798
    int spcMode[6];                              // 0x79c
    int normalCamID;                             // 0x7b4
    ccTscb *camTscb;                             // 0x7b8
    ccTscb *bossTscb;                            // 0x7bc
    ccTscb *holdTscb;                            // 0x7c0
    float cloak[5];                              // 0x7c4
};

struct ccEvPcMoveChar
{   // size 0xa
    short code;                                  // 0x00
    short typet;                                 // 0x02
    short codet;                                 // 0x04
    short rot;                                   // 0x06
    short dist;                                  // 0x08
};

struct ccEvField
{   // size 0x4
    short town;                                  // 0x00
    short field;                                 // 0x02
};

struct ccEvCamSetCp
{   // size 0x6
    short rot[2];                                // 0x00
    short dist;                                  // 0x04
};

struct ccEvAreaCodeAdd
{   // size 0x2
    short code;                                  // 0x00
};

struct ccEvPcAct
{   // size 0x4
    short code;                                  // 0x00
    short param;                                 // 0x02
};

struct ccEvPcMovePos
{   // size 0x8
    short code;                                  // 0x00
    short p0;                                    // 0x02
    short p1;                                    // 0x04
    short p2;                                    // 0x06
};

struct ccEvAddGold
{   // size 0x4
    short code;                                  // 0x00
    short num;                                   // 0x02
};

struct ccEvCamzSet
{   // size 0xc
    short v0;                                    // 0x00
    short v1;                                    // 0x02
    short v2;                                    // 0x04
    short c0;                                    // 0x06
    short c1;                                    // 0x08
    short c2;                                    // 0x0a
};

struct ccEvCamzInpSet
{   // size 0xe
    short num;                                   // 0x00
    short v0;                                    // 0x02
    short v1;                                    // 0x04
    short v2;                                    // 0x06
    short c0;                                    // 0x08
    short c1;                                    // 0x0a
    short c2;                                    // 0x0c
};

struct ccEvMessage
{   // size 0x2
    short msg;                                   // 0x00
};

struct ccEvBbs
{   // size 0x4
    short thread;                                // 0x00
    short msg;                                   // 0x02
};

struct ccEvMember
{   // size 0x2
    short code;                                  // 0x00
};

struct ccEvPiroCol
{   // size 0x2
    short code;                                  // 0x00
};

struct ccEvTbl
{   // size 0x8
    short *tbl;                                  // 0x00
    char *str;                                   // 0x04
};

struct ccEvCamChgVpChar
{   // size 0x8
    short type;                                  // 0x00
    short code;                                  // 0x02
    short height;                                // 0x04
    short rate;                                  // 0x06
};

struct ccEvPcPosDirect
{   // size 0x8
    short code;                                  // 0x00
    short p0;                                    // 0x02
    short p1;                                    // 0x04
    short p2;                                    // 0x06
};

struct ccEvMail
{   // size 0x2
    short msg;                                   // 0x00
};

struct ccEvSoundCtrl
{   // size 0x8
    short cmd;                                   // 0x00
    short param0;                                // 0x02
    short param1;                                // 0x04
    short param2;                                // 0x06
};

struct ccEvCamSetVpMarker
{   // size 0x2
    short marker;                                // 0x00
};

struct ccEvCondition
{   // size 0x4
    short code;                                  // 0x00
    short skill;                                 // 0x02
};

struct ccEvAffect
{   // size 0x6
    short type;                                  // 0x00
    short code;                                  // 0x02
    short param;                                 // 0x04
};

struct ccEvFade
{   // size 0x4
    short cnt;                                   // 0x00
    short alpha;                                 // 0x02
};

struct ccEvSelect
{   // size 0x4
    short num;                                   // 0x00
    short select;                                // 0x02
};

struct ccEvRoom
{   // size 0x4
    short floor;                                 // 0x00
    short block;                                 // 0x02
};

struct ccEvNumComp
{   // size 0x4
    short num;                                   // 0x00
    short comp;                                  // 0x02
};

struct ccEvFrameRate
{   // size 0x2
    short rate;                                  // 0x00
};

struct ccEvExecStatus
{   // size 0x4
    short index;                                 // 0x00
    short num;                                   // 0x02
};

struct ccEvDungeon
{   // size 0x6
    short town;                                  // 0x00
    short field;                                 // 0x02
    short dungeon;                               // 0x04
};

struct ccEvCamSetVpPos
{   // size 0x6
    short p0;                                    // 0x00
    short p1;                                    // 0x02
    short p2;                                    // 0x04
};

struct ccEvVirus
{   // size 0x2
    short code;                                  // 0x00
};

struct ccEvCamChgCp
{   // size 0x8
    short rot[2];                                // 0x00
    short dist;                                  // 0x04
    short rate;                                  // 0x06
};

struct ccMenuElement
{   // size 0xc
    char *str;                                   // 0x00
    char *strT;                                  // 0x04
    short *data;                                 // 0x08
};

struct ccEvBossSmoke
{   // size 0xa
    short floor;                                 // 0x00
    short block;                                 // 0x02
    short px;                                    // 0x04
    short py;                                    // 0x06
    short pz;                                    // 0x08
};

struct ccEvPcMoveMarker
{   // size 0x4
    short code;                                  // 0x00
    short marker;                                // 0x02
};

struct ccEvNum
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvFlagGrp
{   // size 0x2
    short grp;                                   // 0x00
};

struct ccEnemySkill
{   // size 0x10
    unsigned char atkFlag : 1;                   // 0x00
    unsigned char intFlag : 1;                   // 0x00
    unsigned char rangeFlag : 1;                 // 0x00
    unsigned char costFlag : 1;                  // 0x00
    char atkId;                                  // 0x01
    short skiId;                                 // 0x02
    float percentage;                            // 0x04
    ccSkillParam *skiParam;                      // 0x08
    ccChar *skiTarget;                           // 0x0c
};

struct ccEvPcRot
{   // size 0x6
    short code;                                  // 0x00
    short dirc;                                  // 0x02
    short chg;                                   // 0x04
};

struct ccEvDtItem
{   // size 0x4
    short type;                                  // 0x00
    short id;                                    // 0x02
};

struct ccSkillParam
{   // size 0x38
    char *name;                                  // 0x00
    char *filename;                              // 0x04
    short atk;                                   // 0x08
    short hit;                                   // 0x0a
    ccAttribute attribute;                       // 0x0c
    int condition;                               // 0x18
    float triggerRange;                          // 0x1c
    float targetRange;                           // 0x20
    int targetType;                              // 0x24
    int cost;                                    // 0x28
    int type;                                    // 0x2c
    short level;                                 // 0x30
    short dmgRate;                               // 0x32
    char *str;                                   // 0x34
};

struct ccEvNews
{   // size 0x2
    short news;                                  // 0x00
};

struct ccEvOverlay
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvCamzInpChg
{   // size 0x8
    short num;                                   // 0x00
    short vpRate;                                // 0x02
    short cpRate;                                // 0x04
    short alpha;                                 // 0x06
};

struct ccRtpcGroup
{   // size 0x4
    short gpID;                                  // 0x00
    short gpNum;                                 // 0x02
};

struct ccEvOpenFriendship
{   // size 0x6
    short code;                                  // 0x00
    short num;                                   // 0x02
    short comp;                                  // 0x04
};

struct ccEvItem
{   // size 0xa
    short code;                                  // 0x00
    short category;                              // 0x02
    short id;                                    // 0x04
    short num;                                   // 0x06
    short comp;                                  // 0x08
};

struct ccEvCamSetVpChar
{   // size 0x6
    short type;                                  // 0x00
    short code;                                  // 0x02
    short height;                                // 0x04
};

struct ccEvPcRotChar
{   // size 0x8
    short code;                                  // 0x00
    short typet;                                 // 0x02
    short codet;                                 // 0x04
    short chg;                                   // 0x06
};

struct ccEvSpcCol
{   // size 0xa
    short code;                                  // 0x00
    short r;                                     // 0x02
    short g;                                     // 0x04
    short b;                                     // 0x06
    short rate;                                  // 0x08
};

struct ccEvCamera
{   // size 0xc
    short type;                                  // 0x00
    short code;                                  // 0x02
    short height;                                // 0x04
    short rot[2];                                // 0x06
    short dist;                                  // 0x0a
};

struct ccDtMenu
{   // size 0x234
    int CheckMenuType();
    // invented name: retail loads the menu before the constant (ccEvent::DispInfo)
    void SetExternFlag( int f ) { externFlag = f; }
    // invented name: retail loads the menu before the constant
    void SetOpenReqNum( int n ) { openReqNum = n; }
    short menu;                                  // 0x00
    short menuNext;                              // 0x02
    short menuStatus;                            // 0x04
    short openReqNum;                            // 0x06
    short still;                                 // 0x08
    short proccess;                              // 0x0a
    short waitCount;                             // 0x0c
    short exceptionDisp;                         // 0x0e
    short externFlag;                            // 0x10
    short noiz;                                  // 0x12
    short fade;                                  // 0x14
    short forbid;                                // 0x16
    short dispFlag;                              // 0x18
    int alpha;                                   // 0x1c
    ccLayer *menuLayer;                          // 0x20
    ccMenuWindow *menuWindow;                    // 0x24
    ccSprite *menuWindowA;                       // 0x28
    ccKanji *menuKanji;                          // 0x2c
    ccKanji * settingKanji[4];                   // 0x30
    ccFont *menuFont;                            // 0x40
    ccScFade *menuFade;                          // 0x44
    ccSprite *menuMask;                          // 0x48
    ccNoiz *menuNoiz;                            // 0x4c
    ccMenuList menuListDt[14];                   // 0x50
    ccTscb *tscb;                                // 0x210
    int temp[8];                                 // 0x214
};

struct ccEvPcPos
{   // size 0x4
    short code;                                  // 0x00
    short marker;                                // 0x02
};

struct ccEvTown
{   // size 0x2
    short town;                                  // 0x00
};

struct ccEvAddItem
{   // size 0x8
    short code;                                  // 0x00
    short category;                              // 0x02
    short id;                                    // 0x04
    short num;                                   // 0x06
};

struct ccEvDtList
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvPcMoveRD
{   // size 0x6
    short code;                                  // 0x00
    short rot;                                   // 0x02
    short dist;                                  // 0x04
};

struct ccEvExecFriendship
{   // size 0x4
    short code;                                  // 0x00
    short num;                                   // 0x02
};

struct ccEvPointNum
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvRadiator
{   // size 0x10
    short rtype;                                 // 0x00
    short type;                                  // 0x02
    short code;                                  // 0x04
    short px;                                    // 0x06
    short py;                                    // 0x08
    short pz;                                    // 0x0a
    short dy;                                    // 0x0c
    short dz;                                    // 0x0e
};

struct ccEvWait
{   // size 0x2
    short count;                                 // 0x00
};

struct ccEvRoomBan
{   // size 0x8
    short field;                                 // 0x00
    short dungeon;                               // 0x02
    short floor;                                 // 0x04
    short block;                                 // 0x06
};

struct ccEvCamzType
{   // size 0x4
    short vsType;                                // 0x00
    short csType;                                // 0x02
};

struct ExtCutInData
{   // size 0xc
    int Wid;                                     // 0x00
    int NullFlg;                                 // 0x04
    int ResetFlg;                                // 0x08
};

struct ccEnemyParam
{   // size 0x64
    ccCharParamElement real;                     // 0x00
    ccCharParamElement temp;                     // 0x20
    ccCharParamElement time;                     // 0x40
    short PP;                                    // 0x60
    short PPcount;                               // 0x62
};

struct ccEvMenuReq
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEntryParam
{   // size 0x60
    sceVu0FVECTOR pos;                           // 0x00
    sceVu0FVECTOR dirc;                          // 0x10
    int type;                                    // 0x20
    int id;                                      // 0x24
    int area;                                    // 0x28
    int areaNum;                                 // 0x2c
    int floor;                                   // 0x30
    int block;                                   // 0x34
    int x;                                       // 0x38
    int y;                                       // 0x3c
    int entRoot;                                 // 0x40
    int land;                                    // 0x44
    int param[4];                                // 0x48
};

struct ccEvInput
{   // size 0x2
    short pad;                                   // 0x00 (named so in the retail debug info)
};

struct ccEvOperate
{   // size 0x4
    short num;                                   // 0x00
    short except;                                // 0x02
};

struct ccEvCamChgVpPos
{   // size 0x8
    short p0;                                    // 0x00
    short p1;                                    // 0x02
    short p2;                                    // 0x04
    short rate;                                  // 0x06
};

struct ccEvSetPoint
{   // size 0x6
    short floor;                                 // 0x00
    short block;                                 // 0x02
    short evnum;                                 // 0x04
};

struct ccEnemyThinkParam
{   // size 0x28
    float area;                                  // 0x00
    float territory;                             // 0x04
    float viewRange;                             // 0x08
    float atkRangeA;                             // 0x0c
    float atkRangeB;                             // 0x10
    float atkRangeC;                             // 0x14
    int attackDelay;                             // 0x18
    float maxSpd;                                // 0x1c
    float anmSpd;                                // 0x20
    int targetType;                              // 0x24
};

struct ccEvCamzChg
{   // size 0x10
    short v0;                                    // 0x00
    short v1;                                    // 0x02
    short v2;                                    // 0x04
    short c0;                                    // 0x06
    short c1;                                    // 0x08
    short c2;                                    // 0x0a
    short vpRate;                                // 0x0c
    short cpRate;                                // 0x0e
};

struct ccEnemySkillParam
{   // size 0xe8
    ccSkillParam atc0;                           // 0x00
    ccSkillParam atc1;                           // 0x38
    int mag0;                                    // 0x70
    int mag1;                                    // 0x74
    ccSkillParam ski0;                           // 0x78
    ccSkillParam ski1;                           // 0xb0
};

struct ccEvStream
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvTalkNum
{   // size 0x4
    short code;                                  // 0x00
    short num;                                   // 0x02
};

struct ccEvChangeReq
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvSetPos
{   // size 0xe
    short floor;                                 // 0x00
    short block;                                 // 0x02
    short posnum;                                // 0x04
    short dirc;                                  // 0x06
    short pos[3];                                // 0x08
};

struct ccEvCamChgVpMarker
{   // size 0x4
    short marker;                                // 0x00
    short rate;                                  // 0x02
};

struct ccEvMailMemSave
{   // size 0x4
    short msg;                                   // 0x00
    short code;                                  // 0x02
};

struct ccEvMarker
{   // size 0x6
    short marker;                                // 0x00
    short bounds;                                // 0x02
    short comp;                                  // 0x04
};

struct ccEvMarker2Pos
{   // size 0x4
    short marker;                                // 0x00
    short posnum;                                // 0x02
};

struct CUR_XY
{   // size 0x8
    int X;                                       // 0x00
    int Y;                                       // 0x04
};
void ccClearGtHack();
void ccDisableThEvent();
void ccEventFlagSet( int grp );
void ccEventStream( int num, int mf );
void ccStartThEvent();
void ccThEvent( ccTscb *tscb );
void ccEnableThEvent( int lv );
void ccStartEvent( int vol, int sf );
int ccCheckGtHack();
void ccSetGtHack();
void ccEntryEventMng();
void ccRegisterEventMng( int flag );
void ccStartEventConvert();

extern ccDtMenu *dtMenu;     // evmng.cpp

extern ccEvent *eventMng;          // camera.cpp
class ccEntryCtrl;
extern ccEntryCtrl *g_entCtrl;     // evmng.cpp

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccEvTbl *eventTbl[10];
extern ccEvMsgData ** evMsgTbl[10];
extern ccEvMsgData ** evMsgTblp[10];
extern int gtHackFlag;
extern ccSprite *menuWin;

#endif // EVMNG_H

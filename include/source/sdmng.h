// sdmng.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SDMNG_H
#define SDMNG_H

#include "system/font.h"
#include "source/mcard.h"

struct ccSaveDataInfo;
class ccTscb;
struct ccItemList;
struct ccEquipment;
struct ccSpcParam;

// the controller's button bits, as the assignPAD members hold them (invented
// names)
enum
{
    PADBTN_L2 = 0x0001,
    PADBTN_R2 = 0x0002,
    PADBTN_L1 = 0x0004,
    PADBTN_R1 = 0x0008,
    PADBTN_TRIANGLE = 0x0010,
    PADBTN_CIRCLE = 0x0020,
    PADBTN_CROSS = 0x0040,
    PADBTN_SQUARE = 0x0080,
    PADBTN_SELECT = 0x0100,
    PADBTN_START = 0x0800
};

// equipment types, as the equipment functions take them (invented names):
// 0-5 are the weapon categories, one for each job, then the armour pieces
enum
{
    EQUIP_WEAPON1,
    EQUIP_WEAPON2,
    EQUIP_WEAPON3,
    EQUIP_WEAPON4,
    EQUIP_WEAPON5,
    EQUIP_WEAPON6,
    EQUIP_HEAD,
    EQUIP_BODY,
    EQUIP_ARM,
    EQUIP_LEG
};

// item categories past the equipment types (invented names; 15 holds the
// important items, counted in ccSaveData::impItemList)
enum
{
    ITEM_CATEGORY10 = 10,
    ITEM_CATEGORY11,
    ITEM_CATEGORY12,
    ITEM_CATEGORY13,
    ITEM_CATEGORY14,
    ITEM_CATEGORY_IMPORTANT
};

// the code ccGetItemParam takes (invented name)
#define ITEM_CODE( category, id ) \
    ( ( ( category ) << 16 ) + (unsigned short)( id ) )

// the skills a matching set of armour grants (invented names)
enum
{
    SKILLID_SET_MIXED = 289,    // armour 68/67/66/67 with weapon 8
    SKILLID_SET_60 = 291,       // all four pieces numbered 60
    SKILLID_SET_61 = 292,
    SKILLID_SET_62 = 293,
    SKILLID_SET_63 = 294
};

class ccSaveData
{   // size 0x8530
public:
    // invented name: a character's item list
    ccItemList *GetItemList( int pid ) { return itemList[pid]; }
    // invented name: a gate list mark (retail loads saveData before computing the index)
    int GetGateListMark( int t, int n ) { return gateListMark[t][n]; }
    void DelPlItem( int ca, int iid, int n );
    void InitSpcParam();
    int CheckEventEntry( int num );
    int GetPlItemSlot();
    void SetTradeItemTown();
    void NewMail( int num );
    void SetSpcItemTown();
    int CheckFountain( int w );
    void SetGateRecord( int t, int n );
    void Init( int flag );
    void AddPlItem( int ca, int iid, int n );
    void ClearEventEntry( int num );
    void NewGame( int f );
    void SetSoundEnv();
    int GetEquipmentNum( int id, int type );
    void ChangeEquipment( int id, int type, int e );
    int GetPlItemNum( int ca, int iid );
    void SetSpcBaseMsg();
    void SetTimeIdolRank( int r, char *n, char *t );
    ~ccSaveData();
    int CheckMail( int num );
    void AddLvErosion( int n, float f );
    void ReadNewMail( int num );
    void AddItem( int pid, int ca, int iid, int n );
    void AddSkill( int pid, int n );
    void CheckWriteBbs( int &t, int &m );
    void SetGateList( int t, int n );
    void SetFountain( int w );
    int CheckAreaBan( int field, int dungeon, int floor, int block );
    void ClearAreaBan( int field, int dungeon, int floor, int block );
    void SetDefaultWord();
    void AddFriendship( int sid, int num );
    int CheckTimeIdolRankIn( int t );
    int CheckTradeCount( int charType, int id );
    void InitTradeItem();
    int GetItemSlot( int pid );
    void DelItem( int pid, int ca, int iid, int n );
    int GetItemNum( int pid, int ca, int iid );
    void ConvGame();
    void SetAreaBan( int field, int dungeon, int floor, int block );
    void AddTradeCount( int charType, int id );
    ccSaveData();
    void LoadGame();
    void DelNpcTradeList( int pid, int n );
    void DelSpcTradeList( int pid, int n );

    char plName[24];                             // 0x00
    char plRealName[24];                         // 0x18
    ccItemList itemList[18][40];                 // 0x30
    ccItemList plItemList[99];                   // 0xb70
    char impItemList[320];                       // 0xcfc
    ccItemList spcTradeList[17][16];             // 0xe3c
    ccItemList npcTradeList[48][16];             // 0x127c
    char tpcTradeListSW[24][3];                  // 0x1e7c
    short skillList[18][20];                     // 0x1ec4
    GROWTH_PARAM growth[5];                      // 0x2194
    char talkNum[18];                            // 0x220c
    int partyMemberFlag;                         // 0x2220
    int partyMemberCall;                         // 0x2224
    int partyMemberCallStore;                    // 0x2228
    int partyMemberExp;                          // 0x222c
    int partyMemberSave;                         // 0x2230
    short townMoveFlag;                          // 0x2234
    char dtWallpaper;                            // 0x2236
    char dtBgm;                                  // 0x2237
    int dtWallpaperList[3];                      // 0x2238
    int dtBgmList[3];                            // 0x2244
    int dtStrList[5];                            // 0x2250
    char mailList[512];                          // 0x2264
    short mailOrderList[512];                    // 0x2464
    char webnewsList[128];                       // 0x2864
    char bbsList[128][48];                       // 0x28e4
    int eventEntry[160][6];                      // 0x40e4
    int gateList[5][5];                          // 0x4fe4
    int gateListMark[5][5];                      // 0x5048
    int gateRecord[5][20];                       // 0x50ac
    int wordList[15];                            // 0x523c
    short gateOrderList[5][64];                  // 0x5278
    long eventFlag[512];                         // 0x54f8
    char eventStatus[80];                        // 0x64f8
    char areaBan[32][4];                         // 0x6548
    int protectArea[5];                          // 0x65c8
    int fountainRecord[100];                     // 0x65dc
    short fountainNum;                           // 0x676c
    short erosion;                               // 0x676e
    char newGameFlag;                            // 0x6770
    char plcol;                                  // 0x6771
    char crisis;                                 // 0x6772
    char tactics;                                // 0x6773
    char timeIdolRank;                           // 0x6774
    char timeIdolRankStr[5][2][20];              // 0x6775
    char hyProccess[8][4];                       // 0x683d
    unsigned char hyItem;                        // 0x685d
    short drainCount;                            // 0x685e
    short drainEvolution;                        // 0x6860
    short areaCount;                             // 0x6862
    short circleCount;                           // 0x6864
    short circleCompleteFieldCount;              // 0x6866
    short circleCompleteDungeonCount;            // 0x6868
    char pcTradeCount[77];                       // 0x686a
    char enemyKillCount[313];                    // 0x68b7
    short enemyKillArea[313][4];                 // 0x69f0
    int partyTime[17];                           // 0x73b8
    int spcPresent[17];                          // 0x73fc
    short itemBoxCount;                          // 0x7440
    short itemObjCount;                          // 0x7442
    short symbolCount;                           // 0x7444
    short pucciFoodCount[20];                    // 0x7446
    short itemIdolCount;                         // 0x746e
    short fountainCount[2];                      // 0x7470
    short inuCount[9];                           // 0x7474
    ccSpcParam spcParam[18];                     // 0x7488
    int playTime;                                // 0x8400
    short assignPADaction;                       // 0x8404
    short assignPADpersonal;                     // 0x8406
    short assignPADchat;                         // 0x8408
    short assignPADoption;                       // 0x840a
    short assignPADmap;                          // 0x840c
    short assignPADok;                           // 0x840e
    short assignPADcancel;                       // 0x8410
    short assignPADcamIn;                        // 0x8412
    short assignPADcamOut;                       // 0x8414
    short assignPADcamReset;                     // 0x8416
    short assignPADcamMode;                      // 0x8418
    short screenX;                               // 0x841a
    short screenY;                               // 0x841c
    short mainVol;                               // 0x841e
    short seVol;                                 // 0x8420
    short bgmVol;                                // 0x8422
    short output;                                // 0x8424
    char lastTown;                               // 0x8426
    char drainDemo;                              // 0x8427
    char vibration;                              // 0x8428
    char camType;                                // 0x8429
    char clearFlag;                              // 0x842a
    char parodyFlag;                             // 0x842b
    char voice;                                  // 0x842c
    char mapMode[3];                             // 0x842d
    char strWinMode;                             // 0x8430
    char cameraMode;                             // 0x8431
    char reserved[250];                          // 0x8432
    // invented names: inline bit tests (ccSpcCheckLevelUp)
    int CheckPartyMember( int n ) { return partyMemberFlag & ( 1 << n ); }
    int CheckPartyMemberExp( int n ) { return partyMemberExp & ( 1 << n ); }
};

class ccSaveSys
{   // size 0x2b8
public:
    void LoadInfoPrevReq( int pn );
    void LoadDataReq( int fn );
    void NextProccess( int sel );
    int CheckRightInfo( ccSaveDataInfo *inf );
    void LoadDataPrevReq( int fn );
    ccSaveSys();
    void InitInfo();
    void SaveSelectReq();
    void MainProccess();
    void LoadSelectReq();
    void StartReq( int op );
    void BootCheckProccess();
    void SaveDataReq( int fn );
    char *GetMessage( int pn );
    void BootCheckReq();
    void LoadInfoReq( int pn );
    void SlotSelectReq();
    void EndReq();

    ccSaveDataInfo info[12];                     // 0x00
    ccSaveDataInfo infoPrev[12];                 // 0x150
    int port;                                    // 0x2a0
    int fileNum;                                 // 0x2a4
    int result;                                  // 0x2a8
    int proccess;                                // 0x2ac
    int operate;                                 // 0x2b0
    ccTscb *tscb;                                // 0x2b4
};

struct ccBattleEffect
{   // size 0xa
    short drainHP;                               // 0x00
    short drainSP;                               // 0x02
    short critical;                              // 0x04
    short dying;                                 // 0x06
    short invincible;                            // 0x08
};

struct ccEquipmentParam
{   // size 0x48
    char *name;                                  // 0x00
    char *ccsname;                               // 0x04
    short auraSW;                                // 0x08
    ccCharParamElement elm;                      // 0x0a
    ccBattleEffect beff;                         // 0x2a
    int code;                                    // 0x34
    short level;                                 // 0x38
    short skillID[3];                            // 0x3a
    int price;                                   // 0x40
    char *str;                                   // 0x44
};

struct ccSpcParamData
{   // size 0x5c
    ccCharBaseParam base;                        // 0x00
    short maxHP;                                 // 0x24
    short maxSP;                                 // 0x26
    ccCharParamElement elm;                      // 0x28
    ccEquipment equipment;                       // 0x48
    float velocity;                              // 0x54
    short job;                                   // 0x58
    short friendship;                            // 0x5a
};

struct ccTradeList
{   // size 0x8
    ccItemList lst;                              // 0x00
    int sw;                                      // 0x04
};

struct ccItemParam
{   // size 0x14
    char *name;                                  // 0x00
    int code;                                    // 0x04
    int skillID;                                 // 0x08
    int price;                                   // 0x0c
    char *str;                                   // 0x10
};

struct ccEvMsgData
{   // size 0xc
    int emode;                                   // 0x00
    char *name;                                  // 0x04
    char *str;                                   // 0x08
};
int ccGetItemIcon( int category, int  );
int ccGetItemEditCode( int code );
int ccGetItemPrice( ccItemList *il );
int ccGetItemTradeRate( short *tbl, int category, int id );
int ccGetEquipmentNum( ccEquipment *eq, int type );
void ccChangeEquipment( ccEquipment *eq, short *sl, int type, int e, ccSpcParam *d );
int ccCheckSkillCount( ccEquipment *eq, int sn, ccSpcParam *d );
char *ccGetItemName( ccItemList *il );
int ccGetItemPrice( int category, int id );
void ccAddSkill( short *sl, int n );
void ccDelSkill( short *sl, int n );
char *ccGetItemComment( int category, int id );
char *ccGetItemName( int category, int id );
int ccGetItemIcon( ccItemList *il );

extern ccSaveData *saveData;     // font.cpp
extern int ORIGINAL_WALL_1;      // sdmng.cpp
extern int MAX_WAVE_NUM;         // wavetbl.cpp
extern ccSpcParamData charTbl[]; // chartbl.cpp
// charitem.cpp
extern ccItemList playerDefaultItemList[24];
extern ccItemList playerDefaultImportantItemList[24];
extern ccItemList spcDefaultItemList[18][10];
extern short f_limitTbl[20];     // sdmng.cpp

#endif // SDMNG_H

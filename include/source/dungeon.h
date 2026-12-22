// dungeon.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef DUNGEON_H
#define DUNGEON_H

#include "system/libcc3d.h"
#include "source/mother.h"
#include "sdk/sce.h"

class ccEff;
struct ROOMDATA;
struct ROOM_INFO;
class FOOT;
class ccCoord;
struct BLOCKOBJECT_INFO;
class SNOW;
class ccClutChunk;
class ccStream;
class ccClump;
class ccAnm;
class ccDirectLight;
class ROOMLIGHT;
class ccClutRoll;
class ccTexChunk;
struct GIMPOS;
struct EDITDUNGEON;
class ccDistantLight;
class ccMask;
class ccKanji;
class ccBltGrpChunk;
class FIREFLY;
class LEAF;
class ccOmniLight;
struct MAP_INFO;

class DUNGEON
{   // size 0xd3910
public:
    void SetMagicCircle();
    void EntryBreakObject();
    void CloseDoor2( int , int  );
    void RoomSelect( float *nxt, int floor, int block );
    void SetCenter( float x, float y );
    float GetHeight( float , float  );
    void SetAllGim( int idx );
    void ClearRoom();
    void Generate();
    void SetObject( int lvl, int idx );
    void EntryBreakObjectMain( char *name, int gimID );
    void SetAnmObject( int lvl, int idx );
    void CloseDoor( int lvl, int idx );
    void AddCenter( float x, float y );
    void MoveDoor( int here );
    void MakeRealMap();
    void DeleteRoom( int lvl, int idx );
    void SetWater( int lvl, int idx );
    int GotoNextRoom( float *nxt, float *now );
    void Draw();
    DUNGEON( int c );
    ~DUNGEON();
    int GetNearDoorPosition( float *nxt, float *now, int floor, int block );
    void SetLight( int lvl, int idx );
    void DrawEff();
    void ChangeClut( ccEff *eff, char *add );
    void SetDoor( int lvl, int idx );
    void MakeRoom( ROOMDATA *roomdata, ROOM_INFO *info, int num );
    int MakeMiniMap( int here );
    void SetClutList( char *add );
    void SetIDOL();
    void DrawWater();
    void GetStartPosition( float *p );
    void MakeFloor();
    int ShowMap();
    void SetRoom( int lvl, int idx );
    void GetRoom2DPos( int *pos2d );
    void SetItemBox();
    void MakeRoom( int idx, FOOT *foot, ROOM_INFO *info, int num );
    void DrawBG( int here );
    int CheckEntryCircle( int lvl, int idx );
    void DrawMap();
    void OpenDoor( int lvl, int idx );
    void EntryObject( ccCoord *coord, int lvl, int idx, char *name, int num );
    void GetBanRoom( BLOCKOBJECT_INFO *info );
    int CheckEntryItemBox( int lvl, int idx );
    // invented names: retail loads the level, and the room it leads down to, before ChangeScene's constants
    // (WORLD_MAN::Enter)
    int GetLevel() { return level; }
    int GetDownRoom() { return DownRoom[level]; }
    // invented name (defined in dungeon.cpp)
    void ChangeDungeonClut( ccClump *clump );
    int GetGimPos( int kind );
    void ChangeFieldClut( ccAnm *anm );
    void ChangeDungeonClut( ccAnm *anm );
    void DoorSe( float *pos );
    int GetRoomNumber( float *p );
    void AddGimPos( float *p, float *dirc, int room, int kind );
    void SetFogParam( float *normal, float *hacked );

    int code;                                    // 0x00
    int level;                                   // 0x04
    int nowLevel;                                // 0x08
    int dungeonDirec;                            // 0x0c
    int type;                                    // 0x10
    int isEventArea;                             // 0x14
    int floorRoomNum;                            // 0x18
    int CloseStart;                              // 0x1c
    int lockNum;                                 // 0x20
    int lockOff;                                 // 0x24
    int doorAnm;                                 // 0x28
    int doorFlag;                                // 0x2c
    int symFlag;                                 // 0x30
    int symFloor;                                // 0x34
    int symBlock;                                // 0x38
    int gimIdx;                                  // 0x3c
    int ishack;                                  // 0x40
    int lakeFlag;                                // 0x44
    int stillOpenDoor;                           // 0x48
    int roomEnterFlag;                           // 0x4c
    unsigned int fog;                            // 0x50
    SNOW * fire[60];                             // 0x54
    float *fogParam;                             // 0x144
    int fogIndex;                                // 0x148
    ccClutChunk * clut0[64];                     // 0x14c
    ccClutChunk * clut1[64];                     // 0x24c
    ccStream *effccs;                            // 0x34c
    ccClump * BG[5];                             // 0x350
    ccAnm * water[3];                            // 0x364
    ccDirectLight *directLight;                  // 0x370
    ROOMLIGHT * roomlight[32];                   // 0x374
    ccAnm * door[4];                             // 0x3f4
    ccClutRoll *clutAnm;                         // 0x404
    ccTexChunk *texChunk;                        // 0x408
    ccTexChunkDesc desc;                         // 0x40c
    GIMPOS *gimPos;                              // 0x424
    int directNum;                               // 0x428
    int mapHideFlag;                             // 0x42c
    MAP_INFO realmap[10][80][80];                // 0x430
    ccAnm * room[10][15];                        // 0x2f230
    float rotate[10][15];                        // 0x2f488
    float pos[10][15][4];                        // 0x2f6e0
    ANIM_INFO animIdx[10][15];                   // 0x30040
    char flag[10][15];                           // 0x304f0
    float startpos[2][10][4] __attribute__( ( aligned( 16 ) ) ); // 0x30590
    MINIMAP_INFO minimap[10][15];                // 0x306d0
    ROOMDATA roomdata[150];                      // 0x30894
    EDITDUNGEON *edit;                           // 0x3351c
    float center[4];                             // 0x33520
    ccDistantLight * envLight[2];                // 0x33530
    unsigned char smallmap[10][256][256];        // 0x33538
    int UpRoom[10];                              // 0xd3538
    int DownRoom[10];                            // 0xd3560
    ccClump * object[10];                        // 0xd3588
    ccAnm * anmobj[10];                          // 0xd35b0
    ccAnm * anmobj2[10];                         // 0xd35d8
    float anmPos[10][4];                         // 0xd3600
    float anmRot[10][4];                         // 0xd36a0
    float watPos[10][4];                         // 0xd3740
    float watRot[10][4];                         // 0xd37e0
    ccClump *blockObject;                        // 0xd3880
    ccStream *ccs;                               // 0xd3884
    ccStream *spccs;                             // 0xd3888
    ccMask *map;                                 // 0xd388c
    ccMask *map1;                                // 0xd3890
    ccMask *map2;                                // 0xd3894
    ccMask *map3;                                // 0xd3898
    ccKanji * kanji[2];                          // 0xd389c
    ccBltGrpChunk *objTexGrp;                    // 0xd38a4
    FIREFLY * firefly[5];                        // 0xd38a8
    ccAnm *tree;                                 // 0xd38bc
    LEAF * leaf[20];                             // 0xd38c0
};

class ROOMLIGHT
{   // size 0x40
public:
    ROOMLIGHT()
    {
        use = 0;
        patNum = 0;
        patNum2 = 0;
        eff = 0;
        eff2 = 0;
        light = 0;
    }
    ~ROOMLIGHT();
    // invented names (defined in dungeon.cpp)
    void SetLamp( ccCoord *coord, ccStream *stream, char const *name,
        float x, float y, float z, unsigned int col );
    void SetFlame( ccCoord *coord, ccStream *stream, char const *name,
        float x, float y, float z );
    void SetFlame2( ccCoord *coord, ccStream *stream, char const *name,
        float x, float y, float z );
    // invented name (defined in dungeon.cpp)
    void Draw();

    int patNum;                                  // 0x00
    int patNum2;                                 // 0x04
    sceVu0FVECTOR effPos;                        // 0x10
    float effPos2[4];                            // 0x20
    ccEff *eff;                                  // 0x30
    ccEff *eff2;                                 // 0x34
    ccOmniLight *light;                          // 0x38
    int use;                                     // 0x3c
};

class FOOT
{   // size 0x60
public:
    FOOT( int level, MAP_INFO (*RealMap)[80][80] );
    int Move( int level, int d, MAP_INFO (*RealMap)[80][80], int flag, int  );
    unsigned char CheckDirection( int level, MAP_INFO (*RealMap)[80][80] );
    FOOT( int level, int n, int xpos, int ypos, int s, unsigned char d, MAP_INFO (*RealMap)[80][80] );

    int x;                                       // 0x00
    int y;                                       // 0x04
    unsigned char direc;                         // 0x08
    unsigned char back;                          // 0x09
    int live;                                    // 0x0c
    unsigned char size;                          // 0x10
    unsigned char exitSize[4];                   // 0x11
    int exitNum;                                 // 0x18
    int nextX[4];                                // 0x1c
    int nextY[4];                                // 0x2c
    sceVu0FVECTOR pos;                           // 0x40
    int roomNumber;                              // 0x50
    unsigned char oldDirec;                      // 0x54
};

struct DUNGEON_ATTRB
{   // size 0x8
    int tpFlag;                                  // 0x00
    int dungeonType;                             // 0x04
};

struct KUJIRA_SMOKE
{   // size 0x20
    sceVu0FVECTOR pos;                           // 0x00
    int cnt;                                     // 0x10
};

struct BLOCKOBJECT_INFO
{   // size 0xc
    int lvl;                                     // 0x00
    int roomNum;                                 // 0x04
    int prevRoom;                                // 0x08
};
EDITDUNGEON *GetEditDungeonPtr( int val );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char *sroom_obj_infoA5[1];
extern char *sroom_obj_infoA6[1];
extern char *mroom_obj_infoA5[1];
extern char *mroom_obj_infoA6[1];
extern char *lroom_obj_infoA5[1];
extern char *lroom_obj_infoA6[1];
extern char *sroom_obj_infoB5[1];
extern char *sroom_obj_infoB6[1];
extern char *mroom_obj_infoB5[1];
extern char *mroom_obj_infoB6[1];
extern char *lroom_obj_infoB5[1];
extern char *lroom_obj_infoB6[1];
extern char *sroom_obj_infoC5[1];
extern char *sroom_obj_infoC6[1];
extern char *mroom_obj_infoC5[1];
extern char *mroom_obj_infoC6[1];
extern char *lroom_obj_infoC5[1];
extern char *lroom_obj_infoC6[1];
extern char *sroom_obj_infoX1[2];
extern char *sroom_obj_infoX2[2];
extern char *sroom_obj_infoX3[2];
extern char *sroom_obj_infoX4[2];
extern char *sroom_obj_infoX5[1];
extern char *sroom_obj_infoX6[1];
extern char *mroom_obj_infoX5[1];
extern char *mroom_obj_infoX6[1];
extern char *lroom_obj_infoX5[1];
extern char *lroom_obj_infoX6[1];
extern char *sroom_obj_info45[1];
extern char *sroom_obj_info46[1];
extern char *mroom_obj_info45[1];
extern char *mroom_obj_info46[1];
extern char *lroom_obj_info45[1];
extern char *lroom_obj_info46[1];
extern char *sroom_obj_infoA0[5];
extern char *sroom_obj_infoA1[5];
extern char *sroom_obj_infoA2[5];
extern char *sroom_obj_infoA3[4];
extern char *sroom_obj_infoA4[4];
extern char *mroom_obj_infoA0[6];
extern char *mroom_obj_infoA1[8];
extern char *mroom_obj_infoA2[8];
extern char *mroom_obj_infoA3[7];
extern char *mroom_obj_infoA4[7];
extern char *lroom_obj_infoA0[7];
extern char *lroom_obj_infoA1[7];
extern char *lroom_obj_infoA2[7];
extern char *lroom_obj_infoA3[6];
extern char *lroom_obj_infoA4[6];
extern char *lroom_obj_infoA0_2[7];
extern char *lroom_obj_infoA1_2[10];
extern char *lroom_obj_infoA2_2[11];
extern char *lroom_obj_infoA3_2[11];
extern char *lroom_obj_infoA4_2[10];
extern ROOM_INFO sroom_infoA[23];
extern ROOM_INFO mroom_infoA[23];
extern ROOM_INFO lroom_infoA[23];
extern ROOM_INFO lroom_infoA_2[23];
extern char *sroom_obj_infoB0[5];
extern char *sroom_obj_infoB1[5];
extern char *sroom_obj_infoB2[5];
extern char *sroom_obj_infoB3[4];
extern char *sroom_obj_infoB4[4];
extern char *mroom_obj_infoB0[6];
extern char *mroom_obj_infoB1[8];
extern char *mroom_obj_infoB2[8];
extern char *mroom_obj_infoB3[7];
extern char *mroom_obj_infoB4[7];
extern char *lroom_obj_infoB0[7];
extern char *lroom_obj_infoB1[7];
extern char *lroom_obj_infoB2[7];
extern char *lroom_obj_infoB3[6];
extern char *lroom_obj_infoB4[6];
extern char *lroom_obj_infoB0_2[12];
extern char *lroom_obj_infoB1_2[10];
extern char *lroom_obj_infoB2_2[16];
extern char *lroom_obj_infoB3_2[11];
extern char *lroom_obj_infoB4_2[10];
extern ROOM_INFO sroom_infoB[23];
extern ROOM_INFO mroom_infoB[23];
extern ROOM_INFO lroom_infoB[23];
extern ROOM_INFO lroom_infoB_2[23];
extern char *sroom_obj_infoC0[5];
extern char *sroom_obj_infoC1[5];
extern char *sroom_obj_infoC2[5];
extern char *sroom_obj_infoC3[4];
extern char *sroom_obj_infoC4[4];
extern char *mroom_obj_infoC0[7];
extern char *mroom_obj_infoC1[8];
extern char *mroom_obj_infoC2[8];
extern char *mroom_obj_infoC3[7];
extern char *mroom_obj_infoC4[7];
extern char *lroom_obj_infoC0[7];
extern char *lroom_obj_infoC1[7];
extern char *lroom_obj_infoC2[7];
extern char *lroom_obj_infoC3[6];
extern char *lroom_obj_infoC4[6];
extern char *lroom_obj_infoC0_2[12];
extern char *lroom_obj_infoC1_2[10];
extern char *lroom_obj_infoC2_2[13];
extern char *lroom_obj_infoC3_2[11];
extern char *lroom_obj_infoC4_2[10];
extern ROOM_INFO sroom_infoC[23];
extern ROOM_INFO mroom_infoC[23];
extern ROOM_INFO lroom_infoC[23];
extern ROOM_INFO lroom_infoC_2[23];
extern char *sroom_obj_infoX0[6];
extern char *mroom_obj_infoX0[4];
extern char *mroom_obj_infoX1[3];
extern char *mroom_obj_infoX2[3];
extern char *mroom_obj_infoX3[3];
extern char *mroom_obj_infoX4[3];
extern char *lroom_obj_infoX0[4];
extern char *lroom_obj_infoX1[3];
extern char *lroom_obj_infoX2[3];
extern char *lroom_obj_infoX3[3];
extern char *lroom_obj_infoX4[3];
extern ROOM_INFO sroom_infoX[23];
extern ROOM_INFO mroom_infoX[23];
extern ROOM_INFO lroom_infoX[23];
extern char *sroom_obj_info40[5];
extern char *sroom_obj_info41[5];
extern char *sroom_obj_info42[5];
extern char *sroom_obj_info43[4];
extern char *sroom_obj_info44[4];
extern char *mroom_obj_info40[7];
extern char *mroom_obj_info41[8];
extern char *mroom_obj_info42[8];
extern char *mroom_obj_info43[7];
extern char *mroom_obj_info44[7];
extern char *lroom_obj_info40[7];
extern char *lroom_obj_info41[7];
extern char *lroom_obj_info42[7];
extern char *lroom_obj_info43[6];
extern char *lroom_obj_info44[6];
extern char *lroom_obj_info40_2[12];
extern char *lroom_obj_info41_2[10];
extern char *lroom_obj_info42_2[13];
extern char *lroom_obj_info43_2[11];
extern char *lroom_obj_info44_2[10];
extern ROOM_INFO sroom_info4[23];
extern ROOM_INFO mroom_info4[23];
extern ROOM_INFO lroom_info4[23];
extern ROOM_INFO lroom_info4_2[23];
extern char *sroom_obj_infoE0[6];
extern char *sroom_obj_infoE1[6];
extern char *sroom_obj_infoE2[6];
extern char *sroom_obj_infoE3[6];
extern char *sroom_obj_infoE4[6];
extern char *sroom_obj_infoE5[6];
extern char *sroom_obj_infoE6[6];
extern char *mroom_obj_infoE0[6];
extern char *mroom_obj_infoE1[6];
extern char *mroom_obj_infoE2[6];
extern char *mroom_obj_infoE3[6];
extern char *mroom_obj_infoE4[6];
extern char *mroom_obj_infoE5[6];
extern char *mroom_obj_infoE6[6];
extern char *lroom_obj_infoE0[6];
extern char *lroom_obj_infoE1[6];
extern char *lroom_obj_infoE2[6];
extern char *lroom_obj_infoE3[6];
extern char *lroom_obj_infoE4[6];
extern char *lroom_obj_infoE5[6];
extern char *lroom_obj_infoE6[6];
extern ROOM_INFO sroom_infoE0[23];
extern ROOM_INFO mroom_infoE0[23];
extern ROOM_INFO lroom_infoE0[23];
extern char *sroom_obj_infoE01[6];
extern char *sroom_obj_infoE11[6];
extern char *sroom_obj_infoE21[6];
extern char *sroom_obj_infoE31[6];
extern char *sroom_obj_infoE41[6];
extern char *sroom_obj_infoE51[3];
extern char *sroom_obj_infoE61[3];
extern char *mroom_obj_infoE01[6];
extern char *mroom_obj_infoE11[6];
extern char *mroom_obj_infoE21[6];
extern char *mroom_obj_infoE31[6];
extern char *mroom_obj_infoE41[6];
extern char *mroom_obj_infoE51[6];
extern char *mroom_obj_infoE61[6];
extern char *lroom_obj_infoE01[6];
extern char *lroom_obj_infoE11[6];
extern char *lroom_obj_infoE21[6];
extern char *lroom_obj_infoE31[6];
extern char *lroom_obj_infoE41[6];
extern char *lroom_obj_infoE51[6];
extern char *lroom_obj_infoE61[6];
extern ROOM_INFO sroom_infoE1[23];
extern ROOM_INFO mroom_infoE1[23];
extern ROOM_INFO lroom_infoE1[23];
extern char *sroom_obj_infoE02[6];
extern char *sroom_obj_infoE12[6];
extern char *sroom_obj_infoE22[6];
extern char *sroom_obj_infoE32[6];
extern char *sroom_obj_infoE42[6];
extern char *sroom_obj_infoE52[6];
extern char *sroom_obj_infoE62[6];
extern char *mroom_obj_infoE02[6];
extern char *mroom_obj_infoE12[6];
extern char *mroom_obj_infoE22[6];
extern char *mroom_obj_infoE32[6];
extern char *mroom_obj_infoE42[6];
extern char *mroom_obj_infoE52[6];
extern char *mroom_obj_infoE62[6];
extern char *lroom_obj_infoE02[6];
extern char *lroom_obj_infoE12[6];
extern char *lroom_obj_infoE22[6];
extern char *lroom_obj_infoE32[6];
extern char *lroom_obj_infoE42[6];
extern char *lroom_obj_infoE52[6];
extern char *lroom_obj_infoE62[6];
extern ROOM_INFO sroom_infoE2[23];
extern ROOM_INFO mroom_infoE2[23];
extern ROOM_INFO lroom_infoE2[23];
extern char *sroom_obj_infoE04[6];
extern char *sroom_obj_infoE14[6];
extern char *sroom_obj_infoE24[6];
extern char *sroom_obj_infoE34[6];
extern char *sroom_obj_infoE44[6];
extern char *sroom_obj_infoE54[6];
extern char *sroom_obj_infoE64[6];
extern char *mroom_obj_infoE04[6];
extern char *mroom_obj_infoE14[6];
extern char *mroom_obj_infoE24[6];
extern char *mroom_obj_infoE34[6];
extern char *mroom_obj_infoE44[6];
extern char *mroom_obj_infoE54[6];
extern char *mroom_obj_infoE64[6];
extern char *lroom_obj_infoE04[6];
extern char *lroom_obj_infoE14[6];
extern char *lroom_obj_infoE24[6];
extern char *lroom_obj_infoE34[6];
extern char *lroom_obj_infoE44[6];
extern char *lroom_obj_infoE54[6];
extern char *lroom_obj_infoE64[6];
extern ROOM_INFO sroom_infoE4[23];
extern ROOM_INFO mroom_infoE4[23];
extern ROOM_INFO lroom_infoE4[23];
extern ROOMDATA D0001_room[10];
extern GIMMICKDATA D0001_gim[15];
extern ROOMDATA D0021_room[20];
extern GIMMICKDATA D0021_gim[10];
extern ROOMDATA D0031_room[38];
extern GIMMICKDATA D0031_gim[10];
extern ROOMDATA D0041_room[17];
extern GIMMICKDATA D0041_gim[5];
extern ROOMDATA D0051_room[35];
extern GIMMICKDATA D0051_gim[5];
extern ROOMDATA D0061_room[22];
extern GIMMICKDATA D0061_gim[10];
extern ROOMDATA D0071_room[17];
extern GIMMICKDATA D0071_gim[5];
extern ROOMDATA D0081_room[16];
extern GIMMICKDATA D0081_gim[2];
extern ROOMDATA D0091_room[26];
extern GIMMICKDATA D0091_gim[5];
extern ROOMDATA D0101_room[27];
extern GIMMICKDATA D0101_gim[6];
extern ROOMDATA D0111_room[21];
extern GIMMICKDATA D0111_gim[6];
extern ROOMDATA D0121_room[41];
extern GIMMICKDATA D0121_gim[1];
extern ROOMDATA D0151_room[56];
extern GIMMICKDATA D0151_gim[5];
extern ROOMDATA D0161_room[21];
extern GIMMICKDATA D0161_gim[5];
extern ROOMDATA D0171_room[45];
extern GIMMICKDATA D0171_gim[10];
extern ROOMDATA D0181_room[21];
extern GIMMICKDATA D0181_gim[9];
extern ROOMDATA D0201_room[42];
extern GIMMICKDATA D0201_gim[18];
extern ROOMDATA D0211_room[26];
extern GIMMICKDATA D0211_gim[5];
extern ROOMDATA D0221_room[21];
extern GIMMICKDATA D0221_gim[11];
extern ROOMDATA D0241_room[18];
extern GIMMICKDATA D0241_gim[6];
extern ROOMDATA D0251_room[33];
extern GIMMICKDATA D0251_gim[6];
extern ROOMDATA D0261_room[31];
extern GIMMICKDATA D0261_gim[2];
extern ROOMDATA D0271_room[34];
extern GIMMICKDATA D0271_gim[4];
extern ROOMDATA D0291_room[28];
extern GIMMICKDATA D0291_gim[16];
extern ROOMDATA D0301_room[23];
extern GIMMICKDATA D0301_gim[15];
extern ROOMDATA D0311_room[25];
extern GIMMICKDATA D0311_gim[13];
extern ROOMDATA D0321_room[29];
extern GIMMICKDATA D0321_gim[25];
extern ROOMDATA D0331_room[21];
extern GIMMICKDATA D0331_gim[12];
extern ROOMDATA D0341_room[35];
extern GIMMICKDATA D0341_gim[16];
extern ROOMDATA D0351_room[32];
extern GIMMICKDATA D0351_gim[9];
extern ROOMDATA D0361_room[31];
extern GIMMICKDATA D0361_gim[18];
extern ROOMDATA D0371_room[53];
extern GIMMICKDATA D0371_gim[26];
extern ROOMDATA D0391_room[34];
extern GIMMICKDATA D0391_gim[12];
extern ROOMDATA D0401_room[28];
extern GIMMICKDATA D0401_gim[10];
extern ROOMDATA D0411_room[30];
extern GIMMICKDATA D0411_gim[12];
extern ROOMDATA D0421_room[18];
extern GIMMICKDATA D0421_gim[14];
extern ROOMDATA D0431_room[25];
extern GIMMICKDATA D0431_gim[8];
extern ROOMDATA D0441_room[29];
extern GIMMICKDATA D0441_gim[7];
extern ROOMDATA D0451_room[29];
extern GIMMICKDATA D0451_gim[7];
extern ROOMDATA D0461_room[23];
extern GIMMICKDATA D0461_gim[4];
extern ROOMDATA D0471_room[30];
extern GIMMICKDATA D0471_gim[6];
extern ROOMDATA D0481_room[25];
extern GIMMICKDATA D0481_gim[3];
extern ROOMDATA D0491_room[25];
extern GIMMICKDATA D0491_gim[2];
extern ROOMDATA D0501_room[26];
extern GIMMICKDATA D0501_gim[2];
extern ROOMDATA D0511_room[33];
extern GIMMICKDATA D0511_gim[8];
extern ROOMDATA D0521_room[23];
extern GIMMICKDATA D0521_gim[5];
extern ROOMDATA D0531_room[37];
extern GIMMICKDATA D0531_gim[5];
extern ROOMDATA D0541_room[22];
extern GIMMICKDATA D0541_gim[11];
extern ROOMDATA D0551_room[42];
extern GIMMICKDATA D0551_gim[8];
extern ROOMDATA D0561_room[26];
extern GIMMICKDATA D0561_gim[2];
extern ROOMDATA D0571_room[25];
extern GIMMICKDATA D0571_gim[1];
extern ROOMDATA D0591_room[26];
extern GIMMICKDATA D0591_gim[15];
extern ROOMDATA D0601_room[21];
extern GIMMICKDATA D0601_gim[11];
extern ROOMDATA D0611_room[24];
extern GIMMICKDATA D0611_gim[8];
extern ROOMDATA D0621_room[19];
extern GIMMICKDATA D0621_gim[4];
extern ROOMDATA D0631_room[19];
extern GIMMICKDATA D0631_gim[4];
extern ROOMDATA D0641_room[27];
extern GIMMICKDATA D0641_gim[13];
extern ROOMDATA D0651_room[22];
extern GIMMICKDATA D0651_gim[6];
extern ROOMDATA D0661_room[40];
extern GIMMICKDATA D0661_gim[3];
extern ROOMDATA D0671_room[25];
extern GIMMICKDATA D0671_gim[4];
extern ROOMDATA D0681_room[42];
extern GIMMICKDATA D0681_gim[5];
extern ROOMDATA D0691_room[36];
extern GIMMICKDATA D0691_gim[5];
extern ROOMDATA D0701_room[34];
extern GIMMICKDATA D0701_gim[3];
extern ROOMDATA D0711_room[38];
extern GIMMICKDATA D0711_gim[6];
extern ROOMDATA D0721_room[31];
extern GIMMICKDATA D0721_gim[3];
extern ROOMDATA D0731_room[34];
extern GIMMICKDATA D0731_gim[5];
extern ROOMDATA D0741_room[38];
extern GIMMICKDATA D0741_gim[5];
extern ROOMDATA D0751_room[39];
extern GIMMICKDATA D0751_gim[5];
extern ROOMDATA D0761_room[33];
extern GIMMICKDATA D0761_gim[5];
extern ROOMDATA D0771_room[42];
extern GIMMICKDATA D0771_gim[6];
extern ROOMDATA D0781_room[37];
extern GIMMICKDATA D0781_gim[5];
extern ROOMDATA D0791_room[47];
extern GIMMICKDATA D0791_gim[5];
extern ROOMDATA D0801_room[37];
extern GIMMICKDATA D0801_gim[5];
extern ROOMDATA D0811_room[41];
extern GIMMICKDATA D0811_gim[5];
extern ROOMDATA D0821_room[51];
extern GIMMICKDATA D0821_gim[5];
extern ROOMDATA D0831_room[51];
extern GIMMICKDATA D0831_gim[6];
extern ROOMDATA D0841_room[86];
extern GIMMICKDATA D0841_gim[10];
extern ROOMDATA D0861_room[26];
extern GIMMICKDATA D0861_gim[7];
extern ROOMDATA D0871_room[30];
extern GIMMICKDATA D0871_gim[18];
extern ROOMDATA D0881_room[38];
extern GIMMICKDATA D0881_gim[8];
extern ROOMDATA D0891_room[33];
extern GIMMICKDATA D0891_gim[7];
extern ROOMDATA D120_room[25];
extern GIMMICKDATA D120_gim[3];
extern ROOMDATA D121_room[28];
extern GIMMICKDATA D121_gim[1];
extern ROOMDATA D122_room[27];
extern GIMMICKDATA D122_gim[3];
extern ROOMDATA D123_room[34];
extern GIMMICKDATA D123_gim[1];
extern ROOMDATA D124_room[39];
extern GIMMICKDATA D124_gim[1];
extern ROOMDATA D125_room[99];
extern GIMMICKDATA D125_gim[7];
extern float dungeonFog[36];
extern float dungeonFog_TEX[36];
extern float dungeonFog_C1[36];
extern float dungeonFog_C2[36];
extern float dungeonFog_TEX_C1[36];
extern float dungeonFog_TEX_C2[36];
extern float dungeonFog_hacked[36];
extern float dungeonFog_hacked_C1[36];
extern float dungeonFog_hacked_C2[36];
extern float dungeonFog_hacked_TEX[36];
extern float dungeonFog_hacked_TEX_C1[36];
extern float dungeonFog_hacked_TEX_C2[36];
extern float dungeonFog_forest[36];
extern EDITDUNGEON EditDungeon[88];

#endif // DUNGEON_H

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
    ~ROOMLIGHT();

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

#endif // DUNGEON_H

// world_man.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef WORLD_MAN_H
#define WORLD_MAN_H

#include "sdk/sce.h"
#include "source/mother.h"
#include "source/dungeon.h"

struct WORDPARAM;
class ccDistantLight;
struct EVENTAREA_INFO;
class ccShadowPacket;
class ccBufferSampling;
class ROOTTOWN;
class WORLD;
class DUNGEON;
class EVENTAREA;
class ccLayer;
struct MOVETEX;
class ccStream;

class WORLD_MAN
{   // size 0x4e0
public:
    void AddCenter( float x, float y );
    int GetBG();
    void RoomSelect( int floor, int block );
    int CheckEventArea();
    void RequestCCS( int f );
    WORLD_MAN();
    int GetWordParamPart( int id );
    int GetDungeonType();
    // invented name: the dungeon table's address (ccGameOverNoise::NOISE
    // forms it, then indexes it)
    DUNGEON **GetDungeonTbl() { return dungeon; }
    // invented name: clears dungeon n's fog (retail evaluates n before it
    // loads worldman and records no local for the dungeon:
    // ccGameOverNoise::NOISE)
    void DungeonFogOff( int n )
    {
        DUNGEON *d = GetDungeonTbl()[n];
        if ( d )
        {
            d->fog = 0;
        }
    }
    int GetFieldType();
    void SleepDistantLight();
    void GO( int f );
    void GoField();
    // invented name: retail loads lastRoom before game (GoField)
    int GetLastRoom() { return lastRoom; }
    int GetEventAreaNumber();
    WORDPARAM *GetWordParamPtr( int id );
    void SetCenter( float x, float y );
    void SetLightDirection( ccDistantLight *light );
    void SetTransMode( int m );
    void SetPrevRoom( float *pos );
    void SetActiveLayer( int layer );
    void SetCharPosition( float *p, float *f0, float *f1, float *f2 );
    int GetWeather();
    float GetHeight( float x, float y );
    int CheckLensFlare();
    void DeleteEvent();
    void SetEventData();
    int GetWordParamID( char *str );
    void SetTransDiff( float *p );
    int ShowMap();
    void SetLastStage();
    void AwakeDistantLight();
    WORDPARAM *GetWordParamPtr( int , int part, int id );
    void Get3DPos( float *pos3d, float *pos2d );
    void Quit();
    void SetStartPos( float *pos );
    EVENTAREA_INFO *GetEventAreaInfo( int n );
    EVENTAREA_INFO *GetEventAreaInfo();
    void EntryGimmick();
    void GetCenter( float *c );
    void SetGenerateCode( int w0, int w1, int w2 );
    void Get2DPos( float *pos3d, float *pos2d );
    void GetTransCenter( float *p );
    void SetTransCenter( float *p );
    void Get2DMapInfo( int *data );
    void SetDungeonTypeFromField();
    int GetTime();
    void SetABC();
    void ChangeMapMode();
    void SimGenerateCode( int w0, int w1, int w2 );
    int GetTownType();
    int GetTransMode();
    int GetFood();
    void SetDungeonTexClut();
    void SetDungeonMarkerPoint( float *in0, float *in1 );
    WORDPARAM *GetWordParamFromEvCode( int evcode, int part );
    void Init();
    void SetMapAlpha( float a );
    int GetFieldAttrb();
    int IsProtectArea();
    void Enter( float *pos );
    float GetMapAlpha();
    void GoPrevRoom();
    void GetDungeonMarkerPoint( float *in0, float *in1 );
    unsigned char *Get2DMapPtr();

    int transMode;                               // 0x00
    int mirageFlag;                              // 0x04
    int flag;                                    // 0x08
    int bgnum;                                   // 0x0c
    int fieldtype;                               // 0x10
    sceVu0FVECTOR position;                      // 0x20
    int numDungeon;                              // 0x30
    int dungeonType[3];                          // 0x34
    unsigned int eventAreaSeed;                  // 0x40
    unsigned int fieldSeed;                      // 0x44
    unsigned int dungeonSeed[3];                 // 0x48
    int entryFlag[4];                            // 0x54
    int GateNum;                                 // 0x64
    sceVu0FVECTOR eventStartPos;                 // 0x70
    float centerPos[4];                          // 0x80
    float lightDirc[4];                          // 0x90
    ccDistantLight *mainLight;                   // 0xa0
    sceVu0FVECTOR transCenter;                   // 0xb0
    float transDiff[4];                          // 0xc0
    float inPoint[2][4];                         // 0xd0
    int hackFlag;                                // 0xf0
    int prevFlag;                                // 0xf4
    int prevBlock;                               // 0xf8
    int prevFloor;                               // 0xfc
    int lastRoom;                                // 0x100
    sceVu0FVECTOR prevPos;                       // 0x110
    int eventAreaNumber;                         // 0x120
    int eventAreaFlag;                           // 0x124
    int townMapMode;                             // 0x128
    int fieldMapMode;                            // 0x12c
    int dungeonMapMode;                          // 0x130
    int timeSym;                                 // 0x134
    int dungeonLevelNum;                         // 0x138
    int dungeonRoomNum;                          // 0x13c
    int clutType;                                // 0x140
    int texType;                                 // 0x144
    float mapAlpha;                              // 0x148
    int A;                                       // 0x14c
    int B;                                       // 0x150
    int C;                                       // 0x154
    WORDPARAM *wordparam;                        // 0x158
    int defSE;                                   // 0x15c
    int specialRoom;                             // 0x160
    int dungeonback;                             // 0x164
    int warpFlag;                                // 0x168
    WARP warpPoint[21];                          // 0x170
    ccShadowPacket *shadow;                      // 0x410
    ccShadowPacket *shadow2;                     // 0x414
    ccBufferSampling *dof;                       // 0x418
    ccBufferSampling *dof2;                      // 0x41c
    float minx;                                  // 0x420
    float miny;                                  // 0x424
    float maxx;                                  // 0x428
    float maxy;                                  // 0x42c
    ROOTTOWN *roottown;                          // 0x430
    WORLD *world;                                // 0x434
    DUNGEON * dungeon[3];                        // 0x438
    EVENTAREA *eventmap;                         // 0x444
    sceVu0FVECTOR fieldStartPos;                 // 0x450
    float dungeonPos[3][4];                      // 0x460
    ccLayer *mapLayer;                           // 0x490
    ccLayer * bgLayer[10];                       // 0x494
    ccLayer *objLayer;                           // 0x4bc
    ccLayer *obj2Layer;                          // 0x4c0
    ccLayer *floorLayer;                         // 0x4c4
    ccLayer *effLayer;                           // 0x4c8
    ccLayer *charLayer;                          // 0x4cc
    ccLayer *refLayer;                           // 0x4d0
};

struct EVENTAREACCS
{   // size 0x8
    int code;                                    // 0x00
    char *ccsname;                               // 0x04
};

struct DUNGEON_INFO
{   // size 0x8
    int levelMax;                                // 0x00
    int roomMax;                                 // 0x04
};

struct MOVETEX
{   // size 0x14
    float u;                                     // 0x00
    float v;                                     // 0x04
    float u_step;                                // 0x08
    float v_step;                                // 0x0c
    char *matname;                               // 0x10
};

struct FIELD_INFO
{   // size 0xc
    char *ccsname;                               // 0x00
    char *backname;                              // 0x04
    char bgmax;                                  // 0x08
};
void MoveTexture( MOVETEX *tex, ccStream *ccs );
void dungeonSel();
void fieldSel();
void ccThFieldDispDelete( void * );
unsigned int fieldrand( unsigned int range );
EVENTAREA_INFO *ccGetEventAreaInfo( int num );
void ccThFieldDisp( void *data );
int ccCheckEventAreaNum( int A, int B, int C );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern WORDPARAM word_a1[29];
extern WORDPARAM word_b1[28];
extern WORDPARAM word_c1[28];
extern WORDPARAM word_a2[25];
extern WORDPARAM word_b2[25];
extern WORDPARAM word_c2[26];
extern WORDPARAM word_a3[22];
extern WORDPARAM word_b3[24];
extern WORDPARAM word_c3[23];
extern WORDPARAM word_a4[24];
extern WORDPARAM word_b4[26];
extern WORDPARAM word_c4[25];
extern DUNGEON_INFO dungeonData[11];
extern EVENTAREA_INFO eventAreaInfo[126];
extern EVENTAREACCS eventAreaCCS[20];
extern FIELD_INFO FIELDINFO[11];
extern FIELD_INFO FIELDINFO2[11];
extern char *DungeonName[20];
extern char *DungeonName2[20];
extern char *TownCCS[5];
extern char *TownDCCS[5];
extern char *tobjName[5];
extern unsigned int seed;
extern int randcnt;

#endif // WORLD_MAN_H

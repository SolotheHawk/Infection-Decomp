// world.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef WORLD_H
#define WORLD_H

#include "system/libcc3d.h"
#include "source/mother.h"
#include "sdk/sce.h"

struct FOBJECT_TABLE;
class SNOW;
class FIELD_MESH;
class FOBJECT;
class FCOVER;
class FOBJECT2;
class ccAnm;
class ccTexChunk;
class ccClump;
class LENSFLARE;
class TOBJ;
class FIREFLY;
class FIREFLY2;
class BIRD;
class ccBltGrpChunk;
class ccMask;
class ccStream;
class FIELD;
class ccEff;
class ccKanji;
struct FOBJECT_INFO_TABLE;
struct BG_INFO_TABLE;
class ccObj;
class ccDistantLight;

class WORLD
{   // size 0x61e0
public:
    void SetTreeObject_B( FOBJECT_TABLE *tbl, int loop );
    void SetSubObject( FOBJECT_TABLE *tbl, int loop );
    void DrawMiniMap();
    void SetFood();
    void Quit();
    void DrawRain();
    void SetCover();
    void SetKeyObject( FOBJECT_TABLE *tbl, int loop );
    void DrawMesh();
    int MakeHill( int size );
    void SetSpecialObj();
    void SetCenter( float x, float y );
    void AddCenter( float x, float y );
    void Draw();
    void SetTreeObject( FOBJECT_TABLE *tbl, int loop );
    void DrawKeyObjectOnMiniMap( int subx, int suby, int *xpos, int *ypos, float rate );
    void SetLake( FOBJECT_TABLE *tbl );
    void DrawSteam( int flag );
    void SetSmoke2d( int i );
    void DrawSnow();
    void SetHackFlag( int f );
    void DrawDungeonOnMiniMap( int subx, int suby, int *xpos, int *ypos );
    void SetBaseObject( FOBJECT_TABLE *tbl, int loop );
    void ShowMap();
    void DrawBG();
    void SetDungeonEnter( int index, FOBJECT_TABLE *tbl );
    void DrawObject();
    void Init();
    float GetHeight( float xpos, float ypos );
    void Generate();
    void DrawSubObjectOnMiniMap( int subx, int suby, int *xpos, int *ypos, float rate );
    void SetMagicCircle();
    ~WORLD();
    WORLD();
    void DrawEffect();
    void DrawHeightOnMiniMap( int subx, int suby, int *xpos, int *ypos, float rate );
    void DrawLakeOnMiniMap( int subx, int suby, int *xpos, int *ypos );
    void SetRainEffect();
    void DrawCircleOnMiniMap( int subx, int suby, int *xpos, int *ypos );

    int maxKeyObj;                               // 0x00
    int maxBaseObj;                              // 0x04
    int maxSubObj;                               // 0x08
    int maxTreeObj;                              // 0x0c
    int fieldType;                               // 0x10
    int bgNum;                                   // 0x14
    int KeyObjNum;                               // 0x18
    int flag;                                    // 0x1c
    int mountNum;                                // 0x20
    int dungeonNum;                              // 0x24
    int isEventArea;                             // 0x28
    int isHacked;                                // 0x2c
    int water;                                   // 0x30
    int snowfirst;                               // 0x34
    SNOW * snow[200];                            // 0x38
    int fireNum;                                 // 0x358
    float firePos[35][4] __attribute__( ( aligned( 8 ) ) ); // 0x360
    FIELD_MESH * chip[40][40];                   // 0x590
    FOBJECT * fobj[40][40];                      // 0x1e90
    FCOVER * fcover[40][40];                     // 0x3790
    FOBJECT2 * fobj2[200];                       // 0x5090
    ccAnm *waterSurface;                         // 0x53b0
    ccAnm *waterSurface2;                        // 0x53b4
    ccAnm *waterSurface3;                        // 0x53b8
    ccTexChunk *texChunk;                        // 0x53bc
    ccTexChunkDesc desc;                         // 0x53c0
    int dx[3];                                   // 0x53d8
    int dy[3];                                   // 0x53e4
    int raintype;                                // 0x53f0
    RAIN rain[50];                               // 0x5400
    THUNDER thunder;                             // 0x6080
    sceVu0FVECTOR BGPos;                         // 0x60a0
    ccClump * BG[6];                             // 0x60b0
    LENSFLARE *lensflare;                        // 0x60c8
    TOBJ *tobj;                                  // 0x60cc
    FIREFLY * firefly[5];                        // 0x60d0
    FIREFLY2 * firefly2[15];                     // 0x60e4
    BIRD *bird;                                  // 0x6120
    ccBltGrpChunk *bgTexGrp;                     // 0x6124
    ccBltGrpChunk *objTexGrp;                    // 0x6128
    ccBltGrpChunk *objTexGrp2;                   // 0x612c
    ccBltGrpChunk *floorTexGrp;                  // 0x6130
    ccMask *minimap;                             // 0x6134
    ccMask *minimap2;                            // 0x6138
    ccMask *eff2d;                               // 0x613c
    float ofs_x;                                 // 0x6140
    float ofs_y;                                 // 0x6144
    ccStream *ccs;                               // 0x6148
    ccStream *bgccs;                             // 0x614c
    ccStream *tccs;                              // 0x6150
    ccStream *effccs;                            // 0x6154
    ccStream *particle;                          // 0x6158
    ccStream *mirage;                            // 0x615c
    ccAnm *mirageWall;                           // 0x6160
    ccAnm *lgtAnm;                               // 0x6164
    FIELD *field;                                // 0x6168
    ccEff *cmnEff;                               // 0x616c
    int mapFlag;                                 // 0x6170
    ccKanji *kanji;                              // 0x6174
    SMOKE2D smoke2d[5];                          // 0x6178
    int smokeNum;                                // 0x61c8
    int smokeActiveTime;                         // 0x61cc
    int smokeSleepTime;                          // 0x61d0
    int smokeAlpha;                              // 0x61d4
};

struct FOBJECT_TABLE
{   // size 0x8
    FOBJECT_INFO_TABLE *p;                       // 0x00
    int num;                                     // 0x04
};

struct BG_TABLE
{   // size 0x8
    BG_INFO_TABLE *p;                            // 0x00
    int num;                                     // 0x04
};

struct BG_INFO_TABLE
{   // size 0x34
    char *p;                                     // 0x00
    char *clumpname0;                            // 0x04
    char *clumpname1;                            // 0x08
    char *clumpname2;                            // 0x0c
    char *clumpname3;                            // 0x10
    char *lgname;                                // 0x14
    char *anmname;                               // 0x18
    float fr;                                    // 0x1c
    float fg;                                    // 0x20
    float fb;                                    // 0x24
    float near;                                  // 0x28
    float far;                                   // 0x2c
    float per;                                   // 0x30
};

struct FIELDMAPICON
{   // size 0x18
    int x;                                       // 0x00
    int y;                                       // 0x04
    int w;                                       // 0x08
    int h;                                       // 0x0c
    int ofsx;                                    // 0x10
    int ofsy;                                    // 0x14
};

struct NAME_TABLE
{   // size 0x8
    char * *p;                                   // 0x00
    int num;                                     // 0x04
};

struct FOBJECT_INFO_TABLE
{   // size 0x1c
    char *anmname;                               // 0x00
    char *clumpname;                             // 0x04
    int type;                                    // 0x08
    int w;                                       // 0x0c
    int h;                                       // 0x10
    int rotflag;                                 // 0x14
    int flat;                                    // 0x18
};
void CalcObjectVertexColor( float *amb, ccStream *, ccObj *obj, ccDistantLight *light );

#endif // WORLD_H

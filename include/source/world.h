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
    int CheckHill( int x, int y, int size, int *cell );
    void SetHillHeight( int i, int j, int x, int y, float z, int unit );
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
    // invented name: puts an 18 by 18 mark's centre on (x, y), moved by one of its nine event-area offsets
    void SetMarkPos( int x, int y, int *ofs ) { minimap->SetPosInt( x - 9 + ofs[0], y - 9 + ofs[1] ); }
    // invented name: the same for the 12 by 15 flag over a dungeon's mark, by its pole's foot
    void SetMarkFlagPos( int x, int y, int *ofs ) { minimap->SetPosInt( x - 6 + ofs[0], y - 17 + ofs[1] ); }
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

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char *BaseMesh_A[1];
extern char *BaseMesh_B[1];
extern char *BaseMesh_C[1];
extern char *BaseMesh_D[1];
extern char *BaseMesh_G[1];
extern char *BaseMesh_H[1];
extern char *BaseMesh_I[1];
extern char *BaseMesh_K[1];
extern char *BaseMesh_M[1];
extern char *BaseMesh_P[1];
extern FOBJECT_INFO_TABLE EnterObjTBL_A[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_A[2];
extern FOBJECT_INFO_TABLE SubObjTBL_A[7];
extern FOBJECT_INFO_TABLE BaseObjTBL_A[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_A[3];
extern BG_INFO_TABLE BG_TBL_A[4];
extern BG_INFO_TABLE BG_TBL_A2[4];
extern char *SmallCoverMesh_A[7];
extern char *BgMatName_A[4];
extern char *BgMatName_A2[4];
extern FOBJECT_INFO_TABLE EnterObjTBL_B[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_B[2];
extern FOBJECT_INFO_TABLE SubObjTBL_B[7];
extern FOBJECT_INFO_TABLE BaseObjTBL_B[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_B[5];
extern BG_INFO_TABLE BG_TBL_B[4];
extern BG_INFO_TABLE BG_TBL_B2[4];
extern char *SmallCoverMesh_B[7];
extern char *BgMatName_B[4];
extern char *BgMatName_B2[4];
extern FOBJECT_INFO_TABLE EnterObjTBL_C[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_C[2];
extern FOBJECT_INFO_TABLE SubObjTBL_C[7];
extern FOBJECT_INFO_TABLE LakeObjTBL_C[1];
extern FOBJECT_INFO_TABLE BaseObjTBL_C[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_C[3];
extern BG_INFO_TABLE BG_TBL_C[4];
extern BG_INFO_TABLE BG_TBL_C2[4];
extern char *SmallCoverMesh_C[7];
extern char *BgMatName_C[4];
extern char *BgMatName_C2[4];
extern FOBJECT_INFO_TABLE EnterObjTBL_D[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_D[2];
extern FOBJECT_INFO_TABLE SubObjTBL_D[7];
extern FOBJECT_INFO_TABLE LakeObjTBL_D[1];
extern FOBJECT_INFO_TABLE BaseObjTBL_D[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_D[3];
extern BG_INFO_TABLE BG_TBL_D[4];
extern BG_INFO_TABLE BG_TBL_D2[4];
extern char *SmallCoverMesh_D[7];
extern char *BgMatName_D[4];
extern char *BgMatName_D2[4];
extern FOBJECT_INFO_TABLE EnterObjTBL_G[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_G[2];
extern FOBJECT_INFO_TABLE SubObjTBL_G[7];
extern FOBJECT_INFO_TABLE BaseObjTBL_G[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_G[3];
extern char *SmallCoverMesh_G[7];
extern char *BgMatName_G[8];
extern char *BgMatName_G2[8];
extern BG_INFO_TABLE BG_TBL_G[6];
extern BG_INFO_TABLE BG_TBL_G2[6];
extern FOBJECT_INFO_TABLE EnterObjTBL_H[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_H[2];
extern FOBJECT_INFO_TABLE SubObjTBL_H[7];
extern FOBJECT_INFO_TABLE BaseObjTBL_H[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_H[3];
extern char *SmallCoverMesh_H[7];
extern char *BgMatName_H[6];
extern char *BgMatName_H2[6];
extern BG_INFO_TABLE BG_TBL_H[6];
extern BG_INFO_TABLE BG_TBL_H2[6];
extern FOBJECT_INFO_TABLE EnterObjTBL_I[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_I[2];
extern FOBJECT_INFO_TABLE SubObjTBL_I[4];
extern FOBJECT_INFO_TABLE BaseObjTBL_I[6];
extern FOBJECT_INFO_TABLE TreeObjTBL_I[3];
extern BG_INFO_TABLE BG_TBL_I[8];
extern BG_INFO_TABLE BG_TBL_I2[8];
extern char *SmallCoverMesh_I[7];
extern char *BgMatName_I[8];
extern char *BgMatName_I2[8];
extern FOBJECT_INFO_TABLE EnterObjTBL_K[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_K[2];
extern FOBJECT_INFO_TABLE LakeObjTBL_K[1];
extern FOBJECT_INFO_TABLE SubObjTBL_K[9];
extern FOBJECT_INFO_TABLE BaseObjTBL_K[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_K[2];
extern char *SmallCoverMesh_K[7];
extern char *BgMatName_K[8];
extern char *BgMatName_K2[8];
extern BG_INFO_TABLE BG_TBL_K[8];
extern BG_INFO_TABLE BG_TBL_K2[8];
extern FOBJECT_INFO_TABLE EnterObjTBL_M[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_M[2];
extern FOBJECT_INFO_TABLE LakeObjTBL_M[1];
extern FOBJECT_INFO_TABLE SubObjTBL_M[7];
extern FOBJECT_INFO_TABLE BaseObjTBL_M[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_M[3];
extern BG_INFO_TABLE BG_TBL_M[8];
extern BG_INFO_TABLE BG_TBL_M2[8];
extern char *SmallCoverMesh_M[7];
extern char *BgMatName_M[8];
extern char *BgMatName_M2[8];
extern FOBJECT_INFO_TABLE EnterObjTBL_P[1];
extern FOBJECT_INFO_TABLE KeyObjTBL_P[2];
extern FOBJECT_INFO_TABLE SubObjTBL_P[7];
extern FOBJECT_INFO_TABLE LakeObjTBL_P[1];
extern FOBJECT_INFO_TABLE BaseObjTBL_P[3];
extern FOBJECT_INFO_TABLE TreeObjTBL_P[3];
extern char *SmallCoverMesh_P[7];
extern char *BgMatName_P[8];
extern char *BgMatName_P2[8];
extern BG_INFO_TABLE BG_TBL_P[8];
extern BG_INFO_TABLE BG_TBL_P2[8];
extern char *fieldccs[11];
extern char *fieldccs2[11];
extern char *backccs[11];
extern char *backccs2[11];
extern char *fieldminimap[11];
extern NAME_TABLE BaseMeshName[11];
extern NAME_TABLE SmallMeshName[11];
extern NAME_TABLE BgMatName[11];
extern NAME_TABLE BgMatName2[11];
extern BG_TABLE BGTBL[11];
extern BG_TABLE BGTBL2[11];
extern FOBJECT_TABLE EnterObjTABLE[11];
extern FOBJECT_TABLE KeyObjTABLE[11];
extern FOBJECT_TABLE LakeObjTABLE[11];
extern FOBJECT_TABLE SubObjTABLE[11];
extern FOBJECT_TABLE BaseObjTABLE[11];
extern FOBJECT_TABLE TreeObjTABLE[11];
extern char *tobjCCS[5];
extern char *tobjAnm[5];
extern FIELDMAPICON FA_KEYOBJECT[2];
extern FIELDMAPICON FA_SUBOBJECT[7];
extern FIELDMAPICON FA_BASEOBJECT[3];
extern FIELDMAPICON FA_TREEOBJECT[3];
extern FIELDMAPICON FB_KEYOBJECT[2];
extern FIELDMAPICON FB_SUBOBJECT[7];
extern FIELDMAPICON FB_BASEOBJECT[3];
extern FIELDMAPICON FB_TREEOBJECT[5];
extern FIELDMAPICON FC_KEYOBJECT[2];
extern FIELDMAPICON FC_SUBOBJECT[7];
extern FIELDMAPICON FC_BASEOBJECT[3];
extern FIELDMAPICON FC_TREEOBJECT[3];
extern FIELDMAPICON FD_KEYOBJECT[2];
extern FIELDMAPICON FD_SUBOBJECT[7];
extern FIELDMAPICON FD_BASEOBJECT[3];
extern FIELDMAPICON FD_TREEOBJECT[3];
extern FIELDMAPICON FG_KEYOBJECT[2];
extern FIELDMAPICON FG_SUBOBJECT[7];
extern FIELDMAPICON FG_BASEOBJECT[3];
extern FIELDMAPICON FG_TREEOBJECT[3];
extern FIELDMAPICON FH_KEYOBJECT[2];
extern FIELDMAPICON FH_SUBOBJECT[7];
extern FIELDMAPICON FH_BASEOBJECT[3];
extern FIELDMAPICON FH_TREEOBJECT[3];
extern FIELDMAPICON FI_KEYOBJECT[2];
extern FIELDMAPICON FI_SUBOBJECT[4];
extern FIELDMAPICON FI_BASEOBJECT[6];
extern FIELDMAPICON FI_TREEOBJECT[3];
extern FIELDMAPICON FK_KEYOBJECT[2];
extern FIELDMAPICON FK_SUBOBJECT[9];
extern FIELDMAPICON FK_BASEOBJECT[3];
extern FIELDMAPICON FK_TREEOBJECT[3];
extern FIELDMAPICON FM_KEYOBJECT[2];
extern FIELDMAPICON FM_SUBOBJECT[7];
extern FIELDMAPICON FM_BASEOBJECT[3];
extern FIELDMAPICON FM_TREEOBJECT[3];
extern FIELDMAPICON FP_DUNGEON;
extern FIELDMAPICON FP_KEYOBJECT[2];
extern FIELDMAPICON FP_SUBOBJECT[9];
extern FIELDMAPICON FP_BASEOBJECT[3];
extern FIELDMAPICON FP_TREEOBJECT[3];
extern FIELDMAPICON *KeyIconTBL[11];
extern FIELDMAPICON *SubIconTBL[11];
extern FIELDMAPICON *BaseIconTBL[11];
extern FIELDMAPICON *TreeIconTBL[11];
extern char *field_i_etcObj[3];
extern char *field_c_etcObj[3];

#endif // WORLD_H

// libcc3d.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LIBCC3D_H
#define LIBCC3D_H

#include "sdk/sce.h"
#include "system/sysblt.h"
#include "system/libhit.h"

struct ccChunkIndex;
class ccBltGrpChunk;
class ccClutChunk;
class ccTexChunk;
class ccLayer;
struct ccBltGrpTexList;
struct ccBltGrpClutList;
class ccCoord;
class ccMaterialChunk;
class ccCamChunk;
class ccCam;
class ccObj;
struct ccDrawModelParam;
class ccModel;
class ccModelChunk;
struct ccBbox;
class ccMmat;
class ccMaterial;
class ccModelHit;
struct ccTexChunkDesc;
struct ccBuffPos;
class ccBltData;
class ccModifier;
class ccLightChunk;
class ccLight;
class ccLightGrp;
struct ccClutChunkDesc;
class ccObjChunk;
class ccShadowModel;
class ccMmatChunk;
struct _sceDmaTag;
struct ccModelDmaVertex;
struct ccModelDmaNormal;
struct ccModelDmaColor;
struct ccModelDmaST;
struct ccBoneData;
struct ccLightSetInfo;
class ccClumpChunk;
class ccSubstSearchResult;
class ccEffChunk;
struct ccEffUVPat;
struct ccShadowPolyWork;
struct ccShadowVertWork;
struct ccShadowWork;
class ccDrawEnv;
class ccView;
class ccShadowPacket;
class ccPartChunk;
class ccCoordChunk;
struct ccVertexMinMum;

struct ccChunkBasis
{   // size 0x8
    ccChunkIndex *index;                         // 0x00
    unsigned int adrsFlag : 1;                   // 0x04
};

class ccBltGrpChunk : public ccChunkBasis
{   // size 0x38
public:
    ccBltGrpChunk( ccChunkIndex *index );
    // invented name: neither list holds a chunk (retail inlines it in both DelChunks)
    int IsEmpty()
    {
        if ( !texRoot && !clutRoot )
        {
            return 1;
        }
        return 0;
    }
    void LockBlt();
    static ccBltGrpChunk *SearchChunk( ccChunkIndex *index );
    ~ccBltGrpChunk();
    void DelChunk( ccClutChunk *chunk );
    void DelChunk( ccTexChunk *chunk );
    void MakePacketLoadData( ccLayer *layer );
    void UnlockBlt();
    void AddChunk( ccClutChunk *chunk );
    void AddChunk( ccTexChunk *chunk );
    static ccBltGrpChunk *root;

    char name[30];                               // 0x08
    ccBltGrpTexList *texRoot;                    // 0x28
    ccBltGrpClutList *clutRoot;                  // 0x2c
    ccBltGrpChunk *next;                         // 0x30
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

// invented names: ccCoord::flag bits: the transparency is the parent's times localtp; worldtp is out of date
#define CC_COORD_TP_INHERIT 0x01
#define CC_COORD_TP_DIRTY   0x04

class ccCoord
{   // size 0x90
public:
    void _SetLWMatrix();
    // invented name: brings lwMatrix up to date (retail inlines it: ccEffObj::DrawNoAnm, ccClump::SetHitMatrix)
    void SetLWMatrix()
    {
        if ( parent == 0 )
        {
            sceVu0CopyMatrix( lwMatrix, matrix );
            matCalcSW = 0;
        }
        else
        {
            _SetLWMatrix();
        }
    }
    // invented name: the position of the up-to-date lwMatrix, copied to dst (retail inlines it in the Kyvia
    // bosses' CheckDiscMove, holding the coord across the copy)
    void GetWorldPos( float *dst )
    {
        SetLWMatrix();
        sceVu0CopyVector( dst, lwMatrix[3] );
    }
    // invented name: sets the local transparency (retail inlines it: ccEffObj::EndAnm, ccClump::SetTransparency)
    void SetTransparency( float t )
    {
        localtp = t;
        if ( flag & CC_COORD_TP_INHERIT )
        {
            flag |= CC_COORD_TP_DIRTY;
        }
        else
        {
            worldtp = t;
        }
    }
    // invented name: the matrix of a plain translation to pos (retail inlines it; pos is held across the two
    // VU0 calls, as an inline helper's parameter is)
    void SetTransMatrix( float *pos )
    {
        sceVu0UnitMatrix( matrix );
        sceVu0TransMatrix( matrix, matrix, pos );
        matCalcSW = 1;
    }
    // invented names: works out a stale lwMatrix, leaving the stale mark to the caller; the up-to-date
    // lwMatrix (retail inlines both in the lights' CheckRange and ccDistantLight::GetDirc)
    void UpdateLWMatrix()
    {
        if ( matCalcSW )
        {
            matCalcSW = 1;
            if ( parent == 0 )
            {
                sceVu0CopyMatrix( lwMatrix, matrix );
            }
            else
            {
                _SetLWMatrix();
            }
        }
    }
    float (*GetLWMatrix())[4]
    {
        if ( matCalcSW )
        {
            UpdateLWMatrix();
        }
        return lwMatrix;
    }
    float _GetTransparency();
    // invented name: the transparency in effect (retail inlines it: ccObj::Draw)
    float GetTransparency() { return ( flag & CC_COORD_TP_INHERIT ) ? _GetTransparency() : worldtp; }
    ccCoord();
    ccCoord( ccCoord &src );
    void SetMatrix_PosRotZYX( float *pos, float *rot );
    void SetMatrix_PosRotXYZ( float *pos, float *rot );
    void SetMatrix_PosRotXYZScale( float *pos, float *rot, float *scale );
    void SetMatrix_PosRotZYXScale( float *pos, float *rot, float *scale );
    void SetMatrix_RotZYX( float *rot );

    float lwMatrix[4][4];                        // 0x00
    float matrix[4][4];                          // 0x40
    ccCoord *parent;                             // 0x80
    float worldtp;                               // 0x84
    float localtp;                               // 0x88
    unsigned char flag;                          // 0x8c
    unsigned char matCalcSW;                     // 0x8d
    unsigned short ccstag;                       // 0x8e
};

// invented name: gives a coordinate a local matrix (retail inlines it, holding the coordinate across the copy)
static inline void ccSetCoordMatrix( ccCoord *coord, float (*mat)[4] )
{
    sceVu0CopyMatrix( coord->matrix, mat );
    coord->matCalcSW = 1;
}

struct ccTex
{   // size 0xc
    ccTexChunk *texChunk;                        // 0x00
    ccClutChunk *clutChunk;                      // 0x04
    unsigned int dupFlag;                        // 0x08
    // invented name: takes the texture and, when its clut chunk is loaded, the clut it names (retail inlines
    // it in both ChangeTex)
    void SetTexChunk( ccTexChunk *chunk );
    // invented name: a texture of its own, with the clut its chunk names (retail inlines it in
    // ccMaterial::Init, holding the chunk)
    void Set( ccTexChunk *chunk );
    // invented name: sends the texture's and the clut's image with a packet (libcc3d.cpp)
    void SendImages( ccLayer *layer, _sceDmaTag *tag );
};

class ccMaterial
{   // size 0x18
public:
    ccMaterial( ccMaterial const &orig );
    void Init( ccMaterialChunk *chunk );

    ccTex tex;                                   // 0x00
    ccMaterialChunk *chunk;                      // 0x0c
    float transparency;                          // 0x10
    unsigned short u;                            // 0x14
    unsigned short v;                            // 0x16
};

class ccCam
{   // size 0x50
public:
    void SetMatrix_PosRotXYZDebug( float *pos, float *rot, float (*debugMat)[4] );
    void Init( ccCamChunk *chunk );
    void SetMatrix_PosTarget( float *pos, float *view );
    // inline constructors: retail has no out-of-line copy
    ccCam() {}
    ccCam( ccCamChunk *chunk ) { Init( chunk ); }
    ~ccCam();
    void SetMatrix_PosRotXYZ( float *pos, float *rot );

    ccChunkIndex *index;                         // 0x00
    ccCam *next;                                 // 0x04
    ccObj *parent;                               // 0x08
    float viewRange;                             // 0x0c
    float matrix[4][4];                          // 0x10
};

// a one-byte enum in the debug info (ccModel::SetRenderState narrows it); the upper bytes of the values the
// debug info lists are not part of them
#pragma enumsalwaysint off
enum CC_RENDER_STATE_TYPE
{
    S_ZENABLE = 0,
    S_ZWRITEENABLE = 1,
};
#pragma enumsalwaysint reset

class ccModel
{   // size 0x40
public:
    // inline constructors (retail has no out-of-line copy)
    ccModel() {}
    ccModel( ccModelChunk *chunk ) { Init( chunk, 0, 0 ); }
    ccModel( ccModelChunk *chunk, ccCoord **boneObjTbl, unsigned int boneObjNum )
    {
        Init( chunk, boneObjTbl, boneObjNum );
    }
    ccModel( ccModel const &orig ) { Copy( orig ); }
    // invented names (retail inlines all of these in ccClump's loops and ccModel::Duplicate)
    void ChangeClut( ccClutChunk *clutChunk, ccMaterialChunk *check );
    void ChangeTex( ccTexChunk *texChunk, ccMaterialChunk *check );
    void SetHitMatrix( ccCoord *coord );
    void SetHitMatrix( float (*lwMatrix)[4] );
    void HitEnable( int type );
    void DuplicateBbox();
    // invented name: a bone model follows the clump's duplicated node table (retail inlines it in ccClump::Duplicate)
    void SetBoneObjTbl( ccCoord * *tbl, unsigned int num );
    // invented name: sends the images the model's materials use, behind the packet tag (retail inlines it twice in Draw)
    void SendUseMaterials( ccLayer *layer, _sceDmaTag *tag );
    void SetBlendType( int type );
    int CheckBoundingBox( float (*lwMatrix)[4] );
    void ChangeClut( ccClutChunk *clutChunk, ccClutChunk *check );
    void SetUV( int u, int v, ccMaterialChunk *check, int mask );
    void DrawBoneType( ccDrawModelParam *param );
    void Duplicate( unsigned int dup );
    void ChangeTex( ccTexChunk *texChunk, ccTexChunk *check );
    void SetUseMaterialTbl();
    void SetRenderState( CC_RENDER_STATE_TYPE state, int value );
    void Copy( ccModel const &orig );
    void Init( ccModelChunk *chunk, ccCoord * *boneObjTbl, unsigned int boneObjNum );
    void Draw( ccDrawModelParam *param );
    ~ccModel();

    ccChunkIndex *index;                         // 0x00
    ccBbox *bbox;                                // 0x04
    ccMmat *mmat;                                // 0x08
    float vertexScale;                           // 0x0c
    ccCoord * *objTbl;                           // 0x10
    unsigned int objNum;                         // 0x14
    unsigned char flag;                          // 0x18
    unsigned char boneFlag;                      // 0x19
    float zoffs;                                 // 0x1c
    unsigned short type;                         // 0x20
    unsigned short mmatNum;                      // 0x22
    unsigned short dupFlag;                      // 0x24
    sceGsAlpha alpha;                            // 0x28
    unsigned int test;                           // 0x30
    short useMatNum;                             // 0x34
    ccMaterial * *useMatTbl;                     // 0x38
    ccModelHit *hit;                             // 0x3c
};

class ccTexChunk : public ccChunkBasis
{   // size 0x48
public:
    ccTexChunk() {}
    // invented inline: retail has no out-of-line copy; the root towns' constructors expand it at new
    ccTexChunk( ccChunkIndex *index, ccChunkIndex *clutIndex, ccTexChunkDesc *desc ) { Init( index, clutIndex, desc ); }
    void Init( ccChunkIndex *index, ccChunkIndex *clutIndex, ccTexChunkDesc *desc );
    void AddBltGrp( ccChunkIndex *index );
    void SetBuffAdrs( short *buffAdrs );
    ~ccTexChunk();
    void SetBltData( ccTexChunkDesc *desc );
    void DelBltData();
    void SetBuffAdrs( ccBuffPos *buffPos );

    sceGsTex0 tex0;                              // 0x08
    sceGsTex1 tex1;                              // 0x10
    sceGsMiptbp1 miptbp1;                        // 0x18
    sceGsClamp clamp;                            // 0x20
    ccBltData *bltData;                          // 0x28
    unsigned short flag;                         // 0x2c
    ccChunkIndex *clutIndex;                     // 0x30
    ccTexChunk *next;                            // 0x34
    ccBltGrpChunk *bltGrpChunk;                  // 0x38
    unsigned short w;                            // 0x3c
    unsigned short h;                            // 0x3e
    unsigned char mipmap;                        // 0x40
    unsigned char psm;                           // 0x41
    unsigned char aref;                          // 0x42
    unsigned char tw;                            // 0x43
    unsigned char th;                            // 0x44
    unsigned char dupBltData : 1;                // 0x45
    unsigned char dupGrpChunk : 1;               // 0x45
};

class ccModifier
{   // size 0x10
public:

    ccModifier *next;                            // 0x00
    ccModifier *back;                            // 0x04
    unsigned short type;                         // 0x08

    virtual ~ccModifier();
    virtual void Modify( ccDrawModelParam * ) {}
};

// invented names: ccLight::type, as the constructors give it and ccCreateLight switches on it
#define CC_LIGHT_DISTANT    1
#define CC_LIGHT_DIRECT     2
#define CC_LIGHT_SPOT       3
#define CC_LIGHT_OMNI       4

class ccLight : public ccCoord
{   // size 0xb0
public:
    ccLight( short typ, signed char pri );
    ccLight( ccLightChunk *chunk, signed char pri );
    // invented name: ccDrawEnv::SetLightMatrix records its light in v0 while the code keeps it in s1, a local set
    // from an inline's result
    ccLight *GetNext() { return next; }

    ccLightChunk *chunk;                         // 0x90
    short type;                                  // 0x94
    signed char priority;                        // 0x96
    ccLight *next;                               // 0x98
    ccLight *before;                             // 0x9c
    ccLightGrp *grpRoot;                         // 0xa0

    virtual ~ccLight();
    virtual int CheckRange( ccLightSetInfo *, float * );
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccClutChunk : public ccChunkBasis
{   // size 0x28
public:
    void SetBuffAdrs( short fx, short fy );
    // invented name: moves the clut's image and its TEX0 to the GS buffer address adrs (retail inlines it in
    // SetBuffAdrs, which holds adrs without a local)
    void SetClutBase( short adrs )
    {
        if ( bltData )
        {
            bltData->SetBuffBase( adrs );
        }
        tex0.CBP = adrs;
    }
    // inline constructor: retail has no out-of-line copy
    ccClutChunk( ccChunkIndex *index, ccClutChunkDesc *desc ) { Init( index, desc ); }
    ~ccClutChunk();
    void SetBltData( ccClutChunkDesc *desc );
    void DelBltData();
    void Init( ccChunkIndex *index, ccClutChunkDesc *desc );
    void AddBltGrp( ccChunkIndex *index );

    sceGsTex0 tex0;                              // 0x08
    ccBltData *bltData;                          // 0x10
    unsigned short flag;                         // 0x14
    ccClutChunk *next;                           // 0x18
    ccBltGrpChunk *bltGrpChunk;                  // 0x1c
    unsigned short w;                            // 0x20
    unsigned short h;                            // 0x22
    unsigned char cpsm;                          // 0x24
    unsigned char psm;                           // 0x25
    unsigned char dupBltData : 1;                // 0x26
    unsigned char dupGrpChunk : 1;               // 0x26
};

class ccObj : public ccCoord
{   // size 0xb0
public:
    // inline constructors (retail has no out-of-line copy); a clump's object takes its index and its
    // succession from the chunk its table names (bodies in libcc3d.cpp)
    ccObj() {}
    ccObj( ccObjChunk *chunk ) { Init( chunk, 0, 0 ); }
    inline ccObj( class ccStream *ccsc, char const *name );
    ccObj( ccObj &src );
    ccObj( ccCoordChunk *own, ccObjChunk *chunk, ccCoord **boneObjTbl, unsigned int boneObjNum );
    void Init( ccObjChunk *chunk, ccCoord * *boneObjTbl, unsigned int boneObjNum );
    int CheckBoundingBox();
    // invented names: Duplicate holds the old model and shadow in what these
    // return (retail records no local for either)
    ccModel *GetModel() { return model; }
    ccShadowModel *GetShadow() { return shadow; }
    // invented name: hands a clump's object table to the model (retail loads the table's size before the
    // model is tested, as a parameter is)
    void SetBoneObjTbl( ccCoord * *tbl, unsigned int num );
    ~ccObj();
    void SetModel( ccModel *model );
    void Duplicate( unsigned int dup );
    void Draw( float tp );
    void SetRenderState( CC_RENDER_STATE_TYPE state, int value );

    ccChunkIndex *index;                         // 0x90
    ccModel *model;                              // 0x94
    ccModifier *modifier;                        // 0x98
    ccShadowModel *shadow;                       // 0x9c
    unsigned short dupModel : 1;                 // 0xa0
    unsigned short dupShadow : 1;                // 0xa0
    unsigned short shadowSW : 1;                 // 0xa0
    unsigned short fogSW : 1;                    // 0xa0
    unsigned short aa1SW : 1;                    // 0xa0
    unsigned short transTex : 1;                 // 0xa0
    unsigned char partFlag;                      // 0xa1
    unsigned char dispSW;                        // 0xa2
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccMmat
{   // size 0x40
public:
    ccMmat();
    void Duplicate( unsigned int dup, unsigned short type );
    // invented name: gives the mmat a material of its own (retail inlines it in Duplicate)
    void DuplicateMaterial();
    ~ccMmat();
    void Init( ccMmatChunk *chunk );
    void Copy( ccMmat const &orig );

    ccMaterial *material;                        // 0x00
    unsigned int vertexNum;                      // 0x04
    unsigned short dupFlag;                      // 0x08
    unsigned short dmaTagSize;                   // 0x0a
    _sceDmaTag *dmaTagData;                      // 0x0c
    ccModelDmaVertex *vertexData;                // 0x10
    ccModelDmaNormal *normalData;                // 0x14
    ccModelDmaColor *colorData;                  // 0x18
    ccModelDmaST *stData;                        // 0x1c
    unsigned int boneNum;                        // 0x20
    ccBoneData *offsetTbl;                       // 0x24
    unsigned int offsetNum;                      // 0x28
    ccBoneData * *bone2Id;                       // 0x2c
    void *csBoneData;                            // 0x30
    unsigned int csBoneSize;                     // 0x34
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccAnmCtrl
{   // size 0x2
    unsigned short ccstag;                       // 0x00
};

// invented name: sets the blend type of an object's model, if it has one
static inline void ccSetObjBlendType( ccObj *obj, int type )
{
    if ( obj->model )
    {
        obj->model->SetBlendType( type );
    }
}

class ccDistantLight : public ccLight
{   // size 0xe0
public:
    // inline constructors (retail has no out-of-line copy: defaultDistantLight's initializer, ccCreateLight)
    ccDistantLight() : ccLight( CC_LIGHT_DISTANT, 0 ) { Init( 0 ); }
    ccDistantLight( ccLightChunk *chunk ) : ccLight( chunk, -1 ) { Init( chunk ); }
    virtual ~ccDistantLight();
    virtual int CheckRange( ccLightSetInfo *setInfo, float * );
    void Init( ccLightChunk * );
    // invented name: brings dirc up to date with a stale lwMatrix (retail inlines it in CheckRange and
    // GetDirc)
    void UpdateDirc();
    void GetDirc( float *d );
    // invented name: retail loads the light before the constant (WORLD_MAN::SleepDistantLight)
    void SetIntensity( float i ) { intensity = i; }
    // invented name: retail loads the color's address before the vertex index (FIELD::CalcVertexColor)
    float *GetColor() { return color; }

    float intensity;                             // 0xb0
    sceVu0FVECTOR color;                         // 0xc0
    float dirc[4];                               // 0xd0
};

class ccLightGrp
{   // size 0x8
public:
    void AddNext( ccLight *l1, ccLight *l2 );
    void AddGrp( ccLight *light );
    void DelGrp( ccLight *light );

    ccLight *begin;                              // 0x00
    ccLight *end;                                // 0x04
};

class ccClump : public ccCoord
{   // size 0xa0
public:
    // inline constructors (retail has no out-of-line copy; the clump-chunk one is expanded at each new)
    ccClump() {}
    ccClump( ccClumpChunk *chunk ) { Init( chunk ); }
    inline ccClump( class ccStream *ccsc, char const *name );
    void SetHitMatrix( ccCoord *coord );
    void Init( ccClumpChunk *chunk );
    // invented name: hangs each node on the parent the chunk's table names, or on the clump (retail inlines
    // it in Init; body in libcc3d.cpp)
    void LinkObjects();
    void HitEnable( int type );
    void HitEnable();
    void ChangeClut( ccClutChunk *clutChunk, ccMaterialChunk *check );
    void Draw();
    ~ccClump();
    void SetHitMatrix( float (*lwMatrix)[4] );
    void ChangeClut( ccClutChunk *clutChunk, ccClutChunk *check );
    void ChangeTex( ccTexChunk *texChunk, ccMaterialChunk *check );
    void SetFogSw( int sw );
    void HitDisable();
    void SetShadowSw( int sw );
    ccCoord *GetObjAdrsF( char const *name, int f, ccSubstSearchResult *result );
    // invented name: the object of that name (retail loads the clump before
    // the name argument: ccEnemyE::note)
    ccCoord *GetObj( char const *name )
    {
        return GetObjAdrsF( name, 0, 0 );
    }
    void SetTransparency( float t );
    void Duplicate( unsigned int dup );

    ccChunkIndex *index;                         // 0x90
    ccCoord * *objTbl;                           // 0x94
    unsigned short objNum;                       // 0x98
    unsigned short dupObj : 1;                   // 0x9a
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

// invented name: the PRIM register's fog bit
#define CC_PRIM_FGE ( 1UL << 5 )

class ccEff
{   // size 0x70
public:
    // inline constructors (retail has no out-of-line copy)
    ccEff() {}
    ccEff( ccEffChunk *chunk, int fogSw ) { Init( chunk, fogSw ); }
    inline ccEff( class ccStream *ccsc, char const *name, int fogSw );
    void Draw( unsigned short patNum );
    void SetRenderState( CC_RENDER_STATE_TYPE state, int value );
    // invented name: the fog bit of the sprite's PRIM (retail inlines it in ccClump::SetFogSw)
    void SetFogSw( unsigned short sw ) { prim = ( prim & ~CC_PRIM_FGE ) | ( (unsigned long)sw << 5 ); }
    // invented name, after ccCoord's: sets the transparency (CLOUD::SetPos: the effect is loaded ahead of the value)
    void SetTransparency( float t ) { transparency = t; }
    // invented name: the number of animation patterns (ccBubbleElement::Draw)
    unsigned short GetPatNum() { return patNum; }
    void SetBlendType( int type );
    void Init( ccEffChunk *chunk, int fogSw );
    void ChangeClut( ccClutChunk *clutChunk, ccClutChunk *chunk );
    void Draw( float *pos, unsigned short patNum );

    float x0;                                    // 0x00
    float y0;                                    // 0x04
    float x1;                                    // 0x08
    float y1;                                    // 0x0c
    sceVu0FVECTOR pos;                           // 0x10
    float scaleX;                                // 0x20
    float scaleY;                                // 0x24
    float rotate;                                // 0x28
    unsigned int color;                          // 0x2c
    unsigned short patNum;                       // 0x30
    short zoffs;                                 // 0x32
    float transparency;                          // 0x34
    ccTex tex;                                   // 0x38
    ccChunkIndex *index;                         // 0x44
    ccEffUVPat *pat;                             // 0x48
    unsigned int wh;                             // 0x4c
    sceGsAlpha alpha;                            // 0x50
    unsigned long test;                          // 0x58
    unsigned short flag;                         // 0x60
    unsigned short prim;                         // 0x62
};

struct ccModel_MatrixD0
{   // size 0x160
    _sceDmaTag nextTag;                          // 0x00
    unsigned long gtag0[2];                      // 0x10
    unsigned long gtagData[1][2];                // 0x20
    unsigned int vtag0[4];                       // 0x30
    float localScreen[4][4];                     // 0x40
    float lightColor[4][4];                      // 0x80
    float localLight[4][4];                      // 0xc0
    float clipMin[4];                            // 0x100
    float clipMax[4];                            // 0x110
    float fogMin;                                // 0x120
    float fogMax;                                // 0x124
    float fogB;                                  // 0x128
    float fogA;                                  // 0x12c
    float scissorMin[4];                         // 0x130
    float scissorMax[4];                         // 0x140
    unsigned int vtag1[4];                       // 0x150
};

struct ccModel_MatrixD1
{   // size 0x10
    _sceDmaTag nextTag;                          // 0x00
};

struct ccModel_MatrixPacket
{   // size 0x170
    ccModel_MatrixD0 d0;                         // 0x00
    ccModel_MatrixD1 d1;                         // 0x160
};

struct ccModel_ModelD0
{   // size 0x30
    _sceDmaTag callTag;                          // 0x00
    unsigned int vif0[8];                        // 0x10
};

class ccClutRoll
{   // size 0x10
public:
    ~ccClutRoll();
    void ClearRollRange();

    unsigned int *data;                          // 0x00
    ccClutChunk *clutChunk;                      // 0x04
    int cnt;                                     // 0x08
    short start;                                 // 0x0c
    short end;                                   // 0x0e
};

struct ccBuffPos
{   // size 0x4
    short x;                                     // 0x00
    short y;                                     // 0x02
};

struct sdsVif1
{   // size 0x20
    unsigned int vif[8];                         // 0x00
};

class ccEffObj : public ccCoord
{   // size 0x110
public:
    // inline constructors, as ccObj's
    ccEffObj() {}
    ccEffObj( ccEffChunk *chunk ) { Init( chunk ); }
    ccEffObj( ccEffChunk *chunk, ccCoordChunk *own );
    void EndAnm();
    void DrawNoAnm();
    void SetRenderState( CC_RENDER_STATE_TYPE state, int value );
    int CheckAnimate();
    void ChangeClut( ccClutChunk *clutChunk, ccClutChunk *chunk );
    int Animate( int frame );
    void StartAnm();
    void Init( ccEffChunk *chunk );

    ccEff eff;                                   // 0x90
    ccChunkIndex *index;                         // 0x100
    unsigned char partFlag;                      // 0x104
    unsigned short pat;                          // 0x106
};

struct ccDebugCam
{   // size 0xa0
    ccCam cam;                                   // 0x00
    sceVu0FMATRIX matrix;                        // 0x50
    unsigned char flag;                          // 0x90
    unsigned char type;                          // 0x91
    float spd;                                   // 0x94
};

struct ccModel_MaterialPacket
{   // size 0xd0
    _sceDmaTag nextTag;                          // 0x00
    unsigned long gtag0[2];                      // 0x10
    unsigned long gtagData[8][2];                // 0x20
    unsigned int vtag0[12];                      // 0xa0
};

struct sdpVif1
{   // size 0x20
    unsigned int vif[8];                         // 0x00
};

struct shdTransDma4
{   // size 0x10
    _sceDmaTag dmaTag;                           // 0x00
};

struct Spad00
{   // size 0x140
    float min[4];                                // 0x00
    float max[4];                                // 0x10
    float rv1[4];                                // 0x20
    float rv2[4];                                // 0x30
    float rv3[4];                                // 0x40
    float v1[4];                                 // 0x50
    float v2[4];                                 // 0x60
    float v3[4];                                 // 0x70
    float n[4];                                  // 0x80
    float n1[4];                                 // 0x90
    float (*nTbl)[4];                            // 0xa0
    sceVu0IVECTOR iv1;                           // 0xb0
    int iv2[4];                                  // 0xc0
    int iv3[4];                                  // 0xd0
    int in[4];                                   // 0xe0
    int in1[4];                                  // 0xf0
    int (*inTbl)[4];                             // 0x100
    ccShadowPolyWork *pTbl;                      // 0x104
    ccShadowVertWork *vTbl;                      // 0x108
    ccShadowWork *wTbl;                          // 0x10c
    int id1;                                     // 0x110
    int id2;                                     // 0x114
    int id3;                                     // 0x118
    int idx;                                     // 0x11c
    int idmax;                                   // 0x120
    short error;                                 // 0x124
    short nNum;                                  // 0x126
    int vNum;                                    // 0x128
    int wNum;                                    // 0x12c
    int iNum;                                    // 0x130
    int nf0;                                     // 0x134
    int nf1;                                     // 0x138
    int nf2;                                     // 0x13c
};

struct ccShortVector3
{   // size 0x6
    short x;                                     // 0x00
    short y;                                     // 0x02
    short z;                                     // 0x04
};

struct ccShadowVertWork
{   // size 0x8
    ccShortVector3 vec;                          // 0x00
    short nid;                                   // 0x06
};

struct ftb_00
{   // size 0xa0
    sceGsFrame frame;                            // 0x00
    unsigned long framea;                        // 0x08
    sceGsXyoffset xyoffset;                      // 0x10
    unsigned long xyoffseta;                     // 0x18
    sceGsFba fba;                                // 0x20
    unsigned long fbaa;                          // 0x28
    sceGsTest test;                              // 0x30
    unsigned long testa;                         // 0x38
    sceGsZbuf zbuf;                              // 0x40
    unsigned long zbufa;                         // 0x48
    sceGsAlpha alpha;                            // 0x50
    unsigned long alphaa;                        // 0x58
    sceGsRgbaq rgbaq;                            // 0x60
    unsigned long rgbaqa;                        // 0x68
    sceGsScissor scissor;                        // 0x70
    unsigned long scissora;                      // 0x78
    sceGsXyz xyz0;                               // 0x80
    unsigned long xyz0a;                         // 0x88
    sceGsXyz xyz1;                               // 0x90
    unsigned long xyz1a;                         // 0x98
};

struct ftb_0
{   // size 0xb0
    sceGifTag g0Tag;                             // 0x00
    ftb_00 g0;                                   // 0x10
};

struct sdsVif2
{   // size 0x10
    unsigned int vif[4];                         // 0x00
};

struct ccClutChunkDesc
{   // size 0x8
    unsigned short flag;                         // 0x00
    unsigned char cpsm;                          // 0x02
    unsigned char psm;                           // 0x03
    ccBuffPos pos;                               // 0x04
};

struct shdTransUp0
{   // size 0x110
    float clipXY0[4];                            // 0x00
    float clipXY1[4];                            // 0x10
    float clipZ[4];                              // 0x20
    float clipMin[4];                            // 0x30
    float clipMax[4];                            // 0x40
    float local_screen[4][4];                    // 0x50
    unsigned long gtag0[2];                      // 0x90
    unsigned long gtag1[2];                      // 0xa0
    unsigned long color0;                        // 0xb0
    unsigned long color0a;                       // 0xb8
    unsigned long color1;                        // 0xc0
    unsigned long color1a;                       // 0xc8
    unsigned long alpha0;                        // 0xd0
    unsigned long alpha0a;                       // 0xd8
    unsigned long alpha1;                        // 0xe0
    unsigned long alpha1a;                       // 0xe8
    float lightNormal[4];                        // 0xf0
    float shadowVector[4];                       // 0x100
};

struct gss_Gif00
{   // size 0x70
    sceGsFrame frame;                            // 0x00
    unsigned long framea;                        // 0x08
    sceGsZbuf zbuf;                              // 0x10
    unsigned long zbufa;                         // 0x18
    sceGsFba fba;                                // 0x20
    unsigned long fbaa;                          // 0x28
    sceGsXyoffset xyoffset;                      // 0x30
    unsigned long xyoffseta;                     // 0x38
    sceGsTest test;                              // 0x40
    unsigned long testa;                         // 0x48
    sceGsRgbaq rgbaq;                            // 0x50
    unsigned long rgbaqa;                        // 0x58
    sceGsScissor scissor;                        // 0x60
    unsigned long scissora;                      // 0x68
};

struct gss_Gif0
{   // size 0x80
    sceGifTag g0Tag;                             // 0x00
    gss_Gif00 g0;                                // 0x10
};

struct gss_Packet
{   // size 0xa0
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    gss_Gif0 gif0;                               // 0x20
};

struct ccDrawModelParam
{   // size 0x1a0
    float local_screen[4][4];                    // 0x00
    float m0[4][4];                              // 0x40
    float center[4];                             // 0x80
    float (*local_world)[4][4];                  // 0x90
    sceVu0FMATRIX lightNormal;                   // 0xa0
    float lightColor[4][4];                      // 0xe0
    float transparency;                          // 0x120
    float t;                                     // 0x124
    unsigned long prim;                          // 0x128
    unsigned long prim2;                         // 0x130
    unsigned long alpha;                         // 0x138
    unsigned long test;                          // 0x140
    unsigned long tex1;                          // 0x148
    int microCode;                               // 0x150
    ccDrawEnv *env;                              // 0x154
    ccView *view;                                // 0x158
    ccLayer *layer;                              // 0x15c
    ccModifier *modifier;                        // 0x160
    ccModel *model;                              // 0x164
    unsigned short flag;                         // 0x168
    unsigned short type;                         // 0x16a
    float vertexScale;                           // 0x16c
    ccMmat *mmat;                                // 0x170
    unsigned short mmatNum;                      // 0x174
    unsigned short rwflag;                       // 0x176
    unsigned short dmaTagSize;                   // 0x178
    _sceDmaTag *dmaTagData;                      // 0x17c
    unsigned int vertexNum;                      // 0x180
    ccModelDmaVertex *vertexData;                // 0x184
    ccModelDmaNormal *normalData;                // 0x188
    ccModelDmaColor *colorData;                  // 0x18c
    ccModelDmaST *stData;                        // 0x190
    ccMaterial *material;                        // 0x194
    ccTexChunk *texChunk;                        // 0x198
    ccBoneData *bone2Buff;                       // 0x19c
};

struct ccVertexMinMum
{   // size 0x18
    int minx;                                    // 0x00
    int maxx;                                    // 0x04
    int miny;                                    // 0x08
    int maxy;                                    // 0x0c
    int minz;                                    // 0x10
    int maxz;                                    // 0x14
};

struct ccMorphTarget
{   // size 0x8
    ccModel *targetModel;                        // 0x00
    float rate;                                  // 0x04
};

class ccMorpher : public ccModifier
{   // size 0x94
public:
    // inline constructor: retail has no out-of-line copy
    ccMorpher()
    {
        type = 1;
        targetNum = 0;
    }
    // inline here too: that leaves Modify to place the vtable, which retail has in libcc3d.cpp with both destructors
    virtual inline ~ccMorpher();
    virtual void Modify( ccDrawModelParam *param );
    void SetTargetNum( int num );
    void SetTarget( ccModel *model, float rate, int num );

    unsigned short targetNum;                    // 0x10
    ccMorphTarget targetTbl[16];                 // 0x14
};

class ccNoize : public ccModifier
{   // size 0x14
public:
    float scale;                                 // 0x10
};

struct ccShadowDmaSide
{   // size 0x10
    ccShortVector3 v1;                           // 0x00
    short idn1;                                  // 0x06
    ccShortVector3 v2;                           // 0x08
    short idn2;                                  // 0x0e
};

struct ccAnmObjCtrlFlag
{   // size 0x4
    unsigned int trans : 3;                      // 0x00
    unsigned int rot : 3;                        // 0x00
    unsigned int scale : 3;                      // 0x00
    unsigned int tp : 3;                         // 0x00
};

class ccAnmObjCtrl : public ccAnmCtrl
{   // size 0x18
public:
    ccAnmObjCtrlFlag flag;                       // 0x04
    void *trans;                                 // 0x08
    void *rot;                                   // 0x0c
    void *scale;                                 // 0x10
    void *tp;                                    // 0x14
};

struct Spad01
{   // size 0x400
    float cs[4][4];                              // 0x00
    float lc[4][4];                              // 0x40
    float ls[4][4];                              // 0x80
    float m0[4][4];                              // 0xc0
    float m1[4][4];                              // 0x100
    float ln[4];                                 // 0x140
    float bbox[3][4];                            // 0x150
    float sv[4];                                 // 0x180
    float n[4];                                  // 0x190
    float clipXY[4];                             // 0x1a0
    float clipZ[4];                              // 0x1b0
    unsigned long alpha0;                        // 0x1c0
    unsigned long alpha1;                        // 0x1c8
    unsigned long alpha2;                        // 0x1d0
    unsigned long color0;                        // 0x1d8
    unsigned long color1;                        // 0x1e0
    unsigned long color2;                        // 0x1e8
    ccShadowPacket *shd;                         // 0x1f0
    sceVu0FVECTOR spos;                          // 0x200
    unsigned char nchk[494];                     // 0x210
};

struct sdnVif0
{   // size 0x10
    unsigned int vif[4];                         // 0x00
};

struct tfb_Gif00
{   // size 0x80
    sceGsFrame frame;                            // 0x00
    unsigned long framea;                        // 0x08
    sceGsZbuf zbuf;                              // 0x10
    unsigned long zbufa;                         // 0x18
    sceGsFba fba;                                // 0x20
    unsigned long fbaa;                          // 0x28
    sceGsXyoffset xyoffset;                      // 0x30
    unsigned long xyoffseta;                     // 0x38
    sceGsTex1 tex1;                              // 0x40
    unsigned long tex1a;                         // 0x48
    sceGsClamp clamp;                            // 0x50
    unsigned long clampa;                        // 0x58
    sceGsTest test;                              // 0x60
    unsigned long testa;                         // 0x68
    sceGsRgbaq rgbaq;                            // 0x70
    unsigned long rgbaqa;                        // 0x78
};

struct tfb_Gif01
{   // size 0x70
    sceGsTexflush texflush;                      // 0x00
    unsigned long texflusha;                     // 0x08
    sceGsTex0 tex0;                              // 0x10
    unsigned long tex0a;                         // 0x18
    sceGsScissor scissor;                        // 0x20
    unsigned long scissora;                      // 0x28
    sceGsUv uv0;                                 // 0x30
    unsigned long uv0a;                          // 0x38
    sceGsXyz xyz0;                               // 0x40
    unsigned long xyz0a;                         // 0x48
    sceGsUv uv1;                                 // 0x50
    unsigned long uv1a;                          // 0x58
    sceGsXyz xyz1;                               // 0x60
    unsigned long xyz1a;                         // 0x68
};

struct tfb_Gif0
{   // size 0x90
    sceGifTag g0Tag;                             // 0x00
    tfb_Gif00 g0;                                // 0x10
    tfb_Gif01 g1[0];                             // 0x90
};

struct shdTransDma0
{   // size 0x140
    _sceDmaTag dmaTag;                           // 0x00
    unsigned int vifTag0[4];                     // 0x10
    shdTransUp0 up;                              // 0x20
    unsigned int vifTag1[4];                     // 0x130
};

struct shdTransDma1
{   // size 0x10
    _sceDmaTag dmaTag;                           // 0x00
};

struct shdTransPacket
{   // size 0x160
    shdTransDma0 d0;                             // 0x00
    shdTransDma1 d1;                             // 0x140
    shdTransDma4 d2;                             // 0x150
};

struct ccShadowDmaPoly
{   // size 0x18
    ccShortVector3 v1;                           // 0x00
    short nid;                                   // 0x06
    ccShortVector3 v2;                           // 0x08
    short d1;                                    // 0x0e
    ccShortVector3 v3;                           // 0x10
    short d2;                                    // 0x16
};

struct ftb_Packet
{   // size 0xd0
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    ftb_0 gif0;                                  // 0x20
};

struct ttbl
{   // size 0x10
    unsigned long rate;                          // 0x00
    ccModelDmaVertex *vertex;                    // 0x08
};

struct ccAnmLightCtrlFlag
{   // size 0x4
    unsigned int trans : 3;                      // 0x00
    unsigned int rot : 3;                        // 0x00
    unsigned int color : 3;                      // 0x00
    unsigned int intensity : 3;                  // 0x00
    unsigned int farDownStart : 3;               // 0x00
    unsigned int farDownEnd : 3;                 // 0x00
    unsigned int hotSpot : 3;                    // 0x00
    unsigned int fallOff : 3;                    // 0x00
};

class ccAnmDirectLightCtrl : public ccAnmCtrl
{   // size 0x28
public:
    ccAnmLightCtrlFlag flag;                     // 0x04
    void *trans;                                 // 0x08
    void *rot;                                   // 0x0c
    void *color;                                 // 0x10
    void *intensity;                             // 0x14
    void *farDownStart;                          // 0x18
    void *farDownEnd;                            // 0x1c
    void *hotSpot;                               // 0x20
    void *fallOff;                               // 0x24
};

class ccAnmSpotLightCtrl : public ccAnmCtrl
{   // size 0x28
public:
    ccAnmLightCtrlFlag flag;                     // 0x04
    void *trans;                                 // 0x08
    void *rot;                                   // 0x0c
    void *color;                                 // 0x10
    void *intensity;                             // 0x14
    void *farDownStart;                          // 0x18
    void *farDownEnd;                            // 0x1c
    void *hotSpot;                               // 0x20
    void *fallOff;                               // 0x24
};

struct BuffTransShdGif00_Sprite
{   // size 0x50
    sceGsClamp clamp;                            // 0x00
    unsigned long clampa;                        // 0x08
    sceGsUv uv0;                                 // 0x10
    unsigned long uv0a;                          // 0x18
    sceGsXyz xyz0;                               // 0x20
    unsigned long xyz0a;                         // 0x28
    sceGsUv uv1;                                 // 0x30
    unsigned long uv1a;                          // 0x38
    sceGsXyz xyz1;                               // 0x40
    unsigned long xyz1a;                         // 0x48
};

struct BuffTransShdGif00
{   // size 0x80
    sceGsTexflush texflush;                      // 0x00
    unsigned long texflusha;                     // 0x08
    sceGsTexa texa;                              // 0x10
    unsigned long texaa;                         // 0x18
    sceGsTex0 tex0;                              // 0x20
    unsigned long tex0a;                         // 0x28
    sceGsTex1 tex1;                              // 0x30
    unsigned long tex1a;                         // 0x38
    sceGsTest test;                              // 0x40
    unsigned long testa;                         // 0x48
    sceGsClamp alpha;                            // 0x50
    unsigned long alphaa;                        // 0x58
    sceGsRgbaq rgbaq;                            // 0x60
    unsigned long rgbaqa;                        // 0x68
    sceGsZbuf zbuf;                              // 0x70
    unsigned long zbufa;                         // 0x78
    BuffTransShdGif00_Sprite sp[0];              // 0x80
};

struct BuffTransShdGif0
{   // size 0x90
    sceGifTag f1Tag;                             // 0x00
    BuffTransShdGif00 f1;                        // 0x10
};

class ccOmniLight : public ccLight
{   // size 0xd0
public:
    // retail inlines it at every `new ccOmniLight` (no out-of-line copy)
    ccOmniLight() : ccLight( CC_LIGHT_OMNI, 1 ) { Init( chunk ); }
    ccOmniLight( ccLightChunk *chunk ) : ccLight( chunk, 0 ) { Init( chunk ); }
    // invented names: set the far end of the fall-off (with its square) and the colour; in
    // ccGimSymbol's constructor retail loads the light once, before the constants, as through members
    void SetFarDownEnd( float end )
    {
        farDownEnd = end;
        farDownEnd2 = end * end;
    }
    void SetColor( unsigned int col, float rate );
    virtual ~ccOmniLight();
    virtual int CheckRange( ccLightSetInfo *setInfo, float *checkPos );
    void Init( ccLightChunk * );

    float color[4];                              // 0xb0
    float intensity;                             // 0xc0
    float farDownStart;                          // 0xc4
    float farDownEnd;                            // 0xc8
    float farDownEnd2;                           // 0xcc
};

struct sdpVif0
{   // size 0x30
    unsigned int vif[12];                        // 0x00
};

class ccPart : public ccCoord
{   // size 0xa0
public:
    // inline constructors, as ccObj's
    ccPart() {}
    ccPart( ccPartChunk *chunk ) { Init( chunk ); }
    ccPart( ccPartChunk *chunk, ccCoordChunk *own );
    void Init( ccPartChunk *chunk );

    ccChunkIndex *index;                         // 0x90
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct tfb_Packet
{   // size 0xb0
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    tfb_Gif0 gif0;                               // 0x20
};

struct fsb_Gif00_Sprite
{   // size 0x40
    sceGsUv uv0;                                 // 0x00
    unsigned long uv0a;                          // 0x08
    sceGsXyz xyz0;                               // 0x10
    unsigned long xyz0a;                         // 0x18
    sceGsUv uv1;                                 // 0x20
    unsigned long uv1a;                          // 0x28
    sceGsXyz xyz1;                               // 0x30
    unsigned long xyz1a;                         // 0x38
};

struct fsb_Gif00
{   // size 0xc0
    sceGsFrame frame;                            // 0x00
    unsigned long framea;                        // 0x08
    sceGsZbuf zbuf;                              // 0x10
    unsigned long zbufa;                         // 0x18
    sceGsXyoffset xyoffset;                      // 0x20
    unsigned long xyoffseta;                     // 0x28
    sceGsScissor scissor;                        // 0x30
    unsigned long scissora;                      // 0x38
    sceGsFba fba;                                // 0x40
    unsigned long fbaa;                          // 0x48
    sceGsTexflush texflush;                      // 0x50
    unsigned long texflusha;                     // 0x58
    sceGsTexa texa;                              // 0x60
    unsigned long texaa;                         // 0x68
    sceGsTex0 tex0;                              // 0x70
    unsigned long tex0a;                         // 0x78
    sceGsTex1 tex1;                              // 0x80
    unsigned long tex1a;                         // 0x88
    sceGsTest test;                              // 0x90
    unsigned long testa;                         // 0x98
    sceGsClamp alpha;                            // 0xa0
    unsigned long alphaa;                        // 0xa8
    sceGsRgbaq rgbaq;                            // 0xb0
    unsigned long rgbaqa;                        // 0xb8
    fsb_Gif00_Sprite sp[0];                      // 0xc0
};

struct fsb_Gif0
{   // size 0xd0
    sceGifTag f1Tag;                             // 0x00
    fsb_Gif00 f1;                                // 0x10
};

struct ccAnmMatCtrlFlag
{   // size 0x4
    unsigned int upos : 3;                       // 0x00
    unsigned int vpos : 3;                       // 0x00
};

class ccAnmMatCtrl : public ccAnmCtrl
{   // size 0x10
public:
    ccAnmMatCtrlFlag flag;                       // 0x04
    void *upos;                                  // 0x08
    void *vpos;                                  // 0x0c
};

class ccDirectLight : public ccLight
{   // size 0x160
public:
    // inline constructor (retail has no out-of-line copy: ccCreateLight)
    ccDirectLight( ccLightChunk *chunk ) : ccLight( chunk, 0 ) { Init( chunk ); }
    // invented names: the inverse of lwMatrix, worked out again when lwMatrix is stale (retail inlines
    // them in CheckRange); the bodies are in libcc3d.cpp, since here they change how EVENTAREA01's
    // constructor compiles
    void UpdateInvertMatrix();
    float (*GetInvertMatrix())[4];
    virtual ~ccDirectLight();
    virtual int CheckRange( ccLightSetInfo *setInfo, float *checkPos );
    void Init( ccLightChunk * );

    sceVu0FMATRIX matrix;                        // 0xb0
    sceVu0FMATRIX invertMatrix;                  // 0xf0
    sceVu0FVECTOR color;                         // 0x130
    float intensity;                             // 0x140
    float farDownStart;                          // 0x144
    float farDownEnd;                            // 0x148
    float hotSpot;                               // 0x14c
    float fallOff;                               // 0x150
    float fallOff2;                              // 0x154
};

struct sdpVif2
{   // size 0x10
    unsigned int vif[4];                         // 0x00
};

struct ccEffPac0
{   // size 0x1b0
    _sceDmaTag nextTag1;                         // 0x00
    _sceDmaTag nextTag2;                         // 0x10
    unsigned int vif0[4];                        // 0x20
    float matrix[4][4];                          // 0x30
    float scaleX;                                // 0x70
    float scaleY;                                // 0x74
    float rotsin;                                // 0x78
    float rotcos;                                // 0x7c
    float fogInfo[4];                            // 0x80
    sceGifTag gtag0;                             // 0x90
    sceGsAlpha alpha;                            // 0xa0
    unsigned long alphaAdrs;                     // 0xa8
    sceGsTest test;                              // 0xb0
    unsigned long testAdrs;                      // 0xb8
    sceGsTexflush texflush;                      // 0xc0
    unsigned long texflushAdrs;                  // 0xc8
    sceGsTex0 tex0;                              // 0xd0
    unsigned long tex0Adrs;                      // 0xd8
    sceGsTex1 tex1;                              // 0xe0
    unsigned long tex1Adrs;                      // 0xe8
    sceGsMiptbp1 miptbp1;                        // 0xf0
    unsigned long miptbp1Adrs;                   // 0xf8
    sceGsClamp clamp;                            // 0x100
    unsigned long clampAdrs;                     // 0x108
    sceGsRgbaq rgbaq;                            // 0x110
    unsigned long rgbaqAdrs;                     // 0x118
    sceGsFogcol fogcol;                          // 0x120
    unsigned long fogcolAdrs;                    // 0x128
    sceGsZbuf zbuf;                              // 0x130
    unsigned long zbufAdrs;                      // 0x138
    sceGifTag gtag1;                             // 0x140
    unsigned int vif1[8];                        // 0x150
    unsigned int uv0;                            // 0x170
    unsigned int uv1;                            // 0x174
    unsigned int uv2;                            // 0x178
    unsigned int uv3;                            // 0x17c
    unsigned int vif2[2];                        // 0x180
    float x0;                                    // 0x188
    float y0;                                    // 0x18c
    float x1;                                    // 0x190
    float y1;                                    // 0x194
    float x2;                                    // 0x198
    float y2;                                    // 0x19c
    float x3;                                    // 0x1a0
    float y3;                                    // 0x1a4
    unsigned int vif3[2];                        // 0x1a8
};

struct BuffTransShdPacket
{   // size 0xb0
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    BuffTransShdGif0 gif0;                       // 0x20
};

struct ccTexChunkDesc
{   // size 0x18
    unsigned short flag;                         // 0x00
    unsigned char psm;                           // 0x02
    unsigned char tw;                            // 0x03
    unsigned char th;                            // 0x04
    unsigned char mipmap;                        // 0x05
    unsigned char aref;                          // 0x06
    ccBuffPos pos[4];                            // 0x08
};

struct fsb_Packet
{   // size 0xf0
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    fsb_Gif0 gif0;                               // 0x20
};

class ccAnmDistantLightCtrl : public ccAnmCtrl
{   // size 0x14
public:
    ccAnmLightCtrlFlag flag;                     // 0x04
    void *rot;                                   // 0x08
    void *color;                                 // 0x0c
    void *intensity;                             // 0x10
};

struct sdsVif0
{   // size 0x10
    unsigned int vif[4];                         // 0x00
};

struct ccShadowPolyWork
{   // size 0x8
    short id1;                                   // 0x00
    short id2;                                   // 0x02
    short id3;                                   // 0x04
    short nid;                                   // 0x06
};

class ccSpotLight : public ccLight
{   // size 0x160
public:
    // inline constructor (retail has no out-of-line copy: ccCreateLight)
    ccSpotLight( ccLightChunk *chunk ) : ccLight( chunk, 0 ) { Init( chunk ); }
    // invented names: the inverse of lwMatrix, worked out again when lwMatrix is stale (retail inlines
    // them in CheckRange); the bodies are in libcc3d.cpp, since here they change how EVENTAREA01's
    // constructor compiles
    void UpdateInvertMatrix();
    float (*GetInvertMatrix())[4];
    virtual ~ccSpotLight();
    virtual int CheckRange( ccLightSetInfo *setInfo, float *checkPos );
    void Init( ccLightChunk * );

    float matrix[4][4];                          // 0xb0
    float invertMatrix[4][4];                    // 0xf0
    float color[4];                              // 0x130
    float intensity;                             // 0x140
    float farDownStart;                          // 0x144
    float farDownEnd;                            // 0x148
    float hotSpot;                               // 0x14c
    float fallOff;                               // 0x150
    float hotSpotTan;                            // 0x154
    float fallOffTan;                            // 0x158
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct ccShadowWork
{   // size 0x14
    short flag;                                  // 0x00
    int id1;                                     // 0x04
    int id2;                                     // 0x08
    int idn1;                                    // 0x0c
    int idn2;                                    // 0x10
};

struct CreateTbl
{   // size 0x4
    ccMaterial *mat;                             // 0x00
};

class ccAnmOmniLightCtrl : public ccAnmCtrl
{   // size 0x1c
public:
    ccAnmLightCtrlFlag flag;                     // 0x04
    void *trans;                                 // 0x08
    void *color;                                 // 0x0c
    void *intensity;                             // 0x10
    void *farDownStart;                          // 0x14
    void *farDownEnd;                            // 0x18
};

struct colorTbl
{   // size 0x10
    unsigned int col[4];                         // 0x00
};

struct ccModel_ModelD1
{   // size 0x10
    _sceDmaTag nextTag;                          // 0x00
};

struct ccModel_ModelPacket
{   // size 0x40
    ccModel_ModelD0 d0;                          // 0x00
    ccModel_ModelD1 d1;                          // 0x30
};
void ccModelDmaTag_SetST( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type, ccModelDmaST *stData );
// The VU0 data memory holds a stack of ccCoord pointers for ccCoord::_SetLWMatrix: vi1 is the write index and vi2
// the index of the outermost coord whose lwMatrix is stale. Retail's _SetLWMatrix is the only user of the
// operations below (one site each); no C spelling reaches the vi registers, VU0 data memory or the vf registers.
// The names are invented: the engine's own macros aren't recorded.

// sets the write index vi1 and the mark vi2 to 1 (two `viaddi`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0InitStack() asm __volatile__( "viaddi $vi1, $vi0, 1 \n viaddi $vi2, $vi0, 1" )

// moves the mark vi2 to the write index vi1 (`viadd`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0MarkStackTop() asm __volatile__( "viadd $vi2, $vi0, $vi1" )

// pushes a pointer: `qmtc2` into vf1, then `vsqi` stores vf1 at vi1 and advances it
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0PushPointer( p ) asm __volatile__( "qmtc2 %0, $vf1 \n vsqi.xyzw $vf1xyzw, ($vi1++)" : : "r"( p ) )

// pushes the end marker: `vsqi` of vf0 (its low word is 0) at vi1, advancing it
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0PushEnd() asm __volatile__( "vsqi.xyzw $vf0xyzw, ($vi1++)" )

// sets the write index vi1 to one above the mark vi2 (`viaddi`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0SeekAboveMark() asm __volatile__( "viaddi $vi1, $vi2, 1" )

// pops the coord at the mark and its parent: `vlqi` of the entry at vi1 into vf21 and of the one at vi2 into
// vf20, then vi2 steps back one (`viaddi`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0PopPair() \
    asm __volatile__( "vlqi.xyzw $vf21xyzw, ($vi1++) \n vlqi.xyzw $vf20xyzw, ($vi2++) \n viaddi $vi2, $vi2, -1" )

// reads the pointer in vf21 (`qmfc2`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0ReadVF21( p ) asm __volatile__( "qmfc2 %0, $vf21" : "=r"( p ) )

// reads the pointer in vf20 (`qmfc2`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0ReadVF20( p ) asm __volatile__( "qmfc2 %0, $vf20" : "=r"( p ) )

// loads a ccCoord's lwMatrix (offset 0) into vf5-vf8 (four `lqc2`; the offset is in the template because the
// compiler would fold a member address into an `addiu` retail doesn't have)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0LoadWorldMatrixVF5( c ) \
    asm __volatile__( "lqc2 $vf5, 0(%0) \n lqc2 $vf6, 16(%0) \n lqc2 $vf7, 32(%0) \n lqc2 $vf8, 48(%0)" : : "r"( c ) )

// loads a ccCoord's matrix (offset 0x40) into vf5-vf8
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0LoadLocalMatrixVF5( c ) \
    asm __volatile__( "lqc2 $vf5, 64(%0) \n lqc2 $vf6, 80(%0) \n lqc2 $vf7, 96(%0) \n lqc2 $vf8, 112(%0)" : : "r"( c ) )

// loads a ccCoord's matrix (offset 0x40) into vf9-vf12
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0LoadLocalMatrixVF9( c ) \
    asm __volatile__( "lqc2 $vf9, 64(%0) \n lqc2 $vf10, 80(%0) \n lqc2 $vf11, 96(%0) \n lqc2 $vf12, 112(%0)" : : "r"( c ) )

// multiplies the matrix in vf5-vf8 by the one in vf9-vf12, the product in vf5-vf8 (`vmulax`, `vmadday`,
// `vmaddaz`, `vmaddw` per row, then `vmove`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0MulMatrixVF5VF9() \
    asm __volatile__( "vmulax.xyzw $ACC, $vf5, $vf9x \n vmadday.xyzw $ACC, $vf6, $vf9y \n vmaddaz.xyzw $ACC, $vf7, $vf9z \n vmaddw.xyzw $vf1, $vf8, $vf9w \n" \
                      "vmulax.xyzw $ACC, $vf5, $vf10x \n vmadday.xyzw $ACC, $vf6, $vf10y \n vmaddaz.xyzw $ACC, $vf7, $vf10z \n vmaddw.xyzw $vf2, $vf8, $vf10w \n" \
                      "vmulax.xyzw $ACC, $vf5, $vf11x \n vmadday.xyzw $ACC, $vf6, $vf11y \n vmaddaz.xyzw $ACC, $vf7, $vf11z \n vmaddw.xyzw $vf3, $vf8, $vf11w \n" \
                      "vmulax.xyzw $ACC, $vf5, $vf12x \n vmadday.xyzw $ACC, $vf6, $vf12y \n vmaddaz.xyzw $ACC, $vf7, $vf12z \n vmaddw.xyzw $vf8, $vf8, $vf12w \n" \
                      "vmove.xyzw $vf5, $vf1 \n vmove.xyzw $vf6, $vf2 \n vmove.xyzw $vf7, $vf3" )

// steps vi2 back and loads the entry there into the x word of vf20 (`vlqd`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0PopNext() asm __volatile__( "vlqd.x $vf20x, (--$vi2)" )

// stores vf5-vf8 to a ccCoord's lwMatrix (four `sqc2`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0StoreMatrixVF5( c ) \
    asm __volatile__( "sqc2 $vf5, 0(%0) \n sqc2 $vf6, 16(%0) \n sqc2 $vf7, 32(%0) \n sqc2 $vf8, 48(%0)" : : "r"( c ) )

// reads the stack mark vi2 (`cfc2`)
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one (AGENTS.md, R18 ruling)
#define ccVu0ReadStackMark( n ) asm __volatile__( "cfc2 %0, $vi2" : "=r"( n ) )

// waits until VU0 is idle: six nops, `bc2t` back to them while VU0 is running, its delay slot nop, and one more
// the assembler adds (invented name: the engine's own macro isn't recorded). Retail has this nine-word sequence
// twice in _ccCheckBoundingBoxEx (here before the setup; ccVu0WaitDone after the microprogram call). MWCC has
// no C form for COP2 branches
// RULE-EXCEPTION: R18, an original asm helper: its branch is the COP2 condition `bc2t` (AGENTS.md, R18 ruling)
#define ccVu0WaitIdle() \
    asm __volatile__( "vu0idle: nop \n nop \n nop \n nop \n nop \n nop \n bc2t vu0idle \n nop" )

// the same wait after the microprogram call (invented name); a second macro because the assembler rejects a
// label defined twice in one function
// RULE-EXCEPTION: R18, an original asm helper: its branch is the COP2 condition `bc2t` (AGENTS.md, R18 ruling)
#define ccVu0WaitDone() \
    asm __volatile__( "vu0done: nop \n nop \n nop \n nop \n nop \n nop \n bc2t vu0done \n nop" )

// converts a fixed-point integer with no fraction bits to a float with VU0's vitof0 (invented name: the engine's
// own macro isn't recorded). Retail has `qmtc2; vitof0.x $vf1x,$vf1x; qmfc2` in ccMorpher::Modify; a C cast of
// an integer emits cvt.s.w, never a VU0 move
// RULE-EXCEPTION: R18, an original asm helper: VU0 moves and a VU0 conversion (AGENTS.md, R18 ruling)
#define ccVu0ItoF0( f, i ) \
    asm __volatile__( "qmtc2 %1, $vf1 \n vitof0.x $vf1x, $vf1x \n qmfc2 %0, $vf1" : "=r"( f ) : "r"( i ) )

// a morph target's weight as four packed 12-bit fixed point halves (invented name). Retail has the sequence once, in
// ccMorpher::Modify: `qmtc2; vftoi12.x; qmfc2; dsll; or; dsll; or`. Its line table gives each of the seven instructions
// a source line of its own, like ccBlendVertices' below, and the debug info records no local for the value held in t0:
// the original wrote them all in assembly. With ccVu0FtoI12 and the packing in C (eleven spellings, one an inline
// function) the compiler schedules the store's address in among the shifts; retail keeps the seven together
// RULE-EXCEPTION: R18, an original asm helper: VU0 moves, a VU0 conversion and the packing written with them
// (AGENTS.md, R18 ruling)
#define ccVu0PackWeight( d, f ) \
    asm __volatile__( "qmtc2 %1, $vf1 \n vftoi12.x $vf1x, $vf1x \n qmfc2 %0, $vf1 \n dsll $t0, %0, 16 \n" \
                      "or $t0, $t0, %0 \n dsll $t0, $t0, 16 \n or %0, $t0, %0" : "=r"( d ) : "r"( f ) )

// blends num vertices toward targetNum other sets of them (invented name: ccMorpher::Modify's loop, the only
// one). Retail walks the source vertices with unaligned quadword loads and, for every target, accumulates the
// difference times the target's weight in HI/LO with `psubh`/`pmaddh`: MWCC has no C form for the EE's parallel
// integer instructions, and the line table gives each instruction a source line. tbl holds each target's packed weight and vertex pointer
// RULE-EXCEPTION: R18, an original asm helper: its instructions are the EE's MMI ones (AGENTS.md, R18 ruling)
#define ccBlendVertices( dst, src, tbl, num, targetNum ) \
    asm __volatile__( "addu $t1, $zero, %3 \n dsll $t1, $t1, 1 \n addu $t1, $t1, %3 \n dsll $t1, $t1, 1 \n" \
                      "addu $t1, $t1, %0 \n addu $t6, $zero, %4 \n dsll $t6, $t6, 4 \n addu $t6, $t6, %2 \n" \
                      "morphvtx: ldl $t0, 7(%1) \n ldr $t0, 0(%1) \n addiu %1, %1, 6 \n addu $t4, $zero, %2 \n" \
                      "pmthi $zero \n pmtlo $zero \n pextlh $t0, $zero, $t0 \n" \
                      "morphtgt: lw $t2, 8($t4) \n ld $t3, 0($t4) \n addiu $t2, $t2, 6 \n ldl $t5, 1($t2) \n" \
                      "ldr $t5, -6($t2) \n sw $t2, 8($t4) \n addiu $t4, $t4, 16 \n pextlh $t3, $zero, $t3 \n" \
                      "pextlh $t5, $zero, $t5 \n psubh $t5, $t5, $t0 \n pmaddh $t5, $t5, $t3 \n bne $t4, $t6, morphtgt \n" \
                      "addiu %0, %0, 6 \n psraw $t5, $t5, 12 \n paddsh $t5, $t5, $t0 \n" \
                      "ppach $t5, $zero, $t5 \n sh $t5, -6(%0) \n dsrl $t5, $t5, 16 \n sh $t5, -4(%0) \n" \
                      "dsrl $t5, $t5, 16 \n sh $t5, -2(%0) \n bne %0, $t1, morphvtx" \
                      : : "r"( dst ), "r"( src ), "r"( tbl ), "r"( num ), "r"( targetNum ) )

// sets VU0's microprogram address register vi27 for the next vcallmsr (invented name). Retail has
// `ctc2 reg,$vi27` once, in _ccCheckBoundingBoxEx; MWCC emits COP2 moves only from assembly
// RULE-EXCEPTION: R18, an original asm helper: its one instruction is a VU0 control move (AGENTS.md, R18 ruling)
#define ccVu0SetMicroAddr( addr ) asm __volatile__( "ctc2 %0, $vi27" : : "r"( addr ) )

// loads the inputs of the bounding box microprogram into VU0's registers (invented name): four clip vectors into
// vf13-vf16 (a to d), a 4x4 matrix into vf1-vf4 (m) and three vertices into vf18-vf20 (v). Retail has these eleven
// `lqc2` once, in _ccCheckBoundingBoxEx. They are one statement because the assembler puts a nop after an asm
// statement that ends in a COP2 load, which retail doesn't have between them
// RULE-EXCEPTION: R18, an original asm helper: every instruction is a VU0 load (AGENTS.md, R18 ruling)
#define ccVu0LoadBoundingBoxInputs( a, b, c, d, m, v ) \
    asm __volatile__( "lqc2 $vf13, 0(%0) \n lqc2 $vf14, 0(%1) \n lqc2 $vf15, 0(%2) \n lqc2 $vf16, 0(%3) \n" \
                      "lqc2 $vf1, 0(%4) \n lqc2 $vf2, 16(%4) \n lqc2 $vf3, 32(%4) \n lqc2 $vf4, 48(%4) \n" \
                      "lqc2 $vf18, 0(%5) \n lqc2 $vf19, 16(%5) \n lqc2 $vf20, 32(%5)" \
                      : : "r"( a ), "r"( b ), "r"( c ), "r"( d ), "r"( m ), "r"( v ) )

// starts the VU0 microprogram whose address ccVu0SetMicroAddr set: `vcallmsr $vi27` with its delay slot (invented
// name). Retail has it once, in _ccCheckBoundingBoxEx, as lqc2, vcallmsr, nop, nop. The assembler treats vcallmsr
// as having a delay slot and fills it with the instruction before it unless a nop stands there: the first nop
// is that slot, the second one follows it
// RULE-EXCEPTION: R18, an original asm helper: its instruction is the VU0 microprogram call (AGENTS.md, R18 ruling)
#define ccVu0CallMicro() asm __volatile__( "nop \n vcallmsr $vi27 \n nop" )

// reads the result VU0's microprogram left in vi1 (invented name): `vnop` then `cfc2 reg,$vi1`. Retail has the
// pair once, in _ccCheckBoundingBoxEx
// RULE-EXCEPTION: R18, an original asm helper: its instructions are a VU0 nop and a VU0 control move
// (AGENTS.md, R18 ruling)
#define ccVu0ReadResult( r ) asm __volatile__( "vnop \n cfc2 %0, $vi1" : "=r"( r ) )

int _ccCheckBoundingBoxEx( float (*vec)[4], ccView *view, float (*localScreen)[4], int func );
// the VU0 microprogram the bounding box check runs (func is its address in VU memory, in 8-byte instructions)
extern "C" void mc0_CheckBoundingBox( void );
// the VU1 microprograms that draw a strip: the entry for the first strip and for the ones after it
extern "C" void mc01_Start00( void );
extern "C" void mc01_Start01( void );
extern "C" void mc02_Start00( void );
extern "C" void mc02_Start01( void );
// the VU1 microprograms that load a model's matrices and its object parameters
extern "C" void mc_SetMatrix( void );
extern "C" void mc_SetObjParam( void );
// the VU1 microprograms that draw a model's triangles: lit or unlit, clipped or not
extern "C" void mc_DrawEff( void );
extern "C" void mc03_SetParam( void );
extern "C" void mc_DrawTriL( void );
extern "C" void mc_DrawTriLC( void );
extern "C" void mc_DrawTriFast( void );
extern "C" void mc_DrawTriSFast( void );
void ccModelDmaTag_SetTag( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type );
unsigned int ccModelDmaTag_GetUseSize( unsigned int vertexNum, unsigned short type );
ccLight *ccCreateLight( ccLightChunk *chunk );
unsigned int ccModelDmaColor_GetUseSize( unsigned int vertexNum );
void ccBbox_SetBox( ccBbox *bbox, ccVertexMinMum *vmm, float scale );
unsigned int ccModelDmaNormal_GetUseSize( unsigned int vertexNum );
void ccModelDmaTag_SetColor( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type, ccModelDmaColor *colorData );
void ccModelDmaTag_SetVertex( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type, ccModelDmaVertex *vertexData );
_sceDmaTag *ccSetModelPacket( ccDrawModelParam *param );
void ccSetColor( float *vec, unsigned int col, float rate );

inline void ccOmniLight::SetColor( unsigned int col, float rate )
{
    ccSetColor( color, col, rate );
}
void ccModelDmaTag_SetNormal( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type, ccModelDmaNormal *normalData );
unsigned int ccModelDmaVertex_GetUseSize( unsigned int vertexNum );
void ccModelDmaData_SetDmaTag( ccMmat *mmat, unsigned short type );
void sceVu0InversMatrix2( float (*m0)[4], float (*m2)[4] );
_sceDmaTag *ccSetMaterialPacket( ccDrawModelParam *param );
void ccSetBlendColor( float *color, unsigned int col1, unsigned int col2, float rate );
unsigned int ccModelDmaST_GetUseSize( unsigned int vertexNum );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccCam defaultCamera;
extern ccDistantLight defaultDistantLight;

// invented name: turns an object's fog on or off
static inline void ccSetObjFogSw( ccObj *obj, int sw )
{
    obj->fogSW = sw;
}

// invented name: another texture for an object that has a model
static inline void ChangeObjTex( ccObj *obj, ccTexChunk *texChunk )
{
    if ( obj->model )
    {
        obj->model->ChangeTex( texChunk, (ccTexChunk *)0 );
    }
}

// invented name: ccModel::flag's blend bit
#define CC_MODEL_BLEND      0x20

// ccModel's inlines, which retail expands in several units
inline void ccModel::SetHitMatrix( float (*lwMatrix)[4] )
{
    if ( hit )
    {
        sceVu0CopyMatrix( hit->rm, lwMatrix );
        sceVu0InversMatrix( hit->im, lwMatrix );
    }
}

inline void ccModel::SetHitMatrix( ccCoord *coord )
{
    if ( hit )
    {
        coord->SetLWMatrix();
        sceVu0CopyMatrix( hit->rm, coord->lwMatrix );
        sceVu0InversMatrix( hit->im, coord->lwMatrix );
    }
}

inline void ccModel::HitEnable( int type )
{
    if ( hit )
    {
        hit->HitEnable( 0 );
        hit->type = type;
    }
}

#endif // LIBCC3D_H

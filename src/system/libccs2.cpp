// libccs2.cpp -- TODO: one-line purpose

#include "system/libccs2.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "system/syshelper.h"
#include "system/anmctrl.h"
#include "system/sysview.h"
#include "string.h"

/*
================
ccSetHitData
================
*/
#ifdef NON_MATCHING // 00149990 ccSetHitData__FP11HIT_POLYGONPA4_fiUi
void ccSetHitData( HIT_POLYGON *hit, float (*vt)[4], int , unsigned int attlibute )
{
    unsigned int nd;                         // v1
    unsigned short d;                        // v0
    float t[4];                              // sp+64
    // TODO
}
#endif

/*
================
ccStream::DecodeHeaderSection
================
*/
void ccStream::DecodeHeaderSection()
{
    int i;

    readBuff->ReadStruct( ccsName, sizeof( ccsName ) );
    version = readBuff->ReadU16();
    readBuff->ReadPadding( 4 );
    ccASSERT( version >= 0x90 );
    frameMax = readBuff->ReadU32();
    sceneNum = readBuff->ReadU32();
    if ( sceneNum )
    {
        sceneSizeTbl = (unsigned int *)ccMalloc( sceneNum << 2 );
        for ( i = 0; i < sceneNum; i++ )
        {
            sceneSizeTbl[i] = readBuff->ReadU32();
        }
    }
    else
    {
        sceneSizeTbl = 0;
    }
    state |= 1;
}

/*
================
ccStream::DecodeIndexSection
================
*/
void ccStream::DecodeIndexSection()
{
    unsigned int l_cpathIndexNum;
    unsigned int l_chunkIndexNum;
    ccCpathIndex *l_cpathIndex;
    ccChunkIndex *l_chunkIndex;
    int n;
    int i;

    l_cpathIndexNum = readBuff->ReadU32();
    l_chunkIndexNum = readBuff->ReadU32();
    l_cpathIndex = (ccCpathIndex *)ccMalloc( l_cpathIndexNum * sizeof( ccCpathIndex ) );
    l_chunkIndex = (ccChunkIndex *)ccMalloc( l_chunkIndexNum * sizeof( ccChunkIndex ) );
    for ( i = 0; i < l_cpathIndexNum; i++ )
    {
        int j;

        readBuff->ReadStruct( &l_cpathIndex[i], sizeof( ccCpathIndex ) );
        for ( j = 0; j < 32; j++ )
        {
            if ( !l_cpathIndex[i].name[j] )
            {
                break;
            }
        }
        for ( ; j < 32; j++ )
        {
            l_cpathIndex[i].name[j] = 0;
        }
    }
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        int j;

        l_chunkIndex[i].chunk = CC_CHUNK_UNSET;
        l_chunkIndex[i].subst = 0;
        l_chunkIndex[i].anmIndex = 0;
        l_chunkIndex[i].ccstag = 0;
        readBuff->ReadStruct( l_chunkIndex[i].name, 30 );
        n = readBuff->ReadU16();
        l_chunkIndex[i].path = l_cpathIndex[n].name;
        for ( j = 0; j < 32; j++ )
        {
            if ( !l_chunkIndex[i].name[j] )
            {
                break;
            }
        }
        for ( ; j < 32; j++ )
        {
            l_chunkIndex[i].name[j] = 0;
        }
    }
    l_chunkIndex[0].name[0] = 0;
    l_chunkIndex[0].chunk = 0;
    cpathIndex = l_cpathIndex;
    chunkIndex = l_chunkIndex;
    cpathIndexNum = l_cpathIndexNum;
    chunkIndexNum = l_chunkIndexNum;
}

/*
================
ccStream::DecodeSetupSection
================
*/
#ifdef NON_MATCHING // 00149ff0 DecodeSetupSection__8ccStreamFv
void ccStream::DecodeSetupSection()
{
    unsigned short ccstag;                   // s2
    unsigned int dp;                         // s0
    // TODO
}
#endif

/*
================
ccStream::Decode_Setup
================
*/
void ccStream::Decode_Setup()
{
}

// invented name: marks a chunk index with its section's tag
static inline void ccSetIndexTag( ccChunkIndex &index, unsigned short tag )
{
    index.ccstag = tag;
}

/*
================
ccStream::Decode_FBPage
================
*/
void ccStream::Decode_FBPage()
{
    int i;
    CCSTRM_FB_PAGE s0[1];
    CCSTRM_FB_PAGE_INFO s1[1];

    readBuff->ReadStruct( s0, sizeof( CCSTRM_FB_PAGE ) );
    ccSetIndexTag( chunkIndex[s0->myID], 0x1200 );
    for ( i = 0; i < s0->infoNum; i++ )
    {
        readBuff->ReadStruct( s1, sizeof( CCSTRM_FB_PAGE_INFO ) );
    }
}

/*
================
ccStream::Decode_FBRect
================
*/
void ccStream::Decode_FBRect()
{
    CCSTRM_FB_RECT s0[1];

    readBuff->ReadStruct( s0, sizeof( CCSTRM_FB_RECT ) );
    ccSetIndexTag( chunkIndex[s0->myID], 0x1100 );
}

// invented name: a blt group's chunk index: its section tag, and no chunk of its own
static inline void ccSetBltGrpIndex( ccChunkIndex &index )
{
    index.ccstag = 0x1000;
    index.chunk = 0;
}

/*
================
ccStream::Decode_BltGrp
================
*/
void ccStream::Decode_BltGrp()
{
    int i;
    CCSTRM_BLT_GRP s0[1];

    readBuff->ReadStruct( s0, sizeof( CCSTRM_BLT_GRP ) );
    ccSetBltGrpIndex( chunkIndex[s0->myID] );
    for ( i = 0; i < s0->texNum; i++ )
    {
        readBuff->ReadU32();
    }
}

/*
================
ccStream::Decode_Bbox
================
*/
#ifdef NON_MATCHING // 0014a4c0 Decode_Bbox__8ccStreamFv
void ccStream::Decode_Bbox()
{
    ccBboxChunk *chunk;                      // v0
    CCSTRM_BBOX s[1];                        // sp+64
    // TODO
}
#endif

/*
================
ccStream::Decode_Mmat02
================
*/
#ifdef NON_MATCHING // 0014a600 Decode_Mmat02__8ccStreamFP12ccModelChunkP11ccMmatChunkUsR14ccVertexMinMum
void ccStream::Decode_Mmat02( ccModelChunk *model, ccMmatChunk *mmat, unsigned short , ccVertexMinMum &vmm )
{
    int vcnt;                                // t4
    int k;                                   // t3
    int i;                                   // s0
    S s[1];                                  // sp+224
    short ocnt;                              // v0
    unsigned short *d16;                     // v0
    unsigned int ofsNum;                     // s1
    // S *s;                                    // s0 (listed again: an inner block's local of the same name)
    // int k;                                   // fp (listed again: an inner block's local of the same name)
    // int i;                                   // v0 (listed again: an inner block's local of the same name)
    unsigned int size;                       // a2
    unsigned int *vd32;                      // s6
    unsigned int *d32;                       // v0
    static int transAdrs[3];                        // 0x0034ac80
    // int transAdrs[3];                        // 0x0034ac70 (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
ccStream::Decode_Mmat01
================
*/
#ifdef NON_MATCHING // 0014b890 Decode_Mmat01__8ccStreamFP12ccModelChunkP11ccMmatChunkUsR14ccVertexMinMum
void ccStream::Decode_Mmat01( ccModelChunk *, ccMmatChunk *mmat, unsigned short type, ccVertexMinMum &vmm )
{
    int i;                                   // s0
    unsigned int size;                       // s1
    // TODO
}
#endif

/*
================
ccStream::Decode_Model
================
*/
#ifdef NON_MATCHING // 0014bce0 Decode_Model__8ccStreamFv
void ccStream::Decode_Model()
{
    int c;                                   // v1
    ccChunkIndex *mmatIndex;                 // s3
    ccVertexMinMum vmm;                      // sp+176
    ccMmatChunk *mmat;                       // s2
    ccModelChunk *chunk;                     // s1
    short zoffs;                             // s3
    unsigned short mmatNum;                  // s6
    unsigned short flag;                     // s1
    unsigned short mtype;                    // s0
    float vertexScale;                       // $f20
    // TODO
}
#endif

/*
================
ccStream::Decode_Anime
================
*/
#ifdef NON_MATCHING // 0014c130 Decode_Anime__8ccStreamFv
void ccStream::Decode_Anime()
{
    unsigned int *data;                      // a3
    unsigned int frameMax;                   // s1
    unsigned int size;                       // s0
    ccAnmChunk *chunk;                       // v0
    // TODO
}
#endif

/*
================
ccStream::Decode_Clump
================
*/
#ifdef NON_MATCHING // 0014c200 Decode_Clump__8ccStreamFv
void ccStream::Decode_Clump()
{
    int i;                                   // s2
    unsigned int objNum;                     // s1
    ccClumpChunk *chunk;                     // s0
    // TODO
}
#endif

/*
================
ccStream::Decode_Particle
================
*/
void ccStream::Decode_Particle()
{
    ccPartChunk *chunk;
    CCSTRM_PARTICLE s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_PARTICLE ) );
    ccChunkIndex *index = GetIndex( s->myID );
    ccChunkIndex *parent = GetIndex( s->parentID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccPartChunk *)ccMalloc( sizeof( ccPartChunk ) );
        chunk->next = partChunkRoot;
        partChunkRoot = chunk;
        chunk->index = index;
        chunk->parentIndex = parent;
        index->chunk = chunk;
        index->ccstag = 0xd00;
    }
}

/*
================
ccStream::Decode_Shadow
================
*/
#ifdef NON_MATCHING // 0014c3e0 Decode_Shadow__8ccStreamFv
void ccStream::Decode_Shadow()
{
    ccShadowChunk *chunk;                    // v0
    S s[1];                                  // sp+48
    // TODO
}
#endif

/*
================
ccLayerChunkTbl::~ccLayerChunkTbl
================
*/
ccLayerChunkTbl::~ccLayerChunkTbl()
{
    if ( defaultLayerChunk )
    {
        delete defaultLayerChunk;
    }
    if ( defaultShadowChunk )
    {
        delete defaultShadowChunk;
    }
}

/*
================
ccStream::Decode_Morpher
================
*/
void ccStream::Decode_Morpher()
{
    ccMorpherChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *model = GetIndexN( readBuff->ReadU32() );
    chunk = (ccMorpherChunk *)ccMalloc( sizeof( ccMorpherChunk ) );
    index->ccstag = 0x1900;
    index->chunk = chunk;
    chunk->index = index;
    chunk->modelIndex = model;
}

/*
================
ccStream::Decode_Layer
================
*/
#ifdef NON_MATCHING // 0014c5d0 Decode_Layer__8ccStreamFv
void ccStream::Decode_Layer()
{
    ccShadowChunk *shadowChunk;              // v0
    ccLayerChunk *layerChunk;                // v0
    int pri;                                 // s3
    unsigned int i;                          // s3
    unsigned int dsnum;                      // s1
    unsigned int snum;                       // s6
    unsigned int dlnum;                      // s5
    unsigned int lnum;                       // fp
    StreamLayer *sltbl;                      // s7
    unsigned short layerNum;                 // sp+160
    // TODO
}
#endif

/*
================
ccStream::Decode_Obj2
================
*/
#ifdef NON_MATCHING // 0014c8f0 Decode_Obj2__8ccStreamFv
void ccStream::Decode_Obj2()
{
    ccObj2Chunk *chunk;                      // v0
    // ccExtObjChunk *chunk;                    // v1 (listed again: an inner block's local of the same name)
    // ccEffChunk *chunk;                       // v1 (listed again: an inner block's local of the same name)
    // ccObjChunk *chunk;                       // v1 (listed again: an inner block's local of the same name)
    unsigned int succession;                 // s0
    // TODO
}
#endif

/*
================
ccStream::Decode_Obj
================
*/
#ifdef NON_MATCHING // 0014ca40 Decode_Obj__8ccStreamFv
void ccStream::Decode_Obj()
{
    ccObjChunk *chunk;                       // v0
    ccObj2Chunk *obj2chunk;                  // v0
    ccChunkIndex *slayerIndex;               // s3
    ccChunkIndex *layerIndex;                // s2
    ccChunkIndex *modifierIndex;             // s1
    unsigned int succession;                 // s0
    ccChunkIndex *shadowIndex;               // v0
    // TODO
}
#endif

/*
================
ccStream::Decode_ExtObj
================
*/
#ifdef NON_MATCHING // 0014cb80 Decode_ExtObj__8ccStreamFv
void ccStream::Decode_ExtObj()
{
    ccExtObjChunk *chunk;                    // v0
    ccObj2Chunk *obj2chunk;                  // v0
    ccChunkIndex *slayerIndex;               // s3
    ccChunkIndex *layerIndex;                // s2
    ccChunkIndex *modifierIndex;             // s1
    unsigned int succession;                 // s0
    // TODO
}
#endif

/*
================
ccStream::Decode_Eff
================
*/
#ifdef NON_MATCHING // 0014cca0 Decode_Eff__8ccStreamFv
void ccStream::Decode_Eff()
{
    int i;                                   // s1
    ccEffChunk *chunk;                       // s0
    ccObj2Chunk *obj2chunk;                  // v0
    ccChunkIndex *layerIndex;                // s6
    unsigned int succession;                 // s7
    CCSTRM_EFF s[1];                         // sp+160
    // TODO
}
#endif

/*
================
ccStream::Decode_Hit
================
*/
#ifdef NON_MATCHING // 0014ce50 Decode_Hit__8ccStreamFv
void ccStream::Decode_Hit()
{
    int j;                                   // s1
    // int j;                                   // s3 (listed again: an inner block's local of the same name)
    int i;                                   // sp+192
    HIT_POLYGON *hitPolygon;                 // s2
    HIT_OBJECT *hitObject;                   // sp+176
    HIT_MODEL *hitModel;                     // sp+172
    ccHitChunk *chunk;                       // sp+168
    unsigned int vertexNum;                  // s1
    H h[1];                                  // sp+224
    CCSTRM_HIT s[1];                         // sp+208
    // TODO
}
#endif

/*
================
ccStream::Decode_Material
================
*/
#ifdef NON_MATCHING // 0014d300 Decode_Material__8ccStreamFv
void ccStream::Decode_Material()
{
    ccMaterialChunk *chunk;                  // v0
    unsigned short cropV;                    // s1
    unsigned short cropU;                    // s0
    float transparency;                      // $f20
    // TODO
}
#endif

/*
================
ccStream::Decode_Camera
================
*/
void ccStream::Decode_Camera()
{
    ccCamChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    chunk = (ccCamChunk *)ccMalloc( sizeof( ccCamChunk ) );
    chunk->next = camChunkRoot;
    camChunkRoot = chunk;
    chunk->index = index;
    index->ccstag = 0x500;
    index->chunk = chunk;
}

/*
================
ccStream::Decode_Light
================
*/
void ccStream::Decode_Light()
{
    ccLightChunk *chunk;
    short type;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    type = readBuff->ReadS16();
    readBuff->ReadPadding( 4 );
    chunk = (ccLightChunk *)ccMalloc( sizeof( ccLightChunk ) );
    chunk->next = lightChunkRoot;
    lightChunkRoot = chunk;
    chunk->index = index;
    chunk->type = type;
    index->chunk = chunk;
    index->ccstag = 0x600;
}

/*
================
ccStream::Decode_DummyPos
================
*/
void ccStream::Decode_DummyPos()
{
    ccDummyPosChunk *chunk;
    CCSTRM_DUMMY_POS s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_DUMMY_POS ) );
    ccChunkIndex *index = GetIndex( s->myID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccDummyPosChunk *)ccMalloc( sizeof( ccDummyPosChunk ) );
        chunk->next = dummyPointChunkRoot;
        dummyPointChunkRoot = chunk;
        chunk->index = index;
        chunk->pos[0] = s->x;
        chunk->pos[1] = s->y;
        chunk->pos[2] = s->z;
        chunk->pos[3] = 1.0f;
        index->ccstag = 0x1300;
        index->chunk = chunk;
    }
}

/*
================
ccStream::Decode_DummyPosRot
================
*/
void ccStream::Decode_DummyPosRot()
{
    ccDummyPosRotChunk *chunk;
    CCSTRM_DUMMY_POSROT s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_DUMMY_POSROT ) );
    ccChunkIndex *index = GetIndex( s->myID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccDummyPosRotChunk *)ccMalloc( sizeof( ccDummyPosRotChunk ) );
        chunk->next = dummyPosRotChunkRoot;
        dummyPosRotChunkRoot = chunk;
        chunk->index = index;
        chunk->pos[0] = s->tx;
        chunk->pos[1] = s->ty;
        chunk->pos[2] = s->tz;
        chunk->pos[3] = 1.0f;
        chunk->rot[0] = 3.14159265f * s->rx / 180.0f;
        chunk->rot[1] = 3.14159265f * s->ry / 180.0f;
        chunk->rot[2] = 3.14159265f * s->rz / 180.0f;
        chunk->rot[3] = 0.0f;
        index->chunk = chunk;
        index->ccstag = 0x1400;
    }
}

/*
================
ccStream::Decode_Clut
================
*/
#ifdef NON_MATCHING // 0014d660 Decode_Clut__8ccStreamFv
void ccStream::Decode_Clut()
{
    unsigned int alpha;                      // s0
    unsigned int d;                          // v0
    int f;                                   // a1
    unsigned int i;                          // s0
    ccChunkIndex *bltIndex;                  // s7
    S s[1];                                  // sp+144
    // TODO
}
#endif

/*
================
ccStream::Decode_Texture
================
*/
#ifdef NON_MATCHING // 0014d9a0 Decode_Texture__8ccStreamFv
void ccStream::Decode_Texture()
{
    int f;                                   // a0
    unsigned int *dp;                        // v0
    unsigned int size;                       // s2
    int j;                                   // s1
    unsigned int alpha;                      // s0
    unsigned int dataSize;                   // a0
    unsigned short h;                        // s2
    unsigned short w;                        // s1
    unsigned int i;                          // s0
    ccChunkIndex *bltIndex;                  // sp+160
    S s[1];                                  // sp+208
    static short warnPos[4][2];                     // 0x0034ac90
    // TODO
}
#endif

/*
================
ccStream::Decode_Pcm
================
*/
#ifdef NON_MATCHING // 0014ddb0 Decode_Pcm__8ccStreamFv
void ccStream::Decode_Pcm()
{
    unsigned int *adrs;                      // s2
    int j;                                   // s1
    int i;                                   // s0
    S s;                                     // sp+96
    // TODO
}
#endif

/*
================
ccStream::DecodeFrameSection
================
*/
#ifdef NON_MATCHING // 0014ded0 DecodeFrameSection__8ccStreamFv
void ccStream::DecodeFrameSection()
{
    unsigned int i;                          // s0
    // unsigned int i;                          // v1 (listed again: an inner block's local of the same name)
    int add;                                 // a1
    unsigned int decf;                       // v0
    unsigned int nowf;                       // s0
    // TODO
}
#endif

/*
================
ccStream::DecodeFrameChunk
================
*/
#ifdef NON_MATCHING // 0014e1b0 DecodeFrameChunk__8ccStreamFUiUii
unsigned int ccStream::DecodeFrameChunk( unsigned int nowf, unsigned int decf, int over )
{
    unsigned short fchunk;                   // s5
    unsigned int dp;                         // s1
    int oberCheckSave;                       // s0
    // TODO
}
#endif

/*
================
ccStream::Decode_Frame
================
*/
void ccStream::Decode_Frame()
{
    frameEnd = readBuff->ReadU32() - 1;
}

/*
================
ccStream::DecodeF_Top
================
*/
unsigned int ccStream::DecodeF_Top()
{
    unsigned int frame = readBuff->ReadU32();

    return frame;
}

/*
================
ccStream::DecodeF_Pcm
================
*/
#ifdef NON_MATCHING // 0014e4a0 DecodeF_Pcm__8ccStreamFv
void ccStream::DecodeF_Pcm()
{
    unsigned int *adrs;                      // s3
    int j;                                   // s2
    int i;                                   // s1
    S s;                                     // sp+96
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Material
================
*/
#ifdef NON_MATCHING // 0014e5b0 DecodeF_Material__8ccStreamFv
void ccStream::DecodeF_Material()
{
    int i;                                   // a3
    unsigned int flag;                       // v0
    unsigned int myID;                       // s1
    ccMaterial *material;                    // a2
    ccAnmModifyMat *mma;                     // v0
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Morpher
================
*/
#ifdef NON_MATCHING // 0014e6e0 DecodeF_Morpher__8ccStreamFv
void ccStream::DecodeF_Morpher()
{
    ccModel *targetModel;                    // v0
    int num;                                 // s2
    ccMorpher *morpher;                      // v0
    int tnum;                                // s1
    int i;                                   // s0
    S s[1];                                  // sp+112
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Shadow
================
*/
#ifdef NON_MATCHING // 0014e830 DecodeF_Shadow__8ccStreamFv
void ccStream::DecodeF_Shadow()
{
    ccStreamShadow *shadow;                  // v0
    S s[1];                                  // sp+80
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Obj
================
*/
#ifdef NON_MATCHING // 0014e950 DecodeF_Obj__8ccStreamFv
void ccStream::DecodeF_Obj()
{
    ccEffObj *eff;                           // v0
    ccObj *obj;                              // v0
    ccCoord *coord;                          // v0
    CCSTRM_FSET_OBJ s[1];                    // sp+176
    S2 s2[1];                                // sp+128
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Camera
================
*/
#ifdef NON_MATCHING // 0014ece0 DecodeF_Camera__8ccStreamFv
void ccStream::DecodeF_Camera()
{
    float rot[4];                            // sp+80
    float pos[4];                            // sp+64
    unsigned int flag;                       // s0
    unsigned int myID;                       // s1
    ccCam *cam;                              // v0
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Ambient
================
*/
#ifdef NON_MATCHING // 0014eef0 DecodeF_Ambient__8ccStreamFv
void ccStream::DecodeF_Ambient()
{
    S s[1];                                  // sp+48
    // TODO
}
#endif

/*
================
ccStream::DecodeF_DistantLight
================
*/
#ifdef NON_MATCHING // 0014ef80 DecodeF_DistantLight__8ccStreamFv
void ccStream::DecodeF_DistantLight()
{
    ccDistantLight *light;                   // v0
    S s[1];                                  // sp+80
    // TODO
}
#endif

/*
================
ccStream::DecodeF_DirectLight
================
*/
#ifdef NON_MATCHING // 0014f130 DecodeF_DirectLight__8ccStreamFv
void ccStream::DecodeF_DirectLight()
{
    ccDirectLight *light;                    // v0
    S s[1];                                  // sp+160
    // TODO
}
#endif

/*
================
ccStream::DecodeF_SpotLight
================
*/
#ifdef NON_MATCHING // 0014f3b0 DecodeF_SpotLight__8ccStreamFv
void ccStream::DecodeF_SpotLight()
{
    ccSpotLight *light;                      // v0
    S s[1];                                  // sp+160
    // TODO
}
#endif

/*
================
ccStream::DecodeF_OmniLight
================
*/
#ifdef NON_MATCHING // 0014f6a0 DecodeF_OmniLight__8ccStreamFv
void ccStream::DecodeF_OmniLight()
{
    ccOmniLight *light;                      // v0
    S s[1];                                  // sp+112
    // TODO
}
#endif

/*
================
ccStream::DecodeF_Note
================
*/
#ifdef NON_MATCHING // 0014f830 DecodeF_Note__8ccStreamFUi
void ccStream::DecodeF_Note( unsigned int time )
{
    ccAnmNote *note;                         // v0
    // TODO
}
#endif

/*
================
ccStream::DecodeF_ModelVertex
================
*/
#ifdef NON_MATCHING // 0014f930 DecodeF_ModelVertex__8ccStreamFv
void ccStream::DecodeF_ModelVertex()
{
    ccMmat *mmat;                            // s3
    ccModel *model;                          // s2
    ccCoord *coord;                          // v0
    unsigned int j;                          // s1
    unsigned int i;                          // s1
    unsigned int vertexNum;                  // s0
    unsigned int mmatNum;                    // s0
    unsigned int myID;                       // s1
    // TODO
}
#endif

/*
================
ccStream::DecodeF_ModelNormal
================
*/
#ifdef NON_MATCHING // 0014fb00 DecodeF_ModelNormal__8ccStreamFv
void ccStream::DecodeF_ModelNormal()
{
    ccMmat *mmat;                            // s3
    ccModel *model;                          // s2
    ccCoord *coord;                          // v0
    unsigned int j;                          // s1
    unsigned int i;                          // s1
    unsigned int vertexNum;                  // s0
    unsigned int mmatNum;                    // s0
    unsigned int myID;                       // s1
    // TODO
}
#endif

/*
================
ccAnm::ccAnm
================
*/
ccAnm::ccAnm()
{
    lightGrp.begin = 0;
    lightGrp.end = 0;
    clumpListRoot = 0;
    frameSpd = 0x100;
    anmIndex = 0;
    anmChunk = 0;
    noteRoot = 0;
    cam = 0;
    modifyMat = 0;
    workRoot = 0;
    optFlag = 0;
    funcNoteProcess = funcDefaultNoteProcess;
}

/*
================
ccAnm::~ccAnm
================
*/
#ifdef NON_MATCHING // 0014fcf0 __dt__5ccAnmFv
ccAnm::~ccAnm()
{
    ccAnmClumpList *next;                    // s0
    ccAnmClumpList *now;                     // v0
    // TODO
}
#endif

/*
================
ccAnm::DeleteAnmIndex
================
*/
#ifdef NON_MATCHING // 0014fe10 DeleteAnmIndex__5ccAnmFv
void ccAnm::DeleteAnmIndex()
{
    unsigned int i;                          // s2
    unsigned int l_indexNum;                 // s1
    ccAnmIndex *l_anmIndex;                  // s0
    // TODO
}
#endif

/*
================
ccAnm::ApplyClump
================
*/
void ccAnm::ApplyClump( ccClump *clump, ccStream * )
{
    ccAnmClumpList *cl;

    cl = (ccAnmClumpList *)ccMalloc( sizeof( ccAnmClumpList ) );
    cl->clump = clump;
    cl->next = clumpListRoot;
    clumpListRoot = cl;
}

/*
================
ccAnm::ResetAnmCtrlWork
================
*/
#ifdef NON_MATCHING // 00150000 ResetAnmCtrlWork__5ccAnmFP13ccAnmCtrlWork
void ccAnm::ResetAnmCtrlWork( ccAnmCtrlWork *wp )
{
    ccAnmOmniLightCtrl *ctrl;                // v0
    // ccAnmSpotLightCtrl *ctrl;                // v0 (listed again: an inner block's local of the same name)
    // ccAnmDirectLightCtrl *ctrl;              // v0 (listed again: an inner block's local of the same name)
    // ccAnmDistantLightCtrl *ctrl;             // v0 (listed again: an inner block's local of the same name)
    // ccAnmMatCtrl *ctrl;                      // v0 (listed again: an inner block's local of the same name)
    // ccAnmObjCtrl *ctrl;                      // v0 (listed again: an inner block's local of the same name)
    char *work;                              // sp+44
    // TODO
}
#endif

/*
================
ccAnm::InitAnmCtrlWork
================
*/
#ifdef NON_MATCHING // 00150360 InitAnmCtrlWork__5ccAnmFP9ccAnmCtrlP10ccAnmIndex
void ccAnm::InitAnmCtrlWork( ccAnmCtrl *c, ccAnmIndex *anmIndex )
{
    ccAnmCtrlWork *wp;                       // v0
    ccAnmOmniLightCtrl *ctrl;                // v0
    // ccAnmSpotLightCtrl *ctrl;                // v0 (listed again: an inner block's local of the same name)
    // ccAnmDirectLightCtrl *ctrl;              // v0 (listed again: an inner block's local of the same name)
    // ccAnmDistantLightCtrl *ctrl;             // v0 (listed again: an inner block's local of the same name)
    // ccAnmMatCtrl *ctrl;                      // v0 (listed again: an inner block's local of the same name)
    // ccAnmObjCtrl *ctrl;                      // v0 (listed again: an inner block's local of the same name)
    unsigned int size;                       // s0
    // TODO
}
#endif

/*
================
ccAnm::SetAnmCtrlWork
================
*/
#ifdef NON_MATCHING // 00150670 SetAnmCtrlWork__5ccAnmFP13ccAnmCtrlWorki
void ccAnm::SetAnmCtrlWork( ccAnmCtrlWork *wp, int time )
{
    ccAnmOmniLightCtrl *ctrl3;               // s1
    ccOmniLight *light3;                     // s0
    SLightWork *s3;                          // v0
    ccAnmSpotLightCtrl *ctrl2;               // s1
    ccSpotLight *light2;                     // s0
    SLightWork *s2;                          // v0
    ccAnmDirectLightCtrl *ctrl1;             // s1
    ccDirectLight *light1;                   // s0
    SLightWork *s1;                          // v0
    ccAnmDistantLightCtrl *ctrl0;            // s1
    ccDistantLight *light0;                  // s0
    SLightWork *s0;                          // v0
    int i;                                   // t0
    ccMaterial *material;                    // a3
    ccAnmModifyMat *mma;                     // a2
    ccAnmMatCtrl *ctrl;                      // s3
    S1 *s;                                   // v0
    ccPart *part;                            // s0
    ccEffObj *eff;                           // s0
    ccObj *obj;                              // s0
    // ccAnmObjCtrl *ctrl;                      // s1 (listed again: an inner block's local of the same name)
    // S0 *s;                                   // v0 (listed again: an inner block's local of the same name)
    char *work;                              // sp+92
    // TODO
}
#endif

/*
================
ccAnm::SetAnm
================
*/
#ifdef NON_MATCHING // 00150f50 SetAnm__5ccAnmFP10ccAnmChunkUi
void ccAnm::SetAnm( ccAnmChunk *l_anmChunk, unsigned int  )
{
    ccExtObjChunk *chunk;                    // a2
    // ccObjChunk *chunk;                       // a2 (listed again: an inner block's local of the same name)
    ccModelChunk *modelChunk;                // s1
    ccModel * *modelTblP1;                   // s0
    ccLight *light;                          // v0
    ccModel * *modelTblP0;                   // fp
    ccCoord *coord;                          // s0
    ccAnmIndex *l_anmIndex;                  // sp+220
    ccChunkIndex * *l_indexTbl;              // sp+216
    ccAnmIndexTbl *l_anmIndexTbl;            // sp+192
    unsigned int l_indexNum;                 // sp+176
    ccChunkIndex *index;                     // v0
    ccModel *model;                          // s6
    ccObj *obj;                              // v0
    ccAnmClumpList *cl;                      // sp+160
    unsigned int j;                          // s0
    unsigned int i;                          // s0
    static ccModel * modelTbl[64];                  // 0x00382e60
    // TODO
}
#endif

/*
================
ccAnm::SetAnm
================
*/
void ccAnm::SetAnm( ccStream *ccsc, char *name, unsigned int chgframe )
{
    SetAnm( (ccAnmChunk *)ccsc->GetChunk( name ), chgframe );
}

/*
================
ccAnm::SetLightEnv
================
*/
#ifdef NON_MATCHING // 00151cb0 SetLightEnv__5ccAnmF11ccAnmOption OPEN: 9 of 9 words, size: retail sign-extends the option through a byte before masking it in
void ccAnm::SetLightEnv( ccAnmOption opt )
{
    optFlag = ( optFlag & ~1 ) | ( opt & 1 );
}
#endif

/*
================
ccAnm::GetSubstAdrs
================
*/
#ifdef NON_MATCHING // 00151ce0 GetSubstAdrs__5ccAnmFPCcP19ccSubstSearchResult
void ccAnm::GetSubstAdrs( char const *name, ccSubstSearchResult *result )
{
    int i;                                   // s0
    ccSearchChunkName tmp;                   // sp+96
    // TODO
}
#endif

/*
================
ccAnm::GetSubstAdrsF
================
*/
#ifdef NON_MATCHING // 00151da0 GetSubstAdrsF__5ccAnmFPCcb
void *ccAnm::GetSubstAdrsF( char const *name, bool  )
{
    int i;                                   // s0
    ccSearchChunkName tmp;                   // sp+80
    // TODO
}
#endif

/*
================
ccAnm::HitEnable
================
*/
#ifdef NON_MATCHING // 00151e60 HitEnable__5ccAnmFv
void ccAnm::HitEnable()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::HitEnable
================
*/
#ifdef NON_MATCHING // 00151f30 HitEnable__5ccAnmFi
void ccAnm::HitEnable( int type )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::HitDisable
================
*/
#ifdef NON_MATCHING // 00152020 HitDisable__5ccAnmFv
void ccAnm::HitDisable()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::SetHitMatrix
================
*/
#ifdef NON_MATCHING // 001520f0 SetHitMatrix__5ccAnmFv
void ccAnm::SetHitMatrix()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::NoteProcess
================
*/
void ccAnm::NoteProcess()
{
    ccAnmNote *note;

    if ( funcNoteProcess )
    {
        for ( note = noteRoot; note; note = note->next )
        {
            funcNoteProcess( note );
        }
    }
}

/*
================
ccAnm::_AnimateForward
================
*/
#ifdef NON_MATCHING // 00152270 _AnimateForward__5ccAnmFUi
int ccAnm::_AnimateForward( unsigned int addframe )
{
    ccAnmCtrlWork *now;                      // s5
    int flg;                                 // s2
    unsigned int fmax;                       // v1
    unsigned int fdec;                       // s1
    unsigned int fnow;                       // s0
    // TODO
}
#endif

/*
================
ccAnm::_AnimateFrame
================
*/
#ifdef NON_MATCHING // 00152400 _AnimateFrame__5ccAnmFUi
int ccAnm::_AnimateFrame( unsigned int frame )
{
    ccAnmCtrlWork *now;                      // s2
    void (*funcSave)(ccAnmNote *);           // s0
    unsigned int f;                          // v0
    unsigned int fn;                         // v0
    // TODO
}
#endif

/*
================
ccAnm::Draw
================
*/
#ifdef NON_MATCHING // 001524d0 Draw__5ccAnmFv
void ccAnm::Draw()
{
    unsigned int saveAmbient;                // s2
    ccView *localView;                       // s1
    ccView *saveView;                        // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::GetAmbient
================
*/
#ifdef NON_MATCHING // 001528e0 GetAmbient__5ccAnmFPf
void ccAnm::GetAmbient( float *amb )
{
    // TODO
}
#endif

/*
================
ccAnm::SetShadowSw
================
*/
#ifdef NON_MATCHING // 001529e0 SetShadowSw__5ccAnmFi
void ccAnm::SetShadowSw( int sw )
{
    int i;                                   // t1
    // TODO
}
#endif

/*
================
ccAnm::SetFogSw
================
*/
#ifdef NON_MATCHING // 00152a60 SetFogSw__5ccAnmFi
void ccAnm::SetFogSw( int sw )
{
    int i;                                   // t5
    // TODO
}
#endif

/*
================
ccAnm::SetRenderState
================
*/
#ifdef NON_MATCHING // 00152b10 SetRenderState__5ccAnmF20CC_RENDER_STATE_TYPEi
void ccAnm::SetRenderState( CC_RENDER_STATE_TYPE state, int value )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::SetBlendType
================
*/
#ifdef NON_MATCHING // 00152be0 SetBlendType__5ccAnmFUc
void ccAnm::SetBlendType( unsigned char type )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::ChangeClut
================
*/
#ifdef NON_MATCHING // 00152d00 ChangeClut__5ccAnmFP11ccClutChunkP11ccClutChunk
void ccAnm::ChangeClut( ccClutChunk *clut1, ccClutChunk *clut2 )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccAnm::SetUV
================
*/
#ifdef NON_MATCHING // 00152de0 SetUV__5ccAnmFiiP15ccMaterialChunki
void ccAnm::SetUV( int u, int v, ccMaterialChunk *check, int mask )
{
    int i;                                   // s0
    // TODO
}
#endif


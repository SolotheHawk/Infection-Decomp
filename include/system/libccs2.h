// libccs2.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LIBCCS2_H
#define LIBCCS2_H

#include "system/system.h"
#include "sdk/sce.h"
#include "system/libcc3d.h"
#include "system/libccs.h"

class ccShadowChunk;
class ccLayerChunk;
class ccMaterialChunk;
class ccStream;
struct ccChunkBasis;
class ccBboxChunk;
class ccObjChunk;
class ccStreamReader;
class ccTscb;
class ccEffChunk;
class ccModelChunk;
class ccMmatChunk;
struct ccVertexMinMum;
class ccCamChunk;
class ccAnmChunk;
class ccLayer;
class ccDrawEnv;
class ccPartChunk;
class ccClumpChunk;
class ccChunkSearchResult;
class ccHitChunk;
struct ccCpathIndex;
struct ccChunkIndex;
class ccObj;
class ccTexChunk;
class ccLightChunk;
class ccExtObjChunk;
class ccClutChunk;
class ccDummyPosChunk;
class ccDummyPosRotChunk;
class ccLayerChunkTbl;
struct ccAnmIndex;
class ccAnm;
class ccStreamDrawLayerList;
struct ccAnmModifyMatAll;
class ccAnmNote;
class ccCam;
class ccStreamShadow;
struct ccAnmCtrl;
struct ccAnmCtrlWork;
class ccClump;
class ccSubstSearchResult;
struct ccAnmClumpList;
struct HIT_POLYGON;

class ccLayerChunkTbl
{   // size 0x10
public:
    // inline constructor (retail has no out-of-line copy: Decode_Layer), from the numbers of its chunks
    ccLayerChunkTbl( unsigned int lnum, unsigned int snum )
    {
        chunkNum = lnum + snum;
        layerChunkNum = lnum;
        shadowChunkNum = snum;
        defaultLayerChunk = 0;
        defaultShadowChunk = 0;
    }
    ~ccLayerChunkTbl();

    unsigned short chunkNum;                     // 0x00
    unsigned short layerChunkNum;                // 0x02
    unsigned short shadowChunkNum;               // 0x04
    ccShadowChunk *defaultShadowChunk;           // 0x08
    ccLayerChunk *defaultLayerChunk;             // 0x0c
};

class ccStream
{   // size 0x190
public:
    // invented names: the chunk index of an id (a local assigned from one leaves no debug-info entry, as the
    // chunk decoders' show); GetIndexN gives 0 for id 0
    ccChunkIndex *GetIndex( unsigned int id ) { return &chunkIndex[id]; }
    ccChunkIndex *GetIndexN( unsigned int id ) { return id ? &chunkIndex[id] : 0; }
    // invented names: what the playing animation has for a chunk id, and its chunk type (0 without one)
    void *GetAnmSubst( unsigned int id ) { return anmIndex ? anmIndex[id].subst : 0; }
    unsigned short GetAnmTag( unsigned int id ) { return anmIndex ? anmIndex[id].ccstag : 0; }
    void DelMaterialChunk( ccMaterialChunk *chunk );
    void Decode_Anime();
    void DelSceneObject();
    void Decode_FBRect();
    static ccStream *GetCCSAdrs( ccStream *check );  // static: retail passes no this
    void Decode_Clump();
    void DelLightChunk( void *chunk );
    void DecodeF_ModelNormal();
    void DecodeFrameSection();
    void CompleteIndexChunkAdrs();
    void Decode_FBPage();
    void *GetSubstAdrsF( char const *name, int f );
    ccChunkBasis *GetChunkAdrsF( char const *name, int f );
    // invented name: a chunk by name (retail evaluates the name before the ccStream, as through a helper)
    ccChunkBasis *GetChunk( char const *name ) { return GetChunkAdrsF( name, 0 ); }
    void DelBboxChunk( ccBboxChunk *chunk );
    void Decode_Shadow();
    void Decode_Camera();
    ~ccStream();
    void DecodeF_Ambient();
    static ccStream *GetCCSAdrs( char const *name );  // static: retail passes no this
    void DecodeF_OmniLight();
    void Decode_Eff();
    void DecodeF_Pcm();
    void DecodeF_Note( unsigned int time );
    void DecodeF_Shadow();
    void DecodeF_Camera();
    void Decode_DummyPos();
    void DecodeF_SpotLight();
    void Decode_Obj();
    void DelObjChunk( ccObjChunk *chunk );
    void DecodeF_DirectLight();
    ccStream( ccStreamReader *reader );
    void DecodeHeaderSection();
    void CompleteChunk();
    ccTscb *PlayScene( unsigned int pri, void *func, unsigned int flag );
    void DelEffChunk( ccEffChunk *chunk );
    void Decode_Particle();
    void DelModelChunk( ccModelChunk *modelChunk );
    unsigned int DecodeF_Top();
    void DecodeSetup();
    void PrtDebugStatus( int lx, int ly );
    void Decode_Mmat01( ccModelChunk *, ccMmatChunk *mmat, unsigned short type, ccVertexMinMum &vmm );
    void Decode_Mmat02( ccModelChunk *model, ccMmatChunk *mmat, unsigned short , ccVertexMinMum &vmm );
    static ccStream *GetCCSAdrsNE( char const *name );  // static: retail passes no this
    void DecodeIndexSection();
    void Decode_Bbox();
    void DelCamChunk( ccCamChunk *chunk );
    void CompleteDecodeSetup();
    void Decode_Light();
    void MakeAnimeIndex( ccAnmChunk *anmChunk );
    void InitScene( ccLayer *layer, ccDrawEnv *drawEnv );
    void EndScene();
    void Decode_ExtObj();
    void Decode_DummyPosRot();
    void Decode_Layer();
    unsigned int DecodeFrameChunk( unsigned int nowf, unsigned int decf, int over );
    void Decode_Model();
    void Decode_Texture();
    void Decode_Obj2();
    void PlaySceneMain( ccTscb *tscb, void *func, unsigned int flag );
    void Decode_Material();
    void DelPartChunk( ccPartChunk *chunk );
    void DecodeF_DistantLight();
    void DelClumpChunk( ccClumpChunk *chunk );
    void DecodeF_Obj();
    void Decode_BltGrp();
    void Decode_Setup();
    void Decode_Morpher();
    void GetChunkAdrs( char const *name, ccChunkSearchResult *result );
    void DecodeF_Material();
    void Init( ccStreamReader *_reader );
    void ResetScene();
    void Decode_Pcm();
    void CompleteChunkAdrs();
    void DecodeSetupSection();
    void DecodeF_ModelVertex();
    void Decode_Clut();
    void Decode_Frame();
    void DelHitChunk( ccHitChunk *chunk );
    void DecodeF_Morpher();
    void DeleteAnmIndex();
    void Decode_Hit();

    ccStream *next;                              // 0x00
    ccStream *grpNext;                           // 0x04
    char ccsName[32];                            // 0x08
    unsigned int chunkFlag : 1;                  // 0x28
    unsigned int shadowChunkFlag : 1;            // 0x28
    ccCpathIndex *cpathIndex;                    // 0x2c
    ccChunkIndex *chunkIndex;                    // 0x30
    unsigned int cpathIndexNum;                  // 0x34
    unsigned int chunkIndexNum;                  // 0x38
    unsigned int *sceneSizeTbl;                  // 0x3c
    unsigned int *sceneTbl;                      // 0x40
    unsigned int sceneNum;                       // 0x44
    unsigned int *frameOffsetTbl;                // 0x48
    ccTscb *sceneTscb;                           // 0x4c
    ccObj *cnoObjRoot;                           // 0x50
    void *cnoCameraRoot;                         // 0x54
    ccBboxChunk *bboxChunkRoot;                  // 0x58
    ccClumpChunk *clumpChunkRoot;                // 0x5c
    ccTexChunk *texChunkRoot;                    // 0x60
    ccLightChunk *lightChunkRoot;                // 0x64
    ccMaterialChunk *materialChunkRoot;          // 0x68
    ccObjChunk *objChunkRoot;                    // 0x6c
    ccExtObjChunk *extObjChunkRoot;              // 0x70
    ccModelChunk *modelChunkRoot;                // 0x74
    ccCamChunk *camChunkRoot;                    // 0x78
    ccClutChunk *clutChunkRoot;                  // 0x7c
    ccEffChunk *effChunkRoot;                    // 0x80
    ccHitChunk *hitChunkRoot;                    // 0x84
    ccAnmChunk *anmChunkRoot;                    // 0x88
    ccPartChunk *partChunkRoot;                  // 0x8c
    ccDummyPosChunk *dummyPointChunkRoot;        // 0x90
    ccDummyPosRotChunk *dummyPosRotChunkRoot;    // 0x94
    ccLayerChunkTbl *layerChunkTbl;              // 0x98
    ccAnmIndex *anmIndex;                        // 0x9c
    ccAnm *anm;                                  // 0xa0
    ccStreamReader *readBuff;                    // 0xa4
    void (*funcNoteProcess)(ccAnmNote *);        // 0xa8
    ccStreamDrawLayerList *drawLayerList;        // 0xac
    ccAnmModifyMatAll *modifyMat;                // 0xb0
    ccAnmNote *noteRoot;                         // 0xb4
    ccStreamReader *reader;                      // 0xb8
    CCS_DEBUG_CAM debugCam;                      // 0xc0
    float camRot[4];                             // 0x110
    float camPos[4];                             // 0x120
    ccCam *cptr;                                 // 0x130
    sceVu0FVECTOR ambient;                       // 0x140
    ccStreamShadow *defaultShadow;               // 0x150
    ccLayer *defaultLayer;                       // 0x154
    ccDrawEnv *drawEnv;                          // 0x158
    void *loadData;                              // 0x15c
    void *dataTop;                               // 0x160
    unsigned int frameNow;                       // 0x164
    unsigned int frameEnd;                       // 0x168
    unsigned int frameMax;                       // 0x16c
    short frameSpd;                              // 0x170
    short frameCnt;                              // 0x172
    unsigned int *setupDataStart;                // 0x174
    unsigned int *frameDataStart;                // 0x178
    unsigned short ctrl;                         // 0x17c
    unsigned short state;                        // 0x17e
    unsigned short error;                        // 0x180
    unsigned short section;                      // 0x182
    unsigned short version;                      // 0x184
    unsigned short dupFlag;                      // 0x186
    unsigned short overCheck;                    // 0x188
};

inline ccClump::ccClump( ccStream *ccsc, char const *name )
{
    Init( (ccClumpChunk *)ccsc->GetChunk( name ) );
}

inline ccEff::ccEff( ccStream *ccsc, char const *name, int fogSw )
{
    Init( (ccEffChunk *)ccsc->GetChunk( name ), fogSw );
}

inline ccObj::ccObj( ccStream *ccsc, char const *name )
{
    Init( (ccObjChunk *)ccsc->GetChunk( name ), 0, 0 );
}

inline ccStreamShadow::ccStreamShadow( ccShadowChunk *chunk, ccView *view ) : ccShadowPacket( chunk, view )
{
    alpha = 0.0f;
    length = chunk->length;
    ccVu0ClearVector( dirc );
}


// one byte: the debug info gives the enum size 1, and SetLightEnv sign-extends it from a byte (the values it
// lists, 0x47494c01 and 0x47494c00, are those bytes read with the three that follow them)
#pragma enumsalwaysint off
enum ccAnmOption
{
    HT_ENV_GLOBAL = 1,
    HT_ENV_LOCAL = 0,
};
#pragma enumsalwaysint reset

class ccAnm : public ccCoord
{   // size 0x110
public:
    void NoteProcess();
    void SetBlendType( unsigned char type );
    void HitEnable();
    void HitEnable( int type );
    void SetShadowSw( int sw );
    ccAnm();
    ~ccAnm();
    int _AnimateFrame( unsigned int frame );
    void InitAnmCtrlWork( ccAnmCtrl *c, ccAnmIndex *anmIndex );
    void HitDisable();
    void ResetAnmCtrlWork( ccAnmCtrlWork *wp );
    void SetLightEnv( ccAnmOption opt );
    void SetHitMatrix();
    void SetRenderState( CC_RENDER_STATE_TYPE state, int value );
    void GetAmbient( float *amb );
    void DeleteAnmIndex();
    void ApplyClump( ccClump *clump, ccStream * );
    void SetAnm( ccAnmChunk *l_anmChunk, unsigned int  );
    void ChangeClut( ccClutChunk *clut1, ccClutChunk *clut2 );
    int _AnimateForward( unsigned int addframe );
    // invented names: step the animation at its own speed, if it has one (retail inlines these at many sites);
    // AnimateForward returns _AnimateForward's result, 0 without an animation
    void Animate() { if ( anmIndex ) _AnimateForward( frameSpd ); }
    int AnimateForward() { return anmIndex == 0 ? 0 : _AnimateForward( frameSpd ); }
    // invented name: sets the function that processes the animation's notes (retail inlines it)
    // invented name: the transparency alone, without the dirty marks SetTransparency leaves (retail loads the
    // object before the value in FOBJECT::Draw, 4TOBJ::Draw and ccBoss03Leaf::PreDrawAnm)
    void SetLocalTp( float t ) { localtp = t; }
    void SetNoteProcess( void (*func)(ccAnmNote *) ) { funcNoteProcess = func; }
    void SetAnmCtrlWork( ccAnmCtrlWork *wp, int time );
    void *GetSubstAdrsF( char const *name, bool  );
    // invented name: a light or object of the animation, by name (retail evaluates the name before the ccAnm)
    void *GetSubst( char const *name ) { return GetSubstAdrsF( name, 0 ); }
    void Draw();
    void SetUV( int u, int v, ccMaterialChunk *check, int mask );
    void SetAnm( ccStream *ccsc, char *name, unsigned int chgframe );
    void GetSubstAdrs( char const *name, ccSubstSearchResult *result );
    void SetFogSw( int sw );

    ccAnm *next;                                 // 0x90
    ccAnmChunk *anmChunk;                        // 0x94
    unsigned int frameNow;                       // 0x98
    unsigned short frameSpd;                     // 0x9c
    unsigned short frameCnt;                     // 0x9e
    ccAnmNote *noteRoot;                         // 0xa0
    void (*funcNoteProcess)(ccAnmNote *);        // 0xa4
    ccAnmClumpList *clumpListRoot;               // 0xa8
    ccAnmIndex *anmIndex;                        // 0xac
    ccStreamReader reader;                       // 0xb0
    ccLightGrp lightGrp;                         // 0xf0
    ccStream *stream;                            // 0xf8
    ccCam *cam;                                  // 0xfc
    ccAnmModifyMatAll *modifyMat;                // 0x100
    ccAnmCtrlWork *workRoot;                     // 0x104
    unsigned char optFlag;                       // 0x108
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct CCSTRM_PARTICLE
{   // size 0xc
    unsigned int myID;                           // 0x00
    unsigned int parentID;                       // 0x04
    unsigned short type;                         // 0x08
    short pad0;                                  // 0x0a (named so in the retail debug info)
};

struct SLightWork
{   // size 0x90
    sceVu0FVECTOR trans;                         // 0x00
    sceVu0FMATRIX rot;                           // 0x10
    sceVu0FVECTOR color;                         // 0x50
    sceVu0FVECTOR dirc;                          // 0x60
    float inten;                                 // 0x70
    float fards;                                 // 0x74
    float farde;                                 // 0x78
    float hotsp;                                 // 0x7c
    float falof;                                 // 0x80
};

struct CCSTRM_FSET_MORPHER
{   // size 0x8
    unsigned int myID;                           // 0x00
    unsigned short targetNum;                    // 0x04
    unsigned short pad0;                         // 0x06 (named so in the retail debug info)
};

struct CCSTRM_BBOX
{   // size 0x20
    unsigned int myID;                           // 0x00
    unsigned int modelID;                        // 0x04
    float minX;                                  // 0x08
    float minY;                                  // 0x0c
    float minZ;                                  // 0x10
    float maxX;                                  // 0x14
    float maxY;                                  // 0x18
    float maxZ;                                  // 0x1c
};

struct CCSTRM_SHADOW
{   // size 0x18
    unsigned int myID;                           // 0x00
    unsigned short buffx;                        // 0x04
    unsigned short buffy;                        // 0x06
    unsigned short buffw;                        // 0x08
    unsigned short buffh;                        // 0x0a
    unsigned short zbuffx;                       // 0x0c
    unsigned short zbuffy;                       // 0x0e
    unsigned char multi;                         // 0x10
    unsigned char shift;                         // 0x11
    unsigned short pad0;                         // 0x12 (named so in the retail debug info)
    float length;                                // 0x14
};

struct S2
{   // size 0x30
    float pos[4];                                // 0x00
    float rot[4];                                // 0x10
    float scale[4];                              // 0x20
};

struct CCSTRM_FSET_MORPHER_TBL
{   // size 0x8
    unsigned int targetID;                       // 0x00
    float blendRate;                             // 0x04
};

struct CCSTRM_DUMMY_POSROT
{   // size 0x1c
    unsigned int myID;                           // 0x00
    float tx;                                    // 0x04
    float ty;                                    // 0x08
    float tz;                                    // 0x0c
    float rx;                                    // 0x10
    float ry;                                    // 0x14
    float rz;                                    // 0x18
};

class ccObj2Chunk : public ccChunkBasis
{   // size 0x18
public:
    ccChunkIndex *modifierIndex;                 // 0x08
    ccChunkIndex *layerIndex;                    // 0x0c
    ccChunkIndex *slayerIndex;                   // 0x10
    unsigned int succession;                     // 0x14
};

struct CCSTRM_HIT
{   // size 0x10
    unsigned int myID;                           // 0x00
    unsigned int parentID;                       // 0x04
    unsigned short hmatNum;                      // 0x08
    short pad0;                                  // 0x0a (named so in the retail debug info)
    unsigned int totalVertexNum;                 // 0x0c
};

struct HIT_OBJECT
{   // size 0x20
    float xmin;                                  // 0x00
    float ymin;                                  // 0x04
    float zmin;                                  // 0x08
    float dummy;                                 // 0x0c
    float xmax;                                  // 0x10
    float ymax;                                  // 0x14
    float zmax;                                  // 0x18
    int polygonNum;                              // 0x1c
};

class ccMorpherChunk : public ccChunkBasis
{   // size 0xc
public:
    ccChunkIndex *modelIndex;                    // 0x08
};

struct HIT_POLYGON
{   // size 0xa0
    float xmin;                                  // 0x00
    float ymin;                                  // 0x04
    float zmin;                                  // 0x08
    unsigned int attlibute;                      // 0x0c
    float xmax;                                  // 0x10
    float ymax;                                  // 0x14
    float zmax;                                  // 0x18
    float d;                                     // 0x1c
    float vp1[4];                                // 0x20
    float vp2[4];                                // 0x30
    float vp3[4];                                // 0x40
    float nv[4];                                 // 0x50
    float dv1[4];                                // 0x60
    float dv2[4];                                // 0x70
    float dv3[4];                                // 0x80
    float dvs[4];                                // 0x90
};

struct CCSTRM_FB_PAGE
{   // size 0x8
    unsigned int myID;                           // 0x00
    unsigned int infoNum;                        // 0x04
};

struct CCSTRM_BLT_GRP
{   // size 0x8
    unsigned int myID;                           // 0x00
    unsigned int texNum;                         // 0x04
};

struct CCSTRM_FSET_SHADOW
{   // size 0x14
    unsigned int myID;                           // 0x00
    float rx;                                    // 0x04
    float ry;                                    // 0x08
    float rz;                                    // 0x0c
    float transparency;                          // 0x10
};

struct CCSTRM_FB_RECT
{   // size 0x10
    unsigned int myID;                           // 0x00
    unsigned char type;                          // 0x04
    unsigned char pad0[3];                       // 0x05 (named so in the retail debug info)
    unsigned short fx;                           // 0x08
    unsigned short fy;                           // 0x0a
    unsigned short w;                            // 0x0c
    unsigned short h;                            // 0x0e
};

struct StreamLayer
{   // size 0x8
    unsigned char layerType;                     // 0x00
    ccChunkIndex *layerIndex;                    // 0x04
};

struct H
{   // size 0x50
    float v[3][4];                               // 0x00
    float xmin;                                  // 0x30
    float ymin;                                  // 0x34
    float zmin;                                  // 0x38
    unsigned int color;                          // 0x3c
    float xmax;                                  // 0x40
    float ymax;                                  // 0x44
    float zmax;                                  // 0x48
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct CCSTRM_FSET_PCM
{   // size 0xc
    unsigned int myID;                           // 0x00
    unsigned short dataNum;                      // 0x04
    unsigned int dataSize;                       // 0x08
};

struct ccsVertex
{   // size 0x6
    short x;                                     // 0x00
    short y;                                     // 0x02
    short z;                                     // 0x04
};

struct CCSTRM_DUMMY_POS
{   // size 0x10
    unsigned int myID;                           // 0x00
    float x;                                     // 0x04
    float y;                                     // 0x08
    float z;                                     // 0x0c
};

struct CCSTRM_EFF
{   // size 0x24
    unsigned int myID;                           // 0x00
    unsigned int texID;                          // 0x04
    unsigned short flag;                         // 0x08
    short zoffs;                                 // 0x0a
    unsigned char aref;                          // 0x0c
    unsigned char pad0;                          // 0x0d (named so in the retail debug info)
    unsigned short patNum;                       // 0x0e
    float x0;                                    // 0x10
    float y0;                                    // 0x14
    float x1;                                    // 0x18
    float y1;                                    // 0x1c
    unsigned short w;                            // 0x20
    unsigned short h;                            // 0x22
};

struct CCSTRM_PCM
{   // size 0x10
    unsigned int myID;                           // 0x00
    unsigned char type;                          // 0x04
    unsigned char bitNum;                        // 0x05
    unsigned char trackType;                     // 0x06
    unsigned int dataNum;                        // 0x08
    unsigned int dataSize;                       // 0x0c
};

struct CCSTRM_FB_PAGE_INFO
{   // size 0x8
    unsigned char px;                            // 0x00
    unsigned char py;                            // 0x01
    unsigned char pw;                            // 0x02
    unsigned char ph;                            // 0x03
    unsigned char type;                          // 0x04
    unsigned char pad0[3];                       // 0x05 (named so in the retail debug info)
};

struct CCSTRM_FSET_OBJ
{   // size 0x34
    unsigned int myID;                           // 0x00
    unsigned int flag;                           // 0x04
    float tx;                                    // 0x08
    float ty;                                    // 0x0c
    float tz;                                    // 0x10
    float rx;                                    // 0x14
    float ry;                                    // 0x18
    float rz;                                    // 0x1c
    float sx;                                    // 0x20
    float sy;                                    // 0x24
    float sz;                                    // 0x28
    float transparency;                          // 0x2c
    unsigned int dispSW;                         // 0x30
};
void ccSetHitData( HIT_POLYGON *hit, float (*vt)[4], int , unsigned int attlibute );

// invented name: scrolls an animation's textures by an offset in texture coordinates (the root towns' water)
static inline void SetAnmUV( ccAnm *a, float u, float v, int mask )
{
    unsigned short iu = ccFtoI12( u );
    unsigned short iv = ccFtoI12( v );

    a->SetUV( iu, iv, 0, mask );
}

// invented name: gives an effect another clut of its stream
static inline void ccSetEffClut( ccEff *eff, ccStream *ccsc, char const *name )
{
    eff->tex.clutChunk = (ccClutChunk *)ccsc->GetChunk( name );
}

// the engine's VU1 drawing microprograms for decoded meshes (their addresses are VU offsets)
extern "C" void mc03b_DrawModel0( void );
extern "C" void mc03b_DrawModel1( void );
extern "C" void mc03m_DrawModel0( void );
extern "C" void mc03m_DrawModel1( void );

#endif // LIBCCS2_H

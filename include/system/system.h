// system.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSTEM_H
#define SYSTEM_H

#include "sdk/sce.h"
#include "system/libcc3d.h"
#include "system/sysdebug.h"
#include "system/syslayer.h"
#include "system/syspad.h"
#include "system/sysframe.h"
#include "system/sysdl.h"
#include "system/shadow.h"
#include "system/sysdrawenv.h"

struct ccDrawPacketTag;
struct ccChunkBasis;
struct ccAnmIndex;
class ccMaterialChunk;
struct ccChunkIndex;
class ccDrawPacket;
struct _sceDmaTag;
class ccEffChunk;
struct ccEffUVPat;
struct ccBltGrpClutList;
class ccClutChunk;
struct ccAnmClumpList;
class ccClump;
struct ccAnmCtrl;
class ccBboxChunk;
class ccExtObjChunk;
struct ccHeapFreeList2;
struct ccBltGrpTexList;
class ccTexChunk;
class ccMaterial;
struct ccFBSwapTbl;
struct ccFBTex;
class ccClumpChunk;
class ccModelChunk;
struct ccModelDmaVertex;
struct ccModelDmaNormal;
struct ccModelDmaColor;
struct ccModelDmaST;
struct ccBoneData;
class ccObjChunk;
class ccDummyPosRotChunk;
class ccHitChunk;
struct HIT_MODEL;
struct ccStreamDrawObj;
class ccCoord;
class ccStreamShadow;
class ccDummyPosChunk;
struct ccAnmCtrlWork;
struct ccBltGrpTex;
class ccBltGrp;
class ccLightChunk;
struct ccStreamDrawLayer;
class ccLayer;
class ccCamChunk;
class ccPartChunk;

struct packet_line0
{   // size 0x40
    sceGsUv uv0;                                 // 0x00
    unsigned long uv0Adrs;                       // 0x08
    sceGsXyz xyz0;                               // 0x10
    unsigned long xyz0Adrs;                      // 0x18
    sceGsUv uv1;                                 // 0x20
    unsigned long uv1Adrs;                       // 0x28
    sceGsXyz xyz1;                               // 0x30
    unsigned long xyz1Adrs;                      // 0x38
};

struct ccChunkIndex
{   // size 0x40
    char *path;                                  // 0x00
    char name[30] __attribute__( ( aligned( 8 ) ) ); // 0x08
    unsigned short ccstag;                       // 0x26
    void *subst;                                 // 0x28
    ccChunkBasis *chunk;                         // 0x2c
    ccAnmIndex *anmIndex;                        // 0x30
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccSearchChunkName
{   // size 0x20
    char name[30];                               // 0x00
    unsigned char flag;                          // 0x1e
} __attribute__( ( aligned( 2 ) ) ); // alignment from the retail layout

struct ccDmaFuncTag
{   // size 0x20
    _sceDmaTag dmaTag;                           // 0x00
    _sceDmaTag dmaTag2;                          // 0x10
};

// invented name: the placeholder ccChunkIndex::chunk holds before its chunk is looked up
#define CC_CHUNK_UNSET ( (ccChunkBasis *)4 )

// invented name: the index's chunk, 0 while there is none
inline ccChunkBasis *ccIndexChunk( ccChunkIndex *index )
{
    if ( index->chunk != 0 && index->chunk != CC_CHUNK_UNSET )
    {
        return index->chunk;
    }
    return 0;
}

struct ccBufferSamplingBox
{   // size 0x20
    sceGsUv uv;                                  // 0x00
    long uvaddr;                                 // 0x08
    sceGsXyz xyz;                                // 0x10
    long xyzaddr;                                // 0x18
};

struct ccBufferSamplingPacket0
{   // size 0x150
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsTexflush texflush;                      // 0x20
    long texflushaddr;                           // 0x28
    sceGsTex0 tex0;                              // 0x30
    long tex0addr;                               // 0x38
    sceGsTex1 tex1;                              // 0x40
    long tex1addr;                               // 0x48
    sceGsClamp clamp1;                           // 0x50
    long clamp1addr;                             // 0x58
    sceGsAlpha alpha1;                           // 0x60
    long alpha1addr;                             // 0x68
    sceGsPabe pabe;                              // 0x70
    long pabeaddr;                               // 0x78
    sceGsTexa texa;                              // 0x80
    long texaaddr;                               // 0x88
    sceGsRgbaq rgbaq;                            // 0x90
    long rgbaqaddr;                              // 0x98
    sceGsFba fba1;                               // 0xa0
    long fba1addr;                               // 0xa8
    sceGsZbuf zbuf;                              // 0xb0
    unsigned long zbufaddr;                      // 0xb8
    sceGsTest test;                              // 0xc0
    long testaddr;                               // 0xc8
    ccBufferSamplingBox box[4];                  // 0xd0
};

struct bsPacket0
{   // size 0x170
    ccDmaFuncTag df;                             // 0x00
    ccBufferSamplingPacket0 bs0;                 // 0x20
};

class ccMaterialChunk : public ccChunkBasis
{   // size 0x18
public:
    ccMaterialChunk *next;                       // 0x08
    ccChunkIndex *texIndex;                      // 0x0c
    float transparency;                          // 0x10
    unsigned short cropU;                        // 0x14
    unsigned short cropV;                        // 0x16
};

struct ccModelDmaST
{   // size 0x4
    unsigned short s;                            // 0x00
    unsigned short t;                            // 0x02
};

struct tGS_DISPLAY1
{   // size 0x8
    unsigned int DX : 12;                         // 0x00
    unsigned int DY : 11;                         // 0x00
    unsigned int MAGH : 4;                       // 0x00
    unsigned int MAGV : 2;                       // 0x00
    unsigned int p0 : 3;                         // 0x00
    unsigned int DW : 12;                         // 0x04
    unsigned int DH : 11;                         // 0x04
    unsigned int p1 : 9;                         // 0x04
};

struct tGS_DISPFB1
{   // size 0x8
    unsigned int FBP : 9;                        // 0x00
    unsigned int FBW : 6;                        // 0x00
    unsigned int PSM : 5;                        // 0x00
    unsigned int p0 : 12;                         // 0x00
    unsigned int DBX : 11;                        // 0x04
    unsigned int DBY : 11;                        // 0x04
    unsigned int p1 : 10;                         // 0x04
};

struct ccFSAAInfo
{   // size 0x10
    tGS_DISPLAY1 display1;                       // 0x00
    tGS_DISPFB1 dispfb1;                         // 0x08
};

class ccSystem
{   // size 0xe40
public:
    void SetScreenModeMain();
    void RefrashDMA();
    void SetFrameRate( int frame );
    int GetFrameRate();
    void SendDMA();
    void SwapDoubleBuffer( int l_page );
    void Ctrl();
    void Init();
    void SetScreenMode( unsigned short w, unsigned short h, unsigned int hf );
    void SetDisplayOffset( int x, int y );

    int frameRate;                               // 0x00
    int frameRateCnt;                            // 0x04
    unsigned short cpuPcount;                    // 0x08
    unsigned short vif1Pcount;                   // 0x0a
    unsigned short screenW;                      // 0x0c
    unsigned short screenH;                      // 0x0e
    unsigned short displayH;                     // 0x10
    float screenAspect;                          // 0x14
    unsigned int bgColor;                        // 0x18
    short gsDisplayDx;                           // 0x1c
    short gsDisplayDy;                           // 0x1e
    short gsDisplayDxOffs;                       // 0x20
    short gsDisplayDyOffs;                       // 0x22
    char *dataFileDir;                           // 0x24
    unsigned char rootMenuFlag;                  // 0x28
    ccSysMenu rootMenu;                          // 0x2c
    ccSysSubMenu systemMenu;                     // 0x50
    ccSysMenuItemPush memmapMenuItem;            // 0x78
    ccSysMenuItemOnOff loadMenuItem;             // 0x94
    ccSysMenuItemOnOff stillMenuItem;            // 0xb0
    ccSysMenuItemSel memMenuItem;                // 0xcc
    ccSysSubMenu modelMenu;                      // 0xf0
    ccSysMenuItemOnOff bboxMenuItem;             // 0x118
    ccDrawPacket *sysPacket;                     // 0x134
    ccLayer debugLayer;                          // 0x140
    ccLayer stillLayer;                          // 0x180
    _sceDmaTag *sendTagDMAOld;                   // 0x1c0
    _sceDmaTag *sendTagDMA1;                     // 0x1c4
    _sceDmaTag *rootTagDMA1;                     // 0x1c8
    _sceDmaTag rootTagBuff[2][4] __attribute__( ( aligned( 8 ) ) ); // 0x1d0
    unsigned char stillFlag;                     // 0x250
    unsigned char pMeterSW;                      // 0x251
    unsigned char memStatusSW;                   // 0x252
    unsigned char pad0[2];                       // 0x253 (named so in the retail debug info)
    unsigned int spadCallAdrs;                   // 0x258
    unsigned int spadAdrs;                       // 0x25c
    unsigned int spadWork;                       // 0x260
    unsigned char spadSw;                        // 0x264
    ccPad pad[2];                                // 0x268 (named so in the retail debug info)
    int padfd;                                   // 0x350 (named so in the retail debug info)
    unsigned int tick;                           // 0x354
    unsigned int count;                          // 0x358
    ccFrameBuffer frameBuffer;                   // 0x35c
    unsigned int texBase;                        // 0xba8
    unsigned int fbuffAdrs[2];                   // 0xbac
    unsigned int zbuffAdrs;                      // 0xbb4
    unsigned int sbuffAdrs;                      // 0xbb8
    unsigned int buffEndAdrs;                    // 0xbbc
    unsigned char fbuffType;                     // 0xbc0
    unsigned char zbuffType;                     // 0xbc1
    unsigned char sbuffType;                     // 0xbc2
    unsigned char zbuffSw;                       // 0xbc3
    unsigned char sbuffSw;                       // 0xbc4
    unsigned char field;                         // 0xbc5
    char pad1[2];                                // 0xbc6 (named so in the retail debug info)
    unsigned long zbuf_1;                        // 0xbc8
    unsigned short changeScreen_w;               // 0xbd0
    unsigned short changeScreen_h;               // 0xbd2
    signed char changeScreen_hf;                 // 0xbd4
    unsigned char vblankMode;                    // 0xbd5
    unsigned char harfMode;                      // 0xbd6
    unsigned char noendThreadCnt;                // 0xbd7
    unsigned char page;                          // 0xbd8
    sceGsDBuff db;                               // 0xbe0
    ccFSAAInfo fsaaInfo[2];                      // 0xe10
    ccDrawPacket stillDL;                        // 0xe30
};

struct BuffTransGif0
{   // size 0xe0
    sceGsFrame frame;                            // 0x00
    unsigned long framea;                        // 0x08
    sceGsScissor scissor;                        // 0x10
    unsigned long scissora;                      // 0x18
    sceGsXyoffset xyoffset;                      // 0x20
    unsigned long xyoffseta;                     // 0x28
    sceGsTest test;                              // 0x30
    unsigned long testa;                         // 0x38
    sceGsZbuf zbuf;                              // 0x40
    unsigned long zbufa;                         // 0x48
    sceGsTex0 tex0;                              // 0x50
    unsigned long tex0a;                         // 0x58
    sceGsTex1 tex1;                              // 0x60
    unsigned long tex1a;                         // 0x68
    sceGsClamp clamp;                            // 0x70
    unsigned long clampa;                        // 0x78
    sceGsTexflush texflush;                      // 0x80
    unsigned long texflusha;                     // 0x88
    sceGsRgbaq rgbaq;                            // 0x90
    unsigned long rgbaqa;                        // 0x98
    sceGsUv uv0;                                 // 0xa0
    unsigned long uv0a;                          // 0xa8
    sceGsXyz xyz0;                               // 0xb0
    unsigned long xyz0a;                         // 0xb8
    sceGsUv uv1;                                 // 0xc0
    unsigned long uv1a;                          // 0xc8
    sceGsXyz xyz1;                               // 0xd0
    unsigned long xyz1a;                         // 0xd8
};

struct BuffTransVif0
{   // size 0xf0
    sceGifTag gif0Tag;                           // 0x00
    BuffTransGif0 gif0;                          // 0x10
};

struct BuffTransDma0
{   // size 0x110
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    BuffTransVif0 vif0;                          // 0x20
};

struct BuffTransPacket
{   // size 0x130
    ccDmaFuncTag df;                             // 0x00
    BuffTransDma0 d0;                            // 0x20
};

struct SemaParam
{   // size 0x18
    int currentCount;                            // 0x00
    int maxCount;                                // 0x04
    int initCount;                               // 0x08
    int numWaitThreads;                          // 0x0c
    unsigned int attr;                           // 0x10
    unsigned int option;                         // 0x14
};

class ccEffChunk : public ccChunkBasis
{   // size 0x38
public:
    ccEffChunk *next;                            // 0x08
    ccChunkIndex *texIndex;                      // 0x0c
    unsigned int succession;                     // 0x10
    ccChunkIndex *layerIndex;                    // 0x14
    unsigned short flag;                         // 0x18
    short zoffs;                                 // 0x1a
    unsigned short patNum;                       // 0x1c
    unsigned char blendType;                     // 0x1e
    float x0;                                    // 0x20
    float y0;                                    // 0x24
    float x1;                                    // 0x28
    float y1;                                    // 0x2c
    unsigned int wh;                             // 0x30
    ccEffUVPat *pat;                             // 0x34
};

struct ccChunkSearchTbl
{   // size 0x8
    ccChunkBasis *adrs;                          // 0x00
    short ccstag;                                // 0x04
};

struct ccBltGrpClutList
{   // size 0x8
    ccBltGrpClutList *next;                      // 0x00
    ccClutChunk *clutChunk;                      // 0x04
};

struct CCS_DEBUG_CAM
{   // size 0x50
    sceVu0FMATRIX mat;                           // 0x00
    float spd;                                   // 0x40
};

struct ccAnmClumpList
{   // size 0x8
    ccAnmClumpList *next;                        // 0x00
    ccClump *clump;                              // 0x04
};

struct ClearZBuffPos
{   // size 0x10
    sceGsXyz xyz;                                // 0x00
    unsigned long adrs;                          // 0x08
};

struct ccBbox
{   // size 0x30
    float vertex[2][4];                          // 0x00
    float center[4];                             // 0x20
};

struct ccModelDmaColor
{   // size 0x4
    unsigned char r;                             // 0x00
    unsigned char g;                             // 0x01
    unsigned char b;                             // 0x02
    unsigned char a;                             // 0x03
};

struct INTCList
{   // size 0x8
    int cause;                                   // 0x00
    int (*handler)(int);                         // 0x04
};

struct ccAnmIndexTbl
{   // size 0x8
    ccChunkIndex *index;                         // 0x00
    ccAnmCtrl *ctrl;                             // 0x04
};

class ccBboxChunk : public ccChunkBasis
{   // size 0x40
public:
    ccBboxChunk *next;                           // 0x08
    ccChunkIndex *modelIndex;                    // 0x0c
    ccBbox bbox;                                 // 0x10
};

class ccCoordChunk : public ccChunkBasis
{   // size 0x10
public:
    ccChunkIndex *parentIndex;                   // 0x08
    unsigned int succession;                     // 0x0c
};

class ccExtObjChunk : public ccCoordChunk
{   // size 0x24
public:
    ccExtObjChunk *next;                         // 0x10
    ccChunkIndex *objIndex;                      // 0x14
    ccChunkIndex *modifierIndex;                 // 0x18
    ccChunkIndex *layerIndex;                    // 0x1c
    ccChunkIndex *slayerIndex;                   // 0x20
};

struct ccHeapFreeList2
{   // size 0x8
    ccHeapFreeList2 *next;                       // 0x00
    ccHeapFreeList2 *before;                     // 0x04

    // invented name: an empty list, its head linked to itself
    void Init() { next = before = this; }
};

struct ccSubstSearchTbl
{   // size 0x8
    void *adrs;                                  // 0x00
    short ccstag;                                // 0x04
};

struct ccBltGrpTexList
{   // size 0x8
    ccBltGrpTexList *next;                       // 0x00
    ccTexChunk *texChunk;                        // 0x04
};

struct HIT_MODEL
{   // size 0x20
    float xmin;                                  // 0x00
    float ymin;                                  // 0x04
    float zmin;                                  // 0x08
    float dummy;                                 // 0x0c
    float xmax;                                  // 0x10
    float ymax;                                  // 0x14
    float zmax;                                  // 0x18
    int objectNum;                               // 0x1c
};

struct ccAnmModifyMat
{   // size 0xc
    ccMaterial * *substTbl;                      // 0x00
    short substNum;                              // 0x04
    char (*name)[30];                            // 0x08
};

struct ccAnmModifyMatAll
{   // size 0x8
    ccMaterial * *substTbl;                      // 0x00
    short modifyMatNum;                          // 0x04
    short matNum;                                // 0x06
    ccAnmModifyMat modifyMatTbl[0];              // 0x08
};

class ccLayerChunk : public ccChunkBasis
{   // size 0xc
public:
    short pri;                                   // 0x08
};

struct ccFBSwapTbl
{   // size 0xc
    ccFBSwapTbl *next;                           // 0x00
    unsigned int num;                            // 0x04
    ccFBTex * tbl[1];                            // 0x08
};

struct ClearZBuffGif0
{   // size 0x50
    sceGsTest rgbaq;                             // 0x00
    unsigned long rgbaqAdrs;                     // 0x08
    sceGsTest test;                              // 0x10
    unsigned long testAdrs;                      // 0x18
    sceGsZbuf zbuf;                              // 0x20
    unsigned long zbufAdrs;                      // 0x28
    ClearZBuffPos pos[2];                        // 0x30
};

class ccClumpChunk : public ccChunkBasis
{   // size 0x18
public:
    ccClumpChunk *next;                          // 0x08
    unsigned short objNum;                       // 0x0c
    unsigned short shadowCheckFlag : 1;          // 0x0e
    ccChunkIndex * *objIndexTbl;                 // 0x10
    short *parentTbl;                            // 0x14
};

struct ccModelDmaNormal
{   // size 0x4
    signed char x;                               // 0x00
    signed char y;                               // 0x01
    signed char z;                               // 0x02
    signed char s;                               // 0x03
};

struct ccLayer_g0
{   // size 0x10
    sceGsScissor scissor;                        // 0x00
    unsigned long scissorAdrs;                   // 0x08
};

struct ccLayer_d0
{   // size 0x30
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag gifTag;                            // 0x10
    ccLayer_g0 g0;                               // 0x20
};

struct ccLayer_Packet
{   // size 0x30
    ccLayer_d0 d0;                               // 0x00
};

class ccMmatChunk : public ccChunkBasis
{   // size 0x50
public:
    ccChunkIndex *materialIndex;                 // 0x08
    unsigned int vertexNum;                      // 0x0c
    unsigned short dmaTagSize;                   // 0x10
    _sceDmaTag *dmaTagData;                      // 0x14
    ccModelDmaVertex *vertexData;                // 0x18
    ccModelDmaNormal *normalData;                // 0x1c
    ccModelDmaColor *colorData;                  // 0x20
    ccModelDmaST *stData;                        // 0x24
    ccChunkIndex * *boneData;                    // 0x28
    unsigned int boneNum;                        // 0x2c
    ccBoneData *offsetTbl;                       // 0x30
    unsigned int offsetNum;                      // 0x34
    ccBoneData * *bone2Id;                       // 0x38
    unsigned short matrixNum;                    // 0x3c
    void *csBoneData;                            // 0x40
    unsigned int csBoneSize;                     // 0x44
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccModelChunk : public ccChunkBasis
{   // size 0x60
public:
    ccModelChunk *next;                          // 0x08
    ccChunkIndex *hitIndex;                      // 0x0c
    ccBbox bbox;                                 // 0x10
    float vertexScale;                           // 0x40
    ccChunkIndex * *objIndexTbl;                 // 0x44
    int objIndexNum;                             // 0x48
    unsigned char blendType;                     // 0x4c
    short zoffs;                                 // 0x4e
    unsigned short type;                         // 0x50
    unsigned short mmatNum;                      // 0x52
    ccMmatChunk mmat[0];                         // 0x60
};

struct ccDmaTagInfo
{   // size 0x30
    _sceDmaTag *now;                             // 0x00
    _sceDmaTag *next;                            // 0x04
    _sceDmaTag *trans;                           // 0x08
    _sceDmaTag * pushAdrs[4];                    // 0x0c
    int pushNum;                                 // 0x1c
    int qwc;                                     // 0x20
    char *tagName;                               // 0x24
    signed char tte;                             // 0x28
    signed char end;                             // 0x29
    signed char error;                           // 0x2a
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct ccBufferSamplingPacket2
{   // size 0x140
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsFba fba1;                               // 0x20
    long fba1addr;                               // 0x28
    sceGsTexflush texflush;                      // 0x30
    long texflushaddr;                           // 0x38
    sceGsTex0 tex0;                              // 0x40
    long tex0addr;                               // 0x48
    sceGsTex1 tex1;                              // 0x50
    long tex1addr;                               // 0x58
    sceGsClamp clamp1;                           // 0x60
    long clamp1addr;                             // 0x68
    sceGsAlpha alpha1;                           // 0x70
    long alpha1addr;                             // 0x78
    sceGsTest test;                              // 0x80
    long testaddr;                               // 0x88
    sceGsRgbaq rgbaq;                            // 0x90
    long rgbaqaddr;                              // 0x98
    sceGsZbuf zbuf;                              // 0xa0
    unsigned long zbufaddr;                      // 0xa8
    sceGsFrame frame1;                           // 0xb0
    long frame1addr;                             // 0xb8
    ccBufferSamplingBox box[4];                  // 0xc0
};

struct ccAnmIndex
{   // size 0xc
    void *work;                                  // 0x00
    void *subst;                                 // 0x04
    unsigned short ccstag;                       // 0x08
    unsigned char flag;                          // 0x0a
};

union ccDma
{   // size 0x10
    u_long128 ul128;                             // 0x00
    unsigned long ul64[2];                       // 0x00
    unsigned int ul32[4];                        // 0x00
    _sceDmaTag dmaTag;                           // 0x00
    sceGifTag gifTag;                            // 0x00
};

class ccObjChunk : public ccCoordChunk
{   // size 0x28
public:
    ccObjChunk *next;                            // 0x10
    ccChunkIndex *modelIndex;                    // 0x14
    ccChunkIndex *shadowIndex;                   // 0x18
    ccChunkIndex *modifierIndex;                 // 0x1c
    ccChunkIndex *layerIndex;                    // 0x20
    ccChunkIndex *slayerIndex;                   // 0x24
};

struct ccLoadImageDL
{   // size 0x90
    _sceDmaTag dmaTag0;                          // 0x00
    sceGifTag gifTag0;                           // 0x10
    sceGsBitbltbuf bitbltbuf;                    // 0x20
    long bitbltbufAdrs;                          // 0x28
    sceGsTrxpos trxpos;                          // 0x30
    long trxposAdrs;                             // 0x38
    sceGsTrxreg trxreg;                          // 0x40
    long trxregAdrs;                             // 0x48
    sceGsTrxdir trxdir;                          // 0x50
    long trxdirAdrs;                             // 0x58
    sceGifTag gifTag1;                           // 0x60
    _sceDmaTag dmaTag1;                          // 0x70
    _sceDmaTag dmaTag2;                          // 0x80
};

struct ccLightSetInfo
{   // size 0x30
    sceVu0FVECTOR color;                         // 0x00
    sceVu0FVECTOR normal;                        // 0x10
    float intensity;                             // 0x20
};

struct PriorityTblItem
{   // size 0x2
    signed char pri;                             // 0x00
    signed char num;                             // 0x01
};

union PriorityTbl
{   // size 0x4
    unsigned int value;                          // 0x00
    PriorityTblItem item;                        // 0x00
};

struct SetLightMatrixWork
{   // size 0x50
    ccLightSetInfo lightInfo;                    // 0x00
    float (*lightNormalPtr)[4][4];               // 0x30
    float (*lightColorPtr)[4][4];                // 0x34
    PriorityTbl ptbl[3];                         // 0x38
};

class ccDummyPosRotChunk : public ccChunkBasis
{   // size 0x30
public:
    ccDummyPosRotChunk *next;                    // 0x08
    sceVu0FVECTOR pos;                           // 0x10
    float rot[4];                                // 0x20
};

class ccHitChunk : public ccChunkBasis
{   // size 0x14
public:
    ccHitChunk *next;                            // 0x08
    ccChunkIndex *modelIndex;                    // 0x0c
    HIT_MODEL *hitModel;                         // 0x10
};

struct ccModelDmaVertex
{   // size 0x6
    short x;                                     // 0x00
    short y;                                     // 0x02
    short z;                                     // 0x04
};

struct ccStreamDrawObj
{   // size 0xc
    ccStreamDrawObj *next;                       // 0x00
    ccCoord *coord;                              // 0x04
    ccStreamShadow *shadow;                      // 0x08
};

struct BlockInfo
{   // size 0xc
    unsigned int size;                           // 0x00
    char *adrs;                                  // 0x04
    unsigned char state;                         // 0x08
};

struct ClearZBuffVif0
{   // size 0x60
    sceGifTag gif0Tag;                           // 0x00
    ClearZBuffGif0 gif0;                         // 0x10
};

struct ccIndexSearchResult
{   // size 0x8
    ccChunkIndex * *tbl;                         // 0x00
    unsigned short num;                          // 0x04
    unsigned short tblSize;                      // 0x06
};

struct ccBufferSamplingPacket1
{   // size 0x170
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsPabe pabe;                              // 0x20
    long pabeaddr;                               // 0x28
    sceGsFba fba1;                               // 0x30
    long fba1addr;                               // 0x38
    sceGsTexa texa;                              // 0x40
    long texaaddr;                               // 0x48
    sceGsTexflush texflush;                      // 0x50
    long texflushaddr;                           // 0x58
    sceGsTex0 tex0;                              // 0x60
    long tex0addr;                               // 0x68
    sceGsTex1 tex1;                              // 0x70
    long tex1addr;                               // 0x78
    sceGsClamp clamp1;                           // 0x80
    long clamp1addr;                             // 0x88
    sceGsTest test;                              // 0x90
    long testaddr;                               // 0x98
    sceGsRgbaq rgbaq;                            // 0xa0
    long rgbaqaddr;                              // 0xa8
    sceGsXyoffset xyoffs;                        // 0xb0
    long xyoffsaddr;                             // 0xb8
    sceGsScissor scissor;                        // 0xc0
    long scissoraddr;                            // 0xc8
    sceGsZbuf zbuf;                              // 0xd0
    unsigned long zbufaddr;                      // 0xd8
    sceGsFrame frame1;                           // 0xe0
    long frame1addr;                             // 0xe8
    ccBufferSamplingBox box[4];                  // 0xf0
};

struct bsPacket1
{   // size 0x2d0
    ccDmaFuncTag df;                             // 0x00
    ccBufferSamplingPacket1 bs1;                 // 0x20
    ccBufferSamplingPacket2 bs2;                 // 0x190
};

class ccDummyPosChunk : public ccChunkBasis
{   // size 0x20
public:
    ccDummyPosChunk *next;                       // 0x08
    sceVu0FVECTOR pos;                           // 0x10
};

struct ccEffUVPat
{   // size 0x8
    unsigned short u;                            // 0x00
    unsigned short v;                            // 0x02
    unsigned short transparency;                 // 0x04
    short pad0;                                  // 0x06 (named so in the retail debug info)
};

struct ccAnmCtrlWork
{   // size 0x10
    ccAnmCtrlWork *next;                         // 0x00
    ccAnmCtrl *ctrl;                             // 0x04
    ccAnmIndex *anmIndex;                        // 0x08
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct ccBltGrpTbl
{   // size 0x8
    ccBltGrpTex *texTbl;                         // 0x00
    ccBltGrp *bltGrp;                            // 0x04
};

struct ClearZBuffPacket
{   // size 0x80
    _sceDmaTag nextTag;                          // 0x00
    unsigned int vif0Tag[4];                     // 0x10
    ClearZBuffVif0 vif0;                         // 0x20
};

class ccLightChunk : public ccChunkBasis
{   // size 0x10
public:
    ccLightChunk *next;                          // 0x08
    short type;                                  // 0x0c
};

struct ccStreamDrawLayer
{   // size 0xc
    ccStreamDrawLayer *next;                     // 0x00
    ccLayer *layer;                              // 0x04
    ccStreamDrawObj *root;                       // 0x08
};

class ccStreamShadow : public ccShadowPacket
{   // size 0x180
public:
    float dirc[4];                               // 0x160
    float length;                                // 0x170
    float alpha;                                 // 0x174

    // retail has no out-of-line copy; InitScene expands it at each new (body in libccs2.h, after ccShadowChunk)
    inline ccStreamShadow( ccShadowChunk *chunk, ccView *view );
};

struct ccBoneData
{   // size 0x8
    short x;                                     // 0x00
    short y;                                     // 0x02
    short z;                                     // 0x04
    unsigned short pow : 9;                      // 0x06
    unsigned short flag : 1;                     // 0x06
    unsigned short id : 6;                       // 0x06
};

struct ccBltGrpTex
{   // size 0x8
    char *ccsName;                               // 0x00
    char *texName;                               // 0x04
};

struct ccCpathIndex
{   // size 0x20
    char name[32];                               // 0x00
};

class ccCamChunk : public ccChunkBasis
{   // size 0xc
public:
    ccCamChunk *next;                            // 0x08
};

class ccPartChunk : public ccChunkBasis
{   // size 0x10
public:
    ccPartChunk *next;                           // 0x08
    ccChunkIndex *parentIndex;                   // 0x0c
};
void InitCCSys();

class ccStream;
extern ccSystem *ccSys;              // system.cpp
extern int pcmSetData;               // system.cpp
extern ccStream *pcmTransStream;     // system.cpp
extern unsigned char rpc3called;     // system.cpp
// the ALPHA register value of each blend type; its defining unit is not settled by the data layout
extern unsigned long alphaBlendTbl[9];

extern float lightVector[4];         // system.cpp
extern float ccDefLightColor[4];     // system.cpp
extern float ccDefBlackColor[4];     // system.cpp
extern float ccDefAmbientColor[4];   // system.cpp

// linker-defined: their addresses are the values (the debug info records them in system.cpp, as void *[0])
extern void *_stack_size[];
extern void *_end[];

// halts on a write to address 0 followed by a nop (invented name: the engine's own macro isn't recorded).
// Retail has 116 such stores (`sw zero,0(zero)`) in 70 functions, 111 with a nop right after, which the scheduler
// never fills and only an explicit nop reproduces; the other five are plain stores
// RULE-EXCEPTION: R18, ccASSERT is the original's halt: a store to address 0, then an unfilled nop that no C
// spelling reproduces (AGENTS.md, R18 ruling)
#define ccASSERT( x ) if ( !( x ) ) { *(int *)0 = 0; asm( "nop" ); }

// stores VU0's constant register vf0, (0, 0, 0, 1), to a 16-byte-aligned vector (invented name: the engine's own
// macro isn't recorded). Retail has `sqc2 $vf0,0(reg)` at about 220 sites in 37 functions (engine and game) and
// MW emits COP2 stores only from assembly, so no C spelling exists. The asm must be volatile: a volatile asm
// keeps the function's constants from propagating across it (ccDog::effect keeps c = 1 in s0, as retail); a
// non-volatile one doesn't. A macro and an inline function holding the same asm compile identically there
// RULE-EXCEPTION: R18, an original asm helper: its one instruction is a VU0 store (AGENTS.md, R18 ruling)
#define ccVu0ClearVector( v ) asm __volatile__( "sqc2 $vf0, 0(%0)" : : "r"( v ) )

// invented name: clears a 16-byte-aligned vector to (0, 0, 0, 0) with one quadword integer store, `sq $zero,0(reg)`
// (ccVu0ClearVector's sqc2 would store vf0's w = 1). Retail has it where the particle code clears a vector
// (ccParticleCritical, ccParticleDying, ccParticleNoDamage, ccParticleAttributeCritical, ccParticle::Setup, the
// condition particles). A C store through a u_long128 cast changes the code generation (the address stays in a
// saved register, 99 of 103 words), so the asm is volatile, as ccVu0ClearVector's is
// RULE-EXCEPTION: R18, an original asm helper (AGENTS.md, R18 ruling)
#define ccVu0ZeroVector( v ) asm __volatile__( "sq $0, 0(%0)" : : "r"( v ) )

// invented name: ccVu0ZeroVector for the four rows of a matrix. Retail has it in ccDrawEnv::SetLightMatrix: four
// `sq $zero` under one source line. The asm is volatile there too: with four C stores the compiler carries constants
// across them (the scratchpad size's rounding folds, each light's column is shifted once), and retail does neither
// RULE-EXCEPTION: R18, an original asm helper (AGENTS.md, R18 ruling)
#define ccVu0ZeroMatrix( m ) \
    asm __volatile__( "sq $0, 0(%0) \n sq $0, 16(%0) \n sq $0, 32(%0) \n sq $0, 48(%0)" : : "r"( m ) )

// reads the gp register into v (invented name). Retail has `addiu v0,gp,0` with no relocation in
// ccTscb::GoThread (main) and twice in the demo overlay's initAll; _SDA_BASE_ and _gp both compile to a
// lui/addiu pair with relocations, so no C spelling reaches it. Not volatile: a
// volatile asm would end the common subexpressions initAll keeps across it
// RULE-EXCEPTION: R18, an original asm helper (AGENTS.md, R18 ruling)
inline void *ccGetGP()
{
    void *g;
    asm( "addiu %0, $gp, 0" : "=r"( g ) );
    return g;
}

// ends an interrupt handler: `sync` then `ei` before each return (invented name). Retail has the pair at every
// return of the demo overlay's vblankHandler, in handler_endimage and in DmacVIF1 (system.cpp); #pragma
// interrupt gives eret instead, and no C spelling emits sync or ei
// RULE-EXCEPTION: R18, an original asm helper (AGENTS.md, R18 ruling)
#define ccExitHandler() asm __volatile__( "sync \n ei" )

// converts a float to 12-bit fixed point with VU0's vftoi12 (invented name: the engine's own macro isn't
// recorded). Retail has `qmtc2; vftoi12.x $vf1x,$vf1x; qmfc2` at about 40 sites (ccMorpher::Modify, MoveTexture,
// the field objects' texture scrolls in GCMN, TOBJ::Move among them); no C spelling reaches VU0's registers. d is the
// quadword qmfc2 reads (retail sign-extends the word it takes from it), f a float
// RULE-EXCEPTION: R18, an original asm helper: its three instructions are VU0 moves and a VU0 conversion
// (AGENTS.md, R18 ruling)
#define ccVu0FtoI12( d, f ) \
    asm( "qmtc2 %1, $vf1 \n vftoi12.x $vf1x, $vf1x \n qmfc2 %0, $vf1" : "=r"( d ) : "r"( f ) )

// a float as a 12-bit fixed point int (invented name): ccVu0FtoI12's conversion with the sign extension an int
// result needs, since qmfc2 leaves the y component above the word. At all 46 retail sites that use the value as
// an int (MoveTexture, TOBJ::Move, the root towns, the field objects) `dsll32; dsra32` follows qmfc2 at once, in
// qmfc2's own register; a cast of the quadword in C extends into another register at the material scrolls
// RULE-EXCEPTION: R18, an original asm helper: VU0 moves, a VU0 conversion and the word taken from its quadword
// (AGENTS.md, R18 ruling)
#define ccVu0FtoI12Int( d, f ) \
    asm( "qmtc2 %1, $vf1 \n vftoi12.x $vf1x, $vf1x \n qmfc2 %0, $vf1 \n dsll32 %0, %0, 0 \n dsra32 %0, %0, 0" \
         : "=r"( d ) : "r"( f ) )

// invented name: the conversion as a value (retail records no local for it)
static inline int ccFtoI12( float f )
{
    int d;

    ccVu0FtoI12Int( d, f );
    return d;
}

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern float col255to1Vector[4];
extern float FZeroVector[4];
extern float FZeroPosition[4];
extern ccChunkIndex nullTexIndex;
extern ccChunkIndex nullClutIndex;
extern float clipx;
extern float clipy;
extern unsigned char dma1trans;
extern unsigned int tick;
extern ccLayer sysLayer;
class ccPcmSound;
extern ccPcmSound sysPcmSound;

// invented names: two helpers on the engine's singletons, in the family of ccDelLight (sysdrawenv.h).
// ccSetBGColor stores the background colour and writes it, opaque, into both frame buffers' clear colour
// (retail inlines it at 26 GCMN sites). ccSetFog sets the fog with no near limit (retail materializes the
// 0 and the arguments before loading cc3d). Their order matters (AGENTS.md, inline
// context): in this order area02's and area07's constructors match; area03's wants the reverse.
inline void ccSetFog( float fogNear, float fogFar, float fogMax, unsigned int color )
{
    cc3d->SetFog( fogNear, fogFar, 0.0f, fogMax, color );
}

inline void ccSetBGColor( ccSystem *sys, unsigned int color )
{
    sys->bgColor = color;
    *(unsigned long *)&sys->db.clear0.rgbaq = *(unsigned long *)&sys->db.clear1.rgbaq =
        (unsigned long)( sys->bgColor | 0x80000000 ) | ( (unsigned long)0x3f800000 << 32 );
}

// invented name: takes a 16-byte-rounded block off the scratchpad stack (retail rounds the size at run time); the
// caller puts ccSys->spadAdrs back when it is done
static inline void *ccSpadAlloc( unsigned int size )
{
    unsigned int top;

    size = ( size + 15 ) & ~15;
    top = ccSys->spadAdrs;
    ccSys->spadAdrs = top + size;
    return (void *)top;
}

// ccModel's inline (libcc3d.h), here for alphaBlendTbl; retail expands it in libcc3d.cpp and libccs2.cpp
inline void ccModel::SetBlendType( int type )
{
    *(unsigned long *)&alpha = alphaBlendTbl[type];
    if ( type == 0 )
    {
        SetRenderState( S_ZWRITEENABLE, 1 );
        flag &= ~CC_MODEL_BLEND;
    }
    else
    {
        SetRenderState( S_ZWRITEENABLE, 0 );
        flag |= CC_MODEL_BLEND;
    }
}

// converts a float to an int toward zero with VU0's vftoi0 (invented name: the engine's own macro isn't recorded).
// Retail has `qmtc2; vftoi0.x $vf1x,$vf1x; qmfc2; dsll32; dsra32` at 9 sites (ccRasterNoize's setters,
// ccMorpher::Modify and ccEff::Draw); a C cast of a float emits cvt.w.s, never a VU0 move
// RULE-EXCEPTION: R18, an original asm helper: VU0 moves, a VU0 conversion and the word taken from its quadword
// (AGENTS.md, R18 ruling). volatile: ccRasterNoize::SetNoize keeps the sign extension ahead of the next loop's
// initialization, which the scheduler hoists past a plain asm
#define ccVu0FtoI0Int( d, f ) \
    asm __volatile__( "qmtc2 %1, $vf1 \n vftoi0.x $vf1x, $vf1x \n qmfc2 %0, $vf1 \n dsll32 %0, %0, 0 \n dsra32 %0, %0, 0" \
         : "=r"( d ) : "r"( f ) )

// invented name: the conversion as a value (retail records no local for it)
static inline int ccFtoI0( float f )
{
    int d;

    ccVu0FtoI0Int( d, f );
    return d;
}

// invented name: a CLUT's own share of TEX0. ccSprite::SetTex loads it ahead of the texture's, as a call returning it
// does; a plain member read loads after
static inline unsigned long ccGetClutTex0( ccClutChunk *clut )
{
    return *(unsigned long *)&clut->tex0;
}

// invented name: a texture's TEX0 with that of the CLUT its index names, when there is one, and def's bits
static inline unsigned long ccGetTexClutTex0( ccTexChunk *tc, unsigned long def )
{
    unsigned long tex0;

    tex0 = ccIndexChunk( tc->clutIndex )
               ? *(unsigned long *)&tc->tex0 | ccGetClutTex0( (ccClutChunk *)ccIndexChunk( tc->clutIndex ) )
               : *(unsigned long *)&tc->tex0;
    return tex0 | def;
}

// the VU0 microprogram and the display list set-up's DMA chain (the linker's labels)
extern unsigned int mcVu0_Top[];
extern unsigned int ccInitDL_dsmS[];
extern unsigned int ccInitDL_dsmE[];

#endif // SYSTEM_H

// shadow.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SHADOW_H
#define SHADOW_H

#include "system/libcc3d.h"
#include "system/syslayer.h"
#include "system/sysframe.h"

struct ccDrawModelParam;
class ccCoord;
class ccShadowChunk;
class ccView;
class ccLayer;
struct ccShadowPacketList;
class ccShadowPacket;
struct _sceDmaTag;
class ccMmatChunk;
struct ccChunkIndex;
class ccStreamReader;
struct ccVertexMinMum;

class ccShadowModel : public ccModel
{   // size 0x50
public:
    // inline constructor (retail has no out-of-line copy: ccObj::Init); its body is in libcc3d.cpp, since
    // here it changes how EVENTAREA01's and EVENTAREA02's constructors compile
    ccShadowModel( ccModelChunk *chunk );
    void Draw( ccDrawModelParam *param );

    ccCoord *coord;                              // 0x40
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

// converts a 12-bit fixed-point vector to floats on VU0 (invented name: the engine's own macro isn't recorded).
// Retail has `lqc2 $vf4; vitof12.xyzw $vf5, $vf4; sqc2 $vf5` once, in SetShadowNormal2; MWCC has no C spelling
// of VU0's integer conversions
// RULE-EXCEPTION: R18, an original asm helper: its instructions are VU0 load, conversion and store (AGENTS.md,
// R18 ruling)
#define ccVu0ITOF12Vector( dst, src ) \
    asm __volatile__( "lqc2 $vf4, 0(%1) \n vitof12.xyzw $vf5, $vf4 \n sqc2 $vf5, 0(%0)" : : "r"( dst ), "r"( src ) )

// the VU0 microprogram that checks a shadow's bounding box and the VU1 ones that draw it (libcc3d's labels)
extern "C" void mc0_CheckBoundingBoxShadow( void );
extern "C" void mc_DrawShadow1( void );
extern "C" void mc_DrawShadow2( void );
extern "C" void mc_DrawShadow3( void );

struct ccShadowPacketList
{   // size 0x10
    ccShadowPacketList *next;                    // 0x00
    unsigned char alpha;                         // 0x04
    _sceDmaTag *tags;                            // 0x08
    _sceDmaTag *tage;                            // 0x0c
};

class ccShadowPacket
{   // size 0x160
public:
    static void SetShadowPacketAll();
    ccShadowPacket( ccShadowChunk *chunk, ccView *view );
    void AddPacket( int alpha, void *tag1, void *tag2 );
    void SetShadowPacket();
    void TransShadowTex( int flag );
    ~ccShadowPacket();
    ccShadowPacket( short pri, ccView *view );
    void SetBuffer( int x, int y, int w, int h );
    // invented names: inline setters (WORLD_MAN::GO loads the packet before ccGetPageAdrs, and before
    // each byte's value)
    void SetZBuffer( int x, int y ) { zbuffAdrs = ccGetPageAdrs( 0x30, x, y ) << 5; }
    void SetShift( int s ) { shift = s; }
    void SetAlpha( int a ) { alpha = a; }
    void SetMulti( int m ) { multi = m; }
    // invented name: the view of the packet's layer (ccShadowModel::Draw's view is recorded like its shd, sysdrawenv.h)
    ccView *GetView() { return layer.view; }
    void FillShadowBuff( unsigned char alpha );
    void SetShadowGSReg( ccLayer *layer, short tbp0, short zbp0, short tpsm, unsigned char tw, unsigned char th );
    ccShadowPacketList *GetPacketList( int alpha );
    static ccShadowPacket *root;

    ccShadowPacket *next;                        // 0x00
    ccLayer layer;                               // 0x10
    ccShadowPacketList plistTbl[16];             // 0x50
    ccShadowPacketList *plistRoot;               // 0x150
    short plistNum;                              // 0x154
    short buffAdrs;                              // 0x156
    short zbuffAdrs;                             // 0x158
    unsigned char buffTw;                        // 0x15a
    unsigned char buffTh;                        // 0x15b
    unsigned char type;                          // 0x15c
    unsigned char alpha;                         // 0x15d
    unsigned char multi;                         // 0x15e
    unsigned char shift;                         // 0x15f
};
int DecodeShadowModel( ccMmatChunk *mmat, ccChunkIndex *index, ccStreamReader *readBuff, ccVertexMinMum &vmm );

#endif // SHADOW_H

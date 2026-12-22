// syslayer.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSLAYER_H
#define SYSLAYER_H

#include "system/sysdl.h"
#include "sdk/sce.h"

class ccDrawPacketCtrl;
class ccDLSortNode;
struct _sceDmaTag;
class ccView;
class ccTexChunk;
class ccLayer;
class ccDrawPacket;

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

class ccDLSortNode
{   // size 0x14
public:
    void StoreDLNode( ccDrawPacketCtrl *packetCtrl );

    float z;                                     // 0x00
    ccDLSortNode *front;                         // 0x04
    ccDLSortNode *back;                          // 0x08
    _sceDmaTag *headTag;                         // 0x0c
    _sceDmaTag *tailTag;                         // 0x10
};

class ccDLSort
{   // size 0x4
public:
    void Add( float z, _sceDmaTag *headTag, _sceDmaTag *tailTag );
    static ccDLSortNode *buffTop;
    static ccDLSortNode *buffNow;
    static ccDLSortNode *buffEnd;

    ccDLSortNode *root;                          // 0x00
};

class ccLayer
{   // size 0x40
public:
    ccLayer() { sort.root = 0; }
    // retail expands this wherever it creates a layer (WORLD_MAN::GO sixteen times, ccNoiz, ccEffectCtrl and
    // others): the packet controller's constructor, the sort list emptied, Init; the view is loaded first
    ccLayer( short pri, ccView *view ) { sort.root = 0; Init( pri, view ); }
    // invented name: gives its view a frame, centred, at a scale of one (retail
    // loads the layer before the constants and the view after them). Defined in
    // sysview.h
    void SetViewFrame( float x, float y, float w, float h );
    // invented name: SetViewFrame with the vertical scale of the 6:7 desktop windows (retail loads the four
    // frame values before the constants). Defined in sysview.h
    void SetViewFrameDesktop( float x, float y, float w, float h );
    void Add();
    void Refresh();
    void Init( short pri, ccView *view );
    ~ccLayer();
    void OffFlipExcept();
    void OnFlipExcept();
    static void AddAll( _sceDmaTag *tag );
    void Del();
    void MakePacketDrawBuffTrans( ccTexChunk *texChunk );
    static ccLayer *active;
    // invented name: adds a packet to the active layer's sort list (retail evaluates z before reading active,
    // as a call through a static helper does)
    static void AddActive( float z, _sceDmaTag *headTag, _sceDmaTag *tailTag ) { active->sort.Add( z, headTag, tailTag ); }
    static ccLayer *root;

    ccLayer *next;                               // 0x00
    short priority;                              // 0x04
    signed char flipFlag;                        // 0x06
    ccDrawPacketCtrl packetCtrl;                 // 0x08
    ccDLSort sort;                               // 0x28
    ccView *view;                                // 0x2c
    unsigned char viewFlag;                      // 0x30
    unsigned char page;                          // 0x31
    ccDrawPacket *dl;                            // 0x34
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccRasterNoize
{   // size 0x54
public:
    void SetNoize( int max );
    void SetYH( int l_y, int l_h );
    void MakePacket();
    void SetY( int l_y );
    void Init( ccLayer *l_layer );
    void SetTex( unsigned int fx, unsigned int fy );

    ccLayer *layer;                              // 0x00
    short y;                                     // 0x04
    short h;                                     // 0x06
    unsigned int color;                          // 0x08
    unsigned short tbp0;                         // 0x0c
    unsigned short tbw;                          // 0x0e
    unsigned short tpsm;                         // 0x10
    short ampli[32];                             // 0x12
};

class ccBufferSampling
{   // size 0x38
public:
    void MakePacket( ccLayer *layer );
    void SetShade( int blockSize, float zpos, unsigned int abgr );
    void Init();
    void SetShade( int _psm, int fx, int fy, int _tw, int _th, float zpos, unsigned int abgr );
    void SetReflex( float scale, float r, unsigned int abgr );
    ccBufferSampling();

    sceGsClamp clamp;                            // 0x00
    float z;                                     // 0x08
    float roll;                                  // 0x0c
    float sx;                                    // 0x10
    float sy;                                    // 0x14
    float cx;                                    // 0x18
    float cy;                                    // 0x1c
    float ox;                                    // 0x20
    float oy;                                    // 0x24
    unsigned int color;                          // 0x28
    unsigned char page;                          // 0x2c
    unsigned char blend;                         // 0x2d
    unsigned char texuse;                        // 0x2e
    short tbp;                                   // 0x30
    short tw;                                    // 0x32
    short th;                                    // 0x34
    short psm;                                   // 0x36
};

class ccBufferReverce
{   // size 0x1
public:
    ccBufferReverce();
    void Init();
    void MakePacket();

};
void *ccMakePacketDrawBuffTrans( unsigned int tbp0, unsigned int tbw, unsigned int tpsm, unsigned int texw, unsigned int texh, int *wpos, ccLayer *layer );

// invented name: one less reason to keep a layer hidden (retail takes the layer's address before the decrement and
// clamps through it)
static inline void DecFlipFlag( ccLayer *l )
{
    if ( --l->flipFlag < 0 )
    {
        l->flipFlag = 0;
    }
}

#endif // SYSLAYER_H

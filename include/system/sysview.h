// sysview.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSVIEW_H
#define SYSVIEW_H

#include "system/syslayer.h"
#include "system/system.h"

#include "sdk/sce.h"

class ccCam;
class ccView;

// applies a 4x4 matrix to a quadword vector with VU0 and stores the result converted to int (invented name:
// the engine's own macro isn't recorded). Retail's ccView::ApplyLayerScreenMatrix is `lqc2` of the vector and
// of the four matrix rows, `vmulax; vmadday; vmaddaz; vmaddw; vftoi0; sqc2`: no C spelling reaches VU0's
// registers. o, m and v are quadword-aligned addresses
// RULE-EXCEPTION: R18, an original asm helper: every instruction in it is a VU0 (COP2) one
// (AGENTS.md, R18 ruling)
#define ccVu0ApplyMatrixFtoI0( o, m, v ) \
    asm( "lqc2 $vf8, 0(%2) \n lqc2 $vf4, 0(%1) \n lqc2 $vf5, 16(%1) \n lqc2 $vf6, 32(%1) \n lqc2 $vf7, 48(%1) \n" \
         "vmulax.xyzw $ACC, $vf4, $vf8x \n vmadday.xyzw $ACC, $vf5, $vf8y \n vmaddaz.xyzw $ACC, $vf6, $vf8z \n" \
         "vmaddw.xyzw $vf9, $vf7, $vf8w \n vftoi0.xyzw $vf9, $vf9 \n sqc2 $vf9, 0(%0)" \
         : : "r"( o ), "r"( m ), "r"( v ) )

// invented name: the GS SCISSOR register's value, inclusive window edges (SetFrame's OR order is an inline
// function's; the same expression as a macro differs)
static inline unsigned long ccGsScissor( unsigned long x0, unsigned long x1, unsigned long y0, unsigned long y1 )
{
    return x0 | x1 << 16 | y0 << 32 | y1 << 48;
}

class ccView
{   // size 0x280
public:
    // inline in retail (ccLayer::Init, ~ccLayer and InitCCSys expand them)
    ccView();
    ~ccView();
    void ApplyLayerScreenMatrix( int *ivec, float *fvec );
    void GetWindowPos( int *pos );
    void SetView( ccCam const &cam, float (*mat)[4] );
    void GetScreenClip( float *pos );
    void GetScreenClip( int *pos );
    void SetLayerCenter( float _fcx, float _fcy );
    void SetAspect( float _ax, float _ay );
    void SetFrame( float x, float y, float w, float h, float cx, float cy, float ax, float ay );
    // invented name: everything a new view is set to; the constructor only
    // calls it (retail keeps the new view's address apart from the one the
    // members are stored through, as after such a call)
    void Init();
    // invented names: the nearest and the farthest w the view draws. ccEff::Draw loads each one ahead of the w it
    // compares it with, as a call returning it does; a plain member read loads after
    float GetClipMinW() { return bboxClipMin[3]; }
    float GetClipMaxW() { return bboxClipMax[3]; }
    static ccView *root;

    ccView *next;                                // 0x00
    sceVu0FMATRIX fview;                         // 0x10
    float world_view[4][4];                      // 0x50
    float view_screen[4][4];                     // 0x90
    float world_screen[4][4];                    // 0xd0
    float world_clip[4][4];                      // 0x110
    float clip_screen[4][4];                     // 0x150
    float layer_screen[4][4];                    // 0x190
    float bboxClipMin[4];                        // 0x1d0
    float bboxClipMax[4];                        // 0x1e0
    float clipMin[4];                            // 0x1f0
    float clipMax[4];                            // 0x200
    float viewVector[4];                         // 0x210
    sceGsScissor scissor;                        // 0x220
    float scx;                                   // 0x228
    float scy;                                   // 0x22c
    float ax;                                    // 0x230
    float ay;                                    // 0x234
    float cx;                                    // 0x238
    float cy;                                    // 0x23c
    float x;                                     // 0x240
    float y;                                     // 0x244
    float w;                                     // 0x248
    float h;                                     // 0x24c
    float zmin;                                  // 0x250
    float zmax;                                  // 0x254
    float viewRange;                             // 0x258
    float divZ;                                  // 0x25c
    float screenZ;                               // 0x260
    float nearClip;                              // 0x264
    float farClip;                               // 0x268
    float frot;                                  // 0x26c
    float fcx;                                   // 0x270
    float fcy;                                   // 0x274
};

// invented name: the depth range of a view and of its bounding-box clip
static inline void ccViewSetClipZ( ccView *view, float zn, float zf, float divz )
{
    view->bboxClipMin[3] = zn;
    view->clipMin[3] = zn;
    view->bboxClipMax[3] = zf;
    view->clipMax[3] = zf;
    view->divZ = divz;
}

inline ccView::ccView()
{
    Init();
}

inline void ccView::Init()
{
    ccVu0ClearVector( clipMin );
    ccVu0ClearVector( clipMax );
    clipMax[0] = clipMax[1] = 4095.0f;
    ccVu0ClearVector( bboxClipMin );
    ccVu0ClearVector( bboxClipMax );
    bboxClipMax[0] = bboxClipMax[1] = 4095.0f;
    ccViewSetClipZ( this, 32.0f, 1048576.0f, 1000.0f );
    ccViewSetClipZ( this, 8.0f, 1048576.0f, 1000.0f );
    frot = 0.0f;
    fcx = 0.0f;
    fcy = 0.0f;
    zmin = 1.0f;
    zmax = 268435456.0f;
    SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    next = ccView::root;
    ccView::root = this;
}

inline ccView::~ccView()
{
    ccView *now;
    ccView *old;

    if ( ccView::root )
    {
        old = 0;
        now = ccView::root;
        do
        {
            if ( this == now )
            {
                if ( old )
                {
                    old->next = now->next;
                }
                else
                {
                    ccView::root = now->next;
                }
                break;
            }
            old = now;
            now = now->next;
        } while ( now );
    }
}

inline void ccLayer::SetViewFrame( float x, float y, float w, float h )
{
    view->SetFrame( x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, 1.0f );
}

inline void ccLayer::SetViewFrameDesktop( float x, float y, float w, float h )
{
    view->SetFrame( x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, 6.0f / 7.0f );
}

#endif // SYSVIEW_H

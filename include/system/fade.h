// fade.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FADE_H
#define FADE_H

#include "system/font.h"
#include "sdk/sce.h"

struct ccScFadeTexDL;
class ccLayer;

class ccScFade
{   // size 0x98
public:
    void ContinueFade( int en, int t, int c1 );
    int EntryFlash2( int t0, int t1, int c0, float dx, float dy, float sx, float sy );
    void SendPacket();
    int EntryFlash3( int t0, int t1, int t2, int c0, float dx, float dy, float sx, float sy );
    int EntryFade( int t, int c0, int c1, float dx, float dy, float sx, float sy );
    void Init();
    ccScFade();
    void SetTag( ccScFadeTexDL *t );
    ~ccScFade();
    int EntryFlash( int t, int c0, float dx, float dy, float sx, float sy );
    void DeleteFade( int pn );
    int CheckFade( int pn );

    int flipFlag;                                // 0x00
    ccScFadeElement elm[4];                      // 0x04
    ccLayer *layer;                              // 0x94
    // invented name: the layer it draws on (retail loads the layer before the
    // fade)
    void SetLayer( ccLayer *l ) { layer = l; }
};

// invented names: the screen's size in the coordinates fades and views use.
// Typed constants, not #defines: retail loads them ahead of the literals
// beside them
static const float SCREEN_WIDTH = 512.0f;
static const float SCREEN_HEIGHT = 384.0f;

// invented name: a flash over a w by h area from the screen's corner
static inline void ccEntryScreenFlash( int t, int c0, float w, float h )
{
    scFadeDef->EntryFlash( t, c0, 0.0f, 0.0f, w, h );
}

// invented names: the screen fader's test and removal of a stage effect
// (retail loads the effect's number before the fader)
static inline int ccCheckFade( int pn )
{
    return scFadeDef->CheckFade( pn );
}

static inline void ccDeleteFade( int pn )
{
    scFadeDef->DeleteFade( pn );
}

// invented name: a three-stage flash over the whole screen
static inline int ccEntryScreenFlash3( int t0, int t1, int t2, int c0 )
{
    return scFadeDef->EntryFlash3( t0, t1, t2, c0, 0, 0, 512.0f, 384.0f );
}

struct ccScFadeZbufDL
{   // size 0x30
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsZbuf zbuf;                              // 0x20
    long zbufaddr;                               // 0x28
};

struct ccScFadeTexDL
{   // size 0x70
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsTest test;                              // 0x20
    long testaddr;                               // 0x28
    sceGsZbuf zbuf;                              // 0x30
    long zbufaddr;                               // 0x38
    sceGsAlpha alpha1;                           // 0x40
    long alpha1addr;                             // 0x48
    sceGsPabe pabe;                              // 0x50
    long pabeaddr;                               // 0x58
    sceGsFba fba1;                               // 0x60
    long fba1addr;                               // 0x68
};

#endif // FADE_H

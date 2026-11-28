// sysview.cpp -- view: window, screen clip and the view/projection matrices

#include "system/sysview.h"
#include "system/system.h"
#include "sdk/libvu0.h"
#include "system/syshelper.h"
#include <math.h>
#include "source/calc.h"

// stand-ins for declarations sdk/libvu0.h and math.h lack (shared headers belong to the orchestrator)
#ifdef NON_MATCHING
extern "C" {
void sceVu0RotMatrixX( sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx );
void sceVu0RotMatrixZ( sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz );
void sceVu0InversMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1 );
void sceVu0FTOI4Vector( sceVu0IVECTOR v0, sceVu0FVECTOR v1 );
float tanf( float x );
}
#endif

/*
================
ccView::GetWindowPos
================
*/
void ccView::GetWindowPos( int *pos )
{
    pos[0] = scissor.SCAX0 << 4;
    pos[1] = scissor.SCAY0 << 4;
    pos[2] = ( scissor.SCAX1 + 1 ) << 4;
    pos[3] = ( scissor.SCAY1 + 1 ) << 4;
}

/*
================
ccView::GetScreenClip
================
*/
void ccView::GetScreenClip( float *pos )
{
    pos[0] = bboxClipMin[0];
    pos[1] = bboxClipMin[1];
    pos[2] = bboxClipMax[0];
    pos[3] = bboxClipMax[1];
}

/*
================
ccView::GetScreenClip
================
*/
#ifdef NON_MATCHING // 00104a60 GetScreenClip__6ccViewFPi MATCH-PENDING: sceVu0 declaration missing from sdk/libvu0.h (stand-in extern in this unit)
void ccView::GetScreenClip( int *pos )
{
    sceVu0FVECTOR v;

    v[0] = bboxClipMin[0];
    v[1] = bboxClipMin[1];
    v[2] = bboxClipMax[0];
    v[3] = bboxClipMax[1];
    sceVu0FTOI4Vector( pos, v );
}
#endif

/*
================
ccView::SetAspect
================
*/
#ifdef NON_MATCHING // 00104e40 SetAspect__6ccViewFff MATCH-PENDING: sceVu0 declaration missing from sdk/libvu0.h (stand-in extern in this unit)
void ccView::SetAspect( float _ax, float _ay )
{
    struct S
    {
        float m0[4][4];
        float m1[4][4];
    };
    S *s;

    ax = _ax;
    ay = _ay;
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0UnitMatrix( s->m0 );
    if ( frot != 0.0f )
    {
        sceVu0RotMatrixZ( s->m0, s->m0, frot );
    }
    sceVu0UnitMatrix( s->m1 );
    s->m1[0][0] = (float)( ccSys->screenW << 4 ) * ax / 512.0f;
    s->m1[1][1] = (float)( ccSys->screenH << 4 ) * ay / 384.0f;
    s->m1[3][0] = (float)( ( ( 4096 - ccSys->screenW + scissor.SCAX0 * 2 ) << 4 ) + 1 ) / 2.0f
        + 16.0f * fcx * ccSys->screenW / 512.0f;
    s->m1[3][1] = (float)( ( ( 4096 - ccSys->screenH + scissor.SCAY0 * 2 ) << 4 ) + 1 ) / 2.0f
        + 16.0f * fcy * ccSys->screenH / 384.0f;
    sceVu0MulMatrix( layer_screen, s->m1, s->m0 );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccView::SetLayerCenter
================
*/
#ifdef NON_MATCHING // 00105080 SetLayerCenter__6ccViewFff MATCH-PENDING: sceVu0 declaration missing from sdk/libvu0.h (stand-in extern in this unit)
void ccView::SetLayerCenter( float _fcx, float _fcy )
{
    struct S
    {
        float m0[4][4];
        float m1[4][4];
    };
    S *s;

    fcx = _fcx;
    fcy = _fcy;
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0UnitMatrix( s->m0 );
    if ( frot != 0.0f )
    {
        sceVu0RotMatrixZ( s->m0, s->m0, frot );
    }
    sceVu0UnitMatrix( s->m1 );
    s->m1[0][0] = (float)( ccSys->screenW << 4 ) * ax / 512.0f;
    s->m1[1][1] = (float)( ccSys->screenH << 4 ) * ay / 384.0f;
    s->m1[3][0] = (float)( ( ( 4096 - ccSys->screenW + scissor.SCAX0 * 2 ) << 4 ) + 1 ) / 2.0f
        + 16.0f * fcx * ccSys->screenW / 512.0f;
    s->m1[3][1] = (float)( ( ( 4096 - ccSys->screenH + scissor.SCAY0 * 2 ) << 4 ) + 1 ) / 2.0f
        + 16.0f * fcy * ccSys->screenH / 384.0f;
    sceVu0MulMatrix( layer_screen, s->m1, s->m0 );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccView::SetFrame
================
*/
// MATCH-PENDING note: the 64-bit scissor build is byte-exact except one OR operand order and a2/a0 for ccSys
#ifdef NON_MATCHING // 00104ae0 SetFrame__6ccViewFffffffff
void ccView::SetFrame( float x, float y, float w, float h, float cx, float cy, float ax, float ay )
{
    float xs;
    float ys;

    this->cx = cx;
    this->cy = cy;
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
    xs = (float)ccSys->screenW / 512.0f;
    x *= xs;
    w *= xs;
    cx *= xs;
    ys = (float)ccSys->screenH / 384.0f;
    y *= ys;
    h *= ys;
    cy *= ys;
    *(unsigned long *)&scissor = (unsigned long)( 0.5f + x )
        | ( (unsigned long)( 0.5f + x + w ) - 1 ) << 16
        | (unsigned long)( 0.5f + y ) << 32
        | ( (unsigned long)( 0.5f + y + h ) - 1 ) << 48;
    x += 2048.0f - (float)( ccSys->screenW / 2 );
    y += 2048.0f - (float)( ccSys->screenH / 2 );
    scx = x + cx;
    scy = y + cy;
    bboxClipMin[0] = (float)(unsigned int)( 0.5f + x );
    bboxClipMin[1] = (float)(unsigned int)( 0.5f + y );
    bboxClipMax[0] = (float)(unsigned int)( 0.5f + ( x + w ) );
    bboxClipMax[1] = (float)(unsigned int)( 0.5f + ( y + h ) );
    SetAspect( ax, ay );
}
#endif

/*
================
ccView::SetView
================
*/
#ifdef NON_MATCHING // 001052c0 SetView__6ccViewFRC5ccCamPA4_f MATCH-PENDING: sceVu0 declaration missing from sdk/libvu0.h (stand-in extern in this unit); tanf missing from math.h
void ccView::SetView( ccCam const &cam, float (*mat)[4] )
{
    struct S
    {
        float m0[4][4];
        float m1[4][4];
        float m2[4][4];
    };
    S *s;
    float proj;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    if ( mat )
    {
        sceVu0MulMatrix( s->m0, mat, (float (*)[4])cam.matrix );
    }
    else
    {
        sceVu0CopyMatrix( s->m0, (float (*)[4])cam.matrix );
    }
    sceVu0CopyMatrix( world_view, s->m0 );
    sceVu0UnitMatrix( s->m1 );
    sceVu0RotMatrixX( s->m1, s->m1, -PI );
    sceVu0InversMatrix( s->m2, s->m0 );
    sceVu0MulMatrix( fview, s->m2, s->m1 );
    fview[3][0] = 0.0f;
    fview[3][1] = 0.0f;
    fview[3][2] = 0.0f;
    fview[3][3] = 1.0f;
    sceVu0ApplyMatrix( viewVector, s->m2, lightVector );
    proj = tanf( cam.viewRange * 0.017453292f / 2.0f );
    proj = 2.0f * proj;
    proj = (float)ccSys->screenW / proj;
    screenZ = proj;
    ccSetViewScreenClipMatrix( s->m1, s->m2, clip_screen, proj, ax, ay * ccSys->screenAspect, scx, scy,
        zmin, zmax, bboxClipMin[3], bboxClipMax[3] );
    sceVu0CopyMatrix( view_screen, s->m1 );
    sceVu0MulMatrix( world_clip, s->m2, s->m0 );
    sceVu0MulMatrix( world_screen, s->m1, s->m0 );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccView::ApplyLayerScreenMatrix
================
*/
// open: retail is a hand-written VU0 asm sequence (lqc2/vmulax.../sqc2), no C spelling found
#ifdef NON_MATCHING // 00104aa0 ApplyLayerScreenMatrix__6ccViewFPiPf
void ccView::ApplyLayerScreenMatrix( int *ivec, float *fvec )
{
    // TODO
}
#endif

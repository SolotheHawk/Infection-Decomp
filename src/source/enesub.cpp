// enesub.cpp -- TODO: one-line purpose

#include "source/enesub.h"
#include "math.h"
#include "source/enemy.h"
#include "sdk/libvu0.h"
#include "system/system.h"
#include <stdlib.h>
#include "system/syslayer.h"
#include "system/sysdrawenv.h"
#include "system/libcc3d.h"
#include "source/player.h"
#include "source/camera.h"
#include "source/calc.h"
#include "system/libccs2.h"
#include "source/effect.h"
#include "source/hit.h"
#include "system/libhit.h"
#include "source/world_man.h"
#include "system/sysview.h"
#include "source/entctrl.h"
#include "source/skill.h"
#include "system/libccs.h"

// a weapon trail's colour for each attribute: packed RGBA, and packed HSV
static unsigned int attrRgbTable[8] = { 0x80ffffff, 0x80ffff00, 0x800080ff, 0x80ff0000,
                                        0x800000ff, 0x8000ff00, 0x8000ffff, 0x80ff00ff };
static unsigned int attrHsvTable[8] = { 0x0080ffff, 0x0080ffff, 0x001cffff, 0x0098ffff,
                                        0x0008ffff, 0x0055ffff, 0x002affff, 0x00d5ffff };

// GIF/DMA header templates, copied into each primitive packet
static unsigned long cczGsPrimPoly[2] = { 0x4026400000008000, 0x5151 };
static unsigned long cczGsPrimLine[2] = { 0x4024c00000008000, 0x5151 };
static unsigned long cczEffGSprim[10] = { 0x1000000000000003, 0x0e, 0x73001, 0x47, 0x100000000, 0x4e, 0x44, 0x42, 0, 0 };

// the gimmick box's radiate parameters (ccPrimRadInfo: type 4, 16 parts, the rest zero)
static ccPrimRadInfo boxRadInfo[1] = { { 4, 16, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0 } };
// the weapon's radiate parameters (type 5, 8 parts, the rest zero)
static ccPrimRadInfo wpRadInfo[1] = { { 5, 8, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0 } };

/*
================
hsv2rgb
================
*/
unsigned int hsv2rgb( unsigned int col )
{
    int ivec[4];
    float fvec[4];
    float p1;
    float p2;
    float p3;
    float h;
    float s;
    float v;
    unsigned int dcol;
    float f;
    float i;

    ivec[0] = col & 0xff;
    ivec[1] = ( col >> 8 ) & 0xff;
    ivec[2] = ( col >> 16 ) & 0xff;
    ivec[3] = 0;
    sceVu0ITOF0Vector( fvec, ivec );
    sceVu0ScaleVector( fvec, fvec, 1.0f / 255.0f );
    h = fvec[2];
    s = fvec[1];
    v = fvec[0];
    h *= 6.0f;
    f = modff( h, &i );
    p1 = v * ( 1.0f - s );
    p2 = v * ( 1.0f - s * f );
    p3 = v * ( 1.0f - s * ( 1.0f - f ) );
    switch ( (int)i )
    {
    case 0:
        fvec[0] = v;
        fvec[1] = p3;
        fvec[2] = p1;
        break;
    case 1:
        fvec[0] = p2;
        fvec[1] = v;
        fvec[2] = p1;
        break;
    case 2:
        fvec[0] = p1;
        fvec[1] = v;
        fvec[2] = p3;
        break;
    case 3:
        fvec[0] = p1;
        fvec[1] = p2;
        fvec[2] = v;
        break;
    case 4:
        fvec[0] = p3;
        fvec[1] = p1;
        fvec[2] = v;
        break;
    case 5:
        fvec[0] = v;
        fvec[1] = p1;
        fvec[2] = p2;
        break;
    }
    sceVu0ScaleVector( fvec, fvec, 255.0f );
    sceVu0FTOI0Vector( ivec, fvec );
    dcol = ivec[0] | ( ivec[1] << 8 ) | ( ivec[2] << 16 );
    return dcol;
}


/*
================
ccFractionalRgba
================
*/
#ifdef NON_MATCHING // 00437dd0 ccFractionalRgba__FUiUif OPEN: 5 of 185 words, register/schedule: a1 is in $a2 in retail, $a0 here
unsigned int ccFractionalRgba( unsigned int c0, unsigned int c1, float per )
{
    int r0;
    int g0;
    int b0;
    int a0;
    int r1;
    int g1;
    int b1;
    int a1;
    int r;
    int g;
    int b;
    int a;
    float af;
    unsigned int ret;

    r0 = c0 & 0xff;
    g0 = ( c0 >> 8 ) & 0xff;
    b0 = ( c0 >> 16 ) & 0xff;
    a0 = ( c0 >> 24 ) & 0xff;
    r1 = c1 & 0xff;
    g1 = ( c1 >> 8 ) & 0xff;
    b1 = ( c1 >> 16 ) & 0xff;
    a1 = ( c1 >> 24 ) & 0xff;

    if ( a0 < a1 )
    {
        af = a1 - a0;
        af *= per;
        af += a0;
        a = (int)af;
    }
    else
    {
        af = a0 - a1;
        af *= per;
        af += a1;
        a = (int)af;
    }
    if ( a < 0 )
    {
        a = 0;
    }
    if ( a > 255 )
    {
        a = 255;
    }

    if ( r0 < r1 )
    {
        af = r1 - r0;
        af *= per;
        af += r0;
        r = (int)af;
    }
    else
    {
        af = r0 - r1;
        af *= per;
        af += r1;
        r = (int)af;
    }
    if ( r < 0 )
    {
        r = 0;
    }
    if ( r > 255 )
    {
        r = 255;
    }

    if ( g0 < g1 )
    {
        af = g1 - g0;
        af *= per;
        af += g0;
        g = (int)af;
    }
    else
    {
        af = g0 - g1;
        af *= per;
        af += g1;
        g = (int)af;
    }
    // quirk: the original clamps r here, so g is used unclamped
    if ( g < 0 )
    {
        r = 0;
    }
    if ( g > 255 )
    {
        r = 255;
    }

    if ( b0 < b1 )
    {
        af = b1 - b0;
        af *= per;
        af += b0;
        b = (int)af;
    }
    else
    {
        af = b0 - b1;
        af *= per;
        af += b1;
        b = (int)af;
    }
    // quirk: the original clamps r here, so b is used unclamped
    if ( b < 0 )
    {
        r = 0;
    }
    if ( b > 255 )
    {
        r = 255;
    }

    ret = r | ( ( g << 8 ) | ( ( a << 24 ) | ( b << 16 ) ) );
    return ret;
}
#endif

/*
================
ccFractionalHsv
================
*/
unsigned int ccFractionalHsv( unsigned int c0, float per0, float per1 )
{
    int h;
    int s;
    int v;
    int a;
    float af;
    unsigned int hsv;
    unsigned int col;

    v = c0 & 0xff;
    s = ( c0 >> 8 ) & 0xff;
    h = ( c0 >> 16 ) & 0xff;
    a = ( c0 >> 24 ) & 0xff;

    af = s;
    af *= 1.4f - per0;
    s = (int)af;
    if ( s < 0 )
    {
        s = 0;
    }
    if ( s > 255 )
    {
        s = 255;
    }

    af = a;
    af *= per1;
    a = (int)af;
    if ( a < 0 )
    {
        a = 0;
    }
    if ( a > 255 )
    {
        a = 255;
    }

    hsv = v | ( ( h << 16 ) | ( s << 8 ) );
    col = hsv2rgb( hsv );
    return ( a << 24 ) | col;
}

/*
================
eneSplineB
================
*/
void eneSplineB( float *dp, float *p0, float *p1, float *p2, float *p3, float t )
{
    float b0;
    float b1;
    float b2;
    float b3;
    float T;

    T = 1.0f - t;
    b0 = T * T * T;
    b1 = t * ( 3.0f * T * T );
    b2 = t * ( 3.0f * T * t );
    b3 = t * t * t;
    dp[0] = p0[0] * b0 + p1[0] * b1 + p2[0] * b2 + p3[0] * b3;
    dp[1] = p0[1] * b0 + p1[1] * b1 + p2[1] * b2 + p3[1] * b3;
    dp[2] = p0[2] * b0 + p1[2] * b1 + p2[2] * b2 + p3[2] * b3;
    dp[3] = 1.0f;
}

/*
================
eneSplineH
================
*/
void eneSplineH( float *dp, float *p0, float *p1, float *p2, float *p3, float t, float alpha )
{
    float t2;
    float t3;
    float m0[4];
    float m1[4];
    float b0[4];
    float b1[4];
    float b2[4];
    float b3[4];
    float lf;

    t2 = t * t;
    t3 = t2 * t;
    lf = ( 1.0f - alpha ) / 2.0f;

    sceVu0SubVector( b0, p1, p0 );
    sceVu0AddVector( b0, b0, p2 );
    sceVu0SubVector( m0, b0, p1 );
    m0[0] *= lf;
    m0[1] *= lf;
    m0[2] *= lf;

    sceVu0SubVector( b0, p2, p1 );
    sceVu0AddVector( b0, b0, p3 );
    sceVu0SubVector( m1, b0, p2 );
    m1[0] *= lf;
    m1[1] *= lf;
    m1[2] *= lf;

    lf = 2.0f * t3 - 3.0f * t2 + 1.0f;
    sceVu0CopyVector( b0, p1 );
    b0[0] *= lf;
    b0[1] *= lf;
    b0[2] *= lf;

    lf = t + ( t3 - 2.0f * t2 );
    sceVu0CopyVector( b1, m0 );
    b1[0] *= lf;
    b1[1] *= lf;
    b1[2] *= lf;

    lf = t3 - t2;
    sceVu0CopyVector( b2, m1 );
    b2[0] *= lf;
    b2[1] *= lf;
    b2[2] *= lf;

    lf = -2.0f * t3 + 3.0f * t2;
    sceVu0CopyVector( b3, p2 );
    b3[0] *= lf;
    b3[1] *= lf;
    b3[2] *= lf;

    sceVu0AddVector( dp, b0, b1 );
    sceVu0AddVector( dp, dp, b2 );
    sceVu0AddVector( dp, dp, b3 );
    dp[3] = 1.0f;
}

/*
================
ccPrimPacket::makePacket
================
*/
void ccPrimPacket::makePacket( cczQW v1, cczQW c1, cczQW v2, cczQW c2, int k )
{
    struct S
    {
        cczQW v1;
        cczQW v2;
        cczQW c1;
        cczQW c2;
    };
    cczEffDlVert *dlvt;
    cczEffDl *dl;
    unsigned int kick;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->v1.fv, v1.fv );
    sceVu0CopyVector( s->v2.fv, v2.fv );
    sceVu0CopyVector( s->c1.fv, c1.fv );
    sceVu0CopyVector( s->c2.fv, c2.fv );
    sortZ += (float)s->v1.ui32[2];
    sortZ += (float)s->v2.ui32[2];
    if ( s->v1.i32[2] < 0 || s->v2.i32[2] < 0 )
    {
        k = 0;
    }
    if ( ( abs( s->v1.i32[0] - 0x8000 ) > 0x1600 && abs( s->v2.i32[0] - 0x8000 ) > 0x1600 )
        || ( abs( s->v1.i32[1] - 0x8000 ) > 0x1200 && abs( s->v2.i32[1] - 0x8000 ) > 0x1200 ) )
    {
        k = 0;
    }
    // XYZ2 bit 15 set: the vertex is queued without drawing, so a strip breaks here
    switch ( k )
    {
    case 0:
        kick = 0x8000;
        break;
    case 1:
        kick = 0;
        break;
    }
    dl = (cczEffDl *)( (char *)packetTop + packetSize * flip * 0x10 );
    dlvt = dl->vert[packetNum];
    dlvt[0].rgbaq = s->c1;
    dlvt[0].xyz2.ui32[0] = s->v1.ui32[0];
    dlvt[0].xyz2.ui32[1] = s->v1.ui32[1];
    dlvt[0].xyz2.ui32[2] = s->v1.ui32[2];
    dlvt[0].xyz2.ui32[3] = kick;
    dlvt = dl->vert[packetNum];
    dlvt[1].rgbaq = s->c2;
    dlvt[1].xyz2.ui32[0] = s->v2.ui32[0];
    dlvt[1].xyz2.ui32[1] = s->v2.ui32[1];
    dlvt[1].xyz2.ui32[2] = s->v2.ui32[2];
    dlvt[1].xyz2.ui32[3] = kick;
    packetNum++;
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccPrimPacket::sendPacket
================
*/
void ccPrimPacket::sendPacket( int sw )
{
    cczQW *pack;
    unsigned int qwc;

    if ( packetNum >= 2 )
    {
        pack = (cczQW *)( (char *)packetTop + packetSize * flip * 0x10 );
        qwc = ( ( (unsigned int)( packetNum * 4 + 6 ) ) * 16 + 15 ) >> 4;
        pack[0].ul128 = 0;
        // DMA tag "next" (id 2) over the qwc - 1 quadwords that follow, then the VIF codes FLUSH and DIRECT
        pack[0].ul64[0] = (unsigned int)( qwc + 0x1fffffff );
        pack[0].ui32[2] = 0x11000000;
        pack[0].ui32[3] = ( packetNum * 4 + 5 ) | 0x50000000;
        pack[1].ul64[0] = cczEffGSprim[0];
        pack[1].ul64[1] = cczEffGSprim[1];
        pack[2].ul64[0] = cczEffGSprim[2];
        pack[2].ul64[1] = cczEffGSprim[3];
        cczEffGSprim[4] = ccSys->zbuf_1;
        pack[3].ul64[0] = cczEffGSprim[4];
        pack[3].ul64[1] = cczEffGSprim[5];
        pack[4].ul64[0] = cczEffGSprim[6];
        pack[4].ul64[1] = cczEffGSprim[7];
        switch ( sw )
        {
        case 0:
            pack[5].ul64[0] = cczGsPrimPoly[0];
            pack[5].ul64[1] = cczGsPrimPoly[1];
            break;
        case 1:
            pack[5].ul64[0] = cczGsPrimLine[0];
            pack[5].ul64[1] = cczGsPrimLine[1];
            break;
        }
        pack[5].ui32[0] |= packetNum;
        sortZ /= 2.0f * packetNum;
        ccLayer::AddActive( sortZ, (_sceDmaTag *)pack, (_sceDmaTag *)pack );
    }
}

/*
================
ccPrimPart::setAlphaPart
================
*/
#ifdef NON_MATCHING // 004389c0 setAlphaPart__10ccPrimPartFf OPEN: 7 of 61 words, register/schedule: ai is in $a2 in retail, $a0 here
void ccPrimPart::setAlphaPart( float rate )
{
    ccPrimVert *lv;
    int ai;
    float af;
    int i;

    for ( i = 0; i < 4; i++ )
    {
        lv = &vert[i];
        if ( i & 1 )
        {
            ai = col1 >> 24;
        }
        else
        {
            ai = col0 >> 24;
        }
        af = ai;
        af *= rate;
        ai = (int)af;
        if ( ai > 255 )
        {
            ai = 255;
        }
        if ( ai < 0 )
        {
            ai = 0;
        }
        lv->color &= 0xffffff;
        lv->color |= ai << 24;
    }
}
#endif

/*
================
ccPrimRadiate::ccPrimRadiate
================
*/
ccPrimRadiate::ccPrimRadiate( ccPrimRadInfo *inf, ccChar *chr )
{
    user = 0;
    info = 0;
    part = 0;
    partC = 0;
    lgt = 0;
    user = chr;
    info = inf;
    init();
    part = new ccPrimPart[info->pnum];
    if ( inf->type & 0x10 )
    {
        partC = new ccPrimPart[info->pnum];
    }
    lgt = new ccOmniLight;
    init();
}

/*
================
ccPrimRadiate::~ccPrimRadiate
================
*/
ccPrimRadiate::~ccPrimRadiate()
{
    user = 0;
    info = 0;
    if ( part )
    {
        delete[] part;
    }
    if ( partC )
    {
        delete[] partC;
    }
    if ( lgt )
    {
        delLight();
        delete lgt;
    }
}

/*
================
ccPrimRadiate::init
================
*/
void ccPrimRadiate::init()
{
    ccVu0ClearVector( pos );
    *(u_long128 *)rot = 0;
    type = info->type;
    pnum = info->pnum;
    center = info->center;
    angle = 6.2831855f / pnum;
    bank = 0.0f;
    scale = 1.0f;
    lscale = 1.0f;
    alpha = 1.0f;
    width = info->width;
    length = info->length;
    fzoom = info->fzoom;
    dpLength = 0.0f;
    dpBank = 0.0f;
    setColorRadiate( info->col0, info->col1 );
    radFlag = 0;
    lgtFlag = 0;
    actCnt = 0;
    actNum = 0;
    life = 0;
    param[3] = 0.0f;
    param[2] = 0.0f;
    param[1] = 0.0f;
    param[0] = 0.0f;
}

/*
================
ccPrimRadiate::setColorRadiate
================
*/
#ifdef NON_MATCHING // 00438e30 setColorRadiate__13ccPrimRadiateFUiUi OPEN: 4 of 279 words, register/schedule: only the float-load order of the uninitialized byte; exact with the set 5 in config/uninit.tsv
void ccPrimRadiate::setColorRadiate( unsigned int col0, unsigned int col1 )
{
    ccPrimPart *lc;
    int i;
    unsigned int col2;
    float lrate;

    if ( type & 0x10 )
    {
        if ( type & 0x20 )
        {
            if ( partC )
            {
                for ( i = 0; i < pnum; i++ )
                {
                    lc = &partC[i];
                    lc->setColorPart( col0, col0 );
                }
            }
            if ( part )
            {
                for ( i = 0; i < pnum; i++ )
                {
                    lc = &part[i];
                    lc->setColorPart( col0, col1 );
                }
            }
        }
        else
        {
            if ( center && length )
            {
                lrate = center / ( center + length );
                col2 = ccFractionalRgba( col0, col1, lrate );
            }
            else
            {
                col2 = 0;
            }
            if ( partC )
            {
                for ( i = 0; i < pnum; i++ )
                {
                    lc = &partC[i];
                    lc->setColorPart( col0, col2 );
                }
            }
            if ( part )
            {
                for ( i = 0; i < pnum; i++ )
                {
                    lc = &part[i];
                    lc->setColorPart( col2, col1 );
                }
            }
        }
    }
    else
    {
        if ( part )
        {
            for ( i = 0; i < pnum; i++ )
            {
                lc = &part[i];
                lc->setColorPart( col0, col1 );
            }
        }
    }
    if ( lgt )
    {
        lgt->farDownStart = 0.0f;
        lgt->SetFarDownEnd( 1000.0f );
        lgt->SetColor( col0 & 0xffffff, 1.0f );
    }
}
#endif

/*
================
ccPrimRadiate::setLight
================
*/
void ccPrimRadiate::setLight( float *lp )
{
    ccTransPosFW2LW( lp, lp );
    lgt->SetTransMatrix( lp );
    ccAddLight( lgt );
    lgtFlag = 1;
}

/*
================
ccPrimRadiate::delLight
================
*/
void ccPrimRadiate::delLight()
{
    if ( lgtFlag )
    {
        ccDelLight( lgt );
        lgtFlag = 0;
    }
}

/*
================
ccPrimRadiate::create
================
*/
void ccPrimRadiate::create()
{
    struct S
    {
        sceVu0FVECTOR rot;
        sceVu0FVECTOR vec;
        sceVu0FMATRIX mat0;
    };
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->rot, rot );
    if ( type & 1 )
    {
        if ( checkCameraType() == 1 )
        {
            cameraGetRot2( s->vec, camID );
        }
        else
        {
            cameraGetRot( s->vec, camID );
        }
        s->rot[1] = -s->vec[0];
        ccPiLimit( &s->rot[1] );
        s->rot[2] = s->vec[2] + 1.5707964f;
        ccPiLimit( &s->rot[2] );
        s->rot[3] = 0.0f;
    }
    sceVu0UnitMatrix( s->mat0 );
    sceVu0RotMatrixX( s->mat0, s->mat0, s->rot[0] );
    sceVu0RotMatrixY( s->mat0, s->mat0, s->rot[1] );
    sceVu0RotMatrixZ( s->mat0, s->mat0, s->rot[2] );
    if ( part )
    {
        if ( type & 4 )
        {
            createPlate( s->mat0 );
        }
        else if ( type & 8 )
        {
            createRing( s->mat0 );
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccPrimRadiate::createPlate
================
*/
void ccPrimRadiate::createPlate( float (*mat0)[4] )
{
    ccPrimPart *lc;
    float vec[4];
    float mat1[4][4];
    float bmat0[4][4];
    float bmat[4][4];
    float ang;
    float yoffs;
    float zoffs;
    float coffs;
    float fz;
    int i;

    yoffs = width / 2.0f * scale;
    zoffs = scale * ( length * lscale );
    coffs = center * scale;
    fz = fzoom;
    sceVu0UnitMatrix( bmat0 );
    sceVu0RotMatrixY( bmat0, bmat0, bank );
    for ( i = 0; i < pnum; i++ )
    {
        if ( dpLength )
        {
            zoffs = scale * ( lscale * ( length + ccRandF( length * dpLength ) ) );
        }
        sceVu0CopyMatrix( bmat, bmat0 );
        if ( dpBank )
        {
            sceVu0RotMatrixY( bmat, bmat, ccRandF( bank * dpBank ) );
        }
        lc = &part[i];
        sceVu0UnitMatrix( mat1 );
        ang = angle * (float)i;
        ccPiLimit( &ang );
        sceVu0RotMatrixX( mat1, mat1, ang );
        sceVu0MulMatrix( mat1, mat0, mat1 );
        sceVu0CopyVector( mat1[3], pos );
        ccVu0ClearVector( vec );
        vec[1] = -yoffs;
        vec[2] = coffs;
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[0].pos, vec );
        ccVu0ClearVector( vec );
        vec[1] = -yoffs * fz;
        vec[2] = coffs + zoffs;
        if ( !( type & 1 ) )
        {
            sceVu0ApplyMatrix( vec, bmat, vec );
        }
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[1].pos, vec );
        ccVu0ClearVector( vec );
        vec[1] = yoffs;
        vec[2] = coffs;
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[2].pos, vec );
        ccVu0ClearVector( vec );
        vec[1] = yoffs * fz;
        vec[2] = coffs + zoffs;
        if ( !( type & 1 ) )
        {
            sceVu0ApplyMatrix( vec, bmat, vec );
        }
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[3].pos, vec );
        lc->setAlphaPart( alpha );
        if ( partC != 0 )
        {
            lc = &partC[i];
            sceVu0UnitMatrix( mat1 );
            ang = angle * (float)i;
            ccPiLimit( &ang );
            sceVu0RotMatrixX( mat1, mat1, ang );
            sceVu0MulMatrix( mat1, mat0, mat1 );
            sceVu0CopyVector( mat1[3], pos );
            ccVu0ClearVector( vec );
            if ( !( type & 1 ) )
            {
                vec[1] = -yoffs;
                vec[2] = coffs;
                sceVu0ApplyMatrix( vec, bmat, vec );
                vec[0] = -vec[0];
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
            }
            sceVu0ApplyMatrix( vec, mat1, vec );
            sceVu0CopyVector( lc->vert[0].pos, vec );
            ccVu0ClearVector( vec );
            vec[1] = -yoffs;
            vec[2] = coffs;
            sceVu0ApplyMatrix( vec, mat1, vec );
            sceVu0CopyVector( lc->vert[1].pos, vec );
            sceVu0UnitMatrix( mat1 );
            ang = angle * (float)( i + 1 );
            ccPiLimit( &ang );
            sceVu0RotMatrixX( mat1, mat1, ang );
            sceVu0MulMatrix( mat1, mat0, mat1 );
            sceVu0CopyVector( mat1[3], pos );
            ccVu0ClearVector( vec );
            if ( !( type & 1 ) )
            {
                vec[1] = yoffs;
                vec[2] = coffs;
                sceVu0ApplyMatrix( vec, bmat, vec );
                vec[0] = -vec[0];
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
            }
            sceVu0ApplyMatrix( vec, mat1, vec );
            sceVu0CopyVector( lc->vert[2].pos, vec );
            ccVu0ClearVector( vec );
            vec[1] = yoffs;
            vec[2] = coffs;
            sceVu0ApplyMatrix( vec, mat1, vec );
            sceVu0CopyVector( lc->vert[3].pos, vec );
            lc->setAlphaPart( alpha );
        }
    }
}

/*
================
ccPrimRadiate::createRing
================
*/
void ccPrimRadiate::createRing( float (*mat0)[4] )
{
    ccPrimPart *lc;
    float vec[4];
    float mat1[4][4];
    float bmat[4][4];
    float bmat0[4][4];
    float ang;
    float zoffs;
    float coffs;
    int i;

    zoffs = scale * ( length * lscale );
    coffs = center * scale;
    sceVu0UnitMatrix( bmat0 );
    sceVu0RotMatrixY( bmat0, bmat0, bank );
    for ( i = 0; i < pnum; i++ )
    {
        if ( dpLength )
        {
            zoffs = lscale * ( length + ccRandF( length * dpLength ) );
        }
        sceVu0CopyMatrix( bmat, bmat0 );
        if ( dpBank )
        {
            sceVu0RotMatrixY( bmat, bmat, ccRandF( bank * dpBank ) );
        }
        lc = &part[i];
        sceVu0UnitMatrix( mat1 );
        ang = angle * (float)i;
        ccPiLimit( &ang );
        sceVu0RotMatrixX( mat1, mat1, ang );
        sceVu0MulMatrix( mat1, mat0, mat1 );
        sceVu0CopyVector( mat1[3], pos );
        ccVu0ClearVector( vec );
        vec[1] = 0.0f;
        vec[2] = coffs;
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[0].pos, vec );
        ccVu0ClearVector( vec );
        vec[1] = 0.0f;
        vec[2] = coffs + zoffs;
        if ( !( type & 1 ) )
        {
            sceVu0ApplyMatrix( vec, bmat, vec );
        }
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[1].pos, vec );
        sceVu0UnitMatrix( mat1 );
        ang = angle * (float)( i + 1 );
        ccPiLimit( &ang );
        sceVu0RotMatrixX( mat1, mat1, ang );
        sceVu0MulMatrix( mat1, mat0, mat1 );
        sceVu0CopyVector( mat1[3], pos );
        ccVu0ClearVector( vec );
        vec[1] = 0.0f;
        vec[2] = coffs;
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[2].pos, vec );
        ccVu0ClearVector( vec );
        vec[1] = 0.0f;
        vec[2] = coffs + zoffs;
        if ( !( type & 1 ) )
        {
            sceVu0ApplyMatrix( vec, bmat, vec );
        }
        sceVu0ApplyMatrix( vec, mat1, vec );
        sceVu0CopyVector( lc->vert[3].pos, vec );
        lc->setAlphaPart( alpha );
    }
}

/*
================
ccIsSet
================
*/
// invented name: whether a work buffer was handed out. beginPacket needs this int result behind its own
// unsigned char one: retail tests it through a movn and then masks it to a byte
static inline int ccIsSet( void *p )
{
    if ( p == 0 )
    {
        return 0;
    }
    return 1;
}

/*
================
ccPrimPacket::beginPacket
================
*/
inline unsigned char ccPrimPacket::beginPacket( int pnum )
{
    packetNum = 0;
    sortZ = 0.0f;
    flip = ( flip + 1 ) & 1;
    packetSize = pnum * 4 + 6;
    packetTop = (cczQW *)worldman->effLayer->packetCtrl.GetWork( packetSize << 5 );
    return ccIsSet( packetTop );
}

/*
================
ccColorToQW
================
*/
// invented name: spreads a packed colour over the four words of a quadword (retail builds it with two
// 64-bit stores into a stack temporary, then copies the quadword)
static inline void ccColorToQW( cczQW &dst, unsigned int col )
{
    cczQW q;
    unsigned long c = col;

    q.ul64[0] = ( c & 0xff ) | ( ( c & 0xff00 ) << 24 );
    q.ul64[1] = ( ( c & 0xff0000 ) >> 16 ) | ( ( c & 0xff000000 ) << 8 );
    dst = q;
}

/*
================
ccPrimRadiate::disp
================
*/
void ccPrimRadiate::disp( ccPrimPart *ptop )
{
    struct S
    {
        cczQW v1;
        cczQW v2;
        cczQW v3;
        cczQW v4;
        cczQW c1;
        cczQW c2;
        cczQW c3;
        cczQW c4;
        float tp[4];
    };
    ccPrimPart *lc;
    ccPrimVert *lv;
    int i;
    S *s;

    if ( packet.beginPacket( pnum * 2 ) )
    {
        worldman->SetActiveLayer( 6 );
        s = (S *)ccSys->spadAdrs;
        ccSys->spadAdrs = (unsigned int)( s + 1 );
        for ( i = 0; i < pnum; i++ )
        {
            lc = &ptop[i];
            lv = &lc->vert[0];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v1.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            ccColorToQW( s->c1, lv->color );
            lv = &lc->vert[1];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v2.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            ccColorToQW( s->c2, lv->color );
            lv = &lc->vert[2];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v3.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            ccColorToQW( s->c3, lv->color );
            lv = &lc->vert[3];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v4.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            ccColorToQW( s->c4, lv->color );
            packet.makePacket( s->v1, s->c1, s->v2, s->c2, 0 );
            packet.makePacket( s->v3, s->c3, s->v4, s->c4, 1 );
        }
        ccSys->spadAdrs = (unsigned int)s;
        packet.sendPacket( 0 );
        worldman->SetActiveLayer( 0 );
    }
}

/*
================
ccPrimRadiate::main
================
*/
void ccPrimRadiate::main()
{
    if ( radFlag )
    {
        ctrl();
        create();
        if ( part )
        {
            disp( part );
        }
        if ( partC )
        {
            disp( partC );
        }
    }
}

/*
================
ccCheckDustColor
================
*/
#ifdef NON_MATCHING // 0043a250 ccCheckDustColor__FP6ccChar OPEN: 27 of 85 words, control flow: retail's last colour test is beq to the 116 block followed by b to the 117 block; every condition spelled so far gives one bne
int ccCheckDustColor( ccChar *tp )
{
    float p[4];
    int ha;
    int c;

    sceVu0CopyVector( p, tp->pos );
    ccLandHitCheck( p, 0x20000000 );
    ha = checkHitResultAttlibute() & 0xf0f0f0;
    if ( ha != 0xb0c000 && ha != 0xc0d000 && ha != 0x60b0d0 && ha != 0x70c0e0 && ha != 0x8080f0
        && ( ha == 0x304050 || ha == 0x405060 || ha == 0x507080 || ha == 0x7090a0 || ha == 0x90b0c0
            || ha == 0xc0c0c0 || ha == 0xd0d0d0 || ha == 0xe0e0e0 || ha == 0x404040
            || ha == 0x505050 || ha == 0x606060 ) )
    {
        c = 116;
    }
    else
    {
        c = 117;
    }
    return c;
}
#endif

/*
================
ccEnemyEffDust
================
*/
void ccEnemyEffDust( float *lpos, int num, float scale )
{
    ccEnemyEffDust( lpos, num, scale, 30, 109 );
}

/*
================
ccSpadAlloc
================
*/
// invented name: takes a 16-byte-rounded block off the scratchpad stack (retail rounds the size at run time)
static inline void *ccSpadAlloc( unsigned int size )
{
    unsigned int top;

    size = ( size + 15 ) & ~15;
    top = ccSys->spadAdrs;
    ccSys->spadAdrs = top + size;
    return (void *)top;
}

/*
================
ccEnemyEffDust
================
*/
void ccEnemyEffDust( float *lpos, int num, float scale, int life, int ptcl )
{
    struct S
    {
        float pos[4];
        float spd[4];
        float mat[4][4];
    };
    int i;
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    for ( i = 0; i < num; i++ )
    {
        sceVu0UnitMatrix( s->mat );
        sceVu0RotMatrixZ( s->mat, s->mat, ccRandF( 3.1415927f ) );
        ccVu0ClearVector( s->pos );
        s->pos[0] = scale * 10.0f;
        sceVu0ApplyMatrix( s->pos, s->mat, s->pos );
        s->pos[0] += lpos[0];
        s->pos[1] += lpos[1];
        s->pos[2] += lpos[2];
        s->pos[3] = 1.0f;
        ccVu0ClearVector( s->spd );
        s->spd[0] = scale / 2.0f;
        sceVu0ApplyMatrix( s->spd, s->mat, s->spd );
        s->spd[2] += scale / 4.0f;
        effSmoke( s->pos, s->spd, scale, life, ptcl, 512, 32 );
    }
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccEnemyEffDustRing
================
*/
void ccEnemyEffDustRing( float *lpos, float scale, float radius, int div, int life, int ptcl )
{
    struct S
    {
        float pos[4];
        float spd[4];
        float mat[4][4];
    };
    int i;
    float lrad;
    S *s;

    if ( div < 4 )
    {
        ccEnemyEffDust( lpos, div, scale, life, ptcl );
        return;
    }
    s = (S *)ccSpadAlloc( sizeof( S ) );
    lrad = ccRandF( 3.1415927f );
    for ( i = 0; i < div; i++ )
    {
        sceVu0UnitMatrix( s->mat );
        sceVu0RotMatrixZ( s->mat, s->mat, lrad );
        ccVu0ClearVector( s->pos );
        s->pos[0] = radius;
        sceVu0ApplyMatrix( s->pos, s->mat, s->pos );
        s->pos[0] += lpos[0];
        s->pos[1] += lpos[1];
        s->pos[2] += lpos[2];
        s->pos[3] = 1.0f;
        ccVu0ClearVector( s->spd );
        s->spd[0] = scale;
        sceVu0ApplyMatrix( s->spd, s->mat, s->spd );
        s->spd[2] += scale / 4.0f;
        effSmoke( s->pos, s->spd, scale, life, ptcl, 512, 32 );
        lrad += 6.2831855f / (float)div;
        if ( lrad > 3.1415927f )
        {
            lrad -= 6.2831855f;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccEnemyEffDustRing
================
*/
void ccEnemyEffDustRing( ccChar *chr, float *opos, float scale, float radius, int div, int life, int ptcl )
{
    struct S
    {
        float pos[4];
        float spd[4];
        float mat[4][4];
    };
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->spd, chr->dirc );
    sceVu0UnitMatrix( s->mat );
    sceVu0RotMatrix( s->mat, s->mat, s->spd );
    sceVu0CopyVector( s->spd, opos );
    sceVu0ApplyMatrix( s->spd, s->mat, s->spd );
    sceVu0CopyVector( s->pos, chr->pos );
    ccTransPosFW2LW( s->pos, s->pos );
    sceVu0AddVector( s->pos, s->pos, s->spd );
    s->pos[3] = 1.0f;
    ccEnemyEffDustRing( s->pos, scale, radius, div, life, ptcl );
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccEnemyDustCtrl::ccEnemyDustCtrl
================
*/
ccEnemyDustCtrl::ccEnemyDustCtrl( int dn, ccEnemyDustInfo *di, ccEntryObj *op )
{
    ccEnemyDust *pre;
    int i;
    ccEnemyDust *lds;

    dsNum = 0;
    dsTop = 0;
    for ( i = 0; i < dn; i++ )
    {
        lds = new ccEnemyDust( di, op );
        if ( lds )
        {
            if ( i == 0 )
            {
                dsTop = lds;
            }
            else
            {
                pre->next = lds;
            }
            pre = lds;
            di++;
            dsNum++;
        }
    }
}

/*
================
ccEnemyDustCtrl::~ccEnemyDustCtrl
================
*/
ccEnemyDustCtrl::~ccEnemyDustCtrl()
{
    ccEnemyDust *lds;
    ccEnemyDust *ldsn;
    int i;

    i = 0;
    lds = dsTop;
    for ( ; i < dsNum; i++ )
    {
        if ( lds )
        {
            ldsn = lds->next;
            delete lds;
            lds = ldsn;
        }
    }
}

/*
================
ccEnemyDustCtrl::ctrl
================
*/
void ccEnemyDustCtrl::ctrl( ccEntryObj *lobj, int note )
{
    struct S
    {
        float pos[4];
        float spd[4];
        float mat[4][4];
    };
    ccEnemy *ene;
    ccEnemyDust *ldp;
    ccEnemyDustInfo *info;
    int i;
    short fn;
    short ft;
    S *s;

    ene = (ccEnemy *)lobj;
    if ( ene->dispSW )
    {
        i = 0;
        ldp = dsTop;
        for ( ; i < dsNum; i++ )
        {
            if ( ldp )
            {
                info = ldp->info;
                if ( info->anmNum == 2 || info->anmNum == 3 )
                {
                    if ( ene->anmNum != 2 && ene->anmNum != 3 )
                    {
                        goto next;
                    }
                }
                else if ( ene->anmNum != info->anmNum )
                {
                    goto next;
                }
                ft = ene->frameNum;
                if ( ft >= info->frame0 && ft <= info->frame1 )
                {
                    if ( info->blank == 0 )
                    {
                        if ( note == 0 )
                        {
                            goto next;
                        }
                    }
                    else if ( info->frame0 != info->frame1 )
                    {
                        fn = info->frame0 + info->blank * ( ( ft - info->frame0 ) / info->blank );
                        if ( fn == ldp->frameNum )
                        {
                            goto next;
                        }
                        ldp->frameNum = fn;
                    }
                    s = (S *)ccSys->spadAdrs;
                    ccSys->spadAdrs = (unsigned int)( s + 1 );
                    sceVu0CopyVector( s->spd, ene->dirc );
                    sceVu0UnitMatrix( s->mat );
                    sceVu0RotMatrix( s->mat, s->mat, s->spd );
                    sceVu0CopyVector( s->spd, info->opos );
                    sceVu0ApplyMatrix( s->spd, s->mat, s->spd );
                    sceVu0CopyVector( s->pos, ene->pos );
                    ccTransPosFW2LW( s->pos, s->pos );
                    sceVu0AddVector( s->pos, s->pos, s->spd );
                    s->pos[3] = 1.0f;
                    ccEnemyEffDustRing( s->pos, info->scale, info->radius, info->div, info->life, ene->eneSmoke );
                    ccSys->spadAdrs = (unsigned int)s;
                }
next:
                ldp = ldp->next;
            }
        }
    }
}

/*
================
ccPiLimit
================
*/
void ccPiLimit( float *rot )
{
    if ( *rot > 3.1415927f )
    {
        *rot -= 6.2831855f;
    }
    if ( *rot < -3.1415927f )
    {
        *rot += 6.2831855f;
    }
}

/*
================
ccPiLimit
================
*/
float ccPiLimit( float rot )
{
    if ( rot > 3.1415927f )
    {
        rot -= 6.2831855f;
    }
    if ( rot < -3.1415927f )
    {
        rot += 6.2831855f;
    }
    return rot;
}

/*
================
lwmat2lmat
================
*/
void lwmat2lmat( float (*lmat)[4], int type )
{
    float ltrans[4];
    float lrot[4];
    float umat[4][4];

    sceVu0CopyVector( ltrans, lmat[3] );
    switch ( type )
    {
    case 0:
        lrot[0] = 1.5707964f;
        lrot[1] = 1.5707964f;
        lrot[2] = 0.0f;
        lrot[3] = 1.0f;
        sceVu0UnitMatrix( umat );
        sceVu0RotMatrix( umat, umat, lrot );
        sceVu0MulMatrix( lmat, lmat, umat );
        break;
    case 1:
        break;
    }
}

/*
================
ccSetMat2Rot
================
*/
#ifdef NON_MATCHING // 0043ae90 ccSetMat2Rot__FPA4_fPf OPEN: 81 of 89 words, size/frame: retail leaves the scratch-pad size unfolded, as only a function holding volatile asm does; exact if the three quadword clears are asm volatile "sq $0, %0" (an ordinary instruction, which R18 does not allow)
void ccSetMat2Rot( float (*mat)[4], float *rot )
{
    struct S
    {
        sceVu0FMATRIX m;
        sceVu0FVECTOR t;
        float xd;
        float yd;
        float zd;
    };
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0CopyMatrix( s->m, mat );
    *(u_long128 *)s->t = 0;
    s->t[1] = 1.0f;
    s->t[2] = 1.0f;
    sceVu0ApplyMatrix( s->t, s->m, s->t );
    s->xd = atan2f( s->t[2], s->t[1] );
    sceVu0RotMatrixX( s->m, s->m, -s->xd );
    *(u_long128 *)s->t = 0;
    s->t[0] = 1.0f;
    sceVu0ApplyMatrix( s->t, s->m, s->t );
    s->yd = -atan2f( s->t[2], s->t[0] );
    sceVu0RotMatrixY( s->m, s->m, -s->yd );
    *(u_long128 *)s->t = 0;
    s->t[0] = 1.0f;
    sceVu0ApplyMatrix( s->t, s->m, s->t );
    s->zd = atan2f( s->t[1], s->t[0] );
    sceVu0RotMatrixZ( s->m, s->m, -s->zd );
    rot[0] = s->xd;
    rot[1] = s->yd;
    rot[2] = s->zd;
    rot[3] = 0.0f;
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
mov2rot
================
*/
#ifdef NON_MATCHING // 0043b000 mov2rot__FPfPfPf OPEN: 177 of 183 words, call set: exact with -inline auto,level=4 (retail inlines ccPiLimit( &yd ))
static void mov2rot( float *mov, float *rot, float * )
{
    float lmat[4][4];
    float lvec[4];
    float lrot[4];
    // the debug info records these six and nothing reads them
    float xx0 = 0.0f;
    float yy0 = 0.0f;
    float zz0 = 0.0f;
    float xx1 = 0.0f;
    float yy1 = 0.0f;
    float zz1 = 0.0f;
    float xx;
    float yy;
    float zz;
    float xd;
    float yd;
    float zd;

    ccVu0ClearVector( lrot );
    lrot[2] = 1.5707964f;
    sceVu0UnitMatrix( lmat );
    sceVu0RotMatrix( lmat, lmat, lrot );
    lvec[0] = mov[0];
    lvec[1] = mov[1];
    lvec[2] = mov[2];
    lvec[3] = 0.0f;
    sceVu0ApplyMatrix( lvec, lmat, lvec );
    xx = lvec[0];
    yy = lvec[1];
    zz = lvec[2];
    xd = 0.0f;
    yd = atan2f( xx, zz ) - 1.5707964f;
    ccPiLimit( &yd );

    *(u_long128 *)lrot = 0;
    lrot[1] = -yd;
    sceVu0UnitMatrix( lmat );
    sceVu0RotMatrix( lmat, lmat, lrot );
    lvec[0] = xx;
    lvec[1] = yy;
    lvec[2] = zz;
    lvec[3] = 0.0f;
    sceVu0ApplyMatrix( lvec, lmat, lvec );
    xx = lvec[0];
    yy = lvec[1];
    zz = lvec[2];
    zd = atan2f( yy, xx );

    *(u_long128 *)lrot = 0;
    lrot[2] = -zd;
    sceVu0UnitMatrix( lmat );
    sceVu0RotMatrix( lmat, lmat, lrot );
    lvec[0] = xx;
    lvec[1] = yy;
    lvec[2] = zz;
    lvec[3] = 0.0f;
    sceVu0ApplyMatrix( lvec, lmat, lvec );

    lrot[0] = yd;
    lrot[1] = -xd;
    lrot[2] = zd - 1.5707964f;
    ccPiLimit( &lrot[2] );
    xd = lrot[0];
    yd = lrot[1];
    zd = lrot[2];
    rot[0] = xd;
    rot[1] = yd;
    rot[2] = zd;
    rot[3] = 0.0f;
}
#endif

/*
================
ccEnemyBrPart::init
================
*/
#ifdef NON_MATCHING // 0043b2e0 init__13ccEnemyBrPartFPA4_fP14ccEnemyBrParam OPEN: 102 of 102 words, call set: exact with -inline auto,level=4 (retail inlines lwmat2lmat here)
void ccEnemyBrPart::init( float (*lmat)[4], ccEnemyBrParam *pa )
{
    float lpos[4];

    status = 1;
    actNum = 1;
    actCnt = 0;
    landFlag = 0;
    wallFlag = 0;
    effAnmPat = 0;
    bparam = pa;
    life = pa->life;
    velocity[0] = pa->param0[0];
    velocity[1] = pa->param0[1];
    velocity[2] = pa->param0[2];
    velocity[3] = 0.0f;
    eff->scaleX = eff->scaleY = pa->param0[3];
    transparency = 0.0f;
    eff->transparency = transparency;
    eff->rotate = 0.0f;
    ccVu0ClearVector( lpos );
    sceVu0CopyVector( lpos, lmat[3] );
    sceVu0CopyVector( eff->pos, lpos );
    lwmat2lmat( lmat, binfo->axis );
    lmat[3][2] = 0.0f;
    lmat[3][1] = 0.0f;
    lmat[3][0] = 0.0f;
    ccSetMat2Rot( lmat, mdirc );
}
#endif

/*
================
ccEnemyBrPart::anim
================
*/
void ccEnemyBrPart::anim()
{
    switch ( actNum )
    {
    case 1:
        // four counter steps per frame, spelled out as in retail's unrolled code
        effAnmPat++;
        effAnmPat++;
        effAnmPat++;
        effAnmPat++;
        if ( effAnmPat > 15 )
        {
            effAnmPat = 0;
        }
        eff->scaleX += bparam->param1[3];
        eff->scaleY += bparam->param1[3];
        ccSetDist( &transparency, 1.0f, 0.36f );
        eff->transparency = transparency;
        break;
    case 2:
        effAnmPat++;
        if ( effAnmPat > 31 )
        {
            effAnmPat = 31;
        }
        eff->scaleX += bparam->param2[3];
        eff->scaleY += bparam->param2[3];
        ccSetDist( &transparency, -0.5f, 0.02f );
        if ( transparency < 0.01f )
        {
            transparency = 0.0f;
        }
        eff->transparency = transparency;
        break;
    }
}

/*
================
ccEnemyBrPart::move
================
*/
#ifdef NON_MATCHING // 0043b620 move__13ccEnemyBrPartFv OPEN: 271 of 310 words, call set: exact with -inline auto,level=4 (without it mov2rot is inlined here)
void ccEnemyBrPart::move()
{
    struct S
    {
        float mat[4][4];
        float mov[4];
        float pos[4];
    };
    float hrw;
    float hrf;
    S *s;
    float lrad;
    float lrate;
    float lpp[4];

    s = (S *)ccSpadAlloc( sizeof( S ) );
    switch ( actNum )
    {
    case 1:
        if ( actCnt == 0 )
        {
            lrate = 1.5707964f * rate;
            lrate -= 0.7853982f;
            lrad = ccPiLimit( lrate );
            velocity[0] *= cosf( lrad );
        }
        velocity[0] += velocity[0] * bparam->param1[0];
        velocity[1] += velocity[1] * bparam->param1[1];
        velocity[2] += velocity[2] * bparam->param1[2];
        break;
    case 2:
        velocity[0] += bparam->param2[0] * actCnt;
        velocity[1] += bparam->param2[1] * actCnt;
        velocity[2] += bparam->param2[2] * actCnt;
        break;
    }
    if ( velocity[0] < 0.0f )
    {
        velocity[0] = 0.0f;
    }
    sceVu0UnitMatrix( s->mat );
    sceVu0RotMatrix( s->mat, s->mat, mdirc );
    sceVu0CopyVector( s->mov, velocity );
    sceVu0ApplyMatrix( s->mov, s->mat, s->mov );
    sceVu0AddVector( s->pos, eff->pos, s->mov );
    actCnt++;
    if ( !wallFlag )
    {
        hrw = ccHitCheckLM2( eff->pos, s->pos, 0x40000000 );
        if ( hrw == -1.0f )
        {
            wallFlag = 0;
        }
        else
        {
            wallFlag = 1;
            if ( actNum == 1 )
            {
                actNum = 2;
                actCnt = 0;
            }
            velocity[0] = 0.0f;
        }
    }
    hrf = ccLandHitCheck( s->pos, 0x20000002 );
    if ( hrf != s->pos[2] )
    {
        hrf += 15.0f * eff->scaleY;
    }
    if ( s->pos[2] < hrf )
    {
        landFlag = 1;
        if ( actNum == 1 )
        {
            actNum = 2;
            actCnt = 0;
        }
    }
    if ( landFlag )
    {
        s->pos[2] = hrf;
    }
    if ( ( landFlag || wallFlag ) && actCnt < 7 && ( actCnt & 1 ) )
    {
        explode();
    }
    sceVu0SubVector( s->mov, s->pos, eff->pos );
    mov2rot( s->mov, mdirc, mdirc );
    sceVu0CopyVector( eff->pos, s->pos );
    ccSys->spadAdrs = (unsigned int)s;
    ccTransPosW2P( lpp, eff->pos );
    ccTransPosP2W( eff->pos, lpp );
}
#endif

/*
================
ccEnemyBrPart::explode
================
*/
#ifdef NON_MATCHING // 0043bb00 explode__13ccEnemyBrPartFv OPEN: 47 of 121 words, call set: exact with -inline auto,level=4 (retail inlines ccPiLimit(float))
void ccEnemyBrPart::explode()
{
    struct S
    {
        float mat[4][4];
        float vel[4];
        float pos[4];
        float spd[4];
    };
    float lrate;
    float lrad;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->pos, eff->pos );
    s->pos[0] += ccRandF( 50.0f );
    s->pos[1] += ccRandF( 50.0f );
    s->pos[2] += ccRandF( 50.0f );
    sceVu0UnitMatrix( s->mat );
    sceVu0RotMatrix( s->mat, s->mat, mdirc );
    sceVu0CopyVector( s->vel, velocity );
    sceVu0ApplyMatrix( s->spd, s->mat, s->vel );
    s->spd[0] *= 0.5f;
    s->spd[1] *= 0.5f;
    s->spd[2] *= 0.5f;
    lrate = 1.5707964f * rate;
    lrate -= 0.7853982f;
    lrad = ccPiLimit( lrate );
    effSmoke( s->pos, s->spd, eff->scaleX * cosf( lrad ), 8, binfo->effType, 512, 32 );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccEnemyBreath::ccEnemyBreath
================
*/
ccEnemyBreath::ccEnemyBreath()
{
}

/*
================
ccEnemyBreath::~ccEnemyBreath
================
*/
ccEnemyBreath::~ccEnemyBreath()
{
    ccEnemyBrPart *bp;
    ccEnemyBrPart *bp1;
    int i;

    i = 0;
    bp = bpart;
    for ( ; i < 64; i++ )
    {
        bp1 = bp->next;
        delete bp->eff;
        delete bp;
        bp = bp1;
    }
}

/*
================
ccSetEffClut
================
*/
// invented name: gives the effect the named clut of the stream. In initBreath retail reads the effect pointer
// before it calls GetChunkAdrsF, as the arguments of an inline function are
static inline void ccSetEffClut( ccEff *eff, ccStream *ccsc, char *name )
{
    eff->tex.clutChunk = (ccClutChunk *)ccsc->GetChunk( name );
}

/*
================
ccEnemyBreath::initBreath
================
*/
void ccEnemyBreath::initBreath( ccEnemyBrInfo *bi )
{
    ccEnemyBrPart *bp0;
    ccEnemyBrPart *bp;
    int i;

    breathNum = 0;
    binfo = bi;
    objMouth = bi->objp;
    for ( i = 0; i < 64; i++ )
    {
        bp = new ccEnemyBrPart;
        if ( i == 0 )
        {
            bpart = bp;
            bp0 = bp;
        }
        bp->status = 0;
        bp->binfo = bi;
        bp->eff = new ccEff( (ccEffChunk *)bi->ccsc->GetChunk( bi->effName ), 0 );
        if ( *bi->cltName )
        {
            ccSetEffClut( bp->eff, bi->ccsc, bi->cltName );
        }
        bp0->next = bp;
        bp0 = bp;
    }
}

/*
================
ccEnemyBreath::ctrlBreath
================
*/
void ccEnemyBreath::ctrlBreath()
{
    ccEnemyBrPart *bp;
    int i;

    i = 0;
    bp = bpart;
    for ( ; i < 64; i++ )
    {
        if ( bp->status != 0 )
        {
            bp->move();
            bp->anim();
            worldman->SetActiveLayer( 3 );
            bp->eff->Draw( bp->effAnmPat );
            worldman->SetActiveLayer( 0 );
            if ( bp->tick() )
            {
                breathNum--;
            }
        }
        bp = bp->next;
    }
}

/*
================
ccNewBreathPart
================
*/
// invented name: starts the first free particle at the mouth, with its place in the breath as a rate. Retail's
// debug info records neither the loop's locals nor these two statics for setBreath, as for an inline function
#ifdef NON_MATCHING // 0043bfe0 setBreath__13ccEnemyBreathFP14ccEnemyBrParamP10ccEntryObj OPEN: 84 of 85 words, call set: exact with -inline auto,level=4 (retail inlines ccNewBreathPart, whose locals and statics it does not record)
static void ccNewBreathPart( ccEnemyBreath *br, ccEnemyBrParam *pa )
{
    ccEnemyBrPart *bp;
    int i;
    static float lrate;
    static float lnum;

    i = 0;
    bp = br->bpart;
    for ( ; i < 64; i++ )
    {
        if ( bp->status == 0 )
        {
            bp->init( br->objMouth->lwMatrix, pa );
            lnum = (float)( ( pa->end - pa->start ) / ( pa->inter + 1 ) );
            lrate = (float)br->breathNum;
            lrate /= lnum;
            bp->rate = lrate;
            br->breathNum++;
            break;
        }
        bp = bp->next;
    }
}

/*
================
ccEnemyBreath::setBreath
================
*/
void ccEnemyBreath::setBreath( ccEnemyBrParam *pa, ccEntryObj *en )
{
    ccEnemy *len;

    len = (ccEnemy *)en;
    if ( len->dispSW && len->transparency >= 0.05f )
    {
        if ( len->actCnt >= pa->start && len->actCnt <= pa->end && ( len->actCnt & pa->inter ) == 0 )
        {
            ccNewBreathPart( this, pa );
        }
    }
}
#endif

/*
================
entryBoxRadiate
================
*/
ccPrimRadiate *entryBoxRadiate( ccChar *user )
{
    ccPrimRadiate *pp;

    pp = new ccGimBoxRad( boxRadInfo, user );
    return pp;
}

/*
================
ccGimBoxRad::ctrl
================
*/
#ifdef NON_MATCHING // 0043c1b0 ctrl__11ccGimBoxRadFv OPEN: 202 of 274 words, call set: exact with -inline auto,level=4 (retail inlines ccPiLimit, setLight and delLight)
void ccGimBoxRad::ctrl()
{
    unsigned int hsv;
    unsigned int col0;
    unsigned int col1;

    switch ( actNum )
    {
    case 0:
        sceVu0CopyVector( pos, user->pos );
        rot[1] = -1.5707964f;
        hsv = 0x802affff;
        col0 = ccFractionalHsv( hsv, 1.0f, 0.4f );
        col1 = ccFractionalHsv( hsv, 0.0f, 0.0f );
        setColorRadiate( col0, col1 );
        center = 0.0f;
        bank = 0.0f;
        length = 80.0f;
        width = 60.0f;
        fzoom = 4.0f;
        dpBank = dpLength = 0.1f;
        actNum++;
        actCnt = 0;
        param[0] = 0.0f;
        param[1] = 0.0f;
        param[2] = pos[2];
    case 1:
        rot[0] += 0.18f;
        ccPiLimit( &rot[0] );
        alpha = 0.5f * sinf( param[0] );
        lgt->intensity = 3.0f * sinf( param[0] );
        setLight( pos );
        bank = 1.5707964f * sinf( param[1] );
        pos[2] = param[2] - 10.0f + 60.0f * cosf( param[1] );
        length = 30.0f + 60.0f * sinf( param[0] );
        width = 30.0f + 30.0f * sinf( param[0] );
        fzoom = 1.0f + 2.0f * sinf( param[0] );
        dpLength = 0.2f * sinf( param[0] );
        dpBank = 0.1f * sinf( param[0] );
        param[0] += 0.06283186f;
        param[1] += 0.03141593f;
        if ( actCnt++ > 50 )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 2:
        radFlag = 0;
        delLight();
        break;
    }
}
#endif

/*
================
ccEnemyWeaponRad::ctrl
================
*/
#ifdef NON_MATCHING // 0043c600 ctrl__16ccEnemyWeaponRadFv OPEN: 155 of 220 words, call set: exact with -inline auto,level=4 (retail inlines ccPiLimit, setLight and delLight)
void ccEnemyWeaponRad::ctrl()
{
    unsigned int hsv;
    unsigned int col0;
    unsigned int col1;

    switch ( actNum )
    {
    case 0:
        hsv = attrHsvTable[attr] | 0x80000000;
        col0 = ccFractionalHsv( hsv, 1.0f, 0.7f );
        col1 = ccFractionalHsv( hsv, 0.0f, 0.0f );
        setColorRadiate( col0, col1 );
        length = 0.0f;
        fzoom = 0.0f;
        width = 6.2831855f / pnum;
        param[0] = 0.0f;
        param[1] = 0.0f;
        actCnt = 0;
        actNum++;
    case 1:
        rot[0] += 0.24f;
        ccPiLimit( &rot[0] );
        alpha = sinf( param[0] );
        if ( lgt )
        {
            lgt->intensity = 1.5f * sinf( param[0] );
            setLight( pos );
        }
        length = 40.0f * sinf( param[0] );
        width = 20.0f * sinf( param[0] );
        fzoom = 10.0f * sinf( param[0] );
        param[0] += 3.1415927f / life;
        if ( actCnt++ > life )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 2:
        radFlag = 0;
        delLight();
        break;
    }
}
#endif

/*
================
ccEnemyWeapon::ccEnemyWeapon
================
*/
ccEnemyWeapon::ccEnemyWeapon( ccEnemyWpInfo *wi, ccEntryObj *op )
{
    cell = 0;
    info = 0;
    user = 0;
    dmyp = 0;
    objp = 0;
    tail = 0;
    head = 0;
    wpRadiate = 0;
    next = 0;
    info = wi;
    user = op;
    if ( wi->life <= 1 )
    {
        cellNum = 1;
    }
    else
    {
        cellNum = wi->life * ( wi->inpNum + 1 );
    }
    cell = new ccEnemyCell[cellNum];
    edgeNum = wi->edgeNum;
    type = wi->type;
    setEdgeRate();
    init( 0 );
    if ( *wi->dmyName )
    {
        dmyp = (ccDummyPosRotChunk *)op->ccsc->GetChunkAdrsF( wi->dmyName, 1 );
    }
    if ( ccCheckNameExtObject( wi->objName ) )
    {
        objp = (ccObj *)op->anm->GetSubstAdrsF( wi->objName, 0 );
        extObjFlag = 1;
    }
    else
    {
        objp = (ccObj *)op->clump->GetObjAdrsF( wi->objName, 0, 0 );
        extObjFlag = 0;
    }
    flashFlag = 0;
    flashType = 0;
    flashLife = 0;
    wpRadiate = new ccEnemyWeaponRad( wpRadInfo, 0 );
}

/*
================
ccEnemyWeapon::~ccEnemyWeapon
================
*/
#ifdef NON_MATCHING // 0043cc30 __dt__13ccEnemyWeaponFv OPEN: 65 of 92 words, call set: exact with -inline auto,level=4 (retail inlines ~ccPrimRadiate and delLight)
ccEnemyWeapon::~ccEnemyWeapon()
{
    info = 0;
    user = 0;
    dmyp = 0;
    objp = 0;
    tail = 0;
    head = 0;
    if ( cell )
    {
        delete[] cell;
        cell = 0;
    }
    if ( wpRadiate )
    {
        delete (ccEnemyWeaponRad *)wpRadiate;
        wpRadiate = 0;
    }
}
#endif

/*
================
ccEnemyWeapon::init
================
*/
void ccEnemyWeapon::init( int stype )
{
    int i;
    ccEnemyCell *lc;

    attr = stype;
    flashFlag = 0;
    flashType = 0;
    flashLife = 0;
    for ( i = 0; i < cellNum; i++ )
    {
        lc = &cell[i];
        initCell( lc );
    }
    cellActive = 0;
    tail = 0;
    head = 0;
}

/*
================
ccEnemyWeapon::setEdgeRate
================
*/
void ccEnemyWeapon::setEdgeRate()
{
    float lv0[4];
    float lv1[4];
    float xl;
    float yl;
    float zl;
    float wl;
    int i;
    int ax;

    for ( i = 0; i < 4; i++ )
    {
        edgeRate[i] = 1.0f;
    }
    sceVu0CopyVector( lv0, info->pos[0] );
    sceVu0CopyVector( lv1, info->pos[edgeNum - 1] );
    xl = fabs( lv1[0] - lv0[0] );
    yl = fabs( lv1[1] - lv0[1] );
    zl = fabs( lv1[2] - lv0[2] );
    if ( xl >= yl && xl >= zl )
    {
        wl = xl;
        ax = 0;
    }
    else if ( yl >= xl && yl >= zl )
    {
        wl = yl;
        ax = 1;
    }
    else if ( zl >= xl && zl >= yl )
    {
        wl = zl;
        ax = 2;
    }
    else
    {
        for ( i = 0; i < edgeNum; i++ )
        {
            edgeRate[i] = 1.0f / edgeNum * i;
        }
        return;
    }
    for ( i = 0; i < edgeNum; i++ )
    {
        sceVu0CopyVector( lv1, info->pos[i] );
        edgeRate[i] = fabs( lv1[ax] - lv0[ax] ) / wl;
    }
}

/*
================
ccEnemyWeapon::initCell
================
*/
void ccEnemyWeapon::initCell( ccEnemyCell *lc )
{
    lc->life = 0;
    lc->alpha = 1.0f;
    lc->insert = 0;
    initCellColorHSV( lc );
    lc->pre = lc->next = 0;
}

/*
================
ccEnemyWeapon::initCellColorHSV
================
*/
void ccEnemyWeapon::initCellColorHSV( ccEnemyCell *lc )
{
    ccPrimVert *lv;
    unsigned int hsv;
    int i;
    float per0;
    float per1;
    float rate;

    hsv = attrHsvTable[attr] | 0x80000000;
    for ( i = 0; i < edgeNum; i++ )
    {
        lv = &lc->vert[i];
        lv->calcFlag = 0;
        if ( type & 1 )
        {
            lv->color = attrRgbTable[attr];
        }
        else if ( type & 2 )
        {
            rate = edgeRate[i];
            per0 = rate;
            per1 = rate * 0.7f;
            lv->color = ccFractionalHsv( hsv, per0, per1 );
        }
    }
}

/*
================
ccEnemyWeapon::getNewCell
================
*/
#ifdef NON_MATCHING // 0043d2c0 getNewCell__13ccEnemyWeaponFv OPEN: 21 of 57 words, call set: exact with -inline auto,level=4 (retail inlines initCell)
ccEnemyCell *ccEnemyWeapon::getNewCell()
{
    int i;
    ccEnemyCell *lc;

    for ( i = 0; i < cellNum; i++ )
    {
        lc = &cell[i];
        if ( lc->life == 0 )
        {
            break;
        }
        lc = 0;
    }
    if ( lc )
    {
        cellActive++;
    }
    else if ( tail )
    {
        lc = tail;
        lc->pre->next = 0;
        tail = lc->pre;
    }
    initCell( lc );
    return lc;
}
#endif

/*
================
ccEnemyWeapon::getMatrix
================
*/
// invented name: the matrix the edge points are placed with: the weapon object's, turned and moved to the
// dummy point (retail inlines it)
inline void ccEnemyWeapon::getMatrix( float (*lm)[4] )
{
    float m[4][4];
    float rm[4][4];
    float p[4];

    if ( objp )
    {
        sceVu0CopyMatrix( m, objp->lwMatrix );
    }
    else
    {
        sceVu0UnitMatrix( m );
    }
    if ( dmyp )
    {
        sceVu0CopyVector( p, dmyp->pos );
        sceVu0ApplyMatrix( p, m, p );
        sceVu0UnitMatrix( rm );
        sceVu0RotMatrix( rm, rm, dmyp->rot );
        sceVu0MulMatrix( m, m, rm );
        sceVu0CopyVector( m[3], p );
    }
    sceVu0CopyMatrix( lm, m );
}

/*
================
ccFloor
================
*/
// invented name: v, but no lower than min
static inline float ccFloor( float v, float min )
{
    if ( v < min )
    {
        v = min;
    }
    return v;
}

/*
================
ccEnemyWeapon::interpolateCell
================
*/
#ifdef NON_MATCHING // 0043d3b0 interpolateCell__13ccEnemyWeaponFv OPEN: 94 of 219 words, call set: exact with -inline auto,level=4 (retail inlines eneSplineB)
void ccEnemyWeapon::interpolateCell()
{
    ccEnemyCell *lcp;
    ccEnemyCell *lc[4];
    int i;
    int j;
    ccEnemyCell *icp;
    ccEnemyCell *lpre;
    ccEnemyCell *lnext;
    ccPrimVert *lvp;
    float rate;
    int inum;
    float *p[4];

    lcp = head;
    for ( i = 0; i < 4; i++ )
    {
        lc[3 - i] = lcp;
        lcp = lcp->next;
    }
    inum = info->inpNum + 1;
    lpre = lc[2];
    lnext = lc[1];
    rate = 1.0f / inum;
    for ( i = 1; i < inum; i++ )
    {
        icp = getNewCell();
        lpre->next = icp;
        icp->pre = lpre;
        icp->next = lnext;
        lnext->pre = icp;
        icp->life = ccFloor( lpre->life - rate * i * ( lpre->life - lnext->life ), 1.0f );
        icp->insert = 1;
        for ( j = 0; j < edgeNum; j++ )
        {
            p[0] = lc[0]->vert[j].pos;
            p[1] = lc[1]->vert[j].pos;
            p[2] = lc[2]->vert[j].pos;
            p[3] = lc[3]->vert[j].pos;
            ccTransPosFW2LW( p[0], p[0] );
            ccTransPosFW2LW( p[1], p[1] );
            ccTransPosFW2LW( p[2], p[2] );
            ccTransPosFW2LW( p[3], p[3] );
            lvp = &icp->vert[j];
            if ( type & 0x20 )
            {
                eneSplineB( lvp->pos, p[3], p[2], p[1], p[0], rate * i );
            }
            else
            {
                eneSplineH( lvp->pos, p[3], p[2], p[1], p[0], rate * i, info->inpAlpha );
            }
        }
        lpre = icp;
    }
}
#endif

/*
================
ccScaleAlpha
================
*/
// invented name: a packed colour with its alpha multiplied by a rate and clamped to a byte
static inline unsigned int ccScaleAlpha( unsigned int col, float rate )
{
    int r;
    int g;
    int b;
    int a;
    float f;

    r = col & 0xff;
    g = ( col >> 8 ) & 0xff;
    b = ( col >> 16 ) & 0xff;
    f = (int)( ( col >> 24 ) & 0xff );
    f *= rate;
    a = f;
    if ( a < 0 )
    {
        a = 0;
    }
    if ( a > 255 )
    {
        a = 255;
    }
    return ( a << 24 ) | ( b << 16 ) | ( g << 8 ) | r;
}

/*
================
ccEnemyWeapon::makePacketCell
================
*/
#ifdef NON_MATCHING // 0043d720 makePacketCell__13ccEnemyWeaponFP10ccPrimVerti OPEN: 265 of 266 words, call set: needs -inline auto,level=4 (retail inlines ccScaleAlpha); with it 18 words: the address of s->c2 is computed before the colour's quadword copy, not with makePacket's other arguments
void ccEnemyWeapon::makePacketCell( ccPrimVert *lv0, int k )
{
    struct S
    {
        cczQW v1;
        cczQW v2;
        cczQW c1;
        cczQW c2;
        float tp[4];
    };
    S *s;
    ccPrimVert *lv2;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    lv2 = &lv0[1];
    if ( lv0->calcFlag )
    {
        sceVu0CopyVector( s->v1.fv, (float *)lv0->pos2 );
    }
    else
    {
        ccTransPosFW2LW( lv0->pos, lv0->pos );
        sceVu0CopyVector( s->tp, lv0->pos );
        sceVu0RotTransPers( s->v1.i32, ccLayer::active->view->world_screen, s->tp, 0 );
        sceVu0CopyVector( (float *)lv0->pos2, s->v1.fv );
        lv0->calcFlag = 1;
    }
    ccColorToQW( s->c1, lv0->color );
    if ( lv2->calcFlag )
    {
        sceVu0CopyVector( s->v2.fv, (float *)lv2->pos2 );
    }
    else
    {
        ccTransPosFW2LW( lv2->pos, lv2->pos );
        sceVu0CopyVector( s->tp, lv2->pos );
        sceVu0RotTransPers( s->v2.i32, ccLayer::active->view->world_screen, s->tp, 0 );
        sceVu0CopyVector( (float *)lv2->pos2, s->v2.fv );
        lv2->calcFlag = 1;
    }
    ccColorToQW( s->c2, lv2->color );
    if ( type & 4 )
    {
        packet.makePacket( s->v1, s->c1, s->v2, s->c2, k );
    }
    if ( type & 8 )
    {
        ccColorToQW( s->c1, ccScaleAlpha( lv0->color, 1.1f ) );
        ccColorToQW( s->c2, ccScaleAlpha( lv2->color, 1.1f ) );
        packetL.makePacket( s->v1, s->c1, s->v2, s->c2, k );
    }
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccEnemyWeapon::setCell
================
*/
void ccEnemyWeapon::setCell()
{
    ccEnemyCell *lc;
    ccPrimVert *lv;
    float lpos[4];
    float lmat[4][4];
    int i;
    ccPrimVert *lv0;
    ccPrimVert *lv1;

    lc = getNewCell();
    if ( tail == 0 )
    {
        tail = lc;
    }
    if ( head )
    {
        head->pre = lc;
    }
    lc->pre = 0;
    lc->next = head;
    head = lc;
    lc->life = info->life;
    lc->alpha = 1.0f;
    getMatrix( lmat );
    for ( i = 0; i < edgeNum; i++ )
    {
        sceVu0CopyVector( lpos, info->pos[i] );
        sceVu0ApplyMatrix( lpos, lmat, lpos );
        lv = &lc->vert[i];
        sceVu0CopyVector( lv->pos, lpos );
    }
    if ( ( ( type & 0x20 ) || ( type & 0x40 ) ) && cellActive > 3 )
    {
        interpolateCell();
    }
    if ( type & 0x10 )
    {
        if ( edgeNum < 2 )
        {
            lv0 = &lc->vert[edgeNum - 1];
            sceVu0CopyVector( lpos, lv0->pos );
        }
        else
        {
            lv0 = &lc->vert[edgeNum - 1];
            lv1 = &lc->vert[edgeNum - 2];
            sceVu0AddVector( lpos, lv0->pos, lv1->pos );
            sceVu0ScaleVector( lpos, lpos, 0.5f );
            lpos[3] = 1.0f;
        }
        if ( flashFlag )
        {
            if ( wpRadiate )
            {
                wpRadiate->start( lpos, attr, flashLife, info->scale );
            }
            flashFlag = 0;
        }
    }
}

/*
================
ccEnemyWeapon::ctrlCell
================
*/
void ccEnemyWeapon::ctrlCell()
{
    ccEnemyCell *lc;
    int i;
    int j;
    int ac;
    ccPrimVert *lv;
    unsigned int ai;
    float af;

    if ( extObjFlag && user && info )
    {
        objp = (ccObj *)user->anm->GetSubstAdrsF( info->objName, 0 );
    }
    ac = cellActive;
    lc = head;
    for ( i = 0; i < ac; i++ )
    {
        lc->alpha -= 0.4f / info->life;
        if ( lc->alpha < 0.0f )
        {
            lc->alpha = 0.0f;
        }
        for ( j = 0; j < edgeNum; j++ )
        {
            lv = &lc->vert[j];
            af = lv->color >> 24;
            af *= lc->alpha;
            ai = af;
            lv->color &= 0xffffff;
            lv->color |= ai << 24;
        }
        lc->life--;
        if ( lc->life <= 0 )
        {
            lc->life = 0;
            cellActive--;
            if ( lc->pre == 0 )
            {
                if ( lc->next )
                {
                    lc->next->pre = 0;
                }
                head = lc->next;
            }
            else
            {
                lc->pre->next = lc->next;
            }
            if ( lc->next == 0 )
            {
                if ( lc->pre )
                {
                    lc->pre->next = 0;
                }
                tail = lc->pre;
            }
            else
            {
                lc->next->pre = lc->pre;
            }
        }
        lc = lc->next;
    }
}

/*
================
ccEnemyWeapon::dispCell
================
*/
void ccEnemyWeapon::dispCell()
{
    ccEnemyCell *lc = 0; // the debug info records it; no use of it shows in the bytes
    ccPrimVert *lv;
    int i;
    int j;
    int pnum;
    int c_edge;
    ccEnemyCell *c_cell;
    int kick;

    if ( head != tail )
    {
        pnum = 0;
        for ( i = 0; i < cellNum; i++ )
        {
            c_cell = &cell[i];
            if ( c_cell->life )
            {
                for ( j = 0; j < edgeNum - 1; j++ )
                {
                    pnum++;
                }
            }
            for ( j = 0; j < edgeNum; j++ )
            {
                lv = &c_cell->vert[j];
                lv->calcFlag = 0;
            }
        }
        if ( type & 4 )
        {
            if ( !packet.beginPacket( pnum ) )
            {
                return;
            }
        }
        if ( type & 8 )
        {
            if ( !packetL.beginPacket( pnum ) )
            {
                return;
            }
        }
        worldman->SetActiveLayer( 6 );
        c_edge = 0;
        for ( i = 0; i < edgeNum - 1; i++ )
        {
            c_cell = head;
            for ( j = 0; j < cellActive; j++ )
            {
                kick = j ? 1 : 0;
                lv = &c_cell->vert[c_edge];
                makePacketCell( lv, kick );
                c_cell = c_cell->next;
            }
            c_edge++;
        }
        if ( type & 8 )
        {
            packetL.sendPacket( 1 );
        }
        if ( type & 4 )
        {
            packet.sendPacket( 0 );
        }
        worldman->SetActiveLayer( 0 );
    }
}

/*
================
ccEnemyWeapon::ctrlRadiate
================
*/
#ifdef NON_MATCHING // 0043e3f0 ctrlRadiate__13ccEnemyWeaponFv OPEN: 37 of 164 words, call set: exact with -inline auto,level=4 (retail inlines ccPrimRadiate::main)
void ccEnemyWeapon::ctrlRadiate()
{
    ccEnemyCell llc;
    ccPrimVert *lv;
    float lpos[4];
    float lmat[4][4];
    int i;
    ccPrimVert *lv0;
    ccPrimVert *lv1;

    if ( wpRadiate )
    {
        if ( flashType )
        {
            getMatrix( lmat );
            for ( i = 0; i < edgeNum; i++ )
            {
                sceVu0CopyVector( lpos, info->pos[i] );
                sceVu0ApplyMatrix( lpos, lmat, lpos );
                lv = &llc.vert[i];
                sceVu0CopyVector( lv->pos, lpos );
            }
            if ( edgeNum < 2 )
            {
                lv0 = &llc.vert[edgeNum - 1];
                sceVu0CopyVector( lpos, lv0->pos );
            }
            else
            {
                lv0 = &llc.vert[edgeNum - 1];
                lv1 = &llc.vert[edgeNum - 2];
                sceVu0AddVector( lpos, lv0->pos, lv1->pos );
                sceVu0ScaleVector( lpos, lpos, 0.5f );
                lpos[3] = 1.0f;
            }
            sceVu0CopyVector( wpRadiate->pos, lpos );
        }
        wpRadiate->main();
    }
}
#endif

/*
================
ccEnemyWeapon::checkWeapon
================
*/
unsigned char ccEnemyWeapon::checkWeapon( int lact, int latk )
{
    unsigned char ret;

    ret = 0;
    if ( lact == 6 )
    {
        switch ( latk )
        {
        case 0:
            if ( type & 0x80 )
            {
                ret = 1;
            }
            break;
        case 1:
            if ( type & 0x100 )
            {
                ret = 1;
            }
            break;
        case 2:
            if ( type & 0x200 )
            {
                ret = 1;
            }
            break;
        case 3:
            if ( type & 0x400 )
            {
                ret = 1;
            }
            break;
        case 4:
            if ( type & 0x800 )
            {
                ret = 1;
            }
            break;
        case 5:
            if ( type & 0x1000 )
            {
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

/*
================
ccEnemyWeaponCtrl::ccEnemyWeaponCtrl
================
*/
ccEnemyWeaponCtrl::ccEnemyWeaponCtrl( int wn, ccEnemyWpInfo *wi, ccEntryObj *op )
{
    ccEnemyWeapon *lwp;
    ccEnemyWeapon *pre;
    int i;

    wpNum = 0;
    wpTop = 0;
    for ( i = 0; i < wn; i++ )
    {
        lwp = new ccEnemyWeapon( wi, op );
        if ( lwp )
        {
            if ( i == 0 )
            {
                wpTop = lwp;
            }
            else
            {
                pre->next = lwp;
            }
            pre = lwp;
            wi++;
            wpNum++;
        }
    }
}

/*
================
ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl
================
*/
ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl()
{
    ccEnemyWeapon *lwp;
    ccEnemyWeapon *lwpn;
    int i;

    i = 0;
    lwp = wpTop;
    for ( ; i < wpNum; i++ )
    {
        if ( lwp )
        {
            lwpn = lwp->next;
            delete lwp;
            lwp = lwpn;
        }
    }
}

/*
================
ccEnemyWeaponCtrl::ctrl
================
*/
#ifdef NON_MATCHING // 0043e900 ctrl__17ccEnemyWeaponCtrlFP10ccEntryObj OPEN: 116 of 118 words, call set: exact with -inline auto,level=4
void ccEnemyWeaponCtrl::ctrl( ccEntryObj *lobj )
{
    ccEnemy *ene;
    ccEnemyWeapon *lwp;
    int i;
    int st;

    ene = (ccEnemy *)lobj;
    i = 0;
    lwp = wpTop;
    for ( ; i < wpNum; i++ )
    {
        if ( lwp )
        {
            lwp->ctrlCell();
            if ( ene->dispSW )
            {
                if ( lwp->checkWeapon( ene->actNum, ene->atkNum ) )
                {
                    if ( ene->actCnt == 0 )
                    {
                        st = ccSkillCheckTypeAttribute( ene->skillParam->type );
                        lwp->init( st );
                    }
                    lwp->setCell();
                }
                lwp->dispCell();
            }
            lwp->ctrlRadiate();
            lwp = lwp->next;
        }
    }
}
#endif

/*
================
ccEnemyWeaponCtrl::note
================
*/
void ccEnemyWeaponCtrl::note( ccEntryObj *lobj, ccAnmNote *note )
{
    ccEnemy *ene;
    ccEnemyWeapon *lwp;
    int afw;
    int sw;
    int i;

    sw = 0;
    ene = (ccEnemy *)lobj;
    switch ( ene->atkNum )
    {
    case 0:
    case 1:
    case 4:
    case 5:
        if ( note->event == 0x8005 )
        {
            sw = 1;
        }
        break;
    case 2:
    case 3:
        if ( note->event == 0x8003 )
        {
            sw = 2;
        }
        break;
    }
    switch ( sw )
    {
    case 1:
        afw = note->param;
        if ( afw <= 0 )
        {
            afw = 1;
        }
        if ( afw > wpNum )
        {
            afw = wpNum;
        }
        i = 0;
        lwp = wpTop;
        for ( ; i < afw - 1; i++ )
        {
            lwp = lwp->next;
        }
        if ( lwp )
        {
            if ( lwp->checkWeapon( ene->actNum, ene->atkNum ) )
            {
                lwp->flashFlag = 1;
                lwp->flashType = 0;
                lwp->flashLife = 20;
            }
        }
        break;
    case 2:
        i = 0;
        lwp = wpTop;
        for ( ; i < wpNum; i++ )
        {
            if ( lwp )
            {
                if ( lwp->checkWeapon( ene->actNum, ene->atkNum ) )
                {
                    lwp->flashFlag = 1;
                    lwp->flashType = 1;
                    lwp->flashLife = 80;
                }
                lwp = lwp->next;
            }
        }
        break;
    }
}


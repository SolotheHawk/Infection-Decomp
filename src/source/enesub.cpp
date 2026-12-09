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

// GIF/DMA header templates, copied into each primitive packet
static unsigned long cczGsPrimPoly[2] = { 0x4026400000008000, 0x5151 };
static unsigned long cczGsPrimLine[2] = { 0x4024c00000008000, 0x5151 };
static unsigned long cczEffGSprim[10] = { 0x1000000000000003, 0x0e, 0x73001, 0x47, 0x100000000, 0x4e, 0x44, 0x42, 0, 0 };

// the gimmick box's radiate parameters (ccPrimRadInfo: type 4, 16 parts, the rest zero)
static ccPrimRadInfo boxRadInfo[1] = { { 4, 16, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0 } };

/*
================
hsv2rgb
================
*/
#ifdef NON_MATCHING // 00437bd0 hsv2rgb__FUi OPEN: 2 of 126 words, register/schedule: h is loaded into $f12 in retail, $f1 here; mul operand order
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
    f = modff( h * 6.0f, &i );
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
#endif


/*
================
ccFractionalRgba
================
*/
#ifdef NON_MATCHING // 00437dd0 ccFractionalRgba__FUiUif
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
        a = (int)( (float)( a1 - a0 ) * per + (float)a0 );
    }
    else
    {
        a = (int)( (float)( a0 - a1 ) * per + (float)a1 );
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
        r = (int)( (float)( r1 - r0 ) * per + (float)r0 );
    }
    else
    {
        r = (int)( (float)( r0 - r1 ) * per + (float)r1 );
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
        g = (int)( (float)( g1 - g0 ) * per + (float)g0 );
    }
    else
    {
        g = (int)( (float)( g0 - g1 ) * per + (float)g1 );
    }
    if ( g < 0 )
    {
        g = 0;
    }
    if ( g > 255 )
    {
        g = 255;
    }

    if ( b0 < b1 )
    {
        b = (int)( (float)( b1 - b0 ) * per + (float)b0 );
    }
    else
    {
        b = (int)( (float)( b0 - b1 ) * per + (float)b1 );
    }
    if ( b < 0 )
    {
        b = 0;
    }
    if ( b > 255 )
    {
        b = 255;
    }

    ret = r | ( g << 8 ) | ( b << 16 ) | ( a << 24 );
    return ret;
}
#endif

/*
================
ccFractionalHsv
================
*/
#ifdef NON_MATCHING // 004380c0 ccFractionalHsv__FUiff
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

    s = (int)( af = s * ( 1.4f - per0 ) );
    if ( s < 0 )
    {
        s = 0;
    }
    if ( s > 255 )
    {
        s = 255;
    }

    a = (int)( af = a * per1 );
    if ( a < 0 )
    {
        a = 0;
    }
    if ( a > 255 )
    {
        a = 255;
    }

    hsv = v | ( s << 8 ) | ( h << 16 );
    col = hsv2rgb( hsv );
    return col | ( a << 24 );
}
#endif

/*
================
eneSplineB
================
*/
#ifdef NON_MATCHING // 004381d0 eneSplineB__FPfPfPfPfPff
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
#endif

/*
================
eneSplineH
================
*/
#ifdef NON_MATCHING // 004382a0 eneSplineH__FPfPfPfPfPfff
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
#endif

/*
================
ccPrimPacket::makePacket
================
*/
#ifdef NON_MATCHING // 00438580 makePacket__12ccPrimPacketF5cczQW5cczQW5cczQW5cczQWi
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
#endif

/*
================
ccPrimPacket::sendPacket
================
*/
#ifdef NON_MATCHING // 00438820 sendPacket__12ccPrimPacketFi
void ccPrimPacket::sendPacket( int sw )
{
    cczQW *pack;
    unsigned int qwc;

    if ( packetNum > 1 )
    {
        pack = (cczQW *)( (char *)packetTop + packetSize * flip * 0x10 );
        qwc = ( ( (unsigned int)( packetNum * 4 + 6 ) ) * 16 + 15 ) >> 4;
        pack[0].ul128 = 0;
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
        case 1:
            pack[5].ul64[0] = cczGsPrimLine[0];
            pack[5].ul64[1] = cczGsPrimLine[1];
            break;
        case 0:
            pack[5].ul64[0] = cczGsPrimPoly[0];
            pack[5].ul64[1] = cczGsPrimPoly[1];
            break;
        }
        pack[5].ui32[0] |= packetNum;
        sortZ = sortZ / ( 2.0f * packetNum );
        ccLayer::active->sort.Add( sortZ, (_sceDmaTag *)pack, (_sceDmaTag *)pack );
    }
}
#endif

/*
================
ccPrimPart::setAlphaPart
================
*/
#ifdef NON_MATCHING // 004389c0 setAlphaPart__10ccPrimPartFf
void ccPrimPart::setAlphaPart( float rate )
{
    ccPrimVert *lv;
    int ai;
    float af;
    int i;

    for ( i = 0; i < 4; i++ )
    {
        lv = &vert[i];
        ai = (int)( rate * (int)( ( i & 1 ) ? ( col1 >> 24 ) : ( col0 >> 24 ) ) );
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
#ifdef NON_MATCHING // 00438ac0 __ct__13ccPrimRadiateFP13ccPrimRadInfoP6ccChar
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
#endif

/*
================
ccPrimRadiate::~ccPrimRadiate
================
*/
#ifdef NON_MATCHING // 00438c40 __dt__13ccPrimRadiateFv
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
#endif

/*
================
ccPrimRadiate::init
================
*/
#ifdef NON_MATCHING // 00438d10 init__13ccPrimRadiateFv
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
#endif

/*
================
ccPrimRadiate::setColorRadiate
================
*/
#ifdef NON_MATCHING // 00438e30 setColorRadiate__13ccPrimRadiateFUiUi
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
            lrate = center;
            if ( lrate != 0.0f && length != 0.0f )
            {
                col2 = ccFractionalRgba( col0, col1, lrate / ( lrate + length ) );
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
#ifdef NON_MATCHING // 00439290 setLight__13ccPrimRadiateFPf
void ccPrimRadiate::setLight( float *lp )
{
    ccTransPosFW2LW( lp, lp );
    lgt->SetTransMatrix( lp );
    ccAddLight( lgt );
    lgtFlag = 1;
}
#endif

/*
================
ccPrimRadiate::delLight
================
*/
#ifdef NON_MATCHING // 00439330 delLight__13ccPrimRadiateFv
void ccPrimRadiate::delLight()
{
    if ( lgtFlag )
    {
        ccDelLight( lgt );
        lgtFlag = 0;
    }
}
#endif

/*
================
ccPrimRadiate::create
================
*/
#ifdef NON_MATCHING // 004393a0 create__13ccPrimRadiateFv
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
#endif

/*
================
ccPrimRadiate::createPlate
================
*/
#ifdef NON_MATCHING // 00439520 createPlate__13ccPrimRadiateFPA4_f OPEN: 2 of 352 words, register/schedule: c.eq.s operand registers of the two float-zero tests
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
        if ( dpLength != 0.0f )
        {
            zoffs = scale * ( lscale * ( length + ccRandF( length * dpLength ) ) );
        }
        sceVu0CopyMatrix( bmat, bmat0 );
        if ( dpBank != 0.0f )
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
#endif

/*
================
ccPrimRadiate::createRing
================
*/
#ifdef NON_MATCHING // 00439aa0 createRing__13ccPrimRadiateFPA4_f OPEN: 2 of 212 words, register/schedule: c.eq.s operand registers of the two float-zero tests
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
        if ( dpLength != 0.0f )
        {
            zoffs = lscale * ( length + ccRandF( length * dpLength ) );
        }
        sceVu0CopyMatrix( bmat, bmat0 );
        if ( dpBank != 0.0f )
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
#endif

/*
================
ccPrimPacket::beginPacket
================
*/
inline bool ccPrimPacket::beginPacket( int pnum )
{
    packetNum = 0;
    sortZ = 0.0f;
    flip = ( flip + 1 ) & 1;
    packetSize = pnum * 8 + 6;
    packetTop = (cczQW *)worldman->effLayer->packetCtrl.GetWork( packetSize << 5 );
    return packetTop != 0;
}

/*
================
ccColorToQW
================
*/
// invented name: spreads a packed colour over the four words of a quadword (retail builds it with two
// 64-bit stores into a stack temporary, then copies the quadword)
static inline cczQW ccColorToQW( unsigned int col )
{
    cczQW q;

    q.ul64[0] = ( col & 0xff ) | ( (unsigned long)( col & 0xff00 ) << 24 );
    q.ul64[1] = ( ( col & 0xff0000 ) >> 16 ) | ( (unsigned long)( col & 0xff000000 ) << 8 );
    return q;
}

/*
================
ccPrimRadiate::disp
================
*/
#ifdef NON_MATCHING // 00439df0 disp__13ccPrimRadiateFP10ccPrimPart OPEN: 230 of 262 words, control flow/size: retail tests the packet buffer through a movn bool and keeps one 16-byte colour temporary per vertex (frame 176, ours 240)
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
    S *s;
    ccPrimPart *lc;
    ccPrimVert *lv;
    int i;

    if ( packet.beginPacket( pnum ) )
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
            s->c1 = ccColorToQW( lv->color );
            lv = &lc->vert[1];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v2.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            s->c2 = ccColorToQW( lv->color );
            lv = &lc->vert[2];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v3.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            s->c3 = ccColorToQW( lv->color );
            lv = &lc->vert[3];
            ccTransPosFW2LW( lv->pos, lv->pos );
            sceVu0CopyVector( s->tp, lv->pos );
            sceVu0RotTransPers( s->v4.i32, ccLayer::active->view->world_screen, s->tp, 0 );
            s->c4 = ccColorToQW( lv->color );
            packet.makePacket( s->v1, s->c1, s->v2, s->c2, 0 );
            packet.makePacket( s->v3, s->c3, s->v4, s->c4, 1 );
        }
        ccSys->spadAdrs = (unsigned int)s;
        packet.sendPacket( 0 );
        worldman->SetActiveLayer( 0 );
    }
}
#endif

/*
================
ccPrimRadiate::main
================
*/
#ifdef NON_MATCHING // 0043a1c0 main__13ccPrimRadiateFv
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
#endif

/*
================
ccCheckDustColor
================
*/
#ifdef NON_MATCHING // 0043a250 ccCheckDustColor__FP6ccChar OPEN: 27 of 85 words, control flow: retail lays the 116 block before the 117 block
int ccCheckDustColor( ccChar *tp )
{
    float p[4];
    int ha;
    int c;

    sceVu0CopyVector( p, tp->pos );
    ccLandHitCheck( p, 0x20000000 );
    ha = checkHitResultAttlibute() & 0xf0f0f0;
    if ( ha == 0xb0c000 || ha == 0xc0d000 || ha == 0x60b0d0 || ha == 0x70c0e0 || ha == 0x8080f0
        || ( ha != 0x304050 && ha != 0x405060 && ha != 0x507080 && ha != 0x7090a0 && ha != 0x90b0c0
            && ha != 0xc0c0c0 && ha != 0xd0d0d0 && ha != 0xe0e0e0 && ha != 0x404040
            && ha != 0x505050 && ha != 0x606060 ) )
    {
        c = 117;
    }
    else
    {
        c = 116;
    }
    return c;
}
#endif

/*
================
ccEnemyEffDust
================
*/
#ifdef NON_MATCHING // 0043a3b0 ccEnemyEffDust__FPfif
void ccEnemyEffDust( float *lpos, int num, float scale )
{
    ccEnemyEffDust( lpos, num, scale, 30, 109 );
}
#endif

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
#ifdef NON_MATCHING // 0043a3e0 ccEnemyEffDust__FPfifii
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
#endif

/*
================
ccEnemyEffDustRing
================
*/
#ifdef NON_MATCHING // 0043a590 ccEnemyEffDustRing__FPfffiii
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
#endif

/*
================
ccEnemyEffDustRing
================
*/
#ifdef NON_MATCHING // 0043a7a0 ccEnemyEffDustRing__FP6ccCharPfffiii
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
#endif

/*
================
ccEnemyDustCtrl::ccEnemyDustCtrl
================
*/
#ifdef NON_MATCHING // 0043a8e0 __ct__15ccEnemyDustCtrlFiP15ccEnemyDustInfoP10ccEntryObj OPEN: 18 of 58 words, register/schedule: retail keeps pre in s0 and i in s1 (ours i s0, pre s5)
ccEnemyDustCtrl::ccEnemyDustCtrl( int dn, ccEnemyDustInfo *di, ccEntryObj *op )
{
    int i;
    ccEnemyDust *pre;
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
            di++;
            dsNum++;
            pre = lds;
        }
    }
}
#endif

/*
================
ccEnemyDustCtrl::~ccEnemyDustCtrl
================
*/
#ifdef NON_MATCHING // 0043a9d0 __dt__15ccEnemyDustCtrlFv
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
#endif

/*
================
ccEnemyDustCtrl::ctrl
================
*/
#ifdef NON_MATCHING // 0043aa90 ctrl__15ccEnemyDustCtrlFP10ccEntryObji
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
#endif

/*
================
ccPiLimit
================
*/
#ifdef NON_MATCHING // 0043ace0 ccPiLimit__FPf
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
#endif

/*
================
ccPiLimit
================
*/
#ifdef NON_MATCHING // 0043ad60 ccPiLimit__Ff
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
#endif

/*
================
lwmat2lmat
================
*/
#ifdef NON_MATCHING // 0043ade0 lwmat2lmat__FPA4_fi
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
#endif

/*
================
ccSetMat2Rot
================
*/
#ifdef NON_MATCHING // 0043ae90 ccSetMat2Rot__FPA4_fPf OPEN: 81 of 89 words, size/frame: retail rounds the scratchpad block size at run time (li 96, +15, &-16) where ccSpadAlloc folds it
void ccSetMat2Rot( float (*mat)[4], float *rot )
{
    struct S
    {
        float m[4][4];
        float t[4];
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
#ifdef NON_MATCHING // 0043b000 mov2rot__FPfPfPf
static void mov2rot( float *mov, float *rot ) /* from the debug info: check the parameter types */
{
    float zd;                                // $f25
    float yd;                                // $f24
    float xd;                                // $f23
    float zz;                                // $f22
    float yy;                                // $f21
    float xx;                                // $f20
    float zz1;                               // sp+176
    float yy1;                               // sp+176
    float xx1;                               // sp+176
    float zz0;                               // sp+176
    float yy0;                               // sp+176
    float xx0;                               // sp+176
    float lrot[4];                           // sp+160
    float lvec[4];                           // sp+144
    float lmat[4][4];                        // sp+80
    // TODO
}
#endif

/*
================
ccEnemyBrPart::init
================
*/
#ifdef NON_MATCHING // 0043b2e0 init__13ccEnemyBrPartFPA4_fP14ccEnemyBrParam OPEN: 86 of 102 words, call set: retail inlines lwmat2lmat here while keeping its out-of-line copy (-inline auto breaks ctrlBreath and setBreath)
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
    eff->scaleY = pa->param0[3];
    eff->scaleX = pa->param0[3];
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
#ifdef NON_MATCHING // 0043b480 anim__13ccEnemyBrPartFv OPEN: 10 of 102 words, register/schedule: ccSetDist argument constants load in the other order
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
#endif

/*
================
ccEnemyBrPart::move
================
*/
#ifdef NON_MATCHING // 0043b620 move__13ccEnemyBrPartFv
void ccEnemyBrPart::move()
{
    float lpp[4];                            // sp+48
    float lrate;                             // sp+64
    float lrad;                              // sp+64
    //S *s;                                  // v0
    float hrf;                               // sp+64
    float hrw;                               // sp+64
    // TODO
}
#endif

/*
================
ccEnemyBrPart::explode
================
*/
#ifdef NON_MATCHING // 0043bb00 explode__13ccEnemyBrPartFv OPEN: 60 of 122 words, register/schedule: retail inlines ccPiLimit(float) and loads the rate constant before rate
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
    lrate = rate;
    lrad = 1.5707964f * lrate - 0.7853982f;
    if ( lrad > 3.1415927f )
    {
        lrad -= 6.2831855f;
    }
    if ( lrad < -3.1415927f )
    {
        lrad += 6.2831855f;
    }
    effSmoke( s->pos, s->spd, eff->scaleX * cosf( lrad ), 8, binfo->effType, 512, 32 );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccEnemyBreath::ccEnemyBreath
================
*/
#ifdef NON_MATCHING // 0043bcf0 __ct__13ccEnemyBreathFv
ccEnemyBreath::ccEnemyBreath()
{
}
#endif

/*
================
ccEnemyBreath::~ccEnemyBreath
================
*/
#ifdef NON_MATCHING // 0043bd00 __dt__13ccEnemyBreathFv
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
#endif

/*
================
ccEnemyBreath::initBreath
================
*/
#ifdef NON_MATCHING // 0043bdb0 initBreath__13ccEnemyBreathFP13ccEnemyBrInfo OPEN: 17 of 73 words, register/schedule: retail loads bp->eff before the GetChunk call and keeps i and bp in swapped registers
void ccEnemyBreath::initBreath( ccEnemyBrInfo *bi )
{
    ccEnemyBrPart *bp0;
    int i;
    ccEnemyBrPart *bp;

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
            bp->eff->tex.clutChunk = (ccClutChunk *)bi->ccsc->GetChunk( bi->cltName );
        }
        bp0->next = bp;
        bp0 = bp;
    }
}
#endif

/*
================
ccEnemyBreath::ctrlBreath
================
*/
#ifdef NON_MATCHING // 0043bee0 ctrlBreath__13ccEnemyBreathFv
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
#endif

/*
================
ccEnemyBreath::setBreath
================
*/
#ifdef NON_MATCHING // 0043bfe0 setBreath__13ccEnemyBreathFP14ccEnemyBrParamP10ccEntryObj
void ccEnemyBreath::setBreath( ccEnemyBrParam *pa, ccEntryObj *en )
{
    ccEnemy *len;
    ccEnemyBrPart *bp;
    int i;
    static float lrate;
    static float lnum;

    len = (ccEnemy *)en;
    if ( len->dispSW && len->transparency >= 0.05f )
    {
        if ( len->actCnt >= pa->start && len->actCnt <= pa->end && ( len->actCnt & pa->inter ) == 0 )
        {
            i = 0;
            bp = bpart;
            for ( ; i < 64; i++ )
            {
                if ( bp->status == 0 )
                {
                    bp->init( objMouth->lwMatrix, pa );
                    lnum = (float)( ( pa->end - pa->start ) / ( pa->inter + 1 ) );
                    lrate = (float)breathNum;
                    lrate /= lnum;
                    bp->rate = lrate;
                    breathNum++;
                    break;
                }
                bp = bp->next;
            }
        }
    }
}
#endif

/*
================
entryBoxRadiate
================
*/
#ifdef NON_MATCHING // 0043c140 entryBoxRadiate__FP6ccChar
ccPrimRadiate *entryBoxRadiate( ccChar *user )
{
    ccPrimRadiate *pp;

    pp = new ccGimBoxRad( boxRadInfo, user );
    return pp;
}
#endif

/*
================
ccGimBoxRad::ctrl
================
*/
#ifdef NON_MATCHING // 0043c1b0 ctrl__11ccGimBoxRadFv
void ccGimBoxRad::ctrl()
{
    unsigned int col1;                       // v0
    unsigned int col0;                       // s1
    unsigned int hsv;                        // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponRad::ctrl
================
*/
#ifdef NON_MATCHING // 0043c600 ctrl__16ccEnemyWeaponRadFv
void ccEnemyWeaponRad::ctrl()
{
    unsigned int col1;                       // v0
    unsigned int col0;                       // s2
    unsigned int hsv;                        // s1
    // TODO
}
#endif

/*
================
ccEnemyWeapon::ccEnemyWeapon
================
*/
#ifdef NON_MATCHING // 0043c970 __ct__13ccEnemyWeaponFP13ccEnemyWpInfoP10ccEntryObj
ccEnemyWeapon::ccEnemyWeapon( ccEnemyWpInfo *wi, ccEntryObj *op )
{
    // TODO
}
#endif

/*
================
ccEnemyWeapon::~ccEnemyWeapon
================
*/
#ifdef NON_MATCHING // 0043cc30 __dt__13ccEnemyWeaponFv
ccEnemyWeapon::~ccEnemyWeapon()
{
    // TODO
}
#endif

/*
================
ccEnemyWeapon::init
================
*/
#ifdef NON_MATCHING // 0043cda0 init__13ccEnemyWeaponFi
void ccEnemyWeapon::init( int stype )
{
    int i;                                   // s0
    ccEnemyCell *lc;                         // v0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::setEdgeRate
================
*/
#ifdef NON_MATCHING // 0043ce60 setEdgeRate__13ccEnemyWeaponFv
void ccEnemyWeapon::setEdgeRate()
{
    int ax;                                  // s1
    int i;                                   // s0
    float wl;                                // $f21
    float zl;                                // sp+128
    float yl;                                // $f20
    float xl;                                // sp+128
    float lv1[4];                            // sp+112
    float lv0[4];                            // sp+96
    // TODO
}
#endif

/*
================
ccEnemyWeapon::initCell
================
*/
#ifdef NON_MATCHING // 0043d130 initCell__13ccEnemyWeaponFP11ccEnemyCell
void ccEnemyWeapon::initCell( ccEnemyCell *lc )
{
    // TODO
}
#endif

/*
================
ccEnemyWeapon::initCellColorHSV
================
*/
#ifdef NON_MATCHING // 0043d190 initCellColorHSV__13ccEnemyWeaponFP11ccEnemyCell
void ccEnemyWeapon::initCellColorHSV( ccEnemyCell *lc )
{
    float rate;                              // sp+96
    float per1;                              // sp+96
    float per0;                              // sp+96
    int i;                                   // s2
    unsigned int hsv;                        // s1
    ccPrimVert *lv;                          // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::getNewCell
================
*/
#ifdef NON_MATCHING // 0043d2c0 getNewCell__13ccEnemyWeaponFv
ccEnemyCell *ccEnemyWeapon::getNewCell()
{
    int i;                                   // a1
    ccEnemyCell *lc;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::interpolateCell
================
*/
#ifdef NON_MATCHING // 0043d3b0 interpolateCell__13ccEnemyWeaponFv
void ccEnemyWeapon::interpolateCell()
{
    int inum;                                // sp+176
    float rate;                              // $f20
    ccPrimVert *lvp;                         // a1
    ccEnemyCell *lnext;                      // v0
    ccEnemyCell *lpre;                       // s0
    ccEnemyCell *icp;                        // v0
    int j;                                   // s0
    int i;                                   // fp
    ccEnemyCell * lc[4];                     // sp+224
    ccEnemyCell *lcp;                        // a0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::makePacketCell
================
*/
#ifdef NON_MATCHING // 0043d720 makePacketCell__13ccEnemyWeaponFP10ccPrimVerti
void ccEnemyWeapon::makePacketCell( ccPrimVert *lv0, int k )
{
    unsigned int kick;                       // v0
    ccPrimVert *lv2;                         // s0
    ccPrimVert *lv1;                         // v0
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::setCell
================
*/
#ifdef NON_MATCHING // 0043db50 setCell__13ccEnemyWeaponFv
void ccEnemyWeapon::setCell()
{
    ccPrimVert *lv1;                         // v0
    ccPrimVert *lv0;                         // a1
    int i;                                   // s1
    float lmat[4][4];                        // sp+112
    float lpos[4];                           // sp+96
    ccPrimVert *lv;                          // v0
    ccEnemyCell *lc;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::ctrlCell
================
*/
#ifdef NON_MATCHING // 0043de90 ctrlCell__13ccEnemyWeaponFv
void ccEnemyWeapon::ctrlCell()
{
    float af;                                // sp+112
    unsigned int ai;                         // v0
    ccPrimVert *lv;                          // s4
    int ac;                                  // s3
    int j;                                   // s2
    int i;                                   // s1
    ccEnemyCell *lc;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::dispCell
================
*/
#ifdef NON_MATCHING // 0043e110 dispCell__13ccEnemyWeaponFv
void ccEnemyWeapon::dispCell()
{
    int kick;                                // v0
    int c_edge;                              // s2
    ccEnemyCell *c_cell;                     // s3
    int pnum;                                // s2
    int j;                                   // s1
    int i;                                   // s0
    ccPrimVert *lv;                          // v0
    ccEnemyCell *lc;                         // v0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::ctrlRadiate
================
*/
#ifdef NON_MATCHING // 0043e3f0 ctrlRadiate__13ccEnemyWeaponFv
void ccEnemyWeapon::ctrlRadiate()
{
    ccPrimVert *lv1;                         // v0
    ccPrimVert *lv0;                         // a1
    int i;                                   // s0
    float lmat[4][4];                        // sp+272
    float lpos[4];                           // sp+256
    ccPrimVert *lv;                          // v0
    ccEnemyCell llc;                         // sp+48
    // TODO
}
#endif

/*
================
ccEnemyWeapon::checkWeapon
================
*/
#ifdef NON_MATCHING // 0043e680 checkWeapon__13ccEnemyWeaponFii
unsigned char ccEnemyWeapon::checkWeapon( int lact, int latk )
{
    unsigned char ret;                       // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::ccEnemyWeaponCtrl
================
*/
#ifdef NON_MATCHING // 0043e760 __ct__17ccEnemyWeaponCtrlFiP13ccEnemyWpInfoP10ccEntryObj
ccEnemyWeaponCtrl::ccEnemyWeaponCtrl( int wn, ccEnemyWpInfo *wi, ccEntryObj *op )
{
    int i;                                   // s1
    ccEnemyWeapon *pre;                      // s0
    ccEnemyWeapon *lwp;                      // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl
================
*/
#ifdef NON_MATCHING // 0043e850 __dt__17ccEnemyWeaponCtrlFv
ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl()
{
    int i;                                   // s1
    ccEnemyWeapon *lwpn;                     // s0
    ccEnemyWeapon *lwp;                      // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::ctrl
================
*/
#ifdef NON_MATCHING // 0043e900 ctrl__17ccEnemyWeaponCtrlFP10ccEntryObj
void ccEnemyWeaponCtrl::ctrl( ccEntryObj *lobj )
{
    int st;                                  // v0
    int i;                                   // s2
    ccEnemyWeapon *lwp;                      // s1
    ccEnemy *ene;                            // s0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::note
================
*/
#ifdef NON_MATCHING // 0043eae0 note__17ccEnemyWeaponCtrlFP10ccEntryObjP9ccAnmNote
void ccEnemyWeaponCtrl::note( ccEntryObj *lobj, ccAnmNote *note )
{
    int i;                                   // s2
    int sw;                                  // a3
    int afw;                                 // a1
    ccEnemyWeapon *lwp;                      // s1
    ccEnemy *ene;                            // s0
    // TODO
}
#endif


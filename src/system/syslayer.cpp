// syslayer.cpp -- the drawing layers (ccLayer): sort lists and the screen effects

#include <stdlib.h>
#include "system/syslayer.h"
#include "system/system.h"
#include "system/sysframe.h"
#include "system/sysview.h"
#include "system/libcc3d.h"
#include "system/sysmemi.h"
#include "sdk/libvu0.h"

// the SDK's CLAMP register packer (written from the SDK's documented interface: no SDK headers are available)
#define SCE_GS_SET_CLAMP( wms, wmt, minu, maxu, minv, maxv ) \
    ( (unsigned long)( wms ) | ( (unsigned long)( wmt ) << 2 ) | ( (unsigned long)( minu ) << 4 ) \
        | ( (unsigned long)( maxu ) << 14 ) | ( (unsigned long)( minv ) << 24 ) | ( (unsigned long)( maxv ) << 34 ) )
#define SCE_GS_SET_TEX0( tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld ) \
    ( (unsigned long)( tbp0 ) | ( (unsigned long)( tbw ) << 14 ) | ( (unsigned long)( psm ) << 20 ) \
        | ( (unsigned long)( tw ) << 26 ) | ( (unsigned long)( th ) << 30 ) | ( (unsigned long)( tcc ) << 34 ) \
        | ( (unsigned long)( tfx ) << 35 ) | ( (unsigned long)( cbp ) << 37 ) | ( (unsigned long)( cpsm ) << 51 ) \
        | ( (unsigned long)( csm ) << 55 ) | ( (unsigned long)( csa ) << 56 ) | ( (unsigned long)( cld ) << 61 ) )
#define SCE_GS_SET_FRAME( fbp, fbw, psm, fbmask ) \
    ( (unsigned long)( fbp ) | ( (unsigned long)( fbw ) << 16 ) | ( (unsigned long)( psm ) << 24 ) \
        | ( (unsigned long)( fbmask ) << 32 ) )

// the SDK's GIF tag, PRIM and XYZ packers (written from the SDK's documented interface: no SDK headers are
// available)
#define SCE_GIF_SET_TAG( nloop, eop, pre, prim, flg, nreg ) \
    ( (unsigned long)( nloop ) | ( (unsigned long)( eop ) << 15 ) | ( (unsigned long)( pre ) << 46 ) \
        | ( (unsigned long)( prim ) << 47 ) | ( (unsigned long)( flg ) << 58 ) | ( (unsigned long)( nreg ) << 60 ) )
#define SCE_GS_SET_PRIM( prim, iip, tme, fge, abe, aa1, fst, ctxt, fix ) \
    ( (unsigned long)( prim ) | ( (unsigned long)( iip ) << 3 ) | ( (unsigned long)( tme ) << 4 ) \
        | ( (unsigned long)( fge ) << 5 ) | ( (unsigned long)( abe ) << 6 ) | ( (unsigned long)( aa1 ) << 7 ) \
        | ( (unsigned long)( fst ) << 8 ) | ( (unsigned long)( ctxt ) << 9 ) | ( (unsigned long)( fix ) << 10 ) )
#define SCE_GS_SET_SCISSOR( x0, x1, y0, y1 ) \
    ( (unsigned long)( x0 ) | ( (unsigned long)( x1 ) << 16 ) | ( (unsigned long)( y0 ) << 32 ) \
        | ( (unsigned long)( y1 ) << 48 ) )
#define SCE_GS_SET_UV( u, v ) ( (unsigned long)( u ) | ( (unsigned long)( v ) << 16 ) )
#define SCE_GS_SET_XYZ( x, y, z ) \
    ( (unsigned long)( x ) | ( (unsigned long)( y ) << 16 ) | ( (unsigned long)( z ) << 32 ) )

// invented name: the address of the frame buffer n swaps before the one shown last (0: the one being drawn);
// ccDma callbacks use it to patch a buffered frame into their packet as it is sent
static inline short ccGetFrameBuffAdrs( int n )
{
    int i = ( ccSys->page + 1 + n ) & 1;

    return ccSys->fbuffAdrs[i];
}

// invented names: a length in layer units as screen units, by the view's layer_screen scale
static inline float ccViewScreenX( ccView *view, float x )
{
    return view->layer_screen[0][0] * x;
}

static inline float ccViewScreenY( ccView *view, float y )
{
    return view->layer_screen[1][1] * y;
}

/*
================
ccRasterNoize::Init
================
*/
void ccRasterNoize::Init( ccLayer *l_layer )
{
    layer = l_layer;
    y = 0;
    h = ccFtoI0( ccViewScreenY( l_layer->view, 24.0f ) ) >> 4;
    color = 0x80000000;
    if ( h > 32 )
    {
        h = 32;
    }
    SetNoize( 32 );
}

/*
================
ccRasterNoize::SetYH
================
*/
void ccRasterNoize::SetYH( int l_y, int l_h )
{
    y = ccFtoI0( ccViewScreenY( layer->view, l_y ) ) >> 4;
    h = ccFtoI0( ccViewScreenY( layer->view, l_h ) ) >> 4;
    if ( h > 32 )
    {
        h = 32;
    }
}

/*
================
ccRasterNoize::SetY
================
*/
void ccRasterNoize::SetY( int l_y )
{
    y = ccFtoI0( ccViewScreenY( layer->view, l_y ) ) >> 4;
}

/*
================
ccRasterNoize::SetTex
================
*/
void ccRasterNoize::SetTex( unsigned int fx, unsigned int fy )
{
    tpsm = ccSys->fbuffType;
    tbp0 = ccGetBuffAdrs( ccSys->fbuffType, fx, fy );
}

/*
================
ccRasterNoize::SetNoize
================
*/
void ccRasterNoize::SetNoize( int max )
{
    int i;

    max = ccFtoI0( ccViewScreenX( layer->view, max ) );
    for ( i = 0; i < h; i++ )
    {
        ampli[i] = rand() % ( max << 1 ) - max;
    }
}

/*
================
ccDrawPacket::GetCheckWork
================
*/
// invented name, as sysdl.cpp's: no out-of-line copy survives; the body belongs in sysdl.h
inline void *ccDrawPacket::GetCheckWork( int size, ccDrawPacketTag * &grpRoot, int csize1 )
{
    ccDrawPacketTag *tag;
    unsigned char *adrs;

    if ( !csize1 || csize1 < size )
    {
        return SearchFreeWork( size, grpRoot, csize1 );
    }
    if ( checkRoot != &grpRoot )
    {
        tag = (ccDrawPacketTag *)checkAdrs;
        int need = size + sizeof( ccDrawPacketTag );

        csize1 += sizeof( ccDrawPacketTag );
        adrs = checkAdrs + need;
        checkTag->size = checkAdrs - (unsigned char *)checkTag;
        tag->size = csize1;
        csize1 -= need;
        tag->grpRootPtr = &grpRoot;
        tag->next = grpRoot;
        grpRoot = tag;
        if ( (unsigned int)csize1 <= sizeof( ccDrawPacketTag ) * 2 )
        {
            checkSize = 0;
        }
        else
        {
            checkAdrs = adrs;
            checkSize = csize1 - sizeof( ccDrawPacketTag );
            checkRoot = &grpRoot;
            checkTag = tag;
        }
        return tag + 1;
    }
    checkSize = csize1 - size;
    adrs = checkAdrs;
    checkAdrs = adrs + size;
    return adrs;
}

/*
================
ccDrawPacketCtrl::AddPacketFront
================
*/
// as fade.cpp, libcc3d.cpp and sprite.cpp define it (sysdl.h)
inline void ccDrawPacketCtrl::AddPacketFront( _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    _sceDmaTag *tag;

    if ( useGrp->dtag0 )
    {
        tag = tailTag;
        if ( ( 1 << ( tailTag->id >> 4 ) ) & 0x39 )
        {
            tag = tailTag + ( tailTag->qwc + 1 );
        }
        tag->next = useGrp->dtag0;
        useGrp->dtag0 = headTag;
    }
    else
    {
        useGrp->dtag0 = headTag;
        useGrp->dtag1 = tailTag;
    }
}

/*
================
ccDrawPacketCtrl::SwapGrp
================
*/
inline void ccDrawPacketCtrl::SwapGrp()
{
    ccDrawPacketTag *tag;

    drawGrp->dtag0 = 0;
    drawGrp->dtag1 = 0;
    for ( tag = drawGrp->grpRoot; tag; tag = tag->next )
    {
        tag->grpRootPtr = 0;
    }
    drawGrp->grpRoot = 0;
    useGrp = drawGrp;
    drawGrp = drawGrp == &grp[0] ? &grp[1] : &grp[0];
}

// invented name: links a tag list in behind tag
static inline void ccLinkPacketAfter( _sceDmaTag *tag, _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    if ( ( 1 << ( tag->id >> 4 ) ) & 0x39 )
    {
        tag += tag->qwc + 1;
    }
    if ( ( 1 << ( tailTag->id >> 4 ) ) & 0x39 )
    {
        tailTag += tailTag->qwc + 1;
    }
    tailTag->next = tag->next;
    tag->next = headTag;
}

// invented name: ccView::GetWindowPos as retail expands it here; the body belongs in sysview.h
static inline void ccViewWindowPos( ccView *view, int *pos )
{
    pos[0] = view->scissor.SCAX0 << 4;
    pos[1] = view->scissor.SCAY0 << 4;
    pos[2] = ( view->scissor.SCAX1 + 1 ) << 4;
    pos[3] = ( view->scissor.SCAY1 + 1 ) << 4;
}

// invented name: ccView::GetScreenClip( int * ) as retail expands it here; the body belongs in sysview.h
static inline void ccViewScreenClip( ccView *view, int *pos )
{
    sceVu0FVECTOR vec;

    vec[0] = view->bboxClipMin[0];
    vec[1] = view->bboxClipMin[1];
    vec[2] = view->bboxClipMax[0];
    vec[3] = view->bboxClipMax[1];
    sceVu0FTOI4Vector( pos, vec );
}

// invented name: a tag that counts qwc quadwords of data behind it
static inline _sceDmaTag *ccSetCntTag( _sceDmaTag *tag, int qwc )
{
    *(u_long128 *)tag = 0;
    tag->id = 0x20;
    tag->qwc = qwc;
    return tag;
}

// invented name: a tag pair the DMA interrupt calls func with data from (its first tag's next is 1); returns
// the second tag
static inline _sceDmaTag *ccSetFuncTag( ccDmaFuncTag *df, unsigned int func, void *data )
{
    *(u_long128 *)&df->dmaTag = 0;
    df->dmaTag.id = 0x70;
    df->dmaTag.qwc = 0;
    *(u_long128 *)&df->dmaTag2 = 0;
    df->dmaTag2.id = 0x20;
    df->dmaTag2.qwc = 0;
    df->dmaTag.next = (_sceDmaTag *)1;
    df->dmaTag2.p[0] = func;
    df->dmaTag2.p[1] = (unsigned int)data;
    return &df->dmaTag2;
}

/*
================
ccRasterNoize::MakePacket
================
*/
#ifdef NON_MATCHING // 001063d0 MakePacket__13ccRasterNoizeFv OPEN: 204 of 290 words, register: schedule and allocation of the packet constants and loop counters; retail keeps size1 apart (census)
void ccRasterNoize::MakePacket()
{
    struct packet_line0
    {
        sceGsUv uv0;
        unsigned long uv0Adrs;
        sceGsXyz xyz0;
        unsigned long xyz0Adrs;
        sceGsUv uv1;
        unsigned long uv1Adrs;
        sceGsXyz xyz1;
        unsigned long xyz1Adrs;
    };
    struct packet_g0
    {
        sceGsZbuf zbuf;
        unsigned long zbufAdrs;
        sceGsTest test;
        unsigned long testAdrs;
        sceGsTex0 tex0;
        unsigned long tex0Adrs;
        sceGsTex1 tex1;
        unsigned long tex1Adrs;
        sceGsClamp clamp;
        unsigned long clampAdrs;
        sceGsTexflush texflush;
        unsigned long texflushAdrs;
        sceGsRgbaq rgbaq;
        unsigned long rgbaqAdrs;
        packet_line0 line[0];
    };
    struct packet_v0
    {
        unsigned long gtag0[2];
        packet_g0 g0;
    };
    struct packet_p0
    {
        _sceDmaTag dtag0;
        packet_v0 v0;
    };
    int i;
    int w;
    int wpos[4];
    int spos[4];
    packet_p0 *pk0;
    unsigned int sizel0;
    unsigned int size1;
    unsigned int size0;

    sizel0 = h * sizeof( packet_line0 );
    size0 = sizel0 + sizeof( packet_p0 );
    size1 = h * 32 + 80;
    pk0 = (packet_p0 *)ccDrawPacket::GetCheckWork( size0 + size1, layer->packetCtrl.useGrp->grpRoot,
                                                   ccDrawPacket::checkSize );
    if ( pk0 )
    {
        ccViewWindowPos( layer->view, wpos );
        ccViewScreenClip( layer->view, spos );
        w = wpos[2] - wpos[0];
        *(u_long128 *)&pk0->dtag0 = 0;
        pk0->dtag0.id = 0x20;
        pk0->dtag0.qwc = ( size0 - 16 ) >> 4;
        pk0->dtag0.p[0] = 0x13000000;
        pk0->dtag0.p[1] = ( sizel0 + 128 ) >> 4 | 0x51000000;
        pk0->v0.gtag0[0] = SCE_GIF_SET_TAG( ( sizel0 + 112 ) >> 4, 1, 1, SCE_GS_SET_PRIM( 6, 0, 1, 0, 0, 0, 1, 0, 0 ),
                                            0, 1 );
        pk0->v0.gtag0[1] = 14;
        *(unsigned long *)&pk0->v0.g0.zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
        pk0->v0.g0.zbufAdrs = 0x4e;
        *(unsigned long *)&pk0->v0.g0.test = 0x30000;
        pk0->v0.g0.testAdrs = 0x47;
        *(unsigned long *)&pk0->v0.g0.tex0 = SCE_GS_SET_TEX0( tbp0, 8, tpsm, 9, 9, 0, 0, 0, 0, 0, 0, 0 );
        pk0->v0.g0.tex0Adrs = 6;
        *(unsigned long *)&pk0->v0.g0.tex1 = 0;
        pk0->v0.g0.tex1Adrs = 0x14;
        *(unsigned long *)&pk0->v0.g0.clamp = 0;
        pk0->v0.g0.clampAdrs = 8;
        *(unsigned long *)&pk0->v0.g0.texflush = 0;
        pk0->v0.g0.texflushAdrs = 0x3f;
        *(unsigned long *)&pk0->v0.g0.rgbaq = 0x80808080UL;
        pk0->v0.g0.rgbaqAdrs = 1;
        for ( i = 0; i < h; i++ )
        {
            *(unsigned long *)&pk0->v0.g0.line[i].uv0 = SCE_GS_SET_UV( 0, ( y + i ) << 4 );
            pk0->v0.g0.line[i].uv0Adrs = 3;
            *(unsigned long *)&pk0->v0.g0.line[i].xyz0 =
                SCE_GS_SET_XYZ( spos[0] + ampli[i], spos[1] + ( ( y + i ) << 4 ), 0xffffffff );
            pk0->v0.g0.line[i].xyz0Adrs = 0xd;
            *(unsigned long *)&pk0->v0.g0.line[i].uv1 = SCE_GS_SET_UV( w, ( y + i + 1 ) << 4 );
            pk0->v0.g0.line[i].uv1Adrs = 3;
            *(unsigned long *)&pk0->v0.g0.line[i].xyz1 =
                SCE_GS_SET_XYZ( spos[2] + ampli[i], spos[1] + ( ( y + i + 1 ) << 4 ), 0xffffffff );
            pk0->v0.g0.line[i].xyz1Adrs = 5;
        }
        layer->packetCtrl.AddPacketFront( &pk0->dtag0, &pk0->dtag0 );
        wpos[1] += y << 4;
        wpos[3] = wpos[1] + 512;
        ccMakePacketDrawBuffTrans( tbp0, 8, tpsm, 512, 32, wpos, layer );
    }
}
#endif

/*
================
ccBufferReverce::ccBufferReverce
================
*/
ccBufferReverce::ccBufferReverce()
{
    Init();
}

/*
================
ccBufferReverce::Init
================
*/
void ccBufferReverce::Init()
{
}

/*
================
ccBufferReverce::MakePacket
================
*/
void ccBufferReverce::MakePacket()
{
    struct packet_g0
    {
        sceGsZbuf zbuf;
        unsigned long zbufAdrs;
        sceGsAlpha test;
        unsigned long testAdrs;
        sceGsAlpha alpha;
        unsigned long alphaAdrs;
        sceGsRgbaq rgbaq;
        unsigned long rgbaqAdrs;
        sceGsXyz xyz0;
        unsigned long xyz0Adrs;
        sceGsXyz xyz1;
        unsigned long xyz1Adrs;
    };
    struct packet_v0
    {
        unsigned long gtag0[2];
        packet_g0 g0;
    };
    struct packet_d0
    {
        packet_v0 v0;
    };
    struct packet_p0
    {
        _sceDmaTag dtag0;
        packet_d0 d0;
    };
    int pos[4];
    packet_p0 *pk;
    ccLayer *layer;

    layer = ccLayer::active;
    pk = (packet_p0 *)ccDrawPacket::GetCheckWork( sizeof( packet_p0 ), layer->packetCtrl.useGrp->grpRoot,
                                                  ccDrawPacket::checkSize );
    if ( pk )
    {
        *(u_long128 *)&pk->dtag0 = 0;
        pk->dtag0.id = 0x20;
        pk->dtag0.qwc = 7;
        pk->dtag0.p[0] = 0x13000000;
        pk->dtag0.p[1] = 0x51000007;
        pk->d0.v0.gtag0[0] = SCE_GIF_SET_TAG( 6, 1, 1, SCE_GS_SET_PRIM( 6, 0, 0, 0, 1, 0, 1, 0, 0 ), 0, 1 );
        pk->d0.v0.gtag0[1] = 14;
        ccViewScreenClip( layer->view, pos );
        *(unsigned long *)&pk->d0.v0.g0.zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
        pk->d0.v0.g0.zbufAdrs = 0x4e;
        *(unsigned long *)&pk->d0.v0.g0.test = 0x1001;
        pk->d0.v0.g0.testAdrs = 0x47;
        *(unsigned long *)&pk->d0.v0.g0.alpha = 0x80000000a4UL;
        pk->d0.v0.g0.alphaAdrs = 0x42;
        *(unsigned long *)&pk->d0.v0.g0.rgbaq = 0x3f80000080ffffffUL;
        pk->d0.v0.g0.rgbaqAdrs = 1;
        *(unsigned long *)&pk->d0.v0.g0.xyz0 = SCE_GS_SET_XYZ( pos[0], pos[1], 0xffffffff );
        pk->d0.v0.g0.xyz0Adrs = 0xd;
        *(unsigned long *)&pk->d0.v0.g0.xyz1 = SCE_GS_SET_XYZ( pos[2], pos[3], 0xffffffff );
        pk->d0.v0.g0.xyz1Adrs = 5;
        layer->packetCtrl.AddPacketFront( &pk->dtag0, &pk->dtag0 );
    }
}

/*
================
ccBufferSampling::ccBufferSampling
================
*/
ccBufferSampling::ccBufferSampling()
{
    Init();
}

/*
================
ccBufferSampling::Init
================
*/
void ccBufferSampling::Init()
{
    z = 0.0f;
    sy = 1.0f;
    sx = 1.0f;
    cy = 0.0f;
    cx = 0.0f;
    oy = 0.0f;
    ox = 0.0f;
    roll = 0.0f;
    color = 0x80808080;
    page = 0;
    blend = 0;
    *(unsigned long *)&clamp = 5;
    texuse = 0;
    tw = 7;
    th = 7;
    tbp = ccGetBuffAdrs( 0, 896, 0 );
    psm = 0;
}

/*
================
ccBufferSampling::SetReflex
================
*/
void ccBufferSampling::SetReflex( float scale, float r, unsigned int abgr )
{
    *(unsigned long *)&clamp = 5;
    z = 0.0f;
    page = 1;
    sy = scale;
    sx = scale;
    cy = 0.0f;
    cx = 0.0f;
    oy = 0.0f;
    ox = 0.0f;
    roll = r;
    color = abgr;
    blend = 0;
}

/*
================
ccBufferSampling::SetShade
================
*/
void ccBufferSampling::SetShade( int blockSize, float zpos, unsigned int abgr )
{
    long maxw = blockSize >> 1;

    *(unsigned long *)&clamp = SCE_GS_SET_CLAMP( 3, 3, 1024 - blockSize, maxw, 1024 - blockSize, maxw );
    z = zpos;
    page = 0;
    sy = 1.0f;
    sx = 1.0f;
    cy = 0.0f;
    cx = 0.0f;
    oy = 0.0f;
    ox = 0.0f;
    roll = 0.0f;
    color = abgr;
    blend = 0;
    texuse = 0;
}

/*
================
ccBufferSampling::SetShade
================
*/
void ccBufferSampling::SetShade( int _psm, int fx, int fy, int _tw, int _th, float zpos, unsigned int abgr )
{
    *(unsigned long *)&clamp = 5;
    z = zpos;
    page = 0;
    sy = 1.0f;
    sx = 1.0f;
    cy = 0.0f;
    cx = 0.0f;
    oy = 0.0f;
    ox = 0.0f;
    roll = 0.0f;
    color = abgr;
    blend = 0;
    tbp = ccGetBuffAdrs( psm, fx, fy );
    psm = _psm;
    tw = _tw;
    th = _th;
    texuse = 1;
}

// invented name: the frame buffer a sampling pass reads, from the pass's number
static inline short ccGetSamplingBuffAdrs( int n )
{
    return ccGetFrameBuffAdrs( ++n );
}

/*
================
iFuncBuffSampling0
================
*/
#ifdef NON_MATCHING // 00106d20 iFuncBuffSampling0__FP9bsPacket0 MATCH-PENDING: R17, ccGetSamplingBuffAdrs steps its own copy of n only to fix the order of the sum
static void iFuncBuffSampling0( bsPacket0 *pk0 )
{
    *(unsigned long *)&pk0->bs0.tex0 = SCE_GS_SET_TEX0( ccGetSamplingBuffAdrs( *(int *)&pk0->bs0.texflush ), 8, 0, 9, 9,
                                                        0, 0, 0, 0, 0, 0, 0 );
}
#endif

/*
================
iFuncBuffSampling1
================
*/
#ifdef NON_MATCHING // 00106d70 iFuncBuffSampling1__FP9bsPacket1 OPEN: 4 of 21 words, order: retail loads the texflush word before ccSys
static void iFuncBuffSampling1( bsPacket1 *pk1 )
{
    unsigned long tbp;

    tbp = ccGetSamplingBuffAdrs( *(int *)&pk1->bs1.texflush );
    *(unsigned long *)&pk1->bs1.tex0 = SCE_GS_SET_TEX0( tbp, 8, 0, 9, 9, 0, 0, 0, 0, 0, 0, 0 );
    *(unsigned long *)&pk1->bs2.frame1 = SCE_GS_SET_FRAME( tbp >> 5, 8, 0, 0 );
}
#endif

// the scratch-pad work of MakePacket
struct S
{   // size 0xb0
    int wpos[4];                                 // 0x00
    float spos[4];                               // 0x10
    float m0[4][4];                              // 0x20
    float v0[4];                                 // 0x60
    float v1[4];                                 // 0x70
    float v2[4];                                 // 0x80
    float v3[4];                                 // 0x90
    int i0[4];                                   // 0xa0
};

// invented name: ccView::GetScreenClip( float * ) as retail expands it here; the body belongs in sysview.h
static inline void ccViewScreenClipF( ccView *view, float *pos )
{
    pos[0] = view->bboxClipMin[0];
    pos[1] = view->bboxClipMin[1];
    pos[2] = view->bboxClipMax[0];
    pos[3] = view->bboxClipMax[1];
}

/*
================
ccBufferSampling::MakePacket
================
*/
#ifdef NON_MATCHING // 00106dd0 MakePacket__16ccBufferSamplingFP7ccLayer OPEN: 244 of 1228 words, register: schedule and allocation of the scratch-pad pointer, the mask constants and the tag values
void ccBufferSampling::MakePacket( ccLayer *layer )
{
    ccView *view;

    view = layer->view;
    if ( texuse )
    {
        bsPacket1 *pk1;

        pk1 = (bsPacket1 *)ccDrawPacket::GetCheckWork( sizeof( bsPacket1 ), layer->packetCtrl.useGrp->grpRoot,
                                                       ccDrawPacket::checkSize );
        if ( pk1 )
        {
            ccBufferSamplingPacket1 *bs1;
            ccBufferSamplingPacket2 *bs2;
            int ih;
            int iw;
            S *s;
            float w;
            float h;
            int thw;

            _sceDmaTag *tag2 = ccSetCntTag( &pk1->bs2.nextTag, 19 );
            layer->packetCtrl.AddPacketFront( &pk1->bs2.nextTag, tag2 );
            _sceDmaTag *tag1 = ccSetCntTag( &pk1->bs1.nextTag, 22 );
            layer->packetCtrl.AddPacketFront( &pk1->bs1.nextTag, tag1 );

            s = (S *)ccSys->spadAdrs;
            ccSys->spadAdrs += sizeof( S );
            bs1 = &pk1->bs1;
            bs2 = &pk1->bs2;
            ccViewWindowPos( view, s->wpos );
            ccViewScreenClipF( view, s->spos );

            pk1->bs1.box[0].uv.U = pk1->bs1.box[2].uv.U = s->wpos[0];
            pk1->bs1.box[1].uv.U = pk1->bs1.box[3].uv.U = s->wpos[2];
            pk1->bs1.box[0].uv.V = pk1->bs1.box[1].uv.V = s->wpos[1];
            pk1->bs1.box[2].uv.V = pk1->bs1.box[3].uv.V = s->wpos[3];
            pk1->bs1.box[0].uvaddr = pk1->bs1.box[1].uvaddr = pk1->bs1.box[2].uvaddr = pk1->bs1.box[3].uvaddr = 3;
            iw = ( 1 << tw ) << 4;
            ih = ( 1 << th ) << 4;
            pk1->bs1.box[0].xyz.Z = pk1->bs1.box[1].xyz.Z = pk1->bs1.box[2].xyz.Z = pk1->bs1.box[3].xyz.Z = 0xffffffff;
            pk1->bs1.box[0].xyz.X = pk1->bs1.box[2].xyz.X = 8;
            pk1->bs1.box[1].xyz.X = pk1->bs1.box[3].xyz.X = iw + 8;
            pk1->bs1.box[0].xyz.Y = pk1->bs1.box[1].xyz.Y = 8;
            pk1->bs1.box[2].xyz.Y = pk1->bs1.box[3].xyz.Y = ih + 8;
            pk1->bs1.box[0].xyzaddr = pk1->bs1.box[1].xyzaddr = 0xd;
            pk1->bs1.box[2].xyzaddr = pk1->bs1.box[3].xyzaddr = 5;

            pk1->bs2.box[0].uv.U = pk1->bs2.box[2].uv.U = 0;
            pk1->bs2.box[1].uv.U = pk1->bs2.box[3].uv.U = iw;
            pk1->bs2.box[0].uv.V = pk1->bs2.box[1].uv.V = 0;
            pk1->bs2.box[2].uv.V = pk1->bs2.box[3].uv.V = ih;
            pk1->bs2.box[0].uvaddr = pk1->bs2.box[1].uvaddr = pk1->bs2.box[2].uvaddr = pk1->bs2.box[3].uvaddr = 3;

            sceVu0UnitMatrix( s->m0 );
            w = s->spos[2] - s->spos[0];
            h = s->spos[3] - s->spos[1];
            s->m0[0][0] = 8.0f * ( sx * w );
            s->m0[1][1] = 8.0 * ( sy * h );
            sceVu0RotMatrixZ( s->m0, s->m0, roll );
            s->m0[3][0] = 8.0f * ( s->spos[2] + s->spos[0] ) + w * ox;
            s->m0[3][1] = 8.0f * ( s->spos[3] + s->spos[1] ) + h * oy;
            s->v0[0] = s->v2[0] = -1.0f - cx;
            s->v1[0] = s->v3[0] = 1.0f - cx;
            s->v0[1] = s->v1[1] = -1.0f - cy;
            s->v2[1] = s->v3[1] = 1.0f - cy;
            s->v0[2] = s->v1[2] = s->v2[2] = s->v3[2] = 0.0f;
            s->v0[3] = s->v1[3] = s->v2[3] = s->v3[3] = 1.0f;
            sceVu0ApplyMatrix( s->v0, s->m0, s->v0 );
            sceVu0ApplyMatrix( s->v1, s->m0, s->v1 );
            sceVu0ApplyMatrix( s->v2, s->m0, s->v2 );
            sceVu0ApplyMatrix( s->v3, s->m0, s->v3 );
            sceVu0FTOI0Vector( s->i0, s->v0 );
            bs2->box[0].xyz.X = s->i0[0] - 8;
            bs2->box[0].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector( s->i0, s->v1 );
            bs2->box[1].xyz.X = s->i0[0] - 8;
            bs2->box[1].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector( s->i0, s->v2 );
            bs2->box[2].xyz.X = s->i0[0] - 8;
            bs2->box[2].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector( s->i0, s->v3 );
            bs2->box[3].xyz.X = s->i0[0] - 8;
            bs2->box[3].xyz.Y = s->i0[1] - 8;
            s->v0[0] = 0.0f;
            s->v0[1] = 0.0f;
            s->v0[2] = z;
            s->v0[3] = 1.0f;
            sceVu0ApplyMatrix( s->v0, view->view_screen, s->v0 );
            s->v0[2] /= s->v0[3];
            sceVu0FTOI4Vector( s->i0, s->v0 );
            bs2->box[0].xyz.Z = bs2->box[1].xyz.Z = bs2->box[2].xyz.Z = bs2->box[3].xyz.Z = (unsigned int)s->i0[2];
            ccSys->spadAdrs = (unsigned int)s;
            bs2->box[0].xyzaddr = bs2->box[1].xyzaddr = 0xd;
            bs2->box[2].xyzaddr = bs2->box[3].xyzaddr = 5;

            thw = ( 1 << tw ) >> 6;
            if ( !thw )
            {
                thw = 1;
            }

            bs1->nextTag.p[0] = 0x11000000;
            bs1->nextTag.p[1] = bs1->nextTag.qwc | 0x50000000;
            ( (unsigned long *)&bs1->giftag )[0] = SCE_GIF_SET_TAG( bs1->nextTag.qwc - 1, 1, 1,
                                                                   SCE_GS_SET_PRIM( 4, 0, 1, 0, 0, 0, 1, 1, 0 ), 0, 1 );
            ( (unsigned long *)&bs1->giftag )[1] = 14;
            *(unsigned long *)&bs1->pabe = 0;
            bs1->pabeaddr = 0x49;
            *(unsigned long *)&bs1->fba1 = 1;
            bs1->fba1addr = 0x4b;
            *(unsigned long *)&bs1->texa = 0x7f | 1 << 15 | (unsigned long)0x81 << 32;
            bs1->texaaddr = 0x3b;
            *(unsigned long *)&bs1->texflush = page;
            bs1->texflushaddr = 0x3f;
            *(unsigned long *)&bs1->tex0 = SCE_GS_SET_TEX0( ccGetFrameBuffAdrs( page ), 8, 0, 9, 9, 0, 0, 0, 0, 0, 0,
                                                            0 );
            bs1->tex0addr = 7;
            *(unsigned long *)&bs1->tex1 = 0x60;
            bs1->tex1addr = 0x15;
            *(unsigned long *)&bs1->clamp1 = 5;
            bs1->clamp1addr = 9;
            *(unsigned long *)&bs1->test = 0;
            bs1->testaddr = 0x48;
            *(unsigned long *)&bs1->rgbaq = 0x3f80000080808080UL;
            bs1->rgbaqaddr = 1;
            *(unsigned long *)&bs1->xyoffs = 16 | (unsigned long)16 << 32;
            bs1->xyoffsaddr = 0x19;
            *(unsigned long *)&bs1->scissor = SCE_GS_SET_SCISSOR( 0, ( 1 << tw ) - 1, 0, ( 1 << th ) - 1 );
            bs1->scissoraddr = 0x41;
            *(unsigned long *)&bs1->zbuf = (unsigned long)1 << 32;
            bs1->zbufaddr = 0x4f;
            *(unsigned long *)&bs1->frame1 = SCE_GS_SET_FRAME( tbp / 32, thw, psm, 0 );
            bs1->frame1addr = 0x4d;

            bs2->nextTag.p[0] = 0x11000000;
            bs2->nextTag.p[1] = bs2->nextTag.qwc | 0x50000000;
            ( (unsigned long *)&bs2->giftag )[0] = SCE_GIF_SET_TAG( bs2->nextTag.qwc - 1, 1, 1,
                                                                   SCE_GS_SET_PRIM( 4, 0, 1, 0, 1, 0, 1, 0, 0 ), 0, 1 );
            ( (unsigned long *)&bs2->giftag )[1] = 14;
            *(unsigned long *)&bs2->fba1 = 1;
            bs2->fba1addr = 0x4a;
            *(unsigned long *)&bs2->texflush = 0;
            bs2->texflushaddr = 0x3f;
            *(unsigned long *)&bs2->tex0 = SCE_GS_SET_TEX0( tbp, thw, psm, tw, th, 0, 0, 0, 0, 0, 0, 0 );
            bs2->tex0addr = 6;
            *(unsigned long *)&bs2->tex1 = 0x60;
            bs2->tex1addr = 0x14;
            *(unsigned long *)&bs2->clamp1 = *(unsigned long *)&clamp;
            bs2->clamp1addr = 8;
            *(unsigned long *)&bs2->alpha1 = alphaBlendTbl[blend];
            bs2->alpha1addr = 0x42;
            *(unsigned long *)&bs2->test = 0x51001;
            bs2->testaddr = 0x47;
            *(unsigned long *)&bs2->rgbaq = color | (unsigned long)0x3f800000 << 32;
            bs2->rgbaqaddr = 1;
            *(unsigned long *)&bs2->zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
            bs2->zbufaddr = 0x4e;
            *(unsigned long *)&bs2->frame1 = SCE_GS_SET_FRAME( ccGetFrameBuffAdrs( page ) / 32, 8, 0, 0 );
            bs2->frame1addr = 0x7f;

            _sceDmaTag *tail = ccSetFuncTag( &pk1->df, (unsigned int)iFuncBuffSampling1, pk1 );
            layer->packetCtrl.AddPacketFront( &pk1->df.dmaTag, tail );
        }
    }
    else
    {
        bsPacket0 *pk0;

        pk0 = (bsPacket0 *)ccDrawPacket::GetCheckWork( sizeof( bsPacket0 ), layer->packetCtrl.useGrp->grpRoot,
                                                       ccDrawPacket::checkSize );
        if ( pk0 )
        {
            float w;
            float h;
            S *s;
            ccBufferSamplingPacket0 *bs0;

            _sceDmaTag *tag0 = ccSetCntTag( &pk0->bs0.nextTag, 20 );
            layer->packetCtrl.AddPacketFront( &pk0->bs0.nextTag, tag0 );

            s = (S *)ccSys->spadAdrs;
            ccSys->spadAdrs += sizeof( S );
            bs0 = &pk0->bs0;
            ccViewWindowPos( view, s->wpos );
            ccViewScreenClipF( view, s->spos );

            pk0->bs0.box[0].uv.U = pk0->bs0.box[2].uv.U = s->wpos[0];
            pk0->bs0.box[1].uv.U = pk0->bs0.box[3].uv.U = s->wpos[2];
            pk0->bs0.box[0].uv.V = pk0->bs0.box[1].uv.V = s->wpos[1];
            pk0->bs0.box[2].uv.V = pk0->bs0.box[3].uv.V = s->wpos[3];

            sceVu0UnitMatrix( s->m0 );
            w = s->spos[2] - s->spos[0];
            h = s->spos[3] - s->spos[1];
            s->m0[0][0] = 8.0f * ( sx * w );
            s->m0[1][1] = 8.0 * ( sy * h );
            sceVu0RotMatrixZ( s->m0, s->m0, roll );
            s->m0[3][0] = 8.0f * ( s->spos[2] + s->spos[0] ) + w * ox;
            s->m0[3][1] = 8.0f * ( s->spos[3] + s->spos[1] ) + h * oy;
            s->v0[0] = s->v2[0] = -1.0f - cx;
            s->v1[0] = s->v3[0] = 1.0f - cx;
            s->v0[1] = s->v1[1] = -1.0f - cy;
            s->v2[1] = s->v3[1] = 1.0f - cy;
            s->v0[2] = s->v1[2] = s->v2[2] = s->v3[2] = 0.0f;
            s->v0[3] = s->v1[3] = s->v2[3] = s->v3[3] = 1.0f;
            sceVu0ApplyMatrix( s->v0, s->m0, s->v0 );
            sceVu0ApplyMatrix( s->v1, s->m0, s->v1 );
            sceVu0ApplyMatrix( s->v2, s->m0, s->v2 );
            sceVu0ApplyMatrix( s->v3, s->m0, s->v3 );
            sceVu0FTOI0Vector( s->i0, s->v0 );
            bs0->box[0].xyz.X = s->i0[0] - 8;
            bs0->box[0].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector( s->i0, s->v1 );
            bs0->box[1].xyz.X = s->i0[0] - 8;
            bs0->box[1].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector( s->i0, s->v2 );
            bs0->box[2].xyz.X = s->i0[0] - 8;
            bs0->box[2].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector( s->i0, s->v3 );
            bs0->box[3].xyz.X = s->i0[0] - 8;
            bs0->box[3].xyz.Y = s->i0[1] - 8;
            s->v0[0] = 0.0f;
            s->v0[1] = 0.0f;
            s->v0[2] = z;
            s->v0[3] = 1.0f;
            sceVu0ApplyMatrix( s->v0, view->view_screen, s->v0 );
            s->v0[2] /= s->v0[3];
            sceVu0FTOI4Vector( s->i0, s->v0 );
            bs0->box[0].xyz.Z = bs0->box[1].xyz.Z = bs0->box[2].xyz.Z = bs0->box[3].xyz.Z = (unsigned int)s->i0[2];
            ccSys->spadAdrs = (unsigned int)s;

            bs0->nextTag.p[0] = 0x11000000;
            bs0->nextTag.p[1] = bs0->nextTag.qwc | 0x50000000;
            ( (unsigned long *)&bs0->giftag )[0] = SCE_GIF_SET_TAG( bs0->nextTag.qwc - 1, 1, 1,
                                                                   SCE_GS_SET_PRIM( 4, 0, 1, 0, 1, 0, 1, 0, 0 ), 0, 1 );
            ( (unsigned long *)&bs0->giftag )[1] = 14;
            *(unsigned long *)&bs0->texflush = page;
            bs0->texflushaddr = 0x3f;
            *(unsigned long *)&bs0->tex0 = SCE_GS_SET_TEX0( ccGetFrameBuffAdrs( page ), 8, 0, 9, 9, 0, 0, 0, 0, 0, 0,
                                                            0 );
            bs0->tex0addr = 6;
            *(unsigned long *)&bs0->tex1 = 0x60;
            bs0->tex1addr = 0x14;
            *(unsigned long *)&bs0->clamp1 = *(unsigned long *)&clamp;
            bs0->clamp1addr = 8;
            *(unsigned long *)&bs0->alpha1 = alphaBlendTbl[blend];
            bs0->alpha1addr = 0x42;
            *(unsigned long *)&bs0->pabe = 0;
            bs0->pabeaddr = 0x49;
            *(unsigned long *)&bs0->texa = 0x7f | 1 << 15 | (unsigned long)0x81 << 32;
            bs0->texaaddr = 0x3b;
            *(unsigned long *)&bs0->rgbaq = color | (unsigned long)0x3f800000 << 32;
            bs0->rgbaqaddr = 1;
            *(unsigned long *)&bs0->fba1 = 1;
            bs0->fba1addr = 0x4a;
            *(unsigned long *)&bs0->zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
            bs0->zbufaddr = 0x4e;
            *(unsigned long *)&bs0->test = 0x51001;
            bs0->testaddr = 0x47;
            bs0->box[0].uvaddr = bs0->box[1].uvaddr = bs0->box[2].uvaddr = bs0->box[3].uvaddr = 3;
            bs0->box[0].xyzaddr = bs0->box[1].xyzaddr = 0xd;
            bs0->box[2].xyzaddr = bs0->box[3].xyzaddr = 5;

            _sceDmaTag *tail = ccSetFuncTag( &pk0->df, (unsigned int)iFuncBuffSampling0, pk0 );
            layer->packetCtrl.AddPacketFront( &pk0->df.dmaTag, tail );
        }
    }
}
#endif

/*
================
ccDLSortNode::StoreDLNode
================
*/
void ccDLSortNode::StoreDLNode( ccDrawPacketCtrl *packetCtrl )
{
    if ( front )
    {
        front->StoreDLNode( packetCtrl );
    }
    packetCtrl->AddPacketBack( headTag, tailTag );
    if ( back )
    {
        back->StoreDLNode( packetCtrl );
    }
}

// invented name: the next node of the sort buffer, filled
static inline ccDLSortNode *ccNewSortNode( float z, _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    ccDLSortNode *node = ccDLSort::buffNow++;

    node->z = z;
    node->front = 0;
    node->back = 0;
    node->headTag = headTag;
    node->tailTag = tailTag;
    return node;
}

/*
================
ccDLSort::Add
================
*/
#ifdef NON_MATCHING // 001081d0 Add__8ccDLSortFfP10_sceDmaTagP10_sceDmaTag OPEN: 27 of 35 words, order: retail leaves a nop in the delay slot after the buffer bound test, ours fills it from the fall-through
void ccDLSort::Add( float z, _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    ccDLSortNode *nxt;
    ccDLSortNode *now;

    if ( buffNow < buffEnd )
    {
        ccDLSortNode *node = ccNewSortNode( z, headTag, tailTag );

        if ( root )
        {
            nxt = root;
            do
            {
                now = nxt;
                if ( z > now->z )
                {
                    nxt = now->back;
                    if ( nxt == 0 )
                    {
                        now->back = node;
                    }
                }
                else
                {
                    nxt = now->front;
                    if ( nxt == 0 )
                    {
                        now->front = node;
                    }
                }
            } while ( nxt );
        }
        else
        {
            root = node;
        }
    }
}
#endif

#ifdef NON_MATCHING
// stand-in: ccView's constructor and destructor, inline in retail (ccLayer::Init, ~ccLayer and InitCCSys expand
// them); their bodies belong to ccView in sysview.h
static inline void ccViewSetClipZ( ccView *view, float zn, float zf, float divz )
{
    view->bboxClipMin[3] = zn;
    view->clipMin[3] = zn;
    view->bboxClipMax[3] = zf;
    view->clipMax[3] = zf;
    view->divZ = divz;
}

class ccViewObj : public ccView
{
public:
    ccViewObj()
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

    ~ccViewObj()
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
};
#endif

/*
================
ccDrawPacketCtrl::~ccDrawPacketCtrl
================
*/
// no out-of-line copy survives: ~ccLayer expands it
inline ccDrawPacketCtrl::~ccDrawPacketCtrl()
{
    ccDrawPacketTag *tag;
    ccDrawPacketTag **queued;

    for ( tag = useGrp->grpRoot; tag; tag = tag->next )
    {
        tag->grpRootPtr = 0;
    }
    tag = drawGrp->grpRoot;
    if ( tag )
    {
        queued = &ccDrawPacket::delGrpTbl[ccDrawPacket::delGrpNum];
        *queued = tag;
        for ( ; tag; tag = tag->next )
        {
            tag->grpRootPtr = queued;
        }
        ccDrawPacket::delGrpNum++;
    }
}

/*
================
ccLayer::Init
================
*/
#ifdef NON_MATCHING // 00108260 Init__7ccLayerFsP6ccView OPEN: 28 of 89 words, size: needs ccView's inline constructor (sysview.h); the stand-in loads SetFrame's cx and h in the other order and lacks a move of the new view
void ccLayer::Init( short pri, ccView *view )
{
    if ( view )
    {
        this->view = view;
        viewFlag = 0;
    }
    else
    {
        this->view = new ccViewObj;
        viewFlag = 1;
    }
    priority = pri;
    flipFlag = 0;
    Add();
    page = 1;
    Refresh();
}
#endif

/*
================
ccLayer::~ccLayer
================
*/
#ifdef NON_MATCHING // 001083d0 __dt__7ccLayerFv MATCH-PENDING: R1, ccViewObj stands in for ccView's inline destructor, which belongs in sysview.h
ccLayer::~ccLayer()
{
    Del();
    if ( active == this )
    {
        active = &sysLayer;
    }
    if ( viewFlag )
    {
        delete (ccViewObj *)view;
    }
}
#endif

/*
================
ccLayer::Refresh
================
*/
void ccLayer::Refresh()
{
    sort.root = 0;
    if ( flipFlag == 0 )
    {
        page = ( page + 1 ) & 1;
    }
}

/*
================
ccLayer::AddAll
================
*/
void ccLayer::AddAll( _sceDmaTag *tag )
{
    ccLayer_Packet *pk;
    ccLayer *now;

    for ( now = root; now; now = now->next )
    {
        if ( now->sort.root )
        {
            now->sort.root->StoreDLNode( &now->packetCtrl );
        }
        if ( now->flipFlag == 0 )
        {
            pk = (ccLayer_Packet *)ccDrawPacket::GetCheckWork( sizeof( ccLayer_Packet ),
                                                               now->packetCtrl.useGrp->grpRoot,
                                                               ccDrawPacket::checkSize );
            if ( pk )
            {
                *(u_long128 *)&pk->d0.nextTag = 0;
                pk->d0.nextTag.id = 0x20;
                pk->d0.nextTag.qwc = 2;
                pk->d0.nextTag.p[0] = 0x11000000;
                pk->d0.nextTag.p[1] = 0x50000002;
                ( (unsigned long *)&pk->d0.gifTag )[1] = 14;
                ( (unsigned long *)&pk->d0.gifTag )[0] = 0x1000000000008001UL;
                pk->d0.g0.scissorAdrs = 0x40;
                pk->d0.g0.scissor = now->view->scissor;
                now->packetCtrl.AddPacketFront( &pk->d0.nextTag, &pk->d0.nextTag );
            }
            now->packetCtrl.SwapGrp();
        }
        if ( now->packetCtrl.drawGrp->dtag0 )
        {
            ccLinkPacketAfter( tag, now->packetCtrl.drawGrp->dtag0, now->packetCtrl.drawGrp->dtag1 );
        }
    }
}

// invented names: hide or show every layer but the num in tbl once more
static inline void IncFlipFlag( ccLayer *l )
{
    if ( ++l->flipFlag > 126 )
    {
        l->flipFlag = 126;
    }
}

static inline void ccLayerOffFlipExcept( ccLayer **tbl, int num )
{
    ccLayer *now;
    ccLayer **p;

    for ( now = ccLayer::root; now; now = now->next )
    {
        for ( p = tbl; p < tbl + num; p++ )
        {
            if ( now == *p )
            {
                goto next;
            }
        }
        IncFlipFlag( now );
    next:;
    }
}

static inline void ccLayerOnFlipExcept( ccLayer **tbl, int num )
{
    ccLayer *now;
    ccLayer **p;

    for ( now = ccLayer::root; now; now = now->next )
    {
        for ( p = tbl; p < tbl + num; p++ )
        {
            if ( now == *p )
            {
                goto next;
            }
        }
        DecFlipFlag( now );
    next:;
    }
}

/*
================
ccLayer::OffFlipExcept
================
*/
void ccLayer::OffFlipExcept()
{
    ccLayer *tbl[1];

    tbl[0] = this;
    ccLayerOffFlipExcept( tbl, 1 );
}

/*
================
ccLayer::OnFlipExcept
================
*/
void ccLayer::OnFlipExcept()
{
    ccLayer *tbl[1];

    tbl[0] = this;
    ccLayerOnFlipExcept( tbl, 1 );
}

/*
================
ccLayer::Add
================
*/
void ccLayer::Add()
{
    ccLayer *old;
    ccLayer *now;

    // next is the first member, so the list head stands in as the first link
    old = (ccLayer *)&root;
    now = old->next;
    while ( now )
    {
        if ( now->priority < priority )
        {
            break;
        }
        old = now;
        now = now->next;
    }
    next = old->next;
    old->next = this;
}

/*
================
ccLayer::Del
================
*/
void ccLayer::Del()
{
    ccLayer *now;
    ccLayer *old;

    // next is the first member, so the list head stands in as the first link
    old = (ccLayer *)&root;
    now = old->next;
    while ( now )
    {
        if ( now == this )
        {
            old->next = now->next;
            return;
        }
        old = now;
        now = now->next;
    }
}

/*
================
iFuncDrawBuffTrans
================
*/
static void iFuncDrawBuffTrans( BuffTransPacket *pk )
{
    *(unsigned long *)&pk->d0.vif0.gif0.tex0 = SCE_GS_SET_TEX0( ccGetFrameBuffAdrs( 1 ), 8, ccSys->fbuffType, 9, 9,
                                                                0, 0, 0, 0, 0, 0, 0 );
}

/*
================
ccMakePacketDrawBuffTrans
================
*/
void *ccMakePacketDrawBuffTrans( unsigned int tbp0, unsigned int tbw, unsigned int tpsm, unsigned int texw, unsigned int texh, int *wpos, ccLayer *layer )
{
    BuffTransPacket *pk;

    pk = (BuffTransPacket *)ccDrawPacket::GetCheckWork( sizeof( BuffTransPacket ), layer->packetCtrl.useGrp->grpRoot,
                                                        ccDrawPacket::checkSize );
    if ( pk )
    {
        _sceDmaTag *tag = ccSetCntTag( &pk->d0.nextTag, 16 );

        layer->packetCtrl.AddPacketFront( &pk->d0.nextTag, tag );
        _sceDmaTag *tail = ccSetFuncTag( &pk->df, (unsigned int)iFuncDrawBuffTrans, pk );

        layer->packetCtrl.AddPacketFront( &pk->df.dmaTag, tail );
        pk->d0.nextTag.p[0] = 0;
        pk->d0.nextTag.p[1] = 0;
        pk->d0.vif0Tag[0] = 0;
        pk->d0.vif0Tag[1] = 0;
        pk->d0.vif0Tag[2] = 0x13000000;
        pk->d0.vif0Tag[3] = 0x5100000f;
        ( (unsigned long *)&pk->d0.vif0.gif0Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        ( (unsigned long *)&pk->d0.vif0.gif0Tag )[0] = SCE_GIF_SET_TAG( 1, 1, 1, SCE_GS_SET_PRIM( 6, 0, 1, 0, 0, 0,
                                                                                                  1, 1, 0 ), 0, 14 );
        *(unsigned long *)&pk->d0.vif0.gif0.frame = SCE_GS_SET_FRAME( tbp0 >> 5, tbw, tpsm, 0 );
        pk->d0.vif0.gif0.framea = 0x4d;
        *(unsigned long *)&pk->d0.vif0.gif0.scissor = SCE_GS_SET_SCISSOR( 0, texw - 1, 0, texh - 1 );
        pk->d0.vif0.gif0.scissora = 0x41;
        *(unsigned long *)&pk->d0.vif0.gif0.xyoffset = 0;
        pk->d0.vif0.gif0.xyoffseta = 0x19;
        *(unsigned long *)&pk->d0.vif0.gif0.test = 0x30000;
        pk->d0.vif0.gif0.testa = 0x48;
        *(unsigned long *)&pk->d0.vif0.gif0.zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
        pk->d0.vif0.gif0.zbufa = 0x4f;
        *(unsigned long *)&pk->d0.vif0.gif0.tex0 = SCE_GS_SET_TEX0( ccGetFrameBuffAdrs( 0 ), 8, ccSys->fbuffType,
                                                                    9, 9, 0, 0, 0, 0, 0, 0, 0 );
        pk->d0.vif0.gif0.tex0a = 7;
        *(unsigned long *)&pk->d0.vif0.gif0.tex1 = 0;
        pk->d0.vif0.gif0.tex1a = 0x15;
        *(unsigned long *)&pk->d0.vif0.gif0.clamp = 5;
        pk->d0.vif0.gif0.clampa = 9;
        *(unsigned long *)&pk->d0.vif0.gif0.texflush = 0;
        pk->d0.vif0.gif0.texflusha = 0x3f;
        *(unsigned long *)&pk->d0.vif0.gif0.rgbaq = 0x3f80000080808080UL;
        pk->d0.vif0.gif0.rgbaqa = 1;
        *(unsigned long *)&pk->d0.vif0.gif0.uv0 = SCE_GS_SET_UV( wpos[0], wpos[1] );
        pk->d0.vif0.gif0.uv0a = 3;
        *(unsigned long *)&pk->d0.vif0.gif0.xyz0 = 0;
        pk->d0.vif0.gif0.xyz0a = 0xd;
        *(unsigned long *)&pk->d0.vif0.gif0.uv1 = SCE_GS_SET_UV( wpos[2], wpos[3] );
        pk->d0.vif0.gif0.uv1a = 3;
        *(unsigned long *)&pk->d0.vif0.gif0.xyz1 = SCE_GS_SET_XYZ( texw << 4, texh << 4, 0 );
        pk->d0.vif0.gif0.xyz1a = 5;
    }
    return pk;
}

// invented name, as sprite.cpp's: a texture's TEX0 with the CLUT's taken from its index, or def while the index
// has no chunk
static inline unsigned long ccGetTexClutTex0( ccTexChunk *tc, unsigned long def )
{
    return ( ccIndexChunk( tc->clutIndex )
                 ? *(unsigned long *)&tc->tex0 | *(unsigned long *)&( (ccClutChunk *)ccIndexChunk( tc->clutIndex ) )->tex0
                 : *(unsigned long *)&tc->tex0 )
        | def;
}

// invented name: a buffer transfer's drawing colour and its sprite's two corners, over the view's window
static inline void ccSetBuffTransUV( BuffTransGif0 *gif0, ccView *view )
{
    int wpos[4];

    ccViewWindowPos( view, wpos );
    *(unsigned long *)&gif0->rgbaq = 0x3f80000080808080UL;
    gif0->rgbaqa = 1;
    *(unsigned long *)&gif0->uv0 = SCE_GS_SET_UV( wpos[0], wpos[1] );
    gif0->uv0a = 3;
    *(unsigned long *)&gif0->xyz0 = 0;
    gif0->xyz0a = 0xd;
    *(unsigned long *)&gif0->uv1 = SCE_GS_SET_UV( wpos[2], wpos[3] );
    gif0->uv1a = 3;
}

/*
================
ccLayer::MakePacketDrawBuffTrans
================
*/
void ccLayer::MakePacketDrawBuffTrans( ccTexChunk *texChunk )
{
    sceGsTex0 tex0;
    BuffTransPacket *pk;

    pk = (BuffTransPacket *)ccDrawPacket::GetCheckWork( sizeof( BuffTransPacket ), packetCtrl.useGrp->grpRoot,
                                                        ccDrawPacket::checkSize );
    if ( pk )
    {
        _sceDmaTag *tag = ccSetCntTag( &pk->d0.nextTag, 16 );

        packetCtrl.AddPacketFront( &pk->d0.nextTag, tag );
        _sceDmaTag *tail = ccSetFuncTag( &pk->df, (unsigned int)iFuncDrawBuffTrans, pk );

        packetCtrl.AddPacketFront( &pk->df.dmaTag, tail );
        pk->d0.nextTag.p[0] = 0;
        pk->d0.nextTag.p[1] = 0;
        pk->d0.vif0Tag[0] = 0;
        pk->d0.vif0Tag[1] = 0;
        pk->d0.vif0Tag[2] = 0x13000000;
        pk->d0.vif0Tag[3] = 0x5100000f;
        ( (unsigned long *)&pk->d0.vif0.gif0Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        ( (unsigned long *)&pk->d0.vif0.gif0Tag )[0] = SCE_GIF_SET_TAG( 1, 1, 1, SCE_GS_SET_PRIM( 6, 0, 1, 0, 0, 0,
                                                                                                  1, 1, 0 ), 0, 14 );
        *(unsigned long *)&tex0 = ccGetTexClutTex0( texChunk, 0 );
        *(unsigned long *)&pk->d0.vif0.gif0.frame = SCE_GS_SET_FRAME( tex0.TBP0 / 32, tex0.TBW, tex0.PSM, 0 );
        pk->d0.vif0.gif0.framea = 0x4d;
        *(unsigned long *)&pk->d0.vif0.gif0.scissor = SCE_GS_SET_SCISSOR( 0, texChunk->w - 1, 0, texChunk->h - 1 );
        pk->d0.vif0.gif0.scissora = 0x41;
        *(unsigned long *)&pk->d0.vif0.gif0.xyoffset = 0;
        pk->d0.vif0.gif0.xyoffseta = 0x19;
        *(unsigned long *)&pk->d0.vif0.gif0.test = 0x30000;
        pk->d0.vif0.gif0.testa = 0x48;
        *(unsigned long *)&pk->d0.vif0.gif0.zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
        pk->d0.vif0.gif0.zbufa = 0x4f;
        *(unsigned long *)&pk->d0.vif0.gif0.tex0 = SCE_GS_SET_TEX0( ccGetFrameBuffAdrs( 0 ), 8, ccSys->fbuffType,
                                                                    9, 9, 0, 0, 0, 0, 0, 0, 0 );
        pk->d0.vif0.gif0.tex0a = 7;
        *(unsigned long *)&pk->d0.vif0.gif0.tex1 = 0;
        pk->d0.vif0.gif0.tex1a = 0x15;
        *(unsigned long *)&pk->d0.vif0.gif0.clamp = 5;
        pk->d0.vif0.gif0.clampa = 9;
        *(unsigned long *)&pk->d0.vif0.gif0.texflush = 0;
        pk->d0.vif0.gif0.texflusha = 0x3f;
        ccSetBuffTransUV( &pk->d0.vif0.gif0, view );
        *(unsigned long *)&pk->d0.vif0.gif0.xyz1 = SCE_GS_SET_XYZ( texChunk->w << 4, texChunk->h << 4, 0 );
        pk->d0.vif0.gif0.xyz1a = 5;
    }
}


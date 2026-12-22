// syslayer.cpp -- TODO: one-line purpose

#include <stdlib.h>
#include "system/syslayer.h"
#include "system/system.h"
#include "system/sysframe.h"
#include "system/sysview.h"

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
ccRasterNoize::MakePacket
================
*/
#ifdef NON_MATCHING // 001063d0 MakePacket__13ccRasterNoizeFv
void ccRasterNoize::MakePacket()
{
    int i;                                   // s0
    int w;                                   // v1
    int spos[4];                             // sp+176
    int wpos[4];                             // sp+160
    packet_p0 *pk0;                          // v0
    unsigned int sizel0;                     // s1
    unsigned int size1;                      // a0
    unsigned int size0;                      // s0
    // TODO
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
#ifdef NON_MATCHING // 00106890 MakePacket__15ccBufferReverceFv
void ccBufferReverce::MakePacket()
{
    int pos[4];                              // sp+48
    packet_p0 *pk;                           // v0
    ccLayer *layer;                          // v0
    // TODO
}
#endif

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
static void iFuncBuffSampling0( bsPacket0 *pk0 )
{
    *(unsigned long *)&pk0->bs0.tex0 = SCE_GS_SET_TEX0( ccGetSamplingBuffAdrs( *(int *)&pk0->bs0.texflush ), 8, 0, 9, 9,
                                                        0, 0, 0, 0, 0, 0, 0 );
}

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

/*
================
ccBufferSampling::MakePacket
================
*/
#ifdef NON_MATCHING // 00106dd0 MakePacket__16ccBufferSamplingFP7ccLayer
void ccBufferSampling::MakePacket( ccLayer *layer )
{
    float h;                                 // $f21
    float w;                                 // $f20
    S *s;                                    // v0
    ccBufferSamplingPacket0 *bs0;            // s1
    bsPacket0 *pk0;                          // v0
    int thw;                                 // t9
    // float h;                                 // $f21 (listed again: an inner block's local of the same name)
    // float w;                                 // $f20 (listed again: an inner block's local of the same name)
    int ih;                                  // a1
    int iw;                                  // t6
    // S *s;                                    // v0 (listed again: an inner block's local of the same name)
    ccBufferSamplingPacket2 *bs2;            // s2
    ccBufferSamplingPacket1 *bs1;            // s1
    bsPacket1 *pk1;                          // v0
    ccView *view;                            // s0
    // TODO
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

/*
================
ccLayer::Init
================
*/
#ifdef NON_MATCHING // 00108260 Init__7ccLayerFsP6ccView
void ccLayer::Init( short pri, ccView *view )
{
    // TODO
}
#endif

/*
================
ccLayer::~ccLayer
================
*/
#ifdef NON_MATCHING // 001083d0 __dt__7ccLayerFv
ccLayer::~ccLayer()
{
    // TODO
}
#endif

/*
================
ccLayer::Refresh
================
*/
#ifdef NON_MATCHING // 00108540 Refresh__7ccLayerFv
void ccLayer::Refresh()
{
    // TODO
}
#endif

/*
================
ccLayer::AddAll
================
*/
#ifdef NON_MATCHING // 00108570 AddAll__7ccLayerFP10_sceDmaTag
void ccLayer::AddAll( _sceDmaTag *tag )
{
    ccLayer_Packet *pk;                      // v0
    ccLayer *now;                            // v0
    // TODO
}
#endif

/*
================
ccLayer::OffFlipExcept
================
*/
#ifdef NON_MATCHING // 00108830 OffFlipExcept__7ccLayerFv
void ccLayer::OffFlipExcept()
{
    ccLayer * tbl[1];                        // sp+12
    // TODO
}
#endif

/*
================
ccLayer::OnFlipExcept
================
*/
#ifdef NON_MATCHING // 001088b0 OnFlipExcept__7ccLayerFv
void ccLayer::OnFlipExcept()
{
    ccLayer * tbl[1];                        // sp+12
    // TODO
}
#endif

/*
================
ccLayer::Add
================
*/
#ifdef NON_MATCHING // 00108930 Add__7ccLayerFv
void ccLayer::Add()
{
    ccLayer *now;                            // a3
    ccLayer *old;                            // a2
    // TODO
}
#endif

/*
================
ccLayer::Del
================
*/
#ifdef NON_MATCHING // 00108980 Del__7ccLayerFv
void ccLayer::Del()
{
    ccLayer *now;                            // v1
    ccLayer *old;                            // a1
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00108a10 ccMakePacketDrawBuffTrans__FUiUiUiUiUiPiP7ccLayer
void *ccMakePacketDrawBuffTrans( unsigned int tbp0, unsigned int tbw, unsigned int tpsm, unsigned int texw, unsigned int texh, int *wpos, ccLayer *layer )
{
    BuffTransPacket *pk;                     // v0
    // TODO
}
#endif

/*
================
ccLayer::MakePacketDrawBuffTrans
================
*/
#ifdef NON_MATCHING // 00108e30 MakePacketDrawBuffTrans__7ccLayerFP10ccTexChunk
void ccLayer::MakePacketDrawBuffTrans( ccTexChunk *texChunk )
{
    sceGsTex0 tex0;                          // sp+136
    BuffTransPacket *pk;                     // v0
    // TODO
}
#endif


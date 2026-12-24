// shadow.cpp -- TODO: one-line purpose

#include "system/shadow.h"
#include "system/libccs.h"
#include "system/sysframe.h"
#include "system/sysview.h"
#include "system/sysdl.h"
#include "system/system.h"
#include "sdk/libvu0.h"

// the SDK's GIF tag and GS register packers (written from the SDK's documented interface: no SDK headers are
// available)
#define SCE_GIF_SET_TAG( nloop, eop, pre, prim, flg, nreg ) \
    ( (unsigned long)( nloop ) | ( (unsigned long)( eop ) << 15 ) | ( (unsigned long)( pre ) << 46 ) \
        | ( (unsigned long)( prim ) << 47 ) | ( (unsigned long)( flg ) << 58 ) | ( (unsigned long)( nreg ) << 60 ) )
#define SCE_GS_SET_FRAME( fbp, fbw, psm, fbmask ) \
    ( (unsigned long)( fbp ) | ( (unsigned long)( fbw ) << 16 ) | ( (unsigned long)( psm ) << 24 ) \
        | ( (unsigned long)( fbmask ) << 32 ) )
#define SCE_GS_SET_ZBUF( zbp, psm, zmsk ) \
    ( (unsigned long)( zbp ) | ( (unsigned long)( psm ) << 24 ) | ( (unsigned long)( zmsk ) << 32 ) )
#define SCE_GS_SET_XYOFFSET( ofx, ofy ) ( (unsigned long)( ofx ) | ( (unsigned long)( ofy ) << 32 ) )
#define SCE_GS_SET_SCISSOR( x0, x1, y0, y1 ) \
    ( (unsigned long)( x0 ) | ( (unsigned long)( x1 ) << 16 ) | ( (unsigned long)( y0 ) << 32 ) \
        | ( (unsigned long)( y1 ) << 48 ) )
#define SCE_GS_SET_PRIM( prim, iip, tme, fge, abe, aa1, fst, ctxt, fix ) \
    ( (unsigned long)( prim ) | ( (unsigned long)( iip ) << 3 ) | ( (unsigned long)( tme ) << 4 ) \
        | ( (unsigned long)( fge ) << 5 ) | ( (unsigned long)( abe ) << 6 ) | ( (unsigned long)( aa1 ) << 7 ) \
        | ( (unsigned long)( fst ) << 8 ) | ( (unsigned long)( ctxt ) << 9 ) | ( (unsigned long)( fix ) << 10 ) )
#define SCE_GS_SET_XYZ( x, y, z ) \
    ( (unsigned long)( x ) | ( (unsigned long)( y ) << 16 ) | ( (unsigned long)( z ) << 32 ) )
#define SCE_GS_SET_UV( u, v ) ( (unsigned long)( u ) | ( (unsigned long)( v ) << 16 ) )
#define SCE_GS_SET_TEXA( ta0, aem, ta1 ) \
    ( (unsigned long)( ta0 ) | ( (unsigned long)( aem ) << 15 ) | ( (unsigned long)( ta1 ) << 32 ) )
#define SCE_GS_SET_TEX0( tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld ) \
    ( (unsigned long)( tbp0 ) | ( (unsigned long)( tbw ) << 14 ) | ( (unsigned long)( psm ) << 20 ) \
        | ( (unsigned long)( tw ) << 26 ) | ( (unsigned long)( th ) << 30 ) | ( (unsigned long)( tcc ) << 34 ) \
        | ( (unsigned long)( tfx ) << 35 ) | ( (unsigned long)( cbp ) << 37 ) | ( (unsigned long)( cpsm ) << 51 ) \
        | ( (unsigned long)( csm ) << 55 ) | ( (unsigned long)( csa ) << 56 ) | ( (unsigned long)( cld ) << 61 ) )
#define SCE_GS_SET_TEST( ate, atst, aref, afail, date, datm, zte, ztst ) \
    ( (unsigned long)( ate ) | ( (unsigned long)( atst ) << 1 ) | ( (unsigned long)( aref ) << 4 ) \
        | ( (unsigned long)( afail ) << 12 ) | ( (unsigned long)( date ) << 14 ) | ( (unsigned long)( datm ) << 15 ) \
        | ( (unsigned long)( zte ) << 16 ) | ( (unsigned long)( ztst ) << 17 ) )
#define SCE_GS_SET_CLAMP( wms, wmt, minu, maxu, minv, maxv ) \
    ( (unsigned long)( wms ) | ( (unsigned long)( wmt ) << 2 ) | ( (unsigned long)( minu ) << 4 ) \
        | ( (unsigned long)( maxu ) << 14 ) | ( (unsigned long)( minv ) << 24 ) | ( (unsigned long)( maxv ) << 34 ) )
#define SCE_GS_SET_TEX1( lcm, mxl, mmag, mmin, mtba, l, k ) \
    ( (unsigned long)( lcm ) | ( (unsigned long)( mxl ) << 2 ) | ( (unsigned long)( mmag ) << 5 ) \
        | ( (unsigned long)( mmin ) << 6 ) | ( (unsigned long)( mtba ) << 9 ) | ( (unsigned long)( l ) << 19 ) \
        | ( (unsigned long)( k ) << 32 ) )
#define SCE_GS_SET_RGBAQ( r, g, b, a, q ) \
    ( (unsigned long)( r ) | ( (unsigned long)( g ) << 8 ) | ( (unsigned long)( b ) << 16 ) \
        | ( (unsigned long)( a ) << 24 ) | ( (unsigned long)( q ) << 32 ) )

// invented name: links a tag list in behind tag (syslayer.cpp's helper)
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

ccShadowPacket *ccShadowPacket::root;

static void TransFrameBuffer( ccLayer *layer, short tbp0, short tpsm, unsigned char tw, unsigned char th,
                              unsigned int flag, unsigned int mask );
static void FillTexBuffer( ccLayer *layer, short tbp0, short tpsm, unsigned char tw, unsigned char th,
                           unsigned int color, int alpha, unsigned int mask );

/*
================
SetShadowNormal2
================
*/
static inline void ccShadowCross( int *d, const int *a, const int *b )
{
    long x = (long)a[1] * b[2] - (long)a[2] * b[1];
    long y = (long)a[2] * b[0] - (long)a[0] * b[2];
    long z = (long)a[0] * b[1] - (long)a[1] * b[0];

    d[0] = x;
    d[1] = y;
    d[2] = z;
}

// invented name: copies an integer vector
static inline void ccShadowCopyIVector( int *d, const int *s )
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// invented name: a shadow vertex as an integer vector with w = 1
static inline void ccShadowGetVertex( int *d, const ccShadowVertWork *v )
{
    d[0] = v->vec.x;
    d[1] = v->vec.y;
    d[2] = v->vec.z;
    d[3] = 1;
}

// invented name: the cross product of two 12-bit fixed-point integer vectors, with w = 1
static inline void ccShadowCross12( int *d, const int *a, const int *b )
{
    long y = (long)a[2] * b[0] - (long)a[0] * b[2];
    long z = (long)a[0] * b[1] - (long)a[1] * b[0];
    long x = (long)a[1] * b[2] - (long)a[2] * b[1];

    d[0] = x >> 12;
    d[1] = y >> 12;
    d[2] = z >> 12;
    d[3] = 1;
}

static int SetShadowNormal2( Spad00 *s )
{
    float f;
    int i;

    s->iv2[0] = s->iv2[0] - s->iv1[0];
    s->iv2[1] = s->iv2[1] - s->iv1[1];
    s->iv2[2] = s->iv2[2] - s->iv1[2];
    s->iv2[3] = s->iv2[3] - s->iv1[3];
    s->iv3[0] = s->iv3[0] - s->iv1[0];
    s->iv3[1] = s->iv3[1] - s->iv1[1];
    s->iv3[2] = s->iv3[2] - s->iv1[2];
    s->iv3[3] = s->iv3[3] - s->iv1[3];
    s->in[0] = s->iv2[0] - s->iv3[0];
    s->in[1] = s->iv2[1] - s->iv3[1];
    s->in[2] = s->iv2[2] - s->iv3[2];
    s->in[3] = s->iv2[3] - s->iv3[3];
    ccShadowCross( s->in, s->in, s->iv3 );
    s->in[3] = 1;
    sceVu0ITOF0Vector( s->v1, s->in );
    sceVu0Normalize( s->v1, s->v1 );
    for ( i = 0; i < s->nNum; i++ )
    {
        sceVu0ITOF0Vector( s->v2, s->inTbl[i] );
        sceVu0Normalize( s->v2, s->v2 );
        f = sceVu0InnerProduct( s->v1, s->v2 );
        if ( f > 0.99609375f )
        {
            return i;
        }
    }
    ccShadowCopyIVector( s->inTbl[s->nNum], s->in );
    ccVu0ITOF12Vector( s->n, s->in );
    sceVu0DivVector( s->nTbl[s->nNum], s->n, 4096.0f );
    s->nTbl[s->nNum][3] = 0;
    return s->nNum++;
}

/*
================
SetShadowWork2
================
*/
static void SetShadowWork2( Spad00 *s, int nNum, ccChunkIndex * )
{
    int i;

    ccShadowGetVertex( s->iv1, &s->vTbl[s->id1] );
    ccShadowGetVertex( s->iv2, &s->vTbl[s->id2] );
    ccShadowGetVertex( s->iv3, &s->vTbl[s->id3] );
    s->iv2[0] = s->iv2[0] - s->iv1[0];
    s->iv2[1] = s->iv2[1] - s->iv1[1];
    s->iv2[2] = s->iv2[2] - s->iv1[2];
    s->iv2[3] = s->iv2[3] - s->iv1[3];
    s->iv3[0] = s->iv3[0] - s->iv1[0];
    s->iv3[1] = s->iv3[1] - s->iv1[1];
    s->iv3[2] = s->iv3[2] - s->iv1[2];
    s->iv3[3] = s->iv3[3] - s->iv1[3];
    for ( i = 0; i < s->wNum; i++ )
    {
        if ( s->wTbl[i].flag == 0 && s->id1 == s->wTbl[i].id2 && s->id2 == s->wTbl[i].id1 )
        {
            if ( nNum == s->wTbl[i].idn1 )
            {
                s->nf2++;
                if ( i == s->wNum - 1 )
                {
                    s->wNum--;
                }
                else
                {
                    s->wNum--;
                    s->wTbl[i] = s->wTbl[s->wNum];
                }
                return;
            }
            else
            {
                ccShadowCopyIVector( s->in1, s->inTbl[s->wTbl[i].idn1] );
                if ( (long)s->in1[0] * s->iv3[0] + (long)s->in1[1] * s->iv3[1] + (long)s->in1[2] * s->iv3[2] < 0 )
                {
                    s->nf0++;
                    ccShadowCross12( s->in1, s->in1, s->in );
                    s->wTbl[i].idn2 = s->wTbl[i].idn1;
                    s->wTbl[i].idn1 = nNum;
                    return;
                }
                else
                {
                    s->nf1++;
                    ccShadowCross12( s->in1, s->in, s->in1 );
                    s->wTbl[i].idn2 = s->wTbl[i].idn1;
                    s->wTbl[i].idn1 = nNum;
                    return;
                }
            }
            return;
        }
    }
    s->wTbl[s->wNum].flag = 0;
    s->wTbl[s->wNum].id1 = s->id1;
    s->wTbl[s->wNum].id2 = s->id2;
    s->wTbl[s->wNum].idn1 = nNum;
    s->wTbl[s->wNum].idn2 = -1 - nNum;
    s->wNum++;
}

/*
================
DecodeShadowModel
================
*/
#ifdef NON_MATCHING // 00140920 DecodeShadowModel__FP11ccMmatChunkP12ccChunkIndexP14ccStreamReaderR14ccVertexMinMum
int DecodeShadowModel( ccMmatChunk *mmat, ccChunkIndex *index, ccStreamReader *readBuff, ccVertexMinMum &vmm )
{
    sdsVif2 *sv2;                            // t0
    ccShadowDmaSide *sd;                     // v0
    sdsVif1 *sv1;                            // v0
    int unum;                                // a3
    sdsVif0 *sv0;                            // v0
    sdpVif2 *v2;                             // t2
    ccShadowDmaPoly *pd;                     // v0
    sdpVif1 *v1;                             // v0
    // int unum;                                // t1 (listed again: an inner block's local of the same name)
    sdpVif0 *v0;                             // a2
    float (*nd)[4];                          // a2
    sdnVif0 *nv0;                            // v0
    void *dp;                                // v0
    int j;                                   // t0
    int cnt;                                 // v0
    int nid;                                 // s7
    int id3;                                 // s6
    int id2;                                 // s2
    int id1;                                 // s1
    short z;                                 // a0
    short y;                                 // s6
    short x;                                 // s7
    u_long128 *data;                         // sp+172
    int size;                                // v0
    int pNum;                                // v0
    int i;                                   // s3
    Spad00 *s;                               // s0
    int iNum;                                // s3
    int vNum;                                // s1
    // TODO
}
#endif

/*
================
ccShadowModel::Draw
================
*/
#ifdef NON_MATCHING // 001412b0 Draw__13ccShadowModelFP16ccDrawModelParam
void ccShadowModel::Draw( ccDrawModelParam *param )
{
    shdTransPacket *pk;                      // v0
    ccLayer *layer;                          // v0
    float f;                                 // sp+128
    float nc;                                // sp+128
    float h;                                 // $f21
    float w;                                 // $f20
    int bf;                                  // v0
    ccView *view;                            // v0
    Spad01 *s;                               // v0
    int alpha;                               // s1
    ccShadowPacket *shd;                     // v0
    // TODO
}
#endif

/*
================
ccShadowPacket::SetShadowGSReg
================
*/
void ccShadowPacket::SetShadowGSReg( ccLayer *layer, short tbp0, short zbp0, short tpsm, unsigned char tw,
                                     unsigned char th )
{
    short h;
    short tbw0;
    gss_Packet *pk;

    pk = (gss_Packet *)layer->packetCtrl.GetWork( sizeof( gss_Packet ) );
    if ( pk )
    {
        *(unsigned long *)pk = 0x20000009;
        layer->packetCtrl.AddPacketFront( (_sceDmaTag *)pk, (_sceDmaTag *)pk );
        pk->nextTag.p[0] = 0;
        pk->nextTag.p[1] = 0;
        pk->vif0Tag[0] = 0;
        pk->vif0Tag[1] = 0;
        pk->vif0Tag[2] = 0x13000000;
        pk->vif0Tag[3] = 0x51000008;
        short w = 1 << tw;
        h = 1 << th;
        tbw0 = w < 64 ? 1 : w / 64;
        ( (unsigned long *)&pk->gif0.g0Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        ( (unsigned long *)&pk->gif0.g0Tag )[0] = SCE_GIF_SET_TAG( 7, 1, 0, 0, 0, 1 );
        if ( type == 2 || type == 3 )
        {
            *(unsigned long *)&pk->gif0.g0.frame = SCE_GS_SET_FRAME( tbp0 / 32, tbw0, tpsm, 0 );
        }
        else
        {
            *(unsigned long *)&pk->gif0.g0.frame = SCE_GS_SET_FRAME( tbp0 / 32, tbw0, tpsm, 0xff000000 );
        }
        pk->gif0.g0.framea = 0x4d;
        *(unsigned long *)&pk->gif0.g0.zbuf = SCE_GS_SET_ZBUF( zbp0 / 32, 0x30, 1 );
        pk->gif0.g0.zbufa = 0x4f;
        *(unsigned long *)&pk->gif0.g0.fba = 0;
        pk->gif0.g0.fbaa = 0x4b;
        *(unsigned long *)&pk->gif0.g0.xyoffset = SCE_GS_SET_XYOFFSET( 0x8000 - w * 8, 0x8000 - h * 8 );
        pk->gif0.g0.xyoffseta = 0x19;
        *(unsigned long *)&pk->gif0.g0.scissor = SCE_GS_SET_SCISSOR( 0, w - 1, 0, h - 1 );
        pk->gif0.g0.scissora = 0x41;
        *(unsigned long *)&pk->gif0.g0.rgbaq = SCE_GS_SET_RGBAQ( 0x10, 0, 0, 0x80, 0x3f800000 );
        pk->gif0.g0.rgbaqa = 1;
        *(unsigned long *)&pk->gif0.g0.test = 0x70000;
        pk->gif0.g0.testa = 0x48;
    }
}

/*
================
TransFrameBuffer
================
*/
static void TransFrameBuffer( ccLayer *layer, short tbp0, short tpsm, unsigned char tw, unsigned char th,
                              unsigned int flag, unsigned int mask )
{
    int wpos[4];
    int spos[4];
    short sbp0;
    short spsm;
    short sbw0;
    short h;
    tfb_Packet *pk;

    pk = (tfb_Packet *)layer->packetCtrl.GetWork( sizeof( tfb_Packet ) + sizeof( tfb_Gif01 ) );
    if ( pk )
    {
        *(unsigned long *)pk = 0x20000011;
        layer->packetCtrl.AddPacketFront( (_sceDmaTag *)pk, (_sceDmaTag *)pk );
        pk->nextTag.p[0] = 0;
        pk->nextTag.p[1] = 0;
        pk->vif0Tag[0] = 0;
        pk->vif0Tag[1] = 0;
        pk->vif0Tag[2] = 0x13000000;
        pk->vif0Tag[3] = 0x51000010;
        if ( !flag )
        {
            sbp0 = ccSys->fbuffAdrs[( ccSys->page + 1 ) & 1];
            spsm = ccSys->fbuffType;
        }
        else
        {
            sbp0 = ccSys->zbuffAdrs;
            spsm = ccSys->zbuffType;
        }
        sbw0 = ccSys->screenW < 64 ? 1 : ccSys->screenW / 64;
        layer->view->GetScreenClip( spos );
        layer->view->GetWindowPos( wpos );
        short w = 1 << tw;
        h = 1 << th;
        short tbw0 = w < 64 ? 1 : w / 64;
        ( (unsigned long *)&pk->gif0.g0Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        ( (unsigned long *)&pk->gif0.g0Tag )[0] =
            SCE_GIF_SET_TAG( 15, 1, 1, SCE_GS_SET_PRIM( 6, 0, 1, 0, 0, 0, 1, 1, 0 ), 0, 1 );
        *(unsigned long *)&pk->gif0.g0.frame = SCE_GS_SET_FRAME( tbp0 / 32, tbw0, tpsm, mask );
        pk->gif0.g0.framea = 0x4d;
        *(unsigned long *)&pk->gif0.g0.zbuf = SCE_GS_SET_ZBUF( 0, 0, 1 );
        pk->gif0.g0.zbufa = 0x4f;
        *(unsigned long *)&pk->gif0.g0.fba = 0;
        pk->gif0.g0.fbaa = 0x4b;
        *(unsigned long *)&pk->gif0.g0.xyoffset = 0;
        pk->gif0.g0.xyoffseta = 0x19;
        *(unsigned long *)&pk->gif0.g0.tex1 = 0;
        pk->gif0.g0.tex1a = 0x15;
        *(unsigned long *)&pk->gif0.g0.clamp = SCE_GS_SET_CLAMP( 1, 1, 0, 0, 0, 0 );
        pk->gif0.g0.clampa = 9;
        *(unsigned long *)&pk->gif0.g0.rgbaq = SCE_GS_SET_RGBAQ( 0x80, 0x80, 0x80, 0x80, 0x3f800000 );
        pk->gif0.g0.rgbaqa = 1;
        *(unsigned long *)&pk->gif0.g0.test = 0x30000;
        pk->gif0.g0.testa = 0x48;
        *(unsigned long *)&pk->gif0.g1[0].texflush = 0;
        pk->gif0.g1[0].texflusha = 0x3f;
        *(unsigned long *)&pk->gif0.g1[0].tex0 =
            SCE_GS_SET_TEX0( sbp0, sbw0, spsm, 9, 9, 1, 0, 0, 0, 0, 0, 0 );
        pk->gif0.g1[0].tex0a = 7;
        *(unsigned long *)&pk->gif0.g1[0].scissor = SCE_GS_SET_SCISSOR( 0, w - 1, 0, h - 1 );
        pk->gif0.g1[0].scissora = 0x41;
        *(unsigned long *)&pk->gif0.g1[0].uv0 = SCE_GS_SET_UV( wpos[0], wpos[1] );
        pk->gif0.g1[0].uv0a = 3;
        *(unsigned long *)&pk->gif0.g1[0].xyz0 = 0;
        pk->gif0.g1[0].xyz0a = 0xd;
        *(unsigned long *)&pk->gif0.g1[0].uv1 = SCE_GS_SET_UV( wpos[2], wpos[3] );
        pk->gif0.g1[0].uv1a = 3;
        *(unsigned long *)&pk->gif0.g1[0].xyz1 = SCE_GS_SET_XYZ( w << 4, h << 4, 0 );
        pk->gif0.g1[0].xyz1a = 5;
    }
}

/*
================
FillTexBuffer
================
*/
static void FillTexBuffer( ccLayer *layer, short tbp0, short tpsm, unsigned char tw, unsigned char th,
                           unsigned int color, int alpha, unsigned int mask )
{
    short h;
    short tbw0;
    ftb_Packet *pk;

    pk = (ftb_Packet *)layer->packetCtrl.GetWork( sizeof( ftb_Packet ) );
    if ( pk )
    {
        *(unsigned long *)pk = 0x2000000c;
        layer->packetCtrl.AddPacketFront( (_sceDmaTag *)pk, (_sceDmaTag *)pk );
        pk->nextTag.p[0] = 0;
        pk->nextTag.p[1] = 0;
        pk->vif0Tag[0] = 0;
        pk->vif0Tag[1] = 0;
        pk->vif0Tag[2] = 0x13000000;
        pk->vif0Tag[3] = 0x5100000b;
        short w = 1 << tw;
        h = 1 << th;
        tbw0 = w < 64 ? 1 : w >> 6;
        ( (unsigned long *)&pk->gif0.g0Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        if ( alpha == -1 )
        {
            ( (unsigned long *)&pk->gif0.g0Tag )[0] =
                SCE_GIF_SET_TAG( 10, 1, 1, SCE_GS_SET_PRIM( 6, 0, 0, 0, 0, 0, 0, 1, 0 ), 0, 1 );
        }
        else
        {
            ( (unsigned long *)&pk->gif0.g0Tag )[0] =
                SCE_GIF_SET_TAG( 10, 1, 1, SCE_GS_SET_PRIM( 6, 0, 0, 0, 1, 0, 0, 1, 0 ), 0, 1 );
        }
        *(unsigned long *)&pk->gif0.g0.frame = SCE_GS_SET_FRAME( tbp0 / 32, tbw0, tpsm, mask );
        pk->gif0.g0.framea = 0x4d;
        *(unsigned long *)&pk->gif0.g0.xyoffset = 0;
        pk->gif0.g0.xyoffseta = 0x19;
        *(unsigned long *)&pk->gif0.g0.fba = 0;
        pk->gif0.g0.fbaa = 0x4b;
        *(unsigned long *)&pk->gif0.g0.test = 0x30000;
        pk->gif0.g0.testa = 0x48;
        *(unsigned long *)&pk->gif0.g0.zbuf = SCE_GS_SET_ZBUF( 0, 0, 1 );
        pk->gif0.g0.zbufa = 0x4f;
        *(unsigned long *)&pk->gif0.g0.alpha = alpha == -1 ? 0 : alphaBlendTbl[alpha];
        pk->gif0.g0.alphaa = 0x43;
        *(unsigned long *)&pk->gif0.g0.rgbaq = (unsigned long)color | (unsigned long)0x3f800000 << 32;
        pk->gif0.g0.rgbaqa = 1;
        *(unsigned long *)&pk->gif0.g0.scissor = SCE_GS_SET_SCISSOR( 0, w - 1, 0, h - 1 );
        pk->gif0.g0.scissora = 0x41;
        *(unsigned long *)&pk->gif0.g0.xyz0 = 0;
        pk->gif0.g0.xyz0a = 0xd;
        *(unsigned long *)&pk->gif0.g0.xyz1 = SCE_GS_SET_XYZ( w << 4, h << 4, 0 );
        pk->gif0.g0.xyz1a = 5;
    }
}

/*
================
ccShadowPacket::TransShadowTex
================
*/
// invented name: how many times the buffer is drawn over the screen
static inline int ccShadowGetMulti( const ccShadowPacket *shd )
{
    if ( shd->type < 2 )
    {
        return shd->multi;
    }
    return 1;
}

// invented name: the packet that draws the buffer num times over the screen
static inline void *ccShadowGetTransPacket( ccLayer &layer, int num )
{
    return layer.packetCtrl.GetWork( sizeof( BuffTransShdPacket ) + num * sizeof( BuffTransShdGif00_Sprite ) );
}

void ccShadowPacket::TransShadowTex( int flag )
{
    static int zureTbl[10][2] = { { 0, 0 },   { 16, 16 },  { -16, -16 }, { 0, 14 },  { -14, -8 },
                                  { 14, -8 }, { 16, 16 },  { -16, 16 },  { 16, -16 }, { -16, -16 } };
    int ctrl;
    BuffTransShdPacket *pk;
    short w;
    short h;
    short tw;
    short th;
    short tbp0;
    short tbw0;
    int spos[4];
    int i;
    int zurex;
    int zurey;
    int num;

    num = ccShadowGetMulti( this );
    ctrl = shift;
    pk = (BuffTransShdPacket *)ccShadowGetTransPacket( layer, num );
    if ( pk )
    {
        *(unsigned long *)pk = 0x20000000 + ( ( sizeof( BuffTransShdPacket ) + num * sizeof( BuffTransShdGif00_Sprite ) + 15 ) >> 4 ) - 1;
        layer.packetCtrl.AddPacketFront( (_sceDmaTag *)pk, (_sceDmaTag *)pk );
        pk->nextTag.p[0] = 0;
        pk->nextTag.p[1] = 0;
        pk->vif0Tag[0] = 0;
        pk->vif0Tag[1] = 0;
        pk->vif0Tag[2] = 0x13000000;
        pk->vif0Tag[3] = 0x51000000 | ( ( sizeof( BuffTransShdPacket ) + num * sizeof( BuffTransShdGif00_Sprite ) - 32 ) >> 4 );
        w = 1 << buffTw;
        h = 1 << buffTh;
        tw = buffTw;
        th = buffTh;
        tbw0 = w < 64 ? 1 : w >> 6;
        tbp0 = buffAdrs;
        layer.view->GetScreenClip( spos );
        ( (unsigned long *)&pk->gif0.f1Tag )[0] =
            SCE_GIF_SET_TAG( ( sizeof( BuffTransShdPacket ) + num * sizeof( BuffTransShdGif00_Sprite ) - 48 ) >> 4, 1, 1, SCE_GS_SET_PRIM( 6, 0, 1, 0, 1, 0, 1, 0, 0 ), 0, 1 );
        ( (unsigned long *)&pk->gif0.f1Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        pk->gif0.f1.texflusha = 0x3f;
        pk->gif0.f1.texaa = 0x3b;
        pk->gif0.f1.tex0a = 6;
        pk->gif0.f1.tex1a = 0x14;
        pk->gif0.f1.testa = 0x47;
        pk->gif0.f1.zbufa = 0x4e;
        pk->gif0.f1.alphaa = 0x42;
        pk->gif0.f1.rgbaqa = 1;
        *(unsigned long *)&pk->gif0.f1.texflush = 0;
        *(unsigned long *)&pk->gif0.f1.texa = SCE_GS_SET_TEXA( alpha, 1, 0 );
        if ( type == 2 || type == 3 )
        {
            *(unsigned long *)&pk->gif0.f1.tex0 =
                SCE_GS_SET_TEX0( tbp0, tbw0, 1, tw, th, 1, 0, 0, 0, 0, 0, 0 );
            *(unsigned long *)&pk->gif0.f1.rgbaq = SCE_GS_SET_RGBAQ( 0x80, 0x80, 0x80, 0x80, 0x3f800000 );
        }
        else if ( !flag )
        {
            *(unsigned long *)&pk->gif0.f1.tex0 =
                SCE_GS_SET_TEX0( tbp0, tbw0, 1, tw, th, 1, 0, 0, 0, 0, 0, 0 );
            *(unsigned long *)&pk->gif0.f1.rgbaq = SCE_GS_SET_RGBAQ( 0, 0, 0, 0x80, 0x3f800000 );
        }
        else
        {
            *(unsigned long *)&pk->gif0.f1.tex0 =
                SCE_GS_SET_TEX0( tbp0, tbw0, 0, tw, th, 1, 0, 0, 0, 0, 0, 0 );
            *(unsigned long *)&pk->gif0.f1.rgbaq = SCE_GS_SET_RGBAQ( 0, 0, 0, alpha, 0x3f800000 );
        }
        *(unsigned long *)&pk->gif0.f1.tex1 = SCE_GS_SET_TEX1( 0, 0, 1, 0, 0, 0, 0 );
        *(unsigned long *)&pk->gif0.f1.test = 0x30000;
        *(unsigned long *)&pk->gif0.f1.zbuf = SCE_GS_SET_ZBUF( 0, 0, 1 );
        *(unsigned long *)&pk->gif0.f1.alpha = alphaBlendTbl[0];
        for ( i = 0; i < num; i++ )
        {
            pk->gif0.f1.sp[i].clampa = 8;
            pk->gif0.f1.sp[i].uv0a = 3;
            pk->gif0.f1.sp[i].xyz0a = 0xd;
            pk->gif0.f1.sp[i].uv1a = 3;
            pk->gif0.f1.sp[i].xyz1a = 5;
            zurex = ( ctrl * zureTbl[num * ( num - 1 ) / 2 + i][0] ) >> 4;
            zurey = ( ctrl * zureTbl[num * ( num - 1 ) / 2 + i][1] ) >> 4;
            *(unsigned long *)&pk->gif0.f1.sp[i].clamp = SCE_GS_SET_CLAMP( 1, 1, 0, 0, 0, 0 );
            *(unsigned long *)&pk->gif0.f1.sp[i].xyz0 = SCE_GS_SET_XYZ( spos[0] + zurex, spos[1] + zurex, 0 );
            *(unsigned long *)&pk->gif0.f1.sp[i].xyz1 = SCE_GS_SET_XYZ( spos[2] + zurey, spos[3] + zurey, 0 );
            *(unsigned long *)&pk->gif0.f1.sp[i].uv0 = 0;
            *(unsigned long *)&pk->gif0.f1.sp[i].uv1 = SCE_GS_SET_UV( w << 4, h << 4 );
        }
    }
}

/*
================
ccShadowPacket::FillShadowBuff
================
*/
void ccShadowPacket::FillShadowBuff( unsigned char alpha )
{
    fsb_Packet *pk;
    short w;
    short h;
    short tw;
    short th;
    short tbp0;
    int i;

    pk = (fsb_Packet *)layer.packetCtrl.GetWork( sizeof( fsb_Packet ) + sizeof( fsb_Gif00_Sprite ) );
    if ( pk )
    {
        *(unsigned long *)pk = 0x20000012;
        layer.packetCtrl.AddPacketFront( (_sceDmaTag *)pk, (_sceDmaTag *)pk );
        pk->nextTag.p[0] = 0;
        pk->nextTag.p[1] = 0;
        pk->vif0Tag[0] = 0;
        pk->vif0Tag[1] = 0;
        pk->vif0Tag[2] = 0x13000000;
        pk->vif0Tag[3] = 0x51000011;
        w = 1 << buffTw;
        h = 1 << buffTh;
        tw = buffTw;
        th = buffTh;
        short tbw0 = w < 64 ? 1 : w >> 6;
        tbp0 = buffAdrs;
        ( (unsigned long *)&pk->gif0.f1Tag )[1] = 0xeeeeeeeeeeeeeeeeUL;
        ( (unsigned long *)&pk->gif0.f1Tag )[0] =
            SCE_GIF_SET_TAG( 16, 1, 1, SCE_GS_SET_PRIM( 6, 0, 1, 0, 0, 0, 1, 1, 0 ), 0, 1 );
        pk->gif0.f1.framea = 0x4d;
        pk->gif0.f1.zbufa = 0x4f;
        pk->gif0.f1.xyoffseta = 0x19;
        pk->gif0.f1.fbaa = 0x4b;
        pk->gif0.f1.scissora = 0x41;
        pk->gif0.f1.texflusha = 0x3f;
        pk->gif0.f1.texaa = 0x3b;
        pk->gif0.f1.tex0a = 7;
        pk->gif0.f1.tex1a = 0x15;
        pk->gif0.f1.testa = 0x48;
        pk->gif0.f1.alphaa = 0x43;
        pk->gif0.f1.rgbaqa = 1;
        *(unsigned long *)&pk->gif0.f1.frame = SCE_GS_SET_FRAME( tbp0 >> 5, tbw0, 0, 0 );
        *(unsigned long *)&pk->gif0.f1.zbuf = SCE_GS_SET_ZBUF( 0, 0x30, 1 );
        *(unsigned long *)&pk->gif0.f1.xyoffset = 0;
        *(unsigned long *)&pk->gif0.f1.fba = 0;
        *(unsigned long *)&pk->gif0.f1.scissor = SCE_GS_SET_SCISSOR( 0, w - 1, 0, h - 1 );
        *(unsigned long *)&pk->gif0.f1.texflush = 0;
        *(unsigned long *)&pk->gif0.f1.texa = SCE_GS_SET_TEXA( alpha, 1, 0 );
        *(unsigned long *)&pk->gif0.f1.tex0 = SCE_GS_SET_TEX0( tbp0, tbw0, 1, tw, th, 1, 0, 0, 0, 0, 0, 0 );
        *(unsigned long *)&pk->gif0.f1.tex1 = 0;
        *(unsigned long *)&pk->gif0.f1.test = SCE_GS_SET_TEST( 1, 5, alpha, 0, 0, 0, 1, 1 );
        *(unsigned long *)&pk->gif0.f1.alpha = alphaBlendTbl[0];
        *(unsigned long *)&pk->gif0.f1.rgbaq = SCE_GS_SET_RGBAQ( 0x80, 0x80, 0x80, 0x80, 0x3f800000 );
        for ( i = 0; i < 1; i++ )
        {
            pk->gif0.f1.sp[i].uv0a = 3;
            pk->gif0.f1.sp[i].xyz0a = 0xd;
            pk->gif0.f1.sp[i].uv1a = 3;
            pk->gif0.f1.sp[i].xyz1a = 5;
            *(unsigned long *)&pk->gif0.f1.sp[i].xyz0 = 0;
            *(unsigned long *)&pk->gif0.f1.sp[i].xyz1 = SCE_GS_SET_XYZ( w << 4, h << 4, 0 );
            *(unsigned long *)&pk->gif0.f1.sp[i].uv0 = 0;
            *(unsigned long *)&pk->gif0.f1.sp[i].uv1 = SCE_GS_SET_UV( w << 4, h << 4 );
        }
    }
}

/*
================
ccShadowPacket::SetShadowPacket
================
*/
// invented name: whether the packets' alphas must be told apart in the shadow buffer (more than one list, or
// one that isn't opaque)
static inline int ccShadowNeedAlpha( ccShadowPacket *shd )
{
    return shd->plistNum < 2 && shd->plistRoot->alpha == 128 ? 0 : 1;
}

void ccShadowPacket::SetShadowPacket()
{
    ccShadowPacketList *pl;
    Spad01 *s;

    if ( plistRoot )
    {
        s = (Spad01 *)ccSpadAlloc( sizeof( Spad01 ) );
        if ( type == 2 || type == 3 )
        {
            TransShadowTex( 0 );
            for ( pl = plistRoot; pl; pl = pl->next )
            {
                layer.packetCtrl.AddPacketFront( pl->tags, pl->tage );
            }
            SetShadowGSReg( &layer, buffAdrs, zbuffAdrs, 0, buffTw, buffTh );
            FillTexBuffer( &layer, buffAdrs, 0, buffTw, buffTh, 0, -1, 0 );
            TransFrameBuffer( &layer, zbuffAdrs, 0x30, buffTw, buffTh, 1, 0 );
        }
        else
        {
            int flag = ccShadowNeedAlpha( this );

            TransShadowTex( flag );
            for ( pl = plistRoot; pl; pl = pl->next )
            {
                if ( flag )
                {
                    FillShadowBuff( pl->alpha );
                    FillTexBuffer( &layer, buffAdrs, 0, buffTw, buffTh, 0x80808080, 2, 0xff000000 );
                }
                else
                {
                    FillTexBuffer( &layer, buffAdrs, 0, buffTw, buffTh, 0x80808080, 2, 0 );
                }
                layer.packetCtrl.AddPacketFront( pl->tags, pl->tage );
                SetShadowGSReg( &layer, buffAdrs, zbuffAdrs, 0, buffTw, buffTh );
                if ( !pl->next )
                {
                    FillTexBuffer( &layer, buffAdrs, 0, buffTw, buffTh, 0x808080, -1, 0 );
                }
                else
                {
                    FillTexBuffer( &layer, buffAdrs, 0, buffTw, buffTh, 0x80808080, -1, 0xff000000 );
                }
            }
            TransFrameBuffer( &layer, zbuffAdrs, 0x30, buffTw, buffTh, 1, 0 );
        }
        plistRoot = 0;
        plistNum = 0;
        ccSys->spadAdrs = (unsigned int)s;
    }
}

/*
================
ccShadowPacket::SetShadowPacketAll
================
*/
void ccShadowPacket::SetShadowPacketAll()
{
    ccShadowPacket *shd;

    for ( shd = root; shd; shd = shd->next )
    {
        shd->SetShadowPacket();
    }
}

/*
================
ccShadowPacket::GetPacketList
================
*/
ccShadowPacketList *ccShadowPacket::GetPacketList( int alpha )
{
    ccShadowPacketList *ptbl;
    ccShadowPacketList *ptbl2 = 0;

    for ( ptbl = plistRoot; ptbl; ptbl = ptbl->next )
    {
        if ( ptbl->alpha == alpha )
        {
            return ptbl;
        }
        if ( alpha < ptbl->alpha )
        {
            ptbl2 = ptbl;
        }
    }
    if ( plistNum < 15 )
    {
        plistTbl[plistNum].alpha = alpha;
        plistTbl[plistNum].tage = 0;
        if ( !ptbl2 )
        {
            plistTbl[plistNum].next = plistRoot;
            plistRoot = &plistTbl[plistNum];
        }
        else
        {
            plistTbl[plistNum].next = ptbl2->next;
            ptbl2->next = &plistTbl[plistNum];
        }
        return &plistTbl[plistNum++];
    }
    if ( !ptbl2 )
    {
        return plistRoot;
    }
    ptbl = ptbl2->next;
    if ( ptbl && ptbl->alpha - alpha > alpha - ptbl2->alpha )
    {
        return ptbl;
    }
    return ptbl2;
}

/*
================
ccShadowPacket::AddPacket
================
*/
void ccShadowPacket::AddPacket( int alpha, void *tag1, void *tag2 )
{
    ccShadowPacketList *plist;

    plist = GetPacketList( alpha );
    if ( plist->tage )
    {
        ccLinkPacketAfter( plist->tage, (_sceDmaTag *)tag1, (_sceDmaTag *)tag2 );
        plist->tage = (_sceDmaTag *)tag2;
    }
    else
    {
        plist->tags = (_sceDmaTag *)tag1;
        plist->tage = (_sceDmaTag *)tag2;
    }
}

/*
================
ccShadowPacket::ccShadowPacket
================
*/
ccShadowPacket::ccShadowPacket( short pri, ccView *view )
    : layer( pri, view )
{
    next = root;
    root = this;
    plistNum = 0;
    plistRoot = 0;
    type = 1;
    buffTw = 0;
    buffTh = 0;
    buffAdrs = 0;
    zbuffAdrs = 0;
    multi = 1;
    shift = 0;
    alpha = 32;
}

/*
================
ccShadowPacket::ccShadowPacket
================
*/
ccShadowPacket::ccShadowPacket( ccShadowChunk *chunk, ccView *view )
    : layer( chunk->pri, view )
{
    next = root;
    root = this;
    plistNum = 0;
    plistRoot = 0;
    type = 1;
    alpha = 32;
    SetMulti( chunk->multi );
    SetShift( chunk->shift );
    SetBuffer( chunk->buffx, chunk->buffy, chunk->buffw, chunk->buffh );
    SetZBuffer( chunk->zbuffx, chunk->zbuffy );
}

/*
================
ccShadowPacket::~ccShadowPacket
================
*/
ccShadowPacket::~ccShadowPacket()
{
    ccShadowPacket *shd;
    ccShadowPacket *old = 0;

    for ( shd = root; shd; shd = shd->next )
    {
        if ( shd == this )
        {
            if ( old )
            {
                old->next = shd->next;
            }
            else
            {
                root = shd->next;
            }
            break;
        }
        old = shd;
    }
}

/*
================
ccShadowPacket::SetBuffer
================
*/
void ccShadowPacket::SetBuffer( int x, int y, int w, int h )
{
    int tw;
    int th;

    buffAdrs = ccGetBuffAdrs( 0, x, y );
    for ( tw = 0; ( w >> tw ) > 1; tw++ )
    {
    }
    for ( th = 0; ( h >> th ) > 1; th++ )
    {
    }
    buffTw = tw;
    buffTh = th;
}


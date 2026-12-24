// shadow.cpp -- TODO: one-line purpose

#include "system/shadow.h"
#include "system/libccs.h"
#include "system/sysframe.h"
#include "system/sysdl.h"
#include "system/system.h"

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
#ifdef NON_MATCHING // 001400e0 SetShadowNormal2__FP6Spad00
static int SetShadowNormal2( Spad00 *s )
{
    float f;                                 // sp+48
    int i;                                   // s1
    // TODO
}
#endif

/*
================
SetShadowWork2
================
*/
#ifdef NON_MATCHING // 001403c0 SetShadowWork2__FP6Spad00iP12ccChunkIndex
static void SetShadowWork2( Spad00 *s, int nNum, ccChunkIndex * )
{
    int i;                                   // v1
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00141c80 TransFrameBuffer__FP7ccLayerssUcUcUiUi
static void TransFrameBuffer( ccLayer *layer, short tbp0, short tpsm, unsigned char tw, unsigned char th, unsigned int flag, unsigned int mask )
{
    short h;                                 // v1
    short sbw0;                              // s5
    short spsm;                              // s4
    short sbp0;                              // s3
    int spos[4];                             // sp+192
    int wpos[4];                             // sp+176
    tfb_Packet *pk;                          // v0
    // TODO
}
#endif

/*
================
FillTexBuffer
================
*/
#ifdef NON_MATCHING // 00142060 FillTexBuffer__FP7ccLayerssUcUcUiiUi
static void FillTexBuffer( ccLayer *layer, short tbp0, short tpsm, unsigned char tw, unsigned char th, unsigned int color, int alpha, unsigned int mask )
{
    short tbw0;                              // a0
    short h;                                 // v1
    ftb_Packet *pk;                          // v0
    // TODO
}
#endif

/*
================
ccShadowPacket::TransShadowTex
================
*/
#ifdef NON_MATCHING // 00142360 TransShadowTex__14ccShadowPacketFi
void ccShadowPacket::TransShadowTex( int flag )
{
    int zurey;                               // t2
    int zurex;                               // s4
    int i;                                   // t1
    int spos[4];                             // sp+208
    short tbw0;                              // s6
    short tbp0;                              // s7
    short th;                                // fp
    short tw;                                // sp+176
    short h;                                 // sp+160
    short w;                                 // v0
    BuffTransShdPacket *pk;                  // v0
    int ctrl;                                // s0
    static int zureTbl[10][2];                      // 0x002fb130
    // TODO
}
#endif

/*
================
ccShadowPacket::FillShadowBuff
================
*/
#ifdef NON_MATCHING // 00142820 FillShadowBuff__14ccShadowPacketFUc
void ccShadowPacket::FillShadowBuff( unsigned char alpha )
{
    int i;                                   // t0
    short tbp0;                              // v0
    short th;                                // t1
    short tw;                                // a3
    short h;                                 // a2
    short w;                                 // v0
    fsb_Packet *pk;                          // v0
    // TODO
}
#endif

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


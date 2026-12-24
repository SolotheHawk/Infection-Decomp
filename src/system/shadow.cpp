// shadow.cpp -- the shadow models' data, their VU1 packets, and the drawing of the shadow buffer

#include "system/shadow.h"
#include "system/libccs.h"
#include "system/sysframe.h"
#include "system/sysview.h"
#include "system/sysdl.h"
#include "system/system.h"
#include "system/sysdrawenv.h"
#include "system/libcc3d.h"
#include "system/sysmem.h"
#include "system/sysdebug.h"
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

// invented name: the DMA tag setter (libcc3d.cpp's helper)
static inline void ccSetDmaTag( _sceDmaTag *tag, int id, int qwc )
{
    *(u_long128 *)tag = 0;
    tag->id = id;
    tag->qwc = qwc;
}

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

// invented name: the cross product of two integer vectors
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

/*
================
SetShadowNormal2
================
*/
static int SetShadowNormal2( Spad00 *s )
{
    float f;
    int i;

    // written out, not -=, which loads the operands in the other order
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

// invented name: a shadow normal, copied whole (retail loads the four floats and then stores them)
struct ccShadowNormal
{
    float v[4];
};

/*
================
DecodeShadowModel
================
*/

#ifdef NON_MATCHING // 00140920 DecodeShadowModel__FP11ccMmatChunkP12ccChunkIndexP14ccStreamReaderR14ccVertexMinMum OPEN: 35 of 609 words, register/schedule: in the side-strip loop unum and sv1 trade registers (retail a3 and t1)
int DecodeShadowModel( ccMmatChunk *mmat, ccChunkIndex *index, ccStreamReader *readBuff, ccVertexMinMum &vmm )
{
    int vNum;
    int iNum;
    Spad00 *s;
    int i;
    int pNum;
    int size;
    u_long128 *data;
    short x;
    short y;
    short z;
    int id1;
    int id2;
    int id3;
    int nid;
    int cnt;
    int j;
    void *dp;
    sdnVif0 *nv0;
    float (*nd)[4];
    sdpVif0 *v0;
    sdpVif1 *v1;
    sdsVif0 *sv0;
    sdsVif1 *sv1;
    ccShadowDmaSide *sd;
    sdsVif2 *sv2;

    mmat->vertexData = 0;
    mmat->normalData = 0;
    mmat->colorData = 0;
    mmat->stData = 0;
    mmat->offsetTbl = 0;
    mmat->boneData = 0;
    mmat->bone2Id = 0;
    mmat->dmaTagData = 0;
    vNum = readBuff->ReadS32();
    iNum = readBuff->ReadS32();
    if ( !vNum )
    {
        return 1;
    }
    s = new Spad00;
    s->error = 0;
    s->idmax = 0;
    pNum = iNum / 3;
    s->iNum = iNum;
    s->vNum = vNum;
    s->wNum = 0;
    s->nNum = 0;
    size = iNum * 32;
    data = new u_long128[size / 16];
    s->pTbl = new ccShadowPolyWork[pNum];
    s->nTbl = new float[pNum][4];
    s->vTbl = new ccShadowVertWork[vNum];
    s->wTbl = new ccShadowWork[vNum * 3];
    s->inTbl = new int[pNum][4];
    for ( i = 0; i < s->vNum; i++ )
    {
        x = readBuff->ReadS16();
        s->vTbl[i].vec.x = x;
        y = readBuff->ReadS16();
        s->vTbl[i].vec.y = y;
        z = readBuff->ReadS16();
        s->vTbl[i].vec.z = z;
        if ( x < vmm.minx )
        {
            vmm.minx = x;
        }
        else if ( vmm.maxx < x )
        {
            vmm.maxx = x;
        }
        if ( y < vmm.miny )
        {
            vmm.miny = y;
        }
        else if ( vmm.maxy < y )
        {
            vmm.maxy = y;
        }
        if ( z < vmm.minz )
        {
            vmm.minz = z;
        }
        else if ( vmm.maxz < z )
        {
            vmm.maxz = z;
        }
    }
    readBuff->ReadPadding( 4 );
    s->nf0 = 0;
    s->nf1 = 0;
    s->nf2 = 0;
    for ( cnt = 0; cnt < pNum; cnt++ )
    {
        id1 = readBuff->ReadS32();
        id2 = readBuff->ReadS32();
        id3 = readBuff->ReadS32();
        ccShadowGetVertex( s->iv1, &s->vTbl[id1] );
        ccShadowGetVertex( s->iv2, &s->vTbl[id2] );
        ccShadowGetVertex( s->iv3, &s->vTbl[id3] );
        nid = SetShadowNormal2( s );
        s->pTbl[cnt].id1 = id1;
        s->pTbl[cnt].id2 = id2;
        s->pTbl[cnt].id3 = id3;
        s->pTbl[cnt].nid = nid;
        s->id1 = id1;
        s->id2 = id2;
        s->id3 = id3;
        SetShadowWork2( s, nid, index );
        s->id1 = id2;
        s->id2 = id3;
        s->id3 = id1;
        SetShadowWork2( s, nid, index );
        s->id1 = id3;
        s->id2 = id1;
        s->id3 = id2;
        SetShadowWork2( s, nid, index );
    }
    delete[] s->inTbl;
    if ( s->nf1 > s->nf0 )
    {
        s->error = 1;
    }
    if ( s->nNum > 494 )
    {
        s->error = 1;
    }
    if ( !s->wNum )
    {
        s->error = 1;
    }
    if ( s->error )
    {
        ccPrtChunkName( index );
        delete[] data;
        delete[] s->wTbl;
        delete[] s->vTbl;
        delete[] s->nTbl;
        delete[] s->pTbl;
        mmat->csBoneData = 0;
        mmat->csBoneSize = 0;
        delete s;
        return 1;
    }
    delete[] data;
    size = s->nNum * sizeof( *nd ) + sizeof( sdnVif0 );
    size += sizeof( sdpVif0 ) + ( pNum + 23 ) / 24 * sizeof( sdpVif1 ) + pNum * sizeof( ccShadowDmaPoly ) +
            ( pNum + 23 ) / 24 * sizeof( sdpVif2 );
    size += sizeof( sdsVif0 ) + ( s->wNum + 23 ) / 24 * sizeof( sdsVif1 ) + s->wNum * sizeof( ccShadowDmaSide ) +
            ( s->wNum + 23 ) / 24 * sizeof( sdsVif2 );
    dp = ccMalloc( size );
    mmat->csBoneData = dp;
    mmat->csBoneSize = size;
    mmat->dmaTagSize = s->nNum;
    nv0 = (sdnVif0 *)dp;
    nv0->vif[0] = 0;
    nv0->vif[1] = 0;
    nv0->vif[2] = 0;
    nv0->vif[3] = s->nNum << 16 | 0x6c000212;
    nd = (float (*)[4])( nv0 + 1 );
    for ( cnt = 0; cnt < s->nNum; cnt++ )
    {
        *(ccShadowNormal *)nd[cnt] = *(ccShadowNormal *)s->nTbl[cnt];
    }
    v0 = (sdpVif0 *)&nd[cnt];
    v0->vif[0] = 0x10000000;
    v0->vif[1] = 0x17000000;
    v0->vif[2] = 0x3000000;
    v0->vif[3] = 0x20000c2;
    v0->vif[4] = 0x30000000;
    v0->vif[5] = 0;
    v0->vif[6] = 0;
    v0->vif[7] = 0;
    v0->vif[8] = 0x3f800000;
    v0->vif[9] = 0x20000000;
    v0->vif[10] = 0x404000;
    v0->vif[11] = 0x1000303;
    v1 = (sdpVif1 *)( v0 + 1 );
    for ( i = 0; i < pNum; )
    {
        int unum = pNum - i;
        if ( unum > 24 )
        {
            unum = 24;
        }
        v1->vif[0] = 0x11000000;
        v1->vif[1] = 0x6c01c000;
        *(unsigned long *)&v1->vif[2] = unum | 0x5121c00000008000UL;
        *(unsigned long *)&v1->vif[4] = 0x555ee;
        v1->vif[6] = 0;
        v1->vif[7] = unum * 3 << 16 | 0x7d008001;
        ccShadowDmaPoly *pd = (ccShadowDmaPoly *)( v1 + 1 );
        for ( j = 0; j < unum; j++, i++ )
        {
            pd->v1 = s->vTbl[s->pTbl[i].id1].vec;
            pd->v2 = s->vTbl[s->pTbl[i].id2].vec;
            pd->v3 = s->vTbl[s->pTbl[i].id3].vec;
            pd->nid = s->pTbl[i].nid + 0x212;
            pd->d1 = 0;
            pd->d2 = 0;
            pd++;
        }
        sdpVif2 *v2 = (sdpVif2 *)pd;
        v2->vif[0] = 0x10000000;
        v2->vif[1] = 0x14000000 | (int)mc_DrawShadow2 >> 3;
        v2->vif[2] = 0;
        v2->vif[3] = 0;
        v1 = (sdpVif1 *)( v2 + 1 );
    }
    sv0 = (sdsVif0 *)v1;
    sv0->vif[0] = 0x11000000;
    sv0->vif[1] = 0x1000404;
    sv0->vif[2] = 0x3000000;
    sv0->vif[3] = 0x20000c2;
    sv1 = (sdsVif1 *)( sv0 + 1 );
    for ( i = 0; i < s->wNum; )
    {
        int unum = s->wNum - i;
        if ( unum > 24 )
        {
            unum = 24;
        }
        sv1->vif[0] = 0x11000000;
        sv1->vif[1] = 0x6c01c000;
        *(unsigned long *)&sv1->vif[2] = unum | 0x6122400000008000UL;
        *(unsigned long *)&sv1->vif[4] = 0x5555ee;
        sv1->vif[6] = 0;
        sv1->vif[7] = unum << 17 | 0x6d008001;
        sd = (ccShadowDmaSide *)( sv1 + 1 );
        for ( j = 0; j < unum; j++, i++ )
        {
            sd->v1 = s->vTbl[s->wTbl[i].id1].vec;
            sd->v2 = s->vTbl[s->wTbl[i].id2].vec;
            sd->idn1 = s->wTbl[i].idn1 + 0x212;
            sd->idn2 = s->wTbl[i].idn2 + 0x212;
            sd++;
        }
        sv2 = (sdsVif2 *)sd;
        sv2->vif[0] = 0x10000000;
        sv2->vif[1] = 0x14000000 | (int)mc_DrawShadow3 >> 3;
        sv2->vif[2] = 0;
        sv2->vif[3] = 0;
        sv1 = (sdsVif1 *)( sv2 + 1 );
    }
    delete[] s->wTbl;
    delete[] s->vTbl;
    delete[] s->nTbl;
    delete[] s->pTbl;
    delete s;
    return 0;
}
#endif

// invented name: a DMA tag that sends the size bytes at data by reference
static inline void ccShadowSetRefTag( _sceDmaTag *tag, void *data, unsigned int size )
{
    *(u_long128 *)tag = 0;
    tag->id = 0x30;
    tag->qwc = size >> 4;
    tag->next = (_sceDmaTag *)data;
}

/*
================
ccShadowModel::Draw
================
*/
#ifdef NON_MATCHING // 001412b0 Draw__13ccShadowModelFP16ccDrawModelParam OPEN: 170 of 428 words, register/schedule: same instructions; s and param trade saved registers (retail s3 and s5)
void ccShadowModel::Draw( ccDrawModelParam *param )
{
    int alpha;
    Spad01 *s;
    ccShadowPacket *shd;
    shdTransPacket *pk;
    float w;
    float nc;
    ccLayer *layer;
    ccView *view;
    float h;
    int bf = 0; // the debug info records it; nothing reads it
    float f;

    shd = ccDrawEnv::active->shadowPacket;
    if ( !shd )
    {
        return;
    }
    if ( !shd->type )
    {
        return;
    }
    if ( !mmat->csBoneSize )
    {
        return;
    }
    alpha = ccDrawEnv::active->shadowAlpha;
    if ( alpha <= 0 )
    {
        return;
    }
    if ( alpha > 128 )
    {
        alpha = 128;
    }
    s = (Spad01 *)ccSpadAlloc( sizeof( Spad01 ) );
    sceVu0UnitMatrix( s->m0 );
    f = 1.0f / vertexScale;
    s->m0[0][0] = s->m0[1][1] = s->m0[2][2] = f;
    sceVu0InversMatrix( s->m1, *param->local_world );
    s->m1[3][0] = s->m1[3][1] = s->m1[3][2] = 0;
    sceVu0CopyVector( s->sv, ccDrawEnv::active->shadowVector );
    sceVu0ApplyMatrix( s->ln, s->m1, s->sv );
    sceVu0MulMatrix( s->m1, s->m1, s->m0 );
    sceVu0ApplyMatrix( s->sv, s->m1, s->sv );
    if ( shd->type == 3 )
    {
        ccVu0ClearVector( s->sv );
    }
    else
    {
        sceVu0ScaleVector( s->sv, s->sv, ccDrawEnv::active->shadowLength );
    }
    s->sv[3] = 0;
    view = shd->layer.view;
    sceVu0MulMatrix( s->ls, view->world_screen, *param->local_world );
    sceVu0CopyVector( s->bbox[0], bbox->vertex[0] );
    sceVu0CopyVector( s->bbox[1], bbox->vertex[1] );
    sceVu0ScaleVector( s->bbox[2], s->ln, ccDrawEnv::active->shadowLength );
    if ( _ccCheckBoundingBoxEx( s->bbox, view, s->ls, (int)mc0_CheckBoundingBoxShadow >> 3 ) )
    {
        sceVu0UnitMatrix( s->m0 );
        s->m0[0][0] = s->m0[1][1] = s->m0[2][2] = vertexScale;
        sceVu0MulMatrix( s->ls, s->ls, s->m0 );
        view->GetScreenClip( s->spos );
        w = (short)( 1 << shd->buffTw );
        h = (short)( 1 << shd->buffTh );
        sceVu0UnitMatrix( s->m0 );
        sceVu0UnitMatrix( s->m1 );
        s->m0[3][0] = -s->spos[0];
        s->m0[3][1] = -s->spos[1];
        s->m1[0][0] = w / ( s->spos[2] - s->spos[0] );
        s->m1[1][1] = h / ( s->spos[3] - s->spos[1] );
        s->m1[3][0] = ( 4096.0f - w ) / 2.0f;
        s->m1[3][1] = ( 4096.0f - h ) / 2.0f;
        sceVu0MulMatrix( s->m0, s->m1, s->m0 );
        sceVu0MulMatrix( s->ls, s->m0, s->ls );
        sceVu0CopyMatrix( s->lc, s->ls );
        sceVu0UnitMatrix( s->cs );
        nc = view->bboxClipMin[3];
        if ( nc < 8.0f )
        {
            nc = 8.0f;
        }
        s->clipXY[0] = 0.5f * ( 4096.0f - w );
        s->clipXY[1] = 0.5f * ( 4096.0f - h );
        s->clipXY[2] = 0.5f * ( 4096.0f + w );
        s->clipXY[3] = 0.5f * ( 4096.0f + h );
        s->clipZ[0] = 0;
        s->clipZ[1] = 0;
        s->clipZ[2] = nc;
        s->clipZ[3] = 1.0f;
        sceVu0MulMatrix( s->m1, s->m0, view->view_screen );
        sceVu0ApplyMatrix( s->clipZ, s->m1, s->clipZ );
        s->shd = shd;
        switch ( shd->type )
        {
        case 1:
            s->color0 = 0x80000001;
            s->color1 = 0x80000001;
            s->alpha0 = alphaBlendTbl[1];
            s->alpha1 = alphaBlendTbl[2];
            break;
        case 2:
            s->color0 = 0x80000040;
            s->color1 = 0x80004000;
            s->alpha0 = alphaBlendTbl[1];
            s->alpha1 = alphaBlendTbl[1];
            break;
        case 3:
            s->color0 = 0x800000ff;
            s->color1 = 0x80000000;
            s->alpha0 = alphaBlendTbl[0];
            s->alpha1 = alphaBlendTbl[1];
            break;
        }
        sceVu0OuterProduct( s->n, ( *param->local_world )[0], ( *param->local_world )[1] );
        if ( sceVu0InnerProduct( s->n, ( *param->local_world )[2] ) < 0.0f )
        {
            s->color2 = s->color0;
            s->color0 = s->color1;
            s->color1 = s->color2;
            s->alpha2 = s->alpha0;
            s->alpha0 = s->alpha1;
            s->alpha1 = s->alpha2;
        }
        layer = &shd->layer;
        pk = (shdTransPacket *)layer->packetCtrl.GetWork( sizeof( shdTransPacket ) );
        if ( pk )
        {
            ccSetDmaTag( &pk->d0.dmaTag, 0x10, 19 );
            pk->d0.dmaTag.p[0] = 0x13000000;
            pk->d0.dmaTag.p[1] = 0x5000000;
            pk->d0.vifTag0[0] = 0x1000404;
            pk->d0.vifTag0[1] = 0;
            pk->d0.vifTag0[2] = 0;
            pk->d0.vifTag0[3] = 0x6c114184;
            pk->d0.up.clipXY0[0] = -1.0f * s->clipXY[0];
            pk->d0.up.clipXY0[1] = -1.0f * s->clipXY[1];
            pk->d0.up.clipXY0[2] = 0;
            pk->d0.up.clipXY0[3] = -1.0f;
            pk->d0.up.clipXY1[0] = s->clipXY[2];
            pk->d0.up.clipXY1[1] = s->clipXY[3];
            pk->d0.up.clipXY1[2] = 0;
            pk->d0.up.clipXY1[3] = 1.0f;
            sceVu0CopyVector( pk->d0.up.clipZ, s->clipZ );
            pk->d0.up.clipMin[0] = 0;
            pk->d0.up.clipMin[1] = 0;
            pk->d0.up.clipMin[2] = 0;
            pk->d0.up.clipMin[3] = view->bboxClipMin[3];
            pk->d0.up.clipMax[0] = 4095.75f;
            pk->d0.up.clipMax[1] = 4095.75f;
            pk->d0.up.clipMax[2] = 0;
            pk->d0.up.clipMax[3] = view->bboxClipMax[3];
            sceVu0CopyMatrix( pk->d0.up.local_screen, s->ls );
            pk->d0.up.gtag0[0] =
                SCE_GIF_SET_TAG( 2, 1, 1, SCE_GS_SET_PRIM( 5, 0, 0, 0, 1, 0, 0, 1, 0 ), 0, 1 );
            pk->d0.up.gtag0[1] = 0xeeeeeeeeeeeeeeeeUL;
            pk->d0.up.gtag1[0] = SCE_GIF_SET_TAG( (int)mmat->dmaTagSize, 0, 0, 0, 0, 1 );
            pk->d0.up.gtag1[1] = 5;
            pk->d0.up.color0 = s->color0;
            pk->d0.up.color1 = s->color1;
            pk->d0.up.color0a = pk->d0.up.color1a = 1;
            pk->d0.up.alpha0 = s->alpha0;
            pk->d0.up.alpha1 = s->alpha1;
            pk->d0.up.alpha0a = pk->d0.up.alpha1a = 0x43;
            sceVu0CopyVector( pk->d0.up.lightNormal, s->ln );
            sceVu0CopyVector( pk->d0.up.shadowVector, s->sv );
            pk->d0.vifTag1[0] = 0x14000000 | (int)mc_DrawShadow1 >> 3;
            pk->d0.vifTag1[1] = 0;
            pk->d0.vifTag1[2] = 0;
            pk->d0.vifTag1[3] = 0;
            ccShadowSetRefTag( &pk->d1.dmaTag, mmat->csBoneData, mmat->csBoneSize );
            ccSetDmaTag( &pk->d2.dmaTag, 0x20, 0 );
            shd->AddPacket( alpha, pk, &pk->d2.dmaTag );
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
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


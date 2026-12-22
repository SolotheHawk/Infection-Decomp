// sprite.cpp -- TODO: one-line purpose

#include "system/sprite.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"
#include "system/system.h"
#include "system/syslayer.h"
#include "system/sysblt.h"
#include "system/sysview.h"
#include "system/font.h"
#include "sdk/libvu0.h"

// the tag of a chunk index entry that hasn't resolved (libccs.cpp)
#define CC_CHUNK_UNSET      ( (ccChunkBasis *)4 )

static unsigned long ccSpriteGIFtagTF[2] = { 0x60ab400000008000, 0x0000000000535316 };
static unsigned long ccSpriteGIFtagTRF[2] = { 0xa0aa400000000001, 0x0000005353535316 };
static unsigned long ccSpriteGIFtagTG[2] = { 0xd0ae400000000001, 0x0005315315315316 };
static unsigned long ccSpriteGIFtagTRG[2] = { 0xd0ae400000000001, 0x0005315315315316 };
static unsigned long ccSpriteGIFtagF[2] = { 0x30a3400000008000, 0x0000000000000551 };
static unsigned long ccSpriteGIFtagRF[2] = { 0x50a2400000000001, 0x0000000000055551 };
static unsigned long ccSpriteGIFtagG[2] = { 0x80a6400000000001, 0x0000000051515151 };
static unsigned long ccSpriteGIFtagRG[2] = { 0x80a6400000000001, 0x0000000051515151 };

// MakePacketStr's work area in the scratchpad: the GIF registers of one character, then the string's layout
struct S
{   // size 0x230
    ccDma tex;                                   // 0x00
    ccDma rgba01;                                // 0x10
    ccDma rgba02;                                // 0x20
    ccDma rgba03;                                // 0x30
    ccDma rgba04;                                // 0x40
    ccDma trgba01;                               // 0x50
    ccDma trgba02;                               // 0x60
    ccDma trgba03;                               // 0x70
    ccDma trgba04;                               // 0x80
    ccDma srgba01;                               // 0x90
    ccDma srgba02;                               // 0xa0
    ccDma srgba03;                               // 0xb0
    ccDma srgba04;                               // 0xc0
    ccDma v01;                                   // 0xd0
    ccDma v02;                                   // 0xe0
    ccDma v03;                                   // 0xf0
    ccDma v04;                                   // 0x100
    ccDma t01;                                   // 0x110
    ccDma t02;                                   // 0x120
    ccDma t03;                                   // 0x130
    ccDma t04;                                   // 0x140
    int u;                                       // 0x150
    int v;                                       // 0x154
    int inv;                                     // 0x158
    int wu;                                      // 0x15c
    int wv;                                      // 0x160
    int wi;                                      // 0x164
    unsigned int cdi;                            // 0x168
    int bvi;                                     // 0x16c
    int rlim;                                    // 0x170
    float bvf[2][2];                             // 0x174
    sceVu0FVECTOR dv;                            // 0x190
    sceVu0FVECTOR sv;                            // 0x1a0
    sceVu0FVECTOR nxv;                           // 0x1b0
    sceVu0FVECTOR nyv;                           // 0x1c0
    sceVu0IVECTOR dvi;                           // 0x1d0
    sceVu0IVECTOR svi;                           // 0x1e0
    sceVu0FMATRIX m;                             // 0x1f0
};

/*
================
ccIndexChunk
================
*/
// invented name: the index's chunk, 0 while there is none (as libccs.cpp and libcc3d.cpp define it)
inline ccChunkBasis *ccIndexChunk( ccChunkIndex *index )
{
    if ( index->chunk != 0 && index->chunk != CC_CHUNK_UNSET )
    {
        return index->chunk;
    }
    return 0;
}

/*
================
ccDrawPacketCtrl::AddPacketFront
================
*/
// as fade.cpp and libcc3d.cpp define it (sysdl.h)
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
ccSprite::GetPacket
================
*/
inline ccDma *ccSprite::GetPacket()
{
    ccDma *p;
    ccLayer *l;

    l = layer;
    if ( l == 0 )
    {
        l = ccLayer::active;
    }
    if ( packet == 0 )
    {
        packet = (ccDma *)l->packetCtrl.GetWork( packetSize * 16 + 144 );
        if ( packet == 0 )
        {
            return 0;
        }
    }
    if ( ctrl & 8 )
    {
        p = packet + packetNum * ( nreg + 1 ) + 10;
    }
    else
    {
        p = packet + packetNum * nreg + 11;
    }
    return p;
}

/*
================
ccSpriteTex tex0
================
*/
// invented name: a texture's TEX0 with the CLUT's taken from its index, or def while the index has no chunk
static inline unsigned long ccGetTexClutTex0( ccTexChunk *tc, unsigned long def )
{
    return ( ccIndexChunk( tc->clutIndex )
                 ? *(unsigned long *)&tc->tex0 | *(unsigned long *)&( (ccClutChunk *)ccIndexChunk( tc->clutIndex ) )->tex0
                 : *(unsigned long *)&tc->tex0 )
        | def;
}

/*
================
ccSprite::ccSprite
================
*/
ccSprite::ccSprite()
{
    flipFlag = 0;
    ctrl = 0;
    type = 0;
    packetNum = 0;
    packetMax = 0;
    packetSize = 0;
    packet = 0;
    cx = cy = 0.0f;
    rot = 0.0f;
    dx = dy = 0.0f;
    sx = sy = 0.0f;
    su = sv = 0;
    wu = wv = 0;
    wi = 1;
    color[0][0] = color[0][1] = color[1][0] = color[1][1] = color[2][0] = color[2][1] = color[3][0]
        = color[3][1] = 0x8000000080;
    transp = 1.0f;
    alphaBlendType = 0;
    layer = 0;
    bltGrp = 0;
    texChunk = 0;
    clutChunk = 0;
}

/*
================
ccSprite::~ccSprite
================
*/
ccSprite::~ccSprite()
{
}

/*
================
ccSprite::SetPrim
================
*/
void ccSprite::SetPrim( int m, int t )
{
    if ( m == 0 )
    {
        return;
    }
    packetMax = m;
    type = t;
    switch ( t )
    {
    case 1:
        ctrl = 11;
        tag[0] = ccSpriteGIFtagTRF[0];
        tag[1] = ccSpriteGIFtagTRF[1];
        nreg = 10;
        packetSize = m * ( nreg + 1 ) + 1;
        break;
    case 2:
        ctrl = 13;
        tag[0] = ccSpriteGIFtagTG[0];
        tag[1] = ccSpriteGIFtagTG[1];
        nreg = 13;
        packetSize = m * ( nreg + 1 ) + 1;
        break;
    case 3:
        ctrl = 15;
        tag[0] = ccSpriteGIFtagTRG[0];
        tag[1] = ccSpriteGIFtagTRG[1];
        nreg = 13;
        packetSize = m * ( nreg + 1 ) + 1;
        break;
    case 5:
        ctrl = 10;
        tag[0] = ccSpriteGIFtagRF[0];
        tag[1] = ccSpriteGIFtagRF[1];
        nreg = 5;
        packetSize = m * ( nreg + 1 ) + 1;
        break;
    case 6:
        ctrl = 12;
        tag[0] = ccSpriteGIFtagG[0];
        tag[1] = ccSpriteGIFtagG[1];
        nreg = 8;
        packetSize = m * ( nreg + 1 ) + 1;
        break;
    case 7:
        ctrl = 14;
        tag[0] = ccSpriteGIFtagRG[0];
        tag[1] = ccSpriteGIFtagRG[1];
        nreg = 8;
        packetSize = m * ( nreg + 1 ) + 1;
        break;
    case 0:
        ctrl = 1;
        tag[0] = ccSpriteGIFtagTF[0];
        tag[1] = ccSpriteGIFtagTF[1];
        nreg = 6;
        packetSize = m * nreg + 2;
        break;
    case 4:
        ctrl = 0;
        tag[0] = ccSpriteGIFtagF[0];
        tag[1] = ccSpriteGIFtagF[1];
        nreg = 3;
        packetSize = m * nreg + 2;
        break;
    }
}

/*
================
ccSprite::SendPacket
================
*/
#ifdef NON_MATCHING // 0015abb0 SendPacket__8ccSpriteFv OPEN: 12 of 179 words, register: after SetTag retail holds the reloaded packet in a0 and &useGrp->dtag0 in v1, ours in v1 and a0
void ccSprite::SendPacket()
{
    ccDma *p;
    ccLayer *l;

    if ( flipFlag )
    {
        return;
    }
    l = layer;
    if ( l == 0 )
    {
        l = ccLayer::active;
    }
    if ( packetNum && packet )
    {
        p = packet + 9;
        p->ul128 = 0;
        if ( ctrl & 8 )
        {
            int pn;

            pn = packetNum * ( nreg + 1 );
            p->ul32[2] = 0x11000000;
            p->ul32[3] = pn | 0x50000000;
            ( p + 1 + pn - ( nreg + 1 ) )->ul64[0] |= 0x8000;
            p->ul64[0] = (unsigned int)( ( (unsigned int)( ( pn + 1 ) * 16 + 15 ) >> 4 ) - 1 + 0x20000000 );
            l->packetCtrl.AddPacketFront( &p->dmaTag, &p->dmaTag );
        }
        else
        {
            int pn;

            pn = packetNum * nreg;
            p->ul32[2] = 0x11000000;
            p->ul32[3] = ( pn + 1 ) | 0x50000000;
            p[1].ul64[0] = tag[0];
            p[1].ul64[1] = tag[1];
            p[1].ul32[0] |= packetNum;
            p->ul64[0] = (unsigned int)( ( (unsigned int)( ( pn + 2 ) * 16 + 15 ) >> 4 ) - 1 + 0x20000000 );
            l->packetCtrl.AddPacketFront( &p->dmaTag, &p->dmaTag );
        }
    }
    if ( packet )
    {
        SetTag( (ccSpriteTex *)packet );
        p = packet;
        p->ul64[0] = 0x20000008;
        l->packetCtrl.AddPacketFront( &p->dmaTag, &p->dmaTag );
        Trans();
    }
    packetNum = 0;
    packet = 0;
}
#endif

/*
================
ccSprite::MakePacket
================
*/
void ccSprite::MakePacket( int code, int t )
{
    char str[2];

    str[0] = code;
    if ( t == 0 )
    {
        str[1] = 0;
    }
    else
    {
        str[1] = -1;
    }
    MakePacketStr( str, t );
}

/*
================
ccSprite::MakePacketStr
================
*/
#ifdef NON_MATCHING // 0015aed0 MakePacketStr__8ccSpriteFPci OPEN: 176 of 1145 words, register: l and p take s1 and s3 the other way round; needs system/sprite.cpp in config/helper-regs.tsv (70 words with it)
void ccSprite::MakePacketStr( char *str, int t )
{
    int i;
    int nl;
    unsigned long a;
    ccDma *p;
    ccLayer *l;
    S *s;

    if ( flipFlag )
    {
        return;
    }
    if ( fontTex == 0 )
    {
        return;
    }
    l = layer;
    if ( l == 0 )
    {
        l = ccLayer::active;
    }
    p = GetPacket();
    if ( p == 0 )
    {
        return;
    }
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );

    if ( ctrl & 1 )
    {
        s->tex.ul128 = 0;
        s->tex.ul64[0] = *(unsigned long *)&tex0;
        s->u = su << 4;
        s->v = sv << 4;
        s->inv = ( 1 << tex0.TH ) << 4;
        s->wu = wu;
        s->wv = wv;
        s->wi = wi;
    }
    if ( ctrl & 2 )
    {
        sceVu0UnitMatrix( s->m );
        sceVu0RotMatrixZ( s->m, s->m, -rot );
        s->nxv[0] = sx;
        s->nxv[1] = 0.0f;
        s->nxv[2] = 0.0f;
        s->nxv[3] = 1.0f;
        sceVu0ApplyMatrix( s->nxv, s->m, s->nxv );
        s->nyv[0] = 0.0f;
        s->nyv[1] = sy;
        s->nyv[2] = 0.0f;
        s->nyv[3] = 1.0f;
        sceVu0ApplyMatrix( s->nyv, s->m, s->nyv );
        s->dv[0] = cx;
        s->dv[1] = cy;
        s->dv[2] = 0.0f;
        s->dv[3] = 1.0f;
        sceVu0ApplyMatrix( s->dv, s->m, s->dv );
        s->dv[0] += dx;
        s->dv[1] += dy;
        s->dv[2] = 0.0f;
        s->dv[3] = 1.0f;
        s->bvf[0][0] = s->dv[0];
        s->bvf[0][1] = s->dv[1];
        s->bvf[1][0] = dx;
        s->bvf[1][1] = dy;
    }
    else
    {
        s->dv[0] = dx + cx;
        s->dv[1] = dy + cy;
        s->dv[2] = 0.0f;
        s->dv[3] = 1.0f;
        l->view->ApplyLayerScreenMatrix( s->dvi, s->dv );
        s->sv[0] = sx * l->view->layer_screen[0][0];
        s->sv[1] = sy * l->view->layer_screen[1][1];
        s->sv[2] = 0.0f;
        s->sv[3] = 1.0f;
        sceVu0FTOI0Vector( s->svi, s->sv );
        s->bvi = s->dvi[0];
        s->bvf[1][0] = dx;
    }

    a = ( color[0][1] >> 32 ) & 0xff;
    a = (unsigned long)( (float)a * transp );
    s->trgba01.ul64[0] = color[0][0];
    s->trgba01.ul64[1] = ( color[0][1] & 0xff ) | ( a << 32 );
    if ( ctrl & 4 )
    {
        a = ( color[1][1] >> 32 ) & 0xff;
        a = (unsigned long)( (float)a * transp );
        s->trgba02.ul64[0] = color[1][0];
        s->trgba02.ul64[1] = ( color[1][1] & 0xff ) | ( a << 32 );
        a = ( color[2][1] >> 32 ) & 0xff;
        a = (unsigned long)( (float)a * transp );
        s->trgba03.ul64[0] = color[2][0];
        s->trgba03.ul64[1] = ( color[2][1] & 0xff ) | ( a << 32 );
        a = ( color[3][1] >> 32 ) & 0xff;
        a = (unsigned long)( (float)a * transp );
        s->trgba04.ul64[0] = color[3][0];
        s->trgba04.ul64[1] = ( color[3][1] & 0xff ) | ( a << 32 );
    }
    if ( ctrl & 0x10 )
    {
        a = ( color[0][1] >> 32 ) & 0xff;
        a = (unsigned long)( (float)a * transp );
        s->srgba01.ul64[0] = 0x1000000010;
        s->srgba01.ul64[1] = ( a << 32 ) | 0x10;
        if ( ctrl & 4 )
        {
            a = ( color[1][1] >> 32 ) & 0xff;
            a = (unsigned long)( (float)a * transp );
            s->srgba02.ul64[0] = 0x1000000010;
            s->srgba02.ul64[1] = ( a << 32 ) | 0x10;
            a = ( color[2][1] >> 32 ) & 0xff;
            a = (unsigned long)( (float)a * transp );
            s->srgba03.ul64[0] = 0x1000000010;
            s->srgba03.ul64[1] = ( a << 32 ) | 0x10;
            a = ( color[3][1] >> 32 ) & 0xff;
            a = (unsigned long)( (float)a * transp );
            s->srgba04.ul64[0] = 0x1000000010;
            s->srgba04.ul64[1] = ( a << 32 ) | 0x10;
        }
    }

    for ( ;; )
    {
        s->cdi = *str++;
        s->cdi = (unsigned char)s->cdi;
        nl = 0;
        if ( t == 0 )
        {
            if ( s->cdi == 0 )
            {
                break;
            }
            if ( s->cdi == 10 )
            {
                nl = 1;
            }
            if ( s->cdi <= 32 || s->cdi >= 128 )
            {
                goto advance;
            }
            s->cdi -= 32;
        }
        else
        {
            if ( s->cdi == 255 )
            {
                break;
            }
            if ( s->cdi == 254 )
            {
                nl = 1;
            }
        }
        if ( nl )
        {
            if ( ctrl & 2 )
            {
                s->bvf[0][0] += s->nyv[0];
                s->bvf[0][1] += s->nyv[1];
                s->dv[0] = s->bvf[0][0];
                s->dv[1] = s->bvf[0][1];
                dx = s->bvf[1][0] + s->nyv[0];
                dy = s->bvf[1][1] + s->nyv[1];
            }
            else
            {
                s->dvi[0] = s->bvi;
                s->dvi[1] += s->svi[1];
                dx = s->bvf[1][0];
                dy += sy;
            }
            continue;
        }

        for ( i = 0; i < 2; i++ )
        {
            if ( packetNum >= packetMax )
            {
                goto end;
            }
            if ( i == 0 )
            {
                if ( !( ctrl & 0x10 ) )
                {
                    continue;
                }
                if ( ctrl & 2 )
                {
                    s->dv[0] += l->view->layer_screen[0][0];
                    s->dv[1] += l->view->layer_screen[1][1];
                }
                else
                {
                    s->dvi[0] += l->view->layer_screen[0][0];
                    s->dvi[1] += l->view->layer_screen[1][1];
                }
                s->rgba01.ul128 = s->srgba01.ul128;
                s->rgba02.ul128 = s->srgba02.ul128;
                s->rgba03.ul128 = s->srgba03.ul128;
                s->rgba04.ul128 = s->srgba04.ul128;
            }
            else
            {
                if ( ctrl & 0x10 )
                {
                    if ( ctrl & 2 )
                    {
                        s->dv[0] -= l->view->layer_screen[0][0];
                        s->dv[1] -= l->view->layer_screen[1][1];
                    }
                    else
                    {
                        s->dvi[0] -= l->view->layer_screen[0][0];
                        s->dvi[1] -= l->view->layer_screen[1][1];
                    }
                }
                s->rgba01.ul128 = s->trgba01.ul128;
                s->rgba02.ul128 = s->trgba02.ul128;
                s->rgba03.ul128 = s->trgba03.ul128;
                s->rgba04.ul128 = s->trgba04.ul128;
            }

            if ( ctrl & 8 )
            {
                if ( ctrl & 1 )
                {
                    s->t01.ul128 = 0;
                    s->t01.ul32[0] = s->u * ( s->cdi % s->wi ) + s->wu;
                    s->t01.ul32[1] = s->inv - s->wv - s->v * ( s->cdi / s->wi ) - 1;
                    s->t02.ul128 = s->t01.ul128;
                    s->t02.ul32[1] -= s->v - 1;
                    s->t03.ul128 = s->t01.ul128;
                    s->t03.ul32[0] += s->u;
                    s->t04.ul128 = s->t01.ul128;
                    s->t04.ul32[0] += s->u;
                    s->t04.ul32[1] -= s->v - 1;
                    if ( ctrl & 0x20 )
                    {
                        s->v01.ul128 = s->t01.ul128;
                        s->t01.ul128 = s->t03.ul128;
                        s->t03.ul128 = s->v01.ul128;
                        s->v01.ul128 = s->t02.ul128;
                        s->t02.ul128 = s->t04.ul128;
                        s->t04.ul128 = s->v01.ul128;
                        s->t01.ul32[0]--;
                        s->t02.ul32[0]--;
                        s->t03.ul32[0]--;
                        s->t04.ul32[0]--;
                    }
                    if ( ctrl & 0x40 )
                    {
                        s->v01.ul128 = s->t01.ul128;
                        s->t01.ul128 = s->t02.ul128;
                        s->t02.ul128 = s->v01.ul128;
                        s->v01.ul128 = s->t03.ul128;
                        s->t03.ul128 = s->t04.ul128;
                        s->t04.ul128 = s->v01.ul128;
                    }
                }
                if ( ctrl & 2 )
                {
                    s->rlim = 0;
                    l->view->ApplyLayerScreenMatrix( s->dvi, s->dv );
                    if ( s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8e00
                        || s->dvi[1] + s->svi[1] < 0x7200 )
                    {
                        s->rlim++;
                    }
                    s->v01.ul128 = 0;
                    s->v01.ul32[0] = s->dvi[0];
                    s->v01.ul32[1] = s->dvi[1];
                    s->sv[0] = s->dv[0] + s->nyv[0];
                    s->sv[1] = s->dv[1] + s->nyv[1];
                    s->sv[2] = 0.0f;
                    s->sv[3] = 1.0f;
                    l->view->ApplyLayerScreenMatrix( s->dvi, s->sv );
                    if ( s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8e00
                        || s->dvi[1] + s->svi[1] < 0x7200 )
                    {
                        s->rlim++;
                    }
                    s->v02.ul128 = 0;
                    s->v02.ul32[0] = s->dvi[0];
                    s->v02.ul32[1] = s->dvi[1];
                    s->sv[0] = s->dv[0] + s->nxv[0];
                    s->sv[1] = s->dv[1] + s->nxv[1];
                    s->sv[2] = 0.0f;
                    s->sv[3] = 1.0f;
                    l->view->ApplyLayerScreenMatrix( s->dvi, s->sv );
                    if ( s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8e00
                        || s->dvi[1] + s->svi[1] < 0x7200 )
                    {
                        s->rlim++;
                    }
                    s->v03.ul128 = 0;
                    s->v03.ul32[0] = s->dvi[0];
                    s->v03.ul32[1] = s->dvi[1];
                    s->sv[0] = s->dv[0] + s->nxv[0] + s->nyv[0];
                    s->sv[1] = s->dv[1] + s->nxv[1] + s->nyv[1];
                    s->sv[2] = 0.0f;
                    s->sv[3] = 1.0f;
                    l->view->ApplyLayerScreenMatrix( s->dvi, s->sv );
                    if ( s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8e00
                        || s->dvi[1] + s->svi[1] < 0x7200 )
                    {
                        s->rlim++;
                    }
                    s->v04.ul128 = 0;
                    s->v04.ul32[0] = s->dvi[0];
                    s->v04.ul32[1] = s->dvi[1];
                    if ( s->rlim >= 4 )
                    {
                        continue;
                    }
                }
                else
                {
                    if ( s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8e00
                        || s->dvi[1] + s->svi[1] < 0x7200 )
                    {
                        continue;
                    }
                    s->v01.ul128 = 0;
                    s->v01.ul32[0] = s->dvi[0];
                    s->v01.ul32[1] = s->dvi[1];
                    s->v02.ul128 = s->v01.ul128;
                    s->v02.ul32[1] += s->svi[1];
                    s->v03.ul128 = s->v01.ul128;
                    s->v03.ul32[0] += s->svi[0];
                    s->v04.ul128 = s->v01.ul128;
                    s->v04.ul32[0] += s->svi[0];
                    s->v04.ul32[1] += s->svi[1];
                }
                p[0].ul64[0] = tag[0];
                p[0].ul64[1] = tag[1];
                switch ( type )
                {
                case 1:
                    p[1].ul128 = s->tex.ul128;
                    p[2].ul128 = s->rgba01.ul128;
                    p[3].ul128 = s->t01.ul128;
                    p[4].ul128 = s->v01.ul128;
                    p[5].ul128 = s->t02.ul128;
                    p[6].ul128 = s->v02.ul128;
                    p[7].ul128 = s->t03.ul128;
                    p[8].ul128 = s->v03.ul128;
                    p[9].ul128 = s->t04.ul128;
                    p[10].ul128 = s->v04.ul128;
                    break;
                case 2:
                case 3:
                    p[1].ul128 = s->tex.ul128;
                    p[2].ul128 = s->rgba01.ul128;
                    p[3].ul128 = s->t01.ul128;
                    p[4].ul128 = s->v01.ul128;
                    p[5].ul128 = s->rgba02.ul128;
                    p[6].ul128 = s->t02.ul128;
                    p[7].ul128 = s->v02.ul128;
                    p[8].ul128 = s->rgba03.ul128;
                    p[9].ul128 = s->t03.ul128;
                    p[10].ul128 = s->v03.ul128;
                    p[11].ul128 = s->rgba04.ul128;
                    p[12].ul128 = s->t04.ul128;
                    p[13].ul128 = s->v04.ul128;
                    break;
                case 5:
                    p[1].ul128 = s->rgba01.ul128;
                    p[2].ul128 = s->v01.ul128;
                    p[3].ul128 = s->v02.ul128;
                    p[4].ul128 = s->v03.ul128;
                    p[5].ul128 = s->v04.ul128;
                    break;
                case 6:
                case 7:
                    p[1].ul128 = s->rgba01.ul128;
                    p[2].ul128 = s->v01.ul128;
                    p[3].ul128 = s->rgba02.ul128;
                    p[4].ul128 = s->v02.ul128;
                    p[5].ul128 = s->rgba03.ul128;
                    p[6].ul128 = s->v03.ul128;
                    p[7].ul128 = s->rgba04.ul128;
                    p[8].ul128 = s->v04.ul128;
                    break;
                }
                packetNum++;
                p += nreg + 1;
            }
            else
            {
                if ( s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8e00
                        || s->dvi[1] + s->svi[1] < 0x7200 )
                {
                    continue;
                }
                s->v01.ul128 = 0;
                s->v01.ul32[0] = s->dvi[0];
                s->v01.ul32[1] = s->dvi[1];
                s->v02.ul128 = s->v01.ul128;
                s->v02.ul32[0] += s->svi[0];
                s->v02.ul32[1] += s->svi[1];
                if ( ctrl & 1 )
                {
                    s->t01.ul128 = 0;
                    s->t01.ul32[0] = s->u * ( s->cdi % s->wi ) + s->wu;
                    s->t01.ul32[1] = s->inv - s->wv - s->v * ( s->cdi / s->wi ) - 1;
                    s->t02.ul128 = s->t01.ul128;
                    s->t02.ul32[0] += s->u;
                    s->t02.ul32[1] -= s->v - 1;
                    if ( ctrl & 0x20 )
                    {
                        s->v03.ul32[0] = s->t01.ul32[0];
                        s->t01.ul32[0] = s->t02.ul32[0];
                        s->t02.ul32[0] = s->v03.ul32[0];
                        s->t01.ul32[0]--;
                        s->t02.ul32[0]--;
                    }
                    if ( ctrl & 0x40 )
                    {
                        s->v03.ul32[1] = s->t01.ul32[1];
                        s->t01.ul32[1] = s->t02.ul32[1];
                        s->t02.ul32[1] = s->v03.ul32[1];
                    }
                    p[0].ul128 = s->tex.ul128;
                    p[1].ul128 = s->rgba01.ul128;
                    p[2].ul128 = s->t01.ul128;
                    p[3].ul128 = s->v01.ul128;
                    p[4].ul128 = s->t02.ul128;
                    p[5].ul128 = s->v02.ul128;
                }
                else
                {
                    p[0].ul128 = s->rgba01.ul128;
                    p[1].ul128 = s->v01.ul128;
                    p[2].ul128 = s->v02.ul128;
                }
                packetNum++;
                p += nreg;
            }
        }
advance:
        if ( ctrl & 2 )
        {
            s->dv[0] += s->nxv[0];
            s->dv[1] += s->nxv[1];
            dx += s->nxv[0];
            dy += s->nxv[1];
        }
        else
        {
            s->dvi[0] += s->svi[0];
            dx += sx;
        }
    }
end:
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccSprite::SetTag
================
*/
void ccSprite::SetTag( ccSpriteTex *t )
{
    *(u_long128 *)&t->nextTag = 0;
    t->nextTag.p[0] = 0x11000000;
    t->nextTag.p[1] = 0x50000008;
    *(u_long128 *)&t->giftag = 0;
    t->giftag.NLOOP = 7;
    t->giftag.EOP = 1;
    t->giftag.NREG = 1;
    t->giftag.REGS0 = 14;
    t->testaddr = 71;
    *(unsigned long *)&t->test = 0x30000;
    t->zbufaddr = 78;
    *(unsigned long *)&t->zbuf = ccSys->zbuf_1 | 0x100000000;
    t->texflushaddr = 63;
    *(unsigned long *)&t->texflush = 0;
    t->tex0addr = 6;
    t->tex0 = tex0;
    t->tex1addr = 20;
    t->tex1 = tex1;
    t->tex1.MXL = 0;
    t->clamp1addr = 8;
    *(unsigned long *)&t->clamp1 = 0;
    t->alpha1addr = 66;
    *(unsigned long *)&t->alpha1 = alphaBlendTbl[alphaBlendType];
}

/*
================
ccSprite::CopyTex
================
*/
void ccSprite::CopyTex( ccSprite *m )
{
    tex0 = m->tex0;
    tex1 = m->tex1;
}

/*
================
ccSprite::Trans
================
*/
void ccSprite::Trans()
{
    ccLayer *l;

    l = layer;
    if ( l == 0 )
    {
        l = ccLayer::active;
    }
    if ( texChunk )
    {
        if ( texChunk->bltData )
        {
            texChunk->bltData->SendUnlocked( l, texChunk->mipmap + 1 );
        }
        if ( clutChunk && clutChunk->bltData )
        {
            clutChunk->bltData->SendUnlocked( l );
        }
    }
    else if ( bltGrp )
    {
        bltGrp->AddLoadImageDL( l );
    }
}

/*
================
ccSprite::SetTex
================
*/
#ifdef NON_MATCHING // 0015c2f0 SetTex__8ccSpriteFPcPci OPEN: 30 of 110 words, register and load order in the inlined TEX0 helper
void ccSprite::SetTex( char *ccs, char *chunk, int tr )
{
    ccClutChunk *cc;
    ccTexChunk *tc;
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( ccs );
    tc = (ccTexChunk *)ccsc->GetChunk( chunk );
    cc = 0;
    if ( tc )
    {
        cc = (ccClutChunk *)ccIndexChunk( tc->clutIndex );
        if ( cc )
        {
            *(unsigned long *)&tex0 = ccGetTexClutTex0( tc, *(unsigned long *)&cc->tex0 );
            tex1 = tc->tex1;
        }
        else
        {
            *(unsigned long *)&tex0 = ccGetTexClutTex0( tc, 0 );
            tex1 = tc->tex1;
        }
    }
    else
    {
        *(unsigned long *)&tex0 = 0;
        *(unsigned long *)&tex1 = 0;
    }
    if ( tr )
    {
        texChunk = tc;
        clutChunk = cc;
    }
}
#endif

/*
================
ccMask::ccMask
================
*/
ccMask::ccMask( int m, int ms )
{
    SetPrim( m, 0 );
    msp = 0;
    if ( ms )
    {
        msp = new ccSprite;
        msp->SetPrim( ms, 1 );
    }
}

/*
================
ccMask::~ccMask
================
*/
ccMask::~ccMask()
{
    if ( msp )
    {
        delete msp;
    }
}

/*
================
ccMask::SendPacketS
================
*/
void ccMask::SendPacketS()
{
    if ( msp )
    {
        msp->SendPacket();
    }
    if ( packetNum == 0 )
    {
        GetPacket();
    }
    SendPacket();
}

/*
================
ccMask::MakePacketS
================
*/
#ifdef NON_MATCHING // 0015c690 MakePacketS__6ccMaskFii OPEN: 9 of 156 words, register: needs system/sprite.cpp in config/helper-regs.tsv (5 words with it)
void ccMask::MakePacketS( int code, int t )
{
    msp->CopyTex( this );
    SetSpriteLayer( msp, layer );
    SetSpriteSource( msp, wu >> 4, wv >> 4, wi );
    SetSpriteSrcSize( msp, su, sy );
    SetSpriteDrawSize( msp, sx, sy );
    SetSpritePos( msp, dx, dy );
    SetSpriteRGB( msp, GetSpriteRGBA( this ) );
    SetSpriteAlpha( msp, GetSpriteAlpha( this ) );
    SetSpriteTransp( msp, transp );
    SetSpriteRot( msp, rot );
    SetSpriteCenter( msp, cx, cy );
    SetSpriteCtrl( msp, 0x10, ctrl & 0x10 );
    SetSpriteCtrl( msp, 0x20, ctrl & 0x20 );
    SetSpriteCtrl( msp, 0x40, ctrl & 0x40 );
    msp->MakePacket( code, t );
}
#endif


// fade.cpp -- screen fade and flash effects

#include "system/fade.h"
#include "sdk/libvu0.h"
#include "sdk/sce.h"
#include "system/sysdl.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/sysview.h"

static unsigned long ccFadeGIFtag[2] = { 0x80a2400000000001UL, 0x0000000051515151UL };

// the packet's scratchpad work (unit-private)
class S
{   // size 0xc0
public:
    ccDma rgba;                                  // 0x00
    ccDma v01;                                   // 0x10
    ccDma v02;                                   // 0x20
    ccDma v03;                                   // 0x30
    ccDma v04;                                   // 0x40
    sceVu0FVECTOR dv;                            // 0x50
    sceVu0FVECTOR sv;                            // 0x60
    sceVu0IVECTOR dvi;                           // 0x70
    sceVu0IVECTOR svi;                           // 0x80
    long r;                                      // 0x90
    long g;                                      // 0x98
    long b;                                      // 0xa0
    long a;                                      // 0xa8
    long t0;                                     // 0xb0
    long t1;                                     // 0xb8
};

/*
================
ccDrawPacketCtrl::AddPacketFront
================
*/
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
ccScFade::ccScFade
================
*/
ccScFade::ccScFade()
{
    int i;

    flipFlag = 0;
    for ( i = 0; i < 4; i++ )
    {
        elm[i].status = 0;
    }
    layer = 0;
}

/*
================
ccScFade::~ccScFade
================
*/
ccScFade::~ccScFade()
{
}

/*
================
ccScFade::Init
================
*/
void ccScFade::Init()
{
    int i;

    for ( i = 0; i < 4; i++ )
    {
        elm[i].status = 0;
    }
}

/*
================
ccScFade::SendPacket
================
*/
void ccScFade::SendPacket()
{
    ccLayer *l;
    ccDma *p;
    int i;
    ccScFadeElement *e;
    S *s;
    ccDma *pp;
    int pn;

    if ( !flipFlag )
    {
        s = (S *)ccSys->spadAdrs;
        ccSys->spadAdrs += sizeof( S );
        l = layer;
        if ( !l )
        {
            l = fontLayer;
        }
        p = 0;
        pp = 0;
        pn = 0;
        {
            ccScFadeElement *e;
            int i;

            for ( i = 0; i < 4; i++ )
            {
                e = &elm[i];
                if ( e->status & 1 )
                {
                    pn++;
                }
            }
        }
        if ( pn )
        {
            pp = (ccDma *)l->packetCtrl.GetWork( ( pn * 9 + 1 ) * 16 + 112 );
            if ( pp )
            {
                p = pp + 8;
            }
            for ( i = 0; i < 4; i++ )
            {
                e = &elm[i];
                if ( e->status & 1 )
                {
                    if ( p )
                    {
                        s->t0 = e->col0 & 0xff;
                        s->t1 = e->col1 & 0xff;
                        s->r = e->cnt * ( s->t1 - s->t0 ) / e->tcnt;
                        s->r = ( s->r + s->t0 ) & 0xff;
                        s->t0 = ( e->col0 >> 8 ) & 0xff;
                        s->t1 = ( e->col1 >> 8 ) & 0xff;
                        s->g = e->cnt * ( s->t1 - s->t0 ) / e->tcnt;
                        s->g = ( s->g + s->t0 ) & 0xff;
                        s->t0 = ( e->col0 >> 16 ) & 0xff;
                        s->t1 = ( e->col1 >> 16 ) & 0xff;
                        s->b = e->cnt * ( s->t1 - s->t0 ) / e->tcnt;
                        s->b = ( s->b + s->t0 ) & 0xff;
                        s->t0 = ( e->col0 >> 24 ) & 0xff;
                        s->t1 = ( e->col1 >> 24 ) & 0xff;
                        s->a = e->cnt * ( s->t1 - s->t0 ) / e->tcnt;
                        s->a = ( s->a + s->t0 ) & 0xff;
                        s->rgba.ul128 = 0;
                        s->rgba.ul64[0] = ( s->g << 32 ) | s->r;
                        s->rgba.ul64[1] = ( s->a << 32 ) | s->b;
                        s->dv[0] = e->dx;
                        s->dv[1] = e->dy;
                        s->dv[2] = 0.0f;
                        s->dv[3] = 1.0f;
                        l->view->ApplyLayerScreenMatrix( s->dvi, s->dv );
                        s->sv[0] = e->sx * l->view->layer_screen[0][0];
                        s->sv[1] = e->sy * l->view->layer_screen[1][1];
                        s->sv[2] = 0.0f;
                        s->sv[3] = 1.0f;
                        sceVu0FTOI0Vector( s->svi, s->sv );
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
                        p[0].ul64[0] = ccFadeGIFtag[0];
                        p[0].ul64[1] = ccFadeGIFtag[1];
                        p[1].ul128 = s->rgba.ul128;
                        p[2].ul128 = s->v01.ul128;
                        p[3].ul128 = s->rgba.ul128;
                        p[4].ul128 = s->v02.ul128;
                        p[5].ul128 = s->rgba.ul128;
                        p[6].ul128 = s->v03.ul128;
                        p[7].ul128 = s->rgba.ul128;
                        p[8].ul128 = s->v04.ul128;
                        p += 9;
                    }
                    e->cnt++;
                    if ( e->cnt > e->tcnt )
                    {
                        if ( e->status & 2 )
                        {
                            e->status = 0;
                        }
                        else if ( e->status & 4 )
                        {
                            e->status &= ~4;
                            e->status |= 2;
                            e->cnt = 0;
                            e->tcnt = e->tcnt1;
                            e->col0 = e->col1;
                            e->col1 = e->col1 & 0xffffff;
                        }
                        else if ( e->status & 8 )
                        {
                            e->status &= ~8;
                            e->status |= 4;
                            e->cnt = 0;
                            e->tcnt = e->tcnt2;
                            e->col0 = e->col1;
                        }
                        else
                        {
                            e->cnt = e->tcnt;
                        }
                    }
                }
            }
        }
        ccSys->spadAdrs = (unsigned int)s;
        if ( pp )
        {
            p = pp + 7;
            p->ul128 = 0;
            p->ul32[2] = 0x11000000;
            p->ul32[3] = 0x50000000 | ( pn * 9 );
            p[( pn - 1 ) * 9 + 1].ul64[0] |= 0x8000;
            p->ul64[0] = ( ( ( pn * 9 + 1 ) * 16 + 15u ) >> 4 ) + 0x1fffffff;
            l->packetCtrl.AddPacketFront( &p->dmaTag, &p->dmaTag );
            SetTag( (ccScFadeTexDL *)pp );
            pp->ul64[0] = 0x20000006;
            l->packetCtrl.AddPacketFront( &pp->dmaTag, &pp->dmaTag );
        }
    }
}

/*
================
ccScFade::EntryFlash
================
*/
int ccScFade::EntryFlash( int t, int c0, float dx, float dy, float sx, float sy )
{
    int pn;
    ccScFadeElement *e;
    int i;

    pn = -1;
    for ( i = 0; i < 4; i++ )
    {
        e = &elm[i];
        if ( e->status == 0 )
        {
            e->status = 3;
            e->tcnt = t;
            e->cnt = 0;
            e->col0 = c0;
            e->col1 = c0 & 0xffffff;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

/*
================
ccScFade::EntryFlash2
================
*/
int ccScFade::EntryFlash2( int t0, int t1, int c0, float dx, float dy, float sx, float sy )
{
    int pn;
    ccScFadeElement *e;
    int i;

    pn = -1;
    for ( i = 0; i < 4; i++ )
    {
        e = &elm[i];
        if ( e->status == 0 )
        {
            e->status = 5;
            e->tcnt = t0;
            e->tcnt1 = t1;
            e->cnt = 0;
            e->col0 = c0 & 0xffffff;
            e->col1 = c0;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

/*
================
ccScFade::EntryFlash3
================
*/
int ccScFade::EntryFlash3( int t0, int t1, int t2, int c0, float dx, float dy, float sx, float sy )
{
    int pn;
    ccScFadeElement *e;
    int i;

    pn = -1;
    for ( i = 0; i < 4; i++ )
    {
        e = &elm[i];
        if ( e->status == 0 )
        {
            e->status = 9;
            e->tcnt = t0;
            e->tcnt1 = t1;
            e->tcnt2 = t2;
            e->cnt = 0;
            e->col0 = c0 & 0xffffff;
            e->col1 = c0;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

/*
================
ccScFade::EntryFade
================
*/
int ccScFade::EntryFade( int t, int c0, int c1, float dx, float dy, float sx, float sy )
{
    int pn;
    ccScFadeElement *e;
    int i;

    pn = -1;
    for ( i = 0; i < 4; i++ )
    {
        e = &elm[i];
        if ( e->status == 0 )
        {
            e->status = 1;
            e->tcnt = t;
            e->cnt = 0;
            e->col0 = c0;
            e->col1 = c1;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

/*
================
ccScFade::ContinueFade
================
*/
void ccScFade::ContinueFade( int en, int t, int c1 )
{
    ccScFadeElement *e;

    e = &elm[en];
    e->status = 1;
    e->tcnt = t;
    e->cnt = 0;
    e->col0 = e->col1;
    e->col1 = c1;
}

/*
================
ccScFade::CheckFade
================
*/
#ifdef NON_MATCHING // 001604d0 CheckFade__8ccScFadeFi MATCH-PENDING: exact only through an (unsigned char) cast on a 0/1 result: retail's andi 0xff suggests an inline helper returning unsigned char
int ccScFade::CheckFade( int pn )
{
    ccScFadeElement *e;

    e = &elm[pn];
    return (unsigned char)( e->cnt >= e->tcnt ? 0 : 1 );
}
#endif

/*
================
ccScFade::DeleteFade
================
*/
void ccScFade::DeleteFade( int pn )
{
    elm[pn].status = 0;
}

/*
================
ccScFade::SetTag
================
*/
void ccScFade::SetTag( ccScFadeTexDL *t )
{
    *(u_long128 *)&t->nextTag = 0;
    t->nextTag.p[0] = 0x11000000;
    t->nextTag.p[1] = 0x50000006;
    *(u_long128 *)&t->giftag = 0;
    t->giftag.NLOOP = 5;
    t->giftag.EOP = 1;
    t->giftag.NREG = 1;
    t->giftag.REGS0 = 14;
    t->testaddr = 0x47;
    *(unsigned long *)&t->test = 0x30000;
    t->zbufaddr = 0x4e;
    *(unsigned long *)&t->zbuf = ccSys->zbuf_1 | (unsigned long)1 << 32;
    t->alpha1addr = 0x42;
    *(unsigned long *)&t->alpha1 = 0x44;
    t->pabeaddr = 0x49;
    *(unsigned long *)&t->pabe = 0;
    t->fba1addr = 0x4a;
    *(unsigned long *)&t->fba1 = 0;
}


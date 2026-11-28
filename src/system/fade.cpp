// fade.cpp -- screen fade and flash effects

#include "system/fade.h"
#include "system/system.h"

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
// open: not started (64-bit colour lerp over scratchpad S, ccDma packet build, ccFadeGIFtag)
#ifdef NON_MATCHING // 0015fb80 SendPacket__8ccScFadeFv
void ccScFade::SendPacket()
{
    // TODO
}
#endif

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


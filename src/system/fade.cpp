// fade.cpp -- TODO: one-line purpose

#include "system/fade.h"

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
unsigned char ccScFade::CheckFade( int pn )
{
    ccScFadeElement *e;

    e = &elm[pn];
    return e->cnt >= e->tcnt ? 0 : 1;
}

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
#ifdef NON_MATCHING // 00160530 SetTag__8ccScFadeFP13ccScFadeTexDL
void ccScFade::SetTag( ccScFadeTexDL *t )
{
    // TODO
}
#endif


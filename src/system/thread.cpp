// thread.cpp -- cooperative thread control blocks (ccTscb) over the EE kernel threads

#include <math.h>
#include <string.h>
#include "system/thread.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "sdk/eekernel.h"

#ifdef NON_MATCHING
// invented name, GoThread's gp read (R18 helper pending in include/system/system.h)
static inline char *ccGetGP()
{
    char *g;
    asm __volatile__( "addiu %0, $gp, 0" : "=r"( g ) );
    return g;
}
#endif

// ccTscb::mask bits (invented names)
enum
{
    TSCB_NODELETE = 0x01,   // survives ccDeleteThread and ccDeleteAllThread
    TSCB_NOSLEEP = 0x02,    // survives ccSleepThread and ccSleepAllThread
    TSCB_SUSPENDED = 0x08,  // resumed by ccThControl
    TSCB_SLEEPING = 0x20    // asleep in the kernel, woken by ccThControl
};

static ccTscb *tscbEnd;     // its link is the last block of the list

/*
================
SetLink

invented name: links a block to the next one (retail inlines it: ccInitThread's arguments are
loaded before the block, as for an inline helper's parameters; it belongs to ccTscb)
================
*/
static inline void SetLink( ccTscb *tscb, ccTscb *next )
{
    tscb->link = next;
}

/*
================
ccTscb::ccTscb
================
*/
ccTscb::ccTscb( int s )
{
    mask = 0;
    sleep = 0;
    sr = 0;
    del = 0;
    link = 0;
    func = 0;
    tmng = 0;
    funcI = 0;
    tmngI = 0;
    name = noname;
    t0count = 0;
    stackOverFlag = 0;
    if ( s < 2048 )
    {
        s = 2048;
    }
    size = s + 1024;
    stack = (char *)ccMalloc( s + 1024 );
}

/*
================
ccTscb::GoThread
================
*/
#ifdef NON_MATCHING // 00159d40 GoThread__6ccTscbFPFPv_vi MATCH-PENDING: R18, byte-exact with the gp read spelled as the asm helper ccGetGP (addiu %0,$gp,0); it waits for that helper as a macro in include/system/system.h
void ccTscb::GoThread( void (*func)(void *), int pri )
{
    ThreadParam *t;

    t = (ThreadParam *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( t + 1 );
    entry = func;
    priority = pri;
    t->entry = func;
    t->initPriority = pri;
    t->stackSize = size;
    t->stack = stack;
    t->gpReg = ccGetGP();
    tid = CreateThread( t );
    ReferThreadStatus( GetThreadId(), t );
    if ( t->currentPriority <= pri )
    {
        StartThread( tid, this );
    }
    else
    {
        sr = 1;
    }
    ccSys->spadAdrs = (unsigned int)t;
}
#endif

/*
================
ccTscb::Breath
================
*/
void ccTscb::Breath( int cnt )
{
    while ( cnt-- )
    {
        mask |= TSCB_SLEEPING;
        SleepThread();
        mask &= ~TSCB_SLEEPING;
    }
    while ( sleep || del )
    {
        mask |= TSCB_SLEEPING;
        SleepThread();
        mask &= ~TSCB_SLEEPING;
    }
}

/*
================
ccStartThread
================
*/
ccTscb *ccStartThread( void (*func)(void *), int pri, int size )
{
    ccTscb *start;
    ccTscb *tscb;

    tscb = new ccTscb( size );
    start = tscbEnd->link;
    SetLink( start, tscb );
    SetLink( tscbEnd, tscb );
    tscb->GoThread( func, pri );
    return tscb;
}

/*
================
ccDeleteThread
================
*/
void ccDeleteThread( ccTscb *tscb )
{
    if ( !( tscb->mask & TSCB_NODELETE ) && !tscb->del )
    {
        tscb->del = 1;
    }
    if ( tscb->tid == GetThreadId() && !( tscb->mask & TSCB_NODELETE ) )
    {
        tscb->mask |= TSCB_SLEEPING;
        SleepThread();
        tscb->mask &= ~TSCB_SLEEPING;
    }
}

/*
================
ccDeleteAllThread
================
*/
void ccDeleteAllThread()
{
    ccTscb *tscb;

    tscb = tscbCtrl;
    for ( ;; )
    {
        tscb = tscb->link;
        if ( !tscb )
        {
            break;
        }
        if ( !( tscb->mask & TSCB_NODELETE ) && !tscb->del )
        {
            tscb->del = 1;
        }
    }
    tscb = ccCheckThreadMoving( GetThreadId() );
    if ( !( tscb->mask & TSCB_NODELETE ) )
    {
        tscb->mask |= TSCB_SLEEPING;
        SleepThread();
        tscb->mask &= ~TSCB_SLEEPING;
    }
}

/*
================
ccSleepThread
================
*/
void ccSleepThread( ccTscb *tscb )
{
    if ( !( tscb->mask & TSCB_NOSLEEP ) )
    {
        tscb->sleep++;
    }
    if ( tscb->tid == GetThreadId() && !( tscb->mask & TSCB_NOSLEEP ) )
    {
        tscb->mask |= TSCB_SLEEPING;
        SleepThread();
        tscb->mask &= ~TSCB_SLEEPING;
    }
}

/*
================
ccSleepAllThread
================
*/
void ccSleepAllThread()
{
    ccTscb *tscb;

    tscb = tscbCtrl;
    for ( ;; )
    {
        tscb = tscb->link;
        if ( !tscb )
        {
            break;
        }
        if ( !( tscb->mask & TSCB_NOSLEEP ) )
        {
            tscb->sleep++;
        }
    }
    tscb = ccCheckThreadMoving( GetThreadId() );
    if ( !( tscb->mask & TSCB_NOSLEEP ) )
    {
        tscb->mask |= TSCB_SLEEPING;
        SleepThread();
        tscb->mask &= ~TSCB_SLEEPING;
    }
}

/*
================
ccSleepNoSleepThread
================
*/
void ccSleepNoSleepThread( int mask, int compel )
{
    ccTscb *tscb;

    tscb = tscbCtrl;
    for ( ;; )
    {
        tscb = tscb->link;
        if ( !tscb )
        {
            break;
        }
        if ( !( mask & tscb->mask ) )
        {
            if ( tscb->sleep == 0 || compel )
            {
                tscb->sleep++;
            }
        }
    }
    tscb = ccCheckThreadMoving( GetThreadId() );
    if ( !( tscb->mask & TSCB_NOSLEEP ) )
    {
        tscb->mask |= TSCB_SLEEPING;
        SleepThread();
        tscb->mask &= ~TSCB_SLEEPING;
    }
}

/*
================
ccWakeThread
================
*/
void ccWakeThread( ccTscb *tscb )
{
    if ( tscb->sleep )
    {
        tscb->sleep--;
    }
}

/*
================
ccWakeAllThread
================
*/
void ccWakeAllThread()
{
    ccTscb *tscb;

    tscb = tscbCtrl;
    for ( ;; )
    {
        tscb = tscb->link;
        if ( !tscb )
        {
            break;
        }
        if ( tscb->sleep )
        {
            tscb->sleep--;
        }
    }
}

/*
================
ccBreathThread
================
*/
#ifdef NON_MATCHING // 0015a320 ccBreathThread__Fi open: register allocation inside the sleep blocks (cnt in v1, a0/v1 mask temporaries), 32 words differ; control flow: branch 8 of 9 lands in another block (retail +0xf8)
void ccBreathThread( int cnt )
{
    ccTscb *tscb;
    int tid;

    tid = GetThreadId();
    tscb = tscbCtrl;
    while ( tscb = tscb->link )
    {
        if ( tid == tscb->tid )
        {
            while ( cnt-- )
            {
                tscb->mask |= TSCB_SLEEPING;
                SleepThread();
                tscb->mask &= ~TSCB_SLEEPING;
            }
            while ( tscb->sleep || tscb->del )
            {
                tscb->mask |= TSCB_SLEEPING;
                SleepThread();
                tscb->mask &= ~TSCB_SLEEPING;
            }
            break;
        }
    }
    tscb->mask |= TSCB_SLEEPING;
    SleepThread();
    tscb->mask &= ~TSCB_SLEEPING;
}
#endif

/*
================
ccCheckThreadMoving
================
*/
ccTscb *ccCheckThreadMoving( int tid )
{
    ccTscb *tscb;
    ccTscb *ret;

    ret = 0;
    tscb = tscbCtrl;
    if ( tscb )
    {
        while ( tscb = tscb->link )
        {
            if ( tid == tscb->tid )
            {
                ret = tscb;
                break;
            }
        }
    }
    return ret;
}

/*
================
ccCheckThreadMovingName
================
*/
ccTscb *ccCheckThreadMovingName( char *n )
{
    ccTscb *tscb;
    ccTscb *ret;

    ret = 0;
    tscb = tscbCtrl;
    if ( tscb )
    {
        while ( tscb = tscb->link )
        {
            if ( !strcmp( tscb->name, n ) )
            {
                ret = tscb;
                break;
            }
        }
    }
    return ret;
}

/*
================
ccInitThread
================
*/
void ccInitThread()
{
    tscbCtrl = new ccTscb( 2048 );
    tscbCtrl->GoThread( ccThControl, 1 );
    tscbEnd = new ccTscb( 2048 );
    tscbEnd->GoThread( ccThEndProcess, 127 );
    SetLink( tscbEnd, tscbCtrl );
}

/*
================
ccThControl
================
*/
#ifdef NON_MATCHING // 0015a5c0 ccThControl__FPv open: del dispatch layout (zero case last, no sign extension of del), 70 words differ; also StartThread, ResumeThread, TerminateThread, DeleteThread missing from sdk/eekernel.h
void ccThControl( void * )
{
    ccTscb *prev;
    ccTscb *tscb;

    for ( ;; )
    {
        SleepThread();
        tscb = tscbCtrl;
        for ( ;; )
        {
            prev = tscb;
            tscb = tscb->link;
            if ( !tscb )
            {
                break;
            }
            if ( tscb->sr )
            {
                tscb->sr = 0;
                StartThread( tscb->tid, tscb );
                continue;
            }
            if ( tscb->del )
            {
                tscb->del++;
            }
            if ( tscb->del )
            {
                if ( tscb->del == 2 )
                {
                    if ( tscb->funcI )
                    {
                        tscb->funcI( tscb->tmngI );
                    }
                    continue;
                }
                if ( tscb->del >= 3 )
                {
                    SetLink( prev, tscb->link );
                    if ( tscbEnd->link == tscb )
                    {
                        SetLink( tscbEnd, prev );
                    }
                    if ( tscb->func )
                    {
                        tscb->func( tscb->tmng );
                    }
                    if ( tscb )
                    {
                        TerminateThread( tscb->tid );
                        DeleteThread( tscb->tid );
                        ccFree( tscb->stack );
                        delete tscb;
                    }
                    tscb = prev;
                }
            }
            else if ( tscb->mask & TSCB_SUSPENDED )
            {
                tscb->mask &= ~TSCB_SUSPENDED;
                ResumeThread( tscb->tid );
            }
            else if ( tscb->sleep == 0 && ( tscb->mask & TSCB_SLEEPING ) )
            {
                WakeupThread( tscb->tid );
            }
        }
    }
}
#endif

/*
================
ccThEndProcess
================
*/
void ccThEndProcess( void * )
{
    for ( ;; )
    {
        WakeupThread( mainTid );
    }
}

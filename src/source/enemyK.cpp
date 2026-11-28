// enemyK.cpp -- enemy K: its creation, its weapons, its actions and movement

#include "source/enemyK.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char ebx1AnmTbl[11][30] =
{
    "ANM_ebx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_ebx1nut0",
    "ANM_ebx1mov0",
    "ANM_ebx1dmg0",
    "ANM_ebx1dmg1",
    "ANM_ebx1dwn0",
};

char ebl1AnmTbl[11][30] =
{
    "ANM_ebl1atc0",
    "ANM_ebl1atc1",
    "",
    "",
    "",
    "",
    "ANM_ebl1nut0",
    "ANM_ebl1mov0",
    "ANM_ebl1dmg0",
    "ANM_ebl1dmg1",
    "ANM_ebl1dwn0",
};

char ebq1AnmTbl[11][30] =
{
    "ANM_ebq1atc0",
    "ANM_ebq1atc1",
    "ANM_ebq1mag0",
    "ANM_ebq1mag0",
    "ANM_ebq1ski0",
    "",
    "ANM_ebq1nut0",
    "ANM_ebq1mov0",
    "ANM_ebq1dmg0",
    "ANM_ebq1dmg1",
    "ANM_ebq1dwn0",
};

char ebk1AnmTbl[11][30] =
{
    "ANM_ebk1atc0",
    "ANM_ebk1atc1",
    "ANM_ebk1mag0",
    "ANM_ebk1mag0",
    "",
    "",
    "ANM_ebk1nut0",
    "ANM_ebk1mov0",
    "ANM_ebk1dmg0",
    "ANM_ebk1dmg1",
    "ANM_ebk1dwn0",
};

static ccEnemyWpInfo ekx1WpInfo[] =
{
    {
        "", "OBJ_ekx1body", 6622, 1.0f, 0.0f, 2, 12, 3,
        {
            { 5.0f, 0.0f, 30.0f, 1.0f },
            { 5.0f, 0.0f, 83.0f, 1.0f },
            { 0.0f, 0.0f, 93.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ekd1WpInfo[] =
{
    {
        "", "OBJ_ekd1bodyr", 6614, 0.8f, 0.0f, 2, 10, 4,
        {
            { 0.0f, -8.0f, 3.0f, 1.0f },
            { 0.0f, -16.0f, 48.0f, 1.0f },
            { 0.0f, -18.0f, 100.0f, 1.0f },
            { 0.0f, 30.0f, 145.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ekd1bodyl", 6614, 0.8f, 0.0f, 2, 10, 4,
        {
            { 0.0f, -8.0f, 3.0f, 1.0f },
            { 0.0f, -16.0f, 48.0f, 1.0f },
            { 0.0f, -18.0f, 100.0f, 1.0f },
            { 0.0f, 30.0f, 145.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ekd1body", 6614, 0.8f, 0.0f, 2, 10, 4,
        {
            { 0.0f, -8.0f, 3.0f, 1.0f },
            { 0.0f, -16.0f, 48.0f, 1.0f },
            { 0.0f, -18.0f, 100.0f, 1.0f },
            { 0.0f, 30.0f, 145.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eks1WpInfo[] =
{
    {
        "", "OBJ_egkswo1", 6622, 0.5f, -1.0f, 1, 12, 3,
        {
            { -5.0f, -15.0f, 0.0f, 1.0f },
            { -5.0f, -60.0f, 0.0f, 1.0f },
            { 0.0f, -70.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eka1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 6614, 1.5f, -0.5f, 4, 16, 4,
        {
            { 35.0f, 15.0f, 0.0f, 1.0f },
            { 170.0f, 45.0f, 0.0f, 1.0f },
            { 220.0f, 38.0f, 0.0f, 1.0f },
            { 280.0f, -40.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 6614, 1.5f, -0.5f, 4, 16, 4,
        {
            { 35.0f, 15.0f, 0.0f, 1.0f },
            { 170.0f, 45.0f, 0.0f, 1.0f },
            { 220.0f, 38.0f, 0.0f, 1.0f },
            { 280.0f, -40.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo eka1DustInfo[] =
{
    { 10, 8, 30, 8, 40, 56, 4.0f, 0.0f, { 0.0f, -100.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 0, 120, 3.0f, 20.0f, { 100.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 0, 120, 3.0f, 20.0f, { -100.0f, 0.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyK
================
*/
ccChar *ccEntryEnemyK( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyK( ent );
    return ew;
}

/*
================
ccDestEnemyK
================
*/
static void ccDestEnemyK( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyK *gw;

    gw = (ccEnemyK *)obj;
    wc = gw->wc;
    if ( wc )
    {
        delete wc;
    }
    dc = gw->dc;
    if ( dc )
    {
        delete dc;
    }
}

/*
================
ccEnemyK::ccEnemyK
================
*/
#ifdef NON_MATCHING // 0044a7e0 __ct__8ccEnemyKFP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemyK::ccEnemyK( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 184:
        eneType = 0;
        break;
    case 185:
    case 186:
        eneType = 1;
        break;
    case 187:
    case 188:
    case 189:
        eneType = 2;
        break;
    case 190:
    case 191:
    case 192:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, ekx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 3, ekd1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 1, eks1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 2, eka1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 3:
        dc = new ccEnemyDustCtrl( 3, eka1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyK;
}
#endif

/*
================
ccEnemyK::think
================
*/
void ccEnemyK::think()
{
    defaultThink();
}

/*
================
ccEnemyK::action
================
*/
#ifdef NON_MATCHING // 0044aa90 action__8ccEnemyKFv: not reconstructed yet
void ccEnemyK::action()
{
    // TODO
}
#endif

/*
================
ccEnemyK::exclusive
================
*/
void ccEnemyK::exclusive()
{
    if ( wc )
    {
        wc->ctrl( this );
    }
    if ( dc )
    {
        dc->ctrl( this, 0 );
    }
}

/*
================
ccEnemyK::note
================
*/
void ccEnemyK::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
    switch ( note->event )
    {
    case 1:
    case 2:
        if ( dc )
        {
            dc->ctrl( this, 1 );
        }
        break;
    }
}

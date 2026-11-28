// enemyW.cpp -- enemy W: its creation, its weapons, its actions and movement

#include "source/enemyW.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char ewx1AnmTbl[11][30] =
{
    "ANM_ewx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_ewx1nut0",
    "ANM_ewx1nut0",
    "ANM_ewx1dmg0",
    "ANM_ewx1dmg0",
    "ANM_ewx1dwn0",
};

char eww1AnmTbl[11][30] =
{
    "ANM_eww1atc0",
    "",
    "ANM_eww1mag0",
    "ANM_eww1mag0",
    "",
    "",
    "ANM_eww1nut0",
    "ANM_eww1nut0",
    "ANM_eww1dmg0",
    "ANM_eww1dmg0",
    "ANM_eww1dwn0",
};

char ewp1AnmTbl[11][30] =
{
    "ANM_ewp1atc0",
    "ANM_ewp1atc1",
    "ANM_ewp1mag0",
    "ANM_ewp1mag0",
    "ANM_ewp1ski0",
    "",
    "ANM_ewp1nut0",
    "ANM_ewp1mov0",
    "ANM_ewp1dmg0",
    "ANM_ewp1dmg1",
    "ANM_ewp1dwn0",
};

char ewi1AnmTbl[11][30] =
{
    "ANM_ewi1atc0",
    "ANM_ewi1atc1",
    "ANM_ewi1mag0",
    "ANM_ewi1mag0",
    "",
    "",
    "ANM_ewi1nut0",
    "ANM_ewi1mov0",
    "ANM_ewi1dmg0",
    "ANM_ewi1dmg1",
    "ANM_ewi1dwn0",
};

static ccEnemyWpInfo ewx1WpInfo[] =
{
    {
        "", "OBJ_ewx1bod1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { -200.0f, 30.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eww1WpInfo[] =
{
    {
        "", "OBJ_eww1bod01", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -200.0f, 300.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ewp1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 8158, 1.0f, -1.0f, 4, 12, 4,
        {
            { 72.0f, 10.0f, -55.0f, 1.0f },
            { 68.0f, 10.0f, -88.0f, 1.0f },
            { 65.0f, 10.0f, -180.0f, 1.0f },
            { 50.0f, 10.0f, -210.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 8158, 1.0f, -1.0f, 4, 12, 4,
        {
            { 72.0f, 10.0f, 55.0f, 1.0f },
            { 68.0f, 10.0f, 88.0f, 1.0f },
            { 65.0f, 10.0f, 180.0f, 1.0f },
            { 50.0f, 10.0f, 210.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ewi1WpInfo[] =
{
    {
        "", "OBJ_ewi1swo0", 6614, 1.0f, -1.0f, 3, 12, 4,
        {
            { 0.0f, -30.0f, -10.0f, 1.0f },
            { 0.0f, -110.0f, -20.0f, 1.0f },
            { 0.0f, -200.0f, -65.0f, 1.0f },
            { 0.0f, -285.0f, -10.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ewi1swo0", 1598, 1.0f, -1.0f, 8, 12, 4,
        {
            { 0.0f, -285.0f, 100.0f, 1.0f },
            { 0.0f, -200.0f, -65.0f, 1.0f },
            { 0.0f, -30.0f, -10.0f, 1.0f },
            { 0.0f, -110.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo ewp1DustInfo[] =
{
    { 10, 8, 30, 8, 58, 72, 4.0f, 50.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ewi1DustInfo[] =
{
    { 10, 8, 30, 8, 18, 26, 4.0f, 50.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 10, 8, 20, 1, 53, 53, 3.0f, 0.0f, { -185.0f, -185.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemyW
================
*/
ccChar *ccEntryEnemyW( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyW( ent );
    return ew;
}

/*
================
ccDestEnemyW
================
*/
static void ccDestEnemyW( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyW *gw;

    gw = (ccEnemyW *)obj;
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
ccEnemyW::ccEnemyW
================
*/
ccEnemyW::ccEnemyW( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 279:
        eneType = 0;
        break;
    case 280:
    case 281:
        eneType = 1;
        break;
    case 282:
    case 283:
    case 284:
        eneType = 2;
        break;
    case 285:
    case 286:
    case 287:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, ewx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, eww1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 2, ewp1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 2, ewi1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 2:
        dc = new ccEnemyDustCtrl( 1, ewp1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 2, ewi1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyW;
}

/*
================
ccEnemyW::think
================
*/
void ccEnemyW::think()
{
    defaultThink();
}

/*
================
ccEnemyW::action
================
*/
#ifdef NON_MATCHING // 00452340 action__8ccEnemyWFv
void ccEnemyW::action()
{
    // TODO
}
#endif

/*
================
ccEnemyW::exclusive
================
*/
void ccEnemyW::exclusive()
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
ccEnemyW::note
================
*/
void ccEnemyW::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}


// enemyT.cpp -- enemy T: its creation, its weapons, its actions and movement

#include "source/enemyT.h"
#include "source/enesub.h"
#include "source/calc.h"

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

static ccEnemyWpInfo etx1WpInfo[] =
{
    {
        "", "EXT_etx1bod1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -50.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo etn1WpInfo[] =
{
    {
        "", "OBJ_etn1bod1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -150.0f, 80.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_etn1bod1", 1554, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -20.0f, 80.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo etn1DustInfo[] =
{
    { 10, 3, 20, 1, 20, 20, 3.0f, 0.0f, { 0.0f, 100.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyT
================
*/
ccChar *ccEntryEnemyT( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyT( ent );
    return ew;
}

/*
================
ccDestEnemyT
================
*/
static void ccDestEnemyT( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyT *gw;

    gw = (ccEnemyT *)obj;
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
ccEnemyT::ccEnemyT
================
*/
#ifdef NON_MATCHING // 0044f9f0 __ct__8ccEnemyTFP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemyT::ccEnemyT( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 239:
        eneType = 0;
        break;
    case 240:
    case 241:
    case 242:
    case 243:
    case 244:
        eneType = 1;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, etx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 2, etn1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 1, etn1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyT;
}
#endif

/*
================
ccEnemyT::think
================
*/
void ccEnemyT::think()
{
    defaultThink();
}

/*
================
ccEnemyT::action
================
*/
#ifdef NON_MATCHING // 0044fbf0 action__8ccEnemyTFv: not reconstructed yet
void ccEnemyT::action()
{
    // TODO
}
#endif

/*
================
ccEnemyT::exclusive
================
*/
void ccEnemyT::exclusive()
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
ccEnemyT::note
================
*/
void ccEnemyT::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}

// enemyC.cpp -- enemy C: its creation, its weapons, its actions and movement

#include "source/enemyC.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char ecx1AnmTbl[11][30] =
{
    "ANM_ecx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_ecx1nut0",
    "ANM_ecx1mov0",
    "ANM_ecx1dmg0",
    "ANM_ecx1dmg0",
    "ANM_ecx1dwn0",
};

char ecc1AnmTbl[11][30] =
{
    "ANM_ecc1atc0",
    "",
    "ANM_ecc1mag0",
    "ANM_ecc1mag0",
    "",
    "",
    "ANM_ecc1nut0",
    "ANM_ecc1mov0",
    "ANM_ecc1dmg0",
    "ANM_ecc1dmg0",
    "ANM_ecc1dwn0",
};

char ecm1AnmTbl[11][30] =
{
    "ANM_ecm1atc0",
    "ANM_ecm1atc1",
    "ANM_ecm1mag0",
    "ANM_ecm1mag0",
    "",
    "",
    "ANM_ecm1nut0",
    "ANM_ecm1mov0",
    "ANM_ecm1dmg0",
    "ANM_ecm1dmg1",
    "ANM_ecm1dwn0",
};

char ecs1AnmTbl[11][30] =
{
    "ANM_ecs1atc0",
    "ANM_ecs1atc1",
    "",
    "",
    "ANM_ecs1ski0",
    "",
    "ANM_ecs1nut0",
    "ANM_ecs1mov0",
    "ANM_ecs1dmg0",
    "ANM_ecs1dmg1",
    "ANM_ecs1dwn0",
};

static ccEnemyWpInfo ecx1WpInfo[] =
{
    {
        "", "OBJ_ecx1onig", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 50.0f, 100.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ecc1WpInfo[] =
{
    {
        "", "OBJ_ecc1cro05", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 50.0f, -220.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ecc1cro0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 50.0f, -220.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ecm1WpInfo[] =
{
    {
        "", "OBJ_t0 l finger0", 8150, 1.0f, -1.0f, 2, 12, 4,
        {
            { -45.0f, 65.0f, 0.0f, 1.0f },
            { -20.0f, 10.0f, 0.0f, 1.0f },
            { 0.0f, -8.0f, 0.0f, 1.0f },
            { 75.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 8150, 1.0f, -1.0f, 2, 12, 4,
        {
            { -45.0f, 65.0f, 0.0f, 1.0f },
            { -20.0f, 10.0f, 0.0f, 1.0f },
            { 0.0f, -8.0f, 0.0f, 1.0f },
            { 75.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ecs1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 6546, 1.5f, 0.0f, 0, 1, 1,
        {
            { 100.0f, 250.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 tail4", 2262, 1.5f, 0.0f, 2, 12, 4,
        {
            { -200.0f, -40.0f, 0.0f, 1.0f },
            { -30.0f, -40.0f, 0.0f, 1.0f },
            { -15.0f, -50.0f, 0.0f, 1.0f },
            { 280.0f, -10.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo ecc1DustInfo[] =
{
    { 10, 8, 30, 8, 8, 24, 4.0f, 0.0f, { 100.0f, 100.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ecs1DustInfo[] =
{
    { 10, 8, 30, 8, 8, 24, 4.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 10, 6, 30, 4, 30, 38, 4.0f, 0.0f, { 0.0f, 500.0f, 0.0f, 1.0f } },
    { 1, 6, 20, 1, 38, 40, 3.0f, 0.0f, { 200.0f, -300.0f, 0.0f, 1.0f } },
    { 1, 6, 20, 1, 38, 40, 3.0f, 0.0f, { -200.0f, -300.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemyC
================
*/
ccChar *ccEntryEnemyC( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyC( ent );
    return ew;
}

/*
================
ccDestEnemyC
================
*/
static void ccDestEnemyC( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyC *gw;

    gw = (ccEnemyC *)obj;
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
ccEnemyC::ccEnemyC
================
*/
ccEnemyC::ccEnemyC( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 79:
        eneType = 0;
        break;
    case 80:
    case 81:
    case 82:
        eneType = 1;
        break;
    case 83:
    case 84:
    case 85:
        eneType = 2;
        break;
    case 86:
    case 87:
    case 88:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, ecx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 2, ecc1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 2, ecm1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 2, ecs1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 1, ecc1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 4, ecs1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyC;
}

/*
================
ccEnemyC::think
================
*/
void ccEnemyC::think()
{
    defaultThink();
}

/*
================
ccEnemyC::action
================
*/
#ifdef NON_MATCHING // 00442e30 action__8ccEnemyCFv
void ccEnemyC::action()
{
    // TODO
}
#endif

/*
================
ccEnemyC::moveEC
================
*/
#ifdef NON_MATCHING // 00443070 moveEC__8ccEnemyCFv
void ccEnemyC::moveEC()
{
    // TODO
}
#endif

/*
================
ccEnemyC::moveECS
================
*/
#ifdef NON_MATCHING // 00443330 moveECS__8ccEnemyCFv
void ccEnemyC::moveECS()
{
    float ldirc;                             // $f20
    // TODO
}
#endif

/*
================
ccEnemyC::exclusive
================
*/
#ifdef NON_MATCHING // 00443780 exclusive__8ccEnemyCFv
void ccEnemyC::exclusive()
{
    int i;                                   // s1
    float lmat[4][4];                        // sp+64
    float lpos[4];                           // sp+48
    // TODO
}
#endif

/*
================
ccEnemyC::note
================
*/
void ccEnemyC::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}


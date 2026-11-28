// enemyH.cpp -- enemy H: its creation, its weapons, its actions and movement

#include "source/enemyH.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char ehx1AnmTbl[11][30] =
{
    "ANM_ehx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_ehx1nut0",
    "ANM_ehx1mov0",
    "ANM_ehx1dmg0",
    "ANM_ehx1dmg1",
    "ANM_ehx1dwn0",
};

char ehs1AnmTbl[11][30] =
{
    "ANM_ehs1atc0",
    "ANM_ehs1atc1",
    "ANM_ehs1mag0",
    "ANM_ehs1mag0",
    "",
    "",
    "ANM_ehs1nut0",
    "ANM_ehs1mov0",
    "ANM_ehs1dmg0",
    "ANM_ehs1dmg1",
    "ANM_ehs1dwn0",
};

char ehh1AnmTbl[11][30] =
{
    "ANM_ehh1atc0",
    "ANM_ehh1atc1",
    "ANM_ehh1mag0",
    "ANM_ehh1mag0",
    "",
    "",
    "ANM_ehh1nut0",
    "ANM_ehh1mov0",
    "ANM_ehh1dmg0",
    "ANM_ehh1dmg1",
    "ANM_ehh1dwn0",
};

char ehk1AnmTbl[11][30] =
{
    "ANM_ehk1atc0",
    "ANM_ehk1atc1",
    "",
    "",
    "ANM_ehk1ski0",
    "",
    "ANM_ehk1nut0",
    "ANM_ehk1mov0",
    "ANM_ehk1dmg0",
    "ANM_ehk1dmg1",
    "ANM_ehk1dwn0",
};

char ehkzAnmTbl[11][30] =
{
    "ANM_ehkzatc0",
    "ANM_ehkzatc1",
    "",
    "",
    "ANM_ehkzski0",
    "",
    "ANM_ehkznut0",
    "ANM_ehkzmov0",
    "ANM_ehkzdmg0",
    "ANM_ehkzdmg1",
    "ANM_ehkzdwn0",
};

static ccEnemyWpInfo ehx1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 100.0f, 100.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ehs1WpInfo[] =
{
    {
        "", "OBJ_t0 l foot", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 60.0f, 120.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r foot", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 60.0f, 120.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l finger0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ehh1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 80.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 8082, 0.5f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 30.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 8082, 0.5f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 30.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ehk1WpInfo[] =
{
    {
        "", "OBJ_neckl3", 402, 1.2f, 0.0f, 0, 1, 1,
        {
            { 140.0f, 0.0f, -30.0f, 1.0f },
        },
    },
    {
        "", "OBJ_neckr3", 402, 1.2f, 0.0f, 0, 1, 1,
        {
            { 140.0f, 0.0f, -30.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 402, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 150.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo ehh1DustInfo[] =
{
    { 10, 8, 30, 8, 32, 40, 3.0f, 5.0f, { 100.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ehk1DustInfo[] =
{
    { 10, 8, 30, 8, 28, 40, 4.0f, 50.0f, { 0.0f, -180.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemyH
================
*/
ccChar *ccEntryEnemyH( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyH( ent );
    return ew;
}

/*
================
ccDestEnemyH
================
*/
#ifdef NON_MATCHING // 00449320 ccDestEnemyH__FP10ccEntryObj
static void ccDestEnemyH( ccEntryObj *obj ) /* from the debug info: check the parameter types */
{
    ccEnemyBreath *br;                       // v0
    ccEnemyDustCtrl *dc;                     // v0
    ccEnemyWeaponCtrl *wc;                   // v0
    int i;                                   // s1
    ccEnemyH *gw;                            // s0
    // TODO
}
#endif

/*
================
ccEnemyH::ccEnemyH
================
*/
#ifdef NON_MATCHING // 004493c0 __ct__8ccEnemyHFP7ccEntry
ccEnemyH::ccEnemyH( ccEntry *ent )
{
    int i;                                   // s1
    ccEnemyBrInfo *bi;                       // s0
    // TODO
}
#endif

/*
================
ccEnemyH::think
================
*/
void ccEnemyH::think()
{
    defaultThink();
}

/*
================
ccEnemyH::action
================
*/
#ifdef NON_MATCHING // 00449810 action__8ccEnemyHFv
void ccEnemyH::action()
{
    // TODO
}
#endif

/*
================
ccEnemyH::moveEH
================
*/
#ifdef NON_MATCHING // 00449a00 moveEH__8ccEnemyHFv
void ccEnemyH::moveEH()
{
    // TODO
}
#endif

/*
================
ccEnemyH::exclusive
================
*/
#ifdef NON_MATCHING // 00449cc0 exclusive__8ccEnemyHFv
void ccEnemyH::exclusive()
{
    // TODO
}
#endif

/*
================
ccEnemyH::exclEHK
================
*/
#ifdef NON_MATCHING // 00449d50 exclEHK__8ccEnemyHFv
void ccEnemyH::exclEHK()
{
    int i;                                   // s1
    ccEnemyBrParam *bp;                      // v0
    // TODO
}
#endif

/*
================
ccEnemyH::note
================
*/
void ccEnemyH::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}


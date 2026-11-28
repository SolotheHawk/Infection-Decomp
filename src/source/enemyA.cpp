// enemyA.cpp -- enemy A: its creation, its weapons, its actions and movement

#include "source/enemyA.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char eax1AnmTbl[11][30] =
{
    "ANM_eax1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_eax1nut0",
    "ANM_eax1mov0",
    "ANM_eax1dmg0",
    "ANM_eax1dmg0",
    "ANM_eax1dwn0",
};

char eag1AnmTbl[11][30] =
{
    "ANM_eag1atc0",
    "ANM_eag1atc1",
    "",
    "",
    "",
    "",
    "ANM_eag1nut0",
    "ANM_eag1mov0",
    "ANM_eag1dmg0",
    "ANM_eag1dmg1",
    "ANM_eag1dwn0",
};

char eagaAnmTbl[11][30] =
{
    "ANM_eagaatc0",
    "ANM_eagaatc1",
    "",
    "",
    "ANM_eagaski0",
    "",
    "ANM_eaganut0",
    "ANM_eagamov0",
    "ANM_eagadmg0",
    "ANM_eagadmg1",
    "ANM_eagadwn0",
};

char eagbAnmTbl[11][30] =
{
    "ANM_eagbatc0",
    "ANM_eagbatc1",
    "",
    "",
    "ANM_eagbski0",
    "",
    "ANM_eagbnut0",
    "ANM_eagbmov0",
    "ANM_eagbdmg0",
    "ANM_eagbdmg1",
    "ANM_eagbdwn0",
};

char eac1AnmTbl[11][30] =
{
    "ANM_eac1atc0",
    "",
    "ANM_eac1mag0",
    "ANM_eac1mag0",
    "",
    "",
    "ANM_eac1nut0",
    "ANM_eac1mov0",
    "ANM_eac1dmg0",
    "ANM_eac1dmg1",
    "ANM_eac1dwn0",
};

char ea11AnmTbl[11][30] =
{
    "ANM_ea11atc0",
    "ANM_ea11atc1",
    "ANM_ea11mag0",
    "ANM_ea11mag0",
    "",
    "",
    "ANM_ea11nut0",
    "ANM_ea11mov0",
    "ANM_ea11dmg0",
    "ANM_ea11dmg1",
    "ANM_ea11dwn0",
};

char eak1AnmTbl[11][30] =
{
    "ANM_eak1atc0",
    "ANM_eak1atc1",
    "ANM_eak1mag0",
    "ANM_eak1mag0",
    "",
    "",
    "ANM_eak1nut0",
    "ANM_eak1mov0",
    "ANM_eak1dmg0",
    "ANM_eak1dmg1",
    "ANM_eak1dwn0",
};

static ccEnemyWpInfo eax1WpInfo[] =
{
    {
        "", "OBJ_eax1body", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 100.0f, 50.0f, 100.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eax1body", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { -100.0f, 50.0f, 100.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eag1WpInfo[] =
{
    {
        "", "OBJ_eag1arm01", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -310.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eag1arm0", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -310.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eagaWpInfo[] =
{
    {
        "", "OBJ_eagaarm1", 6546, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -310.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eagaarm0", 6546, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -310.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eagbWpInfo[] =
{
    {
        "", "OBJ_eagbarm1", 6546, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -310.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eagbarm0", 6546, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -310.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eac1WpInfo[] =
{
    {
        "", "OBJ_t0 r hand", 8082, 1.5f, 0.0f, 0, 1, 1,
        {
            { 100.0f, -40.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l hand", 8082, 1.5f, 0.0f, 0, 1, 1,
        {
            { 100.0f, -40.0f, -0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ea11WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 8150, 1.0f, -1.0f, 2, 12, 4,
        {
            { 5.0f, 0.0f, 10.0f, 1.0f },
            { 36.0f, 0.0f, 23.0f, 1.0f },
            { 187.0f, 0.0f, 12.0f, 1.0f },
            { 210.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 8150, 1.0f, -1.0f, 2, 12, 4,
        {
            { 5.0f, 0.0f, 10.0f, 1.0f },
            { 36.0f, 0.0f, 23.0f, 1.0f },
            { 187.0f, 0.0f, 12.0f, 1.0f },
            { 210.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eak1WpInfo[] =
{
    {
        "", "OBJ_eak1dri01", 222, 1.5f, -1.0f, 2, 24, 4,
        {
            { 150.0f, 0.0f, -100.0f, 1.0f },
            { 225.0f, 80.0f, 0.0f, 1.0f },
            { 300.0f, 0.0f, 40.0f, 1.0f },
            { 550.0f, -20.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eak1dri0", 222, 1.5f, -1.0f, 2, 24, 4,
        {
            { -150.0f, 0.0f, 100.0f, 1.0f },
            { -225.0f, 80.0f, 0.0f, 1.0f },
            { -300.0f, 0.0f, 40.0f, 1.0f },
            { -550.0f, -20.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eak1spi0", 350, 1.5f, -0.5f, 2, 64, 4,
        {
            { 230.0f, 230.0f, 100.0f, 1.0f },
            { -200.0f, 120.0f, -120.0f, 1.0f },
            { -100.0f, 70.0f, -260.0f, 1.0f },
            { 0.0f, 0.0f, -420.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eak1spi1", 302, 1.5f, 0.0f, 3, 14, 4,
        {
            { -450.0f, 450.0f, -90.0f, 1.0f },
            { -300.0f, 300.0f, -200.0f, 1.0f },
            { -150.0f, 150.0f, -310.0f, 1.0f },
            { 0.0f, 0.0f, -420.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eak1dri01", 1630, 1.5f, -1.0f, 2, 24, 4,
        {
            { 150.0f, 0.0f, -80.0f, 1.0f },
            { 320.0f, 50.0f, 0.0f, 1.0f },
            { 540.0f, 0.0f, 0.0f, 1.0f },
            { 560.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eak1dri0", 1630, 1.5f, -1.0f, 2, 24, 4,
        {
            { -150.0f, 0.0f, -80.0f, 1.0f },
            { -320.0f, 50.0f, 0.0f, 1.0f },
            { -540.0f, 0.0f, 0.0f, 1.0f },
            { -560.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo eag1DustInfo[] =
{
    { 10, 8, 30, 8, 8, 24, 4.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 0, 30, 3.0f, 40.0f, { 140.0f, -180.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 30, 60, 3.0f, 40.0f, { -140.0f, -180.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo eac1DustInfo[] =
{
    { 10, 8, 30, 4, 24, 30, 4.0f, 0.0f, { 0.0f, 200.0f, 0.0f, 1.0f } },
    { 0, 8, 20, 2, 26, 28, 3.0f, 10.0f, { 0.0f, -750.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 50, 3.0f, 30.0f, { -140.0f, -180.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 50, 100, 3.0f, 30.0f, { 140.0f, -180.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ea11DustInfo[] =
{
    { 10, 8, 30, 8, 24, 39, 4.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo eak1DustInfo[] =
{
    { 10, 8, 30, 8, 56, 96, 4.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 6, 20, 8, 8, 48, 3.0f, 0.0f, { 100.0f, -350.0f, 0.0f, 1.0f } },
    { 0, 6, 20, 8, 8, 48, 3.0f, 0.0f, { -100.0f, -350.0f, 0.0f, 1.0f } },
    { 1, 8, 20, 8, 24, 88, 3.0f, 10.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemyA
================
*/
ccChar *ccEntryEnemyA( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyA( ent );
    return ew;
}

/*
================
ccDestEnemyA
================
*/
static void ccDestEnemyA( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyA *gw;

    gw = (ccEnemyA *)obj;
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
ccEnemyA::ccEnemyA
================
*/
#ifdef NON_MATCHING // 00441600 __ct__8ccEnemyAFP7ccEntry
ccEnemyA::ccEnemyA( ccEntry *ent )
{
    // TODO
}
#endif

/*
================
ccEnemyA::think
================
*/
void ccEnemyA::think()
{
    defaultThink();
}

/*
================
ccEnemyA::action
================
*/
#ifdef NON_MATCHING // 00441a70 action__8ccEnemyAFv
void ccEnemyA::action()
{
    float ls;                                // $f20
    int le;                                  // s0
    // TODO
}
#endif

/*
================
ccEnemyA::exclusive
================
*/
void ccEnemyA::exclusive()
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
ccEnemyA::note
================
*/
void ccEnemyA::note( ccAnmNote *note )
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


// enemyz.cpp -- enemy z: its creation, its weapons, its actions and movement

#include "source/enemyz.h"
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

static ccEnemyWpInfo ezx1WpInfo[] =
{
    {
        "", "OBJ_eza1bm03", 6546, 2.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -200.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eza1WpInfo[] =
{
    {
        "", "OBJ_t0 tail", 214, 1.0f, 0.0f, 4, 16, 4,
        {
            { 0.0f, 60.0f, 0.0f, 1.0f },
            { 80.0f, 10.0f, 0.0f, 1.0f },
            { 140.0f, -60.0f, 0.0f, 1.0f },
            { 180.0f, -160.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 tail", 342, 1.0f, -1.0f, 8, 16, 4,
        {
            { 0.0f, 40.0f, 0.0f, 1.0f },
            { 65.0f, 40.0f, 0.0f, 1.0f },
            { 115.0f, -20.0f, 0.0f, 1.0f },
            { 155.0f, -100.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l hand", 1554, 1.2f, 0.0f, 0, 1, 1,
        {
            { 50.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 1554, 1.2f, 0.0f, 0, 1, 1,
        {
            { 50.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eza1bub14", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, -50.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ezb1WpInfo[] =
{
    {
        "", "OBJ_t0 l forearm", 6622, 1.0f, 0.0f, 2, 28, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 50.0f, 10.0f, 0.0f, 1.0f },
            { 140.0f, -10.0f, 0.0f, 1.0f },
            { 180.0f, -40.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r forearm", 6622, 1.0f, 0.0f, 2, 28, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 50.0f, 10.0f, 0.0f, 1.0f },
            { 140.0f, -10.0f, 0.0f, 1.0f },
            { 180.0f, -40.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l hand", 1598, 1.0f, 0.0f, 2, 28, 4,
        {
            { -70.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 70.0f, 0.0f, 0.0f, 1.0f },
            { 90.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 1598, 1.0f, 0.0f, 2, 28, 4,
        {
            { -70.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 70.0f, 0.0f, 0.0f, 1.0f },
            { 90.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ezc1WpInfo[] =
{
    {
        "", "OBJ_t0 l finger0", 6622, 1.2f, 0.0f, 2, 16, 4,
        {
            { -20.0f, 0.0f, 10.0f, 1.0f },
            { 30.0f, 0.0f, 30.0f, 1.0f },
            { 220.0f, 0.0f, 30.0f, 1.0f },
            { 310.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 6622, 1.2f, 0.0f, 2, 16, 4,
        {
            { -20.0f, 0.0f, -10.0f, 1.0f },
            { 30.0f, 0.0f, -30.0f, 1.0f },
            { 220.0f, 0.0f, -30.0f, 1.0f },
            { 310.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l finger0", 1598, 1.5f, -0.5f, 2, 16, 4,
        {
            { -20.0f, 0.0f, 10.0f, 1.0f },
            { 30.0f, 0.0f, 30.0f, 1.0f },
            { 220.0f, 0.0f, 30.0f, 1.0f },
            { 310.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 1598, 1.5f, -0.5f, 2, 16, 4,
        {
            { -20.0f, 0.0f, -10.0f, 1.0f },
            { 30.0f, 0.0f, -30.0f, 1.0f },
            { 220.0f, 0.0f, -30.0f, 1.0f },
            { 310.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo ezx1DustInfo[] =
{
    { 10, 4, 30, 8, 48, 56, 2.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo eza1DustInfo[] =
{
    { 10, 8, 30, 8, 31, 39, 3.0f, 50.0f, { -50.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ezc1DustInfo[] =
{
    { 10, 8, 30, 8, 90, 98, 4.0f, 0.0f, { 0.0f, 100.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 20, 2.0f, 10.0f, { 90.0f, -180.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 20, 40, 2.0f, 10.0f, { -100.0f, -180.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyZ
================
*/
ccChar *ccEntryEnemyZ( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyZ( ent );
    return ew;
}

/*
================
ccDestEnemyZ
================
*/
static void ccDestEnemyZ( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyZ *gw;

    gw = (ccEnemyZ *)obj;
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
ccEnemyZ::ccEnemyZ
================
*/
#ifdef NON_MATCHING // 00452ab0 __ct__8ccEnemyZFP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemyZ::ccEnemyZ( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 288:
        eneType = 0;
        break;
    case 289:
    case 290:
    case 291:
        eneType = 1;
        break;
    case 292:
    case 293:
    case 294:
    case 295:
    case 296:
        eneType = 2;
        break;
    case 297:
    case 298:
    case 299:
    case 300:
    case 301:
    case 302:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, ezx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 5, eza1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 4, ezb1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 4, ezc1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 0:
        dc = new ccEnemyDustCtrl( 1, ezx1DustInfo, this );
        break;
    case 1:
        dc = new ccEnemyDustCtrl( 1, eza1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 3, ezc1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyZ;
}
#endif

/*
================
ccEnemyZ::think
================
*/
void ccEnemyZ::think()
{
    defaultThink();
}

/*
================
ccEnemyZ::action
================
*/
#ifdef NON_MATCHING // 00452e00 action__8ccEnemyZFv: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
void ccEnemyZ::action()
{
    switch ( actNum )
    {
    case 0:
        if ( !actCnt )
        {
            anmNum = 6;
        }
        break;
    case 2:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        break;
    case 3:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        break;
    case 1:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        break;
    case 4:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        break;
    case 6:
        if ( !actCnt )
        {
            atkCnt = 0;
        }
        else
        {
            atkCnt++;
            if ( anmFlag )
            {
                actionFlag = 1;
            }
        }
        break;
    case 7:
        if ( !actCnt )
        {
            anmNum = ( ccRand() & 1 ) + 8;
        }
        if ( anmFlag )
        {
            actionFlag = 1;
        }
        break;
    case 8:
        if ( !actCnt )
        {
            anmNum = 10;
            speed = 0.0f;
        }
        break;
    case 9:
        break;
    }
    moveEZ();
    if ( anmNum == 7 )
    {
        moveFlag = 1;
    }
    else
    {
        moveFlag = 0;
    }
}
#endif

/*
================
ccEnemyZ::moveEZ
================
*/
#ifdef NON_MATCHING // 00452ff0 moveEZ__8ccEnemyZFv: argument order: float argument loads ordered differently (-O2 does no scheduling; the order depends on earlier functions in the unit) (moveEB's source, which compiles differently there)
void ccEnemyZ::moveEZ()
{
    switch ( actNum )
    {
    case 0:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 2:
        if ( !( actCnt & 15 ) )
        {
            ccSetRadDisperse( &targetDirc, PI / 2 );
        }
        actFollow( targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f );
        break;
    case 3:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.03f, maxSpd, 0.02f, 1.5f );
        }
        break;
    case 1:
        actEscape();
        break;
    case 4:
        actFollow( baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 1.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 6:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
        }
        break;
    case 7:
        ccSetDist( &speed, 0.0f, 0.5f );
        break;
    case 8:
        ccSetDist( &speed, 0.0f, 0.5f );
        break;
    case 9:
        break;
    }
}
#endif

/*
================
ccEnemyZ::exclusive
================
*/
void ccEnemyZ::exclusive()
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
ccEnemyZ::note
================
*/
void ccEnemyZ::note( ccAnmNote *note )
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

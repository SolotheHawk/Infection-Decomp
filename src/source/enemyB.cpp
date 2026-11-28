// enemyB.cpp -- enemy B: its creation, its weapons, its actions and movement

#include "source/enemyB.h"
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

static ccEnemyWpInfo ebx1WpInfo[] =
{
    {
        "", "OBJ_ebx1bird", 6546, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 100.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ebl1WpInfo[] =
{
    {
        "", "OBJ_t0 l toe0", 6546, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 6546, 0.8f, 0.0f, 0, 1, 1,
        {
            { 10.0f, 15.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ebq1WpInfo[] =
{
    {
        "", "OBJ_t0 l toe0", 6546, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r toe0", 6546, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 8082, 0.8f, 0.0f, 0, 1, 1,
        {
            { 5.0f, 45.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_dummy06", 8082, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_dummy01", 8082, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ebk1WpInfo[] =
{
    {
        "", "OBJ_r_wingdummy", 214, 1.2f, -0.5f, 4, 16, 4,
        {
            { 300.0f, 0.0f, 0.0f, 1.0f },
            { 200.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 25.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l hand", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 25.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ebk1tl08", 1554, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 530.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ebk1tl03", 1554, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 400.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ebk1tl13", 1554, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 400.0f, 20.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo ebl1DustInfo[] =
{
    { 10, 8, 20, 8, 32, 40, 3.0f, 0.0f, { 0.0f, 100.0f, 0.0f, 1.0f } },
    { 6, 8, 20, 0, 0, 50, 3.0f, 60.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 0, 0, 50, 3.0f, 60.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ebq1DustInfo[] =
{
    { 10, 8, 20, 8, 32, 40, 3.0f, 0.0f, { 0.0f, -200.0f, 0.0f, 1.0f } },
    { 6, 8, 20, 0, 0, 60, 3.0f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 0, 0, 60, 3.0f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ebk1DustInfo[] =
{
    { 10, 8, 30, 8, 70, 78, 3.0f, 0.0f, { 0.0f, -200.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 20, 2.0f, 10.0f, { 40.0f, -60.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 20, 41, 2.0f, 10.0f, { -40.0f, -80.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyB
================
*/
ccChar *ccEntryEnemyB( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyB( ent );
    return ew;
}

/*
================
ccDestEnemyB
================
*/
static void ccDestEnemyB( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyB *gw;

    gw = (ccEnemyB *)obj;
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
ccEnemyB::ccEnemyB
================
*/
#ifdef NON_MATCHING // 00442190 __ct__8ccEnemyBFP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemyB::ccEnemyB( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 66:
        eneType = 0;
        break;
    case 67:
    case 68:
    case 69:
        eneType = 1;
        break;
    case 70:
    case 71:
    case 72:
        eneType = 2;
        break;
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, ebx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 2, ebl1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 5, ebq1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 6, ebk1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 3, ebl1DustInfo, this );
        break;
    case 2:
        dc = new ccEnemyDustCtrl( 3, ebq1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 3, ebk1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyB;
}
#endif

/*
================
ccEnemyB::think
================
*/
void ccEnemyB::think()
{
    defaultThink();
}

/*
================
ccEnemyB::action
================
*/
#ifdef NON_MATCHING // 004424e0 action__8ccEnemyBFv: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
void ccEnemyB::action()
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
    moveEB();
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
ccEnemyB::moveEB
================
*/
#ifdef NON_MATCHING // 004426d0 moveEB__8ccEnemyBFv: argument order: float argument loads ordered differently (-O2 does no scheduling; the order depends on earlier functions in the unit)
void ccEnemyB::moveEB()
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
ccEnemyB::exclusive
================
*/
void ccEnemyB::exclusive()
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
ccEnemyB::note
================
*/
void ccEnemyB::note( ccAnmNote *note )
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

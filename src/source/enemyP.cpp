// enemyP.cpp -- enemy P: its creation, its weapons, its actions and movement

#include "source/enemyP.h"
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

static ccEnemyWpInfo epx1WpInfo[] =
{
    {
        "", "OBJ_epx1body", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { -60.0f, 0.0f, 150.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo epg1WpInfo[] =
{
    {
        "", "OBJ_epg1body1", 8082, 0.5f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 100.0f, 120.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo epw1WpInfo[] =
{
    {
        "", "OBJ_t0 l finger0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 100.0f, -50.0f, -50.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 100.0f, -50.0f, 50.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo epm1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 120.0f, 20.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 120.0f, 20.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo epw1DustInfo[] =
{
    { 10, 8, 30, 8, 64, 80, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo epm1DustInfo[] =
{
    { 10, 8, 30, 8, 56, 79, 5.0f, 0.0f, { 100.0f, 200.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyP
================
*/
ccChar *ccEntryEnemyP( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyP( ent );
    return ew;
}

/*
================
ccDestEnemyP
================
*/
static void ccDestEnemyP( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyP *gw;

    gw = (ccEnemyP *)obj;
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
ccEnemyP::ccEnemyP
================
*/
#ifdef NON_MATCHING // 0044e550 __ct__8ccEnemyPFP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemyP::ccEnemyP( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    anmFlag = 1;
    frameNum = 0xffff;
    switch ( eneId )
    {
    case 218:
        eneType = 0;
        break;
    case 219:
    case 220:
    case 221:
        eneType = 1;
        break;
    case 222:
    case 223:
    case 224:
    case 225:
        eneType = 2;
        break;
    case 226:
    case 227:
    case 228:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, epx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, epg1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 2, epw1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 2, epm1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 2:
        dc = new ccEnemyDustCtrl( 1, epw1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 1, epm1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyP;
}
#endif

/*
================
ccEnemyP::think
================
*/
void ccEnemyP::think()
{
    defaultThink();
}

/*
================
ccEnemyP::action
================
*/
#ifdef NON_MATCHING // 0044e860 action__8ccEnemyPFv: argument order: float argument loads ordered differently (-O2 does no scheduling; the order depends on earlier functions in the unit)
void ccEnemyP::action()
{
    switch ( actNum )
    {
    case 0:
        if ( !actCnt )
        {
            anmNum = 6;
        }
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
        if ( !actCnt )
        {
            anmNum = 7;
        }
        if ( !( actCnt & 15 ) )
        {
            ccSetRadDisperse( &targetDirc, PI / 2 );
        }
        switch ( eneType )
        {
        case 0:
        case 1:
        case 3:
            actFollow( targetDirc, 0.05f, 0.5f * maxSpd, 0.05f, 1.0f );
            break;
        case 2:
            actFollow( targetDirc, 0.005f, 0.5f * maxSpd, 0.03f, 1.0f );
            break;
        }
        break;
    case 3:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.03f, maxSpd, 0.02f, 1.0f );
        }
        break;
    case 1:
        if ( !actCnt )
        {
            anmNum = 7;
            optFlag0 = ccRand() & 1;
            optFlag1 = ccRand() & 1;
        }
        actEscape();
        break;
    case 4:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        actFollow( baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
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
        if ( targetFlag )
        {
            switch ( eneId )
            {
            case 218:
                if ( atkCnt < 16 )
                {
                    actFollow( targetDirc, 0.08f, 40.0f, 0.3f, 0.0f );
                }
                else
                {
                    actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
                }
                break;
            default:
                actFollow( targetDirc, 0.125f, 0.0f, 0.3f, 0.0f );
                break;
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
        ccSetDist( &speed, 0.0f, 0.5f );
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
ccEnemyP::exclusive
================
*/
void ccEnemyP::exclusive()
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
ccEnemyP::note
================
*/
void ccEnemyP::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}

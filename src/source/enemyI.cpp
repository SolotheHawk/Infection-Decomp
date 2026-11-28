// enemyI.cpp -- enemy I: its creation, its weapons, its actions and movement

#include "source/enemyI.h"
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

static ccEnemyWpInfo eix1WpInfo[] =
{
    {
        "", "OBJ_eixbody", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 100.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eii1WpInfo[] =
{
    {
        "", "OBJ_eii1body", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -150.0f, 100.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo eii1DustInfo[] =
{
    { 10, 8, 30, 8, 32, 40, 4.0f, 0.0f, { 50.0f, -50.0f, 0.0f, 1.0f } },
    { 0, 8, 20, 8, 27, 35, 4.0f, 20.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 6, 10, 0, 0, 60, 3.0f, 20.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyI
================
*/
ccChar *ccEntryEnemyI( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyI( ent );
    return ew;
}

/*
================
ccDestEnemyI
================
*/
static void ccDestEnemyI( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyI *gw;

    gw = (ccEnemyI *)obj;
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
ccEnemyI::ccEnemyI
================
*/
#ifdef NON_MATCHING // 00449f10 __ct__8ccEnemyIFP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemyI::ccEnemyI( ccEntry *ent )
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
    case 178:
        eneType = 0;
        break;
    case 179:
    case 180:
    case 181:
    case 182:
    case 183:
        eneType = 1;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, eix1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, eii1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 3, eii1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyI;
}
#endif

/*
================
ccEnemyI::think
================
*/
void ccEnemyI::think()
{
    defaultThink();
}

/*
================
ccEnemyI::action
================
*/
#ifdef NON_MATCHING // 0044a120 action__8ccEnemyIFv: argument order: float argument loads ordered differently (-O2 does no scheduling; the order depends on earlier functions in the unit)
void ccEnemyI::action()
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
        actFollow( targetDirc, 0.02f, 0.5f * maxSpd, 0.06f, 1.0f );
        break;
    case 3:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.03f, maxSpd, 0.03f, 1.0f );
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
        actFollow( baseDirc, 0.02f, 0.5f * maxSpd, 0.06f, 0.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.08f, 0.0f, 0.2f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.2f );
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
            case 178:
                if ( !atkCnt )
                {
                    dirc[2] = mdirc[2] = targetDirc;
                }
                if ( atkCnt < 24 && targetDist > 250.0f )
                {
                    actFollow( targetDirc, 0.16f, 40.0f, 0.1f, 0.0f );
                }
                else
                {
                    actFollow( targetDirc, 0.16f, 0.0f, 0.3f, 0.0f );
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
ccEnemyI::exclusive
================
*/
void ccEnemyI::exclusive()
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
ccEnemyI::note
================
*/
void ccEnemyI::note( ccAnmNote *note )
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

// enemy4.cpp -- enemy 4: its creation, its weapons, its actions and movement

#include "source/enemy4.h"
#include "source/enesub.h"
#include "source/calc.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char e4x1AnmTbl[11][30] =
{
    "ANM_e4x1atc0",
    "ANM_e4x1atc1",
    "",
    "",
    "",
    "",
    "ANM_e4x1nut0",
    "ANM_e4x1mov0",
    "ANM_e4x1dmg0",
    "ANM_e4x1dmg0",
    "ANM_e4x1dwn0",
};

char e4m1AnmTbl[11][30] =
{
    "ANM_e4m1atc0",
    "ANM_e4m1atc1",
    "ANM_e4m1mag0",
    "ANM_e4m1mag0",
    "",
    "",
    "ANM_e4m1nut0",
    "ANM_e4m1mov0",
    "ANM_e4m1dmg0",
    "ANM_e4m1dmg1",
    "ANM_e4m1dwn0",
};

char e4w1AnmTbl[11][30] =
{
    "ANM_e4w1atc0",
    "ANM_e4w1atc1",
    "ANM_e4w1mag0",
    "ANM_e4w1mag0",
    "",
    "",
    "ANM_e4w1nut0",
    "ANM_e4w1mov0",
    "ANM_e4w1dmg0",
    "ANM_e4w1dmg1",
    "ANM_e4w1dwn0",
};

static ccEnemyWpInfo e4x1WpInfo[] =
{
    {
        "", "OBJ_e4x1rod1", 214, 0.8f, 0.0f, 1, 16, 4,
        {
            { 0.0f, -10.0f, 0.0f, 1.0f },
            { 0.0f, -30.0f, 0.0f, 1.0f },
            { 0.0f, -50.0f, 0.0f, 1.0f },
            { 0.0f, -70.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r foot", 342, 0.8f, 0.0f, 1, 16, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 30.0f, 40.0f, 0.0f, 1.0f },
            { 60.0f, 40.0f, 0.0f, 1.0f },
            { 90.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e4m1WpInfo[] =
{
    {
        "", "OBJ_e4m1rod1", 8082, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 60.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e4w1WpInfo[] =
{
    {
        "", "OBJ_e4w1rod1", 8082, 0.7f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 0.0f, 150.0f, 1.0f },
        },
    },
};

/*
================
ccEntryEnemy4
================
*/
ccChar *ccEntryEnemy4( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemy4( ent );
    return ew;
}

/*
================
ccDestEnemy4
================
*/
static void ccDestEnemy4( ccEntryObj *obj )
{
    ccEnemyWeaponCtrl *wc;
    ccEnemy4 *gw;

    gw = (ccEnemy4 *)obj;
    wc = gw->wc;
    if ( wc )
    {
        delete wc;
    }
}

/*
================
ccEnemy4::ccEnemy4
================
*/
#ifdef NON_MATCHING // 00440be0 __ct__8ccEnemy4FP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemy4::ccEnemy4( ccEntry *ent )
{
    ccEnemySkill *lst;
    int i;

    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 35:
        eneType = 0;
        break;
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
        eneType = 1;
        break;
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
        eneType = 2;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 2, e4x1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, e4m1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 1, e4w1WpInfo, this );
        break;
    }
    switch ( eneType )
    {
    case 1:
    case 2:
        for ( i = 0; i < skillNum; i++ )
        {
            lst = &skillList[i];
            switch ( i )
            {
            case 0:
            case 1:
                lst->percentage = 0.1f;
                break;
            case 2:
            case 3:
                lst->percentage = 0.4f;
                break;
            }
        }
        break;
    }
    destFunc = ccDestEnemy4;
}
#endif

/*
================
ccEnemy4::think
================
*/
void ccEnemy4::think()
{
    defaultThink();
}

/*
================
ccEnemy4::action
================
*/
#ifdef NON_MATCHING // 00440ea0 action__8ccEnemy4Fv: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
// MSL's <math.h>: no MSL header declares it yet (a shared header is needed)
extern "C" double fabs( double x );

void ccEnemy4::action()
{
    float dd;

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
    moveE4();
    if ( anmNum == 7 )
    {
        moveFlag = 1;
    }
    else if ( anmNum == 2 || anmNum == 3 )
    {
        moveFlag = 2;
    }
    else
    {
        moveFlag = 0;
    }
    if ( moveFlag == 1 )
    {
        dd = fabs( ccPiLimit( mdirc[2] - dirc[2] ) );
        if ( dd > PI / 4 )
        {
            dd = 0.1f * ( dd / ( PI * 0.45f ) );
            ccSetDist( &speed, 0.0f, dd );
            ccSetRad( &dirc[2], mdirc[2], dd );
        }
    }
}
#endif

/*
================
ccEnemy4::moveE4
================
*/
#ifdef NON_MATCHING // 00441190 moveE4__8ccEnemy4Fv: argument order: float argument loads ordered differently (-O2 does no scheduling; the order depends on earlier functions in the unit)
void ccEnemy4::moveE4()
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
        if ( !actCnt )
        {
            optFlag0 = ccRand() & 1;
        }
        switch ( optFlag0 )
        {
        case 0:
            actEscape( 0, 0.8f );
            break;
        case 1:
            actEscape( 2, 0.8f );
            break;
        }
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
ccEnemy4::exclusive
================
*/
void ccEnemy4::exclusive()
{
    if ( wc )
    {
        wc->ctrl( this );
    }
}

/*
================
ccEnemy4::note
================
*/
void ccEnemy4::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}

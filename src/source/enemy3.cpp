// enemy3.cpp -- enemy 3: its creation, its weapons, its actions and movement

#include "source/enemy3.h"
#include "source/enesub.h"
#include "source/calc.h"

#define PI  3.14159265f

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char e3x1AnmTbl[11][30] =
{
    "ANM_e3x1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_e3x1nut0",
    "ANM_e3x1mov0",
    "ANM_e3x1dmg0",
    "ANM_e3x1dmg0",
    "ANM_e3x1dwn0",
};

char e3s1AnmTbl[11][30] =
{
    "ANM_e3s1atc0",
    "ANM_e3s1atc1",
    "ANM_e3s1mag0",
    "ANM_e3s1mag0",
    "",
    "",
    "ANM_e3s1nut0",
    "ANM_e3s1mov0",
    "ANM_e3s1dmg0",
    "ANM_e3s1dmg1",
    "ANM_e3s1dwn0",
};

char e3m1AnmTbl[11][30] =
{
    "ANM_e3m1atc0",
    "ANM_e3m1atc1",
    "ANM_e3m1mag0",
    "ANM_e3m1mag0",
    "",
    "",
    "ANM_e3m1nut0",
    "ANM_e3m1mov0",
    "ANM_e3m1dmg0",
    "ANM_e3m1dmg1",
    "ANM_e3m1dwn0",
};

static ccEnemyWpInfo e3x1WpInfo[] =
{
    {
        "", "OBJ_t0 l finger0", 8082, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 8082, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e3s1WpInfo[] =
{
    {
        "", "OBJ_t0 r finger0", 8082, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 50.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e3m1WpInfo[] =
{
    {
        "", "OBJ_t0 r finger0", 8082, 0.8f, 0.0f, 0, 1, 1,
        {
            { 85.0f, 25.0f, 60.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l hand", 8082, 0.8f, 0.0f, 0, 1, 1,
        {
            { 50.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};
/*
================
ccEntryEnemy3
================
*/
ccChar *ccEntryEnemy3( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemy3( ent );
    return ew;
}

/*
================
ccDestEnemy3
================
*/
static void ccDestEnemy3( ccEntryObj *obj )
{
    ccEnemyWeaponCtrl *wc;
    ccEnemy3 *gw;

    gw = (ccEnemy3 *)obj;
    wc = gw->wc;
    if ( wc )
    {
        delete wc;
    }
}

/*
================
ccEnemy3::ccEnemy3
================
*/
#ifdef NON_MATCHING // 00440350 __ct__8ccEnemy3FP7ccEntry: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
ccEnemy3::ccEnemy3( ccEntry *ent )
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
    case 22:
        eneType = 0;
        break;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
        eneType = 1;
        break;
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        eneType = 2;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 2, e3x1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, e3s1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 2, e3m1WpInfo, this );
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
    destFunc = ccDestEnemy3;
}
#endif

/*
================
ccEnemy3::think
================
*/
void ccEnemy3::think()
{
    defaultThink();
}

/*
================
ccEnemy3::action
================
*/
#ifdef NON_MATCHING // 00440610 action__8ccEnemy3Fv: byte-exact; fcheck can't compare its switch table (relocated entries compared as raw bytes)
void ccEnemy3::action()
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
    moveE3();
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
}
#endif

/*
================
ccEnemy3::moveE3
================
*/
#ifdef NON_MATCHING // 00440830 moveE3__8ccEnemy3Fv: argument order: float argument loads ordered differently (-O2 does no scheduling; the order depends on earlier functions in the unit)
void ccEnemy3::moveE3()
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
ccEnemy3::exclusive
================
*/
void ccEnemy3::exclusive()
{
    if ( wc )
    {
        wc->ctrl( this );
    }
}

/*
================
ccEnemy3::note
================
*/
void ccEnemy3::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}

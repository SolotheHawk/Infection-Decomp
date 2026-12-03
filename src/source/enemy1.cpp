// enemy1.cpp -- enemy 1: its creation, its weapons, its actions and movement

#include "source/enemy1.h"
#include "source/enesub.h"
#include "source/calc.h"
#include <math.h>
#include "system/libccs.h"

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char e1x1AnmTbl[11][30] =
{
    "ANM_e1x1atc0",
    "ANM_e1x1atc1",
    "",
    "",
    "",
    "",
    "ANM_e1x1nut0",
    "ANM_e1x1mov0",
    "ANM_e1x1dmg0",
    "ANM_e1x1dmg1",
    "ANM_e1x1dwn0",
};

char e1f1AnmTbl[11][30] =
{
    "ANM_e1f1atc0",
    "ANM_e1f1atc1",
    "",
    "",
    "",
    "",
    "ANM_e1f1nut0",
    "ANM_e1f1mov0",
    "ANM_e1f1dmg0",
    "ANM_e1f1dmg1",
    "ANM_e1f1dwn0",
};

char e1faAnmTbl[11][30] =
{
    "ANM_e1faatc0",
    "ANM_e1faatc1",
    "",
    "",
    "ANM_e1faski0",
    "",
    "ANM_e1fanut0",
    "ANM_e1famov0",
    "ANM_e1fadmg0",
    "ANM_e1fadmg1",
    "ANM_e1fadwn0",
};

char e1s1AnmTbl[11][30] =
{
    "ANM_e1s1atc0",
    "ANM_e1s1atc1",
    "ANM_e1s1mag0",
    "ANM_e1s1mag0",
    "ANM_e1s1ski0",
    "ANM_e1s1ski1",
    "ANM_e1s1nut0",
    "ANM_e1s1mov0",
    "ANM_e1s1dmg0",
    "ANM_e1s1dmg1",
    "ANM_e1s1dwn0",
};

char e1k1AnmTbl[11][30] =
{
    "ANM_e1k1atc0",
    "ANM_e1k1atc1",
    "",
    "",
    "ANM_e1k1ski0",
    "",
    "ANM_e1k1nut0",
    "ANM_e1k1mov0",
    "ANM_e1k1dmg0",
    "ANM_e1k1dmg1",
    "ANM_e1k1dwn0",
};

char e1kaAnmTbl[11][30] =
{
    "ANM_e1kaatc0",
    "ANM_e1kaatc1",
    "ANM_e1kamag0",
    "ANM_e1kamag0",
    "ANM_e1kaski1",
    "",
    "ANM_e1kanut0",
    "ANM_e1kamov0",
    "ANM_e1kadmg0",
    "ANM_e1kadmg1",
    "ANM_e1kadwn0",
};

char e1z1AnmTbl[11][30] =
{
    "ANM_e1z1atc0",
    "ANM_e1z1atc1",
    "ANM_e1z1mag0",
    "ANM_e1z1mag0",
    "",
    "",
    "ANM_e1z1nut0",
    "ANM_e1z1mov0",
    "ANM_e1z1dmg0",
    "ANM_e1z1dmg1",
    "ANM_e1z1dwn0",
};

char e1h1AnmTbl[11][30] =
{
    "ANM_e1h1atc0",
    "ANM_e1h1atc1",
    "",
    "",
    "ANM_e1h1ski0",
    "",
    "ANM_e1h1nut0",
    "ANM_e1h1mov0",
    "ANM_e1h1dmg0",
    "ANM_e1h1dmg1",
    "ANM_e1h1dwn0",
};

static ccEnemyWpInfo e1x1WpInfo[] =
{
    {
        "", "OBJ_halberd01", 470, 0.7f, -1.0f, 2, 12, 3,
        {
            { -3.0f, -45.0f, 0.0f, 1.0f },
            { -8.0f, -100.0f, 0.0f, 1.0f },
            { 0.0f, -120.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1f1WpInfo[] =
{
    {
        "", "OBJ_e1f1swor", 470, 0.7f, -1.0f, 2, 12, 3,
        {
            { -8.0f, 20.0f, 0.0f, 1.0f },
            { -6.0f, 84.0f, 0.0f, 1.0f },
            { 0.0f, 98.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1faWpInfo[] =
{
    {
        "", "OBJ_cwdhsw00l", 6622, 0.5f, -1.0f, 2, 12, 3,
        {
            { 13.0f, 2.0f, 14.0f, 1.0f },
            { 11.0f, 2.0f, 48.0f, 1.0f },
            { 7.0f, 2.0f, 55.0f, 1.0f },
        },
    },
    {
        "", "OBJ_cwdhsw00r", 6622, 0.5f, -1.0f, 2, 12, 3,
        {
            { 13.0f, 2.0f, -14.0f, 1.0f },
            { 11.0f, 2.0f, -48.0f, 1.0f },
            { 7.0f, 2.0f, -55.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1s1WpInfo[] =
{
    {
        "", "OBJ_e1s1kata", 6614, 0.8f, -1.0f, 3, 12, 4,
        {
            { -4.0f, -11.0f, 0.0f, 1.0f },
            { -20.0f, -60.0f, 0.0f, 1.0f },
            { -13.0f, -110.0f, 0.0f, 1.0f },
            { 8.0f, -165.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l hand", 1554, 0.5f, 0.0f, 0, 1, 1,
        {
            { 30.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1k1WpInfo[] =
{
    {
        "", "OBJ_axe01", 6614, 0.8f, -1.0f, 2, 12, 4,
        {
            { -120.0f, -50.0f, 0.0f, 1.0f },
            { -160.0f, -70.0f, 0.0f, 1.0f },
            { -200.0f, -60.0f, 0.0f, 1.0f },
            { -240.0f, -40.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1kaWpInfo[] =
{
    {
        "", "OBJ_axe01", 6614, 1.0f, -1.0f, 2, 12, 4,
        {
            { -130.0f, -10.0f, 0.0f, 1.0f },
            { -165.0f, -45.0f, 0.0f, 1.0f },
            { -195.0f, -45.0f, 0.0f, 1.0f },
            { -225.0f, -10.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 1554, 0.5f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1z1WpInfo[] =
{
    {
        "", "OBJ_t0 r finger0", 6614, 0.8f, -1.0f, 3, 12, 4,
        {
            { -2.0f, 5.0f, 22.0f, 1.0f },
            { 5.0f, 25.0f, 100.0f, 1.0f },
            { 0.0f, 50.0f, 160.0f, 1.0f },
            { -48.0f, 95.0f, 185.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l finger0", 1554, 0.5f, 0.0f, 0, 1, 1,
        {
            { 10.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo e1h1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 6486, 1.0f, -1.0f, 2, 12, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
            { 150.0f, 0.0f, 0.0f, 1.0f },
            { 200.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 6358, 1.0f, -1.0f, 2, 12, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 50.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
            { 150.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo e1k1DustInfo[] =
{
    { 10, 8, 30, 8, 28, 35, 2.0f, 10.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo e1z1DustInfo[] =
{
    { 10, 8, 30, 8, 20, 28, 2.0f, 10.0f, { 0.0f, -75.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo e1h1DustInfo[] =
{
    { 10, 8, 25, 8, 74, 90, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 8, 20, 8, 38, 46, 3.5f, 15.0f, { 50.0f, -300.0f, 0.0f, 1.0f } },
    { 4, 8, 20, 8, 112, 120, 3.5f, 15.0f, { 50.0f, -300.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 20, 2.0f, 5.0f, { 100.0f, -100.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 20, 40, 2.0f, 5.0f, { -100.0f, -100.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemy1
================
*/
ccChar *ccEntryEnemy1( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemy1( ent );
    return ew;
}

/*
================
ccDestEnemy1
================
*/
static void ccDestEnemy1( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemy1 *gw;

    gw = (ccEnemy1 *)obj;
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
ccEnemy1::ccEnemy1
================
*/
ccEnemy1::ccEnemy1( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    anmFlag = 1;
    switch ( eneId )
    {
    case 0:
        eneType = 0;
        break;
    case 1:
    case 2:
        eneType = 1;
        break;
    case 3:
    case 4:
        eneType = 2;
        break;
    case 5:
    case 6:
        eneType = 3;
        break;
    case 7:
    case 8:
    case 9:
        eneType = 4;
        break;
    case 10:
    case 11:
    case 12:
        eneType = 5;
        break;
    }
    wc = 0;
    switch ( eneId )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, e1x1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, e1f1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 2, e1faWpInfo, this );
        break;
    case 3:
    case 4:
        wc = new ccEnemyWeaponCtrl( 2, e1s1WpInfo, this );
        break;
    case 5:
        wc = new ccEnemyWeaponCtrl( 1, e1k1WpInfo, this );
        break;
    case 6:
        wc = new ccEnemyWeaponCtrl( 2, e1kaWpInfo, this );
        break;
    case 7:
    case 8:
    case 9:
        wc = new ccEnemyWeaponCtrl( 2, e1z1WpInfo, this );
        break;
    case 10:
    case 11:
    case 12:
        wc = new ccEnemyWeaponCtrl( 2, e1h1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 3:
        dc = new ccEnemyDustCtrl( 1, e1k1DustInfo, this );
        break;
    case 4:
        dc = new ccEnemyDustCtrl( 1, e1z1DustInfo, this );
        break;
    case 5:
        dc = new ccEnemyDustCtrl( 5, e1h1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemy1;
}

/*
================
ccEnemy1::think
================
*/
void ccEnemy1::think()
{
    defaultThink();
}

/*
================
ccEnemy1::action
================
*/
#ifdef NON_MATCHING // 0043f200 action__8ccEnemy1Fv OPEN: 151 of 390 words: float argument loads ordered differently (AGENTS.md, inline context), and the tail's dd stays in f0 where retail keeps it in f20; every other basic block holds retail's instructions
void ccEnemy1::action()
{
    float dd;
    float ls;
    int lrnd;
    int ldirc;
    int *ldircP;

    if ( anmNum == 7 && eneType )
    {
        ldircP = (int *)&targetDirc;
        ldirc = *ldircP;
        lrnd = 22;
        ldirc >>= lrnd;
        ldirc <<= lrnd;
        *ldircP = ldirc;
    }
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
        actFollow( targetDirc, 0.05f, 0.5f * maxSpd, 0.06f, 1.0f );
        break;
    case 3:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.03f, maxSpd, 0.02f, 1.5f );
        }
        break;
    case 1:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        if ( !actCnt )
        {
            optFlag0 = ccRand() & 1;
        }
        switch ( eneType )
        {
        case 0:
        case 1:
        case 2:
            ls = 0.8f;
            break;
        case 3:
        case 4:
        case 5:
            ls = 0.5f;
            break;
        }
        switch ( optFlag0 )
        {
        case 0:
            actEscape( 0, ls );
            break;
        case 1:
            actEscape( 2, ls );
            break;
        }
        break;
    case 4:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        actFollow( baseDirc, 0.06f, 0.6f * maxSpd, 0.1f, 1.0f );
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
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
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
        if ( eneType == 2 || eneType == 3 )
        {
            if ( anmNum == 2 || anmNum == 3 )
            {
                moveFlag = 2;
            }
        }
    }
    if ( moveFlag == 1 )
    {
        dd = fabs( ccPiLimit( mdirc[2] - dirc[2] ) );
        if ( dd > PI / 4 )
        {
            ls = dd / ( PI * 0.45f ) * 0.1f;
            ccSetDist( &speed, 0.0f, ls );
            ccSetRad( &dirc[2], mdirc[2], ls );
        }
    }
}
#endif

/*
================
ccEnemy1::exclusive
================
*/
void ccEnemy1::exclusive()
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
ccEnemy1::note
================
*/
void ccEnemy1::note( ccAnmNote *note )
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


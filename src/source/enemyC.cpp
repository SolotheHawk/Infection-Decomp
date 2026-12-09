// enemyC.cpp -- enemy C: its creation, its weapons, its actions and movement

#include "source/enemyC.h"
#include "source/enesub.h"
#include "source/sndlib.h"
#include "source/calc.h"
#include "system/libccs.h"
#include "system/libccs2.h"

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

// where the wheels touch the ground, in the model's space: dust is raised there while the enemy drifts
static float wheelPos[4][4] =
{
    { 200.0f, -300.0f, 0.0f, 1.0f },
    { -200.0f, -300.0f, 0.0f, 1.0f },
    { 130.0f, 200.0f, 0.0f, 1.0f },
    { -130.0f, 200.0f, 0.0f, 1.0f },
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
void ccEnemyC::action()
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
    switch ( eneType )
    {
    case 0:
    case 1:
    case 2:
        moveEC();
        break;
    case 3:
        moveECS();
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

/*
================
ccEnemyC::moveEC
================
*/
#ifdef NON_MATCHING // 00443070 moveEC__8ccEnemyCFv OPEN: 51 of 173 words, order only: float constant loads follow a byte the compiler leaves uninitialized; the body is exact with `uninit` set 2,3,4,11,13,17,18,20
void ccEnemyC::moveEC()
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
            actFollow( targetDirc, 0.03f, maxSpd, 0.02f, 1.0f );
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
ccEnemyC::moveECS
================
*/
#ifdef NON_MATCHING // 00443330 moveECS__8ccEnemyCFv OPEN: 86 of 274 words, order only: float constant loads follow a byte the compiler leaves uninitialized; the body is exact with `uninit` set 2,3,4,7,9,11
void ccEnemyC::moveECS()
{
    float ldirc;

    switch ( actNum )
    {
    case 0:
        if ( targetFlag )
        {
            actSlide( targetDirc, 0.03f, 0.0f, 0.06f, 0.0f );
        }
        break;
    case 2:
        if ( !( actCnt & 15 ) )
        {
            ccSetRadDisperse( &targetDirc, PI / 2 );
        }
        actSlide( targetDirc, 0.03f, 0.5f * maxSpd, 0.06f, 1.0f );
        break;
    case 3:
        if ( targetFlag )
        {
            actSlide( targetDirc, 0.09f, maxSpd, 0.28f, 1.0f );
        }
        break;
    case 1:
        if ( !actCnt )
        {
            ccSeOn3D( 0xb3, pos );
        }
        actEscape( 2, 1.8f );
        break;
    case 4:
        actSlide( baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f );
        break;
    case 5:
        if ( !actCnt )
        {
            ldirc = PI / 2;
            ldirc *= speed / maxSpd;
            optFlag0 = ccRand() & 1;
            if ( targetFlag )
            {
                if ( optFlag0 )
                {
                    driftAngle = targetDirc + ldirc;
                }
                else
                {
                    driftAngle = targetDirc - ldirc;
                }
            }
            else
            {
                if ( optFlag0 )
                {
                    driftAngle = dirc[2] + ldirc;
                }
                else
                {
                    driftAngle = dirc[2] - ldirc;
                }
            }
            if ( driftAngle > PI )
            {
                driftAngle -= PI * 2.0f;
            }
            if ( driftAngle < -PI )
            {
                driftAngle += PI * 2.0f;
            }
        }
        ldirc = driftAngle;
        actMove( dirc[2], 0.0f, ldirc, 0.1f, 0.0f, 0.1f, 0.0f );
        if ( !actCnt )
        {
            ccSeOn3D( 0xb3, pos );
        }
        if ( !( actCnt & 7 ) )
        {
            ccSeOn3D( 0x24, pos );
        }
        if ( speed < 5.0f )
        {
            speed = 0.0f;
            actNum = 0;
            actCnt = 0;
        }
        break;
    case 6:
        if ( targetFlag )
        {
            actSlide( targetDirc, 0.24f, 0.0f, 0.3f, 0.0f );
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
ccEnemyC::exclusive
================
*/
void ccEnemyC::exclusive()
{
    int i;
    float lpos[4];
    float lmat[4][4];

    if ( wc )
    {
        wc->ctrl( this );
    }
    if ( dc )
    {
        dc->ctrl( this, 0 );
    }
    switch ( eneType )
    {
    case 3:
        if ( actNum == 5 && ( actCnt & 1 ) )
        {
            for ( i = 0; i < 4; i++ )
            {
                sceVu0CopyMatrix( lmat, anm->lwMatrix );
                sceVu0CopyVector( lpos, wheelPos[i] );
                sceVu0ApplyMatrix( lpos, lmat, lpos );
                ccEnemyEffDust( lpos, 2, 3.0f, 20, eneSmoke );
            }
        }
        break;
    }
}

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


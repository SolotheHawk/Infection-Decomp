// enemyE.cpp -- enemy E: its creation, its weapons, its actions and movement

#include "source/enemyE.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"
#include "system/libcc3d.h"

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char eex1AnmTbl[11][30] =
{
    "ANM_eex1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_eex1nut0",
    "ANM_eex1mov0",
    "ANM_eex1dmg0",
    "ANM_eex1dmg1",
    "ANM_eex1dwn0",
};

char eer1AnmTbl[11][30] =
{
    "ANM_eer1atc0",
    "ANM_eer1atc1",
    "ANM_eer1mag0",
    "ANM_eer1mag0",
    "",
    "",
    "ANM_eer1nut0",
    "ANM_eer1nut0",
    "ANM_eer1dmg0",
    "ANM_eer1dmg1",
    "ANM_eer1dwn0",
};

char eee1AnmTbl[11][30] =
{
    "ANM_eee1atc0",
    "ANM_eee1atc1",
    "ANM_eee1mag0",
    "ANM_eee1mag0",
    "",
    "",
    "ANM_eee1nut0",
    "ANM_eee1mov0",
    "ANM_eee1dmg0",
    "ANM_eee1dmg1",
    "ANM_eee1dwn0",
};

char eet1AnmTbl[11][30] =
{
    "ANM_eet1atc0",
    "ANM_eet1atc1",
    "ANM_eet1mag0",
    "ANM_eet1mag0",
    "",
    "",
    "ANM_eet1nut0",
    "ANM_eet1mov0",
    "ANM_eet1dmg0",
    "ANM_eet1dmg1",
    "ANM_eet1dwn0",
};

static ccEnemyWpInfo eex1WpInfo[] =
{
    {
        "", "OBJ_eex1body", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { -50.0f, -75.0f, 125.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eer1WpInfo[] =
{
    {
        "", "OBJ_eer1roc1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 100.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eer1roc2", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 100.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eer1body", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -150.0f, 50.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eer1body", 1554, 0.8f, 0.0f, 0, 1, 1,
        {
            { 45.0f, -80.0f, 255.0f, 1.0f },
        },
    },
    {
        "", "OBJ_eer1body", 1554, 0.8f, 0.0f, 0, 1, 1,
        {
            { -45.0f, -80.0f, 255.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eee1WpInfo[] =
{
    {
        "", "OBJ_t0 l finger0", 6546, 1.5f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 50.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 6546, 1.5f, 0.0f, 0, 1, 1,
        {
            { -100.0f, 0.0f, 50.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 1554, 2.0f, 0.0f, 0, 1, 1,
        {
            { 15.0f, 100.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eet1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 180.0f, 55.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 222, 1.0f, -1.0f, 2, 12, 4,
        {
            { 100.0f, 55.0f, 90.0f, 1.0f },
            { 180.0f, 55.0f, 40.0f, 1.0f },
            { 180.0f, 55.0f, -40.0f, 1.0f },
            { 100.0f, 55.0f, -90.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 1554, 0.6f, 0.0f, 0, 1, 1,
        {
            { 90.0f, -3.0f, 70.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 1554, 0.6f, 0.0f, 0, 1, 1,
        {
            { 90.0f, -3.0f, -70.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo eer1DustInfo[] =
{
    { 10, 8, 30, 8, 24, 32, 4.0f, 0.0f, { 0.0f, 200.0f, 0.0f, 1.0f } },
    { 0, 3, 30, 2, 26, 30, 4.0f, 0.0f, { 0.0f, -250.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo eet1DustInfo[] =
{
    { 10, 8, 30, 8, 64, 80, 5.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 8, 20, 8, 32, 84, 4.0f, 150.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 1, 8, 20, 8, 33, 41, 4.0f, 50.0f, { 170.0f, -200.0f, 0.0f, 1.0f } },
    { 1, 8, 20, 8, 33, 41, 4.0f, 50.0f, { -170.0f, -200.0f, 0.0f, 1.0f } },
    { 2, 8, 20, 16, 3, 40, 4.0f, 50.0f, { 180.0f, -100.0f, 0.0f, 1.0f } },
    { 2, 8, 20, 16, 7, 40, 4.0f, 50.0f, { -180.0f, -100.0f, 0.0f, 1.0f } },
    { 2, 8, 20, 8, 78, 86, 4.0f, 50.0f, { 180.0f, -100.0f, 0.0f, 1.0f } },
    { 2, 8, 20, 8, 78, 86, 4.0f, 50.0f, { -180.0f, -100.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 1, 78, 45, 4.0f, 50.0f, { 170.0f, -250.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 1, 0, 45, 4.0f, 50.0f, { 170.0f, 150.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 1, 45, 90, 4.0f, 50.0f, { -170.0f, -250.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 1, 45, 90, 4.0f, 50.0f, { -170.0f, 150.0f, 0.0f, 1.0f } },
};

// the feet that raise dust when the enemy lands: the left and right fingers and toes
static char footObjTbl[4][30] =
{
    "OBJ_t0 l finger0",
    "OBJ_t0 l toe0",
    "OBJ_t0 r finger0",
    "OBJ_t0 r toe0",
};


/*
================
ccEntryEnemyE
================
*/
ccChar *ccEntryEnemyE( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyE( ent );
    return ew;
}

/*
================
ccDestEnemyE
================
*/
static void ccDestEnemyE( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyE *gw;

    gw = (ccEnemyE *)obj;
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
ccEnemyE::ccEnemyE
================
*/
ccEnemyE::ccEnemyE( ccEntry *ent )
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
    case 104:
        eneType = 0;
        break;
    case 105:
    case 106:
    case 107:
        eneType = 1;
        break;
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
        eneType = 2;
        break;
    case 113:
    case 114:
    case 115:
        eneType = 3;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, eex1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 5, eer1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 3, eee1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 4, eet1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 2, eer1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 8, eet1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyE;
}

/*
================
ccEnemyE::think
================
*/
void ccEnemyE::think()
{
    defaultThink();
}

/*
================
ccEnemyE::action
================
*/
#ifdef NON_MATCHING // 00444bd0 action__8ccEnemyEFv OPEN: 63 of 414 words, order only: float argument loads ordered differently, every basic block holds retail's instructions (AGENTS.md, inline context)
void ccEnemyE::action()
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
            actFollow( targetDirc, 0.05f, 0.5f * maxSpd, 0.03f, 1.0f );
            break;
        case 1:
            actFollow( targetDirc, 0.02f, 0.5f * maxSpd, 0.03f, 1.0f );
            break;
        case 2:
        case 3:
            actFollow( targetDirc, 0.005f, 0.5f * maxSpd, 0.03f, 0.5f );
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
            actFollow( targetDirc, 0.03f, maxSpd, 0.02f, 1.5f );
        }
        break;
    case 1:
        switch ( eneType )
        {
        case 0:
        case 1:
        case 3:
            actEscape();
            break;
        case 2:
            if ( !actCnt )
            {
                optFlag0 = ccRand() & 1;
            }
            switch ( optFlag0 )
            {
            case 0:
                actEscape( 1, 0.5f );
                break;
            case 1:
                actEscape( 2, 0.5f );
                break;
            }
            break;
        }
        break;
    case 4:
        if ( !actCnt )
        {
            anmNum = 7;
        }
        actFollow( baseDirc, 0.01f, 0.6f * maxSpd, 0.06f, 0.0f );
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
            switch ( eneType )
            {
            case 0:
                if ( atkCnt < 32 && targetDist > 200.0f )
                {
                    actFollow( targetDirc, 0.125f, 40.0f, 0.1f, 0.0f );
                }
                else
                {
                    actFollow( targetDirc, 0.125f, 0.0f, 0.3f, 0.0f );
                }
                break;
            case 1:
                actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
                break;
            default:
                actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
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
ccEnemyE::exclusive
================
*/
void ccEnemyE::exclusive()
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
ccEnemyE::note
================
*/
#ifdef NON_MATCHING // 004452b0 note__8ccEnemyEFP9ccAnmNote: this->clump is loaded before the name argument in retail, after it here (15 words)
void ccEnemyE::note( ccAnmNote *note )
{
    ccObj *lobj;
    ccEnemyDustInfo *linf;
    float lpos[4];
    int i;

    if ( wc )
    {
        wc->note( this, note );
    }
    if ( eneType == 3 && anmNum == 7 && ( note->event == 1 || note->event == 2 ) )
    {
        if ( frameNum < 46 )
        {
            for ( i = 0; i < 2; i++ )
            {
                linf = &eet1DustInfo[i + 8];
                lobj = (ccObj *)clump->GetObjAdrsF( footObjTbl[i], 0, 0 );
                if ( lobj )
                {
                    sceVu0CopyVector( lpos, lobj->lwMatrix[3] );
                    ccEnemyEffDustRing( lpos, linf->scale, linf->radius, linf->div, linf->life,
                                        eneSmoke );
                }
            }
        }
        else
        {
            for ( i = 0; i < 2; i++ )
            {
                linf = &eet1DustInfo[i + 10];
                lobj = (ccObj *)clump->GetObjAdrsF( footObjTbl[i + 2], 0, 0 );
                if ( lobj )
                {
                    sceVu0CopyVector( lpos, lobj->lwMatrix[3] );
                    ccEnemyEffDustRing( lpos, linf->scale, linf->radius, linf->div, linf->life,
                                        eneSmoke );
                }
            }
        }
    }
}
#endif


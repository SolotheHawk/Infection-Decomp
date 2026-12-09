// enemyH.cpp -- enemy H: its creation, its weapons, its actions and movement

#include "source/enemyH.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char ehx1AnmTbl[11][30] =
{
    "ANM_ehx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_ehx1nut0",
    "ANM_ehx1mov0",
    "ANM_ehx1dmg0",
    "ANM_ehx1dmg1",
    "ANM_ehx1dwn0",
};

char ehs1AnmTbl[11][30] =
{
    "ANM_ehs1atc0",
    "ANM_ehs1atc1",
    "ANM_ehs1mag0",
    "ANM_ehs1mag0",
    "",
    "",
    "ANM_ehs1nut0",
    "ANM_ehs1mov0",
    "ANM_ehs1dmg0",
    "ANM_ehs1dmg1",
    "ANM_ehs1dwn0",
};

char ehh1AnmTbl[11][30] =
{
    "ANM_ehh1atc0",
    "ANM_ehh1atc1",
    "ANM_ehh1mag0",
    "ANM_ehh1mag0",
    "",
    "",
    "ANM_ehh1nut0",
    "ANM_ehh1mov0",
    "ANM_ehh1dmg0",
    "ANM_ehh1dmg1",
    "ANM_ehh1dwn0",
};

char ehk1AnmTbl[11][30] =
{
    "ANM_ehk1atc0",
    "ANM_ehk1atc1",
    "",
    "",
    "ANM_ehk1ski0",
    "",
    "ANM_ehk1nut0",
    "ANM_ehk1mov0",
    "ANM_ehk1dmg0",
    "ANM_ehk1dmg1",
    "ANM_ehk1dwn0",
};

char ehkzAnmTbl[11][30] =
{
    "ANM_ehkzatc0",
    "ANM_ehkzatc1",
    "",
    "",
    "ANM_ehkzski0",
    "",
    "ANM_ehkznut0",
    "ANM_ehkzmov0",
    "ANM_ehkzdmg0",
    "ANM_ehkzdmg1",
    "ANM_ehkzdwn0",
};

static ccEnemyBrParam ehkBrParam[] =
{
    {
        24, 48, 108, 0,
        { 50.0f, 0.0f, 0.0f, 2.5f },
        { -0.03f, 0.0f, 0.0f, 0.08f },
        { -0.04f, 0.0f, 0.0f, -0.08f },
    },
};

static ccEnemyBrInfo ehkBreathInfo[] =
{
    { 1, 204, 0, 0, "OBJ_neckr04", "EFF_ehk1fire", "" },
    { 1, 204, 0, 0, "OBJ_neckl04", "EFF_ehk1fire", "" },
};

static ccEnemyWpInfo ehx1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 100.0f, 100.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ehs1WpInfo[] =
{
    {
        "", "OBJ_t0 l foot", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 60.0f, 120.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r foot", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 60.0f, 120.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 l finger0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r finger0", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ehh1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 80.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 8082, 0.5f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 30.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 8082, 0.5f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 30.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ehk1WpInfo[] =
{
    {
        "", "OBJ_neckl3", 402, 1.2f, 0.0f, 0, 1, 1,
        {
            { 140.0f, 0.0f, -30.0f, 1.0f },
        },
    },
    {
        "", "OBJ_neckr3", 402, 1.2f, 0.0f, 0, 1, 1,
        {
            { 140.0f, 0.0f, -30.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 402, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 150.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo ehh1DustInfo[] =
{
    { 10, 8, 30, 8, 32, 40, 3.0f, 5.0f, { 100.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ehk1DustInfo[] =
{
    { 10, 8, 30, 8, 28, 40, 4.0f, 50.0f, { 0.0f, -180.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemyH
================
*/
ccChar *ccEntryEnemyH( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyH( ent );
    return ew;
}

/*
================
ccDestEnemyH
================
*/
static void ccDestEnemyH( ccEntryObj *obj )
{
    ccEnemyBreath *br;
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyH *gw;
    int i;

    gw = (ccEnemyH *)obj;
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
    for ( i = 0; i < 2; i++ )
    {
        br = gw->br[i];
        if ( br )
        {
            delete br;
        }
    }
}

/*
================
ccEnemyH::ccEnemyH
================
*/
ccEnemyH::ccEnemyH( ccEntry *ent )
{
    ccEnemyBrInfo *bi;
    int i;

    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 167:
        eneType = 0;
        break;
    case 168:
    case 169:
    case 170:
        eneType = 1;
        break;
    case 171:
    case 172:
    case 173:
        eneType = 2;
        break;
    case 174:
    case 175:
    case 177:
        eneType = 3;
        break;
    case 176:
        eneType = 4;
        break;
    }
    for ( i = 0; i < 2; i++ )
    {
        br[i] = 0;
    }
    if ( eneType == 3 || eneType == 4 )
    {
        for ( i = 0; i < 2; i++ )
        {
            br[i] = new ccEnemyBreath;
            if ( br[i] )
            {
                bi = &ehkBreathInfo[i];
                bi->objp = (ccObj *)clump->GetObjAdrsF( bi->objName, 0, 0 );
                bi->ccsc = ccsc;
                br[i]->initBreath( bi );
            }
        }
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, ehx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 4, ehs1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 3, ehh1WpInfo, this );
        break;
    case 3:
    case 4:
        wc = new ccEnemyWeaponCtrl( 3, ehk1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 2:
        dc = new ccEnemyDustCtrl( 1, ehh1DustInfo, this );
        break;
    case 3:
    case 4:
        dc = new ccEnemyDustCtrl( 1, ehk1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyH;
}

/*
================
ccEnemyH::think
================
*/
void ccEnemyH::think()
{
    defaultThink();
}

/*
================
ccEnemyH::action
================
*/
void ccEnemyH::action()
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
    moveEH();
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
ccEnemyH::moveEH
================
*/
#ifdef NON_MATCHING // 00449a00 moveEH__8ccEnemyHFv OPEN: 93 of 173 words, order only: float constant loads follow a byte the compiler leaves uninitialized; the body is exact with `uninit` set 2,3,4,9,10,11,13,17,20,33
void ccEnemyH::moveEH()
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
ccEnemyH::exclusive
================
*/
void ccEnemyH::exclusive()
{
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
    case 4:
        exclEHK();
        break;
    }
}

/*
================
ccEnemyH::exclEHK
================
*/
void ccEnemyH::exclEHK()
{
    int i;
    ccEnemyBrParam *bp;

    if ( dispSW )
    {
        for ( i = 0; i < 2; i++ )
        {
            br[i]->ctrlBreath();
        }
        if ( targetFlag && actNum == 6 && atkNum == 4 )
        {
            bp = ehkBrParam;
            br[actCnt & 1]->setBreath( bp, this );
        }
    }
}

/*
================
ccEnemyH::note
================
*/
void ccEnemyH::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}


// enemyT.cpp -- enemy T: its creation, its weapons, its actions

#include "source/enemyT.h"
#include "source/enesub.h"
#include "source/calc.h"

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char etx1AnmTbl[13][30] =
{
    "ANM_etx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_etx1nut0",
    "ANM_etx1nut0",
    "ANM_etx1dmg0",
    "ANM_etx1dmg0",
    "ANM_etx1dwn0",
    "",
    "",
};

char etn1AnmTbl[13][30] =
{
    "ANM_etn1atc0",
    "",
    "ANM_etn1mag0",
    "ANM_etn1mag0",
    "",
    "",
    "ANM_etn1nut0",
    "ANM_etn1mov0",
    "ANM_etn1dmg0",
    "ANM_etn1dmg0",
    "ANM_etn1dwn0",
    "ANM_etn1nut1",
    "ANM_etn1nut2",
};


static ccEnemyWpInfo etx1WpInfo[] =
{
    {
        "", "EXT_etx1bod1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -50.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo etn1WpInfo[] =
{
    {
        "", "OBJ_etn1bod1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -150.0f, 80.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_etn1bod1", 1554, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -20.0f, 80.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo etn1DustInfo[] =
{
    { 10, 3, 20, 1, 20, 20, 3.0f, 0.0f, { 0.0f, 100.0f, 0.0f, 1.0f } },
};

/*
================
ccEntryEnemyT
================
*/
ccChar *ccEntryEnemyT( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyT( ent );
    return ew;
}

/*
================
ccDestEnemyT
================
*/
static void ccDestEnemyT( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyT *gw;

    gw = (ccEnemyT *)obj;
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
ccEnemyT::ccEnemyT
================
*/
ccEnemyT::ccEnemyT( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 239:
        eneType = 0;
        break;
    case 240:
    case 241:
    case 242:
    case 243:
    case 244:
        eneType = 1;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, etx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 2, etn1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 1, etn1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyT;
}

/*
================
ccEnemyT::think
================
*/
void ccEnemyT::think()
{
    defaultThink();
}

/*
================
ccEnemyT::action
================
*/
#ifdef NON_MATCHING // 0044fbf0 action__8ccEnemyTFv OPEN: 20 words, float constant arguments materialized in another order at three calls (actFollow at the actNum 2 and 3 sites: retail builds the 4th, 5th, then 2nd argument; one ccSetDist: 3rd before 2nd); the other actFollow/ccSetDist sites match in source order (AGENTS.md, inline context)
void ccEnemyT::action()
{
    switch ( actNum )
    {
    case 0:
        switch ( eneType )
        {
        case 0:
            if ( !actCnt )
            {
                anmNum = 6;
            }
            break;
        case 1:
            if ( !actCnt )
            {
                if ( anmNumOld == 7 )
                {
                    anmNum = 12;
                }
                else
                {
                    anmNum = 6;
                }
            }
            if ( anmNumOld == 12 && anmFlag )
            {
                anmNum = 6;
            }
            break;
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
        switch ( eneType )
        {
        case 0:
            if ( !actCnt )
            {
                anmNum = 7;
            }
            break;
        case 1:
            if ( !actCnt )
            {
                if ( anmNumOld != 7 )
                {
                    anmNum = 11;
                }
            }
            if ( anmNumOld == 11 && anmFlag )
            {
                anmNum = 7;
            }
            break;
        }
        if ( !( actCnt & 15 ) )
        {
            ccSetRadDisperse( &targetDirc, PI / 2 );
        }
        actFollow( targetDirc, 0.1f, 0.5f * maxSpd, 0.06f, 1.0f );
        break;
    case 3:
        switch ( eneType )
        {
        case 0:
            if ( !actCnt )
            {
                anmNum = 7;
            }
            break;
        case 1:
            if ( !actCnt )
            {
                if ( anmNumOld != 7 )
                {
                    anmNum = 11;
                }
            }
            if ( anmNumOld == 11 && anmFlag )
            {
                anmNum = 7;
            }
            break;
        }
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.03f, maxSpd, 0.02f, 1.0f );
        }
        break;
    case 1:
        switch ( eneType )
        {
        case 0:
            if ( !actCnt )
            {
                anmNum = 7;
            }
            break;
        case 1:
            if ( !actCnt )
            {
                if ( anmNumOld != 7 )
                {
                    anmNum = 11;
                }
            }
            if ( anmNumOld == 11 && anmFlag )
            {
                anmNum = 7;
            }
            if ( actCnt > 48 )
            {
                actNum = 5;
                actCnt = 0;
                return;
            }
            break;
        }
        actEscape();
        break;
    case 4:
        switch ( eneType )
        {
        case 0:
            if ( !actCnt )
            {
                anmNum = 7;
            }
            break;
        case 1:
            if ( !actCnt )
            {
                if ( anmNumOld != 7 )
                {
                    anmNum = 11;
                }
            }
            if ( anmNumOld == 11 && anmFlag )
            {
                anmNum = 7;
            }
            break;
        }
        actFollow( baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f );
        break;
    case 5:
        switch ( eneType )
        {
        case 0:
            break;
        case 1:
            if ( !actCnt )
            {
                anmNum = 12;
            }
            break;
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
            actFollow( targetDirc, 0.125f, 0.0f, 0.3f, 0.0f );
        }
        break;
    case 7:
        if ( !actCnt )
        {
            anmNum = 8;
            actCnt++;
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
ccEnemyT::exclusive
================
*/
void ccEnemyT::exclusive()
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
ccEnemyT::note
================
*/
void ccEnemyT::note( ccAnmNote *note )
{
    if ( wc )
    {
        wc->note( this, note );
    }
}

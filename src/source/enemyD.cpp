// enemyD.cpp -- enemy D: its creation, its weapons, its actions and movement

#include "source/enemyD.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs.h"

// the motion tables: char[30] names, indexed by anmNum (a book table points the entry at them)
char edx1AnmTbl[11][30] =
{
    "ANM_edx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_edx1nut0",
    "ANM_edx1nut0",
    "ANM_edx1dmg0",
    "ANM_edx1dmg0",
    "ANM_edx1dwn0",
};

char edi1AnmTbl[11][30] =
{
    "ANM_edi1atc0",
    "ANM_edi1atc1",
    "ANM_edi1mag0",
    "ANM_edi1mag0",
    "",
    "",
    "ANM_edi1nut0",
    "ANM_edi1mov0",
    "ANM_edi1dmg0",
    "ANM_edi1dmg1",
    "ANM_edi1dwn0",
};

char edd1AnmTbl[11][30] =
{
    "ANM_edd1atc0",
    "ANM_edd1atc1",
    "ANM_edd1mag0",
    "ANM_edd1mag0",
    "",
    "",
    "ANM_edd1nut0",
    "ANM_edd1mov0",
    "ANM_edd1dmg0",
    "ANM_edd1dmg1",
    "ANM_edd1dwn0",
};

char edv1AnmTbl[11][30] =
{
    "ANM_edv1atc0",
    "ANM_edv1atc1",
    "ANM_edv1mag0",
    "ANM_edv1mag0",
    "ANM_edv1ski0",
    "",
    "ANM_edv1nut0",
    "ANM_edv1mov0",
    "ANM_edv1dmg0",
    "ANM_edv1dmg1",
    "ANM_edv1dwn0",
};

char ede1AnmTbl[11][30] =
{
    "ANM_ede1atc0",
    "",
    "ANM_ede1mag0",
    "ANM_ede1mag0",
    "",
    "",
    "ANM_ede1nut0",
    "ANM_ede1mov0",
    "ANM_ede1dmg0",
    "ANM_ede1dmg1",
    "ANM_ede1dwn0",
};

static ccEnemyWpInfo edx1WpInfo[] =
{
    {
        "", "OBJ_edx1bod1", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -100.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo edi1WpInfo[] =
{
    {
        "", "OBJ_ediaxe0", 6614, 1.0f, 0.0f, 2, 16, 4,
        {
            { -12.0f, 72.0f, 0.0f, 1.0f },
            { -60.0f, -40.0f, 0.0f, 1.0f },
            { -70.0f, -120.0f, 0.0f, 1.0f },
            { -50.0f, -180.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_edi1shld", 8082, 0.8f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -35.0f, -17.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo edd1WpInfo[] =
{
    {
        "", "OBJ_wingl6", 8158, 1.5f, -0.5f, 3, 12, 4,
        {
            { -70.0f, 0.0f, 145.0f, 1.0f },
            { -15.0f, 0.0f, 60.0f, 1.0f },
            { -15.0f, 0.0f, -60.0f, 1.0f },
            { -70.0f, 0.0f, -145.0f, 1.0f },
        },
    },
    {
        "", "OBJ_wingr6", 8158, 1.5f, -0.5f, 3, 12, 4,
        {
            { 70.0f, 0.0f, -145.0f, 1.0f },
            { 15.0f, 0.0f, -60.0f, 1.0f },
            { 15.0f, 0.0f, 60.0f, 1.0f },
            { 70.0f, 0.0f, 145.0f, 1.0f },
        },
    },
    {
        "", "OBJ_wingl6", 8134, 1.0f, -0.5f, 3, 12, 4,
        {
            { -330.0f, 0.0f, 100.0f, 1.0f },
            { -230.0f, 0.0f, 50.0f, 1.0f },
            { -130.0f, 0.0f, 0.0f, 1.0f },
            { -70.0f, 0.0f, -145.0f, 1.0f },
        },
    },
    {
        "", "OBJ_wingr6", 8134, 1.0f, -0.5f, 3, 12, 4,
        {
            { 330.0f, 0.0f, -100.0f, 1.0f },
            { 230.0f, 0.0f, -50.0f, 1.0f },
            { 130.0f, 0.0f, 0.0f, 1.0f },
            { 70.0f, 0.0f, 145.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo edv1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 20.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 8082, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 20.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_edv1coff", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -270.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ede1WpInfo[] =
{
    {
        "", "OBJ_ede1body", 6546, 2.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 150.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ede1body", 1554, 2.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 510.0f, 300.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ede1body", 1554, 1.5f, 0.0f, 0, 1, 1,
        {
            { -120.0f, 220.0f, 150.0f, 1.0f },
        },
    },
    {
        "", "OBJ_ede1body", 1554, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 120.0f, 120.0f, 1.0f },
        },
    },
    {
        "", "OBJ_dummy02", 1566, 2.0f, -1.0f, 2, 24, 4,
        {
            { -300.0f, 0.0f, 0.0f, 1.0f },
            { -200.0f, 0.0f, 0.0f, 1.0f },
            { -100.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_dummy03", 1566, 2.0f, -1.0f, 2, 24, 4,
        {
            { -300.0f, 0.0f, 0.0f, 1.0f },
            { -200.0f, 0.0f, 0.0f, 1.0f },
            { -100.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo edi1DustInfo[] =
{
    { 10, 8, 30, 8, 20, 28, 2.0f, 0.0f, { 0.0f, 100.0f, 0.0f, 1.0f } },
    { 0, 3, 20, 2, 30, 34, 2.5f, 0.0f, { 0.0f, -300.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo edd1DustInfo[] =
{
    { 10, 8, 30, 4, 32, 39, 5.0f, 0.0f, { 0.0f, 200.0f, 0.0f, 1.0f } },
    { 6, 8, 20, 0, 0, 40, 3.5f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 0, 0, 40, 3.5f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo edv1DustInfo[] =
{
    { 1, 3, 20, 2, 38, 40, 4.0f, 0.0f, { 0.0f, -200.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ede1DustInfo[] =
{
    { 10, 8, 30, 4, 40, 48, 4.0f, 0.0f, { -10.0f, 280.0f, 0.0f, 1.0f } },
    { 10, 8, 8, 4, 88, 92, 5.0f, 0.0f, { 56.0f, -100.0f, 0.0f, 1.0f } },
    { 0, 8, 30, 4, 38, 46, 4.5f, 0.0f, { 0.0f, -350.0f, 0.0f, 1.0f } },
    { 6, 8, 25, 2, 42, 44, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 6, 8, 25, 2, 113, 115, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 12, 30, 0, 0, 60, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};


/*
================
ccEntryEnemyD
================
*/
ccChar *ccEntryEnemyD( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyD( ent );
    return ew;
}

/*
================
ccDestEnemyD
================
*/
static void ccDestEnemyD( ccEntryObj *obj )
{
    ccEnemyDustCtrl *dc;
    ccEnemyWeaponCtrl *wc;
    ccEnemyD *gw;

    gw = (ccEnemyD *)obj;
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
ccEnemyD::ccEnemyD
================
*/
ccEnemyD::ccEnemyD( ccEntry *ent )
{
    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 89:
        eneType = 0;
        break;
    case 90:
    case 91:
    case 92:
        eneType = 1;
        break;
    case 93:
    case 94:
    case 95:
    case 96:
        eneType = 2;
        break;
    case 97:
    case 98:
    case 99:
        eneType = 3;
        break;
    case 100:
    case 101:
    case 102:
    case 103:
        eneType = 4;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, edx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 2, edi1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 4, edd1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 3, edv1WpInfo, this );
        break;
    case 4:
        wc = new ccEnemyWeaponCtrl( 6, ede1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
        dc = new ccEnemyDustCtrl( 2, edi1DustInfo, this );
        break;
    case 2:
        dc = new ccEnemyDustCtrl( 3, edd1DustInfo, this );
        break;
    case 3:
        dc = new ccEnemyDustCtrl( 1, edv1DustInfo, this );
        break;
    case 4:
        dc = new ccEnemyDustCtrl( 6, ede1DustInfo, this );
        break;
    }
    destFunc = ccDestEnemyD;
}

/*
================
ccEnemyD::think
================
*/
void ccEnemyD::think()
{
    defaultThink();
}

/*
================
ccEnemyD::action
================
*/
void ccEnemyD::action()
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
    case 3:
    default:
        moveED();
        break;
    case 2:
    case 4:
        moveEDD();
        break;
    }
    if ( anmNum == 7 )
    {
        moveFlag = 1;
    }
    else if ( eneType == 0 && anmNum == 0 )
    {
        moveFlag = 2;
    }
    else
    {
        moveFlag = 0;
    }
}

/*
================
ccEnemyD::moveED
================
*/
#ifdef NON_MATCHING // 00443ff0 moveED__8ccEnemyDFv OPEN: 122 of 219 words, order only: float constant loads follow a byte the compiler leaves uninitialized; the body is exact with `uninit` set 2,3,4,11,13,17,18,20,26,28,33,38
void ccEnemyD::moveED()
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
            switch ( eneId )
            {
            case 89:
                if ( atkCnt < 48 && targetDist > 200.0f )
                {
                    actFollow( targetDirc, 0.08f, 30.0f, 0.3f, 0.0f );
                }
                else
                {
                    actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
                }
                break;
            default:
                actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
                break;
            }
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
ccEnemyD::moveEDD
================
*/
#ifdef NON_MATCHING // 00444360 moveEDD__8ccEnemyDFv OPEN: 26 of 207 words, order only: float constant loads follow a byte the compiler leaves uninitialized; the body is exact with `uninit` set 2,3,4,11,13,22,23,25
void ccEnemyD::moveEDD()
{
    // recorded in the debug info (sp+32); nothing in the bytes reads or writes it
    float ls;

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
        actFollow( targetDirc, 0.004f, 0.6f * maxSpd, 0.2f, 1.0f );
        break;
    case 3:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.0625f, maxSpd, 0.3f, 1.0f );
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
            actEscape( 2, 0.8f );
            break;
        case 1:
            actEscape( 1, 0.8f );
            break;
        }
        break;
    case 4:
        actFollow( baseDirc, 0.04f, 0.6f * maxSpd, 0.3f, 1.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.125f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 6:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.125f, 0.0f, 0.3f, 0.0f );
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
ccEnemyD::exclusive
================
*/
void ccEnemyD::exclusive()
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
        switch ( actNum )
        {
        case 8:
        case 9:
            ccSetDist( &zoffs, -50.0f, 0.08f );
            break;
        default:
            ccSetDist( &zoffs, 0.0f, 0.2f );
            break;
        }
        break;
    }
}

/*
================
ccEnemyD::note
================
*/
void ccEnemyD::note( ccAnmNote *note )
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


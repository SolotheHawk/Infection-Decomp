// enemyG.cpp -- the enemies of class ccEnemyG, their gold variants included

#include "source/enemyG.h"
#include "source/sdmng.h"
#include "source/gamectrl.h"
#include "source/sndlib.h"
#include "source/effect.h"
#include "system/system.h"
#include "system/libcc3d.h"
#include "source/enesub.h"
#include "source/calc.h"
#include "system/libccs2.h"
#include "system/sysmem.h"
#include "system/sysdrawenv.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/evmng.h"
#include "system/libccs.h"
#include "sdk/libvu0.h"
#include <math.h>
#include <string.h>

char egx1AnmTbl[12][30] =
{
    "ANM_egx1atc0",
    "ANM_egx1atc1",
    "",
    "",
    "",
    "",
    "ANM_egx1nut0",
    "ANM_egx1mov0",
    "ANM_egx1dmg0",
    "ANM_egx1dmg1",
    "ANM_egx1dwn0",
    "ANM_egx1nut1",
};

char egn1AnmTbl[12][30] =
{
    "ANM_egn1atc0",
    "ANM_egn1atc1",
    "ANM_egn1mag0",
    "ANM_egn1mag0",
    "",
    "",
    "ANM_egn1nut0",
    "ANM_egn1mov0",
    "ANM_egn1dmg0",
    "ANM_egn1dmg1",
    "ANM_egn1dwn0",
    "ANM_egn1nut1",
};

char egf1AnmTbl[12][30] =
{
    "ANM_egf1atc0",
    "ANM_egf1atc1",
    "ANM_egf1mag0",
    "ANM_egf1mag0",
    "",
    "",
    "ANM_egf1nut0",
    "ANM_egf1mov0",
    "ANM_egf1dmg0",
    "ANM_egf1dmg1",
    "ANM_egf1dwn0",
    "ANM_egf1nut1",
};

char egk1AnmTbl[12][30] =
{
    "ANM_egk1atc0",
    "ANM_egk1atc1",
    "ANM_egk1mag0",
    "ANM_egk1mag0",
    "",
    "",
    "ANM_egk1nut0",
    "ANM_egk1mov0",
    "ANM_egk1dmg0",
    "ANM_egk1dmg1",
    "ANM_egk1dwn0",
    "ANM_egk1nut1",
};

char egmfAnmTbl[12][30] =
{
    "ANM_egmfatc0",
    "ANM_egmfatc1",
    "ANM_egmfmag0",
    "ANM_egmfmag0",
    "",
    "",
    "ANM_egmfnut0",
    "ANM_egmfmov0",
    "ANM_egmfdmg0",
    "ANM_egmfdmg1",
    "ANM_egmfdwn0",
    "ANM_egmfnut1",
};

char ego1AnmTbl[12][30] =
{
    "ANM_ego1atc0",
    "ANM_ego1atc1",
    "",
    "",
    "",
    "",
    "ANM_ego1nut0",
    "ANM_ego1mov0",
    "ANM_ego1dmg0",
    "ANM_ego1dmg1",
    "ANM_ego1dwn0",
    "",
};

char egg1AnmTbl[12][30] =
{
    "ANM_egg1atc0",
    "ANM_egg1atc1",
    "",
    "",
    "ANM_egg1ski0",
    "",
    "ANM_egg1nut0",
    "ANM_egg1mov0",
    "ANM_egg1dmg0",
    "ANM_egg1dmg1",
    "ANM_egg1dwn0",
    "",
};

static ccEnemyWpInfo egx1WpInfo[] =
{
    {
        "", "OBJ_dummy06", 146, 1.0f, 0.0f, 0, 1, 1,
        {
            { 100.0f, -50.0f, -60.0f, 1.0f },
        },
    },
    {
        "", "OBJ_dummy12", 274, 1.0f, 0.0f, 0, 1, 1,
        {
            { -70.0f, -50.0f, -10.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo egn1WpInfo[] =
{
    {
        "", "OBJ_egn1swor", 8150, 0.5f, 0.0f, 1, 16, 4,
        {
            { -5.0f, 20.0f, 0.0f, 1.0f },
            { 0.0f, 50.0f, 0.0f, 1.0f },
            { 5.0f, 60.0f, 0.0f, 1.0f },
            { 20.0f, 70.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo egf1WpInfo[] =
{
    {
        "", "OBJ_egf1club", 8150, 0.5f, 0.0f, 1, 16, 4,
        {
            { -5.0f, -20.0f, 0.0f, 1.0f },
            { -15.0f, -60.0f, 0.0f, 1.0f },
            { -15.0f, -80.0f, 0.0f, 1.0f },
            { 0.0f, -100.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo egk1WpInfo[] =
{
    {
        "", "OBJ_egk1swor", 8150, 0.5f, 0.0f, 1, 16, 4,
        {
            { -3.0f, -20.0f, 0.0f, 1.0f },
            { -3.0f, -40.0f, 0.0f, 1.0f },
            { -3.0f, -70.0f, 0.0f, 1.0f },
            { 0.0f, -75.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo egm1WpInfo[] =
{
    {
        "", "OBJ_egmfrrod", 8150, 0.5f, 0.0f, 1, 16, 4,
        {
            { 0.0f, 20.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, -40.0f, 0.0f, 1.0f },
            { 7.0f, -75.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ego1WpInfo[] =
{
    {
        "", "OBJ_hammer", 6622, 1.5f, 0.0f, 2, 16, 4,
        {
            { 0.0f, 75.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, -120.0f, 0.0f, 1.0f },
            { 0.0f, -235.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo egg1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 2134, 1.5f, 0.0f, 2, 16, 4,
        {
            { -170.0f, 0.0f, 0.0f, 1.0f },
            { -20.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
            { 160.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 2262, 1.5f, 0.0f, 2, 16, 4,
        {
            { -170.0f, 0.0f, 0.0f, 1.0f },
            { -20.0f, 0.0f, 0.0f, 1.0f },
            { 100.0f, 0.0f, 0.0f, 1.0f },
            { 160.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r toe0", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo egn1DustInfo[] =
{
    { 10, 8, 30, 1, 35, 35, 2.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ego1DustInfo[] =
{
    { 0, 8, 20, 1, 19, 20, 3.0f, 10.0f, { 50.0f, -450.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 30, 2.0f, 5.0f, { -40.0f, -100.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 30, 60, 2.0f, 5.0f, { 40.0f, -100.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo egg1DustInfo[] =
{
    { 10, 8, 30, 8, 56, 72, 4.0f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 8, 20, 4, 44, 48, 4.0f, 30.0f, { 0.0f, -480.0f, 0.0f, 1.0f } },
    { 4, 8, 20, 4, 90, 98, 4.0f, 80.0f, { 0.0f, -280.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 50, 3.0f, 10.0f, { 70.0f, -180.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 50, 100, 3.0f, 10.0f, { -70.0f, -180.0f, 0.0f, 1.0f } },
};

// invented name: sets the distance within which the game counts as in battle (retail loads game before it)
static inline void ccSetInBattleDist( ccGame *g, float dist )
{
    g->inBattleDist = dist;
}

/*
================
ccEntryEnemyG
================
*/
ccChar *ccEntryEnemyG( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyG( ent );
    return ew;
}

/*
================
ccDestEnemyG
================
*/
static void ccDestEnemyG( ccEntryObj *obj )
{
    ccEnemyG *gw;
    ccEnemyWeaponCtrl *wc;
    ccEnemyDustCtrl *dc;

    gw = (ccEnemyG *)obj;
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
ccEnemyG::ccEnemyG
================
*/
ccEnemyG::ccEnemyG( ccEntry *ent )
{
    int i;
    ccEnemySkill *lst;
    ccMaterialChunk *mater;
    ccClutChunk *clut;

    initEnemy( ent );
    if ( eneId >= 154 && eneId < 158 )
    {
        mater = (ccMaterialChunk *)ccsc->GetChunk( "MAT_clut2" );
        clut = (ccClutChunk *)ccsc->GetChunk( "CLT_egmfrod1c1" );
        clump->Duplicate( 0x2000 );
        clump->ChangeClut( clut, mater );
    }
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    anmFlag = 1;
    frameNum = 0;
    goldFlag = 0;
    goldPreHold = 0;
    goldDisHold = 0;
    goldVolume = 0;
    goldType = 0;
    goldCnt = 0;
    goldParam[0] = goldParam[1] = goldParam[2] = goldParam[3] = 0;
    goldDirc = goldRotate = goldSpeed = goldAccel = 0.0f;
    goldEscCnt = 0;
    ccVu0ClearVector( goldEscPos );
    switch ( eneId )
    {
    case 129:
        eneType = 0;
        break;
    case 131:
    case 132:
    case 133:
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
        goldFlag = 1;
    case 130:
        eneType = 1;
        break;
    case 140:
    case 141:
    case 142:
    case 143:
        goldFlag = 1;
    case 139:
        eneType = 2;
        break;
    case 147:
    case 148:
    case 149:
    case 150:
        goldFlag = 1;
    case 144:
    case 145:
    case 146:
        eneType = 3;
        break;
    case 154:
    case 155:
    case 156:
    case 157:
        goldFlag = 1;
    case 151:
    case 152:
    case 153:
        eneType = 4;
        break;
    case 158:
    case 159:
    case 160:
        eneType = 5;
        break;
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
        eneType = 6;
        break;
    }
    if ( goldFlag )
    {
        checkGold();
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 2, egx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 1, egn1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 1, egf1WpInfo, this );
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl( 1, egk1WpInfo, this );
        break;
    case 4:
        wc = new ccEnemyWeaponCtrl( 1, egm1WpInfo, this );
        break;
    case 5:
        wc = new ccEnemyWeaponCtrl( 1, ego1WpInfo, this );
        break;
    case 6:
        wc = new ccEnemyWeaponCtrl( 3, egg1WpInfo, this );
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 1:
    case 2:
    case 3:
    case 4:
        dc = new ccEnemyDustCtrl( 1, egn1DustInfo, this );
        break;
    case 5:
        dc = new ccEnemyDustCtrl( 3, ego1DustInfo, this );
        break;
    case 6:
        dc = new ccEnemyDustCtrl( 5, egg1DustInfo, this );
        break;
    }
    switch ( eneType )
    {
    case 4:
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
    destFunc = ccDestEnemyG;
}

/*
================
ccEnemyG::freeze
================
*/
unsigned char ccEnemyG::freeze()
{
    if ( freezeFlag )
    {
        if ( goldFlag )
        {
            freezeFlag = 0;
            if ( !cmndFlag )
            {
                ccEntryCmnd( this );
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

/*
================
ccEnemyG::think
================
*/
void ccEnemyG::think()
{
    if ( goldFlag )
    {
        thinkGold();
    }
    else
    {
        defaultThink();
    }
}

/*
================
ccEnemyG::action
================
*/
void ccEnemyG::action()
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
        }
        break;
    case 9:
        break;
    }
    if ( goldFlag )
    {
        moveGold();
        if ( anmNum == 7 )
        {
            moveFlag = 1;
        }
        else if ( actNum == 6 )
        {
            moveFlag = 2;
        }
        else
        {
            moveFlag = 0;
        }
    }
    else
    {
        switch ( eneType )
        {
        case 5:
        case 6:
            moveEGG();
            break;
        default:
            moveEG();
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
}

/*
================
ccEnemyG::moveEG
================
*/
void ccEnemyG::moveEG()
{
    int ldirc;
    int *ldircP;

    ldircP = (int *)&targetDirc;
    ldirc = *ldircP;
    *ldircP = ldirc & 0xffe00000;
    switch ( actNum )
    {
    case 0:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.125f, 0.0f, 0.0f, 0.0f );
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
        actFollow( targetDirc, 0.05f, 0.5f * maxSpd, 0.02f, 1.0f );
        break;
    case 3:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.0625f, maxSpd, 0.03f, 1.0f );
        }
        break;
    case 1:
        actEscape();
        break;
    case 4:
        actFollow( baseDirc, 0.04f, 0.5f * maxSpd, 0.03f, 1.0f );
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
            actFollow( targetDirc, 0.125f, 0.0f, 0.08f, 0.0f );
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

/*
================
ccEnemyG::moveEGG
================
*/
void ccEnemyG::moveEGG()
{
    float dd;
    float ls;
    int le;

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
        switch ( eneType )
        {
        default:
        case 5:
            actFollow( targetDirc, 0.02f, 0.5f * maxSpd, 0.03f, 0.8f );
            break;
        case 6:
            actFollow( targetDirc, 0.01f, 0.5f * maxSpd, 0.03f, 0.6f );
            break;
        }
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
        switch ( eneType )
        {
        case 5:
            if ( !optFlag0 )
            {
                le = 0;
            }
            else
            {
                le = 2;
            }
            ls = 0.8f;
            break;
        case 6:
            if ( !optFlag0 )
            {
                le = 0;
            }
            else
            {
                le = 1;
            }
            ls = 0.7f;
            break;
        }
        actEscape( le, ls );
        break;
    case 4:
        actFollow( baseDirc, 0.04f, 0.6f * maxSpd, 0.3f, 1.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.05f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 6:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.05f, 0.0f, 0.3f, 0.0f );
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
    if ( moveFlag == 1 )
    {
        dd = fabs( ccPiLimit( mdirc[2] - dirc[2] ) );
        if ( dd > PI / 4 )
        {
            dd = 0.1f * ( dd / ( 0.45f * PI ) );
            ccSetRad( &dirc[2], mdirc[2], dd );
        }
    }
}

/*
================
ccEnemyG::checkGold
================
*/
void ccEnemyG::checkGold()
{
    switch ( eneId )
    {
    case 131:
    case 132:
    case 140:
    case 147:
    case 154:
        goldVolume = 1;
        break;
    case 133:
    case 134:
    case 141:
    case 148:
    case 155:
        goldVolume = 2;
        break;
    case 135:
    case 136:
    case 142:
    case 149:
    case 156:
        goldVolume = 3;
        break;
    case 137:
    case 138:
    case 143:
    case 150:
    case 157:
        goldVolume = 4;
        break;
    }
    switch ( eneType )
    {
    case 1:
        switch ( eneId )
        {
        case 131:
        case 133:
        case 135:
        case 137:
            goldType = 1;
            break;
        case 132:
        case 134:
        case 136:
        case 138:
            goldType = 2;
            break;
        }
        break;
    case 2:
        goldType = 3;
        break;
    case 3:
        goldType = 4;
        break;
    case 4:
        goldType = 5;
        break;
    }
    switch ( goldVolume )
    {
    case 3:
    case 4:
        tParam->area = 50000.0f;
        tParam->territory = 50000.0f;
        tParam->viewRange = 50000.0f;
        break;
    }
    switch ( goldVolume )
    {
    case 1:
        goldParam[0] = 0;
        goldParam[1] = 0;
        goldParam[2] = 80;
        goldParam[3] = 80;
        break;
    case 2:
        switch ( goldType )
        {
        case 1:
            goldParam[0] = 1;
            goldParam[1] = 1;
            goldParam[2] = 120;
            goldParam[3] = 120;
            break;
        case 2:
            goldParam[0] = 2;
            goldParam[1] = 1;
            goldParam[2] = 150;
            goldParam[3] = 150;
            break;
        case 3:
            goldParam[0] = 2;
            goldParam[1] = 1;
            goldParam[2] = 150;
            goldParam[3] = 150;
            break;
        case 4:
            goldParam[0] = 2;
            goldParam[1] = 1;
            goldParam[2] = 160;
            goldParam[3] = 160;
            break;
        case 5:
            goldParam[0] = 2;
            goldParam[1] = 1;
            goldParam[2] = 140;
            goldParam[3] = 140;
            break;
        }
        break;
    case 3:
        switch ( goldType )
        {
        case 1:
            goldParam[0] = enePart & 1;
            goldParam[1] = enePart & 1;
            goldParam[2] = ccRandS() % 30 + 180;
            goldParam[3] = ccRandS() % 20 + 180;
            break;
        case 2:
            goldParam[0] = enePart % 3;
            goldParam[1] = enePart & 1;
            goldParam[2] = ccRandS() % 30 + 200;
            goldParam[3] = ccRandS() % 20 + 200;
            break;
        case 3:
            goldParam[0] = ( ccRandS() & 1 ) + 1;
            goldParam[1] = ( enePart & 1 ) + 1;
            goldParam[2] = ccRandS() % 30 + 160;
            goldParam[3] = ccRandS() % 20 + 160;
            break;
        case 4:
            goldParam[0] = ccRandS() % 3;
            goldParam[1] = ( enePart & 1 ) + 1;
            goldParam[2] = ccRandS() % 30 + 170;
            goldParam[3] = ccRandS() % 20 + 170;
            break;
        case 5:
            goldParam[0] = ( ccRandS() & 1 ) + 1;
            goldParam[1] = ( enePart & 1 ) + 1;
            goldParam[2] = ccRandS() % 30 + 170;
            goldParam[3] = ccRandS() % 20 + 170;
            break;
        }
        break;
    case 4:
        switch ( goldType )
        {
        case 1:
            goldParam[0] = enePart & 1;
            goldParam[1] = enePart & 1;
            goldParam[2] = ccRandS() % 30 + 200;
            goldParam[3] = ccRandS() % 20 + 210;
            break;
        case 2:
            goldParam[0] = enePart % 3;
            goldParam[1] = enePart & 1;
            goldParam[2] = ccRandS() % 30 + 220;
            goldParam[3] = ccRandS() % 20 + 230;
            break;
        case 3:
            goldParam[0] = ( ccRandS() & 1 ) + 1;
            goldParam[1] = ( enePart & 1 ) + 1;
            goldParam[2] = ccRandS() % 30 + 180;
            goldParam[3] = ccRandS() % 20 + 190;
            break;
        case 4:
            goldParam[0] = ccRandS() % 3;
            goldParam[1] = ( enePart & 1 ) + 1;
            goldParam[2] = ccRandS() % 30 + 190;
            goldParam[3] = ccRandS() % 20 + 200;
            break;
        case 5:
            goldParam[0] = ( ccRandS() & 1 ) + 1;
            goldParam[1] = ( enePart & 1 ) + 1;
            goldParam[2] = ccRandS() % 30 + 190;
            goldParam[3] = ccRandS() % 20 + 200;
            break;
        }
        break;
    }
}

/*
================
ccEnemyG::setActGold
================
*/
void ccEnemyG::setActGold( int act )
{
    short actNumOld;

    actNumOld = actNum;
    switch ( act )
    {
    case 6:
        if ( selectAttack() )
        {
            actNum = 6;
        }
        else
        {
            actNum = 0;
        }
        break;
    case 1:
        if ( eventMng->puppetShow )
        {
            actNum = 0;
        }
        else
        {
            actNum = 1;
        }
        break;
    default:
        actNum = act;
        break;
    }
    if ( actNum != actNumOld )
    {
        actCnt = 0;
    }
}

/*
================
ccEnemyG::thinkGold
================
*/
void ccEnemyG::thinkGold()
{
    short dtime;

    selectTarget( 0 );
    if ( targetDist > tParam->atkRangeA )
    {
        selectTarget();
    }
    if ( mycon->sleep || mycon->confusion || mycon->charm || mycon->paralysis )
    {
        switch ( goldVolume )
        {
        case 1:
            dtime = 0;
            break;
        case 2:
            dtime = 2;
            break;
        case 3:
            dtime = 3;
            break;
        case 4:
            dtime = 4;
            break;
        }
        if ( mycon->sleep > 0 )
        {
            mycon->sleep -= dtime;
            if ( mycon->sleep < 0 )
            {
                mycon->sleep = 0;
            }
        }
        if ( mycon->confusion > 0 )
        {
            mycon->confusion -= dtime;
            if ( mycon->confusion < 0 )
            {
                mycon->confusion = 0;
            }
        }
        if ( mycon->charm > 0 )
        {
            mycon->charm -= dtime;
            if ( mycon->charm < 0 )
            {
                mycon->charm = 0;
            }
        }
        if ( mycon->paralysis > 0 )
        {
            mycon->paralysis -= dtime;
            if ( mycon->paralysis < 0 )
            {
                mycon->paralysis = 0;
            }
        }
    }
    switch ( goldDisHold )
    {
    case 0:
        break;
    case 1:
        ccSetInBattleDist( game, -2.0f );
        deleteCmnd( 0 );
        goldDisHold = 2;
        break;
    case 2:
        ccSetInBattleDist( game, 2200.0f );
        if ( !cmndFlag )
        {
            ccEntryCmnd( this );
        }
        goldDisHold = 3;
        break;
    case 3:
        goldDisHold = 0;
        break;
    }
    if ( goldVolume > 1 )
    {
        if ( affectFlag && mycon->hold && !mycon->paralysis && !mycon->sleep && !eventMng->puppetShow )
        {
            switch ( affectType )
            {
            case 1:
            case 3:
                goldDisHold = 1;
                break;
            }
        }
        else if ( goldVolume > 2 )
        {
            if ( mycon->hold )
            {
                if ( !goldPreHold )
                {
                    if ( !goldEscCnt )
                    {
                        goldEscCnt = 1;
                    }
                    sceVu0CopyVector( goldEscPos, pos );
                }
                else
                {
                    if ( goldEscCnt )
                    {
                        goldEscCnt++;
                    }
                    ccTransPosFW2LW( goldEscPos, goldEscPos );
                    if ( ccGetDist( pos, goldEscPos ) > 500.0f && !goldDisHold )
                    {
                        goldDisHold = 1;
                    }
                }
            }
            else if ( goldEscCnt )
            {
                goldEscCnt--;
            }
        }
        else
        {
            if ( !mycon->hold && goldPreHold == 1 && !goldDisHold )
            {
                goldDisHold = 1;
            }
        }
    }
    goldPreHold = mycon->hold;
    switch ( actNum )
    {
    case 0:
        actCnt++;
        if ( mycon->hold )
        {
            if ( !eventMng->puppetShow )
            {
                setActGold( 1 );
            }
        }
        else if ( targetFlag )
        {
            if ( targetDist > tParam->atkRangeC )
            {
                setActGold( 3 );
            }
            else if ( targetDist < tParam->atkRangeA )
            {
                setActGold( 1 );
            }
            else if ( !atkDellay )
            {
                setActGold( 6 );
            }
            else
            {
                setActGold( 1 );
            }
        }
        else if ( selectTarget() )
        {
            setActGold( 3 );
        }
        else if ( !( actCnt & 63 ) && ( ccRand() & 1 ) )
        {
            setActGold( 2 );
        }
        break;
    case 1:
        actCnt++;
        if ( targetFlag )
        {
            if ( targetDist > tParam->atkRangeB && actCnt > 16 )
            {
                setActGold( 5 );
            }
        }
        else
        {
            setActGold( 5 );
        }
        break;
    case 2:
        actCnt++;
        if ( !( actCnt & 255 ) )
        {
            if ( ccRand() & 3 )
            {
                setActGold( 5 );
            }
        }
        if ( selectTarget() )
        {
            setActGold( 3 );
        }
        break;
    case 3:
        actCnt++;
        if ( targetFlag )
        {
            if ( targetDist < tParam->atkRangeB )
            {
                setActGold( 0 );
            }
        }
        else
        {
            setActGold( 5 );
        }
        break;
    case 4:
        actCnt++;
        if ( baseDist < tParam->territory )
        {
            setActGold( 5 );
        }
        break;
    case 5:
        actCnt++;
        if ( speed < 1.0f )
        {
            speed = 0.0f;
            setActGold( 0 );
        }
        if ( actCnt > 32 )
        {
            if ( !( ccRand() & 3 ) )
            {
                switch ( ccRand() & 3 )
                {
                case 0:
                    setActGold( 3 );
                    break;
                case 1:
                    setActGold( 1 );
                    break;
                case 2:
                case 3:
                    speed = 0.0f;
                    setActGold( 0 );
                    break;
                }
            }
        }
        break;
    case 6:
        if ( !actCnt )
        {
            actionFlag = 0;
        }
        actCnt++;
        if ( actionFlag || actCnt > 300 )
        {
            setActGold( 0 );
            actionFlag = 0;
            setInterval();
        }
        if ( !targetFlag )
        {
            setActGold( 0 );
        }
        break;
    case 7:
        if ( !actCnt )
        {
            actionFlag = 0;
        }
        actCnt++;
        if ( actionFlag )
        {
            setActGold( 0 );
            actionFlag = 0;
        }
        break;
    case 8:
    case 9:
        actCnt++;
        break;
    }
}

/*
================
ccEnemyG::moveGold
================
*/
void ccEnemyG::moveGold()
{
    switch ( actNum )
    {
    case 0:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.125f, 0.0f, 0.2f, 1.0f );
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
        actFollow( targetDirc, 0.05f, 0.5f * maxSpd, 0.02f, 1.0f );
        break;
    case 3:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.0625f, maxSpd, 0.03f, 1.0f );
        }
        break;
    case 1:
        if ( mycon->hold )
        {
            float lep;
            float ldg;
            float lcr;

            lep = goldParam[3] / 100.0f;
            switch ( goldVolume )
            {
            default:
            case 1:
            case 2:
                ldg = 2.5f;
                if ( lep > ldg )
                {
                    lep = ldg;
                }
                break;
            case 3:
            case 4:
                ldg = 2.5f;
                lcr = targetDist / 500.0f;
                if ( lcr < 1.0f )
                {
                    ldg += lcr * lcr / 30.0f / goldEscCnt;
                }
                else
                {
                    ldg -= lcr / 30.0f * goldEscCnt;
                }
                lcr = 1.0f - lcr;
                if ( lcr < 0.7f )
                {
                    lcr = 0.7f;
                }
                crisisRate = lcr + ccRandF( 0.1f );
                break;
            }
            lep -= ldg;
            actEscapeGold( lep );
        }
        else
        {
            float lep;

            lep = goldParam[2] / 100.0f;
            actEscapeGold( lep );
        }
        break;
    case 4:
        actMove( baseDirc, 0.05f, mdirc[2], 0.2f, goldSpeed, goldAccel, 1.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.125f, 0.0f, 0.05f, 1.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 6:
    {
        float lep;

        lep = goldParam[2] / 100.0f;
        if ( lep > 1.6f )
        {
            lep = 1.6f;
        }
        lep -= 1.6f;
        actEscapeGold( lep );
        break;
    }
    case 7:
        if ( mycon->paralysis || mycon->sleep || ( mycon->hold && eventMng->puppetShow ) )
        {
            ccSetDist( &speed, 0.0f, 0.5f );
        }
        else
        {
            switch ( goldVolume )
            {
            case 1:
                ccSetDist( &speed, 0.0f, 0.5f );
                break;
            case 2:
            default:
                actEscapeGold( -0.8f );
                break;
            case 3:
            case 4:
            {
                float lep;

                lep = goldParam[3] / 100.0f;
                if ( lep > 3.0f )
                {
                    lep = 3.0f;
                }
                lep -= 1.5f;
                crisisRate = 0.8f;
                actEscapeGold( lep );
                if ( !actCnt && !goldDisHold )
                {
                    goldDisHold = 1;
                }
                break;
            }
            }
        }
        break;
    case 8:
        ccSetDist( &speed, 0.0f, 0.5f );
        break;
    case 9:
        break;
    }
}

/*
================
ccEnemyG::actEscapeGold
================
*/
#ifdef NON_MATCHING // 00448b10 actEscapeGold__8ccEnemyGFf OPEN: 258 of 299 words, register/schedule: f21/f22 swapped between crisisRotate and crazyParam; case 1 loads targetDirc before PI (one word longer)
void ccEnemyG::actEscapeGold( float zoom )
{
    float crisisAccel;
    float crisisSpeed;
    float crazyParam;
    float crisisRotate;
    float crisisDirc;
    float lp;
    float lraise;

    switch ( goldParam[0] )
    {
    case 0:
        crisisDirc = ccPiLimit( PI + targetDirc );
        crisisDirc += ccRandF( 0.3f * PI * ( 1.0f - crisisRate ) );
        break;
    case 1:
        crisisDirc = ccPiLimit( PI + targetDirc );
        crisisDirc += ccRandF( PI * ( 1.0f - crisisRate ), 0.1f * PI * ( 1.0f - crisisRate ) );
        break;
    case 2:
    default:
        crisisDirc = ccPiLimit( PI + targetDirc );
        // lp is never added to the direction, as ccEnemy::actEscape adds it: only the branches remain in
        // the code
        if ( crisisRate < 0.3f )
        {
            lp = ccRandF( PI / 10 );
            if ( ( eneRand >> 1 ) & 1 )
            {
                lp *= -1.0f;
            }
        }
        else if ( crisisRate < 0.7f )
        {
            lp = PI / 10;
            if ( !( ( eneRand >> 1 ) & 1 ) )
            {
                lp *= -1.0f;
            }
        }
        else
        {
            lp = 0.0f;
        }
        break;
    }
    if ( ( actCnt & 3 ) == 2 )
    {
        goldDirc = crisisDirc;
    }
    switch ( goldParam[1] )
    {
    case 0:
        lp = ccRandF( 0.2f * ( 1.0f - crisisRate ) );
        crisisRotate = lp + 0.5f * lp;
        break;
    case 1:
    default:
        crazyParam = 0.1f + ccRandF( 0.1f );
        crisisRotate = crisisRate / 5.0f;
        if ( targetDist < 1200.0f )
        {
            crisisRotate -= crazyParam + ccRandF( crazyParam * crisisRate );
        }
        else
        {
            crisisRotate -= 0.1f * crazyParam + ccRandF( crazyParam * crisisRate );
        }
        break;
    }
    if ( mycon->hold )
    {
        crisisRotate *= 0.25f;
    }
    if ( ( actCnt & 3 ) == 1 )
    {
        goldRotate = crisisRotate;
    }
    switch ( goldVolume )
    {
    case 1:
        if ( zoom >= 0.0f )
        {
            crisisSpeed = maxSpd + zoom * ( maxSpd * crisisRate );
        }
        else
        {
            crisisSpeed = maxSpd + zoom * ( maxSpd * ( 1.1f - crisisRate ) );
        }
        break;
    default:
        lraise = 2.0f;
        lp = 10.0f * crisisRate * lraise;
        lp = lp * lp / 400.0f;
        crisisSpeed = maxSpd + zoom * ( maxSpd * lp );
        break;
    }
    goldSpeed = crisisSpeed;
    switch ( goldVolume )
    {
    case 1:
        crisisAccel = crisisRate / 10.0f;
        break;
    default:
        lraise = 2.0f;
        lp = 10.0f * crisisRate * lraise;
        crisisAccel = lp * lp / 400.0f;
        break;
    }
    goldAccel = crisisAccel;
    actMove( goldDirc, goldRotate, mdirc[2], 0.2f, goldSpeed, goldAccel, 1.0f );
}
#endif

/*
================
ccEnemyG::exclusive
================
*/
void ccEnemyG::exclusive()
{
    int lbr;
    float lsc;
    float spdper;
    float lpos[4];

    if ( wc )
    {
        wc->ctrl( this );
    }
    if ( dc )
    {
        dc->ctrl( this, 0 );
    }
    if ( goldFlag )
    {
        if ( anmNum == 7 )
        {
            spdper = speed / tParam->maxSpd;
            if ( spdper < 0.5f )
            {
                lbr = 5;
                lsc = 2.0f;
            }
            else if ( spdper < 0.8f )
            {
                lbr = 3;
                lsc = 3.0f;
            }
            else if ( spdper <= 1.0f )
            {
                if ( !( actCnt & 15 ) && !( ccRand() & 7 ) )
                {
                    ccSeOn3D( 161, pos );
                }
                lbr = 2;
                lsc = 4.0f;
            }
            else
            {
                if ( !( actCnt & 15 ) && !( ccRand() & 3 ) )
                {
                    switch ( ccRand() & 3 )
                    {
                    case 0:
                        ccSeOn3D( 161, pos );
                        break;
                    case 1:
                        ccSeOn3D( 160, pos );
                        break;
                    case 2:
                        ccSeOn3D( 60, pos );
                        break;
                    case 3:
                        ccSeOn3D( 177, pos );
                        break;
                    }
                }
                lbr = 1;
                lsc = 5.0f;
            }
            if ( !( actCnt % lbr ) )
            {
                sceVu0CopyVector( lpos, pos );
                ccTransPosFW2LW( lpos, lpos );
                ccEnemyEffDust( lpos, 1, lsc, 6, eneSmoke );
            }
        }
    }
}

/*
================
ccEnemyG::note
================
*/
void ccEnemyG::note( ccAnmNote *note )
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


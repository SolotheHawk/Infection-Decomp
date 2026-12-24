// enemyG.cpp -- TODO: one-line purpose

#include "source/enemyG.h"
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
#ifdef NON_MATCHING // 004467e0 action__8ccEnemyGFv
void ccEnemyG::action()
{
    // TODO
}
#endif

/*
================
ccEnemyG::moveEG
================
*/
#ifdef NON_MATCHING // 00446aa0 moveEG__8ccEnemyGFv
void ccEnemyG::moveEG()
{
    int ldirc;                               // a1
    int *ldircP;                             // a2
    // TODO
}
#endif

/*
================
ccEnemyG::moveEGG
================
*/
#ifdef NON_MATCHING // 00446d50 moveEGG__8ccEnemyGFv
void ccEnemyG::moveEGG()
{
    float dd;                                // sp+64
    float ls;                                // $f20
    int le;                                  // s0
    // TODO
}
#endif

/*
================
ccEnemyG::checkGold
================
*/
#ifdef NON_MATCHING // 00447200 checkGold__8ccEnemyGFv
void ccEnemyG::checkGold()
{
    // TODO
}
#endif

/*
================
ccEnemyG::setActGold
================
*/
#ifdef NON_MATCHING // 00447a60 setActGold__8ccEnemyGFi
void ccEnemyG::setActGold( int act )
{
    short actNumOld;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyG::thinkGold
================
*/
#ifdef NON_MATCHING // 00447b20 thinkGold__8ccEnemyGFv
void ccEnemyG::thinkGold()
{
    short dtime;                             // s0
    // TODO
}
#endif

/*
================
ccEnemyG::moveGold
================
*/
#ifdef NON_MATCHING // 00448520 moveGold__8ccEnemyGFv
void ccEnemyG::moveGold()
{
    float lep;                               // sp+48
    // float lep;                               // sp+48 (listed again: an inner block's local of the same name)
    // float lep;                               // sp+48 (listed again: an inner block's local of the same name)
    float lcr;                               // $f21
    float ldg;                               // sp+48
    // float lep;                               // $f20 (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
ccEnemyG::actEscapeGold
================
*/
#ifdef NON_MATCHING // 00448b10 actEscapeGold__8ccEnemyGFf
void ccEnemyG::actEscapeGold( float zoom )
{
    float crisisAccel;                       // sp+48
    float crisisSpeed;                       // sp+48
    float crazyParam;                        // $f22
    float crisisRotate;                      // $f21
    float crisisDirc;                        // $f21
    float lp;                                // sp+48
    float lraise;                            // sp+48
    // TODO
}
#endif

/*
================
ccEnemyG::exclusive
================
*/
#ifdef NON_MATCHING // 00448fc0 exclusive__8ccEnemyGFv
void ccEnemyG::exclusive()
{
    int lbr;                                 // a0
    float lsc;                               // $f20
    float spdper;                            // $f1
    float lpos[4];                           // sp+48
    // TODO
}
#endif

/*
================
ccEnemyG::note
================
*/
#ifdef NON_MATCHING // 00449240 note__8ccEnemyGFP9ccAnmNote
void ccEnemyG::note( ccAnmNote *note )
{
    // TODO
}
#endif


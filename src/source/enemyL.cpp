// enemyL.cpp -- the enemies of class ccEnemyL, the elg kinds with their lights and surface effects

#include "source/enemyL.h"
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

char elx1AnmTbl[11][30] =
{
    "ANM_elx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_elx1nut0",
    "ANM_elx1mov0",
    "ANM_elx1dmg0",
    "ANM_elx1dmg1",
    "ANM_elx1dwn0",
};

char ell1AnmTbl[11][30] =
{
    "ANM_ell1atc0",
    "ANM_ell1atc1",
    "",
    "",
    "ANM_ell1ski0",
    "",
    "ANM_ell1nut0",
    "ANM_ell1mov0",
    "ANM_ell1dmg0",
    "ANM_ell1dmg1",
    "ANM_ell1dwn0",
};

char elw1AnmTbl[11][30] =
{
    "ANM_elw1atc0",
    "ANM_elw1atc1",
    "ANM_elw1mag0",
    "ANM_elw1mag0",
    "ANM_elw1ski0",
    "",
    "ANM_elw1nut0",
    "ANM_elw1mov0",
    "ANM_elw1dmg0",
    "ANM_elw1dmg1",
    "ANM_elw1dwn0",
};

char elwaAnmTbl[11][30] =
{
    "ANM_elwaatc0",
    "ANM_elwaatc1",
    "ANM_elwamag0",
    "ANM_elwamag0",
    "ANM_elwaski0",
    "",
    "ANM_elwanut0",
    "ANM_elwamov0",
    "ANM_elwadmg0",
    "ANM_elwadmg1",
    "ANM_elwadwn0",
};

char eldfAnmTbl[11][30] =
{
    "ANM_eldfatc0",
    "",
    "ANM_eldfmag0",
    "ANM_eldfmag0",
    "ANM_eldfski0",
    "ANM_eldfski1",
    "ANM_eldfnut0",
    "ANM_eldfmov0",
    "ANM_eldfdmg0",
    "ANM_eldfdmg1",
    "ANM_eldfdwn0",
};

char eldaAnmTbl[11][30] =
{
    "ANM_eldaatc0",
    "",
    "ANM_eldamag0",
    "ANM_eldamag0",
    "ANM_eldaski0",
    "ANM_eldaski1",
    "ANM_eldanut0",
    "ANM_eldamov0",
    "ANM_eldadmg0",
    "ANM_eldadmg1",
    "ANM_eldadwn0",
};

char eldwAnmTbl[11][30] =
{
    "ANM_eldwatc0",
    "",
    "ANM_eldwmag0",
    "ANM_eldwmag0",
    "ANM_eldwski0",
    "ANM_eldwski1",
    "ANM_eldwnut0",
    "ANM_eldwmov0",
    "ANM_eldwdmg0",
    "ANM_eldwdmg1",
    "ANM_eldwdwn0",
};

char eldeAnmTbl[11][30] =
{
    "ANM_eldeatc0",
    "",
    "ANM_eldemag0",
    "ANM_eldemag0",
    "ANM_eldeski0",
    "ANM_eldeski1",
    "ANM_eldenut0",
    "ANM_eldemov0",
    "ANM_eldedmg0",
    "ANM_eldedmg1",
    "ANM_eldedwn0",
};

char eldlAnmTbl[11][30] =
{
    "ANM_eldlatc0",
    "",
    "ANM_eldlmag0",
    "ANM_eldlmag0",
    "ANM_eldlski0",
    "ANM_eldlski1",
    "ANM_eldlnut0",
    "ANM_eldlmov0",
    "ANM_eldldmg0",
    "ANM_eldldmg1",
    "ANM_eldldwn0",
};

char elddAnmTbl[11][30] =
{
    "ANM_elddatc0",
    "",
    "ANM_elddmag0",
    "ANM_elddmag0",
    "ANM_elddski0",
    "ANM_elddski1",
    "ANM_elddnut0",
    "ANM_elddmov0",
    "ANM_eldddmg0",
    "ANM_eldddmg1",
    "ANM_eldddwn0",
};

char eldzAnmTbl[11][30] =
{
    "ANM_eldzatc0",
    "",
    "ANM_eldzmag0",
    "ANM_eldzmag0",
    "ANM_eldzski0",
    "ANM_eldzski1",
    "ANM_eldznut0",
    "ANM_eldzmov0",
    "ANM_eldzdmg0",
    "ANM_eldzdmg1",
    "ANM_eldzdwn0",
};

char elgxAnmTbl[11][30] =
{
    "ANM_elgxatc0",
    "",
    "ANM_elgxmag0",
    "ANM_elgxmag0",
    "",
    "",
    "ANM_elgxnut0",
    "ANM_elgxnut0",
    "ANM_elgxdmg0",
    "ANM_elgxdmg1",
    "ANM_elgxdwn0",
};

char elg1AnmTbl[11][30] =
{
    "ANM_elg1atc0",
    "",
    "ANM_elg1mag0",
    "ANM_elg1mag0",
    "",
    "",
    "ANM_elg1nut0",
    "ANM_elg1nut0",
    "ANM_elg1dmg0",
    "ANM_elg1dmg0",
    "ANM_elg1dwn0",
};

char elgaAnmTbl[11][30] =
{
    "ANM_elgaatc0",
    "",
    "ANM_elgamag0",
    "ANM_elgamag0",
    "",
    "",
    "ANM_elganut0",
    "ANM_elganut0",
    "ANM_elgadmg0",
    "ANM_elgadmg0",
    "ANM_elgadwn0",
};

static ccEnemyWpInfo elx1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 6546, 0.5f, 0.0f, 0, 1, 1,
        {
            { 25.0f, 75.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo ell1WpInfo[] =
{
    {
        "", "OBJ_t0 l hand", 6546, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r hand", 6546, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 r toe0", 6546, 0.6f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_sword", 438, 0.6f, -1.0f, 2, 12, 4,
        {
            { 0.0f, -20.0f, 0.0f, 1.0f },
            { 0.0f, -50.0f, 0.0f, 1.0f },
            { 0.0f, -100.0f, 0.0f, 1.0f },
            { 0.0f, -165.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo elw1WpInfo[] =
{
    {
        "", "OBJ_t0 head", 146, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 80.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 tail2", 1630, 1.0f, -1.0f, 1, 12, 4,
        {
            { -100.0f, -50.0f, 0.0f, 1.0f },
            { -30.0f, 0.0f, 0.0f, 1.0f },
            { 50.0f, 0.0f, 0.0f, 1.0f },
            { 200.0f, -30.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 tail2", 350, 1.0f, -1.0f, 2, 12, 4,
        {
            { -100.0f, -50.0f, 0.0f, 1.0f },
            { -30.0f, 0.0f, 0.0f, 1.0f },
            { 50.0f, 0.0f, 0.0f, 1.0f },
            { 200.0f, -40.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 1554, 0.7f, 0.0f, 0, 1, 1,
        {
            { 10.0f, 13.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 1554, 0.7f, 0.0f, 0, 1, 1,
        {
            { 10.0f, 13.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eldfWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 110.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 30.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 30.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eldaWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 110.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 55.0f, 55.0f, 110.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 55.0f, 55.0f, -110.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eldwWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 110.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 38.0f, 50.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 38.0f, 50.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eldeWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 0.7f, 0.0f, 0, 1, 1,
        {
            { 30.0f, 100.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 50.0f, 42.0f, 30.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 50.0f, 42.0f, -30.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eldlWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 110.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 52.0f, 30.0f, 20.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 52.0f, 30.0f, -20.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo elddWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 20.0f, 50.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 25.0f, 25.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 40.0f, 25.0f, -25.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo eldzWpInfo[] =
{
    {
        "", "OBJ_t0 head", 402, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 60.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 15.0f, 25.0f, 30.0f, 1.0f },
        },
    },
    {
        "", "OBJ_t0 head", 7698, 0.7f, 0.0f, 0, 1, 1,
        {
            { 15.0f, 25.0f, -30.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo elgxWpInfo[] =
{
    {
        "", "OBJ_elgxbody", 8082, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo elg1WpInfo[] =
{
    {
        "", "OBJ_elg1ndl1", 6546, 1.0f, 0.0f, 0, 1, 1,
        {
            { 0.0f, -300.0f, -50.0f, 1.0f },
        },
    },
    {
        "", "OBJ_elg1lng1", 1554, 1.2f, 0.0f, 0, 1, 1,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyWpInfo elgaWpInfo[] =
{
    {
        "", "OBJ_elgacan1b", 8158, 2.0f, -1.0f, 3, 16, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, -100.0f, 0.0f, 1.0f },
            { 0.0f, -180.0f, 0.0f, 1.0f },
            { 0.0f, -200.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_elgacan2b", 8158, 2.0f, -1.0f, 3, 16, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, -100.0f, 0.0f, 1.0f },
            { 0.0f, -180.0f, 0.0f, 1.0f },
            { 0.0f, -200.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_elgacan3b", 8158, 2.0f, -1.0f, 3, 16, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, -100.0f, 0.0f, 1.0f },
            { 0.0f, -180.0f, 0.0f, 1.0f },
            { 0.0f, -200.0f, 0.0f, 1.0f },
        },
    },
    {
        "", "OBJ_elgacan4b", 8158, 2.0f, -1.0f, 3, 16, 4,
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, -100.0f, 0.0f, 1.0f },
            { 0.0f, -180.0f, 0.0f, 1.0f },
            { 0.0f, -200.0f, 0.0f, 1.0f },
        },
    },
};

static ccEnemyDustInfo elw1DustInfo[] =
{
    { 10, 8, 20, 4, 20, 29, 6.0f, 150.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 6, 8, 30, 0, 0, 30, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 0, 30, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo eld1DustInfo[] =
{
    { 10, 8, 30, 8, 45, 60, 6.0f, 150.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 4, 3, 20, 2, 206, 210, 3.0f, 0.0f, { -100.0f, -200.0f, 0.0f, 1.0f } },
    { 4, 3, 20, 2, 206, 210, 3.0f, 0.0f, { 100.0f, -200.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 0, 60, 3.0f, 0.0f, { -100.0f, -400.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 0, 60, 3.0f, 0.0f, { 180.0f, -50.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 60, 120, 3.0f, 0.0f, { 100.0f, -400.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 60, 120, 3.0f, 0.0f, { -180.0f, -50.0f, 0.0f, 1.0f } },
};

static ccEnemyBrParam elBrParam[] =
{
    {
        48, 122, 168, 1,
        { 40.0f, 0.0f, 0.0f, 1.2f },
        { -0.02f, 0.0f, 0.0f, 0.14f },
        { -0.15f, 0.0f, 0.0f, 0.1f },
    },
    {
        48, 60, 96, 1,
        { 30.0f, 0.0f, 0.0f, 1.2f },
        { -0.04f, 0.0f, 0.0f, 0.14f },
        { -0.04f, 0.0f, 0.0f, 0.02f },
    },
    {
        48, 29, 59, 1,
        { 30.0f, 0.0f, 0.0f, 1.2f },
        { -0.01f, 0.0f, 0.0f, 0.14f },
        { -0.25f, 0.0f, 0.0f, 0.1f },
    },
};

static ccEnemyBrInfo elBrInfo[] =
{
    { 0, 207, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elw1fire" },
    { 0, 209, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elw1firec1" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafire" },
    { 0, 205, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafirec1" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafire" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafire" },
    { 0, 44, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 205, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 207, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 209, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 206, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 208, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
};

// the SDK's GS ALPHA register value (libgraph)
#define SCE_GS_SET_ALPHA( a, b, c, d, fix ) \
    ( (unsigned long)( a ) | ( (unsigned long)( b ) << 2 ) | ( (unsigned long)( c ) << 4 ) \
        | ( (unsigned long)( d ) << 6 ) | ( (unsigned long)( fix ) << 32 ) )

// invented name: sets the blend type of an object's model, if it has one
static inline void ccSetObjBlendType( ccObj *obj, int type )
{
    if ( obj->model )
    {
        obj->model->SetBlendType( type );
    }
}

// the skills an elg of types 1 to 3 draws from
static int elgSkillTbl[3][8] =
{
    { 196, 200, 204, 208, 260, 264, 268, 272 },
    { 244, 248, 252, 256, 212, 216, 220, 224 },
    { 228, 232, 236, 240, 276, 280, 284, 288 },
};

// invented name: a copy of the mmat's texture coordinates in a new block
static inline ccModelDmaST *ccDupSTData( ccMmat *mmat )
{
    int size;
    int num;
    ccModelDmaST *src;
    ccModelDmaST *p;

    num = mmat->vertexNum;
    src = mmat->stData;
    size = num * 4;

    p = (ccModelDmaST *)ccMalloc( size );
    if ( p )
    {
        memcpy( p, src, size );
    }
    return p;
}

/*
================
ccEntryEnemyL
================
*/
ccChar *ccEntryEnemyL( ccEntry *ent )
{
    ccEnemy *ew;

    ew = new ccEnemyL( ent );
    return ew;
}

/*
================
ccDestEnemyL
================
*/
static void ccDestEnemyL( ccEntryObj *obj )
{
    ccEnemyL *gw;
    ccEnemyWeaponCtrl *wc;
    ccEnemyDustCtrl *dc;
    ccEnemyBreath *br;
    int i;

    gw = (ccEnemyL *)obj;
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
    br = gw->br;
    if ( br )
    {
        delete br;
    }
    if ( gw->stBuf0 )
    {
        delete gw->stBuf0;
    }
    gw->delLight();
    for ( i = 0; i < 2; i++ )
    {
        if ( gw->lgt[i] )
        {
            delete gw->lgt[i];
        }
    }
}

/*
================
ccEnemyL::ccEnemyL
================
*/
ccEnemyL::ccEnemyL( ccEntry *ent )
{
    int i;
    int lid;
    ccEnemyBrInfo *bi;

    initEnemy( ent );
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch ( eneId )
    {
    case 193:
        eneType = 0;
        break;
    case 194:
    case 195:
    case 196:
        eneType = 1;
        break;
    case 197:
    case 198:
    case 199:
    case 200:
    case 201:
    case 202:
        eneType = 2;
        break;
    case 203:
    case 204:
    case 205:
    case 206:
        eneType = 3;
        switch ( eneId )
        {
        case 203:
            elgType = 0;
            break;
        case 204:
            elgType = 1;
            break;
        case 205:
            elgType = 2;
            break;
        case 206:
            elgType = 3;
            break;
        }
        break;
    case 207:
    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
    case 213:
    case 214:
    case 215:
    case 216:
    case 217:
        eneType = 4;
        break;
    }
    wc = 0;
    switch ( eneType )
    {
    case 0:
        wc = new ccEnemyWeaponCtrl( 1, elx1WpInfo, this );
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl( 4, ell1WpInfo, this );
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl( 5, elw1WpInfo, this );
        break;
    case 3:
        switch ( elgType )
        {
        case 0:
            wc = new ccEnemyWeaponCtrl( 1, elgxWpInfo, this );
            break;
        case 1:
        case 2:
            wc = new ccEnemyWeaponCtrl( 2, elg1WpInfo, this );
            break;
        case 3:
            wc = new ccEnemyWeaponCtrl( 4, elgaWpInfo, this );
            break;
        }
        break;
    case 4:
        switch ( eneId )
        {
        case 207:
        case 213:
        case 215:
        case 216:
        case 217:
            wc = new ccEnemyWeaponCtrl( 3, eldfWpInfo, this );
            break;
        case 208:
            wc = new ccEnemyWeaponCtrl( 3, eldaWpInfo, this );
            break;
        case 209:
            wc = new ccEnemyWeaponCtrl( 3, eldwWpInfo, this );
            break;
        case 210:
            wc = new ccEnemyWeaponCtrl( 3, eldeWpInfo, this );
            break;
        case 211:
            wc = new ccEnemyWeaponCtrl( 3, eldlWpInfo, this );
            break;
        case 212:
            wc = new ccEnemyWeaponCtrl( 3, elddWpInfo, this );
            break;
        case 214:
            wc = new ccEnemyWeaponCtrl( 3, eldzWpInfo, this );
            break;
        }
        break;
    }
    dc = 0;
    switch ( eneType )
    {
    case 2:
        dc = new ccEnemyDustCtrl( 3, elw1DustInfo, this );
        break;
    case 4:
        dc = new ccEnemyDustCtrl( 7, eld1DustInfo, this );
        break;
    }
    br = 0;
    switch ( eneType )
    {
    case 2:
    case 4:
        br = new ccEnemyBreath;
        if ( br )
        {
            switch ( eneType )
            {
            case 2:
                lid = eneId - 197;
                break;
            case 4:
                lid = eneId - 201;
                break;
            }
            bi = &elBrInfo[lid];
            bi->objp = (ccObj *)clump->GetObj( bi->objName );
            bi->ccsc = ccsc;
            br->initBreath( bi );
        }
        break;
    }
    bobj0 = bobj1 = 0;
    stBuf0 = 0;
    surfaceDeg = 0;
    attackType = 0;
    damageDeg = damageNum = damageCnt = damageBlink = 0;
    springCnt = springDec = springZoom = 0.0f;
    scale[0] = scale[1] = scale[2] = scale[3] = 1.0f;
    scaleDeg[0] = ccRandS();
    scaleDeg[1] = ccRandS();
    scaleDeg[2] = ccRandS();
    scaleDeg[3] = ccRandS();
    scaleOfs = 0.0f;
    for ( i = 0; i < 2; i++ )
    {
        lgt[i] = 0;
    }
    lgtFlag = 0;
    lgtDeg = 0;
    if ( eneType == 3 )
    {
        initELG();
    }
    destFunc = ccDestEnemyL;
}

/*
================
ccEnemyL::think
================
*/
void ccEnemyL::think()
{
    defaultThink();
}

/*
================
ccEnemyL::action
================
*/
void ccEnemyL::action()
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
    case 4:
    case 2:
        moveEL2();
        break;
    case 0:
    case 1:
    default:
        moveEL();
        break;
    case 3:
        moveELG();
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
    if ( eneType == 3 )
    {
        dispSW = 0;
    }
}

/*
================
ccEnemyL::moveEL
================
*/
void ccEnemyL::moveEL()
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
        actFollow( targetDirc, 0.02f, 0.5f * maxSpd, 0.03f, 1.0f );
        ccSetRad( &dirc[2], mdirc[2], 0.05f );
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
        actFollow( baseDirc, 0.03f, 0.6f * maxSpd, 0.3f, 1.0f );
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
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
        }
        break;
    case 7:
        ccSetDist( &speed, 0.0f, 0.5f );
        break;
    case 8:
        break;
    case 9:
        break;
    }
}

/*
================
ccEnemyL::moveEL2
================
*/
void ccEnemyL::moveEL2()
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
            ccSetRadDisperse( &targetDirc, PI / 4 );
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
        actEscape( 1, 0.3f );
        break;
    case 4:
        actFollow( baseDirc, 0.01f, 0.5f * maxSpd, 0.06f, 0.0f );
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
        switch ( atkNum )
        {
        case 4:
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
            break;
        case 5:
        default:
            actFollow( targetDirc, 0.08f, 0.0f, 0.3f, 0.0f );
            break;
        }
        break;
    case 7:
        ccSetDist( &speed, 0.0f, 0.5f );
        break;
    case 8:
        break;
    case 9:
        break;
    }
}

/*
================
ccEnemyL::exclusive
================
*/
void ccEnemyL::exclusive()
{
    if ( eneType == 3 )
    {
        dispELG();
    }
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
    case 2:
        exclELW();
        break;
    case 4:
        exclELD();
        break;
    case 3:
        exclELG();
        break;
    }
}

/*
================
ccEnemyL::exclELW
================
*/
void ccEnemyL::exclELW()
{
    ccEnemyBrParam *bp;

    if ( dispSW )
    {
        if ( br )
        {
            br->ctrlBreath();
            if ( targetFlag && actNum == 6 && atkNum == 4 )
            {
                bp = &elBrParam[2];
                br->setBreath( bp, this );
            }
        }
    }
}

/*
================
ccEnemyL::exclELD
================
*/
void ccEnemyL::exclELD()
{
    ccEnemyBrParam *bp;

    if ( dispSW )
    {
        if ( actNum == 6 && atkNum == 4 )
        {
            if ( actCnt < 190 )
            {
                ccSetDist( &yoffs, 300.0f, 0.04f );
            }
            else
            {
                ccSetDist( &yoffs, 0.0f, 0.1f );
            }
        }
        else
        {
            ccSetDist( &yoffs, 0.0f, 0.1f );
        }
        if ( br )
        {
            br->ctrlBreath();
            if ( targetFlag && actNum == 6 && ( atkNum == 4 || atkNum == 5 ) )
            {
                switch ( atkNum )
                {
                case 4:
                    bp = &elBrParam[0];
                    break;
                case 5:
                    bp = &elBrParam[1];
                    break;
                }
                br->setBreath( bp, this );
            }
        }
    }
}

/*
================
ccEnemyL::animScale
================
*/
void ccEnemyL::animScale()
{
    float lzm;
    float lcv;
    float scale0[4];
    float scale1[4];

    scale0[0] = scale0[1] = scale0[2] = scale0[3] = 1.0f;
    sceVu0CopyVector( scale1, scale0 );
    lzm = 0.12f;
    scaleDeg[0] += 1092;
    lcv = lzm * ( ( 1.0 + cos( DEG2RAD( scaleDeg[0] ) ) ) / 2.0 );
    scale0[0] = 1.0f + lcv;
    scaleDeg[1] += 1092;
    lcv = lzm * ( ( 1.0 + sin( DEG2RAD( scaleDeg[1] ) ) ) / 2.0 );
    scale0[1] = 1.0f + lcv;
    scaleDeg[2] += 728;
    lcv = lzm * ( ( 1.0 - sin( DEG2RAD( scaleDeg[2] ) ) ) / 2.0 );
    scale0[2] = 1.0f + lcv;
    scaleOfs = lcv;
    switch ( actNum )
    {
    case 6:
        switch ( atkNum )
        {
        case 0:
        case 1:
            if ( !actCnt )
            {
                springCnt = 6.0f;
                springZoom = 0.1f / springCnt;
                springDec = springCnt / 30.0f;
            }
            break;
        case 2:
        case 3:
            if ( !actCnt )
            {
                springCnt = 12.0f;
                springZoom = 0.15f / springCnt;
                springDec = springCnt / 120.0f;
            }
            break;
        }
        break;
    case 7:
        if ( !actCnt )
        {
            springCnt = 12.0f;
            springZoom = 0.1f / springCnt;
            springDec = springCnt / 40.0f;
        }
        break;
    }
    if ( springCnt < 0.01f )
    {
        springCnt = 0.0f;
    }
    if ( springCnt )
    {
        springCnt -= springDec;
        scale1[0] = 1.0f + springZoom * springCnt * sinf( PI / 2 + PI * 2 * springCnt );
        scale1[1] = 1.0f + springZoom * springCnt * cosf( PI / 2 + PI * 2 * springCnt );
        scale1[2] = 1.0f + springZoom * springCnt * sinf( PI * 2 * springCnt );
    }
    scale[0] = scale0[0] * scale1[0];
    scale[1] = scale0[1] * scale1[1];
    scale[2] = scale0[2] * scale1[2];
}

/*
================
ccEnemyL::animColor
================
*/
void ccEnemyL::animColor()
{
    int lfix;
    unsigned long *llp;
    unsigned int *lip;
    float lf;             // recorded in the debug info (sp+64); nothing in the bytes reads it
    ccModel *lmod;

    lmod = bobj0->model;
    lip = (unsigned int *)&lmod->dupFlag;
    llp = (unsigned long *)( lip + 1 );
    switch ( actNum )
    {
    default:
        if ( lmod )
        {
            lmod->SetBlendType( 3 );
        }
        ccSetObjBlendType( bobj1, 3 );
        break;
    case 8:
    case 9:
        ccSetObjBlendType( bobj0, 1 );
        ccSetObjBlendType( bobj1, 1 );
        break;
    case 6:
        if ( !actCnt )
        {
            attackType = ccRand() & 3;
        }
        switch ( attackType )
        {
        case 0:
            ccSetObjBlendType( bobj1, 1 );
            break;
        case 1:
            ccSetObjBlendType( bobj1, 3 );
            break;
        case 2:
            ccSetObjBlendType( bobj1, 2 );
            break;
        case 3:
            *llp = SCE_GS_SET_ALPHA( 1, 0, 2, 1, 64 );
            break;
        }
        break;
    case 7:
        if ( !actCnt )
        {
            damageDeg = 0;
            damageNum = 0;
            damageCnt = 0;
        }
        else
        {
            damageDeg += 1092;
            damageCnt++;
            switch ( damageNum )
            {
            case 0:
                if ( damageDeg > 0x3fff )
                {
                    damageNum++;
                    damageCnt = 0;
                }
                break;
            case 1:
                if ( damageDeg > 0x7fff )
                {
                    damageNum++;
                    damageCnt = 0;
                }
                break;
            case 2:
                if ( damageDeg > 0xbfff )
                {
                    damageNum++;
                    damageCnt = 0;
                }
                break;
            case 3:
                break;
            }
        }
        switch ( damageNum )
        {
        case 0:
            if ( !damageCnt )
            {
                damageBlink = ccRand() % 3 + 6;
            }
            if ( damageCnt % damageBlink < damageBlink / 2 )
            {
                lfix = 96.0f + 32.0f * sinf( DEG2RAD( damageDeg ) );
                *llp = SCE_GS_SET_ALPHA( 1, 2, 2, 1, lfix );
            }
            else
            {
                lfix = 128.0f * ( 1.0f + cosf( DEG2RAD( damageDeg ) ) );
                *llp = SCE_GS_SET_ALPHA( 1, 0, 2, 1, lfix );
            }
            break;
        case 1:
            if ( !damageCnt )
            {
                damageBlink = ccRand() % 3 + 6;
            }
            if ( damageCnt % damageBlink < damageBlink / 2 )
            {
                lfix = 64.0f + 64.0f * cosf( DEG2RAD( damageDeg ) );
                *llp = SCE_GS_SET_ALPHA( 1, 2, 2, 1, lfix );
            }
            else
            {
                lfix = 128.0f * ( 1.0f + cosf( DEG2RAD( damageDeg ) ) );
                *llp = SCE_GS_SET_ALPHA( 1, 0, 2, 1, lfix );
            }
            break;
        case 2:
            if ( !damageCnt )
            {
                damageBlink = ccRand() % 3 + 6;
            }
            if ( damageCnt % damageBlink < damageBlink / 2 )
            {
                lfix = 48.0f + 16.0f * sinf( DEG2RAD( damageDeg ) );
                *llp = SCE_GS_SET_ALPHA( 0, 2, 2, 1, lfix );
            }
            else
            {
                lfix = 96.0f + 48.0f * sinf( DEG2RAD( damageDeg ) );
                *llp = SCE_GS_SET_ALPHA( 1, 0, 2, 1, lfix );
            }
            break;
        case 3:
            if ( !damageCnt )
            {
                damageBlink = ccRand() % 3 + 6;
            }
            if ( damageCnt % damageBlink < damageBlink / 2 )
            {
                lfix = 96.0f + 64.0f * sinf( DEG2RAD( damageDeg ) );
                *llp = SCE_GS_SET_ALPHA( 0, 2, 2, 1, lfix );
            }
            else
            {
                lfix = 96.0f + 48.0f * sinf( DEG2RAD( damageDeg ) );
                *llp = SCE_GS_SET_ALPHA( 1, 0, 2, 1, lfix );
            }
            break;
        }
        break;
    }
}

/*
================
ccEnemyL::animTexture
================
*/
void ccEnemyL::animTexture()
{
    ccModel *lmod;
    ccMmat *lmat;
    ccMaterial *lm;
    int lvnum;
    ccModelDmaST *stData;
    float lf;
    unsigned short ls;
    int i;
    short lt;
    float lfs;
    float lft;

    lmod = bobj0->model;
    lmat = lmod->mmat;
    lm = lmat->material;
    surfaceDeg += 512;
    lf = lm->u;
    lf += 16.0f + 16.0f * ( 1.0f + sinf( DEG2RAD( surfaceDeg ) ) );
    lm->u = lf;
    lm->u &= 0xfff;
    lvnum = lmat->vertexNum;
    stData = lmat->stData;
    for ( i = 0; i < lvnum; i++ )
    {
        ls = stBuf0[i].s;
        lt = stBuf0[i].t;
        lfs = PI * 2 * ( ( 256.0f - ls ) / 128.0f );
        lfs = sinf( lfs );
        lft = PI * ( ( 256.0f - lt ) / 128.0f );
        lft = sinf( lft );
        lf = 8.0f * lfs * lft * ( 1.2f * sinf( DEG2RAD( surfaceDeg ) ) );
        lf *= ls;
        if ( lf >= 255.0f )
        {
            lf -= 255.0f;
        }
        if ( lf < 0.0f )
        {
            lf += 255.0f;
        }
        stData[i].s = lf;
    }
    switch ( actNum )
    {
    case 6:
            lmod = bobj1->model;
            lmat = lmod->mmat;
            lvnum = lmat->vertexNum;
            stData = lmat->stData;
            for ( i = 0; i < lvnum; i++ )
            {
                ls = stData[i].s;
            lf = 1.3f * ls;
                if ( lf > 255.0f )
                {
                    lf -= 128.0f;
                }
                stData[i].s = lf;
            }
        break;
    }
}

/*
================
ccEnemyL::setLight
================
*/
void ccEnemyL::setLight()
{
    int i;
    float lvec[4];
    float lpos[4];
    float lmat[4][4];

    lgtDeg += ( ccRandS() & 0x7f ) + 1110;
    for ( i = 0; i < 2; i++ )
    {
        sceVu0CopyVector( lvec, dirc );
        sceVu0UnitMatrix( lmat );
        sceVu0RotMatrix( lmat, lmat, lvec );
        ccVu0ClearVector( lvec );
        switch ( i )
        {
        case 0:
            lvec[0] = 180.0f;
            break;
        case 1:
            lvec[0] = -180.0f;
            break;
        }
        sceVu0ApplyMatrix( lvec, lmat, lvec );
        sceVu0CopyVector( lpos, bobj0->lwMatrix[3] );
        lpos[0] += ccRandF( 30.0f, 10.0f );
        lpos[1] += ccRandF( 30.0f, 10.0f );
        lpos[2] += ccRandF( 10.0f, 5.0f );
        ccTransPosFW2LW( lpos, lpos );
        sceVu0AddVector( lpos, lpos, lvec );
        lpos[3] = 1.0f;
        lgt[i]->SetTransMatrix( lpos );
        lgt[i]->intensity = 0.5f * ( 1.0f + sinf( DEG2RAD( lgtDeg ) ) );
        lgt[i]->SetFarDownEnd( 1000.0f + 1000.0f * ( 1.0f + sinf( DEG2RAD( lgtDeg ) ) ) );
        ccAddLight( lgt[i] );
    }
    lgtFlag = 1;
}

/*
================
ccEnemyL::delLight
================
*/
void ccEnemyL::delLight()
{
    int i;

    if ( lgtFlag )
    {
        for ( i = 0; i < 2; i++ )
        {
            if ( lgt[i] )
            {
                cc3d->lightGrp.DelGrp( lgt[i] );
            }
        }
        lgtFlag = 0;
    }
}

/*
================
ccEnemyL::setExtendSkill
================
*/
void ccEnemyL::setExtendSkill()
{
    ccEnemySkill *lst;
    ccSkillParam *lspp;
    int lsid;
    int i;

    if ( actNum != 6 )
    {
        for ( i = 0; i < skillNum; i++ )
        {
            lst = &skillList[i];
            switch ( lst->atkId )
            {
            case 2:
            case 3:
                switch ( elgType )
                {
                case 0:
                    lsid = ccRand() % 304;
                    if ( lsid < 0 )
                    {
                        lsid = -lsid;
                    }
                    if ( lsid < 150 )
                    {
                        lsid += 150;
                    }
                    if ( lsid > 294 )
                    {
                        lsid -= 9;
                    }
                    if ( lsid == 152 || lsid == 155 || ( lsid >= 163 && lsid < 193 && lsid != 177 ) )
                    {
                        lsid = ccRand() % 102;
                        if ( lsid < 0 )
                        {
                            lsid = -lsid;
                        }
                        lsid += 193;
                    }
                    lspp = ccGetSkillParam( lsid );
                    if ( lsid >= 193 && lspp->level == 1 )
                    {
                        lsid++;
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    lsid = ccRand() % 8;
                    if ( lsid < 0 )
                    {
                        lsid = -lsid;
                    }
                    lsid = elgSkillTbl[elgType - 1][lsid];
                    lspp = ccGetSkillParam( lsid );
                    break;
                }
                lst->skiId = lsid;
                lst->skiParam = lspp;
                setSkillRate();
                break;
            }
        }
        SP = 999;
    }
}

/*
================
ccEnemyL::initELG
================
*/
void ccEnemyL::initELG()
{
    ccMaterialChunk *mater;
    ccClutChunk *clut;
    int i;
    int m0;
    int m1;

    switch ( elgType )
    {
    case 0:
        break;
    case 1:
    case 2:
        bobj0 = (ccObj *)anm->GetSubst( "OBJ_elg1body" );
        bobj1 = (ccObj *)anm->GetSubst( "OBJ_elg1body2" );
        clump->Duplicate( 0x2008 );
        stBuf0 = ccDupSTData( bobj0->model->mmat );
        if ( elgType == 2 )
        {
            mater = (ccMaterialChunk *)ccsc->GetChunk( "MAT_clut2" );
            clut = (ccClutChunk *)ccsc->GetChunk( "CLT_elg1bodyc1" );
            clump->ChangeClut( clut, mater );
        }
        break;
    case 3:
        break;
    }
    switch ( elgType )
    {
    case 1:
    case 2:
        if ( eneType == 3 )
        {
            for ( i = 0; i < 2; i++ )
            {
                lgt[i] = new ccOmniLight;
            }
            switch ( elgType )
            {
            default:
            case 1:
                m1 = 0x80e0ff;
                break;
            case 2:
                m1 = 0xff4040;
                break;
            }
            for ( i = 0; i < 2; i++ )
            {
                lgt[i]->farDownStart = 0.0f;
                lgt[i]->SetFarDownEnd( 1500.0f );
                lgt[i]->SetColor( m1, 1.0f );
            }
        }
        break;
    }
    m0 = sParam->mag0;
    m1 = sParam->mag1;
    sParam->mag0 = 1;
    sParam->mag1 = 1;
    initSkillList();
    sParam->mag0 = m0;
    sParam->mag1 = m1;
    maxSP = 999;
}

/*
================
ccEnemyL::moveELG
================
*/
void ccEnemyL::moveELG()
{
    switch ( actNum )
    {
    case 0:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.02f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 2:
        if ( !( actCnt & 15 ) )
        {
            ccSetRadDisperse( &targetDirc, PI / 4 );
        }
        actFollow( targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f );
        break;
    case 3:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.02f, maxSpd, 0.02f, 1.5f );
        }
        break;
    case 1:
        actEscape( 1, 0.3f );
        break;
    case 4:
        actFollow( baseDirc, 0.02f, 0.5f * maxSpd, 0.06f, 0.0f );
        break;
    case 5:
        if ( targetFlag )
        {
            actFollow( targetDirc, 0.02f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            ccSetDist( &speed, 0.0f, 0.3f );
        }
        break;
    case 6:
        actFollow( targetDirc, 0.04f, 0.0f, 0.3f, 0.0f );
        break;
    case 7:
        ccSetDist( &speed, 0.0f, 0.5f );
        break;
    case 8:
        break;
    case 9:
        break;
    }
}

/*
================
ccEnemyL::dispELG
================
*/
void ccEnemyL::dispELG()
{
    if ( plDist > 7000.0f )
    {
        dispSW = 0;
    }
    else
    {
        dispSW = 1;
        switch ( elgType )
        {
        case 0:
            anm->SetMatrix_PosRotZYX( pos, dirc );
            Draw();
            break;
        case 1:
        case 2:
            SetScaleMatrix();
            Draw();
            break;
        case 3:
            anm->SetMatrix_PosRotZYX( pos, dirc );
            Draw();
            break;
        }
    }
}

/*
================
ccEnemyL::exclELG
================
*/
void ccEnemyL::exclELG()
{
    if ( dispSW )
    {
        setExtendSkill();
        switch ( elgType )
        {
        case 0:
            break;
        case 1:
        case 2:
            setLight();
            animScale();
            animColor();
            animTexture();
            break;
        case 3:
            break;
        }
    }
}

/*
================
ccEnemyL::note
================
*/
void ccEnemyL::note( ccAnmNote *note )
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


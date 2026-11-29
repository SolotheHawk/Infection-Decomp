// gmfood.cpp -- ccGimFood: the food gimmick, its entry, rolling and removal

#include "source/gmfood.h"
#include <math.h>

#include "source/calc.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/libhit.h"

// each food's motion, indexed by foodId
static char foodAnimTbl[16][1][30] =
{
    { "ANM_xgfood00a" },
    { "ANM_xgfood01a" },
    { "ANM_xgfood02a" },
    { "ANM_xgfood03a" },
    { "ANM_xgfood04a" },
    { "ANM_xgfood05a" },
    { "ANM_xgfood06a" },
    { "ANM_xgfood07a" },
    { "ANM_xgfood08a" },
    { "ANM_xgfood09a" },
    { "ANM_xgfood0aa" },
    { "ANM_xgfood0ba" },
    { "ANM_xgfood0ca" },
    { "ANM_xgfood0da" },
    { "ANM_xgfood0ea" },
    { "ANM_xgfood0fa" },
};

/*
================
ccEntryGimFood
================
*/
ccChar *ccEntryGimFood( ccEntry *ent )
{
    ccGimFood *gw;

    gw = new ccGimFood( ent );
    return gw;
}

/*
================
ccDestGimFood
================
*/
static void ccDestGimFood( ccEntryObj *obj )
{
    ccGimFood *gw;

    // retail's body is empty but records gw: a leftover of removed code
    gw = (ccGimFood *)obj;
}

/*
================
ccGimFood::ccGimFood
================
*/
#ifdef NON_MATCHING // 00458280 __ct__9ccGimFoodFP7ccEntry MATCH-PENDING: byte-exact through ccVu0ClearVector (R18: inline asm, awaiting a user ruling)
ccGimFood::ccGimFood( ccEntry *ent )
{
    ccEntryParam *lep;
    float lposp[4];
    ccCharBaseParam *bParam;
    ccStream *lccsc;
    ccClump *lclump;
    ccAnm *lanm;

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    ccTransPosW2P( lposp, lep->pos );
    sceVu0CopyVector( posP, lposp );
    sceVu0CopyVector( dirc, lep->dirc );
    gimId = lep->id;
    foodId = gimId - 22;
    SetBaseParam( ccGetGimmickParam( gimId ) );
    actNum = 0;
    scale[0] = scale[1] = scale[2] = scale[3] = 1.0f;
    deg[0] = 0;
    deg[1] = 0;
    deg[2] = 0;
    initDirc = dirc[2];
    springCnt = springDec = springZoom = 0.0f;
    rollCnt = rollStab = rollDump = 0;
    ccVu0ClearVector( roll );
    perceive = 0;
    bParam = base;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2;
    bodyHit.type = bParam->type;
    bodyHit.SetHitSW( 1 );
    lccsc = ent->ccsc;
    ccsc = lccsc;
    lclump = new ccClump( (ccClumpChunk *)lccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    clump = lclump;
    lanm = anm = new ccAnm;
    lanm->ApplyClump( lclump, lccsc );
    lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunkAdrsF( foodAnimTbl[foodId][0], 0 ), 0 );
    destFunc = ccDestGimFood;
}
#endif

/*
================
ccGimFood::actRolling
================
*/
void ccGimFood::actRolling()
{
    int yrollEnd;

    yrollEnd = 0;
    if ( fabs( roll[1] ) < 0.01f )
    {
        roll[1] = ccGetDircChgF( dirc[1], 0.0f, rollStab );
        if ( fabs( roll[1] ) < 0.01f )
        {
            yrollEnd = 1;
        }
    }
    else
    {
        dirc[1] += roll[1];
        if ( dirc[1] > PI )
        {
            dirc[1] -= 2.0f * PI;
        }
        if ( dirc[1] < -PI )
        {
            dirc[1] += 2.0f * PI;
        }
        ccSetDirc( &roll[1], 0.0f, rollDump );
    }
    if ( yrollEnd )
    {
        roll[1] = 0.0f;
        roll[0] = 0.0f;
        dirc[1] = 0.0f;
        dirc[0] = 0.0f;
        rollCnt = 0;
    }
}

/*
================
ccGimFood::main
================
*/
#ifdef NON_MATCHING // 00458710 main__9ccGimFoodFv
unsigned char ccGimFood::main()
{
    float lcv;                               // sp+32
    int rol_ldf;                             // a0
    int rol_lsf;                             // v0
    float rol_disp;                          // sp+32
    int spr_loop;                            // v0
    int spr_time;                            // v0
    float spr_zoom;                          // sp+32
    // TODO
}
#endif


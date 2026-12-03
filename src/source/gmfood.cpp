// gmfood.cpp -- ccGimFood: the food gimmick, its entry, rolling and removal

#include "source/gmfood.h"
#include <math.h>

#include "source/calc.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/effect.h"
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
unsigned char ccGimFood::main()
{
    float spr_zoom;
    int spr_time;
    int spr_loop;
    float rol_disp;
    int rol_lsf;
    int rol_ldf;
    float lcv;

    if ( freezeFlag )
    {
        return 0;
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    if ( plDist > 1000.0f )
    {
        ccSetDirc( &dirc[2], initDirc, 128 );
        ccSetDirc( &dirc[2], DEG2RAD( RAD2DEG( plDirc ) + 0x8000 ), 128 );
        perceive = 0;
    }
    else
    {
        if ( !perceive )
        {
            rollCnt = 0;
            springCnt = 0.0f;
            ccVoicePgFood( foodId );
        }
        ccSetDirc( &dirc[2], plDirc, 128 );
        perceive = 1;
    }
    if ( springCnt )
    {
        if ( springCnt < 0.01f )
        {
            springCnt = 0.0f;
        }
        else
        {
            springCnt -= springDec;
            scale[2] = 1.0f + springZoom * ( springCnt
                                             * sinf( 2.0f * PI * springCnt ) );
        }
    }
    else
    {
        switch ( perceive )
        {
        case 0:
            if ( !( ccRand() & 3 ) )
            {
                spr_loop = ccRand() & 3;
                springCnt = spr_loop;
                spr_zoom = 0.2f;
                springZoom = spr_zoom / springCnt;
                spr_time = 90;
                springDec = springCnt / spr_time;
            }
            break;
        case 1:
            if ( actNum != 2 )
            {
                ccSeOn3D( 0xa4, pos );
            }
            spr_loop = ccRand() & 7;
            springCnt = spr_loop;
            spr_zoom = 0.3f;
            springZoom = spr_zoom / springCnt;
            spr_time = 30;
            springDec = springCnt / spr_time;
            break;
        }
    }
    if ( rollCnt )
    {
        actRolling();
    }
    else
    {
        switch ( perceive )
        {
        case 0:
            if ( !( ccRand() & 3 ) )
            {
                rol_disp = PI / 4.0f;
                rol_lsf = 128;
                rol_ldf = 256;
                rollStab = rol_lsf;
                rollDump = rol_ldf;
                rollCnt = 1;
                roll[0] = ccGetDircChgF( dirc[0], ccRandF( rol_disp ), rollDump );
                roll[1] = ccGetDircChgF( dirc[1], ccRandF( rol_disp ), rollDump );
            }
            break;
        case 1:
            rol_disp = PI / 4.0f;
            rol_lsf = 48;
            rol_ldf = 76;
            rollStab = rol_lsf;
            rollDump = rol_ldf;
            rollCnt = 1;
            roll[0] = ccGetDircChgF( dirc[0], ccRandF( rol_disp ), rollDump );
            roll[1] = ccGetDircChgF( dirc[1], ccRandF( rol_disp ), rollDump );
            break;
        }
    }
    switch ( actNum )
    {
    case 0:
        switch ( actCnt++ )
        {
        case 0:
            deg[0] = ccRandS();
            break;
        }
        if ( affectFlag )
        {
            affectFlag = 0;
            switch ( affectType )
            {
            case 11:
                actNum = 1;
                actCnt = 0;
                break;
            }
        }
        break;
    case 1:
        switch ( actCnt++ )
        {
        case 0:
            deleteCmnd( 1 );
            ccSeOn3DNote( 0xb3, pos, 70 );
            break;
        case 20:
            actNum = 2;
            actCnt = 0;
            break;
        }
        break;
    case 2:
        switch ( actCnt++ )
        {
        case 0:
            effOpenBox( pos );
            ccSeOn3D( 0x4d, pos );
            fadeFlag = 2;
            fadeCnt = 30;
            deg[2] = 0;
            deg[3] = 0;
        default:
            rollCnt = 0;
            springCnt = 0.0f;
            deg[2] += 0x2345;
            lcv = sinf( DEG2RAD( deg[2] ) );
            if ( lcv < 0.0f )
            {
                lcv *= -1.0f;
            }
            scale[2] = 0.5f + 0.02f * actCnt + lcv * ( 0.01f * actCnt );
            break;
        case 30:
            return 1;
        }
        break;
    }
    if ( dispSW )
    {
        dispSW = ccCheckCameraDeg( pos, 0x3000 ) != 0;
        if ( dispSW )
        {
            anmFlag = anm->AnimateForward();
            anm->SetMatrix_PosRotZYXScale( pos, dirc, scale );
            Draw();
        }
    }
    return 0;
}

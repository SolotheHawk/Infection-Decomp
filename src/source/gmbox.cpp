// gmbox.cpp -- ccGimBox: the box gimmick (trap boxes, breakable objects, virus crystal)

#include <string.h>

#include "source/gmbox.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "source/skill.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/libhit.h"

/*
================
ccEntryGimBox
================
*/
ccChar *ccEntryGimBox( ccEntry *ent )
{
    ccGimBox *gw;

    gw = new ccGimBox( ent );
    return gw;
}

/*
================
ccDestGimBox
================
*/
static void ccDestGimBox( ccEntryObj *obj )
{
    ccGimBox *gw;

    gw = (ccGimBox *)obj;
    if ( gw->boxRadiate )
    {
        delete gw->boxRadiate;
    }
}

/*
================
ccGimBox::ccGimBox
================
*/
#ifdef NON_MATCHING // 004534a0 __ct__8ccGimBoxFP7ccEntry OPEN: lccsc/clump/chunk register assignment differs (s0/s3/s2 vs s2/s0/s3), 138 words (AGENTS.md, inline context)
ccGimBox::ccGimBox( ccEntry *ent )
{
    ccCondition *mycon;
    float lposp[4];
    char cmpName[30];
    char anmName[30];
    ccAnm *lanm;
    ccClump *lclump;
    ccStream *lccsc;
    ccCharBaseParam *bParam;
    ccEntryParam *lep;

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    ccTransPosW2P( lposp, lep->pos );
    sceVu0CopyVector( posP, lposp );
    sceVu0CopyVector( dirc, lep->dirc );
    gimId = lep->id;
    SetBaseParam( ccGetGimmickParam( gimId ) );
    bParam = base;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2;
    bodyHit.type = bParam->type;
    bodyHit.SetHitSW( 1 );
    actNum = 0;
    switch ( gimId )
    {
    case 0:
    case 1:
        strcpy( cmpName, "CMP_xgbbox00" );
        strcpy( anmName, "ANM_xgbbox00" );
        break;
    case 2:
    case 3:
        strcpy( cmpName, "CMP_xgbcont0" );
        strcpy( anmName, "ANM_xgbcont0" );
        break;
    case 4:
    case 5:
        strcpy( cmpName, "CMP_xgbbutt0" );
        strcpy( anmName, "ANM_xgbbutt0" );
        break;
    case 6:
        strcpy( cmpName, "CMP_xgvirus0" );
        strcpy( anmName, "ANM_xgvirus0" );
        break;
    case 7:
        strcpy( cmpName, "CMP_xgbcont0" );
        strcpy( anmName, "ANM_xgbcont0" );
        break;
    case 8:
        strcpy( cmpName, "CMP_xgbbutt0" );
        strcpy( anmName, "ANM_xgbbutt0" );
        break;
    case 9:
        strcpy( cmpName, "CMP_xgbpot1" );
        strcpy( anmName, "ANM_xgbpot1" );
        break;
    case 10:
        strcpy( cmpName, "CMP_xgbpot0" );
        strcpy( anmName, "ANM_xgbpot0" );
        break;
    case 11:
        strcpy( cmpName, "CMP_xgbske1" );
        strcpy( anmName, "ANM_xgbske1" );
        break;
    case 12:
        strcpy( cmpName, "CMP_xgbske0" );
        strcpy( anmName, "ANM_xgbske0" );
        break;
    case 13:
        strcpy( cmpName, "CMP_xgbegg0" );
        strcpy( anmName, "ANM_xgbegg0" );
        break;
    case 14:
        strcpy( cmpName, "CMP_xgbegg1" );
        strcpy( anmName, "ANM_xgbegg1" );
        break;
    }
    lccsc = ent->ccsc;
    ccsc = lccsc;
    lclump = new ccClump( (ccClumpChunk *)lccsc->GetChunk( cmpName ) );
    clump = lclump;
    ccEntryChangeCLUT( ent, lclump );
    lanm = new ccAnm;
    anm = lanm;
    lanm->ApplyClump( lclump, lccsc );
    lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunk( anmName ), 0 );
    switch ( gimId )
    {
    case 1:
    case 3:
    case 5:
        switch ( entParam.param[2] )
        {
        case 0:
        case 1:
        case 2:
            break;
        case -1:
            switch ( ccRand() & 3 )
            {
            case 0:
            case 1:
                entParam.param[2] = 0;
                break;
            case 2:
                entParam.param[2] = 1;
                break;
            case 3:
                entParam.param[2] = 2;
                break;
            }
            break;
        }
        break;
    }
    switch ( entParam.param[2] )
    {
    case 0:
        skillID = 1;
        mycon = &condition;
        mycon->dying = 100;
        break;
    case 1:
        skillID = 156;
        break;
    case 2:
        skillID = 162;
        break;
    }
    transparency = 0;
    setTransparency = 0;
    fadeFlag = 1;
    fadeCnt = 10;
    boxRadiate = entryBoxRadiate( this );
    destFunc = ccDestGimBox;
}
#endif

/*
================
ccGimBox::breakObject
================
*/
void ccGimBox::breakObject()
{
    float lpos[4];
    ccCharBaseParam *bParam;

    sceVu0CopyVector( lpos, pos );
    bParam = base;
    lpos[2] += bParam->height / 2;
    switch ( gimId )
    {
    case 2:
    case 4:
    case 7:
    case 8:
        ccSeOn3D( 86, pos );
        effCrushBarrel( lpos, 0 );
        break;
    case 9:
    case 10:
        ccSeOn3D( 87, pos );
        effCrushPot( lpos, 0 );
        break;
    case 11:
    case 12:
        ccSeOn3D( 88, pos );
        effCrushCorpse( lpos, 0 );
        break;
    case 13:
    case 14:
        ccSeOn3D( 89, pos );
        effCrushEgg( lpos, 0 );
        break;
    }
}

/*
================
ccGimBox::invokeTrap
================
*/
void ccGimBox::invokeTrap()
{
    float lpos[4];
    ccCharBaseParam *bParam;
    int smokeCol;
    ccChar *ltg;

    ccSpcMessageOpenTrapBox();
    ltg = affectPerson;
    switch ( entParam.param[2] )
    {
    case 0:
        ltg->EntryAffect( this, 1, CalcBattleDamage( ltg, skillID, 1.0f, -1 ), 0, 0 );
        smokeCol = 0;
        break;
    case 1:
        ccItemSkillRequest( this, ltg, skillID, 0 );
        smokeCol = 3;
        break;
    case 2:
        ccItemSkillRequest( this, ltg, skillID, 0 );
        smokeCol = 4;
        break;
    }
    ccSeOn3D( 39, pos );
    sceVu0CopyVector( lpos, pos );
    bParam = base;
    lpos[2] += bParam->height / 2;
    switch ( gimId )
    {
    case 1:
        effOpenTrapBox( lpos, 0, smokeCol );
        break;
    case 3:
    case 5:
        effOpenTrapBox( lpos, 1, smokeCol );
        break;
    }
}

// each trap box's motions
static char tboxAnimTbl[4][30] =
{
    "ANM_xgbbox00",
    "ANM_xgbbox01",
    "ANM_xgbbox02",
    "ANM_xgbbox03",
};

/*
================
ccGimBox::boxMain
================
*/
unsigned char ccGimBox::boxMain()
{
    ccChar *ch;
    ccEntryParam ep;
    char *anmName;

    if ( affectFlag )
    {
        affectFlag = 0;
        switch ( affectType )
        {
        case 11:
            actNum = 2;
            actCnt = 0;
            break;
        case 12:
            switch ( gimId )
            {
            case 0:
                break;
            case 1:
                ccEntryParamCopy( &ep, &entParam );
                sceVu0CopyVector( ep.pos, pos );
                sceVu0CopyVector( ep.dirc, dirc );
                ep.id = 0;
                ep.param[2] = 3;
                ch = g_entCtrl->entryObject( &ep );
                ch->transparency = 1.0f;
                ch->setTransparency = 1.0f;
                fadeFlag = 0;
                deleteCmnd( 1 );
                effRemoveTrap( pos, -1, -1 );
                ccSeOn( 104 );
                return 1;
            }
            break;
        case 0:
            break;
        }
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( actNum )
    {
    case 0:
        switch ( entParam.entRoot )
        {
        case 1:
        case 2:
        case 3:
            if ( game->inBattle == 0 )
            {
                if ( actCnt++ > 900 )
                {
                    actNum = 1;
                    actCnt = 0;
                }
            }
            break;
        case -1:
        case 0:
            break;
        }
        break;
    case 1:
        if ( actCnt++ == 0 )
        {
            deleteCmnd( 1 );
            fadeFlag = 2;
            fadeCnt = 30;
        }
        if ( actCnt > 30 )
        {
            return 1;
        }
        break;
    case 2:
        switch ( actCnt++ )
        {
        case 0:
            if ( gimId == 1 )
            {
                invokeTrap();
            }
            deleteCmnd( 1 );
            if ( entParam.param[1] != -1 )
            {
                g_entCtrl->deleteEventEntry( &entParam );
            }
            anmName = tboxAnimTbl[2];
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmName ), 0 );
            anmFlag = 0;
            ccSeOn3D( 73, pos );
            effOpenBox( pos );
            boxRadiate->radFlag = 1;
            break;
        }
        if ( anmFlag )
        {
            if ( actCnt > 30 )
            {
                actNum = 3;
                actCnt = 0;
            }
        }
        break;
    case 3:
        if ( actCnt++ == 0 )
        {
            fadeFlag = 2;
            fadeCnt = 30;
        }
        if ( actCnt > 30 )
        {
            return 1;
        }
        break;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    return 0;
}

/*
================
ccGimBox::objectMain
================
*/
unsigned char ccGimBox::objectMain()
{
    ccChar *ch;
    ccEntryParam ep;

    if ( affectFlag )
    {
        affectFlag = 0;
        switch ( affectType )
        {
        case 11:
            actNum = 1;
            actCnt = 0;
            break;
        case 12:
            switch ( gimId )
            {
            case 2:
            case 4:
                break;
            case 3:
            case 5:
                ccEntryParamCopy( &ep, &entParam );
                sceVu0CopyVector( ep.pos, pos );
                sceVu0CopyVector( ep.dirc, dirc );
                ep.param[2] = 3;
                switch ( gimId )
                {
                case 3:
                    ep.id = 2;
                    break;
                case 5:
                    ep.id = 4;
                    break;
                }
                ch = g_entCtrl->entryObject( &ep );
                ch->transparency = 1.0f;
                ch->setTransparency = 1.0f;
                deleteCmnd( 1 );
                effRemoveTrap( pos, -1, -1 );
                ccSeOn( 104 );
                return 1;
            }
            break;
        case 0:
            break;
        }
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( actNum )
    {
    case 0:
        break;
    case 1:
        if ( actCnt++ == 0 )
        {
            switch ( gimId )
            {
            case 3:
            case 5:
                invokeTrap();
                break;
            default:
                breakObject();
                break;
            }
            deleteCmnd( 1 );
            if ( entParam.param[1] != -1 )
            {
                g_entCtrl->deleteEventEntry( &entParam );
            }
            fadeFlag = 2;
            fadeCnt = 5;
        }
        if ( actCnt > 5 )
        {
            actNum = 2;
            actCnt = 0;
        }
        break;
    case 2:
        if ( actCnt == 0 )
        {
            return 1;
        }
        break;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    return 0;
}

/*
================
ccGimBox::virusMain
================
*/
unsigned char ccGimBox::virusMain()
{
    float effPos[4];

    if ( affectFlag )
    {
        affectFlag = 0;
        switch ( affectType )
        {
        case 11:
            actNum = 1;
            actCnt = 0;
            break;
        case 0:
            break;
        }
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( actNum )
    {
    case 0:
        break;
    case 1:
        if ( actCnt++ == 0 )
        {
            deleteCmnd( 1 );
            if ( entParam.param[1] != -1 )
            {
                g_entCtrl->deleteEventEntry( &entParam );
            }
        }
        if ( actCnt > 28 )
        {
            actNum = 2;
            actCnt = 0;
        }
        break;
    case 2:
        if ( actCnt++ == 0 )
        {
            fadeFlag = 2;
            fadeCnt = 30;
            ccSeOn( 75 );
            sceVu0CopyVector( effPos, pos );
            effPos[2] += 100.0f;
            effVirusCrystal( effPos );
        }
        if ( actCnt > 30 )
        {
            return 1;
        }
        break;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    return 0;
}

/*
================
ccGimBox::main
================
*/
#ifdef NON_MATCHING // 004545d0 main__8ccGimBoxFv OPEN: 17 words, retail loads ccDrawEnv::active before the shadowAlpha value (a helper taking the env, AGENTS.md inline context); also stand-in ccAnm helper
// Parked: retail expands an inline ccAnm animate helper (it belongs in libccs2.h) that returns
// _AnimateForward's result, 0 without an animation. AnimateY stands in for it.

inline int AnimateY( ccAnm *anm )
{
    return anm->anmIndex == 0 ? 0 : anm->_AnimateForward( anm->frameSpd );
}

unsigned char ccGimBox::main()
{
    float limit;
    float rate;
    unsigned char ret;
    int layer;

    if ( freezeFlag )
    {
        if ( entParam.entRoot != -1 && entParam.entRoot != 0 )
        {
            return 1;
        }
        return 0;
    }
    boxRadiate->main();
    switch ( gimId )
    {
    case 0:
    case 1:
        ret = boxMain();
        layer = 5;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        ret = objectMain();
        layer = 5;
        break;
    case 6:
        ret = virusMain();
        layer = 3;
        break;
    }
    anmFlag = AnimateY( anm );
    if ( dispSW )
    {
        dispSW = ccCheckCameraDeg( pos, 12288 ) != 0;
        if ( dispSW )
        {
            rate = ccGetCameraTransparency( pos, 0.0f, 0.0f, 7000.0f, 600.0f );
            rate *= setTransparency;
            ccDrawEnv::active->shadowAlpha = ( (int)( 256.0f * rate ) + 1 ) >> 1;
            ccDrawEnv::active->shadowLength = base->height + 2.0f * base->height;
            anm->localtp = rate;
            worldman->SetActiveLayer( layer );
            anm->SetMatrix_PosRotZYX( pos, dirc );
            anm->Draw();
            worldman->SetActiveLayer( 0 );
            ccDrawEnv::active->shadowAlpha = 128;
        }
    }
    return ret;
}
#endif

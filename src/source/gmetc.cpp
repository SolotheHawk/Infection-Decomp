// gmetc.cpp -- ccGimEtc: the fountain, the boss room entrance and the dungeon entrance gimmicks

#include "source/gmetc.h"
#include "sdk/libvu0.h"
#include <math.h>
#include "source/enesub.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/ccnavi.h"
#include "source/personal.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/spc.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/system.h"

static ccPrimRadInfo gimRadInfo[1] = { { 4, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0 } };

static void ccDestGimEtc( ccEntryObj *obj );

/*
================
ccGimRadiator::ctrl
================
*/
void ccGimRadiator::ctrl()
{
    unsigned int hsv;
    unsigned int col0;
    unsigned int col1;

    switch ( actNum )
    {
    case 0:
        actNum++;
        actCnt = 0;
        param[0] = 0.0f;
        param[1] = 0.0f;
        param[2] = pos[2];
    case 1:
        rot[0] += 0.18f;
        ccPiLimit( &rot[0] );
        alpha = sinf( param[0] );
        lgt->intensity = sinf( param[0] );
        setLight( pos );
        bank = 0.5f;
        length = 5.0f + 10.0f * sinf( param[0] );
        width = 5.0f;
        center = 4.0f;
        fzoom = 0.0f;
        dpLength = 0.4f * sinf( param[0] );
        dpBank = 0.4f * sinf( param[0] );
        param[0] += 0.062831855f;
        param[1] += 0.031415928f;
        ccPiLimit( &param[0] );
        ccPiLimit( &param[1] );
        hsv = 0x4080ffff;
        col0 = ccFractionalHsv( hsv, 0.5f, 1.0f );
        col1 = ccFractionalHsv( hsv, 0.0f, 0.0f );
        setColorRadiate( col0, col1 );
        break;
    case 2:
        radFlag = 0;
        delLight();
        break;
    }
}

/*
================
ccEntryGimEtc
================
*/
ccChar *ccEntryGimEtc( ccEntry *ent )
{
    ccGimEtc *gw;

    gw = new ccGimEtc( ent );
    return gw;
}

/*
================
ccDestGimEtc
================
*/
static void ccDestGimEtc( ccEntryObj *obj )
{
    ccGimEtc *gw;
    int i;

    gw = (ccGimEtc *)obj;
    gw->delLight();
    for ( i = 0; i < 2; i++ )
    {
        if ( gw->lgt[i] )
        {
            delete gw->lgt[i];
        }
    }
    if ( gw->gimRad )
    {
        delete gw->gimRad;
    }
}

/*
================
ccGimEtc::ccGimEtc
================
*/
ccGimEtc::ccGimEtc( ccEntry *ent )
{
    ccEntryParam *lep;
    float lposp[4];
    int i;
    ccSpcChar *lspc;

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    ccTransPosW2P( lposp, lep->pos );
    sceVu0CopyVector( posP, lposp );
    sceVu0CopyVector( dirc, lep->dirc );
    gimId = lep->id;
    SetBaseParam( ccGetGimmickParam( gimId ) );
    actNum = 0;
    actCnt = 0;
    effsw = 1;
    for ( i = 0; i < 2; i++ )
    {
        lgt[i] = 0;
    }
    gimRad = 0;
    switch ( gimId )
    {
    case 19:
        deleteCmnd( 1 );
        switch ( entParam.param[2] )
        {
        case -1:
            break;
        case 0:
            lspc = (ccSpcChar *)entParam.param[3];
            gimRad = new ccGimRadiator( gimRadInfo, (ccChar *)lspc );
            setGimRadPos( lspc );
            break;
        }
        break;
    case 20:
        initFountain( ent );
        break;
    case 21:
        deleteCmnd( 1 );
        break;
    }
}

/*
================
ccGimEtc::main
================
*/
unsigned char ccGimEtc::main()
{
    unsigned char ret;

    if ( freezeFlag )
    {
        return 0;
    }
    if ( initFlag )
    {
        if ( effsw == 1 )
        {
            switch ( gimId )
            {
            case 19:
                switch ( entParam.param[2] )
                {
                case -1:
                default:
                    effBossRoomEntrance( pos, &effsw );
                    break;
                case 0:
                    break;
                }
                break;
            case 20:
                effFountain( pos, &effsw );
                break;
            case 21:
                effDungeonEntrance( pos, &effsw, 2 );
                break;
            }
        }
        initFlag = 0;
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( gimId )
    {
    case 19:
        switch ( entParam.param[2] )
        {
        case -1:
        default:
            ret = ctrlWarning();
            break;
        case 0:
            ret = ctrlGimRadiator();
            break;
        }
        break;
    case 20:
        ret = ctrlFountain();
        break;
    case 21:
        ret = ctrlEntrance();
        break;
    }
    return ret;
}

/*
================
ccGimEtc::ctrlWarning
================
*/
unsigned char ccGimEtc::ctrlWarning()
{
    return 0;
}

/*
================
ccGimEtc::setGimRadPos
================
*/
void ccGimEtc::setGimRadPos( ccSpcChar *lspc )
{
    ccObj *lhand;
    float lmat[4][4];
    float lpos[4];
    float ldirc[4];

    lhand = lspc->objHandR;
    sceVu0CopyMatrix( lmat, lhand->lwMatrix );
    sceVu0CopyVector( gimRad->pos, lmat[3] );
    sceVu0CopyVector( lpos, lmat[3] );
    sceVu0CopyVector( pos, lpos );
    lwmat2lmat( lmat, 1 );
    lmat[3][0] = lmat[3][1] = lmat[3][2] = 0.0f;
    ccSetMat2Rot( lmat, ldirc );
    gimRad->rot[0] = ldirc[0];
    gimRad->rot[1] = ldirc[1];
    gimRad->rot[2] = ldirc[2];
    sceVu0CopyVector( dirc, ldirc );
}

/*
================
ccGimEtc::ctrlGimRadiator
================
*/
unsigned char ccGimEtc::ctrlGimRadiator()
{
    ccSpcChar *lspc;

    switch ( actNum )
    {
    case 0:
        gimRad->radFlag = 1;
        actNum++;
        break;
    }
    lspc = (ccSpcChar *)gimRad->user;
    if ( lspc )
    {
        setGimRadPos( lspc );
        if ( !lspc->ai->manualSW )
        {
            delete gimRad;
            return 1;
        }
    }
    gimRad->main();
    return 0;
}

/*
================
ccGimEtc::initFountain
================
*/
void ccGimEtc::initFountain( ccEntry *ent )
{
    int i;
    WORDPARAM *wp;
    ccAnm *lanm;
    ccClump *lclump;
    ccStream *lccsc;

    spiritFlag = 0;
    scale[0] = scale[1] = scale[2] = scale[3] = 1.0f;
    scale0[0] = scale0[1] = scale0[2] = scale0[3] = 1.0f;
    scale1[0] = scale1[1] = scale1[2] = scale1[3] = 1.0f;
    sceVu0CopyVector( vpos, pos );
    radCnt = 0.0f;
    windowOfs = 0.0f;
    bounceCnt = 1;
    bounceOfs = 0.0f;
    bounceDeg[0] = ccRandS();
    bounceDeg[1] = ccRandS();
    bounceDeg[2] = ccRandS();
    bounceDeg[3] = ccRandS();
    springCnt = springDec = springZoom = 0.0f;
    wp = worldman->wordparam;
    lccsc = ent->ccsc;
    ccsc = lccsc;
    if ( wp->areaLevel < 4 )
    {
        spiritType = 0;
        lclump = new ccClump( (ccClumpChunk *)lccsc->GetChunkAdrsF( "CMP_trall1", 0 ) );
        clump = lclump;
        lanm = anm = new ccAnm;
        lanm->ApplyClump( lclump, lccsc );
        lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunkAdrsF( "ANM_xgwater1a", 0 ), 0 );
        lanm->SetBlendType( 4 );
    }
    else
    {
        spiritType = 1;
        lclump = new ccClump( (ccClumpChunk *)lccsc->GetChunkAdrsF( "CMP_trall2", 0 ) );
        clump = lclump;
        lanm = anm = new ccAnm;
        lanm->ApplyClump( lclump, lccsc );
        lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunkAdrsF( "ANM_xgwater2a", 0 ), 0 );
        lanm->SetBlendType( 4 );
    }
    for ( i = 0; i < 2; i++ )
    {
        lgt[i] = new ccOmniLight;
    }
    destFunc = ccDestGimEtc;
}

/*
================
ccGimEtc::delLight
================
*/
void ccGimEtc::delLight()
{
    int i;

    if ( lgtFlag )
    {
        for ( i = 0; i < 2; i++ )
        {
            if ( lgt[i] )
            {
                ccDelLight( lgt[i] );
            }
        }
        lgtFlag = 0;
    }
}

/*
================
ccGimEtc::ctrlFountain
================
*/
unsigned char ccGimEtc::ctrlFountain()
{
    int i;
    float effPos[4];
    float expPos[4];
    float expSpd[4];
    float lmat[4][4];
    float lpos[4];

    switch ( actNum )
    {
    case 0:
        actCnt++;
        if ( CheckCommand() )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 1:
        switch ( actCnt++ )
        {
        case 0:
            ccSeOn( 85 );
            ccSeOn( 216 );
            ccSeOn( 217 );
            break;
        case 10:
            scFadeDef->EntryFlash2( 30, 30, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
            break;
        case 60:
            actNum++;
            actCnt = 0;
            break;
        }
        break;
    case 2:
        switch ( actCnt++ )
        {
        case 0:
            setTransparency = transparency = 0.0f;
            fadeFlag = 1;
            fadeCnt = 10;
            dirc[2] = DEG2RAD( (short)( RAD2DEG( plDirc ) + 0x8000 ) );
            pos[2] = -400.0f;
            springCnt = 6.0f;
            springZoom = 0.7f / springCnt;
            springDec = springCnt / 90.0f;
            radCnt = 0.0f;
            spiritFlag = 1;
            ccSeOn( 215 );
            for ( i = 0; i < 2; i++ )
            {
                lgt[i]->farDownStart = 0.0f;
                lgt[i]->SetFarDownEnd( 1500.0f );
                switch ( spiritType )
                {
                case 0:
                    lgt[i]->SetColor( 0xff8080, 1.0f );
                    break;
                case 1:
                    lgt[i]->SetColor( 0x8080ff, 1.0f );
                    break;
                }
            }
            lgtFlag = 0;
            break;
        case 90:
            actNum++;
            actCnt = 0;
            break;
        }
        radCnt += 0.034906585f;
        ccSetDist( &pos[2], 150.0f + 230.0f * sinf( 2.0f * radCnt ), 0.1f );
        dirc[2] += 0.6f * sinf( radCnt );
        if ( dirc[2] > 3.1415927f )
        {
            dirc[2] -= 6.2831855f;
        }
        break;
    case 3:
        switch ( actCnt++ )
        {
        case 0:
            bounceCnt = 1;
            break;
        }
        if ( !springCnt && !( ccRand() & 7 ) )
        {
            springCnt = ( ccRand() + 1 ) & 3;
            springZoom = 0.2f / springCnt;
            springDec = springCnt / 60.0f;
        }
        ccSetDist( &pos[2], 150.0f, 0.1f );
        ccSetDirc( &dirc[2], plDirc, 128 );
        if ( CheckCommand() )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 4:
        switch ( actCnt++ )
        {
        case 0:
            springCnt = 7.0f;
            springZoom = 0.5f / springCnt;
            springDec = springCnt / 90.0f;
            break;
        case 30:
            actNum++;
            actCnt = 0;
            break;
        }
        break;
    case 5:
        switch ( actCnt++ )
        {
        case 0:
            break;
        }
        if ( CheckCommand() )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 6:
        if ( actCnt++ == 0 )
        {
            springCnt = 7.0f;
            springZoom = 0.5f / springCnt;
            springDec = springCnt / 90.0f;
            ccSeOn( 104 );
        }
        if ( actCnt < 30 && !( actCnt & 3 ) )
        {
            sceVu0CopyVector( effPos, vpos );
            effPos[2] += -100.0f + 10.0f * actCnt;
            effRemoveTrap( effPos, -1, -1 );
        }
        if ( actCnt < 31 )
        {
            dirc[2] += 0.41887903f;
            if ( dirc[2] > 3.1415927f )
            {
                dirc[2] -= 6.2831855f;
            }
        }
        if ( actCnt == 80 )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 7:
        switch ( actCnt++ )
        {
        case 0:
            break;
        }
        if ( CheckCommand() )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 8:
        switch ( actCnt++ )
        {
        case 0:
            springCnt = 7.0f;
            springZoom = 0.5f / springCnt;
            springDec = springCnt / 90.0f;
            break;
        case 30:
            actNum++;
            actCnt = 0;
            break;
        }
        break;
    case 9:
        switch ( actCnt++ )
        {
        case 0:
            break;
        }
        if ( CheckCommand() )
        {
            actNum++;
            actCnt = 0;
        }
        break;
    case 10:
        switch ( actCnt++ )
        {
        case 0:
            effsw = 0;
            springCnt = 3.0f;
            springZoom = 0.9f / springCnt;
            springDec = springCnt / 180.0f;
            break;
        case 30:
            setTransparency = transparency = 1.0f;
            fadeFlag = 2;
            fadeCnt = 60;
            springCnt = 7.0f;
            springZoom = 0.7f / springCnt;
            springDec = springCnt / 90.0f;
            ccSeOn( 215 );
            break;
        case 90:
            scFadeDef->EntryFlash( 10, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
            actNum++;
            actCnt = 0;
            break;
        }
        if ( actCnt < 30 )
        {
            ccSetDist( &pos[2], -200.0f, 0.02f );
        }
        else
        {
            ccSetDist( &pos[2], 1800.0f, 0.08f );
            bounceCnt = 0;
            ccSetDist( &scale0[0], 0.0f, 0.12f );
            ccSetDist( &scale0[1], 0.0f, 0.12f );
            ccSetDist( &scale0[2], 0.0f, 0.12f );
        }
        if ( actCnt > 5 && actCnt < 60 && ( actCnt & 3 ) == 2 )
        {
            effOpenBox( pos );
        }
        break;
    case 11:
        saveData->SetFountain( worldman->wordparam->ID );
        deleteCmnd( 1 );
        delLight();
        return 1;
    }
    if ( actNum < 10 && !( actCnt & 3 ) )
    {
        sceVu0UnitMatrix( lmat );
        sceVu0RotMatrixZ( lmat, lmat, ccRandF( 3.1415927f ) );
        ccVu0ClearVector( expSpd );
        expSpd[0] = ccRandF( 100.0f );
        sceVu0ApplyMatrix( expSpd, lmat, expSpd );
        sceVu0CopyVector( expPos, pos );
        expPos[0] += expSpd[0];
        expPos[1] += expSpd[1];
        expPos[2] = -50.0f;
        ccEnemyEffDustRing( expPos, 3.0f, 30.0f, 4, 35, 110 );
    }
    sceVu0CopyVector( vpos, pos );
    if ( actNum < 3 || actNum > 10 )
    {
        ccSetDist( &windowOfs, 0.0f, 0.01f );
    }
    else
    {
        ccSetDist( &windowOfs, 150.0f, 0.04f );
    }
    vpos[2] += windowOfs;
    if ( bounceCnt )
    {
        bounceDeg[0] += ( ccRandS() & 0xff ) + 837;
        scale0[0] = 1.2f + 0.22f * cosf( DEG2RAD( bounceDeg[0] ) );
        bounceDeg[1] += ( ccRandS() & 0xff ) + 1110;
        scale0[1] = 1.1f + 0.23f * cosf( DEG2RAD( bounceDeg[1] ) );
        bounceDeg[2] += ( ccRandS() & 0xff ) + 564;
        scale0[2] = 1.0f + 0.12f * sinf( DEG2RAD( bounceDeg[2] ) );
        bounceDeg[3] += ( ccRandS() & 0x7f ) + 1110;
        bounceOfs = 20.0f * sinf( DEG2RAD( bounceDeg[3] ) );
        vpos[2] += bounceOfs;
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
            scale1[0] = 1.0f + springZoom * springCnt * cosf( 1.5707964f + 6.2831855f * springCnt );
            scale1[2] = 1.0f + springZoom * springCnt * sinf( 6.2831855f * springCnt );
        }
    }
    scale[0] = scale0[0] * scale1[0];
    scale[1] = scale0[1] * scale1[1];
    scale[2] = scale0[2] * scale1[2];
    if ( dispSW && spiritFlag )
    {
        dispSW = ccCheckCameraDeg( pos, 0x3000 ) != 0;
        if ( dispSW )
        {
            anmFlag = anm->AnimateForward();
            anm->SetMatrix_PosRotZYXScale( vpos, dirc, scale );
            worldman->SetActiveLayer( 6 );
            anm->Draw();
            worldman->SetActiveLayer( 0 );
            for ( int i = 0; i < 2; i++ )
            {
                sceVu0CopyVector( lpos, vpos );
                switch ( i )
                {
                case 0:
                    lpos[2] -= 30.0f;
                    break;
                case 1:
                    lpos[2] += 100.0f;
                    break;
                }
                lgt[i]->intensity = 0.5 + ( 1.0f + sinf( DEG2RAD( bounceDeg[3] ) ) );
                lgt[i]->SetFarDownEnd( 1000.0f + 1000.0f * ( 1.0f + sinf( DEG2RAD( bounceDeg[3] ) ) ) );
                lgt[i]->SetTransMatrix( lpos );
                ccAddLight( lgt[i] );
            }
            lgtFlag = 1;
        }
    }
    return 0;
}

/*
================
ccGimEtc::ctrlEntrance
================
*/
unsigned char ccGimEtc::ctrlEntrance()
{
    return 0;
}

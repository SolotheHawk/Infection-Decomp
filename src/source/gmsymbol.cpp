// gmsymbol.cpp -- ccGimSymbol: the symbol gimmick, its fire particles and light

#include "source/gmsymbol.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "source/particle.h"

// each symbol's skill, picked at random
static int symbolSkillTbl[16] =
{
    296, 296, 297, 298, 299, 300, 301, 302, 303, 187, 188, 189, 190, 191, 192, 296
};

/*
================
ccSymFire::fade
================
*/
void ccSymFire::fade( int act, int var )
{
    int a;
    int r;
    int g;
    int b;
    unsigned int lcol;

    lcol = eff->color;
    r = lcol & 0xff;
    g = ( lcol >> 8 ) & 0xff;
    b = ( lcol >> 16 ) & 0xff;
    a = ( lcol >> 24 ) & 0xff;
    switch ( act )
    {
    case 0:
        r += var;
        if ( r > 255 )
        {
            r = 255;
        }
        g += var;
        if ( g > 255 )
        {
            g = 255;
        }
        b += var;
        if ( b > 255 )
        {
            b = 255;
        }
        a += var;
        if ( a > 255 )
        {
            a = 255;
        }
        break;
    case 1:
        r -= var;
        if ( r < 0 )
        {
            r = 255;
        }
        g -= var;
        if ( g < 0 )
        {
            g = 255;
        }
        b -= var;
        if ( b < 0 )
        {
            b = 255;
        }
        a -= var;
        if ( a < 0 )
        {
            a = 255;
        }
        break;
    }
    lcol = ( a << 24 ) | ( b << 16 ) | ( g << 8 ) | r;
    eff->color = lcol;
}

/*
================
ccSymFire::main
================
*/
void ccSymFire::main( int sw )
{
    ccTransPosFW2LW( eff->pos, eff->pos );
    switch ( status )
    {
    case 0:
        break;
    case 1:
        switch ( actNum )
        {
        case 0:
            if ( actCnt == 0 )
            {
                eff->scaleY = 1.2f;
                eff->scaleX = 1.2f;
                actCnt++;
            }
            eff->pos[2] += 0.8f;
            if ( anmFlag )
            {
                anmFlag = 0;
                actNum = 1;
                actCnt = 0;
                effAnmPat = 0;
            }
            fade( actNum, 3 );
            break;
        case 1:
            eff->pos[2] += 1.6f;
            fade( actNum, 3 );
            break;
        }
        break;
    case 2:
    case 3:
        break;
    }
    if ( anmFlag == 1 )
    {
        status = 0;
    }
    if ( status )
    {
        if ( sw )
        {
            eff->Draw( effAnmPat );
        }
        effAnmPat++;
        if ( effAnmPat == eff->patNum )
        {
            anmFlag = 1;
        }
    }
}

/*
================
ccEntryGimSymbol
================
*/
ccChar *ccEntryGimSymbol( ccEntry *ent )
{
    ccGimSymbol *gw;

    gw = new ccGimSymbol( ent );
    return gw;
}

/*
================
ccDestGimSymbol
================
*/
static void ccDestGimSymbol( ccEntryObj *obj )
{
    ccGimSymbol *gw;

    gw = (ccGimSymbol *)obj;
    if ( gw->fireFlag )
    {
        gw->deleteFire();
    }
    gw->symDelLight();
    if ( gw->lgt )
    {
        delete gw->lgt;
    }
}

/*
================
ccGimSymbol::ccGimSymbol
================
*/
ccGimSymbol::ccGimSymbol( ccEntry *ent )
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
    SetBaseParam( ccGetGimmickParam( gimId ) );
    bParam = base;
    actNum = 0;
    skillID = symbolSkillTbl[ccRand() & 15];
    fireFlag = 0;
    lgtFlag = 0;
    lgt = new ccOmniLight;
    lgt->farDownStart = 0.0f;
    lgt->SetFarDownEnd( 1000.0f );
    lgt->SetColor( 32767, 1.0f );
    destFunc = ccDestGimSymbol;
    if ( gimId != 17 )
    {
        sceVu0CopyVector( lposp, pos );
        lposp[2] += 60.0f;
        sceVu0CopyVector( effPos, lposp );
        return;
    }
    sceVu0CopyVector( lposp, pos );
    lposp[2] += 160.0f;
    sceVu0CopyVector( effPos, lposp );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2;
    bodyHit.type = bParam->type;
    bodyHit.SetHitSW( 1 );
    lccsc = ent->ccsc;
    ccsc = lccsc;
    lclump = new ccClump( (ccClumpChunk *)lccsc->GetChunk( "CMP_xgsymbo0" ) );
    clump = lclump;
    lanm = anm = new ccAnm;
    lanm->ApplyClump( lclump, lccsc );
    lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunk( "ANM_xgsymbol" ), 0 );
    initFire();
    advanceFire();
}

/*
================
ccGimSymbol::initFire
================
*/
void ccGimSymbol::initFire()
{
    ccSymFire *fr;
    int i;

    for ( i = 0; i < 40; i++ )
    {
        fr = &symFire[i];
        fr->status = 0;
        fr->eff = new ccEff( (ccEffChunk *)ccsc->GetChunk( "EFF_x008" ), 0 );
    }
    fireFlag = 1;
}

/*
================
ccGimSymbol::deleteFire
================
*/
void ccGimSymbol::deleteFire()
{
    int i;
    ccSymFire *fr;

    for ( i = 0; i < 40; i++ )
    {
        fr = &symFire[i];
        fr->status = 0;
        delete fr->eff;
    }
    fireFlag = 0;
}

/*
================
ccGimSymbol::setFire
================
*/
void ccGimSymbol::setFire( int ftype, int fnum )
{
    ccSymFire *fr;
    int i;
    int j;
    float lmat[4][4];
    float lvec[4];
    float lpos[4];

    for ( j = 0; j < fnum; j++ )
    {
        for ( i = 0; i < 40; i++ )
        {
            fr = &symFire[i];
            if ( fr->status == 0 )
            {
                fr->actNum = 0;
                fr->actCnt = 0;
                fr->speed = 0.0f;
                fr->radCnt = 0.0f;
                fr->anmFlag = 0;
                fr->effAnmPat = 0;
                ccVu0ClearVector( fr->eff->pos );
                fr->eff->color = 0;
                fr->status = ftype;
                sceVu0CopyVector( lpos, effPos );
                sceVu0UnitMatrix( lmat );
                sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
                ccVu0ClearVector( lvec );
                lvec[0] += ccRandF( 10.0f );
                sceVu0ApplyMatrix( lvec, lmat, lvec );
                sceVu0AddVector( lpos, lpos, lvec );
                lpos[2] += ccRandF( 10.0f );
                sceVu0CopyVector( fr->eff->pos, lpos );
                break;
            }
        }
    }
}

/*
================
ccGimSymbol::advanceFire
================
*/
void ccGimSymbol::advanceFire()
{
    int i;

    for ( i = 0; i < 20; i++ )
    {
        setFire( 1, 1 );
        MainFire( 0 );
    }
}

/*
================
ccGimSymbol::invokeEff
================
*/
void ccGimSymbol::invokeEff()
{
    float expPos[4];
    float expSpd[4];
    float lmat[4][4];

    sceVu0UnitMatrix( lmat );
    sceVu0RotMatrixX( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
    sceVu0RotMatrixY( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
    sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
    ccVu0ClearVector( expSpd );
    expSpd[0] = 10.0f;
    sceVu0ApplyMatrix( expSpd, lmat, expSpd );
    sceVu0CopyVector( expPos, effPos );
    expPos[0] += expSpd[0];
    expPos[1] += expSpd[1];
    expPos[2] += expSpd[2];
    ccVu0ClearVector( expSpd );
    expSpd[0] = 1.0f;
    sceVu0ApplyMatrix( expSpd, lmat, expSpd );
    expSpd[2] += 2.0f;
    ccParticleExplode( expPos, expSpd, 1.5f, 1 );
}

/*
================
ccGimSymbol::symDelLight
================
*/
void ccGimSymbol::symDelLight()
{
    if ( lgtFlag )
    {
        ccDelLight( lgt );
        lgtFlag = 0;
    }
}

/*
================
ccGimSymbol::main
================
*/
unsigned char ccGimSymbol::main()
{
    unsigned char ret;

    if ( freezeFlag )
    {
        return 0;
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( gimId )
    {
    case 17:
        ret = symMain();
        break;
    case 18:
        ret = objMain();
        break;
    }
    return ret;
}

/*
================
ccGimSymbol::symMain
================
*/
unsigned char ccGimSymbol::symMain()
{
    if ( initFlag )
    {
        if ( actNum )
        {
            ClearFire();
            actNum = 2;
            actCnt = 0;
        }
        initFlag = 0;
    }
    if ( actNum != 2 )
    {
        lgt->intensity = 1.0f + ccRandF( 0.2f );
        ccTransPosFW2LW( effPos, effPos );
        lgt->SetTransMatrix( effPos );
        ccAddLight( lgt );
        lgtFlag = 1;
    }
    switch ( actNum )
    {
    case 0:
        if ( actCnt & 1 )
        {
            setFire( 1, 1 );
        }
        actCnt++;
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
            entParam.param[2] = 0;
            ccSeOn3D( 35, pos );
            effUseSymbol( effPos );
            InvokeSkill( affectPerson );
            break;
        case 30:
            actNum = 2;
            actCnt = 0;
            symDelLight();
            break;
        }
        setFire( 1, 1 );
        invokeEff();
        break;
    case 2:
        break;
    }
    if ( dispSW )
    {
        dispSW = ccCheckCameraDeg( pos, 12288 ) != 0;
        if ( dispSW )
        {
            anmFlag = anm->AnimateForward();
            anm->SetMatrix_PosRotZYX( pos, dirc );
            Draw();
            worldman->SetActiveLayer( 3 );
            MainFire( 1 );
            worldman->SetActiveLayer( 0 );
        }
    }
    return 0;
}

/*
================
ccGimSymbol::objMain
================
*/
unsigned char ccGimSymbol::objMain()
{
    float expPos[4];
    float expSpd[4];
    float lmat[4][4];

    lgt->intensity = 1.0f + ccRandF( 0.2f );
    ccTransPosFW2LW( effPos, effPos );
    lgt->SetTransMatrix( effPos );
    ccAddLight( lgt );
    lgtFlag = 1;
    switch ( actNum )
    {
    case 0:
        actCnt++;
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
            ccSeOn3D( 35, pos );
            effUseSymbol( effPos );
            InvokeSkill( affectPerson );
            break;
        case 30:
            actNum = 2;
            actCnt = 0;
            symDelLight();
            break;
        }
        break;
    case 2:
        return 1;
    }
    if ( !( actCnt & 1 ) )
    {
        sceVu0UnitMatrix( lmat );
        sceVu0RotMatrixX( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
        sceVu0RotMatrixY( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
        sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
        ccVu0ClearVector( expSpd );
        expSpd[0] = 10.0f;
        sceVu0ApplyMatrix( expSpd, lmat, expSpd );
        sceVu0CopyVector( expPos, effPos );
        expPos[0] += expSpd[0];
        expPos[1] += expSpd[1];
        expPos[2] += expSpd[2];
        ccVu0ClearVector( expSpd );
        expSpd[0] = 1.0f;
        sceVu0ApplyMatrix( expSpd, lmat, expSpd );
        expSpd[2] += 2.5f;
        effSmoke( expPos, expSpd, 1.0f, 8, 204, 512, 32 );
    }
    return 0;
}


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
#ifdef NON_MATCHING // 0045a0d0 __ct__11ccGimSymbolFP7ccEntry MATCH-PENDING: ccOmniLight's inline constructor is missing from libcc3d.h
// Parked: retail expands ccOmniLight's constructor inline (ccLight( 4, 1 ), the vtable, Init( chunk )); it
// would belong in libcc3d.h. newOmniLight stands in for `new ccOmniLight`.
ccOmniLight *newOmniLight();

ccGimSymbol::ccGimSymbol( ccEntry *ent )
{
    ccAnm *lanm;
    ccClump *lclump;
    ccStream *lccsc;
    ccCharBaseParam *bParam;
    float lposp[4];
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
    actNum = 0;
    skillID = symbolSkillTbl[ccRand() & 15];
    fireFlag = 0;
    lgtFlag = 0;
    lgt = newOmniLight();
    lgt->farDownStart = 0.0f;
    lgt->farDownEnd = 1000.0f;
    lgt->farDownEnd2 = 1000000.0f;
    ccSetColor( lgt->color, 32767, 1.0f );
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
    lanm = new ccAnm;
    anm = lanm;
    lanm->ApplyClump( lclump, lccsc );
    lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunk( "ANM_xgsymbol" ), 0 );
    initFire();
    advanceFire();
}
#endif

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
#ifdef NON_MATCHING // 0045a600 setFire__11ccGimSymbolFii OPEN: not reconstructed; two inline sqc2 $vf0 vector clears (no C spelling, AGENTS.md wall)
void ccGimSymbol::setFire( int ftype, int fnum )
{
    float lpos[4];                           // sp+176
    float lvec[4];                           // sp+160
    float lmat[4][4];                        // sp+96
    int j;                                   // s1
    int i;                                   // a0
    ccSymFire *fr;                           // s0
    // TODO
}
#endif

/*
================
ccGimSymbol::advanceFire
================
*/
void ccGimSymbol::advanceFire()
{
    int i;
    int j;
    ccSymFire *fr;

    for ( i = 0; i < 20; i++ )
    {
        setFire( 1, 1 );
        for ( j = 0; j < 40; j++ )
        {
            fr = &symFire[j];
            if ( fr->status )
            {
                fr->main( 0 );
            }
        }
    }
}

/*
================
ccGimSymbol::invokeEff
================
*/
#ifdef NON_MATCHING // 0045a860 invokeEff__11ccGimSymbolFv OPEN: not reconstructed; two inline sqc2 $vf0 vector clears (no C spelling, AGENTS.md wall)
void ccGimSymbol::invokeEff()
{
    float lmat[4][4];                        // sp+64
    float expSpd[4];                         // sp+48
    float expPos[4];                         // sp+32
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 0045ab00 symMain__11ccGimSymbolFv OPEN: 3 words, retail loads affectPerson before skillID for the ccItemSkillRequest arguments (AGENTS.md, inline context); also stand-ins (ccAnm animate helper, ccCoord translation-matrix helper, ccAddLight)
// Parked: retail expands an inline ccAnm animate helper (libccs2.h) and an inline ccCoord helper
// that builds a translation matrix (libcc3d.h; the same one FOBJECT2::HitEnable uses).
// AnimateY and SetTransMatrix stand in for them.

inline int AnimateY( ccAnm *anm )
{
    return anm->anmIndex == 0 ? 0 : anm->_AnimateForward( anm->frameSpd );
}

inline void SetTransMatrix( ccCoord *c, float *p )
{
    sceVu0UnitMatrix( c->matrix );
    sceVu0TransMatrix( c->matrix, c->matrix, p );
    c->matCalcSW = 1;
}

inline void ccAddLight( ccLight *light )
{
    cc3d->lightGrp.AddGrp( light );
}

unsigned char ccGimSymbol::symMain()
{
    int i;
    int j;
    ccSymFire *fr;

    if ( initFlag )
    {
        if ( actNum )
        {
            for ( j = 0; j < 40; j++ )
            {
                fr = &symFire[j];
                fr->status = 0;
            }
            actNum = 2;
            actCnt = 0;
        }
        initFlag = 0;
    }
    if ( actNum != 2 )
    {
        lgt->intensity = 1.0f + ccRandF( 0.2f );
        ccTransPosFW2LW( effPos, effPos );
        SetTransMatrix( lgt, effPos );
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
            ccItemSkillRequest( this, affectPerson, skillID, 0 );
            break;
        case 30:
            actNum = 2;
            actCnt = 0;
            if ( lgtFlag )
            {
                ccDelLight( lgt );
                lgtFlag = 0;
            }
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
            anmFlag = AnimateY( anm );
            anm->SetMatrix_PosRotZYX( pos, dirc );
            Draw();
            worldman->SetActiveLayer( 3 );
            for ( i = 0; i < 40; i++ )
            {
                fr = &symFire[i];
                if ( fr->status )
                {
                    fr->main( 1 );
                }
            }
            worldman->SetActiveLayer( 0 );
        }
    }
    return 0;
}
#endif

/*
================
ccGimSymbol::objMain
================
*/
#ifdef NON_MATCHING // 0045aed0 objMain__11ccGimSymbolFv OPEN: not reconstructed; two inline sqc2 $vf0 vector clears (no C spelling, AGENTS.md wall)
unsigned char ccGimSymbol::objMain()
{
    float lmat[4][4];                        // sp+80
    float expSpd[4];                         // sp+64
    float expPos[4];                         // sp+48
    // TODO
}
#endif


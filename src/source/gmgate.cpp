// gmgate.cpp -- ccChgate: the chaos gate gimmick, its rings' animation and its sound cues

#include <math.h>

#include "source/gmgate.h"
#include "source/book.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/entctrl.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/roottown.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

static ccChgate *chgate;    // the chaos gate ccEntryGimGate created

static void chaosGateInfluence( ccChar *p );

#ifdef NON_MATCHING
extern "C" void sceVu0CopyVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );   // libvu0: stand-in for sce.h
#endif

/*
================
ccSetChaosGate
================
*/
#ifdef NON_MATCHING // 00458df0 ccSetChaosGate__Fv
extern ccEntryCtrl *g_entCtrl;  // evmng.cpp: stand-in until a header declares it

void ccSetChaosGate()
{
    ccEntryParam ep;
    float ldirc[4];
    ccDummyPosChunk *dmy;

    dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunkAdrsF( "DMY_gate", 0 );
    ldirc[0] = 0.0f;
    ldirc[1] = 0.0f;
    ldirc[2] = DEG2RAD( -32768 );
    sceVu0CopyVector( ep.pos, dmy->pos );
    sceVu0CopyVector( ep.dirc, ldirc );
    ep.id = 16;
    ep.type = 1;
    ep.area = 0;
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;
    g_entCtrl->entryObject( &ep );
}
#endif

/*
================
ccEntryGimGate
================
*/
ccChar *ccEntryGimGate( ccEntry *ent )
{
    ccChgate *rtgt;

    rtgt = new ccChgate( ent );
    chgate = rtgt;
    return rtgt;
}

/*
================
ccDestChaosGate
================
*/
static void ccDestChaosGate( ccEntryObj *obj )
{
    ccChgate *gw;

    gw = (ccChgate *)obj;
    delete gw->anm1;
    delete gw->clump1;
}

/*
================
ccChgate::ccChgate
================
*/
#ifdef NON_MATCHING // 00458f60 __ct__8ccChgateFP7ccEntry
// Parked: retail expands an inline ccClump( ccClumpChunk * ) constructor (it would belong in
// libcc3d.h). ccClumpX stands in for it here.
struct ccClumpX : public ccClump
{
    ccClumpX( ccClumpChunk *chunk ) { Init( chunk ); }
};

ccChgate::ccChgate( ccEntry *ent )
{
    ccEntryParam *lep;

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    sceVu0CopyVector( dirc, lep->dirc );
    gimId = lep->id;
    SetBaseParam( ccGetGimmickParam( 16 ) );
    affectFunc = chaosGateInfluence;
    gateSw = 0;
    seCnt = 0;
    anm1end = 0;
    ccsc = ent->ccsc;
    clump = new ccClumpX( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_xmgtwav0", 0 ) );
    anm = new ccAnm;
    anm->SetLightEnv( (ccAnmOption)1 );
    anm->ApplyClump( clump, ccsc );
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_xmgtcir1", 0 ), 0 );
    anm->SetFogSw( 0 );
    clump1 = new ccClumpX( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_xmgtcir0", 0 ) );
    anm1 = new ccAnm;
    anm1->SetLightEnv( (ccAnmOption)1 );
    anm1->ApplyClump( clump1, ccsc );
    anm1->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_xmgtcir2", 0 ), 0 );
    anm1->SetFogSw( 0 );
    sceVu0CopyVector( gatePos, pos );
    sceVu0CopyVector( gateDirc, dirc );
    destFunc = ccDestChaosGate;
}
#endif

/*
================
ccChgate::main
================
*/
#ifdef NON_MATCHING // 00459280 main__8ccChgateFv
// Parked: retail expands two inline ccAnm animate helpers (they belong in libccs2.h): one that
// steps an animation if it has one, and one that returns _AnimateForward's result, 0 without an
// animation. AnimateX and AnimateY stand in for them.
// sqrt has no declaration in math.h yet.
extern "C" double sqrt( double x );

inline void AnimateX( ccAnm *anm )
{
    if ( anm->anmIndex )
    {
        anm->_AnimateForward( anm->frameSpd );
    }
}

inline int AnimateY( ccAnm *anm )
{
    return anm->anmIndex == 0 ? 0 : anm->_AnimateForward( anm->frameSpd );
}

unsigned char ccChgate::main()
{
    float l;

    gateAnm();
    ccTransPosW2P( posP, pos );
    l = sqrt( posP[0] * posP[0] + posP[1] * posP[1] + posP[2] * posP[2] );
    if ( l < 4500.0f )
    {
        AnimateX( anm );
        anm->SetMatrix_PosRotZYX( pos, dirc );
        worldman->SetActiveLayer( 5 );
        Draw();
        if ( gateSw )
        {
            anm1end = AnimateY( anm1 ) != 0;
            anm1->SetMatrix_PosRotZYX( pos, dirc );
            anm1->Draw();
        }
        worldman->SetActiveLayer( 0 );
    }
    return 0;
}
#endif

/*
================
ccChgate::gateAnm
================
*/
void ccChgate::gateAnm()
{
    // 0 is closed, 4 waits for chaosGateInfluence to move the gate on
    switch ( gateSw )
    {
    case 0:
        break;
    case 1:
        anm1->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_xmgtcir2", 0 ), 0 );
        gateSw++;
        seCnt = 0;
        break;
    case 2:
        if ( anm1end )
        {
            anm1end = 0;
            gateSw++;
        }
        if ( seCnt++ == 30 )
        {
            ccSeOn3D( 71, pos );
        }
        break;
    case 3:
        anm1->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_xmgtcir3", 0 ), 0 );
        gateSw++;
        break;
    case 4:
        break;
    case 5:
        anm1->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_xmgtcir4", 0 ), 0 );
        gateSw++;
        ccSeOn3D( 72, pos );
        break;
    case 6:
        if ( anm1end )
        {
            anm1end = 0;
            gateSw = 0;
        }
        break;
    }
}

/*
================
chaosGateInfluence
================
*/
static void chaosGateInfluence( ccChar *p )
{
    ccChgate *gt;

    gt = (ccChgate *)p;
    switch ( gt->affectType )
    {
    case 11:
        if ( gt->gateSw == 0 )
        {
            gt->gateSw = 1;
        }
        else
        {
            gt->gateSw = 3;
        }
        break;
    case 0:
        gt->gateSw = 5;
        break;
    }
}

/*
================
ccGetChgatePosDirc
================
*/
#ifdef NON_MATCHING // 004595d0 ccGetChgatePosDirc__FPfPf
void ccGetChgatePosDirc( float *p, float *d )
{
    sceVu0CopyVector( p, chgate->pos );
    sceVu0CopyVector( d, chgate->dirc );
}
#endif


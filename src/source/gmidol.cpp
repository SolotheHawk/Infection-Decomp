// gmidol.cpp -- ccGimIdol: the idol gimmick, its motions and its box radiate effect

#include "source/gmidol.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

// each idol's motions, indexed by idolId and actNum
static char idolAnimTbl[7][3][30] =
{
    { "ANM_xgsanut0", "ANM_xgsadwn0", "ANM_xgsanut1" },
    { "ANM_xgsfnut0", "ANM_xgsfdwn0", "ANM_xgsfnut1" },
    { "ANM_xgswnut0", "ANM_xgswdwn0", "ANM_xgswnut1" },
    { "ANM_xgslnut0", "ANM_xgsldwn0", "ANM_xgslnut1" },
    { "ANM_xgsenut0", "ANM_xgsedwn0", "ANM_xgsenut1" },
    { "ANM_xgsdnut0", "ANM_xgsddwn0", "ANM_xgsdnut1" },
    { "ANM_xgstnut0", "ANM_xgstdwn0", "ANM_xgstnut1" },
};

/*
================
ccEntryGimIdol
================
*/
ccChar *ccEntryGimIdol( ccEntry *ent )
{
    ccGimIdol *gw;

    gw = new ccGimIdol( ent );
    return gw;
}

/*
================
ccDestGimIdol
================
*/
static void ccDestGimIdol( ccEntryObj *obj )
{
    ccGimIdol *gw;

    gw = (ccGimIdol *)obj;
    if ( gw->boxRadiate )
    {
        delete gw->boxRadiate;
    }
}

/*
================
ccGimIdol::ccGimIdol
================
*/
#ifdef NON_MATCHING // 004596a0 __ct__9ccGimIdolFP7ccEntry
// Parked: retail expands an inline ccClump( ccClumpChunk * ) constructor (it would belong in
// libcc3d.h; ccClumpX stands in for it), and sceVu0CopyVector has no declaration in sce.h yet.
extern "C" void sceVu0CopyVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );

struct ccClumpX : public ccClump
{
    ccClumpX( ccClumpChunk *chunk ) { Init( chunk ); }
};

ccGimIdol::ccGimIdol( ccEntry *ent )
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
    idolId = gimId - 38;
    SetBaseParam( ccGetGimmickParam( gimId ) );
    effsw = 1;
    switch ( entParam.param[2] )
    {
    case -1:
        actNum = 0;
        break;
    case 0:
        actNum = 2;
        effsw = 0;
        deleteCmnd( 1 );
        break;
    }
    lccsc = ent->ccsc;
    ccsc = lccsc;
    lclump = new ccClumpX( (ccClumpChunk *)lccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    clump = lclump;
    lanm = new ccAnm;
    anm = lanm;
    lanm->ApplyClump( lclump, lccsc );
    lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunkAdrsF( idolAnimTbl[idolId][actNum], 0 ), 0 );
    boxRadiate = entryBoxRadiate( this );
    destFunc = ccDestGimIdol;
}
#endif

/*
================
ccGimIdol::main
================
*/
#ifdef NON_MATCHING // 00459920 main__9ccGimIdolFv
unsigned char ccGimIdol::main()
{
    // TODO
}
#endif


// gmidol.cpp -- ccGimIdol: the idol gimmick, its motions and its box radiate effect

#include "source/gmidol.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "source/sndlib.h"
#include "source/effect.h"
#include "sdk/libvu0.h"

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

// invented names: the light over an idol's statue, and the dust ring its opening throws up (MW records no
// locals of inline helpers, and ccGimIdol::main's vectors and matrix are in no debug list)
static inline void gimIdolStatue( ccGimIdol *gw )
{
    float lposp[4];
    float lofs[4];
    float lmat[4][4];

    sceVu0CopyVector( lposp, gw->pos );
    lofs[0] = 0.0f;
    lofs[1] = 800.0f;
    lofs[2] = -530.0f;
    lofs[3] = 1.0f;
    sceVu0UnitMatrix( lmat );
    sceVu0RotMatrix( lmat, lmat, gw->dirc );
    sceVu0ApplyMatrix( lofs, lmat, lofs );
    sceVu0AddVector( lofs, lposp, lofs );
    effStatueOfGod( lofs, &gw->effsw );
}

static inline void gimIdolDust( ccGimIdol *gw )
{
    float lofs[4];

    ccVu0ClearVector( lofs );
    lofs[1] = 800.0f;
    lofs[2] = -530.0f;
    ccEnemyEffDustRing( gw, lofs, 4.0f, 100.0f, 8, 30, 132 );
}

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
    bParam = base;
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
    lclump = new ccClump( (ccClumpChunk *)lccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    clump = lclump;
    lanm = anm = new ccAnm;
    lanm->ApplyClump( lclump, lccsc );
    lanm->SetAnm( (ccAnmChunk *)lccsc->GetChunkAdrsF( idolAnimTbl[idolId][actNum], 0 ), 0 );
    boxRadiate = entryBoxRadiate( this );
    destFunc = ccDestGimIdol;
}

/*
================
ccGimIdol::main
================
*/
#ifdef NON_MATCHING // 00459920 main__9ccGimIdolFv OPEN: 4 of 267 words, order only: retail loads ccEnemyEffDustRing's radius (f13) before its scale (f12) (AGENTS.md, inline context)
unsigned char ccGimIdol::main()
{
    if ( freezeFlag )
    {
        return 0;
    }
    boxRadiate->main();
    if ( initFlag )
    {
        if ( effsw == 1 )
        {
            gimIdolStatue( this );
        }
        initFlag = 0;
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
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
            if ( idolId == 6 )
            {
                ccSeOn3D( 164, pos );
                effRemoveTrap( pos, -1, -1 );
            }
            else
            {
                ccSeOn3D( 73, pos );
                effOpenBox( pos );
                boxRadiate->radFlag = 1;
            }
            deleteCmnd( 1 );
            g_entCtrl->deleteEventEntry( &entParam );
            entParam.param[2] = 0;
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( idolAnimTbl[idolId][1] ), 0 );
            anmFlag = 0;
            break;
        default:
            if ( actCnt == 100 )
            {
                ccSeOn3D( 56, pos );
                effsw = 0;
            }
            if ( actCnt > 100 && !( actCnt & 1 ) )
            {
                gimIdolDust( this );
            }
            if ( anmFlag )
            {
                actNum = 2;
                actCnt = 0;
            }
            break;
        }
        break;
    case 2:
        switch ( actCnt++ )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( idolAnimTbl[idolId][2] ), 0 );
            break;
        }
        break;
    }
    anmFlag = anm->AnimateForward();
    anm->SetMatrix_PosRotZYX( pos, dirc );
    Draw();
    return 0;
}
#endif


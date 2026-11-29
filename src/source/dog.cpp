// dog.cpp -- ccDog: the dog gimmick that runs between its marker points in the town

#include "source/dog.h"
#include <math.h>
#include <stdlib.h>

#include "source/calc.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/hit.h"
#include "source/mother.h"
#include "source/camera.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "source/roottown.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/libhit.h"

// the dog's motions: idle, idle 2, run, walk
static char *inuAnmTbl[4] =
{
    "ANM_cdg1nut0",
    "ANM_cdg1nut1",
    "ANM_cdg1run0",
    "ANM_cdg1wal0",
};

// the dummy markers each dog walks between, in order (the table ends in 0)
static char *markerTbl1[] =
{
    "DMY_marker46",
    "DMY_marker45",
    "DMY_marker44",
    "DMY_marker09",
    "DMY_marker46",
    "DMY_marker67",
    "DMY_marker10",
    "DMY_marker49",
    "DMY_marker67",
    0,
};

static char *markerTbl2[] =
{
    "DMY_marker03",
    "DMY_marker06",
    "DMY_marker48",
    "DMY_marker47",
    "DMY_marker08",
    "DMY_marker07",
    "DMY_marker05",
    "DMY_marker04",
    0,
};

static char *markerTbl3[] =
{
    "DMY_marker18",
    "DMY_marker19",
    "DMY_marker20",
    0,
};

static char *markerTbl4[] =
{
    "DMY_marker26",
    "DMY_marker27",
    "DMY_marker28",
    "DMY_marker29",
    "DMY_marker28",
    "DMY_marker27",
    0,
};

// each dog's marker table
static char **markPosTbl[4] =
{
    markerTbl1,
    markerTbl2,
    markerTbl3,
    markerTbl4,
};

int ccDog::inuNum;
static ccDog *inuPtr;    // the dog whose motion note is being processed

static void dogAction( ccChar *p );
static void inuCheckNote( ccAnmNote *note );

/*
================
ccEntryDog
================
*/
ccChar *ccEntryDog( ccEntry *ent )
{
    ccDog *inu;

    inu = new ccDog( ent );
    return inu;
}

/*
================
ccDog::ccDog
================
*/
ccDog::ccDog( ccEntry *ent )
{
    ccDummyPosChunk *dmy;
    int npcNum;
    ccEntryParam *lep;

    inuNum++;
    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    sceVu0CopyVector( dirc, lep->dirc );
    affectFunc = dogAction;
    npcNum = lep->id;
    SetBaseParam( ccGetNpcParam( npcNum ) );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 65.0f;
    bodyHit.height = 120.0f;
    bodyHit.type = 2;
    bodyHit.mask2 = 0x40000001;
    bodyHit.HitEnable();
    anmTbl = inuAnmTbl;
    ccsc = ent->ccsc;
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    anm = new ccAnm;
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[0], 0 ), 0 );
    anm->SetNoteProcess( inuCheckNote );
    actNum = actNumOld = 3;
    actChange = -1;
    actProcess = 0;
    bodyHitFlag = 0;
    bodyHitCnt = 0;
    actCnt = 0;
    markPos = markPosTbl[lep->param[0]];
    markPosRes = markPos;
    markPosOld = markPos;
    markPos++;
    dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( *markPos );
    sceVu0CopyVector( nextPos, dmy->pos );
    dirc[2] = ccGetDirc( pos, nextPos );
}

/*
================
ccDog::main
================
*/
unsigned char ccDog::main()
{
    ccTransPosW2P( posP, pos );
    switch ( actNum )
    {
    case 3:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[2], 0 ), 0 );
            actProcess++;
            break;
        }
        move();
        break;
    case 1:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[1], 0 ), 0 );
            actProcess++;
            break;
        }
        ccSetDirc( &dirc[2], plDirc, 64 );
        break;
    case 2:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[0], 0 ), 0 );
            actProcess++;
            break;
        }
        ccSetDirc( &dirc[2], plDirc, 64 );
        break;
    case 4:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[3], 0 ), 0 );
            actProcess++;
            break;
        }
        move();
        break;
    case 5:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[1], 0 ), 0 );
            actProcess++;
            actCnt = 0;
            break;
        case 1:
            if ( actCnt > 100 )
            {
                actProcess++;
            }
            actCnt++;
            break;
        case 2:
            switch ( actChange )
            {
            case 4:
                actNum = 4;
                actProcess = 0;
                break;
            case 3:
                actNum = 3;
                actProcess = 0;
                break;
            }
            break;
        }
        break;
    }
    if ( plDist < 300.0f )
    {
        bodyHit.mask2 = 0x40000001;
    }
    else
    {
        bodyHit.mask2 = 1;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    if ( bodyHit.CollisionDetection() )
    {
        sceVu0AddVector( pos, pos, bodyHit.offset );
        sceVu0AddVector( posP, posP, bodyHit.offset );
        sceVu0CopyVector( bodyHit.pos, pos );
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else
    {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }
    anm->Animate();
    anm->SetMatrix_PosRotZYX( pos, dirc );
    inuPtr = this;
    anm->NoteProcess();
    Draw();
    actNumOld = actNum;
    return 0;
}

/*
================
ccDog::move
================
*/
void ccDog::move()
{
    float ds;
    float deg;
    unsigned short deg0;
    unsigned short deg1;
    char **markPosOld2;
    float tp[4];

    ds = ccGetDist3D( pos, nextPos );
    deg = ccGetDirc( pos, nextPos );
    deg0 = RAD2DEG( dirc[2] );
    deg1 = RAD2DEG( deg );
    deg0 += ccGetDircChg( deg0, deg1, 256 );
    dirc[2] = DEG2RAD( deg0 );
    if ( (unsigned short)( deg1 - deg0 + 4096 ) < 8192 )
    {
        if ( ds > 80.0f && posCnt < 121 )
        {
            if ( bodyHitFlag )
            {
                if ( bodyHitCnt < 40 )
                {
                    deg -= 0.5f;
                }
                else if ( bodyHitCnt < 100 && bodyHitCnt >= 60 )
                {
                    deg += 0.5f;
                }
                else if ( bodyHitCnt >= 120 )
                {
                    bodyHitCnt = 0;
                }
            }
            if ( actNum == 4 )
            {
                pos[0] += 1.5f * sinf( deg );
                pos[1] -= 1.5f * cosf( deg );
            }
            else
            {
                pos[0] += 12.0f * sinf( deg );
                pos[1] -= 12.0f * cosf( deg );
            }
        }
        else
        {
            if ( ds < 80.0f )
            {
                ccDummyPosChunk *dmy;

                if ( rand() & 1 )
                {
                    if ( actNum != 4 )
                    {
                        actNum = 5;
                        actChange = 4;
                        actProcess = 0;
                    }
                }
                else
                {
                    if ( actNum != 3 )
                    {
                        actNum = 5;
                        actChange = 3;
                        actProcess = 0;
                    }
                }
                markPosOld = markPos;
                markPos++;
                if ( *markPos == 0 )
                {
                    markPos = markPosRes;
                }
                dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( *markPos );
                sceVu0CopyVector( nextPos, dmy->pos );
            }
            else
            {
                ccDummyPosChunk *dmy;

                markPosOld2 = markPos;
                markPos = markPosOld;
                markPosOld = markPosOld2;
                dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( *markPos );
                sceVu0CopyVector( nextPos, dmy->pos );
            }
            posCnt = 0;
        }
    }
    ccTransPosW2M( tp, pos );
    pos[2] = ccLandHitCheck( tp, 0x20000002 );
    hitAttribute = checkHitResultAttlibute();
    if ( posCnt == 120 )
    {
        ds = pos[0] - oldPos[0];
        if ( ds > 50.0f || ds < -50.0f )
        {
            posCnt = 0;
        }
        ds = pos[1] - oldPos[1];
        if ( ds > 50.0f || ds < -50.0f )
        {
            posCnt = 0;
        }
        ds = pos[2] - oldPos[2];
        if ( ds > 50.0f || ds < -50.0f )
        {
            posCnt = 0;
        }
    }
    if ( posCnt == 0 )
    {
        sceVu0CopyVector( oldPos, pos );
    }
    posCnt++;
}

/*
================
ccEntryDogAtMarker

invented name: enters one dog at the first marker of its table (retail
inlines it four times into ccSetDog)
================
*/
static inline void ccEntryDogAtMarker( int id )
{
    ccEntryParam ep;
    ccDummyPosChunk *dmy;

    ccEntryParamClear( &ep );
    ep.type = 2;
    ep.id = id;
    ep.area = 0;
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;
    ep.param[0] = ccDog::inuNum;
    dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( markPosTbl[ccDog::inuNum][0] );
    sceVu0CopyVector( ep.pos, dmy->pos );
    g_entCtrl->entryObject( &ep );
}

/*
================
ccSetDog
================
*/
void ccSetDog()
{
    if ( game->area == 0 )
    {
        switch ( game->town )
        {
        case 1:
            ccDog::inuNum = 0;
            ccEntryDogAtMarker( 141 );
            ccEntryDogAtMarker( 142 );
            ccEntryDogAtMarker( 143 );
            ccEntryDogAtMarker( 144 );
            break;
        }
    }
}

/*
================
dogAction
================
*/
static void dogAction( ccChar *p )
{
    ccDog *inu;

    inu = (ccDog *)p;
    switch ( inu->affectType )
    {
    case 15:
        inu->actNum = 2;
        inu->actProcess = 0;
        break;
    case 14:
        inu->actNum = 1;
        inu->actProcess = 0;
        break;
    case 0:
        inu->actNum = 4;
        inu->actProcess = 0;
        break;
    }
}

/*
================
inuCheckNote
================
*/
static void inuCheckNote( ccAnmNote *note )
{
    switch ( note->event )
    {
    case 1:
    case 2:
        if ( note->param )
        {
            ccSeSetParamInu( note->param, inuPtr );
        }
        if ( note->param == 1 )
        {
            inuPtr->effect();
        }
        break;
    }
}

/*
================
ccDog::effect
================
*/
#ifdef NON_MATCHING // 0050a2e0 effect__5ccDogFv OPEN: s is cleared by one inline "sqc2 $vf0" vector store (no C spelling, AGENTS.md wall); the rest of the body is in place
void ccDog::effect()
{
    int c;
    ccObj *op;
    float p[4];
    sceVu0FVECTOR s;
    float m[4][4];

    if ( transparency > 0.05f && actNum == 3 )
    {
        c = 1;
        speed = 10.0f;
        sceVu0UnitMatrix( m );
        sceVu0RotMatrixZ( m, m, dirc[2] );
        op = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 fl leg2", 0, 0 );
        sceVu0CopyVector( p, pos );
        p[3] = 1.0f;
        s[0] = 0.0f;
        s[1] = 0.0f;
        s[2] = 0.0f;
        s[3] = 1.0f;
        s[1] = 0.1f * ( 0.075f * ( -1.0f * speed ) * (float)( 10 - rand() % 5 ) );
        sceVu0ApplyMatrix( s, m, s );
        effSmoke( p, s, 3.0f, 10, c, 512, 32 );
    }
}
#endif

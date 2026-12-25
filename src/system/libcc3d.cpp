// libcc3d.cpp -- the 3D object library: textures, CLUTs, coordinates, cameras, lights, models, effects and clumps

#include <math.h>
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/sysblt.h"
#include "system/sysmem.h"
#include "system/syshelper.h"
#include "system/sysframe.h"
#include "system/libhit.h"
#include "system/shadow.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "sdk/libvu0.h"

// the SDK's TEX0 register packer (written from the SDK's documented interface: no SDK headers are available)
#define SCE_GS_SET_TEX0( tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld ) \
    ( (unsigned long)( tbp0 ) | ( (unsigned long)( tbw ) << 14 ) | ( (unsigned long)( psm ) << 20 ) \
        | ( (unsigned long)( tw ) << 26 ) | ( (unsigned long)( th ) << 30 ) | ( (unsigned long)( tcc ) << 34 ) \
        | ( (unsigned long)( tfx ) << 35 ) | ( (unsigned long)( cbp ) << 37 ) | ( (unsigned long)( cpsm ) << 51 ) \
        | ( (unsigned long)( csm ) << 55 ) | ( (unsigned long)( csa ) << 56 ) | ( (unsigned long)( cld ) << 61 ) )

#define SCE_GS_SET_TEX1( lcm, mxl, mmag, mmin, mtba, l, k ) \
    ( (unsigned long)( lcm ) | ( (unsigned long)( mxl ) << 2 ) | ( (unsigned long)( mmag ) << 5 ) \
        | ( (unsigned long)( mmin ) << 6 ) | ( (unsigned long)( mtba ) << 9 ) | ( (unsigned long)( l ) << 19 ) \
        | ( (unsigned long)( k ) << 32 ) )
#define SCE_GS_SET_CLAMP( wms, wmt, minu, maxu, minv, maxv ) \
    ( (unsigned long)( wms ) | ( (unsigned long)( wmt ) << 2 ) | ( (unsigned long)( minu ) << 4 ) \
        | ( (unsigned long)( maxu ) << 14 ) | ( (unsigned long)( minv ) << 24 ) | ( (unsigned long)( maxv ) << 34 ) )

// GS pixel storage format and clamp mode (the SDK's names)
#define SCE_GS_PSMT8    19
#define SCE_GS_CLAMP    1

// invented names: the bits of a ccTexChunkDesc's and a ccClutChunkDesc's flag word
#define CC_TEX_DESC_FLAGS   0x1d
#define CC_TEX_DESC_CLAMP   0x10
#define CC_TEX_DESC_NOBLT   0x40
#define CC_CLUT_DESC_FLAGS  0x05

// invented name: the chunk flag bits DelBltData drops
#define CC_BLT_FLAGS        0x03

/*
================
ccBltData::ccBltData
================
*/
// ccBltData's inline constructor and destructor (retail's merged copies of both sit in this unit). sysblt.cpp
// defines the destructor a second time; both belong in sysblt.h. Retail never schedules the merged
// out-of-line copy of an inline function, so scheduling is off over their definitions
// RULE-EXCEPTION: R17, PROVISIONAL-PRAGMA: ccBltData::ccBltData and ccBltData::~ccBltData (AGENTS.md; may be revoked)
#pragma schedule off
inline ccBltData::ccBltData()
{
}

/*
================
ccBltData::~ccBltData
================
*/
inline ccBltData::~ccBltData()
{
    if ( dupFlag )
    {
        ccFree( dataAdrs );
    }
}
#pragma schedule reset

// pi, as the engine writes it (invented name)
#define CC_PI   3.14159265f

// invented names: ccModel::SetUV's mask bits
#define CC_UV_KEEP_U        0x01
#define CC_UV_KEEP_V        0x02

// invented names: the bits of a TEST register ccModel changes (its ZTE bit; the alpha test fields, set to
// pass nothing and so write no depth, or to GEQUAL), and the value ccModel::Init starts from
#define CC_TEST_ZTE         0x10000
#define CC_TEST_ALPHA       0x300f
#define CC_TEST_ALPHA_NOZ   0x1001
#define CC_TEST_ALPHA_Z     0x100b
#define CC_TEST_DEFAULT     0x50000

// invented names: ccModel::type's bits without a bounding box, and the dup bits
#define CC_MODEL_NOBBOX     0x06
#define CC_DUP_BBOX         0x20
#define CC_DUP_OBJTBL       0x40
#define CC_DUP_MODELS       0x4000
#define CC_DUP_OBJS         0x8000

// invented names: ccMmat::dupFlag's bits
#define CC_DUP_VERTEX       0x0001
#define CC_DUP_NORMAL       0x0002
#define CC_DUP_COLOR        0x0004
#define CC_DUP_ST           0x0008
#define CC_DUP_CSBONE       0x000f
#define CC_DUP_DMATAG       0x0100
#define CC_DUP_MATERIAL     0x2000

// invented names: ccObj::dispSW, the transparency below which an object is not drawn, and ccObjChunk::succession bits
#define CC_OBJ_DISP         3
#define CC_OBJ_TP_MIN       0.0078125f
#define CC_TP_OPAQUE        0.9921875f
#define CC_CHUNK_TP_INHERIT 0x01
#define CC_CHUNK_PART       0x02

// invented names: ccObj::Draw's flags: the model and the shadow are to be drawn
#define CC_DRAW_MODEL       0x01
#define CC_DRAW_SHADOW      0x02

#define SCE_GS_SET_PRIM( prim, iip, tme, fge, abe, aa1, fst, ctxt, fix ) \
    ( (unsigned long)( prim ) | ( (unsigned long)( iip ) << 3 ) | ( (unsigned long)( tme ) << 4 ) \
        | ( (unsigned long)( fge ) << 5 ) | ( (unsigned long)( abe ) << 6 ) | ( (unsigned long)( aa1 ) << 7 ) \
        | ( (unsigned long)( fst ) << 8 ) | ( (unsigned long)( ctxt ) << 9 ) | ( (unsigned long)( fix ) << 10 ) )
#define SCE_GS_PRIM_TRISTRIP    4

// invented names: the CCS chunk type tags
#define CC_CCS_CLUMP    0x900
#define CC_CCS_OBJECT   0x100
#define CC_CCS_BLTGRP   0x1000
#define CC_CCS_PART     0xd00
#define CC_CCS_EFFECT   0xe00

// invented names: ccEffObj::pat past the last pattern, and just restarted
#define CC_EFF_PAT_END      0xffff
#define CC_EFF_PAT_START    0xfffe

// invented name: a light no brighter than this lights nothing
#define CC_LIGHT_MIN_INTENSITY  0.0078125f

/*
================
ccShadowModel::ccShadowModel
================
*/
// defined here and not in shadow.h: see the declaration there
inline ccShadowModel::ccShadowModel( ccModelChunk *chunk ) : ccModel( chunk ) {}

ccBltGrpChunk *ccBltGrpChunk::root;

/*
================
ccTex::Set
================
*/
inline void ccTex::Set( ccTexChunk *chunk )
{
    texChunk = chunk;
    if ( chunk && chunk->clutIndex )
    {
        clutChunk = (ccClutChunk *)ccIndexChunk( chunk->clutIndex );
    }
    else
    {
        clutChunk = 0;
    }
    dupFlag = 0;
}

/*
================
ccTex::SetTexChunk
================
*/
inline void ccTex::SetTexChunk( ccTexChunk *chunk )
{
    texChunk = chunk;
    if ( texChunk->clutIndex && texChunk->clutIndex->chunk != CC_CHUNK_UNSET )
    {
        clutChunk = (ccClutChunk *)ccIndexChunk( texChunk->clutIndex );
    }
}

/*
================
ccModel::ChangeClut
================
*/
inline void ccModel::ChangeClut( ccClutChunk *clutChunk, ccMaterialChunk *check )
{
    int i;

    for ( i = 0; i < useMatNum; i++ )
    {
        if ( check == useMatTbl[i]->chunk )
        {
            useMatTbl[i]->tex.clutChunk = clutChunk;
        }
    }
}

/*
================
ccModel::ChangeTex
================
*/
inline void ccModel::ChangeTex( ccTexChunk *texChunk, ccMaterialChunk *check )
{
    int i;

    for ( i = 0; i < useMatNum; i++ )
    {
        if ( check == useMatTbl[i]->chunk )
        {
            useMatTbl[i]->tex.SetTexChunk( texChunk );
        }
    }
}

/*
================
ccMmat::ccMmat
================
*/
// ccMmat's inline constructor (retail has only the merged out-of-line copy, which it never schedules)
// RULE-EXCEPTION: R17, PROVISIONAL-PRAGMA: ccMmat::ccMmat (AGENTS.md; may be revoked)
#pragma schedule off
inline ccMmat::ccMmat()
{
}
#pragma schedule reset

/*
================
ccModel::DuplicateBbox
================
*/
inline void ccModel::DuplicateBbox()
{
    ccBbox *old;

    old = bbox;
    bbox = new ccBbox;
    *bbox = *old;
    if ( dupFlag & CC_DUP_BBOX )
    {
        delete old;
    }
    dupFlag |= CC_DUP_BBOX;
}

/*
================
ccModel::CheckBoundingBox
================
*/
inline int ccModel::CheckBoundingBox( float (*lwMatrix)[4] )
{
    sceVu0FMATRIX localScreen;

    if ( bbox )
    {
        sceVu0MulMatrix( localScreen, ccLayer::active->view->world_screen, lwMatrix );
        if ( !_ccCheckBoundingBoxEx( bbox->vertex, ccLayer::active->view, localScreen,
                                     (int)mc0_CheckBoundingBox >> 3 ) )
        {
            return 0;
        }
        return 1;
    }
    return 1;
}

/*
================
ccModel::SetBoneObjTbl
================
*/
inline void ccModel::SetBoneObjTbl( ccCoord * *tbl, unsigned int num )
{
    if ( type & 4 )
    {
        objTbl = tbl;
        objNum = num;
    }
}

/*
================
ccObj::SetBoneObjTbl
================
*/
inline void ccObj::SetBoneObjTbl( ccCoord * *tbl, unsigned int num )
{
    if ( model )
    {
        model->SetBoneObjTbl( tbl, num );
    }
}

/*
================
ccCam::~ccCam
================
*/
// ccCam's inline destructor (retail has only the merged out-of-line copy, which it never schedules). It stands
// here and not in libcc3d.h: from the header it moves the argument loads in EVENTAREA02's constructor
// RULE-EXCEPTION: R17, PROVISIONAL-PRAGMA: ccCam::~ccCam (AGENTS.md; may be revoked)
#pragma schedule off
inline ccCam::~ccCam()
{
}
#pragma schedule reset

ccCam defaultCamera;
ccDistantLight defaultDistantLight;

/*
================
ccBltGrpChunk::ccBltGrpChunk
================
*/
// inline constructor (retail has no out-of-line copy; SearchChunk expands it)
inline ccBltGrpChunk::ccBltGrpChunk( ccChunkIndex *index )
{
    texRoot = 0;
    clutRoot = 0;
    name[0] = index->name[0];
    next = root;
    root = this;
}

/*
================
ccSpadFree
================
*/
// invented name: gives back the scratch-pad stack from p up
inline void ccSpadFree( void *p )
{
    ccSys->spadAdrs = (unsigned int)p;
}

/*
================
ccClutChunk::Init
================
*/
void ccClutChunk::Init( ccChunkIndex *index, ccClutChunkDesc *desc )
{
    this->index = index;
    bltData = 0;
    bltGrpChunk = 0;
    dupBltData = 0;
    dupGrpChunk = 0;
    *(unsigned long *)&tex0 = SCE_GS_SET_TEX0( 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 );
    SetBltData( desc );
}

/*
================
ccClutChunk::~ccClutChunk
================
*/
ccClutChunk::~ccClutChunk()
{
    if ( dupBltData && bltData )
    {
        delete bltData;
    }
    if ( dupGrpChunk && bltGrpChunk )
    {
        bltGrpChunk->DelChunk( this );
    }
}

/*
================
ccClutChunk::AddBltGrp
================
*/
void ccClutChunk::AddBltGrp( ccChunkIndex *index )
{
    bltGrpChunk = ccBltGrpChunk::SearchChunk( index );
    bltGrpChunk->AddChunk( this );
    dupGrpChunk = 1;
}

/*
================
ccClutChunk::SetBltData
================
*/
void ccClutChunk::SetBltData( ccClutChunkDesc *desc )
{
    if ( desc->psm == SCE_GS_PSMT8 )
    {
        w = 16;
        h = 16;
    }
    else
    {
        w = 8;
        h = 2;
    }
    flag = desc->flag & CC_CLUT_DESC_FLAGS;
    cpsm = desc->cpsm;
    psm = desc->psm;
    tex0.CPSM = desc->cpsm;
    if ( dupBltData && bltData )
    {
        delete bltData;
    }
    dupBltData = 1;
    bltData = new ccBltData;
    bltData->Init( 1, desc->cpsm, w, h );
    SetBuffAdrs( desc->pos.x, desc->pos.y );
}

/*
================
ccClutChunk::DelBltData
================
*/
void ccClutChunk::DelBltData()
{
    if ( bltData && dupBltData )
    {
        delete bltData;
    }
    bltData = 0;
    dupBltData = 0;
    flag &= ~CC_BLT_FLAGS;
}

/*
================
ccClutChunk::SetBuffAdrs
================
*/
void ccClutChunk::SetBuffAdrs( short fx, short fy )
{
    SetClutBase( ccGetBuffAdrs( cpsm, fx, fy ) );
}

/*
================
ccClutRoll::~ccClutRoll
================
*/
ccClutRoll::~ccClutRoll()
{
    ClearRollRange();
}

/*
================
ccClutRoll::ClearRollRange
================
*/
void ccClutRoll::ClearRollRange()
{
    if ( data )
    {
        ccFree( data );
        data = 0;
    }
    clutChunk = 0;
    start = 0;
    end = 0;
}

/*
================
ccTexChunk::Init
================
*/
void ccTexChunk::Init( ccChunkIndex *index, ccChunkIndex *clutIndex, ccTexChunkDesc *desc )
{
    this->index = index;
    this->clutIndex = clutIndex;
    bltData = 0;
    bltGrpChunk = 0;
    dupBltData = 0;
    dupGrpChunk = 0;
    SetBltData( desc );
}

/*
================
ccTexChunk::~ccTexChunk
================
*/
ccTexChunk::~ccTexChunk()
{
    if ( dupBltData && bltData )
    {
        delete[] bltData;
    }
    if ( dupGrpChunk && bltGrpChunk )
    {
        bltGrpChunk->DelChunk( this );
    }
}

/*
================
ccTexChunk::AddBltGrp
================
*/
void ccTexChunk::AddBltGrp( ccChunkIndex *index )
{
    bltGrpChunk = ccBltGrpChunk::SearchChunk( index );
    bltGrpChunk->AddChunk( this );
    dupGrpChunk = 1;
}

/*
================
ccTexChunk::SetBltData
================
*/
void ccTexChunk::SetBltData( ccTexChunkDesc *desc )
{
    unsigned short w;
    unsigned short h;
    int i;

    w = 1 << desc->tw;
    h = 1 << desc->th;
    flag = desc->flag & CC_TEX_DESC_FLAGS;
    this->w = w;
    this->h = h;
    mipmap = desc->mipmap;
    psm = desc->psm;
    aref = desc->aref;
    tw = desc->tw;
    th = desc->th;
    if ( desc->flag & CC_TEX_DESC_CLAMP )
    {
        *(unsigned long *)&clamp = SCE_GS_SET_CLAMP( SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0 );
    }
    else
    {
        *(unsigned long *)&clamp = 0;
    }
    if ( dupBltData && bltData )
    {
        delete[] bltData;
    }
    if ( ~desc->flag & CC_TEX_DESC_NOBLT )
    {
        bltData = new ccBltData[mipmap + 1];
        for ( i = 0; i <= mipmap; i++ )
        {
            bltData[i].Init( 0, desc->psm, w, h );
            w >>= 1;
            h >>= 1;
        }
        dupBltData = 1;
    }
    else
    {
        bltData = 0;
        dupBltData = 0;
    }
    SetBuffAdrs( desc->pos );
}

/*
================
ccTexChunk::DelBltData
================
*/
void ccTexChunk::DelBltData()
{
    if ( dupBltData && bltData )
    {
        delete[] bltData;
    }
    dupBltData = 0;
    bltData = 0;
    flag &= ~CC_BLT_FLAGS;
}

/*
================
ccTexChunk::SetBuffAdrs
================
*/
void ccTexChunk::SetBuffAdrs( short *buffAdrs )
{
    unsigned short w;
    unsigned int i;

    if ( bltData )
    {
        for ( i = 0; i <= mipmap; i++ )
        {
            bltData[i].SetBuffBase( buffAdrs[i] );
        }
    }
    w = 1 << tw;
    for ( i = 0; i <= mipmap; i++ )
    {
        switch ( i )
        {
        case 0:
            *(unsigned long *)&tex0 = SCE_GS_SET_TEX0( buffAdrs[0], ccGetTexTransW( psm, w ), psm, tw, th, 1, 0,
                                                       0, 0, 0, 0, 0 );
            *(unsigned long *)&tex1 = SCE_GS_SET_TEX1( 0, mipmap, 0, 0, 0, 0, 0 );
            *(unsigned long *)&miptbp1 = 0;
            break;
        case 1:
            miptbp1.TBP1 = buffAdrs[1];
            miptbp1.TBW1 = ccGetTexTransW( psm, w );
            break;
        case 2:
            miptbp1.TBP2 = buffAdrs[2];
            miptbp1.TBW2 = ccGetTexTransW( psm, w );
            break;
        case 3:
            miptbp1.TBP3 = buffAdrs[3];
            miptbp1.TBW3 = ccGetTexTransW( psm, w );
            break;
        }
        w >>= 1;
    }
}

/*
================
ccTexChunk::SetBuffAdrs
================
*/
void ccTexChunk::SetBuffAdrs( ccBuffPos *buffPos )
{
    int i;
    short buffAdrs[4];

    for ( i = 0; i <= mipmap; i++ )
    {
        buffAdrs[i] = ccGetBuffAdrs( psm, buffPos[i].x, buffPos[i].y );
    }
    SetBuffAdrs( buffAdrs );
}

/*
================
ccAnmChunk::~ccAnmChunk
================
*/
ccAnmChunk::~ccAnmChunk()
{
    int i;

    for ( i = 0; i < indexNum; i++ )
    {
        if ( indexTbl[i].ctrl )
        {
            switch ( indexTbl[i].ctrl->ccstag )
            {
            case 0x102:
            {
                ccAnmObjCtrl *ctrl = (ccAnmObjCtrl *)indexTbl[i].ctrl;

                if ( ctrl->trans != 0 && ctrl->flag.trans != 1 )
                {
                    ccFree( ctrl->trans );
                }
                if ( ctrl->rot != 0 && ctrl->flag.rot != 1 )
                {
                    ccFree( ctrl->rot );
                }
                if ( ctrl->scale != 0 && ctrl->flag.scale != 1 )
                {
                    ccFree( ctrl->scale );
                }
                if ( ctrl->tp != 0 && ctrl->flag.tp != 1 )
                {
                    ccFree( ctrl->tp );
                }
                delete ctrl;
                break;
            }
            case 0x202:
            {
                ccAnmMatCtrl *ctrl = (ccAnmMatCtrl *)indexTbl[i].ctrl;

                if ( ctrl->upos != 0 && ctrl->flag.upos != 1 )
                {
                    ccFree( ctrl->upos );
                }
                if ( ctrl->vpos != 0 && ctrl->flag.vpos != 1 )
                {
                    ccFree( ctrl->vpos );
                }
                delete ctrl;
                break;
            }
            case 0x603:
            {
                ccAnmDistantLightCtrl *ctrl = (ccAnmDistantLightCtrl *)indexTbl[i].ctrl;

                if ( ctrl->rot != 0 && ctrl->flag.rot != 1 )
                {
                    ccFree( ctrl->rot );
                }
                if ( ctrl->color != 0 && ctrl->flag.color != 1 )
                {
                    ccFree( ctrl->color );
                }
                if ( ctrl->intensity != 0 && ctrl->flag.intensity != 1 )
                {
                    ccFree( ctrl->intensity );
                }
                delete ctrl;
                break;
            }
            case 0x605:
            {
                ccAnmDirectLightCtrl *ctrl = (ccAnmDirectLightCtrl *)indexTbl[i].ctrl;

                if ( ctrl->trans != 0 && ctrl->flag.trans != 1 )
                {
                    ccFree( ctrl->trans );
                }
                if ( ctrl->rot != 0 && ctrl->flag.rot != 1 )
                {
                    ccFree( ctrl->rot );
                }
                if ( ctrl->color != 0 && ctrl->flag.color != 1 )
                {
                    ccFree( ctrl->color );
                }
                if ( ctrl->intensity != 0 && ctrl->flag.intensity != 1 )
                {
                    ccFree( ctrl->intensity );
                }
                if ( ctrl->farDownStart != 0 && ctrl->flag.farDownStart != 1 )
                {
                    ccFree( ctrl->farDownStart );
                }
                if ( ctrl->farDownEnd != 0 && ctrl->flag.farDownEnd != 1 )
                {
                    ccFree( ctrl->farDownEnd );
                }
                if ( ctrl->hotSpot != 0 && ctrl->flag.hotSpot != 1 )
                {
                    ccFree( ctrl->hotSpot );
                }
                if ( ctrl->fallOff != 0 && ctrl->flag.fallOff != 1 )
                {
                    ccFree( ctrl->fallOff );
                }
                delete ctrl;
                break;
            }
            case 0x607:
            {
                ccAnmSpotLightCtrl *ctrl = (ccAnmSpotLightCtrl *)indexTbl[i].ctrl;

                if ( ctrl->trans != 0 && ctrl->flag.trans != 1 )
                {
                    ccFree( ctrl->trans );
                }
                if ( ctrl->rot != 0 && ctrl->flag.rot != 1 )
                {
                    ccFree( ctrl->rot );
                }
                if ( ctrl->color != 0 && ctrl->flag.color != 1 )
                {
                    ccFree( ctrl->color );
                }
                if ( ctrl->intensity != 0 && ctrl->flag.intensity != 1 )
                {
                    ccFree( ctrl->intensity );
                }
                if ( ctrl->farDownStart != 0 && ctrl->flag.farDownStart != 1 )
                {
                    ccFree( ctrl->farDownStart );
                }
                if ( ctrl->farDownEnd != 0 && ctrl->flag.farDownEnd != 1 )
                {
                    ccFree( ctrl->farDownEnd );
                }
                if ( ctrl->hotSpot != 0 && ctrl->flag.hotSpot != 1 )
                {
                    ccFree( ctrl->hotSpot );
                }
                if ( ctrl->fallOff != 0 && ctrl->flag.fallOff != 1 )
                {
                    ccFree( ctrl->fallOff );
                }
                delete ctrl;
                break;
            }
            case 0x609:
            {
                ccAnmOmniLightCtrl *ctrl = (ccAnmOmniLightCtrl *)indexTbl[i].ctrl;

                if ( ctrl->trans != 0 && ctrl->flag.trans != 1 )
                {
                    ccFree( ctrl->trans );
                }
                if ( ctrl->color != 0 && ctrl->flag.color != 1 )
                {
                    ccFree( ctrl->color );
                }
                if ( ctrl->intensity != 0 && ctrl->flag.intensity != 1 )
                {
                    ccFree( ctrl->intensity );
                }
                if ( ctrl->farDownStart != 0 && ctrl->flag.farDownStart != 1 )
                {
                    ccFree( ctrl->farDownStart );
                }
                if ( ctrl->farDownEnd != 0 && ctrl->flag.farDownEnd != 1 )
                {
                    ccFree( ctrl->farDownEnd );
                }
                delete ctrl;
                break;
            }
            }
        }
    }
    ccFree( indexTbl );
    ccFree( parentTbl );
}

/*
================
ccBltGrpChunk::~ccBltGrpChunk
================
*/
ccBltGrpChunk::~ccBltGrpChunk()
{
    ccBltGrpChunk *chunk;
    ccBltGrpClutList *cnxt;
    ccBltGrpClutList *cnow;
    ccBltGrpTexList *tnxt;
    ccBltGrpTexList *tnow;

    tnow = texRoot;
    while ( tnow )
    {
        tnxt = tnow->next;
        delete tnow;
        tnow = tnxt;
    }
    cnow = clutRoot;
    while ( cnow )
    {
        cnxt = cnow->next;
        delete cnow;
        cnow = cnxt;
    }
    // original bug: unlinking a group that isn't the root sets nothing, and the walk stops only at it
    for ( chunk = root; chunk; chunk = chunk->next )
    {
        if ( chunk == this )
        {
            root = chunk->next;
            break;
        }
    }
}

/*
================
ccBltGrpChunk::SearchChunk
================
*/
ccBltGrpChunk *ccBltGrpChunk::SearchChunk( ccChunkIndex *index )
{
    ccBltGrpChunk *chunk;

    if ( index->chunk != CC_CHUNK_UNSET )
    {
        return (ccBltGrpChunk *)index->chunk;
    }
    for ( chunk = root; chunk; chunk = chunk->next )
    {
        if ( ccCmpChunkName( chunk->name, index->name ) )
        {
            return chunk;
        }
    }
    chunk = new ccBltGrpChunk( index );
    index->chunk = chunk;
    index->ccstag = CC_CCS_BLTGRP;
    return chunk;
}

/*
================
ccBltGrpChunk::AddChunk
================
*/
void ccBltGrpChunk::AddChunk( ccTexChunk *chunk )
{
    ccBltGrpTexList *now;

    now = new ccBltGrpTexList;
    now->texChunk = chunk;
    now->next = texRoot;
    texRoot = now;
}

/*
================
ccBltGrpChunk::AddChunk
================
*/
void ccBltGrpChunk::AddChunk( ccClutChunk *chunk )
{
    ccBltGrpClutList *now;

    now = new ccBltGrpClutList;
    now->clutChunk = chunk;
    now->next = clutRoot;
    clutRoot = now;
}

/*
================
ccBltGrpChunk::DelChunk
================
*/
void ccBltGrpChunk::DelChunk( ccTexChunk *chunk )
{
    ccBltGrpTexList *old;
    ccBltGrpTexList *now;

    old = 0;
    for ( now = texRoot; now; now = now->next )
    {
        if ( now->texChunk == chunk )
        {
            if ( old == 0 )
            {
                texRoot = now->next;
            }
            else
            {
                old->next = now->next;
            }
            delete now;
            break;
        }
        old = now;
    }
    if ( IsEmpty() )
    {
        delete this;
    }
}

/*
================
ccBltGrpChunk::DelChunk
================
*/
void ccBltGrpChunk::DelChunk( ccClutChunk *chunk )
{
    ccBltGrpClutList *old;
    ccBltGrpClutList *now;

    old = 0;
    for ( now = clutRoot; now; now = now->next )
    {
        if ( now->clutChunk == chunk )
        {
            if ( old == 0 )
            {
                clutRoot = now->next;
            }
            else
            {
                old->next = now->next;
            }
            delete now;
            break;
        }
        old = now;
    }
    if ( IsEmpty() )
    {
        delete this;
    }
}

/*
================
ccBltGrpChunk::LockBlt
================
*/
void ccBltGrpChunk::LockBlt()
{
    ccBltGrpClutList *cnow;
    ccBltGrpTexList *tnow;

    for ( tnow = texRoot; tnow; tnow = tnow->next )
    {
        if ( tnow->texChunk->bltData )
        {
            tnow->texChunk->bltData->flag |= CC_BLT_LOCK;
        }
    }
    for ( cnow = clutRoot; cnow; cnow = cnow->next )
    {
        if ( cnow->clutChunk->bltData )
        {
            cnow->clutChunk->bltData->flag |= CC_BLT_LOCK;
        }
    }
}

/*
================
ccBltGrpChunk::UnlockBlt
================
*/
void ccBltGrpChunk::UnlockBlt()
{
    ccBltGrpClutList *cnow;
    ccBltGrpTexList *tnow;

    for ( tnow = texRoot; tnow; tnow = tnow->next )
    {
        if ( tnow->texChunk->bltData )
        {
            tnow->texChunk->bltData->flag &= ~CC_BLT_LOCK;
        }
    }
    for ( cnow = clutRoot; cnow; cnow = cnow->next )
    {
        if ( cnow->clutChunk->bltData )
        {
            cnow->clutChunk->bltData->flag &= ~CC_BLT_LOCK;
        }
    }
}

/*
================
ccBltGrpChunk::MakePacketLoadData
================
*/
void ccBltGrpChunk::MakePacketLoadData( ccLayer *layer )
{
    ccBltGrpClutList *cnow;
    ccBltGrpTexList *tnow;

    for ( tnow = texRoot; tnow; tnow = tnow->next )
    {
        if ( tnow->texChunk->bltData )
        {
            tnow->texChunk->bltData->SendUnlocked( layer, tnow->texChunk->mipmap + 1 );
        }
    }
    for ( cnow = clutRoot; cnow; cnow = cnow->next )
    {
        if ( cnow->clutChunk->bltData )
        {
            cnow->clutChunk->bltData->SendUnlocked( layer );
        }
    }
}

/*
================
ccCoord::ccCoord( ccCoord & )
================
*/
inline ccCoord::ccCoord( ccCoord &src )
{
    sceVu0CopyMatrix( matrix, src.matrix );
    sceVu0CopyMatrix( lwMatrix, src.lwMatrix );
    parent = src.parent;
    ccstag = src.ccstag;
    matCalcSW = src.matCalcSW;
    flag = src.flag;
    localtp = src.localtp;
    worldtp = src.worldtp;
}

/*
================
ccCoord::ccCoord
================
*/
ccCoord::ccCoord()
{
    sceVu0UnitMatrix( matrix );
    sceVu0UnitMatrix( lwMatrix );
    parent = 0;
    flag = 0;
    matCalcSW = 1;
    worldtp = 1.0f;
    localtp = 1.0f;
}

/*
================
ccCoord::SetMatrix_PosRotXYZScale
================
*/
void ccCoord::SetMatrix_PosRotXYZScale( float *pos, float *rot, float *scale )
{
    struct S
    {
        float m1[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m1 );
    s->m1[0][0] = scale[0];
    s->m1[1][1] = scale[1];
    s->m1[2][2] = scale[2];
    sceVu0RotMatrixX( s->m1, s->m1, rot[0] );
    sceVu0RotMatrixY( s->m1, s->m1, rot[1] );
    sceVu0RotMatrixZ( s->m1, s->m1, rot[2] );
    sceVu0TransMatrix( matrix, s->m1, pos );
    matCalcSW = 1;
    ccSpadFree( s );
}

/*
================
ccCoord::SetMatrix_PosRotZYXScale
================
*/
void ccCoord::SetMatrix_PosRotZYXScale( float *pos, float *rot, float *scale )
{
    struct S
    {
        float m1[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m1 );
    s->m1[0][0] = scale[0];
    s->m1[1][1] = scale[1];
    s->m1[2][2] = scale[2];
    sceVu0RotMatrix( s->m1, s->m1, rot );
    sceVu0TransMatrix( matrix, s->m1, pos );
    matCalcSW = 1;
    ccSpadFree( s );
}

/*
================
ccCoord::SetMatrix_RotZYX
================
*/
void ccCoord::SetMatrix_RotZYX( float *rot )
{
    struct S
    {
        float m1[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m1 );
    sceVu0RotMatrix( matrix, s->m1, rot );
    matCalcSW = 1;
    ccSpadFree( s );
}

/*
================
ccCoord::SetMatrix_PosRotXYZ
================
*/
void ccCoord::SetMatrix_PosRotXYZ( float *pos, float *rot )
{
    struct S
    {
        float m1[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m1 );
    sceVu0RotMatrixX( s->m1, s->m1, rot[0] );
    sceVu0RotMatrixY( s->m1, s->m1, rot[1] );
    sceVu0RotMatrixZ( s->m1, s->m1, rot[2] );
    sceVu0TransMatrix( matrix, s->m1, pos );
    matCalcSW = 1;
    ccSpadFree( s );
}

/*
================
ccCoord::SetMatrix_PosRotZYX
================
*/
void ccCoord::SetMatrix_PosRotZYX( float *pos, float *rot )
{
    struct S
    {
        float m1[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m1 );
    sceVu0RotMatrix( s->m1, s->m1, rot );
    sceVu0TransMatrix( matrix, s->m1, pos );
    matCalcSW = 1;
    ccSpadFree( s );
}

/*
================
ccCoord::_SetLWMatrix
================
*/
#ifdef NON_MATCHING // 00138380 _SetLWMatrix__7ccCoordFv ORIGINAL-ASM: written in assembly (config/original-asm.tsv); this C body only says what it does
void ccCoord::_SetLWMatrix()
{
    ccCoord *c;
    ccCoord *p;
    int n;

    ccVu0InitStack();
    c = this;
    do
    {
        if ( c->matCalcSW )
        {
            ccVu0MarkStackTop();
        }
        ccVu0PushPointer( c );
        c = c->parent;
    } while ( c );
    ccVu0PushEnd();
    ccVu0SeekAboveMark();
    ccVu0PopPair();
    ccVu0ReadVF21( p );
    if ( p )
    {
        ccVu0LoadWorldMatrixVF5( p );
    }
    else
    {
        ccVu0ReadVF20( c );
        ccVu0LoadLocalMatrixVF5( c );
        goto store;
    }
    do
    {
        ccVu0ReadVF20( c );
        ccVu0LoadLocalMatrixVF9( c );
        ccVu0MulMatrixVF5VF9();
store:
        ccVu0PopNext();
        ccVu0StoreMatrixVF5( c );
        c->matCalcSW = 0;
        ccVu0ReadStackMark( n );
    } while ( n );
}
#endif

/*
================
ccCoord::_GetTransparency
================
*/
float ccCoord::_GetTransparency()
{
    struct S
    {
        ccCoord *cdTbl[64];
        float m0[4][4];
    };

    S *s;
    ccCoord *cp;
    ccCoord **cpp;
    ccCoord **cpp2;
    int flag;
    float tp;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    cpp = s->cdTbl;
    cpp2 = s->cdTbl;
    cp = this;
    do
    {
        if ( cp->flag & CC_COORD_TP_DIRTY )
        {
            cpp2 = cpp;
        }
        *cpp++ = cp;
    } while ( ( cp->flag & CC_COORD_TP_INHERIT ) && ( cp = cp->parent ) );
    *cpp = 0;
    cp = *cpp2;
    flag = cp->flag;
    if ( cpp2[1] && ( flag & CC_COORD_TP_INHERIT ) )
    {
        tp = cp->localtp * cpp2[1]->worldtp;
        cp->worldtp = tp;
    }
    else
    {
        tp = cp->worldtp;
    }
    cp->flag = flag & ~CC_COORD_TP_DIRTY;
    for ( cpp2--; cpp2 >= s->cdTbl; cpp2-- )
    {
        cp = *cpp2;
        tp *= cp->localtp;
        flag = cp->flag;
        cp->worldtp = tp;
        cp->flag = flag & ~CC_COORD_TP_DIRTY;
    }
    ccSpadFree( s );
    return tp;
}

/*
================
ccCam::Init
================
*/
void ccCam::Init( ccCamChunk *chunk )
{
    viewRange = 45.0f;
    index = chunk ? chunk->index : 0;
    next = 0;
    parent = 0;
    sceVu0UnitMatrix( matrix );
}

/*
================
ccCam::SetMatrix_PosRotXYZDebug
================
*/
void ccCam::SetMatrix_PosRotXYZDebug( float *pos, float *rot, float (*debugMat)[4] )
{
    struct S
    {
        float v0[4];
        float m0[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m0 );
    sceVu0RotMatrixX( s->m0, s->m0, CC_PI );
    if ( debugMat )
    {
        sceVu0MulMatrix( s->m0, s->m0, debugMat );
    }
    sceVu0RotMatrixX( s->m0, s->m0, rot[0] );
    sceVu0RotMatrixY( s->m0, s->m0, rot[1] );
    sceVu0RotMatrixZ( s->m0, s->m0, rot[2] );
    s->v0[0] = pos[0];
    s->v0[1] = pos[1];
    s->v0[2] = pos[2];
    s->v0[3] = 1.0f;
    sceVu0TransMatrix( s->m0, s->m0, s->v0 );
    sceVu0InversMatrix( s->m0, s->m0 );
    sceVu0CopyMatrix( matrix, s->m0 );
    ccSpadFree( s );
}

/*
================
ccCam::SetMatrix_PosRotXYZ
================
*/
void ccCam::SetMatrix_PosRotXYZ( float *pos, float *rot )
{
    struct S
    {
        float v0[4];
        float m0[4][4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m0 );
    sceVu0RotMatrixX( s->m0, s->m0, CC_PI );
    sceVu0RotMatrixX( s->m0, s->m0, rot[0] );
    sceVu0RotMatrixY( s->m0, s->m0, rot[1] );
    sceVu0RotMatrixZ( s->m0, s->m0, rot[2] );
    s->v0[0] = pos[0];
    s->v0[1] = pos[1];
    s->v0[2] = pos[2];
    s->v0[3] = 1.0f;
    sceVu0TransMatrix( s->m0, s->m0, s->v0 );
    sceVu0InversMatrix( s->m0, s->m0 );
    sceVu0CopyMatrix( matrix, s->m0 );
    ccSpadFree( s );
}

/*
================
ccCam::SetMatrix_PosTarget
================
*/
void ccCam::SetMatrix_PosTarget( float *pos, float *view )
{
    struct S
    {
        float v0[4];
        float v1[4];
    };

    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0SubVector( s->v0, view, pos );
    if ( s->v0[0] == 0.0f && s->v0[1] == 0.0f )
    {
        s->v1[0] = 1.0f;
        s->v1[1] = 0.0f;
        s->v1[2] = 0.0f;
        s->v1[3] = 0.0f;
    }
    else
    {
        s->v1[0] = 0.0f;
        s->v1[1] = 0.0f;
        s->v1[2] = -1.0f;
        s->v1[3] = 0.0f;
    }
    sceVu0CameraMatrix( matrix, pos, s->v0, s->v1 );
    ccSpadFree( s );
}

/*
================
ccBbox_SetBox
================
*/
void ccBbox_SetBox( ccBbox *bbox, ccVertexMinMum *vmm, float scale )
{
    bbox->center[0] = ( scale / 4096.0f ) * ( ( vmm->minx + vmm->maxx ) >> 1 );
    bbox->center[1] = ( scale / 4096.0f ) * ( ( vmm->miny + vmm->maxy ) >> 1 );
    bbox->center[2] = ( scale / 4096.0f ) * ( ( vmm->minz + vmm->maxz ) >> 1 );
    bbox->center[3] = 1.0f;
    bbox->vertex[0][0] = vmm->minx * ( scale / 4096.0f );
    bbox->vertex[1][0] = vmm->maxx * ( scale / 4096.0f );
    bbox->vertex[0][1] = vmm->miny * ( scale / 4096.0f );
    bbox->vertex[1][1] = vmm->maxy * ( scale / 4096.0f );
    bbox->vertex[0][2] = vmm->minz * ( scale / 4096.0f );
    bbox->vertex[1][2] = vmm->maxz * ( scale / 4096.0f );
    bbox->vertex[0][3] = bbox->vertex[1][3] = 1.0f;
}

/*
================
ccCreateLight
================
*/
ccLight *ccCreateLight( ccLightChunk *chunk )
{
    switch ( chunk->type )
    {
    case CC_LIGHT_DISTANT:
        return new ccDistantLight( chunk );
    case CC_LIGHT_DIRECT:
        return new ccDirectLight( chunk );
    case CC_LIGHT_SPOT:
        return new ccSpotLight( chunk );
    case CC_LIGHT_OMNI:
        return new ccOmniLight( chunk );
    }
    return 0;
}

/*
================
ccSetColor
================
*/
void ccSetColor( float *vec, unsigned int col, float rate )
{
    struct S
    {
        int col[4];
        float fcol[4];
    };
    int i;
    float p3;
    float p2;
    float p1;
    float s;
    float v;
    float h;

    if ( ( col >> 24 ) == 0 )
    {
        S *s = (S *)ccSpadAlloc( sizeof( S ) );
        s->col[0] = col & 0xff;
        s->col[1] = ( col >> 8 ) & 0xff;
        s->col[2] = ( col >> 16 ) & 0xff;
        s->col[3] = 0;
        sceVu0ITOF0Vector( s->fcol, s->col );
        if ( rate == 1.0f )
        {
            sceVu0ScaleVector( vec, s->fcol, 1.0f / 255.0f );
        }
        else
        {
            sceVu0ScaleVector( vec, s->fcol, rate / 255.0f );
        }
        ccSpadFree( s );
    }
    else
    {
        i = ( col & 0xff ) * 6;
        h = i & 0xff;
        s = ( col >> 8 ) & 0xff;
        v = ( col >> 16 ) & 0xff;
        h *= 1.0f / 256.0f;
        s *= 1.0f / 255.0f;
        v *= rate / 255.0f;
        p1 = v * ( 1.0f - s );
        p2 = v * ( 1.0f - s * h );
        p3 = v * ( 1.0f + s * h - s );
        switch ( i / 256 )
        {
        case 0:
            vec[0] = v;
            vec[1] = p3;
            vec[2] = p1;
            break;
        case 1:
            vec[0] = p2;
            vec[1] = v;
            vec[2] = p1;
            break;
        case 2:
            vec[0] = p1;
            vec[1] = v;
            vec[2] = p3;
            break;
        case 3:
            vec[0] = p1;
            vec[1] = p2;
            vec[2] = v;
            break;
        case 4:
            vec[0] = p3;
            vec[1] = p1;
            vec[2] = v;
            break;
        case 5:
            vec[0] = v;
            vec[1] = p1;
            vec[2] = p2;
            break;
        }
    }
}

/*
================
ccSetBlendColor
================
*/
void ccSetBlendColor( float *color, unsigned int col1, unsigned int col2, float rate )
{
    struct S
    {
        float col1[4];
        float col2[4];
    };

    S *s = (S *)ccSpadAlloc( sizeof( S ) );
    ccSetColor( s->col1, col1, 1.0f - rate );
    ccSetColor( s->col2, col2, rate );
    color[0] = s->col1[0] + s->col2[0];
    color[1] = s->col1[1] + s->col2[1];
    color[2] = s->col1[2] + s->col2[2];
    ccSpadFree( s );
}

/*
================
ccLight::ccLight
================
*/
ccLight::ccLight( short typ, signed char pri )
{
    chunk = 0;
    type = typ;
    priority = pri;
    grpRoot = 0;
}

/*
================
ccLight::ccLight
================
*/
ccLight::ccLight( ccLightChunk *chunk, signed char pri )
{
    this->chunk = chunk;
    type = chunk->type;
    priority = pri;
    grpRoot = 0;
}

/*
================
ccLight::~ccLight
================
*/
ccLight::~ccLight()
{
    if ( grpRoot )
    {
        grpRoot->DelGrp( this );
    }
}

/*
================
ccLight::CheckRange
================
*/
// The empty inline members whose merged copies retail keeps in this group, unscheduled (ccMorpher's destructor,
// below, is the one it schedules)
// RULE-EXCEPTION: R17, PROVISIONAL-PRAGMA: ccLight::CheckRange, ccModifier::~ccModifier, ccOmniLight::~ccOmniLight,
// ccSpotLight::~ccSpotLight, ccDirectLight::~ccDirectLight, ccDistantLight::~ccDistantLight (AGENTS.md; may be revoked)
#pragma schedule off
inline int ccLight::CheckRange( ccLightSetInfo *, float * )
{
    return 0;
}

/*
================
ccModifier::~ccModifier
================
*/
inline ccModifier::~ccModifier()
{
}

/*
================
ccOmniLight::~ccOmniLight
================
*/
inline ccOmniLight::~ccOmniLight()
{
}

/*
================
ccSpotLight::~ccSpotLight
================
*/
inline ccSpotLight::~ccSpotLight()
{
}

/*
================
ccDirectLight::~ccDirectLight
================
*/
inline ccDirectLight::~ccDirectLight()
{
}

/*
================
ccDistantLight::~ccDistantLight
================
*/
inline ccDistantLight::~ccDistantLight()
{
}
#pragma schedule reset

/*
================
ccMorpher::~ccMorpher
================
*/
inline ccMorpher::~ccMorpher()
{
}

/*
================
ccLightGrp::AddNext
================
*/
void ccLightGrp::AddNext( ccLight *l1, ccLight *l2 )
{
    if ( l2->grpRoot == 0 )
    {
        l2->grpRoot = this;
        if ( l1 == 0 )
        {
            l2->before = 0;
            l2->next = begin;
            if ( begin )
            {
                begin->before = l2;
            }
            begin = l2;
        }
        else
        {
            l2->before = l1;
            l2->next = l1->next;
            if ( l1->next )
            {
                l1->next->before = l2;
            }
            l1->next = l2;
        }
        if ( l2->next == 0 )
        {
            end = l2;
        }
    }
}

/*
================
ccLightGrp::AddGrp
================
*/
void ccLightGrp::AddGrp( ccLight *light )
{
    ccLight *now;
    ccLight *old;

    if ( light->grpRoot == 0 )
    {
        old = 0;
        for ( now = begin; now; now = now->next )
        {
            if ( light->priority > now->priority )
            {
                break;
            }
            old = now;
        }
        AddNext( old, light );
    }
}

/*
================
ccLightGrp::DelGrp
================
*/
void ccLightGrp::DelGrp( ccLight *light )
{
    if ( light->grpRoot == 0 || light->grpRoot != this )
    {
        return;
    }
    if ( light->next )
    {
        light->next->before = light->before;
    }
    else
    {
        end = light->before;
    }
    if ( light->before )
    {
        light->before->next = light->next;
    }
    else
    {
        begin = light->next;
    }
    light->grpRoot = 0;
    light->before = 0;
    light->next = 0;
}

/*
================
ccDistantLight::Init
================
*/
void ccDistantLight::Init( ccLightChunk * )
{
    sceVu0CopyVector( color, ccDefBlackColor );
    intensity = 1.0f;
}

/*
================
ccDistantLight::UpdateDirc
================
*/
// in the unit and not in libcc3d.h, which cannot include lightVector's header
inline void ccDistantLight::UpdateDirc()
{
    if ( matCalcSW )
    {
        UpdateLWMatrix();
        sceVu0ApplyMatrix( dirc, lwMatrix, lightVector );
        matCalcSW = 0;
    }
}

/*
================
ccDistantLight::CheckRange
================
*/
int ccDistantLight::CheckRange( ccLightSetInfo *setInfo, float * )
{
    if ( intensity <= CC_LIGHT_MIN_INTENSITY )
    {
        return 0;
    }
    UpdateDirc();
    sceVu0CopyVector( setInfo->normal, dirc );
    sceVu0ScaleVector( setInfo->color, color, intensity );
    return 1;
}

/*
================
ccDistantLight::GetDirc
================
*/
void ccDistantLight::GetDirc( float *d )
{
    UpdateDirc();
    sceVu0CopyVector( d, dirc );
}

/*
================
ccDirectLight::Init
================
*/
void ccDirectLight::Init( ccLightChunk * )
{
    sceVu0UnitMatrix( matrix );
    sceVu0UnitMatrix( invertMatrix );
    sceVu0CopyVector( color, ccDefBlackColor );
    intensity = 1.0f;
    farDownStart = farDownEnd = 0.0f;
    hotSpot = 1000.0f;
    fallOff = 2000.0f;
}

/*
================
ccDirectLight::UpdateInvertMatrix
================
*/
// defined here and not in libcc3d.h: see the declarations there
inline void ccDirectLight::UpdateInvertMatrix()
{
    if ( matCalcSW )
    {
        matCalcSW = 1;
        if ( parent == 0 )
        {
            sceVu0CopyMatrix( lwMatrix, ccCoord::matrix );
            sceVu0InversMatrix( invertMatrix, lwMatrix );
        }
        else
        {
            _SetLWMatrix();
            sceVu0InversMatrix( invertMatrix, lwMatrix );
        }
    }
}

/*
================
float
================
*/
inline float (*ccDirectLight::GetInvertMatrix())[4]
{
    if ( matCalcSW )
    {
        UpdateInvertMatrix();
    }
    return invertMatrix;
}

/*
================
ccDirectLight::CheckRange
================
*/
int ccDirectLight::CheckRange( ccLightSetInfo *setInfo, float *checkPos )
{
    struct S
    {
        float v[4];
    };
    float v;
    float rr;

    if ( intensity <= CC_LIGHT_MIN_INTENSITY )
    {
        return 0;
    }
    S *s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0ApplyMatrix( s->v, GetInvertMatrix(), checkPos );
    s->v[2] = -s->v[2];
    if ( s->v[2] < 0.0f )
    {
        goto fail;
    }
    if ( farDownEnd != 0.0f && s->v[2] > farDownEnd )
    {
        goto fail;
    }
    rr = s->v[0] * s->v[0] + s->v[1] * s->v[1];
    if ( rr > fallOff2 )
    {
        goto fail;
    }
    if ( farDownEnd != 0.0f && s->v[2] > farDownStart )
    {
        v = intensity * ( farDownEnd - s->v[2] ) / ( farDownEnd - farDownStart );
    }
    else
    {
        v = intensity;
    }
    rr = sqrtf( rr );
    if ( rr > hotSpot )
    {
        v = v * ( fallOff - rr ) / ( fallOff - hotSpot );
    }
    if ( v <= CC_LIGHT_MIN_INTENSITY )
    {
        goto fail;
    }
    sceVu0ApplyMatrix( setInfo->normal, lwMatrix, lightVector );
    sceVu0ScaleVector( setInfo->color, color, v );
    ccSpadFree( s );
    return 1;

fail:
    ccSpadFree( s );
    return 0;
}

/*
================
ccSpotLight::Init
================
*/
void ccSpotLight::Init( ccLightChunk * )
{
    sceVu0UnitMatrix( matrix );
    sceVu0UnitMatrix( invertMatrix );
    sceVu0CopyVector( color, ccDefBlackColor );
    intensity = 1.0f;
    farDownStart = farDownEnd = 0.0f;
    hotSpot = 1000.0f;
    fallOff = 2000.0f;
}

/*
================
ccSpotLight::UpdateInvertMatrix
================
*/
// defined here and not in libcc3d.h: see the declarations there
inline void ccSpotLight::UpdateInvertMatrix()
{
    if ( matCalcSW )
    {
        matCalcSW = 1;
        if ( parent == 0 )
        {
            sceVu0CopyMatrix( lwMatrix, ccCoord::matrix );
            sceVu0InversMatrix( invertMatrix, lwMatrix );
        }
        else
        {
            _SetLWMatrix();
            sceVu0InversMatrix( invertMatrix, lwMatrix );
        }
    }
}

/*
================
float
================
*/
inline float (*ccSpotLight::GetInvertMatrix())[4]
{
    if ( matCalcSW )
    {
        UpdateInvertMatrix();
    }
    return invertMatrix;
}

/*
================
ccSpotLight::CheckRange
================
*/
int ccSpotLight::CheckRange( ccLightSetInfo *setInfo, float *checkPos )
{
    struct S
    {
        float v[4];
    };
    float hotSpotR;
    float v;
    float fallOffR;
    float r;

    if ( intensity <= CC_LIGHT_MIN_INTENSITY )
    {
        return 0;
    }
    S *s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0ApplyMatrix( s->v, GetInvertMatrix(), checkPos );
    s->v[2] = -s->v[2];
    if ( s->v[2] < 0.0f )
    {
        goto fail;
    }
    if ( farDownEnd != 0.0f && s->v[2] > farDownEnd )
    {
        goto fail;
    }
    r = sqrtf( s->v[0] * s->v[0] + s->v[1] * s->v[1] );
    fallOffR = fallOffTan * s->v[2];
    if ( r > fallOffR )
    {
        goto fail;
    }
    if ( farDownEnd != 0.0f && s->v[2] > farDownStart )
    {
        v = intensity * ( farDownEnd - s->v[2] ) / ( farDownEnd - farDownStart );
    }
    else
    {
        v = intensity;
    }
    hotSpotR = hotSpotTan * s->v[2];
    if ( r > hotSpotR )
    {
        v = v * ( fallOffR - r ) / ( fallOffR - hotSpotR );
    }
    if ( v <= CC_LIGHT_MIN_INTENSITY )
    {
        goto fail;
    }
    sceVu0ApplyMatrix( setInfo->normal, lwMatrix, lightVector );
    sceVu0ScaleVector( setInfo->color, color, v );
    ccSpadFree( s );
    return 1;

fail:
    ccSpadFree( s );
    return 0;
}

/*
================
ccOmniLight::Init
================
*/
void ccOmniLight::Init( ccLightChunk * )
{
    type = CC_LIGHT_OMNI;
    sceVu0CopyVector( color, ccDefBlackColor );
    intensity = 1.0f;
    farDownStart = farDownEnd = 0.0f;
}

/*
================
ccOmniLight::CheckRange
================
*/
int ccOmniLight::CheckRange( ccLightSetInfo *setInfo, float *checkPos )
{
    struct S
    {
        float v[4];
        float sq[4];
    };
    float r;
    float v;

    if ( intensity <= CC_LIGHT_MIN_INTENSITY )
    {
        return 0;
    }
    S *s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0SubVector( s->v, checkPos, GetLWMatrix()[3] );
    sceVu0MulVector( s->sq, s->v, s->v );
    r = s->sq[0] + s->sq[1] + s->sq[2];
    if ( farDownEnd != 0.0f )
    {
        if ( r > farDownEnd2 )
        {
            goto fail;
        }
        r = sqrtf( r );
        if ( r > farDownStart )
        {
            v = intensity * ( farDownEnd - r ) / ( farDownEnd - farDownStart );
            if ( v <= CC_LIGHT_MIN_INTENSITY )
            {
                goto fail;
            }
        }
        else
        {
            v = intensity;
        }
    }
    else
    {
        v = intensity;
    }
    sceVu0Normalize( setInfo->normal, s->v );
    sceVu0ScaleVector( setInfo->color, color, v );
    ccSpadFree( s );
    return 1;

fail:
    ccSpadFree( s );
    return 0;
}

/*
================
ccMaterial::Init
================
*/
void ccMaterial::Init( ccMaterialChunk *chunk )
{
    if ( chunk )
    {
        this->chunk = chunk;
        transparency = chunk->transparency;
        u = 0;
        v = 0;
        if ( chunk->texIndex && chunk->texIndex->chunk != CC_CHUNK_UNSET )
        {
            tex.Set( (ccTexChunk *)chunk->texIndex->chunk );
        }
        else
        {
            tex.texChunk = 0;
            tex.clutChunk = 0;
            tex.dupFlag = 0;
        }
    }
    else
    {
        this->chunk = 0;
        u = 0;
        v = 0;
        transparency = 1.0f;
        tex.texChunk = 0;
        tex.clutChunk = 0;
        tex.dupFlag = 0;
    }
}

/*
================
ccMmat::Init
================
*/
void ccMmat::Init( ccMmatChunk *chunk )
{
    vertexNum = chunk->vertexNum;
    if ( chunk->materialIndex->subst )
    {
        material = (ccMaterial *)chunk->materialIndex->subst;
    }
    else
    {
        material = 0;
    }
    dmaTagSize = chunk->dmaTagSize;
    dmaTagData = chunk->dmaTagData;
    vertexData = chunk->vertexData;
    normalData = chunk->normalData;
    colorData = chunk->colorData;
    stData = chunk->stData;
    boneNum = 0;
    offsetNum = 0;
    offsetTbl = 0;
    bone2Id = 0;
    csBoneData = chunk->csBoneData;
    csBoneSize = chunk->csBoneSize;
    dupFlag = 0;
}

/*
================
ccMmat::Copy
================
*/
void ccMmat::Copy( ccMmat const &orig )
{
    vertexNum = orig.vertexNum;
    material = orig.material;
    dmaTagSize = orig.dmaTagSize;
    dmaTagData = orig.dmaTagData;
    vertexData = orig.vertexData;
    normalData = orig.normalData;
    colorData = orig.colorData;
    stData = orig.stData;
    boneNum = 0;
    offsetNum = 0;
    offsetTbl = 0;
    bone2Id = 0;
    csBoneData = orig.csBoneData;
    csBoneSize = orig.csBoneSize;
    dupFlag = 0;
}

/*
================
ccMmat::Duplicate
================
*/
/*
================
ccMaterial::ccMaterial
================
*/
// the copy ccMmat::Duplicate makes of a material: it owns neither the texture nor the clut
inline ccMaterial::ccMaterial( ccMaterial const &orig )
{
    tex.texChunk = orig.tex.texChunk;
    tex.clutChunk = orig.tex.clutChunk;
    tex.dupFlag = 0;
    chunk = orig.chunk;
    transparency = orig.transparency;
    u = orig.u;
    v = orig.v;
}

// invented names: the copies ccMmat::Duplicate makes of a model's vertex data (retail expands each in place); the
// extra quad past the last element is cleared
static inline ccModelDmaVertex *ccModelDmaVertex_Copy( ccModelDmaVertex *src, unsigned int num )
{
    unsigned int size;
    ccModelDmaVertex *dst;
    u_long128 *tail;
    int i;

    size = ccModelDmaVertex_GetUseSize( num );
    dst = (ccModelDmaVertex *)ccMalloc( size );
    tail = (u_long128 *)dst + ( size >> 4 );
    tail[-1] = 0;
    for ( i = 0; i < num; i++ )
    {
        dst[i] = src[i];
    }
    return dst;
}

static inline ccModelDmaNormal *ccModelDmaNormal_Copy( ccModelDmaNormal *src, unsigned int num )
{
    unsigned int size;
    ccModelDmaNormal *dst;
    u_long128 *tail;
    int i;

    size = ccModelDmaNormal_GetUseSize( num );
    dst = (ccModelDmaNormal *)ccMalloc( size );
    tail = (u_long128 *)dst + ( size >> 4 );
    tail[-1] = 0;
    for ( i = 0; i < num; i++ )
    {
        dst[i] = src[i];
    }
    return dst;
}

static inline ccModelDmaColor *ccModelDmaColor_Copy( ccModelDmaColor *src, unsigned int num )
{
    unsigned int size;
    ccModelDmaColor *dst;
    u_long128 *tail;
    int i;

    size = ccModelDmaColor_GetUseSize( num );
    dst = (ccModelDmaColor *)ccMalloc( size );
    tail = (u_long128 *)dst + ( size >> 4 );
    tail[-1] = 0;
    for ( i = 0; i < num; i++ )
    {
        dst[i] = src[i];
    }
    return dst;
}

static inline ccModelDmaST *ccModelDmaST_Copy( ccModelDmaST *src, unsigned int num )
{
    unsigned int size;
    ccModelDmaST *dst;
    u_long128 *tail;
    int i;

    size = ccModelDmaST_GetUseSize( num );
    dst = (ccModelDmaST *)ccMalloc( size );
    tail = (u_long128 *)dst + ( size >> 4 );
    tail[-1] = 0;
    for ( i = 0; i < num; i++ )
    {
        dst[i] = src[i];
    }
    return dst;
}

// invented name: gives the mmat a material of its own (retail inlines it, holding the old one without a local)
inline void ccMmat::DuplicateMaterial()
{
    ccMaterial *old;

    old = material;
    if ( old )
    {
        material = new ccMaterial( *old );
        if ( dupFlag & CC_DUP_MATERIAL )
        {
            delete old;
        }
        dupFlag |= CC_DUP_MATERIAL;
    }
}

void ccMmat::Duplicate( unsigned int dup, unsigned short type )
{
    int i;
    u_long128 *dp1;
    u_long128 *dp0;
    unsigned char f;
    void *data;

    if ( dup & CC_DUP_MATERIAL )
    {
        DuplicateMaterial();
    }
    f = 0;
    ccASSERT( ( type & 2 ) == 0 );
    if ( type & 4 )
    {
        if ( dup & CC_DUP_CSBONE )
        {
            data = csBoneData;
            if ( data )
            {
                dp0 = (u_long128 *)data;
                dp1 = (u_long128 *)ccMalloc( csBoneSize << 4 );
                for ( i = 0; i < csBoneSize; i++ )
                {
                    dp0[i] = dp1[i];
                }
                csBoneData = dp1;
                if ( dupFlag & CC_DUP_CSBONE )
                {
                    ccFree( data );
                }
                dupFlag |= CC_DUP_CSBONE;
            }
        }
    }
    else
    {
        if ( dup & CC_DUP_VERTEX )
        {
            data = vertexData;
            if ( data )
            {
                vertexData = ccModelDmaVertex_Copy( (ccModelDmaVertex *)data, vertexNum );
                if ( dupFlag & CC_DUP_VERTEX )
                {
                    ccFree( data );
                }
                dupFlag |= CC_DUP_VERTEX;
                f = 1;
            }
        }
        if ( dup & CC_DUP_NORMAL )
        {
            data = normalData;
            if ( data )
            {
                normalData = ccModelDmaNormal_Copy( (ccModelDmaNormal *)data, vertexNum );
                if ( dupFlag & CC_DUP_NORMAL )
                {
                    ccFree( data );
                }
                dupFlag |= CC_DUP_NORMAL;
                f = 1;
            }
        }
        if ( dup & CC_DUP_COLOR )
        {
            data = colorData;
            if ( data )
            {
                colorData = ccModelDmaColor_Copy( (ccModelDmaColor *)data, vertexNum );
                if ( dupFlag & CC_DUP_COLOR )
                {
                    ccFree( data );
                }
                dupFlag |= CC_DUP_COLOR;
                f = 1;
            }
        }
        if ( dup & CC_DUP_ST )
        {
            data = stData;
            if ( data )
            {
                stData = ccModelDmaST_Copy( (ccModelDmaST *)data, vertexNum );
                if ( dupFlag & CC_DUP_ST )
                {
                    ccFree( data );
                }
                dupFlag |= CC_DUP_ST;
                f = 1;
            }
        }
        if ( f )
        {
            if ( dmaTagData )
            {
                if ( dupFlag & CC_DUP_DMATAG )
                {
                    ccFree( dmaTagData );
                }
                dmaTagData = (_sceDmaTag *)ccMalloc( dmaTagSize );
                ccModelDmaData_SetDmaTag( this, type );
                dupFlag |= CC_DUP_DMATAG;
            }
        }
    }
}

/*
================
ccModel::Init
================
*/
void ccModel::Init( ccModelChunk *chunk, ccCoord * *boneObjTbl, unsigned int boneObjNum )
{
    int i;

    index = chunk->index;
    vertexScale = chunk->vertexScale;
    objTbl = boneObjTbl;
    objNum = boneObjNum;
    type = chunk->type;
    mmatNum = chunk->mmatNum;
    mmat = new ccMmat[chunk->mmatNum];
    zoffs = chunk->zoffs;
    useMatNum = 0;
    useMatTbl = 0;
    dupFlag = 0;
    boneFlag = 0;
    flag = 0;
    test = CC_TEST_DEFAULT;
    SetBlendType( chunk->blendType );
    if ( type & CC_MODEL_NOBBOX )
    {
        bbox = 0;
    }
    else
    {
        bbox = &chunk->bbox;
    }
    if ( chunk->hitIndex )
    {
        hit = new ccModelHit;
        hit->data = ( (ccHitChunk *)chunk->hitIndex->chunk )->hitModel;
    }
    else
    {
        hit = 0;
    }
    for ( i = 0; i < mmatNum; i++ )
    {
        mmat[i].Init( &chunk->mmat[i] );
    }
    SetUseMaterialTbl();
}

/*
================
ccMmat::~ccMmat
================
*/
ccMmat::~ccMmat()
{
    if ( ( dupFlag & CC_DUP_CSBONE ) && csBoneData )
    {
        ccFree( csBoneData );
    }
    if ( ( dupFlag & CC_DUP_VERTEX ) && vertexData )
    {
        ccFree( vertexData );
    }
    if ( ( dupFlag & CC_DUP_NORMAL ) && normalData )
    {
        ccFree( normalData );
    }
    if ( ( dupFlag & CC_DUP_COLOR ) && colorData )
    {
        ccFree( colorData );
    }
    if ( ( dupFlag & CC_DUP_ST ) && stData )
    {
        ccFree( stData );
    }
    if ( ( dupFlag & CC_DUP_DMATAG ) && dmaTagData )
    {
        ccFree( dmaTagData );
    }
    if ( ( dupFlag & CC_DUP_MATERIAL ) && material )
    {
        delete material;
    }
}

/*
================
ccModel::~ccModel
================
*/
ccModel::~ccModel()
{
    if ( useMatTbl )
    {
        delete[] useMatTbl;
    }
    if ( ( dupFlag & CC_DUP_OBJTBL ) && objTbl )
    {
        ccFree( objTbl );
    }
    if ( ( dupFlag & CC_DUP_BBOX ) && bbox )
    {
        delete bbox;
    }
    if ( hit )
    {
        delete hit;
    }
    if ( mmat )
    {
        delete[] mmat;
    }
}

/*
================
ccModel::Copy
================
*/
void ccModel::Copy( ccModel const &orig )
{
    int i;

    if ( orig.mmat )
    {
        mmat = new ccMmat[orig.mmatNum];
        for ( i = 0; i < orig.mmatNum; i++ )
        {
            mmat[i].Copy( orig.mmat[i] );
        }
    }
    if ( orig.useMatTbl )
    {
        useMatTbl = 0;
        useMatNum = 0;
        SetUseMaterialTbl();
    }
    index = orig.index;
    bbox = orig.bbox;
    vertexScale = orig.vertexScale;
    objTbl = orig.objTbl;
    objNum = orig.objNum;
    flag = orig.flag;
    boneFlag = orig.boneFlag;
    zoffs = orig.zoffs;
    type = orig.type;
    mmatNum = orig.mmatNum;
    dupFlag = 0;
    alpha = orig.alpha;
    test = orig.test;
    hit = 0;
}

/*
================
ccModel::Duplicate
================
*/
void ccModel::Duplicate( unsigned int dup )
{
    int i;

    if ( ( dup & CC_DUP_BBOX ) && bbox )
    {
        DuplicateBbox();
    }
    for ( i = 0; i < mmatNum; i++ )
    {
        mmat[i].Duplicate( dup, type );
    }
    SetUseMaterialTbl();
}

/*
================
ccModel::ChangeClut
================
*/
void ccModel::ChangeClut( ccClutChunk *clutChunk, ccClutChunk *check )
{
    int i;

    for ( i = 0; i < mmatNum; i++ )
    {
        if ( check == 0 || check == mmat[i].material->tex.clutChunk )
        {
            mmat[i].material->tex.clutChunk = clutChunk;
        }
    }
}

/*
================
ccModel::ChangeTex
================
*/
void ccModel::ChangeTex( ccTexChunk *texChunk, ccTexChunk *check )
{
    int i;

    for ( i = 0; i < mmatNum; i++ )
    {
        if ( check == 0 || check == mmat[i].material->tex.texChunk )
        {
            mmat[i].material->tex.SetTexChunk( texChunk );
        }
    }
}

/*
================
ccModel::SetUV
================
*/
void ccModel::SetUV( int u, int v, ccMaterialChunk *check, int mask )
{
    int i;

    for ( i = 0; i < useMatNum; i++ )
    {
        if ( check == 0 || check == useMatTbl[i]->chunk )
        {
            if ( !( mask & CC_UV_KEEP_U ) )
            {
                useMatTbl[i]->u = u - useMatTbl[i]->chunk->cropU;
            }
            if ( !( mask & CC_UV_KEEP_V ) )
            {
                useMatTbl[i]->v = v - useMatTbl[i]->chunk->cropV;
            }
        }
    }
}

/*
================
ccModel::SetUseMaterialTbl
================
*/
void ccModel::SetUseMaterialTbl()
{
    CreateTbl *create;
    ccMaterial *mat;
    int matNum;
    int i;
    int j;

    if ( useMatTbl )
    {
        delete[] useMatTbl;
    }
    create = new CreateTbl[mmatNum];
    matNum = 0;
    for ( i = 0; i < mmatNum; i++ )
    {
        mat = mmat[i].material;
        if ( mat )
        {
            for ( j = 0; j < matNum; j++ )
            {
                if ( create[j].mat == mat )
                {
                    goto next;
                }
            }
            create[matNum].mat = mat;
            matNum++;
        }
next:;
    }
    useMatNum = matNum;
    useMatTbl = 0;
    if ( matNum )
    {
        useMatTbl = new ccMaterial *[matNum];
        for ( i = 0; i < matNum; i++ )
        {
            useMatTbl[i] = create[i].mat;
        }
    }
    delete[] create;
}

/*
================
ccModel::SetRenderState
================
*/
void ccModel::SetRenderState( CC_RENDER_STATE_TYPE state, int value )
{
    switch ( state )
    {
    case S_ZENABLE:
        test = ( test & ~CC_TEST_ZTE ) | ( value << 16 );
        return;
    case S_ZWRITEENABLE:
        if ( value == 0 )
        {
            test = ( test & ~CC_TEST_ALPHA ) | CC_TEST_ALPHA_NOZ;
        }
        else
        {
            test = ( test & ~CC_TEST_ALPHA ) | CC_TEST_ALPHA_Z;
        }
        return;
    }
}

/*
================
ccMorpher::SetTarget
================
*/
void ccMorpher::SetTarget( ccModel *model, float rate, int num )
{
    targetTbl[num].targetModel = model;
    targetTbl[num].rate = rate;
}

/*
================
ccMorpher::SetTargetNum
================
*/
void ccMorpher::SetTargetNum( int num )
{
    targetNum = num;
}

/*
================
ccMorpher::Modify
================
*/
// invented name: a short coordinate as a float, converted by VU0
static inline float ccItoF0( int i )
{
    float f;

    ccVu0ItoF0( f, i );
    return f;
}

// invented name: the model's vertices to write to, a copy in the layer's packet work unless the draw already
// has one, and the ones to read; 0 when there is no packet work
static inline int ccGetRWVertex( ccDrawModelParam *param, ccModelDmaVertex *&v0, ccModelDmaVertex *&v1 )
{
    unsigned int size;

    if ( !( param->rwflag & 1 ) )
    {
        size = ( param->vertexNum * sizeof( ccModelDmaVertex ) + 15 ) & ~15;
        v1 = (ccModelDmaVertex *)param->layer->packetCtrl.GetWork( size );
        if ( v1 )
        {
            ( (u_long128 *)v1 )[( size >> 4 ) - 1] = 0;
            param->rwflag |= 1;
            v0 = param->vertexData;
            param->vertexData = v1;
            param->dmaTagData = 0;
            return 1;
        }
        return 0;
    }
    v1 = param->vertexData;
    v0 = v1;
    return 1;
}

/*
================
ccMorpher::Modify
================
*/
#ifdef NON_MATCHING // 0013af10 Modify__9ccMorpherFP16ccDrawModelParam OPEN: 165 of 222 words, register/schedule: the same instructions but for the registers; retail keeps the rescaling loop to t9 and s3 and saves one register fewer, and ors the weight halves in the other order
void ccMorpher::Modify( ccDrawModelParam *param )
{
    struct S
    {
        ttbl tbl[16];
    };

    ccModelChunk *modelChunk;
    int i;
    int num;
    int vnum;
    ccMorphTarget *tbl;
    ccModel *targetModel;
    float l_scale;
    float frate;
    unsigned int l_mmatNum;
    ccMmat *l_mmat;
    unsigned int k;
    unsigned int j;
    unsigned long lrate;
    ccModelDmaVertex *vdata;
    S *s;
    ccModelDmaVertex *v0;
    ccModelDmaVertex *v1;

    if ( targetNum == 0 )
    {
        return;
    }
    if ( !ccGetRWVertex( param, v0, v1 ) )
    {
        return;
    }
    tbl = targetTbl;
    s = (S *)ccSpadAlloc( sizeof( S ) );
    num = targetNum;
    vnum = param->vertexNum;
    for ( i = 0; i < num; i++ )
    {
        targetModel = tbl[i].targetModel;
        s->tbl[i].vertex = targetModel->mmat[param->mmatNum].vertexData;
        if ( targetModel->index )
        {
            modelChunk = (ccModelChunk *)targetModel->index->chunk;
            if ( modelChunk->vertexScale != param->vertexScale )
            {
                l_scale = targetModel->vertexScale;
                frate = l_scale / param->vertexScale;
                l_mmatNum = targetModel->mmatNum;
                l_mmat = targetModel->mmat;
                for ( k = 0; k < l_mmatNum; k++, l_mmat++ )
                {
                    vdata = l_mmat->vertexData;
                    unsigned int vnum = l_mmat->vertexNum;

                    for ( j = 0; j < vnum; j++ )
                    {
                        vdata[j].x = ccFtoI0( frate * ccItoF0( vdata[j].x ) );
                        vdata[j].y = ccFtoI0( frate * ccItoF0( vdata[j].y ) );
                        vdata[j].z = ccFtoI0( frate * ccItoF0( vdata[j].z ) );
                    }
                }
                modelChunk->vertexScale = param->vertexScale;
                targetModel->vertexScale = param->vertexScale;
            }
        }
        ccVu0FtoI12( lrate, tbl[i].rate );
        lrate = ( ( lrate << 16 | lrate ) << 16 ) | lrate;
        s->tbl[i].rate = lrate;
    }
    ccBlendVertices( v1, v0, s->tbl, num, vnum );
    ccSpadFree( s );
}
#endif

/*
================
ccObj::Duplicate
================
*/
void ccObj::Duplicate( unsigned int dup )
{
    if ( model )
    {
        ccModel *old = GetModel();
        if ( dup & CC_DUP_MODELS )
        {
            model = new ccModel( *model );
            if ( dupModel )
            {
                ccASSERT( 0 );
                delete old;
            }
            dupModel = 1;
        }
        model->Duplicate( dup );
    }
    if ( shadow )
    {
        ccShadowModel *old = GetShadow();
        if ( dup & CC_DUP_MODELS )
        {
            shadow = new ccShadowModel( *shadow );
            if ( dupShadow )
            {
                ccASSERT( 0 );
                delete old;
            }
            dupShadow = 1;
        }
        shadow->Duplicate( dup );
    }
}

/*
================
ccObj::Init
================
*/
void ccObj::Init( ccObjChunk *chunk, ccCoord * *boneObjTbl, unsigned int boneObjNum )
{
    ccstag = CC_CCS_OBJECT;
    parent = 0;
    if ( ccIndexChunk( chunk->modelIndex ) )
    {
        dupModel = 1;
        model = new ccModel( (ccModelChunk *)ccIndexChunk( chunk->modelIndex ), boneObjTbl, boneObjNum );
        dispSW = CC_OBJ_DISP;
    }
    else
    {
        dupModel = 0;
        model = 0;
        dispSW = 0;
    }
    if ( chunk->shadowIndex && ccIndexChunk( chunk->shadowIndex ) )
    {
        dupShadow = 1;
        shadow = new ccShadowModel( (ccModelChunk *)ccIndexChunk( chunk->shadowIndex ) );
        shadowSW = 1;
    }
    else
    {
        dupShadow = 0;
        shadow = 0;
        shadowSW = 0;
    }
    index = chunk->index;
    modifier = 0;
    fogSW = 1;
    aa1SW = 0;
    if ( chunk->succession & CC_CHUNK_TP_INHERIT )
    {
        flag |= CC_COORD_TP_INHERIT;
    }
    if ( chunk->succession & CC_CHUNK_PART )
    {
        partFlag = 1;
    }
    else
    {
        partFlag = 0;
    }
}

/*
================
ccObj::~ccObj
================
*/
ccObj::~ccObj()
{
    if ( dupModel && model )
    {
        delete model;
    }
    if ( dupShadow && shadow )
    {
        delete shadow;
    }
}

/*
================
ccObj::SetModel
================
*/
void ccObj::SetModel( ccModel *model )
{
    if ( this->model && dupModel )
    {
        delete this->model;
    }
    dispSW = model ? CC_OBJ_DISP : 0;
    dupModel = 0;
    this->model = model;
}

/*
================
ccObj::SetRenderState
================
*/
void ccObj::SetRenderState( CC_RENDER_STATE_TYPE state, int value )
{
    if ( model )
    {
        model->SetRenderState( state, value );
    }
}

/*
================
ccPart::Init
================
*/
void ccPart::Init( ccPartChunk *chunk )
{
    ccstag = CC_CCS_PART;
    index = chunk->index;
    parent = 0;
}

/*
================
ccEff::Init
================
*/
void ccEff::Init( ccEffChunk *chunk, int fogSw )
{
    index = chunk->index;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    scaleX = 1.0f;
    scaleY = 1.0f;
    transparency = 1.0f;
    rotate = 0.0f;
    color = 0x808080;
    patNum = chunk->patNum;
    pat = chunk->pat;
    wh = chunk->wh;
    x0 = chunk->x0;
    x1 = chunk->x1;
    y0 = chunk->y0;
    y1 = chunk->y1;
    zoffs = chunk->zoffs;
    flag = chunk->flag;
    tex.Set( (ccTexChunk *)chunk->texIndex->chunk );
    prim = SCE_GS_SET_PRIM( SCE_GS_PRIM_TRISTRIP, 0, 1, (unsigned short)fogSw, 1, 0, 0, 0, 0 );
    test = CC_TEST_DEFAULT;
    SetBlendType( chunk->flag & 7 );
}

/*
================
ccEff::ChangeClut
================
*/
void ccEff::ChangeClut( ccClutChunk *clutChunk, ccClutChunk *chunk )
{
    if ( chunk == tex.clutChunk )
    {
        tex.clutChunk = clutChunk;
    }
}

/*
================
ccEff::SetRenderState
================
*/
void ccEff::SetRenderState( CC_RENDER_STATE_TYPE state, int value )
{
    switch ( state )
    {
    case S_ZENABLE:
        test = ( test & ~(unsigned long)CC_TEST_ZTE ) | ( (long)value << 16 );
        return;
    case S_ZWRITEENABLE:
        if ( value == 0 )
        {
            test = ( test & ~(unsigned long)CC_TEST_ALPHA ) | CC_TEST_ALPHA_NOZ;
        }
        else
        {
            test = ( test & ~(unsigned long)CC_TEST_ALPHA ) | CC_TEST_ALPHA_Z;
        }
        return;
    }
}

/*
================
ccEff::SetBlendType
================
*/
void ccEff::SetBlendType( int type )
{
    *(unsigned long *)&alpha = alphaBlendTbl[type];
    if ( type == 0 )
    {
        SetRenderState( S_ZWRITEENABLE, 1 );
        flag &= ~CC_MODEL_BLEND;
    }
    else
    {
        SetRenderState( S_ZWRITEENABLE, 0 );
        flag |= CC_MODEL_BLEND;
    }
}

/*
================
ccEff::Draw
================
*/
void ccEff::Draw( float *pos, unsigned short patNum )
{
    this->pos[0] = pos[0];
    this->pos[1] = pos[1];
    this->pos[2] = pos[2];
    Draw( patNum );
}

// invented names: the DMA tag setters
static inline void ccSetDmaTag( _sceDmaTag *tag, int id, int qwc, void *next )
{
    *(u_long128 *)tag = 0;
    tag->id = id;
    tag->qwc = qwc;
    tag->next = (_sceDmaTag *)next;
}

static inline void ccSetDmaTag( _sceDmaTag *tag, int id, int qwc )
{
    *(u_long128 *)tag = 0;
    tag->id = id;
    tag->qwc = qwc;
}

static inline void ccSetDmaTag( _sceDmaTag *tag, int id, void *next )
{
    *(u_long128 *)tag = 0;
    tag->id = id;
    tag->next = (_sceDmaTag *)next;
}

/*
================
ccEff::Draw
================
*/
#ifdef NON_MATCHING // 0013bcb0 Draw__5ccEffFUs OPEN: 78 of 416 words, register/schedule: retail keeps this in s0, t in s1 and the scratch-pad block in s4, where the block ranks first here; the two clip compares load their operands the other way round
void ccEff::Draw( unsigned short patNum )
{
    struct S
    {
        sceVu0FMATRIX m0;
        float z;
    };

    ccLayer *layer;
    ccView *view;
    unsigned int uv;
    S *s;
    int t;
    ccEffPac0 *dl;

    t = ccFtoI0( transparency * (int)pat[patNum].transparency ) >> 5;
    if ( t < 0 )
    {
        return;
    }
    if ( t > 255 )
    {
        t = 255;
    }
    uv = *(unsigned int *)&pat[patNum];
    s = (S *)ccSpadAlloc( sizeof( S ) );
    layer = ccLayer::active;
    view = layer->view;
    sceVu0UnitMatrix( s->m0 );
    s->m0[0][0] = scaleX;
    s->m0[1][1] = scaleY;
    if ( rotate != 0.0f )
    {
        sceVu0RotMatrixZ( s->m0, s->m0, rotate );
    }
    sceVu0MulMatrix( s->m0, view->fview, s->m0 );
    sceVu0TransMatrix( s->m0, s->m0, pos );
    sceVu0MulMatrix( s->m0, view->world_screen, s->m0 );
    if ( !( s->m0[3][3] < view->bboxClipMin[3] ) && s->m0[3][3] <= view->bboxClipMax[3] )
    {
        dl = (ccEffPac0 *)layer->packetCtrl.GetWork( sizeof( ccEffPac0 ) );
        if ( dl )
        {
            ccSetDmaTag( &dl->nextTag1, 0x20, &dl->nextTag2 );
            ccSetDmaTag( &dl->nextTag2, 0x20, 25 );
            dl->nextTag2.p[0] = 0x05000000;
            dl->nextTag2.p[1] = 0x01000404;
            if ( tex.texChunk && tex.texChunk->bltData )
            {
                tex.texChunk->bltData->SendUnlocked( layer, tex.texChunk->mipmap + 1, &dl->nextTag1 );
            }
            if ( tex.clutChunk && tex.clutChunk->bltData )
            {
                tex.clutChunk->bltData->SendUnlocked( layer, &dl->nextTag1 );
            }
            // t is 255 at most here, so the sprite is always sorted
            if ( t < 4096 || ( flag & CC_MODEL_BLEND ) || ( tex.texChunk ? tex.texChunk->flag & 8 : 0 ) )
            {
                layer->sort.Add( s->m0[3][2] / s->m0[3][3], &dl->nextTag1, &dl->nextTag2 );
            }
            else
            {
                layer->AddPacketFront( &dl->nextTag1, &dl->nextTag2 );
            }
            dl->vif0[0] = 0x20000000;
            dl->vif0[1] = 0x50505050;
            dl->vif0[2] = 0x13000000;
            dl->vif0[3] = 0x6c124000;
            sceVu0CopyMatrix( dl->matrix, s->m0 );
            dl->fogInfo[0] = ccDrawEnv::active->fMin;
            dl->fogInfo[1] = ccDrawEnv::active->fMax;
            dl->fogInfo[2] = ccDrawEnv::active->fogB;
            dl->fogInfo[3] = ccDrawEnv::active->fogA;

            unsigned long gif0Tbl[2] = { 0xa000000000000001UL, 0xeeeeeeeeeeeeeeeeUL };
            unsigned long gif1Tbl[2] = { 0, 0x52525252aUL };
            int aref;
            unsigned long test1;

            gif1Tbl[0] = 0x9000400000008001UL | ( (unsigned long)prim << 47 );
            *(u_long128 *)&dl->gtag0 = *(u_long128 *)gif0Tbl;
            if ( !( flag & CC_MODEL_BLEND ) )
            {
                aref = tex.texChunk ? ( tex.texChunk->aref * t ) >> 7 : 0;
                test1 = test | ( (long)aref << 4 );
            }
            else
            {
                test1 = test;
            }
            *(unsigned long *)&dl->alpha = *(unsigned long *)&alpha;
            dl->alphaAdrs = 0x42;    // SCE_GS_ALPHA_1
            if ( test1 & CC_TEST_ZTE )
            {
                *(unsigned long *)&dl->test = test1;
                dl->testAdrs = 0x47;    // SCE_GS_TEST_1
                *(unsigned long *)&dl->zbuf = ccSys->zbuf_1;
                dl->zbufAdrs = 0x4e;    // SCE_GS_ZBUF_1
            }
            else
            {
                *(unsigned long *)&dl->test = ( test1 & ~(unsigned long)0x70000 ) | 0x30000;
                dl->testAdrs = 0x47;    // SCE_GS_TEST_1
                *(unsigned long *)&dl->zbuf = ccSys->zbuf_1 | ( 1UL << 32 );
                dl->zbufAdrs = 0x4e;    // SCE_GS_ZBUF_1
            }
            if ( tex.texChunk )
            {
                if ( tex.clutChunk )
                {
                    *(unsigned long *)&dl->tex0 =
                        *(unsigned long *)&tex.texChunk->tex0 | *(unsigned long *)&tex.clutChunk->tex0;
                }
                else
                {
                    *(unsigned long *)&dl->tex0 = *(unsigned long *)&tex.texChunk->tex0;
                }
                dl->tex0Adrs = 6;    // SCE_GS_TEX0_1
                *(unsigned long *)&dl->tex1 =
                    *(unsigned long *)&tex.texChunk->tex1 | *(unsigned long *)&ccDrawEnv::active->tex1;
                dl->tex1Adrs = 0x14;    // SCE_GS_TEX1_1
                *(unsigned long *)&dl->miptbp1 = *(unsigned long *)&tex.texChunk->miptbp1;
                dl->miptbp1Adrs = 0x34;    // SCE_GS_MIPTBP1_1
                *(unsigned long *)&dl->clamp = *(unsigned long *)&tex.texChunk->clamp;
                dl->clampAdrs = 8;    // SCE_GS_CLAMP_1
            }
            else
            {
                *(unsigned long *)&dl->tex0 = 0;
                dl->tex0Adrs = 6;    // SCE_GS_TEX0_1
                *(unsigned long *)&dl->tex1 = 0;
                dl->tex1Adrs = 0x14;    // SCE_GS_TEX1_1
                *(unsigned long *)&dl->miptbp1 = 0;
                dl->miptbp1Adrs = 0x34;    // SCE_GS_MIPTBP1_1
                *(unsigned long *)&dl->clamp = 0;
                dl->clampAdrs = 8;    // SCE_GS_CLAMP_1
            }
            *(unsigned long *)&dl->texflush = 0;
            dl->texflushAdrs = 0x3f;    // SCE_GS_TEXFLUSH
            *(unsigned long *)&dl->rgbaq =
                (unsigned long)( ( color & 0xffffff ) | ( t << 24 ) ) | ( (unsigned long)0x3f800000 << 32 );
            dl->rgbaqAdrs = 1;    // SCE_GS_RGBAQ
            *(unsigned long *)&dl->fogcol = ccDrawEnv::active->fogColor;
            dl->fogcolAdrs = 0x3d;    // SCE_GS_FOGCOL
            *(u_long128 *)&dl->gtag1 = *(u_long128 *)gif1Tbl;
            dl->vif1[0] = 0x05000001;
            dl->vif1[1] = 0x30000000;
            dl->vif1[2] = uv & 0xffff;
            dl->vif1[3] = uv >> 16;
            dl->vif1[4] = 0;
            dl->vif1[5] = 0x3f800000;
            dl->vif1[6] = 0;
            dl->vif1[7] = 0x75044020;
            dl->uv0 = 0;
            dl->uv1 = (unsigned short)wh;
            dl->uv2 = wh & 0xffff0000;
            dl->uv3 = wh;
            dl->vif2[0] = 0;
            dl->vif2[1] = 0x74044024;
            dl->x0 = dl->x2 = x0;
            dl->x1 = dl->x3 = x1;
            dl->y0 = dl->y1 = y0;
            dl->y2 = dl->y3 = y1;
            dl->vif3[0] = 0;
            dl->vif3[1] = 0x14000000 | ( (int)mc_DrawEff >> 3 );
        }
    }
    ccSpadFree( s );
}
#endif

/*
================
ccEffObj::Init
================
*/
void ccEffObj::Init( ccEffChunk *chunk )
{
    eff.Init( chunk, 1 );
    ccstag = CC_CCS_EFFECT;
    pat = 0;
    if ( chunk->succession & CC_CHUNK_TP_INHERIT )
    {
        flag |= CC_COORD_TP_INHERIT;
    }
    if ( chunk->succession & CC_CHUNK_PART )
    {
        partFlag = 1;
    }
    else
    {
        partFlag = 0;
    }
}

/*
================
ccEffObj::ChangeClut
================
*/
void ccEffObj::ChangeClut( ccClutChunk *clutChunk, ccClutChunk *chunk )
{
    eff.ChangeClut( clutChunk, chunk );
}

/*
================
ccEffObj::SetRenderState
================
*/
void ccEffObj::SetRenderState( CC_RENDER_STATE_TYPE state, int value )
{
    eff.SetRenderState( state, value );
}

/*
================
ccEffObj::DrawNoAnm
================
*/
void ccEffObj::DrawNoAnm()
{
    if ( pat != CC_EFF_PAT_END )
    {
        SetLWMatrix();
        eff.Draw( lwMatrix[3], pat );
    }
}

/*
================
ccEffObj::Animate
================
*/
int ccEffObj::Animate( int frame )
{
    if ( pat == CC_EFF_PAT_END )
    {
        return -1;
    }
    if ( pat == CC_EFF_PAT_START )
    {
        pat = frame - 1;
    }
    else
    {
        pat += (unsigned short)frame;
    }
    if ( pat >= eff.patNum )
    {
        pat = CC_EFF_PAT_END;
    }
    return pat;
}

/*
================
ccEffObj::StartAnm
================
*/
void ccEffObj::StartAnm()
{
    pat = CC_EFF_PAT_START;
}

/*
================
ccEffObj::EndAnm
================
*/
void ccEffObj::EndAnm()
{
    SetTransparency( 0.0f );
    eff.transparency = 0.0f;
    pat = CC_EFF_PAT_END;
}

/*
================
ccEffObj::CheckAnimate
================
*/
int ccEffObj::CheckAnimate()
{
    return ( pat == CC_EFF_PAT_END ) ? 0 : 1;
}

/*
================
ccObj::ccObj
================
*/
// the inline constructors of a clump's three kinds of node (see libcc3d.h)
inline ccObj::ccObj( ccCoordChunk *own, ccObjChunk *chunk, ccCoord **boneObjTbl, unsigned int boneObjNum )
{
    Init( chunk, boneObjTbl, boneObjNum );
    index = own->index;
    if ( own->succession & CC_CHUNK_TP_INHERIT )
    {
        flag |= CC_COORD_TP_INHERIT;
    }
    if ( own->succession & CC_CHUNK_PART )
    {
        partFlag = 1;
    }
    else
    {
        partFlag = 0;
    }
}

/*
================
ccObj::ccObj
================
*/
// the copy a duplicated clump makes of a node: it owns neither the model nor the shadow it points at
inline ccObj::ccObj( ccObj &src ) : ccCoord( src )
{
    index = src.index;
    model = src.model;
    shadow = src.shadow;
    dispSW = src.dispSW;
    shadowSW = src.shadowSW;
    fogSW = src.fogSW;
    aa1SW = src.aa1SW;
    dupModel = 0;
    dupShadow = 0;
    partFlag = src.partFlag;
}

/*
================
ccEffObj::ccEffObj
================
*/
inline ccEffObj::ccEffObj( ccEffChunk *chunk, ccCoordChunk *own )
{
    Init( chunk );
    index = own->index;
    if ( own->succession & CC_CHUNK_TP_INHERIT )
    {
        flag |= CC_COORD_TP_INHERIT;
    }
    if ( own->succession & CC_CHUNK_PART )
    {
        partFlag = 1;
    }
    else
    {
        partFlag = 0;
    }
}

/*
================
ccPart::ccPart
================
*/
inline ccPart::ccPart( ccPartChunk *chunk, ccCoordChunk *own )
{
    Init( chunk );
    index = own->index;
}

/*
================
ccClump::LinkObjects
================
*/
inline void ccClump::LinkObjects()
{
    for ( int i = 0; i < objNum; i++ )
    {
        if ( ( (ccClumpChunk *)index->chunk )->parentTbl[i] != -1 )
        {
            objTbl[i]->parent = objTbl[( (ccClumpChunk *)index->chunk )->parentTbl[i]];
        }
        else
        {
            objTbl[i]->parent = this;
        }
    }
}

/*
================
ccClump::Init
================
*/
void ccClump::Init( ccClumpChunk *chunk )
{
    ccChunkIndex *baseIndex;
    ccChunkIndex *objIndex;
    int i;

    index = chunk->index;
    ccstag = CC_CCS_CLUMP;
    if ( chunk )
    {
        dupObj = 1;
        objTbl = (ccCoord **)ccMalloc( chunk->objNum * 4 );
        objNum = chunk->objNum;
        for ( i = 0; i < objNum; i++ )
        {
            objIndex = chunk->objIndexTbl[i];
            if ( ( baseIndex = ccGetExternalIndex( objIndex ) ) != 0 )
            {
                switch ( baseIndex->ccstag )
                {
                case CC_CCS_OBJECT:
                    objTbl[i] = new ccObj( (ccCoordChunk *)objIndex->chunk, (ccObjChunk *)baseIndex->chunk,
                        objTbl, objNum );
                    break;
                case CC_CCS_EFFECT:
                    objTbl[i] = new ccEffObj( (ccEffChunk *)baseIndex->chunk, (ccCoordChunk *)objIndex->chunk );
                    break;
                case CC_CCS_PART:
                    objTbl[i] = new ccPart( (ccPartChunk *)baseIndex->chunk, (ccCoordChunk *)objIndex->chunk );
                    break;
                }
            }
        }
        LinkObjects();
    }
    else
    {
        objTbl = 0;
        objNum = 0;
        dupObj = 0;
    }
}

/*
================
ccClump::~ccClump
================
*/
ccClump::~ccClump()
{
    int i;

    if ( dupObj )
    {
        for ( i = 0; i < objNum; i++ )
        {
            switch ( objTbl[i]->ccstag )
            {
            case CC_CCS_OBJECT:
                delete (ccObj *)objTbl[i];
                break;
            case CC_CCS_EFFECT:
                delete (ccEffObj *)objTbl[i];
                break;
            case CC_CCS_PART:
                delete (ccPart *)objTbl[i];
                break;
            }
        }
        ccFree( objTbl );
    }
}

/*
================
ccClump::Duplicate
================
*/
void ccClump::Duplicate( unsigned int dup )
{
    ccCoord * *oldObjTbl;
    int i;

    if ( dup & CC_DUP_OBJS )
    {
        oldObjTbl = objTbl;
        objTbl = (ccCoord **)ccMalloc( objNum * 4 );
        for ( i = 0; i < objNum; i++ )
        {
            if ( oldObjTbl[i] )
            {
                switch ( oldObjTbl[i]->ccstag )
                {
                case CC_CCS_OBJECT:
                    objTbl[i] = new ccObj( *(ccObj *)oldObjTbl[i] );
                    if ( dupObj )
                    {
                        ccASSERT( 0 );
                        delete (ccObj *)oldObjTbl[i];
                    }
                    break;
                case CC_CCS_EFFECT:
                    ccASSERT( 0 );
                    break;
                case CC_CCS_PART:
                    ccASSERT( 0 );
                    break;
                }
            }
        }
        LinkObjects();
        dupObj = 1;
    }
    for ( i = 0; i < objNum; i++ )
    {
        if ( objTbl[i] )
        {
            switch ( objTbl[i]->ccstag )
            {
            case CC_CCS_OBJECT:
                ( (ccObj *)objTbl[i] )->Duplicate( dup );
                ( (ccObj *)objTbl[i] )->SetBoneObjTbl( objTbl, objNum );
                break;
            case CC_CCS_EFFECT:
                ccASSERT( 0 );
                break;
            case CC_CCS_PART:
                ccASSERT( 0 );
                break;
            }
        }
    }
}

/*
================
ccClump::HitEnable
================
*/
void ccClump::HitEnable()
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model && ( (ccObj *)objTbl[i] )->model->hit )
            {
                ( (ccObj *)objTbl[i] )->model->hit->HitEnable( 0 );
            }
            break;
        }
    }
}

/*
================
ccClump::HitEnable
================
*/
void ccClump::HitEnable( int type )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model )
            {
                ( (ccObj *)objTbl[i] )->model->HitEnable( type );
            }
            break;
        }
    }
}

/*
================
ccClump::HitDisable
================
*/
void ccClump::HitDisable()
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model && ( (ccObj *)objTbl[i] )->model->hit )
            {
                ( (ccObj *)objTbl[i] )->model->hit->HitDisable();
            }
            break;
        }
    }
}

/*
================
ccClump::SetHitMatrix
================
*/
void ccClump::SetHitMatrix( ccCoord *coord )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model )
            {
                ( (ccObj *)objTbl[i] )->model->SetHitMatrix( coord );
            }
            break;
        }
    }
}

/*
================
ccClump::SetHitMatrix
================
*/
void ccClump::SetHitMatrix( float (*lwMatrix)[4] )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model )
            {
                ( (ccObj *)objTbl[i] )->model->SetHitMatrix( lwMatrix );
            }
            break;
        }
    }
}

/*
================
ccClump::GetObjAdrsF
================
*/
ccCoord *ccClump::GetObjAdrsF( char const *name, int f, ccSubstSearchResult *result )
{
    ccChunkIndex *index;
    int i;
    ccSearchChunkName tmp;

    ccSetSearchChunkName( tmp, name );
    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            index = ( (ccObj *)objTbl[i] )->index;
            break;
        case CC_CCS_EFFECT:
            index = ( (ccEffObj *)objTbl[i] )->index;
            break;
        case CC_CCS_PART:
            index = ( (ccPart *)objTbl[i] )->index;
            break;
        default:
            continue;
        }
        index = ccMatchIndex( tmp, index );
        if ( index )
        {
            if ( result )
            {
                result->SetTbl( objTbl[i], objTbl[i]->ccstag );
            }
            else
            {
                return objTbl[i];
            }
        }
    }
    if ( result == 0 )
    {
        ccASSERT( f );
    }
    return 0;
}

/*
================
ccClump::ChangeTex
================
*/
void ccClump::ChangeTex( ccTexChunk *texChunk, ccMaterialChunk *check )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model )
            {
                ( (ccObj *)objTbl[i] )->model->ChangeTex( texChunk, check );
            }
            break;
        case CC_CCS_EFFECT:
            break;
        }
    }
}

/*
================
ccClump::ChangeClut
================
*/
void ccClump::ChangeClut( ccClutChunk *clutChunk, ccClutChunk *check )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model )
            {
                ( (ccObj *)objTbl[i] )->model->ChangeClut( clutChunk, check );
            }
            break;
        case CC_CCS_EFFECT:
            ( (ccEffObj *)objTbl[i] )->ChangeClut( clutChunk, check );
            break;
        }
    }
}

/*
================
ccClump::ChangeClut
================
*/
void ccClump::ChangeClut( ccClutChunk *clutChunk, ccMaterialChunk *check )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            if ( ( (ccObj *)objTbl[i] )->model )
            {
                ( (ccObj *)objTbl[i] )->model->ChangeClut( clutChunk, check );
            }
            break;
        case CC_CCS_EFFECT:
            break;
        }
    }
}

/*
================
ccClump::SetFogSw
================
*/
void ccClump::SetFogSw( int sw )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            ( (ccObj *)objTbl[i] )->fogSW = sw;
            break;
        case CC_CCS_EFFECT:
            ( (ccEffObj *)objTbl[i] )->eff.SetFogSw( sw );
            break;
        }
    }
}

/*
================
ccClump::SetShadowSw
================
*/
void ccClump::SetShadowSw( int sw )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            ( (ccObj *)objTbl[i] )->shadowSW = sw;
            break;
        }
    }
}

/*
================
ccClump::SetTransparency
================
*/
void ccClump::SetTransparency( float t )
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            objTbl[i]->SetTransparency( t );
            break;
        }
    }
}

/*
================
ccModelDmaTag_GetUseSize
================
*/
unsigned int ccModelDmaTag_GetUseSize( unsigned int vertexNum, unsigned short type )
{
    unsigned int n;

    n = ( vertexNum + 47 ) / 48;
    return ( n * ( ( ( type & 1 ) ? 1 : 2 ) + 5 + ( ( type & 1 ) ? 0 : 1 ) + ( ( type & 0x400 ) ? 0 : 1 ) ) + 2 )
        * 16;
}

/*
================
ccModelDmaVertex_GetUseSize
================
*/
unsigned int ccModelDmaVertex_GetUseSize( unsigned int vertexNum )
{
    unsigned int size;

    size = vertexNum * 6;
    size = ( size + 15 ) & ~15;
    return size;
}

/*
================
ccModelDmaNormal_GetUseSize
================
*/
unsigned int ccModelDmaNormal_GetUseSize( unsigned int vertexNum )
{
    unsigned int size;

    size = vertexNum * 4;
    size = ( size + 15 ) & ~15;
    return size;
}

/*
================
ccModelDmaColor_GetUseSize
================
*/
unsigned int ccModelDmaColor_GetUseSize( unsigned int vertexNum )
{
    unsigned int size;

    size = vertexNum * 4;
    size = ( size + 15 ) & ~15;
    return size;
}

/*
================
ccModelDmaST_GetUseSize
================
*/
unsigned int ccModelDmaST_GetUseSize( unsigned int vertexNum )
{
    unsigned int size;

    size = vertexNum * 4;
    size = ( size + 15 ) & ~15;
    return size;
}

// invented names: what starts a strip's packet: the DMA tag, the VIF codes and the GIF tag they unpack
struct ccStripTop
{   // size 0x30
    _sceDmaTag tag;                              // 0x00
    unsigned int vif[4];                         // 0x10
    unsigned long gifTag[2];                     // 0x20
};

// the first strip's offset in the VU's double buffer, by the buffer
static int triOffsTbl[2] = { 0x276, 0xec };

/*
================
ccModelDmaTag_SetTag
================
*/
void ccModelDmaTag_SetTag( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type )
{
    int sk2;
    int cnt;
    int num;

    sk2 = ( ( type & 1 ) ? 0 : 1 ) + ( ( ( type & 1 ) ? 1 : 2 ) + 1 + ( ( type & 0x400 ) ? 0 : 1 ) );
    *(u_long128 *)dp = 0;
    dp->id = 0x10;
    dp->qwc = 0;
    dp->p[0] = 0x030000ec;
    dp->p[1] = 0x0200018a;
    dp += 1;
    for ( cnt = 0, num = vertexNum; num > 0; cnt++, num -= 48 )
    {
        int size = num < 48 ? num : 48;
        *(u_long128 *)dp = 0;
        dp->id = 0x10;
        dp->qwc = 2;
        ( (ccStripTop *)dp )->vif[0] = 0;
        ( (ccStripTop *)dp )->vif[1] = 0x10000000;
        ( (ccStripTop *)dp )->vif[2] = 0x05000000;
        ( (ccStripTop *)dp )->vif[3] = 0x6c01c000;
        *(u_long128 *)( (ccStripTop *)dp )->gifTag = 0;
        ( (ccStripTop *)dp )->gifTag[0] = (long)size | 0x4000000000008000;
        ( (ccStripTop *)dp )->gifTag[1] = 0x512a;
        dp += 3;
        dp += sk2;
        *(u_long128 *)dp = 0;
        dp->id = 0x10;
        dp->qwc = 0;
        dp->p[0] = triOffsTbl[cnt & 1] | 0x04000000;
        if ( type & 1 )
        {
            dp->p[1] = ( (int)( cnt == 0 ? mc02_Start00 : mc02_Start01 ) >> 3 ) | 0x14000000;
        }
        else
        {
            dp->p[1] = ( (int)( cnt == 0 ? mc01_Start00 : mc01_Start01 ) >> 3 ) | 0x14000000;
        }
        dp += 1;
    }
    *(u_long128 *)dp = 0;
    dp->id = 0x60;
    dp->qwc = 0;
    dp->p[0] = 0;
    dp->p[1] = 0x01000404;
}

/*
================
ccModelDmaTag_SetVertex
================
*/
void ccModelDmaTag_SetVertex( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type,
    ccModelDmaVertex *vertexData )
{
    int sk2;
    int cnt;
    int num;

    sk2 = ( ( type & 1 ) ? 1 : 2 ) + ( ( type & 1 ) ? 0 : 1 ) + ( ( type & 0x400 ) ? 0 : 1 ) + 1;
    dp += 1;
    for ( cnt = 0, num = vertexNum; num > 0; cnt++, num -= 48 )
    {
        int size = num < 48 ? num : 48;
        dp += 3;
        *(u_long128 *)dp = 0;
        dp->id = 0x30;
        dp->qwc = ( size * sizeof( ccModelDmaVertex ) + 15 ) >> 4;
        dp->next = (_sceDmaTag *)&vertexData[cnt * 48];
        dp->p[0] = 0x05000000;
        dp->p[1] = ( size << 16 ) | 0x69008009;
        dp += 1;
        dp += sk2;
    }
}

/*
================
ccModelDmaTag_SetNormal
================
*/
void ccModelDmaTag_SetNormal( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type,
    ccModelDmaNormal *normalData )
{
    int sk2;
    int cnt;
    int num;

    if ( normalData == 0 )
    {
        return;
    }
    dp += 1;
    sk2 = ( ( type & 1 ) ? 0 : 1 ) + ( ( type & 0x400 ) ? 0 : 1 ) + 1;
    for ( cnt = 0, num = vertexNum; num > 0; cnt++, num -= 48 )
    {
        int size = num < 48 ? num : 48;
        if ( type & 1 )
        {
            dp += 4;
            *(u_long128 *)dp = 0;
            dp->id = 0x30;
            dp->qwc = ( size * sizeof( ccModelDmaNormal ) + 15 ) >> 4;
            dp->next = (_sceDmaTag *)&normalData[cnt * 48];
            dp->p[0] = 0x05000000;
            dp->p[1] = ( size << 16 ) | 0x6e00800a;
            dp += 1;
        }
        else
        {
            dp += 4;
            *(u_long128 *)dp = 0;
            dp->id = 0x10;
            dp->qwc = 0;
            dp->p[0] = 0x20000000;
            dp->p[1] = 0x3f3f3f3f;
            dp += 1;
            *(u_long128 *)dp = 0;
            dp->id = 0x30;
            dp->qwc = ( size * sizeof( ccModelDmaNormal ) + 15 ) >> 4;
            dp->next = (_sceDmaTag *)&normalData[cnt * 48];
            dp->p[0] = 0x05000000;
            dp->p[1] = ( size << 16 ) | 0x7e008009;
            dp += 1;
        }
        dp += sk2;
    }
}

/*
================
ccModelDmaTag_SetColor
================
*/
void ccModelDmaTag_SetColor( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type,
    ccModelDmaColor *colorData )
{
    int sk2;
    int sk1;
    int cnt;
    int num;
    static colorTbl defaultDmaColorData[4] = {
        { { 0x80808080, 0x80808080, 0x80808080, 0x80808080 } },
        { { 0x80808080, 0x80808080, 0x80808080, 0x80808080 } },
        { { 0x80808080, 0x80808080, 0x80808080, 0x80808080 } },
        { { 0x80808080, 0x80808080, 0x80808080, 0x80808080 } },
    };

    if ( type & 1 )
    {
        return;
    }
    sk1 = ( ( type & 1 ) ? 1 : 2 ) + 4;
    sk2 = ( ( type & 0x400 ) ? 0 : 1 ) + 1;
    dp += 1;
    if ( type & 0x200 )
    {
        for ( num = vertexNum; num > 0; num -= 48 )
        {
            dp += sk1;
            *(u_long128 *)dp = 0;
            dp->id = 0x30;
            dp->qwc = 3;
            dp->next = (_sceDmaTag *)defaultDmaColorData;
            dp->p[0] = 0x05000000;
            dp->p[1] = 0x6230c00a;
            dp += 1;
            dp += sk2;
        }
    }
    else
    {
        for ( cnt = 0, num = vertexNum; num > 0; cnt++, num -= 48 )
        {
            int size = num < 48 ? num : 48;
            dp += sk1;
            *(u_long128 *)dp = 0;
            dp->id = 0x30;
            dp->qwc = ( size * sizeof( ccModelDmaColor ) + 15 ) >> 4;
            dp->next = (_sceDmaTag *)&colorData[cnt * 48];
            dp->p[0] = 0x05000000;
            dp->p[1] = ( size << 16 ) | 0x6e00c00a;
            dp += 1;
            dp += sk2;
        }
    }
}

/*
================
ccModelDmaTag_SetST
================
*/
void ccModelDmaTag_SetST( _sceDmaTag *dp, unsigned int vertexNum, unsigned short type, ccModelDmaST *stData )
{
    int sk1;
    int cnt;
    int num;

    if ( type & 0x400 )
    {
        return;
    }
    sk1 = ( ( type & 1 ) ? 1 : 2 ) + 4 + ( ( type & 1 ) ? 0 : 1 );
    dp += 1;
    for ( cnt = 0, num = vertexNum; num > 0; cnt++, num -= 48 )
    {
        int size = num < 48 ? num : 48;
        dp += sk1;
        *(u_long128 *)dp = 0;
        dp->id = 0x30;
        dp->qwc = ( size * sizeof( ccModelDmaST ) + 15 ) >> 4;
        dp->next = (_sceDmaTag *)&stData[cnt * 48];
        dp->p[0] = 0x05000001;
        dp->p[1] = ( size << 16 ) | 0x6500c00b;
        dp += 2;
    }
}

/*
================
ccModelDmaData_SetDmaTag
================
*/
void ccModelDmaData_SetDmaTag( ccMmat *mmat, unsigned short type )
{
    ccModelDmaTag_SetTag( mmat->dmaTagData, mmat->vertexNum, type );
    ccModelDmaTag_SetVertex( mmat->dmaTagData, mmat->vertexNum, type, mmat->vertexData );
    ccModelDmaTag_SetNormal( mmat->dmaTagData, mmat->vertexNum, type, mmat->normalData );
    ccModelDmaTag_SetColor( mmat->dmaTagData, mmat->vertexNum, type, mmat->colorData );
    ccModelDmaTag_SetST( mmat->dmaTagData, mmat->vertexNum, type, mmat->stData );
}

// invented name: the tag list headTag..tailTag linked in behind tag (the same helper as sysblt.cpp's)
static inline void ccLinkPacketAfter( _sceDmaTag *headTag, _sceDmaTag *tailTag, _sceDmaTag *tag )
{
    if ( ( 1 << ( tag->id >> 4 ) ) & 0x39 )
    {
        tag += tag->qwc + 1;
    }
    if ( ( 1 << ( tailTag->id >> 4 ) ) & 0x39 )
    {
        tailTag += tailTag->qwc + 1;
    }
    tailTag->next = tag->next;
    tag->next = headTag;
}

// invented name: the view's bounding box clip planes in screen space, the near one and the far one
// (their depths go in by value: retail keeps them in registers across the two projections)
static inline void ccSetScissor( ccModel_MatrixPacket *pk, ccView *view, float *v, float fz, float nz )
{
    v[0] = 0;
    v[1] = 0;
    v[2] = fz;
    v[3] = 1.0f;
    sceVu0ApplyMatrix( v, view->view_screen, v );
    pk->d0.scissorMin[0] = -view->bboxClipMin[0];
    pk->d0.scissorMin[1] = -view->bboxClipMin[1];
    pk->d0.scissorMin[2] = v[2] / -fz;
    pk->d0.scissorMin[3] = -1.0f;
    v[0] = 0;
    v[1] = 0;
    v[2] = nz;
    v[3] = 1.0f;
    sceVu0ApplyMatrix( v, view->view_screen, v );
    pk->d0.scissorMax[0] = view->bboxClipMax[0];
    pk->d0.scissorMax[1] = view->bboxClipMax[1];
    pk->d0.scissorMax[2] = v[2] / nz;
    pk->d0.scissorMax[3] = 1.0f;
}

static void ccSetFogBlendColor( float &fog, unsigned int &fogCol, float zz, int flag );

/*
================
ccSetFogBlendColor
================
*/
static void ccSetFogBlendColor( float &fog, unsigned int &fogCol, float zz, int flag )
{
    int b0;
    int g0;
    int r0;
    float br;
    float fr;
    float tr;
    float nz;
    float fz;
    if ( flag )
    {
        fog = ( 100.0f - ccDrawEnv::active->blendRate ) * 2.55f;
        fogCol = ccDrawEnv::active->blendColor;
        return;
    }
    nz = ccDrawEnv::active->fogNear;
    fz = ccDrawEnv::active->fogFar;
    if ( !( nz < zz ) )
    {
        br = ccDrawEnv::active->blendRate;
        fr = ccDrawEnv::active->nearRate;
    }
    else if ( fz <= zz )
    {
        br = 0.0f;
        fr = ccDrawEnv::active->farRate;
    }
    else
    {
        br = ccDrawEnv::active->blendRate * ( fz - zz ) / ( fz - nz );
        fr = ( zz - nz ) * ( ccDrawEnv::active->farRate + ccDrawEnv::active->nearRate ) / ( fz - nz );
    }
    tr = 1.0f / ( br + fr );
    g0 = ( ccDrawEnv::active->fogColor >> 8 ) & 0xff;
    r0 = ccDrawEnv::active->fogColor & 0xff;
    b0 = ( ccDrawEnv::active->fogColor >> 16 ) & 0xff;
    r0 = (int)( tr * ( br * (int)( ccDrawEnv::active->blendColor & 0xff ) + fr * r0 ) );
    g0 = (int)( tr * ( br * (int)( ( ccDrawEnv::active->blendColor >> 8 ) & 0xff ) + fr * g0 ) );
    b0 = (int)( tr * ( br * (int)( ( ccDrawEnv::active->blendColor >> 16 ) & 0xff ) + fr * b0 ) );
    fogCol = r0 + ( g0 << 8 ) + ( b0 << 16 );
    br = br > fr ? br : fr;
    fog = ( 100.0f - br ) * 2.55f;
}

// invented name: the material's texture offset (u and v read as one word)
static inline unsigned int ccGetMaterialUV( ccMaterial *mat )
{
    return mat ? *(unsigned int *)&mat->u : 0;
}


/*
================
ccSetModelPacket
================
*/
_sceDmaTag *ccSetModelPacket( ccDrawModelParam *param )
{
    ccModel_ModelPacket *pk;
    if ( !param->dmaTagData )
    {
        param->dmaTagData = (_sceDmaTag *)param->layer->packetCtrl.GetWork(
            ccModelDmaTag_GetUseSize( param->vertexNum, param->type ) );
        if ( !param->dmaTagData )
        {
            return 0;
        }
        ccModelDmaTag_SetTag( param->dmaTagData, param->vertexNum, param->type );
        ccModelDmaTag_SetVertex( param->dmaTagData, param->vertexNum, param->type, param->vertexData );
        ccModelDmaTag_SetNormal( param->dmaTagData, param->vertexNum, param->type, param->normalData );
        ccModelDmaTag_SetColor( param->dmaTagData, param->vertexNum, param->type, param->colorData );
        ccModelDmaTag_SetST( param->dmaTagData, param->vertexNum, param->type, param->stData );
    }
    pk = (ccModel_ModelPacket *)param->layer->packetCtrl.GetWork( sizeof( ccModel_ModelPacket ) );
    if ( pk )
    {
        unsigned int uv = ccGetMaterialUV( param->mmat->material );

        ccSetDmaTag( &pk->d0.callTag, 0x50, 2, param->dmaTagData );
        ccSetDmaTag( &pk->d1.nextTag, 0x20, 0 );
        ccLinkPacketAfter( &pk->d1.nextTag, &pk->d1.nextTag, &pk->d0.callTag );
        pk->d0.vif0[0] = 0x11000000;
        pk->d0.vif0[1] = 0x05000000;
        pk->d0.vif0[2] = 0x01000104;
        pk->d0.vif0[3] = 0x30000000;
        pk->d0.vif0[4] = ( uv >> 4 ) & 0xff;
        pk->d0.vif0[5] = ( uv >> 20 ) & 0xff;
        pk->d0.vif0[6] = 0x3d800000;
        pk->d0.vif0[7] = 0x3f800000;
    }
    return &pk->d0.callTag;
}

/*
================
ccSetMatrixPacket
================
*/
static ccModel_MatrixPacket *ccSetMatrixPacket( ccDrawModelParam *param )
{
    struct S
    {
        float v[4];
        float unk_10[4];
        float m1[4][4];
        float m2[4][4];
    };

    ccModel_MatrixPacket *pk;                // s1
    S *s;                                    // v0
    ccView *view;                            // s2
    ccDrawEnv *env;                          // s3
    unsigned int fogCol;                     // sp+120
    float fog;                               // sp+124

    pk = (ccModel_MatrixPacket *)param->layer->packetCtrl.GetWork( sizeof( ccModel_MatrixPacket ) );
    if ( pk )
    {
        s = (S *)ccSpadAlloc( sizeof( S ) );
        view = param->layer->view;
        env = param->env;
        *(u_long128 *)&pk->d0.nextTag = 0;
        pk->d0.nextTag.id = 0x20;
        pk->d0.nextTag.qwc = 21;
        *(u_long128 *)&pk->d1.nextTag = 0;
        pk->d1.nextTag.id = 0x20;
        pk->d1.nextTag.qwc = 0;
        ccLinkPacketAfter( &pk->d1.nextTag, &pk->d1.nextTag, &pk->d0.nextTag );
        pk->d0.nextTag.p[0] = 0x11000000;
        pk->d0.nextTag.p[1] = 0x50000002;
        pk->d0.gtag0[0] = 0x8001UL | ( 0x10000000UL << 32 );
        pk->d0.gtag0[1] = 14;
        pk->d0.gtagData[0][1] = 61;
        pk->d0.vtag0[0] = 0;
        pk->d0.vtag0[1] = 0x05000000;
        pk->d0.vtag0[2] = 0x01000404;
        pk->d0.vtag0[3] = 0x6c114008;
        sceVu0UnitMatrix( s->m1 );
        s->m1[0][0] = s->m1[1][1] = s->m1[2][2] = param->vertexScale;
        sceVu0MulMatrix( s->m2, *param->local_world, s->m1 );
        sceVu0MulMatrix( pk->d0.localScreen, view->world_screen, s->m2 );
        if ( param->type & 1 )
        {
            sceVu0MulMatrix( pk->d0.localLight, param->lightNormal, *param->local_world );
            pk->d0.localLight[2][3] = 0;
            pk->d0.localLight[1][3] = 0;
            pk->d0.localLight[0][3] = 0;
            pk->d0.localLight[3][2] = 0;
            pk->d0.localLight[3][1] = 0;
            pk->d0.localLight[3][0] = 0;
            sceVu0CopyMatrix( pk->d0.lightColor, param->lightColor );
        }
        *(u_long128 *)pk->d0.clipMin = *(u_long128 *)view->clipMin;
        *(u_long128 *)pk->d0.clipMax = *(u_long128 *)view->clipMax;
        ccSetScissor( pk, view, s->v, view->bboxClipMax[3], view->bboxClipMin[3] );
        if ( env->blendRate == 0.0f )
        {
            pk->d0.fogA = env->fogA;
            pk->d0.fogB = env->fogB;
            pk->d0.fogMin = env->fMin;
            pk->d0.fogMax = env->fMax;
            pk->d0.gtagData[0][0] = env->fogColor;
        }
        else
        {
            ccSetFogBlendColor( fog, fogCol, param->local_screen[3][3], (int)param->prim & 0x20 );
            pk->d0.fogB = 0;
            pk->d0.fogA = 0;
            pk->d0.fogMin = pk->d0.fogMax = fog;
            pk->d0.gtagData[0][0] = fogCol;
            param->prim |= CC_PRIM_FGE;
        }
        pk->d0.vtag1[0] = ( (int)mc_SetMatrix >> 3 ) | 0x14000000;
        pk->d0.vtag1[1] = 0x03000000;
        pk->d0.vtag1[2] = 0x02000200;
        pk->d0.vtag1[3] = 0;
        ccSpadFree( s );
    }
    return pk;
}

/*
================
ccSetMaterialPacket
================
*/
_sceDmaTag *ccSetMaterialPacket( ccDrawModelParam *param )
{
    ccModel_MaterialPacket *pk;
    unsigned long prim;
    unsigned long test1;
    ccTexChunk *texChunk;
    pk = (ccModel_MaterialPacket *)param->layer->packetCtrl.GetWork( sizeof( ccModel_MaterialPacket ) );
    if ( pk )
    {
        *(u_long128 *)&pk->nextTag = 0;
        pk->nextTag.id = 0x20;
        pk->nextTag.qwc = 12;
        pk->nextTag.p[0] = 0x11000000;
        pk->nextTag.p[1] = 0x50000009;
        pk->gtag0[0] = 0x8008UL | ( 0x10000000UL << 32 );
        pk->gtag0[1] = 14;
        pk->gtagData[0][0] = 0;
        pk->gtagData[0][1] = 63;
        texChunk = param->material->tex.texChunk;
        if ( param->type & 0x400 )
        {
            texChunk = 0;
        }
        if ( ( param->flag & 0x20 ) == 0 )
        {
            test1 = param->test | ( (long)( texChunk ? (int)( (float)texChunk->aref * param->t ) : 0 ) << 4 );
        }
        else
        {
            test1 = param->test;
        }
        if ( texChunk )
        {
            prim = param->prim | 0x50;
            if ( param->material->tex.clutChunk )
            {
                pk->gtagData[2][0] = *(unsigned long *)&texChunk->tex0 |
                                     *(unsigned long *)&param->material->tex.clutChunk->tex0;
            }
            else
            {
                pk->gtagData[2][0] = *(unsigned long *)&texChunk->tex0;
            }
            pk->gtagData[2][1] = 6;
            pk->gtagData[1][0] = *(unsigned long *)&texChunk->clamp;
            pk->gtagData[1][1] = 8;
            pk->gtagData[3][0] = *(unsigned long *)&texChunk->miptbp1;
            pk->gtagData[3][1] = 52;
            pk->gtagData[4][0] = *(unsigned long *)&texChunk->tex1 | param->tex1;
            pk->gtagData[4][1] = 20;
        }
        else
        {
            prim = param->prim | ( ( param->t == 1.0f ? 0UL : 1UL ) << 6 );
            pk->gtagData[1][1] = 127;
            pk->gtagData[2][1] = 127;
            pk->gtagData[3][1] = 127;
            pk->gtagData[4][1] = 127;
        }
        pk->gtagData[5][0] = param->alpha;
        pk->gtagData[5][1] = 66;
        if ( test1 & 0x10000 )
        {
            pk->gtagData[6][1] = 71;
            pk->gtagData[6][0] = test1;
            pk->gtagData[7][1] = 78;
            pk->gtagData[7][0] = ccSys->zbuf_1;
        }
        else
        {
            pk->gtagData[6][1] = 71;
            pk->gtagData[6][0] = ( test1 & ~0x70000UL ) | 0x30000;
            pk->gtagData[7][1] = 78;
            pk->gtagData[7][0] = ccSys->zbuf_1 | ( 1UL << 32 );
        }
        pk->vtag0[0] = 0x05000000;
        pk->vtag0[1] = 0x01000404;
        pk->vtag0[2] = 0x6c024008;
        *(float *)&pk->vtag0[3] = param->view->divZ;
        pk->vtag0[4] = ( ( (int)prim & ~7 ) + 5 ) << 15 | 0x40004000;
        pk->vtag0[5] = param->microCode;
        *(float *)&pk->vtag0[6] = param->t;
        pk->vtag0[7] = 0;
        pk->vtag0[8] = (int)prim << 15 | 0x40004000;
        pk->vtag0[9] = 0;
        pk->vtag0[10] = 0;
        pk->vtag0[11] = (int)mc_SetObjParam >> 3 | 0x14000000;
    }
    return &pk->nextTag;
}

/*
================
_ccCheckBoundingBoxEx
================
*/
int _ccCheckBoundingBoxEx( float (*vec)[4], ccView *view, float (*localScreen)[4], int func )
{
    int res;
    float (*scissorMax)[4];
    float (*scissorMin)[4];
    float (*clipMax)[4];
    float (*clipMin)[4];

    scissorMax = (float (*)[4])view->bboxClipMax;
    scissorMin = (float (*)[4])view->bboxClipMin;
    clipMax = (float (*)[4])view->clipMax;
    clipMin = (float (*)[4])view->clipMin;
    ccVu0WaitIdle();
    ccVu0SetMicroAddr( func );
    ccVu0LoadBoundingBoxInputs( clipMin, clipMax, scissorMin, scissorMax, localScreen, vec );
    ccVu0CallMicro();
    ccVu0WaitDone();
    ccVu0ReadResult( res );
    return res;
}

// invented name: sends the images of the materials the model uses along with the packet tag (retail inlines it
// twice in ccModel::Draw)
inline void ccModel::SendUseMaterials( ccLayer *layer, _sceDmaTag *tag )
{
    ccMaterial *mat;
    int i;

    for ( i = 0; i < useMatNum; i++ )
    {
        mat = useMatTbl[i];
        if ( mat->tex.texChunk && mat->tex.texChunk->bltData )
        {
            mat->tex.texChunk->bltData->SendUnlocked( layer, mat->tex.texChunk->mipmap + 1, tag );
        }
        if ( mat->tex.clutChunk && mat->tex.clutChunk->bltData )
        {
            mat->tex.clutChunk->bltData->SendUnlocked( layer, tag );
        }
    }
}

/*
================
ccModel::Draw
================
*/
#ifdef NON_MATCHING // 0013eab0 Draw__7ccModelFP16ccDrawModelParam OPEN: 6 of 471 words, register/schedule: l_mmat and nowMat swap s2 and s3 (no declaration order moves it); `lines`: the statement order before the loop is retail's
void ccModel::Draw( ccDrawModelParam *param )
{
    int bf;
    ccModel_MatrixPacket *nmdl;
    ccModel_MatrixPacket *smdl;
    _sceDmaTag *mdlpk;
    _sceDmaTag *matpk;
    ccMaterial *nowMat;
    unsigned int i;
    unsigned int l_mmatNum;
    ccMmat *l_mmat;

    if ( mmatNum == 0 )
    {
        return;
    }
    if ( param->transparency < CC_OBJ_TP_MIN )
    {
        return;
    }
    param->vertexScale = vertexScale;
    param->type = type;
    param->flag = flag;
    param->model = this;
    sceVu0MulMatrix( param->local_screen, param->view->world_screen, *param->local_world );
    bf = 2;
    if ( bbox )
    {
        bf = _ccCheckBoundingBoxEx( bbox->vertex, param->view, param->local_screen,
                                    (int)mc0_CheckBoundingBox >> 3 );
        if ( bf == 0 )
        {
            return;
        }
        sceVu0ApplyMatrix( param->center, param->local_screen, bbox->center );
        param->center[0] = param->center[0] / param->center[3];
        param->center[1] = param->center[1] / param->center[3];
        param->center[2] = param->center[2] / param->center[3];
        param->center[3] = 1.0f;
    }
    else
    {
        param->center[0] = param->local_screen[0][3] / param->local_screen[3][3];
        param->center[1] = param->local_screen[1][3] / param->local_screen[3][3];
        param->center[2] = param->local_screen[2][3] / param->local_screen[3][3];
        param->center[3] = 1.0f;
    }
    if ( type & 7 )
    {
        param->env->SetLightMatrix( param->lightNormal, param->lightColor, ( *param->local_world )[3] );
        param->microCode = bf == 1 ? (int)mc_DrawTriL >> 3 : (int)mc_DrawTriLC >> 3;
    }
    else
    {
        param->microCode = bf == 1 ? (int)mc_DrawTriFast >> 3 : (int)mc_DrawTriSFast >> 3;
    }
    param->alpha = *(unsigned long *)&alpha;
    param->test = test;
    param->flag = flag;
    if ( type & 4 )
    {
        DrawBoneType( param );
        return;
    }
    nmdl = 0;
    smdl = 0;
    l_mmatNum = mmatNum;
    l_mmat = mmat;
    for ( i = 0; i < l_mmatNum; i++, l_mmat++ )
    {
        nowMat = l_mmat->material;
        param->t = nowMat->transparency * param->transparency;
        if ( param->t < CC_OBJ_TP_MIN )
        {
            continue;
        }
        param->material = nowMat;
        param->rwflag = 0;
        param->dmaTagSize = l_mmat->dmaTagSize;
        param->dmaTagData = l_mmat->dmaTagData;
        param->vertexNum = l_mmat->vertexNum;
        param->vertexData = l_mmat->vertexData;
        param->normalData = l_mmat->normalData;
        param->colorData = l_mmat->colorData;
        param->stData = l_mmat->stData;
        param->mmat = l_mmat;
        param->mmatNum = i;
        if ( param->modifier )
        {
            param->modifier->Modify( param );
        }
        if ( param->t < CC_TP_OPAQUE || ( param->flag & CC_MODEL_BLEND ) ||
             ( nowMat->tex.texChunk ? nowMat->tex.texChunk->flag & 8 : 0 ) )
        {
            if ( smdl == 0 )
            {
                smdl = ccSetMatrixPacket( param );
                if ( smdl == 0 )
                {
                    return;
                }
            }
            mdlpk = ccSetModelPacket( param );
            if ( mdlpk == 0 )
            {
                return;
            }
            matpk = ccSetMaterialPacket( param );
            if ( matpk == 0 )
            {
                return;
            }
            ccLinkPacketAfter( mdlpk, mdlpk, &smdl->d0.nextTag );
            ccLinkPacketAfter( matpk, matpk, &smdl->d0.nextTag );
        }
        else
        {
            param->t = 1.0f;
            if ( nmdl == 0 )
            {
                nmdl = ccSetMatrixPacket( param );
                if ( nmdl == 0 )
                {
                    return;
                }
            }
            mdlpk = ccSetModelPacket( param );
            if ( mdlpk == 0 )
            {
                return;
            }
            matpk = ccSetMaterialPacket( param );
            if ( matpk == 0 )
            {
                return;
            }
            ccLinkPacketAfter( mdlpk, mdlpk, &nmdl->d0.nextTag );
            ccLinkPacketAfter( matpk, matpk, &nmdl->d0.nextTag );
        }
    }
    if ( smdl )
    {
        SendUseMaterials( param->layer, &smdl->d0.nextTag );
        param->layer->sort.Add( param->center[2], &smdl->d0.nextTag, &smdl->d1.nextTag );
    }
    if ( nmdl )
    {
        SendUseMaterials( param->layer, &nmdl->d0.nextTag );
        param->layer->AddPacketFront( &nmdl->d0.nextTag, &nmdl->d1.nextTag );
    }
}
#endif

/*
================
ccObj::Draw
================
*/
void ccObj::Draw( float tp )
{
    ccDrawModelParam *param;
    unsigned int f;

    SetLWMatrix();
    tp *= GetTransparency();
    f = 0;
    if ( model && dispSW == CC_OBJ_DISP && !( tp <= CC_OBJ_TP_MIN ) )
    {
        f |= CC_DRAW_MODEL;
    }
    if ( shadow && shadowSW )
    {
        f |= CC_DRAW_SHADOW;
    }
    if ( f )
    {
        param = (ccDrawModelParam *)ccSpadAlloc( sizeof( ccDrawModelParam ) );
        param->modifier = modifier;
        param->local_world = &lwMatrix;
        param->layer = ccLayer::active;
        param->view = param->layer->view;
        param->env = ccDrawEnv::active;
        param->transparency = tp;
        param->tex1 = *(unsigned long *)&param->env->tex1;
        param->prim = SCE_GS_SET_PRIM( SCE_GS_PRIM_TRISTRIP, 1, 0, fogSW, 0, aa1SW, 0, 0, 0 );
        if ( f & CC_DRAW_MODEL )
        {
            model->Draw( param );
        }
        if ( f & CC_DRAW_SHADOW )
        {
            shadow->Draw( param );
        }
        ccSpadFree( param );
    }
}

/*
================
ccObj::CheckBoundingBox
================
*/
int ccObj::CheckBoundingBox()
{
    if ( model )
    {
        SetLWMatrix();
        return model->CheckBoundingBox( lwMatrix );
    }
    return 0;
}

/*
================
ccClump::Draw
================
*/
void ccClump::Draw()
{
    int i;

    for ( i = 0; i < objNum; i++ )
    {
        switch ( objTbl[i]->ccstag )
        {
        case CC_CCS_OBJECT:
            ( (ccObj *)objTbl[i] )->Draw( 1.0f );
            break;
        case CC_CCS_EFFECT:
            ( (ccEffObj *)objTbl[i] )->DrawNoAnm();
            break;
        }
    }
}

// invented name: absolute value (the pivot search of sceVu0InversMatrix2)
static inline float ccAbsFloat( float x )
{
    return x < 0.0f ? -x : x;
}

/*
================
sceVu0InversMatrix2
================
*/
void sceVu0InversMatrix2( float (*m0)[4], float (*m2)[4] )
{
    float m1[4][4];
    unsigned int r;
    unsigned int c;
    unsigned int cc;
    unsigned int rowMax;
    unsigned int row;
    float tmp;
    sceVu0CopyMatrix( m1, m2 );
    sceVu0UnitMatrix( m0 );
    for ( c = 0; c < 4; c++ )
    {
        rowMax = c;
        for ( r = c + 1; r < 4; r++ )
        {
            if ( ccAbsFloat( m1[c][r] ) > ccAbsFloat( m1[c][rowMax] ) )
            {
                rowMax = r;
            }
        }
        if ( m1[rowMax][c] == 0.0f )
        {
            sceVu0UnitMatrix( m0 );
        }
        for ( cc = 0; cc < 4; cc++ )
        {
            tmp = m1[cc][c];
            m1[cc][c] = m1[cc][rowMax];
            m1[cc][rowMax] = tmp;
            tmp = m0[cc][c];
            m0[cc][c] = m0[cc][rowMax];
            m0[cc][rowMax] = tmp;
        }
        tmp = 1.0f / m1[c][c];
        for ( cc = 0; cc < 4; cc++ )
        {
            m1[cc][c] *= tmp;
            m0[cc][c] *= tmp;
        }
        for ( row = 0; row < 4; row++ )
        {
            if ( row != c )
            {
                tmp = m1[c][row];
                for ( cc = 0; cc < 4; cc++ )
                {
                    m1[cc][row] -= tmp * m1[cc][c];
                    m0[cc][row] -= tmp * m0[cc][c];
                }
            }
        }
    }
}


/*
================
ccModel::DrawBoneType
================
*/
void ccModel::DrawBoneType( ccDrawModelParam *param )
{
    struct S
    {
        float m0[4][4];
        float m1[4][4];
    };

    ccMaterial *matOld;
    ccMaterial *matNow;
    unsigned long test1;
    float fog;
    unsigned int fogCol;
    ccDma *dp0;
    ccMaterial *mat;
    int i;
    S *s;
    ccDma *dp;
    unsigned int qwc0;

    qwc0 = objNum * 4 + 30;
    dp = (ccDma *)param->layer->packetCtrl.GetWork( ( qwc0 + ( mmatNum * 14 + 2 ) ) * 16 );
    if ( dp == 0 )
    {
        return;
    }
    dp0 = dp;
    s = (S *)ccSpadAlloc( sizeof( S ) );
    mat = mmat->material;
    param->t = mat->transparency * param->transparency;
    sceVu0MulMatrix( s->m1, param->lightNormal, *param->local_world );
    s->m1[0][3] = s->m1[1][3] = s->m1[2][3] = 0.0f;
    s->m1[3][0] = s->m1[3][1] = s->m1[3][2] = 0.0f;
    dp->ul128 = 0;
    dp->dmaTag.qwc = qwc0 - 1;
    dp->dmaTag.id = 0x10;
    dp->ul32[2] = 0x01000404;
    dp->ul32[3] = 0x05000000;
    dp[1].ul32[0] = 0;
    dp[1].ul32[1] = 0;
    dp[1].ul32[2] = 0x13000000;
    dp[1].ul32[3] = 0x6c140000;
    sceVu0CopyMatrix( (float (*)[4])&dp[2], param->local_screen );
    sceVu0CopyMatrix( (float (*)[4])&dp[6], param->view->world_clip );
    sceVu0CopyMatrix( (float (*)[4])&dp[10], s->m1 );
    sceVu0CopyMatrix( (float (*)[4])&dp[14], param->lightColor );
    sceVu0CopyVector( (float *)&dp[18], param->view->clipMin );
    sceVu0CopyVector( (float *)&dp[19], param->view->clipMax );
    dp[20].ul32[0] = 0;
    dp[20].ul32[1] = 0;
    dp[20].ul32[2] = 0;
    dp[20].ul32[3] = 0;
    dp[21].ul32[0] = 0;
    dp[21].ul32[1] = boneFlag;
    dp[21].ul32[2] = objNum;
    dp[21].ul32[3] = *(unsigned int *)&param->t;
    dp[22].ul32[0] = 0;
    dp[22].ul32[1] = 0;
    dp[22].ul32[2] = 0;
    dp[22].ul32[3] = 0x6c000014 | ( (unsigned char)( objNum << 2 ) << 16 );
    dp += 23;
    sceVu0InversMatrix2( s->m0, *param->local_world );
    for ( i = 0; i < objNum; i++ )
    {
        objTbl[i]->SetLWMatrix();
        sceVu0MulMatrix( (float (*)[4])dp, s->m0, objTbl[i]->lwMatrix );
        dp += 4;
    }
    dp->ul32[0] = ( (int)mc03_SetParam >> 3 ) | 0x14000000;
    dp->ul32[1] = 0;
    dp->ul32[2] = 0;
    dp->ul32[3] = 0x50000006;
    if ( param->env->blendRate == 0.0f )
    {
        fog = param->env->fogB + param->env->fogA * param->local_screen[3][3];
        if ( fog < param->env->fMin )
        {
            fog = param->env->fMin;
        }
        else if ( !( fog <= param->env->fMax ) )
        {
            fog = param->env->fMax;
        }
        fogCol = param->env->fogColor;
    }
    else
    {
        ccSetFogBlendColor( fog, fogCol, param->local_screen[3][3], (int)param->prim & 0x20 );
        param->prim |= 0x20;
    }
    dp[1].ul64[0] = 0x5000000000008001UL;
    dp[1].ul64[1] = 0xeeeeeUL;
    dp[2].ul64[0] = (unsigned long)fog << 56;
    dp[2].ul64[1] = 0x0a;    // FOG
    dp[3].ul64[0] = fogCol;
    dp[3].ul64[1] = 0x3d;    // FOGCOL
    if ( !( param->flag & CC_MODEL_BLEND ) )
    {
        int aref = mat->tex.texChunk ? (int)( mat->tex.texChunk->aref * param->t ) : 0;

        test1 = param->test | ( (long)aref << 4 );
    }
    else
    {
        test1 = param->test;
    }
    if ( test1 & CC_TEST_ZTE )
    {
        dp[4].ul64[0] = test1;
        dp[4].ul64[1] = 0x47;    // TEST_1
        dp[5].ul64[0] = ccSys->zbuf_1;
        dp[5].ul64[1] = 0x4e;    // ZBUF_1
        dp += 6;
    }
    else
    {
        dp[4].ul64[0] = ( test1 & ~(unsigned long)0x70000 ) | 0x30000;
        dp[4].ul64[1] = 0x47;    // TEST_1
        dp[5].ul64[0] = ccSys->zbuf_1 | ( 1UL << 32 );
        dp[5].ul64[1] = 0x4e;    // ZBUF_1
        dp += 6;
    }
    dp[0].ul64[0] = param->alpha;
    dp[0].ul64[1] = 0x42;    // ALPHA_1
    if ( mat->tex.texChunk )
    {
        param->prim |= 0x50;
    }
    else
    {
        param->prim |= 0x40;
    }
    ccSetDmaTag( &dp[1].dmaTag, 0x20, &dp[2] );
    SendUseMaterials( param->layer, &dp[1].dmaTag );
    dp += 2;
    matOld = 0;
    for ( i = 0; i < mmatNum; i++ )
    {
        matNow = mmat[i].material;
        dp->ul128 = 0;
        dp->dmaTag.id = 0x10;
        dp->ul32[2] = 0x30000000;
        dp->ul32[3] = matNow->u & 0xfff;
        dp[1].ul32[0] = matNow->v & 0xfff;
        dp[1].ul32[1] = 0x3f800000;
        dp[1].ul32[2] = 0x3f800000;
        dp[1].ul32[3] = 0x11000000;
        dp[2].ul32[0] = 0x64014013;
        dp[2].ul32[1] = *(unsigned int *)&matNow->transparency;
        dp[2].ul32[2] = 0;
        dp[3].ul64[1] = 0xeeeeeeeeeeeeeeeeUL;
        if ( matNow == matOld || matNow->tex.texChunk == 0 )
        {
            dp->dmaTag.qwc = 3;
            dp[2].ul32[3] = 0x50000001;
            dp[3].ul64[0] = ( (unsigned long)param->prim << 47 ) | 0x0000400000008000UL;
            dp += 4;
        }
        else
        {
            dp->dmaTag.qwc = 8;
            dp[2].ul32[3] = 0x50000006;
            dp[3].ul64[0] = ( (unsigned long)param->prim << 47 ) | 0x5000400000008001UL;
            dp[4].ul64[0] = 0;
            dp[4].ul64[1] = 0x3f;    // TEXFLUSH
            if ( matNow->tex.clutChunk )
            {
                dp[5].ul64[0] =
                    *(unsigned long *)&matNow->tex.texChunk->tex0 | *(unsigned long *)&matNow->tex.clutChunk->tex0;
            }
            else
            {
                dp[5].ul64[0] = *(unsigned long *)&matNow->tex.texChunk->tex0;
            }
            dp[5].ul64[1] = 6;    // TEX0_1
            dp[6].ul64[0] = *(unsigned long *)&matNow->tex.texChunk->tex1 | param->tex1;
            dp[6].ul64[1] = 0x14;    // TEX1_1
            dp[7].ul64[0] = *(unsigned long *)&matNow->tex.texChunk->miptbp1;
            dp[7].ul64[1] = 0x34;    // MIPTBP1_1
            dp[8].ul64[0] = *(unsigned long *)&matNow->tex.texChunk->clamp;
            dp[8].ul64[1] = 8;    // CLAMP_1
            dp += 9;
        }
        matOld = matNow;
        dp->ul128 = 0;
        dp->dmaTag.id = 0x30;
        dp->dmaTag.next = (_sceDmaTag *)mmat[i].csBoneData;
        dp->dmaTag.qwc = mmat[i].csBoneSize;
        dp->ul32[2] = 0x11000000;
        dp++;
    }
    dp->ul128 = 0;
    dp->dmaTag.id = 0x20;
    if ( param->t < CC_TP_OPAQUE || ( param->flag & CC_MODEL_BLEND ) ||
         ( mat->tex.texChunk ? mat->tex.texChunk->flag & 8 : 0 ) )
    {
        param->layer->sort.Add( param->center[2], &dp0->dmaTag, &dp->dmaTag );
    }
    else
    {
        param->layer->AddPacketFront( &dp0->dmaTag, &dp->dmaTag );
    }
    ccSpadFree( s );
}

// __sinit_libcc3d.cpp: the compiler's static initializer for this unit's globals

// part of this unit, as in retail (the line tables of its debug info)
#include "shadow.cpp"

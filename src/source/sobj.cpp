// sobj.cpp -- TODO: one-line purpose

#include "source/sobj.h"
#include <math.h>

#include "source/area01.h"
#include "system/system.h"
#include "source/player.h"
#include "system/libhit.h"
#include "system/sysdrawenv.h"
#include "source/camera.h"
#include "system/libccs.h"
#include "system/libccs2.h"

/*
================
STATICOBJECT::STATICOBJECT
================
*/
#ifdef NON_MATCHING // 005cf9b0 __ct__12STATICOBJECTFP8ccStreamP15STATIC_OBJ_INFO
// Parked: retail expands an inline ccClump( ccClumpChunk * ) constructor (it would belong in
// libcc3d.h); ccClumpX stands in for it.
struct ccClumpX : public ccClump
{
    ccClumpX( ccClumpChunk *chunk ) { Init( chunk ); }
};

STATICOBJECT::STATICOBJECT( ccStream *ccs, STATIC_OBJ_INFO *info )
{
    ccDummyPosRotChunk *dmy2;
    ccDummyPosChunk *dmy;
    int i;

    clump = 0;
    anm = 0;
    for ( i = 0; i < 3; i++ )
    {
        pos[i] = 0.0f;
        rot[i] = 0.0f;
    }
    if ( info->anmname )
    {
        anm = new ccAnm;
        anm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( info->anmname, 0 ), 0 );
    }
    else
    {
        clump = new ccClumpX( (ccClumpChunk *)ccs->GetChunkAdrsF( info->clumpname, 0 ) );
    }
    if ( info->posname )
    {
        switch ( info->postype )
        {
        case 1:
            dmy = (ccDummyPosChunk *)ccs->GetChunkAdrsF( info->posname, 0 );
            sceVu0CopyVector( pos, dmy->pos );
            break;
        case 2:
            dmy2 = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( info->posname, 0 );
            sceVu0CopyVector( pos, dmy2->pos );
            sceVu0CopyVector( rot, dmy2->rot );
            break;
        }
    }
    clip = info->clip;
    type = info->type;
    if ( anm )
    {
        anm->SetMatrix_PosRotZYX( pos, rot );
    }
    if ( clump )
    {
        clump->SetMatrix_PosRotZYX( pos, rot );
    }
}
#endif

/*
================
STATICOBJECT::STATICOBJECT
================
*/
#ifdef NON_MATCHING // 005cfbc0 __ct__12STATICOBJECTFP8ccStreamP15STATIC_OBJ_INFOi
STATICOBJECT::STATICOBJECT( ccStream *ccs, STATIC_OBJ_INFO *info, int )
{
    ccDummyPosRotChunk *dmy2;
    ccDummyPosChunk *dmy;
    int i;

    clump = 0;
    anm = 0;
    for ( i = 0; i < 3; i++ )
    {
        pos[i] = 0.0f;
        rot[i] = 0.0f;
    }
    if ( info->anmname )
    {
        anm = new ccAnm;
        anm->SetLightEnv( (ccAnmOption)1 );
        anm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( info->anmname, 0 ), 0 );
    }
    else
    {
        clump = new ccClumpX( (ccClumpChunk *)ccs->GetChunkAdrsF( info->clumpname, 0 ) );
    }
    if ( info->posname )
    {
        switch ( info->postype )
        {
        case 1:
            dmy = (ccDummyPosChunk *)ccs->GetChunkAdrsF( info->posname, 0 );
            sceVu0CopyVector( pos, dmy->pos );
            break;
        case 2:
            dmy2 = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( info->posname, 0 );
            sceVu0CopyVector( pos, dmy2->pos );
            sceVu0CopyVector( rot, dmy2->rot );
            break;
        }
    }
    clip = info->clip;
    type = info->type;
    if ( anm )
    {
        anm->SetMatrix_PosRotZYX( pos, rot );
    }
    if ( clump )
    {
        clump->SetMatrix_PosRotZYX( pos, rot );
    }
}
#endif

/*
================
STATICOBJECT::~STATICOBJECT
================
*/
STATICOBJECT::~STATICOBJECT()
{
    if ( anm )
    {
        delete anm;
    }
    if ( clump )
    {
        delete clump;
    }
}

/*
================
STATICOBJECT::Draw
================
*/
#ifdef NON_MATCHING // 005cfe70 Draw__12STATICOBJECTFv MATCH-PENDING: exact through stand-in AnimateX and a local sceVu0SubVector declaration
// Parked: libvu0.h lacks sceVu0SubVector (extern declared here until it does).
extern "C" void sceVu0SubVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2 );

// Parked: retail expands the ccAnm helper that steps an animation if it has one (libccs2.h);
// AnimateX stands in for it.
inline void AnimateX( ccAnm *anm )
{
    if ( anm->anmIndex )
    {
        anm->_AnimateForward( anm->frameSpd );
    }
}

void STATICOBJECT::Draw()
{
    float lp[4];
    float camPos[4];
    float l;

    cameraGetPos( camPos, camID );
    sceVu0SubVector( lp, camPos, pos );
    l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    if ( l < clip || clip == 0.0f )
    {
        if ( anm )
        {
            AnimateX( anm );
            anm->Draw();
        }
        else
        {
            clump->Draw();
        }
    }
}
#endif

/*
================
STATICOBJECT::SetPos
================
*/
void STATICOBJECT::SetPos( float *p )
{
    sceVu0CopyVector( pos, p );
    if ( anm )
    {
        anm->SetMatrix_PosRotZYX( pos, rot );
    }
    else
    {
        clump->SetMatrix_PosRotZYX( pos, rot );
    }
}

/*
================
STATICMODEL::STATICMODEL
================
*/
#ifdef NON_MATCHING // 005cffd0 __ct__11STATICMODELFP8ccStreamP17STATIC_MODEL_INFO
// Parked: retail expands an inline ccModel( ccModelChunk * ) constructor (it would belong in
// libcc3d.h); ccModelX stands in for it.
struct ccModelX : public ccModel
{
    ccModelX( ccModelChunk *chunk ) { Init( chunk, 0, 0 ); }
};

STATICMODEL::STATICMODEL( ccStream *ccs, STATIC_MODEL_INFO *info )
{
    ccDummyPosRotChunk *dmy2;
    ccDummyPosChunk *dmy;
    int i;

    model = 0;
    for ( i = 0; i < 3; i++ )
    {
        pos[i] = 0.0f;
        rot[i] = 0.0f;
    }
    model = new ccModelX( (ccModelChunk *)ccs->GetChunkAdrsF( info->modelname, 0 ) );
    if ( model->hit )
    {
        if ( model->hit )
        {
            model->hit->HitEnable( 0 );
        }
    }
    if ( info->posname )
    {
        switch ( info->postype )
        {
        case 1:
            dmy = (ccDummyPosChunk *)ccs->GetChunkAdrsF( info->posname, 0 );
            sceVu0CopyVector( pos, dmy->pos );
            break;
        case 2:
            dmy2 = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( info->posname, 0 );
            sceVu0CopyVector( pos, dmy2->pos );
            sceVu0CopyVector( rot, dmy2->rot );
            break;
        }
    }
    clip = info->clip;
    type = info->type;
}
#endif

/*
================
STATICMODEL::~STATICMODEL
================
*/
STATICMODEL::~STATICMODEL()
{
    if ( model )
    {
        delete model;
    }
}

/*
================
STATICMODEL::Draw
================
*/
#ifdef NON_MATCHING // 005d01c0 Draw__11STATICMODELFv MATCH-PENDING: exact through a local sceVu0SubVector/TransMatrix declaration
// Parked: libvu0.h lacks sceVu0TransMatrix and sceVu0InversMatrix (extern declared here until it does).
extern "C" void sceVu0TransMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv );
extern "C" void sceVu0InversMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1 );

// the scratchpad frame Draw and DrawWithOutFog build their draw parameters in (unit-private, as the
// debug info records it)
struct S
{
    float local_world[4][4];
    ccDrawModelParam param;
};

void STATICMODEL::Draw()
{
    S *s;
    float lp[4];
    float camPos[4];
    float l;

    cameraGetPos( camPos, camID );
    sceVu0SubVector( lp, camPos, pos );
    l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0UnitMatrix( s->local_world );
    sceVu0TransMatrix( s->local_world, s->local_world, pos );
    s->param.modifier = 0;
    s->param.local_world = &s->local_world;
    s->param.layer = ccLayer::active;
    s->param.view = s->param.layer->view;
    s->param.env = ccDrawEnv::active;
    s->param.transparency = 1.0f;
    s->param.tex1 = *(unsigned long *)&s->param.env->tex1;
    s->param.prim = 44;
    model->Draw( &s->param );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
STATICMODEL::DrawWithOutFog
================
*/
#ifdef NON_MATCHING // 005d02d0 DrawWithOutFog__11STATICMODELFv MATCH-PENDING: exact through a local sceVu0TransMatrix declaration
void STATICMODEL::DrawWithOutFog()
{
    S *s;
    float l;
    float lp[4];

    ccTransPosW2P( lp, pos );
    l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    if ( l < clip || clip == 0.0f )
    {
        s = (S *)ccSys->spadAdrs;
        ccSys->spadAdrs = (unsigned int)( s + 1 );
        sceVu0UnitMatrix( s->local_world );
        sceVu0TransMatrix( s->local_world, s->local_world, pos );
        s->param.modifier = 0;
        s->param.local_world = &s->local_world;
        s->param.layer = ccLayer::active;
        s->param.view = s->param.layer->view;
        s->param.env = ccDrawEnv::active;
        s->param.transparency = 1.0f;
        s->param.tex1 = *(unsigned long *)&s->param.env->tex1;
        s->param.prim = 12;
        model->Draw( &s->param );
        ccSys->spadAdrs = (unsigned int)s;
    }
}
#endif

/*
================
STATICMODEL::SetPos
================
*/
#ifdef NON_MATCHING // 005d03f0 SetPos__11STATICMODELFPf MATCH-PENDING: exact through stand-in SetHitMatrixX and local sceVu0TransMatrix/InversMatrix declarations
// retail expands an inline ccModel helper that sets the hit matrices (it would belong in
// libcc3d.h); SetHitMatrixX stands in for it
inline void SetHitMatrixX( ccModel *m, float hm[4][4] )
{
    if ( m->hit )
    {
        sceVu0CopyMatrix( m->hit->rm, hm );
        sceVu0InversMatrix( m->hit->im, hm );
    }
}

void STATICMODEL::SetPos( float *p )
{
    float hm[4][4];

    sceVu0CopyVector( pos, p );
    if ( model->hit )
    {
        sceVu0UnitMatrix( hm );
        sceVu0TransMatrix( hm, hm, pos );
        SetHitMatrixX( model, hm );
    }
}
#endif

/*
================
STATICMODEL::GetPos
================
*/
void STATICMODEL::GetPos( float *p )
{
    sceVu0CopyVector( p, pos );
}


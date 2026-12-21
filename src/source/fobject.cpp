// fobject.cpp -- FOBJECT, FOBJECT2 and FCOVER: the field's placed objects and cover models

#include <math.h>

#include "source/fobject.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "source/field.h"
#include "source/player.h"

#ifdef NON_MATCHING
#endif

/*
================
FOBJECT::FOBJECT
================
*/
FOBJECT::FOBJECT()
{
    type = 1;
    clump = 0;
    anm = 0;
    pos[2] = 0.0f;
    pos[1] = 0.0f;
    pos[0] = 0.0f;
    rot[2] = 0.0f;
    rot[1] = 0.0f;
    rot[0] = 0.0f;
}

/*
================
FOBJECT::~FOBJECT
================
*/
FOBJECT::~FOBJECT()
{
    if ( clump )
    {
        delete clump;
    }
    if ( anm )
    {
        delete anm;
    }
}

/*
================
FOBJECT::SetPosition2
================
*/
void FOBJECT::SetPosition2( int x, int y, int w, int h, FIELD *f, ccStream *ccs, char *name, char *anmname )
{
    float ypos;
    float xpos;

    if ( anmname )
    {
        anm = new ccAnm;
        anm->SetAnm( (ccAnmChunk *)ccs->GetChunk( anmname ), 0 );
        anm->Animate();
    }
    else
    {
        clump = new ccClump( (ccClumpChunk *)ccs->GetChunk( name ) );
    }
    f->SetObjectPosition2( x, y, w, h, clump, 0, 0.0f );
    xpos = 1200.0f * x + 1200.0f * w / 2.0f;
    ypos = 1200.0f * y + 1200.0f * h / 2.0f;
    wp[0] = xpos;
    wp[1] = ypos;
    wp[3] = 1.0f;
    mx = (int)( xpos / 600.0f );
    my = (int)( ypos / 600.0f );
}

/*
================
FOBJECT::Draw
================
*/
#ifdef NON_MATCHING // 005b0e90 Draw__7FOBJECTFPf OPEN: 24 of 117 words, retail loads the ccAnm/ccClump pointer before the fade value and computes the fade in f12 (a distance-fade helper, AGENTS.md inline context)
void FOBJECT::Draw( float * )
{
    float lp[4];
    float len;

    ccTransPosW2P( lp, wp );
    ccTransPosP2W( pos, lp );
    len = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    if ( clump )
    {
        clump->SetTransparency( len < 6700.0f ? 1.0f : ( 7200.0f - len ) / 500.0f );
        clump->SetMatrix_PosRotZYX( pos, rot );
        clump->SetHitMatrix( clump );
        clump->HitEnable();
        clump->Draw();
    }
    else
    {
        anm->Animate();
        anm->localtp = len < 6700.0f ? 1.0f : ( 7200.0f - len ) / 500.0f;
        anm->SetMatrix_PosRotZYX( pos, rot );
        anm->SetHitMatrix();
        anm->HitEnable();
        anm->Draw();
    }
}
#endif

/*
================
FOBJECT2::FOBJECT2
================
*/
FOBJECT2::FOBJECT2()
{
    type = 0;
    flag = 0;
    clump = 0;
    anm = 0;
    model = 0;
    pos[2] = 0.0f;
    pos[1] = 0.0f;
    pos[0] = 0.0f;
    rot[2] = 0.0f;
    rot[1] = 0.0f;
    rot[0] = 0.0f;
}

/*
================
FOBJECT2::~FOBJECT2
================
*/
FOBJECT2::~FOBJECT2()
{
    if ( model )
    {
        delete model;
    }
    if ( clump && flag == 0 )
    {
        delete clump;
    }
    if ( anm )
    {
        delete anm;
    }
}

/*
================
FOBJECT2::SetPosition2
================
*/
#ifdef NON_MATCHING // 005b1160 SetPosition2__8FOBJECT2FiiiiP5FIELDP8ccStreamPcPc OPEN: 5 words, the inner loop counter takes a1 where retail has a3 (AGENTS.md, inline context); reversed declarations: 9 words, while loops: same 5; permuter: no better state in 2 minutes
void FOBJECT2::SetPosition2( int x, int y, int w, int h, FIELD *f, ccStream *ccs, char *name, char *anmname )
{
    int i;
    int j;
    float ypos;
    float xpos;

    flag = 0;
    if ( anmname )
    {
        anm = new ccAnm;
        anm->SetAnm( (ccAnmChunk *)ccs->GetChunk( anmname ), 0 );
        anm->Animate();
    }
    else
    {
        clump = new ccClump( (ccClumpChunk *)ccs->GetChunk( name ) );
    }
    xpos = 1200.0f * x + 1200.0f * w / 2.0f;
    ypos = 1200.0f * y + 1200.0f * h / 2.0f;
    wp[0] = xpos;
    wp[1] = ypos;
    wp[3] = 1.0f;
    for ( j = y; j < h + y; j++ )
    {
        for ( i = x; i < w + x; i++ )
        {
            f->check[i][j] = 1;
        }
    }
    mx = (int)( xpos / 600.0f );
    my = (int)( ypos / 600.0f );
}
#endif

/*
================
FOBJECT2::Draw
================
*/
// invented names: the distance fade of a placed object; the object is evaluated before the fade value
static inline void FadeAnm2( ccAnm *a, float l )
{
    a->localtp = l < 8600.0f ? 1.0f : ( 9600.0f - l ) / 1000.0f;
}

static inline void FadeClump2( ccClump *c, float l )
{
    c->SetTransparency( l < 8600.0f ? 1.0f : ( 9600.0f - l ) / 1000.0f );
}

#ifdef NON_MATCHING // 005b13f0 Draw__8FOBJECT2Fv OPEN: 5 of 194 words, register/schedule: retail keeps the fade value in $f1 (anm) and $f12 (clump argument), this build in $f0 and $f1
void FOBJECT2::Draw()
{
    struct S
    {
        float local_world[4][4];
        ccDrawModelParam param;
    };
    S *s;
    float tmp[4];
    float l;

    sceVu0CopyVector( tmp, wp );
    ccTransPosW2P( lp, tmp );
    ccTransPosP2W( tmp, lp );
    disp = 1;
    l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    if ( l > 9600.0f )
    {
        if ( clump )
        {
            clump->HitDisable();
        }
        disp = 0;
        return;
    }
    pos[0] = tmp[0];
    pos[1] = tmp[1];
    pos[2] = tmp[2];
    pos[3] = 1.0f;
    rot[3] = 1.0f;
    if ( clump || anm )
    {
        if ( anm )
        {
            anm->Animate();
            FadeAnm2( anm, l );
            anm->SetMatrix_PosRotZYX( pos, rot );
            anm->HitEnable();
            anm->SetHitMatrix();
            anm->Draw();
        }
        else
        {
            FadeClump2( clump, l );
            clump->SetMatrix_PosRotZYX( pos, rot );
            clump->SetHitMatrix( clump );
            clump->HitEnable();
            clump->Draw();
        }
    }
    else if ( model )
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
        s->param.prim = 44;
        model->Draw( &s->param );
        ccSys->spadAdrs = (unsigned int)s;
    }
}
#endif

/*
================
FOBJECT2::HitEnable
================
*/

void FOBJECT2::HitEnable()
{
    if ( clump || anm )
    {
        if ( anm )
        {
            anm->SetTransMatrix( wp );
            anm->HitEnable();
            anm->SetHitMatrix();
        }
        else
        {
            clump->SetTransMatrix( wp );
            clump->SetHitMatrix( clump );
            clump->HitEnable();
        }
    }
}

/*
================
FCOVER::FCOVER
================
*/
FCOVER::FCOVER()
{
    type = 0;
    pos[2] = 0.0f;
    pos[1] = 0.0f;
    pos[0] = 0.0f;
    rot[2] = 0.0f;
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    model = 0;
}

/*
================
FCOVER::~FCOVER
================
*/
FCOVER::~FCOVER()
{
    if ( model )
    {
        delete model;
    }
}

/*
================
FCOVER::SetPosition
================
*/
void FCOVER::SetPosition( int , int , int t, FIELD *, ccStream *ccs, char *name, float z )
{
    model = new ccModel( (ccModelChunk *)ccs->GetChunk( name ) );
    model->Duplicate( 39 );
    switch ( t )
    {
    case 0:
        pos[0] = -300.0f;
        pos[1] = -300.0f;
        break;
    case 1:
        pos[0] = 300.0f;
        pos[1] = -300.0f;
        break;
    case 2:
        pos[0] = -300.0f;
        pos[1] = 300.0f;
        break;
    case 3:
        pos[0] = 300.0f;
        pos[1] = 300.0f;
        break;
    }
    pos[2] = 2.5f;
}

/*
================
FCOVER::Draw
================
*/
#ifdef NON_MATCHING // 005b19d0 Draw__6FCOVERFPf OPEN: 10 of 98 words, retail loads S::t early, before the param stores (AGENTS.md, inline context)
void FCOVER::Draw( float *p )
{
    struct S
    {
        float local_world[4][4];
        ccDrawModelParam param;
        float t;
    };
    S *s;
    float l;
    float lp[4];

    if ( model )
    {
        ccTransPosW2P( lp, p );
        l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
        if ( l <= 7200.0f )
        {
            s = (S *)ccSys->spadAdrs;
            ccSys->spadAdrs = (unsigned int)( s + 1 );
            sceVu0UnitMatrix( s->local_world );
            sceVu0TransMatrix( s->local_world, s->local_world, p );
            if ( l < 6700.0f )
            {
                s->t = 1.0f;
            }
            else
            {
                s->t = 7200.0f - l;
                s->t /= 500.0f;
            }
            s->param.modifier = 0;
            s->param.local_world = &s->local_world;
            s->param.layer = ccLayer::active;
            s->param.view = s->param.layer->view;
            s->param.env = ccDrawEnv::active;
            s->param.transparency = s->t;
            s->param.tex1 = *(unsigned long *)&s->param.env->tex1;
            s->param.prim = 44;
            model->Draw( &s->param );
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
}
#endif


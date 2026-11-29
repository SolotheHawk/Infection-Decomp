// fobject.cpp -- TODO: one-line purpose

#include "source/fobject.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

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
#ifdef NON_MATCHING // 005b0c50 SetPosition2__7FOBJECTFiiiiP5FIELDP8ccStreamPcPc
void FOBJECT::SetPosition2( int x, int y, int w, int h, FIELD *f, ccStream *ccs, char *name, char *anmname )
{
    float ypos;                              // $f20
    float xpos;                              // $f2
    // TODO
}
#endif

/*
================
FOBJECT::Draw
================
*/
#ifdef NON_MATCHING // 005b0e90 Draw__7FOBJECTFPf
void FOBJECT::Draw( float * )
{
    float lp[4];                             // sp+48
    float len;                               // $f20
    // TODO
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
#ifdef NON_MATCHING // 005b1160 SetPosition2__8FOBJECT2FiiiiP5FIELDP8ccStreamPcPc
void FOBJECT2::SetPosition2( int x, int y, int w, int h, FIELD *f, ccStream *ccs, char *name, char *anmname )
{
    int i;                                   // a3
    int j;                                   // a2
    float ypos;                              // $f20
    float xpos;                              // $f2
    // TODO
}
#endif

/*
================
FOBJECT2::Draw
================
*/
#ifdef NON_MATCHING // 005b13f0 Draw__8FOBJECT2Fv
void FOBJECT2::Draw()
{
    S *s;                                    // v0
    float tmp[4];                            // sp+64
    float l;                                 // $f20
    float y;                                 // sp+80
    float x;                                 // sp+80
    // TODO
}
#endif

/*
================
FOBJECT2::HitEnable
================
*/
#ifdef NON_MATCHING // 005b1700 HitEnable__8FOBJECT2Fv MATCH-PENDING: exact through the stand-in SetTransMatrix
// Parked: retail expands an inline ccCoord helper (it would belong in libcc3d.h) that builds a
// translation matrix from a position and sets matCalcSW. SetTransMatrix stands in for it.

inline void SetTransMatrix( ccCoord *c, float *p )
{
    sceVu0UnitMatrix( c->matrix );
    sceVu0TransMatrix( c->matrix, c->matrix, p );
    c->matCalcSW = 1;
}

void FOBJECT2::HitEnable()
{
    if ( clump || anm )
    {
        if ( anm )
        {
            SetTransMatrix( anm, wp );
            anm->HitEnable();
            anm->SetHitMatrix();
        }
        else
        {
            SetTransMatrix( clump, wp );
            clump->SetHitMatrix( clump );
            clump->HitEnable();
        }
    }
}
#endif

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
#ifdef NON_MATCHING // 005b19d0 Draw__6FCOVERFPf
void FCOVER::Draw( float *p )
{
    S *s;                                    // v0
    float l;                                 // $f20
    float lp[4];                             // sp+80
    // TODO
}
#endif


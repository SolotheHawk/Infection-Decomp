// fieldmesh.cpp -- FIELD_MESH: one 1200 x 1200 block of a field's ground mesh,
// placed on the field grid and drawn with a distance fade

#include "source/fieldmesh.h"
#include <math.h>

#include "source/field.h"
#include "source/player.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"

/*
================
FIELD_MESH::FIELD_MESH
================
*/
FIELD_MESH::FIELD_MESH()
{
    disp = 1;
    model = 0;
    mx = my = 0;
    ofs_x = ofs_y = 0.0f;
    pos[0] = pos[1] = pos[2] = 0.0f;
    rot[0] = rot[1] = rot[2] = 0.0f;
}

/*
================
FIELD_MESH::~FIELD_MESH
================
*/
FIELD_MESH::~FIELD_MESH()
{
    if ( model )
    {
        delete model;
    }
}

/*
================
FIELD_MESH::SetParent
================
*/
void FIELD_MESH::SetParent( FIELD *p )
{
    parent = p;
}

/*
================
FIELD_MESH::SetClump
================
*/
void FIELD_MESH::SetClump( ccStream *ccs, char *name )
{
    model = new ccModel( (ccModelChunk *)ccs->GetChunkAdrsF( name, 0 ) );
    model->Duplicate( 39 );
}

/*
================
FIELD_MESH::draw
================
*/
#ifdef NON_MATCHING // 005af5c0 draw__10FIELD_MESHFv OPEN: 11 of 110 words, the order moving with compile context (AGENTS.md, inline context); retail evaluates S::t before the draw-parameter stores, which a shared inline helper taking t explains (SetDrawParamX below is a stand-in: the same block is open in fobject's FCOVER::Draw and written out in sobj, so it belongs in a shared header, request to lane C); left: retail keeps &lp[1] in a2, this build in a0. diff class: register/schedule or referent (same calls, branches, size, frame)
inline void SetDrawParamX( ccDrawModelParam *p, float (*lw)[4][4], float trans )
{
    p->modifier = 0;
    p->local_world = lw;
    p->layer = ccLayer::active;
    p->view = p->layer->view;
    p->env = ccDrawEnv::active;
    p->transparency = trans;
    p->tex1 = *(unsigned long *)&p->env->tex1;
    p->prim = 44;
}

void FIELD_MESH::draw()
{
    struct S
    {
        float local_world[4][4];
        ccDrawModelParam param;
        float t;
    };
    S *s;
    float l;
    float tmp[4];
    float lp[4];

    sceVu0CopyVector( tmp, pos );
    ccTransPosW2P( lp, tmp );
    ccTransPosP2W( wp, lp );
    ofs_x = lp[0];
    ofs_y = lp[1];
    if ( dispSW )
    {
        l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
        if ( l < 8400.0f )
        {
            s = (S *)ccSys->spadAdrs;
            ccSys->spadAdrs = (unsigned int)( s + 1 );
            sceVu0UnitMatrix( s->local_world );
            sceVu0TransMatrix( s->local_world, s->local_world, wp );
            if ( l < 6700.0f )
            {
                s->t = 1.0f;
            }
            else
            {
                s->t = 7200.0f - l;
                s->t /= 500.0f;
            }
            SetDrawParamX( &s->param, &s->local_world, s->t );
            model->Draw( &s->param );
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
}
#endif

/*
================
FIELD_MESH::SetMESH2
================
*/
#ifdef NON_MATCHING // 005af780 SetMESH2__10FIELD_MESHFiiii OPEN: 1159 of 1223 words; calls, stores and helpers in place, but this build keeps x * 2, y * 2 and their +1/+2 forms in saved registers across the 48 helper expansions, where retail recomputes each from x and y at every call (tried: the doubling inside the helpers, -O1, -O3, -opt nocse); the scaled height also goes through $f0 before $f12 in retail. diff class: register/schedule, size or frame differs (frame 480/528)
// invented names: one vertex's height (which also widens the mesh's z range)
// and colour, read from the field grid
inline void FIELD_MESH::SetHeight( ccModelDmaVertex *v, int x, int y )
{
    float h;

    h = parent->GetHeight( x, y );
    if ( h > maxz )
    {
        maxz = h;
    }
    if ( h < minz )
    {
        minz = h;
    }
    v->z = 4096.0f * ( h / model->vertexScale );
}

inline void FIELD_MESH::SetColor( ccModelDmaColor *c, int x, int y )
{
    float col[4];

    parent->GetColor( col, x, y );
    c->r = col[0];
    c->g = col[1];
    c->b = col[2];
}

void FIELD_MESH::SetMESH2( int x, int y, int , int  )
{
    ccModelDmaColor *colorData;
    ccModelDmaNormal *normalData;
    ccModelDmaVertex *vertexData;
    ccMmat *mat;

    mat = model->mmat;
    vertexData = mat->vertexData;
    normalData = mat->normalData;
    colorData = mat->colorData;
    minz = 5000.0f;
    maxz = -5000.0f;
    SetHeight( &vertexData[0], x * 2, y * 2 + 1 );
    SetHeight( &vertexData[1], x * 2, y * 2 );
    SetHeight( &vertexData[2], x * 2 + 1, y * 2 + 1 );
    SetColor( &colorData[0], x * 2, y * 2 + 1 );
    SetColor( &colorData[1], x * 2, y * 2 );
    SetColor( &colorData[2], x * 2 + 1, y * 2 + 1 );
    SetHeight( &vertexData[3], x * 2 + 1, y * 2 );
    SetHeight( &vertexData[4], x * 2 + 1, y * 2 + 1 );
    SetHeight( &vertexData[5], x * 2, y * 2 );
    SetColor( &colorData[3], x * 2 + 1, y * 2 );
    SetColor( &colorData[4], x * 2 + 1, y * 2 + 1 );
    SetColor( &colorData[5], x * 2, y * 2 );
    SetHeight( &vertexData[6], x * 2 + 1, y * 2 + 1 );
    SetHeight( &vertexData[7], x * 2 + 1, y * 2 );
    SetHeight( &vertexData[8], x * 2 + 2, y * 2 + 1 );
    SetColor( &colorData[6], x * 2 + 1, y * 2 + 1 );
    SetColor( &colorData[7], x * 2 + 1, y * 2 );
    SetColor( &colorData[8], x * 2 + 2, y * 2 + 1 );
    SetHeight( &vertexData[9], x * 2 + 2, y * 2 );
    SetHeight( &vertexData[10], x * 2 + 2, y * 2 + 1 );
    SetHeight( &vertexData[11], x * 2 + 1, y * 2 );
    SetColor( &colorData[9], x * 2 + 2, y * 2 );
    SetColor( &colorData[10], x * 2 + 2, y * 2 + 1 );
    SetColor( &colorData[11], x * 2 + 1, y * 2 );
    SetHeight( &vertexData[12], x * 2, y * 2 + 2 );
    SetHeight( &vertexData[13], x * 2, y * 2 + 1 );
    SetHeight( &vertexData[14], x * 2 + 1, y * 2 + 2 );
    SetColor( &colorData[12], x * 2, y * 2 + 2 );
    SetColor( &colorData[13], x * 2, y * 2 + 1 );
    SetColor( &colorData[14], x * 2 + 1, y * 2 + 2 );
    SetHeight( &vertexData[15], x * 2 + 1, y * 2 + 1 );
    SetHeight( &vertexData[16], x * 2 + 1, y * 2 + 2 );
    SetHeight( &vertexData[17], x * 2, y * 2 + 1 );
    SetColor( &colorData[15], x * 2 + 1, y * 2 + 1 );
    SetColor( &colorData[16], x * 2 + 1, y * 2 + 2 );
    SetColor( &colorData[17], x * 2, y * 2 + 1 );
    SetHeight( &vertexData[18], x * 2 + 1, y * 2 + 2 );
    SetHeight( &vertexData[19], x * 2 + 1, y * 2 + 1 );
    SetHeight( &vertexData[20], x * 2 + 2, y * 2 + 2 );
    SetColor( &colorData[18], x * 2 + 1, y * 2 + 2 );
    SetColor( &colorData[19], x * 2 + 1, y * 2 + 1 );
    SetColor( &colorData[20], x * 2 + 2, y * 2 + 2 );
    SetHeight( &vertexData[21], x * 2 + 2, y * 2 + 1 );
    SetHeight( &vertexData[22], x * 2 + 2, y * 2 + 2 );
    SetHeight( &vertexData[23], x * 2 + 1, y * 2 + 1 );
    SetColor( &colorData[21], x * 2 + 2, y * 2 + 1 );
    SetColor( &colorData[22], x * 2 + 2, y * 2 + 2 );
    SetColor( &colorData[23], x * 2 + 1, y * 2 + 1 );
    model->bbox->center[2] = ( minz + maxz ) / 2.0f;
    model->bbox->vertex[0][2] = minz;
    model->bbox->vertex[1][2] = maxz;
}
#endif

/*
================
FIELD_MESH::RelocateMesh
================
*/
#ifdef NON_MATCHING // 005b0aa0 RelocateMesh__10FIELD_MESHFii OPEN: 28 of 53 words; retail keeps the two "pos[i] += 0.0f" adds this build folds away (an inline helper or named offset that is 0 would explain them), and loads my, mx once before the dispSW store for both check3 and SetMESH2 (an inline helper taking ( mx, my ), AGENTS.md argument loaded early). diff class: register/schedule, size or frame differs (words 53/47)
void FIELD_MESH::RelocateMesh( int x, int y )
{
    mx = x;
    my = y;
    pos[0] = 600.0f + 1200.0f * x;
    pos[1] = 600.0f + 1200.0f * y;
    dispSW = 1;
    if ( parent->check3[mx][my] == 1 )
    {
        dispSW = 0;
    }
    pos[0] += 0.0f;
    pos[1] += 0.0f;
    SetMESH2( mx, my, 2, 2 );
}
#endif


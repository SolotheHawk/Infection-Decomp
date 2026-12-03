// water.cpp -- the water surface: UV modification of a water object's texture (waterUVModifi, waterUVModifi2)

#include "source/water.h"
#include "system/libcc3d.h"
#include "system/system.h"
#include "system/sysview.h"
#include "sdk/libvu0.h"
#include <math.h>

/*
================
waterUVModifi
================
*/
#ifdef NON_MATCHING // 00502330 waterUVModifi__FP5ccObj OPEN: 7 of 166 words, register only: retail takes a2/a3 for the screen-offset constants and the second stData index where this build takes a0/a1
void waterUVModifi( ccObj *obj )
{
    struct S
    {
        int i;
        float u;
        float v;
        int vertexNum;
        ccModel *model;
        ccMmat *mat;
        ccModelDmaVertex *vertexData;
        ccModelDmaST *stData;
        sceVu0FVECTOR vec;
        sceVu0FVECTOR wvec;
        sceVu0IVECTOR svec;
        sceVu0FVECTOR pos;
        sceVu0FMATRIX wsMatrix;
        float scale;
    };

    S *s;

    if ( obj->CheckBoundingBox() )
    {
        s = (S *)ccSys->spadAdrs;
        ccSys->spadAdrs = (unsigned int)( s + 1 );
        sceVu0CopyVector( s->pos, obj->matrix[3] );
        s->model = obj->model;
        s->mat = s->model->mmat;
        s->vertexNum = s->mat->vertexNum;
        s->vertexData = s->mat->vertexData;
        s->stData = obj->model->mmat->stData;
        s->i = 0;
        s->scale = s->model->vertexScale / 4096.0f;
        sceVu0CopyMatrix( s->wsMatrix, sysLayer.view->world_screen );
        while ( s->vertexNum )
        {
            s->vec[0] = (float)s->vertexData[s->i].x;
            s->vec[1] = (float)s->vertexData[s->i].y;
            s->vec[2] = (float)s->vertexData[s->i].z;
            sceVu0ScaleVector( s->vec, s->vec, s->scale );
            s->vec[3] = 1.0f;
            sceVu0ApplyMatrix( s->wvec, obj->lwMatrix, s->vec );
            sceVu0RotTransPers( s->svec, s->wsMatrix, s->wvec, 0 );
            s->u = (float)( s->svec[0] / 16 );
            s->v = (float)( s->svec[1] / 16 );
            s->u -= 1792.0f;
            s->v -= 1824.0f;
            s->u /= 512.0f;
            s->v /= 448.0f;
            s->stData[s->i].s = (unsigned int)( 256.0f * s->u );
            s->stData[s->i].t = (unsigned int)( 256.0f * s->v );
            s->i++;
            s->vertexNum--;
        }
        ccSys->spadAdrs = (unsigned int)s;
    }
}
#endif

/*
================
waterUVModifi2
================
*/
#ifdef NON_MATCHING // 005025d0 waterUVModifi2__FP5ccObjPff OPEN: 7 of 195 words, register only: retail takes a2/a3 for the screen-offset constants and the second stData index where this build takes a1/a2
int waterUVModifi2( ccObj *obj, float *camPos, float clp )
{
    struct S
    {
        int i;
        float u;
        float v;
        float l;
        int vertexNum;
        ccModel *model;
        ccMmat *mat;
        ccModelDmaVertex *vertexData;
        ccModelDmaST *stData;
        sceVu0FVECTOR vec;
        sceVu0FVECTOR wvec;
        sceVu0IVECTOR svec;
        sceVu0FVECTOR pos;
        sceVu0FVECTOR wp;
        sceVu0FMATRIX wsMatrix;
        float scale;
    };

    S *s;

    if ( !obj->CheckBoundingBox() )
    {
        return 0;
    }
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->pos, obj->matrix[3] );
    sceVu0SubVector( s->wp, camPos, s->pos );
    s->l = sqrt( s->wp[0] * s->wp[0] + s->wp[1] * s->wp[1] );
    if ( s->l > clp )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    s->model = obj->model;
    s->mat = s->model->mmat;
    s->vertexNum = s->mat->vertexNum;
    s->vertexData = s->mat->vertexData;
    s->stData = obj->model->mmat->stData;
    s->i = 0;
    s->scale = s->model->vertexScale / 4096.0f;
    sceVu0CopyMatrix( s->wsMatrix, sysLayer.view->world_screen );
    while ( s->vertexNum )
    {
        s->vec[0] = (float)s->vertexData[s->i].x;
        s->vec[1] = (float)s->vertexData[s->i].y;
        s->vec[2] = (float)s->vertexData[s->i].z;
        sceVu0ScaleVector( s->vec, s->vec, s->scale );
        s->vec[3] = 1.0f;
        sceVu0ApplyMatrix( s->wvec, obj->lwMatrix, s->vec );
        sceVu0RotTransPers( s->svec, s->wsMatrix, s->wvec, 0 );
        s->u = (float)( s->svec[0] / 16 );
        s->v = (float)( s->svec[1] / 16 );
        s->u -= 1792.0f;
        s->v -= 1824.0f;
        s->u /= 512.0f;
        s->v /= 448.0f;
        s->stData[s->i].s = (unsigned int)( 256.0f * s->u );
        s->stData[s->i].t = (unsigned int)( 256.0f * s->v );
        s->i++;
        s->vertexNum--;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return 1;
}
#endif


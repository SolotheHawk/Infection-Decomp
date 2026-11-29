// water.cpp -- the water surface: UV modification of a water object's texture (waterUVModifi, waterUVModifi2)

#include "source/water.h"
#include "system/libcc3d.h"
#include "system/system.h"

/*
================
waterUVModifi
================
*/
#ifdef NON_MATCHING // 00502330 waterUVModifi__FP5ccObj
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

    S *s;                                    // v0
    // TODO
}
#endif

/*
================
waterUVModifi2
================
*/
#ifdef NON_MATCHING // 005025d0 waterUVModifi2__FP5ccObjPff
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

    S *s;                                    // v0
    // TODO
}
#endif


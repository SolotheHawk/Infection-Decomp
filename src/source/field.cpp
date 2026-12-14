// field.cpp -- TODO: one-line purpose

#include "source/field.h"
#include "system/system.h"
#include "system/libcc3d.h"

/*
================
FIELD::FIELD
================
*/
#ifdef NON_MATCHING // 005ad9a0 __ct__5FIELDFv
FIELD::FIELD()
{
    int j;                                   // a2
    int i;                                   // a1
    // TODO
}
#endif

/*
================
FIELD::~FIELD
================
*/
#ifdef NON_MATCHING // 005adb10 __dt__5FIELDFv
FIELD::~FIELD()
{
    // TODO
}
#endif

/*
================
FIELD::SetCCS
================
*/
void FIELD::SetCCS( ccStream *p )
{
    ccsc = p;
}

/*
================
FIELD::GetHeight
================
*/
float FIELD::GetHeight( int x, int y )
{
    if ( x >= 80 )
    {
        x -= 80;
    }
    if ( x < 0 )
    {
        x += 79;
    }
    if ( y >= 80 )
    {
        y -= 80;
    }
    if ( y < 0 )
    {
        y += 79;
    }
    return map[x][y];
}

/*
================
FIELD::SetHeight
================
*/
void FIELD::SetHeight( int x, int y, float z )
{
    if ( x >= 80 )
    {
        x -= 80;
    }
    if ( y >= 80 )
    {
        y -= 80;
    }
    map[x][y] = z;
    if ( z < 0.0f )
    {
        map[x][y] = 0.0f;
    }
}

/*
================
FIELD::MakeField
================
*/
#ifdef NON_MATCHING // 005adc60 MakeField__5FIELDFi
void FIELD::MakeField( int type )
{
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
FIELD::SetSmallMESH
================
*/
#ifdef NON_MATCHING // 005ade80 SetSmallMESH__5FIELDFiiP7ccModel
void FIELD::SetSmallMESH( int x, int y, ccModel *model )
{
    ccModelDmaColor *colorData;              // s1
    ccModelDmaNormal *normalData;            // v0
    ccModelDmaVertex *vertexData;            // s0
    ccMmat *mat;                             // v0
    // TODO
}
#endif

/*
================
FIELD::SetObjectPosition2
================
*/
#ifdef NON_MATCHING // 005ae560 SetObjectPosition2__5FIELDFUiUiiiP7ccClumpif
void FIELD::SetObjectPosition2( unsigned int x, unsigned int y, int w, int h, ccClump *, int flatflag, float  )
{
    int j;                                   // t5
    int i;                                   // t4
    // TODO
}
#endif

/*
================
FIELD::CheckArea
================
*/
#ifdef NON_MATCHING // 005ae600 CheckArea__5FIELDFiiii
int FIELD::CheckArea( int x, int y, int x2, int y2 )
{
    int j;                                   // v0
    int i;                                   // v1
    // TODO
}
#endif

/*
================
FIELD::CheckAreaHeight
================
*/
#ifdef NON_MATCHING // 005ae680 CheckAreaHeight__5FIELDFiiii
int FIELD::CheckAreaHeight( int x, int y, int w, int h )
{
    float max;                               // $f1
    float min;                               // sp
    int k;                                   // t3
    int j;                                   // t2
    int i;                                   // t1
    // TODO
}
#endif

/*
================
FIELD::CheckMount
================
*/
#ifdef NON_MATCHING // 005ae790 CheckMount__5FIELDFiiii
int FIELD::CheckMount( int x, int y, int x2, int y2 )
{
    int j;                                   // v0
    int i;                                   // v1
    // TODO
}
#endif

/*
================
FIELD::Flat
================
*/
#ifdef NON_MATCHING // 005ae810 Flat__5FIELDFiiii
void FIELD::Flat( int x, int y, int w, int h )
{
    int j;                                   // t2
    int i;                                   // t1
    // TODO
}
#endif

/*
================
FIELD::Hide
================
*/
#ifdef NON_MATCHING // 005ae8b0 Hide__5FIELDFiiii
void FIELD::Hide( int x, int y, int w, int h )
{
    int j;                                   // t3
    int i;                                   // t2
    // TODO
}
#endif

/*
================
FIELD::CalcWorldMeshPosition
================
*/
#ifdef NON_MATCHING // 005ae940 CalcWorldMeshPosition__5FIELDFPfii
void FIELD::CalcWorldMeshPosition( float *pos, int x, int y )
{
    // TODO
}
#endif

/*
================
FIELD::GetColor
================
*/
#ifdef NON_MATCHING // 005ae9a0 GetColor__5FIELDFPfii
void FIELD::GetColor( float *n, int x, int y )
{
    // TODO
}
#endif

/*
================
FIELD::CalcQuadVertexNormal
================
*/
#ifdef NON_MATCHING // 005aea20 CalcQuadVertexNormal__5FIELDFv
void FIELD::CalcQuadVertexNormal()
{
    float tmp[4];                            // sp+80
    float n[4];                              // sp+64
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
FIELD::CalcVertexColor
================
*/
#ifdef NON_MATCHING // 005aed50 CalcVertexColor__5FIELDFPfP14ccDistantLight
void FIELD::CalcVertexColor( float *ambient, ccDistantLight *light )
{
    float direc[4];                          // sp+96
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
FIELD::InitQuad
================
*/
#ifdef NON_MATCHING // 005aee30 InitQuad__5FIELDFv
void FIELD::InitQuad()
{
    float z3;                                // $f8
    float y3;                                // $f7
    float x3;                                // $f6
    float z2;                                // $f5
    float y2;                                // $f4
    float x2;                                // $f3
    float z1;                                // $f2
    float y1;                                // sp+240
    float x1;                                // $f1
    float ln[4];                             // sp+224
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
Lambert
================
*/
#ifdef NON_MATCHING // 005af2d0 Lambert__FPfPfPfPfPf
void Lambert( float *light, float *n, float *color, float *ambient, float *lightcolor )
{
    float w;                                 // sp+176
    float lv[4];                             // sp+160
    float m0[4][4];                          // sp+96
    int i;                                   // a0
    // TODO
}
#endif


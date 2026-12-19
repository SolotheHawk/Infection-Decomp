// field.cpp -- the field mesh: heights, area checks and quad normals

#include "source/field.h"
#include "source/world_man.h"
#include "system/system.h"
#include "system/libcc3d.h"

/*
================
FIELD::FIELD
================
*/
#ifdef NON_MATCHING // 005ad9a0 __ct__5FIELDFv OPEN: 3 of 90 words, register/schedule: the lui of the 128.0f constant is scheduled before the element address (retail after it); no uninit set closes it
FIELD::FIELD()
{
    int i;
    int j;
    flagx = 0;
    flagy = 0;
    chg = 0;
    minx = 0;
    miny = 0;
    maxx = 48000.0f;
    maxy = 48000.0f;
    mx = 0;
    my = 0;
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            check[i][j] = 0;
            mnt[i][j] = 0;
        }
    }
    for ( i = 0; i < 80; i++ )
    {
        for ( j = 0; j < 80; j++ )
        {
            color[i][j][2] = 128.0f;
            color[i][j][1] = 128.0f;
            color[i][j][0] = 128.0f;
        }
    }
}
#endif

/*
================
FIELD::~FIELD
================
*/
FIELD::~FIELD()
{
}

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
#ifdef NON_MATCHING // 005adc60 MakeField__5FIELDFi OPEN: 118 of 135 words, control flow: the case blocks are laid out differently; retail stores the same byte four times to check and check2 in the zeroing loop, not reproduced
void FIELD::MakeField( int type )
{
    int i;
    int j;
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            check[i][j] = 0;
            check2[i][j] = 0;
            check3[i][j] = 0;
        }
    }
    if ( type == 1 )
    {
        for ( i = 0; i < 80; i++ )
        {
            for ( j = 0; j < 80; j++ )
            {
                SetHeight( i, j, 0 );
            }
        }
    }
    else if ( type == 0 )
    {
        for ( i = 0; i < 80; i++ )
        {
            for ( j = 0; j < 80; j++ )
            {
                map[i][j] = (float)( fieldrand( 64 ) & 0xff );
            }
        }
    }
}
#endif

/*
================
FIELD::SetSmallMESH
================
*/
#ifdef NON_MATCHING // 005ade80 SetSmallMESH__5FIELDFiiP7ccModel OPEN: body unwritten: the model DMA chunks (ccModelDmaColor, ccModelDmaNormal, ccModelDmaVertex, ccMmat) are not recovered
void FIELD::SetSmallMESH( int x, int y, ccModel *model )
{
    ccModelDmaColor *colorData;
    ccModelDmaNormal *normalData;
    ccModelDmaVertex *vertexData;
    ccMmat *mat;
    // TODO
}
#endif

/*
================
FIELD::SetObjectPosition2
================
*/
#ifdef NON_MATCHING // 005ae560 SetObjectPosition2__5FIELDFUiUiiiP7ccClumpif OPEN: 19 of 39 words, register/schedule, size or frame: retail stores the same byte four times at one address in the inner loop, not reproduced
void FIELD::SetObjectPosition2( unsigned int x, unsigned int y, int w, int h, ccClump *, int flatflag, float  )
{
    int i;
    int j;
    ccASSERT( x < 40 && y < 40 );
    for ( j = 0; j < h; j++ )
    {
        for ( i = 0; i < w; i++ )
        {
            check[x + i][y + j] = flatflag + 1;
        }
    }
}
#endif

/*
================
FIELD::CheckArea
================
*/
#ifdef NON_MATCHING // 005ae600 CheckArea__5FIELDFiiii OPEN: 19 of 32 words, size/frame: the return path sign-extends the char (dsll32/dsra32) and retail does not; a char return matches, the debug info says int
int FIELD::CheckArea( int x, int y, int x2, int y2 )
{
    int j;
    int i;
    for ( j = y; j < y2; j++ )
    {
        for ( i = x; i < x2; i++ )
        {
            if ( check[i][j] )
            {
                return check[i][j];
            }
        }
    }
    return 0;
}
#endif

/*
================
FIELD::CheckAreaHeight
================
*/
int FIELD::CheckAreaHeight( int x, int y, int w, int h )
{
    float min;
    float max;
    int i;
    int j;
    int k;
    min = 65535.0f;
    max = -65535.0f;
    for ( j = y * 2; j < ( y + h ) * 2; j++ )
    {
        for ( i = x * 2; i < ( x + w ) * 2; i++ )
        {
            for ( k = 0; k < 4; k++ )
            {
                if ( quad[i][j].pos[k][2] > max )
                {
                    max = quad[i][j].pos[k][2];
                }
                if ( quad[i][j].pos[k][2] < min )
                {
                    min = quad[i][j].pos[k][2];
                }
            }
        }
    }
    if ( max - min > 64.0f )
    {
        return 1;
    }
    return 0;
}

/*
================
FIELD::CheckMount
================
*/
#ifdef NON_MATCHING // 005ae790 CheckMount__5FIELDFiiii OPEN: 19 of 32 words, size/frame: the same return-path sign extension as CheckArea
int FIELD::CheckMount( int x, int y, int x2, int y2 )
{
    int j;
    int i;
    for ( j = y; j < y2; j++ )
    {
        for ( i = x; i < x2; i++ )
        {
            if ( mnt[i][j] )
            {
                return mnt[i][j];
            }
        }
    }
    return 0;
}
#endif

/*
================
FIELD::Flat
================
*/
void FIELD::Flat( int x, int y, int w, int h )
{
    int i;
    int j;
    for ( j = y * 2; j < h + y * 2; j++ )
    {
        for ( i = x * 2; i < w + x * 2; i++ )
        {
            SetHeight( i, j, 0 );
        }
    }
}

/*
================
FIELD::Hide
================
*/
void FIELD::Hide( int x, int y, int w, int h )
{
    int i;
    int j;
    for ( j = y; j < h + y; j++ )
    {
        for ( i = x; i < w + x; i++ )
        {
            ccASSERT( i < 40 && j < 40 );
            check3[i][j] = 1;
        }
    }
}

/*
================
FIELD::CalcWorldMeshPosition
================
*/
void FIELD::CalcWorldMeshPosition( float *pos, int x, int y )
{
    pos[0] = 600.0f + 1200.0f * x;
    pos[1] = 600.0f + 1200.0f * y;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
}

/*
================
FIELD::GetColor
================
*/
void FIELD::GetColor( float *n, int x, int y )
{
    if ( x >= 80 )
    {
        x -= 80;
    }
    if ( x < 0 )
    {
        x += 80;
    }
    if ( y >= 80 )
    {
        y -= 80;
    }
    if ( y < 0 )
    {
        y += 80;
    }
    sceVu0CopyVector( n, color[x][y] );
}

/*
================
FIELD::CalcQuadVertexNormal
================
*/
#ifdef NON_MATCHING // 005aea20 CalcQuadVertexNormal__5FIELDFv OPEN: 198 of 202 words, inline/call set: body approximated (neighbour wrap and the average are not recovered from the disassembly)
void FIELD::CalcQuadVertexNormal()
{
    float tmp[4];
    float n[4];
    int j;
    int i;
    for ( i = 0; i < 80; i++ )
    {
        for ( j = 0; j < 80; j++ )
        {
            sceVu0AddVector( n, quad[j][i].face[0], quad[j][i].face[1] );
            sceVu0CopyVector( tmp, quad[( j + 79 ) % 80][( i + 79 ) % 80].face[0] );
            sceVu0AddVector( n, n, tmp );
            sceVu0CopyVector( tmp, quad[( j + 79 ) % 80][( i + 79 ) % 80].face[1] );
            sceVu0AddVector( n, n, tmp );
            sceVu0CopyVector( tmp, quad[( j + 79 ) % 80][i].face[1] );
            sceVu0AddVector( n, n, tmp );
            sceVu0CopyVector( tmp, quad[( j + 1 ) % 80][( i + 79 ) % 80].face[0] );
            sceVu0AddVector( n, n, tmp );
            sceVu0ScaleVector( n, n, 1.0f / 6.0f );
            sceVu0Normalize( vn[j][i], n );
        }
    }
}
#endif

/*
================
FIELD::CalcVertexColor
================
*/
#ifdef NON_MATCHING // 005aed50 CalcVertexColor__5FIELDFPfP14ccDistantLight OPEN: 15 of 54 words, register/schedule: retail computes light->color before the vn index, not closed
void FIELD::CalcVertexColor( float *ambient, ccDistantLight *light )
{
    float direc[4];
    int i;
    int j;
    light->GetDirc( direc );
    for ( i = 0; i < 80; i++ )
    {
        for ( j = 0; j < 80; j++ )
        {
            Lambert( direc, vn[i][j], color[i][j], ambient, light->color );
        }
    }
}
#endif

/*
================
FIELD::InitQuad
================
*/
#ifdef NON_MATCHING // 005aee30 InitQuad__5FIELDFv OPEN: 293 of 293 words, inline/call set: body partial (the face and normal words of each quad are not written; retail makes 3 calls)
void FIELD::InitQuad()
{
    float z3;
    float y3;
    float x3;
    float z2;
    float y2;
    float x2;
    float z1;
    float y1;
    float x1;
    float ln[4];
    int j;
    int i;
    for ( i = 0; i < 80; i++ )
    {
        for ( j = 0; j < 80; j++ )
        {
            quad[i][j].pos[0][0] = i * 600.0f;
            quad[i][j].pos[0][1] = j * 600.0f;
            quad[i][j].pos[0][2] = map[i][j];
            quad[i][j].pos[1][0] = ( i + 1 ) * 600.0f;
            quad[i][j].pos[1][1] = j * 600.0f;
            quad[i][j].pos[1][2] = map[( i + 1 ) % 80][j];
            quad[i][j].pos[2][0] = i * 600.0f;
            quad[i][j].pos[2][1] = ( j + 1 ) * 600.0f;
            quad[i][j].pos[2][2] = map[i][( j + 1 ) % 80];
            quad[i][j].pos[3][0] = ( i + 1 ) * 600.0f;
            quad[i][j].pos[3][1] = ( j + 1 ) * 600.0f;
            quad[i][j].pos[3][2] = map[( i + 1 ) % 80][( j + 1 ) % 80];
        }
    }
}
#endif

/*
================
Lambert
================
*/
#ifdef NON_MATCHING // 005af2d0 Lambert__FPfPfPfPfPf OPEN: 17 of 100 words, register/schedule: w sits in $f2 (retail $f0); the -1.0 operand order follows; uninit search found no set that closes it
void Lambert( float *light, float *n, float *color, float *ambient, float *lightcolor )
{
    float m0[4][4];
    float lv[4];
    float w;
    int i;
    sceVu0UnitMatrix( m0 );
    sceVu0RotMatrixX( m0, m0, light[0] );
    sceVu0RotMatrixY( m0, m0, light[1] );
    sceVu0RotMatrixZ( m0, m0, light[2] );
    sceVu0ApplyMatrix( lv, m0, lightVector );
    sceVu0Normalize( lv, lv );
    w = -1.0f * sceVu0InnerProduct( n, lv );
    if ( w < 0.0f )
    {
        w = 0.0f;
    }
    for ( i = 0; i < 3; i++ )
    {
        color[i] = color[i] * ( ambient[i] + w * lightcolor[i] );
        if ( color[i] < 0.0f )
        {
            color[i] = 0.0f;
        }
        else if ( color[i] > 255.0f )
        {
            color[i] = 255.0f;
        }
    }
}
#endif


// sysdrawenv.cpp -- the 3D draw environment: lights, fog, mipmapping and shadows

#include "system/sysdrawenv.h"
#include "system/system.h"
#include "sdk/libvu0.h"

/*
================
ccDrawEnv::ccDrawEnv
================
*/
ccDrawEnv::ccDrawEnv()
{
    lightGrp.begin = 0;
    lightGrp.end = 0;
    Reset();
}

/*
================
ccDrawEnv::Reset
================
*/
void ccDrawEnv::Reset()
{
    SetFog( 0.1f, 16777215.0f, 0.0f, 0.0f, 0 );
    SetLightNormal( lightVector, lightVector, lightVector );
    SetLightColor( ccDefLightColor, ccDefBlackColor, ccDefBlackColor, ccDefAmbientColor );
    *(unsigned long *)&tex1 = 0;
    SetMipmapMode( 1, 5 );
    SetMipmap( 0xff18, 0 );
    ResetFogBlend();
    localLightGrp = 0;
    shadowPacket = 0;
    sceVu0CopyVector( shadowVector, lightVector );
    shadowLength = 1000.0f;
    shadowAlpha = 128;
}

/*
================
ccDrawEnv::SetMipmap
================
*/
void ccDrawEnv::SetMipmap( int k, int l )
{
    tex1.L = l;
    tex1.K = k;
}

/*
================
ccDrawEnv::SetMipmapMode
================
*/
void ccDrawEnv::SetMipmapMode( int mmag, int mmin )
{
    tex1.MMAG = mmag;
    tex1.MMIN = mmin;
}

/*
================
ccDrawEnv::SetLightNormal
================
*/
void ccDrawEnv::SetLightNormal( float *n1, float *n2, float *n3 )
{
    sceVu0NormalLightMatrix( lightNormal, n1, n2, n3 );
}

/*
================
ccDrawEnv::SetLightColor
================
*/
void ccDrawEnv::SetLightColor( float *c1, float *c2, float *c3, float *ambient )
{
    struct S
    {   // size 0x30
        sceVu0FVECTOR c1;                            // 0x00
        sceVu0FVECTOR c2;                            // 0x10
        sceVu0FVECTOR c3;                            // 0x20
    };
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0CopyVector( s->c1, c1 );
    sceVu0CopyVector( s->c2, c2 );
    sceVu0CopyVector( s->c3, c3 );
    sceVu0LightColorMatrix( lightColor, s->c1, s->c2, s->c3, ambient );
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccDrawEnv::SetAmbient
================
*/
void ccDrawEnv::SetAmbient( float *ambient )
{
    lightColor[3][0] = ambient[0];
    lightColor[3][1] = ambient[1];
    lightColor[3][2] = ambient[2];
}

/*
================
ccDrawEnv::SetAmbient
================
*/
void ccDrawEnv::SetAmbient( unsigned int amb )
{
    float ambient[4];

    ccSetColor( ambient, amb, 1.0f );
    lightColor[3][0] = ambient[0];
    lightColor[3][1] = ambient[1];
    lightColor[3][2] = ambient[2];
}

/*
================
ccDrawEnv::GetAmbient
================
*/
unsigned int ccDrawEnv::GetAmbient()
{
    return (unsigned int)( 255.0f * lightColor[3][0] )
         + ( (unsigned int)( 255.0f * lightColor[3][1] ) << 8 )
         + ( (unsigned int)( 255.0f * lightColor[3][2] ) << 16 );
}

/*
================
ccDrawEnv::GetAmbient
================
*/
void ccDrawEnv::GetAmbient( float *amb )
{
    amb[0] = lightColor[3][0];
    amb[1] = lightColor[3][1];
    amb[2] = lightColor[3][2];
}

/*
================
ccDrawEnv::SetFogBlend
================
*/
void ccDrawEnv::SetFogBlend( float rate, unsigned int color )
{
    blendRate = rate;
    blendColor = color & 0xffffff;
}

/*
================
ccDrawEnv::ResetFogBlend
================
*/
void ccDrawEnv::ResetFogBlend()
{
    blendRate = 0.0f;
}

/*
================
ccDrawEnv::SetFog
================
*/
void ccDrawEnv::SetFog( float fogNear, float fogFar, float fogMin, float fogMax, unsigned int color )
{
    float fMin;
    float fMax;

    this->fogNear = fogNear;
    this->fogFar = fogFar;
    nearRate = fogMin;
    farRate = fogMax;
    fMin = 2.55f * ( 100.0f - fogMax );
    fMax = 2.55f * ( 100.0f - fogMin );
    fogA = ( fMin - fMax ) / ( fogFar - fogNear );
    fogB = fMax - fogNear * ( fMin - fMax ) / ( fogFar - fogNear );
    this->fMin = fMin;
    this->fMax = fMax;
    fogColor = color & 0xffffff;
}

/*
================
ccDrawEnv::SetFog
================
*/
void ccDrawEnv::SetFog( float fogNear, float fogFar, unsigned int color )
{
    float fMin;     // not in the debug info: folded to constants
    float fMax;

    this->fogNear = fogNear;
    this->fogFar = fogFar;
    nearRate = 0.0f;
    farRate = 100.0f;
    fMin = 0.0f;
    fMax = 255.0f;
    fogA = ( fMin - fMax ) / ( fogFar - fogNear );
    fogB = fMax - fogNear * ( fMin - fMax ) / ( fogFar - fogNear );
    this->fMin = fMin;
    this->fMax = fMax;
    fogColor = color & 0xffffff;
}

// invented name: puts a light of priority pri into the table of the three lights
// with the highest priorities, and returns the matrix column it takes (retail
// records neither value as a local)
static inline int ccEnterLight( SetLightMatrixWork *s, signed char pri )
{
    signed char num = s->ptbl[2].item.num;

    if ( pri > s->ptbl[1].item.pri )
    {
        if ( pri > s->ptbl[0].item.pri )
        {
            s->ptbl[2].value = s->ptbl[1].value;
            s->ptbl[1].value = s->ptbl[0].value;
            s->ptbl[0].item.pri = pri;
            s->ptbl[0].item.num = num;
            return num;
        }
        else
        {
            s->ptbl[2].value = s->ptbl[1].value;
            s->ptbl[1].item.pri = pri;
            s->ptbl[1].item.num = num;
            return num;
        }
    }
    else
    {
        s->ptbl[2].item.pri = pri;
        s->ptbl[2].item.num = num;
        return num;
    }
}

// invented name: enters light in the work's matrices if it is in range and of a priority among the first three
// (retail files all of this under the calling line of each loop)
static inline void ccSetLight( SetLightMatrixWork *s, ccLight *light, float *checkPos )
{
    if ( light->priority > s->ptbl[2].item.pri && light->CheckRange( &s->lightInfo, checkPos ) )
    {
        int num = ccEnterLight( s, light->priority );

        s->lightInfo.normal[3] = 1.0f;
        s->lightInfo.color[3] = 0.0f;
        sceVu0CopyVector( ( *s->lightNormalPtr )[num], s->lightInfo.normal );
        sceVu0CopyVector( ( *s->lightColorPtr )[num], s->lightInfo.color );
    }
}

/*
================
ccDrawEnv::SetLightMatrix
================
*/
void ccDrawEnv::SetLightMatrix( float (*lightNormal)[4], float (*lightColor)[4], float *checkPos )
{
    SetLightMatrixWork *s;
    ccLight *light;

    s = (SetLightMatrixWork *)ccSpadAlloc( sizeof( SetLightMatrixWork ) );
    s->lightNormalPtr = (float (*)[4][4])lightNormal;
    s->lightColorPtr = (float (*)[4][4])lightColor;
    sceVu0UnitMatrix( lightNormal );
    ccVu0ZeroMatrix( lightColor );
    sceVu0CopyVector( lightColor[3], this->lightColor[3] );
    s->ptbl[0].value = 0x0080;
    s->ptbl[1].value = 0x0180;
    s->ptbl[2].value = 0x0280;
    if ( localLightGrp )
    {
        light = localLightGrp->begin;
        while ( light )
        {
            ccSetLight( s, light, checkPos );
            light = light->GetNext();
        }
    }
    light = lightGrp.begin;
    while ( light )
    {
        ccSetLight( s, light, checkPos );
        light = light->GetNext();
    }
    sceVu0NormalLightMatrix( lightNormal, lightNormal[0], lightNormal[1], lightNormal[2] );
    ccSys->spadAdrs = (unsigned int)s;
}


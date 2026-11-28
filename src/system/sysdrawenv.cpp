// sysdrawenv.cpp -- the 3D draw environment: lights, fog, mipmapping and shadows

#include "system/sysdrawenv.h"
#include "system/system.h"
#include "sdk/libvu0.h"

// scratchpad work of SetLightColor
struct S
{   // size 0x30
    sceVu0FVECTOR c1;                            // 0x00
    sceVu0FVECTOR c2;                            // 0x10
    sceVu0FVECTOR c3;                            // 0x20
};

#ifdef NON_MATCHING
// pending: these belong in shared headers (sdk/libvu0.h; the globals' module header)
extern "C" void sceVu0CopyVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );
extern "C" void sceVu0NormalLightMatrix( sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2 );
extern "C" void sceVu0LightColorMatrix( sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2,
                                        sceVu0FVECTOR a );
extern float lightVector[4];
extern float ccDefBlackColor[4];
extern float ccDefLightColor[4];
extern float ccDefAmbientColor[4];
#endif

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
// matches (NON_MATCHING build); parked pending shared declarations: sceVu0CopyVector,
// sceVu0NormalLightMatrix, sceVu0LightColorMatrix (sdk/libvu0.h), lightVector and ccDef*Color
#ifdef NON_MATCHING // 001054d0 Reset__9ccDrawEnvFv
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
#endif

/*
================
ccDrawEnv::SetMipmap
================
*/
// matches with sceGsTex1 a struct; parked: sdk/sce.h declares it (and the other GS registers) a union
#ifdef NON_MATCHING // 001055b0 SetMipmap__9ccDrawEnvFii
void ccDrawEnv::SetMipmap( int k, int l )
{
    tex1.L = l;
    tex1.K = k;
}
#endif

/*
================
ccDrawEnv::SetMipmapMode
================
*/
// matches with sceGsTex1 a struct; parked: sdk/sce.h declares it (and the other GS registers) a union
#ifdef NON_MATCHING // 001055f0 SetMipmapMode__9ccDrawEnvFii
void ccDrawEnv::SetMipmapMode( int mmag, int mmin )
{
    tex1.MMAG = mmag;
    tex1.MMIN = mmin;
}
#endif

/*
================
ccDrawEnv::SetLightNormal
================
*/
// matches (NON_MATCHING build); parked pending shared declarations: sceVu0CopyVector,
// sceVu0NormalLightMatrix, sceVu0LightColorMatrix (sdk/libvu0.h), lightVector and ccDef*Color
#ifdef NON_MATCHING // 00105630 SetLightNormal__9ccDrawEnvFPfPfPf
void ccDrawEnv::SetLightNormal( float *n1, float *n2, float *n3 )
{
    sceVu0NormalLightMatrix( lightNormal, n1, n2, n3 );
}
#endif

/*
================
ccDrawEnv::SetLightColor
================
*/
// matches (NON_MATCHING build); parked pending shared declarations: sceVu0CopyVector,
// sceVu0NormalLightMatrix, sceVu0LightColorMatrix (sdk/libvu0.h), lightVector and ccDef*Color
#ifdef NON_MATCHING // 00105640 SetLightColor__9ccDrawEnvFPfPfPfPf
void ccDrawEnv::SetLightColor( float *c1, float *c2, float *c3, float *ambient )
{
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->c1, c1 );
    sceVu0CopyVector( s->c2, c2 );
    sceVu0CopyVector( s->c3, c3 );
    sceVu0LightColorMatrix( lightColor, s->c1, s->c2, s->c3, ambient );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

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

/*
================
ccDrawEnv::SetLightMatrix
================
*/
// open: parked pending ccLight::CheckRange's return type (libcc3d.h declares it void; retail tests the
// result) and the sceVu0 declarations. With those, this body is close but not exact: retail keeps the
// scratchpad size unfolded (( 80 + 15 ) & ~15: an inline allocator?) and tests each light loop at the
// bottom; register assignment differs from the parameters on
#ifdef NON_MATCHING // 00105900 SetLightMatrix__9ccDrawEnvFPA4_fPA4_fPf
void ccDrawEnv::SetLightMatrix( float (*lightNormal)[4], float (*lightColor)[4], float *checkPos )
{
    SetLightMatrixWork *s;
    ccLight *light;
    signed char pri;
    signed char num;
    unsigned int size;

    size = sizeof( SetLightMatrixWork );
    s = (SetLightMatrixWork *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)s + ( ( size + 15 ) & ~15 );
    s->lightNormalPtr = (float (*)[4][4])lightNormal;
    s->lightColorPtr = (float (*)[4][4])lightColor;
    sceVu0UnitMatrix( lightNormal );
    ( (u_long128 *)lightColor )[0] = 0;
    ( (u_long128 *)lightColor )[1] = 0;
    ( (u_long128 *)lightColor )[2] = 0;
    ( (u_long128 *)lightColor )[3] = 0;
    sceVu0CopyVector( lightColor[3], this->lightColor[3] );
    s->ptbl[0].value = 0x0080;
    s->ptbl[1].value = 0x0180;
    s->ptbl[2].value = 0x0280;
    if ( localLightGrp )
    {
        for ( light = localLightGrp->begin; light; light = light->next )
        {
            if ( s->ptbl[2].item.pri < light->priority && light->CheckRange( &s->lightInfo, checkPos ) )
            {
                pri = light->priority;
                num = s->ptbl[2].item.num;
                if ( s->ptbl[1].item.pri < pri )
                {
                    if ( s->ptbl[0].item.pri < pri )
                    {
                        s->ptbl[2] = s->ptbl[1];
                        s->ptbl[1] = s->ptbl[0];
                        s->ptbl[0].item.pri = pri;
                        s->ptbl[0].item.num = num;
                    }
                    else
                    {
                        s->ptbl[2] = s->ptbl[1];
                        s->ptbl[1].item.pri = pri;
                        s->ptbl[1].item.num = num;
                    }
                }
                else
                {
                    s->ptbl[2].item.pri = pri;
                    s->ptbl[2].item.num = num;
                }
                s->lightInfo.normal[3] = 1.0f;
                s->lightInfo.color[3] = 0.0f;
                sceVu0CopyVector( ( *s->lightNormalPtr )[num], s->lightInfo.normal );
                sceVu0CopyVector( ( *s->lightColorPtr )[num], s->lightInfo.color );
            }
        }
    }
    for ( light = lightGrp.begin; light; light = light->next )
    {
        if ( s->ptbl[2].item.pri < light->priority && light->CheckRange( &s->lightInfo, checkPos ) )
        {
            pri = light->priority;
            num = s->ptbl[2].item.num;
            if ( s->ptbl[1].item.pri < pri )
            {
                if ( s->ptbl[0].item.pri < pri )
                {
                    s->ptbl[2] = s->ptbl[1];
                    s->ptbl[1] = s->ptbl[0];
                    s->ptbl[0].item.pri = pri;
                    s->ptbl[0].item.num = num;
                }
                else
                {
                    s->ptbl[2] = s->ptbl[1];
                    s->ptbl[1].item.pri = pri;
                    s->ptbl[1].item.num = num;
                }
            }
            else
            {
                s->ptbl[2].item.pri = pri;
                s->ptbl[2].item.num = num;
            }
            s->lightInfo.normal[3] = 1.0f;
            s->lightInfo.color[3] = 0.0f;
            sceVu0CopyVector( ( *s->lightNormalPtr )[num], s->lightInfo.normal );
            sceVu0CopyVector( ( *s->lightColorPtr )[num], s->lightInfo.color );
        }
    }
    sceVu0NormalLightMatrix( lightNormal, lightNormal[0], lightNormal[1], lightNormal[2] );
    ccSys->spadAdrs = (unsigned int)s;
}
#endif


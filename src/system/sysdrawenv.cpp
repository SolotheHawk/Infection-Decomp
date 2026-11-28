// sysdrawenv.cpp -- TODO: one-line purpose

#include "system/sysdrawenv.h"

/*
================
ccDrawEnv::ccDrawEnv
================
*/
#ifdef NON_MATCHING // 001054a0 __ct__9ccDrawEnvFv
ccDrawEnv::ccDrawEnv()
{
    // TODO
}
#endif

/*
================
ccDrawEnv::Reset
================
*/
#ifdef NON_MATCHING // 001054d0 Reset__9ccDrawEnvFv
void ccDrawEnv::Reset()
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetMipmap
================
*/
#ifdef NON_MATCHING // 001055b0 SetMipmap__9ccDrawEnvFii
void ccDrawEnv::SetMipmap( int k, int l )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetMipmapMode
================
*/
#ifdef NON_MATCHING // 001055f0 SetMipmapMode__9ccDrawEnvFii
void ccDrawEnv::SetMipmapMode( int mmag, int mmin )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetLightNormal
================
*/
#ifdef NON_MATCHING // 00105630 SetLightNormal__9ccDrawEnvFPfPfPf
void ccDrawEnv::SetLightNormal( float *n1, float *n2, float *n3 )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetLightColor
================
*/
#ifdef NON_MATCHING // 00105640 SetLightColor__9ccDrawEnvFPfPfPfPf
void ccDrawEnv::SetLightColor( float *c1, float *c2, float *c3, float *ambient )
{
    S *s;                                    // v0
    // TODO
}
#endif

/*
================
ccDrawEnv::SetAmbient
================
*/
#ifdef NON_MATCHING // 001056e0 SetAmbient__9ccDrawEnvFPf
void ccDrawEnv::SetAmbient( float *ambient )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetAmbient
================
*/
#ifdef NON_MATCHING // 00105700 SetAmbient__9ccDrawEnvFUi
void ccDrawEnv::SetAmbient( unsigned int amb )
{
    float ambient[4];                        // sp+32
    // TODO
}
#endif

/*
================
ccDrawEnv::GetAmbient
================
*/
#ifdef NON_MATCHING // 00105750 GetAmbient__9ccDrawEnvFv
unsigned int ccDrawEnv::GetAmbient()
{
    // TODO
}
#endif

/*
================
ccDrawEnv::GetAmbient
================
*/
#ifdef NON_MATCHING // 001057d0 GetAmbient__9ccDrawEnvFPf
void ccDrawEnv::GetAmbient( float *amb )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetFogBlend
================
*/
#ifdef NON_MATCHING // 001057f0 SetFogBlend__9ccDrawEnvFfUi
void ccDrawEnv::SetFogBlend( float rate, unsigned int color )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::ResetFogBlend
================
*/
#ifdef NON_MATCHING // 00105810 ResetFogBlend__9ccDrawEnvFv
void ccDrawEnv::ResetFogBlend()
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetFog
================
*/
#ifdef NON_MATCHING // 00105820 SetFog__9ccDrawEnvFffffUi
void ccDrawEnv::SetFog( float fogNear, float fogFar, float fogMin, float fogMax, unsigned int color )
{
    float fMax;                              // $f3
    float fMin;                              // $f2
    // TODO
}
#endif

/*
================
ccDrawEnv::SetFog
================
*/
#ifdef NON_MATCHING // 00105890 SetFog__9ccDrawEnvFffUi
void ccDrawEnv::SetFog( float fogNear, float fogFar, unsigned int color )
{
    // TODO
}
#endif

/*
================
ccDrawEnv::SetLightMatrix
================
*/
#ifdef NON_MATCHING // 00105900 SetLightMatrix__9ccDrawEnvFPA4_fPA4_fPf
void ccDrawEnv::SetLightMatrix( float (*lightNormal)[4], float (*lightColor)[4], float *checkPos )
{
    SetLightMatrixWork *s;                   // v0
    ccLight *light;                          // v0
    // TODO
}
#endif


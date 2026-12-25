// sysdrawenv.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSDRAWENV_H
#define SYSDRAWENV_H

#include "system/libcc3d.h"
#include "system/syslayer.h"
#include "sdk/sce.h"

class ccDrawEnv;
class ccLightGrp;
class ccShadowPacket;

class ccDrawEnv
{   // size 0xe0
public:
    void SetFogBlend( float rate, unsigned int color );
    void SetLightNormal( float *n1, float *n2, float *n3 );
    void SetFog( float fogNear, float fogFar, unsigned int color );
    void SetFog( float fogNear, float fogFar, float fogMin, float fogMax, unsigned int color );
    void SetLightColor( float *c1, float *c2, float *c3, float *ambient );
    void SetMipmap( int k, int l );
    unsigned int GetAmbient();
    ccDrawEnv();
    void ResetFogBlend();
    void Reset();
    // invented name: inline setter (WORLD_MAN::GO loads the environment after the packet, into another
    // register than a plain store)
    void SetShadowPacket( ccShadowPacket *p ) { shadowPacket = p; }
    // invented name: its reading counterpart (the debug info records ccShadowModel::Draw's shd in v0 while the code
    // keeps it in s2: a local set from an inline's result)
    ccShadowPacket *GetShadowPacket() { return shadowPacket; }
    // invented name: the shadow's alpha from a transparency, 0 to 1 (ccBoss::Draw loads the environment
    // before the conversion's fptosi call, and sets 128 as SetShadowAlpha( 1.0f ))
    void SetShadowAlpha( float rate ) { shadowAlpha = ( (int)( 256.0f * rate ) + 1 ) >> 1; }
    void SetLightMatrix( float (*lightNormal)[4], float (*lightColor)[4], float *checkPos );
    void SetAmbient( float *ambient );
    void SetAmbient( unsigned int amb );
    void GetAmbient( float *amb );
    void SetMipmapMode( int mmag, int mmin );
    static ccDrawEnv *active;

    float lightColor[4][4];                      // 0x00
    float lightNormal[4][4];                     // 0x40
    ccLightGrp lightGrp;                         // 0x80
    ccLightGrp *localLightGrp;                   // 0x88
    ccShadowPacket *shadowPacket;                // 0x8c
    float shadowVector[4];                       // 0x90
    float shadowLength;                          // 0xa0
    unsigned char shadowAlpha;                   // 0xa4
    sceGsTex1 tex1;                              // 0xa8
    float blendRate;                             // 0xb0
    unsigned int blendColor;                     // 0xb4
    float fogNear;                               // 0xb8
    float fogFar;                                // 0xbc
    float nearRate;                              // 0xc0
    float farRate;                               // 0xc4
    float fMin;                                  // 0xc8
    float fMax;                                  // 0xcc
    float fogA;                                  // 0xd0
    float fogB;                                  // 0xd4
    unsigned int fogColor;                       // 0xd8
};

extern ccDrawEnv *cc3d;    // system.cpp

// invented name: every caller of ccLightGrp::DelGrp on cc3d (area, roottown, gmetc, enesub, ...)
// loads the light before cc3d, which only an inline helper taking the light explains
inline void ccDelLight( ccLight *light )
{
    cc3d->lightGrp.DelGrp( light );
}

// invented name: its sibling, adding a light (the light is loaded before cc3d, as through a helper)
inline void ccAddLight( ccLight *light )
{
    cc3d->lightGrp.AddGrp( light );
}

// invented name: the parameters of a model drawn in the active layer and environment (FOBJECT2::Draw, FCOVER::Draw
// and FIELD_MESH::draw expand it; retail loads the transparency before the stores)
static inline void SetDrawModelParam( ccDrawModelParam *p, sceVu0FMATRIX *m, float t )
{
    p->modifier = 0;
    p->local_world = m;
    p->layer = ccLayer::active;
    p->view = p->layer->view;
    p->env = ccDrawEnv::active;
    p->transparency = t;
    p->tex1 = *(unsigned long *)&p->env->tex1;
    p->prim = 44;
}

#endif // SYSDRAWENV_H

// sobj.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SOBJ_H
#define SOBJ_H

#include "sdk/sce.h"
#include "system/libcc3d.h"

class ccStream;
struct STATIC_MODEL_INFO;
class ccModel;
struct STATIC_OBJ_INFO;
class ccClump;
class ccAnm;

class STATICMODEL
{   // size 0x220
public:
    void GetPos( float *p );
    void DrawWithOutFog();
    void Draw();
    ~STATICMODEL();
    void SetPos( float *p );
    STATICMODEL( ccStream *ccs, STATIC_MODEL_INFO *info );

    int type;                                    // 0x00
    ccModel *model;                              // 0x04
    sceVu0FVECTOR pos;                           // 0x10
    float rot[4];                                // 0x20
    float clip;                                  // 0x30
    sceVu0FMATRIX local_world;                   // 0x40
    ccDrawModelParam param;                      // 0x80
};

class STATICOBJECT
{   // size 0x40
public:
    void SetPos( float *p );
    void Draw();
    STATICOBJECT( ccStream *ccs, STATIC_OBJ_INFO *info );
    ~STATICOBJECT();
    STATICOBJECT( ccStream *ccs, STATIC_OBJ_INFO *info, int  );

    int type;                                    // 0x00
    ccClump *clump;                              // 0x04
    ccAnm *anm;                                  // 0x08
    sceVu0FVECTOR pos;                           // 0x10
    float rot[4];                                // 0x20
    float clip;                                  // 0x30
};

#endif // SOBJ_H

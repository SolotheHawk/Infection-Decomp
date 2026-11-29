// fobject.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FOBJECT_H
#define FOBJECT_H

#include "sdk/sce.h"

class FIELD;
class ccStream;
class ccClump;
class ccAnm;
class ccModel;

class FOBJECT
{   // size 0x50
public:
    void Draw( float * );
    FOBJECT();
    ~FOBJECT();
    void SetPosition2( int x, int y, int w, int h, FIELD *f, ccStream *ccs, char *name, char *anmname );

    int type;                                    // 0x00
    int idx;                                     // 0x04
    int mx;                                      // 0x08
    int my;                                      // 0x0c
    float pos[4];                                // 0x10
    float rot[4];                                // 0x20
    float wp[4];                                 // 0x30
    float x;                                     // 0x40
    float y;                                     // 0x44
    ccClump *clump;                              // 0x48
    ccAnm *anm;                                  // 0x4c
};

class FCOVER
{   // size 0x40
public:
    FCOVER();
    ~FCOVER();
    void SetPosition( int , int , int t, FIELD *, ccStream *ccs, char *name, float z );
    void Draw( float *p );

    int type;                                    // 0x00
    sceVu0FVECTOR pos;                           // 0x10
    float rot[4];                                // 0x20
    float x;                                     // 0x30
    float y;                                     // 0x34
    ccModel *model;                              // 0x38
};

class FOBJECT2
{   // size 0x80
public:
    ~FOBJECT2();
    FOBJECT2();
    void SetPosition2( int x, int y, int w, int h, FIELD *f, ccStream *ccs, char *name, char *anmname );
    void HitEnable();
    void Draw();

    int type;                                    // 0x00
    int idx;                                     // 0x04
    int mx;                                      // 0x08
    int my;                                      // 0x0c
    int flag;                                    // 0x10
    int disp;                                    // 0x14
    sceVu0FVECTOR pos;                           // 0x20
    float rot[4];                                // 0x30
    float wp[4];                                 // 0x40
    float lp[4];                                 // 0x50
    int x;                                       // 0x60
    int y;                                       // 0x64
    float w;                                     // 0x68
    float h;                                     // 0x6c
    ccClump *clump;                              // 0x70
    ccModel *model;                              // 0x74
    ccAnm *anm;                                  // 0x78
};

#endif // FOBJECT_H

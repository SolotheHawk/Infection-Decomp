// tobj.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef TOBJ_H
#define TOBJ_H

#include "sdk/sce.h"

class ccStream;
class ccClump;
class ccAnm;

class BIRD
{   // size 0x50
public:
    void Draw();
    void Init( ccStream *ccs, char *name, int t );
    void Move();
    ~BIRD();
    void SetPos( float x, float y );
    BIRD();

    int type;                                    // 0x00
    int clip;                                    // 0x04
    int speed;                                   // 0x08
    float center;                                // 0x0c
    float step;                                  // 0x10
    float bank;                                  // 0x14
    sceVu0FVECTOR startpos;                      // 0x20
    float pos[4];                                // 0x30
    float rot;                                   // 0x40
    ccClump *clump;                              // 0x44
};

class TOBJ
{   // size 0x50
public:
    void Init( ccStream *ccsp, char *name, int t );
    void Draw();
    void Move();
    ~TOBJ();
    TOBJ();

    int type;                                    // 0x00
    int life;                                    // 0x04
    int clip;                                    // 0x08
    int sleep;                                   // 0x0c
    float pos[4];                                // 0x10
    float rot[4];                                // 0x20
    float r;                                     // 0x30
    float speed;                                 // 0x34
    float alpha;                                 // 0x38
    float pai;                                   // 0x3c
    ccAnm *anm;                                  // 0x40
    ccAnm * dog[2];                              // 0x44
    ccStream *ccs;                               // 0x4c
};

#endif // TOBJ_H

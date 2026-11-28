// snow.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SNOW_H
#define SNOW_H

#include "sdk/sce.h"

class ccStream;
class ccEff;
class ccModel;

class LENSFLARE
{   // size 0x18
public:
    void Draw( ccStream *flare, char *target, int flag );
    ~LENSFLARE();
    LENSFLARE( ccStream *ccs );

    ccEff * eff[6];                              // 0x00
};

class SNOW
{   // size 0x50
public:
    SNOW( ccStream *ccs, int tp );
    SNOW( ccStream *ccs, float *base );
    void Draw();
    ~SNOW();
    void Move();

    int life;                                    // 0x00
    int type;                                    // 0x04
    int cnt;                                     // 0x08
    float range;                                 // 0x0c
    float speed;                                 // 0x10
    ccEff *eff;                                  // 0x14
    sceVu0FVECTOR basePos;                       // 0x20
    float pos[4];                                // 0x30
    float direc[4];                              // 0x40
};

class LEAF
{   // size 0x50
public:
    ~LEAF();
    void Move();
    LEAF( ccStream *ccs, float *p );
    void Draw();

    int life;                                    // 0x00
    int cnt;                                     // 0x04
    float range;                                 // 0x08
    float speed;                                 // 0x0c
    float rollspeed;                             // 0x10
    float roll;                                  // 0x14
    float pitch;                                 // 0x18
    ccModel *model;                              // 0x1c
    float base[4];                               // 0x20
    float pos[4];                                // 0x30
    float direc[4];                              // 0x40
};

class CLOUD
{   // size 0x40
public:
    void SetPos();
    void Draw();
    void Init( ccStream *ccs, int t );
    ~CLOUD();
    CLOUD();
    void Move();

    float rot;                                   // 0x00
    float rotSpeed;                              // 0x04
    int type;                                    // 0x08
    int patNum;                                  // 0x0c
    int speed;                                   // 0x10
    sceVu0FVECTOR pos;                           // 0x20
    ccEff *eff;                                  // 0x30
};

#endif // SNOW_H

// fractal.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FRACTAL_H
#define FRACTAL_H

#include "sdk/sce.h"

class ccStream;
class ccEff;
class FIREFLY2;
struct tagNSPLINEDATA;
class NSPLINE;

class FIREFLY2
{   // size 0x120
public:
    void Init( ccStream *c, char *name, float *p, float *d );
    void Init( ccStream *c, char *name, float *p, float *d, int l );
    void SetBasePosition2( float *b );
    void SetDirc( float *v );
    FIREFLY2();
    void Move();
    ~FIREFLY2();
    void SetBasePosition( float *b );
    void Draw();
    void Init( ccStream *c, char *name );

    int type;                                    // 0x00
    ccStream *ccs;                               // 0x04
    ccEff * eff[5];                              // 0x08
    FIREFLY2 * spark[3];                         // 0x1c
    char effname[64];                            // 0x28
    sceVu0FVECTOR vec;                           // 0x70
    float t;                                     // 0x80
    float speed;                                 // 0x84
    float range;                                 // 0x88
    int flag;                                    // 0x8c
    int anum;                                    // 0x90
    int dist;                                    // 0x94
    int sparkNum;                                // 0x98
    int isSpark;                                 // 0x9c
    int cnt;                                     // 0xa0
    int life;                                    // 0xa4
    float pos[5][4] __attribute__( ( aligned( 16 ) ) ); // 0xb0
    float base[4];                               // 0x100
    float ofs[4];                                // 0x110
};

class NSPLINE
{   // size 0x18
public:
    void PreCalc();

    tagNSPLINEDATA *path;                        // 0x00
    int keyNum;                                  // 0x04
    int nowFrame;                                // 0x08
    int nowKey;                                  // 0x0c
    int size;                                    // 0x10
    int end;                                     // 0x14
};

class FIREFLY
{   // size 0x1e0
public:
    void Init( ccStream *c, int l );
    void Init( ccStream *c, char *name, char *name2, int l );
    void Move();
    ~FIREFLY();
    FIREFLY();
    void SetBasePosition( float *p );
    void Draw();

    ccStream *ccs;                               // 0x00
    ccEff *eff;                                  // 0x04
    ccEff * blur[16];                            // 0x08
    float t;                                     // 0x48
    int flag;                                    // 0x4c
    int anum;                                    // 0x50
    int dist;                                    // 0x54
    int sparkNum;                                // 0x58
    int blurNum;                                 // 0x5c
    int alpha;                                   // 0x60
    int dirc;                                    // 0x64
    int sleep;                                   // 0x68
    int step;                                    // 0x6c
    int blurMax;                                 // 0x70
    unsigned char hack;                          // 0x74
    sceVu0FVECTOR pos;                           // 0x80
    float base[4];                               // 0x90
    float oldPos[4];                             // 0xa0
    float blurPos[16][4];                        // 0xb0
    FIREFLY2 * spark[6];                         // 0x1b0
    NSPLINE *pathX1;                             // 0x1c8
    NSPLINE *pathY1;                             // 0x1cc
    NSPLINE *pathZ1;                             // 0x1d0
};

class FRACTAL2
{   // size 0x20
public:
    void Generate();
    float getHeight( int x, int y );
    ~FRACTAL2();
    FRACTAL2( int len );
    void InitNaturalSpline( tagNSPLINEDATA *data );

    int keyNum;                                  // 0x00
    int nowFrame;                                // 0x04
    int nowKey;                                  // 0x08
    int size;                                    // 0x0c
    int min;                                     // 0x10
    int max;                                     // 0x14
    float *height;                               // 0x18
    tagNSPLINEDATA *splineData;                  // 0x1c
};

struct FRACTAL
{   // size 0x1110
    float xy[33][33];                            // 0x00
    float K[3];                                  // 0x1104
};

#endif // FRACTAL_H

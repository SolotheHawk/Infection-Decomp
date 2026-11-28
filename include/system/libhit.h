// libhit.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LIBHIT_H
#define LIBHIT_H

#include "sdk/sce.h"
#include "system/sysdebug.h"

class ccModelHit;
struct HIT_MODEL;
class ccCharHit;
struct HIT_LINE;
struct HIT_SPHERE;

class ccModelHit
{   // size 0xa0
public:
    ccModelHit();
    void HitEnable( int t );
    void HitDisable();
    void MultiplexEntryCheck();
    ~ccModelHit();

    int hitSW;                                   // 0x00
    ccModelHit *next;                            // 0x04
    int type;                                    // 0x08
    HIT_MODEL *data;                             // 0x0c
    sceVu0FMATRIX rm;                            // 0x10
    sceVu0FMATRIX im;                            // 0x50
    unsigned int hitObjMask;                     // 0x90
    short sn;                                    // 0x94
    short age;                                   // 0x96
};

class ccCharHit
{   // size 0x50
public:
    void HitEnable();
    void HitDisable();
    ~ccCharHit();
    void SetHitSW( int sw );
    int CollisionDetection();
    ccCharHit();

    int hitSW;                                   // 0x00
    int mask;                                    // 0x04
    int mask2;                                   // 0x08
    int type;                                    // 0x0c
    ccCharHit *next;                             // 0x10
    float radius;                                // 0x14
    float height;                                // 0x18
    sceVu0FVECTOR pos;                           // 0x20
    float offset[4];                             // 0x30
    unsigned int attlibute;                      // 0x40
};

struct HIT_LINE
{   // size 0x60
    unsigned int mask;                           // 0x00
    float xmin;                                  // 0x04
    float ymin;                                  // 0x08
    float zmin;                                  // 0x0c
    float dummy;                                 // 0x10
    float xmax;                                  // 0x14
    float ymax;                                  // 0x18
    float zmax;                                  // 0x1c
    float dummy2;                                // 0x20
    sceVu0FVECTOR sp;                            // 0x30
    float ep[4];                                 // 0x40
    float dv[4];                                 // 0x50
};

class ccSysMenuItemSelect : public ccSysMenuItem
{   // size 0x24
public:
    unsigned char sel;                           // 0x18
    unsigned char selMax;                        // 0x19
    char * *selName;                             // 0x1c
    int *value;                                  // 0x20
};

struct HIT_FACE
{   // size 0x20
    int objectNum;                               // 0x00
    int polygonNum;                              // 0x04
    unsigned int attlibute;                      // 0x08
    sceVu0FVECTOR nv;                            // 0x10
};

struct HIT_RESULT
{   // size 0x60
    float cp[4];                                 // 0x00
    float nv[4];                                 // 0x10
    float dist;                                  // 0x20
    int step;                                    // 0x24
    int evFlag;                                  // 0x28
    int temp;                                    // 0x2c
    ccModelHit *model;                           // 0x30
    HIT_FACE face;                               // 0x40
};

struct HIT_SPHERE
{   // size 0x40
    unsigned int mask;                           // 0x00
    float xmin;                                  // 0x04
    float ymin;                                  // 0x08
    float zmin;                                  // 0x0c
    float r;                                     // 0x10
    float xmax;                                  // 0x14
    float ymax;                                  // 0x18
    float zmax;                                  // 0x1c
    float r2;                                    // 0x20
    sceVu0FVECTOR cp;                            // 0x30
};
float ccHitCheckLM( float *sp, float *ep, unsigned int mask );
unsigned int checkHitResultAttlibute();
void normal2Angle( float *av, float *nv );
void initHitCheck1();
float collisionLM( HIT_LINE *line, ccModelHit *mhit, int maskType );
float ccModelHitCheckQ( float *offset, float *pos, float radius, unsigned int mask, int maskType );
int ccHitResultGrouping();
void makeNormal( float *v1, float *v2, float *v3, float *nv );
float ccHitCheckLM2( float *sp, float *ep, unsigned int mask );
float _ccHitCheckLM( float *sp, float *ep, unsigned int mask, int maskType );
float collisionLP( float *ls, float *le, float *pv1, float *pv2, float *pv3, float *pn );
float ccModelHitCheckQZ( float *offset, float *pos, float radius, unsigned int mask, int maskType );
float collisionQM( HIT_SPHERE *q, ccModelHit *mhit, int maskType );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int ccCharHitEntryNum;
extern ccCharHit *ccCharHitTop;
extern ccCharHit *ccCharHitTail;
extern short ccModelHitSerialNumber;
extern int ccModelHitEntryNum;
extern ccModelHit *ccModelHitTop;
extern ccModelHit *ccModelHitTail;
extern int hitResultNum;
extern int hitResultPtr;
extern unsigned int hitResultCharType;
extern HIT_RESULT hitResult[32];
extern HIT_RESULT hitResultNearest;
extern HIT_LINE hitLine;
extern HIT_SPHERE hitSphere;

#endif // LIBHIT_H

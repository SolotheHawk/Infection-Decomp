// gmfood.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMFOOD_H
#define GMFOOD_H

#include "source/gimmick.h"
#include "sdk/sce.h"

struct ccEntry;
class ccChar;

class ccGimFood : public ccGimmick
{   // size 0x240
public:
    virtual unsigned char main();
    void actRolling();
    ccGimFood( ccEntry *ent );

    unsigned char perceive : 1;                  // 0x1e0
    int foodId;                                  // 0x1e4
    sceVu0FVECTOR scale;                         // 0x1f0
    float roll[4];                               // 0x200
    float springCnt;                             // 0x210
    float springDec;                             // 0x214
    float springZoom;                            // 0x218
    int rollCnt;                                 // 0x21c
    int rollStab;                                // 0x220
    int rollDump;                                // 0x224
    short deg[4];                                // 0x228
    float initDirc;                              // 0x230
};
ccChar *ccEntryGimFood( ccEntry *ent );

#endif // GMFOOD_H

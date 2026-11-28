// gmgate.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMGATE_H
#define GMGATE_H

#include "source/gimmick.h"
#include "sdk/sce.h"

struct ccEntry;
class ccClump;
class ccAnm;
class ccChar;

class ccChgate : public ccGimmick
{   // size 0x220
public:
    virtual unsigned char main();
    ccChgate( ccEntry *ent );
    void gateAnm();

    ccClump *clump1;                             // 0x1e0
    ccAnm *anm1;                                 // 0x1e4
    unsigned char anm1end;                       // 0x1e8
    int gateSw;                                  // 0x1ec
    int seCnt;                                   // 0x1f0
    sceVu0FVECTOR gatePos;                       // 0x200
    float gateDirc[4];                           // 0x210
};
ccChar *ccEntryGimGate( ccEntry *ent );
void ccSetChaosGate();
void ccGetChgatePosDirc( float *p, float *d );

#endif // GMGATE_H

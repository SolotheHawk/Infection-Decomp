// gmidol.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMIDOL_H
#define GMIDOL_H

#include "source/gimmick.h"

struct ccEntry;
class ccPrimRadiate;
class ccChar;

class ccGimIdol : public ccGimmick
{   // size 0x1f0
public:
    virtual unsigned char main();
    ccGimIdol( ccEntry *ent );

    int effsw;                                   // 0x1e0
    int idolId;                                  // 0x1e4
    ccPrimRadiate *boxRadiate;                   // 0x1e8
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout
ccChar *ccEntryGimIdol( ccEntry *ent );

#endif // GMIDOL_H

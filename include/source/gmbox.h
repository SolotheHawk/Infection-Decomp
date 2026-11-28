// gmbox.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMBOX_H
#define GMBOX_H

#include "source/gimmick.h"

struct ccEntry;
class ccPrimRadiate;
class ccChar;

class ccGimBox : public ccGimmick
{   // size 0x1f0
public:
    virtual unsigned char main();
    void invokeTrap();
    unsigned char boxMain();
    unsigned char objectMain();
    ccGimBox( ccEntry *ent );
    unsigned char virusMain();
    void breakObject();

    ccPrimRadiate *boxRadiate;                   // 0x1e0
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryGimBox( ccEntry *ent );

#endif // GMBOX_H

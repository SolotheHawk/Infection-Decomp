// town05.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef TOWN05_H
#define TOWN05_H

#include "source/town01.h"

#include "source/area01.h"

#include "source/roottown.h"
#include "system/libcc3d.h"

class ccAnm;
class ccTexChunk;
class CLOUD;
class ccEff;
class ccStream;
class ccClump;

class ROOTTOWN05 : public ROOTTOWN
{   // size 0x26c
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    virtual void DrawMap();
    ~ROOTTOWN05();
    ROOTTOWN05();

    ccAnm * waterAnm[3];                         // 0x1b0
    ccTexChunkDesc desc;                         // 0x1bc
    ccTexChunk *texChunk;                        // 0x1d4
    CLOUD * cloud[25];                           // 0x1d8
    ccEff * LensFlare[6];                        // 0x23c
    ccStream *effccs;                            // 0x254
    ccClump * bg2[5];                            // 0x258
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern STATIC_MODEL_INFO RT_MODELTABLE05[7];
extern LIGHT_INFO town05Light[20];
extern ICONPOS RT05ICONPOS[6];

#endif // TOWN05_H

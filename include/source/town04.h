// town04.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef TOWN04_H
#define TOWN04_H

#include "source/town01.h"

#include "source/area01.h"

#include "source/roottown.h"

class LENSFLARE;
class ccStream;
class CLOUD;
class ccClump;

class ROOTTOWN04 : public ROOTTOWN
{   // size 0x230
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    virtual void DrawMap();
    ~ROOTTOWN04();
    ROOTTOWN04();

    LENSFLARE *lensflare;                        // 0x1b0
    ccStream *effccs;                            // 0x1b4
    CLOUD * cloud[25];                           // 0x1b8
    ccClump * bg2[5];                            // 0x21c
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern STATIC_MODEL_INFO RT_MODELTABLE04[16];
extern STATIC_OBJ_INFO RT_OBJTABLE04[1];
extern LIGHT_INFO town04Light[6];
extern ICONPOS RT04ICONPOS[6];

#endif // TOWN04_H

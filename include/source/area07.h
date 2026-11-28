// area07.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREA07_H
#define AREA07_H

#include "source/eventarea.h"
#include "sdk/sce.h"

class LENSFLARE;
class CLOUD;
class ccStream;

class EVENTAREA07 : public EVENTAREA
{   // size 0x260
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    void ChangeBlock( int block );
    EVENTAREA07();
    ~EVENTAREA07();

    int dirc;                                    // 0x1c4
    sceVu0FVECTOR pos;                           // 0x1d0
    int anmFlag;                                 // 0x1e0
    int blk;                                     // 0x1e4
    LENSFLARE *lensflare;                        // 0x1e8
    CLOUD * cloud[25];                           // 0x1ec
    ccStream *effccs;                            // 0x250
};

#endif // AREA07_H

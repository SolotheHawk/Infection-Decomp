// area02.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREA02_H
#define AREA02_H

#include "source/eventarea.h"

class ccEff;
class ccStream;
class ccAnm;

class EVENTAREA02 : public EVENTAREA
{   // size 0x1e8
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    void ChangeBlock( int block );
    void DrawLensFlare();
    EVENTAREA02();
    ~EVENTAREA02();

    ccEff * LensFlare[6];                        // 0x1c4
    ccStream *effccs;                            // 0x1dc
    int blk;                                     // 0x1e0
    ccAnm *revAnm;                               // 0x1e4
};

#endif // AREA02_H

// area02.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREA02_H
#define AREA02_H

#include "source/world_man.h"

#include "source/area01.h"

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

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern LIGHT_INFO eventarea02Light[1];
extern STATIC_MODEL_INFO EA_MODELTABLE02[4];
extern STATIC_OBJ_INFO EA_OBJTABLE02[1];
extern STATIC_MODEL_INFO EA_MODELTABLE0202[7];
extern STATIC_OBJ_INFO EA_OBJTABLE0202[1];
extern LIGHT_INFO eventarea0202Light[5];
extern MOVETEX EA_moveTex02[2];

#endif // AREA02_H

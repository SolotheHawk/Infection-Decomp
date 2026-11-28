// area03.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREA03_H
#define AREA03_H

#include "source/area01.h"

#include "source/eventarea.h"


class EVENTAREA03 : public EVENTAREA
{   // size 0x1cc
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    EVENTAREA03();
    ~EVENTAREA03();

    int cnt;                                     // 0x1c4
    int flag;                                    // 0x1c8
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern LIGHT_INFO eventarea03Light[1];
extern STATIC_MODEL_INFO EA_MODELTABLE03[2];

#endif // AREA03_H

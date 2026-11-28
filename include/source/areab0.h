// areab0.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREAB0_H
#define AREAB0_H

#include "source/area01.h"

#include "source/eventarea.h"

class FIREFLY2;
class ccStream;
class ccAnm;

class EVENTAREAB0 : public EVENTAREA
{   // size 0x2b8
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    void SwitchLayer();
    void NextStage();
    EVENTAREAB0();
    ~EVENTAREAB0();

    FIREFLY2 * fly[54];                          // 0x1c4
    int sw[3];                                   // 0x29c
    ccStream *ccs2;                              // 0x2a8
    ccAnm *lastStage;                            // 0x2ac
    int stageSW;                                 // 0x2b0
    int layerSw;                                 // 0x2b4
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern STATIC_MODEL_INFO EA_MODELTABLEB0[9];

#endif // AREAB0_H

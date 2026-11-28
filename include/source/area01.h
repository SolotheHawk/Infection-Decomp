// area01.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREA01_H
#define AREA01_H

#include "source/eventarea.h"

class ccEff;

class EVENTAREA01 : public EVENTAREA
{   // size 0x2b0
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    EVENTAREA01();
    ~EVENTAREA01();

    ccEff * eff[7];                              // 0x1c4
    float effPos[7][4];                          // 0x1e0
    int effCnt[7];                               // 0x250
    int effLife[7];                              // 0x26c
    int effLife2[7];                             // 0x288
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct STATIC_OBJ_INFO
{   // size 0x18
    int type;                                    // 0x00
    char *clumpname;                             // 0x04
    char *anmname;                               // 0x08
    int postype;                                 // 0x0c
    char *posname;                               // 0x10
    float clip;                                  // 0x14
};

struct STATIC_MODEL_INFO
{   // size 0x14
    int type;                                    // 0x00
    char *modelname;                             // 0x04
    int postype;                                 // 0x08
    char *posname;                               // 0x0c
    float clip;                                  // 0x10
};

struct LIGHT_INFO
{   // size 0x8
    int type;                                    // 0x00
    char *lightName;                             // 0x04
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern STATIC_MODEL_INFO EA_MODELTABLE01[7];
extern STATIC_OBJ_INFO EA_OBJTABLE01[1];
extern LIGHT_INFO eventarea01Light[11];

#endif // AREA01_H

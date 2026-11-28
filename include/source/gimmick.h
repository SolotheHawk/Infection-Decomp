// gimmick.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GIMMICK_H
#define GIMMICK_H

#include "source/entctrl.h"

class ccChar;

class ccGimmick : public ccEntryObj
{   // size 0x1e0
public:
    ccGimmick();

    int gimId;                                   // 0x1d0
    int actNum;                                  // 0x1d4
    int actCnt;                                  // 0x1d8
    int anmFlag;                                 // 0x1dc
};
void ccGimmickAffect( ccChar *p );

#endif // GIMMICK_H

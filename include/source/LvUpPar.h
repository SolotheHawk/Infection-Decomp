// LvUpPar.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LVUPPAR_H
#define LVUPPAR_H

#include "system/font.h"


struct ccLevelUpTbl
{   // size 0x24
    short maxHP;                                 // 0x00
    short maxSP;                                 // 0x02
    ccBattleAbility battleAbility;               // 0x04
    ccAttribute attribute;                       // 0x14
    ccTolerance tolerance;                       // 0x20
};

extern ccLevelUpTbl LevelUpParamTbl[18];

#endif // LVUPPAR_H

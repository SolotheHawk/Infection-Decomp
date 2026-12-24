// gamectrl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GAMECTRL_H
#define GAMECTRL_H

#include "source/common.h"

#include "sdk/sce.h"

class ccChar;
class ccDamUprStr;
class ccTscb;

struct ccFlyFont
{   // size 0x40
    int color;                                   // 0x00
    int cnt;                                     // 0x04
    int num;                                     // 0x08
    sceVu0FVECTOR pos;                           // 0x10
    char str[16];                                // 0x20
    int xofs;                                    // 0x30
    float sx;                                    // 0x34
    float sy;                                    // 0x38
};

struct ccRecoveryReq
{   // size 0xc
    ccChar *cmnd;                                // 0x00
    int recovery;                                // 0x04
    int cnt;                                     // 0x08
};

struct ccUprollStrLine
{   // size 0x2c
    char str[16];                                // 0x00
    int color;                                   // 0x10
    int alphaCnt;                                // 0x14
    short alpha;                                 // 0x18
    short lx;                                    // 0x1a
    short ly;                                    // 0x1c
    short addly;                                 // 0x1e
    short ftype;                                 // 0x20
    float sx;                                    // 0x24
    float sy;                                    // 0x28
};
int ccCalcTagPosChar( ccChar *cmnd, int (&hv)[4], float *ofs, int fl );
void ccInitFlyFont();
ccChar *ccCheckTargetTypeId( int type, int id );
int ccCalcTagPos( float (&pos)[4], int (&hv)[4], float *ofs );
void ccInitRecoveryReq();
ccDamUprStr *ccEntryFlyFontNewLevelDown( int col, float *, ccChar *ch );
ccDamUprStr *ccEntryFlyFontNew( int col, int num, float *, ccChar *ch, float sx, float sy );
void ccCtrlRecoveryReq();
ccDamUprStr *ccEntryFlyFontNewExp( int col, int exp, float *, ccChar *ch );
ccDamUprStr *ccEntryFlyFontNewMiss( float *, ccChar *ch );
void ccEntryFlyFontNum( int col, int num, float *pos, float x, float y, int xofs );
void ccCtrlFlyFont( int t );
unsigned char ccCheckTarget( ccChar *cmnd );
void ccThGameCtrl( ccTscb *tsm );
void ccDeleteCmnd( ccChar *cmnd );
void ccChangeCmndTarget( ccChar *cmnd );
void ccEntryRecoveryReq( ccChar *c, int r );
void ccEntryCmnd( ccChar *cmnd );
ccChar *ccSearchNearPerson( ccChar *ch, int type, int dcon, float lim );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
// invented name: how far from the player the character in a command list lies (retail loads it before the range
// it is compared with: ccCheckTargetRange and ccCheckSkillUseful)
static inline float ccGetCmndDist( ccChar *cmnd )
{
    return cmnd->cmndDist;
}

extern ccChar *cmndPcRoot;
extern ccChar *cmndPcLast;
extern ccChar *cmndEneRoot;
extern ccChar *cmndEneLast;
extern ccChar *cmndObjRoot;
extern ccChar *cmndObjLast;
extern ccChar *cmndSortRoot;
extern ccChar *cmndTarget;
extern ccChar *cmndTargetPrev;
extern int cmndTargetFix;
extern int cmndTargetPriNum;
extern int compulsionGameOver;
extern int menuClrWait;

#endif // GAMECTRL_H

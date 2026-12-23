// pgrider.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef PGRIDER_H
#define PGRIDER_H

#include "source/common.h"
#include "sdk/sce.h"
#include "system/libhit.h"

class ccStream;
class ccClump;
class ccAnm;

class ccPucciguso : public ccChar
{   // size 0x1d0
public:
    void MapLoopAdjustPos();
    void AnimCtrl();
    ~ccPucciguso();
    ccPucciguso( int n );
    void DrawPG();
    void Main();
    void CameraPosSet();
    float PadLeverPower( float p );
    void PawSmoke( float d, int mask );
    void CameraPosCalc();
    void CollisionTest();
    int ControlMove();
    void CheckNote( class ccAnmNote *note ); // invented name: inline, see pgrider.cpp
    // invented names: take over the rider's position and heading (the
    // constructor loads the rider before it forms either address)
    void SetStartPos( ccChar *c ) { sceVu0CopyVector( pos, c->pos ); }
    void SetStartDirc( ccChar *c ) { sceVu0CopyVector( dirc, c->dirc ); }

    unsigned char pauseSW : 1;                   // 0xe0
    unsigned char inactiveSW : 1;                // 0xe0
    unsigned char moveFlag : 1;                  // 0xe0
    unsigned char stopFlag : 1;                  // 0xe0
    unsigned char runFlag : 1;                   // 0xe0
    unsigned char lostHeadFlag : 1;              // 0xe0
    short actNum;                                // 0xe2
    short actNumOld;                             // 0xe4
    short anmFlag;                               // 0xe6
    short reactCnt;                              // 0xe8
    short foCnt;                                 // 0xea
    float speed;                                 // 0xec
    float speedRate;                             // 0xf0
    float nowSpeed;                              // 0xf4
    float cloak;                                 // 0xf8
    int cnt;                                     // 0xfc
    int id;                                      // 0x100
    int cycle;                                   // 0x104
    sceVu0FVECTOR posView;                       // 0x110
    float posCam[4];                             // 0x120
    float posEye[4];                             // 0x130
    float angle[4];                              // 0x140
    float movePos[4];                            // 0x150
    float moveSpeed[4];                          // 0x160
    ccCharHit bodyHit;                           // 0x170
    ccStream *ccscPG;                            // 0x1c0
    ccClump *clumpPG;                            // 0x1c4
    ccAnm *anmPG;                                // 0x1c8
};
void ccPuccigusoStart( int num );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int pgR;
extern int pgDIN;
extern ccCharBaseParam pcgsTbl;
extern unsigned short puccigusoAngleTbl[5];

#endif // PGRIDER_H

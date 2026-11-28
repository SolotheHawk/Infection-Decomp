// enemyG.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYG_H
#define ENEMYG_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyG : public ccEnemy
{   // size 0x380
public:
    virtual unsigned char freeze();
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    void moveEG();
    void checkGold();
    ccEnemyG( ccEntry *ent );
    void setActGold( int act );
    void thinkGold();
    void actEscapeGold( float zoom );
    void moveEGG();
    void moveGold();

    unsigned short goldFlag : 1;                 // 0x340
    unsigned short goldPreHold : 1;              // 0x340
    unsigned short goldDisHold : 2;              // 0x340
    short goldVolume;                            // 0x342
    short goldType;                              // 0x344
    short goldCnt;                               // 0x346
    short goldParam[4];                          // 0x348
    float goldDirc;                              // 0x350
    float goldRotate;                            // 0x354
    float goldSpeed;                             // 0x358
    float goldAccel;                             // 0x35c
    float goldEscPos[4];                         // 0x360
    int goldEscCnt;                              // 0x370
    ccEnemyWeaponCtrl *wc;                       // 0x374
    ccEnemyDustCtrl *dc;                         // 0x378
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemyG( ccEntry *ent );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char egx1AnmTbl[12][30];
extern char egn1AnmTbl[12][30];
extern char egf1AnmTbl[12][30];
extern char egk1AnmTbl[12][30];
extern char egmfAnmTbl[12][30];
extern char ego1AnmTbl[12][30];
extern char egg1AnmTbl[12][30];

#endif // ENEMYG_H

// enemyC.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYC_H
#define ENEMYC_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyC : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    void moveEC();
    ccEnemyC( ccEntry *ent );
    void moveECS();

    float driftAngle;                            // 0x340
    float driftBrake;                            // 0x344
    ccEnemyWeaponCtrl *wc;                       // 0x348
    ccEnemyDustCtrl *dc;                         // 0x34c
};
ccChar *ccEntryEnemyC( ccEntry *ent );

extern char ecx1AnmTbl[11][30];
extern char ecc1AnmTbl[11][30];
extern char ecm1AnmTbl[11][30];
extern char ecs1AnmTbl[11][30];

#endif // ENEMYC_H

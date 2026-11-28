// enemyV.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYV_H
#define ENEMYV_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyV : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemyV( ccEntry *ent );

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemyV( ccEntry *ent );

extern char evx1AnmTbl[11][30];
extern char evm1AnmTbl[11][30];
extern char evb1AnmTbl[11][30];
extern char evbaAnmTbl[11][30];
extern char evbbAnmTbl[11][30];
extern char evr1AnmTbl[11][30];
extern char evg1AnmTbl[11][30];

#endif // ENEMYV_H

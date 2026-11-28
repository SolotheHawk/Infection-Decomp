// enemyA.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYA_H
#define ENEMYA_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyA : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemyA( ccEntry *ent );

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemyA( ccEntry *ent );

extern char eax1AnmTbl[11][30];
extern char eag1AnmTbl[11][30];
extern char eagaAnmTbl[11][30];
extern char eagbAnmTbl[11][30];
extern char eac1AnmTbl[11][30];
extern char ea11AnmTbl[11][30];
extern char eak1AnmTbl[11][30];

#endif // ENEMYA_H

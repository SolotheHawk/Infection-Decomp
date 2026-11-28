// enemy1.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMY1_H
#define ENEMY1_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemy1 : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemy1( ccEntry *ent );

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemy1( ccEntry *ent );

extern char e1x1AnmTbl[11][30];
extern char e1f1AnmTbl[11][30];
extern char e1faAnmTbl[11][30];
extern char e1s1AnmTbl[11][30];
extern char e1k1AnmTbl[11][30];
extern char e1kaAnmTbl[11][30];
extern char e1z1AnmTbl[11][30];
extern char e1h1AnmTbl[11][30];

#endif // ENEMY1_H

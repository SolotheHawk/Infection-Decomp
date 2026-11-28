// enemy3.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMY3_H
#define ENEMY3_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccChar;

class ccEnemy3 : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    void moveE3();
    ccEnemy3( ccEntry *ent );

    ccEnemyWeaponCtrl *wc;                       // 0x340
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemy3( ccEntry *ent );

extern char e3x1AnmTbl[11][30];
extern char e3s1AnmTbl[11][30];
extern char e3m1AnmTbl[11][30];

#endif // ENEMY3_H

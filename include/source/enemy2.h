// enemy2.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMY2_H
#define ENEMY2_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccChar;

class ccEnemy2 : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    void moveE2();
    ccEnemy2( ccEntry *ent );

    ccEnemyWeaponCtrl *wc;                       // 0x340
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemy2( ccEntry *ent );

extern char e2x1AnmTbl[11][30];
extern char e2k1AnmTbl[11][30];
extern char e2p1AnmTbl[11][30];
extern char e2v1AnmTbl[11][30];

#endif // ENEMY2_H

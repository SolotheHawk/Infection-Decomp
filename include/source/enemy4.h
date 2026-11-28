// enemy4.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMY4_H
#define ENEMY4_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccChar;

class ccEnemy4 : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemy4( ccEntry *ent );
    void moveE4();

    ccEnemyWeaponCtrl *wc;                       // 0x340
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemy4( ccEntry *ent );

extern char e4x1AnmTbl[11][30];
extern char e4m1AnmTbl[11][30];
extern char e4w1AnmTbl[11][30];

#endif // ENEMY4_H

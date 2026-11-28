// enemyU.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYU_H
#define ENEMYU_H

#include "source/enemy.h"

class ccAnmNote;
struct ccEntry;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyU : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemyU( ccEntry *ent );
    void moveEU();

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemyU( ccEntry *ent );

#endif // ENEMYU_H

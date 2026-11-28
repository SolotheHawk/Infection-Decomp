// enemyK.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYK_H
#define ENEMYK_H

#include "source/enemy.h"

struct ccEntry;
class ccAnmNote;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyK : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemyK( ccEntry *ent );

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemyK( ccEntry *ent );

extern char ekx1AnmTbl[11][30];
extern char ekd1AnmTbl[11][30];
extern char eks1AnmTbl[11][30];
extern char eka1AnmTbl[11][30];

#endif // ENEMYK_H

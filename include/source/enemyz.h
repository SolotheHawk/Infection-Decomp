// enemyz.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYZ_H
#define ENEMYZ_H

#include "source/enemy.h"

struct ccEntry;
class ccAnmNote;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccChar;

class ccEnemyZ : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemyZ( ccEntry *ent );
    void moveEZ();

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
ccChar *ccEntryEnemyZ( ccEntry *ent );

extern char ezx1AnmTbl[11][30];
extern char eza1AnmTbl[11][30];
extern char ezb1AnmTbl[11][30];
extern char ezc1AnmTbl[11][30];

#endif // ENEMYZ_H

// enemyH.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYH_H
#define ENEMYH_H

#include "source/enemy.h"

struct ccEntry;
class ccAnmNote;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccEnemyBreath;
class ccChar;

class ccEnemyH : public ccEnemy
{   // size 0x350
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    ccEnemyH( ccEntry *ent );
    void exclEHK();
    void moveEH();

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
    ccEnemyBreath * br[2];                       // 0x348
};
ccChar *ccEntryEnemyH( ccEntry *ent );

extern char ehx1AnmTbl[11][30];
extern char ehs1AnmTbl[11][30];
extern char ehh1AnmTbl[11][30];
extern char ehk1AnmTbl[11][30];
extern char ehkzAnmTbl[11][30];

#endif // ENEMYH_H

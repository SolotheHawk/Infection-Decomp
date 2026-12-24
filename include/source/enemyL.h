// enemyL.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMYL_H
#define ENEMYL_H

#include "source/enemy.h"
#include "sdk/sce.h"
#include "sdk/libvu0.h"
#include "system/libccs.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

struct ccEntry;
class ccAnmNote;
class ccEnemyWeaponCtrl;
class ccEnemyDustCtrl;
class ccEnemyBreath;
class ccObj;
struct ccModelDmaST;
class ccOmniLight;
class ccChar;

class ccEnemyL : public ccEnemy
{   // size 0x3b0
public:
    virtual void think();
    virtual void action();
    virtual void exclusive();
    virtual void note( ccAnmNote *note );
    void setLight();
    void moveEL2();
    void moveELG();
    ccEnemyL( ccEntry *ent );
    void animTexture();
    void dispELG();
    void animScale();
    void delLight();
    void setExtendSkill();
    void initELG();
    void animColor();
    void exclELW();
    void exclELD();
    void exclELG();
    void moveEL();
    // invented name: poses the elg with its scale, raised by the scale's offset
    void SetScaleMatrix()
    {
        float lpos[4];

        sceVu0CopyVector( lpos, pos );
        lpos[2] += scaleOfs;
        anm->SetMatrix_PosRotZYXScale( lpos, dirc, scale );
    }

    ccEnemyWeaponCtrl *wc;                       // 0x340
    ccEnemyDustCtrl *dc;                         // 0x344
    ccEnemyBreath *br;                           // 0x348
    int elgType;                                 // 0x34c
    ccObj *bobj0;                                // 0x350
    ccObj *bobj1;                                // 0x354
    ccModelDmaST *stBuf0;                        // 0x358
    unsigned short surfaceDeg;                   // 0x35c
    unsigned short attackType;                   // 0x35e
    unsigned short damageDeg;                    // 0x360
    unsigned short damageNum;                    // 0x362
    unsigned short damageCnt;                    // 0x364
    unsigned short damageBlink;                  // 0x366
    float springCnt;                             // 0x368
    float springDec;                             // 0x36c
    float springZoom;                            // 0x370
    sceVu0FVECTOR scale;                         // 0x380
    short scaleDeg[4];                           // 0x390
    float scaleOfs;                              // 0x398
    unsigned char lgtFlag : 1;                   // 0x39c
    short lgtDeg;                                // 0x39e
    ccOmniLight * lgt[2];                        // 0x3a0
};
ccChar *ccEntryEnemyL( ccEntry *ent );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char elx1AnmTbl[11][30];
extern char ell1AnmTbl[11][30];
extern char elw1AnmTbl[11][30];
extern char elwaAnmTbl[11][30];
extern char eldfAnmTbl[11][30];
extern char eldaAnmTbl[11][30];
extern char eldwAnmTbl[11][30];
extern char eldeAnmTbl[11][30];
extern char eldlAnmTbl[11][30];
extern char elddAnmTbl[11][30];
extern char eldzAnmTbl[11][30];
extern char elgxAnmTbl[11][30];
extern char elg1AnmTbl[11][30];
extern char elgaAnmTbl[11][30];

#endif // ENEMYL_H

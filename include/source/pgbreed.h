// pgbreed.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef PGBREED_H
#define PGBREED_H

#include "source/gimmick.h"
#include "sdk/sce.h"
#include "system/font.h"

struct ccEntry;
class ccClump;
class ccAnm;
class ccStream;
struct GROWTH_PARAM;
class ccChar;

struct FOOD_PARAM
{   // size 0xc
    short size;                                  // 0x00
    short smell;                                 // 0x02
    short crooked;                               // 0x04
    short cruel;                                 // 0x06
    short iq;                                    // 0x08
    short pure;                                  // 0x0a
};

class ccPGuso : public ccGimmick
{   // size 0x330
public:
    virtual unsigned char main();
    void runAway();
    void evoActPon1();
    void evoActAdult();
    void evoActPon2();
    void effect();
    void paramCalc();
    void evoEff();
    ccPGuso( ccEntry *ent );
    void changeAnmPG( int anmNo, int level );
    void evoAct();
    void move();
    void adultMain();
    void evoActChibi2();
    void moveCam();
    void burpEff();
    void pgDead();
    void adultSetup();
    void testDisp();

    ccClump *clumpB;                             // 0x1e0
    ccAnm *anmB;                                 // 0x1e4
    ccStream *ccscB;                             // 0x1e8
    ccClump *clumpC;                             // 0x1ec
    ccAnm *anmC;                                 // 0x1f0
    ccStream *ccscC;                             // 0x1f4
    sceVu0FVECTOR nextPos;                       // 0x200
    float oldPos[4];                             // 0x210
    float scale[4];                              // 0x220
    float plPos[4];                              // 0x230
    float plDir[4];                              // 0x240
    float camPos[4];                             // 0x250
    float camView[4];                            // 0x260
    int inuID;                                   // 0x270
    int localID;                                 // 0x274
    int actNum;                                  // 0x278
    int actNumOld;                               // 0x27c
    int actChange;                               // 0x280
    int actProcess;                              // 0x284
    int actCnt;                                  // 0x288
    int anmNum;                                  // 0x28c
    int discNum;                                 // 0x290
    short bodyHitFlag;                           // 0x294
    short bodyHitCnt;                            // 0x296
    short posCnt;                                // 0x298
    short foodKind;                              // 0x29a
    short foodNum;                               // 0x29c
    short gpSub[5];                              // 0x29e
    short adultType;                             // 0x2a8
    short dmylevel;                              // 0x2aa
    unsigned short spdeg;                        // 0x2ac
    char growthNum;                              // 0x2ae
    char msgNum;                                 // 0x2af
    float dist;                                  // 0x2b0
    float speed;                                 // 0x2b4
    float pgScale;                               // 0x2b8
    float camdist;                               // 0x2bc
    float camdeg;                                // 0x2c0
    char * *markPos;                             // 0x2c4
    char * *markPosRes;                          // 0x2c8
    char * *anmTbl;                              // 0x2cc
    GROWTH_PARAM grow;                           // 0x2d0
    GROWTH_PARAM *gSaveParam;                    // 0x2e8
    int camFlag;                                 // 0x2ec
    int delFlag;                                 // 0x2f0
    int evolevel;                                // 0x2f4
    int evonum;                                  // 0x2f8
    int evocnt;                                  // 0x2fc
    int chatcnt;                                 // 0x300
    unsigned char evoflag;                       // 0x304
    unsigned char exist;                         // 0x305
    unsigned char chatFlag;                      // 0x306
    unsigned char foodMode;                      // 0x307
    float transrate[2];                          // 0x308
    int selFood;                                 // 0x310
    float testScale;                             // 0x314
    sceVu0FVECTOR testpos;                       // 0x320
};
void ccAddRequestFileListInu();
ccChar *ccEntryChibiGuso( ccEntry *ent );
void ccRegisterInu();
int ccPgAdultCheck( int townNum, int pgType );
void ccSetChibiGuso();

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern FOOD_PARAM foodTbl[16];

#endif // PGBREED_H

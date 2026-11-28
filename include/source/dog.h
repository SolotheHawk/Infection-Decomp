// dog.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef DOG_H
#define DOG_H

#include "source/gimmick.h"
#include "sdk/sce.h"

struct ccEntry;
class ccChar;

class ccDog : public ccGimmick
{   // size 0x240
public:
    virtual unsigned char main();
    void effect();
    ccDog(ccEntry *ent);
    void move();
    static int inuNum;

    sceVu0FVECTOR nextPos;                       // 0x1e0
    sceVu0FVECTOR oldPos;                        // 0x1f0
    int inuID;                                   // 0x200
    int actNum;                                  // 0x204
    int actNumOld;                               // 0x208
    int actChange;                               // 0x20c
    int actProcess;                              // 0x210
    int actCnt;                                  // 0x214
    short bodyHitFlag;                           // 0x218
    short bodyHitCnt;                            // 0x21a
    short posCnt;                                // 0x21c
    float dist;                                  // 0x220
    float speed;                                 // 0x224
    char * *markPos;                             // 0x228
    char * *markPosRes;                          // 0x22c
    char * *markPosOld;                          // 0x230
    char * *anmTbl;                              // 0x234
};
void ccSetDog(void);
ccChar * ccEntryDog(ccEntry *ent);

#endif // DOG_H

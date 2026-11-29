// merchan.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MERCHAN_H
#define MERCHAN_H

#include "source/gimmick.h"

struct ccEntry;
class ccChar;
class ccEntryObj;

class ccMerchan : public ccGimmick
{   // size 0x210
public:
    virtual unsigned char main();
    void breederAct();
    int sysopeAct();
    ccMerchan( ccEntry *ent );

    float defaultDirc[4];                        // 0x1e0
    int npcID;                                   // 0x1f0
    int actNum;                                  // 0x1f4
    int actProcess;                              // 0x1f8
    int anmOld;                                  // 0x1fc
    short bodyHitFlag;                           // 0x200
    short bodyHitCnt;                            // 0x202
    char * *anmTbl;                              // 0x204
    float transrate;                             // 0x208
};
ccChar *ccEntryRtownMerchant( ccEntry *ent );
ccEntryObj *ccSetMerchant( int flag );
void ccRegisterMerchant();

// globals this module defines, in address order
extern float breederCamPos[4][4];
extern float breederCamView[4][4];

#endif // MERCHAN_H

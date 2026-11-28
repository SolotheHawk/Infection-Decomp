// rtownnpc.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef RTOWNNPC_H
#define RTOWNNPC_H

#include "source/gimmick.h"
#include "source/ccnavi.h"
#include "source/evmng.h"

struct ccEntry;
class ccObj;
class ccModel;
class ccStream;
class ccChar;

class ccRtownPC : public ccGimmick
{   // size 0x2f0
public:
    virtual unsigned char main();
    int whatShop();
    void changeRoute( int changetype );
    void move();
    void returnRoute();
    int normalMode();
    ccRtownPC( ccEntry *ent );
    int eventMode();

    unsigned char thinkMode;                     // 0x1e0
    ccNavi navi __attribute__( ( aligned( 16 ) ) ); // 0x1f0
    float nextPos[4];                            // 0x260
    float oldPos[4];                             // 0x270
    float evNextPos[4];                          // 0x280
    ccRtpcGroup chatGp;                          // 0x290
    float transrate;                             // 0x294
    float merchanDeg;                            // 0x298
    int npcNum;                                  // 0x29c
    int ccsType;                                 // 0x2a0
    short actNum;                                // 0x2a4
    short actProcess;                            // 0x2a6
    short evActNum;                              // 0x2a8
    short evActProcess;                          // 0x2aa
    int actCnt;                                  // 0x2ac
    short bodyHitFlag;                           // 0x2b0
    short bodyHitCnt;                            // 0x2b2
    short posCnt;                                // 0x2b4
    short changeRouteCnt;                        // 0x2b6
    short chatCnt;                               // 0x2b8
    short shopNum;                               // 0x2ba
    float dist;                                  // 0x2bc
    float walkSpd;                               // 0x2c0
    char markPos[4];                             // 0x2c4
    char targetNum;                              // 0x2c8
    char targetNumOld;                           // 0x2c9
    char targetNumStart;                         // 0x2ca
    char * *anmTbl;                              // 0x2cc
    unsigned char thinkType;                     // 0x2d0
    unsigned char changeRouteFlag;               // 0x2d1
    ccObj *objHandL;                             // 0x2d4
    ccObj *objHandR;                             // 0x2d8
    ccModel *weaponL;                            // 0x2dc
    ccModel *weaponR;                            // 0x2e0
    ccStream *ccsWeapon;                         // 0x2e4
};
ccChar *ccSetRtownPC( int npcId, int marker );
void ccAddRtpcWeapon( int id );
ccChar *ccEntryRtownPC( ccEntry *ent );

#endif // RTOWNNPC_H

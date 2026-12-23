// pgbreed.cpp -- TODO: one-line purpose

#include "source/pgbreed.h"
#include "system/libcc3d.h"
#include "system/system.h"
#include "source/dog.h"

/*
================
ccAddRequestFileListInu
================
*/
#ifdef NON_MATCHING // 0050a460 ccAddRequestFileListInu__Fv
void ccAddRequestFileListInu()
{
    // TODO
}
#endif

/*
================
ccRegisterInu
================
*/
#ifdef NON_MATCHING // 0050a5c0 ccRegisterInu__Fv
void ccRegisterInu()
{
    int i;                                   // s0
    GROWTH_PARAM *gp;                        // v0
    // TODO
}
#endif

/*
================
ccEntryChibiGuso
================
*/
#ifdef NON_MATCHING // 0050abb0 ccEntryChibiGuso__FP7ccEntry
ccChar *ccEntryChibiGuso( ccEntry *ent )
{
    ccPGuso *inu;                            // v0
    // TODO
}
#endif

/*
================
ccPGuso::ccPGuso
================
*/
#ifdef NON_MATCHING // 0050ac00 __ct__7ccPGusoFP7ccEntry
ccPGuso::ccPGuso( ccEntry *ent )
{
    ccDummyPosChunk *dmy;                    // v0
    ccEntryParam *lep;                       // s1
    // TODO
}
#endif

/*
================
ccDestPGuso
================
*/
#ifdef NON_MATCHING // 0050b350 ccDestPGuso__FP10ccEntryObj
static void ccDestPGuso( ccEntryObj *obj )
{
    ccPGuso *pg;                             // s0
    // TODO
}
#endif

/*
================
ccPGuso::main
================
*/
#ifdef NON_MATCHING // 0050b3c0 main__7ccPGusoFv
unsigned char ccPGuso::main()
{
    float ambs[4];                           // sp+96
    float amb[4];                            // sp+80
    // float ambs[4];                           // sp+64 (listed again: an inner block's local of the same name)
    // float amb[4];                            // sp+48 (listed again: an inner block's local of the same name)
    ccAnm *anmNow;                           // s1
    // TODO
}
#endif

/*
================
ccPGuso::adultMain
================
*/
#ifdef NON_MATCHING // 0050bba0 adultMain__7ccPGusoFv
void ccPGuso::adultMain()
{
    // TODO
}
#endif

/*
================
ccPGuso::move
================
*/
#ifdef NON_MATCHING // 0050bca0 move__7ccPGusoFv
void ccPGuso::move()
{
    float tp[4];                             // sp+80
    unsigned short deg1;                     // s2
    unsigned short deg0;                     // s1
    float deg;                               // $f21
    float ds;                                // $f20
    int i;                                   // a0
    int randpos;                             // v1
    ccDummyPosChunk *dmy;                    // v0
    // TODO
}
#endif

/*
================
ccPGuso::paramCalc
================
*/
#ifdef NON_MATCHING // 0050c0f0 paramCalc__7ccPGusoFv
void ccPGuso::paramCalc()
{
    char pgSize[4];                          // sp+92
    int typeSel;                             // s2
    short judge[6];                          // sp+80
    int needFood;                            // s1
    int i;                                   // v1
    short tmp2;                              // a3
    short tmp;                               // a2
    short food[6];                           // sp+64
    GROWTH_PARAM *gp;                        // s1
    FOOD_PARAM *fp;                          // v0
    // TODO
}
#endif

/*
================
ccPGuso::evoAct
================
*/
#ifdef NON_MATCHING // 0050c8f0 evoAct__7ccPGusoFv
void ccPGuso::evoAct()
{
    // TODO
}
#endif

/*
================
ccPGuso::evoActChibi2
================
*/
#ifdef NON_MATCHING // 0050c960 evoActChibi2__7ccPGusoFv
void ccPGuso::evoActChibi2()
{
    // TODO
}
#endif

/*
================
ccPGuso::evoActPon1
================
*/
#ifdef NON_MATCHING // 0050cbb0 evoActPon1__7ccPGusoFv
void ccPGuso::evoActPon1()
{
    float ambs[4];                           // sp+96
    float amb[4];                            // sp+80
    short deg;                               // s0
    float pos1[4];                           // sp+64
    // TODO
}
#endif

/*
================
ccPGuso::evoActPon2
================
*/
#ifdef NON_MATCHING // 0050d5a0 evoActPon2__7ccPGusoFv
void ccPGuso::evoActPon2()
{
    float ambs[4];                           // sp+64
    float amb[4];                            // sp+48
    ccAnm *anmNow;                           // s0
    // TODO
}
#endif

/*
================
ccPGuso::evoActAdult
================
*/
#ifdef NON_MATCHING // 0050dd30 evoActAdult__7ccPGusoFv
void ccPGuso::evoActAdult()
{
    unsigned short deg2;                     // v0
    unsigned short deg1;                     // v0
    unsigned short deg0;                     // s1
    float deg;                               // $f20
    int pgItemMsg[9];                        // sp+64
    ccAnm *anmNow;                           // a0
    // TODO
}
#endif

/*
================
ccPGuso::runAway
================
*/
#ifdef NON_MATCHING // 0050e820 runAway__7ccPGusoFv
void ccPGuso::runAway()
{
    unsigned short deg1;                     // v0
    unsigned short deg0;                     // s1
    float deg3;                              // sp+64
    float deg;                               // $f20
    float ds;                                // sp+64
    // TODO
}
#endif

/*
================
ccPGuso::pgDead
================
*/
#ifdef NON_MATCHING // 0050e990 pgDead__7ccPGusoFv
void ccPGuso::pgDead()
{
    float m[4][4];                           // sp+64
    float s[4];                              // sp+48
    float p[4];                              // sp+32
    // TODO
}
#endif

/*
================
ccPGuso::adultSetup
================
*/
#ifdef NON_MATCHING // 0050eac0 adultSetup__7ccPGusoFv
void ccPGuso::adultSetup()
{
    char *ccsname;                           // v0
    // TODO
}
#endif

/*
================
ccPGuso::changeAnmPG
================
*/
#ifdef NON_MATCHING // 0050eda0 changeAnmPG__7ccPGusoFii
void ccPGuso::changeAnmPG( int anmNo, int level )
{
    // TODO
}
#endif

/*
================
setDog
================
*/
#ifdef NON_MATCHING // 0050ef10 setDog__Fi
static void setDog( int id )
{
    int inuID;                               // a0
    float deg[4];                            // sp+128
    int townNum;                             // v0
    GROWTH_PARAM *gp;                        // v0
    char * *markPos;                         // v1
    ccDummyPosRotChunk *dmy;                 // s0
    ccEntryParam ep;                         // sp+32
    // TODO
}
#endif

/*
================
ccSetChibiGuso
================
*/
#ifdef NON_MATCHING // 0050f0b0 ccSetChibiGuso__Fv
void ccSetChibiGuso()
{
    int i;                                   // s0
    GROWTH_PARAM *gp;                        // v0
    // TODO
}
#endif

/*
================
dogAction
================
*/
#ifdef NON_MATCHING // 0050f390 dogAction__FP6ccChar
static void dogAction( ccChar *p )
{
    ccDog *inu;                              // v0
// pgbreed.cpp  0050f390-0050f718  dogAction__FP6ccChar
static void dogAction( ccChar *p )
// { (listed again: an inner block's local of the same name)
    ccPGuso *inu;                            // s0
    // TODO
}
#endif

/*
================
dogAction2
================
*/
#ifdef NON_MATCHING // 0050f720 dogAction2__FP6ccChar
static void dogAction2( ccChar *p )
{
    int randMsg9[4];                         // sp+160
    int randMsg8[4];                         // sp+144
    int randMsg7[4];                         // sp+128
    int randMsg6[4];                         // sp+112
    int randMsg5[4];                         // sp+96
    int randMsg4[4];                         // sp+80
    int randMsg3[4];                         // sp+64
    int randMsg2[4];                         // sp+48
    int randMsg0[4];                         // sp+32
    ccPGuso *inu;                            // s0
    // TODO
}
#endif

/*
================
dogActionAdult
================
*/
#ifdef NON_MATCHING // 0050f9d0 dogActionAdult__FP6ccChar
static void dogActionAdult( ccChar *p )
{
    int randMsg9[4];                         // sp+192
    int randMsg8[4];                         // sp+176
    int randMsg7[4];                         // sp+160
    int randMsg6[4];                         // sp+144
    int randMsg5[4];                         // sp+128
    int randMsg4[4];                         // sp+112
    int randMsg3[4];                         // sp+96
    int randMsg2[4];                         // sp+80
    int randMsg0[4];                         // sp+64
    ccPGuso *inu;                            // s0
    // TODO
}
#endif

/*
================
inuCheckNote
================
*/
#ifdef NON_MATCHING // 0050fec0 inuCheckNote__FP9ccAnmNote
static void inuCheckNote( ccAnmNote *note )
{
// pgbreed.cpp  0050fec0-0050ff2c  inuCheckNote__FP9ccAnmNote
static void inuCheckNote( ccAnmNote *note )
// { (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
ccPGuso::burpEff
================
*/
#ifdef NON_MATCHING // 0050ff30 burpEff__7ccPGusoFv
void ccPGuso::burpEff()
{
    float burpSize;                          // $f20
    float m[4][4];                           // sp+96
    float offset[4];                         // sp+80
    float s[4];                              // sp+64
    float p[4];                              // sp+48
    // TODO
}
#endif

/*
================
ccPGuso::evoEff
================
*/
#ifdef NON_MATCHING // 005100e0 evoEff__7ccPGusoFv
void ccPGuso::evoEff()
{
    float m[4][4];                           // sp+80
    float offset[4];                         // sp+64
    float s[4];                              // sp+48
    float p[4];                              // sp+32
    // TODO
}
#endif

/*
================
ccPGuso::effect
================
*/
#ifdef NON_MATCHING // 005102a0 effect__7ccPGusoFv
void ccPGuso::effect()
{
    float m[4][4];                           // sp+80
    float offset[4];                         // sp+64
    float s[4];                              // sp+48
    float p[4];                              // sp+32
    ccObj *op;                               // v0
    // TODO
}
#endif

/*
================
ccPGuso::moveCam
================
*/
#ifdef NON_MATCHING // 00510490 moveCam__7ccPGusoFv
void ccPGuso::moveCam()
{
    // TODO
}
#endif

/*
================
ccPgAdultCheck
================
*/
#ifdef NON_MATCHING // 00510650 ccPgAdultCheck__Fii
int ccPgAdultCheck( int townNum, int pgType )
{
    int result;                              // v0
    GROWTH_PARAM *gp;                        // v0
    // TODO
}
#endif

/*
================
ccPGuso::testDisp
================
*/
#ifdef NON_MATCHING // 00510870 testDisp__7ccPGusoFv
void ccPGuso::testDisp()
{
    // TODO
}
#endif


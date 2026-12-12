// loaddisp.cpp -- the loading screen (ccLoadDisp): setup, per-frame display, and the loading thread.

#include "source/loaddisp.h"
#include "source/mother.h"

static ccLoadDisp *ld;

/*
================
ccLoadDisp::~ccLoadDisp
================
*/
#ifdef NON_MATCHING // 0019ac00 __dt__10ccLoadDispFv
ccLoadDisp::~ccLoadDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDispInit
================
*/
#ifdef NON_MATCHING // 0019ad70 ccLoadDispInit__Fv
ccTscb *ccLoadDispInit()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::setupInit
================
*/
#ifdef NON_MATCHING // 0019b560 setupInit__10ccLoadDispFv
void ccLoadDisp::setupInit()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::townSetup
================
*/
#ifdef NON_MATCHING // 0019b620 townSetup__10ccLoadDispFv
void ccLoadDisp::townSetup()
{
    int towntype;                            // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccLoadDisp::serverSetup
================
*/
#ifdef NON_MATCHING // 0019b7b0 serverSetup__10ccLoadDispFv
void ccLoadDisp::serverSetup()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccLoadDisp::fieldSetup
================
*/
#ifdef NON_MATCHING // 0019b8b0 fieldSetup__10ccLoadDispFv
void ccLoadDisp::fieldSetup()
{
    char *strC;                              // s3
    WORDPARAM *paramC;                       // v0
    char *strB;                              // s2
    WORDPARAM *paramB;                       // v0
    char *strA;                              // s0
    WORDPARAM *paramA;                       // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccLoadDisp::allDisp
================
*/
#ifdef NON_MATCHING // 0019ba50 allDisp__10ccLoadDispFi
void ccLoadDisp::allDisp( int sw )
{
    // TODO
}
#endif

/*
================
ccLoadDisp::townDisp
================
*/
#ifdef NON_MATCHING // 0019bca0 townDisp__10ccLoadDispFv
void ccLoadDisp::townDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::fieldDisp
================
*/
#ifdef NON_MATCHING // 0019bdf0 fieldDisp__10ccLoadDispFv
void ccLoadDisp::fieldDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::serverDisp
================
*/
#ifdef NON_MATCHING // 0019bea0 serverDisp__10ccLoadDispFv
void ccLoadDisp::serverDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDispThDel
================
*/
void ccLoadDispThDel( void * )
{
    delete ld;
    ld = 0;
}

/*
================
ccLoadDispTh
================
*/
#ifdef NON_MATCHING // 0019c290 ccLoadDispTh__FPv
void ccLoadDispTh( void *data )
{
    int i;                                   // s1
    ccTscb *tsm;                             // s0
    // TODO
}
#endif

/*
================
ccLoadDispCheck
================
*/
int ccLoadDispCheck()
{
    if ( ld )
    {
        return ld->loadDispFlag;
    }
    return 0;
}


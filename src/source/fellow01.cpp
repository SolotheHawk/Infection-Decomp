// fellow01.cpp -- TODO: one-line purpose

#include "source/fellow01.h"
#include "system/thread.h"

static ccFellow01 *fw;

/*
================
ccThFellow01
================
*/
#ifdef NON_MATCHING // 0041eaf0 ccThFellow01__FPv (parameter types: the header's declaration is exact; the debug info drops const)
void ccThFellow01(void *data)
{
    int cmd;                                 // v0
    ccTscb *tsm;                             // s0
    // TODO
}
#endif

/*
================
ccFellow01Start
================
*/
ccSpcChar *ccFellow01Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow01( listNum );
    fTscb = ccStartThread( ccThFellow01, 50, 0x1000 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow01Delete
================
*/
#ifdef NON_MATCHING // 0041ec20 ccThFellow01Delete__FPv (parameter types: the header's declaration is exact; the debug info drops const)
void ccThFellow01Delete()
{
    int pf;                                  // s1
    int del;                                 // v0
    int num;                                 // s0
    // TODO
}
#endif

/*
================
ccFellow01::ccFellow01
================
*/
#ifdef NON_MATCHING // 0041ecc0 __ct__10ccFellow01Fi (parameter types: the header's declaration is exact; the debug info drops const)
ccFellow01::ccFellow01(int listNum)
{
    // TODO
}
#endif


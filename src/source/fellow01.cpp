// fellow01.cpp -- fellow 01: its creation, its thread and its removal

#include "source/fellow01.h"
#include "system/thread.h"

static ccFellow01 *fw;  // the fellow ccFellow01Start creates and ccThFellow01Delete deletes

/*
================
ccThFellow01
================
*/
#ifdef NON_MATCHING // 0041eaf0 ccThFellow01__FPv
void ccThFellow01( void *data )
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
    fTscb = ccStartThread( ccThFellow01, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow01Delete
================
*/
#ifdef NON_MATCHING // 0041ec20 ccThFellow01Delete__FPv
void ccThFellow01Delete( void * )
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
#ifdef NON_MATCHING // 0041ecc0 __ct__10ccFellow01Fi
ccFellow01::ccFellow01( int listNum )
{
    // TODO
}
#endif


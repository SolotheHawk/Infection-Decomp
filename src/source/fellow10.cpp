// fellow10.cpp -- fellow 10: its creation, its thread and its removal

#include "source/fellow10.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow10 *fw;  // the fellow ccFellow10Start creates and ccThFellow10Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cwm1nut0",
    "ANM_cwm1nut1",
    "ANM_cwm1nut2",
    "ANM_cwm1nut3",
    "ANM_cwm1nut4",
    "ANM_cwm1run0",
    "ANM_cwm1wal0",
    "ANM_cwm1dmg0",
    "ANM_cwm1dmg1",
    "ANM_cwm1dwn0",
    "ANM_cwm1dwn0",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1atc0",
    "ANM_cwm1atc1",
    "ANM_cwm1mag0",
    "ANM_cwm1mag1",
    "ANM_cwm1ski2",
    "ANM_cwm1ski3",
    "ANM_cwm1ski4",
};

/*
================
ccThFellow10
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 004200e0 ccThFellow10__FPv
void ccThFellow10( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_10";
    tsm->func = ccThFellow10Delete;
    tsm->tmng = 0;
    fw->tptr = tsm;
    while ( 1 )
    {
        tsm->Breath( 1 );
        if ( fw->exitFlag )
        {
            break;
        }
        fw->Main();
    }
    expulsionSpc( fw->SpcListNum );
    ccDeleteThread( tsm );
}
#endif

/*
================
ccFellow10Start
================
*/
ccSpcChar *ccFellow10Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow10( listNum );
    fTscb = ccStartThread( ccThFellow10, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow10Delete
================
*/
void ccThFellow10Delete( void * )
{
    int num;
    int del;    // recorded by the debug info, never used
    int pf;

    num = fw->SpcListNum;
    pf = fw->partyFlag;
    delete fw;
    fw = 0;
    if ( pf != 1 )
    {
        ccSpcManager.DelSpc( num );
    }
}

/*
================
ccFellow10::ccFellow10
================
*/
ccFellow10::ccFellow10( int listNum )
{
    SetBaseParam( ccGetCharParam( 10 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

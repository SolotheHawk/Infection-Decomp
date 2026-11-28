// fellow05.cpp -- fellow 05: its creation, its thread and its removal

#include "source/fellow05.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow05 *fw;  // the fellow ccFellow05Start creates and ccThFellow05Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cla1nut0",
    "ANM_cla1nut1",
    "ANM_cla1nut2",
    "ANM_cla1nut3",
    "ANM_cla1nut4",
    "ANM_cla1run0",
    "ANM_cla1wal0",
    "ANM_cla1dmg0",
    "ANM_cla1dmg1",
    "ANM_cla1dwn0",
    "ANM_cla1dwn0",
    "ANM_cla1nut2",
    "ANM_cla1nut2",
    "ANM_cla1nut2",
    "ANM_cla1nut2",
    "ANM_cla1atc0",
    "ANM_cla1atc1",
    "ANM_cla1mag0",
    "ANM_cla1mag1",
    "ANM_cla1ski2",
    "ANM_cla1ski3",
    "ANM_cla1ski4",
};

/*
================
ccThFellow05
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 0041f4b0 ccThFellow05__FPv
void ccThFellow05( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_05";
    tsm->func = ccThFellow05Delete;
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
ccFellow05Start
================
*/
ccSpcChar *ccFellow05Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow05( listNum );
    fTscb = ccStartThread( ccThFellow05, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow05Delete
================
*/
void ccThFellow05Delete( void * )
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
ccFellow05::ccFellow05
================
*/
ccFellow05::ccFellow05( int listNum )
{
    SetBaseParam( ccGetCharParam( 5 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

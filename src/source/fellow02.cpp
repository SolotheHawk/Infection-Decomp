// fellow02.cpp -- fellow 02: its creation, its thread and its removal

#include "source/fellow02.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow02 *fw;  // the fellow ccFellow02Start creates and ccThFellow02Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cbu4nut0",
    "ANM_cbu4nut1",
    "ANM_cbu4nut2",
    "ANM_cbu4nut3",
    "ANM_cbu4nut4",
    "ANM_cbu4run0",
    "ANM_cbu4wal0",
    "ANM_cbu4dmg0",
    "ANM_cbu4dmg1",
    "ANM_cbu4dwn0",
    "ANM_cbu4dwn0",
    "ANM_cbu4nut2",
    "ANM_cbu4nut2",
    "ANM_cbu4nut2",
    "ANM_cbu4nut2",
    "ANM_cbu4atc0",
    "ANM_cbu4atc1",
    "ANM_cbu4mag0",
    "ANM_cbu4mag1",
    "ANM_cbu4ski2",
    "ANM_cbu4ski3",
    "ANM_cbu4ski4",
};

/*
================
ccThFellow02
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 0041ed60 ccThFellow02__FPv
void ccThFellow02( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_02";
    tsm->func = ccThFellow02Delete;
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
ccFellow02Start
================
*/
ccSpcChar *ccFellow02Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow02( listNum );
    fTscb = ccStartThread( ccThFellow02, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow02Delete
================
*/
void ccThFellow02Delete( void * )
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
ccFellow02::ccFellow02
================
*/
ccFellow02::ccFellow02( int listNum )
{
    SetBaseParam( ccGetCharParam( 2 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

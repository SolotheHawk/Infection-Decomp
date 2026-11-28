// fellow12.cpp -- fellow 12: its creation, its thread and its removal

#include "source/fellow12.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow12 *fw;  // the fellow ccFellow12Start creates and ccThFellow12Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cbu5nut0",
    "ANM_cbu5nut1",
    "ANM_cbu5nut2",
    "ANM_cbu5nut3",
    "ANM_cbu5nut4",
    "ANM_cbu5run0",
    "ANM_cbu5wal0",
    "ANM_cbu5dmg0",
    "ANM_cbu5dmg1",
    "ANM_cbu5dwn0",
    "ANM_cbu5dwn0",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5atc0",
    "ANM_cbu5atc1",
    "ANM_cbu5mag0",
    "ANM_cbu5mag1",
    "ANM_cbu5ski2",
    "ANM_cbu5ski3",
    "ANM_cbu5ski4",
};

/*
================
ccThFellow12
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 004205c0 ccThFellow12__FPv
void ccThFellow12( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_12";
    tsm->func = ccThFellow12Delete;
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
ccFellow12Start
================
*/
ccSpcChar *ccFellow12Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow12( listNum );
    fTscb = ccStartThread( ccThFellow12, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow12Delete
================
*/
void ccThFellow12Delete( void * )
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
ccFellow12::ccFellow12
================
*/
ccFellow12::ccFellow12( int listNum )
{
    SetBaseParam( ccGetCharParam( 12 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

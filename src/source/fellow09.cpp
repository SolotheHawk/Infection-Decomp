// fellow09.cpp -- fellow 09: its creation, its thread and its removal

#include "source/fellow09.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow09 *fw;  // the fellow ccFellow09Start creates and ccThFellow09Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cwm3nut0",
    "ANM_cwm3nut1",
    "ANM_cwm3nut2",
    "ANM_cwm3nut3",
    "ANM_cwm3nut4",
    "ANM_cwm3run0",
    "ANM_cwm3wal0",
    "ANM_cwm3dmg0",
    "ANM_cwm3dmg1",
    "ANM_cwm3dwn0",
    "ANM_cwm3dwn0",
    "ANM_cwm3nut2",
    "ANM_cwm3nut2",
    "ANM_cwm3nut2",
    "ANM_cwm3nut2",
    "ANM_cwm3atc0",
    "ANM_cwm3atc1",
    "ANM_cwm3mag0",
    "ANM_cwm3mag1",
    "ANM_cwm3mag2",
    "ANM_cwm3mag3",
    "ANM_cwm3mag3",
};

/*
================
ccThFellow09
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 0041fe70 ccThFellow09__FPv
void ccThFellow09( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_09";
    tsm->func = ccThFellow09Delete;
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
ccFellow09Start
================
*/
ccSpcChar *ccFellow09Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow09( listNum );
    fTscb = ccStartThread( ccThFellow09, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow09Delete
================
*/
void ccThFellow09Delete( void * )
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
ccFellow09::ccFellow09
================
*/
ccFellow09::ccFellow09( int listNum )
{
    SetBaseParam( ccGetCharParam( 9 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

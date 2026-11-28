// fellow07.cpp -- fellow 07: its creation, its thread and its removal

#include "source/fellow07.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow07 *fw;  // the fellow ccFellow07Start creates and ccThFellow07Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_ctu3nut0",
    "ANM_ctu3nut1",
    "ANM_ctu3nut2",
    "ANM_ctu3nut3",
    "ANM_ctu3nut4",
    "ANM_ctu3run0",
    "ANM_ctu3wal0",
    "ANM_ctu3dmg0",
    "ANM_ctu3dmg1",
    "ANM_ctu3dwn0",
    "ANM_ctu3dwn0",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3atc0",
    "ANM_ctu3atc1",
    "ANM_ctu3mag0",
    "ANM_ctu3mag1",
    "ANM_ctu3ski2",
    "ANM_ctu3ski3",
    "ANM_ctu3ski4",
};

/*
================
ccThFellow07
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 0041f990 ccThFellow07__FPv
void ccThFellow07( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_07";
    tsm->func = ccThFellow07Delete;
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
ccFellow07Start
================
*/
ccSpcChar *ccFellow07Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow07( listNum );
    fTscb = ccStartThread( ccThFellow07, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow07Delete
================
*/
void ccThFellow07Delete( void * )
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
ccFellow07::ccFellow07
================
*/
ccFellow07::ccFellow07( int listNum )
{
    SetBaseParam( ccGetCharParam( 7 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

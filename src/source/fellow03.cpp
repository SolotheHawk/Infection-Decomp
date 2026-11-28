// fellow03.cpp -- fellow 03: its creation, its thread and its removal

#include "source/fellow03.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow03 *fw;  // the fellow ccFellow03Start creates and ccThFellow03Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cbu2nut0",
    "ANM_cbu2nut1",
    "ANM_cbu2nut2",
    "ANM_cbu2nut3",
    "ANM_cbu2nut4",
    "ANM_cbu2run0",
    "ANM_cbu2wal0",
    "ANM_cbu2dmg0",
    "ANM_cbu2dmg1",
    "ANM_cbu2dwn0",
    "ANM_cbu2dwn0",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2atc0",
    "ANM_cbu2atc1",
    "ANM_cbu2mag0",
    "ANM_cbu2mag1",
    "ANM_cbu2ski2",
    "ANM_cbu2ski3",
    "ANM_cbu2ski4",
};

/*
================
ccThFellow03
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 0041efd0 ccThFellow03__FPv
void ccThFellow03( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_03";
    tsm->func = ccThFellow03Delete;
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
ccFellow03Start
================
*/
ccSpcChar *ccFellow03Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow03( listNum );
    fTscb = ccStartThread( ccThFellow03, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow03Delete
================
*/
void ccThFellow03Delete( void * )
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
ccFellow03::ccFellow03
================
*/
ccFellow03::ccFellow03( int listNum )
{
    SetBaseParam( ccGetCharParam( 3 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

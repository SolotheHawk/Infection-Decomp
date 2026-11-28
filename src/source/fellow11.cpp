// fellow11.cpp -- fellow 11: its creation, its thread and its removal

#include "source/fellow11.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow11 *fw;  // the fellow ccFellow11Start creates and ccThFellow11Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_ctu2nut0",
    "ANM_ctu2nut1",
    "ANM_ctu2nut2",
    "ANM_ctu2nut3",
    "ANM_ctu2nut4",
    "ANM_ctu2run0",
    "ANM_ctu2wal0",
    "ANM_ctu2dmg0",
    "ANM_ctu2dmg1",
    "ANM_ctu2dwn0",
    "ANM_ctu2dwn0",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2atc0",
    "ANM_ctu2atc1",
    "ANM_ctu2mag0",
    "ANM_ctu2mag1",
    "ANM_ctu2ski2",
    "ANM_ctu2ski3",
    "ANM_ctu2ski4",
};

/*
================
ccThFellow11
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 00420350 ccThFellow11__FPv
void ccThFellow11( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_11";
    tsm->func = ccThFellow11Delete;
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
ccFellow11Start
================
*/
ccSpcChar *ccFellow11Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow11( listNum );
    fTscb = ccStartThread( ccThFellow11, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow11Delete
================
*/
void ccThFellow11Delete( void * )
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
ccFellow11::ccFellow11
================
*/
ccFellow11::ccFellow11( int listNum )
{
    SetBaseParam( ccGetCharParam( 11 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

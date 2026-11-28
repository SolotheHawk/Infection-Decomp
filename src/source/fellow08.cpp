// fellow08.cpp -- fellow 08: its creation, its thread and its removal

#include "source/fellow08.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow08 *fw;  // the fellow ccFellow08Start creates and ccThFellow08Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cha1nut0",
    "ANM_cha1nut1",
    "ANM_cha1nut2",
    "ANM_cha1nut3",
    "ANM_cha1nut4",
    "ANM_cha1run0",
    "ANM_cha1wal0",
    "ANM_cha1dmg0",
    "ANM_cha1dmg1",
    "ANM_cha1dwn0",
    "ANM_cha1dwn0",
    "ANM_cha1nut2",
    "ANM_cha1nut2",
    "ANM_cha1nut2",
    "ANM_cha1nut2",
    "ANM_cha1atc0",
    "ANM_cha1atc1",
    "ANM_cha1mag0",
    "ANM_cha1mag1",
    "ANM_cha1ski2",
    "ANM_cha1ski3",
    "ANM_cha1ski4",
};

/*
================
ccThFellow08
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 0041fc00 ccThFellow08__FPv
void ccThFellow08( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_08";
    tsm->func = ccThFellow08Delete;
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
ccFellow08Start
================
*/
ccSpcChar *ccFellow08Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow08( listNum );
    fTscb = ccStartThread( ccThFellow08, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow08Delete
================
*/
void ccThFellow08Delete( void * )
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
ccFellow08::ccFellow08
================
*/
ccFellow08::ccFellow08( int listNum )
{
    SetBaseParam( ccGetCharParam( 8 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

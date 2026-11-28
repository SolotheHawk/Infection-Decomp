// fellow15.cpp -- fellow 15: its creation, its thread and its removal

#include "source/fellow15.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow15 *fw;  // the fellow ccFellow15Start creates and ccThFellow15Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_chb1nut0",
    "ANM_chb1nut1",
    "ANM_chb1nut2",
    "ANM_chb1nut3",
    "ANM_chb1nut4",
    "ANM_chb1run0",
    "ANM_chb1wal0",
    "ANM_chb1dmg0",
    "ANM_chb1dmg1",
    "ANM_chb1dwn0",
    "ANM_chb1dwn0",
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1atc0",
    "ANM_chb1atc1",
    "ANM_chb1mag0",
    "ANM_chb1mag1",
    "ANM_chb1ski2",
    "ANM_chb1ski3",
    "ANM_chb1ski4",
};

/*
================
ccThFellow15
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 00420d10 ccThFellow15__FPv
void ccThFellow15( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_15";
    tsm->func = ccThFellow15Delete;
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
ccFellow15Start
================
*/
ccSpcChar *ccFellow15Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow15( listNum );
    fTscb = ccStartThread( ccThFellow15, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow15Delete
================
*/
void ccThFellow15Delete( void * )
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
ccFellow15::ccFellow15
================
*/
ccFellow15::ccFellow15( int listNum )
{
    SetBaseParam( ccGetCharParam( 15 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
    consecutiveCnt = 100;
}

// fellow14.cpp -- fellow 14: its creation, its thread and its removal

#include "source/fellow14.h"
#include "system/thread.h"

// TODO(header): belongs in source/spc.h, beside class ccSPC (spc.cpp defines it)
extern ccSPC ccSpcManager;

static ccFellow14 *fw;  // the fellow ccFellow14Start creates and ccThFellow14Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cha2nut0",
    "ANM_cha2nut1",
    "ANM_cha2nut2",
    "ANM_cha2nut3",
    "ANM_cha2nut4",
    "ANM_cha2run0",
    "ANM_cha2wal0",
    "ANM_cha2dmg0",
    "ANM_cha2dmg1",
    "ANM_cha2dwn0",
    "ANM_cha2dwn0",
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2atc0",
    "ANM_cha2atc1",
    "ANM_cha2mag0",
    "ANM_cha2mag1",
    "ANM_cha2ski2",
    "ANM_cha2ski3",
    "ANM_cha2ski4",
};

/*
================
ccThFellow14
================
*/
// matches with the unit compiled -O2,p -str readonly (not yet in config/flags.tsv and the Makefile)
#ifdef NON_MATCHING // 00420aa0 ccThFellow14__FPv
void ccThFellow14( void *data )
{
    int cmd;    // recorded by the debug info, never used
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC_14";
    tsm->func = ccThFellow14Delete;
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
ccFellow14Start
================
*/
ccSpcChar *ccFellow14Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow14( listNum );
    fTscb = ccStartThread( ccThFellow14, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow14Delete
================
*/
void ccThFellow14Delete( void * )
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
ccFellow14::ccFellow14
================
*/
ccFellow14::ccFellow14( int listNum )
{
    SetBaseParam( ccGetCharParam( 14 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

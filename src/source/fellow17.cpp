// fellow17.cpp -- fellow 17: its creation, its thread and its removal

#include "source/fellow17.h"
#include "system/thread.h"

static ccFellow17 *fw;  // the fellow ccFellow17Start creates and ccThFellow17Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cwm2nut0",
    "ANM_cwm2nut1",
    "ANM_cwm2nut2",
    "ANM_cwm2nut3",
    "ANM_cwm2nut4",
    "ANM_cwm2run0",
    "ANM_cwm2wal0",
    "ANM_cwm2dmg0",
    "ANM_cwm2dmg1",
    "ANM_cwm2dwn0",
    "ANM_cwm2dwn0",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2atc0",
    "ANM_cwm2atc1",
    "ANM_cwm2mag0",
    "ANM_cwm2mag1",
    "ANM_cwm2mag2",
    "ANM_cwm2mag3",
    "ANM_cwm2mag3",
};

/*
================
ccThFellow17
================
*/
void ccThFellow17( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_17" );
    tsm->func = ccThFellow17Delete;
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

/*
================
ccFellow17Start
================
*/
ccSpcChar *ccFellow17Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow17( listNum );
    fTscb = ccStartThread( ccThFellow17, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow17Delete
================
*/
void ccThFellow17Delete( void * )
{
    int num;
    int del;
    int pf;

    num = fw->SpcListNum;
    pf = fw->partyFlag;
    del = 1;    // inferred from the compare: retail records del, the bytes only show it compared against pf
    delete fw;
    fw = 0;
    if ( pf != del )
    {
        ccSpcManager.DelSpc( num );
    }
}

/*
================
ccFellow17::ccFellow17
================
*/
ccFellow17::ccFellow17( int listNum )
{
    SetBaseParam( ccGetCharParam( 17 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

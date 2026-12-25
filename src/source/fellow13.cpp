// fellow13.cpp -- fellow 13: its creation, its thread and its removal

#include "source/fellow13.h"
#include "system/thread.h"

static ccFellow13 *fw;  // the fellow ccFellow13Start creates and ccThFellow13Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cla2nut0",
    "ANM_cla2nut1",
    "ANM_cla2nut2",
    "ANM_cla2nut3",
    "ANM_cla2nut4",
    "ANM_cla2run0",
    "ANM_cla2wal0",
    "ANM_cla2dmg0",
    "ANM_cla2dmg1",
    "ANM_cla2dwn0",
    "ANM_cla2dwn0",
    "ANM_cla2nut2",
    "ANM_cla2nut2",
    "ANM_cla2nut2",
    "ANM_cla2nut2",
    "ANM_cla2atc0",
    "ANM_cla2atc1",
    "ANM_cla2mag0",
    "ANM_cla2mag1",
    "ANM_cla2ski2",
    "ANM_cla2ski3",
    "ANM_cla2ski4",
};

/*
================
ccThFellow13
================
*/
void ccThFellow13( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_13" );
    tsm->func = ccThFellow13Delete;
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
ccFellow13Start
================
*/
ccSpcChar *ccFellow13Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow13( listNum );
    fTscb = ccStartThread( ccThFellow13, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow13Delete
================
*/
void ccThFellow13Delete( void * )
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
ccFellow13::ccFellow13
================
*/
ccFellow13::ccFellow13( int listNum )
{
    SetBaseParam( ccGetCharParam( 13 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

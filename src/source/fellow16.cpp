// fellow16.cpp -- fellow 16: its creation, its thread and its removal

#include "source/fellow16.h"
#include "system/thread.h"

static ccFellow16 *fw;  // the fellow ccFellow16Start creates and ccThFellow16Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cwm4nut0",
    "ANM_cwm4nut1",
    "ANM_cwm4nut2",
    "ANM_cwm4nut3",
    "ANM_cwm4nut4",
    "ANM_cwm4run0",
    "ANM_cwm4wal0",
    "ANM_cwm4dmg0",
    "ANM_cwm4dmg1",
    "ANM_cwm4dwn0",
    "ANM_cwm4dwn0",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4atc0",
    "ANM_cwm4atc1",
    "ANM_cwm4mag0",
    "ANM_cwm4mag1",
    "ANM_cwm4mag2",
    "ANM_cwm4mag3",
    "ANM_cwm4mag3",
};

/*
================
ccThFellow16
================
*/
void ccThFellow16( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_16" );
    tsm->func = ccThFellow16Delete;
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
ccFellow16Start
================
*/
ccSpcChar *ccFellow16Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow16( listNum );
    fTscb = ccStartThread( ccThFellow16, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow16Delete
================
*/
void ccThFellow16Delete( void * )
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
ccFellow16::ccFellow16
================
*/
ccFellow16::ccFellow16( int listNum )
{
    SetBaseParam( ccGetCharParam( 16 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

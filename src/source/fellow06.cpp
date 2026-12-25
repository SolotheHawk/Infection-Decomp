// fellow06.cpp -- fellow 06: its creation, its thread and its removal

#include "source/fellow06.h"
#include "system/thread.h"

static ccFellow06 *fw;  // the fellow ccFellow06Start creates and ccThFellow06Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cbu1nut0",
    "ANM_cbu1nut1",
    "ANM_cbu1nut2",
    "ANM_cbu1nut3",
    "ANM_cbu1nut4",
    "ANM_cbu1run0",
    "ANM_cbu1wal0",
    "ANM_cbu1dmg0",
    "ANM_cbu1dmg1",
    "ANM_cbu1dwn0",
    "ANM_cbu1dwn0",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1atc0",
    "ANM_cbu1atc1",
    "ANM_cbu1mag0",
    "ANM_cbu1mag1",
    "ANM_cbu1ski2",
    "ANM_cbu1ski3",
    "ANM_cbu1ski4",
};

/*
================
ccThFellow06
================
*/
void ccThFellow06( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_06" );
    tsm->func = ccThFellow06Delete;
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
ccFellow06Start
================
*/
ccSpcChar *ccFellow06Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow06( listNum );
    fTscb = ccStartThread( ccThFellow06, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow06Delete
================
*/
void ccThFellow06Delete( void * )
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
ccFellow06::ccFellow06
================
*/
ccFellow06::ccFellow06( int listNum )
{
    SetBaseParam( ccGetCharParam( 6 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

// fellow01.cpp -- fellow 01: its creation, its thread and its removal

#include "source/fellow01.h"
#include "system/thread.h"

static ccFellow01 *fw;  // the fellow ccFellow01Start creates and ccThFellow01Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cbu3nut0",
    "ANM_cbu3nut1",
    "ANM_cbu3nut2",
    "ANM_cbu3nut3",
    "ANM_cbu3nut4",
    "ANM_cbu3run0",
    "ANM_cbu3wal0",
    "ANM_cbu3dmg0",
    "ANM_cbu3dmg1",
    "ANM_cbu3dwn0",
    "ANM_cbu3dwn0",
    "ANM_cbu3nut2",
    "ANM_cbu3nut2",
    "ANM_cbu3nut2",
    "ANM_cbu3nut2",
    "ANM_cbu3atc0",
    "ANM_cbu3atc1",
    "ANM_cbu3mag0",
    "ANM_cbu3mag1",
    "ANM_cbu3ski2",
    "ANM_cbu3ski3",
    "ANM_cbu3ski4",
};

/*
================
ccThFellow01
================
*/
void ccThFellow01( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_01" );
    tsm->func = ccThFellow01Delete;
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
ccFellow01Start
================
*/
ccSpcChar *ccFellow01Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow01( listNum );
    fTscb = ccStartThread( ccThFellow01, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow01Delete
================
*/
void ccThFellow01Delete( void * )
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
ccFellow01::ccFellow01
================
*/
ccFellow01::ccFellow01( int listNum )
{
    SetBaseParam( ccGetCharParam( 1 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

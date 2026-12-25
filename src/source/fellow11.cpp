// fellow11.cpp -- fellow 11: its creation, its thread and its removal

#include "source/fellow11.h"
#include "system/thread.h"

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
void ccThFellow11( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_11" );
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
ccFellow11::ccFellow11
================
*/
ccFellow11::ccFellow11( int listNum )
{
    SetBaseParam( ccGetCharParam( 11 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

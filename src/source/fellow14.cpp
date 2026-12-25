// fellow14.cpp -- fellow 14: its creation, its thread and its removal

#include "source/fellow14.h"
#include "system/thread.h"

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
void ccThFellow14( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_14" );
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
ccFellow14::ccFellow14
================
*/
ccFellow14::ccFellow14( int listNum )
{
    SetBaseParam( ccGetCharParam( 14 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

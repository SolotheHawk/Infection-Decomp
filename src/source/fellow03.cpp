// fellow03.cpp -- fellow 03: its creation, its thread and its removal

#include "source/fellow03.h"
#include "system/thread.h"

static ccFellow03 *fw;  // the fellow ccFellow03Start creates and ccThFellow03Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cbu2nut0",
    "ANM_cbu2nut1",
    "ANM_cbu2nut2",
    "ANM_cbu2nut3",
    "ANM_cbu2nut4",
    "ANM_cbu2run0",
    "ANM_cbu2wal0",
    "ANM_cbu2dmg0",
    "ANM_cbu2dmg1",
    "ANM_cbu2dwn0",
    "ANM_cbu2dwn0",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2atc0",
    "ANM_cbu2atc1",
    "ANM_cbu2mag0",
    "ANM_cbu2mag1",
    "ANM_cbu2ski2",
    "ANM_cbu2ski3",
    "ANM_cbu2ski4",
};

/*
================
ccThFellow03
================
*/
void ccThFellow03( void *data )
{
    int cmd;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_03" );
    tsm->func = ccThFellow03Delete;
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
ccFellow03Start
================
*/
ccSpcChar *ccFellow03Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow03( listNum );
    fTscb = ccStartThread( ccThFellow03, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow03Delete
================
*/
void ccThFellow03Delete( void * )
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
ccFellow03::ccFellow03
================
*/
ccFellow03::ccFellow03( int listNum )
{
    SetBaseParam( ccGetCharParam( 3 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}

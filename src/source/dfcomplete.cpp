// dfcomplete.cpp -- TODO: one-line purpose

#include "source/dfcomplete.h"
#include "system/sprite.h"
#include "system/thread.h"

/*
================
ccThDfCompDelete
================
*/
static void ccThDfCompDelete( void *data )
{
    ccDfComp *deldata;

    deldata = (ccDfComp *)data;
    if ( deldata )
    {
        deldata->Delete();
        delete deldata;
    }
}

/*
================
ccThDfComp
================
*/
void ccThDfComp( ccTscb *tscb )
{
    ccDfComp *dfcomp;
    int flg;

    flg = 1;
    tscb->name = "DF_COMP";
    dfcomp = new ccDfComp;
    tscb->func = ccThDfCompDelete;
    tscb->tmng = dfcomp;
    while ( flg )
    {
        tscb->Breath( 1 );
        flg = dfcomp->Main();
    }
    ccDeleteThread( tscb );
}

/*
================
ccDfComp::Main
================
*/
#ifdef NON_MATCHING // 00400980 Main__8ccDfCompFv
int ccDfComp::Main()
{
    int i;                                   // a0
    float xo;                                // $f20
    float xs;                                // sp+48
    int cou1;                                // v0
    int cou0;                                // v0
    int EndCou;                              // v0
    // TODO
}
#endif

/*
================
ccDfComp::Clear
================
*/
void ccDfComp::Clear()
{
    m_n0 = 0;
    m_n1 = 0;
    m_n2 = 0;
    m_Y = 0.0f;
    m_X = 0.0f;
    m_dfInfo = 0;
    m_scale = 0.0f;
    m_Mode = 0;
    m_Sy = 0;
    Init();
}

/*
================
ccDfComp::Init
================
*/
#ifdef NON_MATCHING // 00400da0 Init__8ccDfCompFv
void ccDfComp::Init()
{
    ccLayer *m_layer;                        // v0
    // TODO
}
#endif

/*
================
ccDfComp::Delete
================
*/
void ccDfComp::Delete()
{
    delete m_dfInfo;
}


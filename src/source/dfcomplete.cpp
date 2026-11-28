// dfcomplete.cpp -- TODO: one-line purpose

#include "source/dfcomplete.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/camera.h"
#include "source/world_man.h"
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
// Byte-exact, parked: ccMenu has no declaration in menu.h yet, and retail reads game->area with a
// full lw, which a direct member read narrows to lh; an inline ccGame accessor explains it. Both
// below are stand-ins: the accessor (invented name) belongs in mother.h as ccGame::GetArea.
extern ccMenuCtrl *ccMenu;  // menu.cpp

inline int GetAreaX( ccGame *g )
{
    return g->area;
}

void ccDfComp::Init()
{
    ccLayer *m_layer;   // shadows the member, which Init never sets

    m_n2 = 90;
    m_n0 = m_n2;
    m_layer = ccMenu->menuLayer;
    m_scale = 2.0f;
    m_Mode = GetAreaX( game );
    m_dfInfo = new ccSprite;
    m_dfInfo->SetPrim( 20, 0 );
    m_dfInfo->SetTex( "xwindow", "TEX_xwindo01", 1 );
    m_dfInfo->layer = m_layer;
    switch ( m_Mode )
    {
    case 1:
        m_Sy = 33;
        m_Sx = 0;
        break;
    case 2:
        m_Sy = 0;
        m_Sx = 5;
        if ( worldman->GetFieldType() == 4 && game->dungeon == 0 )
        {
            m_Sy = 33;
            m_Sx = 0;
        }
        break;
    }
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


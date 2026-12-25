// dfcomplete.cpp -- ccDfComp: the DF_COMP thread, which slides a two-part xwindow banner in and out

#include "source/dfcomplete.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/camera.h"
#include "source/world_man.h"
#include "system/sprite.h"
#include "system/system.h"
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
    tscb->SetName( "DF_COMP" );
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
int ccDfComp::Main()
{
    int i;
    float xo;
    float xs;
    int cou1;
    int cou0;
    int EndCou;

    EndCou = m_n2 - 15;
    if ( m_n0 > 5 )
    {
        if ( m_n0 > EndCou )
        {
            cou0 = m_n2 - m_n0;
            m_n1 = cou0 * 96 / 15;
        }
        else if ( m_n0 > 15 )
        {
            m_n1 = 96;
        }
        else
        {
            cou1 = m_n0 - 5;
            m_n1 = cou1 * 96 / 10;
        }
        xo = xs = 0.0f;
        if ( m_n0 > EndCou )
        {
            xs = 0.5f;
            for ( i = 0; i < m_n0 - EndCou; i++ )
            {
                xs += xs / 2.75f;
                xo += xs;
            }
        }
        SetSpriteColor( m_dfInfo, 6 );
        m_dfInfo->SetAlpha( m_n1 );
        if ( m_n0 < 15 )
        {
            m_scale += 0.06f;
            m_Y += 0.5f;
        }
        m_dfInfo->SetSize( 128, 16 );
        m_dfInfo->SetUV( 0, m_Sy );
        m_dfInfo->SetCenter( -64.0f, -9.0f );
        m_dfInfo->Scale( m_scale, m_scale );
        m_dfInfo->SetPos( 252.0f - xo + m_Sx, 110.0f - m_Y );
        m_dfInfo->MakePacket( 0, 1 );
        m_dfInfo->SetUV( 0, m_Sy + 16 );
        m_dfInfo->SetSize( 128, 15 );
        m_dfInfo->SetCenter( -64.0f, -9.0f );
        m_dfInfo->Scale( m_scale, m_scale );
        m_dfInfo->SetPos( 260.0f + xo, 147.0f + m_Y );
        m_dfInfo->MakePacket( 0, 1 );
    }
    else if ( m_n0 == 0 )
    {
        m_n0 = m_n2;
        m_scale = 2.0f;
        m_Y = 0.0f;
        return 0;
    }
    m_n0--;
    m_dfInfo->SendPacket();
    return 1;
}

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
void ccDfComp::Init()
{
    ccLayer *m_layer;   // shadows the member, which Init never sets

    m_n2 = 90;
    m_n0 = m_n2;
    m_layer = ccMenu->menuLayer;
    m_scale = 2.0f;
    m_Mode = game->GetArea();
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

/*
================
ccDfComp::Delete
================
*/
void ccDfComp::Delete()
{
    delete m_dfInfo;
}


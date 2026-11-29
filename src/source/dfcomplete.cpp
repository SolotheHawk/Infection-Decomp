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
#ifdef NON_MATCHING // 00400980 Main__8ccDfCompFv MATCH-PENDING: byte-exact with stand-in helpers (invented names) for ccSprite inlines that belong in sprite.h
// Retail expands ccSprite inline helpers. The colour one takes a ccSpriteColorTable index and passes the
// entry on to a helper taking the colour value (one helper reading the entry itself loads the sprite
// and the colour into each other's registers).

inline void SetRGBX( ccSprite *sp, unsigned long col )
{
    sp->color[0][0] = ( col & 0xff ) | ( ( col & 0xff00 ) << 24 );
    sp->color[0][1] = ( sp->color[0][1] & 0xffffffff00000000 ) | ( ( col & 0xff0000 ) >> 16 );
}

inline void SetColorX( ccSprite *sp, int idx )
{
    SetRGBX( sp, ccSpriteColorTable[idx] );
}

inline void SetAlphaX( ccSprite *sp, int a )
{
    sp->color[0][1] = ( sp->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
}

inline void SetSizeX( ccSprite *sp, int w, int h )
{
    sp->sx = w;
    sp->su = w;
    sp->sy = h;
    sp->sv = h;
}

inline void SetUVX( ccSprite *sp, int u, int v )
{
    sp->wu = u;
    sp->wv = v * 16;
    sp->wi = 1;
}

inline void SetCenterX( ccSprite *sp, float x, float y )
{
    sp->cx = x;
    sp->cy = y;
}

inline void ScaleX( ccSprite *sp, float s )
{
    sp->sx *= s;
    sp->sy *= s;
    sp->cx *= s;
    sp->cy *= s;
}

inline void SetPosX( ccSprite *sp, float x, float y )
{
    sp->dx = x;
    sp->dy = y;
}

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
        SetColorX( m_dfInfo, 6 );
        SetAlphaX( m_dfInfo, m_n1 );
        if ( m_n0 < 15 )
        {
            m_scale += 0.06f;
            m_Y += 0.5f;
        }
        SetSizeX( m_dfInfo, 128, 16 );
        SetUVX( m_dfInfo, 0, m_Sy );
        SetCenterX( m_dfInfo, -64.0f, -9.0f );
        ScaleX( m_dfInfo, m_scale );
        SetPosX( m_dfInfo, 252.0f - xo + m_Sx, 110.0f - m_Y );
        m_dfInfo->MakePacket( 0, 1 );
        SetUVX( m_dfInfo, 0, m_Sy + 16 );
        SetSizeX( m_dfInfo, 128, 15 );
        SetCenterX( m_dfInfo, -64.0f, -9.0f );
        ScaleX( m_dfInfo, m_scale );
        SetPosX( m_dfInfo, 260.0f + xo, 147.0f + m_Y );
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
#ifdef NON_MATCHING // 00400da0 Init__8ccDfCompFv MATCH-PENDING: exact through a stand-in area accessor
// Byte-exact, parked: ccMenu has no declaration in menu.h yet, and retail reads game->area with a
// full lw, which a direct member read narrows to lh; an inline ccGame accessor explains it. Both
// below are stand-ins: the accessor (invented name) belongs in mother.h as ccGame::GetArea.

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


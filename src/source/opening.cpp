// opening.cpp -- the title screen: logos, opening stream, the start menu and its windows

#include "source/opening.h"
#include "system/thread.h"
#include "source/DataControl.h"
#include "source/evmng.h"
#include "source/mcard.h"
#include "source/mother.h"
#include "source/mpeg.h"
#include "source/namemsg.h"
#include "source/savedata.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "source/calc.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/sysview.h"
#include "sdk/libpad.h"

/*
================
ccOpening_Control::Main
================
*/
int ccOpening_Control::Main()
{
    switch ( m_MainAct )
    {
    case 2:
        SetNeutral();
        break;

    case 3:
        PlayNeutral();
        break;

    case 4:
        SetNewGame();
        break;

    case 5:
        PlayNewGame();
        break;

    case 6:
        SetDataLoad();
        break;

    case 7:
        PlayDataLoad();
        break;

    case 10:
        SetNextData( 0 );
        break;

    case 11:
        PlayNextData();
        break;

    case 8:
        SetOption( 0 );
        break;

    case 9:
        PlayOption();
        break;

    case 12:
        SetParodyGame();
        break;

    case 13:
        PlayParodyGame();
        break;

    case 15:
        m_Nut_CurNo = 1;
        SetNeutral();
        return m_StartMode;
    }
    if ( !( m_Mask & 1 ) )
    {
        AllAnimate();
    }
    if ( !( m_Mask & 2 ) )
    {
        AllTransparency();
    }
    AllDraw();
    MOVEcount();
    m_Mask = 0;
    return 0;
}

/*
================
ccOpening_Control::LogoMain
================
*/
int ccOpening_Control::LogoMain()
{
    int br;
    static char openingFile[12] = "opening.pss";

    switch ( m_LogoAct )
    {
    case 0:
        if ( !ccDecodeMpeg( "logo_b.pss", 0 ) )
        {
            m_LogoAct = 1;
        }
        else
        {
            m_LogoAct = 4;
        }
        break;

    case 1:
        if ( !ccDecodeMpeg( "logo_c.pss", 0 ) )
        {
            m_LogoAct = 2;
        }
        else
        {
            m_LogoAct = 4;
        }
        break;

    case 2:
        if ( !ccDecodeMpeg( "logo_h.pss", 0 ) )
        {
            m_LogoAct = 3;
        }
        else
        {
            m_LogoAct = 4;
        }
        break;

    case 3:
        if ( !ccDecodeMpeg( openingFile, 1 ) )
        {
            m_LogoAct = 4;
        }
        else
        {
            m_LogoAct = 4;
        }
        break;

    case 4:
        ccSetMainVol( saveData->mainVol );
        ccSqPlay( 0 );
        m_LogoAct = 0;
        return 1;
    }
    if ( m_LogoAct == 4 )
    {
        for ( br = 0; br < 60; br++ )
        {
            ccBreathThread( 1 );
        }
    }
    return 0;
}

/*
================
ccOpening_Control::MOVEcount
================
*/
void ccOpening_Control::MOVEcount()
{
    // the debug info records it and nothing in the code shows a use
    int time = 0;

    switch ( m_MainAct )
    {
    case 14:
    case 3:
        m_DemoCount++;
        break;
    }
    if ( m_DemoCount == 2380 )
    {
        m_MainAct = 14;
        ccEntryScreenFlash3( 20, 1, 1, 0x80000000 );
    }
    if ( m_DemoCount == 2400 )
    {
        m_MainAct = 15;
        m_StartMode = 5;
    }
}

/*
================
ccOpening_Control::AllAnimate
================
*/
void ccOpening_Control::AllAnimate()
{
    int n;
    int Max = 0;

    m_A_BACK[0].Animate();
    m_A_BACK[1].Animate();
    m_A_BACK[2].Animate();
    m_A_APP[0].Animate();
    m_A_APP[1].Animate();
    m_A_APP[2].Animate();
    m_A_ICO[0].Animate();
    m_A_ICO[1].Animate();
    m_A_ICO[2].Animate();
    switch ( m_NowVol )
    {
    case 1:
        if ( m_ParoFLG )
        {
            m_A_ICO[3].Animate();
            m_A_APP[3].Animate();
            Max = 4;
        }
        else
        {
            Max = 3;
        }
        break;

    case 2:
        m_A_ICO[3].Animate();
        m_A_APP[3].Animate();
        if ( m_ParoFLG )
        {
            m_A_ICO[4].Animate();
            m_A_APP[4].Animate();
            Max = 5;
        }
        else
        {
            Max = 4;
        }
        break;

    case 3:
        m_A_ICO[3].Animate();
        m_A_APP[3].Animate();
        if ( m_ParoFLG )
        {
            m_A_ICO[4].Animate();
            m_A_APP[4].Animate();
            Max = 5;
        }
        else
        {
            Max = 4;
        }
        break;

    case 4:
        m_A_ICO[3].Animate();
        m_A_APP[3].Animate();
        if ( m_ParoFLG )
        {
            m_A_ICO[4].Animate();
            m_A_APP[4].Animate();
            Max = 5;
        }
        else
        {
            Max = 4;
        }
        break;
    }
    switch ( m_MainAct )
    {
    case 3:
        break;

    case 4:
    case 5:
        m_Ne_SW = m_A_BACK[3].AnimateForward();
        break;

    case 7:
        for ( n = 0; n < Max; n++ )
        {
            m_A_ICO_D[n].Animate();
        }
        for ( n = 0; n < Max; n++ )
        {
            m_A_APP_D[n].Animate();
            m_APP_coord[n]->GetWorldPos( m_app_Dvec[n] );
            m_A_APP[n].SetTransMatrix( m_app_Dvec[n] );
        }
        if ( m_DatAct == 0 )
        {
            if ( m_MainAct == 7 )
            {
                m_Dat_SW = m_A_WIN->AnimateForward();
            }
            m_A_BACK[3].Animate();
        }
        else if ( m_DatAct == 3 )
        {
            if ( m_MainAct == 7 )
            {
                m_A_WIN->Animate();
            }
            m_Dat_SW = m_A_BACK[3].AnimateForward();
        }
        break;

    case 9:
        for ( n = 0; n < Max; n++ )
        {
            m_A_ICO_D[n].Animate();
        }
        for ( n = 0; n < Max; n++ )
        {
            m_A_APP_D[n].Animate();
            m_APP_coord[n]->GetWorldPos( m_app_Dvec[n] );
            m_A_APP[n].SetTransMatrix( m_app_Dvec[n] );
        }
        if ( m_OptAct == 0 )
        {
            if ( m_MainAct == 9 )
            {
                m_OptSW = m_A_WIN->AnimateForward();
            }
            m_A_BACK[3].Animate();
        }
        else if ( m_OptAct == 4 )
        {
            if ( m_MainAct == 9 )
            {
                m_A_WIN->Animate();
            }
            m_OptSW = m_A_BACK[3].AnimateForward();
        }
        break;

    case 11:
        for ( n = 0; n < Max; n++ )
        {
            m_A_ICO_D[n].Animate();
        }
        for ( n = 0; n < Max; n++ )
        {
            m_A_APP_D[n].Animate();
            m_APP_coord[n]->GetWorldPos( m_app_Dvec[n] );
            m_A_APP[n].SetTransMatrix( m_app_Dvec[n] );
        }
        if ( m_NextAct == 0 )
        {
            if ( m_MainAct == 11 )
            {
                m_NextSW = m_A_WIN->AnimateForward();
            }
            m_A_BACK[3].Animate();
        }
        else if ( m_NextAct == 3 )
        {
            if ( m_MainAct == 11 )
            {
                m_A_WIN->Animate();
            }
            m_NextSW = m_A_BACK[3].AnimateForward();
        }
        break;

    case 13:
        m_Ne_SW = m_A_BACK[3].AnimateForward();
        break;
    }
    m_Rot_ICO[1] -= 0.03f;
    if ( m_Rot_ICO[1] > PI )
    {
        m_Rot_ICO[1] -= PI * 2.0f;
    }
    if ( m_Rot_ICO[1] < -PI )
    {
        m_Rot_ICO[1] += PI * 2.0f;
    }
    for ( n = 0; n < Max; n++ )
    {
        m_coord[n]->GetWorldPos( m_ico_Dvec[n] );
        m_A_ICO[n].SetMatrix_PosRotXYZ( m_ico_Dvec[n], m_Rot_ICO );
    }
}

/*
================
ccOpening_Control::AllTransparency
================
*/
void ccOpening_Control::AllTransparency()
{
    switch ( m_MainAct )
    {
    case 3:
    case 5:
        break;

    case 7:
        if ( !m_DatAct )
        {
            m_Transparency -= m_Alpha;
            if ( m_Transparency < 0.0f )
            {
                m_Transparency = 0.0f;
            }
            m_Transparency_ico = m_Transparency;
        }
        else if ( m_Trans_Wait++ >= 30 && m_DatAct == 3 )
        {
            m_Transparency_ico += m_Alpha;
            if ( m_Transparency_ico > 1.0f )
            {
                m_Transparency_ico = 1.0f;
            }
            m_Transparency += m_Alpha;
            if ( m_Transparency > 1.0f )
            {
                m_Transparency = 1.0f;
            }
        }
        m_A_ICO[0].localtp = m_Transparency_ico;
        m_A_ICO[2].localtp = m_Transparency_ico;
        m_A_APP[0].localtp = m_Transparency;
        m_A_APP[2].localtp = m_Transparency;
        break;

    case 9:
        if ( !m_OptAct )
        {
            m_Transparency -= m_Alpha;
            if ( m_Transparency < 0.0f )
            {
                m_Transparency = 0.0f;
            }
            m_Transparency_ico = m_Transparency;
        }
        else if ( m_OptAct == 2 )
        {
            if ( dtMenu->CheckMenuType() == 1 )
            {
                m_Transparency_win += m_Alpha * 2.0f;
                if ( m_Transparency_win > 1.0f )
                {
                    m_Transparency_win = 1.0f;
                }
            }
            else
            {
                m_Transparency_win -= m_Alpha * 2.0f;
                if ( m_Transparency_win < 0.0f )
                {
                    m_Transparency_win = 0.0f;
                }
            }
        }
        else if ( m_Trans_Wait++ >= 30 && m_OptAct == 4 )
        {
            m_Transparency_ico += m_Alpha;
            if ( m_Transparency_ico > 1.0f )
            {
                m_Transparency_ico = 1.0f;
            }
            m_Transparency += m_Alpha;
            if ( m_Transparency > 1.0f )
            {
                m_Transparency = 1.0f;
            }
            m_Transparency_win = 1.0f;
        }
        m_A_ICO[0].localtp = m_Transparency_ico;
        m_A_ICO[1].localtp = m_Transparency_ico;
        m_A_WIN->localtp = m_Transparency_win;
        m_A_APP[0].localtp = m_Transparency;
        m_A_APP[1].localtp = m_Transparency;
        break;

    case 11:
        if ( !m_NextAct )
        {
            m_Transparency -= m_Alpha;
            if ( m_Transparency < 0.0f )
            {
                m_Transparency = 0.0f;
            }
            m_Transparency_ico = m_Transparency;
        }
        else if ( m_Trans_Wait++ >= 30 && m_NextAct == 3 )
        {
            m_Transparency_ico += m_Alpha;
            if ( m_Transparency_ico > 1.0f )
            {
                m_Transparency_ico = 1.0f;
            }
            m_Transparency += m_Alpha;
            if ( m_Transparency > 1.0f )
            {
                m_Transparency = 1.0f;
            }
        }
        m_A_ICO[0].localtp = m_Transparency_ico;
        m_A_ICO[1].localtp = m_Transparency_ico;
        m_A_ICO[2].localtp = m_Transparency_ico;
        m_A_APP[0].localtp = m_Transparency;
        m_A_APP[1].localtp = m_Transparency;
        m_A_APP[2].localtp = m_Transparency;
        break;
    }
    switch ( m_NowVol )
    {
    case 1:
        if ( m_ParoFLG )
        {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        break;

    case 2:
        if ( m_MainAct != 11 )
        {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        if ( m_ParoFLG )
        {
            m_A_ICO[4].localtp = m_Transparency_ico;
            m_A_APP[4].localtp = m_Transparency;
        }
        break;

    case 3:
        if ( m_MainAct != 11 )
        {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        if ( m_ParoFLG )
        {
            m_A_ICO[4].localtp = m_Transparency_ico;
            m_A_APP[4].localtp = m_Transparency;
        }
        break;

    case 4:
        if ( m_MainAct != 11 )
        {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        if ( m_ParoFLG )
        {
            m_A_ICO[4].localtp = m_Transparency_ico;
            m_A_APP[4].localtp = m_Transparency;
        }
        break;
    }
}

/*
================
ccOpening_Control::AllDraw
================
*/
void ccOpening_Control::AllDraw()
{
    ccLayer::active = &sysLayer;
    m_A_BACK[0].Draw();
    m_A_BACK[1].Draw();
    m_A_BACK[2].Draw();
    m_A_APP[0].Draw();
    m_A_APP[1].Draw();
    m_A_APP[2].Draw();
    m_A_ICO[0].Draw();
    m_A_ICO[1].Draw();
    m_A_ICO[2].Draw();
    switch ( m_NowVol )
    {
    case 1:
        if ( m_ParoFLG )
        {
            m_A_ICO[3].Draw();
        }
        if ( m_ParoFLG )
        {
            m_A_APP[3].Draw();
        }
        break;

    case 2:
        m_A_ICO[3].Draw();
        m_A_APP[3].Draw();
        if ( m_ParoFLG )
        {
            m_A_ICO[4].Draw();
        }
        if ( m_ParoFLG )
        {
            m_A_APP[4].Draw();
        }
        break;

    case 3:
        m_A_ICO[3].Draw();
        m_A_APP[3].Draw();
        if ( m_ParoFLG )
        {
            m_A_ICO[4].Draw();
        }
        if ( m_ParoFLG )
        {
            m_A_APP[4].Draw();
        }
        break;

    case 4:
        m_A_ICO[3].Draw();
        m_A_APP[3].Draw();
        if ( m_ParoFLG )
        {
            m_A_ICO[4].Draw();
        }
        if ( m_ParoFLG )
        {
            m_A_APP[4].Draw();
        }
        break;
    }
    switch ( m_MainAct )
    {
    case 0:
        break;

    case 4:
    case 5:
        m_A_BACK[3].Draw();
        break;

    case 6:
    case 7:
        m_A_BACK[3].Draw();
        if ( m_MainAct == 7 )
        {
            m_A_WIN->Draw();
        }
        break;

    case 8:
    case 9:
        m_A_BACK[3].Draw();
        if ( m_MainAct == 9 )
        {
            m_A_WIN->Draw();
        }
        break;

    case 10:
    case 11:
        m_A_BACK[3].Draw();
        if ( m_MainAct == 11 )
        {
            m_A_WIN->Draw();
        }
        break;

    case 12:
    case 13:
        m_A_BACK[3].Draw();
        break;

    case 15:
        m_A_BACK[3].Draw();
        break;
    }
}

/*
================
ccOpening_Control::ChangeMainAct
================
*/
void ccOpening_Control::ChangeMainAct( int mode )
{
    switch ( m_NowVol )
    {
    case 1:
        switch ( mode )
        {
        case 0:
            m_MainAct = 4;
            break;

        case 1:
            m_MainAct = 6;
            break;

        case 2:
            m_MainAct = 8;
            break;

        case 3:
        case 4:
            m_MainAct = 12;
            break;

        case 5:
            m_MainAct = 2;
            break;

        case 6:
            m_MainAct = 15;
            break;
        }
        break;

    case 2:
    case 3:
    case 4:
        switch ( mode )
        {
        case 0:
            m_MainAct = 4;
            break;

        case 1:
            m_MainAct = 6;
            break;

        case 2:
            m_MainAct = 8;
            break;

        case 3:
            m_MainAct = 10;
            break;

        case 4:
            m_MainAct = 12;
            break;

        case 5:
            m_MainAct = 2;
            break;

        case 6:
            m_MainAct = 15;
            break;
        }
        break;
    }
    m_FlashFlg = 1;
}

/*
================
ccOpening_Control::SetVolCcs
================
*/
void ccOpening_Control::SetVolCcs()
{
    ccStream *ccsc;

    switch ( m_NowVol )
    {
    case 1:
        ccsc = ccStream::GetCCSAdrs( "title1" );
        break;

    case 2:
        ccsc = ccStream::GetCCSAdrs( "title2" );
        break;

    case 3:
        ccsc = ccStream::GetCCSAdrs( "title3" );
        break;

    case 4:
        ccsc = ccStream::GetCCSAdrs( "title4" );
        break;
    }
    SetStream( ccsc );
}

/*
================
ccOpening_Control::Init
================
*/
void ccOpening_Control::Init()
{
    m_ParoFLG = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
    m_Alpha = 0.05f;
    m_Transparency = 1.0f;
    m_Transparency_ico = 1.0f;
    m_Transparency_win = 1.0f;
    m_RepeatCount = 30;
    m_MainAct = 2;
    m_NutAct = 0;
    m_DatAct = 0;
    m_OptAct = 0;
    m_NextAct = 0;
    m_BootAct = 0;
    m_LoadSW = 0;
    m_Nut_CurNo = 1;
    m_Trans_Wait = 0;
    m_Mask = 0;
    m_OptSW = 0;
    m_FlashFlg = 0;
    m_LogoAct = 0;
    m_StartMode = 2;
    m_A_BOOT = 0;
    m_Max_CurNO = 3;
    m_A_APP = new ccAnm[5];
    m_A_ICO = new ccAnm[5];
    m_A_BACK = new ccAnm[4];
    m_A_WIN = new ccAnm;
    m_A_ICO_D = new ccAnm[5];
    m_A_APP_D = new ccAnm[5];
    m_Camera = new ccAnm;
    m_APP_DataLoad = new DataLoad_Control;
    m_APP_BootMem = new BootMem_Control;
    m_APP_NextDataLoad = new NextDataLoad_Control;
    m_NutLock = 1;
    saveSys->StartReq( 1 );
    m_Layer = new ccLayer( 130, 0 );
    m_Layer->SetViewFrameDesktop( 0.0f, 0.0f, 512.0f, 384.0f );
    m_Cur = new ccMask( 10, 0 );
    m_Cur->layer = m_Layer;
    switch ( m_NowVol )
    {
    case 1:
        m_Cur->SetTex( "title1", "TEX_xgtcur00", 1 );
        break;

    case 2:
        m_Cur->SetTex( "title2", "TEX_xgtcur00", 1 );
        break;

    case 3:
        m_Cur->SetTex( "title3", "TEX_xgtcur00", 1 );
        break;

    case 4:
        m_Cur->SetTex( "title4", "TEX_xgtcur00", 1 );
        break;
    }
    ccVu0ClearVector( m_Rot_ICO );
    ccVu0ClearVector( testPOS );
    float tepos[4];
    float amb[4] = { 0.4f, 0.4f, 0.4f, 1.0f };

    ccVu0ClearVector( tepos );
    tepos[0] = -8500.0f;
    tepos[2] = 6500.0f;
    m_O_light = new ccOmniLight;
    ccAddLight( m_O_light );
    m_O_light->SetColor( 0xffffff, 1.0f );
    m_O_light->SetTransMatrix( tepos );
}

/*
================
ccOpening_Control::Delete
================
*/
void ccOpening_Control::Delete()
{
    if ( m_A_APP )
    {
        delete[] m_A_APP;
        m_A_APP = 0;
    }
    if ( m_A_ICO )
    {
        delete[] m_A_ICO;
        m_A_ICO = 0;
    }
    if ( m_A_BACK )
    {
        delete[] m_A_BACK;
        m_A_BACK = 0;
    }
    if ( m_A_WIN )
    {
        delete m_A_WIN;
        m_A_WIN = 0;
    }
    if ( m_A_BOOT )
    {
        delete m_A_BOOT;
        m_A_BOOT = 0;
    }
    if ( m_A_ICO_D )
    {
        delete[] m_A_ICO_D;
        m_A_ICO_D = 0;
    }
    if ( m_A_APP_D )
    {
        delete[] m_A_APP_D;
        m_A_APP_D = 0;
    }
    delete m_Cur;
    delete m_Layer;
    if ( m_Camera )
    {
        delete m_Camera;
        m_Camera = 0;
    }
    delete m_APP_DataLoad;
    delete m_APP_NextDataLoad;
    if ( m_APP_BootMem )
    {
        delete m_APP_BootMem;
    }
    ccDelLight( m_O_light );
    delete m_O_light;
}

/*
================
ccOpening_Control::ccOpening_Control
================
*/
ccOpening_Control::ccOpening_Control()
{
    m_NowVol = volumeNum;
    Init();
}

/*
================
ccOpening_Control::~ccOpening_Control
================
*/
ccOpening_Control::~ccOpening_Control()
{
    Delete();
}

/*
================
ccOpening_Control::PlayOpeningStream
================
*/
void ccOpening_Control::PlayOpeningStream()
{
    int MaxFlame;
    int fn;
    int FlashFlg;
    ccStream *ccs;
    ccTscb *tsmStrm;

    tsmStrm = ccStartThread( (void (*)( void * ))ccThExecuteStream, 33, 0x1000 );
    switch ( m_NowVol )
    {
    case 1:
        if ( m_ParoFLG )
        {
            tsmStrm->SetParam( 0, 1 );
            MaxFlame = 450;
        }
        else
        {
            tsmStrm->SetParam( 0, 0 );
            MaxFlame = 410;
        }
        break;

    case 2:
        if ( m_ParoFLG )
        {
            tsmStrm->SetParam( 0, 22 );
            MaxFlame = 490;
        }
        else
        {
            tsmStrm->SetParam( 0, 21 );
            MaxFlame = 450;
        }
        break;

    case 3:
        if ( m_ParoFLG )
        {
            tsmStrm->SetParam( 0, 51 );
            MaxFlame = 490;
        }
        else
        {
            tsmStrm->SetParam( 0, 50 );
            MaxFlame = 450;
        }
        break;

    case 4:
        if ( m_ParoFLG )
        {
            tsmStrm->SetParam( 0, 76 );
            MaxFlame = 490;
        }
        else
        {
            tsmStrm->SetParam( 0, 75 );
            MaxFlame = 450;
        }
        break;
    }
    while ( !( ccs = ccGetStreamAdrs() ) )
    {
        ccBreathThread( 1 );
    }
    while ( !( ccs->state & 8 ) )
    {
        ccBreathThread( 1 );
    }
    FlashFlg = 1;
    while ( 1 )
    {
        if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && FlashFlg == 1 )
        {
            ccEntryScreenFlash( 50, 0x80ffffff, 512.0f, 384.0f );
            FlashFlg = 0;
        }
        if ( tsmStrm->GetParam( 0 ) == -1 )
        {
            break;
        }
        fn = ccGetStreamFrame();
        if ( fn == MaxFlame - 20 && FlashFlg == 1 )
        {
            ccEntryScreenFlash3( 20, 20, 5, 0x80ffffff );
            FlashFlg = 0;
        }
        ccBreathThread( 1 );
    }
    ccDeleteThread( tsmStrm );
}

/*
================
ccOpening_Control::PlayBootMemCard
================
*/
int ccOpening_Control::PlayBootMemCard()
{
    int checkSW = 0;

    switch ( m_BootAct )
    {
    case 0:
        SetBootMemCard();
        m_BootAct++;
        break;

    case 1:
        checkSW = m_APP_BootMem->Main_Control();
        if ( checkSW == 1 )
        {
            m_BootAct = 3;
            m_ErrFlg = 1;
        }
        if ( checkSW == 2 )
        {
            m_BootAct++;
            m_ErrFlg = 2;
        }
        if ( checkSW == 0 )
        {
            m_ErrFlg = 0;
        }
        break;

    case 2:
        if ( m_A_BACK[3].AnimateForward() )
        {
            m_BootAct++;
        }
        break;

    case 3:
        if ( m_A_BOOT )
        {
            delete m_A_BOOT;
            m_A_BOOT = 0;
        }
        return 1;
    }
    if ( m_ErrFlg == 0 || m_ErrFlg == 2 )
    {
        m_A_BACK[0].Animate();
        m_A_BACK[1].Animate();
        m_A_BACK[2].Animate();
        m_A_BACK[0].Draw();
        m_A_BACK[1].Draw();
        m_A_BACK[2].Draw();
        m_A_BACK[3].Draw();
        m_A_BOOT->Draw();
    }
    return 0;
}

/*
================
ccOpening_Control::PlayNeutral
================
*/
void ccOpening_Control::PlayNeutral()
{
    switch ( m_NutAct )
    {
    case 0:
        MoveCurNut();
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            m_NutAct++;
            ccSeOn( 4 );
        }
        break;

    case 1:
        ChangeMainAct( m_Nut_CurNo );
        m_NutAct = 0;
        break;
    }
}

/*
================
ccOpening_Control::PlayNewGame
================
*/
void ccOpening_Control::PlayNewGame()
{
    if ( m_Ne_SW )
    {
        m_MainAct = 15;
        m_NewGameSW = 0;
        m_StartMode = 2;
    }
}

// invented name: marks the save as the parody game (retail reads saveData
// before the value, as a call through a helper does)
static inline void SetParodyFlag( ccSaveData *data )
{
    data->parodyFlag = 1;
}

/*
================
ccOpening_Control::PlayParodyGame
================
*/
void ccOpening_Control::PlayParodyGame()
{
    if ( m_Ne_SW )
    {
        m_MainAct = 15;
        m_NewGameSW = 4;
        m_StartMode = 2;
    }
    SetParodyFlag( saveData );
}

/*
================
ccOpening_Control::PlayDataLoad
================
*/
void ccOpening_Control::PlayDataLoad()
{
    int sw;

    switch ( m_DatAct )
    {
    case 0:
        if ( m_Dat_SW )
        {
            sw = m_APP_DataLoad->Main_Control();
            if ( sw == -1 )
            {
                m_DatAct = 1;
            }
            if ( sw == 1 )
            {
                m_DatAct = 2;
                m_FlashCount = 0;
                ccEntryScreenFlash3( 20, 1, 1, 0x80000000 );
            }
        }
        break;

    case 1:
        SetDataLoad();
        m_DatAct = 3;
        m_Dat_SW = 0;
        m_LoadSW = 0;
        break;

    case 2:
        if ( m_FlashCount++ == 20 )
        {
            m_DatAct = 3;
            m_Dat_SW = 1;
            m_LoadSW = 1;
        }
        break;

    case 3:
        if ( m_Dat_SW == 1 )
        {
            m_DatAct = 0;
            EndDataLoad();
            if ( m_LoadSW )
            {
                ChangeMainAct( 6 );
            }
            else
            {
                ChangeMainAct( 5 );
            }
            m_LoadSW = 0;
        }
        break;
    }
}

/*
================
ccOpening_Control::PlayOption
================
*/
void ccOpening_Control::PlayOption()
{
    switch ( m_OptAct )
    {
    case 0:
        if ( m_OptSW )
        {
            m_OptAct = 1;
        }
        break;

    case 1:
        dtMenu->openReqNum = 1;
        m_OptAct++;
        break;

    case 2:
        if ( dtMenu->CheckMenuType() == 1 &&
             ( ccSys->pad[0].push & saveData->assignPADcancel ) )
        {
            m_OptAct++;
        }
        break;

    case 3:
        if ( dtMenu->CheckMenuType() == -1 )
        {
            m_OptAct++;
            SetOption( 1 );
        }
        break;

    case 4:
        if ( m_OptSW )
        {
            m_OptAct = 0;
            ChangeMainAct( 5 );
            m_Transparency = m_Transparency_ico = 1.0f;
            m_Mask |= 2;
        }
        break;
    }
}

/*
================
ccOpening_Control::PlayNextData
================
*/
void ccOpening_Control::PlayNextData()
{
    int sw;

    switch ( m_NextAct )
    {
    case 0:
        if ( m_NextSW )
        {
            sw = m_APP_NextDataLoad->Main_Control();
            if ( sw == -1 )
            {
                m_NextAct = 1;
            }
            if ( sw == 1 )
            {
                m_NextAct = 2;
                m_LoadSW = 1;
                m_FlashCount = 0;
                ccEntryScreenFlash3( 20, 1, 1, 0x80000000 );
            }
        }
        break;

    case 1:
        SetNextData( 1 );
        m_NextAct = 3;
        m_NextSW = 0;
        m_LoadSW = 0;
        break;

    case 2:
        if ( m_FlashCount++ == 20 )
        {
            m_NextAct = 3;
            m_NextSW = 0;
            m_LoadSW = 1;
        }
        break;

    case 3:
        if ( m_NextSW == 1 )
        {
            m_NextAct = 0;
            if ( m_LoadSW )
            {
                ChangeMainAct( 6 );
            }
            else
            {
                ChangeMainAct( 5 );
            }
            m_StartMode = 4;
            m_LoadSW = 0;
        }
        break;
    }
}

/*
================
ccOpening_Control::MoveCurNut
================
*/
void ccOpening_Control::MoveCurNut()
{
    int SW = 0;

    if ( PadRepeat( 0x1000 ) )
    {
        m_Nut_CurNo--;
        SW = 1;
        m_DemoCount = 0;
    }
    if ( PadRepeat( 0x4000 ) )
    {
        m_Nut_CurNo++;
        SW = 1;
        m_DemoCount = 0;
    }
    if ( m_Nut_CurNo < 0 )
    {
        m_Nut_CurNo = 0;
        SW = 0;
    }
    if ( m_Nut_CurNo > m_Max_CurNO - 1 )
    {
        m_Nut_CurNo = m_Max_CurNO - 1;
        SW = 0;
    }
    if ( SW )
    {
        SwitchCur( m_Nut_CurNo );
        ccSeOn( 2 );
    }
}

/*
================
ccOpening_Control::SwitchCur
================
*/
void ccOpening_Control::SwitchCur( int cur )
{
    switch ( m_NowVol )
    {
    case 1:
        switch ( cur )
        {
        case 0:
            m_A_APP[0].SetAnm( m_ccsc, m_menu_Sel[0], 0 );
            m_A_APP[1].SetAnm( m_ccsc, m_menu[1], 0 );
            break;

        case 1:
            m_A_APP[0].SetAnm( m_ccsc, m_menu[0], 0 );
            m_A_APP[1].SetAnm( m_ccsc, m_menu_Sel[1], 0 );
            m_A_APP[2].SetAnm( m_ccsc, m_menu[2], 0 );
            break;

        case 2:
            m_A_APP[1].SetAnm( m_ccsc, m_menu[1], 0 );
            m_A_APP[2].SetAnm( m_ccsc, m_menu_Sel[2], 0 );
            if ( m_ParoFLG )
            {
                m_A_APP[3].SetAnm( m_ccsc, m_menu[3], 0 );
            }
            break;

        case 3:
        case 4:
            m_A_APP[2].SetAnm( m_ccsc, m_menu[2], 0 );
            m_A_APP[3].SetAnm( m_ccsc, m_menu_Sel[3], 0 );
            break;
        }
        break;

    case 2:
    case 3:
    case 4:
        switch ( cur )
        {
        case 0:
            m_A_APP[0].SetAnm( m_ccsc, m_menu_Sel[0], 0 );
            m_A_APP[1].SetAnm( m_ccsc, m_menu[1], 0 );
            break;

        case 1:
            m_A_APP[0].SetAnm( m_ccsc, m_menu[0], 0 );
            m_A_APP[1].SetAnm( m_ccsc, m_menu_Sel[1], 0 );
            m_A_APP[2].SetAnm( m_ccsc, m_menu[2], 0 );
            break;

        case 2:
            m_A_APP[1].SetAnm( m_ccsc, m_menu[1], 0 );
            m_A_APP[2].SetAnm( m_ccsc, m_menu_Sel[2], 0 );
            m_A_APP[3].SetAnm( m_ccsc, m_menu[3], 0 );
            break;

        case 3:
            m_A_APP[2].SetAnm( m_ccsc, m_menu[2], 0 );
            m_A_APP[3].SetAnm( m_ccsc, m_menu_Sel[3], 0 );
            if ( m_ParoFLG )
            {
                m_A_APP[4].SetAnm( m_ccsc, m_menu[4], 0 );
            }
            break;

        case 4:
            m_A_APP[3].SetAnm( m_ccsc, m_menu[3], 0 );
            m_A_APP[4].SetAnm( m_ccsc, m_menu_Sel[4], 0 );
            break;
        }
        break;
    }
}

/*
================
ccOpening_Control::EndDataLoad
================
*/
void ccOpening_Control::EndDataLoad()
{
    m_Transparency = m_Transparency_ico = 1.0f;
    m_Mask |= 2;
    m_StartMode = 3;
}

// invented name: sets the active layer's view from a camera (retail reads the
// camera before ccLayer::active)
static inline void SetActiveView( ccCam const &cam )
{
    ccLayer::active->view->SetView( cam, 0 );
}

/*
================
ccOpening_Control::SetStream
================
*/
void ccOpening_Control::SetStream( ccStream *ccs )
{
    m_ccsc = ccs;
    m_Camera->SetAnm( m_ccsc, "ANM_xdtcam00", 0 );
    m_Camera->Animate();
    SetActiveView( *m_Camera->cam );
}

/*
================
ccOpening_Control::SetBootMemCard
================
*/
void ccOpening_Control::SetBootMemCard()
{
    int no;
    float Pos[4];
    float Rot[4];
    float Sca[4];

    ccLayer::active = &sysLayer;
    ccVu0ClearVector( Pos );
    ccVu0ClearVector( Rot );
    ccVu0ClearVector( Sca );
    m_back[2] = "ANM_xdt_ne09";
    m_back[3] = "ANM_xdt_ou00";
    m_BootAct = 0;
    m_ErrFlg = 1;
    m_A_BOOT = new ccAnm;
    switch ( m_NowVol )
    {
    case 1:
        m_back[0] = "ANM_xdt_ne01";
        m_back[1] = "ANM_xdt_ne00";
        break;

    case 2:
        m_back[0] = "ANM_xdt_ne11";
        m_back[1] = "ANM_xdt_ne10";
        break;

    case 3:
        m_back[0] = "ANM_xdt_ne21";
        m_back[1] = "ANM_xdt_ne20";
        break;

    case 4:
        m_back[0] = "ANM_xdt_ne31";
        m_back[1] = "ANM_xdt_ne30";
        break;
    }
    Sca[0] = 1.0f;
    Sca[1] = 0.5f;
    Sca[2] = 1.0f;
    m_A_BACK[0].SetAnm( m_ccsc, m_back[0], 0 );
    m_A_BACK[1].SetAnm( m_ccsc, m_back[1], 0 );
    m_A_BACK[2].SetAnm( m_ccsc, m_back[2], 0 );
    m_A_BACK[3].SetAnm( m_ccsc, m_back[3], 0 );
    m_A_BOOT->SetAnm( m_ccsc, m_back[3], 0 );
    m_A_BOOT->SetMatrix_PosRotXYZScale( Pos, Rot, Sca );
    for ( no = 0; no < 30; no++ )
    {
        m_A_BACK[3].Animate();
        m_A_BOOT->Animate();
    }
}

/*
================
ccOpening_Control::SetNeutral
================
*/
void ccOpening_Control::SetNeutral()
{
    char *TestChar[5];
    int n;
    int MaxNum = 3;
    int StartSel = 1;
    float Dummy[4];

    ccVu0ClearVector( Dummy );
    m_menu[0] = "ANM_xdt_ne02";
    m_menu[1] = "ANM_xdt_ne03";
    m_menu[2] = "ANM_xdt_ne04";
    m_menu_Sel[0] = "ANM_xdt_ch00";
    m_menu_Sel[1] = "ANM_xdt_ch01";
    m_menu_Sel[2] = "ANM_xdt_ch02";
    m_ico[0] = "ANM_xdt_ic00";
    m_ico[1] = "ANM_xdt_ic01";
    m_ico[2] = "ANM_xdt_ic02";
    m_ico_D[0] = "ANM_xdt_dn00";
    m_ico_D[1] = "ANM_xdt_dn01";
    m_ico_D[2] = "ANM_xdt_dn02";
    TestChar[0] = "OBJ_dam_ico_00_";
    TestChar[1] = "OBJ_dam_ico_10_";
    TestChar[2] = "OBJ_dam_ico_20_";
    m_back[2] = "ANM_xdt_ne09";
    m_back[3] = "ANM_xdt_ou00";
    m_DemoCount = 0;
    switch ( m_NowVol )
    {
    case 1:
        m_back[0] = "ANM_xdt_ne01";
        m_back[1] = "ANM_xdt_ne00";
        m_menu[3] = "ANM_xdt_ne05";
        m_menu[4] = 0;
        m_menu_Sel[3] = "ANM_xdt_ch03";
        m_menu_Sel[4] = 0;
        m_ico[3] = "ANM_xdt_ic03";
        m_ico[4] = 0;
        m_ico_D[3] = "ANM_xdt_dn03";
        m_ico_D[4] = 0;
        TestChar[3] = "OBJ_dam_ico_30_";
        TestChar[4] = "OBJ_dam_ico_40_";
        if ( m_ParoFLG )
        {
            MaxNum = 4;
        }
        break;

    case 2:
        m_back[0] = "ANM_xdt_ne11";
        m_back[1] = "ANM_xdt_ne10";
        m_menu[3] = "ANM_xdt_ne06";
        m_menu[4] = "ANM_xdt_ne15";
        m_menu_Sel[3] = "ANM_xdt_ch04";
        m_menu_Sel[4] = "ANM_xdt_ch13";
        m_ico[3] = "ANM_xdt_ic04";
        m_ico[4] = "ANM_xdt_ic03";
        m_ico_D[3] = "ANM_xdt_dn04";
        m_ico_D[4] = "ANM_xdt_dn13";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        else
        {
            MaxNum = 4;
        }
        break;

    case 3:
        m_back[0] = "ANM_xdt_ne21";
        m_back[1] = "ANM_xdt_ne20";
        m_menu[3] = "ANM_xdt_ne06";
        m_menu[4] = "ANM_xdt_ne15";
        m_menu_Sel[3] = "ANM_xdt_ch04";
        m_menu_Sel[4] = "ANM_xdt_ch13";
        m_ico[3] = "ANM_xdt_ic04";
        m_ico[4] = "ANM_xdt_ic03";
        m_ico_D[3] = "ANM_xdt_dn04";
        m_ico_D[4] = "ANM_xdt_dn13";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        else
        {
            MaxNum = 4;
        }
        break;

    case 4:
        m_back[0] = "ANM_xdt_ne31";
        m_back[1] = "ANM_xdt_ne30";
        m_menu[3] = "ANM_xdt_ne06";
        m_menu[4] = "ANM_xdt_ne15";
        m_menu_Sel[3] = "ANM_xdt_ch04";
        m_menu_Sel[4] = "ANM_xdt_ch13";
        m_ico[3] = "ANM_xdt_ic04";
        m_ico[4] = "ANM_xdt_ic03";
        m_ico_D[3] = "ANM_xdt_dn04";
        m_ico_D[4] = "ANM_xdt_dn13";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        else
        {
            MaxNum = 4;
        }
        break;
    }
    m_MainAct = 3;
    m_A_ICO[0].localtp = m_Transparency_ico;
    m_A_ICO[2].localtp = m_Transparency_ico;
    m_A_APP[0].localtp = m_Transparency;
    m_A_APP[2].localtp = m_Transparency;
    if ( m_NutLock )
    {
        m_A_BACK[1].SetAnm( m_ccsc, m_back[1], 0 );
        m_A_BACK[2].SetAnm( m_ccsc, m_back[2], 0 );
        for ( n = 0; n < MaxNum; n++ )
        {
            m_A_ICO[n].SetAnm( m_ccsc, m_ico[n], 0 );
        }
        m_NutLock = 0;
    }
    m_A_BACK[0].SetAnm( m_ccsc, m_back[0], 0 );
    m_A_BACK[3].SetAnm( m_ccsc, m_back[3], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP[n].SetTransMatrix( Dummy );
        if ( m_Nut_CurNo != n )
        {
            m_A_APP[n].SetAnm( m_ccsc, m_menu[n], 0 );
        }
        else
        {
            m_A_APP[n].SetAnm( m_ccsc, m_menu_Sel[n], 0 );
        }
    }
    if ( m_ParoFLG )
    {
        m_A_APP[MaxNum - 1].SetAnm( m_ccsc, m_menu[MaxNum - 1], 0 );
    }
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_ICO_D[n].SetAnm( m_ccsc, m_ico_D[n], 0 );
        m_A_ICO_D[n].Animate();
        m_coord[n] = (ccCoord *)m_A_ICO_D[n].GetSubst( TestChar[n] );
        m_coord[n]->GetWorldPos( m_ico_Dvec[n] );
        m_A_ICO[n].SetTransMatrix( m_ico_Dvec[n] );
    }
    switch ( m_NowVol )
    {
    case 1:
        switch ( m_Nut_CurNo )
        {
        case 0:
            m_A_APP[0]._AnimateFrame( 0x1e00 );
            break;

        case 1:
            m_A_APP[1]._AnimateFrame( 0x1e00 );
            break;

        case 2:
            m_A_APP[2]._AnimateFrame( 0x1e00 );
            break;

        case 3:
        case 4:
            m_A_APP[4]._AnimateFrame( 0x1e00 );
            break;
        }
        break;

    case 2:
    case 3:
    case 4:
        switch ( m_Nut_CurNo )
        {
        case 0:
            m_A_APP[0]._AnimateFrame( 0x1e00 );
            break;

        case 1:
            m_A_APP[1]._AnimateFrame( 0x1e00 );
            break;

        case 2:
            m_A_APP[2]._AnimateFrame( 0x1e00 );
            break;

        case 3:
            m_A_APP[3]._AnimateFrame( 0x1e00 );
            break;

        case 4:
            m_A_APP[4]._AnimateFrame( 0x1e00 );
            break;
        }
        break;
    }
}

/*
================
ccOpening_Control::SetNewGame
================
*/
void ccOpening_Control::SetNewGame()
{
    m_MainAct = 5;
    switch ( m_NowVol )
    {
    case 1:
    case 2:
    case 3:
    case 4:
        m_A_APP[0].SetAnm( m_ccsc, "ANM_xdt_de00", 0 );
        break;
    }
}

/*
================
ccOpening_Control::SetDataLoad
================
*/
void ccOpening_Control::SetDataLoad()
{
    int MaxNum = 4;
    int n;
    char *TestChar[5];
    char *TestChar2[5];

    m_Trans_Wait = 0;
    switch ( m_DatAct )
    {
    case 0:
        m_MainAct = 7;
        m_ico_D[0] = "ANM_xdt_do08";
        m_ico_D[1] = "ANM_xdt_do00";
        m_ico_D[2] = "ANM_xdt_do01";
        m_menu_D[0] = "ANM_xdt_do09";
        m_menu_D[1] = "ANM_xdt_do04";
        m_menu_D[2] = "ANM_xdt_do05";
        m_window[0] = "ANM_xdt_op01";
        break;

    case 1:
        m_ico_D[0] = "ANM_xdt_dc08";
        m_ico_D[1] = "ANM_xdt_dc00";
        m_ico_D[2] = "ANM_xdt_dc01";
        m_menu_D[0] = "ANM_xdt_dc09";
        m_menu_D[1] = "ANM_xdt_dc04";
        m_menu_D[2] = "ANM_xdt_dc05";
        m_window[0] = "ANM_xdt_cl01";
        break;
    }
    m_menu[0] = "ANM_xdt_de05";
    m_menu[1] = "ANM_xdt_de01";
    m_menu[2] = "ANM_xdt_de12";
    TestChar[0] = "OBJ_dam_ico_00_";
    TestChar[1] = "OBJ_dam_ico_10_";
    TestChar[2] = "OBJ_dam_ico_20_";
    TestChar2[0] = "OBJ_dam_men_00_";
    TestChar2[1] = "OBJ_dam_men_10_";
    TestChar2[2] = "OBJ_dam_men_20_";
    switch ( m_NowVol )
    {
    case 1:
        switch ( m_DatAct )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do02";
            m_ico_D[4] = 0;
            m_menu_D[3] = "ANM_xdt_do06";
            m_menu_D[4] = 0;
            m_back[0] = "ANM_xdt_op00";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc02";
            m_ico_D[4] = 0;
            m_menu_D[3] = "ANM_xdt_dc06";
            m_menu_D[4] = 0;
            m_back[0] = "ANM_xdt_cl00";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de06";
        m_menu[4] = 0;
        TestChar[3] = "OBJ_dam_ico_30_";
        TestChar[4] = "OBJ_dam_ico_40_";
        TestChar2[3] = "OBJ_dam_men_30_";
        TestChar2[4] = "OBJ_dam_men_40_";
        if ( m_ParoFLG )
        {
            MaxNum = 4;
        }
        else
        {
            MaxNum = 3;
        }
        break;

    case 2:
        switch ( m_DatAct )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op10";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl10";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de14";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;

    case 3:
        switch ( m_DatAct )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op20";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl20";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de14";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;

    case 4:
        switch ( m_DatAct )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op30";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl30";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de14";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;
    }
    m_A_WIN->SetAnm( m_ccsc, m_window[0], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP[n].SetAnm( m_ccsc, m_menu[n], 0 );
    }
    m_A_BACK[0].SetAnm( m_ccsc, m_back[0], 0 );
    m_A_BACK[3].SetAnm( m_ccsc, m_back[3], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_ICO_D[n].SetAnm( m_ccsc, m_ico_D[n], 0 );
        m_A_ICO_D[n].Animate();
        m_coord[n] = (ccCoord *)m_A_ICO_D[n].GetSubst( TestChar[n] );
        m_coord[n]->GetWorldPos( m_ico_Dvec[n] );
        m_A_ICO[n].SetTransMatrix( m_ico_Dvec[n] );
    }
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP_D[n].SetAnm( m_ccsc, m_menu_D[n], 0 );
        m_A_APP_D[n].Animate();
        m_APP_coord[n] = (ccCoord *)m_A_APP_D[n].GetSubst( TestChar2[n] );
        m_APP_coord[n]->GetWorldPos( m_app_Dvec[n] );
        m_A_APP[n].SetTransMatrix( m_app_Dvec[n] );
    }
}

/*
================
ccOpening_Control::SetOption
================
*/
void ccOpening_Control::SetOption( int mode )
{
    int MaxNum = 4;
    int n;
    char *TestChar[5];
    char *TestChar2[5];

    m_Trans_Wait = 0;
    m_OptSW = 0;
    switch ( mode )
    {
    case 0:
        m_MainAct = 9;
        m_ico_D[0] = "ANM_xdt_do08";
        m_ico_D[1] = "ANM_xdt_do00";
        m_ico_D[2] = "ANM_xdt_do01";
        m_menu_D[0] = "ANM_xdt_do09";
        m_menu_D[1] = "ANM_xdt_do04";
        m_menu_D[2] = "ANM_xdt_do05";
        m_window[0] = "ANM_xdt_op02";
        break;

    case 1:
        m_ico_D[0] = "ANM_xdt_dc08";
        m_ico_D[1] = "ANM_xdt_dc00";
        m_ico_D[2] = "ANM_xdt_dc01";
        m_menu_D[0] = "ANM_xdt_dc09";
        m_menu_D[1] = "ANM_xdt_dc04";
        m_menu_D[2] = "ANM_xdt_dc05";
        m_window[0] = "ANM_xdt_cl02";
        break;
    }
    m_menu[0] = "ANM_xdt_de05";
    m_menu[1] = "ANM_xdt_de11";
    m_menu[2] = "ANM_xdt_de02";
    TestChar[0] = "OBJ_dam_ico_00_";
    TestChar[1] = "OBJ_dam_ico_10_";
    TestChar[2] = "OBJ_dam_ico_20_";
    TestChar2[0] = "OBJ_dam_men_00_";
    TestChar2[1] = "OBJ_dam_men_10_";
    TestChar2[2] = "OBJ_dam_men_20_";
    switch ( m_NowVol )
    {
    case 1:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do02";
            m_ico_D[4] = 0;
            m_menu_D[3] = "ANM_xdt_do06";
            m_menu_D[4] = 0;
            m_back[0] = "ANM_xdt_op00";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc02";
            m_ico_D[4] = 0;
            m_menu_D[3] = "ANM_xdt_dc06";
            m_menu_D[4] = 0;
            m_back[0] = "ANM_xdt_cl00";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de06";
        m_menu[4] = 0;
        TestChar[3] = "OBJ_dam_ico_30_";
        TestChar[4] = "OBJ_dam_ico_40_";
        TestChar2[3] = "OBJ_dam_men_30_";
        TestChar2[4] = "OBJ_dam_men_40_";
        if ( m_ParoFLG )
        {
            MaxNum = 4;
        }
        else
        {
            MaxNum = 3;
        }
        break;

    case 2:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op10";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl10";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de14";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;

    case 3:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op20";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl20";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de14";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;

    case 4:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op30";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl30";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de14";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;
    }
    m_A_WIN->SetAnm( m_ccsc, m_window[0], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP[n].SetAnm( m_ccsc, m_menu[n], 0 );
    }
    m_A_BACK[0].SetAnm( m_ccsc, m_back[0], 0 );
    m_A_BACK[3].SetAnm( m_ccsc, m_back[3], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_ICO_D[n].SetAnm( m_ccsc, m_ico_D[n], 0 );
        m_A_ICO_D[n].Animate();
        m_coord[n] = (ccCoord *)m_A_ICO_D[n].GetSubst( TestChar[n] );
        m_coord[n]->GetWorldPos( m_ico_Dvec[n] );
        m_A_ICO[n].SetTransMatrix( m_ico_Dvec[n] );
    }
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP_D[n].SetAnm( m_ccsc, m_menu_D[n], 0 );
        m_A_APP_D[n].Animate();
        m_APP_coord[n] = (ccCoord *)m_A_APP_D[n].GetSubst( TestChar2[n] );
        m_APP_coord[n]->GetWorldPos( m_app_Dvec[n] );
        m_A_APP[n].SetTransMatrix( m_app_Dvec[n] );
    }
}

/*
================
ccOpening_Control::SetNextData
================
*/
void ccOpening_Control::SetNextData( int mode )
{
    int MaxNum = 4;
    int n;
    char *TestChar[5];
    char *TestChar2[5];

    m_Trans_Wait = 0;
    m_OptSW = 0;
    switch ( mode )
    {
    case 0:
        m_MainAct = 11;
        m_ico_D[0] = "ANM_xdt_do08";
        m_ico_D[1] = "ANM_xdt_do00";
        m_ico_D[2] = "ANM_xdt_do01";
        m_menu_D[0] = "ANM_xdt_do09";
        m_menu_D[1] = "ANM_xdt_do04";
        m_menu_D[2] = "ANM_xdt_do05";
        m_window[0] = "ANM_xdt_op01";
        break;

    case 1:
        m_ico_D[0] = "ANM_xdt_dc08";
        m_ico_D[1] = "ANM_xdt_dc00";
        m_ico_D[2] = "ANM_xdt_dc01";
        m_menu_D[0] = "ANM_xdt_dc09";
        m_menu_D[1] = "ANM_xdt_dc04";
        m_menu_D[2] = "ANM_xdt_dc05";
        m_window[0] = "ANM_xdt_cl01";
        break;
    }
    m_menu[0] = "ANM_xdt_de05";
    m_menu[1] = "ANM_xdt_de11";
    m_menu[2] = "ANM_xdt_de12";
    TestChar[0] = "OBJ_dam_ico_00_";
    TestChar[1] = "OBJ_dam_ico_10_";
    TestChar[2] = "OBJ_dam_ico_20_";
    TestChar2[0] = "OBJ_dam_men_00_";
    TestChar2[1] = "OBJ_dam_men_10_";
    TestChar2[2] = "OBJ_dam_men_20_";
    switch ( m_NowVol )
    {
    case 1:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do02";
            m_ico_D[4] = 0;
            m_menu_D[3] = "ANM_xdt_do06";
            m_menu_D[4] = 0;
            m_back[0] = "ANM_xdt_op00";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc02";
            m_ico_D[4] = 0;
            m_menu_D[3] = "ANM_xdt_dc06";
            m_menu_D[4] = 0;
            m_back[0] = "ANM_xdt_cl00";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de06";
        m_menu[4] = 0;
        TestChar[3] = "OBJ_dam_ico_30_";
        TestChar[4] = "OBJ_dam_ico_40_";
        TestChar2[3] = "OBJ_dam_men_30_";
        TestChar2[4] = "OBJ_dam_men_40_";
        if ( m_ParoFLG )
        {
            MaxNum = 4;
        }
        else
        {
            MaxNum = 3;
        }
        break;

    case 2:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op10";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl10";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de04";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;

    case 3:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op20";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl20";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de04";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;

    case 4:
        switch ( mode )
        {
        case 0:
            m_ico_D[3] = "ANM_xdt_do03";
            m_ico_D[4] = "ANM_xdt_do12";
            m_menu_D[3] = "ANM_xdt_do07";
            m_menu_D[4] = "ANM_xdt_do16";
            m_back[0] = "ANM_xdt_op30";
            m_back[3] = "ANM_xdt_op03";
            break;

        case 1:
            m_ico_D[3] = "ANM_xdt_dc03";
            m_ico_D[4] = "ANM_xdt_dc12";
            m_menu_D[3] = "ANM_xdt_dc07";
            m_menu_D[4] = "ANM_xdt_dc16";
            m_back[0] = "ANM_xdt_cl30";
            m_back[3] = "ANM_xdt_cl03";
            break;
        }
        m_menu[3] = "ANM_xdt_de04";
        m_menu[4] = "ANM_xdt_de06";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        TestChar2[3] = "OBJ_dam_men_40_";
        TestChar2[4] = "OBJ_dam_men_30_";
        if ( m_ParoFLG )
        {
            MaxNum = 5;
        }
        break;
    }
    m_A_WIN->SetAnm( m_ccsc, m_window[0], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP[n].SetAnm( m_ccsc, m_menu[n], 0 );
    }
    m_A_BACK[0].SetAnm( m_ccsc, m_back[0], 0 );
    m_A_BACK[3].SetAnm( m_ccsc, m_back[3], 0 );
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_ICO_D[n].SetAnm( m_ccsc, m_ico_D[n], 0 );
        m_A_ICO_D[n].Animate();
        m_coord[n] = (ccCoord *)m_A_ICO_D[n].GetSubst( TestChar[n] );
        m_coord[n]->GetWorldPos( m_ico_Dvec[n] );
        m_A_ICO[n].SetTransMatrix( m_ico_Dvec[n] );
    }
    for ( n = 0; n < MaxNum; n++ )
    {
        m_A_APP_D[n].SetAnm( m_ccsc, m_menu_D[n], 0 );
        m_A_APP_D[n].Animate();
        m_APP_coord[n] = (ccCoord *)m_A_APP_D[n].GetSubst( TestChar2[n] );
        m_APP_coord[n]->GetWorldPos( m_app_Dvec[n] );
        m_A_APP[n].SetTransMatrix( m_app_Dvec[n] );
    }
}

/*
================
ccOpening_Control::SetParodyGame
================
*/
void ccOpening_Control::SetParodyGame()
{
    m_MainAct = 13;
    switch ( m_NowVol )
    {
    case 1:
        m_A_APP[3].SetAnm( m_ccsc, "ANM_xdt_de03", 0 );
        break;

    case 2:
    case 3:
    case 4:
        m_A_APP[4].SetAnm( m_ccsc, "ANM_xdt_de13", 0 );
        break;
    }
}

// __sinit_opening.cpp: the compiler's static initializer for this unit's globals


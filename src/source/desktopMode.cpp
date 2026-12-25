// desktopMode.cpp -- the desktop screen: its icons, page titles and the applications they open

#include "source/desktopMode.h"
#include "source/desktop.h"
#include "source/savedata.h"
#include "source/acces.h"
#include "source/audio.h"
#include "source/calc.h"
#include "source/mailer.h"
#include "source/webnews.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/opening.h"
#include "source/mcard.h"
#include "source/namemsg.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/sysdrawenv.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

// invented name: the camera of the active layer's view, as toppage.cpp's and opening.cpp's
static inline void SetActiveView( ccCam const &cam )
{
    ccLayer::active->view->SetView( cam, 0 );
}

// invented name: 1 when a count of new items isn't empty (retail inlines it)
static inline int HasNew( int num )
{
    return num <= 0 ? 0 : 1;
}

/*
================
Desktop_control::Desktop_control
================
*/
Desktop_control::Desktop_control()
{
    Mailer = new MailList_control;
    weber = new Web_control;
    acces = new Acces_control;
    audio = new Audio_control;
    save = new SaveData_control;
    dsel = 1;
    App = -1;
    flg = 1;
    LRflg = 1;
    check = 0;
    DrawFlg = 0;
    StartFlg = 0;
    Lock = 1;
    OpenFlg = 1;
    NewMail = 0;
    tmpIrot = 0.0f;
    IconY = 0.0f;
    fl = 0;
    TmpCou = 126;
    ccVu0ClearVector( IconPos[0] );
    ccVu0ClearVector( IconPos[1] );
}

/*
================
Desktop_control::~Desktop_control
================
*/
Desktop_control::~Desktop_control()
{
    delete Mailer;
    delete weber;
    delete acces;
    delete audio;
    delete save;
    delete[] Back;
    delete[] Icon;
    delete NewIcon;
    delete PageTitle_IN;
    delete PageTitle_OUT;
    delete Logo;
    delete Opening;
    delete Webnews;
    delete Acces;
    delete Audio;
    delete[] Mailview;
    delete[] Data;
    delete mask;
    delete ScrBack;
    delete backlayer;
    delete kanjilayer;
    delete BackBar;
    delete Title;
}

/*
================
Desktop_control::PlayOpening
================
*/
void Desktop_control::PlayOpening()
{
    int view;

    ccSeOn( 0 );
    do
    {
        ccBreathThread( 1 );
        if ( Opening->frameNow == 60 && OpenFlg )
        {
            ccSeOn( 1 );
            OpenFlg = 0;
        }
        SetActiveView( *Back->cam );
        view = Opening->AnimateForward();
        Opening->Draw();
        ScrBack->Draw();
        if ( acces->PhantomFlg )
        {
            acces->PhantomDrawBack();
        }
    } while ( view == 0 && !( ccSys->pad[0].push & ( saveData->assignPADcancel | saveData->assignPADok ) ) );
}

/*
================
Desktop_control::SelectMode
================
*/
void Desktop_control::SelectMode()
{
    if ( check == 1 )
    {
        if ( App == -1 )
        {
            if ( ccSys->pad[0].push & 0x3000 )
            {
                ccSeOn( 2 );
                DrawFlg = 0;
                LRflg = 0;
                dsel--;
                Lock = 1;
                check = 0;
                if ( dsel < 0 )
                {
                    dsel = 7;
                }
            }
            else if ( ccSys->pad[0].push & 0xc000 )
            {
                ccSeOn( 2 );
                DrawFlg = 0;
                LRflg = 1;
                dsel++;
                Lock = 1;
                check = 0;
                if ( dsel > 5 )
                {
                    dsel = 6;
                }
                if ( flg )
                {
                    flg = 0;
                }
            }
            else if ( check )
            {
                if ( StartFlg && ( ccSys->pad[0].push & saveData->assignPADok ) && !( ccSys->pad[0].push & 0x800 ) )
                {
                    if ( eventMng->CheckOperate( dsel, 0 ) && eventMng->CheckOperate( dsel + 19, 0 ) )
                    {
                        DrawFlg = 0;
                        NewMail = 0;
                        App = dsel;
                        if ( dsel == 0 )
                        {
                            game->SetEnableReset( 0 );
                        }
                    }
                }
            }
        }
        if ( ccSys->pad[0].push & 0x100 )
        {
            if ( DrawFlg != 1 )
            {
                DrawFlg = 1;
            }
            else
            {
                DrawFlg = 0;
            }
        }
    }
}

/*
================
Desktop_control::ChooseMode
================
*/
void Desktop_control::ChooseMode()
{
    int No;
    int fn = 0;    // the debug info records it; nothing reads it
    int exitFlg;

    switch ( App )
    {
    case 0:
        game->SetEnableReset( 0 );
        ccSeOn( 8 );
        exitFlg = scFadeDef->EntryFade( 20, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f );
        ccSoundFadeOut();
        while ( scFadeDef->CheckFade( exitFlg ) )
        {
            DrawLogo();
            DrawBack();
            ccBreathThread( 1 );
        }
        game->ChangeRequest( 4, 7 );
        goto done;
    case 1:
        if ( DrawFlg == 1 )
        {
            DrawFlg = 0;
        }
        Mailer->SetBack( ccsc, kanjilayer, mask );
        ccSeOn( 4 );
        while ( 1 )
        {
            exitFlg = Mailer->MainMailer();
            if ( exitFlg == -1 )
            {
                ccSeOn( 7 );
                break;
            }
            Mailer->DrawBack();
            DrawMailer();
            ccBreathThread( 1 );
        }
        break;
    case 2:
        if ( DrawFlg == 1 )
        {
            DrawFlg = 0;
        }
        weber->SetData( ccsc, kanjilayer );
        ccSeOn( 4 );
        while ( 1 )
        {
            exitFlg = weber->MainWebNews();
            if ( exitFlg == -1 )
            {
                ccSeOn( 7 );
                break;
            }
            weber->DrawBack();
            if ( exitFlg != 3 )
            {
                DrawWebnews( 1 );
            }
            else
            {
                DrawWebnews( 0 );
            }
            ccBreathThread( 1 );
        }
        break;
    case 3:
        No = saveData->dtWallpaper;
        tempWall = &WallTbl[No];
        acces->ControlDataSet( kanjilayer, ScrBack, tempWall );
        ccSeOn( 4 );
        if ( DrawFlg == 1 )
        {
            DrawFlg = 0;
        }
        while ( 1 )
        {
            exitFlg = acces->MainAcces_control();
            if ( exitFlg == -1 )
            {
                ccSeOn( 7 );
                break;
            }
            DrawAccess();
            acces->DrawBack();
            ccBreathThread( 1 );
        }
        break;
    case 4:
        if ( DrawFlg == 1 )
        {
            DrawFlg = 0;
        }
        audio->ControlDataSet( kanjilayer );
        ccSeOn( 4 );
        while ( 1 )
        {
            exitFlg = audio->MainAudio_control();
            if ( exitFlg == -1 )
            {
                ccSeOn( 7 );
                break;
            }
            audio->DrawBack();
            DrawAudio();
            ccBreathThread( 1 );
        }
        break;
    case 5:
        if ( DrawFlg == 1 )
        {
            DrawFlg = 0;
        }
        game->SetEnableReset( 0 );
        ccSeOn( 4 );
        saveSys->StartReq( 3 );
        save->SetData( ccsc, kanjilayer );
        while ( 1 )
        {
            exitFlg = save->MainSaveData_control();
            if ( exitFlg == -1 )
            {
                ccSeOn( 7 );
                game->SetEnableReset( 1 );
                saveSys->EndReq();
                break;
            }
            save->DrawBack();
            DrawData();
            ccBreathThread( 1 );
        }
        break;
    }
    check = DrawLogo();
    DrawBack();
done:
    App = -1;
}

/*
================
Desktop_control::SetWall
================
*/
void Desktop_control::SetWall()
{
    ccStream *Backccsc;
    int No;

    ScrBack = new ccAnm;
    No = saveData->dtWallpaper;
    tempWall = &WallTbl[No];
    Backccsc = ccStream::GetCCSAdrs( WallTbl[No].name );
    ScrBack->SetAnm( Backccsc, WallTbl[No].AnmName, 0 );
    ScrBack->Animate();
    acces->CheckPhantomWall( &WallTbl[No] );
}

/*
================
Desktop_control::SetStream
================
*/
void Desktop_control::SetStream( ccStream *ccsc1 )
{
    int n;

    ccsc = ccsc1;
    Back = new ccAnm[5];
    Icon = new ccAnm[12];
    Logo = new ccAnm;
    Opening = new ccAnm;
    Webnews = new ccAnm;
    Acces = new ccAnm;
    Audio = new ccAnm;
    Data = new ccAnm[4];
    Mailview = new ccAnm[2];
    BackBar = new ccAnm;
    Title = new ccAnm;
    NewIcon = new ccAnm;
    PageTitle_IN = new ccAnm;
    PageTitle_OUT = new ccAnm;
    mask = new ccMask( 64, 0 );
    backlayer = new ccLayer( 126, 0 );
    kanjilayer = new ccLayer( 127, 0 );
    ccLayer::active = backlayer;
    IconPos[0][0] = -13500.0f;
    IconPos[0][1] = 8300.0f;
    IconPos[0][2] = 90000.0f;
    IconPos[0][3] = 1.0f;
    IconPos[1][0] = -13500.0f;
    IconPos[1][1] = 5300.0f;
    IconPos[1][2] = 90000.0f;
    IconPos[1][3] = 1.0f;
    NewIcon->SetAnm( ccsc, "ANM_xddnew0", 0 );
    NewIcon->Animate();
    BackBar->SetAnm( ccsc, "ANM_xddback1", 0 );
    BackBar->Animate();
    BackAnm[0] = "ANM_xddcamer";
    BackAnm[1] = "ANM_xddback0";
    BackAnm[2] = "ANM_xddtunne";
    BackAnm[3] = "ANM_xddwave0";
    BackAnm[4] = "ANM_xddrainb";
    Back[0].SetAnm( ccsc, BackAnm[0], 0 );
    Back[0].Animate();
    Back[1].SetAnm( ccsc, BackAnm[1], 0 );
    Back[1].Animate();
    Back[2].SetAnm( ccsc, BackAnm[2], 0 );
    Back[3].SetAnm( ccsc, BackAnm[3], 0 );
    Back[4].SetAnm( ccsc, BackAnm[4], 0 );
    OpenAnm[0] = "ANM_xddesk01";
    Opening->SetAnm( ccsc, OpenAnm[0], 0 );
    IconAnm[0] = "ANM_xddroll1";
    IconAnm[1] = "ANM_xddroll2";
    IconAnm[2] = "ANM_xddroll3";
    IconAnm[3] = "ANM_xddroll4";
    IconAnm[4] = "ANM_xddroll5";
    IconAnm[5] = "ANM_xddroll6";
    IconAnm_ON[0] = "ANM_xddsele1";
    IconAnm_ON[1] = "ANM_xddsele2";
    IconAnm_ON[2] = "ANM_xddsele3";
    IconAnm_ON[3] = "ANM_xddsele4";
    IconAnm_ON[4] = "ANM_xddsele5";
    IconAnm_ON[5] = "ANM_xddsele6";
    for ( n = 0; n < 6; n++ )
    {
        Icon[n].SetAnm( ccsc, IconAnm[n], 0 );
        ( Icon + 6 )[n].SetAnm( ccsc, IconAnm_ON[n], 0 );
    }
    PageTitleAnm_L_O[0] = "ANM_xddl_ou1";
    PageTitleAnm_L_O[1] = "ANM_xddl_ou2";
    PageTitleAnm_L_O[2] = "ANM_xddl_ou3";
    PageTitleAnm_L_O[3] = "ANM_xddl_ou4";
    PageTitleAnm_L_O[4] = "ANM_xddl_ou5";
    PageTitleAnm_L_O[5] = "ANM_xddl_ou6";
    PageTitleAnm_R_O[0] = "ANM_xddr_ou1";
    PageTitleAnm_R_O[1] = "ANM_xddr_ou2";
    PageTitleAnm_R_O[2] = "ANM_xddr_ou3";
    PageTitleAnm_R_O[3] = "ANM_xddr_ou4";
    PageTitleAnm_R_O[4] = "ANM_xddr_ou5";
    PageTitleAnm_R_O[5] = "ANM_xddr_ou6";
    PageTitleAnm_L_I[0] = "ANM_xddl_in1";
    PageTitleAnm_L_I[1] = "ANM_xddl_in2";
    PageTitleAnm_L_I[2] = "ANM_xddl_in3";
    PageTitleAnm_L_I[3] = "ANM_xddl_in4";
    PageTitleAnm_L_I[4] = "ANM_xddl_in5";
    PageTitleAnm_L_I[5] = "ANM_xddl_in6";
    PageTitleAnm_R_I[0] = "ANM_xddr_in1";
    PageTitleAnm_R_I[1] = "ANM_xddr_in2";
    PageTitleAnm_R_I[2] = "ANM_xddr_in3";
    PageTitleAnm_R_I[3] = "ANM_xddr_in4";
    PageTitleAnm_R_I[4] = "ANM_xddr_in5";
    PageTitleAnm_R_I[5] = "ANM_xddr_in6";
    PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[0], 0 );
    PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[0], 0 );
    LogoAnm[0] = "ANM_xddlogo1";
    LogoAnm[1] = "ANM_xddlogo2";
    LogoAnm[2] = "ANM_xddlogo3";
    LogoAnm[3] = "ANM_xddlogo4";
    LogoAnm[4] = "ANM_xddlogo5";
    LogoAnm[5] = "ANM_xddlogo6";
    Logo->SetAnm( ccsc, LogoAnm[0], 0 );
    TitleLogo[0] = "ANM_xddfade1";
    TitleLogo[1] = "ANM_xddfade2";
    TitleLogo[2] = "ANM_xddfade3";
    TitleLogo[3] = "ANM_xddfade4";
    TitleLogo[4] = "ANM_xddfade5";
    TitleLogo[5] = "ANM_xddfade6";
    Title->SetAnm( ccsc, TitleLogo[0], 0 );
    MailviewAnm[0] = "ANM_xddpage2";
    MailviewAnm[1] = "ANM_xddphot0";
    for ( n = 0; n < 2; n++ )
    {
        Mailview[n].SetAnm( ccsc, MailviewAnm[n], 0 );
    }
    switch ( volumeNum )
    {
    case 0:
    case 1:
        WebnewsAnm = "ANM_xddpage3_1";
        break;
    case 2:
        WebnewsAnm = "ANM_xddpage3_2";
        break;
    case 3:
        WebnewsAnm = "ANM_xddpage3_3";
        break;
    case 4:
        WebnewsAnm = "ANM_xddpage3_4";
        break;
    }
    Webnews->SetAnm( ccsc, WebnewsAnm, 0 );
    AccesAnm = "ANM_xddpage4";
    Acces->SetAnm( ccsc, AccesAnm, 0 );
    AudioAnm = "ANM_xddpage5";
    Audio->SetAnm( ccsc, AudioAnm, 0 );
    DataAnm[0] = "ANM_xddpage6";
    DataAnm[1] = "ANM_xddsel60";
    DataAnm[2] = "ANM_xddsel61";
    DataAnm[3] = "ANM_xddsel62";
    for ( n = 0; n < 4; n++ )
    {
        Data[n].SetAnm( ccsc, DataAnm[n], 0 );
    }
    mask->SetLayer( kanjilayer );
    mask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
    mask->SetUV( 0, 0 );
    mask->SetSize( 12, 9 );
}

/*
================
Desktop_control::AddAllList
================
*/
void Desktop_control::AddAllList()
{
    NewMail = Mailer->AddMailList();
    if ( NewMail )
    {
        alpha = 0;
        infoFlg = 0;
        ccSeOn( 3 );
    }
    weber->AddHtmlList();
    acces->AddWallList();
    audio->AddWaveList();
    audio->AddStrList();
}

/*
================
Desktop_control::NewIconDraw
================
*/
void Desktop_control::NewIconDraw()
{
    float IconRot[4];
    float IconMat[4][4];
    unsigned int color;
    int tp0;
    int tp1;
    int tp2;
    int Tmpcolor;
    int tc0;
    int tc1;

    ccVu0ClearVector( IconRot );
    sceVu0UnitMatrix( IconMat );
    tp2 = 40;
    Tmpcolor = 0;
    tc0 = 128;
    tc1 = tc0 + tc0;
    if ( fl )
    {
        IconY += 4.0f * PI / tp2;
        tmpIrot += 4.0f * PI / tp2;
        if ( tmpIrot > PI )
        {
            tmpIrot -= 2.0f * PI;
        }
        if ( !( IconY < 4.0f * PI ) )
        {
            fl++;
            IconY = 0.0f;
            tmpIrot = 0.0f;
            TmpCou = 126;
        }
        if ( fl == 2 )
        {
            fl = 0;
        }
    }
    else
    {
        TmpCou--;
        if ( TmpCou == 0 )
        {
            fl = 1;
        }
    }
    if ( fl )
    {
        IconRot[0] = tmpIrot;
    }
    else
    {
        tp0 = TmpCou * 2;
        Tmpcolor = tc1 - tp0;
        if ( Tmpcolor >= tc0 )
        {
            Tmpcolor = tp0;
        }
    }
    tp1 = 255 - Tmpcolor;
    color = ( tp1 << 8 ) | 0xff0000 | tp1;
    ccDrawEnv::active->SetFogBlend( 90.0f, color );
    if ( HasNew( Mailer->NewMailNum ) )
    {
        NewIcon->SetMatrix_PosRotXYZ( IconPos[0], IconRot );
        NewIcon->Draw();
    }
    if ( HasNew( weber->NewWebNum ) )
    {
        NewIcon->SetMatrix_PosRotXYZ( IconPos[1], IconRot );
        NewIcon->Draw();
    }
    ccDrawEnv::active->ResetFogBlend();
}

/*
================
Desktop_control::DrawBack
================
*/
void Desktop_control::DrawBack()
{
    ccKanji *temp;
    int n;
    int f;
    int view2;
    int view;

    SetActiveView( *Back->cam );
    ScrBack->Draw();
    if ( acces->PhantomFlg )
    {
        acces->PhantomDrawBack();
    }
    NewIconDraw();
    if ( DrawFlg != 1 )
    {
        Back[1].Draw();
        for ( n = 2; n < 5; n++ )
        {
            view = Back[n].AnimateForward();
            Back[n].Draw();
            if ( view )
            {
                Back[n].SetAnm( ccsc, BackAnm[n], 0 );
            }
        }
        Title->Draw();
    }
    else
    {
        BackBar->Draw();
    }
    // Icon holds the six icons, then their six lit ones
    for ( n = 0; n < 6; n++ )
    {
        view2 = Icon[n].AnimateForward();
        f = ( Icon + 6 )[n].AnimateForward();
        switch ( dsel )
        {
        case 7:
            if ( n == 5 )
            {
                Icon[11].Draw();
            }
            else
            {
                Icon[n].Draw();
            }
            break;
        case 6:
            if ( n == 0 )
            {
                Icon[6].Draw();
            }
            else
            {
                Icon[n].Draw();
            }
            break;
        default:
            if ( n == dsel )
            {
                ( Icon + 6 )[dsel].Draw();
            }
            else
            {
                Icon[n].Draw();
            }
            break;
        }
    }
    if ( NewMail )
    {
        if ( infoFlg > 200 )
        {
            if ( NewMail == 1 )
            {
                temp = Mailer->InfoKanji;
                Mailer->SetA( temp, alpha );
                alpha -= 5;
            }
            if ( alpha <= 0 )
            {
                NewMail = 0;
            }
        }
        if ( infoFlg < 200 && NewMail == 1 )
        {
            if ( alpha < 128 )
            {
                alpha += 5;
                if ( alpha >= 128 )
                {
                    alpha = 128;
                }
                temp = Mailer->InfoKanji;
                Mailer->SetA( temp, alpha );
            }
        }
        infoFlg = Mailer->InfoWindow();
    }
}

/*
================
Desktop_control::DrawLogo
================
*/
int Desktop_control::DrawLogo()
{
    int Inflg;
    int Outflg;
    int Titleflg;

    Inflg = 0;
    Outflg = 0;
    Titleflg = 0;
    // each page plays its logo, then slides the old title out and the new one in; 6 and 7 are the
    // steps past either end, which wrap the page number when the pictures have played
    switch ( dsel )
    {
    case 6:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[0], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[0], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[5], 0 );
                Title->SetAnm( ccsc, TitleLogo[0], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        if ( Titleflg == 1 && Inflg == 1 && Outflg == 1 )
        {
            dsel = 0;
        }
        break;
    case 0:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[0], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[0], 0 );
                Title->SetAnm( ccsc, TitleLogo[0], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Titleflg = Title->AnimateForward();
            Outflg = 1;
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
            }
            else
            {
                return 1;
            }
        }
        else
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[0], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[1], 0 );
                Title->SetAnm( ccsc, TitleLogo[0], 0 );
                Lock = 0;
            }
            Outflg = PageTitle_OUT->AnimateForward();
            Inflg = PageTitle_IN->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_OUT->Draw();
                PageTitle_IN->Draw();
            }
            else
            {
                return 1;
            }
        }
        break;
    case 1:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[1], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[1], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[1], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[0], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                if ( StartFlg )
                {
                    PageTitle_OUT->Draw();
                }
            }
            else
            {
                return 1;
            }
        }
        else
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[1], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[1], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[2], 0 );
                Lock = 0;
            }
            Titleflg = Title->AnimateForward();
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        break;
    case 2:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[2], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[2], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[1], 0 );
                Title->SetAnm( ccsc, TitleLogo[2], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        else
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[2], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[3], 0 );
                Title->SetAnm( ccsc, TitleLogo[2], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        break;
    case 3:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[3], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[3], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[2], 0 );
                Title->SetAnm( ccsc, TitleLogo[3], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        else
        {
            if ( Lock )
            {
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[3], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[4], 0 );
                Title->SetAnm( ccsc, TitleLogo[3], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        break;
    case 4:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[4], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[4], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[4], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[3], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        else
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[4], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[4], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[5], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        break;
    case 5:
        // the original: stepping down, the sixth page shows the fifth page's two page-title pictures
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[5], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg )
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[5], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_R_I[5], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_L_O[4], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        else
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[5], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[4], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[5], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        break;
    case 7:
        if ( Lock )
        {
            Logo->SetAnm( ccsc, LogoAnm[5], 0 );
        }
        Logo->Animate();
        Logo->Draw();
        if ( LRflg != 1 )
        {
            if ( Lock )
            {
                Title->SetAnm( ccsc, TitleLogo[5], 0 );
                PageTitle_IN->SetAnm( ccsc, PageTitleAnm_L_I[5], 0 );
                PageTitle_OUT->SetAnm( ccsc, PageTitleAnm_R_O[0], 0 );
                Lock = 0;
            }
            Inflg = PageTitle_IN->AnimateForward();
            Outflg = PageTitle_OUT->AnimateForward();
            Titleflg = Title->AnimateForward();
            if ( DrawFlg != 1 )
            {
                PageTitle_IN->Draw();
                PageTitle_OUT->Draw();
            }
            else
            {
                return 1;
            }
        }
        if ( Titleflg == 1 && Inflg == 1 && Outflg == 1 )
        {
            dsel = 5;
        }
        break;
    }
    if ( Titleflg == 1 && Inflg == 1 && Outflg == 1 )
    {
        StartFlg = 1;
        return 1;
    }
    PageTitle_IN->frameSpd = 768;
    PageTitle_OUT->frameSpd = 768;
    Title->frameSpd = 768;
    return 0;
}

/*
================
Desktop_control::DrawMailer
================
*/
void Desktop_control::DrawMailer()
{
    int view;

    DrawBack();
    Logo->Draw();
    view = Mailview->AnimateForward();
}

/*
================
Desktop_control::DrawWebnews
================
*/
void Desktop_control::DrawWebnews( int  )
{
    int view;

    DrawBack();
    Logo->Draw();
    view = Webnews->AnimateForward();
    if ( weber->PreMode == 3 )
    {
        Webnews->Draw();
    }
    Webnews->Draw();
    if ( view )
    {
        Webnews->SetAnm( ccsc, WebnewsAnm, 0 );
    }
}

/*
================
Desktop_control::DrawAccess
================
*/
void Desktop_control::DrawAccess()
{
    int view;

    DrawBack();
    Logo->Draw();
    view = Acces->AnimateForward();
    Acces->Draw();
    if ( view )
    {
        Acces->SetAnm( ccsc, AccesAnm, 0 );
    }
}

/*
================
Desktop_control::DrawAudio
================
*/
void Desktop_control::DrawAudio()
{
    int view;

    DrawBack();
    Logo->Draw();
    view = Audio->AnimateForward();
    Audio->Draw();
    if ( view )
    {
        Audio->SetAnm( ccsc, AudioAnm, 0 );
    }
}

/*
================
Desktop_control::DrawData
================
*/
void Desktop_control::DrawData()
{
    int view;

    DrawBack();
    Logo->Draw();
    view = Data->AnimateForward();
    Data->Draw();
    if ( view )
    {
        Data->SetAnm( ccsc, DataAnm[0], 0 );
    }
}

// __sinit_desktopMode.cpp: the compiler's static initializer for this unit's globals


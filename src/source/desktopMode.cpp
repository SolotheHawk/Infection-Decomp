// desktopMode.cpp -- the desktop screen: its icons, page titles and the applications they open

#include "source/desktopMode.h"
#include "source/desktop.h"
#include "source/savedata.h"
#include "source/acces.h"
#include "source/audio.h"
#include "source/mailer.h"
#include "source/webnews.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/namemsg.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/stream.h"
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
                            game->enableReset = 0;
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
#ifdef NON_MATCHING // 00401020 ChooseMode__15Desktop_controlFv
void Desktop_control::ChooseMode()
{
    int No;                                  // v0
    int fn;                                  // v0
    int exitFlg;                             // s0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 004015c0 SetStream__15Desktop_controlFP8ccStream
void Desktop_control::SetStream( ccStream *ccsc1 )
{
    int n;                                   // s0
    // TODO
}
#endif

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
        IconY += 12.566371f / tp2;
        tmpIrot += 12.566371f / tp2;
        if ( tmpIrot > 3.14159265f )
        {
            tmpIrot -= 6.2831853f;
        }
        if ( !( IconY < 12.566371f ) )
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
#ifdef NON_MATCHING // 00402300 DrawBack__15Desktop_controlFv
void Desktop_control::DrawBack()
{
    ccKanji *temp;                           // v0
    int n;                                   // s0
    int f;                                   // v0
    int view2;                               // v0
    int view;                                // v0
    // TODO
}
#endif

/*
================
Desktop_control::DrawLogo
================
*/
#ifdef NON_MATCHING // 00402690 DrawLogo__15Desktop_controlFv
int Desktop_control::DrawLogo()
{
    int Titleflg;                            // s2
    int Outflg;                              // s1
    int Inflg;                               // s0
    // TODO
}
#endif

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


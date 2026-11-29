// toppage.cpp -- the top page overlay: the title screen's menu thread (enter, command select, exit, BBS)

#include "source/toppage.h"
#include "source/bbs.h"
#include "source/camera.h"
#include "source/evmng.h"
#include "source/filelib.h"
#include "source/mcard.h"
#include "source/mother.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/fade.h"
#include "source/stream.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

// the top page's menu models, one file per volume's screen is picked by _ChangeMode
static ccFileList toppageFileList[] =
{
    { 4, "XDTTOPEN0.CCS" },
    { -1, 0 },
};

static int g_TP_pushFlag;    // ccIsKeyRepeat: the key was pressed and not yet released
static int g_TP_pushCntr;    // ccIsKeyRepeat: frames the key has been held

/*
================
ccAddRequestFileListToppage
================
*/
void ccAddRequestFileListToppage()
{
    ccAddFileList( toppageFileList );
}

/*
================
ccThToppageDelete
================
*/
void ccThToppageDelete( void *data )
{
    delete (ccThToppageCtrl *)data;
}

/*
================
ccThToppage
================
*/
void ccThToppage( void *data )
{
    ccThToppageCtrl *tc;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "TOPPAGE";
    ccLayer::active = &sysLayer;
    tc = new ccThToppageCtrl;
    tsm->func = ccThToppageDelete;
    tsm->tmng = tc;
    ccSetBGColor( ccSys, 0 );
    do
    {
        tsm->Breath( 1 );
        tc->Main();
    } while ( tc->m_exit == 0 );
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}

/*
================
ccThToppageCtrl::ccThToppageCtrl
================
*/
ccThToppageCtrl::ccThToppageCtrl()
{
    m_anmEnter = new ccAnm;
    m_anmNeutral = new ccAnm;
    m_anmLogin = new ccAnm;
    m_anmBBS = new ccAnm;
    m_anmQuit = new ccAnm;
    m_anmCamera = new ccAnm;
    m_anmCommand = 0;
    m_anmBBSNew = new ccAnm;
    m_anmNew = new ccAnm;
    m_bc = new ccThBBSCtrl;
    m_bc->Init( this );
    m_exit = 0;
    Init();
    _ChangeMode( 0 );
    _SetCommand( 0 );
}

/*
================
ccThToppageCtrl::~ccThToppageCtrl
================
*/
ccThToppageCtrl::~ccThToppageCtrl()
{
    delete m_anmEnter;
    delete m_anmNeutral;
    delete m_anmLogin;
    delete m_anmBBS;
    delete m_anmQuit;
    delete m_anmCamera;
    delete m_anmBBSNew;
    delete m_anmNew;
    delete m_bc;
}

/*
================
ccThToppageCtrl::Init
================
*/
void ccThToppageCtrl::Init()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "xdttopen0" );
    m_anmEnter->SetAnm( ccsc, "ANM_xdttopst", 0 );
    m_anmNeutral->SetAnm( ccsc, "ANM_xdttop1a", 0 );
    m_anmLogin->SetAnm( ccsc, "ANM_xdtlog1a", 0 );
    m_anmBBS->SetAnm( ccsc, "ANM_xdtbbs1a", 0 );
    m_anmBBSNew->SetAnm( ccsc, "ANM_xdtbbs2a", 0 );
    m_anmNew->SetAnm( ccsc, "ANM_xdtnew1a", 0 );
    m_anmQuit->SetAnm( ccsc, "ANM_xdtqui1a", 0 );
    m_anmCamera->SetAnm( ccsc, "ANM_xdtcame0", 0 );
    m_anmCamera->Animate();
}

/*
================
ccThToppageCtrl::_ChangeMode
================
*/
void ccThToppageCtrl::_ChangeMode( int mode )
{
    int cmnd;
    ccStream *ccsc;

    m_mode = mode;
    m_actProccess = 0;
    m_actCount = 0;
    char *nameTbl[4] = { "ANM_xdttop1a", "ANM_xdttop2a", "ANM_xdttop3a", "ANM_xdttop4a" };
    ccsc = ccStream::GetCCSAdrs( "xdttopen0" );
    m_anmNeutral->SetAnm( ccStream::GetCCSAdrs( "xdttopen0" ), nameTbl[volumeNum - 1], 0 );
    if ( mode == 1 )
    {
        cmnd = m_bc->CheckNewMessage();
        if ( cmnd )
        {
            m_bBBSNew = 1;
        }
        else
        {
            m_bBBSNew = 0;
        }
    }
    else if ( mode == 2 )
    {
        if ( m_cmd != 1 )
        {
            ccSoundFadeOut();
        }
        scFadeDef->EntryFlash2( 30, 1, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f );
    }
}

/*
================
ccThToppageCtrl::_SetCommand
================
*/
void ccThToppageCtrl::_SetCommand( int cmd )
{
    m_cmd = cmd;
    switch ( cmd )
    {
    case 0:
        m_anmCommand = m_anmLogin;
        break;
    case 1:
        if ( m_bBBSNew )
        {
            m_anmCommand = m_anmBBSNew;
        }
        else
        {
            m_anmCommand = m_anmBBS;
        }
        break;
    case 2:
        m_anmCommand = m_anmQuit;
        break;
    }
}

/*
================
ccThToppageCtrl::Main
================
*/
void ccThToppageCtrl::Main()
{
    ccAnm *anm;

    anm = m_anmCamera;
    ccLayer::SetActiveView( *anm->cam );
    switch ( m_mode )
    {
    case 0:
        _Enter();
        break;
    case 1:
        _Normal();
        break;
    case 2:
        _Exit();
        break;
    case 3:
        _BBS();
        break;
    }
}

/*
================
ccThToppageCtrl::_Enter
================
*/
void ccThToppageCtrl::_Enter()
{
    unsigned int cnt;
    int anmEnd;

    anmEnd = m_anmEnter->AnimateForward();
    m_anmEnter->Draw();
    cnt = m_anmEnter->frameNow;
    if ( cnt == 1 )
    {
        ccSeOn( 9 );
    }
    else if ( cnt == 60 )
    {
        ccSeOn( 10 );
    }
    else if ( anmEnd != 0 || ( ccSys->pad[0].push & saveData->assignPADcancel ) ) // pad is named in the retail debug info
    {
        scFadeDef->EntryFlash( 30, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
        _ChangeMode( 1 );
    }
}

/*
================
ccThToppageCtrl::_Normal
================
*/
void ccThToppageCtrl::_Normal()
{
    ccAnm *anm;
    int tsel;

    anm = m_anmNeutral;
    anm->Animate();
    anm->Draw();
    tsel = m_cmd;
    if ( ccIsKeyRepeat( 0x1000, 6 ) )
    {
        ccSeOn( 6 );
        tsel--;
    }
    if ( ccIsKeyRepeat( 0x4000, 6 ) )
    {
        ccSeOn( 6 );
        tsel++;
    }
    if ( tsel < 0 )
    {
        tsel = 2;
    }
    else if ( tsel > 2 )
    {
        tsel = 0;
    }
    _SetCommand( tsel );
    if ( ccSys->pad[0].push & saveData->assignPADok ) // pad is named in the retail debug info
    {
        if ( eventMng->CheckOperate( tsel + 6, 0 ) && eventMng->CheckOperate( tsel + 25, 0 ) )
        {
            if ( tsel == 0 )
            {
                ccSeOn( 13 );
            }
            else
            {
                ccSeOn( 4 );
            }
            _ChangeMode( 2 );
            if ( tsel == 0 || tsel == 2 )
            {
                game->enableReset = 0;
            }
        }
    }
    m_anmCommand->Animate();
    m_anmCommand->Draw();
    if ( m_bBBSNew )
    {
        m_anmNew->Animate();
        m_anmNew->Draw();
    }
}

/*
================
ccThToppageCtrl::_Exit
================
*/
void ccThToppageCtrl::_Exit()
{
    m_anmNeutral->Animate();
    m_anmNeutral->Draw();
    m_anmCommand->Animate();
    m_anmCommand->Draw();
    if ( m_bBBSNew )
    {
        m_anmNew->Animate();
        m_anmNew->Draw();
    }
    if ( m_actCount++ >= 30 )
    {
        switch ( m_cmd )
        {
        case 0:
            game->ChangeRequest( 5, 8 );
            game->ChangeArea( 0, saveData->lastTown );
            break;
        case 2:
            game->ChangeRequest( 3, 7 );
            break;
        case 1:
            _ChangeMode( 3 );
            m_bc->Init( this );
            break;
        }
    }
}

/*
================
ccThToppageCtrl::_BBS
================
*/
#ifdef NON_MATCHING // 004014f0 _BBS__15ccThToppageCtrlFv: class register/schedule, size or frame differs (22 of 108 words, words 107/108): retail fills the mtc1 stall of the EntryFlash arguments with lui/mtc1 (as _Enter does), ours leaves a nop; a static inline helper around the call fixes the size but swaps the sx/sy constants
void ccThToppageCtrl::_BBS()
{
    if ( m_bc && m_bc->m_initialized )
    {
        m_bc->DrawBBS();
        if ( m_bc->m_exit )
        {
            Init();
            _ChangeMode( 1 );
            scFadeDef->EntryFlash( 30, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
        }
    }
}
#endif

/*
================
ccIsKeyRepeat
================
*/
unsigned char ccIsKeyRepeat( unsigned int key, unsigned int interval )
{
    if ( ccSys->pad[0].push & key ) // pad is named in the retail debug info
    {
        g_TP_pushFlag = 1;
        return 1;
    }
    if ( ccSys->pad[0].unpush & key ) // pad is named in the retail debug info
    {
        g_TP_pushFlag = 0;
        return 0;
    }
    if ( ccSys->pad[0].repeat & key ) // pad is named in the retail debug info
    {
        g_TP_pushCntr++;
        if ( g_TP_pushCntr == interval )
        {
            g_TP_pushCntr = 0;
            return 1;
        }
    }
    return 0;
}

// mother.cpp -- the mother thread: game state requests, the pause screen and the scene setup

#include "source/camera.h"
#include "source/mother.h"
#include "source/sdmng.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/stream.h"
#include "source/opening.h"
#include "source/mwUtils_PS2.h"
#include "source/sndSYS.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "source/filelib.h"
#include "source/demo.h"
#include "source/desktop.h"
#include "source/entctrl.h"
#include "source/evmng.h"
#include "source/pgbreed.h"
#include "source/spc.h"
#include "source/party.h"
#include "source/toppage.h"
#include "source/particle.h"
#include "source/effect.h"
#include "source/skill.h"
#include "source/menu.h"
#include "source/gamectrl.h"
#include "source/hit.h"
#include "source/calc.h"
#include "source/world_man.h"

/*
================
SetFontAlpha

invented name: sets the font's first vertex alpha
(retail inlines it; it belongs to ccSprite)
================
*/
static inline void SetFontAlpha( ccFont *f, int a )
{
    f->color[0][1] = ( f->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
}

// invented name: retail sets the sound system's start flag through an inline helper (it belongs to ccSound)
static inline void SetGameStart( ccSound *snd, int f )
{
    snd->gameStart = f;
}

// invented name: the world manager's event area lookup (retail loads the area number before the manager)
static inline EVENTAREA_INFO *GetAreaInfo( int n )
{
    return worldman->GetEventAreaInfo( n );
}

static ccFileList cmnFileList[7] =
{
    { 0, "XASC00.CCS" },
    { 0, "XNOTE.CCS" },
    { 0, "XDL_LOAD.CCS" },
    { 0, "XDL_TIT.CCS" },
    { 0, "XALLOW0.CCS" },
    { 1, "XWINDOW.CCS" },
    { -1, 0 },
};

static ccFileList gcmnFileList[32] =
{
    { 1, "XWIN_BG.CCS" },
    { 5, "XWIN_VIR.CCS" },
    { 5, "XWIN_F00.CCS" },
    { 9, "CTU1BODY.CCS" },
    { 6, "DRAIN.CCS" },
    { 6, "PARTICLE.CCS" },
    { 6, "X104.CCS" },
    { 6, "X204.CCS" },
    { 6, "X304.CCS" },
    { 6, "X404.CCS" },
    { 6, "X504.CCS" },
    { 6, "X604.CCS" },
    { 6, "X704.CCS" },
    { 6, "X703.CCS" },
    { 6, "X705.CCS" },
    { 6, "X706.CCS" },
    { 8, "ctu0ski2" },
    { 8, "ctu0ski3" },
    { 8, "ctu0ski4" },
    { 8, "cbu0ski2" },
    { 8, "cbu0ski3" },
    { 8, "cbu0ski4" },
    { 8, "cha0ski2" },
    { 8, "cha0ski3" },
    { 8, "cha0ski4" },
    { 8, "cla0ski2" },
    { 8, "cla0ski3" },
    { 8, "cla0ski4" },
    { 8, "chb0ski2" },
    { 8, "chb0ski3" },
    { 8, "chb0ski4" },
    { -1, 0 },
};

// single-entry file lists, one stream file each
ccFileList strcmnFileList = { 1, "STR8000E.CCS" };
ccFileList datadrainFileList = { 1, "STR8001E.CCS" };
ccFileList happyakuyujunFileList = { 1, "STR8800E.CCS" };

/*
================
ccGame::Init
================
*/
void ccGame::Init()
{
    status = 0;
    request[0] = 0;
    request[1] = 0;
    request[2] = 0;
    request[3] = 0;
    setupMode = 0;
    gameCnt[0] = 0;
    gameCnt[1] = 0;
    gameCnt[2] = 0;
    gameCntTotal = 0;
    gameCntStop = 0;
    areaLevel = 0;
    pauseFlag = 0;
    enableReset = 0;
    InitScene();
}

/*
================
ccGame::ChangeRequest
================
*/
void ccGame::ChangeRequest( int num, int sf )
{
    int i;
    for ( i = 0; i < 4; i++ )
    {
        if ( request[i] == 0 )
        {
            request[i] = num;
            break;
        }
    }
    if ( num != 6 )
    {
        InitScene();
    }
    ccSnd->gameInterrupt();
    gameCnt[0] = 0;
    if ( CheckSceneReplace() )
    {
        gameCnt[1] = 0;
    }
    if ( areaPrev == 0 || areaPrev == -1 )
    {
        gameCnt[2] = 0;
    }
    ccDisableThEvent();
    if ( sf == 7 )
    {
        StopFlip();
    }
}

/*
================
ccGame::InitScene
================
*/
void ccGame::InitScene()
{
    area = -1;
    areaPrev = -1;
    server = -1;
    town = -1;
    field = -1;
    dungeon = -1;
    floor = -1;
    block = -1;
    serverPrev = -1;
    townPrev = -1;
    fieldPrev = -1;
    dungeonPrev = -1;
    floorPrev = -1;
    blockPrev = -1;
    inBattle = 0;
    inBattleCnt = 0;
    inBattleDist = 2200.0f;
}

/*
================
ccGame::ChangeScene
================
*/
void ccGame::ChangeScene( int a, int t, int fd, int d, int f, int b )
{
    int town2server[8] = { 0, 1, 2, 3, 4, 0, 1, 2 };

    townPrev = town;
    if ( t >= -1 )
    {
        town = t;
        saveData->lastTown = t;
    }
    serverPrev = server;
    if ( town >= 0 )
    {
        server = town2server[town];
    }
    fieldPrev = field;
    if ( fd >= -1 )
    {
        field = fd;
    }
    dungeonPrev = dungeon;
    if ( d >= -1 )
    {
        dungeon = d;
    }
    floorPrev = floor;
    if ( f >= -1 )
    {
        floor = f;
    }
    blockPrev = block;
    if ( b >= -1 )
    {
        block = b;
    }
    areaPrev = area;
    if ( a >= -1 )
    {
        area = a;
    }
    inBattle = 0;
    inBattleCnt = 0;
    inBattleDist = 2200.0f;
    ChangeRequest( 6, 7 );
}

/*
================
ccGame::ChangeArea
================
*/
void ccGame::ChangeArea( int a, int n )
{
    switch ( a )
    {
    case 0:
        ChangeScene( 0, n, -1, -1, -1, -1 );
        break;
    case 1:
        ChangeScene( 1, -2, n, -1, -1, -1 );
        break;
    case 2:
        ChangeScene( 2, -2, -2, n, 0, 0 );
        break;
    default:
        ChangeScene( 0, 0, -1, -1, -1, -1 );
        break;
    }
}

/*
================
ccGame::CheckSceneReplace
================
*/
int ccGame::CheckSceneReplace()
{
    if ( CompArea() == 0 )
    {
        return 1;
    }
    if ( CompTown() == 0 )
    {
        return 1;
    }
    if ( CompField() == 0 )
    {
        return 1;
    }
    return CompDungeon() == 0;
}

/*
================
ccGame::CompArea
================
*/
int ccGame::CompArea()
{
    int ret;

    ret = 0;
    if ( area == areaPrev )
    {
        ret = 1;
    }
    return ret;
}

/*
================
ccGame::CompTown
================
*/
int ccGame::CompTown()
{
    int ret;

    ret = 0;
    if ( town == townPrev )
    {
        ret = 1;
    }
    return ret;
}

/*
================
ccGame::CompField
================
*/
int ccGame::CompField()
{
    int ret;

    ret = 0;
    if ( field == fieldPrev )
    {
        ret = 1;
    }
    return ret;
}

/*
================
ccGame::CompDungeon
================
*/
int ccGame::CompDungeon()
{
    int ret;

    ret = 0;
    if ( dungeon == dungeonPrev )
    {
        ret = 1;
    }
    return ret;
}

/*
================
ccGame::SetInBattle
================
*/
void ccGame::SetInBattle( int n )
{
    if ( inBattleCnt <= 0 )
    {
        if ( inBattle != n )
        {
            inBattleCnt = 60;
            if ( inBattle == 1 && n == 0 )
            {
                n = 2;
            }
            inBattle = n;
        }
    }
    else
    {
        inBattleCnt--;
    }
}

/*
================
ccResetPlayTime
================
*/
void ccResetPlayTime()
{
    if ( game )
    {
        game->gameCnt[0] = 0;
        game->gameCnt[1] = 0;
        game->gameCnt[2] = 0;
        game->gameCntTotal = 0;
        saveData->playTime = 0;
    }
}


/*
================
ccAddPlayTime
================
*/
void ccAddPlayTime()
{
    if ( game && game->gameCntStop == 0 )
    {
        game->AddCnt( 0 );
        game->AddCnt( 1 );
        game->AddCnt( 2 );
        game->AddCntTotal();
        saveData->playTime += ccSys->GetFrameRate();
        if ( saveData->playTime > PLAYTIME_MAX )
        {
            saveData->playTime = PLAYTIME_MAX;
        }
    }
}

/*
================
ccThMotherDelete
================
*/
static void ccThMotherDelete( void * )
{
    if ( game )
    {
        game->Release();
    }
    delete saveData;
    delete saveSys;
    delete eventMng;
}

// invented name: the pad status as a 0 or 1 value (it belongs to ccPad)
static inline int PadOn( ccPad *p )
{
    if ( p->status )
    {
        return 1;
    }
    return 0;
}

// invented name: the font's drawn size as a multiple of its source size (it belongs to ccSprite)
static inline void SetFontCell( ccFont *f, float w, float h )
{
    f->dx = w * f->sx;
    f->dy = h * f->sy;
}

static void ccSetupDemo();
static void ccSetupDesktop();
static void ccSetupToppage();
static void ccSetupNewGame();
static void ccSetupGameCtrl();

/*
================
ccThMother
================
*/
#ifdef NON_MATCHING // 00167940 ccThMother__FPv OPEN: 74 of 444 words, register/schedule: the pad status tests retail materializes with movn (ours movz), the join after the stillLayer clamp gets a nop retail lacks, MakePacketStr loads font before the string; the EntryFade float order is the uninitialized byte (constants 1,2,3,4: 64 words with it)
void ccThMother( void *data )
{
    ccTscb *tsm;
    int fn;
    ccFont *fb;
    ccTscb *evTscb;

    tsm = (ccTscb *)data;
    tsm->name = "MOTHER";
    tsm->mask |= 3;
    tsm->func = ccThMotherDelete;
    tsm->tmng = 0;
    ccSetFileListCmn();
    ccLoadResourceFL();
    fontSetup();
    ccStartThread( ccSoundMain, 112, 4096 );
    tsm->Breath( 1 );
    ccSndSysWait();
    ccSetFileListGcmn();
    ccLoadResourceFL();
    game = new ccGame;
    saveSys = new ccSaveSys;
    saveData = new ccSaveData;
    eventMng = new ccEvent;
    evTscb = ccStartThread( (void (*)(void *))ccThEvent, 32, 4096 );
    tsm->Breath( 1 );
restart:
    ccAllSoundOff();
    game->SetStatus( 0 );
    game->OnFlip();
    ccDeleteAllThread();
    ccSetBGColor( ccSys, 0 );
    cc3d->Reset();
    tsm->Breath( 2 );
    font = fontDef;
    SetFontAlpha( font, 128 );
    scFadeDef->Init();
    ccSys->SetFrameRate( 1 );
    ccSetFileListGcmn();
    ccFileExistCheck( 0 );
    game->Init();
    saveData->Init( 1 );
    eventMng->Init();
    ccStartEvent( 1, 0 );
    game->ChangeRequest( 2, 7 );
    for ( ;; )
    {
        switch ( game->PopRequest() )
        {
        case 1:
            goto restart;
        case 2:
            ccSetupDemo();
            break;
        case 3:
            ccSetupDesktop();
            break;
        case 4:
            ccSetupToppage();
            break;
        case 5:
            ccSetupNewGame();
            break;
        case 6:
            ccSetupGameCtrl();
            break;
        case 0x1000:
            game->OnFlip();
            ccDeleteAllThread();
            break;
        default:
            if ( eventMng->enablePhase >= 4 && game->pauseFlag == 0 && !PadOn( &ccSys->pad[0] ) )
            {
                game->StopFlip();
                evTscb->mask &= ~2;
                ccSleepThread( evTscb );
                fn = game->fade->EntryFade( 1, 0, 0x58000000, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT );
                for ( ;; )
                {
                    game->fade->SendPacket();
                    fb = font;
                    font = fontSys;
                    font->SetType( 1 );
                    SetFontAlpha( font, 128 );
                    SetFontCell( font, 16.0f, 10.0f );
                    SetFontColor( font, 20 );
                    font->MakePacketStr( "P A U S E", 0 );
                    font->SetType( 0 );
                    if ( PadOn( &ccSys->pad[0] ) )
                    {
                        SetFontCell( font, 18.0f, 16.0f );
                        font->MakePacketStr( "START button: Retun to game", 0 );
                        SetFontColor( font, 7 );
                        if ( ccSys->pad[0].push & 0x800 )
                        {
                            break;
                        }
                    }
                    font = fb;
                    tsm->Breath( 1 );
                }
                game->fade->DeleteFade( fn );
                game->CloseFade();
                ccWakeThread( evTscb );
                evTscb->mask |= 2;
            }
            break;
        }
        tsm->Breath( 1 );
    }
}
#endif

static void ccThLoadOverlay( ccTscb *tsm );

/*
================
ccLoadOverlay
================
*/
int ccLoadOverlay( int num, char *fn )
{
    ccTscb *tsm;
    int ret;
    int i = 0;                               // the debug info records i; nothing reads it

    tsm = ccStartThread( (void (*)(void *))ccThLoadOverlay, 17, 3072 );
    tsm->param[0] = num;
    tsm->param[1] = (int)fn;
    tsm->param[2] = 1;
    while ( tsm->param[2] != 0 )
    {
        ccBreathThread( 1 );
    }
    ret = tsm->param[3];
    ccDeleteThread( tsm );
    return ret;
}

/*
================
ccThLoadOverlay
================
*/
static void ccThLoadOverlay( ccTscb *tsm )
{
    int ret;
    int num;
    char *fn;

    num = tsm->param[0] - 1;
    fn = (char *)tsm->param[1];
    tsm->name = "Overlay";
    tsm->mask |= 4;
    do
    {
        ret = mwLoadOverlay( fn, overlay_tbl[num] );
    } while ( ret == 0 );
    tsm->param[3] = ret;
    tsm->param[2] = 0;
    for ( ;; )
    {
        tsm->Breath( 1 );
    }
}

/*
================
ccSetupDemo
================
*/
static void ccSetupDemo()
{
    ccAllSoundOff();
    game->enableReset = 0;
    game->SetStatus( 1 );
    game->OnFlip();
    ccDeleteAllThread();
    ccSetBGColor( ccSys, 0 );
    cc3d->Reset();
    ccBreathThread( 2 );
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    SetFontAlpha( font, 128 );
    scFadeDef->Init();
    ccSys->SetFrameRate( 1 );
    ccSndSQLoad( 7 );
    ccLoadOverlay( 1, "cdrom0:\\DATA\\DEMO.PRG" );
    saveData->NewGame( 1 );
    ccSetFileListDemo();
    ccLoadResourceFL();
    ccStartThread( ccThDemo, 33, 4096 );
    ccStartThread( ccThDtMenu, 33, 4096 );
    ccSndBgmCtrl();
}

/*
================
ccSetupDesktop
================
*/
static void ccSetupDesktop()
{
    game->enableReset = 0;
    game->SetStatus( 2 );
    game->OnFlip();
    ccDeleteAllThread();
    ccSetBGColor( ccSys, 0 );
    cc3d->Reset();
    ccBreathThread( 2 );
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    SetFontAlpha( font, 128 );
    scFadeDef->Init();
    ccStartThEvent();
    ccEnableThEvent( 0 );
    if ( game->request[0] == 0 )
    {
        ccLoadOverlay( 1, "cdrom0:\\DATA\\DESKTOP.PRG" );
        ccSetFileListDesktop();
        ccFileExistCheck( 0 );
        ccAllSoundOff();
        ccEnableThEvent( 2 );
        if ( game->request[0] == 0 )
        {
            ccSndChangeData( &Wave[saveData->dtBgm], -1 );
            ccLoadResourceFL();
            ccSys->SetFrameRate( 1 );
            game->SetEnableReset( 1 );
            ccStartThread( ccThDtMenu, 33, 4096 );
            ccStartThread( ccThDesktop, 33, 16384 );
            ccEnableThEvent( 4 );
            if ( game->request[0] == 0 )
            {
                scFadeDef->Init();
                SetGameStart( ccSnd, 1 );
                ccSndBgmCtrl();
            }
        }
    }
}

/*
================
ccSetupToppage
================
*/
static void ccSetupToppage()
{
    game->enableReset = 0;
    game->SetStatus( 3 );
    game->OnFlip();
    ccDeleteAllThread();
    ccSetBGColor( ccSys, 0 );
    cc3d->Reset();
    ccBreathThread( 2 );
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    SetFontAlpha( font, 128 );
    scFadeDef->Init();
    ccStartThEvent();
    ccEnableThEvent( 0 );
    if ( game->request[0] == 0 )
    {
        ccLoadOverlay( 1, "cdrom0:\\DATA\\TOPPAGE.PRG" );
        ccSetFileListToppage();
        ccFileExistCheck( 0 );
        ccEnableThEvent( 2 );
        if ( game->request[0] == 0 )
        {
            ccAllSoundOff();
            ccSndSQLoad( 0 );
            ccLoadResourceFL();
            ccSys->SetFrameRate( 1 );
            game->SetEnableReset( 1 );
            ccStartThread( ccThDtMenu, 33, 4096 );
            ccStartThread( ccThToppage, 33, 2048 );
            ccEnableThEvent( 4 );
            if ( game->request[0] == 0 )
            {
                scFadeDef->Init();
                SetGameStart( ccSnd, 1 );
                ccSndBgmCtrl();
            }
        }
    }
}

/*
================
ccSetupNewGame
================
*/
static void ccSetupNewGame()
{
    ccAllSoundOff();
    game->SetStatus( 4 );
    game->OnFlip();
    ccDeleteAllThread();
    ccSetBGColor( ccSys, 0 );
    cc3d->Reset();
    ccBreathThread( 2 );
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    SetFontAlpha( font, 128 );
    scFadeDef->Init();
    ccLoadOverlay( 1, "cdrom0:\\DATA\\GCMN.PRG" );
    ccSys->SetFrameRate( 2 );
    saveData->InitSpcParam();
    if ( saveData->newGameFlag != 1 )
    {
        saveData->newGameFlag = 1;
    }
    saveData->SetSpcBaseMsg();
    worldman->Init();
    ccSpcManager.Initialise();
    ccPartyManager.InitParty();
    cameraInit( 0 );
}

/*
================
ccSetupGameCtrl
================
*/
#ifdef NON_MATCHING // 00168960 ccSetupGameCtrl__Fv OPEN: 543 of 784 words, register/schedule: one word shifts the rest; retail loads game after the EntryFade float arguments (a nop fills the mtc1 hazard slot), ours fills it with the load; every other word agrees
static void ccSetupGameCtrl()
{
    EVENTAREA_INFO *info;
    int area;
    ccTscb *tscb;
    int fn;

    if ( game->SceneChanged() )
    {
        ccSoundFadeOut();
    }
    game->enableReset = 0;
    ccStoreSpcCondition();
    fn = game->fade->EntryFade( 10, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f );
    while ( game->fade->CheckFade( fn ) )
    {
        game->fade->SendPacket();
        ccBreathThread( 1 );
    }
    if ( game->SceneChanged() )
    {
        ccAllSoundOff();
    }
    else
    {
        ccEvVoiceStop();
    }
    game->SetStatus( 5 );
    game->OnFlip();
    ccDeleteAllThread();
    ccSetBGColor( ccSys, 0 );
    game->fade->SendPacket();
    ccBreathThread( 1 );
    game->fade->SendPacket();
    ccBreathThread( 1 );
    game->inBattle = 0;
    game->inBattleCnt = 0;
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    SetFontAlpha( font, 128 );
    scFadeDef->Init();
    ccInitRand();
    ccStartThEvent();
    worldman->SetEventData();
    ccEnableThEvent( 0 );
    if ( game->request[0] == 0 )
    {
        area = game->area;
        switch ( area )
        {
        case 0:
            if ( game->SceneChanged() )
            {
                if ( game->areaPrev != 0 )
                {
                    saveData->SetSpcItemTown();
                }
                saveData->SetTradeItemTown();
            }
            ccSetFileListTown();
            break;
        case 1:
            if ( game->SceneChanged() && game->areaPrev == 0 )
            {
                saveData->SetTradeItemTown();
            }
            fieldSel();
            ccSetFileListField();
            break;
        case 2:
            if ( game->SceneChanged() && game->areaPrev == 0 )
            {
                saveData->SetTradeItemTown();
            }
            dungeonSel();
            ccSetFileListDungeon();
            break;
        }
        ccFileExistCheck( 0 );
        ccEnableThEvent( 2 );
        if ( game->request[0] == 0 )
        {
            switch ( area )
            {
            case 0:
                if ( game->SceneChanged() )
                {
                    ccSndSQLoad( 2 );
                }
                break;
            case 1:
                if ( game->SceneChanged() )
                {
                    info = GetAreaInfo( game->field );
                    if ( game->field != 0 && info->model == 1 )
                    {
                        ccSndSQLoad( 5 );
                    }
                    else
                    {
                        ccSndSQLoad( 3 );
                    }
                }
                break;
            case 2:
                if ( game->SceneChanged() )
                {
                    ccSndSQLoad( 4 );
                }
                else if ( worldman->specialRoom >= 0 )
                {
                    ccSndSQLoad( 5 );
                }
                break;
            }
            if ( game->setupMode )
            {
                tscb = ccStartThread( (void (*)(void *))ccThExecuteStream, 65, 4096 );
                tscb->param[0] = 107;
                ccBreathThread( 1 );
                while ( strPtr == 0 )
                {
                    ccBreathThread( 1 );
                }
                for ( ;; )
                {
                    if ( strPtr == 0 || strPtr->CheckPause() )
                    {
                        break;
                    }
                    ccBreathThread( 1 );
                }
            }
            ccLoadResourceFL();
            if ( game->setupMode && strPtr )
            {
                strPtr->ResetPause();
                while ( tscb->param[0] != -1 )
                {
                    ccBreathThread( 1 );
                }
                ccDeleteThread( tscb );
            }
            game->SetEnableReset( 1 );
            initHitCheck();
            ccStartThread( (void (*)(void *))ccThGameCtrl, 33, 2048 );
            ccStartThread( ccThMenu, 34, 8192 );
            ccBreathThread( 1 );
            ccStartThread( ccThEntryCtrl, 64, 4096 );
            ccStartThread( ccThFieldDisp, 96, 4096 );
            ccStartThread( ccThCamera, 40, 2048 );
            ccStartThread( ccThSpc, 48, 2048 );
            if ( area != 0 )
            {
                ccStartThread( ccThSkill, 82, 4096 );
            }
            ccStartThread( ccThEffect, 80, 4096 );
            tscb = ccStartThread( ccThParticle, 98, 2048 );
            tscb->param[0] = 0;
            worldman->GO( area );
            ccGetStartPositions( 1, 2, 3 );
            rebootSpcManager();
            ccEnableThEvent( 4 );
            if ( game->request[0] == 0 )
            {
                SetGameStart( ccSnd, 1 );
                game->fade->ContinueFade( fn, 10, 0 );
                while ( game->fade->CheckFade( fn ) )
                {
                    game->fade->SendPacket();
                    ccBreathThread( 1 );
                }
                game->fade->DeleteFade( fn );
                game->setupMode = 0;
                scFadeDef->Init();
                ccSndBgmCtrl();
            }
        }
    }
}
#endif

/*
================
ccThExecuteStream
================
*/
void ccThExecuteStream( ccTscb *tscb )
{
    tscb->name = "EXECUTE STREAM";
    if ( tscb->param[0] == 107 )
    {
        ccRequestLoadStreamGateHack( tscb->param[0], game->GetTown(), game->GetField() );
    }
    else
    {
        ccRequestLoadStream( tscb->param[0] );
    }
    tscb->param[0] = -1;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccSetFileListCmn
================
*/
void ccSetFileListCmn()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
}

/*
================
ccSetFileListGcmn
================
*/
void ccSetFileListGcmn()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
}

/*
================
ccSetFileListTown
================
*/
void ccSetFileListTown()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccRegisterEventMng( 0 );
    ccAddRequestFileListEntry();
    ccAddRequestFileListSpc();
    ccAddRequestFileListInu();
    worldman->RequestCCS( 0 );
    ccAddFileListOne( &happyakuyujunFileList );
}

/*
================
ccSetFileListTownDel
================
*/
void ccSetFileListTownDel()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccRegisterEventMng( 1 );
    ccAddRequestFileListEntry();
    worldman->RequestCCS( 0 );
    ccAddFileListOne( &happyakuyujunFileList );
}

/*
================
ccSetFileListField
================
*/
void ccSetFileListField()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccRegisterEventMng( 0 );
    ccAddRequestFileListEntry();
    ccAddRequestFileListSpc();
    worldman->RequestCCS( 1 );
    ccAddFileListOne( &datadrainFileList );
}

/*
================
ccSetFileListFieldDel
================
*/
void ccSetFileListFieldDel()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccRegisterEventMng( 1 );
    ccAddRequestFileListEntry();
    worldman->RequestCCS( 1 );
    ccAddFileListOne( &datadrainFileList );
}

/*
================
ccSetFileListDungeon
================
*/
void ccSetFileListDungeon()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccRegisterEventMng( 0 );
    ccAddRequestFileListEntry();
    ccAddRequestFileListSpc();
    worldman->RequestCCS( 2 );
    ccAddFileListOne( &datadrainFileList );
}

/*
================
ccSetFileListDungeonDel
================
*/
void ccSetFileListDungeonDel()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccRegisterEventMng( 1 );
    ccAddRequestFileListEntry();
    worldman->RequestCCS( 2 );
    ccAddFileListOne( &datadrainFileList );
}

/*
================
ccSetFileListDemo
================
*/
void ccSetFileListDemo()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccAddRequestFileListDemo();
}

/*
================
ccSetFileListDesktop
================
*/
void ccSetFileListDesktop()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccAddRequestFileListDesktop();
    ccAddFileListOne( &strcmnFileList );
    ccAddFileListOne( &datadrainFileList );
    ccAddFileListOne( &happyakuyujunFileList );
}

/*
================
ccSetFileListToppage
================
*/
void ccSetFileListToppage()
{
    ccInitFileList();
    ccAddFileList( cmnFileList );
    ccAddFileList( gcmnFileList );
    ccAddFileListOne( &strcmnFileList );
    ccAddRequestFileListToppage();
}

// __sinit_mother.cpp: the compiler's static initializer for this unit's globals


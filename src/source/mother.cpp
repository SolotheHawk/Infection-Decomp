// mother.cpp -- TODO: one-line purpose

#include "source/camera.h"
#include "source/mother.h"
#include "source/sdmng.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/stream.h"
#include "source/opening.h"
#include "source/mwUtils_PS2.h"
#include "source/sndSYS.h"
#include "system/font.h"
#include "source/filelib.h"
#include "source/demo.h"
#include "source/desktop.h"
#include "source/entctrl.h"
#include "source/evmng.h"
#include "source/pgbreed.h"
#include "source/spc.h"
#include "source/toppage.h"
#include "source/world_man.h"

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
#ifdef NON_MATCHING // 001671e0 ChangeRequest__6ccGameFii OPEN: 9 of 77 words, register/schedule: retail computes &ccSys->stillLayer once and clamps through it; ours reloads ccSys for the clamp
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
        fontOffFlip();
        layer->OffFlipExcept();
        if ( --ccSys->stillLayer.flipFlag < 0 )
        {
            ccSys->stillLayer.flipFlag = 0;
        }
        ccSleepNoSleepThread( 1, 1 );
    }
}
#endif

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
#ifdef NON_MATCHING // 001674a0 ChangeArea__6ccGameFii OPEN: 17 of 53 words, control flow: retail tests the cases in the order 2, 1, 0 and lays the bodies after the dispatch; the switch compiles to 0, 1, 2 with the bodies inline
void ccGame::ChangeArea( int a, int n )
{
    switch ( a )
    {
    case 2:
        ChangeScene( 2, -2, -2, n, 0, 0 );
        break;
    case 1:
        ChangeScene( 1, -2, n, -1, -1, -1 );
        break;
    case 0:
        ChangeScene( 0, n, -1, -1, -1, -1 );
        break;
    default:
        ChangeScene( 0, 0, -1, -1, -1, -1 );
        break;
    }
}
#endif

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

/* play time counts 60 ticks a second: PLAYTIME_MAX is 99:59:59 (name invented) */
#define PLAYTIME_MAX 215999940

/*
================
ccAddPlayTime
================
*/
#ifdef NON_MATCHING // 00167740 ccAddPlayTime__Fv OPEN: 102 of 103 words, register/schedule: retail keeps game in s0 across the GetFrameRate calls (frame 32, sq s0); ours reloads it from gp
void ccAddPlayTime()
{
    if ( game && game->gameCntStop == 0 )
    {
        game->gameCnt[0] += ccSys->GetFrameRate();
        if ( game->gameCnt[0] > PLAYTIME_MAX )
        {
            game->gameCnt[0] = PLAYTIME_MAX;
        }
        game->gameCnt[1] += ccSys->GetFrameRate();
        if ( game->gameCnt[1] > PLAYTIME_MAX )
        {
            game->gameCnt[1] = PLAYTIME_MAX;
        }
        game->gameCnt[2] += ccSys->GetFrameRate();
        if ( game->gameCnt[2] > PLAYTIME_MAX )
        {
            game->gameCnt[2] = PLAYTIME_MAX;
        }
        game->gameCntTotal += ccSys->GetFrameRate();
        if ( game->gameCntTotal > PLAYTIME_MAX )
        {
            game->gameCntTotal = PLAYTIME_MAX;
        }
        saveData->playTime += ccSys->GetFrameRate();
        if ( saveData->playTime > PLAYTIME_MAX )
        {
            saveData->playTime = PLAYTIME_MAX;
        }
    }
}
#endif

/*
================
ccThMotherDelete
================
*/
#ifdef NON_MATCHING // 001678c0 ccThMotherDelete__FPv OPEN: 33 of 32 words, register/schedule: retail keeps game in s0 across the deletes (frame 32, sq s0); ours reloads it from gp
static void ccThMotherDelete( void * )
{
    if ( game )
    {
        delete game->fade;
        delete game->layer;
        delete game;
    }
    delete saveData;
    delete saveSys;
    delete eventMng;
}
#endif

/*
================
ccThMother
================
*/
#ifdef NON_MATCHING // 00167940 ccThMother__FPv
void ccThMother( void *data )
{
    ccFont *fb;                              // s2
    int fn;                                  // s1
    ccTscb *evTscb;                          // v0
    ccTscb *tsm;                             // s0
    // TODO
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
#ifdef NON_MATCHING // 00168160 ccSetupDemo__Fv
static void ccSetupDemo()
{
    // TODO
}
#endif

/*
================
ccSetupDesktop
================
*/
#ifdef NON_MATCHING // 00168320 ccSetupDesktop__Fv
static void ccSetupDesktop()
{
    // TODO
}
#endif

/*
================
ccSetupToppage
================
*/
#ifdef NON_MATCHING // 00168570 ccSetupToppage__Fv
static void ccSetupToppage()
{
    // TODO
}
#endif

/*
================
ccSetupNewGame
================
*/
#ifdef NON_MATCHING // 001687a0 ccSetupNewGame__Fv
static void ccSetupNewGame()
{
    // TODO
}
#endif

/*
================
ccSetupGameCtrl
================
*/
#ifdef NON_MATCHING // 00168960 ccSetupGameCtrl__Fv
static void ccSetupGameCtrl()
{
    EVENTAREA_INFO *info;                    // v0
    int area;                                // v0
    int fn;                                  // s1
    ccTscb *tscb;                            // s0
    // TODO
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


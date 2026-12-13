// mother.cpp -- TODO: one-line purpose

#include "source/camera.h"
#include "source/mother.h"
#include "source/sdmng.h"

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
#ifdef NON_MATCHING // 001671e0 ChangeRequest__6ccGameFii
void ccGame::ChangeRequest( int num, int sf )
{
    int i;                                   // v1
    // TODO
}
#endif

/*
================
ccGame::InitScene
================
*/
#ifdef NON_MATCHING // 00167320 InitScene__6ccGameFv OPEN: 8 of 24 words, register/schedule: retail stores 2200.0f as its bit pattern (lui/ori, sw); ours folds it to li + cvt.s.w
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
#endif

/*
================
ccGame::ChangeScene
================
*/
#ifdef NON_MATCHING // 00167380 ChangeScene__6ccGameFiiiiii
void ccGame::ChangeScene( int a, int t, int fd, int d, int f, int b )
{
    int town2server[8];                      // sp+16
    // TODO
}
#endif

/*
================
ccGame::ChangeArea
================
*/
#ifdef NON_MATCHING // 001674a0 ChangeArea__6ccGameFii
void ccGame::ChangeArea( int a, int n )
{
    // TODO
}
#endif

/*
================
ccGame::CheckSceneReplace
================
*/
#ifdef NON_MATCHING // 00167580 CheckSceneReplace__6ccGameFv
int ccGame::CheckSceneReplace()
{
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00167740 ccAddPlayTime__Fv
void ccAddPlayTime()
{
    // TODO
}
#endif

/*
================
ccThMotherDelete
================
*/
#ifdef NON_MATCHING // 001678c0 ccThMotherDelete__FPv
static void ccThMotherDelete( void * )
{
    // TODO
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

/*
================
ccLoadOverlay
================
*/
#ifdef NON_MATCHING // 00168030 ccLoadOverlay__FiPc
int ccLoadOverlay( int num, char *fn )
{
    int ret;                                 // v0
    ccTscb *tsm;                             // v0
    int i;                                   // v0
    // TODO
}
#endif

/*
================
ccThLoadOverlay
================
*/
#ifdef NON_MATCHING // 001680e0 ccThLoadOverlay__FP6ccTscb
static void ccThLoadOverlay( ccTscb *tsm )
{
    int ret;                                 // v0
    char *fn;                                // v0
    int num;                                 // s0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 001695a0 ccThExecuteStream__FP6ccTscb
void ccThExecuteStream( ccTscb *tscb )
{
    // TODO
}
#endif

/*
================
ccSetFileListCmn
================
*/
#ifdef NON_MATCHING // 00169610 ccSetFileListCmn__Fv
void ccSetFileListCmn()
{
    // TODO
}
#endif

/*
================
ccSetFileListGcmn
================
*/
#ifdef NON_MATCHING // 00169640 ccSetFileListGcmn__Fv
void ccSetFileListGcmn()
{
    // TODO
}
#endif

/*
================
ccSetFileListTown
================
*/
#ifdef NON_MATCHING // 00169690 ccSetFileListTown__Fv
void ccSetFileListTown()
{
    // TODO
}
#endif

/*
================
ccSetFileListTownDel
================
*/
#ifdef NON_MATCHING // 00169720 ccSetFileListTownDel__Fv
void ccSetFileListTownDel()
{
    // TODO
}
#endif

/*
================
ccSetFileListField
================
*/
#ifdef NON_MATCHING // 001697a0 ccSetFileListField__Fv
void ccSetFileListField()
{
    // TODO
}
#endif

/*
================
ccSetFileListFieldDel
================
*/
#ifdef NON_MATCHING // 00169830 ccSetFileListFieldDel__Fv
void ccSetFileListFieldDel()
{
    // TODO
}
#endif

/*
================
ccSetFileListDungeon
================
*/
#ifdef NON_MATCHING // 001698b0 ccSetFileListDungeon__Fv
void ccSetFileListDungeon()
{
    // TODO
}
#endif

/*
================
ccSetFileListDungeonDel
================
*/
#ifdef NON_MATCHING // 00169940 ccSetFileListDungeonDel__Fv
void ccSetFileListDungeonDel()
{
    // TODO
}
#endif

/*
================
ccSetFileListDemo
================
*/
#ifdef NON_MATCHING // 001699c0 ccSetFileListDemo__Fv
static void ccSetFileListDemo()
{
    // TODO
}
#endif

/*
================
ccSetFileListDesktop
================
*/
#ifdef NON_MATCHING // 00169a20 ccSetFileListDesktop__Fv
static void ccSetFileListDesktop()
{
    // TODO
}
#endif

/*
================
ccSetFileListToppage
================
*/
#ifdef NON_MATCHING // 00169aa0 ccSetFileListToppage__Fv
static void ccSetFileListToppage()
{
    // TODO
}
#endif

// __sinit_mother.cpp: the compiler's static initializer for this unit's globals


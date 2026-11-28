// demo.cpp -- the demo overlay's thread: boot, logo, opening and title menu

#include "source/demo.h"
#include "source/evmng.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/namemsg.h"
#include "source/opening.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/thread.h"

// globals the shared headers don't declare yet (where the debug info first
// records each)
// retail reaches volumeNum absolutely, never gp-relative: its declaration
// keeps it out of small data
extern int volumeNum __attribute__(( section( ".data" ) ));    // mcard.cpp
extern unsigned char ResetOpFlg;    // mother.cpp
extern ccDtMenu *dtMenu;        // evmng.cpp
extern ccSaveData *saveData;    // font.cpp
extern ccGame *game;            // camera.cpp

// the title screen's model, one per volume
static ccFileList DemoFileList[] =
{
    { 2, "TITLE1.CCS" },
    { 2, "TITLE2.CCS" },
    { 2, "TITLE3.CCS" },
    { 2, "TITLE4.CCS" },
    { -1, 0 },
};

static ccFileList DemoFileWINDOWList[] =
{
    { 2, "XWINDO10.CCS" },
    { -1, 0 },
};

/*
================
ccAddRequestFileListDemo
================
*/
void ccAddRequestFileListDemo()
{
    ccAddFileListOne( &DemoFileList[volumeNum - 1] );
    ccAddFileListOne( DemoFileWINDOWList );
}

/*
================
ccThDemoDelete
================
*/
static void ccThDemoDelete( void *data )
{
    ccOpening_Control *open;

    open = (ccOpening_Control *)data;
    delete open;
}

/*
================
ccThDemo
================
*/
// 3 words off: in the LogoMain loop retail loads dtMenu into v1 before the 1
// it stores (the else branch above loads it after); a block-local copy of
// dtMenu reproduces that, but retail's debug info records no such block
#ifdef NON_MATCHING // 00400900 ccThDemo__FPv
void ccThDemo( void *data )
{
    int cnt;    // recorded by the debug info, never used
    ccTscb *tsm;
    int flg = 0;
    int ExitFlg = 0;
    char str[20] = { 0 };   // recorded by the debug info, never used
    ccOpening_Control *open;

    tsm = (ccTscb *)data;
    tsm->name = "DEMO";
    ccSqStop( 0 );
    open = new ccOpening_Control;
    open->SetVolCcs();
    while ( !flg )
    {
        tsm->Breath( 1 );
        flg = open->PlayBootMemCard();
    }
    if ( !ResetOpFlg )
    {
        flg = 0;
        ResetOpFlg = 1;
        dtMenu->dispFlag = 0;
    }
    else
    {
        flg = 1;
        dtMenu->dispFlag = 1;
        ccSetMainVol( saveData->mainVol );
        ccSqPlay( 0 );
    }
    tsm->func = ccThDemoDelete;
    tsm->tmng = open;
    do
    {
        while ( !flg )
        {
            flg = open->LogoMain();
            tsm->Breath( 1 );
            if ( flg )
            {
                dtMenu->dispFlag = 1;
            }
        }
        open->PlayOpeningStream();
        flg = 0;
        while ( !flg )
        {
            tsm->Breath( 1 );
            flg = open->Main();
        }
        switch ( flg )
        {
        case 2:
            saveData->NewGame( 0 );
            ExitFlg = 1;
            break;
        case 3:
            saveData->LoadGame();
            ExitFlg = 1;
            break;
        case 4:
            ccStartEventConvert();
            saveData->ConvGame();
            ExitFlg = 1;
            break;
        case 5:
            ccSqStop( 0 );
            flg = 0;
            dtMenu->dispFlag = 0;
            open->m_LogoAct = 3;
            break;
        }
    } while ( !ExitFlg );
    ccSqFade( 0, 0, 8, 3 );
    tsm->Breath( 2 );
    game->ChangeRequest( 3, 7 );
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}
#endif

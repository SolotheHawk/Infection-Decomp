// desktop.cpp -- the desktop overlay's thread and its file requests

#include "source/desktop.h"
#include "source/desktopMode.h"
#include "source/filelib.h"
#include "source/namemsg.h"
#include "source/sdmng.h"
#include "system/libccs2.h"
#include "system/thread.h"

// globals the shared headers don't declare yet (where the debug info first
// records each)
extern unsigned char DESKTOP_FLG;   // stream.cpp
extern ccSaveData *saveData;        // font.cpp

static ccFileList desktopFileList[] =
{
    { 3, "xddesk01.CCS" },
    { -1, 0 },
};

/*
================
ccThDesktopDelete
================
*/
void ccThDesktopDelete( void *data )
{
    delete (Desktop_control *)data;
    DESKTOP_FLG = 0;
}

/*
================
ccAddRequestFileListDesktop
================
*/
void ccAddRequestFileListDesktop()
{
    int No;

    No = saveData->dtWallpaper;
    ccAddFileList( desktopFileList );
    ccAddFileListOne( WallTbl[No].Wall );
}

/*
================
ccThDesktop
================
*/
// parked until system/libccs2.h declares ccStream::GetCCSAdrs( char const * )
// static: retail calls it with no this, and its debug info records none;
// with that declaration this body matches
#ifdef NON_MATCHING // 00400910 ccThDesktop__FPv
void ccThDesktop( void *data )
{
    ccTscb *tsm;
    ccStream *ccsc;
    Desktop_control *desk;

    DESKTOP_FLG = 1;
    tsm = (ccTscb *)data;
    tsm->name = "DESKTOP";
    ccsc = ccStream::GetCCSAdrs( "xddesk01" );
    desk = new Desktop_control;
    tsm->func = ccThDesktopDelete;
    tsm->tmng = desk;
    desk->SetStream( ccsc );
    desk->SetWall();
    ccBreathThread( 1 );
    desk->PlayOpening();
    desk->AddAllList();
    while ( 1 )
    {
        tsm->Breath( 1 );
        desk->SelectMode();
        desk->ChooseMode();
    }
}
#endif

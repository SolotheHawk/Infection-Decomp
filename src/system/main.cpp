// main.cpp -- the program entry: start every system, then run the main loop

#include "system/main.h"
#include "system/sysmem.h"
#include "system/cdvd.h"
#include "system/system.h"
#include "system/syspad.h"
#include "system/thread.h"
#include "source/mwUtils_PS2.h"
#include "source/sndSYS.h"
#include "source/mcard.h"
#include "source/mother.h"

/*
================
main
================
*/
// parked until the shared headers declare what it uses: static ccHeap::InitFirst (sysmem.h),
// GetThreadId/WakeupThread/SleepThread (sdk/sce.h), tscbCtrl and mainTid (thread.h), ccSys
// (system.h). With those declarations it matches.
#ifdef NON_MATCHING // 0015a780 main
int main( void )
{
    ccHeap::InitFirst();
    mwInit();
    ccCdInit();
    InitCCSys();
    ccLoad_SndModules();
    ccSndInit();
    ccMcardInit();
    ccInitThread();
    ccStartThread( (void (*)(void *))ccPadThread, 100, 2048 );
    ccStartThread( ccThMother, 2, 4096 );
    mainTid = GetThreadId();
    while ( 1 )
    {
        WakeupThread( tscbCtrl->tid );
        SleepThread();
        ccSys->Ctrl();
        ccAddPlayTime();
    }
}
#endif

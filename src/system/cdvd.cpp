// cdvd.cpp -- the CD/DVD drive: IOP boot, file search and (streamed) reads

#include "system/cdvd.h"
#include "system/thread.h"
#include <string.h>
#include "sdk/libcdvd.h"
#include "sdk/sifdev.h"
#include "sdk/sifrpc.h"

ccCdvd *ccCd;
static unsigned int iop_buf;

/*
================
ccCdInit
================
*/
// open: 3 words (register order of the spindlctrl store: retail reloads ccCd into v1 before loading
// the 1); also pending the SDK declarations above. Permuter: every exact state reaches ccCd early (a
// copy, or an inline helper whose parameter is ccCd); a one-field inline setter for spindlctrl alone
// matches, a three-field read-mode setter does not (retail reloads ccCd for each store): no
// defensible helper found yet
#ifdef NON_MATCHING // 00159620 ccCdInit__Fv OPEN: 3 of 156 words, order: retail loads ccCd before the constant 1
void ccCdInit()
{
    sceSifInitRpc( 0 );
    sceCdInit( SCECdINIT );
    sceCdMmode( SCECdDVD );
    while ( !sceSifRebootIop( "cdrom0:\\IOPRP243.IMG;1" ) )
    {
    }
    while ( !sceSifSyncIop() )
    {
    }
    sceSifInitRpc( 0 );
    sceCdInit( SCECdINIT );
    sceCdMmode( SCECdDVD );
    sceFsReset();
    ccCd = new ccCdvd;
    ccCd->cdMode.trycount = 0;
    ccCd->cdMode.spindlctrl = SCECdSpinNom;
    ccCd->cdMode.datapattern = SCECdSecS2048;
    while ( !sceCdSearchFile( &ccCd->fpSound, "\\DATA\\SNDDATA.BIN;1" ) )
    {
    }
    while ( !sceCdSearchFile( &ccCd->fpData, "\\DATA\\DATA.BIN;1" ) )
    {
    }
    while ( !sceCdSearchFile( &ccCd->fpStream[0], "\\STREAM\\STRCMN.BIN;1" ) )
    {
    }
    while ( !sceCdSearchFile( &ccCd->fpStreamP[0], "\\STREAM\\STRCMNE.BIN;1" ) )
    {
    }
    while ( !sceCdSearchFile( &ccCd->fpStream[1], "\\STREAM\\STR1.BIN;1" ) )
    {
    }
    while ( !sceCdSearchFile( &ccCd->fpStreamP[1], "\\STREAM\\STR1E.BIN;1" ) )
    {
    }
    sceSifInitRpc( 0 );
    sceSifInitIopHeap();
    iop_buf = (unsigned int)sceSifAllocIopHeap( 0x20000 );
    sceSifInitRpc( 0 );
    ccLoadModule( "sio2man.irx", 0, 0 );
    ccLoadModule( "padman.irx", 0, 0 );
    ccLoadModule( "mcman.irx", 0, 0 );
    ccLoadModule( "mcserv.irx", 0, 0 );
    ccLoadModule( "libsd.irx", 0, 0 );
    ccLoadModule( "sdrdrv.irx", 0, 0 );
}
#endif

/*
================
ccCdvd::ccCdvd
================
*/
ccCdvd::ccCdvd()
{
    sectNum = 0;
}

/*
================
ccCdvd::Read2
================
*/
int ccCdvd::Read2( unsigned int lsn, unsigned int sectSize, void *buf )
{
    int err;

    do
    {
        while ( sceCdDiskReady( 1 ) != SCECdComplete )
        {
            ccBreathThread( 1 );
        }
        while ( !sceCdRead( lsn, sectSize, buf, &ccCd->cdMode ) )
        {
            ccBreathThread( 1 );
        }
        while ( sceCdSync( 1 ) )
        {
        }
        err = sceCdGetError();
    } while ( err );
    return 1;
}

/*
================
ccLoadModule
================
*/
void ccLoadModule( char *name, int args, char *argp )
{
    char module[64];
    char tmp[64];

    strcpy( module, "cdrom0:\\MODULES\\" );
    strcpy( tmp, name );
    strcat( tmp, ";1" );
    strupr( tmp );
    strcat( module, tmp );
    while ( sceSifLoadModule( module, args, argp ) < 0 )
    {
    }
}

/*
================
ccCdStRead
================
*/
int ccCdStRead( unsigned int sectSize, void *buf, unsigned int breath, unsigned int &readlsn, sceCdRMode &cdMode )
{
    int status;
    int ret;
    unsigned int err;

    for ( ;; )
    {
        status = sceCdStatus();
        if ( status != SCECdStatShellOpen )
        {
            break;
        }
        if ( breath )
        {
            ccBreathThread( breath );
        }
    }
    for ( ;; )
    {
        ret = sceCdStRead( sectSize, (unsigned int *)buf, STMBLK, &err );
        if ( ret == sectSize )
        {
            switch ( err )
            {
            case SCECdErFAIL:
            case SCECdErCUD:
            case SCECdErNORDY:
            case SCECdErREAD:
                break;
            case SCECdErABRT:
            case SCECdErEOM:
            case SCECdErNO:
            default:
                readlsn += sectSize;
                return 1;
            }
        }
        while ( !sceCdStStop() )
        {
            if ( breath )
            {
                ccBreathThread( breath );
            }
        }
        while ( !sceCdStStart( readlsn, &cdMode ) )
        {
            if ( breath )
            {
                ccBreathThread( breath );
            }
        }
    }
}

/*
================
ccCdvd::ReadSt
================
*/
int ccCdvd::ReadSt( unsigned int sectSize, void *buf )
{
    ccCdStRead( sectSize, buf, 1, readlsn, cdMode );
    return 1;
}

/*
================
ccCdvd::StStart
================
*/
void ccCdvd::StStart( unsigned int lsn )
{
    int errCnt;
    int ret;

    errCnt = 0;
    for ( ;; )
    {
        ret = sceCdStStart( lsn, &cdMode );
        if ( ret == 1 )
        {
            break;
        }
        ccBreathThread( 1 );
        if ( ++errCnt > 300 )
        {
            errCnt = 0;
        }
    }
    readlsn = lsn;
}

/*
================
ccCdvd::StInit
================
*/
void ccCdvd::StInit()
{
    sceCdDiskReady( 0 );
    sceCdStInit( 64, 4, iop_buf );
}


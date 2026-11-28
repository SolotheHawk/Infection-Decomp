// cdvd.cpp -- the CD/DVD drive: IOP boot, file search and (streamed) reads

#include "system/cdvd.h"
#include "system/thread.h"
#include <string.h>

#ifdef NON_MATCHING
// pending shared declarations (the SDK's libcdvd.h, sifrpc.h, sifdev.h, sifcmd.h; MSL's string.h)
#define SCECdINIT       0x00
#define SCECdDVD        2
#define SCECdComplete   0x02
#define SCECdSpinNom    0x01
#define SCECdSecS2048   0
#define SCECdStatShellOpen 0x01
#define STMBLK          1
#define SCECdErFAIL     -1
#define SCECdErNO       0x00
#define SCECdErABRT     0x01
#define SCECdErNORDY    0x13
#define SCECdErCUD      0x14
#define SCECdErREAD     0x30
#define SCECdErEOM      0x32
extern "C"
{
void sceSifInitRpc( unsigned int mode );
int sceCdInit( int init_mode );
int sceCdMmode( int media );
int sceSifRebootIop( const char *img );
int sceSifSyncIop( void );
int sceFsReset( void );
int sceCdSearchFile( sceCdlFILE *fp, const char *name );
int sceSifInitIopHeap( void );
void *sceSifAllocIopHeap( int size );
int sceCdDiskReady( int mode );
int sceCdRead( unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode );
int sceCdSync( int mode );
int sceCdGetError( void );
int sceSifLoadModule( const char *filename, int args, const char *argp );
int sceCdStatus( void );
int sceCdStRead( unsigned int sectors, unsigned int *buf, unsigned int mode, unsigned int *err );
int sceCdStStop( void );
int sceCdStStart( unsigned int lbn, sceCdRMode *mode );
int sceCdStInit( unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr );
char *strcpy( char *dst, const char *src );
char *strcat( char *dst, const char *src );
char *strupr( char *str );
}
#endif

ccCdvd *ccCd;
static unsigned int iop_buf;

/*
================
ccCdInit
================
*/
// open: 3 words (register order of the spindlctrl store: retail reloads ccCd into v1 before loading
// the 1); also pending the SDK declarations above
#ifdef NON_MATCHING // 00159620 ccCdInit__Fv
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
// matches (NON_MATCHING build); parked pending the SDK and string declarations above
#ifdef NON_MATCHING // 001598a0 Read2__6ccCdvdFUiUiPv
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
#endif

/*
================
ccLoadModule
================
*/
// matches (NON_MATCHING build); parked pending the SDK and string declarations above
#ifdef NON_MATCHING // 00159980 ccLoadModule__FPciPc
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
#endif

/*
================
ccCdStRead
================
*/
// matches (NON_MATCHING build); parked pending the SDK and string declarations above
#ifdef NON_MATCHING // 00159a40 ccCdStRead__FUiPvUiRUiR10sceCdRMode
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
#endif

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
// matches (NON_MATCHING build); parked pending the SDK and string declarations above
#ifdef NON_MATCHING // 00159c00 StStart__6ccCdvdFUi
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
#endif

/*
================
ccCdvd::StInit
================
*/
// matches (NON_MATCHING build); parked pending the SDK and string declarations above
#ifdef NON_MATCHING // 00159c80 StInit__6ccCdvdFv
void ccCdvd::StInit()
{
    sceCdDiskReady( 0 );
    sceCdStInit( 64, 4, iop_buf );
}
#endif


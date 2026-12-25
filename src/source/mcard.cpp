// mcard.cpp -- the memory card: port checks, the save directory and the save files

#include "source/mcard.h"
#include "source/sdmng.h"
#include "source/opening.h"
#include "sdk/libcdvd.h"
#include "sdk/sifdev.h"
#include "system/cdvd.h"
#include "system/sysmem.h"
#include "system/thread.h"
#include <string.h>

// the save directory of each volume
static char *mcDirName[4] = {
    "/BASLUS-20267DOTHACK", "/BASLUS-00001DOTHACK",
    "/BASLUS-00002DOTHACK", "/BASLUS-00003DOTHACK"
};
// the icon's title of each volume, in Shift-JIS: .hack//INFECTION, MUTATION,
// OUTBREAK and QUARANTINE
static char *mcTitleName[4] = {
    "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82h\x82m\x82" "e\x82" "d\x82" "b\x82s\x82h\x82n\x82m",
    "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82l\x82t\x82s\x82`\x82s\x82h\x82n\x82m",
    "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82n\x82t\x82s\x82" "a\x82q\x82" "d\x82`\x82j",
    "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82p\x82t\x82`\x82q\x82`\x82m\x82s\x82h\x82m\x82" "d"
};
// where each volume's three icons are in ICON.BIN: offset and size
static int iconBinTbl[12][2] = {
    { 0, 89102 },
    { 90112, 89166 },
    { 180224, 89102 },
    { 270336, 88138 },
    { 360448, 88202 },
    { 450560, 88138 },
    { 540672, 80794 },
    { 622592, 80858 },
    { 704512, 80794 },
    { 786432, 80890 },
    { 868352, 80954 },
    { 950272, 80890 }
};
// the names the icons take on the card: list, copy and delete views
static char *iconName[12] = {
    "icon10.ico", "icon11.ico", "icon12.ico",
    "icon20.ico", "icon21.ico", "icon22.ico",
    "icon30.ico", "icon31.ico", "icon32.ico",
    "icon40.ico", "icon41.ico", "icon42.ico"
};
// the icon's background and lights, as icon.sys holds them
static int bgcolor[4][4] = {
    { 128, 0, 0, 0 },
    { 0, 128, 0, 0 },
    { 0, 0, 128, 0 },
    { 128, 128, 128, 0 }
};
static float lightdir[3][4] = {
    { 0.5f, 0.5f, 0.5f, 0.0f },
    { 0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f, 0.5f, 0.0f }
};
static float lightcol[3][4] = {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.5f, 0.33f, 0.2f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f }
};
static float ambient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
// the save files' names; DataWrite and DataRead number them from 1
static char *mcFname[14] = {
    "BISLPS-00000HUCKER",
    "dhdata01", "dhdata02", "dhdata03", "dhdata04", "dhdata05",
    "dhdata06", "dhdata07", "dhdata08", "dhdata09", "dhdata10",
    "dhdata11", "dhdata12", "dhdata13"
};
static sceMcTblGetDir dirTbl[24];

ccMcard *ccMc;

/*
================
ccMcardInit
================
*/
void ccMcardInit()
{
    int ret;

    ret = sceMcInit();
    switch ( ret )
    {
    case 0:
        ccMc = new ccMcard;
        break;
    // libmc did not start: ccMc stays unset
    case -101:
    case -120:
    case -121:
        break;
    }
}

/*
================
ccMcard::ccMcard
================
*/
ccMcard::ccMcard()
{
    port[1].slot = port[0].slot = 0;
    port[0].type = port[0].free = port[0].format = port[0].result = 0;
    port[1].type = port[1].free = port[1].format = port[1].result = 0;
    strcpy( dirName, mcDirName[volumeNum - 1] );
}

/*
================
ccMcard::getInfo
================
*/
int ccMcard::getInfo( int portNum, int slot )
{
    MC_INFO info2;
    MC_INFO *info;
    int ret;

    // ask twice, until two answers in a row agree
    info = &port[portNum];
    while ( 1 )
    {
        ret = sceMcGetInfo( portNum, slot, &info->type, &info->free, &info->format );
        if ( !ret )
        {
            while ( !sceMcSync( 1, 0, &info->result ) )
            {
                ccBreathThread( 1 );
            }
        }
        else
        {
            while ( !sceMcSync( 1, 0, &info->result ) )
            {
                ccBreathThread( 1 );
            }
            continue;
        }
        ret = sceMcGetInfo( portNum, slot, &info2.type, &info2.free, &info2.format );
        if ( !ret )
        {
            while ( !sceMcSync( 1, 0, &info2.result ) )
            {
                ccBreathThread( 1 );
            }
        }
        else
        {
            while ( !sceMcSync( 1, 0, &info->result ) )
            {
                ccBreathThread( 1 );
            }
            continue;
        }
        if ( info->type == info2.type && info->free == info2.free && info->format == info2.format
             && info->result == info2.result )
        {
            break;
        }
    }
    return info->result;
}

/*
================
ccMcard::Format
================
*/
int ccMcard::Format( int portNum, int slot )
{
    // the debug info records these two; nothing reads them
    int errCode = 0;
    int i = 0;
    int result;

    sceMcFormat( portNum, slot );
    while ( !sceMcSync( 1, 0, &result ) )
    {
        ccBreathThread( 1 );
    }
    if ( result < 0 )
    {
        return MCERR_FORMAT;
    }
    return MCERR_OK;
}

/*
================
ccMcard::MakeDir
================
*/
#ifdef NON_MATCHING // 001659b0 MakeDir__7ccMcardFii OPEN: 4 of 519 words, register/schedule: at strcpy/strcat( path, table[...] ) retail forms a0 before loading the string into a1; DataWrite's other string calls match
int ccMcard::MakeDir( int portNum, int slot )
{
    int fd;
    int ret;
    int result;
    char fname[64];
    char iconsysname[64];
    int i;
    char openFile[64];
    char writeFile[64];
    int size;
    int dummyBuf;
    // the debug info records it; nothing reads it
    int errCode = 0;
    ccSaveDataInfo *info;
    unsigned int lsn;
    sceCdlFILE fp[3];
    int *buf;
    int dataOfs;
    int dataSiz;
    ccSaveData *dummyData;

    // the directory and the icons go to slot 0, whatever slot is
    strcpy( dirName, mcDirName[volumeNum - 1] );
    strcpy( fname, dirName );
    ret = sceMcMkdir( portNum, 0, fname );
    while ( !sceMcSync( 1, 0, &result ) )
    {
        ccBreathThread( 1 );
    }
    if ( result != 0 && result != -4 )
    {
        return MCERR_MKDIR;
    }
    strcpy( iconsysname, fname );
    strcat( iconsysname, "/icon.sys" );
    fd = sceMcOpen( portNum, 0, iconsysname, SCE_CREAT | SCE_RDWR );
    while ( !sceMcSync( 1, 0, &fd ) )
    {
        ccBreathThread( 1 );
    }
    if ( fd < 0 )
    {
        return MCERR_MKDIR;
    }
    memset( &ccMc->icon, 0, sizeof( ccMc->icon ) );
    strcpy( (char *)ccMc->icon.Head, "PS2D" );
    strcpy( (char *)ccMc->icon.TitleName, mcTitleName[volumeNum - 1] );
    ccMc->icon.OffsLF = 10;
    ccMc->icon.TransRate = 0x60;
    memcpy( ccMc->icon.BgColor, bgcolor, sizeof( bgcolor ) );
    memcpy( ccMc->icon.LightDir, lightdir, sizeof( lightdir ) );
    memcpy( ccMc->icon.LightColor, lightcol, sizeof( lightcol ) );
    memcpy( ccMc->icon.Ambient, ambient, sizeof( ambient ) );
    strcpy( (char *)ccMc->icon.FnameView, iconName[( volumeNum - 1 ) * 3] );
    strcpy( (char *)ccMc->icon.FnameCopy, iconName[( volumeNum - 1 ) * 3 + 1] );
    strcpy( (char *)ccMc->icon.FnameDel, iconName[( volumeNum - 1 ) * 3 + 2] );
    ret = sceMcWrite( fd, &ccMc->icon, sizeof( ccMc->icon ) );
    while ( !sceMcSync( 1, 0, &ret ) )
    {
        ccBreathThread( 1 );
    }
    if ( ret <= 0 )
    {
        return MCERR_MKDIR;
    }
    sceMcClose( fd );
    while ( !sceMcSync( 1, 0, &ret ) )
    {
        ccBreathThread( 1 );
    }
    if ( ret != 0 )
    {
        return MCERR_MKDIR;
    }

    strcpy( openFile, "\\DATA\\ICON.BIN;1" );
    while ( !sceCdSearchFile( &fp[0], openFile ) )
    {
    }
    for ( i = 0; i < 3; i++ )
    {
        dataOfs = iconBinTbl[( volumeNum - 1 ) * 3 + i][0];
        dataSiz = iconBinTbl[( volumeNum - 1 ) * 3 + i][1];
        lsn = fp[0].lsn + ( dataOfs + 2047 ) / 2048;
        size = ( dataSiz + 2047 ) / 2048;
        dummyBuf = ( dataSiz + 2047 ) & ~2047;
        buf = (int *)ccMallocB( dummyBuf );
        ccCd->Read2( lsn, size, buf );
        strcpy( dirName, mcDirName[volumeNum - 1] );
        strcpy( writeFile, dirName );
        strcat( writeFile, "/" );
        strcat( writeFile, iconName[( volumeNum - 1 ) * 3 + i] );
        ret = sceMcOpen( portNum, 0, writeFile, SCE_CREAT | SCE_RDWR );
        if ( !ret )
        {
            while ( !sceMcSync( 1, 0, &fd ) )
            {
                ccBreathThread( 1 );
            }
            if ( fd >= 0 )
            {
                sceMcWrite( fd, buf, dataSiz );
                sceMcFlush( fd );
                while ( !sceMcSync( 1, 0, &result ) )
                {
                    ccBreathThread( 1 );
                }
                if ( result < 0 )
                {
                    errorCheck( 1, result );
                    ccFree( buf );
                    return MCERR_MKDIR;
                }
                ret = sceMcClose( fd );
                if ( !ret )
                {
                    while ( !sceMcSync( 1, 0, &result ) )
                    {
                        ccBreathThread( 1 );
                    }
                    if ( result < 0 )
                    {
                        errorCheck( 5, result );
                        ccFree( buf );
                        return MCERR_MKDIR;
                    }
                }
                else
                {
                    errorCheck( 4, ret );
                    ccFree( buf );
                    return MCERR_MKDIR;
                }
            }
            else
            {
                errorCheck( 2, fd );
                ccFree( buf );
                return MCERR_MKDIR;
            }
        }
        else
        {
            errorCheck( 2, ret );
            ccFree( buf );
            return MCERR_MKDIR;
        }
        ccFree( buf );
    }

    dummyData = (ccSaveData *)ccMalloc( sizeof( ccSaveData ) );
    for ( i = 0; i < 12; i++ )
    {
        ret = DataWrite( portNum, slot, i, dummyData, sizeof( ccSaveData ) );
        if ( ret == MCERR_WRITE )
        {
            ccFree( dummyData );
            return ret;
        }
    }
    ccFree( dummyData );
    info = saveSys->GetInfo( 0 );
    ret = SaveSys( portNum, slot, info, sizeof( saveSys->info ) );
    if ( ret == MCERR_WRITE )
    {
        return ret;
    }
    return 0;
}
#endif

/*
================
ccMcard::DataWrite
================
*/
int ccMcard::DataWrite( int portNum, int slot, int fileNum, void *buf, int size )
{
    char openFile[64];
    int errCode;
    int fd;
    int result;
    int ret;

    // errorCheck is told the step that failed: 0 read, 1 write, 2 open,
    // 3 the open's result when reading, 4 close, 5 the close's result
    errCode = 0;
    if ( fileNum > 12 )
    {
        return -1;
    }
    strcpy( dirName, mcDirName[volumeNum - 1] );
    strcpy( openFile, dirName );
    strcat( openFile, "/" );
    strcat( openFile, mcFname[fileNum + 1] );
    ret = sceMcOpen( portNum, slot, openFile, SCE_CREAT | SCE_RDWR );
    if ( !ret )
    {
        while ( !sceMcSync( 1, 0, &fd ) )
        {
            ccBreathThread( 1 );
        }
        if ( fd >= 0 )
        {
            sceMcWrite( fd, buf, size );
            sceMcFlush( fd );
            while ( !sceMcSync( 1, 0, &result ) )
            {
                ccBreathThread( 1 );
            }
            if ( result < 0 )
            {
                errorCheck( 1, result );
                errCode = -1;
            }
            else
            {
                ret = sceMcClose( fd );
                if ( !ret )
                {
                    while ( !sceMcSync( 1, 0, &result ) )
                    {
                        ccBreathThread( 1 );
                    }
                    if ( result < 0 )
                    {
                        errorCheck( 5, result );
                        errCode = -1;
                    }
                }
                else
                {
                    errorCheck( 4, ret );
                    errCode = -1;
                }
            }
        }
        else
        {
            errorCheck( 2, fd );
            errCode = -1;
        }
    }
    else
    {
        while ( !sceMcSync( 1, 0, &result ) )
        {
            ccBreathThread( 1 );
        }
        errorCheck( 2, ret );
        errCode = -1;
    }
    if ( errCode == -1 )
    {
        return MCERR_WRITE;
    }
    return MCERR_OK;
}

/*
================
ccMcard::SaveSys
================
*/
#ifdef NON_MATCHING // 001664b0 SaveSys__7ccMcardFiiPvi OPEN: 4 of 166 words, register/schedule: at strcpy/strcat( path, mcDirName[...] ) retail forms a0 before loading the name into a1; DataWrite's other string calls match
int ccMcard::SaveSys( int portNum, int slot, void *buf, int size )
{
    char openFile[64];
    int errCode;
    int fd;
    int result;
    int ret;

    // the system file is named after its directory
    errCode = 0;
    strcpy( openFile, mcDirName[volumeNum - 1] );
    strcat( openFile, mcDirName[volumeNum - 1] );
    ret = sceMcOpen( portNum, slot, openFile, SCE_CREAT | SCE_RDWR );
    if ( !ret )
    {
        while ( !sceMcSync( 1, 0, &fd ) )
        {
            ccBreathThread( 1 );
        }
        if ( fd >= 0 )
        {
            sceMcWrite( fd, buf, size );
            sceMcFlush( fd );
            while ( !sceMcSync( 1, 0, &result ) )
            {
                ccBreathThread( 1 );
            }
            if ( result < 0 )
            {
                errorCheck( 1, result );
                errCode = -1;
            }
            else
            {
                ret = sceMcClose( fd );
                if ( !ret )
                {
                    while ( !sceMcSync( 1, 0, &result ) )
                    {
                        ccBreathThread( 1 );
                    }
                    if ( result < 0 )
                    {
                        errorCheck( 5, result );
                        errCode = -1;
                    }
                }
                else
                {
                    errorCheck( 4, ret );
                    errCode = -1;
                }
            }
        }
        else
        {
            errorCheck( 3, fd );
            errCode = -1;
        }
    }
    else
    {
        while ( !sceMcSync( 1, 0, &result ) )
        {
            ccBreathThread( 1 );
        }
        errorCheck( 2, ret );
        errCode = -1;
    }
    if ( errCode == -1 )
    {
        return MCERR_WRITE;
    }
    return MCERR_OK;
}
#endif

/*
================
ccMcard::DataRead
================
*/
#ifdef NON_MATCHING // 00166750 DataRead__7ccMcardFiiiPvii OPEN: 2 of 173 words, register/schedule: at strcpy/strcat( path, mcDirName[...] ) retail forms a0 before loading the name into a1; DataWrite's other string calls match
int ccMcard::DataRead( int portNum, int slot, int fileNum, void *buf, int size, int vol )
{
    char openFile[64];
    int errCode;
    int fd;
    int result;
    int ret;

    // vol: the volume whose save is read, not always the one running
    errCode = 0;
    if ( fileNum > 12 )
    {
        return -1;
    }
    strcpy( openFile, mcDirName[vol - 1] );
    strcat( openFile, "/" );
    strcat( openFile, mcFname[fileNum + 1] );
    ret = sceMcOpen( portNum, slot, openFile, SCE_RDWR );
    if ( !ret )
    {
        while ( !sceMcSync( 1, 0, &fd ) )
        {
            ccBreathThread( 1 );
        }
        if ( fd >= 0 )
        {
            sceMcRead( fd, buf, size );
            while ( !sceMcSync( 1, 0, &result ) )
            {
                ccBreathThread( 1 );
            }
            if ( result < 0 )
            {
                errorCheck( 0, result );
                errCode = -1;
            }
            else
            {
                ret = sceMcClose( fd );
                if ( !ret )
                {
                    while ( !sceMcSync( 1, 0, &result ) )
                    {
                        ccBreathThread( 1 );
                    }
                    if ( result < 0 )
                    {
                        errorCheck( 5, result );
                        errCode = -1;
                    }
                }
                else
                {
                    errorCheck( 4, ret );
                    errCode = -1;
                }
            }
        }
        else
        {
            errorCheck( 3, fd );
            errCode = -1;
        }
    }
    else
    {
        while ( !sceMcSync( 1, 0, &result ) )
        {
            ccBreathThread( 1 );
        }
        errorCheck( 2, ret );
        errCode = -1;
    }
    if ( errCode == -1 )
    {
        return MCERR_READ;
    }
    return MCERR_OK;
}
#endif

/*
================
ccMcard::ReadSys
================
*/
#ifdef NON_MATCHING // 00166a10 ReadSys__7ccMcardFiiPvii OPEN: 4 of 144 words, register/schedule: at strcpy/strcat( path, mcDirName[...] ) retail forms a0 before loading the name into a1; DataWrite's other string calls match
int ccMcard::ReadSys( int portNum, int slot, void *buf, int size, int vol )
{
    char openFile[64];
    int errCode;
    int fd;
    int result;
    int ret;

    errCode = 0;
    strcpy( openFile, mcDirName[vol - 1] );
    strcat( openFile, mcDirName[vol - 1] );
    ret = sceMcOpen( portNum, slot, openFile, SCE_RDONLY );
    if ( !ret )
    {
        while ( !sceMcSync( 1, 0, &fd ) )
        {
            ccBreathThread( 1 );
        }
        if ( fd >= 0 )
        {
            sceMcRead( fd, buf, size );
            while ( !sceMcSync( 1, 0, &result ) )
            {
                ccBreathThread( 1 );
            }
            if ( result < 0 )
            {
                errorCheck( 0, result );
                errCode = -1;
            }
            else
            {
                ret = sceMcClose( fd );
                if ( !ret )
                {
                    while ( !sceMcSync( 1, 0, &result ) )
                    {
                        ccBreathThread( 1 );
                    }
                    if ( result < 0 )
                    {
                        errorCheck( 5, result );
                        errCode = -1;
                    }
                }
                else
                {
                    errorCheck( 4, ret );
                    errCode = -1;
                }
            }
        }
        else
        {
            errorCheck( 3, fd );
            errCode = -1;
        }
    }
    else
    {
        // unlike the other three, no wait for the failed open
        errorCheck( 2, ret );
        errCode = -1;
    }
    if ( errCode == -1 )
    {
        return MCERR_READ;
    }
    return MCERR_OK;
}
#endif

/*
================
ccMcard::CheckPort
================
*/
#ifdef NON_MATCHING // 00166c50 CheckPort__7ccMcardFii OPEN: 2 of 327 words, register/schedule: at strcpy/strcat( path, mcDirName[...] ) retail forms a0 before loading the name into a1; DataWrite's other string calls match
int ccMcard::CheckPort( int portNum, int slot )
{
    MC_INFO *info;
    int dirNum;
    int i;
    char *entryName;
    int result;
    char openname[128];
    int ret;
    int total;
    int totalA;
    int totalB;
    int totalC;

    // -10 and below: the card is gone
    result = getInfo( portNum, slot );
    if ( result < -10 )
    {
        return MCPORT_NOCARD;
    }
    info = &port[portNum];
    switch ( info->type )
    {
    case 0:
        return MCPORT_NOCARD;
    case 2:
        break;
    default:
        return MCPORT_BADTYPE;
    }
    switch ( info->format )
    {
    case 0:
        return MCPORT_NOFORMAT;
    case 1:
        break;
    }
    while ( 1 )
    {
        if ( !sceMcGetDir( portNum, slot, "/BASLUS-?????DOTHACK", 0, 8, dirTbl ) )
        {
            while ( !sceMcSync( 1, 0, &ret ) )
            {
                ccBreathThread( 1 );
            }
            break;
        }
        while ( !sceMcSync( 1, 0, &ret ) )
        {
            ccBreathThread( 1 );
        }
    }
    dirNum = ret;
    if ( dirNum > 0 )
    {
        entryName = mcDirName[volumeNum - 1];
        for ( i = 0; i < dirNum; i++ )
        {
            if ( !strcmp( (char *)dirTbl[i].EntryName, entryName + 1 ) )
            {
                totalA = 0;
                strcpy( openname, mcDirName[volumeNum - 1] );
                while ( 1 )
                {
                    if ( !sceMcChdir( portNum, slot, openname, 0 ) )
                    {
                        while ( !sceMcSync( 1, 0, &result ) )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( result < 0 )
                        {
                            switch ( result )
                            {
                            case -2:
                                return MCPORT_NOFORMAT;
                            default:
                                if ( result < -10 )
                                {
                                    return MCPORT_NOCARD;
                                }
                                break;
                            }
                        }
                        while ( 1 )
                        {
                            if ( !sceMcGetDir( portNum, slot, "*", 0, 24, dirTbl ) )
                            {
                                while ( !sceMcSync( 1, 0, &result ) )
                                {
                                    ccBreathThread( 1 );
                                }
                                if ( result < 0 )
                                {
                                    switch ( result )
                                    {
                                    case -2:
                                        return MCPORT_NOFORMAT;
                                    default:
                                        if ( result < -10 )
                                        {
                                            return MCPORT_NOCARD;
                                        }
                                        break;
                                    }
                                }
                                for ( i = 0; i < result; i++ )
                                {
                                    totalA += ( dirTbl[i].FileSizeByte + 1023 ) / 1024;
                                }
                                totalB = ( result - 1 ) / 2;
                                totalC = 2;
                                // the files, two directory entries to a
                                // cluster, and the directory itself
                                total = totalA + totalB + totalC;
                                if ( total == MC_SAVE_CLUSTERS )
                                {
                                    return MCPORT_READY;
                                }
                                if ( info->free < MC_SAVE_CLUSTERS - total )
                                {
                                    return MCPORT_FULL;
                                }
                                return MCPORT_READY;
                            }
                            while ( !sceMcSync( 1, 0, &result ) )
                            {
                                ccBreathThread( 1 );
                            }
                        }
                    }
                    while ( !sceMcSync( 1, 0, &result ) )
                    {
                        ccBreathThread( 1 );
                    }
                }
            }
        }
        if ( info->free < MC_SAVE_CLUSTERS )
        {
            return MCPORT_FULL;
        }
        return MCPORT_NODIR;
    }
    if ( dirNum < -10 )
    {
        return MCPORT_NOCARD;
    }
    if ( dirNum == -2 )
    {
        return MCPORT_NOFORMAT;
    }
    if ( info->free < MC_SAVE_CLUSTERS )
    {
        return MCPORT_FULL;
    }
    return MCPORT_NODIR;
}
#endif

/*
================
ccMcard::errorCheck
================
*/
void ccMcard::errorCheck( int , int  )
{
}


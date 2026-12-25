// mcard.cpp -- the memory card: port checks, the save directory and the save files

#include "source/mcard.h"
#include "source/sdmng.h"
#include "source/opening.h"
#include "sdk/libcdvd.h"
#include "system/cdvd.h"
#include "system/sysmem.h"
#include "system/thread.h"
#include <string.h>

// the save directory of each volume
static char *mcDirName[4] = {
    "/BASLUS-20267DOTHACK", "/BASLUS-00001DOTHACK",
    "/BASLUS-00002DOTHACK", "/BASLUS-00003DOTHACK"
};
static char * mcTitleName[4] = { "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82h\x82m\x82" "e\x82" "d\x82" "b\x82s\x82h\x82n\x82m", "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82l\x82t\x82s\x82`\x82s\x82h\x82n\x82m", "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82n\x82t\x82s\x82" "a\x82q\x82" "d\x82`\x82j", "\x81" "D\x82\x88\x82\x81\x82\x83\x82\x8b\x81@\x82p\x82t\x82`\x82q\x82`\x82m\x82s\x82h\x82m\x82" "d" };
static int iconBinTbl[12][2] = {
    /* 0 */ { 0, 89102 },
    /* 1 */ { 90112, 89166 },
    /* 2 */ { 180224, 89102 },
    /* 3 */ { 270336, 88138 },
    /* 4 */ { 360448, 88202 },
    /* 5 */ { 450560, 88138 },
    /* 6 */ { 540672, 80794 },
    /* 7 */ { 622592, 80858 },
    /* 8 */ { 704512, 80794 },
    /* 9 */ { 786432, 80890 },
    /* 10 */ { 868352, 80954 },
    /* 11 */ { 950272, 80890 }
};
static char * iconName[12] = { "icon10.ico", "icon11.ico", "icon12.ico", "icon20.ico", "icon21.ico", "icon22.ico", "icon30.ico", "icon31.ico", "icon32.ico", "icon40.ico", "icon41.ico", "icon42.ico" };
static int bgcolor[4][4] = {
    /* 0 */ { 128, 0, 0, 0 },
    /* 1 */ { 0, 128, 0, 0 },
    /* 2 */ { 0, 0, 128, 0 },
    /* 3 */ { 128, 128, 128, 0 }
};
static float lightdir[3][4] = {
    /* 0 */ { 0.5f, 0.5f, 0.5f, 0.0f },
    /* 1 */ { 0.0f, -0.4f, -0.1f, 0.0f },
    /* 2 */ { -0.5f, -0.5f, 0.5f, 0.0f }
};
static float lightcol[3][4] = {
    /* 0 */ { 0.48f, 0.48f, 0.03f, 0.0f },
    /* 1 */ { 0.5f, 0.33f, 0.2f, 0.0f },
    /* 2 */ { 0.14f, 0.14f, 0.38f, 0.0f }
};
static float ambient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
static char * mcFname[14] = { "BISLPS-00000HUCKER", "dhdata01", "dhdata02", "dhdata03", "dhdata04", "dhdata05", "dhdata06", "dhdata07", "dhdata08", "dhdata09", "dhdata10", "dhdata11", "dhdata12", "dhdata13" };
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

    info = &port[portNum];
    while ( 1 )
    {
        if ( !sceMcGetInfo( portNum, slot, &info->type, &info->free, &info->format ) )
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
        if ( !sceMcGetInfo( portNum, slot, &info2.type, &info2.free, &info2.format ) )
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
    int errCode;
    int i;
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
#ifdef NON_MATCHING // 001659b0 MakeDir__7ccMcardFii
int ccMcard::MakeDir( int portNum, int slot )
{
    ccSaveData *dummyData;                   // s1
    int dataSiz;                             // s2
    int dataOfs;                             // v0
    int *buf;                                // s1
    sceCdlFILE fp[3];                        // sp+400
    unsigned int lsn;                        // s6
    ccSaveDataInfo *info;                    // v0
    int errCode;                             // v0
    int dummyBuf;                            // v0
    int size;                                // v0
    char writeFile[64];                      // sp+336
    char openFile[64];                       // sp+272
    int i;                                   // s0
    char iconsysname[64];                    // sp+208
    char fname[64];                          // sp+144
    int result;                              // sp+524
    int ret;                                 // sp+520
    int fd;                                  // sp+516
    // TODO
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

    errCode = 0;
    if ( fileNum > 12 )
    {
        return -1;
    }
    strcpy( dirName, mcDirName[volumeNum - 1] );
    strcpy( openFile, dirName );
    strcat( openFile, "/" );
    strcat( openFile, mcFname[fileNum + 1] );
    ret = sceMcOpen( portNum, slot, openFile, 0x203 );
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

    errCode = 0;
    strcpy( openFile, mcDirName[volumeNum - 1] );
    strcat( openFile, mcDirName[volumeNum - 1] );
    ret = sceMcOpen( portNum, slot, openFile, 0x203 );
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

    errCode = 0;
    if ( fileNum > 12 )
    {
        return -1;
    }
    strcpy( openFile, mcDirName[vol - 1] );
    strcat( openFile, "/" );
    strcat( openFile, mcFname[fileNum + 1] );
    ret = sceMcOpen( portNum, slot, openFile, 3 );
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
    ret = sceMcOpen( portNum, slot, openFile, 1 );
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
                                total = totalA + totalB + totalC;
                                if ( total == 685 )
                                {
                                    return -1;
                                }
                                if ( info->free < 685 - total )
                                {
                                    return MCPORT_FULL;
                                }
                                return -1;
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
        if ( info->free < 685 )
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
    if ( info->free < 685 )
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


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
#ifdef NON_MATCHING // 001664b0 SaveSys__7ccMcardFiiPvi
int ccMcard::SaveSys( int portNum, int slot, void *buf, int size )
{
    char openFile[64];                       // sp+112
    int errCode;                             // s0
    int result;                              // sp+188
    int fd;                                  // sp+184
    int ret;                                 // s3
    // TODO
}
#endif

/*
================
ccMcard::DataRead
================
*/
#ifdef NON_MATCHING // 00166750 DataRead__7ccMcardFiiiPvii
int ccMcard::DataRead( int portNum, int slot, int fileNum, void *buf, int size, int vol )
{
    char openFile[64];                       // sp+128
    int errCode;                             // s0
    int result;                              // sp+204
    int fd;                                  // sp+200
    int ret;                                 // s2
    // TODO
}
#endif

/*
================
ccMcard::ReadSys
================
*/
#ifdef NON_MATCHING // 00166a10 ReadSys__7ccMcardFiiPvii
int ccMcard::ReadSys( int portNum, int slot, void *buf, int size, int vol )
{
    char openFile[64];                       // sp+128
    int errCode;                             // s0
    int result;                              // sp+204
    int fd;                                  // sp+200
    int ret;                                 // v0
    // TODO
}
#endif

/*
================
ccMcard::CheckPort
================
*/
#ifdef NON_MATCHING // 00166c50 CheckPort__7ccMcardFii
int ccMcard::CheckPort( int portNum, int slot )
{
    int totalC;                              // v0
    int totalB;                              // v0
    int totalA;                              // s4
    int total;                               // a0
    int ret;                                 // v0
    char openname[128];                      // sp+112
    int result;                              // sp+248
    char *entryName;                         // s4
    int i;                                   // s3
    int dirNum;                              // v0
    MC_INFO *info;                           // s2
    // TODO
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


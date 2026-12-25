// filelib.cpp -- the file lists, and the threads that read the lists' files and unpack them

#include "source/filelib.h"
#include "source/datatbl.h"
#include "source/loaddisp.h"
#include "sdk/libcdvd.h"
#include "sdk/sifdev.h"
#include "system/cdvd.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/ringbuff.h"
#include "system/sysmem.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/ungzip.h"
#include <string.h>

int sceneFileListNum;
int sceneFileListNumOld;
FILELIST sceneFileList[128];

static char *categoryPathTbl[20] =
{
    "cdrom0:\\DATA\\cmn.bin",
    "cdrom0:\\DATA\\gcmn.bin",
    "cdrom0:\\DATA\\demo.bin",
    "cdrom0:\\DATA\\desktop.bin",
    "cdrom0:\\DATA\\toppage.bin",
    "cdrom0:\\DATA\\menu.bin",
    "cdrom0:\\DATA\\effect.bin",
    "cdrom0:\\DATA\\equip.bin",
    "cdrom0:\\DATA\\skill.bin",
    "cdrom0:\\DATA\\spc.bin",
    "cdrom0:\\DATA\\pc.bin",
    "cdrom0:\\DATA\\npc.bin",
    "cdrom0:\\DATA\\gimmick.bin",
    "cdrom0:\\DATA\\enemy.bin",
    "cdrom0:\\DATA\\boss.bin",
    "cdrom0:\\DATA\\town.bin",
    "cdrom0:\\DATA\\field.bin",
    "cdrom0:\\DATA\\dungeon.bin",
    "cdrom0:\\DATA\\event.bin",
    "cdrom0:\\DATA\\",
};

static FILEDATA directCCSTbl[16];

static FILEDATA *categoryFDTbl[20] =
{
    cmnCCSTbl,
    gcmnCCSTbl,
    demoCCSTbl,
    desktopCCSTbl,
    toppageCCSTbl,
    menuCCSTbl,
    effectCCSTbl,
    equipCCSTbl,
    skillCCSTbl,
    spcCCSTbl,
    pcCCSTbl,
    npcCCSTbl,
    gimmickCCSTbl,
    enemyCCSTbl,
    bossCCSTbl,
    townCCSTbl,
    fieldCCSTbl,
    dungeonCCSTbl,
    eventCCSTbl,
    directCCSTbl
};

static unsigned long cateCDOfsTbl[20] =
{
    0x0,
    0xf800,
    0xac800,
    0xf3000,
    0x11eb800,
    0x126b800,
    0x12a2000,
    0x1350800,
    0x1822000,
    0x1829800,
    0x1c35000,
    0x2025000,
    0x2142000,
    0x222d000,
    0x3035800,
    0x350c000,
    0x4084800,
    0x5e97000,
    0x7268000,
    0x0,
};

static int addFileCheck;
static int directNum;
static FILELIST dbgList[128];
static FILELIST *list3[128];
static unsigned char exist[128];
static ccStream *ccsLoad[128];
static unsigned long *ccsPtr2[128];
static int existNum;
static int existCheckFlag;

static void ccLoadFLStart();
static void ccFileListLoad( void *data );
static int fileConflictCheck( ccFileList *check );
static int loadCheck();

/*
================
ccInitFileList
================
*/
void ccInitFileList()
{
    int i;

    sceneFileListNum = 0;
    for ( i = 0; i < 128; i++ )
    {
        sceneFileList[i].category = -1;
        strcpy( sceneFileList[i].name, "NULL" );
        sceneFileList[i].deleteCnt = 0;
        sceneFileList[i].addFlag = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        strcpy( directCCSTbl[i].fn, "NULL" );
        directCCSTbl[i].ofs = 0;
        directCCSTbl[i].size = 0;
        directCCSTbl[i].flag = 0;
    }
    directNum = 0;
    addFileCheck = 0;
    existCheckFlag = 0;
}

/*
================
ccFileListDeleteOne
================
*/
int ccFileListDeleteOne( ccFileList *fl )
{
    int i;
    int j;
    int j2;
    char name[64];
    char *tmp;

    if ( fl->category == -1 || fl->name == 0 )
    {
        return 0;
    }
    strcpy( name, fl->name );
    tmp = strchr( name, '.' );
    if ( tmp )
    {
        strupr( name );
    }
    else
    {
        strcat( name, ".ccs" );
        strupr( name );
    }
    for ( i = 0; i < sceneFileListNum; i++ )
    {
        if ( fl->category == dbgList[i].category && strcmp( name, dbgList[i].name ) == 0 )
        {
            dbgList[i].deleteCnt--;
            if ( dbgList[i].deleteCnt == 0 )
            {
                delete ccsLoad[i];
                if ( fl->category == 19 )
                {
                    directNum--;
                }
                ccsLoad[i] = 0;
                dbgList[i].category = -1;
                strcpy( dbgList[i].name, "NULL" );
                for ( j = 0; j < sceneFileListNum; j++ )
                {
                    if ( fl->category == sceneFileList[j].category && strcmp( name, sceneFileList[j].name ) == 0 )
                    {
                        sceneFileList[j].category = -1;
                        strcpy( sceneFileList[j].name, "NULL" );
                        sceneFileList[j].deleteCnt = 0;
                        for ( j2 = j; j2 < sceneFileListNum; j2++ )
                        {
                            sceneFileList[j2].category = sceneFileList[j2 + 1].category;
                            strcpy( sceneFileList[j2].name, sceneFileList[j2 + 1].name );
                            sceneFileList[j2].deleteCnt = sceneFileList[j2 + 1].deleteCnt;
                            sceneFileList[j2].addFlag = sceneFileList[j2 + 1].addFlag;
                        }
                        break;
                    }
                }
                sceneFileListNum--;
                for ( j2 = i; j2 < sceneFileListNumOld; j2++ )
                {
                    dbgList[j2] = dbgList[j2 + 1];
                }
                for ( j2 = i; j2 < sceneFileListNumOld; j2++ )
                {
                    ccsLoad[j2] = ccsLoad[j2 + 1];
                }
                sceneFileListNumOld--;
                return 1;
            }
        }
    }
    return 0;
}

/*
================
ccAddFileList
================
*/
void ccAddFileList( ccFileList *fl )
{
    char *tmp;
    FILELIST *sfl;
    int i;

    sfl = &sceneFileList[sceneFileListNum];
    i = sceneFileListNum;
    while ( fl->category >= 0 && fl->name != 0 )
    {
        if ( i >= 127 )
        {
            ccASSERT( 0 );
            break;
        }
        if ( fileConflictCheck( fl ) )
        {
            fl++;
            continue;
        }
        sfl->deleteCnt++;
        sfl->category = fl->category;
        sfl->addFlag = -1;
        strcpy( sfl->name, fl->name );
        tmp = strchr( sfl->name, '.' );
        if ( tmp )
        {
            strupr( sfl->name );
        }
        else
        {
            strcat( sfl->name, ".ccs" );
            strupr( sfl->name );
        }
        if ( fl->category == 19 )
        {
            if ( directNum >= 16 )
            {
                fl++;
                continue;
            }
            strcpy( directCCSTbl[directNum].fn, fl->name );
            directCCSTbl[directNum].ofs = 0;
            directCCSTbl[directNum].size = -1;
            directCCSTbl[directNum].flag = 0;
            directNum++;
        }
        sfl++;
        fl++;
        i++;
        sceneFileListNum = i;
    }
    sfl->category = -1;
    strcpy( sfl->name, "NULL" );
    sceneFileListNum = i;
}

/*
================
ccAddFileListOne
================
*/
void ccAddFileListOne( ccFileList *fl )
{
    char *tmp;
    FILELIST *sfl;

    sfl = &sceneFileList[sceneFileListNum];
    if ( fl->category == -1 || fl->name == 0 )
    {
        return;
    }
    if ( sceneFileListNum < 127 )
    {
        if ( fileConflictCheck( fl ) )
        {
            return;
        }
        sfl->deleteCnt++;
        sfl->category = fl->category;
        sfl->addFlag = -1;
        strcpy( sfl->name, fl->name );
        tmp = strchr( sfl->name, '.' );
        if ( tmp )
        {
            strupr( sfl->name );
        }
        else
        {
            strcat( sfl->name, ".ccs" );
            strupr( sfl->name );
        }
        if ( fl->category == 19 )
        {
            if ( directNum >= 16 )
            {
                return;
            }
            strcpy( directCCSTbl[directNum].fn, fl->name );
            directCCSTbl[directNum].ofs = 0;
            directCCSTbl[directNum].size = -1;
            directCCSTbl[directNum].flag = 0;
            directNum++;
        }
        sfl[1].category = -1;
        strcpy( sfl[1].name, "NULL" );
        sceneFileListNum++;
    }
    else
    {
        ccASSERT( 0 );
    }
}

/*
================
ccAddFileListName
================
*/
void ccAddFileListName( int c, char *n )
{
    char *tmp;
    FILELIST *sfl;
    ccFileList fl;

    sfl = &sceneFileList[sceneFileListNum];
    fl.category = c;
    fl.name = n;
    if ( fl.category == -1 || fl.name == 0 )
    {
        return;
    }
    if ( sceneFileListNum < 127 )
    {
        if ( fileConflictCheck( &fl ) )
        {
            return;
        }
        sfl->deleteCnt++;
        sfl->category = c;
        sfl->addFlag = -1;
        strcpy( sfl->name, n );
        tmp = strchr( sfl->name, '.' );
        if ( tmp )
        {
            strupr( sfl->name );
        }
        else
        {
            strcat( sfl->name, ".ccs" );
            strupr( sfl->name );
        }
        if ( c == 19 )
        {
            if ( directNum >= 16 )
            {
                return;
            }
            strcpy( directCCSTbl[directNum].fn, n );
            strupr( directCCSTbl[directNum].fn );
            directCCSTbl[directNum].ofs = 0;
            directCCSTbl[directNum].size = -1;
            directCCSTbl[directNum].flag = 0;
            directNum++;
        }
        sfl[1].category = -1;
        strcpy( sfl[1].name, "NULL" );
        sceneFileListNum++;
    }
    else
    {
        ccASSERT( 0 );
    }
}

/*
================
fileConflictCheck
================
*/
static int fileConflictCheck( ccFileList *check )
{
    char *tmp;
    char name[64];
    int i;

    strcpy( name, check->name );
    tmp = strchr( name, '.' );
    if ( tmp )
    {
        strupr( name );
    }
    else
    {
        strcat( name, ".ccs" );
        strupr( name );
    }
    for ( i = 0; i < sceneFileListNum; i++ )
    {
        if ( strcmp( name, sceneFileList[i].name ) == 0 )
        {
            if ( check->category )
            {
                sceneFileList[i].deleteCnt++;
            }
            return 1;
        }
    }
    return 0;
}

/*
================
ccFileExistCheck
================
*/
void ccFileExistCheck( int loadtype )
{
    int i;
    int j;
    int num;

    if ( existCheckFlag && !loadtype )
    {
        return;
    }
    num = 0;
    for ( i = 0; i < sceneFileListNumOld; i++ )
    {
        if ( dbgList[i].category == 0 )
        {
            exist[i] = 1;
            num++;
            continue;
        }
        else
        {
            for ( j = 0; j < sceneFileListNum; j++ )
            {
                if ( dbgList[i].addFlag == 1 && !loadtype )
                {
                    exist[i] = 0;
                    break;
                }
                if ( dbgList[i].category == sceneFileList[j].category && strcmp( dbgList[i].name, sceneFileList[j].name ) == 0 )
                {
                    exist[i] = 1;
                    num++;
                    break;
                }
                exist[i] = 0;
            }
        }
        if ( !exist[i] )
        {
            delete ccsLoad[i];
            ccsLoad[i] = 0;
            dbgList[i].category = -1;
            strcpy( dbgList[i].name, "NULL" );
        }
    }
    existNum = num;
    existCheckFlag = 1;
}

/*
================
ccLoadResourceFL
================
*/
void ccLoadResourceFL()
{
    // the debug info records sec, i and tsm2; nothing reads them
    int sec = 0;
    int i = 0;
    ccTscb *tsm2 = 0;
    ccTscb *tsm;

    if ( sceneFileListNum )
    {
        ccFileExistCheck( 0 );
        addFileCheck = 1;
        tsm = ccStartThread( ccFileListLoad, 16, 4096 );
        tsm->SetParam( 0, 1 );
        tsm->SetParam( 1, 0 );
        tsm->SetParam( 2, 0 );
        while ( tsm->GetParam( 0 ) )
        {
            ccBreathThread( 1 );
        }
        ccDeleteThread( tsm );
    }
}

/*
================
FileReadTh
================
*/
void FileReadTh( ccTscb *tsm )
{
    unsigned int rsize;
    char *radrs;
    unsigned int sect;
    unsigned int blocksize;
    ccCdvd *ccCd;
    unsigned int rest;
    ccRingBufferTh *rp;

    tsm->mask |= 6;
    tsm->SetName( "File Read" );
    while ( 1 )
    {
        while ( !( rest = tsm->GetParam( 1 ) ) )
        {
            tsm->Breath( 1 );
        }
        rp = (ccRingBufferTh *)tsm->GetParam( 2 );
        ccCd = (ccCdvd *)tsm->GetParam( 3 );
        blocksize = rp->blockSize;
        while ( rest )
        {
            sect = rp->CheckWriteBlock( &radrs );
            if ( sect )
            {
                ccASSERT( blocksize == sect );
                rsize = sect < rest ? sect : rest;
                ccCd->ReadSt( ( rsize + 2047 ) / 2048, radrs );
                rp->SetWriteBlock( rsize );
                rest -= rsize;
            }
        }
        rp->EndWriteBlock();
        tsm->SetParam( 1, 0 );
    }
}

/*
================
UngzipTh
================
*/
void UngzipTh( ccTscb *tsm )
{
    ccUngzip *ungzip;

    tsm->SetName( "File Ungzip" );
    tsm->mask |= 6;
    while ( 1 )
    {
        while ( !tsm->GetParam( 1 ) )
        {
            tsm->Breath( 1 );
        }
        ungzip = (ccUngzip *)tsm->GetParam( 2 );
        if ( ungzip )
        {
            ungzip->Decode( 0 );
        }
        tsm->SetParam( 1, 0 );
    }
}

/*
================
ccFileListLoad
================
*/
static void ccFileListLoad( void *data )
{
    ccTscb *tsm;
    FILELIST *list;
    // the debug info records openfile and category; nothing reads them
    char *openfile = 0;
    char openDirectFile[64];
    FILEDATA *fdata;
    FILEDATA *fdcmp1;
    FILEDATA *fdcmp2;
    int fd;
    int i;
    int j;
    FILELIST tempList;
    int cmp;
    int chgFlag;
    int index;
    int endFlag;
    int category = 0;
    int existFlag;
    int setup;
    short openNum;
    unsigned int ofsSect;
    ccStreamReader *rb0;
    ccStreamReader *rb1;
    char *buff0;
    char *buff1;
    ccUngzip *ungzip;
    ccTscb *tsm0;
    ccTscb *tsm1;
    int gzip;

    tsm = (ccTscb *)data;
    tsm->SetName( "FILE_LOAD" );
    tsm->mask |= 0x16;

    for ( i = 0; i < sceneFileListNum; i++ )
    {
        list3[i] = (FILELIST *)ccMalloc( sizeof( FILELIST ) );
    }
    cmp = 0;
    for ( i = 0; i < 20; i++ )
    {
        list = sceneFileList;
        for ( j = 0; j < sceneFileListNum; j++, list++ )
        {
            if ( i == list->category )
            {
                list3[cmp]->category = list->category;
                strcpy( list3[cmp]->name, list->name );
                list3[cmp]->deleteCnt = list->deleteCnt;
                list3[cmp]->addFlag = list->addFlag;
                cmp++;
            }
        }
    }
    for ( i = 0; i < sceneFileListNum; i++ )
    {
        sceneFileList[i] = *list3[i];
        ccFree( list3[i] );
    }

    cmp = 0;
    endFlag = 0;
    for ( i = 0; i < 20; i++ )
    {
        if ( i == sceneFileList[cmp].category )
        {
            do
            {
                index = cmp;
                chgFlag = 0;
                for ( ; sceneFileList[index].category == sceneFileList[index + 1].category; index++ )
                {
                    fdcmp1 = searchFname( &sceneFileList[index] );
                    fdcmp2 = searchFname( &sceneFileList[index + 1] );
                    if ( fdcmp1->ofs > fdcmp2->ofs )
                    {
                        tempList = sceneFileList[index];
                        sceneFileList[index] = sceneFileList[index + 1];
                        sceneFileList[index + 1] = tempList;
                        chgFlag = 1;
                    }
                }
            } while ( chgFlag );
            while ( sceneFileList[cmp].category == i )
            {
                cmp++;
                if ( cmp >= sceneFileListNum )
                {
                    cmp = 0;
                    endFlag = 1;
                    break;
                }
            }
        }
        if ( endFlag )
        {
            break;
        }
    }

    setup = 0;
    if ( existNum )
    {
        cmp = 0;
        for ( i = 0; i < existNum; i++ )
        {
            while ( 1 )
            {
                if ( ccsLoad[cmp] )
                {
                    ccsPtr2[i] = (unsigned long *)ccsLoad[cmp];
                    cmp++;
                    break;
                }
                cmp++;
            }
        }
    }
    cmp = 0;
    openNum = 0;
    if ( loadCheck() && !tsm->GetParam( 1 ) && !ccLoadDispCheck() )
    {
        ccLoadDispInit();
    }

    rb0 = new ccStreamReader;
    rb1 = new ccStreamReader;
    buff0 = (char *)ccMemalign( 128, 0x20000 );
    buff1 = (char *)ccMemalign( 128, 0x20000 );
    rb0->OpenBuffer( buff0, 0x8000, 4 );
    rb1->OpenBuffer( buff1, 0x8000, 4 );
    ungzip = new ccUngzip;
    ungzip->SetBuffer( rb1, rb0 );
    tsm0 = ccStartThread( (void ( * )( void * ))FileReadTh, 14, 2048 );
    tsm0->SetParam( 0, 0 );
    tsm0->SetParam( 1, 0 );
    tsm1 = ccStartThread( (void ( * )( void * ))UngzipTh, 15, 0x10000 );
    tsm1->SetParam( 0, 0 );
    tsm1->SetParam( 1, 0 );

    for ( i = 0; i < sceneFileListNum; i++ )
    {
        existFlag = 0;
        for ( j = 0; j < sceneFileListNumOld; j++ )
        {
            if ( dbgList[j].category == sceneFileList[i].category && strcmp( dbgList[j].name, sceneFileList[i].name ) == 0 )
            {
                existFlag = 1;
                ccsLoad[i] = (ccStream *)ccsPtr2[cmp];
                cmp++;
                if ( openNum )
                {
                    if ( i == sceneFileListNum - 1 || sceneFileList[i].category == 19 )
                    {
                        sceClose( fd );
                        openNum--;
                    }
                    else if ( sceneFileList[i].category != sceneFileList[i + 1].category )
                    {
                        sceClose( fd );
                        openNum--;
                    }
                    else if ( tsm->GetParam( 1 ) )
                    {
                        sceClose( fd );
                        openNum--;
                    }
                }
                break;
            }
        }
        if ( !existFlag )
        {
            if ( sceneFileList[i].category == 19 )
            {
                strcpy( openDirectFile, categoryPathTbl[sceneFileList[i].category] );
                strcat( openDirectFile, sceneFileList[i].name );
                fd = sceOpen( openDirectFile, 1 );
                if ( fd < 0 )
                {
                    return;
                }
                openNum++;
                fdata = searchFname( &sceneFileList[i] );
                if ( fdata->size == -1 )
                {
                    fdata->size = sceLseek( fd, 0, 2 );
                }
            }
            else
            {
                fdata = searchFname( &sceneFileList[i] );
                ofsSect = ccCd->fpData.lsn + cateCDOfsTbl[sceneFileList[i].category] / 2048 + ( fdata->ofs + 2047 ) / 2048;
                ccCd->StInit();
            }
            if ( sceneFileList[i].category == 19 )
            {
                sceLseek( fd, fdata->ofs, 0 );
            }
            else
            {
                ccCd->StStart( ofsSect );
            }
            gzip = fdata->flag ? 1 : 0;
            if ( gzip )
            {
                tsm0->SetParam( 2, (int)rb1 );
                tsm1->SetParam( 2, (int)ungzip );
            }
            else
            {
                tsm0->SetParam( 2, (int)rb0 );
                tsm1->SetParam( 2, 0 );
            }
            tsm0->SetParam( 3, (int)ccCd );
            tsm0->SetParam( 1, fdata->size );
            tsm1->SetParam( 1, fdata->size );
            ccBreathThread( 1 );
            ccsLoad[i] = new ccStream( rb0 );
            ccsLoad[i]->DecodeSetup();
            rb0->CancelReadBlock();
            rb0->EndReadBlock();
            setup++;
            while ( tsm0->GetParam( 1 ) || tsm1->GetParam( 1 ) )
            {
                ccBreathThread( 1 );
            }
            if ( tsm->GetParam( 1 ) )
            {
                sceneFileList[i].addFlag = 1;
            }
            else
            {
                sceneFileList[i].addFlag = 0;
            }
            sceCdStStop();
        }
    }

    ccDeleteThread( tsm1 );
    ccDeleteThread( tsm0 );
    ccFree( buff1 );
    ccFree( buff0 );
    delete ungzip;
    delete rb1;
    delete rb0;
    for ( i = 0; i < sceneFileListNum; i++ )
    {
        dbgList[i] = sceneFileList[i];
    }
    sceneFileListNumOld = sceneFileListNum;
    if ( openNum != 0 )
    {
        tsm->SetParam( 2, 1 );
        while ( 1 )
        {
            tsm->Breath( 1 );
        }
    }
    else
    {
        tsm->SetParam( 0, 0 );
        while ( 1 )
        {
            tsm->Breath( 1 );
        }
    }
}

/*
================
searchFname
================
*/
FILEDATA *searchFname( FILELIST *list )
{
    int i;
    char tmp[32];
    char tmp2[32];
    FILEDATA *fdata;

    fdata = categoryFDTbl[list->category];
    if ( list->category != 19 )
    {
        while ( strcmp( fdata->fn, "NULL" ) )
        {
            if ( strcmp( list->name, fdata->fn ) == 0 )
            {
                break;
            }
            fdata++;
        }
    }
    else
    {
        for ( i = 0; list->name[i]; i++ )
        {
            if ( list->name[i] == '.' )
            {
                break;
            }
            tmp[i] = list->name[i];
        }
        tmp[i] = 0;
        while ( strcmp( fdata->fn, "NULL" ) )
        {
            for ( i = 0; fdata->fn[i]; i++ )
            {
                if ( fdata->fn[i] == '.' )
                {
                    break;
                }
                tmp2[i] = fdata->fn[i];
            }
            tmp2[i] = 0;
            strupr( tmp2 );
            if ( strcmp( tmp, tmp2 ) == 0 )
            {
                break;
            }
            fdata++;
        }
    }
    if ( strcmp( fdata->fn, "NULL" ) == 0 )
    {
        for ( ;; )
        {
            ccBreathThread( 1 );
            font->SetType( 0 );
            font->SetColor( 7 );
            SetFontCell( font, 8.0f, 12.0f );
            font->MakePacketStr( (char *)"FILE NONE", 0 );
        }
    }
    return fdata;
}

/*
================
ccLoadFLAdd
================
*/
void ccLoadFLAdd( ccFileList *fl )
{
    ccAddFileList( fl );
    if ( sceneFileListNum )
    {
        ccLoadFLStart();
    }
}

/*
================
ccLoadFLAddOne
================
*/
void ccLoadFLAddOne( ccFileList *fl )
{
    ccAddFileListOne( fl );
    if ( sceneFileListNum )
    {
        ccLoadFLStart();
    }
}

/*
================
ccLoadFLStart
================
*/
static void ccLoadFLStart()
{
    // the debug info records sec and i; nothing reads them
    int sec = 0;
    int i = 0;
    ccTscb *tsm;

    ccFileExistCheck( 1 );
    tsm = ccStartThread( ccFileListLoad, 16, 4096 );
    tsm->SetParam( 0, 1 );
    tsm->SetParam( 1, 1 );
    while ( tsm->GetParam( 0 ) )
    {
        ccBreathThread( 1 );
    }
    ccDeleteThread( tsm );
}

/*
================
loadCheck
================
*/
static int loadCheck()
{
    int i;
    int j;
    int loadCheckFlag;

    for ( i = 0; i < sceneFileListNum; i++ )
    {
        loadCheckFlag = 0;
        for ( j = 0; j < sceneFileListNumOld; j++ )
        {
            if ( dbgList[j].category == sceneFileList[i].category && strcmp( dbgList[j].name, sceneFileList[i].name ) == 0 )
            {
                loadCheckFlag = 1;
                break;
            }
        }
        if ( !loadCheckFlag )
        {
            return 1;
        }
    }
    return 0;
}


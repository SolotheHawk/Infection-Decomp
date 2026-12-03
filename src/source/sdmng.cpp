// sdmng.cpp -- the save data (ccSaveData) and the memory card save/load
// sequencer (ccSaveSys), with the item, equipment and skill queries

#include <stdlib.h>
#include <string.h>

#include "source/sdmng.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/fetbl.h"
#include "source/mcard.h"
#include "source/menumsg.h"
#include "source/mother.h"
#include "source/msgtbl.h"
#include "source/opening.h"
#include "source/sndSYS.h"
#include "source/sndlib.h"
#include "source/tradelst.h"
#include "system/font.h"
#include "system/syspad.h"
#include "system/sysmem.h"
#include "system/system.h"
#include "system/thread.h"

// each party member's name and CCS file name, copied out of charTbl
static char spcNameList[17][24];
static char ccsNameList[18][32];

short f_limitTbl[20] =
{
    5, 15, 26, 38, 51, 11, 21, 36, 52, 69,
    9, 19, 30, 42, 55, 15, 25, 40, 56, 73
};

// the memory card messages: four lines each, every line NUL terminated
static char *saveSysMsgNOCARD1 =
    "memory card (8MB) (for\0"
    "PlayStation%E2) is not inserted\0"
    "in MEMORY CARD slot 1.\0\0";
static char *saveSysMsgNOCARD2 =
    "memory card (8MB) (for\0"
    "PlayStation%E2) is not inserted\0"
    "in MEMORY CARD slot 2.\0\0";
static char *saveSysMsgTYPE =
    "This is not a memory card (8MB)\0"
    "(for PlayStation%E2).\0\0\0";
static char *saveSysMsgMEMFULL =
    "There is not enough space on\0"
    "this memory card (8MB) (for\0"
    "PlayStation%E2).\0\0";
static char *saveSysMsgMEMFULL2 =
    "To save this game, at least\0"
    "685KB is needed.\0\0\0";
static char *saveSysMsgNOFORMAT =
    "This memory card (8MB) (for\0"
    "PlayStation%E2) is not formatted.\0\0\0";
static char *saveSysMsgNOFORMAT2 =
    "Format this memory card (8MB)\0"
    "(for PlayStation%E2)?\0\0\0";
static char *saveSysMsgSLOTSEL = "Select MEMORY CARD slot. \0\0\0\0";
static char *saveSysMsgLOADSEL = "Select data to load.\0\0\0\0";
static char *saveSysMsgLOAD = "Load this data?\0\0\0\0";
static char *saveSysMsgLOADING1 =
    "Loading....\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 1.\0";
static char *saveSysMsgLOADING2 =
    "Loading....\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 2.\0";
static char *saveSysMsgLOADEND = "Data loaded.\0\0\0\0";
static char *saveSysMsgLOADERR = "Load failed.\0\0\0\0";
static char *saveSysMsgSAVESEL = "Select a place to save.\0\0\0\0";
static char *saveSysMsgSAVE1 =
    "Saving....\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 1.\0";
static char *saveSysMsgSAVE2 =
    "Saving....\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 2.\0";
static char *saveSysMsgSAVEEND = "Data saved.\0\0\0\0";
static char *saveSysMsgSAVEERR = "Save failed.\0\0\0\0";
static char *saveSysMsgNEWWRITE = "Create new data?\0\0\0\0";
static char *saveSysMsgOVERWRITE =
    "Data already exists.\0"
    "Overwrite data?\0\0\0";
static char *saveSysMsgFORMAT1 =
    "Formatting....\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 1.\0";
static char *saveSysMsgFORMAT2 =
    "Formatting....\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 2.\0";
static char *saveSysMsgFORMATEND =
    "Formatted memory card (8MB)\0"
    "(for PlayStation%E2).\0\0\0";
static char *saveSysMsgFORMATERR = "Format failed.\0\0\0\0";
static char *saveSysMsgMKDIR1 =
    "Creating save data.\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 1.\0";
static char *saveSysMsgMKDIR2 =
    "Creating save data.\0"
    "Do not remove memory card\0"
    "(8MB) (for PlayStation%E2)\0"
    "in MEMORY CARD slot 2.\0";
static char *saveSysMsgMKDIREND = "Save data created.\0\0\0\0";
static char *saveSysMsgMKDIRERR = "Data creation failed.\0\0\0\0";
static char *saveSysMsgClrDataOVERWRITE_10 =
    "Data about to be overwritten is\0"
    "#R.hack//INFECTION Clear Data#W.\0"
    "This is required to transfer data\0"
    "to the next volume.\0";
static char *saveSysMsgClrDataOVERWRITE_11 =
    "Saving will result in loss of\0"
    "#R.hack//INFECTION Clear Data#W.\0"
    "Overwrite data?\0\0";
static char *saveSysMsgClrDataOVERWRITE_20 =
    "Data about to be overwritten is\0"
    "#R.hack//MUTATION Clear Data#W.\0"
    "This is required to transfer data\0"
    "to the next volume.\0";
static char *saveSysMsgClrDataOVERWRITE_21 =
    "Saving will result in loss of\0"
    "#R.hack//MUTATION Clear Data#W.\0"
    "Overwrite data?\0\0";
static char *saveSysMsgClrDataOVERWRITE_30 =
    "Data about to be overwritten is\0"
    "#R.hack//OUTBREAK Clear Data#W.\0"
    "This is required to transfer data\0"
    "to the next volume.\0";
static char *saveSysMsgClrDataOVERWRITE_31 =
    "Saving will result in loss of\0"
    "#R.hack//OUTBREAK Clear Data#W.\0"
    "Overwrite data?\0\0";
static char *saveSysMsgClrDataOVERWRITE_40 =
    "Data about to be overwritten is\0"
    "#R.hack//QUARANTINE Clear Data#W.\0\0\0";
static char *saveSysMsgClrDataOVERWRITE_41 =
    "Saving will result in loss of\0"
    "#R.hack//QUARANTINE Clear Data#W.\0"
    "Overwrite data?\0\0";
static char *saveSysMsgNODIR =
    "There is no saved data for this\0"
    "game. Create new save data?\0\0\0";
static char *saveSysMsgNODIR_10 =
    "There is no saved data for\0"
    ".hack//INFECTION (each volume\0"
    "requires its own saved data).\0\0";
static char *saveSysMsgNODIR_11 =
    "Create new save data for\0"
    ".hack//INFECTION?\0\0\0";
static char *saveSysMsgNODIR_20 =
    "There is no saved data for\0"
    ".hack//MUTATION (each volume\0"
    "requires its own saved data).\0\0";
static char *saveSysMsgNODIR_21 =
    "Create new save data for\0"
    ".hack//MUTATION?\0\0\0";
static char *saveSysMsgNODIR_30 =
    "There is no saved data for\0"
    ".hack//OUTBREAK. (each volume\0"
    "requires its own saved data).\0\0";
static char *saveSysMsgNODIR_31 =
    "Create new save data for\0"
    ".hack//OUTBREAK?\0\0\0";
static char *saveSysMsgNODIR_40 =
    "There is no saved data for\0"
    ".hack//QUARANTINE (each volume\0"
    "requires its own saved data).\0\0";
static char *saveSysMsgNODIR_41 =
    "Create new save data for\0"
    ".hack//QUARANTINE?\0\0\0";
static char *saveSysMsgNODIR_10_LD =
    "There is no .hack//INFECTION\0"
    "saved data.\0\0\0";
static char *saveSysMsgNODIR_20_LD =
    "There is no .hack//MUTATION\0"
    "saved data.\0\0\0";
static char *saveSysMsgNODIR_30_LD =
    "There is no .hack//OUTBREAK\0"
    "saved data.\0\0\0";
static char *saveSysMsgNODIR_40_LD =
    "There is no .hack//QUARANTINE\0"
    "saved data.\0\0\0";
static char *saveSysMsgDATA_BRK = "Data is corrupted.\0\0\0\0";
static char *saveSysMsgNOCARD_Boot =
    "memory card (8MB) (for PlayStation%E2) is not\0"
    "inserted. At least 685KB is needed to\0"
    "save this game.\0"
    "Start the game anyway?\0";
static char *saveSysMsgMEMFULL_Boot =
    "There is not enough space in this memory card\0"
    "(8MB) (for PlayStation%E2). At least 685KB\0"
    "is needed to save this game.\0"
    "Start the game anyway?\0";

// the message of each ccSaveSys result, by its number (SAVEMSG_)
static char *saveSysMsg[64] =
{
    0, 0, 0, 0, 0, saveSysMsgNOCARD1, saveSysMsgNOCARD2, saveSysMsgTYPE,
    saveSysMsgMEMFULL, saveSysMsgMEMFULL2, saveSysMsgNOFORMAT,
    saveSysMsgNOFORMAT2, saveSysMsgNODIR, saveSysMsgSLOTSEL, 0, 0,
    saveSysMsgLOADSEL, saveSysMsgLOAD, saveSysMsgLOAD, saveSysMsgLOADING1,
    saveSysMsgLOADING2, saveSysMsgLOADING1, saveSysMsgLOADING2,
    saveSysMsgLOADEND, saveSysMsgLOADERR, saveSysMsgSAVESEL, saveSysMsgSAVE1,
    saveSysMsgSAVE2, saveSysMsgSAVEEND, saveSysMsgSAVEERR, saveSysMsgNEWWRITE,
    saveSysMsgOVERWRITE, saveSysMsgFORMAT1, saveSysMsgFORMAT2,
    saveSysMsgFORMATEND, saveSysMsgFORMATERR, saveSysMsgMKDIR1,
    saveSysMsgMKDIR2, saveSysMsgMKDIREND, saveSysMsgMKDIRERR,
    saveSysMsgNOCARD_Boot, saveSysMsgMEMFULL_Boot,
    saveSysMsgClrDataOVERWRITE_10, saveSysMsgClrDataOVERWRITE_11,
    saveSysMsgClrDataOVERWRITE_20, saveSysMsgClrDataOVERWRITE_21,
    saveSysMsgClrDataOVERWRITE_30, saveSysMsgClrDataOVERWRITE_31,
    saveSysMsgClrDataOVERWRITE_40, saveSysMsgClrDataOVERWRITE_41,
    saveSysMsgNODIR_10, saveSysMsgNODIR_11, saveSysMsgNODIR_20,
    saveSysMsgNODIR_21, saveSysMsgNODIR_30, saveSysMsgNODIR_31,
    saveSysMsgNODIR_40, saveSysMsgNODIR_41, saveSysMsgNOFORMAT,
    saveSysMsgNODIR_10_LD, saveSysMsgNODIR_20_LD, saveSysMsgNODIR_30_LD,
    saveSysMsgNODIR_40_LD, saveSysMsgDATA_BRK
};

/*
================
ccThSaveSys
================
*/
static void ccThSaveSys( ccTscb *tscb )
{
    tscb->name = "SAVE SYS";
    while ( 1 )
    {
        tscb->Breath( 1 );
        saveSys->MainProccess();
    }
}

/*
================
ccSaveSys::ccSaveSys
================
*/
ccSaveSys::ccSaveSys()
{
    InitInfo();
    port = 0;
    fileNum = 0;
    result = SAVERES_BUSY;
    proccess = SAVESYS_WAIT;
    operate = SAVEOP_SAVE;
    tscb = 0;
}

/*
================
ccSaveSys::InitInfo
================
*/
void ccSaveSys::InitInfo()
{
    int i;
    for ( i = 0; i < SAVE_FILE_NUM; i++ )
    {
        info[i].status = 0;
        info[i].level = 0;
        info[i].clearFlag = 0;
        info[i].parodyFlag = 0;
        info[i].sum = 0;
        info[i].playtime = 0;
        infoPrev[i].status = 0;
        infoPrev[i].level = 0;
        infoPrev[i].clearFlag = 0;
        infoPrev[i].parodyFlag = 0;
        infoPrev[i].sum = 0;
        infoPrev[i].playtime = 0;
    }
}

/*
================
ccSaveSys::CheckRightInfo
================
*/
int ccSaveSys::CheckRightInfo( ccSaveDataInfo *inf )
{
    int i;
    int ret;
    ret = 1;
    for ( i = 0; i < SAVE_FILE_NUM; i++ )
    {
        switch ( inf[i].status )
        {
        default:
            ret = 0;
            break;
        case 0:
            if ( inf[i].level || inf[i].clearFlag || inf[i].parodyFlag
                || inf[i].sum || inf[i].playtime )
            {
                ret = 0;
            }
            break;
        case 1:
            if ( inf[i].level < 0 || inf[i].level >= 100
                || inf[i].clearFlag < 0 || inf[i].clearFlag >= 5
                || inf[i].parodyFlag < 0 || inf[i].parodyFlag >= 2
                || inf[i].playtime < 0 || inf[i].playtime > 215999940 )
            {
                ret = 0;
            }
            break;
        }
        if ( !ret )
        {
            break;
        }
    }
    return ret;
}

/*
================
ccSaveSys::StartReq
================
*/
void ccSaveSys::StartReq( int op )
{
    tscb = ccStartThread( (void (*)( void * ))ccThSaveSys, 20, 4096 );
    result = SAVERES_BUSY;
    proccess = SAVESYS_IDLE;
    operate = op;
}

/*
================
ccSaveSys::EndReq
================
*/
void ccSaveSys::EndReq()
{
    if ( tscb )
    {
        ccDeleteThread( tscb );
        tscb = 0;
    }
}

/*
================
ccSaveSys::SlotSelectReq
================
*/
void ccSaveSys::SlotSelectReq()
{
    proccess = SAVESYS_SLOTSEL;
    result = SAVEMSG_SLOTSEL;
}

/*
================
ccSaveSys::LoadInfoReq
================
*/
void ccSaveSys::LoadInfoReq( int pn )
{
    InitInfo();
    proccess = SAVESYS_LOADINFO;
    result = SAVERES_BUSY;
    port = pn;
    if ( operate == SAVEOP_LOADPREV )
    {
        operate = SAVEOP_LOAD;
    }
}

/*
================
ccSaveSys::LoadInfoPrevReq
================
*/
void ccSaveSys::LoadInfoPrevReq( int pn )
{
    InitInfo();
    proccess = SAVESYS_LOADINFOPREV;
    result = SAVERES_BUSY;
    operate = SAVEOP_LOADPREV;
    port = pn;
}

/*
================
ccSaveSys::LoadSelectReq
================
*/
void ccSaveSys::LoadSelectReq()
{
    proccess = SAVESYS_LOADSEL;
    result = SAVEMSG_LOADSEL;
}

/*
================
ccSaveSys::LoadDataReq
================
*/
void ccSaveSys::LoadDataReq( int fn )
{
    proccess = SAVESYS_LOADCHECK;
    result = SAVERES_BUSY;
    fileNum = fn;
    if ( operate == SAVEOP_LOADPREV )
    {
        operate = SAVEOP_LOAD;
    }
}

/*
================
ccSaveSys::LoadDataPrevReq
================
*/
void ccSaveSys::LoadDataPrevReq( int fn )
{
    proccess = SAVESYS_LOADPREVCHECK;
    result = SAVERES_BUSY;
    fileNum = fn;
    operate = SAVEOP_LOADPREV;
}

/*
================
ccSaveSys::SaveSelectReq
================
*/
void ccSaveSys::SaveSelectReq()
{
    proccess = SAVESYS_SAVESEL;
    result = SAVEMSG_SAVESEL;
}

/*
================
ccSaveSys::SaveDataReq
================
*/
void ccSaveSys::SaveDataReq( int fn )
{
    proccess = SAVESYS_SAVECHECK;
    result = SAVERES_BUSY;
    fileNum = fn;
}

/*
================
ccSaveSys::BootCheckReq
================
*/
void ccSaveSys::BootCheckReq()
{
    proccess = SAVESYS_BOOTCHECK;
    result = SAVERES_BUSY;
}

/*
================
ccSaveSys::BootCheckProccess
================
*/
#ifdef NON_MATCHING // 00171a80 BootCheckProccess__9ccSaveSysFv OPEN: ccMc is declared nowhere (mcard.h); with it the body matches
void ccSaveSys::BootCheckProccess()
{
#if 0 // needs `extern ccMcard *ccMc;` in mcard.h
    int pr;                                  // s0
    int chk0;                                // s1
    int chk1;                                // s2

    pr = 0;
    while ( 1 )
    {
        ccBreathThread( 1 );
        if ( result == SAVERES_DONE )
        {
            break;
        }
        switch ( pr )
        {
        case 0:
            chk0 = ccMc->CheckPort( 0, 0 );
            if ( chk0 != MCPORT_FULL && chk0 != MCPORT_BADTYPE
                && chk0 != MCPORT_NOCARD )
            {
                proccess = SAVESYS_WAIT;
                result = SAVERES_DONE;
            }
            pr++;
            break;
        case 1:
            chk1 = ccMc->CheckPort( 1, 0 );
            if ( chk1 != MCPORT_FULL && chk1 != MCPORT_BADTYPE
                && chk1 != MCPORT_NOCARD )
            {
                proccess = SAVESYS_WAIT;
                result = SAVERES_DONE;
            }
            pr++;
            break;
        case 2:
            if ( chk0 == MCPORT_FULL )
            {
                result = SAVEMSG_YESNO | SAVEMSG_MEMFULL_Boot;
            }
            else if ( chk1 == MCPORT_FULL )
            {
                result = SAVEMSG_YESNO | SAVEMSG_MEMFULL_Boot;
            }
            else if ( chk0 == MCPORT_BADTYPE || chk0 == MCPORT_NOCARD )
            {
                result = SAVEMSG_YESNO | SAVEMSG_NOCARD_Boot;
            }
            else if ( chk1 == MCPORT_BADTYPE || chk1 == MCPORT_NOCARD )
            {
                result = SAVEMSG_YESNO | SAVEMSG_NOCARD_Boot;
            }
            pr = 0;
            break;
        }
    }
#endif
}
#endif

/*
================
ccSaveSys::MainProccess
================
*/
#ifdef NON_MATCHING // 00171c20 MainProccess__9ccSaveSysFv OPEN: needs ccMc (mcard.h); with it 164 words, 2 short (SaveSys buffer in a3, retail s3 then move; second idle test colors differently)
void ccSaveSys::MainProccess()
{
#if 0 // needs `extern ccMcard *ccMc;` in mcard.h
    int chk;                                 // v0
    int ret;                                 // v0
    ccSaveDataInfo infoTemp[12];             // sp+80
    ccSaveDataInfo *info;                    // v0
    ccSaveData *sd;                          // v0
    int vol;                                 // s1

    if ( proccess )
    {
        if ( proccess == SAVESYS_BOOTCHECK )
        {
            BootCheckProccess();
        }
        else if ( proccess != SAVESYS_SLOTSEL && !( result & SAVEMSG_OK )
            && ( result & SAVEMSG_ID_MASK )
            && ( result & SAVEMSG_ID_MASK ) != SAVERES_DONE )
        {
            chk = ccMc->CheckPort( port, 0 );
            if ( chk == MCPORT_NOCARD )
            {
                if ( !port )
                {
                    result = SAVEMSG_OK | SAVEMSG_NOCARD1;
                }
                else
                {
                    result = SAVEMSG_OK | SAVEMSG_NOCARD2;
                }
                proccess = SAVESYS_WAIT;
            }
            else if ( proccess != SAVESYS_SLOTSEL && !( result & SAVEMSG_OK )
                && ( result & SAVEMSG_ID_MASK )
                && ( result & SAVEMSG_ID_MASK ) != SAVERES_DONE
                && proccess != SAVESYS_WAIT )
            {
                // the card may have gone, or changed, since the last message
                if ( !( result & ( SAVEMSG_OK | SAVEMSG_NOTE ) )
                    && !( result & SAVEMSG_YESNO )
                    && ( result & SAVEMSG_ID_MASK )
                    && ( result & SAVEMSG_ID_MASK ) != SAVEMSG_FORMAT1
                    && ( result & SAVEMSG_ID_MASK ) != SAVEMSG_FORMAT2
                    && ( result & SAVEMSG_ID_MASK ) != SAVEMSG_MKDIR1
                    && ( result & SAVEMSG_ID_MASK ) != SAVEMSG_MKDIR2
                    && chk >= 0 )
                {
                    switch ( chk )
                    {
                    case MCPORT_BADTYPE:
                        result = SAVEMSG_OK | SAVEMSG_TYPE;
                        proccess = SAVESYS_WAIT;
                        return;
                    case MCPORT_FULL:
                        if ( operate == SAVEOP_LOADPREV )
                        {
                            break;
                        }
                        if ( operate == SAVEOP_LOAD )
                        {
                            switch ( volumeNum )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10_LD;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20_LD;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30_LD;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40_LD;
                                break;
                            }
                            proccess = SAVESYS_WAIT;
                        }
                        else
                        {
                            result = SAVEMSG_OK | SAVEMSG_MEMFULL;
                            proccess = SAVESYS_WAIT;
                        }
                        return;
                    case MCPORT_NOFORMAT:
                        if ( operate == SAVEOP_LOAD
                            || operate == SAVEOP_LOADPREV )
                        {
                            result = SAVEMSG_NOTE | SAVEMSG_NOFORMAT_LD;
                            proccess = SAVESYS_WAIT;
                        }
                        else
                        {
                            result = SAVEMSG_NOTE | SAVEMSG_NOFORMAT;
                            proccess = SAVESYS_WAIT;
                        }
                        return;
                    case MCPORT_NODIR:
                        if ( operate == SAVEOP_LOADPREV )
                        {
                            break;
                        }
                        if ( operate == SAVEOP_LOAD )
                        {
                            switch ( volumeNum )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10_LD;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20_LD;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30_LD;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40_LD;
                                break;
                            }
                            proccess = SAVESYS_WAIT;
                        }
                        else
                        {
                            switch ( volumeNum )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40;
                                break;
                            }
                            proccess = SAVESYS_WAIT;
                        }
                        return;
                    }
                }
                memset( infoTemp, -1, sizeof( infoTemp ) );
                switch ( proccess )
                {
                case SAVESYS_LOADINFO:
                    proccess = SAVESYS_WAIT;
                    info = infoTemp;
                    ret = ccMc->ReadSys( port, 0, info, sizeof( infoTemp ),
                                         volumeNum );
                    if ( ret == MCERR_READ )
                    {
                        if ( operate == SAVEOP_LOAD
                            || operate == SAVEOP_LOADPREV )
                        {
                            switch ( volumeNum )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10_LD;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20_LD;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30_LD;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40_LD;
                                break;
                            }
                        }
                        else
                        {
                            switch ( volumeNum )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40;
                                break;
                            }
                        }
                    }
                    else if ( saveSys->CheckRightInfo( info ) )
                    {
                        info = saveSys->info;
                        for ( int i = 0; i < SAVE_FILE_NUM; i++ )
                        {
                            info[i] = infoTemp[i];
                        }
                        result = SAVERES_DONE;
                    }
                    else
                    {
                        result = SAVERES_DONE;
                    }
                    break;
                case SAVESYS_LOADINFOPREV:
                    proccess = SAVESYS_WAIT;
                    info = infoTemp;
                    // the saves of the volume before this one
                    vol = volumeNum - 1;
                    if ( vol <= 0 || vol > 3 )
                    {
                        vol = 1;
                    }
                    ret = ccMc->ReadSys( port, 0, info, sizeof( infoTemp ),
                                         vol );
                    if ( ret == MCERR_READ )
                    {
                        if ( operate == SAVEOP_LOAD
                            || operate == SAVEOP_LOADPREV )
                        {
                            switch ( vol )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10_LD;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20_LD;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30_LD;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40_LD;
                                break;
                            }
                        }
                        else
                        {
                            switch ( vol )
                            {
                            default:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_10;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_20;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_30;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE | SAVEMSG_NODIR_40;
                                break;
                            }
                        }
                    }
                    else if ( saveSys->CheckRightInfo( info ) )
                    {
                        info = saveSys->infoPrev;
                        for ( int i = 0; i < SAVE_FILE_NUM; i++ )
                        {
                            info[i] = infoTemp[i];
                        }
                        result = SAVERES_DONE;
                    }
                    else
                    {
                        result = SAVERES_DONE;
                    }
                    break;
                case SAVESYS_LOADCHECK:
                    proccess = SAVESYS_WAIT;
                    result = SAVEMSG_YESNO | SAVEMSG_LOAD;
                    break;
                case SAVESYS_LOADPREVCHECK:
                    proccess = SAVESYS_WAIT;
                    result = SAVEMSG_YESNO | SAVEMSG_LOADPREV;
                    break;
                case SAVESYS_LOAD:
                {
                    unsigned short sum0;
                    unsigned short sum1;
                    unsigned char *sdc;
                    int im;

                    proccess = SAVESYS_WAIT;
                    if ( game )
                    {
                        game->gameCntStop = 1;
                    }
                    if ( !port )
                    {
                        result = SAVEMSG_BUSY | SAVEMSG_LOADING1;
                    }
                    else
                    {
                        result = SAVEMSG_BUSY | SAVEMSG_LOADING2;
                    }
                    sd = (ccSaveData *)ccMalloc( sizeof( ccSaveData ) );
                    im = sizeof( ccSaveData );
                    if ( ccMc->DataRead( port, 0, fileNum, sd, im, volumeNum )
                        == MCERR_READ )
                    {
                        result = SAVEMSG_OK | SAVEMSG_LOADERR;
                    }
                    else
                    {
                        info = saveSys->GetInfo( fileNum );
                        sdc = (unsigned char *)sd;
                        sum0 = 0;
                        for ( int i = 0; i < im; i++ )
                        {
                            sum1 = sdc[i];
                            sum0 += sum1;
                        }
                        if ( info->sum == sum0 )
                        {
                            *saveData = *sd;
                            result = SAVEMSG_OK | SAVEMSG_LOADEND;
                        }
                        else
                        {
                            result = SAVEMSG_OK | SAVEMSG_DATA_BRK;
                        }
                    }
                    ccFree( sd );
                    if ( game )
                    {
                        game->gameCntStop = 0;
                    }
                    break;
                }
                case SAVESYS_LOADPREV:
                {
                    unsigned short sum0;
                    unsigned short sum1;
                    unsigned char *sdc;
                    int im;

                    proccess = SAVESYS_WAIT;
                    if ( game )
                    {
                        game->gameCntStop = 1;
                    }
                    if ( !port )
                    {
                        result = SAVEMSG_BUSY | SAVEMSG_LOADING1;
                    }
                    else
                    {
                        result = SAVEMSG_BUSY | SAVEMSG_LOADING2;
                    }
                    sd = (ccSaveData *)ccMalloc( sizeof( ccSaveData ) );
                    vol = volumeNum - 1;
                    if ( vol <= 0 || vol > 3 )
                    {
                        vol = 1;
                    }
                    im = sizeof( ccSaveData );
                    if ( ccMc->DataRead( port, 0, fileNum, sd, im, vol )
                        == MCERR_READ )
                    {
                        result = SAVEMSG_OK | SAVEMSG_LOADERR;
                    }
                    else
                    {
                        info = saveSys->GetInfoPrev( fileNum );
                        sdc = (unsigned char *)sd;
                        sum0 = 0;
                        for ( int i = 0; i < im; i++ )
                        {
                            sum1 = sdc[i];
                            sum0 += sum1;
                        }
                        if ( info->sum == sum0 )
                        {
                            *saveData = *sd;
                            result = SAVEMSG_OK | SAVEMSG_LOADEND;
                        }
                        else
                        {
                            result = SAVEMSG_OK | SAVEMSG_DATA_BRK;
                        }
                    }
                    ccFree( sd );
                    if ( game )
                    {
                        game->gameCntStop = 0;
                    }
                    break;
                }
                case SAVESYS_SAVECHECK:
                    proccess = SAVESYS_WAIT;
                    info = saveSys->GetInfo( fileNum );
                    if ( info->status )
                    {
                        // an earlier volume's clear data gets its own warning
                        if ( info->clearFlag < volumeNum
                            || info->clearFlag == saveData->clearFlag )
                        {
                            result = SAVEMSG_YESNO | SAVEMSG_OVERWRITE;
                        }
                        else
                        {
                            switch ( volumeNum )
                            {
                            case 1:
                                result = SAVEMSG_NOTE
                                         | SAVEMSG_ClrDataOVERWRITE_10;
                                break;
                            case 2:
                                result = SAVEMSG_NOTE
                                         | SAVEMSG_ClrDataOVERWRITE_20;
                                break;
                            case 3:
                                result = SAVEMSG_NOTE
                                         | SAVEMSG_ClrDataOVERWRITE_30;
                                break;
                            case 4:
                                result = SAVEMSG_NOTE
                                         | SAVEMSG_ClrDataOVERWRITE_40;
                                break;
                            }
                        }
                    }
                    else
                    {
                        result = SAVEMSG_YESNO | SAVEMSG_NEWWRITE;
                    }
                    break;
                case SAVESYS_SAVE:
                case SAVESYS_OVERWRITE:
                {
                    unsigned short sum0;
                    unsigned short sum1;
                    unsigned char *sdc;
                    int im;

                    proccess = SAVESYS_WAIT;
                    if ( game )
                    {
                        game->gameCntStop = 1;
                    }
                    if ( !port )
                    {
                        result = SAVEMSG_BUSY | SAVEMSG_SAVE1;
                    }
                    else
                    {
                        result = SAVEMSG_BUSY | SAVEMSG_SAVE2;
                    }
                    im = sizeof( ccSaveData );
                    sum0 = 0;
                    sdc = (unsigned char *)saveData;
                    for ( int i = 0; i < im; i++ )
                    {
                        sum1 = sdc[i];
                        sum0 += sum1;
                    }
                    info = saveSys->GetInfo( fileNum );
                    info->status = 1;
                    info->level = saveData->spcParam[0].base.level;
                    strcpy( info->name, saveData->spcParam[0].base.name );
                    info->playtime = saveData->playTime;
                    info->clearFlag = saveData->clearFlag;
                    info->parodyFlag = saveData->parodyFlag;
                    info->sum = sum0;
                    info = saveSys->info;
                    if ( ccMc->SaveSys( port, 0, info,
                                        sizeof( saveSys->info ) )
                        == MCERR_WRITE )
                    {
                        result = SAVEMSG_OK | SAVEMSG_SAVEERR;
                    }
                    else if ( ccMc->DataWrite( port, 0, fileNum, saveData,
                                               sizeof( ccSaveData ) )
                        == MCERR_WRITE )
                    {
                        result = SAVEMSG_OK | SAVEMSG_SAVEERR;
                    }
                    else
                    {
                        result = SAVEMSG_NOTE | SAVEMSG_SAVEEND;
                    }
                    if ( game )
                    {
                        game->gameCntStop = 0;
                    }
                    break;
                }
                case SAVESYS_FORMAT:
                    proccess = SAVESYS_WAIT;
                    if ( ccMc->Format( port, 0 ) == MCERR_FORMAT )
                    {
                        result = SAVEMSG_OK | SAVEMSG_FORMATERR;
                    }
                    else
                    {
                        result = SAVEMSG_NOTE | SAVEMSG_FORMATEND;
                    }
                    break;
                case SAVESYS_MKDIR:
                {
                    int mkdirres;                            // v0

                    proccess = SAVESYS_WAIT;
                    mkdirres = ccMc->MakeDir( port, 0 );
                    if ( mkdirres == MCERR_MKDIR || mkdirres == MCERR_WRITE )
                    {
                        result = SAVEMSG_OK | SAVEMSG_MKDIRERR;
                    }
                    else
                    {
                        InitInfo();
                        info = saveSys->info;
                        // SaveSys is checked for the read error here, not the
                        // write error
                        if ( ccMc->SaveSys( port, 0, info,
                                            sizeof( saveSys->info ) )
                            == MCERR_READ )
                        {
                            result = SAVEMSG_OK | SAVEMSG_MKDIRERR;
                        }
                        else
                        {
                            result = SAVEMSG_NOTE | SAVEMSG_MKDIREND;
                        }
                    }
                    break;
                }
                }
            }
        }
    }
#endif
}
#endif

/*
================
ccSaveSys::NextProccess
================
*/
#ifdef NON_MATCHING // 00173f90 NextProccess__9ccSaveSysFi MATCH-PENDING: case NOCARD_Boot keeps an empty then-branch that only a dead store to sel reproduces
void ccSaveSys::NextProccess( int sel )
{
    switch ( result & SAVEMSG_ID_MASK )
    {
    case SAVEMSG_NOCARD1:
    case SAVEMSG_NOCARD2:
    case SAVEMSG_TYPE:
    case SAVEMSG_LOADERR:
    case SAVEMSG_SAVEERR:
    case SAVEMSG_FORMATERR:
    case SAVEMSG_MKDIRERR:
    case SAVEMSG_NOFORMAT_LD:
    case SAVEMSG_NODIR_10_LD:
    case SAVEMSG_NODIR_20_LD:
    case SAVEMSG_NODIR_30_LD:
    case SAVEMSG_NODIR_40_LD:
    case SAVEMSG_DATA_BRK:
        result = SAVERES_CANCEL;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_MEMFULL:
        result = SAVEMSG_OK | SAVEMSG_MEMFULL2;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_MEMFULL2:
        result = SAVERES_CANCEL;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NOFORMAT:
        result = SAVEMSG_YESNO | SAVEMSG_NOFORMAT2;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NOFORMAT2:
        if ( !sel )
        {
            result = SAVERES_CANCEL;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            if ( !port )
            {
                result = SAVEMSG_BUSY | SAVEMSG_FORMAT1;
            }
            else
            {
                result = SAVEMSG_BUSY | SAVEMSG_FORMAT2;
            }
            proccess = SAVESYS_FORMAT;
        }
        break;
    case SAVEMSG_FORMATEND:
        result = SAVERES_RETRY;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NODIR_10:
        result = SAVEMSG_YESNO | SAVEMSG_NODIR_11;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NODIR_20:
        result = SAVEMSG_YESNO | SAVEMSG_NODIR_21;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NODIR_30:
        result = SAVEMSG_YESNO | SAVEMSG_NODIR_31;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NODIR_40:
        result = SAVEMSG_YESNO | SAVEMSG_NODIR_41;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NODIR_11:
    case SAVEMSG_NODIR_21:
    case SAVEMSG_NODIR_31:
    case SAVEMSG_NODIR_41:
        if ( !sel )
        {
            result = SAVERES_CANCEL;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            if ( !port )
            {
                result = SAVEMSG_BUSY | SAVEMSG_MKDIR1;
            }
            else
            {
                result = SAVEMSG_BUSY | SAVEMSG_MKDIR2;
            }
            proccess = SAVESYS_MKDIR;
        }
        break;
    case SAVEMSG_MKDIREND:
        result = SAVERES_RETRY;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_NEWWRITE:
        if ( !sel )
        {
            result = SAVERES_DONE;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            result = SAVERES_BUSY;
            proccess = SAVESYS_SAVE;
        }
        break;
    case SAVEMSG_OVERWRITE:
        if ( !sel )
        {
            result = SAVERES_DONE;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            result = SAVERES_BUSY;
            proccess = SAVESYS_OVERWRITE;
        }
        break;
    case SAVEMSG_LOAD:
        if ( !sel )
        {
            result = SAVERES_DONE;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            result = SAVERES_BUSY;
            proccess = SAVESYS_LOAD;
        }
        break;
    case SAVEMSG_LOADPREV:
        if ( !sel )
        {
            result = SAVERES_DONE;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            result = SAVERES_BUSY;
            proccess = SAVESYS_LOADPREV;
        }
        break;
    case SAVEMSG_NOCARD_Boot:
    case SAVEMSG_MEMFULL_Boot:
        if ( !sel )
        {
            // stands in for what retail had here: the branch stays, with
            // nothing emitted in it
            sel = 0;
        }
        else
        {
            result = SAVERES_DONE;
            proccess = SAVESYS_WAIT;
        }
        break;
    case SAVEMSG_ClrDataOVERWRITE_10:
        result = SAVEMSG_YESNO | SAVEMSG_ClrDataOVERWRITE_11;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_ClrDataOVERWRITE_20:
        result = SAVEMSG_YESNO | SAVEMSG_ClrDataOVERWRITE_21;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_ClrDataOVERWRITE_30:
        result = SAVEMSG_YESNO | SAVEMSG_ClrDataOVERWRITE_31;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_ClrDataOVERWRITE_40:
        result = SAVEMSG_YESNO | SAVEMSG_ClrDataOVERWRITE_41;
        proccess = SAVESYS_WAIT;
        break;
    case SAVEMSG_ClrDataOVERWRITE_11:
    case SAVEMSG_ClrDataOVERWRITE_21:
    case SAVEMSG_ClrDataOVERWRITE_31:
    case SAVEMSG_ClrDataOVERWRITE_41:
        if ( !sel )
        {
            result = SAVERES_DONE;
            proccess = SAVESYS_WAIT;
        }
        else
        {
            result = SAVERES_BUSY;
            proccess = SAVESYS_OVERWRITE;
        }
        break;
    default:
        result = SAVERES_DONE;
        break;
    }
}
#endif

/*
================
ccSaveSys::GetMessage
================
*/
char *ccSaveSys::GetMessage( int pn )
{
    char *str;
    str = saveSysMsg[pn & SAVEMSG_ID_MASK];
    return str;
}

/*
================
ccSaveData::ccSaveData
================
*/
ccSaveData::ccSaveData()
{
    int i;
    char *sdc;
    for ( i = 0; i < sizeof( ccSaveData ); i++ )
    {
        sdc = (char *)this + i;
        *sdc = 0;
    }
    Init( 0 );
}

/*
================
ccSaveData::~ccSaveData
================
*/
ccSaveData::~ccSaveData()
{

}

/*
================
ccSaveData::Init
================
*/
#ifdef NON_MATCHING // 001743d0 Init__10ccSaveDataFi OPEN: 4 words, needs ccSound getters (sndSYS.h)
void ccSaveData::Init( int flag )
{
    int i;                                   // s0
    int j;                                   // s1
    ccItemList *il;                          // a0
    short *sl;                               // a0
    GROWTH_PARAM *g;                         // v0

    plRealName[0] = 0;
    il = plItemList;
    for ( j = 0; j < 99; j++ )
    {
        il->id = -1;
        il->category = -1;
        il->num = 0;
        il++;
    }
    for ( j = 0; j < 320; j++ )
    {
        impItemList[j] = 0;
    }
    for ( i = 0; i < 18; i++ )
    {
        il = itemList[i];
        for ( j = 0; j < 40; j++ )
        {
            il->id = -1;
            il->category = -1;
            il->num = 0;
            il++;
        }
        sl = skillList[i];
        for ( j = 0; j < 20; j++ )
        {
            *sl++ = -1;
        }
    }
    partyMemberFlag = 0;
    partyMemberCall = 0x3fffe;
    partyMemberExp = 0;
    partyMemberSave = 0;
    townMoveFlag = 1;
    lastTown = 0;
    assignPADaction = PADBTN_CROSS;
    assignPADpersonal = PADBTN_TRIANGLE;
    assignPADchat = PADBTN_SQUARE;
    assignPADoption = PADBTN_START;
    assignPADmap = PADBTN_SELECT;
    assignPADok = PADBTN_CROSS;
    assignPADcancel = PADBTN_CIRCLE;
    assignPADcamIn = PADBTN_R1;
    assignPADcamOut = PADBTN_R2;
    assignPADcamReset = PADBTN_L1;
    assignPADcamMode = PADBTN_L2;
    newGameFlag = 0;
    if ( !flag )
    {
        camType = 0;
        vibration = 1;
        voice = 1;
        screenX = 0;
        screenY = 0;
        mainVol = ccSnd->mainVol;
        seVol = ccSnd->seVol;
        bgmVol = ccSnd->bgmVol;
        output = ccSnd->outputMode;
        drainDemo = 1;
    }
    playTime = 0;
    clearFlag = 0;
    parodyFlag = 0;
    for ( i = 0; i < 5; i++ )
    {
        for ( j = 0; j < 5; j++ )
        {
            gateList[i][j] = 0;
            gateListMark[i][j] = 0;
        }
    }
    for ( i = 0; i < 5; i++ )
    {
        for ( j = 0; j < 64; j++ )
        {
            gateOrderList[i][j] = -1;
        }
    }
    for ( i = 0; i < 5; i++ )
    {
        for ( j = 0; j < 20; j++ )
        {
            gateRecord[i][j] = -1;
        }
    }
    for ( i = 0; i < 15; i++ )
    {
        wordList[i] = 0;
    }
    for ( i = 0; i < 512; i++ )
    {
        eventFlag[i] = 0;
    }
    for ( i = 0; i < 80; i++ )
    {
        eventStatus[i] = 0;
    }
    for ( i = 0; i < 160; i++ )
    {
        for ( j = 0; j < 6; j++ )
        {
            eventEntry[i][j] = -1;
        }
    }
    dtWallpaper = ORIGINAL_WALL_1;
    for ( i = 0; i < 3; i++ )
    {
        dtWallpaperList[i] = 0;
    }
    dtBgm = MAX_WAVE_NUM;
    for ( i = 0; i < 3; i++ )
    {
        dtBgmList[i] = 0;
    }
    for ( i = 0; i < 5; i++ )
    {
        dtStrList[i] = 0;
    }
    for ( i = 0; i < 512; i++ )
    {
        mailList[i] = 0;
        mailOrderList[i] = -1;
    }
    for ( i = 0; i < 128; i++ )
    {
        webnewsList[i] = 0;
    }
    for ( i = 0; i < 128; i++ )
    {
        for ( j = 0; j < 48; j++ )
        {
            bbsList[i][j] = 0;
        }
    }
    fountainNum = 0;
    for ( i = 0; i < 100; i++ )
    {
        fountainRecord[i] = -1;
    }
    for ( i = 0; i < 32; i++ )
    {
        areaBan[i][0] = -1;
        areaBan[i][1] = -1;
        areaBan[i][2] = -1;
        areaBan[i][3] = -1;
    }
    // shipped bug: protectArea holds 5; this also clears the start of
    // fountainRecord
    for ( i = 0; i < 32; i++ )
    {
        protectArea[i] = 0;
    }
    erosion = 0;
    crisis = 0;
    tactics = 7;
    plcol = 0;
    for ( i = 0; i < 5; i++ )
    {
        g = &growth[i];
        g->level = 0;
        g->size = 0;
        g->smell = 0;
        g->crooked = 0;
        g->cruel = 0;
        g->iq = 0;
        g->pure = 0;
        g->type[0] = g->type[1] = g->type[2] = 0;
        g->foodNum = -1;
    }
    for ( i = 0; i < 18; i++ )
    {
        talkNum[i] = 0;
    }
    timeIdolRank = -1;
    for ( i = 0; i < 5; i++ )
    {
        for ( j = 0; j < 2; j++ )
        {
            strcpy( timeIdolRankStr[i][j], timeIdolRankDefStr[i * 2 + j] );
        }
    }
    for ( i = 0; i < 8; i++ )
    {
        hyProccess[i][0] = 0;
        hyProccess[i][1] = 0;
        hyProccess[i][2] = 0;
        hyProccess[i][3] = 0;
    }
    hyItem = 0;
    drainCount = 0;
    drainEvolution = 0;
    areaCount = 0;
    circleCount = 0;
    circleCompleteFieldCount = 0;
    circleCompleteDungeonCount = 0;
    for ( i = 0; i < 77; i++ )
    {
        pcTradeCount[i] = -1;
    }
    for ( i = 0; i < 313; i++ )
    {
        enemyKillCount[i] = 0;
        enemyKillArea[i][0] = -1;
        enemyKillArea[i][1] = -1;
        enemyKillArea[i][2] = -1;
        enemyKillArea[i][3] = -1;
    }
    for ( i = 0; i < 17; i++ )
    {
        partyTime[i] = 0;
    }
    for ( i = 0; i < 17; i++ )
    {
        spcPresent[i] = 0;
    }
    itemBoxCount = 0;
    itemObjCount = 0;
    symbolCount = 0;
    for ( i = 0; i < 20; i++ )
    {
        pucciFoodCount[i] = 0;
    }
    itemIdolCount = 0;
    fountainCount[0] = 0;
    fountainCount[1] = 0;
    for ( i = 0; i < 9; i++ )
    {
        inuCount[i] = 0;
    }
    mapMode[0] = 0;
    mapMode[1] = 0;
    mapMode[2] = 0;
    if ( !flag )
    {
        strWinMode = 1;
    }
    cameraMode = 3;
}
#endif

/*
================
ccSaveData::NewGame
================
*/
void ccSaveData::NewGame( int f )
{
    int i;
    int j;
    ccSpcParamData *s;
    ccSpcParam *d;
    ccCharBaseParam *base;
    char *nl;
    for ( i = 0; i < 18; i++ )
    {
        s = &charTbl[i];
        d = &spcParam[i];
        d->base = s->base;
        d->maxHP = s->maxHP;
        d->maxSP = s->maxSP;
        d->elm = s->elm;
        d->equipment = s->equipment;
        d->velocity = s->velocity;
        d->job = s->job;
        d->friendship = s->friendship;
        base = &d->base;
        if ( i == 0 )
        {
            nl = plName;
        }
        else
        {
            nl = spcNameList[i - 1];
        }
        if ( base->name )
        {
            for ( j = 0; j < 20; j++ )
            {
                if ( !( nl[j] = base->name[j] ) )
                {
                    break;
                }
            }
        }
        else
        {
            nl[0] = 0;
        }
        base->name = nl;
        nl = ccsNameList[i];
        if ( s->base.ccsname )
        {
            for ( j = 0; j < 32; j++ )
            {
                if ( !( nl[j] = base->ccsname[j] ) )
                {
                    break;
                }
            }
        }
        else
        {
            nl[0] = 0;
        }
        base->ccsname = nl;
        if ( !f && i == 0 && parodyFlag )
        {
            switch ( volumeNum )
            {
            default:
                base->level = 20;
                break;
            case 2:
                base->level = 50;
                break;
            case 3:
                base->level = 70;
                break;
            case 4:
                base->level = 90;
                break;
            }
        }
    }
    ccResetPlayTime();
    SetDefaultWord();
    InitTradeItem();
    setCameraCtrlType( camType );
    ccPad::actuaterSw = vibration;
    ccSys->SetDisplayOffset( screenX, screenY );
    SetSoundEnv();
}

/*
================
ccSaveData::LoadGame
================
*/
void ccSaveData::LoadGame()
{
    int i;
    ccCharBaseParam *base;
    ccSpcParamData *s;
    char *nl;
    int j;
    for ( i = 0; i < 18; i++ )
    {
        base = &spcParam[i].base;
        if ( i == 0 )
        {
            base->name = plName;
        }
        else
        {
            base->name = spcNameList[i - 1];
        }
        s = &charTbl[i];
        nl = ccsNameList[i];
        if ( s->base.ccsname )
        {
            for ( j = 0; j < 32; j++ )
            {
                if ( !( nl[j] = s->base.ccsname[j] ) )
                {
                    break;
                }
            }
        }
        else
        {
            nl[0] = 0;
        }
        base->ccsname = nl;
        spcParam[i].velocity = s->velocity;
    }
    SetDefaultWord();
    setCameraCtrlType( camType );
    ccPad::actuaterSw = vibration;
    ccSys->SetDisplayOffset( screenX, screenY );
    SetSoundEnv();
}

/*
================
ccSaveData::ConvGame
================
*/
void ccSaveData::ConvGame()
{
    int i;
    int j;
    ccSpcParamData *s;
    ccSpcParam *d;
    ccItemList *il;
    short *sl;
    for ( i = 1; i < 18; i++ )
    {
        if ( !CheckPartyMember( i ) )
        {
            s = &charTbl[i];
            d = &spcParam[i];
            d->base = s->base;
            d->maxHP = s->maxHP;
            d->maxSP = s->maxSP;
            d->elm = s->elm;
            d->equipment = s->equipment;
            d->velocity = s->velocity;
            d->job = s->job;
            d->friendship = s->friendship;
            il = itemList[i];
            for ( j = 0; j < 40; j++ )
            {
                il->id = -1;
                il->category = -1;
                il->num = 0;
                il++;
            }
            sl = skillList[i];
            for ( j = 0; j < 20; j++ )
            {
                *sl++ = -1;
            }
        }
    }
    LoadGame();
    saveData->InitTradeItem();
    newGameFlag = 2;
}

/*
================
ccSaveData::SetDefaultWord
================
*/
void ccSaveData::SetDefaultWord()
{
    if ( volumeNum >= 1 )
    {
        wordList[3] |= 1 << 20;
        wordList[3] |= 1 << 21;
        wordList[3] |= 1 << 22;
        wordList[3] |= 1 << 23;
        wordList[3] |= 1 << 24;
        wordList[3] |= 1 << 25;
        wordList[3] |= 1 << 26;
        wordList[3] |= 1 << 27;
        wordList[3] |= 1 << 28;
        wordList[3] |= 1 << 29;
        wordList[3] |= 1 << 30;
        wordList[3] |= 1 << 31;
        wordList[4] |= 1 << 0;
        wordList[4] |= 1 << 1;
        wordList[4] |= 1 << 3;
        wordList[4] |= 1 << 4;
        wordList[4] |= 1 << 5;
        wordList[4] |= 1 << 6;
        wordList[4] |= 1 << 7;
        wordList[4] |= 1 << 8;
        wordList[4] |= 1 << 9;
        wordList[4] |= 1 << 10;
        wordList[4] |= 1 << 11;
        wordList[4] |= 1 << 12;
        wordList[4] |= 1 << 13;
        wordList[4] |= 1 << 14;
        wordList[4] |= 1 << 15;
        wordList[4] |= 1 << 16;
        wordList[4] |= 1 << 18;
        wordList[4] |= 1 << 19;
        wordList[4] |= 1 << 20;
    }
    if ( volumeNum >= 2 )
    {
        wordList[3] |= 1 << 23;
        wordList[4] |= 1 << 9;
        wordList[4] |= 1 << 21;
        wordList[5] |= 1 << 1;
        wordList[5] |= 1 << 2;
        wordList[5] |= 1 << 3;
        wordList[5] |= 1 << 4;
        wordList[5] |= 1 << 5;
        wordList[5] |= 1 << 6;
        wordList[5] |= 1 << 7;
        wordList[5] |= 1 << 8;
        wordList[5] |= 1 << 9;
        wordList[5] |= 1 << 10;
        wordList[5] |= 1 << 11;
        wordList[5] |= 1 << 12;
        wordList[5] |= 1 << 16;
        wordList[5] |= 1 << 17;
        wordList[5] |= 1 << 18;
        wordList[5] |= 1 << 19;
        wordList[5] |= 1 << 20;
        wordList[5] |= 1 << 21;
        wordList[5] |= 1 << 22;
        wordList[5] |= 1 << 23;
        wordList[5] |= 1 << 24;
        wordList[5] |= 1 << 25;
        wordList[5] |= 1 << 26;
        wordList[5] |= 1 << 27;
        wordList[5] |= 1 << 28;
        wordList[5] |= 1 << 31;
        wordList[6] |= 1 << 0;
        wordList[6] |= 1 << 1;
        wordList[6] |= 1 << 2;
        wordList[6] |= 1 << 3;
        wordList[6] |= 1 << 4;
        wordList[6] |= 1 << 5;
        wordList[6] |= 1 << 6;
        wordList[6] |= 1 << 7;
    }
    if ( volumeNum >= 3 )
    {
        wordList[5] |= 1 << 2;
        wordList[5] |= 1 << 30;
        wordList[6] |= 1 << 13;
        wordList[6] |= 1 << 14;
        wordList[6] |= 1 << 15;
        wordList[6] |= 1 << 16;
        wordList[6] |= 1 << 17;
        wordList[6] |= 1 << 18;
        wordList[6] |= 1 << 19;
        wordList[6] |= 1 << 20;
        wordList[6] |= 1 << 21;
        wordList[6] |= 1 << 22;
        wordList[6] |= 1 << 23;
        wordList[6] |= 1 << 24;
        wordList[6] |= 1 << 25;
        wordList[6] |= 1 << 26;
        wordList[6] |= 1 << 27;
        wordList[6] |= 1 << 29;
        wordList[6] |= 1 << 30;
        wordList[6] |= 1 << 31;
        wordList[7] |= 1 << 0;
        wordList[7] |= 1 << 1;
        wordList[7] |= 1 << 2;
        wordList[7] |= 1 << 3;
        wordList[7] |= 1 << 4;
        wordList[7] |= 1 << 5;
        wordList[7] |= 1 << 6;
        wordList[7] |= 1 << 7;
        wordList[7] |= 1 << 8;
        wordList[7] |= 1 << 12;
        wordList[7] |= 1 << 13;
        wordList[7] |= 1 << 14;
        wordList[7] |= 1 << 15;
        wordList[7] |= 1 << 16;
        wordList[7] |= 1 << 17;
        wordList[7] |= 1 << 18;
        wordList[7] |= 1 << 19;
    }
    if ( volumeNum >= 4 )
    {
        wordList[1] |= 1 << 16;
        wordList[6] |= 1 << 30;
        wordList[7] |= 1 << 26;
        wordList[7] |= 1 << 27;
        wordList[7] |= 1 << 28;
        wordList[7] |= 1 << 29;
        wordList[7] |= 1 << 30;
        wordList[7] |= 1 << 31;
        wordList[8] |= 1 << 0;
        wordList[8] |= 1 << 1;
        wordList[8] |= 1 << 2;
        wordList[8] |= 1 << 3;
        wordList[8] |= 1 << 4;
        wordList[8] |= 1 << 5;
        wordList[8] |= 1 << 6;
        wordList[8] |= 1 << 7;
        wordList[8] |= 1 << 10;
        wordList[8] |= 1 << 11;
        wordList[8] |= 1 << 12;
        wordList[8] |= 1 << 13;
        wordList[8] |= 1 << 14;
        wordList[8] |= 1 << 15;
        wordList[8] |= 1 << 16;
        wordList[8] |= 1 << 17;
        wordList[8] |= 1 << 18;
        wordList[8] |= 1 << 19;
        wordList[8] |= 1 << 20;
        wordList[8] |= 1 << 21;
        wordList[8] |= 1 << 25;
        wordList[8] |= 1 << 26;
        wordList[8] |= 1 << 27;
        wordList[8] |= 1 << 28;
        wordList[8] |= 1 << 29;
        wordList[8] |= 1 << 30;
        wordList[8] |= 1 << 31;
        wordList[9] |= 1 << 0;
        wordList[9] |= 1 << 1;
        wordList[9] |= 1 << 2;
        wordList[9] |= 1 << 3;
        wordList[9] |= 1 << 4;
        wordList[9] |= 1 << 5;
        wordList[9] |= 1 << 6;
        wordList[9] |= 1 << 7;
    }
}

/*
================
ccSaveData::InitSpcParam
================
*/
void ccSaveData::InitSpcParam()
{
    int i;
    int j;
    ccItemList *il1;
    ccSpcParam *spc;
    ccItemList *il;
    if ( newGameFlag == 0 || newGameFlag == 2 )
    {
        for ( i = 1; i < 18; i++ )
        {
            if ( newGameFlag == 0 || !CheckPartyMember( i ) )
            {
                spc = spcParam;
                ChangeEquipment( i, ccGetJobWeaponCategory( spc[i].job ), -1 );
                ChangeEquipment( i, EQUIP_HEAD, -1 );
                ChangeEquipment( i, EQUIP_BODY, -1 );
                ChangeEquipment( i, EQUIP_ARM, -1 );
                ChangeEquipment( i, EQUIP_LEG, -1 );
                il1 = spcDefaultItemList[i];
                for ( j = 0; j < 10; j++ )
                {
                    if ( il1->category >= 0 )
                    {
                        AddItem( i, il1->category, il1->id, il1->num );
                    }
                    il1++;
                }
            }
        }
    }
    if ( newGameFlag == 0 )
    {
        ChangeEquipment( 0, ccGetJobWeaponCategory( spcParam[0].job ), -1 );
        ChangeEquipment( 0, EQUIP_HEAD, -1 );
        ChangeEquipment( 0, EQUIP_BODY, -1 );
        ChangeEquipment( 0, EQUIP_ARM, -1 );
        ChangeEquipment( 0, EQUIP_LEG, -1 );
        il = playerDefaultItemList;
        for ( i = 0; i < 24; i++ )
        {
            AddItem( 0, il->category, il->id, il->num );
            il++;
        }
        il = playerDefaultImportantItemList;
        for ( i = 0; i < 24; i++ )
        {
            AddItem( 0, il->category, il->id, il->num );
            il++;
        }
        if ( parodyFlag )
        {
            switch ( volumeNum )
            {
            default:
                spcParam[0].base.level = 1;
                ccSetLevelParam( &spcParam[0], 20 );
                break;
            case 2:
                spcParam[0].base.level = 30;
                ccSetLevelParam( &spcParam[0], 50 );
                break;
            case 3:
                spcParam[0].base.level = 50;
                ccSetLevelParam( &spcParam[0], 70 );
                break;
            case 4:
                spcParam[0].base.level = 70;
                ccSetLevelParam( &spcParam[0], 90 );
                break;
            }
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 0, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 1, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 2, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 3, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 4, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 5, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 6, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 7, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 8, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 9, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 10, 50 );
            AddItem( 0, ITEM_CATEGORY_IMPORTANT, 11, 50 );
        }
    }
}

/*
================
ccSaveData::SetSpcBaseMsg
================
*/
void ccSaveData::SetSpcBaseMsg()
{
    int i;
    ccCharBaseParam *base;
    for ( i = 1; i < 18; i++ )
    {
        base = &spcParam[i].base;
        base->msg = spcMsgTbl[i];
    }
}

/*
================
ccSaveData::SetSpcItemTown
================
*/
void ccSaveData::SetSpcItemTown()
{
    for ( int i = 1; i < 18; i++ )
    {
        if ( CheckPartyMember( i ) && ( partyMemberCall & ( 1 << i ) ) )
        {
            int j;                           // s3
            ccItemList *il;                  // s1
            ccItemList *il0;                 // sp+160
            ccItemList *il1;                 // s2
            ccSpcParam *spc;                 // v0
            int mn;                          // s7
            int pr;                          // v0

            il0 = GetItemList( i );
            il1 = spcDefaultItemList[i];
            spc = &spcParam[i];
            mn = 0;
            il = il0;
            for ( j = 0; j < 40; j++ )
            {
                if ( il->category >= 0 )
                {
                    mn++;
                }
                il++;
            }
            if ( mn - 20 > 0 )
            {
                for ( int dn = 0; mn - 20 > dn; dn++ )
                {
                    int vp;                  // v0
                    int vpn;                 // s5

                    vp = 9999999;
                    vpn = -1;
                    il = il0;
                    for ( int j = 0; j < 40; j++, il++ )
                    {
                        if ( il->category >= 0 )
                        {
                            if ( il->category == ITEM_CATEGORY10 && il->id >= 0
                                && il->id <= 5 )
                            {
                                continue;
                            }
                            if ( il->category == ITEM_CATEGORY10 && il->id >= 18
                                && il->id <= 23 )
                            {
                                continue;
                            }
                            if ( il->category == ITEM_CATEGORY13
                                && il->id == 1 )
                            {
                                continue;
                            }
                            if ( i == 1 && il->category == ITEM_CATEGORY14
                                && il->id == 10 )
                            {
                                continue;
                            }
                            pr = ccGetItemPrice( il->category, il->id );
                            if ( vp >= pr )
                            {
                                vp = pr;
                                vpn = j;
                            }
                        }
                    }
                    if ( vpn < 0 )
                    {
                        break;
                    }
                    il = &saveData->GetItemList( i )[vpn];
                    int vpr = il->num * vp / 2;
                    pr = spc->base.gold + vpr;
                    if ( pr > 9999999 )
                    {
                        pr = 9999999;
                    }
                    spc->base.gold = pr;
                    saveData->DelItem( i, il->category, il->id, il->num );
                }
            }
            for ( j = 0; j < 10; j++ )
            {
                if ( il1->category >= 0 )
                {
                    int pr;                  // s1
                    int n;                   // s4

                    pr = 0;
                    n = GetItemNum( i, il1->category, il1->id );
                    if ( n < il1->num )
                    {
                        pr = ( il1->num - n )
                            * ccGetItemPrice( il1->category, il1->id );
                        AddItem( i, il1->category, il1->id, il1->num - n );
                    }
                    pr = spc->base.gold - pr;
                    if ( pr < 0 )
                    {
                        pr = 0;
                    }
                    spc->base.gold = pr;
                }
                il1++;
            }
        }
    }
}

/*
================
ccSaveData::InitTradeItem
================
*/
void ccSaveData::InitTradeItem()
{
    for ( int i = 1; i < 18; i++ )
    {
        ccItemList *il = spcTradeList[i - 1];
        ccTradeList *tl = spcDefTradeList[i - 1];

        for ( int j = 0; j < 16; j++ )
        {
            il->id = tl->lst.id;
            il->category = tl->lst.category;
            il->num = tl->lst.num;
            tl++;
            il++;
        }
    }
    for ( int i = 0; i < 48; i++ )
    {
        ccItemList *il = npcTradeList[i];
        ccTradeList *tl = npcDefTradeList[i];

        for ( int j = 0; j < 16; j++ )
        {
            il->id = tl->lst.id;
            il->category = tl->lst.category;
            il->num = tl->lst.num;
            tl++;
            il++;
        }
    }
    for ( int i = 0; i < 24; i++ )
    {
        for ( int j = 0; j < 3; j++ )
        {
            // shipped bug: every switch is set from the first of the three
            // lists, tpcTradeList[i][0], not from list j
            if ( tpcTradeList[i][0][0].category >= 0 )
            {
                tpcTradeListSW[i][j] = 1;
            }
            else
            {
                tpcTradeListSW[i][j] = 0;
            }
        }
    }
}

/*
================
ccSaveData::SetTradeItemTown
================
*/
void ccSaveData::SetTradeItemTown()
{
    for ( int i = 1; i < 18; i++ )
    {
        ccItemList *il = spcTradeList[i - 1];
        ccTradeList *tl = spcDefTradeList[i - 1];

        for ( int j = 0; j < 16; j++ )
        {
            if ( tl->sw )
            {
                il->id = tl->lst.id;
                il->category = tl->lst.category;
                il->num = tl->lst.num;
            }
            tl++;
            il++;
        }
    }
    for ( int i = 0; i < 48; i++ )
    {
        ccItemList *il = npcTradeList[i];
        ccTradeList *tl = npcDefTradeList[i];

        for ( int j = 0; j < 15; j++ )
        {
            if ( tl->sw )
            {
                il->id = tl->lst.id;
                il->category = tl->lst.category;
                il->num = tl->lst.num;
            }
            tl++;
            il++;
        }
        // half the time the last slot offers an item near the player's own
        // equipment, unless the list already has it
        if ( rand() & 1 )
        {
            int ca;                          // s7
            int id;                          // v1
            int im;                          // s1
            short *fe;                       // s2
            short *fe0;                      // a0

            ca = rand() % 10;
            id = 0;
            im = 0;
            fe = 0;
            fe0 = 0;
            switch ( ca )
            {
            case EQUIP_WEAPON1:
                id = spcParam[0].equipment.weapon;
                fe0 = fe = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_WEAPON2:
                id = spcParam[0].equipment.weapon;
                fe = feTbl2;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_WEAPON4:
                id = spcParam[0].equipment.weapon;
                fe = feTbl4;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_WEAPON5:
                id = spcParam[0].equipment.weapon;
                fe = feTbl5;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_WEAPON6:
                id = spcParam[0].equipment.weapon;
                fe = feTbl6;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_WEAPON3:
                id = spcParam[0].equipment.weapon;
                fe = feTbl3;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 15];
                break;
            case EQUIP_HEAD:
                id = spcParam[0].equipment.head;
                fe0 = fe = feTblH;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_BODY:
                id = spcParam[0].equipment.body;
                fe0 = fe = feTblA;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_ARM:
                id = spcParam[0].equipment.arm;
                fe0 = fe = feTblG;
                im = f_limitTbl[game->server + 10];
                break;
            case EQUIP_LEG:
                id = spcParam[0].equipment.leg;
                fe0 = fe = feTblB;
                im = f_limitTbl[game->server + 10];
                break;
            }
            if ( im )
            {
                int j;                       // s3

                for ( j = 0; j < im; j++ )
                {
                    if ( id == fe0[j] )
                    {
                        j += rand() % 4 - 1;
                        if ( j > im )
                        {
                            j = im;
                        }
                        else if ( j < 0 )
                        {
                            j = 0;
                        }
                        id = fe[j];
                        im = 0;
                        break;
                    }
                }
                if ( !im )
                {
                    ccItemList *ilt;         // v0

                    im = 0;
                    ilt = npcTradeList[i];
                    for ( int j = 0; j < 15; j++ )
                    {
                        if ( ilt->category == ca && ilt->id == id )
                        {
                            im++;
                            break;
                        }
                        ilt++;
                    }
                    if ( !im )
                    {
                        il->category = ca;
                        il->id = id;
                        il->num = 1;
                    }
                }
            }
        }
    }
}

/*
================
ccCheckSkillCount
================
*/
int ccCheckSkillCount( ccEquipment *eq, int sn, ccSpcParam *d )
{
    ccEquipmentParam *eqp;
    int ret;
    int i;
    ret = 0;
    if ( sn != -1 )
    {
        eqp = ccGetEquipHeadParam( eq->head );
        for ( i = 0; i < 3; i++ )
        {
            if ( eqp->skillID[i] == sn )
            {
                ret++;
            }
        }
        eqp = ccGetEquipBodyParam( eq->body );
        for ( i = 0; i < 3; i++ )
        {
            if ( eqp->skillID[i] == sn )
            {
                ret++;
            }
        }
        eqp = ccGetEquipArmParam( eq->arm );
        for ( i = 0; i < 3; i++ )
        {
            if ( eqp->skillID[i] == sn )
            {
                ret++;
            }
        }
        eqp = ccGetEquipLegParam( eq->leg );
        for ( i = 0; i < 3; i++ )
        {
            if ( eqp->skillID[i] == sn )
            {
                ret++;
            }
        }
        switch ( d->job )
        {
        case 0:
            eqp = ccGetEquipWeapon1Param( eq->weapon );
            break;
        case 1:
            eqp = ccGetEquipWeapon2Param( eq->weapon );
            break;
        case 2:
            eqp = ccGetEquipWeapon3Param( eq->weapon );
            break;
        case 3:
            eqp = ccGetEquipWeapon4Param( eq->weapon );
            break;
        case 4:
            eqp = ccGetEquipWeapon5Param( eq->weapon );
            break;
        case 5:
            eqp = ccGetEquipWeapon6Param( eq->weapon );
            break;
        default:
            eqp = 0;
            break;
        }
        if ( eqp )
        {
            for ( i = 0; i < 3; i++ )
            {
                if ( eqp->skillID[i] == sn )
                {
                    ret++;
                }
            }
        }
    }
    return ret;
}

/*
================
ccSaveData::GetEquipmentNum
================
*/
int ccSaveData::GetEquipmentNum( int id, int type )
{
    ccSpcParam *d;
    ccEquipment *eq;
    d = &spcParam[id];
    eq = &d->equipment;
    return ccGetEquipmentNum( eq, type );
}

/*
================
ccGetEquipmentNum
================
*/
int ccGetEquipmentNum( ccEquipment *eq, int type )
{
    int e;
    e = -1;
    switch ( type )
    {
    case EQUIP_HEAD:
        e = eq->head;
        break;
    case EQUIP_BODY:
        e = eq->body;
        break;
    case EQUIP_ARM:
        e = eq->arm;
        break;
    case EQUIP_LEG:
        e = eq->leg;
        break;
    case EQUIP_WEAPON1:
    case EQUIP_WEAPON2:
    case EQUIP_WEAPON3:
    case EQUIP_WEAPON4:
    case EQUIP_WEAPON5:
    case EQUIP_WEAPON6:
        e = eq->weapon;
        break;
    }
    return e;
}

/*
================
ccSaveData::ChangeEquipment
================
*/
void ccSaveData::ChangeEquipment( int id, int type, int e )
{
    ccSpcParam *d;
    ccEquipment *eq;
    d = &spcParam[id];
    eq = &d->equipment;
    ccChangeEquipment( eq, skillList[id], type, e, d );
}

/*
================
ccChangeEquipment
================
*/
void ccChangeEquipment( ccEquipment *eq, short *sl, int type, int e, ccSpcParam *d )
{
    ccEquipmentParam *eqp;
    int i;
    int j;
    short list[3];
    if ( e != -1 )
    {
        eqp = ccGetEquipParam( type, ccGetEquipmentNum( eq, type ) );
        for ( i = 0; i < 3; i++ )
        {
            if ( ccCheckSkillCount( eq, eqp->skillID[i], d ) < 2 )
            {
                list[i] = eqp->skillID[i];
            }
            else
            {
                list[i] = -1;
            }
        }
        for ( i = 0; i < 3; i++ )
        {
            if ( list[i] != -1 )
            {
                for ( j = 0; j < 20; j++ )
                {
                    if ( sl[j] == list[i] )
                    {
                        sl[j] = -1;
                        break;
                    }
                }
            }
        }
        switch ( type )
        {
        case EQUIP_HEAD:
            eq->head = e;
            break;
        case EQUIP_BODY:
            eq->body = e;
            break;
        case EQUIP_ARM:
            eq->arm = e;
            break;
        case EQUIP_LEG:
            eq->leg = e;
            break;
        case EQUIP_WEAPON1:
        case EQUIP_WEAPON2:
        case EQUIP_WEAPON3:
        case EQUIP_WEAPON4:
        case EQUIP_WEAPON5:
        case EQUIP_WEAPON6:
            eq->weapon = e;
            break;
        }
    }
    else
    {
        e = ccGetEquipmentNum( eq, type );
    }
    eqp = ccGetEquipParam( type, e );
    for ( i = 0; i < 3; i++ )
    {
        if ( eqp->skillID[i] != -1 )
        {
            ccAddSkill( sl, eqp->skillID[i] );
        }
    }
    if ( eq->head == 60 && eq->body == 60 && eq->arm == 60 && eq->leg == 60 )
    {
        ccAddSkill( sl, SKILLID_SET_60 );
    }
    else if ( eq->head == 61 && eq->body == 61 && eq->arm == 61
        && eq->leg == 61 )
    {
        ccAddSkill( sl, SKILLID_SET_61 );
    }
    else if ( eq->head == 62 && eq->body == 62 && eq->arm == 62
        && eq->leg == 62 )
    {
        ccAddSkill( sl, SKILLID_SET_62 );
    }
    else if ( eq->head == 63 && eq->body == 63 && eq->arm == 63
        && eq->leg == 63 )
    {
        ccAddSkill( sl, SKILLID_SET_63 );
    }
    else
    {
        ccDelSkill( sl, SKILLID_SET_60 );
        ccDelSkill( sl, SKILLID_SET_61 );
        ccDelSkill( sl, SKILLID_SET_62 );
        ccDelSkill( sl, SKILLID_SET_63 );
    }
    if ( eq->head == 68 && eq->body == 67 && eq->arm == 66 && eq->leg == 67
        && eq->weapon == 8 )
    {
        ccAddSkill( sl, SKILLID_SET_MIXED );
    }
    else
    {
        ccDelSkill( sl, SKILLID_SET_MIXED );
    }
}

// where each category's items go when AddItem sorts a list: the category and
// the first id past its last (invented names for the columns)
static short addItemCategoryTbl[15][2] =
{
    { 10, 24 }, { 13, 3 }, { 11, 72 }, { 12, 34 }, { 14, 22 },
    { 0, 82 }, { 1, 77 }, { 2, 97 }, { 3, 75 }, { 4, 74 },
    { 5, 76 }, { 6, 69 }, { 7, 68 }, { 8, 67 }, { 9, 68 }
};

/*
================
ccSaveData::AddSkill
================
*/
void ccSaveData::AddSkill( int pid, int n )
{
    ccAddSkill( skillList[pid], n );
}

/*
================
ccAddSkill
================
*/
void ccAddSkill( short *sl, int n )
{
    short sls[20];                           // sp
    int ix;
    if ( n >= 2 && n < 6 )
    {
        n = 2;
    }
    ix = -1;
    for ( int i = 0; i < 20; i++ )
    {
        if ( sl[i] == n )
        {
            return;
        }
        if ( ix < 0 && sl[i] == -1 )
        {
            ix = i;
        }
        sls[i] = sl[i];
    }
    if ( ix >= 0 )
    {
        sl[ix] = n;
        sls[ix] = n;
    }
    for ( int i = 0; i < 20; i++ )
    {
        n = 304;
        ix = -1;
        for ( int j = 0; j < 20; j++ )
        {
            if ( sls[j] >= 0 && sls[j] < n )
            {
                n = sls[j];
                ix = j;
            }
        }
        if ( n == 304 )
        {
            n = -1;
        }
        else
        {
            sls[ix] = -1;
        }
        sl[i] = n;
    }
}

/*
================
ccDelSkill
================
*/
void ccDelSkill( short *sl, int n )
{
    for ( int i = 0; i < 20; i++ )
    {
        if ( sl[i] == n )
        {
            sl[i] = -1;
        }
    }
}

/*
================
ccSaveData::AddItem
================
*/
void ccSaveData::AddItem( int pid, int ca, int iid, int n )
{
    if ( pid == 0 && ca == ITEM_CATEGORY_IMPORTANT )
    {
        n += impItemList[iid];
        if ( n > 99 )
        {
            n = 99;
        }
        impItemList[iid] = n;
    }
    else
    {
        ccItemList *il0;                     // t1
        ccItemList *il1;                     // t2
        ccItemList ils[40];                  // sp

        il0 = GetItemList( pid );
        il1 = 0;
        for ( int i = 0; i < 40; i++ )
        {
            ils[i] = *il0;
            if ( il0->id == iid && il0->category == ca )
            {
                il1 = &ils[i];
            }
            else if ( !il1 && il0->id < 0 )
            {
                il1 = &ils[i];
            }
            il0->category = -1;
            il0->id = -1;
            il0->num = 0;
            il0++;
        }
        if ( il1 )
        {
            il1->id = iid;
            il1->category = ca;
            int in = il1->num + n;
            if ( in > 99 )
            {
                in = 99;
            }
            il1->num = in;
        }
        for ( int c = 0; c < 15; c++ )
        {
            ca = addItemCategoryTbl[c][0];
            for ( int i = 0; i < 40; i++ )
            {
                iid = addItemCategoryTbl[c][1];
                int ix = -1;
                for ( int j = 0; j < 40; j++ )
                {
                    if ( ils[j].category == ca && ils[j].id < iid )
                    {
                        iid = ils[j].id;
                        n = ils[j].num;
                        ix = j;
                    }
                }
                if ( ix < 0 )
                {
                    break;
                }
                ils[ix].category = -1;
                ils[ix].id = -1;
                ils[ix].num = 0;
                for ( int j = 0; j < 40; j++ )
                {
                    if ( GetItemList( pid )[j].id < 0 )
                    {
                        GetItemList( pid )[j].category = ca;
                        GetItemList( pid )[j].id = iid;
                        GetItemList( pid )[j].num = n;
                        break;
                    }
                }
            }
        }
    }
}

/*
================
ccSaveData::GetItemNum
================
*/
int ccSaveData::GetItemNum( int pid, int ca, int iid )
{
    int ret;
    ret = 0;
    if ( pid == 0 && ca == ITEM_CATEGORY_IMPORTANT )
    {
        ret = impItemList[iid];
    }
    else
    {
        ccItemList *il;                      // a0
        int i;                               // a1

        il = itemList[pid];
        for ( i = 0; i < 40; i++ )
        {
            if ( il->id == iid && il->category == ca )
            {
                ret = il->num;
                break;
            }
            il++;
        }
    }
    return ret;
}

/*
================
ccSaveData::GetItemSlot
================
*/
int ccSaveData::GetItemSlot( int pid )
{
    int ret;
    ccItemList *il;
    int i;
    ret = -1;
    il = itemList[pid];
    for ( i = 0; i < 40; i++ )
    {
        if ( il->id < 0 && il->category < 0 )
        {
            ret = i;
            break;
        }
        il++;
    }
    return ret;
}

/*
================
ccSaveData::GetPlItemSlot
================
*/
int ccSaveData::GetPlItemSlot()
{
    int ret;
    ccItemList *il;
    int i;
    ret = -1;
    il = plItemList;
    for ( i = 0; i < 99; i++ )
    {
        if ( il->id < 0 && il->category < 0 )
        {
            ret = i;
            break;
        }
        il++;
    }
    return ret;
}

/*
================
ccSaveData::DelItem
================
*/
void ccSaveData::DelItem( int pid, int ca, int iid, int n )
{
    if ( pid == 0 && ca == ITEM_CATEGORY_IMPORTANT )
    {
        int n0;                              // v1

        n0 = impItemList[iid] - n;
        if ( n0 < 0 )
        {
            n0 = 0;
        }
        impItemList[iid] = n0;
    }
    else
    {
        ccItemList *il;                      // a0
        int i;                               // a1

        il = itemList[pid];
        for ( i = 0; i < 40; i++ )
        {
            if ( il->id == iid && il->category == ca )
            {
                if ( il->num > n )
                {
                    il->num -= n;
                }
                else
                {
                    il->id = -1;
                    il->category = -1;
                    il->num = 0;
                }
                break;
            }
            il++;
        }
    }
}

/*
================
ccSaveData::AddPlItem
================
*/
void ccSaveData::AddPlItem( int ca, int iid, int n )
{
    ccItemList *il0;
    ccItemList *il1;
    ccItemList ils[99];                      // sp

    il0 = plItemList;
    il1 = 0;
    for ( int i = 0; i < 99; i++ )
    {
        ils[i] = *il0;
        if ( il0->id == iid && il0->category == ca )
        {
            il1 = &ils[i];
        }
        else if ( !il1 && il0->id < 0 )
        {
            il1 = &ils[i];
        }
        il0->category = -1;
        il0->id = -1;
        il0->num = 0;
        il0++;
    }
    if ( il1 )
    {
        il1->id = iid;
        il1->category = ca;
        il1->num += n;
        if ( il1->num > 99 )
        {
            il1->num = 99;
        }
    }
    il0 = plItemList;
    for ( int c = 0; c < 15; c++ )
    {
        ca = addItemCategoryTbl[c][0];
        for ( int i = 0; i < 99; i++ )
        {
            iid = addItemCategoryTbl[c][1];
            int ix = -1;
            for ( int j = 0; j < 99; j++ )
            {
                if ( ils[j].category == ca && ils[j].id < iid )
                {
                    iid = ils[j].id;
                    n = ils[j].num;
                    ix = j;
                }
            }
            if ( ix < 0 )
            {
                break;
            }
            ils[ix].category = -1;
            ils[ix].id = -1;
            ils[ix].num = 0;
            for ( int j = 0; j < 99; j++ )
            {
                if ( il0[j].id < 0 )
                {
                    il0[j].category = ca;
                    il0[j].id = iid;
                    il0[j].num = n;
                    break;
                }
            }
        }
    }
}

/*
================
ccSaveData::DelPlItem
================
*/
void ccSaveData::DelPlItem( int ca, int iid, int n )
{
    ccItemList *il;
    int i;
    il = plItemList;
    for ( i = 0; i < 99; i++ )
    {
        if ( il->id == iid && il->category == ca )
        {
            if ( il->num > n )
            {
                il->num -= n;
            }
            else
            {
                il->id = -1;
                il->category = -1;
                il->num = 0;
            }
            break;
        }
        il++;
    }
}

/*
================
ccSaveData::GetPlItemNum
================
*/
int ccSaveData::GetPlItemNum( int ca, int iid )
{
    int ret;
    ccItemList *il;
    int i;
    ret = 0;
    il = plItemList;
    for ( i = 0; i < 99; i++ )
    {
        if ( il->id == iid && il->category == ca )
        {
            ret = il->num;
            break;
        }
        il++;
    }
    return ret;
}

/*
================
ccSaveData::AddFriendship
================
*/
void ccSaveData::AddFriendship( int sid, int num )
{
    int lim[5] = { 1000, 250, 500, 750, 1000 };
    ccSpcParam *d;
    d = &spcParam[sid];
    spcParam[sid].friendship += num;
    if ( spcParam[sid].friendship < 0 )
    {
        d->friendship = 0;
    }
    else if ( spcParam[sid].friendship > lim[volumeNum] )
    {
        d->friendship = lim[volumeNum];
    }
}

/*
================
ccSaveData::DelSpcTradeList
================
*/
void ccSaveData::DelSpcTradeList( int pid, int n )
{
    ccItemList *il;
    il = &spcTradeList[pid][n];
    il->category = -1;
    il->id = -1;
    il->num = 0;
}

/*
================
ccSaveData::DelNpcTradeList
================
*/
void ccSaveData::DelNpcTradeList( int pid, int n )
{
    ccItemList *il;
    il = &npcTradeList[pid][n];
    il->category = -1;
    il->id = -1;
    il->num = 0;
}

/*
================
ccSaveData::CheckWriteBbs
================
*/
void ccSaveData::CheckWriteBbs( int &t, int &m )
{
    int tn;
    int mn;
    t = -1;
    m = -1;
    for ( tn = 0; tn < 128; tn++ )
    {
        for ( mn = 0; mn < 48; mn++ )
        {
            if ( bbsList[tn][mn] == 7 )
            {
                t = tn;
                m = mn;
                return;
            }
        }
    }
}

/*
================
ccSaveData::CheckEventEntry
================
*/
int ccSaveData::CheckEventEntry( int num )
{
    int ret;
    int fn;
    ret = 0;
    fn = game->field;
    if ( fn && fn <= 160 && num / 32 < 6 )
    {
        ret = eventEntry[fn - 1][num / 32] & ( 1 << ( num % 32 ) );
        if ( ret )
        {
            ret = 1;
        }
    }
    return ret;
}

/*
================
ccSaveData::ClearEventEntry
================
*/
void ccSaveData::ClearEventEntry( int num )
{
    int fn;
    fn = game->field;
    if ( fn && fn <= 160 && num / 32 < 6 )
    {
        eventEntry[fn - 1][num / 32] &= ~( 1 << ( num % 32 ) );
    }
}

/*
================
ccSaveData::SetGateList
================
*/
void ccSaveData::SetGateList( int t, int n )
{
    int i;
    gateList[t][n / 32] |= 1 << ( n % 32 );
    for ( i = 0; i < 64; i++ )
    {
        if ( gateOrderList[t][i] == n )
        {
            gateOrderList[t][i] = -1;
        }
    }
    for ( i = 63; i > 0; i-- )
    {
        gateOrderList[t][i] = gateOrderList[t][i - 1];
    }
    gateOrderList[t][0] = n;
}

/*
================
ccSaveData::SetGateRecord
================
*/
void ccSaveData::SetGateRecord( int t, int n )
{
    int i;
    for ( i = 0; i < 20; i++ )
    {
        if ( gateRecord[t][i] == n )
        {
            return;
        }
    }
    for ( i = 19; i > 0; i-- )
    {
        gateRecord[t][i] = gateRecord[t][i - 1];
    }
    gateRecord[t][0] = n;
}

/*
================
ccSaveData::CheckFountain
================
*/
int ccSaveData::CheckFountain( int w )
{
    int ret;
    int i;
    // a fountain record keeps the server in the top three bits
    w |= (unsigned int)game->server << 29;
    ret = 0;
    for ( i = 0; i < 100; i++ )
    {
        if ( fountainRecord[i] == w )
        {
            ret = 1;
            break;
        }
    }
    return ret;
}

/*
================
ccSaveData::SetFountain
================
*/
void ccSaveData::SetFountain( int w )
{
    if ( !CheckFountain( w ) )
    {
        w |= game->server << 29;
        fountainRecord[fountainNum] = w;
        fountainNum++;
        if ( fountainNum >= 100 )
        {
            fountainNum = 0;
        }
    }
}

/*
================
ccSaveData::CheckAreaBan
================
*/
int ccSaveData::CheckAreaBan( int field, int dungeon, int floor, int block )
{
    int ret;
    int i;
    ret = 0;
    for ( i = 0; i < 32; i++ )
    {
        if ( areaBan[i][0] == field && areaBan[i][1] == dungeon
            && areaBan[i][2] == floor && areaBan[i][3] == block )
        {
            ret = 1;
            break;
        }
    }
    return ret;
}

/*
================
ccSaveData::SetAreaBan
================
*/
void ccSaveData::SetAreaBan( int field, int dungeon, int floor, int block )
{
    for ( int i = 0; i < 32; i++ )
    {
        if ( areaBan[i][0] == field && areaBan[i][1] == dungeon
            && areaBan[i][2] == floor && areaBan[i][3] == block )
        {
            return;
        }
    }
    for ( int i = 0; i < 32; i++ )
    {
        if ( areaBan[i][0] == -1 && areaBan[i][1] == -1
            && areaBan[i][2] == -1 && areaBan[i][3] == -1 )
        {
            areaBan[i][0] = field;
            areaBan[i][1] = dungeon;
            areaBan[i][2] = floor;
            areaBan[i][3] = block;
            break;
        }
    }
}

/*
================
ccSaveData::ClearAreaBan
================
*/
void ccSaveData::ClearAreaBan( int field, int dungeon, int floor, int block )
{
    int i;
    for ( i = 0; i < 32; i++ )
    {
        if ( areaBan[i][0] == field && areaBan[i][1] == dungeon
            && areaBan[i][2] == floor && areaBan[i][3] == block )
        {
            areaBan[i][0] = -1;
            areaBan[i][1] = -1;
            areaBan[i][2] = -1;
            areaBan[i][3] = -1;
        }
    }
}

/*
================
ccSaveData::SetSoundEnv
================
*/
void ccSaveData::SetSoundEnv()
{
    ccSetMainVol( mainVol );
    ccSetBgmVol( bgmVol );
    ccSetSeVol( seVol );
    ccSetOutputMode( output );
}

/*
================
ccSaveData::CheckTradeCount
================
*/
int ccSaveData::CheckTradeCount( int charType, int id )
{
    int ret;
    ret = -1;
    if ( charType & 4 )
    {
        ret = pcTradeCount[id - 1];
    }
    else if ( charType & 0x18 )
    {
        if ( id >= 30 && id < 66 )
        {
            ret = pcTradeCount[id - 13];
        }
        else if ( id >= 66 && id < 80 )
        {
            ret = pcTradeCount[id - 13];
        }
    }
    return ret;
}

/*
================
ccSaveData::AddTradeCount
================
*/
void ccSaveData::AddTradeCount( int charType, int id )
{
    int idn;
    idn = 0;
    if ( charType & 4 )
    {
        idn = id - 1;
    }
    else if ( charType & 0x18 )
    {
        if ( id >= 30 && id < 66 )
        {
            idn = id - 13;
        }
        else if ( id >= 66 && id < 80 )
        {
            idn = id - 13;
        }
    }
    pcTradeCount[idn]++;
    if ( pcTradeCount[idn] > 99 )
    {
        pcTradeCount[idn] = 99;
    }
}

/*
================
ccSaveData::AddLvErosion
================
*/
#ifdef NON_MATCHING // 001787a0 AddLvErosion__10ccSaveDataFif OPEN: 47 words, register/size: retail copies n to t1 before the table init and sign-extends fptosi's result
void ccSaveData::AddLvErosion( int n, float f )
{
    int erosionTbl[16] =
    {
        7, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 20
    };

    if ( n < -5 )
    {
        n = -5;
    }
    else if ( n > 10 )
    {
        n = 10;
    }
    erosion += f * erosionTbl[n + 5];
    if ( erosion > 100 )
    {
        erosion = 100;
    }
}
#endif

/*
================
ccSaveData::SetTimeIdolRank
================
*/
void ccSaveData::SetTimeIdolRank( int r, char *n, char *t )
{
    int ro;
    int i;
    if ( r < 0 || r > 4 )
    {
        return;
    }
    ro = timeIdolRank;
    if ( r != ro )
    {
        if ( ro < 0 )
        {
            ro = 4;
        }
        timeIdolRank = r;
        for ( i = ro; i > r; i-- )
        {
            strcpy( timeIdolRankStr[i][0], timeIdolRankStr[i - 1][0] );
            strcpy( timeIdolRankStr[i][1], timeIdolRankStr[i - 1][1] );
        }
    }
    strcpy( timeIdolRankStr[r][0], n );
    strcpy( timeIdolRankStr[r][1], t );
}

/*
================
ccSaveData::CheckTimeIdolRankIn
================
*/
int ccSaveData::CheckTimeIdolRankIn( int t )
{
    int ret;
    int i;
    char *strt;
    int h;
    int m;
    int s;
    int tt;
    ret = -1;
    for ( i = 0; i < 5; i++ )
    {
        strt = timeIdolRankStr[i][1];
        h = sjis2dec( strt );
        m = sjis2dec( strt + 3 );
        s = sjis2dec( strt + 6 );
        tt = h * 216000 + m * 3600 + s * 60;
        if ( t < tt )
        {
            ret = i;
            break;
        }
    }
    return ret;
}

/*
================
ccSaveData::CheckMail
================
*/
int ccSaveData::CheckMail( int num )
{
    int ret;
    ret = mailList[num];
    if ( ret == 1 )
    {
        mailList[num] = 2;
    }
    return ret;
}

/*
================
ccSaveData::NewMail
================
*/
void ccSaveData::NewMail( int num )
{
    for ( int i = 0; i < 512; i++ )
    {
        if ( mailOrderList[i] == num )
        {
            return;
        }
    }
    mailList[num] = 1;
    for ( int i = 0; i < 512; i++ )
    {
        if ( mailOrderList[i] < 0 )
        {
            mailOrderList[i] = num;
            break;
        }
    }
}

/*
================
ccSaveData::ReadNewMail
================
*/
void ccSaveData::ReadNewMail( int num )
{
    for ( int i = 0; i < 512; i++ )
    {
        if ( mailOrderList[i] == num )
        {
            return;
        }
    }
    mailList[num] = 4;
    for ( int i = 0; i < 512; i++ )
    {
        if ( mailOrderList[i] < 0 )
        {
            mailOrderList[i] = num;
            break;
        }
    }
}

/*
================
ccGetItemName
================
*/
char *ccGetItemName( int category, int id )
{
    char *str;
    str = 0;
    switch ( category )
    {
    case EQUIP_WEAPON1:
    case EQUIP_WEAPON2:
    case EQUIP_WEAPON3:
    case EQUIP_WEAPON4:
    case EQUIP_WEAPON5:
    case EQUIP_WEAPON6:
    case EQUIP_HEAD:
    case EQUIP_BODY:
    case EQUIP_ARM:
    case EQUIP_LEG:
        str = ccGetEquipParam( category, id )->name;
        break;
    case ITEM_CATEGORY10:
    case ITEM_CATEGORY11:
    case ITEM_CATEGORY12:
    case ITEM_CATEGORY13:
    case ITEM_CATEGORY14:
    case ITEM_CATEGORY_IMPORTANT:
        str = ccGetItemParam( ITEM_CODE( category, id ) )->name;
        break;
    }
    return str;
}

/*
================
ccGetItemName
================
*/
char *ccGetItemName( ccItemList *il )
{
    return ccGetItemName( il->category, il->id );
}

/*
================
ccGetItemComment
================
*/
char *ccGetItemComment( int category, int id )
{
    char *str;
    str = 0;
    switch ( category )
    {
    case EQUIP_WEAPON1:
    case EQUIP_WEAPON2:
    case EQUIP_WEAPON3:
    case EQUIP_WEAPON4:
    case EQUIP_WEAPON5:
    case EQUIP_WEAPON6:
    case EQUIP_HEAD:
    case EQUIP_BODY:
    case EQUIP_ARM:
    case EQUIP_LEG:
        str = ccGetEquipParam( category, id )->str;
        break;
    case ITEM_CATEGORY10:
    case ITEM_CATEGORY11:
    case ITEM_CATEGORY12:
    case ITEM_CATEGORY13:
    case ITEM_CATEGORY14:
    case ITEM_CATEGORY_IMPORTANT:
        str = ccGetItemParam( ITEM_CODE( category, id ) )->str;
        break;
    }
    return str;
}

/*
================
ccGetItemIcon
================
*/
int ccGetItemIcon( int category, int  )
{
    int ret;
    switch ( category )
    {
    case EQUIP_HEAD:
        ret = 9;
        break;
    case EQUIP_BODY:
        ret = 12;
        break;
    case EQUIP_ARM:
        ret = 11;
        break;
    case EQUIP_LEG:
        ret = 13;
        break;
    case EQUIP_WEAPON1:
        ret = 0;
        break;
    case EQUIP_WEAPON2:
        ret = 3;
        break;
    case EQUIP_WEAPON3:
        ret = 5;
        break;
    case EQUIP_WEAPON4:
        ret = 6;
        break;
    case EQUIP_WEAPON5:
        ret = 7;
        break;
    case EQUIP_WEAPON6:
        ret = 1;
        break;
    case ITEM_CATEGORY10:
        ret = 14;
        break;
    case ITEM_CATEGORY11:
        ret = 15;
        break;
    case ITEM_CATEGORY12:
        ret = 16;
        break;
    case ITEM_CATEGORY13:
        ret = 17;
        break;
    case ITEM_CATEGORY14:
        ret = 17;
        break;
    case ITEM_CATEGORY_IMPORTANT:
        ret = 8;
        break;
    }
    return ret;
}

/*
================
ccGetItemIcon
================
*/
int ccGetItemIcon( ccItemList *il )
{
    return ccGetItemIcon( il->category, il->id );
}

/*
================
ccGetItemPrice
================
*/
int ccGetItemPrice( int category, int id )
{
    int r;
    r = 0;
    switch ( category )
    {
    case EQUIP_WEAPON1:
    case EQUIP_WEAPON2:
    case EQUIP_WEAPON3:
    case EQUIP_WEAPON4:
    case EQUIP_WEAPON5:
    case EQUIP_WEAPON6:
    case EQUIP_HEAD:
    case EQUIP_BODY:
    case EQUIP_ARM:
    case EQUIP_LEG:
        r = ccGetEquipParam( category, id )->price;
        break;
    case ITEM_CATEGORY10:
    case ITEM_CATEGORY11:
    case ITEM_CATEGORY12:
    case ITEM_CATEGORY13:
    case ITEM_CATEGORY14:
    case ITEM_CATEGORY_IMPORTANT:
        r = ccGetItemParam( ITEM_CODE( category, id ) )->price;
        break;
    }
    return r;
}

/*
================
ccGetItemPrice
================
*/
int ccGetItemPrice( ccItemList *il )
{
    return ccGetItemPrice( il->category, il->id );
}

/*
================
ccGetItemTradeRate
================
*/
int ccGetItemTradeRate( short *tbl, int category, int id )
{
    int ret;
    ccEquipmentParam *ep;
    ret = 10;
    switch ( category )
    {
    case ITEM_CATEGORY10:
        ret = tbl[0];
        break;
    case ITEM_CATEGORY11:
        ret = tbl[1];
        break;
    case ITEM_CATEGORY12:
        ret = tbl[2];
        break;
    case ITEM_CATEGORY13:
        ret = tbl[3];
        break;
    case ITEM_CATEGORY14:
        ret = tbl[4];
        break;
    case EQUIP_HEAD:
    case EQUIP_BODY:
    case EQUIP_ARM:
    case EQUIP_LEG:
        ep = ccGetEquipParam( category, id );
        if ( ep )
        {
            switch ( ep->level )
            {
            case 1:
                ret = tbl[5];
                break;
            case 2:
                ret = tbl[6];
                break;
            case 3:
                ret = tbl[7];
                break;
            }
        }
        break;
    case EQUIP_WEAPON1:
        ret = tbl[8];
        break;
    case EQUIP_WEAPON2:
        ret = tbl[9];
        break;
    case EQUIP_WEAPON3:
        ret = tbl[10];
        break;
    case EQUIP_WEAPON4:
        ret = tbl[11];
        break;
    case EQUIP_WEAPON5:
        ret = tbl[12];
        break;
    case EQUIP_WEAPON6:
        ret = tbl[13];
        break;
    }
    return ret;
}

/*
================
ccGetItemEditCode
================
*/
int ccGetItemEditCode( int code )
{
    int hi;
    int low;
    ccItemParam *ip;
    ccEquipmentParam *ep;
    int ipn;
    hi = code >> 24;
    low = code & 0xffffff;
    ip = 0;
    ep = 0;
    ipn = 0;
    switch ( hi )
    {
    case 'R':
        hi = ITEM_CATEGORY10;
        ip = ccGetItemParam( ITEM_CODE( ITEM_CATEGORY10, 0 ) );
        ep = 0;
        ipn = 24;
        break;
    case 'D':
        hi = ITEM_CATEGORY11;
        ip = ccGetItemParam( ITEM_CODE( ITEM_CATEGORY11, 0 ) );
        ep = 0;
        ipn = 72;
        break;
    case 'U':
        hi = ITEM_CATEGORY12;
        ip = ccGetItemParam( ITEM_CODE( ITEM_CATEGORY12, 0 ) );
        ep = 0;
        ipn = 34;
        break;
    case 'X':
        hi = ITEM_CATEGORY13;
        ip = ccGetItemParam( ITEM_CODE( ITEM_CATEGORY13, 0 ) );
        ep = 0;
        ipn = 3;
        break;
    case 'T':
        hi = ITEM_CATEGORY14;
        ip = ccGetItemParam( ITEM_CODE( ITEM_CATEGORY14, 0 ) );
        ep = 0;
        ipn = 22;
        break;
    case 'E':
        hi = ITEM_CATEGORY_IMPORTANT;
        ip = ccGetItemParam( ITEM_CODE( ITEM_CATEGORY_IMPORTANT, 0 ) );
        ep = 0;
        ipn = 291;
        break;
    case 'G':
        hi = EQUIP_ARM;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_ARM, 0 ) );
        ipn = 67;
        break;
    case 'B':
        hi = EQUIP_LEG;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_LEG, 0 ) );
        ipn = 68;
        break;
    case 'H':
        hi = EQUIP_HEAD;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_HEAD, 0 ) );
        ipn = 69;
        break;
    case 'A':
        hi = EQUIP_BODY;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_BODY, 0 ) );
        ipn = 68;
        break;
    case '1':
        hi = EQUIP_WEAPON1;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_WEAPON1, 0 ) );
        ipn = 82;
        break;
    case '2':
        hi = EQUIP_WEAPON2;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_WEAPON2, 0 ) );
        ipn = 77;
        break;
    case '3':
        hi = EQUIP_WEAPON3;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_WEAPON3, 0 ) );
        ipn = 97;
        break;
    case '4':
        hi = EQUIP_WEAPON4;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_WEAPON4, 0 ) );
        ipn = 75;
        break;
    case '5':
        hi = EQUIP_WEAPON5;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_WEAPON5, 0 ) );
        ipn = 74;
        break;
    case '6':
        hi = EQUIP_WEAPON6;
        ep = ccGetEquipParam( ITEM_CODE( EQUIP_WEAPON6, 0 ) );
        ipn = 76;
        break;
    }
    if ( ip )
    {
        for ( int i = 0; i < ipn; i++ )
        {
            if ( ip->code == code )
            {
                low = i;
                break;
            }
            ip++;
        }
    }
    else if ( ep )
    {
        for ( int i = 0; i < ipn; i++ )
        {
            if ( ep->code == code )
            {
                low = i;
                break;
            }
            ep++;
        }
    }
    else
    {
        hi = 0;
        low = 0;
    }
    code = ( hi << 16 ) | low;
    return code;
}

// __sinit_sdmng.cpp: the compiler's static initializer for this unit's globals


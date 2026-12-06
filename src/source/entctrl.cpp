// entctrl.cpp -- entry control: spawning and deleting enemies, gimmicks, NPCs and magic circles

#include "source/entctrl.h"
#include "source/enemy.h"
#include "source/filelib.h"
#include "source/rtownnpc.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/gamectrl.h"
#include "source/hit.h"
#include "source/player.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libccs2.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
================
ccCheckActiveEnemy
================
*/
int ccCheckActiveEnemy()
{
    ccEntryObj *lobj;
    int active = 0;
    int i;

    lobj = g_entCtrl->enHead;
    for ( i = 0; i < g_entCtrl->enNum; i++ )
    {
        if ( lobj->objFlag == 1 && !lobj->freezeFlag )
        {
            active++;
        }
        lobj = lobj->next;
    }
    return active;
}

/*
================
ccCheckActiveObject
================
*/
unsigned char ccCheckActiveObject()
{
    ccEntryObj *lobj;
    int i;

    lobj = g_entCtrl->enHead;

    for ( i = 0; i < g_entCtrl->enNum; i++ )
    {
        if ( lobj->objFlag )
        {
            return 0;
        }
        lobj = lobj->next;
    }
    lobj = g_entCtrl->mcHead;
    for ( i = 0; i < g_entCtrl->mcNum; i++ )
    {
        if ( lobj->objFlag )
        {
            return 0;
        }
        lobj = lobj->next;
    }
    return 1;
}

/*
================
ccCheckActiveObject
================
*/
unsigned char ccCheckActiveObject( int floor, int block )
{
    ccEntryObj *lobj;
    int i;

    lobj = g_entCtrl->enHead;

    for ( i = 0; i < g_entCtrl->enNum; i++ )
    {
        if ( lobj->entParam.floor == floor && lobj->entParam.block == block )
        {
            return 0;
        }
        lobj = lobj->next;
    }
    lobj = g_entCtrl->mcHead;
    for ( i = 0; i < g_entCtrl->mcNum; i++ )
    {
        if ( lobj->entParam.floor == floor && lobj->entParam.block == block )
        {
            return 0;
        }
        lobj = lobj->next;
    }
    return 1;
}

/*
================
ccCheckFountain
================
*/
unsigned char ccCheckFountain()
{
    ccEntryObj *lobj;
    int i;

    lobj = g_entCtrl->gimHead;

    for ( i = 0; i < g_entCtrl->gimNum; i++ )
    {
        if ( lobj->entParam.id == 20 )
        {
            return 1;
        }
        lobj = lobj->next;
    }
    return 0;
}

/*
================
ccCheckObjectSize
================
*/
int ccCheckObjectSize( ccChar *tptr )
{
    ccEntryObj *tobj;
    ccEntryParam *ep;
    ccEntry *entT;
    int esize;

    tobj = (ccEntryObj *)tptr;
    ep = &tobj->entParam;

    switch ( ep->type )
    {
    case 0:
        entT = &enemyTbl[ep->id].entry;
        esize = entT->esize;
        break;
    case 1:
        entT = &gimmickTbl[ep->id].entry;
        esize = entT->esize;
        break;
    case 2:
        entT = &npcTbl[ep->id].entry;
        esize = entT->esize;
        break;
    }
    return esize;
}

/*
================
ccEntryParamClear
================
*/
void ccEntryParamClear( ccEntryParam *p )
{
    memset( p, -1, sizeof( ccEntryParam ) );
    p->type = 0;
    p->id = 0;
    sceVu0CopyVector( p->pos, FZeroPosition );
    sceVu0CopyVector( p->dirc, FZeroPosition );
}

/*
================
ccEntryParamCopy
================
*/
void ccEntryParamCopy( ccEntryParam *dst, ccEntryParam *src )
{
    memcpy( dst, src, sizeof( ccEntryParam ) );
}

/*
================
ccCheckMiddleBoss
================
*/
int ccCheckMiddleBoss( int lid )
{
    ccCharBaseParam *bp = &enemyTbl[lid].param.base;

    if ( bp->type == 64 )
    {
        return bp->gold;
    }
    return -1;
}

/*
================
ccGetEnemyRace
================
*/
void ccGetEnemyRace( int id, int *race, int *raceId )
{
    int old;
    int total = 0;
    int i;

    for ( i = 0; i < 22; i++ )
    {
        old = total;
        total += ccEntryRaceTbl[i].raceNum;
        if ( id < total )
        {
            *race = i;
            *raceId = id - old;
            return;
        }
    }
}

/*
================
ccCheckDrainEnemy
================
*/
unsigned char ccCheckDrainEnemy( int id )
{
    int raceId;
    int race;

    ccGetEnemyRace( id, &race, &raceId );
    if ( raceId == 0 )
    {
        return 1;
    }
    return 0;
}

/*
================
ccGetDrainId
================
*/
int ccGetDrainId( int id )
{
    int drainId;
    int race;
    int raceId;
    int i;

    drainId = ccCheckMiddleBoss( id );
    if ( drainId < 0 )
    {
        ccGetEnemyRace( id, &race, &raceId );
        drainId = 0;
        for ( i = 0; i < race; i++ )
        {
            drainId += ccEntryRaceTbl[i].raceNum;
        }
        switch ( id )
        {
        case 203:
        case 204:
        case 205:
        case 206:
            drainId = 203;
            break;
        }
    }
    return drainId;
}

/*
================
ccClearConditionAllEnemy
================
*/
void ccClearConditionAllEnemy()
{
    ccEnemy *lene;
    int i;

    lene = (ccEnemy *)g_entCtrl->enHead;
    for ( i = 0; i < g_entCtrl->enNum; i++ )
    {
        if ( lene->objFlag == 1 && !lene->freezeFlag )
        {
            lene->clearConditionEnemy();
        }
        lene = (ccEnemy *)lene->next;
    }
}

/*
================
ccGetNameBossAnm
================
*/
void ccGetNameBossAnm( char *sp, char *dp )
{
    char cname[30];
    char *cp;

    strcpy( cname, sp );
    cp = cname;
    cp[7] = 'x';
    strcpy( dp, cp );
}

/*
================
ccCheckNameExtObject
================
*/
unsigned char ccCheckNameExtObject( char const *name )
{
    char *cp;
    char cname[30];

    strcpy( cname, name );
    cp = strchr( cname, '_' );
    if ( cp )
    {
        while ( *cp )
        {
            *cp++ = 0;
        }
    }
    if ( strcmp( cname, "EXT" ) == 0 )
    {
        return 1;
    }
    return 0;
}

/*
================
ccEntryChangeCLUT
================
*/
void ccEntryChangeCLUT( ccEntry *ent, ccClump *clump )
{
    ccStream *ccsc;
    char *cp;
    ccMaterialChunk *mater;
    ccClutChunk *clut;

    ccsc = ent->ccsc;
    cp = ent->clut;
    if ( *cp )
    {
        mater = (ccMaterialChunk *)ccsc->GetChunkAdrsF( "MAT_clut", 0 );
        clut = (ccClutChunk *)ccsc->GetChunkAdrsF( cp, 0 );
        clump->Duplicate( 0x2000 );
        clump->ChangeClut( clut, mater );
    }
}

/*
================
ccInitRegisterAll
================
*/
void ccInitRegisterAll()
{
    ccInitRegisterEnemy();
    ccInitRegisterGimmick();
    ccInitRegisterNpc();
}

/*
================
ccInitRegisterEnemy
================
*/
void ccInitRegisterEnemy()
{
    ccEntry *ent;
    int i;
    int lrace;
    int lrid;

    for ( i = 0; i < 303; i++ )
    {
        ent = &enemyTbl[i].entry;
        ccGetEnemyRace( i, &lrace, &lrid );
        ent->func = ccEntryRaceTbl[lrace].func;
    }
    for ( i = 0; i < 303; i++ )
    {
        ent = &enemyTbl[i].entry;
        ent->exist = 0;
    }
    for ( i = 0; i < 8; i++ )
    {
        ccRegisterEnemyTbl[i] = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccRegisterDrainTbl[i] = -1;
    }
    ccRegisterEnemyRange = 3;
    ccRegisterEnemyNum = 0;
    ccRegisterDrainNum = 0;
}

/*
================
ccRegisterEnemyOne
================
*/
void ccRegisterEnemyOne( int lid )
{
    ccEntry *ent;
    int did;
    int mid;

    ent = &enemyTbl[lid].entry;
    ent->exist = 1;
    ccRegisterEnemyTbl[ccRegisterEnemyNum] = lid;
    ccRegisterEnemyNum++;
    if ( ccCheckMiddleBoss( lid ) >= 0 )
    {
        mid = ccGetDrainId( lid );
        ccRegisterDrainEnemy( mid );
        did = ccGetDrainId( mid );
    }
    else
    {
        did = ccGetDrainId( lid );
    }
    ccRegisterDrainEnemy( did );
}

/*
================
ccRegisterEnemyList
================
*/
#ifdef NON_MATCHING // 0042ed70 ccRegisterEnemyList__Fiii OPEN: 26 of 328 words, register/schedule: the inlined ccRegisterEnemyOne keeps its entry pointer in t3 where retail uses t4
void ccRegisterEnemyList( int lsv, int ltp, int lrk )
{
    int eneListEnd;
    int i;
    int lid;
    int *eneListP;
    ccEnemyList *eneList;
    int *registerTable;

    eneList = &ccEnemyListInfo[lsv][ltp];
    registerTable = eneList->list;
    eneListP = registerTable + lrk;
    for ( i = 0; i < ccRegisterEnemyRange; i++ )
    {
        lid = *eneListP;
        ccRegisterEnemyOne( lid );
        eneListP++;
        eneListEnd = eneList->num;
        lrk++;
        if ( lrk == eneListEnd )
        {
            lrk--;
            eneListP--;
        }
    }
}
#endif

/*
================
ccAnalyzeEnemyList
================
*/
int ccAnalyzeEnemyList( int lsv, int ltp, int lrk )
{
    int eneListEnd;
    int i;
    int lid;
    int *eneListP;
    ccEnemyList *eneList;
    int *registerTable;
    int eneLevel[3];
    int ret;
    ccCharBaseParam *bParam;

    eneList = &ccEnemyListInfo[lsv][ltp];
    registerTable = eneList->list;
    eneListP = registerTable + lrk;
    for ( i = 0; i < 3; i++ )
    {
        lid = *eneListP;
        bParam = &enemyTbl[lid].param.base;
        eneLevel[i] = bParam->level;
        eneListP++;
        eneListEnd = eneList->num;
        lrk++;
        if ( lrk == eneListEnd )
        {
            lrk--;
            eneListP--;
        }
    }
    for ( i = 0, ret = 0; i < 3; i++ )
    {
        if ( ret < eneLevel[i] )
        {
            ret = eneLevel[i];
        }
    }
    return ret;
}

/*
================
ccInitRegisterGimmick
================
*/
void ccInitRegisterGimmick()
{
    ccEntry *ent;
    int i;

    for ( i = 0; i < 45; i++ )
    {
        ent = &gimmickTbl[i].entry;
        ent->exist = 0;
    }
    for ( i = 0; i < 45; i++ )
    {
        ccRegisterGimmickTbl[i] = -1;
    }
    ccRegisterGimmickNum = 0;
}

/*
================
ccRegisterGimmick
================
*/
void ccRegisterGimmick( int lid )
{
    ccEntry *ent;
    int i;

    ent = &gimmickTbl[lid].entry;
    ent->exist = 1;
    for ( i = 0; i < ccRegisterGimmickNum; i++ )
    {
        if ( ccRegisterGimmickTbl[i] == lid )
        {
            return;
        }
    }
    ccRegisterGimmickTbl[ccRegisterGimmickNum] = lid;
    ccRegisterGimmickNum++;
}

/*
================
ccInitRegisterNpc
================
*/
void ccInitRegisterNpc()
{
    ccEntry *ent;
    int i;

    for ( i = 0; i < 175; i++ )
    {
        ent = &npcTbl[i].entry;
        ent->exist = 0;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccRegisterNpcTbl[i] = -1;
    }
    ccRegisterNpcNum = 0;
}

/*
================
ccRegisterNpc
================
*/
void ccRegisterNpc( int lid )
{
    ccEntry *ent;
    int i;

    ent = &npcTbl[lid].entry;
    ent->exist = 1;
    for ( i = 0; i < ccRegisterNpcNum; i++ )
    {
        if ( ccRegisterNpcTbl[i] == lid )
        {
            return;
        }
    }
    ccRegisterNpcTbl[ccRegisterNpcNum] = lid;
    ccRegisterNpcNum++;
}

// invented name: retail expands this (a copy of a name with its fourth letter replaced) into ccAddRequestFileListEntry
static inline void ccGetNameBossCCS( char *sp, ccFileList *dfl )
{
    char name[30];

    strcpy( name, sp );
    name[3] = 'X';
    strcpy( dfl->name, name );
}

/*
================
ccAddRequestFileListEntry
================
*/
#ifdef NON_MATCHING // 0042f5a0 ccAddRequestFileListEntry__Fv OPEN: 20 of 138 words, control flow: retail copies the 30-byte clut as a two-bytes-per-pass struct copy; no array spelling gives it, and the strcpy argument order differs
void ccAddRequestFileListEntry()
{
    ccEntry *ent;                            // s0
    int i;                                   // s1
    int bid;                                 // v0
    ccEntry *entB;                           // a3
    int j;

    for ( i = 0; i < 303; i++ )
    {
        ent = &enemyTbl[i].entry;
        if ( ent->exist )
        {
            ccFileList bossFileList = { 13, "EUGX.CCS" };
            bid = ccCheckMiddleBoss( i );
            if ( bid >= 0 )
            {
                entB = &enemyTbl[bid].entry;
                ent->anm = entB->anm;
                for ( j = 0; j < 30; j++ )
                {
                    ent->clut[j] = entB->clut[j];
                }
                ent->fileList = entB->fileList;
            }
            ccAddFileListOne( &ent->fileList );
            if ( bid >= 0 )
            {
                bossFileList.category = ent->fileList.category;
                ccGetNameBossCCS( ent->fileList.name, &bossFileList );
                bossFileList.category = ent->fileList.category;
                ccAddFileListOne( &bossFileList );
            }
        }
    }
    for ( i = 0; i < 45; i++ )
    {
        ent = &gimmickTbl[i].entry;
        if ( ent->exist )
        {
            ccAddFileListOne( &ent->fileList );
        }
    }
    for ( i = 0; i < 175; i++ )
    {
        ent = &npcTbl[i].entry;
        if ( ent->exist )
        {
            ccAddFileListOne( &ent->fileList );
            ccAddRtpcWeapon( i );
        }
    }
}
#endif

/*
================
ccEntryObj::ccEntryObj
================
*/
ccEntryObj::ccEntryObj()
{
    objFlag = 0;
    initFlag = 0;
    freezeFlag = 0;
    affectFlag = 0;
    dispSW = 1;
    destFlag = 0;
    cmndFlag = 0;
    ccs2Flag = 0;
    alpha = 128;
    fadeFlag = 0;
    fadeCnt = 0;
    grotDeg = 0;
    grotSpd = 0;
    anmTbl = 0;
    ccsc2 = 0;
    clump2 = 0;
    anm2 = 0;
    destFunc = 0;
}

/*
================
ccEntryObj::~ccEntryObj
================
*/
ccEntryObj::~ccEntryObj()
{
    if ( destFunc )
    {
        destFunc( this );
    }
    if ( ccs2Flag )
    {
        if ( anm2 )
        {
            delete anm2;
        }
        if ( clump2 )
        {
            delete clump2;
        }
    }
    if ( anm )
    {
        delete anm;
    }
    if ( clump )
    {
        delete clump;
    }
}

// the scratchpad frame routine builds the player-relative position in (unit-private, as the debug info records it)
struct S
{
    sceVu0FVECTOR fv;
    float dirc;
};

/*
================
ccEntryObj::routine
================
*/
void ccEntryObj::routine()
{
    float ltr;
    S *s;
    float trad;
    float grad[4];

    if ( grotSpd )
    {
        sceVu0CopyVector( grad, dirc );
        trad = DEG2RAD( grotDeg );
        ccSetDirc( &grad[2], trad, grotSpd );
        sceVu0CopyVector( dirc, grad );
        if ( fabs( grad[2] - trad ) < 0.003f )
        {
            grotSpd = 0;
        }
    }
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    ccTransPosW2P( s->fv, pos );
    s->fv[0] *= -1.0f;
    s->fv[1] *= -1.0f;
    s->fv[2] = 0.0f;
    s->fv[3] = 1.0f;
    plDist = sqrtf( sceVu0InnerProduct( s->fv, s->fv ) );
    s->dirc = atan2f( s->fv[1], s->fv[0] ) + 1.5707964f;
    if ( s->dirc > 3.1415927f )
    {
        s->dirc -= 6.2831855f;
    }
    if ( s->dirc < -3.1415927f )
    {
        s->dirc += 6.2831855f;
    }
    plDirc = s->dirc;
    ccSys->spadAdrs = (unsigned int)s;
    if ( plDist > 7000.0f )
    {
        dispSW = 0;
    }
    else
    {
        dispSW = 1;
    }
    if ( plDist > 10000.0f )
    {
        freezeFlag = 1;
        if ( entParam.entRoot != -1 && entParam.entRoot != 0 )
        {
            deleteCmnd( 1 );
        }
        else
        {
            deleteCmnd( 0 );
        }
    }
    else
    {
        freezeFlag = 0;
        if ( !cmndFlag )
        {
            ccEntryCmnd( this );
        }
    }
    switch ( fadeFlag )
    {
    case 0:
        break;
    case 1:
        ltr = setTransparency;
        ltr += 1.0f / fadeCnt;
        if ( ltr > 1.0f )
        {
            ltr = 1.0f;
            fadeFlag = 0;
        }
        transparency = ltr;
        setTransparency = ltr;
        break;
    case 2:
        ltr = setTransparency;
        ltr -= 1.0f / fadeCnt;
        if ( ltr < 0.0f )
        {
            ltr = 0.0f;
            fadeFlag = 0;
        }
        transparency = ltr;
        setTransparency = ltr;
        break;
    }
}

/*
================
ccEntryObj::deleteCmnd
================
*/
void ccEntryObj::deleteCmnd( int flg )
{
    if ( !cmndFlag )
    {
        ccDeleteCmnd( this );
        cmndFlag = ( flg != 0 );
    }
}

// invented name: retail expands this (a file name without its extension, lower-cased) into ccEntryCtrl::initEntryCCS
static inline void ccGetNameCCS( char *dp, ccFileList *fl )
{
    char *cp;
    char name[30];

    strcpy( name, fl->name );
    cp = strchr( name, '.' );
    if ( cp )
    {
        while ( *cp )
        {
            *cp++ = 0;
        }
    }
    strlwr( name );
    strcpy( dp, name );
}

/*
================
ccEntryCtrl::initEntryCCS
================
*/
#ifdef NON_MATCHING // 0042feb0 initEntryCCS__11ccEntryCtrlFv OPEN: 38 of 210 words, size/frame: retail puts the inlined name helper's buffers below the function-scope ccsName (sp+64.. then sp+232), compiled puts ccsName first; arguments load in the other order
void ccEntryCtrl::initEntryCCS()
{
    ccEntry *ent;                            // s0
    int i;                                   // s1
    char ccsName[30];                        // sp+232

    for ( i = 0; i < 303; i++ )
    {
        ent = &enemyTbl[i].entry;
        if ( ent->exist )
        {
            ccGetNameCCS( ccsName, &ent->fileList );
            ent->ccsc = ccStream::GetCCSAdrs( ccsName );
            ccFileList bossFileList = { 13, "EUGX.CCS" };
            int ctype = enemyTbl[i].param.base.type;
            if ( ctype == 64 )
            {
                char ccsName[30];            // sp+272

                bossFileList.category = ent->fileList.category;
                ccGetNameBossCCS( ent->fileList.name, &bossFileList );
                bossFileList.category = ent->fileList.category;
                ccGetNameCCS( ccsName, &bossFileList );
                ent->ccsc2 = ccStream::GetCCSAdrs( ccsName );
            }
        }
    }
    for ( i = 0; i < 45; i++ )
    {
        ent = &gimmickTbl[i].entry;
        if ( ent->exist )
        {
            ccGetNameCCS( ccsName, &ent->fileList );
            ent->ccsc = ccStream::GetCCSAdrs( ccsName );
        }
    }
    for ( i = 0; i < 175; i++ )
    {
        ent = &npcTbl[i].entry;
        if ( ent->exist )
        {
            ccGetNameCCS( ccsName, &ent->fileList );
            ent->ccsc = ccStream::GetCCSAdrs( ccsName );
        }
    }
}
#endif

/*
================
ccEntryCtrl::deleteEventEntry
================
*/
void ccEntryCtrl::deleteEventEntry( ccEntryParam *ep )
{
    switch ( ep->entRoot )
    {
    case 0:
        if ( ep->param[0] != -1 )
        {
            saveData->ClearEventEntry( ep->param[0] );
        }
        break;
    }
}

/*
================
ccEntryCtrl::entryEnemyObject
================
*/
void ccEntryCtrl::entryEnemyObject( ccEntryObj *obj )
{
    ccEntryParam ep;
    int lid;

    if ( obj->entParam.param[2] )
    {
        if ( ( ccRand() & 3 ) == 0 )
        {
            switch ( ccRand() & 1 )
            {
            case 0:
                lid = 0;
                break;
            case 1:
                lid = 1;
                break;
            }
            ccEntryParamCopy( &ep, &obj->entParam );
            sceVu0CopyVector( ep.pos, obj->pos );
            sceVu0CopyVector( ep.dirc, obj->dirc );
            ep.type = 1;
            ep.id = lid;
            ep.entRoot = 1;
            ep.land = -1;
            ep.param[3] = -1;
            ep.param[2] = -1;
            ep.param[1] = -1;
            ep.param[0] = -1;
            entryObject( &ep );
            effRemoveTrap( ep.pos, 103, 121 );
            ccSeOn3D( 215, ep.pos );
        }
    }
}

/*
================
ccEntryCtrl::entryCircleObject
================
*/
#ifdef NON_MATCHING // 00430360 entryCircleObject__11ccEntryCtrlFP10ccEntryObj OPEN: 7 of 114 words, control flow: the two-case switch on ccRand() & 1 tests case 1 first in retail, then branches on zero; no case order reproduces it
void ccEntryCtrl::entryCircleObject( ccEntryObj *obj )
{
    ccEntryParam ep;
    int ltype;
    int lid;
    int lnum;

    ltype = obj->entParam.param[1];
    if ( ltype == -1 )
    {
        if ( ( ccRand() & 7 ) == 3 )
        {
            ltype = 1;
        }
        else
        {
            ltype = 0;
        }
    }
    lid = obj->entParam.param[2];
    if ( lid == -1 )
    {
        switch ( ltype )
        {
        case 1:
            switch ( ccRand() & 1 )
            {
            case 1:
                lid = 1;
                break;
            case 0:
                lid = 0;
                break;
            }
            break;
        case 0:
            lid = ccRegisterEnemyTbl[ccAbsInt( ccRand() % ccRegisterEnemyNum )];
            break;
        }
    }
    ccEntryParamCopy( &ep, &obj->entParam );
    ep.type = ltype;
    ep.id = lid;
    ep.entRoot = 2;
    ep.land = -1;
    ccVu0ClearVector( ep.dirc );
    ep.dirc[2] = obj->plDirc;
    ep.param[3] = -1;
    ep.param[2] = -1;
    ep.param[1] = -1;
    ep.param[0] = -1;
    if ( obj->entParam.entRoot == 0 && ep.type == 0 )
    {
        ep.param[2] = 0;
        ep.entRoot = 0;
    }
    lnum = obj->entParam.param[3];
    if ( lnum == -1 )
    {
        entryObject( &ep );
    }
    else
    {
        entryObject( &ep, lnum );
    }
}
#endif

// invented name: retail expands this check three times into entryObjectCheck
static inline int ccCheckEventEntryParam( ccEntryParam *ep )
{
    unsigned char exist = 1;

    switch ( ep->entRoot )
    {
    case 0:
        if ( ep->param[0] != -1 )
        {
            if ( !saveData->CheckEventEntry( ep->param[0] ) )
            {
                exist = 0;
            }
        }
        break;
    }
    return exist;
}

/*
================
ccEntryCtrl::entryObjectCheck
================
*/
unsigned char ccEntryCtrl::entryObjectCheck( ccEntryParam *ep, ccEntryObj *ret )
{
    switch ( ep->type )
    {
    case 1:
        switch ( ep->id )
        {
        case 15:
            entryMagicCircle( ep );
            return 1;
        case 20:
            if ( saveData->CheckFountain( worldman->wordparam->ID ) )
            {
                return 1;
            }
            break;
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
            if ( !ccCheckEventEntryParam( ep ) )
            {
                ep->param[2] = 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if ( !ccCheckEventEntryParam( ep ) )
            {
                ep->param[1] = -1;
            }
            break;
        case 6:
            if ( !ccCheckEventEntryParam( ep ) )
            {
                return 1;
            }
            break;
        }
        break;
    case 0:
        if ( ep->id == -1 )
        {
            ep->id = ccRegisterEnemyTbl[ccAbsInt( ccRand() % ccRegisterEnemyNum )];
        }
        break;
    case 2:
        break;
    }
    return 0;
}

/*
================
ccEntryCtrl::entryObject
================
*/
ccEntryObj *ccEntryCtrl::entryObject( ccEntryParam *ep, int objNum )
{
    ccEntryObj *ret;
    float lpos[4];
    float ldirc[4];
    int i;
    float czd;
    float ezd;
    float rzd;
    float epos[4];
    float lmat[4][4];
    ccEntry *entT;
    int lid;

    ret = 0;
    if ( entryObjectCheck( ep, ret ) )
    {
        return ret;
    }
    if ( objNum == 1 )
    {
        if ( ep->land == -1 )
        {
            sceVu0CopyVector( lpos, ep->pos );
            lpos[2] = ccLandHitCheck( lpos, 0x20000002 );
            sceVu0CopyVector( ep->pos, lpos );
        }
        switch ( ep->type )
        {
        case 0:
            ep->param[3] = 0;
            ret = entryEnemy( ep );
            break;
        case 1:
            ret = entryGimmick( ep );
            break;
        case 2:
            ret = entryNpc( ep );
            break;
        }
    }
    else
    {
        sceVu0CopyVector( epos, ep->pos );
        ezd = ep->dirc[2];
        czd = DEG2RAD( RAD2DEG( 2.0f * PI / objNum ) );
        ezd = DEG2RAD( RAD2DEG( ezd ) - 0x4000 );
        for ( i = 0; i < objNum; i++ )
        {
            sceVu0UnitMatrix( lmat );
            rzd = ezd + czd * i + czd / 2.0f;
            if ( rzd > PI )
            {
                rzd -= 2.0f * PI;
            }
            if ( rzd < -PI )
            {
                rzd += 2.0f * PI;
            }
            sceVu0RotMatrixZ( lmat, lmat, rzd );
            ccVu0ClearVector( lpos );
            lpos[0] = 300.0f;
            sceVu0ApplyMatrix( lpos, lmat, lpos );
            sceVu0AddVector( lpos, lpos, epos );
            if ( ep->land == -1 )
            {
                lpos[2] = ccLandHitCheck( lpos, 0x20000002 );
            }
            ccVu0ClearVector( ldirc );
            ldirc[2] = DEG2RAD( RAD2DEG( rzd ) + 0x4000 );
            sceVu0CopyVector( ep->pos, lpos );
            sceVu0CopyVector( ep->dirc, ldirc );
            switch ( ep->type )
            {
            case 0:
                ep->param[3] = i;
                ret = entryEnemy( ep );
                if ( ep->entRoot != 0 && ep->entRoot != 3 )
                {
                    lid = ccRegisterEnemyTbl[ccAbsInt( ccRand() % ccRegisterEnemyNum )];
                    entT = &enemyTbl[lid].entry;
                    switch ( entT->esize )
                    {
                    case 4:
                    case 3:
                        ep->id = lid;
                        break;
                    case 1:
                        break;
                    }
                }
                break;
            case 1:
                ret = entryGimmick( ep );
                break;
            case 2:
                ret = entryNpc( ep );
                break;
            }
        }
    }
    return ret;
}

/*
================
ccEntryCtrl::entryObject
================
*/
#ifdef NON_MATCHING // 00430c90 entryObject__11ccEntryCtrlFP12ccEntryParam OPEN: 4 of 118 words, register/schedule: retail keeps the inlined absolute value in s0 (objNum), compiled uses v0
ccEntryObj *ccEntryCtrl::entryObject( ccEntryParam *ep )
{
    ccEntry *entT;
    int objNum;

    switch ( ep->type )
    {
    case 0:
        if ( ep->id == -1 )
        {
            ep->id = ccRegisterEnemyTbl[ccAbsInt( ccRand() % ccRegisterEnemyNum )];
        }
        entT = &enemyTbl[ep->id].entry;
        objNum = entT->esize;
        objNum = ccAbsInt( ccRand() % objNum ) + 1;
        switch ( entT->esize )
        {
        case 4:
            if ( objNum == 1 )
            {
                objNum++;
            }
            break;
        case 3:
            if ( objNum == 1 )
            {
                if ( ( ccRand() >> 2 ) & 1 )
                {
                    objNum++;
                }
            }
            break;
        case 1:
            break;
        }
        break;
    case 1:
        entT = &gimmickTbl[ep->id].entry;
        objNum = entT->esize;
        break;
    case 2:
        entT = &npcTbl[ep->id].entry;
        objNum = entT->esize;
        break;
    }
    return entryObject( ep, objNum );
}
#endif

/*
================
ccEntryCtrl::deleteAllObject
================
*/
void ccEntryCtrl::deleteAllObject()
{
    deleteAllEnemy();
    deleteAllMagicCircle();
    deleteAllGimmick();
    deleteAllNpc();
}

/*
================
ccEntryCtrl::initObject
================
*/
void ccEntryCtrl::initObject( ccEntryObj *lobj )
{
    ccEntryParam *ep;
    float lpos[4];
    float lposp[4];

    if ( lobj->entParam.area == area && lobj->entParam.areaNum == areaNum && lobj->entParam.floor == floor
         && lobj->entParam.block == block )
    {
        lobj->objFlag = 1;
        lobj->initFlag = 1;
        lobj->bodyHit.SetHitSW( 1 );
        ep = &lobj->entParam;
        if ( ep->land == -1 )
        {
            sceVu0CopyVector( lpos, lobj->pos );
            lpos[2] = ccLandHitCheck( lpos, 0x20000002 );
            if ( ep->type == 1 && ep->id == 15 )
            {
                lpos[2] += 250.0f;
            }
            sceVu0CopyVector( ep->pos, lpos );
            sceVu0CopyVector( lobj->pos, ep->pos );
            ccTransPosW2P( lposp, ep->pos );
            sceVu0CopyVector( lobj->posP, lposp );
        }
    }
    else
    {
        lobj->objFlag = 0;
        lobj->initFlag = 0;
        lobj->bodyHit.SetHitSW( 0 );
    }
}

/*
================
ccEntryCtrl::restoreEntry
================
*/
void ccEntryCtrl::restoreEntry()
{
    ccEntryList *el;
    ccEntryObj *lobj;
    int i;
    el = &g_entryList;
    enNum = el->enNum;
    enHead = el->enHead;
    enFoot = el->enFoot;
    mcNum = el->mcNum;
    mcHead = el->mcHead;
    mcFoot = el->mcFoot;
    gimNum = el->gimNum;
    gimHead = el->gimHead;
    gimFoot = el->gimFoot;
    npcNum = el->npcNum;
    npcHead = el->npcHead;
    npcFoot = el->npcFoot;
    for ( i = 0, lobj = enHead; i < enNum; i++ )
    {
        initObject( lobj );
        lobj = lobj->next;
    }
    for ( i = 0, lobj = mcHead; i < mcNum; i++ )
    {
        initObject( lobj );
        lobj = lobj->next;
    }
    for ( i = 0, lobj = gimHead; i < gimNum; i++ )
    {
        initObject( lobj );
        lobj = lobj->next;
    }
    for ( i = 0, lobj = npcHead; i < npcNum; i++ )
    {
        initObject( lobj );
        lobj = lobj->next;
    }
}

/*
================
ccEntryCtrl::entryEnemy
================
*/
ccEntryObj *ccEntryCtrl::entryEnemy( ccEntryParam *param )
{
    ccEntryObj *lenPre;
    ccEntryObj *lenNow;
    ccEntry *entT;
    int eneId;

    eneId = param->id;
    entT = &enemyTbl[eneId].entry;
    entT->ep = param;
    lenNow = (ccEntryObj *)entT->func( entT );
    initObject( lenNow );
    lenPre = enFoot;
    if ( lenPre == 0 )
    {
        enHead = lenNow;
    }
    else
    {
        lenPre->next = lenNow;
    }
    lenNow->pre = lenPre;
    lenNow->next = 0;
    enFoot = lenNow;
    enNum++;
    return lenNow;
}

/*
================
ccEntryCtrl::deleteEnemy
================
*/
void ccEntryCtrl::deleteEnemy( ccEntryObj *en )
{
    ccEntryObj *lenPre;
    ccEntryObj *lenNext;

    lenPre = en->pre;
    lenNext = en->next;
    if ( lenPre == 0 )
    {
        if ( lenNext )
        {
            lenNext->pre = 0;
        }
        enHead = lenNext;
    }
    else
    {
        lenPre->next = lenNext;
    }
    if ( lenNext == 0 )
    {
        if ( lenPre )
        {
            lenPre->next = 0;
        }
        enFoot = lenPre;
    }
    else
    {
        lenNext->pre = lenPre;
    }
    enNum--;
    delete en;
}

/*
================
ccEntryCtrl::deleteAllEnemy
================
*/
void ccEntryCtrl::deleteAllEnemy()
{
    ccEntryObj *len;
    ccEntryObj *lenNext;
    int i;
    int j;

    len = enHead;
    j = enNum;
    for ( i = 0; i < j; i++ )
    {
        lenNext = len->next;
        deleteEnemy( len );
        len = lenNext;
    }
}

/*
================
ccEntryCtrl::entryMagicCircle
================
*/
ccEntryObj *ccEntryCtrl::entryMagicCircle( ccEntryParam *param )
{
    ccEntryObj *lmcPre;
    ccEntryObj *lmcNow;
    ccEntry *entT;
    int gimId;
    float lpos[4];

    gimId = 15;
    entT = &gimmickTbl[gimId].entry;
    sceVu0CopyVector( lpos, param->pos );
    lpos[2] = ccLandHitCheck( lpos, 0x20000002 );
    lpos[2] += 250.0f;
    sceVu0CopyVector( param->pos, lpos );
    entT->ep = param;
    lmcNow = (ccEntryObj *)entT->func( entT );
    initObject( lmcNow );
    lmcPre = mcFoot;
    if ( lmcPre == 0 )
    {
        mcHead = lmcNow;
    }
    else
    {
        lmcPre->next = lmcNow;
    }
    lmcNow->pre = lmcPre;
    lmcNow->next = 0;
    mcFoot = lmcNow;
    mcNum++;
    return lmcNow;
}

/*
================
ccEntryCtrl::deleteMagicCircle
================
*/
void ccEntryCtrl::deleteMagicCircle( ccEntryObj *mc )
{
    ccEntryObj *lmcPre;
    ccEntryObj *lmcNext;

    lmcPre = mc->pre;
    lmcNext = mc->next;
    if ( lmcPre == 0 )
    {
        if ( lmcNext )
        {
            lmcNext->pre = 0;
        }
        mcHead = lmcNext;
    }
    else
    {
        lmcPre->next = lmcNext;
    }
    if ( lmcNext == 0 )
    {
        if ( lmcPre )
        {
            lmcPre->next = 0;
        }
        mcFoot = lmcPre;
    }
    else
    {
        lmcNext->pre = lmcPre;
    }
    mcNum--;
    delete mc;
}

/*
================
ccEntryCtrl::deleteAllMagicCircle
================
*/
void ccEntryCtrl::deleteAllMagicCircle()
{
    ccEntryObj *lmc;
    ccEntryObj *lmcNext;
    int i;
    int j;

    lmc = mcHead;
    j = mcNum;
    for ( i = 0; i < j; i++ )
    {
        lmcNext = lmc->next;
        deleteMagicCircle( lmc );
        lmc = lmcNext;
    }
}

/*
================
ccEntryCtrl::entryGimmick
================
*/
ccEntryObj *ccEntryCtrl::entryGimmick( ccEntryParam *param )
{
    ccEntryObj *lgimPre;
    ccEntryObj *lgimNow;
    ccEntry *entT;
    int gimId;

    gimId = param->id;
    entT = &gimmickTbl[gimId].entry;
    entT->ep = param;
    lgimNow = (ccEntryObj *)entT->func( entT );
    initObject( lgimNow );
    lgimPre = gimFoot;
    if ( lgimPre == 0 )
    {
        gimHead = lgimNow;
    }
    else
    {
        lgimPre->next = lgimNow;
    }
    lgimNow->pre = lgimPre;
    lgimNow->next = 0;
    gimFoot = lgimNow;
    gimNum++;
    return lgimNow;
}

/*
================
ccEntryCtrl::deleteGimmick
================
*/
void ccEntryCtrl::deleteGimmick( ccEntryObj *gim )
{
    ccEntryObj *lgimPre;
    ccEntryObj *lgimNext;

    lgimPre = gim->pre;
    lgimNext = gim->next;
    if ( lgimPre == 0 )
    {
        if ( lgimNext )
        {
            lgimNext->pre = 0;
        }
        gimHead = lgimNext;
    }
    else
    {
        lgimPre->next = lgimNext;
    }
    if ( lgimNext == 0 )
    {
        if ( lgimPre )
        {
            lgimPre->next = 0;
        }
        gimFoot = lgimPre;
    }
    else
    {
        lgimNext->pre = lgimPre;
    }
    gimNum--;
    delete gim;
}

/*
================
ccEntryCtrl::deleteAllGimmick
================
*/
void ccEntryCtrl::deleteAllGimmick()
{
    ccEntryObj *lgim;
    ccEntryObj *lgimNext;
    int i;
    int j;

    lgim = gimHead;
    j = gimNum;
    for ( i = 0; i < j; i++ )
    {
        lgimNext = lgim->next;
        deleteGimmick( lgim );
        lgim = lgimNext;
    }
}

/*
================
ccEntryCtrl::entryNpc
================
*/
ccEntryObj *ccEntryCtrl::entryNpc( ccEntryParam *param )
{
    ccEntryObj *lnpcPre;
    ccEntryObj *lnpcNow;
    ccEntry *entT;
    int npcId;

    npcId = param->id;
    entT = &npcTbl[npcId].entry;
    entT->ep = param;
    lnpcNow = (ccEntryObj *)entT->func( entT );
    initObject( lnpcNow );
    lnpcPre = npcFoot;
    if ( lnpcPre == 0 )
    {
        npcHead = lnpcNow;
    }
    else
    {
        lnpcPre->next = lnpcNow;
    }
    lnpcNow->pre = lnpcPre;
    lnpcNow->next = 0;
    npcFoot = lnpcNow;
    npcNum++;
    return lnpcNow;
}

/*
================
ccEntryCtrl::deleteNpc
================
*/
void ccEntryCtrl::deleteNpc( ccEntryObj *npc )
{
    ccEntryObj *lnpcPre;
    ccEntryObj *lnpcNext;

    lnpcPre = npc->pre;
    lnpcNext = npc->next;
    if ( lnpcPre == 0 )
    {
        if ( lnpcNext )
        {
            lnpcNext->pre = 0;
        }
        npcHead = lnpcNext;
    }
    else
    {
        lnpcPre->next = lnpcNext;
    }
    if ( lnpcNext == 0 )
    {
        if ( lnpcPre )
        {
            lnpcPre->next = 0;
        }
        npcFoot = lnpcPre;
    }
    else
    {
        lnpcNext->pre = lnpcPre;
    }
    npcNum--;
    delete npc;
}

/*
================
ccEntryCtrl::deleteAllNpc
================
*/
void ccEntryCtrl::deleteAllNpc()
{
    ccEntryObj *lnpc;
    ccEntryObj *lnpcNext;
    int i;
    int j;

    lnpc = npcHead;
    j = npcNum;
    for ( i = 0; i < j; i++ )
    {
        lnpcNext = lnpc->next;
        deleteNpc( lnpc );
        lnpc = lnpcNext;
    }
}

// invented name: retail expands one per-object update loop for each entry list into ccThEntryCtrl
static inline void ccRoutineEnemyList( ccEntryCtrl *entc )
{
    ccEntryObj *lobj;
    ccEntryObj *lnext;
    int i;
    int num;

    lobj = entc->enHead;
    num = entc->enNum;
    for ( i = 0; i < num; i++ )
    {
        lnext = lobj->next;
        if ( lobj->objFlag )
        {
            lobj->routine();
            if ( lobj->main() )
            {
                entc->deleteEnemy( lobj );
            }
        }
        lobj = lnext;
    }
}

// invented name, see ccRoutineEnemyList
static inline void ccRoutineMagicCircleList( ccEntryCtrl *entc )
{
    ccEntryObj *lobj;
    ccEntryObj *lnext;
    int i;
    int num;

    lobj = entc->mcHead;
    num = entc->mcNum;
    for ( i = 0; i < num; i++ )
    {
        lnext = lobj->next;
        if ( lobj->objFlag )
        {
            lobj->routine();
            if ( lobj->main() )
            {
                entc->deleteMagicCircle( lobj );
            }
        }
        lobj = lnext;
    }
}

// invented name, see ccRoutineEnemyList
static inline void ccRoutineGimmickList( ccEntryCtrl *entc )
{
    ccEntryObj *lobj;
    ccEntryObj *lnext;
    int i;
    int num;

    lobj = entc->gimHead;
    num = entc->gimNum;
    for ( i = 0; i < num; i++ )
    {
        lnext = lobj->next;
        if ( lobj->objFlag )
        {
            lobj->routine();
            if ( lobj->main() )
            {
                entc->deleteGimmick( lobj );
            }
        }
        lobj = lnext;
    }
}

// invented name, see ccRoutineEnemyList
static inline void ccRoutineNpcList( ccEntryCtrl *entc )
{
    ccEntryObj *lobj;
    ccEntryObj *lnext;
    int i;
    int num;

    lobj = entc->npcHead;
    num = entc->npcNum;
    for ( i = 0; i < num; i++ )
    {
        lnext = lobj->next;
        if ( lobj->objFlag )
        {
            lobj->routine();
            if ( lobj->main() )
            {
                entc->deleteNpc( lobj );
            }
        }
        lobj = lnext;
    }
}

/*
================
ccThEntryCtrl
================
*/
void ccThEntryCtrl( void *data )
{
    ccEntryCtrl *entc;
    ccTscb *tsm;
    tsm = (ccTscb *)data;
    tsm->name = "ENTRY";
    tsm->mask |= 0x10;
    entc = new ccEntryCtrl;
    g_entCtrl = entc;
    tsm->func = ccThEntryCtrlDelete;
    tsm->tmng = entc;
    entc->area = game->area;
    switch ( entc->area )
    {
    case 0:
        entc->areaNum = game->town;
        break;
    case 1:
        entc->areaNum = game->field;
        break;
    case 2:
        entc->areaNum = game->dungeon;
        break;
    }
    entc->floor = game->floor;
    entc->block = game->block;
    if ( g_entryList.flag )
    {
        entc->restoreEntry();
    }
    else
    {
        g_entryList.flag = 1;
    }
    entc->initEntryCCS();
    switch ( entc->area )
    {
    case 0:
        break;
    case 1:
    case 2:
        worldman->EntryGimmick();
        break;
    }
    ccEntryEventMng();
    while ( 1 )
    {
        tsm->Breath( 1 );
        ccRoutineEnemyList( entc );
        ccRoutineMagicCircleList( entc );
        ccRoutineGimmickList( entc );
        ccRoutineNpcList( entc );
    }
}

// invented name: retail expands this selective delete into ccThEntryCtrlDelete
static inline void ccDeleteEnemyOutsideRoot( ccEntryCtrl *entc )
{
    ccEntryObj *lobj;
    ccEntryObj *lnext;
    int i;
    int num;

    lobj = entc->enHead;
    num = entc->enNum;
    for ( i = 0; i < num; i++ )
    {
        lnext = lobj->next;
        if ( lobj->entParam.entRoot != -1 && lobj->entParam.entRoot != 0 )
        {
            entc->deleteEnemy( lobj );
        }
        lobj = lnext;
    }
}

// invented name, see ccDeleteEnemyOutsideRoot
static inline void ccDeleteGimmickOutsideRoot( ccEntryCtrl *entc )
{
    ccEntryObj *lobj;
    ccEntryObj *lnext;
    int i;
    int num;

    lobj = entc->gimHead;
    num = entc->gimNum;
    for ( i = 0; i < num; i++ )
    {
        lnext = lobj->next;
        if ( ( lobj->entParam.entRoot != -1 && lobj->entParam.entRoot != 0 ) || lobj->fadeFlag == 2 )
        {
            entc->deleteGimmick( lobj );
        }
        lobj = lnext;
    }
}

/*
================
ccThEntryCtrlDelete
================
*/
void ccThEntryCtrlDelete( void *t )
{
    int gameSta;
    ccEntryCtrl *entc;
    entc = (ccEntryCtrl *)t;
    gameSta = game->status;
    if ( game->CheckSceneReplace() || gameSta != 5 )
    {
        entc->deleteAllEnemy();
        entc->deleteAllMagicCircle();
        entc->deleteAllGimmick();
        entc->deleteAllNpc();
    }
    else
    {
        ccDeleteEnemyOutsideRoot( entc );
        ccDeleteGimmickOutsideRoot( entc );
        entc->deleteAllNpc();
    }
    g_entryList.enNum = entc->enNum;
    g_entryList.enHead = entc->enHead;
    g_entryList.enFoot = entc->enFoot;
    g_entryList.mcNum = entc->mcNum;
    g_entryList.mcHead = entc->mcHead;
    g_entryList.mcFoot = entc->mcFoot;
    g_entryList.gimNum = entc->gimNum;
    g_entryList.gimHead = entc->gimHead;
    g_entryList.gimFoot = entc->gimFoot;
    g_entryList.npcNum = entc->npcNum;
    g_entryList.npcHead = entc->npcHead;
    g_entryList.npcFoot = entc->npcFoot;
    if ( entc )
    {
        delete entc;
    }
}

/*
================
ccThDrainEnemy
================
*/
#ifdef NON_MATCHING // 00432000 ccThDrainEnemy__FPv OPEN: 189 of 488 words, register/schedule: tsm, wk and ene take s2, s0, s6 where retail uses s4, s1, s3; frame size differs
void ccThDrainEnemy( void *data )
{
    float pos[4];                            // sp+208
    float dirc[4];                           // sp+224
    char cname[30];                          // sp+272
    ccStream *strmccs;                       // v0
    ccDispDrainEnemy *wk;                    // s1
    int did;                                 // v0
    int id;                                  // v0
    ccStream *ccsd;                          // sp+160
    ccStream *ccs2;                          // fp
    ccStream *ccs1;                          // s7
    ccEntry *entd;                           // s6
    ccEntry *ent1;                           // s0
    ccEnemy *ene;                            // v0
    ccTscb *tsm;                             // v0

    tsm = (ccTscb *)data;
    wk = new ccDispDrainEnemy;
    wk->eflag = 0;
    tsm->mask |= 2;
    tsm->name = "DISP ENEMY";
    tsm->func = ccThDrainEnemyDelete;
    tsm->tmng = wk;
    pos[0] = 0.0f;
    pos[1] = -900.0f;
    pos[2] = 130.0f;
    pos[3] = 1.0f;
    dirc[0] = 0.0f;
    dirc[1] = 0.0f;
    dirc[2] = 3.1415927f;
    dirc[3] = 1.0f;
    ene = (ccEnemy *)tsm->param[0];
    did = ene->eneId;
    id = ccGetDrainId( did );
    ent1 = &enemyTbl[did].entry;
    ccs1 = ent1->ccsc;
    strmccs = ene->ccsc2;
    if ( strmccs )
    {
        ccs2 = strmccs;
        wk->eflag = 1;
    }
    entd = &enemyTbl[id].entry;
    ccsd = entd->ccsc;
    wk->cmp1 = new ccClump( (ccClumpChunk *)ccs1->GetChunkAdrsF( "CMP_trall", 0 ) );
    ccEntryChangeCLUT( ent1, wk->cmp1 );
    wk->anm1 = new ccAnm;
    wk->anm1->ApplyClump( wk->cmp1, ccs1 );
    wk->anm1->SetAnm( (ccAnmChunk *)ccs1->GetChunkAdrsF( ent1->anm[6], 0 ), 0 );
    wk->anm1->Animate();
    wk->anm1->SetShadowSw( 0 );
    if ( wk->eflag )
    {
        ccGetNameBossAnm( ene->anmTbl[6], cname );
        wk->cmp2 = new ccClump( (ccClumpChunk *)ccs2->GetChunkAdrsF( "CMP_trall", 0 ) );
        wk->anm2 = new ccAnm;
        wk->anm2->ApplyClump( wk->cmp2, ccs2 );
        wk->anm2->SetAnm( (ccAnmChunk *)ccs2->GetChunkAdrsF( cname, 0 ), 0 );
        wk->anm2->Animate();
        wk->anm2->SetShadowSw( 0 );
    }
    wk->cmpd = new ccClump( (ccClumpChunk *)ccsd->GetChunkAdrsF( "CMP_trall", 0 ) );
    ccEntryChangeCLUT( entd, wk->cmpd );
    wk->anmd = new ccAnm;
    wk->anmd->ApplyClump( wk->cmpd, ccsd );
    wk->anmd->SetAnm( (ccAnmChunk *)ccsd->GetChunkAdrsF( entd->anm[6], 0 ), 0 );
    wk->anmd->Animate();
    wk->anmd->SetShadowSw( 0 );
    strmccs = (ccStream *)tsm->param[2];
    while ( !( strmccs->state & 0x8 ) )
    {
        tsm->Breath( 1 );
    }
    while ( 1 )
    {
        tsm->Breath( 1 );
        if ( !strmccs->GetCCSAdrs( strmccs ) || !( strmccs->state & 0x40 ) )
        {
            break;
        }
        if ( strmccs->defaultLayer )
        {
            if ( strmccs->defaultLayer->flipFlag > 0 )
            {
                continue;
            }
            ccLayer::active = strmccs->defaultLayer;
        }
        if ( tsm->param[1] == 3 )
        {
            break;
        }
        switch ( tsm->param[1] )
        {
        case 0:
            break;
        case 1:
            ccDrawEnv::active = strmccs->drawEnv;
            if ( wk->eflag )
            {
                wk->anm2->Animate();
                wk->anm2->SetMatrix_PosRotZYX( pos, dirc );
                wk->anm2->Draw();
            }
            wk->anm1->Animate();
            wk->anm1->SetMatrix_PosRotZYX( pos, dirc );
            wk->anm1->Draw();
            break;
        case 2:
            ccDrawEnv::active = strmccs->drawEnv;
            wk->anmd->Animate();
            wk->anmd->SetMatrix_PosRotZYX( pos, dirc );
            wk->anmd->Draw();
            break;
        }
    }
    while ( 1 )
    {
        tsm->Breath( 1 );
    }
}
#endif

/*
================
ccThDrainEnemyDelete
================
*/
void ccThDrainEnemyDelete( void *t )
{
    ccDispDrainEnemy *wk;
    wk = (ccDispDrainEnemy *)t;
    delete wk->anm1;
    delete wk->cmp1;
    if ( wk->eflag )
    {
        delete wk->anm2;
        delete wk->cmp2;
    }
    delete wk->anmd;
    delete wk->cmpd;
    delete wk;
}


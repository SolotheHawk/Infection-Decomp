// entctrl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENTCTRL_H
#define ENTCTRL_H

#include "source/common.h"
#include "source/evmng.h"
#include "system/libhit.h"
#include "source/book.h"

class ccStream;
class ccClump;
class ccAnm;
class ccEntryObj;
struct ccEntryParam;
struct ccEntry;
class ccChar;

class ccEntryObj : public ccChar
{   // size 0x1d0
public:
    void deleteCmnd( int flg );
    ~ccEntryObj();
    void routine();
    ccEntryObj();

    unsigned char objFlag : 1;                   // 0xe0
    unsigned char initFlag : 1;                  // 0xe0
    unsigned char freezeFlag : 1;                // 0xe0
    unsigned char affectFlag : 1;                // 0xe0
    unsigned char dispSW : 1;                    // 0xe0
    unsigned char destFlag : 1;                  // 0xe0
    unsigned char cmndFlag : 1;                  // 0xe0
    unsigned char ccs2Flag : 1;                  // 0xe0
    float plDist;                                // 0xe4
    float plDirc;                                // 0xe8
    int alpha;                                   // 0xec
    short fadeFlag;                              // 0xf0
    short fadeCnt;                               // 0xf2
    short grotDeg;                               // 0xf4
    short grotSpd;                               // 0xf6
    ccEntryParam entParam;                       // 0x100
    ccCharHit bodyHit;                           // 0x160
    char (*anmTbl)[30];                          // 0x1b0
    ccStream *ccsc2;                             // 0x1b4
    ccClump *clump2;                             // 0x1b8
    ccAnm *anm2;                                 // 0x1bc
    ccEntryObj *pre;                             // 0x1c0
    ccEntryObj *next;                            // 0x1c4
    void (*destFunc)(ccEntryObj *);              // 0x1c8

    virtual unsigned char main() { return 0; }
};

class ccEntryCtrl
{   // size 0x40
public:
    void restoreEntry();
    void deleteNpc( ccEntryObj *npc );
    void deleteEventEntry( ccEntryParam *ep );
    void deleteAllEnemy();
    void deleteGimmick( ccEntryObj *gim );
    unsigned char entryObjectCheck( ccEntryParam *ep, ccEntryObj *ret );
    void initEntryCCS();
    ccEntryObj *entryMagicCircle( ccEntryParam *param );
    void entryCircleObject( ccEntryObj *obj );
    ccEntryObj *entryObject( ccEntryParam *ep );
    ccEntryObj *entryEnemy( ccEntryParam *param );
    void deleteEnemy( ccEntryObj *en );
    void initObject( ccEntryObj *lobj );
    void deleteAllMagicCircle();
    ccEntryObj *entryGimmick( ccEntryParam *param );
    void deleteAllObject();
    void deleteAllGimmick();
    void deleteAllNpc();
    void entryEnemyObject( ccEntryObj *obj );
    void deleteMagicCircle( ccEntryObj *mc );
    ccEntryObj *entryObject( ccEntryParam *ep, int objNum );
    ccEntryObj *entryNpc( ccEntryParam *param );

    // invented: retail expands the constructor inline into ccThEntryCtrl (no out-of-line copy)
    ccEntryCtrl()
    {
        enNum = 0;
        enFoot = 0;
        enHead = 0;
        mcNum = 0;
        mcFoot = 0;
        mcHead = 0;
        gimNum = 0;
        gimFoot = 0;
        gimHead = 0;
        npcNum = 0;
        npcFoot = 0;
        npcHead = 0;
    }

    int area;                                    // 0x00
    int areaNum;                                 // 0x04
    int floor;                                   // 0x08
    int block;                                   // 0x0c
    int enNum;                                   // 0x10
    ccEntryObj *enHead;                          // 0x14
    ccEntryObj *enFoot;                          // 0x18
    int mcNum;                                   // 0x1c
    ccEntryObj *mcHead;                          // 0x20
    ccEntryObj *mcFoot;                          // 0x24
    int gimNum;                                  // 0x28
    ccEntryObj *gimHead;                         // 0x2c
    ccEntryObj *gimFoot;                         // 0x30
    int npcNum;                                  // 0x34
    ccEntryObj *npcHead;                         // 0x38
    ccEntryObj *npcFoot;                         // 0x3c
};

struct ccEntryList
{   // size 0x34
    int flag;                                    // 0x00
    int enNum;                                   // 0x04
    ccEntryObj *enHead;                          // 0x08
    ccEntryObj *enFoot;                          // 0x0c
    int mcNum;                                   // 0x10
    ccEntryObj *mcHead;                          // 0x14
    ccEntryObj *mcFoot;                          // 0x18
    int gimNum;                                  // 0x1c
    ccEntryObj *gimHead;                         // 0x20
    ccEntryObj *gimFoot;                         // 0x24
    int npcNum;                                  // 0x28
    ccEntryObj *npcHead;                         // 0x2c
    ccEntryObj *npcFoot;                         // 0x30
};

struct ccEnemyList
{   // size 0x8
    int *list;                                   // 0x00
    int num;                                     // 0x04
};

struct ccEnemyRace
{   // size 0xc
    ccChar * (*func)(ccEntry *);                 // 0x00
    int raceNum;                                 // 0x04
    int seCategory;                              // 0x08
};

struct ccDispDrainEnemy
{   // size 0x1c
    int eflag;                                   // 0x00
    ccClump *cmp1;                               // 0x04
    ccClump *cmp2;                               // 0x08
    ccClump *cmpd;                               // 0x0c
    ccAnm *anm1;                                 // 0x10
    ccAnm *anm2;                                 // 0x14
    ccAnm *anmd;                                 // 0x18
};

struct ccNpcTable
{   // size 0x70
    ccNpcParam param;                            // 0x00
    ccEntry entry __attribute__( ( aligned( 8 ) ) ); // 0x28
};
unsigned char ccCheckDrainEnemy( int id );
void ccThDrainEnemy( void *data );
void ccGetEnemyRace( int id, int *race, int *raceId );
void ccThEntryCtrl( void *data );
void ccRegisterGimmick( int lid );
void ccThDrainEnemyDelete( void *t );
int ccCheckMiddleBoss( int lid );
void ccGetNameBossAnm( char *sp, char *dp );
void ccRegisterEnemyList( int lsv, int ltp, int lrk );
void ccRegisterEnemyOne( int lid );
void ccEntryChangeCLUT( ccEntry *ent, ccClump *clump );
void ccInitRegisterEnemy();
unsigned char ccCheckFountain();
void ccClearConditionAllEnemy();
void ccThEntryCtrlDelete( void *t );
int ccAnalyzeEnemyList( int lsv, int ltp, int lrk );
int ccGetDrainId( int id );
unsigned char ccCheckActiveObject();
void ccEntryParamCopy( ccEntryParam *dst, ccEntryParam *src );
void ccInitRegisterGimmick();
void ccRegisterNpc( int lid );
unsigned char ccCheckNameExtObject( char const *name );
void ccEntryParamClear( ccEntryParam *p );
unsigned char ccCheckActiveObject( int floor, int block );
int ccCheckObjectSize( ccChar *tptr );
void ccAddRequestFileListEntry();
void ccInitRegisterAll();
int ccCheckActiveEnemy();
void ccInitRegisterNpc();

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
// tables entctrl.cpp reads (defined in the table units)
extern ccEnemyTable enemyTbl[];
extern ccEnemyRace ccEntryRaceTbl[22];
extern ccNpcTable npcTbl[];
extern int ccRegisterEnemyRange;
extern int ccRegisterEnemyNum;
extern int ccRegisterDrainNum;
extern int ccRegisterGimmickNum;
extern int ccRegisterNpcNum;
extern ccEntryList g_entryList;
extern ccEnemyList ccEnemyListInfo[5][7];
extern int ccRegisterEnemyTbl[8];
extern int ccRegisterDrainTbl[16];
extern int ccRegisterGimmickTbl[45];
extern int ccRegisterNpcTbl[16];

// invented name: retail expands an integer absolute value into ccEntryCtrl::entryCircleObject
inline int ccAbsInt( int v )
{
    int r = v;
    if ( v < 0 )
    {
        r = -v;
    }
    return r;
}

// invented name: marks an enemy's entry as present (retail records none of its locals where it expands)
inline void ccSetEnemyExist( int id )
{
    ccEntry *ent;

    ent = &enemyTbl[id].entry;
    ent->exist = 1;
}

// invented name: retail expands this twice into ccRegisterEnemyOne
inline void ccRegisterDrainEnemy( int did )
{
    int i;

    ccSetEnemyExist( did );
    for ( i = 0; i < ccRegisterDrainNum; i++ )
    {
        if ( ccRegisterDrainTbl[i] == did )
        {
            return;
        }
    }
    ccRegisterDrainTbl[ccRegisterDrainNum] = did;
    ccRegisterDrainNum++;
}

#endif // ENTCTRL_H

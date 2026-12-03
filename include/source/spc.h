// spc.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SPC_H
#define SPC_H

#include "source/common.h"
#include "sdk/sce.h"
#include "system/libhit.h"
#include "source/mother.h"

class ccChar;
class ccAI;
class ccObj;
class ccStream;
class ccModel;
class ccDummyPosRotChunk;
class ccLattice;
class ccTscb;

class ccSpcChar : public ccChar
{   // size 0x200
public:
    ~ccSpcChar();
    float DistanceToTarget( ccChar *tt );
    void SetActNum( int n );
    int CheckSpRegeneSpeed();
    void ArmsEffect();
    void RequestChatCmd( int cmd, ccChar *tp, int sid );
    int CheckChangeEquip();
    void DeleteWeaponCCS();
    int CheckBootStatus();
    int HitCheck( float *movePos );
    void SetActNumOld( int n );
    void StartArmsEffect( int sid );
    void ManualModeAI( int ev );
    void EquipWeapon();
    void TransferOut();
    ccSpcChar();
    void SetBootStatus( int cmd );
    int CheckControlMode();
    void ChangeEquipReport( int stat );
    void _SetArmsEffectColor( int c );
    void TransferIn();
    void ConditionAdjustment();
    int CheckSysMsgID();
    void ClearArmsEffect();
    void SetArmsEffectColor( int sid );

    unsigned char pauseSW : 1;                   // 0xe0
    unsigned char dispSW : 1;                    // 0xe0
    unsigned char restraintSW : 1;               // 0xe0
    unsigned char moveFlag : 1;                  // 0xe0
    unsigned char stopFlag : 1;                  // 0xe0
    unsigned char runFlag : 1;                   // 0xe0
    unsigned char ghostFlag : 1;                 // 0xe0
    unsigned char noDeathFlag : 1;               // 0xe0
    int weaponChangeSW : 2;                      // 0xe0
    unsigned char exitFlag : 1;                  // 0xe1
    unsigned char trajectorySW : 1;              // 0xe1
    unsigned char recallFlag : 1;                // 0xe1
    unsigned char lostHeadFlag : 1;              // 0xe1
    int partyFlag : 3;                           // 0xe0
    int armsEffectSW;                            // 0xe4
    int SpcListNum;                              // 0xe8
    short status;                                // 0xec
    short actNum;                                // 0xee
    short actNumOld;                             // 0xf0
    short atkAnmCnt;                             // 0xf2
    short anmFlag;                               // 0xf4
    short deathCnt;                              // 0xf6
    short actCnt;                                // 0xf8
    short reactCnt;                              // 0xfa
    short stopCnt;                               // 0xfc
    short attack;                                // 0xfe
    short transferLag;                           // 0x100
    float speed;                                 // 0x104
    float speedRate;                             // 0x108
    float nowSpeed;                              // 0x10c
    float cloak;                                 // 0x110
    int cnt;                                     // 0x114
    int id;                                      // 0x118
    int cycle;                                   // 0x11c
    int consecutiveCnt;                          // 0x120
    int walkRunCnt;                              // 0x124
    ccAI *ai;                                    // 0x128
    ccObj *objHandL;                             // 0x12c
    ccObj *objHandR;                             // 0x130
    ccStream *ccsWeapon;                         // 0x134
    ccModel *modelWeaponL;                       // 0x138
    ccModel *modelWeaponR;                       // 0x13c
    ccDummyPosRotChunk * weaponPos[4];           // 0x140
    ccLattice *weaponEffL;                       // 0x150
    ccLattice *weaponEffR;                       // 0x154
    sceVu0FMATRIX weaponEffPos;                  // 0x160
    ccCharHit bodyHit;                           // 0x1a0
    ccTscb *tptr;                                // 0x1f0

    virtual int CheckAction( int actType );

    void ResetArmsEffect();                 // invented name: inline, see spc.cpp
    // invented name: inline accessor (ArmsEffect keeps its converted value
    // between the two tests)
    unsigned char GetTrajectorySW() { return trajectorySW; }
};

class ccSPC
{   // size 0xe0
public:
    // inline constructor (retail has no out-of-line copy; __sinit_spc.cpp expands it)
    ccSPC() { Initialise(); }
    // invented name: inline accessor (expulsionSpc reads the id before it
    // loads the party)
    int GetID( int listNum ) { return registry[listNum].id; }
    // invented names: inline, see spc.cpp
    int SearchFreeRegistry();
    ccStream *LoadBodyCcs( int spcID );
    ccStream *LoadWeaponCcs( int listNum, int weaponID );
    void Sleep();
    void LoadSpc( int listNum, int spcID );
    ccSpcChar *BootRegistry( int listNum, int spcID );
    void DelSpc( int listNum );
    void DelWeaponCcs( int listNum, int weaponID );
    void DeleteNoPartyMember();
    void ChangeWeapon( int listNum, int newWeaponID );
    void DelBodyCcs( int spcID );
    void ChangeGlove( int listNum, int newGloveID );
    ~ccSPC();
    int EntrySpc( int spcID );
    void Initialise();
    void ChangeWeaponOldNewCcs( int listNum );
    void SetParty();
    void ChangeHelmet( int listNum, int newHelmetID );
    void ChangeArmor( int listNum, int newArmorID );
    int CheckSpc( int spcID );
    void Reboot();
    void Wakeup();
    void ChangeEquip( int category, int listNum, int newEquipID );
    void ChangeBoots( int listNum, int newBootsID );
    void ClearReserveWeapon( int listNum );

    ccSPCRegistry registry[5];                   // 0x00
    int registryNum;                             // 0xdc
};

extern ccSPC ccSpcManager;

void ccSpcShoutOperationName();
int ccSpcRegistryNum();
void ccSpcConditionEffectON();
void rebootSpcManager();
void ccSpcMessageOpenTrapBox();
void ccAddRequestFileListSpc();
void ccSpcMessageOpenTreasureBox();
void disbandSpc( int spcID );
void ccMakeName( char *header, char *name, char *file, int cmd );
void ccSpcCheckLevelUp();
unsigned char ccSpcConditionEffectSW();
void ccSpcSleep();
void ccSpcMessagePresentOtherFellow( ccChar *target );
void ccSpcWakeup();
void ccSpcConditionEffectOFF();
void expulsionSpc( int listNum );
ccChar *inviteSpc( int spcID );
ccChar *ccSpcGetCharPtr( int n );
void ccThSpcDelete( void * );
void ccThSpc( void *data );
void ccMakeModelName( char *name, char *file, int cmd );
void ccAddRequestFileListEquip( int spcID );
void ccGetStartPositions( int f1, int f2, int f3 );
char *ccGateHackOutCcsName();
void ccSpcSetOperation();

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern short spcOpnCnt;
extern ccFileList GateHackOutFileList;
extern int partyStrategy;
extern unsigned char spcConditionEffectFlag;
extern int spcMotherFlag;
extern ccFileList spcTempFileList;
extern int gateHackingOutID;
extern short spcCheckInBattleOld;
extern short spcBattleCondition;
extern char *GateHackOutCcsName[27];
extern unsigned short inviteOffsetTbl[5];
struct STPOS;
extern STPOS StartPos[5];

#endif // SPC_H

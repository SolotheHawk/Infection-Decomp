// personal.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef PERSONAL_H
#define PERSONAL_H

#include "sdk/sce.h"
#include "source/ccnavi.h"
#include "source/camera.h"

class ccChar;
struct ccAIParam;
struct ccAISysMsg;
class ccAI;
struct ccAIEntry;

class ccAI
{   // size 0x260
public:
    void ChatMessageLevelDown();
    int CureOtherSPC( int sid );
    void SetRemoteCmd( int cmd );
    void Greeting( ccChar *target, int  );
    void ChatMessageEquipOK();
    void ChatMessagePresentOtherFellow( ccChar *tp );
    int ReadSysMsg();
    int SysMsgFromMeToMe( int n, ccChar *tp, int t, int p, ccChar *pp );
    int CheckNeedHealing( ccChar *tp, int flag );
    int CureOnlyCharmConfusionOtherSPC();
    float MoveP2P( float *p1, float *p2, int runFlag );
    void ChatMessageALotOfEnemy();
    int ChatMessageAttackTarget( ccChar *tp );
    void ChatMessageAttributeFollow( int atype );
    void ChatMessageUseOcarina();
    int SearchItemListByDebuff();
    int CurePoisonSPC();
    void ChatMessageQuitPucciguso();
    void ChatMessageTreatmentPlz();
    ccChar *SearchTargetNear( int targetType, int forceFlag );
    int TownNavigatorPoint( float *goal, float *start, int n );
    void ChatMessageAssignAccept();
    ccChar *SearchDebuffUnusedEnemy( int sid );
    int ActInField();
    void ChatMessageSender();
    int ManualControl();
    void Imprint( int spcID );
    float DistanceToTarget( ccChar *tt );
    void ChatMessageOpenTreasureBox();
    int CheckTargetConditionBySkill( ccChar *tp, int sid );
    void ChatMessageEquipNOT( int stat );
    void SetTargetPosDirc( float *tp );
    void FollowTarget( ccChar *target );
    void ChatMessageThanksHeal( ccChar *tp, int hp );
    void ChatMessageGratsLevelUp( ccChar *tp );
    ccChar *SearchBuffUnusedFellow( int sid );
    int HealPlzNormalMode();
    int CheckItemList( int itemID );
    ccChar *CheckBossEntry( int n );
    int CheckSkillList2( int stype, int ttype );
    void ChatMessage( char *message, char *temp, char *arg1, char *arg2 );
    int CheckHealingSchedule();
    int CheckDebuffSkillListNum();
    int ActInDungeon();
    void ChatMessageConditionModifyEnemy();
    int CureSPC( ccChar *target, int sid );
    ccAI( int spcID );
    void FollowTargetDirc( ccChar *target );
    int CheckFrontObstacleF( float *goal );
    void ChatMessageDisableOcarinaDeny();
    void ChatMessageFellowIsHighLevel( char *tname );
    void ChatMessageResurrectPlz();
    void ChangeStrategyCMD( int n );
    int Reconnoiter();
    void AffectMessages( int words, ccChar *pp, int sid );
    void ChatMessageBetterWeapon( char *tname );
    void ChatMessageHealPlzAccept();
    int HealSPC( ccChar *target, float rate );
    void ChatMessageDamage( int dmg );
    int SearchItemListByBuff();
    int ChatCommandHealPlz();
    int BuffForUnusedFellow( int sid );
    int CheckGoalBeaconPos( float *p );
    void FollowPlayer();
    int StopNormalAttack();
    int levelCheck();
    void ChatMessageModify( char *message, char *name, char *arg1, char *arg2 );
    void SysMsgWithdrawal();
    void SetGoalPos( float *v, int t );
    void ManualMode();
    int CureOnlyParalysisSleepOtherSPC();
    void ChatMessageOOM();
    int CheckHealHpSkill();
    void SysMsgEntry();
    int CheckHealParty( int flag );
    int ChatCommandBuffPlz();
    int CheckSkillMask();
    ccChar *CheckHealSkillOtherSPC( int hp );
    int CheckConditionMinus( ccChar *p, int n );
    float CheckEyeLineToTarget( ccChar *tp );
    void ChatMessageDeadOtherFellow( char *tname );
    int CheckSkillList( int skillID );
    void ChatMessageConditionModify( int sid );
    int CheckFrontObstacle( float d );
    void AttackTarget( ccChar *target );
    void ChatMessageOpenTrapBox();
    void ChatMessageEnteredField();
    int MessageIndex();
    int CheckSolution( int n, ccChar *tp );
    void FollowBeacon();
    void ChatMessageCureStart();
    void ChatMessageNoBattleModeDeny();
    int TownNavigator( float *goal, float *start, int dest );
    int HealPlzBattleMode();
    int SelectAttackSkill( ccChar *tp );
    void ChatMessageConditionMinus();
    void ChatMessageLevelUp();
    void ChatMessageWaitPlz();
    ccChar *SearchTarget( int targetType, int forceFlag );
    int UseSkill( int sid, ccChar *target );
    void ChatMessageGhost();
    int CountTargetInArea( int targetType, float range );
    void ChatMessageThanksResurrect( ccChar *tp );
    ccChar *CheckSkillOtherSPC( int sid );
    int ResurrectSPC();
    int ChatCommandFulfilCheck();
    void ChatMessageAttributeGuard( int atype );
    void ChatMessageHealPlz();
    int SearchItemListByHeal( int n );
    void ChatMessageEnteredTown();
    int ConsumeItemList( int itemID );
    void ChatMessageAttack( ccChar *tp, int dmg, int sid );
    void LeavePlayer();
    void ChangeMode( int n, int f );
    void SetDircZ( unsigned short dd );
    int SearchItemListByMagicAttack();
    int ActInTown();
    int UseItem( int iid, ccChar *target );
    int CheckTarget( ccChar *tp );
    void ChatMessageCanNot();
    void ChatMessageChatCmdAccept( int cmd );
    int ChatCommandDeBuffPlz();
    int DebuffForUnusedEnemy( int sid );
    int SearchHealSkill( ccChar *tp );
    void ChatMessageWalkingTalk();
    void ChatMessageThanksBuff( ccChar *tp );
    int CheckUsableItem( int itemID );
    int CheckItemList2( int itype );
    void FollowTargetTown( ccChar *target );
    void RequestChatCmd( int cmd, ccChar *tp, int skillID );
    void ChatMessageAttributeCritical();
    void ChatMessageSkillAccept();
    int CheckSchedule();
    int CheckBuffSkillListNum();
    int Brains();
    void ChatMessageReencounter();
    int ReadSysMsg2();
    void ChatMessageWorseWeaponMessages( char *tname );
    int TownNavigatorPos( float *start, float *goal );
    void ChatMessageAccept();
    int ChatCommandExecute();
    void ChatMessageVictory();
    void ChatCommand();
    void ChatMessageNeutral();
    void ChangeStrategy( int n );
    float DirectionOfTarget( ccChar *tt );
    void ChatMessageGhostCondition();
    void ChatMessageHealStart();
    void ChatMessageResurrectStart();
    void ChatMessageNoOcarinaDeny();
    int SearchItemListBySkill( int n );

    unsigned char manualSW : 1;                  // 0x00
    unsigned char followSW : 1;                  // 0x00
    unsigned char talkFlag : 1;                  // 0x00
    unsigned char runFlag : 1;                   // 0x00
    unsigned char remoteFlag : 1;                // 0x00
    unsigned char goBackFlag : 1;                // 0x00
    unsigned char inviteFlag : 1;                // 0x00
    unsigned char selfFlag : 1;                  // 0x00
    int battleFlag : 2;                          // 0x00
    int targetFlag : 2;                          // 0x00
    int chatCmdFlag : 3;                         // 0x00
    unsigned char firstTime : 1;                 // 0x01
    unsigned char chatRequest : 1;               // 0x02
    unsigned char skillMask;                     // 0x03
    short strategyCMD;                           // 0x04
    short strategy;                              // 0x06
    int mode;                                    // 0x08
    int modeOld;                                 // 0x0c
    int count;                                   // 0x10
    ccAIParam *param;                            // 0x14
    ccChar *bodyPtr;                             // 0x18
    ccChar *targetPtr;                           // 0x1c
    ccChar *targetPtrCCmd;                       // 0x20
    char chatText[80];                           // 0x24
    short remoteCmd;                             // 0x74
    short chatCmd;                               // 0x76
    short chatCmdNew;                            // 0x78
    short chatCmdSkill;                          // 0x7a
    int chatCmdItem;                             // 0x7c
    short arrivalChatCnt;                        // 0x80
    short chatCmdTime;                           // 0x82
    short atkDellay;                             // 0x84
    short actType;                               // 0x86
    short actTypeOld;                            // 0x88
    short actTime;                               // 0x8a
    short actStep;                               // 0x8c
    short actCnt;                                // 0x8e
    char atkMsgCnt;                              // 0x90
    char dmgMsgCnt;                              // 0x91
    short actDummy;                              // 0x92
    short actSkill;                              // 0x94
    short lastMarker;                            // 0x96
    short noMoveCnt;                             // 0x98
    unsigned short gDeg;                         // 0x9a
    short gRotSp;                                // 0x9c
    short gPoint;                                // 0x9e
    float distPl;                                // 0xa0
    float dircPl;                                // 0xa4
    float distTg;                                // 0xa8
    float dircTg;                                // 0xac
    short attackCycle;                           // 0xb0
    short atkTargetCnt;                          // 0xb2
    short detourCnt;                             // 0xb4
    short levelOld;                              // 0xb6
    float territory;                             // 0xb8
    float attackRange;                           // 0xbc
    float stopRange;                             // 0xc0
    float noTurnRange;                           // 0xc4
    sceVu0FVECTOR posOld;                        // 0xd0
    float gPos[4];                               // 0xe0
    ccNavi navi;                                 // 0xf0
    ccAIEntry sysMsg;                            // 0x160
};

class ccAISystem
{   // size 0x334
public:
    int SendMessage( ccAISysMsg *m );
    int AddEntry( ccAI *a, ccAIEntry *p );
    int CalcEstimateDamage( ccChar *p, int t );
    ccAISystem();
    int DeleteDelayMessage( unsigned int n, unsigned short s, unsigned short r );
    ccAISysMsg *SearchHistoryMessageP( unsigned int n, int p, int t, void *ptr );
    ccAISysMsg *SearchHistoryMessage( unsigned int n, int t );

    unsigned int time;                           // 0x00
    short entryNum;                              // 0x04
    short historyTop;                            // 0x06
    short nextID;                                // 0x08
    ccAISysMsg msgBuff[16];                      // 0x0c
    ccAISysMsg msgHistory[16];                   // 0x18c
    ccAIEntry * entry[5];                        // 0x30c
    ccAI * entryAI[5];                           // 0x320
};
int ccAISysMsgReceiveTail( ccAIEntry *receiver, ccAISysMsg *message );
int ccAISysMsgEntry( ccAI *a, ccAIEntry *p );
void ccThAISystem( void *data );
int ccAISysMsgSendP( int name, short , unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void *ptr );
void ccAISysMsgWithdrawal( int id );
void ccThAISystemDelete( void * );
ccChar *ccAISysMsgCheckEntryChar( int n );
int ccSkillDamageValue( ccChar *cp, ccChar *tp, int sid );
int ccAISysMsgDeleteDelay( unsigned int n, unsigned short s, unsigned short r );
int ccAISysMsgSend( int name, short , unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime );
char *getAttributeStr( int atype, int sw );
int ccAISysMsgReceiveTop( ccAIEntry *receiver, ccAISysMsg *message );

#endif // PERSONAL_H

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
    // invented name: both levelOld stores in spc.cpp go through it
    void SetLevelOld( short l ) { levelOld = l; }
    int IsHPUnderRate( ccChar *cp, float rate );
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
    // invented name: how many skills of a type (0 physical, 1 magic) it can use now
    int CountAttackSkill( int type );
    // invented name: inline accessor (SelectAttackSkill narrows the flag it returns)
    unsigned char GetFirstTime() { return firstTime; }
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
    // invented name: the speaker's line from a three-column message table
    // (retail works out the column before MessageIndex's body)
    char *SelectMessage( char *(*tbl)[3], int rank )
    {
        return tbl[MessageIndex()][rank];
    }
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

    // invented name: inline accessor (ChatMessageSender loads the body before
    // the chat window it hands it to)
    ccChar *GetBody() { return bodyPtr; }
    // invented name: the message entry's id as ccAISystem's lookups take it
    // (both GetMessageByType callers load it unsigned)
    unsigned short GetEntryID() { return sysMsg.id; }
    // invented name: inline accessor for a point of the navigation route
    // (ActInTown reads both its current and its last point; retail forms the
    // index before it is added to the object)
    unsigned char GetRoutePoint( int n ) { return navi.route[n]; }
    // invented name: retail's inline arms-range test (ccFellow::CheckNote);
    // a distance of -1 means "use the stored target distance"
    unsigned char InArmsRange( float dist )
    {
        if ( dist == -1.0f )
        {
            return distTg <= param->armsRange;
        }
        return dist <= param->armsRange;
    }
};

class ccAISystem
{   // size 0x334
public:
    int SendMessage( ccAISysMsg *m );
    // invented name: the AI thread's pass over the queued messages (its
    // counter is not a local of ccThAISystem in retail)
    void SendQueuedMessages();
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
    // invented name: inline accessor (retail loads the time before it masks
    // the delay added to it)
    unsigned int GetTime() { return time; }
    ccAIEntry * entry[5];                        // 0x30c
    ccAI * entryAI[5];                           // 0x320

    // invented names, down to DeleteEntry and GetEntryChar: retail records no
    // locals in the free functions that walk these tables, so the walks were
    // members'. The first two are the entry lookups SendMessage expands
    ccAI *GetEntryAI( int id )
    {
        int i;

        for ( i = 0; i < 5; i++ )
        {
            if ( entry[i] && entry[i]->id == id )
            {
                return entryAI[i];
            }
        }
        return 0;
    }
    int GetEntryIndex( int id )
    {
        int i;

        for ( i = 0; i < 5; i++ )
        {
            if ( entry[i] && entry[i]->id == id )
            {
                return i;
            }
        }
        return -1;
    }
    // the queued message of a kind (the name's upper half) for an entry
    ccAISysMsg *GetMessageByType( int type, unsigned short receiver )
    {
        int i;

        for ( i = 0; i < 16; i++ )
        {
            if ( msgBuff[i].state && ( msgBuff[i].name & 0xffff0000 ) == type && msgBuff[i].receiver == receiver )
            {
                return &msgBuff[i];
            }
        }
        return 0;
    }
    // invented name: the message still queued with this name, argument and
    // pointer (BuffForUnusedFellow and DebuffForUnusedEnemy ask before they send)
    ccAISysMsg *GetMessageByPointer( int name, int param, void *ptr )
    {
        int i;

        for ( i = 0; i < 16; i++ )
        {
            if ( msgBuff[i].state && msgBuff[i].name == name && msgBuff[i].param == param && msgBuff[i].pointer == ptr )
            {
                return &msgBuff[i];
            }
        }
        return 0;
    }
    // invented name: the message still queued with this name (CheckSolution
    // asks before the AI offers the same help again)
    ccAISysMsg *GetMessageByName( int name )
    {
        int i;

        for ( i = 0; i < 16; i++ )
        {
            if ( msgBuff[i].state && msgBuff[i].name == name )
            {
                return &msgBuff[i];
            }
        }
        return 0;
    }
    ccAISysMsg *GetFreeMessage()
    {
        int i;

        for ( i = 0; i < 16; i++ )
        {
            if ( msgBuff[i].state == 0 )
            {
                msgBuff[i].param = 0;
                msgBuff[i].pointer = 0;
                msgBuff[i].state = 1;
                msgBuff[i].sender = 0xffff;
                msgBuff[i].receiver = 0xffff;
                msgBuff[i].priority = 0;
                return &msgBuff[i];
            }
        }
        return 0;
    }
    void DeleteEntry( int id )
    {
        int i;

        for ( i = 0; i < 5; i++ )
        {
            if ( entry[i] && entry[i]->id == id )
            {
                entry[i]->id = -1;
                entry[i] = 0;
                entryAI[i] = 0;
                entryNum--;
                break;
            }
        }
    }
    ccChar *GetEntryChar( int id )
    {
        int i;

        for ( i = 0; i < 5; i++ )
        {
            if ( entry[i] && entry[i]->id == id )
            {
                return entryAI[i]->bodyPtr;
            }
        }
        return 0;
    }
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

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern unsigned short fpAngleOffset[4];
extern float fpOkRange;
extern float CFOFP;
extern ccAISystem *ccAISys;
extern float aiOpenDirc;
extern int checkHealSkillOtherSPCFlag;
extern int checkSkillOtherSPCFlag;
extern int ocarinaUseFlag;
extern int SelectAttackSkillResult;
extern int SkillDamageValueAttributeCritical;
extern int SkillDamageValueAttributeGuard;
extern char *chatCmdStandbyAcceptMessages[19];
extern char *chatCmdAcceptMessages[19][3];
extern char *chatCmdUseAllAttackSkillAcceptMessages[19][3];
extern char *chatCmdUsePhysicalSkillAcceptMessages[19];
extern char *chatCmdUseMagicSkillAcceptMessages[19];
extern char *chatCmdNotUseSkillAcceptMessages[19];
extern char *chatCmdBuffAcceptMessages[19];
extern char *chatCmdDebuffAcceptMessages[19];
extern char *chatCmdHealStartMessages[19];
extern char *chatCmdCureStartMessages[19];
extern char *chatCmdResurrectStartMessages[19];
extern char *shortOfSpMessages[19];
extern char *chatCmdNothingDenyMessages[19];
extern char *chatCmdNoBattleModeDenyMessages[19];
extern char *chatCmdGhostDenyMessages[19];
extern char *conditionRedMessages[19];
extern char *thxHealMessages[19];
extern char *thxResurrectMessages[19];
extern char *thxBuffMessages[19];
extern char *chatCmdUseOcarinaMessages[19];
extern char *chatCmdNoOcarinaDenyMessages[19];
extern char *chatCmdDisableOcarinaDenyMessages[19];
extern char *enteredFieldMessages[19][3];
extern char *victoryMessages[19][3];
extern char *neutralMessages[19][3];
extern char *healPlzMessages[19];
extern char *treatmentPlzMessages[19];
extern char *resurrectPlzMessages[19];
extern char *bullMessages[19][3];
extern char *dashForEnemyMessages[19][3];
extern char *timidMessages[19][3];
extern char *smallDamagedMessages[19][3];
extern char *damagedMessages[19][3];
extern char *fatalDamagedMessages[19][3];
extern char *attackSmallHitMessages[19][3];
extern char *attackHitMessages[19][3];
extern char *attackFatalHitMessages[19][3];
extern char *reencounterMessages[19][3];
extern char *gotoWeaponShopMessages[19];
extern char *gotoGoodsShopMessages[19];
extern char *gotoFairyShopMessages[19];
extern char *gotoMagicShopMessages[19];
extern char *gotoEtcMessages[19];
extern char *byebyeMessages[19];
extern char *arriveDeltaMessages[19];
extern char *arriveLambdaMessages[19];
extern char *arriveSigmaMessages[19];
extern char *arriveOmegaMessages[19];
extern char *arriveThetaMessages[19];
extern char *gotoRecordShopMessages[19];
extern char *changeEquipOkMessages[19];
extern char *changeEquipNotSkillMessages[19];
extern char *changeEquipNotEtcMessages[19];
extern char *attributeFollowMessages[19];
extern char *attributeGuardMessages[19];
extern char *attributeCriticalMessages[19];
extern char *chatCmdHealPlzAcceptMessages[19];
extern char *chatCmdSkillAcceptMessages[19];
extern char *chatCmdAssignAcceptMessages[19];
extern char *poisonCurseMessages[19];
extern char *paralysisSleepMessages[19];
extern char *charmConfusionMessages[19];
extern char *waitPlzMessages[19];
extern char *ghostConditionMessages[19];
extern char *levelDownMessages[19];
extern char *levelUpMessages[19];
extern char *presentOtherFellowMessages[19];
extern char *deadOtherFellowMessages[19];
extern char *openTrapBoxMessages[19];
extern char *quitPuccigusoMessages[19];
extern char *gratsLevelUpMessages[19];
extern char *conditionModifyEnemyMessages[19];
extern char *openTreasureBoxMessages[19];
extern char *aLotOfEnemyMessages[19];
extern char *betterWeaponMessages[3];
extern char *worseWeaponMessages[3];
extern char *fellowIsHighLevelMessages[3];
extern char *walkingTalkMessages[19][3];
extern char *naviPointNameTable[8];
extern ccAIParam spcAIParam[18];
extern short spcDebuffPriorityType[3][9];
extern short spcBuffPriorityType[3][5];
extern short debuffTableIndex[18];
extern short buffTableIndex[18];
extern short debuffSkillAbilityTable[6];
extern short debuffSkillAttributeTable[6];
extern short buffSkillAbilityTable[6];
extern short buffSkillAttributeTable[6];
extern char *attributeStrTbl[8];
extern char *attributeStrTbl2[8];

#endif // PERSONAL_H

// common.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef COMMON_H
#define COMMON_H

#include "source/sdmng.h"

#include "source/book.h"

#include "source/camera.h"
#include "sdk/sce.h"
#include "system/font.h"

struct ccEnemyParamData;
struct ccEnemyParam;
struct ccGimmickParam;
struct ccNpcParam;
struct ccBossParamData;
struct ccBossParam;
struct ccSpcParam;
class ccChar;
struct ccSkillParam;
struct ccCharBaseParam;
class ccStream;
class ccClump;
class ccAnm;
struct ccCharParamElement;
struct ccEquipmentParam;
struct ccBattleAbility;
struct ccItemParam;
struct ccCondition;
struct ccBattleEffect;
struct ccAttribute;
struct ccTolerance;

void ccHitMarkDisp( ccChar *v, ccChar *p );

class ccChar
{   // size 0xe0
public:
    void SetBaseParam( ccEnemyParamData *d, ccEnemyParam *b );
    void SetBaseParam( ccGimmickParam *b );
    int CheckCharAttribute( int flag );
    void ConditionBattleEffect();
    void SetBaseParam( ccNpcParam *b );
    void SetBaseParam( ccBossParamData *d, ccBossParam *b );
    void ConditionTimeCount();
    void SetBaseParam( ccSpcParam *b );
    void LevelDown();
    void CalcReal( int flag );
    void ClearCondition( ccEnemyParam *ep );
    int CheckLevelUp();
    ~ccChar();
    int CalcBattleDamage( ccChar *t, int s, float mag, int h );
    int Draw();
    void EntryAffect( ccChar *ch, short t, short p0, short p1, short p2 );
    void ClearConditionEffect();
    // invented name: the opacity it draws with
    float GetTransparency() { return transparency; }
    int CalcBattleDamage( ccChar *t, ccSkillParam *sk, float mag, int h );
    void ClearCondition();
    void DispConditionEffect();
    void ClearCondition( ccSpcParam *sp );
    // invented name: inline accessor (ccSpcChar::DistanceToTarget reads both widths through it)
    ccCharBaseParam *GetBaseParam() { return base; }
    int GetType() { return base->type; }         // invented name
    // invented name: the hit points left (ccBoss::SelectTarget keeps the
    // short it returns without extending it again)
    short GetHP() { return HP; }
    // invented names: inline accessors (the party AI's functions load through
    // them: ReadSysMsg, CureOtherSPC, ResurrectSPC)
    short GetMaxHP() { return maxHP; }
    short GetMaxSP() { return maxSP; }
    // invented name: a parameter of the blow or spell it takes (ccEnemy::affectEnemy)
    short GetAffectParam( int n ) { return affectParam[n]; }
    // invented name: the kind of the blow or spell it takes (the debug info records ccBoss05::SendMessage's atype in v0,
    // as a value set from an inline's result)
    short GetAffectType() { return affectType; }
    char *GetName() { return base->name; }
    short GetID() { return base->id; }
    short GetLevel() { return base->level; }
    // invented name: the skill points left (ccSkill::ConditionModifySystem reads them
    // before it looks up the skill's cost)
    short GetSP() { return SP; }
    // invented names: how far from the player the character lies, for the command lists, and in which direction
    // (retail loads the distance before the range it is compared with)
    float GetCmndDist() { return cmndDist; }
    void SetCmndDist( float dist, float dirc )
    {
        cmndDist = dist;
        cmndDirc = dirc;
    }
    // invented name: stores the skill points left (ccSkill's systems store the clamped cost
    // through it)
    void SetSP( int sp ) { SP = sp; }
    // invented name: the hit mark for a blow from ch (retail loads ch before this: the bosses, ccEnemy and
    // the player)
    void DispHitMark( ccChar *ch ) { ccHitMarkDisp( this, ch ); }
    // invented name: the condition it shows (setConditionEffect loads it
    // before the constructor's other arguments)
    int GetConditionNum() { return conditionNum; }
    ccChar();

    ccCharBaseParam *base;                       // 0x00
    void *personality;                           // 0x04
    ccCondition condition;                       // 0x08
    void *conditionEffect;                       // 0x2c
    int conditionNum;                            // 0x30
    sceVu0FVECTOR pos;                           // 0x40
    float posP[4];                               // 0x50
    float dirc[4];                               // 0x60
    short HP;                                    // 0x70
    short SP;                                    // 0x72
    short maxHP;                                 // 0x74
    short maxSP;                                 // 0x76
    ccChar *targetChar;                          // 0x78
    short skillID;                               // 0x7c
    short skillStatus;                           // 0x7e
    int hitAttribute;                            // 0x80
    bool hitFlip;                                // 0x84
    float transparency;                          // 0x88
    float setTransparency;                       // 0x8c
    int transDist;                               // 0x90
    void (*affectFunc)(ccChar *);                // 0x94
    ccChar *affectPerson;                        // 0x98
    short affectType;                            // 0x9c
    short affectParam[3];                        // 0x9e
    short affectHoldNest;                        // 0xa4
    short affectColorFix;                        // 0xa6
    short affectColorCnt;                        // 0xa8
    short affectColorRate;                       // 0xaa
    unsigned int affectColor;                    // 0xac
    int affectMask;                              // 0xb0
    short conditionColorCnt;                     // 0xb4
    short conditionColorRate;                    // 0xb6
    unsigned int conditionColor;                 // 0xb8
    ccChar *cmndLink;                            // 0xbc
    ccChar *cmndSort;                            // 0xc0
    float cmndDist;                              // 0xc4
    float cmndDirc;                              // 0xc8
    ccStream *ccsc;                              // 0xcc
    ccClump *clump;                              // 0xd0
    ccAnm *anm;                                  // 0xd4
};

// invented name: the next character of a command list (personal.cpp, skill.cpp)
static inline ccChar *ccNextCmnd( ccChar *ch )
{
    return ch->cmndLink;
}

// invented name: the character's condition
static inline ccCondition *ccGetCondition( ccChar *ch )
{
    return &ch->condition;
}

struct ccStoreCondition
{   // size 0x70
    ccCondition condition;                       // 0x00
    ccCharParamElement temp;                     // 0x24
    ccCharParamElement time;                     // 0x44
    short HP;                                    // 0x64
    short SP;                                    // 0x66
    short maxHP;                                 // 0x68
    short maxSP;                                 // 0x6a
    int conditionNum;                            // 0x6c
};
ccNpcParam *ccGetNpcParam( int i );
ccGimmickParam *ccGetGimmickParam( int i );
int ccGetJobWeaponCategory( int job );
void ccClearParamElement( ccCharParamElement *p );
ccEnemyParamData *ccGetEnemyParam( int i );
ccEquipmentParam *ccGetEquipBodyParam( int i );
int ccCheckConditionSkillSuccess( ccChar *t, int s );
void ccMulBattleAbility( ccBattleAbility *d, ccBattleAbility *s, int m );
ccEquipmentParam *ccGetEquipWeapon6Param( int i );
ccEquipmentParam *ccGetEquipWeapon4Param( int i );
ccEquipmentParam *ccGetEquipWeapon5Param( int i );
void ccStoreSpcCondition();
ccEquipmentParam *ccGetEquipWeapon2Param( int i );
ccEquipmentParam *ccGetEquipWeapon3Param( int i );
ccEquipmentParam *ccGetEquipWeapon1Param( int i );
ccItemParam *ccGetItemParam( int i );
void ccRestoreSpcCondition( ccChar *ch );
void ccStoreSpcConditionOne( ccChar *ch );
void ccAddParamElement( ccCharParamElement *d, ccCharParamElement *s, int limMax, int limMin );
ccSkillParam *ccGetSkillParam( int i );
ccBossParamData *ccGetBossParam( int i );
ccEquipmentParam *ccGetEquipParam( int i );
void ccClearSpcCondition();
void ccSetBeffToCondition( ccCondition *d, ccBattleEffect *s );
void ccAddAttribute( ccAttribute *d, ccAttribute *s, int limMax, int limMin );
ccSpcParam *ccGetCharParam( int i );
ccEquipmentParam *ccGetEquipArmParam( int i );
ccEquipmentParam *ccGetJobWeaponParam( int job, int i );
ccEquipmentParam *ccGetEquipParam( int type, int i );
ccEquipmentParam *ccGetEquipHeadParam( int i );
ccEquipmentParam *ccGetEquipLegParam( int i );
void ccExpDistributor( short lv );
void ccAddTolerance( ccTolerance *d, ccTolerance *s, int limMax, int limMin );
void ccAddBattleAbility( ccBattleAbility *d, ccBattleAbility *s, int limMax, int limMin );
void ccMulAttribute( ccAttribute *d, ccAttribute *s, int m );
void ccSetLevelParam( ccSpcParam *p, int lvs );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccGimmickTable gimmickTbl[];
extern ccSkillParam skillTbl[];
extern ccItemParam itemTblR[24];
extern ccItemParam itemTblD[72];
extern ccItemParam itemTblU[34];
extern ccItemParam itemTblX[3];
extern ccItemParam itemTblT[22];
extern ccItemParam itemTblE[291];
extern short expCalcTbl[21];

// globals this module defines
extern ccEquipmentParam equipmentHeadTbl[69];
extern ccEquipmentParam equipmentBodyTbl[68];
extern ccEquipmentParam equipmentArmTbl[67];
extern ccEquipmentParam equipmentLegTbl[68];
extern ccEquipmentParam equipmentWeapon1Tbl[82];
extern ccEquipmentParam equipmentWeapon2Tbl[77];
extern ccEquipmentParam equipmentWeapon3Tbl[97];
extern ccEquipmentParam equipmentWeapon4Tbl[75];
extern ccEquipmentParam equipmentWeapon5Tbl[74];
extern ccEquipmentParam equipmentWeapon6Tbl[76];

#endif // COMMON_H

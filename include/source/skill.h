// skill.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SKILL_H
#define SKILL_H

#include "sdk/sce.h"

class ccSkill;
struct ccSkillParam;
class ccChar;
class ccClump;
class ccStream;
class ccAnm;
class ccEffect;
class ccEffectElement;
class ccAnmNote;

class ccSkill
{   // size 0xb0
public:
    void FallSystem();
    ~ccSkill();
    ccSkill( int snum );
    void RecoverySystem();
    int Main();
    void NoteEventAffect( unsigned int a );
    void SummonsSystem();
    void ConditionModifySystem();
    void TornadoSystem();
    void ConvergenceSystem();
    void HealingSystem();
    void UpheavalSystem();
    // invented name: the skill's damage on its target position (retail inlines it in effect2's elements)
    inline void Damage();
    // invented name: the skill's damage by an attacker on its target position, when it has no target character
    // (retail inlines it: the tornado's levels)
    inline void PosDamage( ccChar *attacker );

    int ID;                                      // 0x00
    ccSkill *next;                               // 0x04
    ccSkillParam *param;                         // 0x08
    short type : 4;                              // 0x0c
    short endFlag : 2;                           // 0x0c
    unsigned char conFlag : 1;                   // 0x0c
    unsigned char unwired : 1;                   // 0x0c
    unsigned char holdFlag : 1;                  // 0x0d
    unsigned char successFlag : 1;               // 0x0d
    int level;                                   // 0x10
    short count;                                 // 0x14
    short trigger;                               // 0x16
    short step;                                  // 0x18
    short effNum;                                // 0x1a
    int atkCnt;                                  // 0x1c
    int tempCnt;                                 // 0x20
    int skillType;                               // 0x24
    int tType;                                   // 0x28
    int cParam;                                  // 0x2c
    float cPos[4];                               // 0x30
    float cDirc[4];                              // 0x40
    float cHeight;                               // 0x50
    short acFlag;                                // 0x54
    sceVu0FVECTOR tPos;                          // 0x60
    ccChar *creator;                             // 0x70
    ccChar *target;                              // 0x74
    ccClump *clump;                              // 0x78
    ccStream *nCcs;                              // 0x7c
    ccAnm *nTrack;                               // 0x80
    ccEffect * effPtr[8];                        // 0x84
    ccEffectElement *m_effElm;                   // 0xa4
};
int ccSkillCostConsume( ccChar *cp, ccSkillParam *param );
void ccItemSkillRequestParam( ccChar *cp, ccChar *tp, int id, int param, int anm );
int _ccSkillCheckType( int type );
int ccSkillDamage( ccChar *attacker, ccChar *target, short &acFlag, int skillID );
ccSkill *_ccSkillRequest( ccChar *cp, ccChar *tp, int id, int type );
void ccItemSkillCompel( ccChar *cp, ccChar *tp, int id, int anm );
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkillParam *skillParam, int skillID );
int ccSkillRangeCheck( ccSkillParam *param, float dist );
void _ccSkillModifyCondition( ccChar *creator, ccChar *target, int ID );
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkill *sp );
void ccSkillRequest( ccChar *cp, ccChar *tp, int id );
int ccSkillHold( ccChar *caster, float *tPos, int tType, ccSkillParam *skillParam );
int ccSkillCheck( ccChar *cp );
int ccSkillHold( ccChar *attacker, ccChar *target, ccSkillParam *skillParam );
int ccSkillRangeCheck( int id, float dist );
int ccSkillDamage2( ccChar *attacker, ccChar *target, float *tPos, int tType, ccSkillParam *skillParam, short &acFlag, int sid );
int ccSkillCheckTypeAttribute( int type );
int ccSkillAttributeCheck( ccSkillParam *param );
int ccSkillHold( ccChar *attacker, ccChar *target, int skillID );
void ccThSkillDelete( void * );
int ccSkillRecovery( ccChar *creator, float *tPos, int id, int param );
void ccThSkill( void *data );
int ccSkillAttributeCheck( int id );
int ccSkillCheckType( ccSkillParam *param );
int ccGetArmsEffectAttribute( int a );
int ccSkillDamage( ccChar *attacker, float *tPos, int tType, ccSkillParam *skillParam, int sid );
int ccSkillRecoveryCheck( int sid );
int ccCheckTargetConditionBySkill( ccChar *tp, int sid );
int ccSkillHold( ccChar *caster, float *tPos, int tType, int skillID );
int ccSkillCostCheck( ccChar *cp, ccSkillParam *param );
void ccItemSkillRequest( ccChar *cp, ccChar *tp, int id, int anm );
int ccSkillCostCheck( ccChar *cp, int id );
void ccSkillCheckNote( ccAnmNote *note );
int ccSkillModifyCondition( ccChar *caster, float *tPos, int tType, int skillID, int item, int successFlag );
int ccSkillEntryCheck( ccSkill *ptr );
void ccSkillRequestParam( ccChar *cp, ccChar *tp, int id, int param );
int ccSkillCheckType( int id );
int ccSkillDamage( ccChar *attacker, float *tPos, int tType, int skillID );
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkillParam *skillParam, short &acFlag, int sid );
int ccSkillDamage2( ccChar *attacker, ccChar *target, float *tPos, int tType, short &acFlag, int skillID );
int ccSkillModifyCondition( ccChar *caster, ccChar *target, int skillID, int item, int successFlag );
int ccSkillRecovery( ccChar *creator, ccChar *target, int id, int param );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern short FallSystemLevelTbl[4];
extern short fsDelay[4];
extern int SkillEntryNum;
extern ccSkill *nowSkillPtr;
extern ccSkill *SkillEntryTop;
extern ccSkill *SkillEntryTail;
extern ccStream *xnote_ccs;

inline void ccSkill::Damage()
{
    int sid = ID;

    ccSkillDamage2( creator, target, tPos, tType, acFlag, sid );
}

inline void ccSkill::PosDamage( ccChar *attacker )
{
    int sid = ID;

    ccSkillDamage( attacker, tPos, tType, sid );
}

#endif // SKILL_H

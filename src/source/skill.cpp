// skill.cpp -- the skill system: its request and check helpers, and the ccSkill systems (Main, FallSystem, TornadoSystem and the rest)

#include "source/skill.h"
#include "source/common.h"
#include "system/thread.h"
#include "source/particle.h"
#include "source/camera.h"
#include "system/font.h"

/*
================
ccThSkill
================
*/
#ifdef NON_MATCHING // 005722e0 ccThSkill__FPv
void ccThSkill( void *data )
{
    ccSkill *np;                             // v0
    ccSkill *sp;                             // s1
    ccTscb *tsm;                             // s0
    // TODO
}
#endif

/*
================
ccThSkillDelete
================
*/
#ifdef NON_MATCHING // 00572390 ccThSkillDelete__FPv
void ccThSkillDelete( void * )
{
    ccSkill *np;                             // v0
    ccSkill *sp;                             // v0
    // TODO
}
#endif

/*
================
ccSkillCheck
================
*/
#ifdef NON_MATCHING // 005723e0 ccSkillCheck__FP6ccChar
int ccSkillCheck( ccChar *cp )
{
    ccSkill *np;                             // v0
    ccSkill *sp;                             // s0
    // TODO
}
#endif

/*
================
ccSkillCostCheck
================
*/
int ccSkillCostCheck( ccChar *cp, int id )
{
    return ccSkillCostCheck( cp, ccGetSkillParam( id ) );
}

/*
================
ccSkillCostCheck
================
*/
int ccSkillCostCheck( ccChar *cp, ccSkillParam *param )
{
    return cp->SP >= param->cost;
}

/*
================
ccSkillAttributeCheck
================
*/
int ccSkillAttributeCheck( int id )
{
    return ccSkillAttributeCheck( ccGetSkillParam( id ) );
}

/*
================
ccSkillAttributeCheck
================
*/
int ccSkillAttributeCheck( ccSkillParam *param )
{
    int result;

    result = -1;
    if ( param->type & 4 )
        result = 2;
    if ( param->type & 8 )
        result = 3;
    if ( param->type & 0x10 )
        result = 4;
    if ( param->type & 0x20 )
        result = 5;
    if ( param->type & 0x40 )
        result = 6;
    if ( param->type & 0x80 )
        result = 7;
    return result;
}

/*
================
ccSkillCostConsume
================
*/
int ccSkillCostConsume( ccChar *cp, ccSkillParam *param )
{
    if ( cp->SP < param->cost )
        return 0;
    cp->SP -= param->cost;
    return 1;
}

/*
================
ccSkillRangeCheck
================
*/
int ccSkillRangeCheck( int id, float dist )
{
    return ccSkillRangeCheck( ccGetSkillParam( id ), dist );
}

/*
================
ccSkillRangeCheck
================
*/
int ccSkillRangeCheck( ccSkillParam *param, float dist )
{
    if ( dist <= param->triggerRange )
        return 1;
    return 0;
}

/*
================
ccSkillRecoveryCheck
================
*/
int ccSkillRecoveryCheck( int sid )
{
    switch ( sid )
    {
    case 156:
    case 157:
    case 158:
    case 163:
    case 164:
    case 165:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
        return 178;
    case 159:
    case 160:
    case 161:
    case 162:
    case 166:
    case 167:
    case 168:
        return 179;
    default:
        return 179;
    }
}

/*
================
ccSkillRequest
================
*/
void ccSkillRequest( ccChar *cp, ccChar *tp, int id )
{
    _ccSkillRequest( cp, tp, id, 0 );
}

/*
================
ccItemSkillCompel
================
*/
void ccItemSkillCompel( ccChar *cp, ccChar *tp, int id, int anm )
{
    ccSkill *sp;

    if ( id != -1 )
    {
        sp = _ccSkillRequest( cp, tp, id, anm ? 2 : 1 );
        if ( sp )
        {
            sp->successFlag = 1;
        }
    }
}

/*
================
ccItemSkillRequest
================
*/
void ccItemSkillRequest( ccChar *cp, ccChar *tp, int id, int anm )
{
    if ( id != -1 )
    {
        _ccSkillRequest( cp, tp, id, anm ? 2 : 1 );
    }
}

/*
================
ccItemSkillRequestParam
================
*/
void ccItemSkillRequestParam( ccChar *cp, ccChar *tp, int id, int param, int anm )
{
    ccSkill *sp;

    if ( id != -1 )
    {
        sp = _ccSkillRequest( cp, tp, id, anm ? 2 : 1 );
        if ( sp )
        {
            sp->cParam = param;
        }
    }
}

/*
================
ccSkillRequestParam
================
*/
void ccSkillRequestParam( ccChar *cp, ccChar *tp, int id, int param )
{
    ccSkill *sp;

    sp = _ccSkillRequest( cp, tp, id, 0 );
    if ( sp )
    {
        sp->cParam = param;
    }
}

/*
================
_ccSkillRequest
================
*/
#ifdef NON_MATCHING // 00572860 _ccSkillRequest__FP6ccCharP6ccCharii
ccSkill *_ccSkillRequest( ccChar *cp, ccChar *tp, int id, int type )
{
    ccBattleAbility *tbtElm;                 // s1
    ccBattleAbility *tbt;                    // v0
    int adef;                                // a0
    int atr;                                 // v0
    char name[20];                           // sp+96
    int ii;                                  // v0
    int sf;                                  // v0
    ccSkill *np;                             // v0
    ccSkill *sp;                             // v0
    // TODO
}
#endif

/*
================
ccSkillEntryCheck
================
*/
int ccSkillEntryCheck( ccSkill *ptr )
{
    ccSkill *sp;

    for ( sp = SkillEntryTop; sp; sp = sp->next )
    {
        if ( sp == ptr )
            return 1;
    }
    return 0;
}

/*
================
ccSkill::ccSkill
================
*/
#ifdef NON_MATCHING // 00572f80 __ct__7ccSkillFi
ccSkill::ccSkill( int snum )
{
    int i;                                   // v1
    // TODO
}
#endif

/*
================
ccSkill::~ccSkill
================
*/
#ifdef NON_MATCHING // 005730f0 __dt__7ccSkillFv
ccSkill::~ccSkill()
{
    ccSkill *sp;                             // v0
    // TODO
}
#endif

/*
================
ccSkill::Main
================
*/
#ifdef NON_MATCHING // 005731d0 Main__7ccSkillFv
int ccSkill::Main()
{
    int flag;                                // v0
    // TODO
}
#endif

/*
================
ccSkill::NoteEventAffect
================
*/
#ifdef NON_MATCHING // 005738e0 NoteEventAffect__7ccSkillFUi
void ccSkill::NoteEventAffect( unsigned int a )
{
    short p3;                                // v0
    short p2;                                // v0
    short p1;                                // v0
    // TODO
}
#endif

/*
================
ccSkillCheckNote
================
*/
#ifdef NON_MATCHING // 00573a10 ccSkillCheckNote__FP9ccAnmNote
void ccSkillCheckNote( ccAnmNote *note )
{
    // TODO
}
#endif

/*
================
ccSkillCheckTypeAttribute
================
*/
int ccSkillCheckTypeAttribute( int type )
{
    int result;

    result = 0;
    if ( type & 4 )
        result = 2;
    else if ( type & 8 )
        result = 3;
    else if ( type & 0x10 )
        result = 4;
    else if ( type & 0x20 )
        result = 5;
    else if ( type & 0x40 )
        result = 6;
    else if ( type & 0x80 )
        result = 7;
    return result;
}

/*
================
ccSkillCheckType
================
*/
int ccSkillCheckType( int id )
{
    if ( id == 1 )
        return 0;
    return _ccSkillCheckType( ccGetSkillParam( id )->type );
}

/*
================
ccSkillCheckType
================
*/
int ccSkillCheckType( ccSkillParam *param )
{
    if ( param == ccGetSkillParam( 1 ) )
        return 0;
    return _ccSkillCheckType( param->type );
}

/*
================
_ccSkillCheckType
================
*/
int _ccSkillCheckType( int type )
{
    if ( type & 1 )
    {
        return ( type & 0x1c00 ) ? 0 : -1;
    }
    if ( type & 2 )
    {
        if ( type & 0x40000 )
            return 3;
        if ( type & 0x10000 )
            return 2;
        return ( type & 0x20000 ) ? -2 : 1;
    }
    return -1;
}

/*
================
ccGetArmsEffectAttribute
================
*/
int ccGetArmsEffectAttribute( int a )
{
    switch ( a )
    {
    case 2:
        return 40;
    case 3:
        return 41;
    case 4:
        return 42;
    case 5:
        return 43;
    case 6:
        return 44;
    case 7:
        return 45;
    default:
        return 0;
    }
}

/*
================
ccSkillDamage
================
*/
#ifdef NON_MATCHING // 00573d40 ccSkillDamage__FP6ccCharP6ccCharP7ccSkill OPEN: 3 of 31 words, register/schedule: retail loads sp->ID (t0) before sp->param (a2)
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkill *sp )
{
    if ( !ccSkillEntryCheck( sp ) )
        return 0;
    return ccSkillDamage( attacker, target, sp->param, sp->acFlag, sp->ID );
}
#endif

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkillParam *skillParam, int skillID )
{
    short acFlag = 0;

    return ccSkillDamage( attacker, target, skillParam, acFlag, skillID );
}

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, ccChar *target, short &acFlag, int skillID )
{
    return ccSkillDamage( attacker, target, ccGetSkillParam( skillID ), acFlag, skillID );
}

/*
================
ccSkillDamage
================
*/
#ifdef NON_MATCHING // 00573e60 ccSkillDamage__FP6ccCharP6ccCharP12ccSkillParamRsi
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkillParam *skillParam, short &acFlag, int sid )
{
    short damage;                            // s5
    float dmgRate;                           // sp+224
    float range;                             // $f20
    int hitRate;                             // fp
    int halfDmgFlag;                         // sp+176
    int result;                              // s7
    int rType;                               // v1
    int tType;                               // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, float *tPos, int tType, int skillID )
{
    return ccSkillDamage( attacker, tPos, tType, ccGetSkillParam( skillID ), skillID );
}

/*
================
ccSkillDamage
================
*/
#ifdef NON_MATCHING // 005743c0 ccSkillDamage__FP6ccCharPfiP12ccSkillParami
int ccSkillDamage( ccChar *attacker, float *tPos, int tType, ccSkillParam *skillParam, int sid )
{
    short damage;                            // v0
    float range;                             // $f20
    int halfDmgFlag;                         // fp
    int result;                              // s0
    int rType;                               // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillDamage2
================
*/
int ccSkillDamage2( ccChar *attacker, ccChar *target, float *tPos, int tType, short &acFlag, int skillID )
{
    return ccSkillDamage2( attacker, target, tPos, tType, ccGetSkillParam( skillID ), acFlag, skillID );
}

/*
================
ccSkillDamage2
================
*/
#ifdef NON_MATCHING // 005746d0 ccSkillDamage2__FP6ccCharP6ccCharPfiP12ccSkillParamRsi
int ccSkillDamage2( ccChar *attacker, ccChar *target, float *tPos, int tType, ccSkillParam *skillParam, short &acFlag, int sid )
{
    short damage;                            // s5
    float dmgRate;                           // sp+208
    float range;                             // $f20
    int hitRate;                             // fp
    int halfDmgFlag;                         // sp+176
    int result;                              // s7
    int rType;                               // v1
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillRecovery
================
*/
#ifdef NON_MATCHING // 00574bc0 ccSkillRecovery__FP6ccCharP6ccCharii
int ccSkillRecovery( ccChar *creator, ccChar *target, int id, int param )
{
    float range;                             // $f20
    int result;                              // s1
    int tType;                               // v0
    int rType;                               // v1
    int recovery;                            // s0
    ccSkillParam *skillParam;                // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillRecovery
================
*/
#ifdef NON_MATCHING // 00574f70 ccSkillRecovery__FP6ccCharPfii
int ccSkillRecovery( ccChar *creator, float *tPos, int id, int param )
{
    float range;                             // $f20
    int result;                              // s1
    int tType;                               // v0
    int rType;                               // v1
    int recovery;                            // s0
    ccSkillParam *skillParam;                // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillHold
================
*/
int ccSkillHold( ccChar *attacker, ccChar *target, int skillID )
{
    return ccSkillHold( attacker, target, ccGetSkillParam( skillID ) );
}

/*
================
ccSkillHold
================
*/
#ifdef NON_MATCHING // 005752b0 ccSkillHold__FP6ccCharP6ccCharP12ccSkillParam
int ccSkillHold( ccChar *attacker, ccChar *target, ccSkillParam *skillParam )
{
    float range;                             // $f20
    int result;                              // s0
    int rType;                               // v1
    int tType;                               // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillHold
================
*/
int ccSkillHold( ccChar *caster, float *tPos, int tType, int skillID )
{
    return ccSkillHold( caster, tPos, tType, ccGetSkillParam( skillID ) );
}

/*
================
ccSkillHold
================
*/
#ifdef NON_MATCHING // 00575520 ccSkillHold__FP6ccCharPfiP12ccSkillParam
int ccSkillHold( ccChar *caster, float *tPos, int tType, ccSkillParam *skillParam )
{
    float range;                             // $f20
    int result;                              // s0
    int rType;                               // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillModifyCondition
================
*/
#ifdef NON_MATCHING // 005756f0 ccSkillModifyCondition__FP6ccCharP6ccChariii
int ccSkillModifyCondition( ccChar *caster, ccChar *target, int skillID, int item, int successFlag )
{
    float range;                             // $f20
    int eType;                               // v0
    int result;                              // s0
    int tType;                               // v0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
ccSkillModifyCondition
================
*/
#ifdef NON_MATCHING // 00575a50 ccSkillModifyCondition__FP6ccCharPfiiii
int ccSkillModifyCondition( ccChar *caster, float *tPos, int tType, int skillID, int item, int successFlag )
{
    float range;                             // $f20
    int eType;                               // v0
    int result;                              // s0
    ccChar *cmnd;                            // v0
    // S *s;                                    // v0 (unit-private S: not modelled yet)
    // TODO
}
#endif

/*
================
_ccSkillModifyCondition
================
*/
#ifdef NON_MATCHING // 00575cf0 _ccSkillModifyCondition__FP6ccCharP6ccChari
void _ccSkillModifyCondition( ccChar *creator, ccChar *target, int ID )
{
    int charType;                            // v0
    ccCharParamElement *baTime;              // s4
    ccCharParamElement *baTemp;              // s3
    ccCondition *cp;                         // v0
    // TODO
}
#endif

/*
================
ccSkill::ConditionModifySystem
================
*/
#ifdef NON_MATCHING // 00576c50 ConditionModifySystem__7ccSkillFv
void ccSkill::ConditionModifySystem()
{
    int n;                                   // v1
    // TODO
}
#endif

/*
================
ccSkill::HealingSystem
================
*/
#ifdef NON_MATCHING // 00576ea0 HealingSystem__7ccSkillFv
void ccSkill::HealingSystem()
{
    int n;                                   // v1
    int START;                               // a1
    // TODO
}
#endif

/*
================
ccSkill::RecoverySystem
================
*/
#ifdef NON_MATCHING // 00577070 RecoverySystem__7ccSkillFv
void ccSkill::RecoverySystem()
{
    int n;                                   // v1
    int affect;                              // s2
    int charType;                            // v0
    ccCharParamElement *baTime;              // s1
    ccCharParamElement *baTemp;              // s0
    ccCondition *cp;                         // v0
    // TODO
}
#endif

/*
================
ccSkill::TornadoSystem
================
*/
#ifdef NON_MATCHING // 00577540 TornadoSystem__7ccSkillFv
void ccSkill::TornadoSystem()
{
    int sndcode[4];                          // sp+208
    float offset[4];                         // sp+192
    int TC9;                                 // s3
    int TC8;                                 // s2
    int TC7;                                 // s1
    int TC6;                                 // s0
    int TC5;                                 // s5
    int TC4;                                 // s6
    int TC3;                                 // s7
    int TC2;                                 // fp
    int TC1;                                 // sp+176
    int LAG;                                 // a1
    int BLUR;                                // sp+160
    // TODO
}
#endif

/*
================
ccSkill::FallSystem
================
*/
#ifdef NON_MATCHING // 00577a30 FallSystem__7ccSkillFv
void ccSkill::FallSystem()
{
    int i;                                   // s0
    float zz;                                // $f21
    float r;                                 // $f20
    float rr;                                // $f20
    float f;                                 // $f22
    int n;                                   // s0
    float p[4];                              // sp+128
    int TC3;                                 // v0
    int TC2;                                 // v0
    int LAG;                                 // v0
    int TC1;                                 // v0
    // TODO
}
#endif

/*
================
ccSkill::ConvergenceSystem
================
*/
#ifdef NON_MATCHING // 00578060 ConvergenceSystem__7ccSkillFv
void ccSkill::ConvergenceSystem()
{
    int maxChargeObjTbl[4];                  // sp+144
    int maxSmokeObjTbl[4];                   // sp+128
    int maxFragmentTbl[4];                   // sp+112
    float sp[4];                             // sp+96
    float tp[4];                             // sp+80
    int FIRE;                                // t0
    int MOVE;                                // a3
    int START;                               // a2
    // TODO
}
#endif

/*
================
ccSkill::UpheavalSystem
================
*/
#ifdef NON_MATCHING // 005787c0 UpheavalSystem__7ccSkillFv
void ccSkill::UpheavalSystem()
{
    short pillarDegTbl[16];                  // sp+240
    float rr[4];                             // sp+224
    float pp[4];                             // sp+208
    float r;                                 // $f21
    float d;                                 // $f20
    int p;                                   // fp
    ccEffect *eff;                           // s2
    ccParticleGenerator *gp;                 // s4
    // float pp[4];                             // sp+192 (listed again: an inner block's local of the same name)
    int sc;                                  // v0
    int s1;                                  // s4
    int dmg;                                 // v0
    int s;                                   // s3
    int TE;                                  // sp+176
    int TS;                                  // s2
    int TC4;                                 // s7
    int TC3;                                 // s6
    int TC2;                                 // s1
    int TC1;                                 // s0
    int START;                               // a1
    // TODO
}
#endif

/*
================
ccSkill::SummonsSystem
================
*/
#ifdef NON_MATCHING // 00579000 SummonsSystem__7ccSkillFv
void ccSkill::SummonsSystem()
{
    int s;                                   // s3
    float vp[4];                             // sp+112
    int FREE;                                // a1
    int sp;                                  // s3
    int END;                                 // s2
    int DAMAGE;                              // s1
    int START;                               // v0
    // TODO
}
#endif

/*
================
ccCheckTargetConditionBySkill
================
*/
#ifdef NON_MATCHING // 00579750 ccCheckTargetConditionBySkill__FP6ccChari
int ccCheckTargetConditionBySkill( ccChar *tp, int sid )
{
    ccAttribute *at;                         // a2
    ccBattleAbility *ba;                     // a0
    ccCondition *cd;                         // v0
    // TODO
}
#endif


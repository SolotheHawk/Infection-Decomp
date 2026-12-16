// common.cpp -- the character parameter tables, the condition and attribute helpers, and the battle damage and level-up code of ccChar

#include "source/common.h"
#include "source/LvUpPar.h"
#include "source/enemy.h"
#include "source/particle.h"
#include "source/boss02.h"

// equipment and boss tables: declared here until the orchestrator moves them into
// include/source/common.h (R2: one extern per global, in its header)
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
extern ccBossParamData bossTbl[49];

/*
================
ccChar::ccChar
================
*/
#ifdef NON_MATCHING // 0056aef0 __ct__6ccCharFv
ccChar::ccChar()
{
    // TODO
}
#endif

/*
================
ccChar::~ccChar
================
*/
#ifdef NON_MATCHING // 0056afa0 __dt__6ccCharFv
ccChar::~ccChar()
{
    // TODO
}
#endif

/*
================
ccChar::EntryAffect
================
*/
#ifdef NON_MATCHING // 0056b020 EntryAffect__6ccCharFP6ccCharssss
void ccChar::EntryAffect( ccChar *ch, short t, short p0, short p1, short p2 )
{
    // TODO
}
#endif

/*
================
ccChar::Draw
================
*/
#ifdef NON_MATCHING // 0056b1c0 Draw__6ccCharFv
int ccChar::Draw()
{
    float ambs[4];                           // sp+80
    float amb[4];                            // sp+64
    float limit;                             // sp+112
    int near;                                // sp+108
    short conCol;                            // v0
    float rate;                              // sp+112
    int result;                              // s0
    // TODO
}
#endif

/*
================
ccChar::SetBaseParam
================
*/
#ifdef NON_MATCHING // 0056b690 SetBaseParam__6ccCharFP10ccSpcParam
void ccChar::SetBaseParam( ccSpcParam *b )
{
    // TODO
}
#endif

/*
================
ccChar::SetBaseParam
================
*/
#ifdef NON_MATCHING // 0056b790 SetBaseParam__6ccCharFP16ccEnemyParamDataP12ccEnemyParam
void ccChar::SetBaseParam( ccEnemyParamData *d, ccEnemyParam *b )
{
    // TODO
}
#endif

/*
================
ccChar::SetBaseParam
================
*/
#ifdef NON_MATCHING // 0056b8a0 SetBaseParam__6ccCharFP10ccNpcParam
void ccChar::SetBaseParam( ccNpcParam *b )
{
    // TODO
}
#endif

/*
================
ccChar::SetBaseParam
================
*/
#ifdef NON_MATCHING // 0056b8e0 SetBaseParam__6ccCharFP14ccGimmickParam
void ccChar::SetBaseParam( ccGimmickParam *b )
{
    // TODO
}
#endif

/*
================
ccChar::SetBaseParam
================
*/
#ifdef NON_MATCHING // 0056b920 SetBaseParam__6ccCharFP15ccBossParamDataP11ccBossParam
void ccChar::SetBaseParam( ccBossParamData *d, ccBossParam *b )
{
    // TODO
}
#endif

/*
================
ccChar::CalcReal
================
*/
#ifdef NON_MATCHING // 0056ba30 CalcReal__6ccCharFi
void ccChar::CalcReal( int flag )
{
    int siz;                                 // v0
    ccBossParam *b;                          // v0
    ccBossParamData *dt;                     // s2
    // ccEnemyParam *b;                         // v0 (listed again: an inner block's local of the same name)
    // ccEnemyParamData *dt;                    // s2 (listed again: an inner block's local of the same name)
    ccCharParamElement *tune;                // s2
    ccCharParamElement *real;                // a2
    ccCharParamElement *elm;                 // a1
    ccEquipmentParam *eq;                    // v0
    // ccSpcParam *b;                           // v0 (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
ccChar::ConditionTimeCount
================
*/
#ifdef NON_MATCHING // 0056bfd0 ConditionTimeCount__6ccCharFv
void ccChar::ConditionTimeCount()
{
    ccSpcChar *spc;                          // v0
    // ccSpcChar *spc;                          // v0 (listed again: an inner block's local of the same name)
    int sv;                                  // a0
    ccBossParam *b;                          // v0
    // ccEnemyParam *b;                         // v0 (listed again: an inner block's local of the same name)
    // ccSpcParam *b;                           // v0 (listed again: an inner block's local of the same name)
    int t;                                   // v0
    ccCharParamElement *time;                // a0
    ccCharParamElement *temp;                // v1
    // TODO
}
#endif

/*
================
ccChar::ConditionBattleEffect
================
*/
#ifdef NON_MATCHING // 0056c940 ConditionBattleEffect__6ccCharFv
void ccChar::ConditionBattleEffect()
{
    ccBossParamData *dt;                     // v0
    // ccEnemyParamData *dt;                    // v0 (listed again: an inner block's local of the same name)
    ccEquipmentParam *eqp;                   // s1
    ccEquipment *eq;                         // s0
    int t;                                   // v0
    // TODO
}
#endif

/*
================
ccChar::ClearCondition
================
*/
#ifdef NON_MATCHING // 0056cb50 ClearCondition__6ccCharFv
void ccChar::ClearCondition()
{
    // TODO
}
#endif

/*
================
ccChar::ClearCondition
================
*/
#ifdef NON_MATCHING // 0056cba0 ClearCondition__6ccCharFP10ccSpcParam
void ccChar::ClearCondition( ccSpcParam *sp )
{
    // TODO
}
#endif

/*
================
ccChar::ClearCondition
================
*/
#ifdef NON_MATCHING // 0056cbf0 ClearCondition__6ccCharFP12ccEnemyParam
void ccChar::ClearCondition( ccEnemyParam *ep )
{
    // TODO
}
#endif

/*
================
ccStoreSpcCondition
================
*/
#ifdef NON_MATCHING // 0056cc40 ccStoreSpcCondition__Fv
void ccStoreSpcCondition()
{
    ccChar *ch;                              // v0
    int id;                                  // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccStoreSpcConditionOne
================
*/
#ifdef NON_MATCHING // 0056ccd0 ccStoreSpcConditionOne__FP6ccChar
void ccStoreSpcConditionOne( ccChar *ch )
{
    int i;                                   // v0
    ccSpcParam *param;                       // v0
    ccStoreCondition *con;                   // t0
    // TODO
}
#endif

/*
================
ccRestoreSpcCondition
================
*/
#ifdef NON_MATCHING // 0056cfc0 ccRestoreSpcCondition__FP6ccChar
void ccRestoreSpcCondition( ccChar *ch )
{
    ccSpcParam *param;                       // v0
    ccStoreCondition *con;                   // a3
    int i;                                   // v0
    // TODO
}
#endif

/*
================
ccClearSpcCondition
================
*/
#ifdef NON_MATCHING // 0056d300 ccClearSpcCondition__Fv
void ccClearSpcCondition()
{
    int df;                                  // s1
    ccCondition *con;                        // v0
    ccSpcChar *ch;                           // v0
    int id;                                  // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccChar::CheckLevelUp
================
*/
#ifdef NON_MATCHING // 0056d430 CheckLevelUp__6ccCharFv
int ccChar::CheckLevelUp()
{
    ccCharParamElement *elm;                 // s3
    ccSpcParam *p;                           // s2
    ccLevelUpTbl *tbl;                       // s1
    int c;                                   // s0
    // TODO
}
#endif

/*
================
ccChar::LevelDown
================
*/
#ifdef NON_MATCHING // 0056d640 LevelDown__6ccCharFv
void ccChar::LevelDown()
{
    ccTolerance tol;                         // sp+108
    ccAttribute atr;                         // sp+96
    ccBattleAbility ba;                      // sp+80
    ccCharParamElement *elm;                 // s2
    ccSpcParam *p;                           // s1
    ccLevelUpTbl *tbl;                       // s0
    // TODO
}
#endif

/*
================
ccChar::CalcBattleDamage
================
*/
#ifdef NON_MATCHING // 0056d8a0 CalcBattleDamage__6ccCharFP6ccCharifi
int ccChar::CalcBattleDamage( ccChar *t, int s, float mag, int h )
{
    // TODO
}
#endif

/*
================
ccChar::CalcBattleDamage
================
*/
#ifdef NON_MATCHING // 0056d910 CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi
int ccChar::CalcBattleDamage( ccChar *t, ccSkillParam *sk, float mag, int h )
{
    int siz;                                 // v0
    ccBossParamData *epd;                    // sp+332
    ccBossParam *ep;                         // v0
    // ccEnemyParamData *epd;                   // s7 (listed again: an inner block's local of the same name)
    // ccEnemyParam *ep;                        // v0 (listed again: an inner block's local of the same name)
    int dsp;                                 // s1
    int dhp;                                 // v1
    int hp;                                  // v1
    ccEnemy *en;                             // v0
    ccCondition *con;                        // v0
    // int siz;                                 // v0 (listed again: an inner block's local of the same name)
    // ccBossParamData *epd;                    // sp+328 (listed again: an inner block's local of the same name)
    // ccBossParam *ep;                         // v0 (listed again: an inner block's local of the same name)
    // ccEnemyParamData *epd;                   // sp+324 (listed again: an inner block's local of the same name)
    // ccEnemyParam *ep;                        // v0 (listed again: an inner block's local of the same name)
    int adadmg;                              // fp
    int athdmg;                              // sp+304
    int awidmg;                              // sp+288
    int afidmg;                              // sp+272
    int awadmg;                              // sp+256
    int asodmg;                              // sp+240
    int d1;                                  // v1
    int d0;                                  // v0
    int adef;                                // s6
    ccAttribute *tatElm;                     // fp
    ccAttribute *tat;                        // s2
    ccBattleAbility *tbtElm;                 // sp+224
    ccBattleAbility *tbt;                    // v0
    ccSpcChar *spc;                          // v0
    int npd;                                 // sp+208
    ccAttribute batd;                        // sp+448
    ccBattleAbility bbtd;                    // sp+432
    ccAttribute *bat;                        // sp+192
    ccBattleAbility *bbt;                    // v0
    int charType;                            // v0
    ccAttribute *sat;                        // sp+176
    int rectemp;                             // v0
    int rec;                                 // s5
    int hit;                                 // s1
    int pdmg;                                // v0
    int dmg;                                 // s0
    // TODO
}
#endif

/*
================
ccChar::DispConditionEffect
================
*/
#ifdef NON_MATCHING // 0056f950 DispConditionEffect__6ccCharFv
void ccChar::DispConditionEffect()
{
    ccBossParam *enemyP;                     // v0
    // ccEnemyParam *enemyP;                    // v0 (listed again: an inner block's local of the same name)
    ccSpcParam *spcP;                        // v0
    ccCharParamElement *time;                // s3
    ccCharParamElement *temp;                // s2
    ccConditionEffect *cep;                  // s1
    int selectEffect;                        // s0
    // TODO
}
#endif

/*
================
ccChar::ClearConditionEffect
================
*/
#ifdef NON_MATCHING // 00570180 ClearConditionEffect__6ccCharFv
void ccChar::ClearConditionEffect()
{
    // TODO
}
#endif

/*
================
ccChar::CheckCharAttribute
================
*/
#ifdef NON_MATCHING // 005701d0 CheckCharAttribute__6ccCharFi
int ccChar::CheckCharAttribute( int flag )
{
    int an;                                  // v0
    int mn;                                  // a1
    ccAttribute *att;                        // a0
    // TODO
}
#endif

/*
================
ccClearParamElement
================
*/
#ifdef NON_MATCHING // 005703f0 ccClearParamElement__FP18ccCharParamElement
void ccClearParamElement( ccCharParamElement *p )
{
    ccTolerance *to;                         // v0
    ccAttribute *at;                         // v0
    ccBattleAbility *bt;                     // v0
    // TODO
}
#endif

/*
================
ccAddParamElement
================
*/
#ifdef NON_MATCHING // 00570440 ccAddParamElement__FP18ccCharParamElementP18ccCharParamElementii
void ccAddParamElement( ccCharParamElement *d, ccCharParamElement *s, int limMax, int limMin )
{
    // TODO
}
#endif

/*
================
ccAddBattleAbility
================
*/
#ifdef NON_MATCHING // 005704c0 ccAddBattleAbility__FP15ccBattleAbilityP15ccBattleAbilityii
void ccAddBattleAbility( ccBattleAbility *d, ccBattleAbility *s, int limMax, int limMin )
{
    // TODO
}
#endif

/*
================
ccAddAttribute
================
*/
#ifdef NON_MATCHING // 005706b0 ccAddAttribute__FP11ccAttributeP11ccAttributeii
void ccAddAttribute( ccAttribute *d, ccAttribute *s, int limMax, int limMin )
{
    // TODO
}
#endif

/*
================
ccAddTolerance
================
*/
#ifdef NON_MATCHING // 00570820 ccAddTolerance__FP11ccToleranceP11ccToleranceii
void ccAddTolerance( ccTolerance *d, ccTolerance *s, int limMax, int limMin )
{
    // TODO
}
#endif

/*
================
ccMulBattleAbility
================
*/
#ifdef NON_MATCHING // 005708a0 ccMulBattleAbility__FP15ccBattleAbilityP15ccBattleAbilityi
void ccMulBattleAbility( ccBattleAbility *d, ccBattleAbility *s, int m )
{
    // TODO
}
#endif

/*
================
ccMulAttribute
================
*/
#ifdef NON_MATCHING // 00570ab0 ccMulAttribute__FP11ccAttributeP11ccAttributei
void ccMulAttribute( ccAttribute *d, ccAttribute *s, int m )
{
    // TODO
}
#endif

/*
================
ccSetBeffToCondition
================
*/
#ifdef NON_MATCHING // 00570c40 ccSetBeffToCondition__FP11ccConditionP14ccBattleEffect
void ccSetBeffToCondition( ccCondition *d, ccBattleEffect *s )
{
    // TODO
}
#endif

/*
================
ccGetCharParam
================
*/
ccSpcParam *ccGetCharParam( int i )
{
    return &saveData->spcParam[i];
}

/*
================
ccGetEnemyParam
================
*/
ccEnemyParamData *ccGetEnemyParam( int i )
{
    return &enemyTbl[i].param;
}

/*
================
ccGetNpcParam
================
*/
ccNpcParam *ccGetNpcParam( int i )
{
    return &npcTbl[i].param;
}

/*
================
ccGetGimmickParam
================
*/
ccGimmickParam *ccGetGimmickParam( int i )
{
    return &gimmickTbl[i].param;
}

/*
================
ccGetSkillParam
================
*/
ccSkillParam *ccGetSkillParam( int i )
{
    return &skillTbl[i];
}

/*
================
ccGetItemParam
================
*/
ccItemParam *ccGetItemParam( int i )
{
    int low;
    ccItemParam *it;
    int hi;

    hi = i >> 16;
    low = i & 0xffff;
    switch ( hi ) {
    case 10:
        it = itemTblR;
        break;
    case 11:
        it = itemTblD;
        break;
    case 12:
        it = itemTblU;
        break;
    case 13:
        it = itemTblX;
        break;
    case 14:
        it = itemTblT;
        break;
    case 15:
        it = itemTblE;
        break;
    }
    return &it[low];
}

/*
================
ccGetEquipHeadParam
================
*/
ccEquipmentParam *ccGetEquipHeadParam( int i )
{
    return &equipmentHeadTbl[i];
}

/*
================
ccGetEquipBodyParam
================
*/
ccEquipmentParam *ccGetEquipBodyParam( int i )
{
    return &equipmentBodyTbl[i];
}

/*
================
ccGetEquipArmParam
================
*/
ccEquipmentParam *ccGetEquipArmParam( int i )
{
    return &equipmentArmTbl[i];
}

/*
================
ccGetEquipLegParam
================
*/
ccEquipmentParam *ccGetEquipLegParam( int i )
{
    return &equipmentLegTbl[i];
}

/*
================
ccGetEquipWeapon1Param
================
*/
ccEquipmentParam *ccGetEquipWeapon1Param( int i )
{
    return &equipmentWeapon1Tbl[i];
}

/*
================
ccGetEquipWeapon2Param
================
*/
ccEquipmentParam *ccGetEquipWeapon2Param( int i )
{
    return &equipmentWeapon2Tbl[i];
}

/*
================
ccGetEquipWeapon3Param
================
*/
ccEquipmentParam *ccGetEquipWeapon3Param( int i )
{
    return &equipmentWeapon3Tbl[i];
}

/*
================
ccGetEquipWeapon4Param
================
*/
ccEquipmentParam *ccGetEquipWeapon4Param( int i )
{
    return &equipmentWeapon4Tbl[i];
}

/*
================
ccGetEquipWeapon5Param
================
*/
ccEquipmentParam *ccGetEquipWeapon5Param( int i )
{
    return &equipmentWeapon5Tbl[i];
}

/*
================
ccGetEquipWeapon6Param
================
*/
ccEquipmentParam *ccGetEquipWeapon6Param( int i )
{
    return &equipmentWeapon6Tbl[i];
}

/*
================
ccGetEquipParam
================
*/
ccEquipmentParam *ccGetEquipParam( int type, int i )
{
    ccEquipmentParam *eq;

    eq = 0;
    switch ( type ) {
    case 6:
        eq = &equipmentHeadTbl[i];
        break;
    case 7:
        eq = &equipmentBodyTbl[i];
        break;
    case 8:
        eq = &equipmentArmTbl[i];
        break;
    case 9:
        eq = &equipmentLegTbl[i];
        break;
    case 0:
        eq = &equipmentWeapon1Tbl[i];
        break;
    case 1:
        eq = &equipmentWeapon2Tbl[i];
        break;
    case 2:
        eq = &equipmentWeapon3Tbl[i];
        break;
    case 3:
        eq = &equipmentWeapon4Tbl[i];
        break;
    case 4:
        eq = &equipmentWeapon5Tbl[i];
        break;
    case 5:
        eq = &equipmentWeapon6Tbl[i];
        break;
    }
    return eq;
}

/*
================
ccGetEquipParam
================
*/
ccEquipmentParam *ccGetEquipParam( int i )
{
    int low;
    int hi;

    hi = i >> 16;
    low = i & 0xffff;
    return ccGetEquipParam( hi, low );
}

/*
================
ccGetJobWeaponParam
================
*/
ccEquipmentParam *ccGetJobWeaponParam( int job, int i )
{
    ccEquipmentParam *ep;

    ep = 0;
    switch ( job ) {
    case 0:
        ep = &equipmentWeapon1Tbl[i];
        break;
    case 1:
        ep = &equipmentWeapon2Tbl[i];
        break;
    case 2:
        ep = &equipmentWeapon3Tbl[i];
        break;
    case 3:
        ep = &equipmentWeapon4Tbl[i];
        break;
    case 4:
        ep = &equipmentWeapon5Tbl[i];
        break;
    case 5:
        ep = &equipmentWeapon6Tbl[i];
        break;
    }
    return ep;
}

/*
================
ccGetJobWeaponCategory
================
*/
int ccGetJobWeaponCategory( int job )
{
    int wt;

    wt = 0;
    switch ( job ) {
    case 0:
        wt = 0;
        break;
    case 1:
        wt = 1;
        break;
    case 2:
        wt = 2;
        break;
    case 3:
        wt = 3;
        break;
    case 4:
        wt = 4;
        break;
    case 5:
        wt = 5;
        break;
    }
    return wt;
}

/*
================
ccGetBossParam
================
*/
ccBossParamData *ccGetBossParam( int i )
{
    return &bossTbl[i];
}

/*
================
ccExpDistributor
================
*/
#ifdef NON_MATCHING // 00571290 ccExpDistributor__Fs
void ccExpDistributor( short lv )
{
    int exp;                                 // a0
    int dlv;                                 // v1
    float pos[4];                            // sp+80
    // int exp;                                 // s3 (listed again: an inner block's local of the same name)
    // int dlv;                                 // v0 (listed again: an inner block's local of the same name)
    int n;                                   // v0
    int i;                                   // s0
    ccSpcParam *sp;                          // a1
    ccChar *pc;                              // v0
    // TODO
}
#endif

/*
================
ccHitMarkDisp
================
*/
#ifdef NON_MATCHING // 005714e0 ccHitMarkDisp__FP6ccCharP6ccChar
void ccHitMarkDisp( ccChar *v, ccChar *p )
{
    short flip;                              // v0
    float b[4];                              // sp+96
    float a[4];                              // sp+80
    float rot[4];                            // sp+64
    float pos[4];                            // sp+48
    // TODO
}
#endif

/*
================
ccCheckConditionSkillSuccess
================
*/
#ifdef NON_MATCHING // 00571830 ccCheckConditionSkillSuccess__FP6ccChari
int ccCheckConditionSkillSuccess( ccChar *t, int s )
{
    ccTolerance *tot;                        // s2
    int charType;                            // v0
    ccSkillParam *sk;                        // v0
    int ret;                                 // s1
    // TODO
}
#endif

/*
================
ccSetLevelParam
================
*/
#ifdef NON_MATCHING // 00571a00 ccSetLevelParam__FP10ccSpcParami
void ccSetLevelParam( ccSpcParam *p, int lvs )
{
    ccAttribute atr;                         // sp+128
    ccBattleAbility ba;                      // sp+112
    int i;                                   // s3
    int lv;                                  // s2
    ccLevelUpTbl *tbl;                       // s1
    ccCharParamElement *elm;                 // s0
    ccCharBaseParam *base;                   // v0
    // TODO
}
#endif


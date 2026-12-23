// enemy.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENEMY_H
#define ENEMY_H

#include "source/entctrl.h"
#include "source/evmng.h"
#include "source/gamectrl.h"
#include "source/skill.h"

class ccAnmNote;
struct ccEntry;
class ccChar;
struct ccSkillParam;
struct ccCharBaseParam;
struct ccCondition;
struct ccEnemyThinkParam;
struct ccEnemySkillParam;

class ccEnemy : public ccEntryObj
{   // size 0x340
public:
    virtual unsigned char main();
    virtual unsigned char freeze();
    virtual void think() {}
    virtual void action() {}
    virtual void exclusive() {}
    virtual void note( ccAnmNote * ) {}
    void moveEnemy();
    void actMove( float targetMd, float paramMd, float targetDd, float paramDd, float targetSpd, float paramSpd, float paramReduce );
    void noteEnemy();
    void setAct( int act );
    void actEscape( int escType, float escReduce );
    void actFollow( float tMd, float pMd, float tSpd, float pSpd, float pRed );
    void defaultThink();
    unsigned char affectEnemy();
    void initSkillList();
    void routineEnemy();
    void clearConditionEnemy();
    void checkCrisisRate();
    void clearTarget();
    void initEnemyCCS( ccEntry *ent );
    unsigned char checkSkillRange( ccChar *ch, float range );
    void affectSkill();
    void checkEnemy();
    void actEscape();
    void actEscapeX();
    void setSkillRate();
    void actSlide( float tMd, float pMd, float tSpd, float pSpd, float pRed );
    void entryDrainEnemy();
    int checkSkillList();
    void dispEnemy();
    void interruptThink();
    void clearSkillList();
    ccChar *selectSkillTarget( int sid, ccSkillParam *spp );
    unsigned char selectAttack();
    void startSkill();
    unsigned char selectTarget( int lttype );
    unsigned char selectTarget();
    ccEnemy();
    void animEnemy();
    void initEnemy( ccEntry *ent );
    void setInterval();
    // invented name: the hit mark for a blow from ch (retail loads ch before this)
    void DispHitMark( ccChar *ch ) { ccHitMarkDisp( this, ch ); }
    // invented name: the skill's blow on tg (retail loads tg before this)
    void SkillDamage( ccChar *tg ) { ccSkillDamage( this, tg, skillParam, 0 ); }
    // invented name: whether the target can still be acted on (a skill
    // of id 180 also takes a dead one)
    unsigned char isValidTarget( ccChar *ltg )
    {
        unsigned char ret = ccCheckTarget( ltg );
        if ( !ret )
        {
            return 0;
        }
        if ( skillId != 180 && ltg->condition.dead )
        {
            return 0;
        }
        return 1;
    }

    ccEnemyParam eParam;                         // 0x1d0
    ccCharBaseParam *bParam;                     // 0x234
    ccCondition *mycon;                          // 0x238
    ccEnemyThinkParam *tParam;                   // 0x23c
    ccEnemySkillParam *sParam;                   // 0x240
    int eneId;                                   // 0x244
    int race;                                    // 0x248
    int raceId;                                  // 0x24c
    unsigned short targetFlag : 1;               // 0x250
    unsigned short actionFlag : 1;               // 0x250
    unsigned short drainFlag : 1;                // 0x250
    unsigned short moveFlag : 2;                 // 0x250
    unsigned short madFlag : 1;                  // 0x250
    unsigned short virusFlag : 1;                // 0x250
    unsigned short optFlag0 : 1;                 // 0x250
    unsigned short optFlag1 : 1;                 // 0x250
    short eneType;                               // 0x252
    short eneRand;                               // 0x254
    short eneSmoke;                              // 0x256
    short enePart;                               // 0x258
    short actNum;                                // 0x25a
    short actCnt;                                // 0x25c
    short atkNum;                                // 0x25e
    short atkCnt;                                // 0x260
    short atkDellay;                             // 0x262
    short drainCnt;                              // 0x264
    short damageCnt;                             // 0x266
    ccChar *targetPtr;                           // 0x268
    float targetDirc;                            // 0x26c
    float targetDist;                            // 0x270
    float crisisRate;                            // 0x274
    float baseDirc;                              // 0x278
    float baseDist;                              // 0x27c
    float bpos[4];                               // 0x280
    float mdirc[4];                              // 0x290
    float maxSpd;                                // 0x2a0
    float radCnt;                                // 0x2a4
    int hitCnt;                                  // 0x2a8
    float hitSpd;                                // 0x2ac
    float speed;                                 // 0x2b0
    float yoffs;                                 // 0x2b4
    float zoffs;                                 // 0x2b8
    short anmNum;                                // 0x2bc
    short anmNumOld;                             // 0x2be
    unsigned short frameNum;                     // 0x2c0
    short anmFlag;                               // 0x2c2
    float lifeRate;                              // 0x2c4
    int skillId;                                 // 0x2c8
    ccSkillParam *skillParam;                    // 0x2cc
    ccChar *skillTarget;                         // 0x2d0
    int skillNum;                                // 0x2d4
    ccEnemySkill skillList[6];                   // 0x2d8
};
void ccEnemyCheckNote( ccAnmNote *note );
void ccEnemyInfluence( ccChar *p );

#endif // ENEMY_H

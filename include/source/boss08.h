// boss08.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS08_H
#define BOSS08_H

#include "source/boss.h"
#include "sdk/sce.h"

class ccAnm;
class ccBoss08Seed;
class ccBoss08;
class ccParticleGenerator;
class ccIBossEff;
class ccTscb;

class ccBoss08Seed : public ccBoss
{   // size 0x293d0
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss08Seed();
    virtual void Main();
    virtual void Affect();
    virtual void OnExit();
    virtual void Order( int order );
    virtual void Think();
    ccBoss08Seed();
    void OnThinkDead();
    void OnThinkFire();
    void OnThinkCountDown();
    void OnThinkFly();
    void _SetShotMove( float *r, float v, int rnd ); // invented: inline, boss08.cpp
    int _CountBlink(); // invented: inline, boss08.cpp
    int _IsReserveForbidMenu( int n ); // invented: inline, boss08.cpp

    ccParticleGenerator *m_gpCharge;             // 0x29350
    ENTRYAFTERIMAGE_T m_eai __attribute__( ( aligned( 16 ) ) ); // 0x29360
    ccIBossEff *m_effFlush;                      // 0x293b0
    int m_expCount;                              // 0x293b4
    int m_blinkTime;                             // 0x293b8
    unsigned short m_rotSpeed[4];                // 0x293bc
    int m_rangeOutFlag;                          // 0x293c4
    int m_explodeFlag;                           // 0x293c8
};

struct ccJumpData
{   // size 0x40
    sceVu0FVECTOR sp;                            // 0x00
    sceVu0FVECTOR ep;                            // 0x10
    sceVu0FVECTOR cp;                            // 0x20
    float time;                                  // 0x30
};

class ccBoss08 : public ccBoss
{   // size 0x1732c0
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss08();
    virtual void Main();
    virtual void Affect();
    virtual int ExecPatternIndex( int *_patTbl, int _index );
    virtual void ChangeNextPattern();
    virtual void Think();
    virtual void Slave();
    // a plain callback: no this
    static void WaveFuncCB( ccAnm *anm, float *pos );
    void OnThinkPollen();
    void _CopyPos( ccChar *ch ); // invented: inline, boss08.cpp
    void _CopyDirc( ccChar *ch ); // invented: inline, boss08.cpp
    void _SetEntrySeedNum( int num ); // invented: inline, boss08.cpp
    void _ShotSeed( int num ); // invented: inline, boss08.cpp
    void _EntrySeedTargets(); // invented: inline, boss08.cpp
    void _EraseSeedTargets(); // invented: inline, boss08.cpp
    void _SetJump( float d ); // invented: inline, boss08.cpp
    void _ChangeVibeType( int n );
    void SendMessage( ccBoss08Seed *seedPtr, int msg );
    void _InitPress();
    void OnThinkMagic();
    void OnThinkBodyPress();
    ccBoss08();
    void OnThinkEscape();
    void SetPatternMode( int mode );
    void OnMagicCamera( float *vp, float *d, float *offset, int id );
    void OnThinkNeutral();
    void OnThinkWave();
    void OnThinkFlash();
    void OnThinkSeed();
    void OnThinkDie();
    void OnThinkDmg();
    void _BeginBlink( int time, unsigned int color );
    static ccBoss08 *cmn_thisPtr;

    ccBoss08Seed m_seedTbl[8];                   // 0x29350
    ccIBossEff *m_effFlash;                      // 0x1731d0
    ccIBossEff *m_bossEff;                       // 0x1731d4
    int m_stageEff;                              // 0x1731d8
    float m_scale;                               // 0x1731dc
    int m_vibeType;                              // 0x1731e0
    int m_dmgCount;                              // 0x1731e4
    int m_vibeChanged;                           // 0x1731e8
    sceVu0FVECTOR m_vibeOffset;                  // 0x1731f0
    int m_preFlash;                              // 0x173200
    unsigned int m_blendColor;                   // 0x173204
    float m_blinkTime;                           // 0x173208
    float m_baseBlend;                           // 0x17320c
    float m_blendSpd;                            // 0x173210
    float m_blend;                               // 0x173214
    int m_blinkStatus;                           // 0x173218
    float m_blinkInterval;                       // 0x17321c
    int m_blinkCount;                            // 0x173220
    sceVu0FVECTOR m_prevPressPos;                // 0x173230
    float m_returnPos[4];                        // 0x173240
    int m_returnFlag;                            // 0x173250
    int m_returnIgnore;                          // 0x173254
    float m_splineTime;                          // 0x173258
    ccJumpData m_jumpData;                       // 0x173260
    int m_actPattern;                            // 0x1732a0
    int m_patCount;                              // 0x1732a4
    int m_patMode;                               // 0x1732a8
    int m_deadFlag;                              // 0x1732ac
    int m_pauseCntDownFlag;                      // 0x1732b0
    int m_entrySeedNum;                          // 0x1732b4
};
void ccThBoss08( ccTscb *tscb );

#endif // BOSS08_H

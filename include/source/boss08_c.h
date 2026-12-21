// boss08_c.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS08_C_H
#define BOSS08_C_H

#include "source/boss.h"
#include "sdk/sce.h"

class ccIBossEff;
class ccChar;
class ccBoss08_c;
class ccAnm;
class ccDummyPosChunk;
class ccParticleGenerator;
class ccTscb;

class ccBoss08KillerEye : public ccBoss
{   // size 0x293c0
public:
    virtual ~ccBoss08KillerEye();
    virtual void Main();
    virtual void Affect();
    virtual int ExecPatternIndex( int *_patTbl, int _index );
    virtual void ChangeNextPattern();
    virtual void Think();
    void OnThinkDead();
    ccBoss08KillerEye();
    void OnThinkNeutral();
    void Attack();
    void OnThinkGenerate();
    void OnThinkBodyPress();
    void Generate();
    // invented names: take a character's position and direction (retail inlines them)
    void _CopyPos( ccChar *ch ) { sceVu0CopyVector( pos, ch->pos ); }
    void _CopyDirc( ccChar *ch ) { sceVu0CopyVector( dirc, ch->dirc ); }
    void _SetShotMove( float *r, float v, int rnd ); // invented: inline, boss08_c.cpp
    void _SetActTbl(); // invented: inline, boss08_c.cpp

    int m_pauseFlag;                             // 0x29350
    ccIBossEff *m_bossEff;                       // 0x29354
    ENTRYAFTERIMAGE_T m_eai __attribute__( ( aligned( 16 ) ) ); // 0x29360
    unsigned short m_rotSpeed[4];                // 0x293b0
};

class ccBoss08Eye : public ccBoss
{   // size 0x293a0
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss08Eye();
    virtual void Main();
    virtual void Move();
    virtual void Order( int cmd );
    virtual void Think();
    void OnThinkTeraLaser();
    void OnThinkLaser();
    void CalcMasterCoord();
    void OnThinkNeutral();
    ccBoss08Eye();

    float m_posB[4];                             // 0x29350
    float m_posBP[4];                            // 0x29360
    float m_moveVectorB[4];                      // 0x29370
    float m_rotDirc[4];                          // 0x29380
    float m_moveDircB;                           // 0x29390
    float m_moveSpdB;                            // 0x29394
    float m_colorBlend;                          // 0x29398
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccBoss08_c : public ccBoss
{   // size 0xa4f30
public:
    // invented name: OnThinkSlaveAttack reads the mode through it
    int GetSlvAtkMode() { return m_slvAtkMode; }
    virtual void PreDrawAnm();
    virtual int IsValidArea( float *p );
    virtual ~ccBoss08_c();
    virtual void Main();
    virtual void Affect();
    virtual void ChangeAction( short n, short forbid, int af );
    virtual int ExecPatternIndex( int *_patTbl, int _index );
    virtual void OnExit();
    virtual void Think();
    virtual void Slave();
    void OnThinkSlaveAttack();
    void OnThinkTeraLaser();
    void OnThinkWander();
    void SetPatternMode( int m );
    void OnThinkWave();
    void CalcTeraLaserPos();
    void OnThinkDataDrain();
    void OnPauseSlave();
    void OnThinkEntryEye();
    void SetupRefrectLaserPos();
    void OnThinkLaser();
    // a plain callback: no this
    static int TeraLaserDamageCB( float *p );
    void ResetRefrectLaserPos();
    void CalcLaserTurningPoints( ccChar * *chTbl, int *ptNum );
    void OffPauseSlave();
    void OnThinkNeutral();
    void OnMagicCamera( float *vp, float *d, float *offset, int id );
    void OnThinkDmg();
    void SetupSlave();
    void EntryKiller( int  );
    // invented names: take a character's position and direction (retail inlines them)
    void _CopyPos( ccChar *ch ) { sceVu0CopyVector( pos, ch->pos ); }
    void _CopyDirc( ccChar *ch ) { sceVu0CopyVector( dirc, ch->dirc ); }
    // invented name: which slave the next slave attack uses (retail finishes the index step before the store)
    void _SetAttackSlave( int n ) { m_attackSlave = n; }
    void _CalcCamPos( float *cp, float *base, float d, float x, float z ); // invented: inline, boss08_c.cpp
    void _EraseEyeTargets(); // invented: inline, boss08_c.cpp
    void _EntryEyeTargets(); // invented: inline, boss08_c.cpp
    void _SetKillerTransparency( float t ); // invented: inline, boss08_c.cpp
    ccBoss08_c();
    static ccBoss08_c *cmn_thisPtr;

    ccAnm *anmw;                                 // 0x29350
    ccDummyPosChunk *dmyEye;                     // 0x29354
    ccIBossEff * m_effLaser[16];                 // 0x29358
    ccParticleGenerator *m_genEnergy;            // 0x29398
    ccBoss08KillerEye m_killerEyeTbl[3];         // 0x293a0
    int m_stageEff;                              // 0xa4ee0
    int m_patMode;                               // 0xa4ee4
    ccIBossEff *m_bossEff;                       // 0xa4ee8
    sceVu0FVECTOR m_camSpeed;                    // 0xa4ef0
    float m_eyeCenterOffset[4];                  // 0xa4f00
    float m_oldPos[4];                           // 0xa4f10
    int m_pauseSlaveFlag;                        // 0xa4f20
    int m_attackIndex;                           // 0xa4f24
    int m_attackSlave;                           // 0xa4f28
    int m_slvAtkMode;                            // 0xa4f2c
};
void ccThBoss08c_Main( ccTscb *tscb );
void _RefrectLaserCB( ccChar *ch );

#endif // BOSS08_C_H

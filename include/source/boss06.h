// boss06.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS06_H
#define BOSS06_H

#include "source/boss.h"
#include "source/gamectrl.h"
#include "sdk/sce.h"

class ccAnm;
class ccIBossEff;
class ccEffect;
class ccOmniLight;
class ccTscb;

class ccBoss06 : public ccBoss
{   // size 0x293d0
public:
    virtual ~ccBoss06();
    virtual void Main();
    virtual void Affect();
    virtual void ChangeAction( short n, short forbid, int af );
    virtual int ExecPatternIndex( int *_patTbl, int _index );
    virtual void Action();
    virtual void Think();
    ccBoss06();
    // invented name: the action animation table as an lvalue (in the
    // constructor retail loads this before the table's address, as through an
    // accessor that returns a reference; a plain assignment loads them in the
    // other order)
    char **&ActAnmTbl() { return actAnmTbl; }
    void OnThinkEscape();
    void SetPatternMode( int m );
    void OnThinkNeutral();
    void OnThinkDead();
    void OnThinkDrain();
    void OnThinkEpitaph();
    void OnThinkWave();
    void OnThinkEpitaphWave();
    void OnThinkLightBall();
    void OnThinkDamage();
    void OnThinkDataDrainAtk();
    void OnThinkEyeLaser();
    void OnThinkCharm();
    void OnThinkChase();
    void OnThinkBackDash();
    void OnThinkTransfer();
    void OnThinkSkill();
    void OnThinkMagic();
    // invented name: the hit mark for a blow from ch (retail loads ch before
    // this)
    void _DispHitMark( ccChar *ch ) { ccHitMarkDisp( this, ch ); }
    // invented name: flies the number of a blow's damage up from the boss
    void _DispDamage( int num )
    {
        ccEntryFlyFontNew( 2, num, pos, this, 1.0f, 1.0f );
    }
    // invented names: take a character's position and direction
    void _CopyPos( ccChar *ch ) { sceVu0CopyVector( pos, ch->pos ); }
    void _CopyDirc( ccChar *ch ) { sceVu0CopyVector( dirc, ch->dirc ); }

    ccAnm *anmw;                                 // 0x29350
    ccAnm *anmBallCharge;                        // 0x29354
    ccAnm *anmBall;                              // 0x29358
    ccIBossEff *m_effLaser;                      // 0x2935c
    ccIBossEff *m_effMagic;                      // 0x29360
    ccIBossEff *m_effDead;                       // 0x29364
    int m_prevActNum;                            // 0x29368
    int m_skillID;                               // 0x2936c
    ccEffect *m_effStart;                        // 0x29370
    int m_patMode;                               // 0x29374
    ccOmniLight *m_light;                        // 0x29378
    float m_lightRot;                            // 0x2937c
    int m_stageEff;                              // 0x29380
    sceVu0FVECTOR m_ballPos;                     // 0x29390
    int m_bLaserEnd;                             // 0x293a0
    sceVu0FVECTOR m_transferPos;                 // 0x293b0
    float m_ballSpeed;                           // 0x293c0
    void (*m_orgBlurParamFunc)(float *, float *, unsigned int *); // 0x293c4
};
void ccThBoss06( ccTscb *tscb );

#endif // BOSS06_H

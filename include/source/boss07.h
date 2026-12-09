// boss07.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS07_H
#define BOSS07_H

#include "source/boss.h"

class ccChar;
class ccBoss07;
class ccAnm;
class ccIBossEff;
class ccEffect;
class ccTscb;

class ccBoss07 : public ccBoss
{   // size 0x293b0
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss07();
    virtual void Main();
    virtual void Affect();
    virtual int ExecPatternIndex( int *_patTbl, int _index );
    virtual void Think();
    void OnThinkPhantom();
    void OnThinkEpitaphWave();
    ccBoss07();
    void OnThinkReturn();
    void OnThinkPoison();
    void OnThinkEscape();
    void SetPatternMode( int m );
    void OnThinkNeutral();
    void OnThinkDead();
    void OnMagicCamera( float *vp, float *d, float *offset, int id );
    void SetDefMode( int d );
    void OnThinkDrain();
    void OnThinkEpitaph();
    void OnThinkWave();
    void OnThinkTransfer();
    void OnThinkSkill();
    void OnThinkMagic();
    void OnThinkSpikeShot();
    void OnThinkSacrifice();
    void OnThinkDataDrainAtk();
    void _CopyPos( ccChar *ch ); // invented: inline, boss07.cpp
    void _CopyDirc( ccChar *ch ); // invented: inline, boss07.cpp
    void _SpikeShotHit( ccChar *ch, float *pos, int index ); // invented: inline, boss07.cpp
    static void _SpikeShotCB( ccChar *ch, float *pos, int index ); // a plain callback: no this
    void OnThinkWander();
    void OnThinkChase();
    void OnThinkDashCenter();
    static ccBoss07 *cmn_thisPtr;

    ccAnm *anmw;                                 // 0x29350
    ccIBossEff *m_effAura;                       // 0x29354
    ccIBossEff *m_effSpike;                      // 0x29358
    ccIBossEff *m_effPoison;                     // 0x2935c
    ccIBossEff *m_effDead;                       // 0x29360
    ccIBossEff *m_effPhantom;                    // 0x29364
    ccEffect *m_effStart;                        // 0x29368
    int m_skillID;                               // 0x2936c
    int m_stageEff;                              // 0x29370
    ccChar *m_revengeChar;                       // 0x29374
    int m_modeID;                                // 0x29378
    int m_modeCount;                             // 0x2937c
    int m_reserveRevenge;                        // 0x29380
    int m_reserveChangeMode;                     // 0x29384
    int m_revengeTime;                           // 0x29388
    int m_afterRevengeOff;                       // 0x2938c
    int m_bPlayTearStream;                       // 0x29390
    int m_patternMode;                           // 0x29394
    int m_defMode;                               // 0x29398
    float m_blendRate;                           // 0x2939c
    unsigned int m_blendColor;                   // 0x293a0
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
void ccThBoss07( ccTscb *tscb );

#endif // BOSS07_H

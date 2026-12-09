// boss01.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS01_H
#define BOSS01_H

#include "source/boss.h"
#include "source/effect2.h"
#include "sdk/sce.h"

class ccClump;
class ccAnm;
class ccLattice;
class ccDummyPosChunk;
class ccObj;
class ccEffect;
class ccIBossEff;
class ccLayer;
class ccBufferReverce;
class ccTscb;

struct RANDDRIVEINFO
{   // size 0x40
    sceVu0FVECTOR tpos;                          // 0x00
    sceVu0FVECTOR tposP;                         // 0x10
    int proccessCnt;                             // 0x20
    float nextDirc;                              // 0x24
    int maxActCnt;                               // 0x28
    int afterImgCnt;                             // 0x2c
    float speed;                                 // 0x30
};

class ccBoss01 : public ccBoss
{   // size 0x296b0
public:
    virtual void PreDrawAnm();
    virtual int IsValidArea( float *_posP );
    virtual ~ccBoss01();
    virtual void Main();
    virtual void Affect();
    virtual int ExecPatternIndex( int *patTbl, int _index );
    virtual void Action();
    virtual void Think();
    void OnThinkEpitaphNeutral();
    void OnThinkRandDrive();
    void OnMagicAtk();
    void OnThinkWander();
    void OnWaveAtk();
    void OnThinkChase();
    void DrawCross();
    void OnThinkEpitaphWave();
    void OnThinkDash();
    void OnDataDrainAtk();
    void OnThinkDamage();
    void OnCrossAtk();
    ccBoss01();
    void OnThinkReturn();
    void OnThinkEscape();
    void OnThinkNeutral();
    void SetPatternMode( int m ); // invented: inline, boss01.cpp
    void _CopyPos( ccChar *ch ); // invented: inline, boss01.cpp
    void _CopyDirc( ccChar *ch ); // invented: inline, boss01.cpp

    ccClump *m_clumpx;                           // 0x29350
    ccClump *m_clumpw;                           // 0x29354
    ccAnm *m_anmw;                               // 0x29358
    ccLattice *m_lattice;                        // 0x2935c
    ccDummyPosChunk *m_dmyW0;                    // 0x29360
    ccDummyPosChunk *m_dmyW1;                    // 0x29364
    ccObj *m_objDmyParent;                       // 0x29368
    ccEffect *m_effAfterDD;                      // 0x2936c
    ccIBossEff *m_effForce;                      // 0x29370
    ccIBossEff *m_effIceBreak;                   // 0x29374
    ccIBossEff *m_effDead;                       // 0x29378
    ccAnimateObject m_animate __attribute__( ( aligned( 8 ) ) ); // 0x29380
    ccAnimateObject m_animateDead;               // 0x294b0
    ccLayer *m_revLayer;                         // 0x295e0
    ccBufferReverce *m_br;                       // 0x295e4
    ENTRYAFTERIMAGE_T m_eai __attribute__( ( aligned( 16 ) ) ); // 0x295f0
    int m_stageEffId;                            // 0x29640
    int m_patMode;                               // 0x29644
    sceVu0FVECTOR m_actDirc;                     // 0x29650
    float m_actPos[4];                           // 0x29660
    RANDDRIVEINFO m_rdInfo;                      // 0x29670
};
void ccThBoss01( ccTscb *tscb );

#endif // BOSS01_H

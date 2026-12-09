// boss04.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS04_H
#define BOSS04_H

#include "source/boss.h"
#include "system/libccs2.h"
#include "sdk/sce.h"

class ccChar;
class ccClump;
class ccLayer;
class ccAnm;
class ccIBossEff;
class ccBufferReverce;
class ccEffect;
class ccTscb;

struct PRED_TEXT
{   // size 0x140
    ccLayer *layer;                              // 0x00
    ccAnm anmText __attribute__( ( aligned( 16 ) ) ); // 0x10
    float pos[4];                                // 0x120
    float dirc[4];                               // 0x130

    // retail expands these wherever one is made or destroyed
    PRED_TEXT();
    ~PRED_TEXT();
};

struct PREDICTION_T
{   // size 0x40
    sceVu0FVECTOR camPos;                        // 0x00
    sceVu0FVECTOR camView;                       // 0x10
    char quakeSW;                                // 0x20
    float quakeOffset;                           // 0x24
    float transparency;                          // 0x28
    int actCount;                                // 0x2c
    ccLayer *revLayer;                           // 0x30

    // invented name: retail expands it in the constructor and again in
    // ccBoss04's constructor body
    void Clear()
    {
        ccVu0ClearVector( camPos );
        ccVu0ClearVector( camView );
        quakeSW = 0;
        quakeOffset = 0;
        transparency = 1.0f;
        actCount = 0;
        revLayer = 0;
    }
    PREDICTION_T() { Clear(); }
};

class ccBoss04 : public ccBoss
{   // size 0x29580
public:
    virtual ~ccBoss04();
    virtual void Affect();
    virtual int ExecPatternIndex( int *patTbl, int index );
    virtual void Think();
    int OnGroundQuake();
    void OnThinkWander();
    void OnThinkChase();
    void OnThinkPrediction();
    void OnThinkDashCenter();
    void OnThinkBackDash();
    void OnThinkTransfer();
    void OnMagicCamera( float *vp, float *d, float *offset, short cameraID );
    void OnThinkSkill();
    int OnMeteoSworm();
    void OnThinkMagic();
    void OnThinkDrainAtk();
    void OnThinkExecPrediction();
    ccBoss04();
    int OnIceBreak();
    void OnThinkEscape();
    int OnThunderStorm();
    void OnThinkJump();
    void OnThinkNeutral();
    void OnThinkDead();
    void OffMagicCamera( int resetMode );
    void OnThinkDrain();
    void OnThinkEpitaph();
    void OnThinkWave();
    void OnThinkEpitaphWave();
    void OnMagicCamera( ccChar *tp );
    void OnThinkDmg();
    void SetPatternMode( int m ); // invented: inline, boss04.cpp
    void _CopyPos( ccChar *ch ); // invented: inline, boss04.cpp
    void _CopyDirc( ccChar *ch ); // invented: inline, boss04.cpp

    ccClump *clumpx;                             // 0x29350
    ccClump *clumpw;                             // 0x29354
    PRED_TEXT m_predTxt;                         // 0x29360
    ccAnm *anmw;                                 // 0x294a0
    ccIBossEff *m_effMagic;                      // 0x294a4
    ccIBossEff *m_effDead;                       // 0x294a8
    ccBufferReverce *m_br;                       // 0x294ac
    ENTRYAFTERIMAGE_T m_eai;                     // 0x294b0
    ccEffect *m_effStart;                        // 0x29500
    int actSubProccess;                          // 0x29504
    int actSubCount;                             // 0x29508
    int m_stageEffId;                            // 0x2950c
    int m_predId;                                // 0x29510
    int m_reservePred;                           // 0x29514
    float m_rotZ;                                // 0x29518
    float m_transparency;                        // 0x2951c
    int m_skillID;                               // 0x29520
    PREDICTION_T m_predInfo;                     // 0x29530
    int m_patMode;                               // 0x29570
};
void ccThBoss04( ccTscb *tscb );

#endif // BOSS04_H

// boss05.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS05_H
#define BOSS05_H

#include "source/boss.h"
#include "sdk/sce.h"
#include "source/boss02.h"

class ccBoss05Brother;
class ccClump;
class ccAnm;
class ccIBossEff;
class ccEffect;
class ccBoss05;
class ccTscb;

class ccBoss05 : public ccBoss
{   // size 0x29410
public:
    virtual void PreDrawAnm();
    virtual int IsValidArea( float *_posP );
    virtual ~ccBoss05();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void ChangeAction( short act, short forbid, int af );
    virtual int ExecPatternIndex( int *patTbl, int index );
    virtual void Think();
    virtual void Slave();
    void CalcRealEx( int flag );
    int EntrySlave( int sn, int on );
    void OnThinkSkill();
    void OnThinkMagic();
    void OnThinkDataDrainAtk();
    void TransPosB2W( float *o, float *i );
    void OnThinkWander();
    void OnThinkChase();
    void OnThinkDashCenter();
    void OnThinkEpitaphWave();
    void OnThinkTalk();
    void SendMessage( ccBoss05Brother *br, int msg );
    void OnThinkTornade();
    void OnThinkDmg();
    ccBoss05();
    void OnThinkEscape();
    void OnThinkKerse();
    void SetPatternMode( int m );
    void OnThinkNeutral();
    void OnThinkDead();
    void OnThinkDrain();
    void OnThinkEpitaph();
    void OnThinkWave();

    ccBoss05Brother *m_brotherP;                 // 0x29350
    ccBoss05Brother *m_brotherM;                 // 0x29354
    ccClump *clumpx;                             // 0x29358
    ccClump *clumpw;                             // 0x2935c
    ccAnm *anmw;                                 // 0x29360
    ccIBossEff *m_effDead;                       // 0x29364
    ccEffect *m_effStart;                        // 0x29368
    int m_skillID;                               // 0x2936c
    float m_bwMatrix[4][4];                      // 0x29370
    ccIBossEff *m_effAdrs;                       // 0x293b0
    int m_stageEff;                              // 0x293b4
    int m_slaveHold;                             // 0x293b8
    sceVu0FVECTOR m_prevPos;                     // 0x293c0
    float m_transparency;                        // 0x293d0
    sceVu0FVECTOR m_talkPos;                     // 0x293e0
    float m_talkDirc[4];                         // 0x293f0
    int m_actSubCount;                           // 0x29400
    int m_actSubProccess;                        // 0x29404
    int m_patMode;                               // 0x29408
};

class ccBoss05Brother : public ccBoss
{   // size 0x294e0
public:
    // invented name: inline accessor (ccBoss05::SendMessage loads the brother before the flag offset)
    int GetMsgFlag( int msg ) { return m_sendMsgFlag[msg]; }
    virtual ~ccBoss05Brother();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void OnExit();
    virtual void Order( int on );
    virtual void Think();
    ccBoss05Brother();
    void OnThinkNeutral();
    void OnThinkEpitaph();
    void OnThinkWave();
    void OnThinkTornade();
    void OnThinkDead();
    void Init( ccBoss05 *_master, float *offset, int id );
    void OnThinkEpitaphWave();
    // invented name: the direction it faces, copied out (retail computes the
    // destination before the member's address)
    void CopyDircB( float *d ) { sceVu0CopyVector( d, m_dircB ); }
    // invented name: the rotation angle by reference (OnThinkTornade loads it
    // as the last argument, after the matrices, which a plain member read doesn't)
    float &GetRad() { return m_fRad; }

    ccBoss05 *m_parent;                          // 0x29350
    ccIBossEff *m_effDead;                       // 0x29354
    ccBossParamData m_originalParam;             // 0x29358
    float m_moveSpdB;                            // 0x293c0
    sceVu0FVECTOR m_moveVectorB;                 // 0x293d0
    float m_moveDircB;                           // 0x293e0
    sceVu0FVECTOR m_dircB;                       // 0x293f0
    float m_posB[4];                             // 0x29400
    float m_invOffset[4];                        // 0x29410
    float m_tornadeStartPos[4];                  // 0x29420
    float m_prevPosB[4];                         // 0x29430
    int m_bTornadeGenFlag;                       // 0x29440
    int m_sendMsgFlag[8];                        // 0x29444
    float m_fRadAccel;                           // 0x29464
    float m_fRadSpd;                             // 0x29468
    float m_fRad;                                // 0x2946c
    float m_fRadius;                             // 0x29470
    ccAnm *anmw;                                 // 0x29474
    ENTRYAFTERIMAGE_T m_ai __attribute__( ( aligned( 16 ) ) ); // 0x29480
    int m_bWaveEnd;                              // 0x294d0
    int m_bTransInvOffset;                       // 0x294d4
};
void ccThBoss05( ccTscb *tscb );

#endif // BOSS05_H

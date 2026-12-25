// kyviaCore.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef KYVIACORE_H
#define KYVIACORE_H

#include "source/boss.h"
#include "source/particle.h"
#include "sdk/sce.h"

class ccClump;
class ccAnm;
class ccParticleGenerator;
class ccBossCam;

class kyviaCore : public ccBoss
{   // size 0x295a0
public:
    virtual ~kyviaCore();
    virtual void Main();
    virtual void Affect();
    virtual void Action();
    virtual void Think();
    virtual void Slave();
    void StepAllGomoraList();
    void InitData();
    void ActionEnd();
    void ResetData();
    void FadeOutGomora();
    void CharHoldON( float *Vec, int RangeX, int RangeY );
    void StartGomora();
    void ActionStart();
    unsigned char GetGomoraState( int CheckCase );
    void JudgmentDmgAnm();
    int GetActNum();
    int KillGomora();
    void SetSpPoint();
    void StepGomoraList();
    void EntryGomora();
    void SetCoreBaseParam( int kLv, int attribute );
    void KyviaExModeOn();
    void SetCoreState( int ste );
    void FadeCore();
    void CheckCountGomoraEX();
    void FadeInGomora();
    void CheckCountGomora();
    void SetEnterPos( float *Setpos );
    int CheckGomoraSkillAct( int ID );
    void SwitchActionPattern();
    void CheckCountAtkTimeEX();
    void ActionDecision();
    void CheckCountAtkTime();
    void MoveSpline( float *point1, float *point2, float *point3, float *point4 );
    unsigned char FadeCheck();
    void CoreVoice( int Mode );
    int EntrySlave( int sn, int on );
    int AtkGomora();
    void ChangeAttribute();
    void EndFadeEX();
    void ActionStart_K();
    kyviaCore();
    void CoreInit( short kLv );
    // invented name: hands the core the camera its boss uses (kyviaCore, kyviaGomora: the same member and call)
    void SetBossCam( ccBossCam *c ) { DammyBossCam = c; }
    void StartInit();
    void ThinkESCAPE();

    ccClump *clumpx;                             // 0x29350
    ccClump *clumpw;                             // 0x29354
    ccAnm *anmw;                                 // 0x29358
    int Myattribute;                             // 0x2935c
    ccParticleGenerator *Aura;                   // 0x29360
    ccParticleGenerator *Aura2;                  // 0x29364
    ccParticleForceField ff __attribute__( ( aligned( 16 ) ) ); // 0x29370
    int NO;                                      // 0x293a0
    int MoveFlg;                                 // 0x293a4
    int endFlg;                                  // 0x293a8
    int CoreState;                               // 0x293ac
    int tempState;                               // 0x293b0
    int AtkMeter;                                // 0x293b4
    unsigned char DeadFlg;                       // 0x293b8
    int DeadCount;                               // 0x293bc
    unsigned char ThinkLock;                     // 0x293c0
    short kAtkFlg;                               // 0x293c2
    short kDmgFlg;                               // 0x293c4
    int AtkThink;                                // 0x293c8
    short KyviaLV;                               // 0x293cc
    short KyviaStep;                             // 0x293ce
    short ConeVoiceCou;                          // 0x293d0
    int KyviaExFlg;                              // 0x293d4
    ccBossCam *DammyBossCam;                     // 0x293d8
    int NowGomoraNum;                            // 0x293dc
    int GomoraCount;                             // 0x293e0
    int GcuntRimit;                              // 0x293e4
    int GsCount;                                 // 0x293e8
    int GsRimit;                                 // 0x293ec
    unsigned char GomoraFlg[5];                  // 0x293f0
    short Gomorahold;                            // 0x293f6
    int GomoraMeter;                             // 0x293f8
    int GomoraLock;                              // 0x293fc
    short GomoraMode;                            // 0x29400
    sceVu0FVECTOR GomoraKpos;                    // 0x29410
    float time;                                  // 0x29420
    float timeCount;                             // 0x29424
    float timeFlg;                               // 0x29428
    float TempTime;                              // 0x2942c
    int timeMode;                                // 0x29430
    int TempTimeMode;                            // 0x29434
    sceVu0FVECTOR SpVec1;                        // 0x29440
    float SpVec2[4];                             // 0x29450
    float SpVec3[4];                             // 0x29460
    float SpVec4[4];                             // 0x29470
    float DeadPos[4];                            // 0x29480
    float DeadRot[4];                            // 0x29490
    float OffSet[4];                             // 0x294a0
    float Mat[4][4];                             // 0x294b0
    ENTRYAFTERIMAGE_T t;                         // 0x294f0
    unsigned char StFlg;                         // 0x29540
    float Alpha;                                 // 0x29544
    sceVu0FVECTOR DiscPos;                       // 0x29550
    float fVec[4];                               // 0x29560
    short EscapeCou;                             // 0x29570
    int DmgCount;                                // 0x29574
    int DmgWait;                                 // 0x29578
    int NowDmgtime;                              // 0x2957c
    int Dmgtime;                                 // 0x29580
    int ThinkProccess;                           // 0x29584
    unsigned char ImgFlg;                        // 0x29588
    int AFcou;                                   // 0x2958c
    int AFtiming;                                // 0x29590
    unsigned char FadeFlg;                       // 0x29594
    int db_Flg;                                  // 0x29598
    int MovePattern;                             // 0x2959c

    // invented name: retail has no out-of-line copy; SwitchDeadCheck (kyvia01-04)
    // expands it, loading the object before the value
    void SetAtkFlg( short f ) { kAtkFlg = f; }
    // invented name: CheckDmgSmokeEff (kyvia01-04) expands it
    short GetHP() { return HP; }
};

#endif // KYVIACORE_H

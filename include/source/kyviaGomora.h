// kyviaGomora.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef KYVIAGOMORA_H
#define KYVIAGOMORA_H

#include "source/boss.h"
#include "sdk/sce.h"

class ccChar;
class ccClump;
class ccAnm;
class ccParticleGenerator;
class ccBossCam;
struct ccCharBaseParam;

class kyviaGomora : public ccBoss
{   // size 0x295f0
public:
    virtual ~kyviaGomora();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void Action();
    virtual void Think();
    // invented name: starts the slave Gomora (retail inlines it in kyviaCore::StartGomora)
    void StartOne() { timeFlg = 1; state = 1; }
    void FadeGomora();
    int StartInit();
    void KyviaExModeOn_G();
    void NextGList();
    void ResetData();
    void MoveSpline( float *point1, float *point2, float *point3, float *point4, float SetT );
    void GomoraInit( int kLv );
    void ActionEnd();
    int GetRndSkill( int atb );
    int DepartureMove();
    void CheckCountAtkTime();
    void SetDiscPos( float *POS );
    void SwitchActionPattern();
    void SetSpPoint();
    void TargetSetting();
    ccChar *RndTarget();
    void TimeAuraCount();
    void ActionDecision();
    kyviaGomora();
    void MoveGomora();
    void ListStepUp( int num );
    int GetAttribute();
    void SetAtkPoint();
    void InitData();
    void SetGomoraState( int sta );
    void SetMasterPos( float (*POS)[4] );
    // invented name: hands the core the camera its boss uses (kyviaCore, kyviaGomora: the same member and call)
    void SetBossCam( ccBossCam *c ) { DammyBossCam = c; }

    ccClump *clumpx;                             // 0x29350
    ccClump *clumpw;                             // 0x29354
    ccAnm *anmw;                                 // 0x29358
    int NO;                                      // 0x2935c
    int MoveFlg;                                 // 0x29360
    int endFlg;                                  // 0x29364
    unsigned char LifeFlg;                       // 0x29368
    unsigned char EnyFlg;                        // 0x29369
    int Enyint;                                  // 0x2936c
    float Enyfloat;                              // 0x29370
    ENTRYAFTERIMAGE_T t __attribute__( ( aligned( 16 ) ) ); // 0x29380
    int AtkFlg;                                  // 0x293d0
    int TmpAtkFlg;                               // 0x293d4
    int MyAttribute;                             // 0x293d8
    int AuraLv;                                  // 0x293dc
    ccParticleGenerator *MyAuraGp;               // 0x293e0
    sceVu0FVECTOR AuraPos;                       // 0x293f0
    ccBossCam *DammyBossCam;                     // 0x29400
    int ripusNUM;                                // 0x29404
    int AFcou;                                   // 0x29408
    int AFtiming;                                // 0x2940c
    int AtkWait;                                 // 0x29410
    int AtkTime;                                 // 0x29414
    unsigned char AtkTmpFLg;                     // 0x29418
    sceVu0FVECTOR AtkTarPos;                     // 0x29420
    ccCharBaseParam *AtkTarBase;                 // 0x29430
    int DpCou;                                   // 0x29434
    int StopMoveCount;                           // 0x29438
    float time;                                  // 0x2943c
    float timeCount;                             // 0x29440
    int timeMode;                                // 0x29444
    int timeFlg;                                 // 0x29448
    int stopCount;                               // 0x2944c
    unsigned char FadeFlg;                       // 0x29450
    short NowListNum;                            // 0x29452
    short * *MasterList;                         // 0x29454
    short *GomoraList;                           // 0x29458
    short KyviaLV;                               // 0x2945c
    short KyviaStep;                             // 0x2945e
    float SpVec1[4];                             // 0x29460
    float SpVec2[4];                             // 0x29470
    float SpVec3[4];                             // 0x29480
    float SpVec4[4];                             // 0x29490
    float AtkVec1[4];                            // 0x294a0
    float AtkVec2[4];                            // 0x294b0
    float AtkVec3[4];                            // 0x294c0
    float AtkVec4[4];                            // 0x294d0
    float AtkVec5[4];                            // 0x294e0
    float AtkVec6[4];                            // 0x294f0
    float AtkVec7[4];                            // 0x29500
    float AtkVec8[4];                            // 0x29510
    float DpVec1[4];                             // 0x29520
    float DpVec2[4];                             // 0x29530
    float DpVec3[4];                             // 0x29540
    float DpVec4[4];                             // 0x29550
    float OffSet[4];                             // 0x29560
    float (*CorePos)[4];                         // 0x29570
    sceVu0FVECTOR DiscPos;                       // 0x29580
    float HitOffSet[4];                          // 0x29590
    float QuakeVector[4];                        // 0x295a0
    float EnterVec[4];                           // 0x295b0
    float Departure[4];                          // 0x295c0
    int MovePattern;                             // 0x295d0
    unsigned char DeadVoiceFlg;                  // 0x295d4
    float Alpha;                                 // 0x295d8
    int KyviaExFlg;                              // 0x295dc
    unsigned char StFlg;                         // 0x295e0
    int state;                                   // 0x295e4
    int tmpstate;                                // 0x295e8
};

#endif // KYVIAGOMORA_H

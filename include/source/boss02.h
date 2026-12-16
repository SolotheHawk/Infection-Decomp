// boss02.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS02_H
#define BOSS02_H

#include "source/boss.h"
#include "sdk/sce.h"
#include "system/font.h"
#include "source/sdmng.h"

class ccChar;
class ccBoss02;
class ccAnm;
class ccEffSamonRing;
struct ccSkillParam;
struct ccBossParam;
struct ccBossParamData;
class ccIBossEff;
class ccStream;
class ccClump;
class BreakMirror;
class ccBossCam;
class ccTscb;

class ccBoss02 : public ccBoss
{   // size 0x295c0
public:
    virtual ~ccBoss02();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void Action();
    virtual void Think();
    virtual void Slave();
    ccBoss02();
    void UnLockTarget();
    void ActionEnd();
    void Checkstate();
    void SwitchActionPattern( int pattern );
    int EntrySlave( int sn, int on );
    void CharALLHold();
    void DataDrainAtk();
    void LockTarget();
    void MagicSquare();
    void AllAttack();
    void SkillAttack();
    void ActionDecision();
    void ParticularCount();
    void ResetData();
    unsigned char CheckRange( float *pos );
    void EnemyAttack();
    void SetCameraEyes();
    static int MagicDamage( float *, int mode );
    ccChar *RndTarget();
    void BlazeAttack();
    void Pattern11( int dist );
    void Pattern10();
    void Pattern03( int time );
    void Pattern05( int dist );
    void Pattern08();
    void Pattern06();
    void Pattern07();
    void Pattern02();
    void Pattern01();
    void ThunderAttack();
    int GetRndSkill_INIS( int atb );
    void IceAttack();
    void DmgCheckCount();
    static ccBoss02 *THIS;
    void _CopyPos( ccChar *ch );  // invented: inline, boss02.cpp
    void _CopyDirc( ccChar *ch ); // invented: inline, boss02.cpp
    void _HoldPartyInRange( int range ); // invented: inline, boss02.cpp
    void _ThinkAct(); // invented: inline, boss02.cpp

    ccAnm *anmw;                                 // 0x29350
    sceVu0FVECTOR InitVector;                    // 0x29360
    int ActionFlg;                               // 0x29370
    unsigned char Escape;                        // 0x29374
    unsigned char EnyFlg;                        // 0x29375
    int Enyint;                                  // 0x29378
    float Enyfloat;                              // 0x2937c
    int EntryFlg;                                // 0x29380
    int EPITAPH_FLG;                             // 0x29384
    int ddFlg;                                   // 0x29388
    float Hipos;                                 // 0x2938c
    ENTRYAFTERIMAGE_T t;                         // 0x29390
    ccEffSamonRing *samon;                       // 0x293e0
    int samonID;                                 // 0x293e4
    int NowMode;                                 // 0x293e8
    int PatEndMode[3];                           // 0x293ec
    unsigned char PatEndFlg;                     // 0x293f8
    int LockTargetFlg;                           // 0x293fc
    int flg;                                     // 0x29400
    int MoveFlg;                                 // 0x29404
    int endFlg;                                  // 0x29408
    int temphi;                                  // 0x2940c
    float Rotate;                                // 0x29410
    float Dircsub;                               // 0x29414
    float SubHi;                                 // 0x29418
    float ActionStartFlg;                        // 0x2941c
    float m;                                     // 0x29420
    float PosB;                                  // 0x29424
    float PosA;                                  // 0x29428
    unsigned char PFlg;                          // 0x2942c
    float pDist;                                 // 0x29430
    float MAXRangeX;                             // 0x29434
    float MAXRangeY;                             // 0x29438
    int cou;                                     // 0x2943c
    int DMGcou;                                  // 0x29440
    int AFcou;                                   // 0x29444
    int AFtiming;                                // 0x29448
    int NO;                                      // 0x2944c
    int SubNO;                                   // 0x29450
    int MirrorPros;                              // 0x29454
    int MonsterID;                               // 0x29458
    float SubSpeed;                              // 0x2945c
    float Alpha;                                 // 0x29460
    int BackStepDist;                            // 0x29464
    unsigned char ExSpinBackFlg;                 // 0x29468
    int EscapeActCou;                            // 0x2946c
    int DmgCount;                                // 0x29470
    int DmgWait;                                 // 0x29474
    int Dmgtime;                                 // 0x29478
    ccSkillParam *SkAtk;                         // 0x2947c
    unsigned int DefaultARGB;                    // 0x29480
    unsigned int ExARGB;                         // 0x29484
    float CamDist;                               // 0x29488
    sceVu0FVECTOR ZoomVec;                       // 0x29490
    float ZoomView[4];                           // 0x294a0
    float CamPos[4];                             // 0x294b0
    float CamView[4];                            // 0x294c0
    float CamMat[4][4];                          // 0x294d0
    int SkillID;                                 // 0x29510
    sceVu0FVECTOR QuakeVector;                   // 0x29520
    float Tdirc[4];                              // 0x29530
    float Tdist[4];                              // 0x29540
    float CamRot[4];                             // 0x29550
    float RotVec[4];                             // 0x29560
    float SubVec[4];                             // 0x29570
    float Rot;                                   // 0x29580
    float SubRot;                                // 0x29584
    sceVu0FVECTOR vecCenter;                     // 0x29590
    float vecCenterP[4];                         // 0x295a0
    float (*targetPOS)[4];                       // 0x295b0
    ccBossParam *bparam;                         // 0x295b4
    ccBossParamData *bdata;                      // 0x295b8
    ccIBossEff *DeadEff;                         // 0x295bc
};

class ccBoss02Slave : public ccBoss
{   // size 0x29410
public:
    virtual ~ccBoss02Slave();
    virtual void Think();
    void EnemyBurst();
    void SetTan();
    void SetMonster( int ID );
    void SetLotate();
    void GetPosRot( float (*Getpos)[4], float (*Getrot)[4] );
    ccBoss02Slave();
    void EnemyAttackStream( int ID );
    void GetMasterTarget();
    void SetStartPosition();

    ccEffSamonRing *samon;                       // 0x29350
    int samonID;                                 // 0x29354
    float Dist;                                  // 0x29358
    float Dirc;                                  // 0x2935c
    float Transparency;                          // 0x29360
    unsigned char EnyFlg;                        // 0x29364
    sceVu0FVECTOR Pos;                           // 0x29370
    float Rot[4];                                // 0x29380
    float scale[4];                              // 0x29390
    ccStream *Effccsc;                           // 0x293a0
    ccAnm *EffAnm;                               // 0x293a4
    ccClump *EffCmp;                             // 0x293a8
    sceVu0FVECTOR spin;                          // 0x293b0
    float TargetPOS[4];                          // 0x293c0
    int StartCount;                              // 0x293d0
    int MyNo;                                    // 0x293d4
    int flg;                                     // 0x293d8
    unsigned char EndFlg;                        // 0x293dc
    BreakMirror *Mirror;                         // 0x293e0
    ccBossCam *bcamera;                          // 0x293e4
    sceVu0FVECTOR QuakeVector;                   // 0x293f0
    int QuakeTime;                               // 0x29400
};

struct ccBossParamData
{   // size 0x68
    ccCharBaseParam base;                        // 0x00
    short maxHP;                                 // 0x24
    short maxSP;                                 // 0x26
    ccCharParamElement elm;                      // 0x28
    ccBattleEffect beff;                         // 0x48
    short maxPP;                                 // 0x52
    short pDefPP;                                // 0x54
    short mDefPP;                                // 0x56
    int item[3];                                 // 0x58
    short Exdefense;                             // 0x64
};
void ccThBoss02( ccTscb *tscb );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int Pattern[150];
extern int EPITAPH_Pattern[53];
extern short Skill_VARIOUS_INIS[7];
extern short Skill_DOWNER_INIS[12];
extern ccBossParamData bossTbl[49]; // common.cpp

#endif // BOSS02_H

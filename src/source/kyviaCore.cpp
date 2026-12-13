// kyviaCore.cpp -- TODO: one-line purpose

#include "source/kyviaCore.h"
#include "source/kyviaGomora.h"

/*
================
kyviaCore::InitData
================
*/
#ifdef NON_MATCHING // 004dd110 InitData__9kyviaCoreFv
void kyviaCore::InitData()
{
    int no;                                  // a1
    // TODO
}
#endif

/*
================
kyviaCore::ResetData
================
*/
#ifdef NON_MATCHING // 004dd380 ResetData__9kyviaCoreFv
void kyviaCore::ResetData()
{
    int no;                                  // a0
    // TODO
}
#endif

/*
================
kyviaCore::CoreInit
================
*/
#ifdef NON_MATCHING // 004dd550 CoreInit__9kyviaCoreFs
void kyviaCore::CoreInit( short kLv )
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::SetCoreBaseParam
================
*/
#ifdef NON_MATCHING // 004dda00 SetCoreBaseParam__9kyviaCoreFii
void kyviaCore::SetCoreBaseParam( int kLv, int attribute )
{
    ccBossParamData *BossParam2;             // v0
    ccBossParamData *BossParam;              // s0
    // TODO
}
#endif

/*
================
kyviaCore::kyviaCore
================
*/
#ifdef NON_MATCHING // 004ddcc0 __ct__9kyviaCoreFv
kyviaCore::kyviaCore()
{
    // TODO
}
#endif

/*
================
kyviaCore::~kyviaCore
================
*/
#ifdef NON_MATCHING // 004dde90 __dt__9kyviaCoreFv
kyviaCore::~kyviaCore()
{
    // TODO
}
#endif

/*
================
kyviaCore::Action
================
*/
#ifdef NON_MATCHING // 004ddf60 Action__9kyviaCoreFv
void kyviaCore::Action()
{
    ccParticleGenerator *gp;                 // s1
    int aws;                                 // s1
    ccChar *ch;                              // v0
    int i;                                   // s1
    unsigned char Gcheck;                    // v0
    int KillFlg;                             // v0
    // TODO
}
#endif

/*
================
kyviaCore::Main
================
*/
#ifdef NON_MATCHING // 004de7c0 Main__9kyviaCoreFv
void kyviaCore::Main()
{
    int i;                                   // s1
    ccChar *ch;                              // v0
    // TODO
}
#endif

/*
================
kyviaCore::Affect
================
*/
#ifdef NON_MATCHING // 004deb50 Affect__9kyviaCoreFv
void kyviaCore::Affect()
{
    int skillType;                           // v0
    short skillID;                           // v0
    short p0;                                // v0
    short mhp;                               // v0
    short hp;                                // s0
    // TODO
}
#endif

/*
================
kyviaCore::StartInit
================
*/
#ifdef NON_MATCHING // 004def50 StartInit__9kyviaCoreFv
void kyviaCore::StartInit()
{
    ccParticleGenerator *gp;                 // v0
    float InitMat[4][4];                     // sp+48
    float InitPos[4];                        // sp+32
    // TODO
}
#endif

/*
================
kyviaCore::ActionStart
================
*/
#ifdef NON_MATCHING // 004df0d0 ActionStart__9kyviaCoreFv
void kyviaCore::ActionStart()
{
    float OffSet[4];                         // sp+32
    // TODO
}
#endif

/*
================
kyviaCore::ActionStart_K
================
*/
#ifdef NON_MATCHING // 004df590 ActionStart_K__9kyviaCoreFv
void kyviaCore::ActionStart_K()
{
    // TODO
}
#endif

/*
================
kyviaCore::KyviaExModeOn
================
*/
#ifdef NON_MATCHING // 004df880 KyviaExModeOn__9kyviaCoreFv
void kyviaCore::KyviaExModeOn()
{
    int sn;                                  // s2
    kyviaGomora *slv;                        // s1
    int i;                                   // s0
    ccDummyPosChunk *dmy;                    // v0
    float dummypos[4];                       // sp+96
    float OffSetPos[4];                      // sp+80
    // TODO
}
#endif

/*
================
kyviaCore::CoreVoice
================
*/
#ifdef NON_MATCHING // 004dfa70 CoreVoice__9kyviaCoreFi
void kyviaCore::CoreVoice( int Mode )
{
    // TODO
}
#endif

/*
================
kyviaCore::Think
================
*/
#ifdef NON_MATCHING // 004dfbd0 Think__9kyviaCoreFv
void kyviaCore::Think()
{
    // TODO
}
#endif

/*
================
kyviaCore::ThinkESCAPE
================
*/
#ifdef NON_MATCHING // 004dff50 ThinkESCAPE__9kyviaCoreFv
void kyviaCore::ThinkESCAPE()
{
    // TODO
}
#endif

/*
================
kyviaCore::ChangeAttribute
================
*/
#ifdef NON_MATCHING // 004e0220 ChangeAttribute__9kyviaCoreFv
void kyviaCore::ChangeAttribute()
{
    int TempDead;                            // s0
    // TODO
}
#endif

/*
================
kyviaCore::CharHoldON
================
*/
#ifdef NON_MATCHING // 004e0300 CharHoldON__9kyviaCoreFPfii
void kyviaCore::CharHoldON( float *Vec, int RangeX, int RangeY )
{
    int i;                                   // s0
    float pos[4];                            // sp+128
    float Y;                                 // sp+144
    float X;                                 // $f20
    ccChar *ch;                              // v0
    // TODO
}
#endif

/*
================
kyviaCore::FadeCore
================
*/
#ifdef NON_MATCHING // 004e0470 FadeCore__9kyviaCoreFv
void kyviaCore::FadeCore()
{
    // TODO
}
#endif

/*
================
kyviaCore::EndFadeEX
================
*/
#ifdef NON_MATCHING // 004e05f0 EndFadeEX__9kyviaCoreFv
void kyviaCore::EndFadeEX()
{
    // TODO
}
#endif

/*
================
kyviaCore::FadeCheck
================
*/
#ifdef NON_MATCHING // 004e0660 FadeCheck__9kyviaCoreFv
unsigned char kyviaCore::FadeCheck()
{
    int i;                                   // a2
    kyviaGomora *slv;                        // a1
    int flg;                                 // v0
    // TODO
}
#endif

/*
================
kyviaCore::GetGomoraState
================
*/
#ifdef NON_MATCHING // 004e06f0 GetGomoraState__9kyviaCoreFi
unsigned char kyviaCore::GetGomoraState( int CheckCase )
{
    int i;                                   // s1
    // int i;                                   // s1 (listed again: an inner block's local of the same name)
    // int i;                                   // s1 (listed again: an inner block's local of the same name)
    // int i;                                   // a0 (listed again: an inner block's local of the same name)
    kyviaGomora *slv;                        // s0
    int GomoraActNum;                        // v0
    unsigned char Gomorastate;               // v0
    // TODO
}
#endif

/*
================
kyviaCore::JudgmentDmgAnm
================
*/
#ifdef NON_MATCHING // 004e0970 JudgmentDmgAnm__9kyviaCoreFv
void kyviaCore::JudgmentDmgAnm()
{
    // TODO
}
#endif

/*
================
kyviaCore::CheckCountAtkTime
================
*/
#ifdef NON_MATCHING // 004e09f0 CheckCountAtkTime__9kyviaCoreFv
void kyviaCore::CheckCountAtkTime()
{
    int KillFlg;                             // s1
    // TODO
}
#endif

/*
================
kyviaCore::CheckCountGomora
================
*/
#ifdef NON_MATCHING // 004e0cb0 CheckCountGomora__9kyviaCoreFv
void kyviaCore::CheckCountGomora()
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::CheckCountAtkTimeEX
================
*/
#ifdef NON_MATCHING // 004e0f00 CheckCountAtkTimeEX__9kyviaCoreFv
void kyviaCore::CheckCountAtkTimeEX()
{
    int KillFlg;                             // s1
    // TODO
}
#endif

/*
================
kyviaCore::CheckCountGomoraEX
================
*/
#ifdef NON_MATCHING // 004e11c0 CheckCountGomoraEX__9kyviaCoreFv
void kyviaCore::CheckCountGomoraEX()
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::SetCoreState
================
*/
#ifdef NON_MATCHING // 004e1410 SetCoreState__9kyviaCoreFi
void kyviaCore::SetCoreState( int ste )
{
    // TODO
}
#endif

/*
================
kyviaCore::GetActNum
================
*/
#ifdef NON_MATCHING // 004e15d0 GetActNum__9kyviaCoreFv
int kyviaCore::GetActNum()
{
    unsigned char Gcheck;                    // a0
    int check;                               // s0
    // TODO
}
#endif

/*
================
kyviaCore::ActionEnd
================
*/
#ifdef NON_MATCHING // 004e1640 ActionEnd__9kyviaCoreFv
void kyviaCore::ActionEnd()
{
    // TODO
}
#endif

/*
================
kyviaCore::ActionDecision
================
*/
#ifdef NON_MATCHING // 004e1680 ActionDecision__9kyviaCoreFv
void kyviaCore::ActionDecision()
{
    int CharFlg;                             // v0
    // TODO
}
#endif

/*
================
kyviaCore::SwitchActionPattern
================
*/
#ifdef NON_MATCHING // 004e16f0 SwitchActionPattern__9kyviaCoreFv
void kyviaCore::SwitchActionPattern()
{
    // TODO
}
#endif

/*
================
kyviaCore::MoveSpline
================
*/
#ifdef NON_MATCHING // 004e19c0 MoveSpline__9kyviaCoreFPfPfPfPf
void kyviaCore::MoveSpline( float *point1, float *point2, float *point3, float *point4 )
{
    float mat[4][4];                         // sp+128
    float T3;                                // $f21
    float T2;                                // $f20
    float bVec[4];                           // sp+112
    // TODO
}
#endif

/*
================
kyviaCore::SetEnterPos
================
*/
#ifdef NON_MATCHING // 004e1b50 SetEnterPos__9kyviaCoreFPf
void kyviaCore::SetEnterPos( float *Setpos )
{
    // TODO
}
#endif

/*
================
kyviaCore::SetSpPoint
================
*/
#ifdef NON_MATCHING // 004e1b80 SetSpPoint__9kyviaCoreFv
void kyviaCore::SetSpPoint()
{
    float InitMat[4][4];                     // sp+96
    float SetP[4];                           // sp+80
    float NewPos[4];                         // sp+64
    float InitPos[4];                        // sp+48
    // TODO
}
#endif

/*
================
kyviaCore::Slave
================
*/
#ifdef NON_MATCHING // 004e2740 Slave__9kyviaCoreFv
void kyviaCore::Slave()
{
    int sn;                                  // s2
    kyviaGomora *slv;                        // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
kyviaCore::EntrySlave
================
*/
#ifdef NON_MATCHING // 004e2810 EntrySlave__9kyviaCoreFii
int kyviaCore::EntrySlave( int sn, int on )
{
    int i;                                   // s2
    kyviaGomora *slv;                        // s1
    int ret;                                 // s0
    // TODO
}
#endif

/*
================
kyviaCore::StepGomoraList
================
*/
#ifdef NON_MATCHING // 004e2980 StepGomoraList__9kyviaCoreFv
void kyviaCore::StepGomoraList()
{
    int i;                                   // s0
    kyviaGomora *slv;                        // v0
    // TODO
}
#endif

/*
================
kyviaCore::StepAllGomoraList
================
*/
#ifdef NON_MATCHING // 004e29f0 StepAllGomoraList__9kyviaCoreFv
void kyviaCore::StepAllGomoraList()
{
    int i;                                   // s2
    kyviaGomora *slv;                        // s1
    // TODO
}
#endif

/*
================
kyviaCore::KillGomora
================
*/
#ifdef NON_MATCHING // 004e2a90 KillGomora__9kyviaCoreFv
int kyviaCore::KillGomora()
{
    kyviaGomora *slv;                        // s3
    int voiceFlg;                            // s2
    int i;                                   // s1
    int DeadCou;                             // s0
    // TODO
}
#endif

/*
================
kyviaCore::AtkGomora
================
*/
#ifdef NON_MATCHING // 004e2be0 AtkGomora__9kyviaCoreFv
int kyviaCore::AtkGomora()
{
    int i;                                   // a1
    kyviaGomora *slv;                        // v1
    int DeadCou;                             // v0
    // TODO
}
#endif

/*
================
kyviaCore::FadeOutGomora
================
*/
#ifdef NON_MATCHING // 004e2c60 FadeOutGomora__9kyviaCoreFv
void kyviaCore::FadeOutGomora()
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::FadeInGomora
================
*/
#ifdef NON_MATCHING // 004e2d00 FadeInGomora__9kyviaCoreFv
void kyviaCore::FadeInGomora()
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::EntryGomora
================
*/
#ifdef NON_MATCHING // 004e2da0 EntryGomora__9kyviaCoreFv
void kyviaCore::EntryGomora()
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::StartGomora
================
*/
#ifdef NON_MATCHING // 004e2eb0 StartGomora__9kyviaCoreFv
void kyviaCore::StartGomora()
{
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif

/*
================
kyviaCore::CheckGomoraSkillAct
================
*/
#ifdef NON_MATCHING // 004e2f60 CheckGomoraSkillAct__9kyviaCoreFi
int kyviaCore::CheckGomoraSkillAct( int ID )
{
    int i;                                   // s1
    kyviaGomora *slv;                        // s0
    // TODO
}
#endif


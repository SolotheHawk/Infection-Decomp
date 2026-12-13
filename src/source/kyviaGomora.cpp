// kyviaGomora.cpp -- TODO: one-line purpose

#include "source/kyviaGomora.h"
#include "source/kyviaCore.h"
#include "source/boss02.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/gamectrl.h"
#include "source/eventarea.h"
#include "source/menu.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/system.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
================
kyviaGomora::InitData
================
*/
void kyviaGomora::InitData()
{
    ripusNUM = 0;
    StFlg = 1;
    Alpha = 0.0f;
    endFlg = 1;
    NO = 0;
    time = 0.0f;
    timeCount = 0.005f;
    timeFlg = 0;
    timeMode = 1;
    state = 2;
    CorePos = 0;
    EnyFlg = 1;
    Enyint = 0;
    Enyfloat = 0.0f;
    AFcou = 0;
    AFtiming = 2;
    AtkWait = 0;
    AtkTime = 0;
    TmpAtkFlg = 0;
    AtkFlg = 0;
    DpCou = 0;
    NowListNum = 0;
    MyAuraGp = 0;
    AuraLv = 0;
    DeadVoiceFlg = 1;
    StopMoveCount = 0;
    KyviaLV = 0;
    KyviaStep = 1;
    KyviaExFlg = 0;
    ccVu0ClearVector( QuakeVector );
    ccVu0ClearVector( SpVec1 );
    ccVu0ClearVector( SpVec2 );
    ccVu0ClearVector( SpVec3 );
    ccVu0ClearVector( SpVec4 );
    ccVu0ClearVector( AtkVec1 );
    ccVu0ClearVector( AtkVec2 );
    ccVu0ClearVector( AtkVec3 );
    ccVu0ClearVector( AtkVec4 );
    ccVu0ClearVector( AtkVec5 );
    ccVu0ClearVector( AtkVec6 );
    ccVu0ClearVector( AtkVec7 );
    ccVu0ClearVector( AtkVec8 );
    ccVu0ClearVector( OffSet );
    t.color = 0x7b7b31;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    ccVu0ClearVector( HitOffSet );
    HitOffSet[2] = -200.0f;
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 20.0f;
    SetBaseParam( ccGetBossParam( 16 ), &param );
}

/*
================
kyviaGomora::ResetData
================
*/
#ifdef NON_MATCHING // 004e3370 ResetData__11kyviaGomoraFv
void kyviaGomora::ResetData()
{
    // TODO
}
#endif

/*
================
kyviaGomora::KyviaExModeOn_G
================
*/
#ifdef NON_MATCHING // 004e34f0 KyviaExModeOn_G__11kyviaGomoraFv
void kyviaGomora::KyviaExModeOn_G()
{
    // TODO
}
#endif

/*
================
kyviaGomora::GomoraInit
================
*/
#ifdef NON_MATCHING // 004e3570 GomoraInit__11kyviaGomoraFi
void kyviaGomora::GomoraInit( int kLv )
{
    // TODO
}
#endif

/*
================
kyviaGomora::GetAttribute
================
*/
#ifdef NON_MATCHING // 004e37d0 GetAttribute__11kyviaGomoraFv
int kyviaGomora::GetAttribute()
{
    short *List;                             // v0
    // TODO
}
#endif

/*
================
kyviaGomora::StartInit
================
*/
#ifdef NON_MATCHING // 004e3810 StartInit__11kyviaGomoraFv
int kyviaGomora::StartInit()
{
    ccParticleGenerator *gp;                 // s0
    float Zrot;                              // $f20
    float mat[4][4];                         // sp+160
    float Z;                                 // $f20
    float OffSetPos[4];                      // sp+144
    // float mat[4][4];                         // sp+80 (listed again: an inner block's local of the same name)
    float DmyPos[4];                         // sp+64
    int n;                                   // s0
    int flg;                                 // v0
    int CharFlg;                             // v0
    // TODO
}
#endif

/*
================
kyviaGomora::kyviaGomora
================
*/
#ifdef NON_MATCHING // 004e42f0 __ct__11kyviaGomoraFv
kyviaGomora::kyviaGomora()
{
    // TODO
}
#endif

/*
================
kyviaGomora::~kyviaGomora
================
*/
#ifdef NON_MATCHING // 004e43e0 __dt__11kyviaGomoraFv
kyviaGomora::~kyviaGomora()
{
    // TODO
}
#endif

/*
================
kyviaGomora::SetGomoraState
================
*/
#ifdef NON_MATCHING // 004e44a0 SetGomoraState__11kyviaGomoraFi
void kyviaGomora::SetGomoraState( int sta )
{
    // TODO
}
#endif

/*
================
kyviaGomora::Affect
================
*/
#ifdef NON_MATCHING // 004e4550 Affect__11kyviaGomoraFv
void kyviaGomora::Affect()
{
    short p0;                                // v0
    short mhp;                               // v0
    short hp;                                // s0
    // TODO
}
#endif

/*
================
kyviaGomora::Action
================
*/
#ifdef NON_MATCHING // 004e48d0 Action__11kyviaGomoraFv
void kyviaGomora::Action()
{
    float DeadVec[4];                        // sp+64
    float OffSet[4];                         // sp+48
    ccParticleGenerator *gp;                 // s1
    // TODO
}
#endif

/*
================
kyviaGomora::Main
================
*/
#ifdef NON_MATCHING // 004e55a0 Main__11kyviaGomoraFv
void kyviaGomora::Main()
{
    int i;                                   // s1
    ccChar *ch;                              // v0
    // TODO
}
#endif

/*
================
kyviaGomora::Move
================
*/
#ifdef NON_MATCHING // 004e5920 Move__11kyviaGomoraFv
void kyviaGomora::Move()
{
    float hitVec[4];                         // sp+48
    float spd;                               // sp+64
    // TODO
}
#endif

/*
================
kyviaGomora::DepartureMove
================
*/
#ifdef NON_MATCHING // 004e5a70 DepartureMove__11kyviaGomoraFv
int kyviaGomora::DepartureMove()
{
    // TODO
}
#endif

/*
================
kyviaGomora::NextGList
================
*/
#ifdef NON_MATCHING // 004e5cb0 NextGList__11kyviaGomoraFv
void kyviaGomora::NextGList()
{
    // TODO
}
#endif

/*
================
kyviaGomora::ListStepUp
================
*/
#ifdef NON_MATCHING // 004e5d20 ListStepUp__11kyviaGomoraFi
void kyviaGomora::ListStepUp( int num )
{
    // TODO
}
#endif

/*
================
kyviaGomora::Think
================
*/
#ifdef NON_MATCHING // 004e5df0 Think__11kyviaGomoraFv
void kyviaGomora::Think()
{
    int Dpflg;                               // v0
    int flg;                                 // s1
    // TODO
}
#endif

/*
================
kyviaGomora::TargetSetting
================
*/
#ifdef NON_MATCHING // 004e6320 TargetSetting__11kyviaGomoraFv
void kyviaGomora::TargetSetting()
{
    // TODO
}
#endif

/*
================
kyviaGomora::ActionEnd
================
*/
#ifdef NON_MATCHING // 004e6390 ActionEnd__11kyviaGomoraFv
void kyviaGomora::ActionEnd()
{
    // TODO
}
#endif

/*
================
kyviaGomora::ActionDecision
================
*/
#ifdef NON_MATCHING // 004e63d0 ActionDecision__11kyviaGomoraFv
void kyviaGomora::ActionDecision()
{
    // TODO
}
#endif

/*
================
kyviaGomora::TimeAuraCount
================
*/
#ifdef NON_MATCHING // 004e6410 TimeAuraCount__11kyviaGomoraFv
void kyviaGomora::TimeAuraCount()
{
    // TODO
}
#endif

/*
================
kyviaGomora::CheckCountAtkTime
================
*/
#ifdef NON_MATCHING // 004e6860 CheckCountAtkTime__11kyviaGomoraFv
void kyviaGomora::CheckCountAtkTime()
{
    int num;                                 // v1
    ccChar *pc;                              // v0
    int id;                                  // v0
    // TODO
}
#endif

/*
================
kyviaGomora::RndTarget
================
*/
#ifdef NON_MATCHING // 004e6e80 RndTarget__11kyviaGomoraFv
ccChar *kyviaGomora::RndTarget()
{
    int n;                                   // a0
    ccChar *pc;                              // v0
    int CharFlg;                             // v0
    int num;                                 // s0
    int Retake;                              // s2
    ccChar *target;                          // v0
    // TODO
}
#endif

/*
================
kyviaGomora::GetRndSkill
================
*/
#ifdef NON_MATCHING // 004e6fc0 GetRndSkill__11kyviaGomoraFi
int kyviaGomora::GetRndSkill( int atb )
{
    int NUM;                                 // v0
    // TODO
}
#endif

/*
================
kyviaGomora::MoveGomora
================
*/
#ifdef NON_MATCHING // 004e7080 MoveGomora__11kyviaGomoraFv
void kyviaGomora::MoveGomora()
{
    // TODO
}
#endif

/*
================
kyviaGomora::FadeGomora
================
*/
#ifdef NON_MATCHING // 004e72c0 FadeGomora__11kyviaGomoraFv
void kyviaGomora::FadeGomora()
{
    // TODO
}
#endif

/*
================
kyviaGomora::SwitchActionPattern
================
*/
#ifdef NON_MATCHING // 004e7540 SwitchActionPattern__11kyviaGomoraFv
void kyviaGomora::SwitchActionPattern()
{
    // TODO
}
#endif

/*
================
kyviaGomora::MoveSpline
================
*/
#ifdef NON_MATCHING // 004e75d0 MoveSpline__11kyviaGomoraFPfPfPfPff
void kyviaGomora::MoveSpline( float *point1, float *point2, float *point3, float *point4, float SetT )
{
    float T3;                                // $f5
    float T2;                                // $f1
    float b4;                                // $f5
    float b3;                                // $f4
    float b2;                                // $f3
    float b1;                                // $f2
    // TODO
}
#endif

/*
================
kyviaGomora::SetSpPoint
================
*/
#ifdef NON_MATCHING // 004e7710 SetSpPoint__11kyviaGomoraFv
void kyviaGomora::SetSpPoint()
{
    int Ymove3;                              // s4
    int Xmove3;                              // s3
    int Ymove2;                              // s2
    int Xmove2;                              // s1
    int Ymove;                               // s0
    int Xmove;                               // v0
    float InitMat[4][4];                     // sp+176
    float RndVector[4];                      // sp+160
    float SetP[4];                           // sp+144
    float NewPos[4];                         // sp+128
    float InitPos[4];                        // sp+112
    // TODO
}
#endif

/*
================
kyviaGomora::SetAtkPoint
================
*/
#ifdef NON_MATCHING // 004e86e0 SetAtkPoint__11kyviaGomoraFv
void kyviaGomora::SetAtkPoint()
{
    float RndVec[4];                         // sp+32
    // TODO
}
#endif

/*
================
kyviaGomora::SetDiscPos
================
*/
#ifdef NON_MATCHING // 004e8980 SetDiscPos__11kyviaGomoraFPf
void kyviaGomora::SetDiscPos( float *POS )
{
    // TODO
}
#endif

/*
================
kyviaGomora::SetMasterPos
================
*/
#ifdef NON_MATCHING // 004e89b0 SetMasterPos__11kyviaGomoraFPA4_f
void kyviaGomora::SetMasterPos( float (*POS)[4] )
{
    // TODO
}
#endif


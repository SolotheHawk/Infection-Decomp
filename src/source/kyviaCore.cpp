// kyviaCore.cpp -- TODO: one-line purpose

#include "source/kyviaCore.h"
#include "source/kyviaGomora.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/gamectrl.h"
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
void kyviaCore::ChangeAttribute()
{
    int TempDead;

    if ( KyviaExFlg == 0 )
    {
        TempDead = 0;
        if ( condition.dead == 1 )
        {
            TempDead = 1;
        }
        if ( Myattribute == 0 )
        {
            Myattribute = 1;
        }
        else
        {
            Myattribute = 0;
        }
        SetCoreBaseParam( KyviaLV, Myattribute );
        HP = DmgCount;
        if ( TempDead )
        {
            condition.dead = 1;
        }
    }
}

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
void kyviaCore::EndFadeEX()
{
    timeFlg = 1.0f;
    CoreState = tempState;
    Alpha = 1.0f;
    FadeFlg = 1;
    EntryCmndTarget();
}

/*
================
kyviaCore::FadeCheck
================
*/
unsigned char kyviaCore::FadeCheck()
{
    int flg;
    kyviaGomora *slv;
    int i;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        flg = slv->FadeFlg;
        if ( slv->state != 2 && slv->state != 3 && !flg )
        {
            return 0;
        }
        slv++;
    }
    return FadeFlg;
}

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
void kyviaCore::JudgmentDmgAnm()
{
    switch ( actNum )
    {
    case 2:
        if ( abs( ccRand() % 10 ) < 2 )
        {
            kDmgFlg = 4;
        }
        break;
    }
}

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
void kyviaCore::ActionEnd()
{
    endFlg = 1;
    NO++;
}

/*
================
kyviaCore::ActionDecision
================
*/
void kyviaCore::ActionDecision()
{
    int CharFlg;

    CharFlg = ccRand();
    targetChar = SelectTarget( CharFlg % 15, 999999.0f );
}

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
void kyviaCore::SetEnterPos( float *Setpos )
{
    sceVu0CopyVector( DiscPos, Setpos );
}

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
void kyviaCore::Slave()
{
    int sn;
    kyviaGomora *slv;
    int i;

    for ( sn = 0; sn < 4; sn++ )
    {
        if ( slaveNum[sn] != 0 )
        {
            slv = (kyviaGomora *)slaveCtrl[sn];
            for ( i = 0; i < slaveNum[sn]; i++ )
            {
                slv->Main();
                slv++;
            }
        }
    }
}

/*
================
kyviaCore::EntrySlave
================
*/
int kyviaCore::EntrySlave( int sn, int on )
{
    int ret;
    kyviaGomora *slv;
    int i;

    ret = -1;
    slv = (kyviaGomora *)slaveCtrl[sn];
    for ( i = 0; i < slaveNum[sn]; i++ )
    {
        if ( slv->CheckExit() )
        {
            if ( KyviaExFlg == 0 )
            {
                slv->SetMasterPos( &pos );
            }
            else
            {
                slv->SetMasterPos( &GomoraKpos );
            }
            slv->OffExit();
            slv->Order( on );
            ret = slv->CheckSlaveID();
            break;
        }
        slv++;
    }
    return ret;
}

/*
================
kyviaCore::StepGomoraList
================
*/
void kyviaCore::StepGomoraList()
{
    int i;
    kyviaGomora *slv;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < 5; i++ )
    {
        slv->NextGList();
        slv++;
    }
}

/*
================
kyviaCore::StepAllGomoraList
================
*/
void kyviaCore::StepAllGomoraList()
{
    kyviaGomora *slv;
    int i;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < 5; i++ )
    {
        slv->ListStepUp( DeadCount );
        slv->KyviaStep++;
        slv++;
    }
}

/*
================
kyviaCore::KillGomora
================
*/
int kyviaCore::KillGomora()
{
    int DeadCou;
    int i;
    int voiceFlg;
    kyviaGomora *slv;

    DeadCou = 0;
    voiceFlg = 1;
    GomoraCount = 0;
    Gomorahold = 0;
    GomoraMeter = 0;
    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( !slv->CheckExit() )
        {
            if ( slv->state != 2 && slv->state != 3 )
            {
                slv->HP = 0;
                slv->ChangeAction( 14, 2, 4 );
                slv->DeadVoiceFlg = 0;
                if ( voiceFlg )
                {
                    ccSeOn3DNote( 194, pos, 48 );
                    voiceFlg = 0;
                }
            }
            DeadCou++;
        }
        slv++;
    }
    return DeadCou;
}

/*
================
kyviaCore::AtkGomora
================
*/
int kyviaCore::AtkGomora()
{
    kyviaGomora *slv;
    int i;
    int DeadCou;

    DeadCou = 0;
    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( slv->state != 2 && slv->state != 3 )
        {
            slv->TmpAtkFlg = 1;
        }
        slv++;
    }
    return DeadCou;
}

/*
================
kyviaCore::FadeOutGomora
================
*/
void kyviaCore::FadeOutGomora()
{
    kyviaGomora *slv;
    int i;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( slv->state != 2 && slv->state != 3 )
        {
            slv->SetGomoraState( 6 );
        }
        slv++;
    }

}

/*
================
kyviaCore::FadeInGomora
================
*/
void kyviaCore::FadeInGomora()
{
    kyviaGomora *slv;
    int i;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( slv->state != 2 && slv->state != 3 )
        {
            slv->SetGomoraState( 5 );
        }
        slv++;
    }

}

/*
================
kyviaCore::EntryGomora
================
*/
void kyviaCore::EntryGomora()
{
    kyviaGomora *slv;
    int i;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( slv->GetAttribute() == 4 )
        {
            slv++;
            continue;
        }
        if ( slv->state == 2 || slv->state == 3 )
        {
            slv->SetDiscPos( DiscPos );
            NowGomoraNum = EntrySlave( 0, 1 );
            break;
        }
        slv++;
    }
}

/*
================
kyviaCore::StartGomora
================
*/
#ifdef NON_MATCHING // 004e2eb0 StartGomora__9kyviaCoreFv MATCH-PENDING: byte-exact only with an inline helper (invented name StartOne, a kyviaGomora method: timeFlg = 1, state = 1) that belongs in kyviaGomora.h
// invented name
static inline void StartOne( kyviaGomora *g )
{
    g->timeFlg = 1;
    g->state = 1;
}

void kyviaCore::StartGomora()
{
    kyviaGomora *slv;

    slv = (kyviaGomora *)slaveCtrl[0];
    if ( slv[NowGomoraNum].GetAttribute() != 4 )
    {
        StartOne( slv + NowGomoraNum );
    }
}
#endif

/*
================
kyviaCore::CheckGomoraSkillAct
================
*/
int kyviaCore::CheckGomoraSkillAct( int ID )
{
    kyviaGomora *slv;
    int i;

    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( i != ID && slv->CheckActNum() == 4 )
        {
            return 1;
        }
        slv++;
    }
    return 0;
}


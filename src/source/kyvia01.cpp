// kyvia01.cpp -- TODO: one-line purpose

#include "source/kyvia01.h"
#include "source/kyviaCore.h"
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
#include "source/areabk0.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/system.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

kyviaCore *ccBossKyvia01::CORE_THIS;

static char *Kyvia01AnmTbl[15] =
{
    "ANM_ex01nut0", "ANM_ex01dmg0", "ANM_ex01dmg0", "ANM_ex01atc0",
    "ANM_ex01atc0", "ANM_ex01atc0", 0, 0,
    0, 0, 0, 0,
    "ANM_ex01nut0", 0, "ANM_ex01dea0",
};

/*
================
ccThKyvia01Delete
================
*/
static void ccThKyvia01Delete( void *bs )
{
    delete (ccBossKyvia01 *)bs;
}

/*
================
ccThKyvia01
================
*/
void ccThKyvia01( ccTscb *tscb )
{
    ccBossKyvia01 *bs;

    tscb->name = "Kyvia01";
    bs = new ccBossKyvia01( 1 );
    tscb->func = ccThKyvia01Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do
    {
        tscb->Breath( 1 );
        bs->Main();
    } while ( !bs->CheckExit() );
    tscb->param[0] = 1;
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccBossKyvia01::ccBossKyvia01
================
*/
#ifdef NON_MATCHING // 004b8da0 __ct__13ccBossKyvia01Fi OPEN: 15 of 497 words, register/schedule: kLv takes s1 and the loop counter s2 in retail (here the reverse); the SetRotXLimit constant order is the uninitialized byte (set 10)
ccBossKyvia01::ccBossKyvia01( int kLv )
{
    int n;
    kyviaCore *slv;
    int i;
    ccDummyPosChunk *dmy;

    SetBaseParam( ccGetBossParam( 12 ), &param );
    StFlg = 1;
    timeMode = 1;
    bossCam = 0;
    NowPoint = 1;
    MaxPoint = 1;
    WaitDiscCount = 0;
    LiveFlg = 1;
    AtkPatMode = 1;
    DmgAnmFlg = 0;
    DiscLV = 1;
    DiscMaxLV = 1;
    DiscExFlg = 1;
    AFcou = 0;
    AFtiming = 2;
    actAnmTbl = Kyvia01AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    ccVu0ClearVector( dirc );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 400.0f;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x01" );
    clump = 0;
    anm = new ccAnm;
    anm->SetAnm( ccsc, "ANM_ex01nut0", 0 );
    ChangeAction( 0, 0, 4 );
    dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_marker01", 0 );
    sceVu0CopyVector( dummypos, dmy->pos );
    sceVu0CopyVector( pos, dummypos );
    DiscAnm = ( (EVENTAREAB8 *)worldman->eventmap )->discAnm;
    coord = (ccCoord *)DiscAnm->GetSubstAdrsF( "OBJ_dummy2_4", 0 );
    InitBossCamera( 450.0f, 1050.0f );
    CamRotX = 0.26f;
    bossCam->Xrot = CamRotX;
    bossCam->SetRotXLimit( 0.6f );
    bossCam->ZrotControlFlg = 1;
    anmw = new ccAnm;
    anmw->SetAnm( ccsc, "ANM_ex0batc0", 0 );
    t.color = 0x525221;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    InitAfterImage( anmw, 40 );
    InitStageEffect();
    DefaultARGB = 0x30808080;
    ExARGB = 0x60808080;
    bossBlur = &_g_bossEffManager->m_blur;
    ccStartBossBlur( bossBlur );
    ccSetBossBlurScale( bossBlur, 1.0f );
    ccSetBossBlurColor( bossBlur, DefaultARGB );
    slaveNum[0] = 1;
    slaveCtrl[0] = new kyviaCore[1];
    slv = (kyviaCore *)slaveCtrl[0];
    SlaveCore = slv;
    CORE_THIS = SlaveCore;
    for ( i = 0; i < 1; i++ )
    {
        slv->DammyBossCam = bossCam;
        slv->CoreInit( kLv );
        slv->SetMaster( this, i );
        slv->kAtkFlg = 0;
        slv++;
    }
    MaxHP = SlaveCore->maxHP;
    SwitchHp = MaxHP / 4;
    HpProccess = 0;
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
    for ( n = 0; n < 4; n++ )
    {
        DmgGp[n] = 0;
    }
}
#endif

/*
================
ccBossKyvia01::~ccBossKyvia01
================
*/
#ifdef NON_MATCHING // 004b9570 __dt__13ccBossKyvia01Fv
ccBossKyvia01::~ccBossKyvia01()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::Action
================
*/
#ifdef NON_MATCHING // 004b9640 Action__13ccBossKyvia01Fv
void ccBossKyvia01::Action()
{
    int Note;                                // s1
    float dmyX;                              // sp+48
    // TODO
}
#endif

/*
================
ccBossKyvia01::DeadKyviaVoice
================
*/
#ifdef NON_MATCHING // 004b9fd0 DeadKyviaVoice__13ccBossKyvia01Fv
void ccBossKyvia01::DeadKyviaVoice()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::DeadKyviaCam
================
*/
#ifdef NON_MATCHING // 004ba2a0 DeadKyviaCam__13ccBossKyvia01Fv
void ccBossKyvia01::DeadKyviaCam()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::Main
================
*/
#ifdef NON_MATCHING // 004ba6f0 Main__13ccBossKyvia01Fv
void ccBossKyvia01::Main()
{
    int i;                                   // s1
    ccChar *ch;                              // v0
    // TODO
}
#endif

/*
================
ccBossKyvia01::Think
================
*/
#ifdef NON_MATCHING // 004baa70 Think__13ccBossKyvia01Fv
void ccBossKyvia01::Think()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::SwitchActionPattern
================
*/
#ifdef NON_MATCHING // 004bab50 SwitchActionPattern__13ccBossKyvia01Fv
void ccBossKyvia01::SwitchActionPattern()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::SwitchDeadCheck
================
*/
#ifdef NON_MATCHING // 004bacd0 SwitchDeadCheck__13ccBossKyvia01Fv
void ccBossKyvia01::SwitchDeadCheck()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::CheckDiscMove
================
*/
#ifdef NON_MATCHING // 004bae60 CheckDiscMove__13ccBossKyvia01Fv
void ccBossKyvia01::CheckDiscMove()
{
    unsigned int nowFrame;                   // v0
    float rotZZ;                             // sp+176
    float offPos[4];                         // sp+160
    float offSet2[4];                        // sp+144
    float offSet[4];                         // sp+128
    float offMat[4][4];                      // sp+64
    float tempDiscPos[4];                    // sp+48
    int flg;                                 // v0
    // TODO
}
#endif

/*
================
ccBossKyvia01::CheckDmgSmokeEff
================
*/
#ifdef NON_MATCHING // 004bb3e0 CheckDmgSmokeEff__13ccBossKyvia01Fv
int ccBossKyvia01::CheckDmgSmokeEff()
{
    float DmgOffset[4];                      // sp+96
    float mat[4][4];                         // sp+32
    int dmyProccess;                         // a3
    // TODO
}
#endif

/*
================
ccBossKyvia01::KyviaMagicDamage
================
*/
#ifdef NON_MATCHING // 004bb650 KyviaMagicDamage__13ccBossKyvia01FPf
int ccBossKyvia01::KyviaMagicDamage( float * )
{
    int i;                                   // s0
    ccChar *ch;                              // v0
    int flg;                                 // v0
    // TODO
}
#endif

/*
================
ccBossKyvia01::SetBPos
================
*/
#ifdef NON_MATCHING // 004bb6f0 SetBPos__13ccBossKyvia01Fv
void ccBossKyvia01::SetBPos()
{
    // TODO
}
#endif

/*
================
ccBossKyvia01::HandAtk
================
*/
#ifdef NON_MATCHING // 004bbbd0 HandAtk__13ccBossKyvia01Fv
void ccBossKyvia01::HandAtk()
{
    int i;                                   // s1
    ccChar *ch;                              // v0
    float mat[4][4];                         // sp+96
    float tmpPOS[4];                         // sp+80
    int view;                                // s0
    // TODO
}
#endif

/*
================
ccBossKyvia01::LightAtk
================
*/
#ifdef NON_MATCHING // 004bc340 LightAtk__13ccBossKyvia01Fv
void ccBossKyvia01::LightAtk()
{
    ccParticleGenerator *gp;                 // s0
    float Len;                               // sp+96
    int i;                                   // s1
    int Rnd;                                 // v1
    int charNum;                             // s0
    ccChar *ch;                              // v0
    float vec[4];                            // sp+80
    // TODO
}
#endif

/*
================
ccBossKyvia01::MegidFlame
================
*/
#ifdef NON_MATCHING // 004bee50 MegidFlame__13ccBossKyvia01Fv
void ccBossKyvia01::MegidFlame()
{
    float vec[4];                            // sp+32
    // TODO
}
#endif

/*
================
ccBossKyvia01::Slave
================
*/
#ifdef NON_MATCHING // 004bf460 Slave__13ccBossKyvia01Fv
void ccBossKyvia01::Slave()
{
    int sn;                                  // s2
    kyviaCore *slv;                          // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBossKyvia01::EntrySlave
================
*/
#ifdef NON_MATCHING // 004bf530 EntrySlave__13ccBossKyvia01Fii
int ccBossKyvia01::EntrySlave( int sn, int on )
{
    int i;                                   // s2
    kyviaCore *slv;                          // s1
    int ret;                                 // s0
    // TODO
}
#endif


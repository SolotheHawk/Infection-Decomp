// kyvia04.cpp -- TODO: one-line purpose

#include "source/kyvia04.h"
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

short Skill_KYVIA_VARIOUS[7] = { 156, 157, 158, 159, 160, 161, 162 };

kyviaCore *ccBossKyvia04::CORE_THIS;
ccBossKyvia04 *ccBossKyvia04::KYVIATHIS;

static char *Kyvia04AnmTbl[24] =
{
    "ANM_ex04nut0", "ANM_ex04dmg0", "ANM_ex04dmg0", "ANM_ex04nut0",
    "ANM_ex04nut0", "ANM_ex04nut0", 0, 0,
    0, 0, 0, 0,
    "ANM_ex04nut0", 0, "ANM_ex04atc0", 0,
    0, 0, 0, 0,
    "ANM_ex04nut0", "ANM_ex04nut0", "ANM_ex04nut0", "ANM_ex04nut0",
};

static char *Kyvia04AnmTbl_EX[24] =
{
    "ANM_ex04nut1", "ANM_ex04dmg0", "ANM_ex04dmg0", "ANM_ex04atc0",
    "ANM_ex04atc0", "ANM_ex04atc0", 0, "ANM_ex04act0",
    0, 0, 0, 0,
    "ANM_ex04nut0", 0, "ANM_ex04atc0", 0,
    0, 0, 0, 0,
    "ANM_ex04atc0", "ANM_ex04atc0", "ANM_ex04atc0", "ANM_ex04atc0",
};

/*
================
ccThKyvia04Delete
================
*/
static void ccThKyvia04Delete( void *bs )
{
    delete (ccBossKyvia04 *)bs;
}

/*
================
ccThKyvia04
================
*/
void ccThKyvia04( ccTscb *tscb )
{
    ccBossKyvia04 *bs;

    tscb->name = "Kyvia04";
    bs = new ccBossKyvia04( 4 );
    tscb->func = ccThKyvia04Delete;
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
ccBossKyvia04::ccBossKyvia04
================
*/
#ifdef NON_MATCHING // 004d0d90 __ct__13ccBossKyvia04Fi OPEN: 10 of 722 words, register/schedule: kLv takes s1 and the loop counter s2 in retail (here the reverse); ZrotControlFlg li order
ccBossKyvia04::ccBossKyvia04( int kLv )
{
    int n;
    ccDummyPosChunk *dmy;
    kyviaCore *slv;
    int i;

    SetBaseParam( ccGetBossParam( 15 ), &param );
    StFlg = 1;
    timeMode = 1;
    bossCam = 0;
    NowPoint = 1;
    MaxPoint = 1;
    WaitDiscCount = 0;
    LiveFlg = 1;
    AtkPatMode = 1;
    DmgAnmFlg = 0;
    WallGpFlg = 1;
    FightFlg = 0;
    DiscLV = 1;
    DiscMaxLV = 4;
    CoreLvCount = 0;
    AFcou = 0;
    AFtiming = 2;
    actAnmTbl = Kyvia04AnmTbl;
    OffExit();
    OnDraw();
    OnCheatHP();
    ccVu0ClearVector( dirc );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 400.0f;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x04" );
    clump = 0;
    anm = new ccAnm;
    anm->SetAnm( ccsc, "ANM_ex04nut0", 0 );
    ChangeAction( 0, 0, 4 );
    dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_marker01", 0 );
    sceVu0CopyVector( dummypos, dmy->pos );
    ccVu0ClearVector( pos );
    DiscAnm = ( (EVENTAREAB8 *)worldman->eventmap )->discAnm;
    InitBossCamera( 250.0f, 700.0f );
    CamRotX = 0.13f;
    bossCam->Xrot = CamRotX;
    bossCam->ZrotControlFlg = 1;
    anmw = new ccAnm;
    anmw->SetAnm( ccsc, "ANM_ex0batc0", 0 );
    transDist = 0;
    t.color = 0x525221;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    InitAfterImage( anmw, 40 );
    InitStageEffect();
    DefaultARGB = 0x30808080;
    ExARGB = 0x70808080;
    bossBlur = &_g_bossEffManager->m_blur;
    ccStartBossBlur( bossBlur );
    ccSetBossBlurScale( bossBlur, 1.0f );
    ccSetBossBlurColor( bossBlur, DefaultARGB );
    KYVIATHIS = this;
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
    SwitchHp = MaxHP / 5;
    HpProccess = 0;
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
    for ( n = 0; n < 4; n++ )
    {
        DmgGp[n] = 0;
        WallGp[n] = 0;
        ccVu0ClearVector( CoreAppearPos[n] );
        ccVu0ClearVector( WallPos[n] );
        ccVu0ClearVector( WallPos2[n] );
    }
    CoreAppearPos[0][0] = -576.0f;
    CoreAppearPos[0][1] = -9903.0f;
    CoreAppearPos[0][2] = 910.0f;
    CoreAppearPos[0][3] = 1.0f;
    CoreAppearPos[1][0] = -2975.0f;
    CoreAppearPos[1][1] = -7733.0f;
    CoreAppearPos[1][2] = 910.0f;
    CoreAppearPos[1][3] = 1.0f;
    CoreAppearPos[2][0] = -733.0f;
    CoreAppearPos[2][1] = -4163.0f;
    CoreAppearPos[2][2] = 900.0f;
    CoreAppearPos[2][3] = 1.0f;
    CoreAppearPos[3][0] = 145.0f;
    CoreAppearPos[3][1] = -2176.0f;
    CoreAppearPos[3][2] = 900.0f;
    CoreAppearPos[3][3] = 1.0f;
    WallPos[0][0] = -1633.0f;
    WallPos[0][1] = -9180.0f;
    WallPos[0][2] = 1000.0f;
    WallPos[0][3] = 1.0f;
    WallPos2[0][0] = -1205.0f;
    WallPos2[0][1] = -8812.0f;
    WallPos2[0][2] = 1000.0f;
    WallPos2[0][3] = 1.0f;
    WallPos[1][0] = -3061.0f;
    WallPos[1][1] = -6186.0f;
    WallPos[1][2] = 1000.0f;
    WallPos[1][3] = 1.0f;
    WallPos2[1][0] = -2593.0f;
    WallPos2[1][1] = -6346.0f;
    WallPos2[1][2] = 1000.0f;
    WallPos2[1][3] = 1.0f;
    WallPos[2][0] = -720.0f;
    WallPos[2][1] = -3601.0f;
    WallPos[2][2] = 1000.0f;
    WallPos[2][3] = 1.0f;
    WallPos2[2][0] = 16.0f;
    WallPos2[2][1] = -4126.0f;
    WallPos2[2][2] = 1000.0f;
    WallPos2[2][3] = 1.0f;
    DeadSetPos[0] = 7.0f;
    DeadSetPos[1] = -1545.0f;
    DeadSetPos[2] = 1000.0f;
    DeadSetPos[3] = 1.0f;
}
#endif

/*
================
ccBossKyvia04::~ccBossKyvia04
================
*/
ccBossKyvia04::~ccBossKyvia04()
{
    if ( clump )
    {
        delete clump;
    }
    delete anm;
    delete anmw;
    delete[] (kyviaCore *)slaveCtrl[0];
}

/*
================
ccBossKyvia04::Action
================
*/
#ifdef NON_MATCHING // 004d19b0 Action__13ccBossKyvia04Fv OPEN: 25 of 689 words, register/schedule: SpdDown float load order (uninit 12,14,16 leaves 16), ccMenu load order, slti v0 vs at, f12 temp of Xrot / 20
void ccBossKyvia04::Action()
{
    int Note;
    float dmyX;

    dmyX = 0.0f;
    switch ( actNum )
    {
    case 0:
        break;
    case 1:
        switch ( actProccess )
        {
        case 0:
            LockPlayer( 0 );
            if ( CheckDmgSmokeEff() != -1 )
            {
                actProccess = 1;
                DmgAnmFlg = 1;
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 10.0f;
                ccSetBossBlurColor( bossBlur, ExARGB );
                ccVu0ClearVector( LOffset );
                ccVu0ClearVector( MoveTransfer );
                sceVu0CopyVector( LOffset, pos );
                ccVu0ClearVector( Atk_vec );
                sceVu0UnitMatrix( Atk_mat );
                LOffset[1] -= 1050.0f;
                LOffset[2] += 1600.0f;
                Atk_vec[1] = -900.0f;
                bossCam->SetMode( 5, 0.0f, 0, 0 );
                Z = ccRandF( 1.0f );
                sceVu0RotMatrixZ( Atk_mat, Atk_mat, Z );
                sceVu0ApplyMatrix( Atk_vec, Atk_mat, Atk_vec );
                sceVu0AddVector( Atk_vec, LOffset, Atk_vec );
                bossCam->SetFreeCamPosView( Atk_vec, LOffset );
                bossCam->Xrot = 0.0f;
            }
            else
            {
                actProccess = 50;
            }
            ccSeOn3DNote( 191, pos, 72 );
            break;
        case 1:
            actProccess = 2;
            actCount = 0;
            break;
        case 2:
            if ( anmStatus )
            {
                actProccess = 50;
                ccSetBossBlurColor( bossBlur, DefaultARGB );
                bossCam->SetMode( 6, 0.0f, 0, 0 );
                bossCam->Xrot = CamRotX;
            }
            break;
        case 50:
            if ( anmStatus )
            {
                bossCam->Xrot = CamRotX;
                ChangeAction( 0, 0, 4 );
                DmgAnmFlg = 0;
                UnlockPlayer();
            }
            break;
        }
        if ( DmgAnmFlg )
        {
            bossCam->QuakeCam( QuakeVector );
        }
        SpdDown( 0.0f, 5.0f );
        break;
    case 2:
        switch ( actProccess )
        {
        case 0:
            Note = 'A';
            Note += ccRand() % 5;
            ccSeOn3DNote( 191, pos, Note );
            actProccess++;
            affectPerson = this;
            affectType = 1;
            affectColorCnt = -10;
            affectColorRate = 70;
            affectColor = 255;
            break;
        }
        affectColorCnt = -10;
        if ( anmStatus )
        {
            affectColorFix = 0;
            affectColor = 0;
            affectColorRate = 0;
            ChangeAction( 0, 0, 4 );
            if ( !FightFlg && SlaveCore->kDmgFlg == 4 )
            {
                SlaveCore->kDmgFlg = 0;
            }
        }
        SpdDown( 0.0f, 5.0f );
        break;
    case 3:
        HandAtk();
        break;
    case 4:
        LightAtk();
        SpdDown( 0.0f, 5.0f );
        break;
    case 5:
        MegidFlame();
        SpdDown( 0.0f, 5.0f );
        break;
    case 6:
        ThunderboltAtk();
        break;
    case 20:
        MagicBallAtk();
        break;
    case 21:
        HellE_Atk();
        break;
    case 22:
        BIGMegidFlame();
        break;
    case 23:
        Skill_Atk();
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
        switch ( actProccess )
        {
        case 0:
            LockPlayer( 0 );
            ccMenu->dummyTarget = this;
            ccMenu->cursolOff = 1;
            HP = SlaveCore->HP;
            DeadGp = 0;
            actProccess++;
            actCount = 0;
            ccSeOn3DNote( 192, pos, 48 );
            scFadeDef->EntryFlash3( 5, 5, 5, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
            ccSetBossBlurColor( bossBlur, 0x70808080 );
            ccSetBossBlurScale( bossBlur, 1.02f );
            ccSqFade( 0, 0, 30, 3 );
            QuakeVector[0] = 20.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 20.0f;
            break;
        case 1:
            actCount++;
            if ( actCount == 60 )
            {
                if ( DmgGp[0] )
                {
                    DmgGp[0]->ParticleKill();
                }
                if ( DmgGp[1] )
                {
                    DmgGp[1]->ParticleKill();
                }
                if ( DmgGp[2] )
                {
                    DmgGp[2]->ParticleKill();
                }
                if ( DmgGp[3] )
                {
                    DmgGp[3]->ParticleKill();
                }
            }
            if ( actCount == 11 )
            {
                TogetherCharPos( DeadSetPos, 1 );
            }
            if ( actCount < 11 )
            {
                DedDmgVec[0] += 5.0f;
            }
            if ( actCount > 134 )
            {
                DedDmgVec[0] += 1.0f;
                DedDmgVec[1] -= 0.5f;
            }
            if ( 1.0f < bossCam->Xrot * 100.0f )
            {
                bossCam->Xrot -= bossCam->Xrot / 20.0f;
            }
            DeadKyviaVoice();
            DeadKyviaCam();
            DeadKyviaRipus();
            DedDmgVec[2] -= 1.0f;
            DedDmgVec[1] += 4.0f;
            bossCam->QuakeCam( QuakeVector );
            if ( SlaveCore->HP >= maxHP )
            {
                SlaveCore->HP = maxHP;
                actProccess++;
                actCount = 0;
            }
            else
            {
                SlaveCore->HP += 20;
            }
            HP = SlaveCore->HP;
            break;
        case 2:
            if ( DeadGp )
            {
                DeadGp->ParticleKill();
            }
            DeadGp = 0;
            actProccess++;
            break;
        case 3:
            OnExit();
            UnlockPlayer();
            ccMenu->dummyTarget = 0;
            ccMenu->cursolOff = 0;
            break;
        }
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
}
#endif

/*
================
ccBossKyvia04::DeadKyviaVoice
================
*/
void ccBossKyvia04::DeadKyviaVoice()
{
    if ( actCount == 30 )
    {
        ccSeOn3DNote( 192, pos, 60 );
    }
    if ( actCount == 50 )
    {
        ccSeOn3DNote( 192, pos, 48 );
    }
    if ( actCount == 70 )
    {
        ccSeOn3DNote( 191, pos, 72 );
    }
    if ( actCount == 90 )
    {
        ccSeOn3DNote( 191, pos, 69 );
    }
    if ( actCount == 100 )
    {
        ccSeOn3DNote( 192, pos, 69 );
    }
    if ( actCount == 120 )
    {
        ccSeOn3DNote( 191, pos, 69 );
    }
    if ( actCount == 130 )
    {
        ccSeOn3DNote( 192, pos, 58 );
    }
    if ( actCount == 150 )
    {
        ccSeOn3DNote( 192, pos, 48 );
    }
    if ( actCount == 170 )
    {
        ccSeOn3DNote( 191, pos, 72 );
    }
    if ( actCount == 190 )
    {
        ccSeOn3DNote( 191, pos, 69 );
    }
    if ( actCount == 200 )
    {
        ccSeOn3DNote( 192, pos, 65 );
    }
    if ( actCount == 220 )
    {
        ccSeOn3DNote( 191, pos, 72 );
    }
    if ( actCount == 230 )
    {
        ccSeOn3DNote( 192, pos, 61 );
    }
    if ( actCount == 250 )
    {
        ccSeOn3DNote( 192, pos, 48 );
    }
    if ( actCount == 270 )
    {
        ccSeOn3DNote( 191, pos, 72 );
    }
    if ( actCount == 290 )
    {
        ccSeOn3DNote( 191, pos, 69 );
    }
    if ( actCount == 300 )
    {
        ccSeOn3DNote( 192, pos, 72 );
    }
    if ( actCount == 320 )
    {
        ccSeOn3DNote( 191, pos, 69 );
    }
    if ( actCount == 330 )
    {
        ccSeOn3DNote( 192, pos, 72 );
    }
}

/*
================
ccBossKyvia04::DeadKyviaCam
================
*/
void ccBossKyvia04::DeadKyviaCam()
{
    if ( actCount == 60 )
    {
        ccSetBossBlurColor( bossBlur, 0x50808080 );
        ccSetBossBlurScale( bossBlur, 1.02f );
        ccVu0ClearVector( LOffset );
        ccVu0ClearVector( MoveTransfer );
        sceVu0CopyVector( LOffset, pos );
        ccVu0ClearVector( Atk_vec );
        sceVu0UnitMatrix( Atk_mat );
        LOffset[1] -= 1050.0f;
        LOffset[2] += 1600.0f;
        Atk_vec[1] = -1200.0f;
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        Z = fabs( ccRandF( 1.0f ) );
        sceVu0RotMatrixZ( Atk_mat, Atk_mat, Z );
        sceVu0ApplyMatrix( Atk_vec, Atk_mat, Atk_vec );
        sceVu0AddVector( Atk_vec, LOffset, Atk_vec );
        bossCam->SetFreeCamPosView( Atk_vec, LOffset );
    }
    if ( actCount == 150 )
    {
        ccVu0ClearVector( LOffset );
        ccVu0ClearVector( MoveTransfer );
        sceVu0CopyVector( LOffset, pos );
        ccVu0ClearVector( Atk_vec );
        sceVu0UnitMatrix( Atk_mat );
        LOffset[1] -= 500.0f;
        LOffset[2] += 800.0f;
        Atk_vec[1] -= 2800.0f;
        Atk_vec[2] += 1000.0f;
        Z = -fabs( ccRandF( 1.0f ) );
        sceVu0RotMatrixZ( Atk_mat, Atk_mat, Z );
        sceVu0ApplyMatrix( Atk_vec, Atk_mat, Atk_vec );
        sceVu0AddVector( Atk_vec, LOffset, Atk_vec );
        bossCam->SetFreeCamPosView( Atk_vec, LOffset );
    }
    if ( actCount > 160 )
    {
        Atk_vec[2] += 8.0f;
        bossCam->SetFreeCamPosView( Atk_vec, LOffset );
    }
}

/*
================
ccBossKyvia04::DeadKyviaRipus
================
*/
void ccBossKyvia04::DeadKyviaRipus()
{
    float OffSet[4];
    float GpPos[4];
    ccParticleGenerator *gp;

    if ( actCount == 30 )
    {
        ccVu0ClearVector( OffSet );
        OffSet[1] = -700.0f;
        OffSet[2] = 1500.0f;
        sceVu0AddVector( GpPos, OffSet, pos );
        gp = new ccParticleGenerator( &KyviaGenerator[12], &KyviaGeneratorForceField[21], &KyviaGeneratorForceField[20], 0, 0 );
        sceVu0CopyVector( gp->pos, GpPos );
        gp->distSW = 0;
        startParticleGenerator( gp );
    }
    if ( actCount == 50 )
    {
        ccVu0ClearVector( OffSet );
        OffSet[1] = -700.0f;
        OffSet[2] = 1500.0f;
        sceVu0AddVector( GpPos, OffSet, pos );
        gp = new ccParticleGenerator( &KyviaGenerator[13], &KyviaGeneratorForceField[2], 0, 0, 0 );
        sceVu0CopyVector( gp->pos, GpPos );
        gp->distSW = 0;
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &KyviaGenerator[14], &KyviaGeneratorForceField[2], 0, 0, 0 );
        sceVu0CopyVector( gp->pos, GpPos );
        gp->distSW = 0;
        startParticleGenerator( gp );
    }
    if ( actCount == 170 )
    {
        ccVu0ClearVector( OffSet );
        OffSet[1] = -700.0f;
        OffSet[2] = 1500.0f;
        sceVu0AddVector( GpPos, OffSet, pos );
        gp = new ccParticleGenerator( &KyviaGenerator[15], &KyviaGeneratorForceField[22], 0, 0, 0 );
        sceVu0CopyVector( gp->pos, GpPos );
        gp->distSW = 0;
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &KyviaGenerator[16], &KyviaGeneratorForceField[21], &KyviaGeneratorForceField[20], 0, 0 );
        sceVu0CopyVector( gp->pos, GpPos );
        gp->distSW = 0;
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &KyviaGenerator[16], &KyviaGeneratorForceField[20], 0, 0, 0 );
        sceVu0CopyVector( gp->pos, GpPos );
        gp->distSW = 0;
        startParticleGenerator( gp );
    }
}

/*
================
ccBossKyvia04::Move
================
*/
void ccBossKyvia04::Move()
{
    float spd;

    ccTransPosW2P( posP, pos );
    spd = moveSpd;
    if ( spd != 0.0f )
    {
        posP[0] += spd * sinf( moveDirc );
        posP[1] -= spd * cosf( moveDirc );
    }
    sceVu0AddVector( posP, posP, moveVector );
    ccTransPosP2W( pos, posP );
    bodyHit.SetHitSW( bodyHitSW );
    if ( bodyHitSW )
    {
        sceVu0CopyVector( bodyHit.pos, pos );
        if ( bodyHit.CollisionDetection() )
        {
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
        }
    }
}

/*
================
ccBossKyvia04::Main
================
*/
void ccBossKyvia04::Main()
{
    int i;
    ccChar *ch;

    if ( !exit )
    {
        CalcReal( 0 );
        CalcTargetInfo();
        ccTransPosW2P( centerPosP, centerPos );
        centerDist = ccGetDist( posP, centerPosP );
        centerDirc = ccGetDirc( posP, centerPosP );
        if ( lockPlayer )
        {
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) )
                {
                    ch->EntryAffect( this, 5, 32767, 0, 0 );
                }
            }
            if ( _IsReserveForbidMenu( 1 ) )
            {
                if ( ccMenu->forbid == 0 )
                {
                    if ( ccMenu->CheckMenuType() == -1 )
                    {
                        ccMenu->Forbid();
                        if ( bReserveForbidChatExcept )
                        {
                            ccMenu->forbidChatExcept = 1;
                        }
                        bReserveForbidMenu = 0;
                        bReserveForbidChatExcept = 0;
                    }
                }
            }
        }
        else
        {
            if ( _IsReserveForbidMenu( -1 ) )
            {
                if ( ccMenu->CheckMenuType() == -1 )
                {
                    ccMenu->forbid = 0;
                    ccMenu->forbidChatExcept = 0;
                    bReserveForbidMenu = 0;
                    bReserveForbidChatExcept = 0;
                }
            }
        }
        if ( stop )
        {
            stopCount++;
            if ( stopCount > 60 )
            {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0;
        }
        else
        {
            stopCount = 0;
        }
        Think();
        Action();
        Move();
        if ( bossCam )
        {
            if ( bossCamSW )
            {
                bossCam->CamMain();
            }
        }
        if ( stageSW )
        {
            DrawStageEffect();
        }
        if ( drawSW )
        {
            PreDrawAnm();
            Draw();
            DrawAfterImages();
        }
        if ( effSW )
        {
            DrawBossEffect();
        }
        Slave();
        condition.hold = 0;
    }
}

/*
================
ccBossKyvia04::Think
================
*/
void ccBossKyvia04::Think()
{
    if ( WallGpFlg )
    {
        InitWallGpStart();
    }
    AFcou++;
    if ( AFcou > AFtiming )
    {
        AFcou = 0;
    }
    CheckDiscMove();
    DeadCheck();
    switch ( actNum )
    {
    case 0:
        if ( !checkPartyAnnihilation() && !compulsionGameOver )
        {
            if ( FightFlg )
            {
                KyviaSwitchActionPattern();
            }
            else
            {
                SwitchActionPattern();
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 20:
    case 21:
    case 22:
    case 23:
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
}

/*
================
ccBossKyvia04::InitWallGpStart
================
*/
void ccBossKyvia04::InitWallGpStart()
{
    int Num;
    float Setpos[4];
    float Offset[4];

    Num = 0;
    // retail stores this before the loop; the loop's first statement clears the vector
    Offset[2] = 30.0f;
    for ( ; Num < 3; Num++ )
    {
        ccVu0ClearVector( Offset );
        sceVu0AddVector( Setpos, CoreAppearPos[Num], Offset );
        CoreAppGp[Num] = new ccParticleGenerator( &KyviaGenerator[10], &KyviaGeneratorForceField[16], 0, 0, 0 );
        sceVu0CopyVector( CoreAppGp[Num]->pos, Setpos );
        CoreAppGp[Num]->SetDistSW( 0 );
        startParticleGenerator( CoreAppGp[Num] );
        CoreAppGp2[Num] = new ccParticleGenerator( &KyviaGenerator[9], &KyviaGeneratorForceField[15], &KyviaGeneratorForceField[17], 0, 0 );
        sceVu0CopyVector( CoreAppGp2[Num]->pos, Setpos );
        CoreAppGp2[Num]->SetDistSW( 0 );
        startParticleGenerator( CoreAppGp2[Num] );
        WallGp[Num] = 0;
        WallGp2[Num] = 0;
        sceVu0AddVector( Setpos, WallPos[Num], Offset );
        WallGp[Num] = new ccParticleGenerator( &KyviaGenerator[11], &KyviaGeneratorForceField[18], &KyviaGeneratorForceField[6], 0, 0 );
        sceVu0CopyVector( WallGp[Num]->pos, WallPos[Num] );
        sceVu0CopyVector( WallGp[Num]->pos2, WallPos2[Num] );
        WallGp[Num]->SetDistSW( 0 );
        startParticleGenerator( WallGp[Num] );
        Offset[2] = 60.0f;
        sceVu0AddVector( Setpos, WallPos[Num], Offset );
        WallGp2[Num] = new ccParticleGenerator( &KyviaGenerator[18], &KyviaGeneratorForceField[18], &KyviaGeneratorForceField[6], 0, 0 );
        WallGp2[Num]->SetDistSW( 0 );
        sceVu0CopyVector( WallGp2[Num]->pos, Setpos );
        sceVu0AddVector( Setpos, WallPos2[Num], Offset );
        sceVu0CopyVector( WallGp2[Num]->pos2, Setpos );
        startParticleGenerator( WallGp2[Num] );
    }
    Num = 3;
    ccVu0ClearVector( Offset );
    sceVu0AddVector( Setpos, CoreAppearPos[3], Offset );
    CoreAppGp[Num] = new ccParticleGenerator( &KyviaGenerator[23], &KyviaGeneratorForceField[16], 0, 0, 0 );
    sceVu0CopyVector( CoreAppGp[Num]->pos, Setpos );
    CoreAppGp[Num]->SetDistSW( 0 );
    startParticleGenerator( CoreAppGp[Num] );
    CoreAppGp2[Num] = new ccParticleGenerator( &KyviaGenerator[24], &KyviaGeneratorForceField[20], &KyviaGeneratorForceField[7], &KyviaGeneratorForceField[17], 0 );
    sceVu0CopyVector( CoreAppGp2[Num]->pos, Setpos );
    CoreAppGp2[Num]->SetDistSW( 0 );
    startParticleGenerator( CoreAppGp2[Num] );
    sceVu0AddVector( Setpos, CoreAppearPos[3], Offset );
    WallGp[Num] = new ccParticleGenerator( &KyviaGenerator[25], &MissileSmokeForceField[17], 0, 0, 0 );
    sceVu0CopyVector( WallGp[Num]->pos, Setpos );
    WallGp[Num]->SetDistSW( 0 );
    startParticleGenerator( WallGp[Num] );
    Offset[2] = 100.0f;
    sceVu0AddVector( Setpos, CoreAppearPos[3], Offset );
    WallGp2[Num] = new ccParticleGenerator( &KyviaGenerator[26], &KyviaGeneratorForceField[20], &KyviaGeneratorForceField[7], &KyviaGeneratorForceField[9], 0 );
    WallGp2[Num]->SetDistSW( 0 );
    sceVu0CopyVector( WallGp2[Num]->pos, Setpos );
    sceVu0AddVector( Setpos, WallPos2[Num], Offset );
    sceVu0CopyVector( WallGp2[Num]->pos2, Setpos );
    startParticleGenerator( WallGp2[Num] );
    for ( Num = 1; Num < 4; Num++ )
    {
        if ( WallGp[Num] )
        {
            WallGp[Num]->SetPause( 1 );
        }
        if ( WallGp2[Num] )
        {
            WallGp2[Num]->SetPause( 1 );
        }
        CoreAppGp[Num]->SetPause( 1 );
        CoreAppGp2[Num]->SetPause( 1 );
    }
    WallGpFlg = 0;
}

/*
================
ccBossKyvia04::DeadCheck
================
*/
void ccBossKyvia04::DeadCheck()
{
    if ( FightFlg && LiveFlg && SlaveCore->HP == 0 && !checkPartyAnnihilation() && !compulsionGameOver )
    {
        ccClearSpcCondition();
        ChangeAction( 14, 2, 4 );
        LiveFlg = 0;
    }
}

/*
================
ccBossKyvia04::KyviaSwitchActionPattern
================
*/
#ifdef NON_MATCHING // 004d3f00 KyviaSwitchActionPattern__13ccBossKyvia04Fv OPEN: 11 of 203 words, register/schedule: t0/t1 swapped
void ccBossKyvia04::KyviaSwitchActionPattern()
{
    short KyviaAct;

    KyviaAct = SlaveCore->kAtkFlg;
    if ( KyviaAct == 2 )
    {
        CheckDmgSmokeEff();
    }
    else if ( KyviaAct == 1 )
    {
        ChangeAction( 1, 0, 4 );
        SlaveCore->kAtkFlg = 3;
    }
    else if ( KyviaAct == 3 )
    {
        SlaveCore->kAtkFlg = 2;
    }
    else if ( SlaveCore->kDmgFlg == 4 )
    {
        if ( actNum != 2 && actNum != 1 )
        {
            ChangeAction( 2, 0, 4 );
        }
        SlaveCore->kDmgFlg = 0;
        SlaveCore->ChangeAction( 0, 0, 4 );
    }
    if ( KyviaAct == 2 )
    {
        switch ( AtkPatMode )
        {
        case 1:
            AtkPatMode++;
            ChangeAction( 20, 0, 4 );
            break;
        case 2:
            AtkPatMode++;
            ChangeAction( 23, 0, 4 );
            break;
        case 3:
            AtkPatMode++;
            ChangeAction( 4, 0, 4 );
            break;
        case 4:
            AtkPatMode++;
            ChangeAction( 21, 0, 4 );
            break;
        case 5:
            ChangeAction( 22, 0, 4 );
            AtkPatMode = 1;
            break;
        }
        SlaveCore->kAtkFlg = 0;
    }
}
#endif

/*
================
ccBossKyvia04::SwitchActionPattern
================
*/
void ccBossKyvia04::SwitchActionPattern()
{
    SwitchDeadCheck();
    if ( SlaveCore->kAtkFlg == 2 && SlaveCore->CoreState == 0 )
    {
        switch ( AtkPatMode )
        {
        case 1:
            switch ( DiscLV )
            {
            case 1:
                ChangeAction( 3, 0, 4 );
                break;
            case 2:
                ChangeAction( 3, 0, 4 );
                break;
            case 3:
                ChangeAction( 20, 0, 4 );
                break;
            case 4:
                ChangeAction( 20, 0, 4 );
                break;
            }
            AtkPatMode++;
            break;
        case 2:
            switch ( DiscLV )
            {
            case 1:
                ChangeAction( 6, 0, 4 );
                ThunderType = 0;
                break;
            case 2:
                ChangeAction( 6, 0, 4 );
                ThunderType = 1;
                break;
            case 3:
                ChangeAction( 6, 0, 4 );
                ThunderType = 2;
                break;
            case 4:
                break;
            }
            AtkPatMode++;
            break;
        case 3:
            switch ( DiscLV )
            {
            case 1:
                ChangeAction( 6, 0, 4 );
                ThunderType = 0;
                break;
            case 2:
                ChangeAction( 20, 0, 4 );
                break;
            case 3:
                ChangeAction( 21, 0, 4 );
                break;
            case 4:
                break;
            }
            AtkPatMode = 1;
            break;
        case 4:
            ChangeAction( 20, 0, 4 );
            AtkPatMode = 2;
            break;
        }
        SlaveCore->kAtkFlg = 0;
    }
}

/*
================
ccBossKyvia04::SwitchDeadCheck
================
*/
#ifdef NON_MATCHING // 004d4600 SwitchDeadCheck__13ccBossKyvia04Fv OPEN: 11 of 76 words, register/schedule: t0/t1 swapped
void ccBossKyvia04::SwitchDeadCheck()
{
    if ( SlaveCore->kAtkFlg == 2 )
    {
        CheckDmgSmokeEff();
    }
    else if ( SlaveCore->kAtkFlg == 1 )
    {
        ChangeAction( 1, 0, 4 );
        SlaveCore->kAtkFlg = 3;
    }
    else if ( SlaveCore->kAtkFlg == 3 )
    {
        SlaveCore->kAtkFlg = 2;
    }
    else if ( SlaveCore->kDmgFlg == 4 )
    {
        // the original's condition is always true
        if ( actNum != 2 || actNum != 1 )
        {
            ChangeAction( 2, 0, 4 );
        }
        SlaveCore->kDmgFlg = 0;
    }
}
#endif

/*
================
ccBossKyvia04::CheckDiscMove
================
*/
void ccBossKyvia04::CheckDiscMove()
{
    int flg;

    sceVu0CopyVector( DiscPos, plw.pw->pos );
    if ( StFlg == 1 )
    {
        flg = CheckCorePoint();
        if ( flg == 1 )
        {
            WaitDiscCount++;
            if ( WaitDiscCount == 1 )
            {
                ChangeAction( 0, 0, 4 );
                scFadeDef->EntryFlash3( 10, 5, 10, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                LockPlayer( 0 );
                if ( DiscLV > CoreLvCount )
                {
                    CoreAppGp[CoreLvCount]->ParticleKill();
                    CoreAppGp2[CoreLvCount]->ParticleKill();
                    CoreAppGp[CoreLvCount] = 0;
                    CoreAppGp2[CoreLvCount] = 0;
                }
            }
            if ( WaitDiscCount == 20 )
            {
                TogetherCharPos( CoreAppearPos[DiscLV - 1], 0 );
            }
            if ( DiscMaxLV > CoreLvCount + 1 && WaitDiscCount == 30 )
            {
                StFlg = 0;
                WaitDiscCount = 0;
                EntrySlave( 0, 1 );
                MaxHP = SlaveCore->maxHP;
                SwitchHp = MaxHP / 5;
                UnlockPlayer();
                SwitchGateOFF( DiscLV );
            }
            if ( KyviaScene() )
            {
                StFlg = 0;
                WaitDiscCount = 0;
                FightFlg = 1;
                SlaveCore->SetCoreBaseParam( 5, -1 );
                EntrySlave( 0, 1 );
                MaxHP = SlaveCore->maxHP;
                SwitchHp = MaxHP / 5;
                actAnmTbl = Kyvia04AnmTbl_EX;
                ChangeAction( 0, 0, 4 );
                UnlockPlayer();
            }
        }
    }
    else if ( SlaveCore->DeadFlg && DiscLV < DiscMaxLV )
    {
        WaitDiscCount++;
        switch ( WaitDiscCount )
        {
        case 1:
            SwitchGateON( DiscLV );
            StFlg = 1;
            DiscLV++;
            WaitDiscCount = 0;
            AtkPatMode = 1;
            break;
        }
    }
}

/*
================
ccBossKyvia04::KyviaScene
================
*/
int ccBossKyvia04::KyviaScene()
{
    float cView[4];
    float cPos[4];
    float OffSetPos[4];
    float dummypos[4];

    if ( WaitDiscCount % 40 == 0 )
    {
        ccSeOn( 232 );
    }
    if ( WaitDiscCount == 10 )
    {
        SwitchGateOFF( DiscLV );
    }
    if ( WaitDiscCount == 30 )
    {
        ccDummyPosChunk *dmy;

        ccVu0ClearVector( OffSetPos );
        ccVu0ClearVector( dummypos );
        ccVu0ClearVector( cView );
        ccVu0ClearVector( cPos );
        OffSetPos[1] = -700.0f;
        OffSetPos[2] = 1100.0f;
        dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_marker01", 0 );
        sceVu0AddVector( dummypos, dummypos, OffSetPos );
        dummypos[3] = 1.0f;
        sceVu0CopyVector( cView, dummypos );
        ccVu0ClearVector( OffSetPos );
        OffSetPos[1] = -2000.0f;
        OffSetPos[2] = 100.0f;
        sceVu0AddVector( cPos, cView, OffSetPos );
        ccSetBossBlurScale( bossBlur, 1.02f );
        ccSetBossBlurColor( bossBlur, ExARGB );
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        bossCam->SetFreeCamPosView( cPos, cView );
    }
    if ( WaitDiscCount >= 40 )
    {

        ccVu0ClearVector( OffSetPos );
        ccVu0ClearVector( cPos );
        sceVu0CopyVector( cPos, bossCam->CamPos );
        if ( WaitDiscCount < 155 )
        {
            OffSetPos[1] = 5.0f;
        }
        else
        {
            OffSetPos[1] = 3.0f;
        }
        sceVu0AddVector( cPos, cPos, OffSetPos );
        if ( bossCam->ResetFlg == 5 )
        {
            sceVu0CopyVector( bossCam->CamPos, cPos );
        }
    }
    if ( WaitDiscCount == 155 )
    {
        ccParticleGenerator *gp;
        ccDummyPosChunk *dmy;

        ccVu0ClearVector( OffSetPos );
        ccVu0ClearVector( dummypos );
        ccVu0ClearVector( cView );
        ccVu0ClearVector( cPos );
        OffSetPos[1] = -700.0f;
        OffSetPos[2] = 1100.0f;
        dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_marker01", 0 );
        sceVu0AddVector( dummypos, dummypos, OffSetPos );
        dummypos[3] = 1.0f;
        gp = new ccParticleGenerator( &KyviaGenerator[27], &KyviaGeneratorForceField[7], &KyviaGeneratorForceField[25], 0, 0 );
        sceVu0CopyVector( gp->pos, dummypos );
        gp->distSW = 0;
        startParticleGenerator( gp );
        anm->SetAnm( ccsc, "ANM_ex04act0", 0 );
    }
    if ( WaitDiscCount == 280 )
    {
        ccSetBossBlurColor( bossBlur, DefaultARGB );
        bossCam->SetMode( 6, 0.0f, 0, 0 );
        return 1;
    }
    return 0;
}

/*
================
ccBossKyvia04::CheckDmgSmokeEff
================
*/
#ifdef NON_MATCHING // 004d4fd0 CheckDmgSmokeEff__13ccBossKyvia04Fv OPEN: 2 of 175 words, register/schedule: slt result lands in v0 in retail, at here
int ccBossKyvia04::CheckDmgSmokeEff()
{
    float mat[4][4];
    float DmgOffset[4];
    float dmy[4];
    int dmyProccess;

    dmyProccess = HpProccess + 1;
    if ( DiscLV != DiscMaxLV )
    {
        return -1;
    }
    if ( SlaveCore->HP <= MaxHP - SwitchHp * dmyProccess )
    {
        if ( DmgGp[HpProccess] != 0 )
        {
            return -1;
        }
    }
    else
    {
        return -1;
    }
    {
        ccVu0ClearVector( DmgOffset );
        ccVu0ClearVector( dmy );
        sceVu0UnitMatrix( mat );
        dmy[1] = -1100.0f;
        DmgOffset[1] = -fabs( ccRandF( 300.0f ) );
        sceVu0RotMatrixZ( mat, mat, fabs( ccRandF( 3.1415927f ) ) );
        sceVu0ApplyMatrix( DmgOffset, mat, DmgOffset );
        DmgOffset[2] += 1200.0f;
        sceVu0AddVector( DmgOffset, DmgOffset, pos );
        sceVu0AddVector( DmgOffset, DmgOffset, dmy );
        DmgGp[HpProccess] = new ccParticleGenerator( &KyviaDmgGenerator[0], &KyviaDmgGeneratorForceField[4], &KyviaDmgGeneratorForceField[1], 0, 0 );
        sceVu0CopyVector( DmgGp[HpProccess]->pos, DmgOffset );
        startParticleGenerator( DmgGp[HpProccess] );
        HpProccess++;
        return HpProccess;
    }
}
#endif

/*
================
ccBossKyvia04::KyviaRndTarget
================
*/
#ifdef NON_MATCHING // 004d5290 KyviaRndTarget__13ccBossKyvia04Fv OPEN: 33 of 81 words, register/schedule: retail has no nop at the exit of the Retake loop (bgtz s2 follows the loop at once); while/for/do forms and moving the search into the loop body leave the nop (same wall as ccBoss02::RndTarget)
ccChar *ccBossKyvia04::KyviaRndTarget()
{
    ccChar *target;
    int CharFlg;
    int Retake;
    int n;
    ccChar *pc;
    int num;

    Retake = 0;
    num = 0;
    for ( pc = cmndPcRoot; pc; pc = pc->cmndLink )
    {
        num++;
    }
    while ( 1 )
    {
        CharFlg = abs( ccRand() % 15 );
        target = SelectTarget( CharFlg, 999999.0f );
        if ( Retake > 0 && !target )
        {
            Retake--;
            ccInitRand();
            continue;
        }
        break;
    }
    if ( ( Retake <= 0 && !target ) || target->HP == 0 )
    {
        pc = cmndPcRoot;
        for ( n = 0; n < num; n++ )
        {
            if ( pc->HP > 0 )
            {
                return pc;
            }
            pc = pc->cmndLink;
        }
    }
    return target;
}
#endif

/*
================
ccBossKyvia04::CheckCorePoint
================
*/
int ccBossKyvia04::CheckCorePoint()
{
    if ( DiscLV >= CoreLvCount && 250.0f > ccGetDist( DiscPos, CoreAppearPos[CoreLvCount] ) )
    {
        return 1;
    }
    return 0;
}

/*
================
ccBossKyvia04::SwitchGateON
================
*/
void ccBossKyvia04::SwitchGateON( int gateNum )
{
    switch ( gateNum )
    {
    case 1:
            ( (EVENTAREAB8 *)worldman->eventmap )->HitDisable( 0 );
            WallGp[0]->SetPause( 1 );
            WallGp2[0]->SetPause( 1 );
            WallGp[1]->SetPause( 0 );
            WallGp2[1]->SetPause( 0 );
            CoreAppGp[1]->SetPause( 0 );
            CoreAppGp2[1]->SetPause( 0 );
        break;
    case 2:
            ( (EVENTAREAB8 *)worldman->eventmap )->HitDisable( 1 );
            WallGp[1]->SetPause( 1 );
            WallGp2[1]->SetPause( 1 );
            WallGp[2]->SetPause( 0 );
            WallGp2[2]->SetPause( 0 );
            CoreAppGp[2]->SetPause( 0 );
            CoreAppGp2[2]->SetPause( 0 );
        break;
    case 3:
            ( (EVENTAREAB8 *)worldman->eventmap )->HitDisable( 2 );
            WallGp[2]->SetPause( 1 );
            WallGp2[2]->SetPause( 1 );
            WallGp[3]->SetPause( 0 );
            if ( WallGp2[3] )
            {
                WallGp2[3]->SetPause( 0 );
            }
            CoreAppGp[3]->SetPause( 0 );
            CoreAppGp2[3]->SetPause( 0 );
        break;
    }
}

/*
================
ccBossKyvia04::SwitchGateOFF
================
*/
void ccBossKyvia04::SwitchGateOFF( int gateNum )
{
    switch ( gateNum )
    {
    case 2:
            ( (EVENTAREAB8 *)worldman->eventmap )->HitEnable( 0 );
            WallGp[0]->SetPause( 0 );
            WallGp2[0]->SetPause( 0 );
        break;
    case 3:
            ( (EVENTAREAB8 *)worldman->eventmap )->HitEnable( 1 );
            WallGp[1]->SetPause( 0 );
            WallGp2[1]->SetPause( 0 );
            WallGp[0]->ParticleKill();
            WallGp2[0]->ParticleKill();
        break;
    case 4:
            ( (EVENTAREAB8 *)worldman->eventmap )->HitEnable( 2 );
            WallGp[2]->SetPause( 0 );
            WallGp2[2]->SetPause( 0 );
            WallGp[1]->ParticleKill();
            WallGp2[1]->ParticleKill();
            WallGp[3]->ParticleKill();
            if ( WallGp2[3] )
            {
                WallGp2[3]->ParticleKill();
            }
        break;
    }
}

/*
================
ccBossKyvia04::TogetherCharPos
================
*/
void ccBossKyvia04::TogetherCharPos( float *Pos, int ExFlg )
{
    float Offset[4];
    float TempPos[4];
    float TogetPos[4];
    float Mat[4][4];
    float rot;
    unsigned char OnFlg = 0; // the debug info records it; nothing reads it
    int i;
    ccChar *ch;

    for ( i = 0; i < 3; i++ )
    {
        ch = ccPartyManager.memberChar[i];
        if ( ccCheckTarget( ch ) )
        {
            ccVu0ClearVector( Offset );
            sceVu0UnitMatrix( Mat );
            rot = ccRandF( fPI );
            if ( ExFlg == 0 )
            {
                Offset[1] = -150.0f;
            }
            else if ( ExFlg == 1 )
            {
                Offset[1] = 15.0f;
            }
            else if ( ExFlg == 2 )
            {
                Offset[1] = 15.0f;
            }
            sceVu0CopyVector( TogetPos, ch->pos );
            Pos[2] = TogetPos[2];
            sceVu0RotMatrixZ( Mat, Mat, rot );
            sceVu0ApplyMatrix( Offset, Mat, Offset );
            sceVu0AddVector( TempPos, Offset, Pos );
            sceVu0CopyVector( ch->pos, TempPos );
        }
    }
}

/*
================
ccBossKyvia04::KyviaMagicDamage
================
*/
int ccBossKyvia04::KyviaMagicDamage( float * )
{
    int i;
    ccChar *ch;
    int flg = 0; // the debug info records it; nothing reads it

    for ( i = 0; i < 3; i++ )
    {
        ch = ccPartyManager.memberChar[i];
        if ( ccCheckTarget( ch ) && ch->HP > 0 )
        {
            ccBossSkillDamage( CORE_THIS, ch, 38 );
        }
    }
    return 1;
}

/*
================
ccBossKyvia04::KyviaMagicalBallDamage
================
*/
int ccBossKyvia04::KyviaMagicalBallDamage( float *pos, int atkFlg )
{
    if ( atkFlg == 0 )
    {
        ccBossSkillDamage( CORE_THIS, pos, 42 );
    }
    else if ( atkFlg == 1 )
    {
        ccBossSkillDamage( CORE_THIS, pos, 43 );
    }
    else
    {
        if ( atkFlg == 2 )
        {
            KYVIATHIS->actProccess++;
            CORE_THIS->SetCoreState( 7 );
            KYVIATHIS->bossCam->SetMode( 4, 0.0f, 0, 0 );
            return 1;
        }
    }
    return 0;
}

/*
================
ccBossKyvia04::Kyvia_HellE_Damage
================
*/
#ifdef NON_MATCHING // 004d5c00 Kyvia_HellE_Damage__13ccBossKyvia04FP6ccChar OPEN: 6 of 90 words, register/schedule: retail holds the clamped Damage in a0 (move a0,v0 after dptoli) where ours keeps v0; the permuter reaches 0 only through the dead store actProccess = ( Damage = 5 ), a fakematch
void ccBossKyvia04::Kyvia_HellE_Damage( ccChar *target )
{
    int i;
    int Damage;
    ccChar *ch;

    for ( i = 0; i < 3; i++ )
    {
        ch = ccPartyManager.memberChar[i];
        if ( ccCheckTarget( ch ) && ch->HP > 0 )
        {
            if ( ch == target )
            {
                Damage = ch->HP * 0.8;
            }
            else
            {
                Damage = ch->HP * 0.4;
            }
            if ( Damage <= 400 )
            {
                Damage = 400;
            }
            ch->EntryAffect( KYVIATHIS, 1, Damage, 0, 0 );
        }
    }
    KYVIATHIS->actProccess = 5;
}
#endif

/*
================
ccBossKyvia04::SetBPos
================
*/
void ccBossKyvia04::SetBPos()
{
    sceVu0CopyVector( LPoint[0], DiscPos );
    sceVu0CopyVector( LPoint[1], DiscPos );
    sceVu0CopyVector( LPoint[2], DiscPos );
    sceVu0CopyVector( LPoint[3], DiscPos );
    sceVu0CopyVector( LPoint[4], DiscPos );
    sceVu0CopyVector( LPoint[5], DiscPos );
    LPoint[0][0] += ccRandF( 700.0f );
    LPoint[1][0] += ccRandF( 650.0f );
    LPoint[2][0] += ccRandF( 520.0f );
    LPoint[3][0] += ccRandF( 500.0f );
    LPoint[4][0] += ccRandF( 750.0f );
    LPoint[5][0] += ccRandF( 650.0f );
    LPoint[0][1] += ccRandF( 400.0f );
    LPoint[1][1] += ccRandF( 450.0f );
    LPoint[2][1] += ccRandF( 590.0f );
    LPoint[3][1] += ccRandF( 300.0f );
    LPoint[4][1] += ccRandF( 550.0f );
    LPoint[5][1] += ccRandF( 400.0f );
    LPoint[0][2] += ccRandF( 340.0f ) + 300.0f;
    LPoint[1][2] += ccRandF( 350.0f ) + 300.0f;
    LPoint[2][2] += ccRandF( 390.0f ) + 300.0f;
    LPoint[3][2] += fabs( ccRandF( 300.0f ) ) + 100.0;
    LPoint[4][2] += fabs( ccRandF( 550.0f ) ) + 100.0;
    LPoint[5][2] += fabs( ccRandF( 400.0f ) ) + 100.0;
}

/*
================
ccBossKyvia04::HandAtk
================
*/
void ccBossKyvia04::HandAtk()
{
    int view;
    int i;
    ccChar *ch;
    float tmpPOS[4];
    float mat[4][4];

    switch ( actProccess )
    {
    case 0:
        if ( !FightFlg )
        {
            if ( SlaveCore->CoreState == 0 && SlaveCore->GetActNum() != 0 )
            {
                SlaveCore->SetCoreState( 8 );
                actProccess++;
                ccStartBossBlur( bossBlur );
                ccSetBossBlurColor( bossBlur, DefaultARGB );
                LockPlayer( 0 );
            }
        }
        else
        {
            actProccess++;
            ccStartBossBlur( bossBlur );
            ccSetBossBlurColor( bossBlur, DefaultARGB );
            LockPlayer( 0 );
        }
        break;
    case 1:
        if ( !FightFlg )
        {
            if ( SlaveCore->CoreState == 6 )
            {
                actProccess++;
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 2:
        switch ( DiscLV )
        {
        case 1:
            bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
            break;
        case 2:
            bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
            break;
        case 3:
            bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
            break;
        }
        actProccess++;
        break;
    case 3:
        if ( bossCam )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 4:
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( tmpPOS );
        cameraGetPos( tesPOS, camID );
        cameraGetRot( tesDIRC, camID );
        tmpPOS[0] = 0.0f;
        tmpPOS[1] = -2900.0f;
        tmpPOS[2] = -300.0f;
        sceVu0RotMatrixZ( mat, mat, tesDIRC[2] );
        sceVu0ApplyMatrix( tmpPOS, mat, tmpPOS );
        tesDIRC[0] = 0.0f;
        tesDIRC[1] = 0.0f;
        tesDIRC[2] -= 3.1415927f;
        if ( tesDIRC[2] > 3.1415927f )
        {
            tesDIRC[2] -= 6.2831855f;
        }
        if ( tesDIRC[2] < -3.1415927f )
        {
            tesDIRC[2] += 6.2831855f;
        }
        sceVu0AddVector( tesPOS, tesPOS, tmpPOS );
        anmw->SetMatrix_PosRotZYX( tesPOS, tesDIRC );
        actProccess++;
        ccVu0ClearVector( SndPOS_L );
        ccVu0ClearVector( SndPOS_R );
        SndPOS_L[0] = -500.0f;
        SndPOS_R[0] = 500.0f;
        sceVu0ApplyMatrix( SndPOS_L, mat, SndPOS_L );
        sceVu0ApplyMatrix( SndPOS_R, mat, SndPOS_R );
        sceVu0AddVector( SndPOS_L, tesPOS, SndPOS_L );
        sceVu0AddVector( SndPOS_R, tesPOS, SndPOS_R );
        ccSeOn3DNote( 40, pos, 60 );
        break;
    case 5:
        if ( AFcou == AFtiming )
        {
            EntryAfterImageAnm( anmw, tesPOS, tesDIRC, &t );
        }
        if ( DiscLV != DiscMaxLV )
        {
            QuakeVector[0] = 30.0f;
            QuakeVector[1] = 40.0f;
            QuakeVector[2] = 60.0f;
        }
        else
        {
            QuakeVector[0] = 20.0f;
            QuakeVector[1] = 30.0f;
            QuakeVector[2] = 40.0f;
        }
        if ( anmw->frameNow == 20 )
        {
            ccSeOn3DNote( 206, SndPOS_R, 68 );
        }
        if ( anmw->frameNow == 12 )
        {
            ccSeOn3DNote( 206, SndPOS_L, 68 );
        }
        view = anmw->AnimateForward();
        DrawParts( anmw, 0 );
        if ( anmw->frameNow == 48 )
        {
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && ch->HP > 0 )
                {
                    ccBossSkillDamage( CORE_THIS, ch, 44 );
                }
            }
            ccSeOn3DNote( 56, DiscPos, 72 );
        }
        if ( bossCam )
        {
            bossCam->QuakeCam( QuakeVector );
        }
        if ( view )
        {
            if ( bossCam )
            {
                bossCam->SetMode( 4, 0.0f, 0, 0 );
            }
            SlaveCore->SetCoreState( 7 );
            anmw->SetAnm( ccsc, "ANM_ex0batc0", 0 );
            actProccess++;
        }
        break;
    case 6:
        if ( bossCam )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
                ccSetBossBlurColor( bossBlur, DefaultARGB );
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 7:
        if ( !FightFlg )
        {
            if ( SlaveCore->FadeCheck() )
            {
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
        }
        else
        {
            SlaveCore->EndFadeEX();
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
        }
        break;
    }
}

/*
================
ccBossKyvia04::LightAtk
================
*/
void ccBossKyvia04::LightAtk()
{
    int charNum;
    int Rnd;
    int i;
    ccChar *ch;
    float vec[4];
    float TogetPos[4];

    switch ( actProccess )
    {
    case 0:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->CoreState == 0 )
            {
                ccVu0ClearVector( LOffset );
                ccVu0ClearVector( MoveTransfer );
                sceVu0CopyVector( LOffset, pos );
                LOffset[1] -= 550.0f;
                LOffset[2] += 1350.0f;
                if ( SlaveCore->GetActNum() != 0 )
                {
                    SlaveCore->SetCoreState( 8 );
                    actProccess++;
                    bossCam->SetMode( 5, 0.0f, 0, 0 );
                    ccVu0ClearVector( Atk_vec );
                    sceVu0UnitMatrix( Atk_mat );
                    Atk_vec[1] = -550.0f;
                    Z = ccRandF( 0.5f );
                    sceVu0RotMatrixZ( Atk_mat, Atk_mat, Z );
                    sceVu0ApplyMatrix( Atk_vec, Atk_mat, Atk_vec );
                    sceVu0AddVector( Atk_vec, LOffset, Atk_vec );
                    bossCam->SetFreeCamPosView( Atk_vec, LOffset );
                    LockPlayer( 0 );
                }
                ccStartBossBlur( bossBlur );
                ccSetBossBlurColor( bossBlur, ExARGB );
            }
        }
        else
        {
            ccVu0ClearVector( LOffset );
            ccVu0ClearVector( MoveTransfer );
            sceVu0CopyVector( LOffset, pos );
            LOffset[1] -= 800.0f;
            LOffset[2] += 1650.0f;
            actProccess++;
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            ccVu0ClearVector( Atk_vec );
            sceVu0UnitMatrix( Atk_mat );
            Atk_vec[1] = -550.0f;
            Z = ccRandF( 0.2f );
            sceVu0RotMatrixZ( Atk_mat, Atk_mat, Z );
            sceVu0ApplyMatrix( Atk_vec, Atk_mat, Atk_vec );
            sceVu0AddVector( Atk_vec, LOffset, Atk_vec );
            bossCam->SetFreeCamPosView( Atk_vec, LOffset );
            ccStartBossBlur( bossBlur );
            ccSetBossBlurColor( bossBlur, ExARGB );
            ccVu0ClearVector( TogetPos );
            TogetPos[0] = 17.0f;
            TogetPos[1] = -1598.0f;
            TogetPos[2] = 1000.0f;
            TogetherCharPos( TogetPos, 2 );
            LockPlayer( 0 );
        }
        break;

    case 1:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->CoreState == 6 )
            {
                actProccess++;
                ccVu0ClearVector( Atk_vec );
                Atk_vec[1] = -350.0f;
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 10.0f;
            }
        }
        else
        {
            actProccess++;
            ccVu0ClearVector( Atk_vec );
            Atk_vec[1] = -350.0f;
            QuakeVector[0] = 10.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 30.0f;
        }
        break;
    case 2:
        actProccess++;
        this->gp = new ccParticleGenerator( &KyviaGenerator[0], &KyviaGeneratorForceField[0], 0, 0, 0 );
        sceVu0CopyVector( this->gp->pos, LOffset );
        this->gp->SetDistSW( 0 );
        startParticleGenerator( this->gp );
        charNum = 0;
        for ( i = 0; i < 3; i++ )
        {
            ch = ccPartyManager.memberChar[i];
            if ( ccCheckTarget( ch ) && ch->HP > 0 )
            {
                sceVu0CopyVector( LChar[charNum], ch->pos );
                charNum++;
            }
        }
        SetBPos();
        switch ( 3 - charNum )
        {
        case 1:
            Rnd = ccRand() % 2;
            if ( Rnd != 0 )
            {
                sceVu0CopyVector( LChar[2], LChar[0] );
            }
            else
            {
                sceVu0CopyVector( LChar[2], LChar[1] );
            }
            break;
        case 2:
            sceVu0CopyVector( LChar[1], LChar[0] );
            sceVu0CopyVector( LChar[2], LChar[0] );
            break;
        }
        AddTime = 0.04f;
        SubBtime = -AddTime * 1.5;
        Btime = 0.0f;
        ccSeOn3DNote( 191, pos, 60 );
        break;
    case 3:
    {
        ccParticleGenerator *gp;
        float TogetPos[4];
        float xrot = 0.35f;

        bossCam->QuakeCam( QuakeVector );
        if ( actCount++ == 40 )
        {
            actCount = 0;
            actProccess++;
            sceVu0RotMatrixX( Atk_mat, Atk_mat, xrot );
            ccVu0ClearVector( TogetPos );
            TogetPos[0] = 17.0f;
            TogetPos[1] = -1598.0f;
            TogetPos[2] = 1000.0f;
            gp = new ccParticleGenerator( &KyviaGenerator[19], &KyviaGeneratorForceField[25], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, TogetPos );
            gp->SetDistSW( 0 );
            startParticleGenerator( gp );
        }
        break;
    }
    case 4:
    {
        float dmyview[4];
        int Zmove = 2000;
        int ff = 450;
        float Len;

        Len = Zmove - fabs( MoveTransfer[1] );
        if ( Len > 8.0f )
        {
            MoveTransfer[1] += Len / 4.0f * -1.0f;
        }
        sceVu0CopyVector( dmyview, LOffset );
        dmyview[2] -= ff;
        sceVu0ApplyMatrix( vec, Atk_mat, MoveTransfer );
        sceVu0AddVector( vec, vec, Atk_vec );
        sceVu0AddVector( vec, LOffset, vec );
        bossCam->SetFreeCamPosView( vec, dmyview );
        if ( actCount++ == 30 )
        {
            ccParticleGenerator *gp;

            actProccess++;
            gp = new ccParticleGenerator( &KyviaGenerator[7], &KyviaGeneratorForceField[10], &KyviaGeneratorForceField[11], 0, 0 );
            sceVu0CopyVector( gp->pos, LOffset );
            gp->SetDistSW( 0 );
            startParticleGenerator( gp );
            ccSeOn3DNote( 192, pos, 60 );
            ccSeOn3DNote( 61, pos, 48 );
            for ( i = 0; i < 3; i++ )
            {
                Bgp[i] = 0;
                Bgp2[i] = 0;
                sceVu0CopyVector( LBpos[i], LOffset );
                sceVu0CopyVector( LBposSub[i], LOffset );
                Bgp[i] = new ccParticleGenerator( &KyviaGenerator[5], &KyviaGeneratorForceField[1], 0, 0, 0 );
                Bgp[i]->SyncPos( LBpos[i] );
                Bgp[i]->SetDistSW( 0 );
                startParticleGenerator( Bgp[i] );
                Bgp2[i] = new ccParticleGenerator( &KyviaGenerator[5], &KyviaGeneratorForceField[8], 0, 0, 0 );
                Bgp2[i]->SyncPos( LBposSub[i] );
                Bgp2[i]->SetDistSW( 0 );
                startParticleGenerator( Bgp2[i] );
                actCount = 0;
            }
        }
        break;
    }
    case 5:
        if ( actCount++ < 10 )
        {
            bossCam->QuakeCam( QuakeVector );
        }
        if ( Btime > 1.0f )
        {
            timeMode++;
            if ( timeMode == 3 )
            {
                AddTime = 2.0f * AddTime;
            }
            Btime = 0.0f;
            SubBtime = -AddTime * 1.5;
        }
        switch ( timeMode )
        {
        case 1:
            SplinePoint( LBpos[0], LOffset, LOffset, LPoint[0], LPoint[3], Btime );
            SplinePoint( LBpos[1], LOffset, LOffset, LPoint[1], LPoint[4], Btime );
            SplinePoint( LBpos[2], LOffset, LOffset, LPoint[2], LPoint[5], Btime );
            if ( SubBtime > 0.0f )
            {
                SplinePoint( LBposSub[0], LOffset, LOffset, LPoint[0], LPoint[3], SubBtime );
                SplinePoint( LBposSub[1], LOffset, LOffset, LPoint[1], LPoint[4], SubBtime );
                SplinePoint( LBposSub[2], LOffset, LOffset, LPoint[2], LPoint[5], SubBtime );
            }
            break;
        case 2:
            SplinePoint( LBpos[0], LOffset, LPoint[0], LPoint[3], LChar[0], Btime );
            SplinePoint( LBpos[1], LOffset, LPoint[1], LPoint[4], LChar[1], Btime );
            SplinePoint( LBpos[2], LOffset, LPoint[2], LPoint[5], LChar[2], Btime );
            if ( SubBtime > 0.0f )
            {
                SplinePoint( LBposSub[0], LOffset, LPoint[0], LPoint[3], LChar[0], SubBtime );
                SplinePoint( LBposSub[1], LOffset, LPoint[1], LPoint[4], LChar[1], SubBtime );
                SplinePoint( LBposSub[2], LOffset, LPoint[2], LPoint[5], LChar[2], SubBtime );
            }
            break;
        case 3:
            SplinePoint( LBpos[0], LPoint[0], LPoint[3], LChar[0], LChar[0], Btime );
            SplinePoint( LBpos[1], LPoint[1], LPoint[4], LChar[1], LChar[1], Btime );
            SplinePoint( LBpos[2], LPoint[2], LPoint[5], LChar[2], LChar[2], Btime );
            if ( SubBtime > 0.0f )
            {
                SplinePoint( LBposSub[0], LPoint[0], LPoint[3], LChar[0], LChar[0], SubBtime );
                SplinePoint( LBposSub[1], LPoint[1], LPoint[4], LChar[1], LChar[1], SubBtime );
                SplinePoint( LBposSub[2], LPoint[2], LPoint[5], LChar[2], LChar[2], SubBtime );
            }
            break;
        case 4:
            timeMode = 1;
            for ( i = 0; i < 3; i++ )
            {
                if ( Bgp[i] )
                {
                    Bgp[i]->ParticleKill();
                }
                if ( Bgp2[i] )
                {
                    Bgp2[i]->ParticleKill();
                }
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && ch->HP > 0 )
                {
                    this->gp = new ccParticleGenerator( &KyviaGenerator[3], &KyviaGeneratorForceField[12], &KyviaGeneratorForceField[4], 0, 0 );
                    sceVu0CopyVector( this->gp->pos, LBpos[i] );
                    startParticleGenerator( this->gp );
                }
            }
            actProccess++;
            break;
        }
        Btime += AddTime;
        SubBtime += AddTime;
        break;
    case 6:
        for ( i = 0; i < 3; i++ )
        {
            ch = ccPartyManager.memberChar[i];
            if ( ccCheckTarget( ch ) && ch->HP > 0 )
            {
                ccBossSkillDamage( SlaveCore, ch, 52 );
            }
        }
        actProccess++;
        actCount = 0;
        ccSeOn3DNote( 35, pos, 60 );
        ccSeOn3DNote( 56, pos, 60 );
        QuakeVector[0] = 10.0f;
        QuakeVector[1] = 10.0f;
        QuakeVector[2] = 100.0f;
        break;
    case 7:
        bossCam->QuakeCam( QuakeVector );
        if ( actCount++ == 30 )
        {
            actProccess++;
        }
        break;
    case 8:
        bossCam->SetMode( 6, 0.0f, 0, 0 );
        ccSetBossBlurColor( bossBlur, DefaultARGB );
        if ( FightFlg == 0 )
        {
            SlaveCore->SetCoreState( 7 );
        }
        actProccess++;
        break;
    case 9:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->FadeCheck() )
            {
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
        }
        else
        {
            SlaveCore->EndFadeEX();
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
        }
        break;
    }
}

/*
================
ccBossKyvia04::MegidFlame
================
*/
void ccBossKyvia04::MegidFlame()
{
    float vec[4];

    switch ( actProccess )
    {
    case 0:
        if ( !FightFlg )
        {
            if ( SlaveCore->CoreState == 0 && SlaveCore->GetActNum() != 0 )
            {
                SlaveCore->SetCoreState( 8 );
                actProccess++;
                LockPlayer( 0 );
            }
        }
        else
        {
            actProccess++;
            LockPlayer( 0 );
        }
        break;
    case 1:
        if ( !FightFlg )
        {
            if ( SlaveCore->CoreState == 6 )
            {
                actProccess++;
                if ( bossCam )
                {
                    bossCam->SetMode( 3, 2500.0f, 0, 0 );
                }
                ccStartBossBlur( bossBlur );
                ccSetBossBlurColor( bossBlur, ExARGB );
            }
        }
        else
        {
            actProccess++;
            if ( bossCam )
            {
                bossCam->SetMode( 3, 2500.0f, 0, 0 );
            }
            ccStartBossBlur( bossBlur );
            ccSetBossBlurColor( bossBlur, ExARGB );
        }
        break;
    case 2:
        if ( bossCam )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 3:
        ccRequestBossStream( ccMenu, 104, 0 );
        if ( bossCam )
        {
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            sceVu0CopyVector( LOffset, pos );
            LOffset[1] -= 550.0f;
            LOffset[2] += 1100.0f;
            ccVu0ClearVector( Atk_vec );
            sceVu0UnitMatrix( Atk_mat );
            Atk_vec[1] = -2800.0f;
            sceVu0RotMatrixZ( Atk_mat, Atk_mat, ccRandF( 0.4f ) );
            sceVu0RotMatrixX( Atk_mat, Atk_mat, 0.2f );
            sceVu0ApplyMatrix( vec, Atk_mat, Atk_vec );
            sceVu0AddVector( vec, vec, LOffset );
            vec[3] = 1.0f;
            bossCam->SetFreeCamPosView( vec, LOffset );
        }
        actProccess++;
        break;
    case 4:
        actProccess++;
        sceVu0CopyVector( SPoint, DiscPos );
        SPoint[1] += 500.0f;
        SPoint[2] += 2500.0f;
        break;
    case 5:
        actProccess++;
        ccBossEffMeteoriteMissileCreate( &DiscPos, 500.0f, 7, 0, KyviaMagicDamage, bossCam );
        ccSeOn3DNote( 57, DiscPos, 70 );
        actCount = 0;
        break;
    case 6:
        if ( actCount == 5 )
        {
            ccSeOn3DNote( 57, DiscPos, 60 );
        }
        if ( actCount == 20 )
        {
            ccSeOn3DNote( 40, DiscPos, 60 );
            ccSeOn3DNote( 56, DiscPos, 50 );
        }
        if ( actCount == 40 )
        {
            ccSeOn3DNote( 40, DiscPos, 60 );
        }
        if ( actCount == 60 )
        {
            ccSeOn3DNote( 40, DiscPos, 60 );
        }
        if ( actCount++ == 100 )
        {
            actProccess++;
            bossCam->SetMode( 6, 0.0f, 0, 0 );
        }
        break;
    case 7:
        if ( !FightFlg )
        {
            SlaveCore->SetCoreState( 7 );
        }
        if ( bossCam )
        {
            bossCam->SetMode( 4, 0.0f, 0, 0 );
        }
        actProccess++;
        break;
    case 8:
        if ( bossCam )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
                ccSetBossBlurColor( bossBlur, DefaultARGB );
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 9:
        if ( !FightFlg )
        {
            if ( SlaveCore->FadeCheck() )
            {
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
        }
        else
        {
            SlaveCore->EndFadeEX();
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
        }
        break;
    }
}

/*
================
ccBossKyvia04::MagicBallAtk
================
*/
void ccBossKyvia04::MagicBallAtk()
{
    ccParticleGenerator *gp;
    float View[4];
    float dmyPos[4];
    float rot;
    float Mat[4][4];

    switch ( actProccess )
    {
    case 0:
        if ( actCount == 0 )
        {
            gp = new ccParticleGenerator( &KyviaGenerator[8], &KyviaGeneratorForceField[13], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, DiscPos );
            startParticleGenerator( gp );
        }
        if ( actCount == 20 )
        {
            actProccess++;
            actCount = 0;
            FadeNum = scFadeDef->EntryFlash3( 10, 5, 10, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
            LockPlayer( 0 );
        }
        actCount++;
        break;
    case 1:
        if ( actCount == 11 )
        {
            TogetherCharPos( CoreAppearPos[DiscLV - 1], 0 );
        }
        if ( actCount == 35 )
        {
            actProccess++;
            actCount = 0;
            gp = new ccParticleGenerator( &KyviaGenerator[8], &KyviaGeneratorForceField[14], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, DiscPos );
            startParticleGenerator( gp );
        }
        actCount++;
        break;
    case 2:
        if ( ccCheckFade( FadeNum ) == 0 )
        {
            actProccess = 5;
        }
        break;
    case 5:
        if ( !FightFlg )
        {
            if ( SlaveCore->CoreState == 0 && SlaveCore->GetActNum() != 0 )
            {
                SlaveCore->SetCoreState( 8 );
                actProccess++;
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 6:
        if ( !FightFlg )
        {
            if ( SlaveCore->CoreState == 6 )
            {
                actProccess++;
                if ( bossCam )
                {
                    bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                }
                ccSetBossBlurColor( bossBlur, 0x60808080 );
            }
        }
        else
        {
            actProccess++;
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            ccSetBossBlurColor( bossBlur, 0x60808080 );
            sceVu0UnitMatrix( Mat );
            ccVu0ClearVector( View );
            dmyPos[2] = 800.0f;
            dmyPos[1] = -4500.0f;
            rot = ccRandF( 0.15f );
            sceVu0CopyVector( View, SlaveCore->pos );
            sceVu0RotMatrixZ( Mat, Mat, rot );
            sceVu0ApplyMatrix( dmyPos, Mat, dmyPos );
            sceVu0AddVector( dmyPos, dmyPos, View );
            bossCam->SetFreeCamPosView( dmyPos, View );
        }
        break;
    case 7:
        if ( !FightFlg )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
                ccBossEffMagicalBallCreate( 40.0f, DiscPos, bossBlur, KyviaMagicalBallDamage );
            }
        }
        else
        {
            actProccess++;
            ccBossEffMagicalBallCreate( 40.0f, DiscPos, bossBlur, KyviaMagicalBallDamage );
            QuakeVector[0] = 10.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 10.0f;
        }
        break;
    case 8:
        actCount++;
        if ( FightFlg && actCount > 35 )
        {
            bossCam->QuakeCam( QuakeVector );
        }
        break;
    case 9:
        if ( !FightFlg )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
                ccSetBossBlurColor( bossBlur, DefaultARGB );
            }
        }
        else
        {
            actProccess++;
            ccSetBossBlurColor( bossBlur, DefaultARGB );
        }
        break;
    case 10:
        if ( !FightFlg )
        {
            if ( SlaveCore->FadeCheck() )
            {
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
        }
        else
        {
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            SlaveCore->EndFadeEX();
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
        }
        break;
    }
}

/*
================
ccBossKyvia04::ThunderboltAtk
================
*/
void ccBossKyvia04::ThunderboltAtk()
{
    int i;
    ccParticleGenerator *Gp;
    ccChar *ch;

    switch ( actProccess )
    {
    case 0:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->GetActNum() )
            {
                SlaveCore->SetCoreState( 8 );
                StageID = BeginStageEffect( 0x64000000, 15, 15, 32277 );
                actProccess++;
                LockPlayer( 0 );
            }
        }
        else
        {
            StageID = BeginStageEffect( 0x64000000, 15, 15, 32277 );
            actProccess++;
            LockPlayer( 0 );
        }
        QuakeVector[0] = 30.0f;
        QuakeVector[1] = 30.0f;
        QuakeVector[2] = 20.0f;
        Sdat.RndPoint[0] = 10.0f;
        Sdat.RndPoint[1] = 10.0f;
        Sdat.RndPoint[2] = 10.0f;
        Sdat.RndPoint[3] = 0.5f;
        Sdat.DefaultAngle = 0.5f;
        Sdat.RandAngle = 0.9f;
        Sdat.DefaultScale = 2;
        Sdat.RandScale = 3;
        Sdat.Mode = 1;
        Sdat.EFF_SW = 0;
        switch ( ThunderType )
        {
        case 0:
            ThunderTime = 90;
            dat.RndPoint[0] = 0.0f;
            dat.RndPoint[1] = 0.0f;
            dat.RndPoint[2] = 50.0f;
            dat.RndPoint[3] = 0.8f;
            dat.DefaultAngle = 0.0f;
            dat.RandAngle = fPI;
            dat.DefaultScale = 1;
            dat.RandScale = 4;
            dat.Mode = 1;
            dat.EFF_SW = 0;
            T_NUM = 4;
            T_Range = 500;
            break;
        case 1:
            ThunderTime = 90;
            dat.RndPoint[0] = 100.0f;
            dat.RndPoint[1] = 100.0f;
            dat.RndPoint[2] = 50.0f;
            dat.RndPoint[3] = 0.2f;
            dat.DefaultAngle = 0.0f;
            dat.RandAngle = fPI;
            dat.DefaultScale = 2;
            dat.RandScale = 5;
            dat.Mode = 1;
            dat.EFF_SW = 1;
            T_NUM = 10;
            T_Range = 400;
            break;
        case 2:
            ThunderTime = 120;
            dat.RndPoint[0] = 50.0f;
            dat.RndPoint[1] = 50.0f;
            dat.RndPoint[2] = 50.0f;
            dat.RndPoint[3] = 1.0f;
            dat.DefaultAngle = 0.0f;
            dat.RandAngle = fPI;
            dat.DefaultScale = 3;
            dat.RandScale = 10;
            dat.Mode = 1;
            dat.EFF_SW = 1;
            T_NUM = 15;
            T_Range = 350;
            break;
        }
        break;
    case 1:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->CoreState == 6 )
            {
                float Lpos[4];
                float Lrot[4];
                float mat[4][4];

                sceVu0UnitMatrix( mat );
                ccVu0ClearVector( Lpos );
                ccVu0ClearVector( Lrot );
                if ( ThunderType == 2 )
                {
                    actProccess = 50;
                    bossCam->SetMode( 5, 0.0f, 0, 0 );
                    Lpos[1] = 3500.0f;
                    cameraGetRot( Lrot, camID );
                    sceVu0RotMatrixX( mat, mat, 0.6f );
                    sceVu0RotMatrixZ( mat, mat, Lrot[2] );
                    sceVu0ApplyMatrix( Lpos, mat, Lpos );
                    sceVu0AddVector( Lpos, DiscPos, Lpos );
                    bossCam->SetFreeCamPosView( Lpos, DiscPos );
                    actCount = 0;
                }
                else
                {
                    actProccess = 2;
                    switch ( DiscLV )
                    {
                    case 1:
                        bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                        break;
                    case 2:
                        bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                        break;
                    case 3:
                        bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                        break;
                    }
                }
            }
        }
        else
        {
            float Lpos[4];
            float Lrot[4];
            float mat[4][4];

            sceVu0UnitMatrix( mat );
            ccVu0ClearVector( Lpos );
            ccVu0ClearVector( Lrot );
            if ( ThunderType == 2 )
            {
                actProccess = 50;
                bossCam->SetMode( 5, 0.0f, 0, 0 );
                Lpos[1] = 3500.0f;
                cameraGetRot( Lrot, camID );
                sceVu0RotMatrixX( mat, mat, 0.6f );
                sceVu0RotMatrixZ( mat, mat, Lrot[2] );
                sceVu0ApplyMatrix( Lpos, mat, Lpos );
                sceVu0AddVector( Lpos, DiscPos, Lpos );
                bossCam->SetFreeCamPosView( Lpos, DiscPos );
                actCount = 0;
            }
            else
            {
                actProccess = 2;
                switch ( DiscLV )
                {
                case 1:
                    bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                    break;
                case 2:
                    bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                    break;
                case 3:
                    bossCam->SetMode( 3, ccGetDist( pos, DiscPos ) + 2000.0f, 0, 0 );
                    break;
                }
            }
        }
        break;
    case 50:
    {
        int bossNo;
        ccBossEffThunderbolt *bolt;
        float Ltemp[4];
        float Ltview[4];
        float Lpos[4];
        float Lrot[4];
        float dmy[4];
        float mat[4][4];
        float boltvec[4];

        cameraGetPos( Ltemp, camID );
        cameraGetView( Ltview, camID );
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( Lpos );
        ccVu0ClearVector( Lrot );
        ccVu0ClearVector( dmy );
        cameraGetRot( Lrot, camID );
        Lpos[1] = -8.0f;
        Lpos[2] = -4.0f;
        Ltview[2] += 5.0f;
        sceVu0RotMatrixZ( mat, mat, Lrot[2] );
        sceVu0ApplyMatrix( Lpos, mat, Lpos );
        sceVu0AddVector( Ltemp, Ltemp, Lpos );
        bossCam->SetFreeCamPosView( Ltemp, Ltview );
        if ( ThunderSound() )
        {
            actProccess = 3;
            actCount = 0;
            ccVu0ClearVector( boltvec );
            boltvec[2] = 500.0f;
            bossNo = ccBossEffThunderboltCreate( DiscPos, ThunderTime, T_Range, T_NUM, &dat );
            bolt = (ccBossEffThunderbolt *)ccGetBossEffAdrs( bossNo );
            sceVu0CopyVector( bolt->DefaultData.OffSet, boltvec );
        }
        break;
    }
    case 2:
    {
        int bossNo;
        float boltvec[4];
        float boltpos[4];
        ccBossEffThunderbolt *bolt;

        ccVu0ClearVector( boltvec );
        boltvec[2] = 500.0f;
        if ( ThunderSound() && bossCam->ResetFlg == 0 )
        {
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && ch->HP > 0 )
                {
                    sceVu0CopyVector( boltpos, ch->pos );
                    ccBossEffThunderboltCreate( boltpos, ThunderTime, 50, 3, &Sdat );
                    if ( ThunderType == 0 )
                    {
                        MissileSmokeGenerator[17].gLife = ThunderTime;
                        MissileSmokeGenerator[17].gRadius = 50.0f;
                        MissileSmokeGenerator[17].pGenRate = 20.0f;
                        Gp = new ccParticleGenerator( &MissileSmokeGenerator[17], &MissileSmokeForceField[9], 0, 0, 0 );
                        sceVu0CopyVector( Gp->pos, boltpos );
                        if ( Gp )
                        {
                            Gp->distSW = 0;
                        }
                        startParticleGenerator( Gp );
                    }
                }
            }
            if ( ThunderType == 1 )
            {
                bossNo = ccBossEffThunderboltCreate( DiscPos, ThunderTime, T_Range, T_NUM, &dat );
                bolt = (ccBossEffThunderbolt *)ccGetBossEffAdrs( bossNo );
                sceVu0CopyVector( bolt->DefaultData.OffSet, boltvec );
            }
            actProccess = 3;
        }
        break;
    }
    case 3:
        if ( ThunderType == 2 )
        {
            if ( actCount < 5 )
            {
                QuakeVector[0] = 30.0f;
                QuakeVector[1] = 30.0f;
                QuakeVector[2] = 400.0f;
            }
            if ( actCount == 10 )
            {
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 200.0f;
            }
            if ( actCount == 20 )
            {
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 100.0f;
            }
        }
        if ( actCount == 30 )
        {
            QuakeVector[0] = 10.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 20.0f;
        }
        if ( actCount == ThunderTime / 2 )
        {
            QuakeVector[0] = 30.0f;
            QuakeVector[1] = 30.0f;
            QuakeVector[2] = 40.0f;
        }
        ThunderDmg();
        bossCam->QuakeCam( QuakeVector );
        if ( actCount++ == ThunderTime )
        {
            actProccess = 4;
            actCount = 0;
        }
        break;
    case 4:
        if ( actCount++ == 30 )
        {
            actProccess = 7;
            actCount = 0;
        }
        break;
    case 7:
        if ( FightFlg == 0 )
        {
            SlaveCore->SetCoreState( 7 );
        }
        if ( ThunderType == 2 )
        {
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
        }
        else if ( bossCam )
        {
            bossCam->SetMode( 4, 0.0f, 0, 0 );
        }
        actProccess++;
        EndStageEffect( StageID, 0x64000000, 35 );
        break;
    case 8:
        if ( bossCam )
        {
            if ( bossCam->ResetFlg == 0 )
            {
                actProccess++;
            }
        }
        else
        {
            actProccess++;
        }
        break;
    case 9:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->FadeCheck() )
            {
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
        }
        else
        {
            SlaveCore->EndFadeEX();
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
        }
        break;
    }
}

/*
================
ccBossKyvia04::BIGMegidFlame
================
*/
#ifdef NON_MATCHING // 004db940 BIGMegidFlame__13ccBossKyvia04Fv OPEN: 11 of 303 words with uninit set 0,3 (without it the float-load order shifts the body by a nop), register/schedule: ccPartyManager.memberChar[0] is loaded before SlaveCore for ccBossSkillDamage, and the Blur compare writes sltu into at where ours uses v1
void ccBossKyvia04::BIGMegidFlame()
{
    unsigned int abgr;
    float megidView[4];
    float megidPos[4];
    float megidMat[4][4];
    float TogetPos[4];
    float GpPos[4];
    ccParticleGenerator *gp;

    switch ( actProccess )
    {
    case 0:
        actProccess++;
        ccRequestBossStream( ccMenu, 105, 0 );
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            actProccess++;
            ccEntryScreenFlash( 50, 0x80ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            ccVu0ClearVector( megidPos );
            ccVu0ClearVector( megidView );
            sceVu0UnitMatrix( megidMat );
            megidView[1] = -700.0f;
            megidView[2] = 1200.0f;
            megidPos[1] = -4000.0f;
            megidPos[2] = 1400.0f;
            bossCam->SetFreeCamPosView( megidPos, megidView );
            ccSetBossBlurColor( bossBlur, 0x70808080 );
            ccSetBossBlurScale( bossBlur, 1.02f );
            LockPlayer( 0 );
            if ( FightFlg )
            {
                ccVu0ClearVector( TogetPos );
                TogetPos[0] = 0.0f;
                TogetPos[1] = -1700.0f;
                TogetPos[2] = 1000.0f;
                TogetherCharPos( TogetPos, 0 );
            }
        }
        break;
    case 2:
        actCount++;
        if ( actCount == 90 )
        {
            actProccess++;
        }
        if ( actCount == 10 )
        {
            ccVu0ClearVector( GpPos );
            GpPos[1] = -700.0f;
            GpPos[2] = 1200.0f;
            gp = new ccParticleGenerator( &KyviaGenerator[20], &KyviaGeneratorForceField[22], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, GpPos );
            gp->distSW = 0;
            startParticleGenerator( gp );
            GpPos[1] = -400.0f;
            GpPos[2] = 1800.0f;
            gp = new ccParticleGenerator( &KyviaGenerator[21], &KyviaGeneratorForceField[22], &KyviaGeneratorForceField[26], &KyviaGeneratorForceField[27], 0 );
            sceVu0CopyVector( gp->pos, GpPos );
            gp->distSW = 0;
            startParticleGenerator( gp );
            gp = new ccParticleGenerator( &KyviaGenerator[22], &KyviaGeneratorForceField[22], &KyviaGeneratorForceField[26], &KyviaGeneratorForceField[27], 0 );
            sceVu0CopyVector( gp->pos, GpPos );
            gp->distSW = 0;
            startParticleGenerator( gp );
            ccBossSkillDamage( SlaveCore, ccPartyManager.memberChar[0], 55 );
        }
        break;
    case 3:
        abgr = bossBlur->m_abgr;
        if ( !( DefaultARGB < abgr ) && anmStatus )
        {
            ccSetBossBlurScale( bossBlur, 1.0f );
            ccSetBossBlurColor( bossBlur, DefaultARGB );
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            if ( FightFlg )
            {
                SlaveCore->EndFadeEX();
            }
            actProccess++;
        }
        else if ( DefaultARGB < abgr )
        {
            abgr -= 0x1000000;
            ccSetBossBlurColor( bossBlur, abgr );
        }
        break;
    }
}
#endif

/*
================
ccBossKyvia04::HellE_Atk
================
*/
void ccBossKyvia04::HellE_Atk()
{
    switch ( actProccess )
    {
    case 0:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->GetActNum() )
            {
                SlaveCore->SetCoreState( 8 );
                actProccess++;
                LockPlayer( 0 );
            }
        }
        else
        {
            actProccess++;
            LockPlayer( 0 );
        }
        break;
    case 1:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->CoreState == 6 )
            {
                HeDataSet hdata;

                hdata.blur = bossBlur;
                hdata.bossCam = bossCam;
                hdata.cbFunc = Kyvia_HellE_Damage;
                hdata.target = KyviaRndTarget();
                hdata.KyviaLV = DiscLV - 1;
                HellSpecialExpressCreate( CoreAppearPos[DiscLV - 1], &hdata );
                TogetherCharPos( CoreAppearPos[DiscLV - 1], 1 );
                actProccess++;
            }
        }
        else
        {
            float testpos[4];
            HeDataSet hdata;

            hdata.blur = bossBlur;
            hdata.bossCam = bossCam;
            hdata.cbFunc = Kyvia_HellE_Damage;
            hdata.target = KyviaRndTarget();
            sceVu0CopyVector( testpos, hdata.target->pos );
            hdata.KyviaLV = DiscLV - 1;
            HellSpecialExpressCreate( testpos, &hdata );
            TogetherCharPos( testpos, 0 );
            actProccess++;
        }
        break;
    case 5:
        if ( actCount++ == 60 )
        {
            if ( FightFlg == 0 )
            {
                SlaveCore->SetCoreState( 7 );
            }
            actProccess++;
        }
        break;
    case 6:
        if ( FightFlg == 0 )
        {
            if ( SlaveCore->FadeCheck() )
            {
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
        }
        else
        {
            SlaveCore->EndFadeEX();
            ChangeAction( 0, 1, 4 );
            UnlockPlayer();
        }
        break;
    }
}

/*
================
ccBossKyvia04::Skill_Atk
================
*/
#ifdef NON_MATCHING // 004dc170 Skill_Atk__13ccBossKyvia04Fv OPEN: 40 of 316 words, register/schedule: retail holds the divisor 7 of each abs( ccRand() % 7 ) in s0, loaded before the ccRand call (li s0,7) and divides by s0, ours loads it after the call into v1 (a plain form and RandMod/RandIndex helper forms all constant-fold it)
void ccBossKyvia04::Skill_Atk()
{
    float Mat[4][4];
    float rot;
    float dmyPos[4];
    float View[4];
    ccParticleGenerator *gp;
    ccDummyPosChunk *dmy;
    float dummypos[4];
    float OffSetPos[4];

    switch ( actProccess )
    {
    case 0:
        actProccess++;
        ccVu0ClearVector( OffSetPos );
        ccVu0ClearVector( dummypos );
        OffSetPos[1] = -900.0f;
        OffSetPos[2] = 1500.0f;
        dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_marker01", 0 );
        sceVu0AddVector( dummypos, dummypos, OffSetPos );
        dummypos[3] = 1.0f;
        gp = new ccParticleGenerator( &MissileSmokeGenerator[29], &MissileSmokeForceField[10], &MissileSmokeForceField[21], 0, 0 );
        sceVu0CopyVector( gp->pos, dummypos );
        gp->distSW = 0;
        startParticleGenerator( gp );
        LockPlayer( 0 );
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        sceVu0UnitMatrix( Mat );
        ccVu0ClearVector( View );
        dmyPos[2] = 800.0f;
        dmyPos[1] = -4500.0f;
        rot = ccRandF( 0.15f );
        sceVu0CopyVector( View, SlaveCore->pos );
        sceVu0RotMatrixZ( Mat, Mat, rot );
        sceVu0ApplyMatrix( dmyPos, Mat, dmyPos );
        sceVu0AddVector( dmyPos, dmyPos, View );
        bossCam->SetFreeCamPosView( dmyPos, View );
        break;
    case 1:
        actCount++;
        if ( actCount == 3 )
        {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest( SlaveCore, targetChar, Skill_KYVIA_VARIOUS[abs( ccRand() % 7 )], 0 );
        }
        if ( actCount == 10 )
        {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest( SlaveCore, targetChar, Skill_KYVIA_VARIOUS[abs( ccRand() % 7 )], 0 );
        }
        if ( actCount == 20 )
        {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest( SlaveCore, targetChar, Skill_KYVIA_VARIOUS[abs( ccRand() % 7 )], 0 );
        }
        if ( actCount == 40 )
        {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest( SlaveCore, targetChar, Skill_KYVIA_VARIOUS[abs( ccRand() % 7 )], 0 );
        }
        if ( actCount == 50 )
        {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest( SlaveCore, targetChar, Skill_KYVIA_VARIOUS[abs( ccRand() % 7 )], 0 );
        }
        if ( anmStatus )
        {
            actProccess++;
        }
        break;
    case 2:
        bossCam->SetMode( 6, 0.0f, 0, 0 );
        UnlockPlayer();
        ChangeAction( 0, 0, 4 );
        SlaveCore->EndFadeEX();
        break;
    }
}
#endif

/*
================
ccBossKyvia04::ThunderDmg
================
*/
void ccBossKyvia04::ThunderDmg()
{
    switch ( ThunderType )
    {
    case 0:
        if ( actCount == 10 )
        {
            ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 25 )
        {
            ccEntryScreenFlash( 10, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 30 )
        {
            ccEntryScreenFlash( 15, 0x30ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 50 )
        {
            ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 78 )
        {
            ccEntryScreenFlash( 5, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == ThunderTime )
        {
            ccEntryScreenFlash( 10, 0x08ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        break;
    case 1:
        if ( actCount == 5 )
        {
            ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 20 )
        {
            ccEntryScreenFlash( 10, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 40 )
        {
            ccEntryScreenFlash( 15, 0x30ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 55 )
        {
            ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 80 )
        {
            ccEntryScreenFlash( 5, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 50 );
        }
        if ( actCount == ThunderTime )
        {
            ccEntryScreenFlash( 10, 0x08ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 50 );
        }
        break;
    case 2:
        if ( actCount == 25 )
        {
            ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 50 )
        {
            ccEntryScreenFlash( 10, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 49 );
        }
        if ( actCount == 75 )
        {
            ccEntryScreenFlash( 15, 0x30ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 50 );
        }
        if ( actCount == 80 )
        {
            ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 50 );
        }
        if ( actCount == 90 )
        {
            ccEntryScreenFlash( 5, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 50 );
        }
        if ( actCount == ThunderTime )
        {
            ccEntryScreenFlash( 10, 0x08ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            ccBossSkillDamage( CORE_THIS, pos, 50 );
        }
        break;
    }
}

/*
================
ccBossKyvia04::ThunderSound
================
*/
unsigned char ccBossKyvia04::ThunderSound()
{
    actCount++;
    if ( actCount == 10 )
    {
        ccEntryScreenFlash( 10, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
        ccSeOn3D( 41, DiscPos );
    }
    if ( actCount == 25 )
    {
        ccEntryScreenFlash( 2, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
    }
    if ( actCount == 30 )
    {
        ccEntryScreenFlash( 10, 0x30ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
    }
    if ( actCount == 50 )
    {
        ccEntryScreenFlash( 6, 0x50ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
    }
    if ( actCount == 80 )
    {
        ccEntryScreenFlash( 5, 0x60ffffff, SCREEN_WIDTH, SCREEN_HEIGHT );
        actCount = 0;
        return 1;
    }
    return 0;
}

/*
================
ccBossKyvia04::Slave
================
*/
void ccBossKyvia04::Slave()
{
    int sn;
    kyviaCore *slv;
    int i;

    for ( sn = 0; sn < 1; sn++ )
    {
        if ( slaveNum[sn] != 0 )
        {
            slv = (kyviaCore *)slaveCtrl[sn];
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
ccBossKyvia04::EntrySlave
================
*/
int ccBossKyvia04::EntrySlave( int sn, int on )
{
    int ret;
    kyviaCore *slv;
    int i;

    ret = -1;
    slv = (kyviaCore *)slaveCtrl[sn];
    for ( i = 0; i < slaveNum[sn]; i++ )
    {
        if ( slv->CheckExit() )
        {
            slv->OffExit();
            slv->Order( on );
            if ( FightFlg )
            {
                slv->KyviaExModeOn();
                slv->SetEnterPos( CoreAppearPos[CoreLvCount] );
            }
            else
            {
                slv->SetEnterPos( CoreAppearPos[CoreLvCount] );
            }
            CoreLvCount++;
            ret = slv->CheckSlaveID();
            break;
        }
        slv++;
    }
    return ret;
}


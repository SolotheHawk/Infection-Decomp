// kyviaCore.cpp -- TODO: one-line purpose

#include "source/kyviaCore.h"
#include "source/kyviaGomora.h"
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

static char *kyviaCoreAnmTbl[18] =
{
    "ANM_ex0cnut0", "ANM_ex0cdmg0", "ANM_ex0cdmg0", "ANM_ex0cmag0",
    "ANM_ex0cmag0", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex0cnut0", 0, "ANM_ex0cdwn0", 0,
    "ANM_ex0cnut0", "ANM_ex0cnut0",
};

/*
================
kyviaCore::InitData
================
*/
void kyviaCore::InitData()
{
    int no;

    KyviaExFlg = 0;
    StFlg = 1;
    Alpha = 0.0f;
    endFlg = 1;
    NO = 0;
    time = 0.0f;
    timeCount = 0.005f;
    timeFlg = 1.0f;
    timeMode = 1;
    NowGomoraNum = -1;
    Gomorahold = 0;
    CoreState = 0;
    GomoraMeter = 0;
    GomoraLock = 1;
    ThinkProccess = 0;
    ImgFlg = 0;
    AFcou = 0;
    AFtiming = 10;
    NowDmgtime = 0;
    DmgCount = 0;
    DmgWait = 1000;
    Dmgtime = 5400;
    AtkMeter = 30;
    ThinkLock = 0;
    FadeFlg = 1;
    GomoraMode = 0;
    DeadFlg = 0;
    GsCount = 0;
    GsRimit = 30;
    GomoraCount = 0;
    GcuntRimit = 60;
    Aura = 0;
    Aura2 = 0;
    DeadCount = 0;
    Myattribute = 0;
    kAtkFlg = 0;
    kDmgFlg = 0;
    ConeVoiceCou = 0;
    for ( no = 0; no < 5; no++ )
    {
        GomoraFlg[no] = 0;
    }
    ccVu0ClearVector( SpVec1 );
    ccVu0ClearVector( SpVec2 );
    ccVu0ClearVector( SpVec3 );
    ccVu0ClearVector( SpVec4 );
}

/*
================
kyviaCore::ResetData
================
*/
void kyviaCore::ResetData()
{
    int no;

    StFlg = 1;
    Alpha = 0.0f;
    endFlg = 1;
    NO = 0;
    time = 0.0f;
    timeCount = 0.005f;
    timeFlg = 1.0f;
    timeMode = 1;
    kAtkFlg = 0;
    kDmgFlg = 0;
    CoreState = 0;
    GomoraMeter = 0;
    GomoraLock = 0;
    Myattribute = 0;
    SetCoreBaseParam( KyviaLV, Myattribute );
    DmgCount = maxHP;
    ImgFlg = 0;
    AFcou = 0;
    AtkMeter = 30;
    ThinkLock = 0;
    FadeFlg = 1;
    kDmgFlg = 0;
    for ( no = 0; no < 5; no++ )
    {
        GomoraFlg[no] = 0;
    }
    ccVu0ClearVector( SpVec1 );
    ccVu0ClearVector( SpVec2 );
    ccVu0ClearVector( SpVec3 );
    ccVu0ClearVector( SpVec4 );
}

/*
================
kyviaCore::CoreInit
================
*/
void kyviaCore::CoreInit( short kLv )
{
    kyviaGomora *slv;
    int i;

    SetCoreBaseParam( kLv, Myattribute );
    switch ( kLv )
    {
    case 1:
        actAnmTbl = kyviaCoreAnmTbl;
        ccsc = ccStream::GetCCSAdrs( "x01" );
        DmgCount = maxHP;
        anm = new ccAnm;
        anm->SetAnm( ccsc, "ANM_ex0cnut0", 0 );
        ChangeAction( 0, 0, 4 );
        break;
    case 2:
        actAnmTbl = kyviaCoreAnmTbl;
        ccsc = ccStream::GetCCSAdrs( "x02" );
        DmgCount = maxHP;
        anm = new ccAnm;
        anm->SetAnm( ccsc, "ANM_ex0cnut0", 0 );
        ChangeAction( 0, 0, 4 );
        break;
    case 3:
        actAnmTbl = kyviaCoreAnmTbl;
        ccsc = ccStream::GetCCSAdrs( "x03" );
        DmgCount = maxHP;
        anm = new ccAnm;
        anm->SetAnm( ccsc, "ANM_ex0cnut0", 0 );
        ChangeAction( 0, 0, 4 );
        break;
    case 4:
        actAnmTbl = kyviaCoreAnmTbl;
        ccsc = ccStream::GetCCSAdrs( "x04" );
        DmgCount = maxHP;
        anm = new ccAnm;
        anm->SetAnm( ccsc, "ANM_ex0cnut0", 0 );
        ChangeAction( 0, 0, 4 );
        break;
    }
    slaveNum[0] = 5;
    slaveCtrl[0] = new kyviaGomora[5];
    slv = (kyviaGomora *)slaveCtrl[0];
    for ( i = 0; i < 5; i++ )
    {
        slv->DammyBossCam = DammyBossCam;
        slv->GomoraInit( kLv );
        slv->SetMaster( this, i );
        slv->state = 2;
        slv->LifeFlg = &GomoraFlg[i] != 0;
        slv++;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    anmw = new ccAnm;
    anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
    InitAfterImage( anm, 40 );
}

/*
================
kyviaCore::SetCoreBaseParam
================
*/
void kyviaCore::SetCoreBaseParam( int kLv, int attribute )
{
    ccBossParamData *BossParam2;
    ccBossParamData *BossParam;

    switch ( kLv )
    {
    case 1:
        if ( attribute == 0 )
        {
            SetBaseParam( ccGetBossParam( 32 ), &param );
        }
        else
        {
            SetBaseParam( ccGetBossParam( 33 ), &param );
        }
        break;
    case 2:
        if ( attribute == 0 )
        {
            BossParam = ccGetBossParam( 34 );
            BossParam2 = ccGetBossParam( 35 );
        }
        else
        {
            BossParam = ccGetBossParam( 35 );
            BossParam2 = ccGetBossParam( 34 );
        }
        if ( DeadFlg )
        {
            BossParam->maxHP += 3000;
            BossParam2->maxHP += 3000;
        }
        SetBaseParam( BossParam, &param );
        break;
    case 3:
        if ( attribute == 0 )
        {
            BossParam = ccGetBossParam( 36 );
            BossParam2 = ccGetBossParam( 37 );
        }
        else
        {
            BossParam = ccGetBossParam( 37 );
            BossParam2 = ccGetBossParam( 36 );
        }
        if ( DeadFlg )
        {
            BossParam->maxHP += 1500;
            BossParam2->maxHP += 1500;
        }
        SetBaseParam( BossParam, &param );
        break;
    case 4:
        if ( attribute == 0 )
        {
            BossParam = ccGetBossParam( 38 );
            BossParam2 = ccGetBossParam( 39 );
        }
        else
        {
            BossParam = ccGetBossParam( 39 );
            BossParam2 = ccGetBossParam( 38 );
        }
        if ( DeadFlg )
        {
            BossParam->maxHP += 1000;
            BossParam2->maxHP += 1000;
        }
        SetBaseParam( BossParam, &param );
        break;
    case 5:
        if ( attribute == -1 )
        {
            BossParam = ccGetBossParam( 15 );
            SetBaseParam( BossParam, &param );
        }
        break;
    }
    KyviaLV = kLv;
}

// invented name: takes a character's position
static inline void kyviaCoreCopyPos( kyviaCore *b, ccChar *ch )
{
    sceVu0CopyVector( b->pos, ch->pos );
}

/*
================
kyviaCore::kyviaCore
================
*/
#ifdef NON_MATCHING // 004ddcc0 __ct__9kyviaCoreFv OPEN: 33 of 116 words, register/schedule: retail stores ff.param = 0 before the t member's inline ctor, i.e. ccParticleForceField has an inline ctor (particle.h, orchestrator); here it runs last
kyviaCore::kyviaCore()
{
    ff.param = 0;
    InitData();
    OffDraw();
    kyviaCoreCopyPos( this, plw.pw );
    ccVu0ClearVector( dirc );
    clump = 0;
    bossCamSW = 0;
    t.color = 0x187500;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
}
#endif

/*
================
kyviaCore::~kyviaCore
================
*/
kyviaCore::~kyviaCore()
{
    if ( clump )
    {
        delete clump;
    }
    delete anm;
    delete anmw;
    delete[] (kyviaGomora *)slaveCtrl[0];
}

/*
================
kyviaCore::Action
================
*/
void kyviaCore::Action()
{
    ccParticleGenerator *gp;
    int aws;
    ccChar *ch;
    int i;
    unsigned char Gcheck;
    int KillFlg;

    switch ( actNum )
    {
    case 0:
        break;
    case 1:
        if ( anmStatus )
        {
            ChangeAction( 0, 0, 4 );
        }
        SpdDown( 0.0f, 5.0f );
        break;
    case 2:
        if ( anmStatus )
        {
            ChangeAction( 0, 0, 4 );
        }
        SpdDown( 0.0f, 5.0f );
        break;
    case 3:
        CharHoldON( DiscPos, 5000, 5000 );
        switch ( actProccess )
        {
        case 0:
            AtkGomora();
            actProccess++;
            break;
        case 1:
            Gcheck = GetGomoraState( 0 );
            if ( Gcheck )
            {
                ChangeAction( 0, 1, 4 );
            }
            SpdDown( 0.0f, 5.0f );
            break;
        }
        break;
    case 4:
    case 5:
        break;
    case 21:
        EntryGomora();
        ChangeAction( 0, 1, 4 );
        break;
    case 20:
        StartGomora();
        ChangeAction( 21, 3, 4 );
        break;
    case 11:
        cheatHP = 0;
        anm->ApplyClump( clumpx, ccsc );
        ChangeAction( 12, 3, 4 );
        moveSpd = 0.0f;
        break;
    case 12:
        break;
    case 13:
        switch ( actProccess )
        {
        case 0:
            anmw->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_xx11wave", 0 ), 0 );
            actProccess++;
            break;
        case 1:
            if ( actCount++ == 25 )
            {
                for ( i = 0; i < 3; i++ )
                {
                    ch = ccPartyManager.memberChar[i];
                    if ( ch )
                    {
                        ch->EntryAffect( this, 1, 10, 0, 0 );
                    }
                }
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotXYZ( pos, dirc );
            DrawParts( anmw, 0 );
            if ( aws )
            {
                ChangeAction( 12, 3, 4 );
            }
            break;
        }
        SpdDown( 0.0f, 5.0f );
        break;
    case 14:
        switch ( actProccess )
        {
        case 0:
            ccDeleteCmnd( this );
            if ( Aura )
            {
                Aura->ParticleKill();
                Aura = 0;
            }
            if ( Aura2 )
            {
                Aura2->ParticleKill();
                Aura2 = 0;
            }
            sceVu0CopyVector( DeadPos, pos );
            ccVu0ClearVector( DeadRot );
            sceVu0UnitMatrix( Mat );
            ConeVoiceCou = 0;
            actProccess++;
            return;
        case 1:
            KillFlg = KillGomora();
            if ( GetGomoraState( 3 ) )
            {
                actProccess++;
            }
            break;
        case 2:
            ccVu0ClearVector( OffSet );
            OffSet[2] = 200.0f;
            sceVu0AddVector( DeadPos, DeadPos, OffSet );
            gp = new ccParticleGenerator( &CoreGenerator[1], &CoreGeneratorForceField[1], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, DeadPos );
            startParticleGenerator( gp );
            actProccess++;
            OffSet[2] = 0.0f;
        case 3:
            Alpha -= 0.02f;
            CoreVoice( 1 );
            cameraGetRot( DeadRot, camID );
            if ( actCount++ == 30 )
            {
                gp = new ccParticleGenerator( &CoreGenerator[2], &CoreGeneratorForceField[1], 0, 0, 0 );
                sceVu0CopyVector( gp->pos, DeadPos );
                startParticleGenerator( gp );
            }
            if ( Alpha <= 0.0f )
            {
                Alpha = 0.0f;
                DeadCount++;
                DeadFlg = 1;
                OnExit();
                ResetData();
                ccVu0ClearVector( DeadPos );
                StepAllGomoraList();
                ChangeAction( 0, 1, 4 );
            }
            break;
        default:
            break;
        }
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
}

/*
================
kyviaCore::Main
================
*/
void kyviaCore::Main()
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
            if ( _IsReserveForbidMenu( 1 ) && ccMenu->forbid == 0 && ccMenu->CheckMenuType() == -1 )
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
        else
        {
            if ( _IsReserveForbidMenu( -1 ) && ccMenu->CheckMenuType() == -1 )
            {
                ccMenu->forbid = 0;
                ccMenu->forbidChatExcept = 0;
                bReserveForbidMenu = 0;
                bReserveForbidChatExcept = 0;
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
            moveSpd = 0.0f;
        }
        else
        {
            stopCount = 0;
        }
        FadeCore();
        Think();
        Action();
        Move();
        if ( bossCam )
        {
            bossCam->CamMain();
        }
        if ( stageSW )
        {
            DrawStageEffect();
        }
        if ( drawSW )
        {
            PreDrawAnm();
            setTransparency = transparency = Alpha;
            Draw();
            DrawAfterImages();
        }
        if ( effSW )
        {
            DrawBossEffect();
        }
        Slave();
    }
}

/*
================
kyviaCore::Affect
================
*/
#ifdef NON_MATCHING // 004deb50 Affect__9kyviaCoreFv OPEN: 52 of 257 words, register/schedule: case 21 divides maxHP in s1 with no short extension; retail has none, ours adds dsll32/dsra32 (every later branch target shifts by 2)
void kyviaCore::Affect()
{
    short hp;
    short mhp;
    short p0;
    short skillID;
    int skillType;

    if ( affectType == 21 || ( actForbid != 2 && !lockPlayer ) )
    {
        hp = HP;
        mhp = maxHP;
        p0 = affectParam[0];
        switch ( affectType )
        {
        case 1:
        case 3:
            _DispDamage( p0 );
            if ( p0 >= 0 )
            {
                _DispHitMark( affectPerson );
                if ( cheatHP )
                {
                    hp -= p0 / 10;
                    if ( hp < mhp / 2 )
                    {
                        hp = mhp / 2;
                    }
                }
                else
                {
                    hp -= p0;
                }
                if ( hp <= 0 )
                {
                    hp = 0;
                    ClearCondition();
                    ChangeAction( 14, 2, 4 );
                }
                else if ( affectType == 1 )
                {
                    ChangeAction( ccGetDmgActNum(), 0, 4 );
                }
                HP = hp;
            }
            if ( KyviaExFlg == 0 )
            {
                skillID = affectParam[1];
                skillType = ccSkillCheckType( skillID );
                if ( skillType == 0 && Myattribute == 0 )
                {
                    effResistantShield( this, 0, -1 );
                }
                else if ( skillType == 1 && Myattribute == 1 )
                {
                    effResistantShield( this, 1, -1 );
                }
            }
            break;
        case 7:
        case 9:
            ccEntryFlyFontNew( 20, p0, pos, this, 1.0f, 1.0f );
            hp += p0;
            if ( mhp < hp )
            {
                hp = mhp;
            }
            HP = hp;
            break;
        case 13:
            ChangeAction( 11, 2, 4 );
            affectType = 0;
            break;
        case 21:
            HP = mhp / 10;
            maxHP = mhp / 10;
            ccSetBossPP( (ccBossParam *)personality, -1 );
            ( (ccBossParam *)personality )->PPcount = 0;
            break;
        case 5:
            stop = 1;
            break;
        case 6:
            stop = 0;
            break;
        case 2:
        case 4:
        case 8:
        case 10:
        case 20:
        case 0:
            break;
        }
    }
}
#endif

/*
================
kyviaCore::StartInit
================
*/
void kyviaCore::StartInit()
{
    ccParticleGenerator *gp;
    float InitPos[4];
    float InitMat[4][4];

    sceVu0UnitMatrix( InitMat );
    ccVu0ClearVector( InitPos );
    if ( KyviaLV > 4 )
    {
        InitPos[1] = 500.0f;
    }
    else
    {
        InitPos[1] = 5.0f;
    }
    sceVu0RotMatrixZ( InitMat, InitMat, ccRandF( 3.1415927f ) );
    sceVu0ApplyMatrix( InitPos, InitMat, InitPos );
    sceVu0AddVector( pos, InitPos, DiscPos );
    OnDraw();
    gp = new ccParticleGenerator( CoreGenerator, CoreGeneratorForceField, 0, 0, 0 );
    gp->syncPosType = 0;
    gp->syncPos = pos;
    startParticleGenerator( gp );
    DeadFlg = 0;
    timeMode = 1;
    SetSpPoint();
    ConeVoiceCou = 0;
}

// invented name: ties a generator to a position
static inline void SyncGenPos( ccParticleGenerator *g, float *p )
{
    g->syncPosType = 0;
    g->syncPos = p;
}

/*
================
kyviaCore::ActionStart
================
*/
#ifdef NON_MATCHING // 004df0d0 ActionStart__9kyviaCoreFv OPEN: 19 of 301 words, register/schedule: the pauseFlag blocks and the KyviaLV load take t0/a3/a2 and a2 in retail, a2/a1/a0 and a0 here; SyncGenPos is a stand-in for a ccParticleGenerator method (invented name)
void kyviaCore::ActionStart()
{
    float OffSet[4];

    ccEntryCmnd( this );
    if ( Aura == 0 )
    {
        ccVu0ClearVector( OffSet );
        OffSet[2] = 250.0f;
        Aura = new ccParticleGenerator( &CoreGenerator[7], &CoreGeneratorForceField[3], 0, 0, 0 );
        SyncGenPos( Aura, pos );
        sceVu0CopyVector( Aura->offset, OffSet );
        startParticleGenerator( Aura );
        Aura2 = new ccParticleGenerator( &CoreGenerator[8], &CoreGeneratorForceField[3], 0, 0, 0 );
        SyncGenPos( Aura2, pos );
        sceVu0CopyVector( Aura2->offset, OffSet );
        startParticleGenerator( Aura2 );
    }
    if ( Myattribute == 0 )
    {
        if ( Aura2 )
        {
            Aura2->pauseFlag = 1;
        }
    }
    else
    {
        if ( Aura )
        {
            Aura->pauseFlag = 1;
        }
    }
    switch ( KyviaLV )
    {
    case 1:
        DmgWait = 800;
        break;
    case 2:
        if ( DeadCount != 0 )
        {
            DmgWait = maxHP * 0.2f;
        }
        else
        {
            DmgWait = maxHP * 0.25f;
        }
        break;
    case 3:
        if ( DeadCount == 0 )
        {
            DmgWait = maxHP * 0.3f;
        }
        else if ( DeadCount == 1 )
        {
            DmgWait = maxHP * 0.2f;
        }
        else
        {
            DmgWait = maxHP * 0.18f;
        }
        break;
    case 4:
        if ( DeadCount == 0 )
        {
            DmgWait = maxHP * 0.3f;
        }
        else if ( DeadCount == 1 )
        {
            DmgWait = maxHP * 0.25f;
        }
        else
        {
            DmgWait = maxHP * 0.22f;
        }
        break;
    }
}
#endif

/*
================
kyviaCore::ActionStart_K
================
*/
#ifdef NON_MATCHING // 004df590 ActionStart_K__9kyviaCoreFv OPEN: 6 of 188 words, register/schedule: the switch selector is in a2 in retail, a0 here
void kyviaCore::ActionStart_K()
{
    ccEntryCmnd( this );
    switch ( KyviaLV )
    {
    case 1:
        DmgWait = 800;
        break;
    case 2:
        if ( DeadCount != 0 )
        {
            DmgWait = maxHP * 0.2f;
        }
        else
        {
            DmgWait = maxHP * 0.25f;
        }
        break;
    case 3:
        if ( DeadCount == 0 )
        {
            DmgWait = maxHP * 0.3f;
        }
        else if ( DeadCount == 1 )
        {
            DmgWait = maxHP * 0.2f;
        }
        else
        {
            DmgWait = maxHP * 0.18f;
        }
        break;
    case 4:
        if ( DeadCount == 0 )
        {
            DmgWait = maxHP * 0.3f;
        }
        else if ( DeadCount == 1 )
        {
            DmgWait = maxHP * 0.25f;
        }
        else
        {
            DmgWait = maxHP * 0.22f;
        }
        break;
    case 5:
        DmgWait = 900;
        break;
    }
}
#endif

/*
================
kyviaCore::KyviaExModeOn
================
*/
void kyviaCore::KyviaExModeOn()
{
    float OffSetPos[4];
    float dummypos[4];
    ccDummyPosChunk *dmy;
    int i;
    kyviaGomora *slv;
    int sn;

    KyviaExFlg = 1;
    CoreState = 10;
    Alpha = 1.0f;
    OffDraw();
    ccVu0ClearVector( pos );
    ccVu0ClearVector( OffSetPos );
    ccVu0ClearVector( dummypos );
    OffSetPos[1] = -700.0f;
    OffSetPos[2] = 900.0f;
    dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_marker01", 0 );
    sceVu0AddVector( dummypos, dummypos, OffSetPos );
    sceVu0CopyVector( pos, dummypos );
    ccVu0ClearVector( dirc );
    ChangeAction( 0, 1, 4 );
    GomoraKpos[0] = 190.0f;
    GomoraKpos[1] = -2154.0f;
    GomoraKpos[2] = 950.0f;
    GomoraKpos[3] = 1.0f;
    for ( i = 0; i < 4; i++ )
    {
        if ( slaveNum[i] )
        {
            slv = (kyviaGomora *)slaveCtrl[i];
            for ( sn = 0; sn < slaveNum[i]; sn++ )
            {
                slv->KyviaExModeOn_G();
                slv++;
            }
        }
    }
}

/*
================
kyviaCore::CoreVoice
================
*/
void kyviaCore::CoreVoice( int Mode )
{
    ConeVoiceCou++;
    if ( Mode != 0 )
    {
        if ( ConeVoiceCou == 1 )
        {
            ccSeOn3DNote( 193, pos, 58 );
        }
        if ( ConeVoiceCou == 5 )
        {
            ccSeOn3DNote( 194, pos, 64 );
        }
        if ( ConeVoiceCou == 12 )
        {
            ccSeOn3DNote( 193, pos, 57 );
        }
    }
    else
    {
        if ( ConeVoiceCou == 1 )
        {
            ccSeOn3DNote( 193, pos, 56 );
        }
        if ( ConeVoiceCou == 5 )
        {
            ccSeOn3DNote( 194, pos, 60 );
        }
        if ( ConeVoiceCou == 12 )
        {
            ccSeOn3DNote( 193, pos, 58 );
        }
    }
}

/*
================
kyviaCore::Think
================
*/
void kyviaCore::Think()
{
    if ( KyviaExFlg == 0 )
    {
        if ( StFlg == 1 )
        {
            CoreVoice( 0 );
            if ( Alpha == 0.0f )
            {
                StartInit();
            }
            Alpha += 0.02f;
            if ( Alpha >= 1.0f )
            {
                StFlg = 0;
                Alpha = 1.0f;
                ActionStart();
            }
        }
        dirc[2] += 0.03f;
        if ( dirc[2] > 3.1415927f )
        {
            dirc[2] -= 6.2831855f;
        }
        if ( dirc[2] < -3.1415927f )
        {
            dirc[2] += 6.2831855f;
        }
        JudgmentDmgAnm();
        CheckCountGomora();
        CheckCountAtkTime();
    }
    else
    {
        if ( StFlg == 1 )
        {
            DeadFlg = 0;
            timeMode = 0;
            ConeVoiceCou = 0;
            Dmgtime = 600;
            StFlg = 0;
            Alpha = 1.0f;
            ActionStart_K();
        }
        JudgmentDmgAnm();
        CheckCountGomoraEX();
        CheckCountAtkTimeEX();
    }
    switch ( actNum )
    {
    case 0:
        if ( endFlg == 0 )
        {
            ActionEnd();
        }
        if ( endFlg == 1 )
        {
            ActionDecision();
        }
        if ( condition.hold == 0 )
        {
            SwitchActionPattern();
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 21:
    case 20:
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
    condition.hold = 0;
}

/*
================
kyviaCore::ThinkESCAPE
================
*/
void kyviaCore::ThinkESCAPE()
{
    switch ( ThinkProccess )
    {
    case 0:
        TempTimeMode = timeMode;
        ThinkProccess++;
        TempTime = timeCount;
        timeCount = 5.0f * timeCount;
        EraseCmndTarget();
        EscapeCou = 0;
        if ( Myattribute == 0 )
        {
            if ( Aura )
            {
                Aura->pauseFlag = 1;
            }
        }
        else
        {
            if ( Aura2 )
            {
                Aura2->pauseFlag = 1;
            }
        }
        break;
    case 1:
        AFcou++;
        Alpha -= 0.015f;
        if ( Alpha <= 0.0f )
        {
            Alpha = 0.0f;
        }
        if ( AFcou > AFtiming )
        {
            AFcou = 0;
        }
        if ( AFcou == 1 )
        {
            t.transparency = Alpha;
            EntryAfterImage( &t );
        }
        if ( Alpha == 0.0f && EscapeCou == 2 )
        {
            CoreState = 0;
            timeCount = TempTime;
            ThinkProccess = 0;
            ChangeAttribute();
            ChangeAction( 0, 0, 4 );
        }
        break;
    }
}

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
void kyviaCore::CharHoldON( float *Vec, int RangeX, int RangeY )
{
    ccChar *ch;
    float X;
    float Y;
    float pos[4];
    int i;

    for ( i = 0; i < 3; i++ )
    {
        ch = ccPartyManager.memberChar[i];
        if ( ccCheckTarget( ch ) )
        {
            sceVu0CopyVector( pos, ch->pos );
            X = fabs( pos[0] - Vec[0] );
            Y = fabs( pos[1] - Vec[1] );
            if ( X < RangeX && Y < RangeY )
            {
                ch->EntryAffect( this, 5, -1, 0, 0 );
            }
        }
    }
}

/*
================
kyviaCore::FadeCore
================
*/
void kyviaCore::FadeCore()
{
    if ( timeFlg == 0.0f )
    {
        switch ( CoreState )
        {
        case 7:
            Alpha += 0.05f;
            if ( Alpha > 1.0f )
            {
                timeFlg = 1.0f;
                CoreState = tempState;
                Alpha = 1.0f;
                FadeFlg = 1;
                EntryCmndTarget();
            }
            break;
        case 8:
            Alpha -= 0.05f;
            if ( Alpha < 0.0f )
            {
                Alpha = 0.0f;
                FadeFlg = 1;
                CoreState = 6;
            }
            break;
        }
    }
}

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
#ifdef NON_MATCHING // 004e06f0 GetGomoraState__9kyviaCoreFi OPEN: 4 of 158 words, register/schedule: case 0 keeps GomoraActNum in v1, retail v0
unsigned char kyviaCore::GetGomoraState( int CheckCase )
{
    unsigned char Gomorastate = 0;
    int GomoraActNum;
    kyviaGomora *slv;

    slv = (kyviaGomora *)slaveCtrl[0];
    if ( CheckCase == 0 )
    {
        int i;

        for ( i = 0; i < slaveNum[0]; i++ )
        {
            GomoraActNum = slv->actNum;
            if ( GomoraActNum == 0 || GomoraActNum == 14 )
            {
                Gomorastate = 1;
            }
            else
            {
                return 0;
            }
            slv++;
        }
    }
    else if ( CheckCase == 1 )
    {
        int i;

        for ( i = 0; i < slaveNum[0]; i++ )
        {
            if ( slv->CheckExit() == CheckCase )
            {
                Gomorastate = 1;
            }
            else
            {
                return 0;
            }
            slv++;
        }
    }
    else if ( CheckCase == 2 )
    {
        int i;

        for ( i = 0; i < slaveNum[0]; i++ )
        {
            if ( slv->CheckExit() )
            {
                slv++;
                Gomorastate = 1;
                continue;
            }
            if ( slv->LifeFlg )
            {
                Gomorastate = 1;
            }
            else
            {
                return 0;
            }
            slv++;
        }
    }
    else if ( CheckCase == 3 )
    {
        int i;

        for ( i = 0; i < slaveNum[0]; i++ )
        {
            if ( slv->CheckExit() )
            {
                slv++;
                Gomorastate = 1;
            }
            else
            {
                return 0;
            }
        }
    }
    return Gomorastate;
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
void kyviaCore::CheckCountAtkTime()
{
    int KillFlg;

    // KillFlg holds the constant 1 here: retail keeps it in the register it compares Gomorahold with
    KillFlg = 1;
    if ( Gomorahold == KillFlg || CoreState == 4 || Alpha < 1.0f )
    {
        return;
    }
    if ( NowDmgtime++ >= Dmgtime )
    {
        timeFlg = 0.0f;
        KillFlg = KillGomora();
        EraseCmndTarget();
        if ( KillFlg == 0 && condition.hold == 0 && GetGomoraState( 3 ) )
        {
            timeFlg = 1.0f;
            DmgCount = HP;
            NowDmgtime = 0;
            kDmgFlg = 0;
            tempState = CoreState;
            CoreState = 4;
            EraseCmndTarget();
            kAtkFlg = 2;
            StepGomoraList();
        }
    }
    else if ( DmgCount - HP >= DmgWait )
    {
        timeFlg = 0.0f;
        KillFlg = KillGomora();
        EraseCmndTarget();
        if ( KillFlg == 0 && condition.hold == 0 && GetGomoraState( 3 ) )
        {
            timeFlg = 1.0f;
            DmgCount = HP;
            NowDmgtime = 0;
            kDmgFlg = 0;
            kAtkFlg = 1;
            StepGomoraList();
            tempState = CoreState;
            CoreState = 4;
        }
    }
    if ( DmgCount < HP )
    {
        DmgCount = HP;
    }
}

/*
================
kyviaCore::CheckCountGomora
================
*/
void kyviaCore::CheckCountGomora()
{
    kyviaGomora *slv;
    int i;

    if ( CoreState == 4 || Alpha < 1.0f )
    {
        return;
    }
    if ( Gomorahold < 2 && GcuntRimit <= GomoraCount )
    {
        if ( GomoraMeter < 5 && GsCount++ == GsRimit )
        {
            EntryGomora();
            StartGomora();
            GsCount = 0;
            GomoraMeter++;
            Gomorahold = 1;
        }
        else if ( GomoraMeter >= 5 )
        {
            Gomorahold = 2;
        }
    }
    else
    {
        GomoraCount++;
    }
    if ( Gomorahold == 2 && GomoraMeter != 0 && GetGomoraState( 1 ) )
    {
        GomoraMeter = 0;
        GomoraCount = 0;
        NowDmgtime += 1200;
        slv = (kyviaGomora *)slaveCtrl[0];
        for ( i = 0; i < 5; i++ )
        {
            slv->NextGList();
            slv++;
        }
    }
}

/*
================
kyviaCore::CheckCountAtkTimeEX
================
*/
void kyviaCore::CheckCountAtkTimeEX()
{
    int KillFlg;

    // KillFlg holds the constant 1 here: retail keeps it in the register it compares Gomorahold with
    KillFlg = 1;
    if ( Gomorahold == KillFlg || CoreState == 4 || Alpha < 1.0f )
    {
        return;
    }
    if ( NowDmgtime++ >= Dmgtime )
    {
        timeFlg = 0.0f;
        KillFlg = KillGomora();
        EraseCmndTarget();
        if ( KillFlg == 0 && condition.hold == 0 && GetGomoraState( 3 ) )
        {
            timeFlg = 1.0f;
            DmgCount = HP;
            NowDmgtime = 0;
            kDmgFlg = 0;
            tempState = CoreState;
            CoreState = 4;
            EraseCmndTarget();
            kAtkFlg = 2;
            StepGomoraList();
        }
    }
    else if ( DmgCount - HP >= DmgWait )
    {
        timeFlg = 0.0f;
        KillFlg = KillGomora();
        EraseCmndTarget();
        if ( KillFlg == 0 && condition.hold == 0 && GetGomoraState( 3 ) )
        {
            timeFlg = 1.0f;
            DmgCount = HP;
            NowDmgtime = 0;
            kDmgFlg = 0;
            kAtkFlg = 1;
            StepGomoraList();
            tempState = CoreState;
            CoreState = 4;
        }
    }
    if ( DmgCount < HP )
    {
        DmgCount = HP;
    }
}

/*
================
kyviaCore::CheckCountGomoraEX
================
*/
void kyviaCore::CheckCountGomoraEX()
{
    kyviaGomora *slv;
    int i;

    if ( CoreState == 4 || Alpha < 1.0f )
    {
        return;
    }
    if ( Gomorahold < 2 && GcuntRimit <= GomoraCount )
    {
        if ( GomoraMeter < 5 && GsCount++ == GsRimit )
        {
            EntryGomora();
            StartGomora();
            GsCount = 0;
            GomoraMeter++;
            Gomorahold = 1;
        }
        else if ( GomoraMeter >= 5 )
        {
            Gomorahold = 2;
        }
    }
    else
    {
        GomoraCount++;
    }
    if ( Gomorahold == 2 && GomoraMeter != 0 && GetGomoraState( 1 ) )
    {
        GomoraMeter = 0;
        GomoraCount = 0;
        NowDmgtime += 1200;
        slv = (kyviaGomora *)slaveCtrl[0];
        for ( i = 0; i < 5; i++ )
        {
            slv->NextGList();
            slv++;
        }
    }
}

/*
================
kyviaCore::SetCoreState
================
*/
void kyviaCore::SetCoreState( int ste )
{
    switch ( ste )
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 7:
        if ( CoreState != 7 )
        {
            FadeInGomora();
            CoreState = 7;
            if ( Myattribute == 0 )
            {
                if ( Aura )
                {
                    Aura->pauseFlag = 0;
                }
            }
            else
            {
                if ( Aura2 )
                {
                    Aura2->pauseFlag = 0;
                }
            }
        }
        FadeFlg = 0;
        break;
    case 8:
        // the original tests with ||, so both blocks always run
        if ( CoreState != 8 || CoreState != 6 )
        {
            tempState = CoreState;
        }
        if ( CoreState != 8 || CoreState != 6 )
        {
            timeFlg = 0;
            EraseCmndTarget();
            CoreState = 8;
            FadeOutGomora();
        }
        FadeFlg = 0;
        break;
    }
    CoreState = ste;
}

/*
================
kyviaCore::GetActNum
================
*/
int kyviaCore::GetActNum()
{
    int check;
    unsigned char Gcheck;

    check = 0;
    Gcheck = GetGomoraState( 0 );
    if ( actNum == 0 || actNum == 14 )
    {
        check = 1;
    }
    return check && Gcheck;
}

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
void kyviaCore::SwitchActionPattern()
{
    switch ( CoreState )
    {
    case 0:
        break;
    case 4:
        ThinkESCAPE();
        break;
    case 6:
    case 7:
    case 8:
        return;
    case 10:
        break;
    }
    if ( KyviaExFlg == 0 )
    {
        if ( time > 1.0f )
        {
            time = 0.0f;
            timeMode++;
            if ( CoreState == 4 )
            {
                EscapeCou++;
            }
            ThinkLock = 1;
        }
        switch ( timeMode )
        {
        case 1:
            MoveSpline( SpVec1, SpVec1, SpVec2, SpVec3 );
            break;
        case 2:
            MoveSpline( SpVec1, SpVec2, SpVec3, SpVec4 );
            break;
        case 3:
            MoveSpline( SpVec2, SpVec3, SpVec4, SpVec4 );
            break;
        case 4:
            SetSpPoint();
            timeMode = 1;
            break;
        }
        if ( timeFlg )
        {
            time += timeCount;
        }
    }
    else
    {
        EscapeCou = 2;
    }
}

/*
================
kyviaCore::MoveSpline
================
*/
void kyviaCore::MoveSpline( float *point1, float *point2, float *point3, float *point4 )
{
    float bVec[4];
    float T2;
    float T3;
    float mat[4][4];

    T2 = time * time;
    T3 = T2 * time;
    sceVu0UnitMatrix( mat );
    bVec[0] = T3 * -0.5f + T2 - time * 0.5f;
    bVec[1] = T3 * 1.5f + T2 * -2.5f + 1.0f;
    bVec[2] = time * 0.5f + ( T3 * -1.5f + T2 * 2.0f );
    bVec[3] = T3 * 0.5f - T2 * 0.5f;
    sceVu0CopyVector( mat[0], point1 );
    sceVu0CopyVector( mat[1], point2 );
    sceVu0CopyVector( mat[2], point3 );
    sceVu0CopyVector( mat[3], point4 );
    sceVu0ApplyMatrix( pos, mat, bVec );
    pos[3] = 1.0f;
}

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
void kyviaCore::SetSpPoint()
{
    float InitPos[4];
    float NewPos[4];
    float SetP[4];
    float InitMat[4][4];

    sceVu0UnitMatrix( InitMat );
    ccVu0ClearVector( InitPos );
    ccVu0ClearVector( SetP );
    InitPos[1] = fabs( ccRandF( 350.0f ) ) + fabs( ccRandF( 150.0f ) );
    sceVu0ApplyMatrix( InitPos, InitMat, InitPos );
    sceVu0AddVector( NewPos, InitPos, DiscPos );
    sceVu0CopyVector( SpVec1, pos );
    sceVu0CopyVector( SpVec2, NewPos );
    sceVu0CopyVector( SpVec3, NewPos );
    sceVu0CopyVector( SpVec4, NewPos );
    MovePattern = abs( ccRand() % 3 );
    switch ( MovePattern )
    {
    case 0:
        SetP[0] = fabs( ccRandF( 650.0f ) );
        SetP[1] = fabs( ccRandF( 100.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec2, SpVec2, SetP );
        SetP[0] = -100.0 + fabs( ccRandF( 650.0f ) );
        SetP[1] = -50.0 + -1.0 * fabs( ccRandF( 300.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec3, SpVec3, SetP );
        SetP[0] = ccRandF( 450.0f );
        SetP[1] = fabs( ccRandF( 100.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec4, SpVec4, SetP );
        break;
    case 1:
        SetP[0] = ccRandF( 650.0f );
        SetP[1] = -1.0 * fabs( ccRandF( 700.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec2, SpVec2, SetP );
        SetP[0] = 100.0 + fabs( ccRandF( 450.0f ) );
        SetP[1] = fabs( ccRandF( 100.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec3, SpVec3, SetP );
        SetP[0] = -100.0 + fabs( ccRandF( 450.0f ) );
        SetP[1] = -50.0 + -1.0 * fabs( ccRandF( 500.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec4, SpVec4, SetP );
        break;
    case 2:
        SetP[0] = fabs( ccRandF( 600.0f ) );
        SetP[1] = -1.0 * fabs( ccRandF( 800.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec2, SpVec2, SetP );
        SetP[0] = ccRandF( 650.0f );
        SetP[1] = fabs( ccRandF( 100.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec3, SpVec3, SetP );
        SetP[0] = -100.0 + fabs( ccRandF( 650.0f ) );
        SetP[1] = -50.0 + -1.0 * fabs( ccRandF( 700.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec4, SpVec4, SetP );
        break;
    default:
        SetP[0] = ccRandF( 650.0f );
        SetP[1] = -1.0 * fabs( ccRandF( 500.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec2, SpVec2, SetP );
        SetP[0] = ccRandF( 650.0f );
        SetP[1] = 50.0 + fabs( ccRandF( 100.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec3, SpVec3, SetP );
        SetP[0] = -100.0 + fabs( ccRandF( 450.0f ) );
        SetP[1] = -50.0 + -1.0 * fabs( ccRandF( 600.0f ) );
        SetP[2] = fabs( ccRandF( 100.0f ) );
        sceVu0AddVector( SpVec4, SpVec4, SetP );
        break;
    }
}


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


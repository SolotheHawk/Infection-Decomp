// boss01.cpp -- ccBoss01: the first phase boss

#include "source/boss01.h"
#include "source/areab0.h"
#include "source/boss02.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/gamectrl.h"
#include "source/lattice.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>

static char *Boss01AnmTbl[22] =
{
    "ANM_ex11nut0", "ANM_ex11dmg0", "ANM_ex11dmg1", "ANM_ex11atc0",
    "ANM_ex11atc1", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex1xnut0", "ANM_ex1xatc0", "ANM_ex1xdea0", 0,
    0, 0, 0, 0,
    0, 0,
};

// the pattern tables: see ccBoss01::ExecPatternIndex for the codes
static int boss01NormalActTbl[23] =
{
    2, 30, 4, 14, 4, 14, 2, 60,
    3, 2, 30, 4, 1, 2, 60, 6,
    1000, 2, 30, 16, 6, 500, -1,
};

static int boss01SuperActTbl[40] =
{
    2, 30, 15, 2, 60, 4, 14, 4,
    14, 2, 60, 6, 500, 6, 1000, 2,
    30, 16, 2, 120, 4, 1, 2, 30,
    6, 1000, 2, 30, 16, 2, 30, 3,
    2, 120, 4, 14, 3, 2, 100, -1,
};

static int boss01EpitaphActTbl[25] =
{
    3, 2, 30, 11, 150, 2, 30, 7,
    4, 1, 2, 30, 6, 1500, 3, 2,
    30, 10, 3, 7, 4, 1, 2, 30,
    -1,
};

// invented name: switches the blur on
static inline void ccStartBossBlur( ccBossBlur *blur )
{
    blur->m_enabled = 1;
    blur->m_exit = 0;
}

// invented name: sets the blur's parameter callback
static inline void ccSetBossBlurFunc( ccBossBlur *blur,
                                      void (*func)( float *, float *,
                                                    unsigned int * ) )
{
    blur->m_func = func;
}

// invented names: take a character's position and direction
inline void ccBoss01::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

inline void ccBoss01::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
}

// invented name: picks one of the three pattern tables (retail inlines it)
inline void ccBoss01::SetPatternMode( int m )
{
    int *tbl[3] = { boss01NormalActTbl, boss01SuperActTbl,
                    boss01EpitaphActTbl };

    SetPatternTbl( tbl[m] );
    ExecPatternIndex( patTbl, 0 );
    m_patMode = m;
}

/*
================
ccThBoss01Delete
================
*/
static void ccThBoss01Delete( void *bs )
{
    delete (ccBoss01 *)bs;
}

/*
================
ccThBoss01
================
*/
void ccThBoss01( ccTscb *tscb )
{
    ccBoss01 *bs;

    tscb->name = "BOSS01";
    bs = new ccBoss01;
    tscb->func = ccThBoss01Delete;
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
ccBoss01::ccBoss01
================
*/
ccBoss01::ccBoss01()
{
    ENTRYAFTERIMAGE_T *t;

    SetBaseParam( ccGetBossParam( 0 ), &param );
    actAnmTbl = Boss01AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] -= 500.0f;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x11" );
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    m_clumpx = 0;
    m_clumpw = 0;
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    ChangeAction( 0, 0, 4 );
    m_anmw = new ccAnm;
    m_lattice = new ccLattice( 2, 7 );
    ccEntryCmnd( this );
    m_stopTime = 0;
    m_stopCounter = 0;
    SetPatternMode( 0 );
    InitAfterImage( anm, 50 );
    InitBossEffect( 64 );
    InitBossCamera( 200.0f, 1000.0f );
    InitCenterPos();
    InitStageEffect();
    t = &m_eai;
    t->maxFrame = 20.0f;
    t->color = -1;
    t->colorAlpha = 100.0f;
    t->colorSpd = 0;
    t->transparency = 1.0f;
    t->transSpd = -0.05f;
    ccStartBossBlur( bossBlur );
    ccSetBossBlurFunc( bossBlur, ccBoss03BlurParamCB );
}

/*
================
ccBoss01::~ccBoss01
================
*/
ccBoss01::~ccBoss01()
{
    delete m_lattice;
    delete anm;
    delete clump;
    delete m_anmw;
}

/*
================
ccBoss01::Main
================
*/
void ccBoss01::Main()
{
    ccBoss::Main();
    condition.hold = 0;
    DrawCross();
    if ( ( lockPlayer || m_bEraseTarget ) && !CheckEpitaph() )
    {
        if ( ( (ccBossParam *)personality )->PPcount > 0 )
        {
            ( (ccBossParam *)personality )->PPcount++;
        }
    }
}

/*
================
ccBoss01::Affect
================
*/
void ccBoss01::Affect()
{
    if ( affectType == 21 || ( actForbid != 2 && !lockPlayer ) )
    {
        ccBoss::Affect();
        switch ( affectType )
        {
        case 1:
        case 3:
            if ( m_patMode == 0 )
            {
                if ( GetPP() >= GetMaxPP() >> 1 )
                {
                    SetPatternMode( 1 );
                }
            }
            break;
        case 21:
            HP = maxHP = 4500;
            break;
        }
    }
}

/*
================
ccBoss01::Action
================
*/
#ifdef NON_MATCHING // 0047bf80 Action__8ccBoss01Fv OPEN: 3 of 152 words, register/schedule: retail loads the float 0 (SetFade's end) before the 1.0 start
void ccBoss01::Action()
{
    switch ( actNum )
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
        break;
    case 11:
        cheatHP = 0;
        SetPatternMode( 2 );
        ChangeAction( 12, 3, 4 );
        moveSpd = 0;
        break;
    case 14:
        switch ( actProccess )
        {
        case 0:
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            ccDeleteCmnd( this );
            m_effDead = BeginDeadEffect( 2000.0f, 2000.0f );
            m_animateDead.SetFade( 1.0f, 0.0f, 30.0f );
            actProccess++;
            break;
        case 1:
            if ( m_effDead && !m_effDead->m_bEnabled )
            {
                m_effDead = 0;
            }
            if ( anmStatus && m_effDead == 0 )
            {
                actProccess++;
            }
            break;
        case 2:
            if ( actCount++ >= 30 )
            {
                OnExit();
            }
            break;
        }
        break;
    default:
        ccASSERT( 0 );
        ChangeAction( 0, 0, 4 );
        break;
    }
}
#endif

/*
================
ccBoss01::Think
================
*/
void ccBoss01::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
        OnThinkDamage();
        break;
    case 2:
        OnThinkDamage();
        break;
    case 3:
        OnCrossAtk();
        break;
    case 4:
        OnWaveAtk();
        break;
    case 5:
        OnDataDrainAtk();
        break;
    case 6:
        OnMagicAtk();
        break;
    case 12:
        OnThinkEpitaphNeutral();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    case 18:
        OnThinkChase();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 21:
        OnThinkRandDrive();
        break;
    case 17:
        OnThinkReturn();
        break;
    case 7:
        OnThinkDash();
        break;
    case 8:
        OnThinkWander();
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    case 11:
    case 14:
        break;
    }
}

/*
================
ccBoss01::PreDrawAnm
================
*/
void ccBoss01::PreDrawAnm()
{
    if ( actNum == 4 || actNum == 13 )
    {
        m_anmw->frameSpd = 0x200;
    }
    ccBoss::PreDrawAnm();
}

/*
================
ccBoss01::DrawCross
================
*/
void ccBoss01::DrawCross()
{
    float posW01[4];
    float posW02[4];

    if ( actNum == 3 )
    {
        if ( actProccess == 0 )
        {
            actProccess++;
            m_dmyW0 = (ccDummyPosChunk *)ccsc->GetChunkAdrsF( "DMY_xdummy_w01", 0 );
            m_dmyW1 = (ccDummyPosChunk *)ccsc->GetChunkAdrsF( "DMY_xdummy_w02", 0 );
            m_objDmyParent = (ccObj *)clump->GetObjAdrsF( "OBJ_ex11swd", 0, 0 );
        }
        sceVu0ApplyMatrix( posW01, m_objDmyParent->lwMatrix, m_dmyW0->pos );
        sceVu0ApplyMatrix( posW02, m_objDmyParent->lwMatrix, m_dmyW1->pos );
        m_lattice->NextVertex();
        m_lattice->SetPos( posW01, 0 );
        m_lattice->SetPos( posW02, 1 );
    }
    m_lattice->Disp();
}

/*
================
ccBoss01::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 0047c500 ExecPatternIndex__8ccBoss01FPii OPEN: 8 of 319 words, register/schedule: retail loads the 999999.0f radius before the patTbl[index] argument of SelectTarget
int ccBoss01::ExecPatternIndex( int *patTbl, int _index )
{
    int id;
    ccChar *target;
    int stopTime;
    int index;
    int action;

    index = _index;
    action = patTbl[index++];
    if ( action == -1 )
    {
        index = 1;
        _index = index;
        action = patTbl[0];
    }
    patNum = action;
    switch ( action )
    {
    case 2:
        stopTime = patTbl[index++];
        m_stopTime = stopTime;
        m_stopCounter = 0;
        if ( stopTime == -1 && checkPartyAnnihilation() == 0 )
        {
            m_stopTime = 30;
            m_stopCounter = 0;
        }
        if ( !CheckEpitaph() )
        {
            ChangeAction( 0, 1, 4 );
        }
        else
        {
            ChangeAction( 12, 3, 4 );
        }
        break;
    case 1:
        if ( !CheckEpitaph() )
        {
            ChangeAction( 4, 3, 4 );
        }
        else
        {
            ChangeAction( 13, 3, 4 );
        }
        break;
    case 14:
        ChangeAction( 3, 3, 4 );
        break;
    case 15:
        ChangeAction( 5, 3, 4 );
        break;
    case 16:
        ChangeAction( 6, 3, 4 );
        break;
    case 9:
    case 11:
    case 10:
        if ( action == 9 || action == 10 )
        {
            targetChar = SelectTarget( patTbl[index++], 999999.0f );
        }
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            targetChar = SelectTarget( 3, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
            {
                ExecPattern( 2, 30, 0, 0 );
                return _index;
            }
        }
        CalcTargetInfo();
        if ( action == 10 )
        {
            int s[3] = { 157, 158, 160 };

            id = s[abs( ccRand() % 3 )];
            target = targetChar;
        }
        else
        {
            id = patTbl[index++];
            target = action == 9 ? targetChar : this;
        }
        ccItemSkillRequest( this, target, id, 0 );
        ExecPattern( 2, -2, 0, 0 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( patTbl, _index );
        break;
    }
    return index;
}
#endif

/*
================
ccBoss01::IsValidArea
================
*/
int ccBoss01::IsValidArea( float *_posP )
{
    if ( ccGetDist( _posP, centerPosP ) < 1500.0f )
    {
        return 1;
    }
    return 0;
}

/*
================
ccBoss01::OnThinkNeutral
================
*/
void ccBoss01::OnThinkNeutral()
{
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], targetDirc, 256 );
    if ( m_stopTime > 0 )
    {
        if ( m_stopCounter++ <= m_stopTime )
        {
            return;
        }
        m_stopTime = 0;
    }
    else if ( m_stopTime == -1 )
    {
        return;
    }
    else if ( m_stopTime == -2 )
    {
        if ( skillID != 0 )
        {
            return;
        }
        m_stopTime = 0;
    }
    targetChar = SelectTarget( 0, 999999.0f );
    if ( ccCheckTarget( targetChar ) )
    {
        CalcTargetInfo();
        ChangeNextPattern();
    }
}

/*
================
ccBoss01::OnThinkDamage
================
*/
void ccBoss01::OnThinkDamage()
{
    OnThinkNeutral();
    if ( anm->frameNow == 0 )
    {
        ccSeOn3D( 195, pos );
        ChangeAction( 0, 1, 0 );
    }
}

/*
================
ccBoss01::OnThinkEpitaphNeutral
================
*/
void ccBoss01::OnThinkEpitaphNeutral()
{
    int count;

    count = actCount++;
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], moveDirc, 256 );
    if ( m_stopTime > 0 )
    {
        if ( m_stopCounter++ <= m_stopTime )
        {
            return;
        }
        m_stopTime = 0;
    }
    else if ( m_stopTime == -1 )
    {
        return;
    }
    else if ( m_stopTime == -2 )
    {
        if ( skillID != 0 )
        {
            return;
        }
        m_stopTime = 0;
    }
    targetChar = SelectTarget( 0, 999999.0f );
    if ( ccCheckTarget( targetChar ) )
    {
        CalcTargetInfo();
        if ( patNum != 8 || count >= 300 || targetDist <= 900.0f )
        {
            ChangeNextPattern();
        }
    }
}

/*
================
ccBoss01::OnThinkEpitaphWave
================
*/
#ifdef NON_MATCHING // 0047cdc0 OnThinkEpitaphWave__8ccBoss01Fv OPEN: 6 of 142 words, register/schedule: retail loads EntryFlash's 512.0f before 384.0f and stores v[1], v[0], v[2] of the quake vector in that order
void ccBoss01::OnThinkEpitaphWave()
{
    float v[4];
    int aws;

    switch ( actProccess )
    {
    case 0:
        m_anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
        actProccess++;
        ccSeOn3D( 223, pos );
        break;
    case 1:
        if ( anm->frameNow == 20 )
        {
            ccSeOn3D( 224, pos );
        }
        else if ( anm->frameNow >= 29 )
        {
            if ( anm->frameNow == 29 )
            {
                scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f,
                                       384.0f );
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
            }
            aws = m_anmw->AnimateForward();
            m_anmw->frameSpd = 0x200;
            m_anmw->SetMatrix_PosRotZYX( pos, dirc );
            m_anmw->Draw();
            if ( bossCam )
            {
                v[0] = 35.0f;
                v[1] = 35.0f;
                v[2] = 35.0f;
                v[3] = 1.0f;
                bossCam->QuakeCam( v );
            }
            if ( anmStatus && aws )
            {
                ChangeAction( 12, 3, 4 );
            }
        }
        if ( actCount++ == 30 )
        {
            ccBossSkillDamage( this, pos, 1 );
        }
        break;
    }
}
#endif

/*
================
ccBoss01::OnThinkChase
================
*/
#ifdef NON_MATCHING // 0047d000 OnThinkChase__8ccBoss01Fv OPEN: 8 of 186 words, register/schedule: retail loads SetFade's first argument (transparency) before the constants 15.0f and 0.5f
void ccBoss01::OnThinkChase()
{
    int cnt;

    cnt = actCount++;
    switch ( actProccess )
    {
    case 0:
        SpdUp( 150.0f, 150.0f );
        EraseCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 1;
        }
        m_animate.SetFade( transparency, 0.5f, 15.0f );
        ccSeOn3D( 229, pos );
        targetChar = SelectTarget( 0, 999999.0f );
        CalcTargetInfo();
        actProccess++;
        break;
    case 1:
        if ( ( cnt & 3 ) == 3 )
        {
            EntryAfterImage( &m_eai );
            if ( cnt == 3 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        if ( ccCheckTarget( targetChar ) )
        {
            moveDirc = targetDirc;
            if ( targetDist < 400.0f )
            {
                ChangeNextPattern();
                goto finish;
            }
        }
        else
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) )
            {
                ExecPattern( 2, -1, 0, 0 );
                goto finish;
            }
            CalcTargetInfo();
        }
        if ( cnt >= 90 )
        {
            actProccess++;
        }
        dirc[2] = moveDirc;
        m_animate.AnimateFade();
        setTransparency = m_animate.m_transparency;
        break;
    case 2:
    finish:
        setTransparency = 1.0f;
        EntryCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 0;
        }
        break;
    }
}
#endif

/*
================
ccBoss01::OnThinkEscape
================
*/
void ccBoss01::OnThinkEscape()
{
    int cnt;

    cnt = actCount++;
    if ( cnt > 90 )
    {
        EntryCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 0;
        }
        ChangeNextPattern();
    }
    else if ( stop || condition.hold )
    {
        moveSpd = 0;
    }
    else
    {
        if ( cnt == 0 )
        {
            moveDirc = centerDirc;
            m_actDirc[2] = centerDirc;
        }
        if ( actProccess )
        {
            moveDirc = m_actDirc[2] + 0.5235988f;
        }
        else
        {
            moveDirc = m_actDirc[2] - 0.5235988f;
        }
        if ( ( cnt & 31 ) == 0 )
        {
            actProccess ^= 1;
        }
        if ( moveDirc > 3.1415927f )
        {
            moveDirc -= 6.2831855f;
        }
        else if ( moveDirc < 3.1415927f )
        {
            moveDirc += 6.2831855f;
        }
        moveSpd = 35.0f;
        if ( !IsValidArea( posP ) )
        {
            ChangeNextPattern();
            EntryCmndTarget();
            if ( ccMenu )
            {
                ccMenu->cursolOff = 0;
            }
        }
    }
}

/*
================
ccBoss01::OnThinkRandDrive
================
*/
#ifdef NON_MATCHING // 0047d500 OnThinkRandDrive__8ccBoss01Fv OPEN: 3 of 365 words, register/schedule: retail loads the 5.0f of the second SpdDown before the 0.0f
void ccBoss01::OnThinkRandDrive()
{
    float next;
    float mat[4][4];
    float offset[4];

    if ( centerDist > 1000.0f )
    {
        ccVu0ClearVector( moveVector );
        ExecPattern( 5, 0, 0, 0 );
        return;
    }
    switch ( actProccess )
    {
    case 0:
        moveSpd = 0;
        actProccess++;
        ccVu0ClearVector( m_rdInfo.tpos );
        ccVu0ClearVector( m_rdInfo.tposP );
        m_rdInfo.proccessCnt = 0;
        m_rdInfo.nextDirc = 0;
        m_rdInfo.maxActCnt = 0;
        m_rdInfo.afterImgCnt = 0;
        m_rdInfo.speed = 0;
        next = ccGetDirc( centerPosP, posP );
        m_rdInfo.nextDirc = next;
        m_rdInfo.speed = 10.0f;
        ccVu0ClearVector( offset );
        offset[0] = 250.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0RotMatrixZ( mat, mat, next );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( m_rdInfo.tposP, posP, offset );
        ccTransPosP2W( m_rdInfo.tpos, m_rdInfo.tpos );
        break;
    case 1:
        switch ( m_rdInfo.proccessCnt )
        {
        case 0:
            if ( actCount++ == 25 )
            {
                float d;

                actCount = 0;
                d = m_rdInfo.nextDirc;
                d += 2.617994f;
                if ( d > PI )
                {
                    d -= PI * 2;
                }
                if ( d < -PI )
                {
                    d += PI * 2;
                }
                m_rdInfo.nextDirc = d;
                m_rdInfo.proccessCnt++;
                m_rdInfo.speed = 50.0f;
            }
            break;
        case 1:
        case 2:
        case 3:
            if ( actCount++ == 30 )
            {
                float d;

                d = m_rdInfo.nextDirc;
                d += 2.0943952f;
                if ( d > PI )
                {
                    d -= PI * 2;
                }
                actCount = 0;
                m_rdInfo.nextDirc = d;
                m_rdInfo.proccessCnt++;
            }
            break;
        case 4:
            ccVu0ClearVector( moveVector );
            actProccess++;
            return;
        }
        ccVu0ClearVector( offset );
        offset[0] = m_rdInfo.speed;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0RotMatrixZ( mat, mat, m_rdInfo.nextDirc );
        sceVu0ApplyMatrix( moveVector, mat, offset );
        if ( ( m_rdInfo.afterImgCnt++ & 3 ) == 0 )
        {
            EntryAfterImage( &m_eai );
            if ( m_rdInfo.afterImgCnt == 3 )
            {
                ccSeOn3D( 229, pos );
            }
        }
        break;
    case 2:
        {
            unsigned int rnd;

            rnd = (unsigned char)ccRand();
            if ( rnd > 127 )
            {
                if ( rnd < 240 )
                {
                    SpdDown( 0.0f, 5.0f );
                    ChangeAction( 4, 3, 4 );
                    actCount = 0;
                }
                else
                {
                    SpdDown( 0.0f, 5.0f );
                    ChangeAction( 5, 3, 4 );
                    actCount = 0;
                }
            }
            UnlockPlayer();
            if ( bossCam )
            {
                bossCam->lock = 0;
            }
        }
        break;
    }
    ccSetDirc( &dirc[2], moveDirc, 256 );
}
#endif

/*
================
ccBoss01::OnThinkReturn
================
*/
void ccBoss01::OnThinkReturn()
{
    switch ( actProccess )
    {
    case 0:
        EraseCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 1;
        }
        SpdUp( 100.0f, 100.0f );
        moveDirc = centerDirc;
        actProccess++;
        break;
    case 1:
        if ( centerDist < 400.0f )
        {
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            EntryCmndTarget();
            if ( ccMenu )
            {
                ccMenu->cursolOff = 0;
            }
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss01::OnThinkWander
================
*/
#ifdef NON_MATCHING // 0047dbd0 OnThinkWander__8ccBoss01Fv OPEN: 94 of 134 words, size: retail loads the pi constant before targetDirc and fills the mtc1 stall with the load (no nop); ours loads targetDirc first
void ccBoss01::OnThinkWander()
{
    if ( stop || condition.hold )
    {
        moveSpd = 0;
    }
    else
    {
        moveSpd = 45.0f;
        if ( actCount++ > 60 || !IsValidArea( posP ) )
        {
            ChangeNextPattern();
        }
        else
        {
            switch ( actProccess )
            {
            case 0:
                moveDirc = 3.1415927f + targetDirc;
                if ( !ccCheckTarget( targetChar )
                     || targetChar->condition.dead != 0 )
                {
                    targetChar = SelectTarget( 0, 999999.0f );
                    if ( !ccCheckTarget( targetChar )
                         || targetChar->condition.dead != 0 )
                    {
                        moveDirc = centerDirc;
                    }
                    else
                    {
                        CalcTargetInfo();
                        moveDirc = 3.1415927f + centerDirc;
                    }
                }
                if ( moveDirc < 3.1415927f )
                {
                    moveDirc += 6.2831855f;
                }
                else if ( moveDirc > 3.1415927f )
                {
                    moveDirc -= 6.2831855f;
                }
                actProccess++;
                break;
            }
        }
    }
}
#endif

/*
================
ccBoss01::OnThinkDash
================
*/
#ifdef NON_MATCHING // 0047ddf0 OnThinkDash__8ccBoss01Fv OPEN: 8 of 142 words, register/schedule: retail loads SetFade's first argument (transparency) before the constants 0.5f and 15.0f
void ccBoss01::OnThinkDash()
{
    float tpP[4];

    SpdUp( 50.0f, 50.0f );
    switch ( actProccess )
    {
    case 0:
        m_animate.SetFade( transparency, 0.5f, 15.0f );
        EraseCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 1;
        }
        actProccess++;
        ccSeOn3D( 229, pos );
    case 1:
        if ( ( actCount & 3 ) == 3 )
        {
            EntryAfterImage( &m_eai );
            if ( actCount == 3 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        if ( actCount > 120 )
        {
            actProccess++;
        }
        else
        {
            sceVu0CopyVector( tpP, dashPos );
            ccTransPosW2P( tpP, tpP );
            moveDirc = ccGetDirc( posP, tpP );
            if ( ccGetDist( posP, tpP ) < 200.0f )
            {
                actProccess++;
            }
            dirc[2] = moveDirc;
            m_animate.AnimateFade();
            setTransparency = m_animate.m_transparency;
            actCount++;
        }
        break;
    case 2:
        EntryCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 0;
        }
        ChangeNextPattern();
        setTransparency = 1.0f;
        break;
    }
}
#endif

/*
================
ccBoss01::OnCrossAtk
================
*/
void ccBoss01::OnCrossAtk()
{
    if ( anm->frameNow == 15 )
    {
        ccSeOn3D( 169, pos );
    }
    else if ( anm->frameNow == 35 )
    {
        ccSeOn3D( 169, pos );
    }
    if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
    {
        targetChar->EntryAffect( this, 5, 32767, 0, 0 );
        if ( anm->frameNow == 40 )
        {
            ccBossSkillDamage( this, targetChar, 0 );
            targetChar->EntryAffect( this, 6, 0, 0, 0 );
            ccSeOn3D( 171, pos );
        }
    }
    if ( anmStatus )
    {
        ChangeNextPattern();
    }
    else
    {
        SpdDown( 0.0f, 5.0f );
        ccSetDirc( &dirc[2], targetDirc, 256 );
    }
}

/*
================
ccBoss01::OnWaveAtk
================
*/
#ifdef NON_MATCHING // 0047e1a0 OnWaveAtk__8ccBoss01Fv OPEN: 126 of 158 words, size: retail loads EntryFlash's 384.0f/512.0f constants and the closing SpdDown's 5.0f in another order and the switch compares through a2 (2 words fewer)
void ccBoss01::OnWaveAtk()
{
    int aws;
    float v[4];

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ > 72 )
        {
            m_anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunk( "ANM_xx11wave" ), 0 );
            actCount = 0;
            actProccess++;
            scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f,
                                   384.0f );
            ccBossEffWaveShockCreate( pos, dirc, 1.0f );
        }
        if ( anm->frameNow == 10 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( anm->frameNow == 65 )
        {
            ccSeOn3D( 224, pos );
        }
        break;
    case 1:
        if ( actCount++ == 25 )
        {
            ccBossSkillDamage( this, pos, 0 );
        }
        if ( bossCam )
        {
            v[0] = 35.0f;
            v[1] = 35.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam( v );
        }
        aws = m_anmw->AnimateForward();
        m_anmw->SetMatrix_PosRotZYX( pos, dirc );
        DrawParts( m_anmw, 0 );
        if ( anmStatus && aws )
        {
            ChangeNextPattern();
        }
    }
    SpdDown( 0.0f, 5.0f );
}
#endif

/*
================
ccBoss01::OnDataDrainAtk
================
*/
void ccBoss01::OnDataDrainAtk()
{
    int pn;
    int count;

    count = actCount++;
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( targetChar == 0 )
            {
                ChangeNextPattern();
                return;
            }
        }
        CalcTargetInfo();
        LockPlayer( 0 );
        if ( _g_bossEffManager )
        {
            _g_bossEffManager->OnCinemaMode( -1 );
        }
        actCount = 0;
        actProccess++;
    case 1:
        if ( count == 45 )
        {
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 20, 1 << pn );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            if ( actCount++ >= 2 )
            {
                if ( ccCheckTarget( targetChar ) )
                {
                    targetChar->EntryAffect( this, 13, 0, 0, 0 );
                }
                UnlockPlayer();
                if ( _g_bossEffManager )
                {
                    _g_bossEffManager->OffCinemaMode();
                }
                ChangeNextPattern();
            }
        }
        break;
    }
    SpdDown( 0.0f, 5.0f );
}

/*
================
ccBoss01::OnMagicAtk
================
*/
#ifdef NON_MATCHING // 0047e6a0 OnMagicAtk__8ccBoss01Fv OPEN: 178 of 498 words, size: retail keeps the new ccLayer in a stack slot (sp+220) through the inline constructor (frame 224 for 208), the same wall as WORLD_MAN::GO; the rest of the body matches
void ccBoss01::OnMagicAtk()
{
    switch ( actProccess )
    {
    case 0:
        if ( !ccCheckTarget( targetChar ) )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) )
            {
                ChangeNextPattern();
                return;
            }
            CalcTargetInfo();
        }
        LockPlayer( 1 );
        if ( CheckStageEffect( m_stageEffId ) )
        {
            EndStageEffect( m_stageEffId, 0, -1 );
        }
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEffId = BeginStageEffect( 0x64000000, 15, 15, 32767 );
        EraseCmndTarget();
        if ( ccMenu )
        {
            ccMenu->cursolOff = 1;
        }
        anm->SetAnm( ccsc, "ANM_ex11mag0", 0 );
        ccBossEffMagicSquareCreate( pos, 0 );
        ccSeOn3D( 225, pos );
        if ( _g_bossEffManager )
        {
            _g_bossEffManager->OnCinemaMode( 2 );
        }
        actProccess++;
        break;
    case 1:
        if ( actCount++ == 30 )
        {
            float d[4];
            float tpos[4];
            float v;
            float genR;
            float outR;
            int num;
            int life;
            int id;
            int i;
            ccChar *ch;

            sceVu0CopyVector( tpos, targetPos );
            tpos[2] = 1000.0f;
            ccVu0ClearVector( d );
            d[0] = 1.5707964f;
            d[3] = 1.0f;
            v = 10.0f;
            outR = 200.0f;
            genR = 200.0f;
            num = 8;
            life = 100;
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
                {
                    sceVu0CopyVector( tpos, ch->pos );
                    tpos[2] = 1000.0f;
                    id = ccBossEffForceGeneratorCreate( tpos, d, v, genR, outR,
                                                        num, life, 8 );
                    m_effForce = ccGetBossEffAdrs( id );
                    ccSeOn3D( 226, pos );
                }
            }
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ == 130 )
        {
            ccSeOn3D( 227, pos );
        }
        if ( m_effForce->m_bEnabled == 0 )
        {
            float tdirc[4];
            float param[4];
            float tpos[4];

            sceVu0CopyVector( tpos, targetPos );
            ccVu0ClearVector( tdirc );
            tdirc[2] = targetDirc;
            param[0] = 0.0f;
            param[1] = 0.33333334f;
            param[2] = 10.0f;
            m_effForce = ccGetBossEffAdrs(
                ccBossEffAutoSamonRingCreate( tpos, tdirc, param, 35 ) );
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( m_effForce->m_bEnabled == 0 )
        {
            int allDead;
            int i;
            float tpos[4];
            ccLayer *revLayer;

            allDead = 1;
            for ( i = 0; i < 3; i++ )
            {
                ccChar *ch;
                int id;

                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
                {
                    sceVu0CopyVector( tpos, ch->pos );
                    id = ccBossEffIceBreakCreate( tpos, 2.0f );
                    m_effIceBreak = ccGetBossEffAdrs( id );
                    allDead = 0;
                }
            }
            if ( allDead )
            {
                int id;

                id = ccBossEffIceBreakCreate( targetPos, 2.0f );
                m_effIceBreak = ccGetBossEffAdrs( id );
            }
            revLayer = new ccLayer( 1, sysLayer.view );
            revLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f,
                                      1.0f, 1.0f );
            m_revLayer = revLayer;
            m_br = new ccBufferReverce();
            OffDraw();
            EndStageEffect( m_stageEffId, 0x64000000, 15 );
            ccSeOn( 228 );
            actProccess++;
        }
        break;
    case 4:
        if ( actCount++ == 15 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        }
        if ( m_effIceBreak->m_bEnabled == 0 )
        {
            OnDraw();
            EntryCmndTarget();
            if ( ccMenu )
            {
                ccMenu->cursolOff = 0;
            }
            UnlockPlayer();
            EndStageEffect( m_stageEffId, 0x64000000, 15 );
            m_effIceBreak = 0;
            ccBossSkillDamage( this, targetPos, 2 );
            delete m_br;
            delete m_revLayer;
            ccSeOn3DNote( 66, pos, 52 );
            ccSeOn3D( 65, pos );
            ccSeOn3D( 56, pos );
            if ( _g_bossEffManager )
            {
                _g_bossEffManager->OffCinemaMode();
            }
            ChangeNextPattern();
        }
        else
        {
            ccLayer::active = m_revLayer;
            m_br->MakePacket();
        }
        break;
    }
}
#endif

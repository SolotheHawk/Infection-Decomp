// boss08_c.cpp -- ccBoss08_c: the eighth phase boss's third form, and its
// eyes

#include "source/boss08_c.h"
#include "source/areab0.h"
#include "source/boss02.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/evmng.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static char *boss08cAnmTbl[23] =
{
    "ANM_ex8lnut1", 0, 0, 0, 0, 0, "ANM_ex8tea1",
};

static char *boss08KillerEyeAnmTbl[20] =
{
    "ANM_ex8nut7",
};

static int boss08CNormalActTbl[44] =
{
    2, 90, 17, 7, 18, 45, 2, 150,
    1, 2, 300, 18, 47, 7, 2, 150,
    2, -3, 14, 2, 150, 1, 2, 150,
    18, 45, 2, 150, 18, 46, 7, 2,
    150, 2, -3, 16, 2, 150, 17, 7,
    2, -3, 15, -1,
};

static int boss08KillerEyeActTbl[4] =
{
    2, 240, 17, -1,
};

static int boss08DownnerEyeActTbl[4] =
{
    2, 480, 17, -1,
};

static int boss08RipsEyeActTbl[4] =
{
    2, 960, 17, -1,
};

static char *boss08EyeAnmTbl[15] =
{
    "ANM_ex8nut6",
};

// invented names: take the killer eyes still alive out of the command targets
// and put them back
inline void ccBoss08_c::_EraseEyeTargets()
{
    ccBoss08KillerEye *eye;
    int i;

    eye = m_killerEyeTbl;
    for ( i = 0; i < 3; i++ )
    {
        if ( !eye->CheckExit() )
        {
            eye->EraseCmndTarget();
        }
        eye++;
    }
}

inline void ccBoss08_c::_EntryEyeTargets()
{
    ccBoss08KillerEye *eye;
    int i;

    eye = m_killerEyeTbl;
    for ( i = 0; i < 3; i++ )
    {
        if ( !eye->CheckExit() )
        {
            eye->EntryCmndTarget();
        }
        eye++;
    }
}

// invented name: gives the killer eyes and the boss itself one transparency
inline void ccBoss08_c::_SetKillerTransparency( float t )
{
    ccBoss08KillerEye *eye;
    int i;

    eye = m_killerEyeTbl;
    for ( i = 0; i < 3; i++ )
    {
        ccBoss08KillerEye *e = &eye[i];

        e->transparency = t;
        e->setTransparency = t;
    }
    transparency = t;
    setTransparency = t;
}

// invented name: the camera position at the offset (x, 0, z), turned by d,
// from base
inline void ccBoss08_c::_CalcCamPos( float *cp, float *base, float d, float x, float z )
{
    float ep[4];
    float mat[4][4];
    float vpP[4];

    ccVu0ClearVector( ep );
    ep[0] = x;
    ep[2] = z;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixZ( mat, mat, d );
    sceVu0ApplyMatrix( ep, mat, ep );
    ccTransPosW2P( vpP, base );
    sceVu0AddVector( cp, vpP, ep );
    ccTransPosP2W( cp, cp );
}

/*
================
ccThBoss08cDelete
================
*/
static void ccThBoss08cDelete( void *bs )
{
    delete (ccBoss08_c *)bs;
}

/*
================
ccThBoss08c_Main
================
*/
void ccThBoss08c_Main( ccTscb *tscb )
{
    ccBoss08_c *bs_c;

    bs_c = new ccBoss08_c;
    tscb->func = ccThBoss08cDelete;
    tscb->tmng = bs_c;
    tscb->param[1] = (int)bs_c;
    do
    {
        tscb->Breath( 1 );
        font->SetType( 0 );
        bs_c->Main();
    } while ( !bs_c->CheckExit() );
}

/*
================
_RefrectLaserCB
================
*/
void _RefrectLaserCB( ccChar *ch )
{
    ccBoss08Eye *eye;
    int type;
    int i;
    float pos[4];
    float d[4];
    float param[4];

    sceVu0CopyVector( pos, ch->pos );
    for ( i = 0; i < 3; i++ )
    {
        ccVu0ClearVector( param );
        ccVu0ClearVector( d );
        d[0] = ccRandF( 3.1415927f );
        d[2] = ccRandF( 3.1415927f );
        type = abs( ccRand() ) & 7;
        param[0] = 0.5f;
        param[1] = 1.0f;
        param[3] = 40.0f;
        ccBossEffAutoSamonRingCreate( pos, d, param, type + 190 );
    }
    eye = (ccBoss08Eye *)ch;
    eye->Order( 23 );
}

/*
================
ccBoss08_c::ccBoss08_c
================
*/
ccBoss08_c::ccBoss08_c()
{
    int i;
    ccBoss08KillerEye *eye;

    SetBaseParam( ccGetBossParam( 9 ), &param );
    actAnmTbl = boss08cAnmTbl;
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
    ccsc = ccStream::GetCCSAdrs( "x81" );
    anm = new ccAnm;
    anm->SetAnm( ccsc, actAnmTbl[0], 0 );
    dmyEye = (ccDummyPosChunk *)ccsc->GetChunkAdrsF( "DMY_dummy1", 0 );
    anmw = new ccAnm;
    anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
    ccEntryCmnd( this );
    SetupSlave();
    InitCenterPos();
    InitStageEffect();
    ChangeAction( 0, 0, 1 );
    cheatHP = 0;
    SetPatternMode( 0 );
    m_bossEff = 0;
    ccVu0ClearVector( m_camSpeed );
    ccVu0ClearVector( m_eyeCenterOffset );
    OffPauseSlave();
    m_slvAtkMode = 1;
    m_attackIndex = 0;
    cmn_thisPtr = this;
    InitBossCamera( 450.0f, 1000.0f );
    bossCam->Xrot = atan2f( 350.0f, 1000.0f );
    ccStartBossBlur( bossBlur );
    ccSetBossBlurColor( bossBlur, 0x48808080 );
    ccSetBossBlurScale( bossBlur, 1.01f );
    eye = m_killerEyeTbl;
    for ( i = 0; i < 3; i++ )
    {
        eye->SetMaster( this, i );
        eye++;
    }
}

/*
================
ccBoss08_c::~ccBoss08_c
================
*/
ccBoss08_c::~ccBoss08_c()
{
    ccBoss08Eye *eyeTbl;

    eyeTbl = (ccBoss08Eye *)slaveCtrl[0];
    delete anm;
    delete [] eyeTbl;
    delete anmw;
}

/*
================
ccBoss08_c::TeraLaserDamageCB
================
*/
int ccBoss08_c::TeraLaserDamageCB( float *p )
{
    ccBossSkillDamage( cmn_thisPtr, p, 56 );
    return 1;
}

/*
================
ccBoss08_c::Affect
================
*/
void ccBoss08_c::Affect()
{
    ccBoss::Affect();
    switch ( affectType )
    {
    case 1:
    case 3:
        if ( !CheckExit() && HP <= 0 )
        {
            ccRequestBossStream( ccMenu, 86, 0 );
            ccDeleteCmnd( this );
            OffDraw();
            OnExit();
        }
        break;
    }
}

/*
================
ccBoss08_c::OnExit
================
*/
void ccBoss08_c::OnExit()
{
    ccBoss08KillerEye *eye;
    int i;

    eye = m_killerEyeTbl;
    for ( i = 0; i < 3; i++ )
    {
        eye->OnExit();
        ccDeleteCmnd( eye );
        eye++;
    }
    exit = 1;
}

/*
================
ccBoss08_c::Main
================
*/
void ccBoss08_c::Main()
{
    ccBoss::Main();
}

/*
================
ccBoss08_c::PreDrawAnm
================
*/
void ccBoss08_c::PreDrawAnm()
{
    float p[4];

    ccBoss::PreDrawAnm();
    sceVu0ApplyMatrix( p, anm->lwMatrix, dmyEye->pos );
    ccTransPosW2P( p, p );
    sceVu0SubVector( m_eyeCenterOffset, p, posP );
}

/*
================
ccBoss08_c::Think
================
*/
void ccBoss08_c::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
    case 2:
        OnThinkDmg();
        break;
    case 14:
        break;
    case 3:
        OnThinkLaser();
        break;
    case 4:
        OnThinkDataDrain();
        break;
    case 5:
        OnThinkTeraLaser();
        break;
    case 6:
        OnThinkWave();
        break;
    case 20:
        OnThinkEntryEye();
        break;
    case 21:
        OnThinkSlaveAttack();
        break;
    case 8:
        OnThinkWander();
        break;
    }
}

/*
================
ccBoss08_c::SetPatternMode
================
*/
void ccBoss08_c::SetPatternMode( int m )
{
    int *tbl;

    switch ( m )
    {
    case 0:
        tbl = boss08CNormalActTbl;
        break;
    }
    SetPatternTbl( tbl );
    m_patMode = m;
    patIndex = ExecPatternIndex( tbl, 0 );
}

/*
================
ccBoss08_c::ExecPatternIndex
================
*/
int ccBoss08_c::ExecPatternIndex( int *_patTbl, int _index )
{
    int index;
    int pattern;
    // the debug info records these three; nothing reads them
    int af = 0;
    short an = 0;
    int slave = 0;
    int i;
    ccBoss08KillerEye *eye;

    index = _index;
    {
  top:
        pattern = _patTbl[index++];
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        if ( pattern == -1 )
        {
            pattern = _patTbl[0];
            index = 1;
        }
        patNum = pattern;
        OffPauseSlave();
        switch ( pattern )
        {
        case 18:
            _SetAttackSlave( _patTbl[index++] );
            ChangeAction( 21, 3, 1 );
            break;
        case 16:
            OnPauseSlave();
            ChangeAction( 5, 3, 1 );
            break;
        case 14:
            OnPauseSlave();
            ChangeAction( 3, 3, 1 );
            break;
        case 15:
            OnPauseSlave();
            ChangeAction( 4, 3, 1 );
            break;
        case 17:
            eye = m_killerEyeTbl;
            for ( i = 0; i < 3; i++ )
            {
                if ( !eye[i].CheckExit() )
                {
                    goto top;
                }
            }
            ChangeAction( 20, 3, 1 );
            break;
        case 1:
            ChangeAction( 6, 3, 1 );
            break;
        default:
            index = ccBoss::ExecPatternIndex( _patTbl, _index );
            break;
        }
        return index;
    }
}

/*
================
ccBoss08_c::OnMagicCamera
================
*/
void ccBoss08_c::OnMagicCamera( float *vp, float *d, float *offset, int id )
{
    float mat[4][4];
    float cp[4];
    float op[4];
    float vpP[4];
    float cpP[4];

    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixX( mat, mat, d[0] );
    sceVu0RotMatrixY( mat, mat, d[1] );
    sceVu0RotMatrixZ( mat, mat, d[2] );
    sceVu0ApplyMatrix( op, mat, offset );
    ccTransPosW2P( vpP, vp );
    sceVu0AddVector( cpP, op, vpP );
    ccTransPosP2W( cp, cpP );
    if ( id == 3 )
    {
        changeCamera( 3 );
        cameraSetPos( cp, 3 );
        cameraSetView( vp, 3 );
    }
    else if ( bossCam && id == 2 )
    {
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        bossCam->SetFreeCamPosView( cp, vp );
    }
}

/*
================
ccBoss08_c::OnPauseSlave
================
*/
void ccBoss08_c::OnPauseSlave()
{
    m_pauseSlaveFlag = 1;
}

/*
================
ccBoss08_c::OffPauseSlave
================
*/
void ccBoss08_c::OffPauseSlave()
{
    m_pauseSlaveFlag = 0;
}

/*
================
ccBoss08_c::IsValidArea
================
*/
int ccBoss08_c::IsValidArea( float *p )
{
    float pp[4];
    float cp[4];

    ccVu0ClearVector( cp );
    ccTransPosW2P( pp, p );
    ccTransPosW2P( cp, cp );
    if ( ccGetDist( cp, pp ) >= 1000.0f )
    {
        return 0;
    }
    return 1;
}

/*
================
ccBoss08_c::OnThinkNeutral
================
*/
void ccBoss08_c::OnThinkNeutral()
{
    int i;
    ccBoss08KillerEye *eye;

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
    else if ( m_stopTime == -3 )
    {
        eye = m_killerEyeTbl;
        for ( i = 0; i < 3; i++ )
        {
            if ( !eye->CheckExit() && eye->CheckActNum() )
            {
                return;
            }
            eye++;
        }
    }
    targetChar = SelectTarget( 0, 999999.0f );
    if ( ccCheckTarget( targetChar ) )
    {
        CalcTargetInfo();
        ChangeNextPattern();
        ccSetDirc( &dirc[2], targetDirc, 256 );
    }
}

/*
================
ccBoss08_c::OnThinkDmg
================
*/
void ccBoss08_c::OnThinkDmg()
{
    ChangeAction( 0, 1, 0 );
}

/*
================
ccBoss08_c::OnThinkDataDrain
================
*/
void ccBoss08_c::OnThinkDataDrain()
{
    int pn;

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            LockPlayer( 0 );
            _EraseEyeTargets();
            EraseCmndTarget();
            OnPauseSlave();
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 101, 1 << pn );
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            OffPauseSlave();
            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
            }
            UnlockPlayer();
            _EntryEyeTargets();
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss08_c::OnThinkEntryEye
================
*/
void ccBoss08_c::OnThinkEntryEye()
{
    int count;

    count = actCount++;
    switch ( actProccess )
    {
    case 0:
    {
        float cp[4];
        float vp[4];
        float d;
        float ep[4];

        LockPlayer( 1 );
        _EraseEyeTargets();
        EraseCmndTarget();
        dirc[2] = centerDirc;
        d = dirc[2] - 0.7853982f;
        if ( d < -3.1415927f )
        {
            d += 6.2831855f;
        }
        else if ( d > 3.1415927f )
        {
            d -= 6.2831855f;
        }
        sceVu0ApplyMatrix( vp, anm->lwMatrix, dmyEye->pos );
        _CalcCamPos( cp, vp, d, 1500.0f, -100.0f );
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        bossCam->SetFreeCamPosView( cp, vp );
        sceVu0ApplyMatrix( ep, anm->lwMatrix, dmyEye->pos );
        ccBossEffGenerateEyeCreate( ep );
        EntryKiller( 3 );
        actCount = 0;
        actProccess++;
        break;
    }
    case 1:
    {
        float cp[4];
        float vp[4];
        float d;
        float v[4];

        if ( count >= 90 )
        {
            if ( count == 90 )
            {
                d = dirc[2] - 0.5235988f;
                if ( d < -3.1415927f )
                {
                    d += 6.2831855f;
                }
                sceVu0CopyVector( vp, pos );
                vp[2] = 200.0f;
                _CalcCamPos( cp, pos, d, 2000.0f, 50.0f );
                bossCam->SetFreeCamPosView( cp, vp );
            }
            else if ( count == 220 )
            {
                actProccess++;
                actCount = 0;
                return;
            }
            sceVu0CopyVector( cp, bossCam->CamPos );
            ccVu0ClearVector( v );
            d = dirc[2];
            _CalcCamPos( v, v, d, 6.6666665f, 0.0f );
            sceVu0AddVector( cp, cp, v );
            if ( bossCam->ResetFlg == 5 )
            {
                sceVu0CopyVector( bossCam->CamPos, cp );
            }
        }
        break;
    }
    case 2:
        UnlockPlayer();
        _EntryEyeTargets();
        EntryCmndTarget();
        bossCam->SetMode( 6, 0.0f, 0, 0 );
        ChangeNextPattern();
        break;
    }
}

/*
================
ccBoss08_c::OnThinkWave
================
*/
#ifdef NON_MATCHING // 004b36c0 OnThinkWave__10ccBoss08_cFv OPEN: 95 of 169 words, register/schedule: float-load order of the EntryFlash constants; exact with uninit set 4 (config/uninit.tsv row: source/boss08_c.cpp OnThinkWave__10ccBoss08_cFv 4)
void ccBoss08_c::OnThinkWave()
{
    int aws;
    float v[4];

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
        {
            ExecPattern( 2, -1, 0, 0 );
            break;
        }
        CalcTargetInfo();
        anmw->SetAnm( anmw->anmChunk, 0 );
        anmw->frameSpd = 0x200;
        actProccess++;
        break;
    case 1:
        if ( anm->frameNow >= 70 )
        {
            if ( anm->frameNow == 70 )
            {
                ccEntryScreenFlash( 15, 0x80e0ffff, SCREEN_WIDTH, SCREEN_HEIGHT );
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
            }
            else if ( anm->frameNow == 85 )
            {
                ccBossSkillDamage( this, pos, 59 );
            }
            v[0] = v[1] = v[2] = 50.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam( v );
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            worldman->SetActiveLayer( 3 );
            anmw->Draw();
            worldman->SetActiveLayer( 0 );
            if ( aws && anmStatus )
            {
                ChangeNextPattern();
            }
        }
        break;
    }
}
#endif

/*
================
ccBoss08_c::OnThinkTeraLaser
================
*/
void ccBoss08_c::OnThinkTeraLaser()
{
    switch ( actProccess )
    {
    case 0:
    {
        float p[4];
        float d[4];
        float offset[4];

        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
            break;
        }
        CalcTargetInfo();
        sceVu0CopyVector( p, pos );
        sceVu0CopyVector( d, dirc );
        ccVu0ClearVector( offset );
        offset[0] = 3000.0f;
        offset[2] = 200.0f;
        OnMagicCamera( p, d, offset, 2 );
        p[2] += 200.0f;
        LockPlayer( 1 );
        _EraseEyeTargets();
        EraseCmndTarget();
        OffBodyHit();
        m_pauseSlaveFlag = 1;
        sceVu0CopyVector( m_oldPos, pos );
        actProccess++;
        break;
    }
    case 1:
    {
        int i;
        ccBoss08Eye *eye;
        float t;

        t = transparency;
        t -= 0.033333335f;
        if ( t <= 0.0f )
        {
            t = 0.0f;
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                eye->transparency = t;
                eye->setTransparency = t;
                eye++;
            }
            {
                int i;
                ccBoss08KillerEye *killer;

                killer = m_killerEyeTbl;
                for ( i = 0; i < 3; i++ )
                {
                    ccDeleteCmnd( &killer[i] );
                    killer[i].OnExit();
                }
            }
            _SetKillerTransparency( t );
            actProccess++;
        }
        else
        {
            int i;

            _SetKillerTransparency( t );
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                t = eye->transparency;
                t -= 0.033333335f;
                if ( t <= 0.0f )
                {
                    t = 0.0f;
                }
                eye->transparency = t;
                eye->setTransparency = t;
                eye++;
            }
        }
        break;
    }
    case 2:
    {
        float p[4];
        float d[4];
        float offset[4];

        CalcTeraLaserPos();
        sceVu0CopyVector( p, targetPos );
        sceVu0CopyVector( d, dirc );
        ccVu0ClearVector( offset );
        offset[0] = 1500.0f;
        offset[2] = 200.0f;
        p[2] += 100.0f;
        OnMagicCamera( p, d, offset, 2 );
        actProccess++;
        break;
    }
    case 3:
    {
        int i;
        ccBoss08Eye *eye;
        float t;

        eye = (ccBoss08Eye *)slaveCtrl[0];
        for ( i = 0; i < 16; i++ )
        {
            t = eye->setTransparency;
            t += 0.033333335f;
            if ( t >= 1.0f )
            {
                t = 1.0f;
            }
            eye->transparency = t;
            eye->setTransparency = t;
            eye++;
        }
        if ( actCount++ == 30 )
        {
            ccVu0ClearVector( actDirc );
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 4:
    {
        float cp[4];
        float cpP[4];
        float vp[4];
        float offset[4];
        float m[4][4];
        float targetPosP[4];

        actDirc[2] += 0.044879895f;
        if ( actDirc[2] > 3.1415927f )
        {
            actDirc[2] -= 6.2831855f;
        }
        ccTransPosW2P( targetPosP, targetPos );
        ccVu0ClearVector( offset );
        offset[0] = 1000.0f;
        offset[2] = 100.0f;
        sceVu0UnitMatrix( m );
        sceVu0RotMatrixZ( m, m, actDirc[2] );
        sceVu0ApplyMatrix( offset, m, offset );
        sceVu0AddVector( cpP, targetPosP, offset );
        ccTransPosP2W( cp, cpP );
        if ( bossCam->ResetFlg == 5 )
        {
            sceVu0CopyVector( bossCam->CamPos, cp );
        }
        sceVu0CopyVector( vp, targetPos );
        vp[2] += 100.0f;
        if ( bossCam->ResetFlg == 5 )
        {
            sceVu0CopyVector( bossCam->CamView, vp );
        }
        if ( actCount++ == 90 )
        {
            float cp[4];
            float vp[4];
            float rot[4];

            sceVu0CopyVector( cp, targetPos );
            cp[2] += 3000.0f;
            sceVu0CopyVector( vp, targetPos );
            bossCam->SetFreeCamPosView( cp, vp );
            cameraGetRot( rot, camID );
            rot[2] = 0.0f;
            cameraSetRot( rot, camID );
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 5:
    {
        int i;
        ccBoss08Eye *eye;
        float posTbl[16][4];

        if ( actCount++ == 30 )
        {
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                sceVu0CopyVector( posTbl[i], eye[i].pos );
            }
            m_bossEff = ccBossEffLaserRainCreate2( targetPos, 500.0f, posTbl, 16 );
            ccStartBossBlur( bossBlur );
            ccSetBossBlurScale( bossBlur, 1.05f );
            ccVu0ClearVector( m_camSpeed );
            m_camSpeed[2] = 500.0f;
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 6:
    {
        int count;
        float cp[4];
        float cpP[4];
        float vpP[4];
        float offset[4];
        float mat[4][4];

        count = actCount++;
        if ( count >= 15 )
        {
            sceVu0CopyVector( cp, bossCam->CamPos );
            sceVu0AddVector( cp, cp, m_camSpeed );
            if ( bossCam->ResetFlg == 5 )
            {
                sceVu0CopyVector( bossCam->CamPos, cp );
            }
            m_camSpeed[2] -= 10.0f;
            if ( m_camSpeed[2] < 50.0f )
            {
                m_camSpeed[2] = 0.0f;
                ccEndBossBlur( bossBlur );
                sceVu0CopyVector( cpP, bossCam->CamPos );
                sceVu0CopyVector( vpP, bossCam->CamView );
                ccTransPosW2P( cpP, cpP );
                ccTransPosW2P( vpP, vpP );
                ccVu0ClearVector( dirc );
                dirc[1] = atan2f( cpP[2] - vpP[2], ccGetDist( cpP, vpP ) );
                dirc[2] = ccGetDirc( cpP, vpP );
                cameraGetPos( pos, camID );
                ccTransPosW2P( posP, pos );
                posP[2] -= 2000.0f;
                sceVu0UnitMatrix( mat );
                sceVu0RotMatrixZ( mat, mat, dirc[2] );
                sceVu0RotMatrixY( mat, mat, dirc[1] );
                sceVu0RotMatrixX( mat, mat, dirc[0] );
                sceVu0ApplyMatrix( offset, mat, m_eyeCenterOffset );
                sceVu0SubVector( posP, posP, offset );
                ccTransPosP2W( pos, posP );
                sceVu0CopyVector( actPos, m_eyeCenterOffset );
                actCount = 0;
                actProccess++;
            }
        }
        break;
    }
    case 7:
    {
        float t;
        float cp[4];
        float cpP[4];
        float ep[4];
        float epP[4];
        float vp[4];
        float vpP[4];

        t = transparency;
        t += 0.033333335f;
        if ( t >= 1.0f )
        {
            t = 1.0f;
            actCount = 0;
            actProccess++;
            cameraGetPos( pos, camID );
            ccTransPosW2P( posP, pos );
            posP[2] -= 2000.0f;
            ccTransPosP2W( pos, posP );
            ccVu0ClearVector( dirc );
            sceVu0AddVector( epP, posP, actPos );
            ccTransPosP2W( ep, epP );
            sceVu0CopyVector( vpP, epP );
            vpP[1] += -1097.0f;
            vpP[2] += 313.0f;
            ccTransPosP2W( vp, vpP );
            sceVu0CopyVector( cpP, epP );
            cpP[1] += -1707.0f;
            cpP[2] += 600.0f;
            ccTransPosP2W( cp, cpP );
            bossCam->SetFreeCamPosView( cp, vp );
        }
        _SetKillerTransparency( t );
        break;
    }
    case 8:
    {
        int i;
        ccBoss08Eye *eye;
        int count;
        float p[4];
        float s[4];

        count = actCount++;
        ccVu0ClearVector( dirc );
        if ( count == 0 )
        {
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
        }
        else if ( count == 15 )
        {
            m_bossEff->m_bEnabled = 0;
            sceVu0ApplyMatrix( p, anm->lwMatrix, dmyEye->pos );
            ccTransPosW2P( p, p );
            p[1] -= 200.0f;
            ccTransPosP2W( p, p );
            ccVu0ClearVector( s );
            s[0] = s[1] = 5.0f;
            s[2] = 1.5f;
            m_bossEff = ccBossEffTeraLaserCreate( p, dirc, s, targetPos,
                                                  TeraLaserDamageCB );
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                eye[i].OffDraw();
            }
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 9:
    {
        int i;
        ccBoss08Eye *eye;

        if ( m_bossEff && !m_bossEff->m_bEnabled )
        {
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                eye[i].OnDraw();
            }
            pos[2] = 0.0f;
            sceVu0CopyVector( pos, m_oldPos );
            OnBodyHit();
            ccVu0ClearVector( dirc );
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
            m_bossEff = 0;
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            UnlockPlayer();
            _EntryEyeTargets();
            EntryCmndTarget();
            m_pauseSlaveFlag = 0;
            ChangeNextPattern();
        }
        break;
    }
    }
}

/*
================
ccBoss08_c::OnThinkSlaveAttack
================
*/
#ifdef NON_MATCHING // 004b4950 OnThinkSlaveAttack__10ccBoss08_cFv OPEN: 5 of 155 words, register/schedule: retail keeps the constant 1 in v1 (flag store and mode compare) and this in a0; compiled puts it in a0
void ccBoss08_c::OnThinkSlaveAttack()
{
    ccBoss08KillerEye *eye;
    int bFind;
    int i;
    int slaveType;

    bFind = 0;
    slaveType = m_attackSlave;
    switch ( actProccess )
    {
    case 0:
        m_pauseSlaveFlag = 1;
        if ( m_slvAtkMode == 1 )
        {
            if ( checkPartyAnnihilation() || compulsionGameOver )
            {
                ExecPattern( 2, -1, 0, 0 );
            }
            else
            {
                actProccess++;
            }
        }
        break;
    case 1:
        eye = m_killerEyeTbl;
        if ( slaveType == -1 )
        {
            int id;
            int types[3] = { 45, 47, 46 };

            id = abs( ccRand() % 3 );
            slaveType = types[id];
        }
        for ( i = 0; i < 3; i++ )
        {
            if ( !eye->CheckExit() && eye->base->id == slaveType )
            {
                eye->Attack();
                bFind = 1;
                break;
            }
            eye++;
        }
        if ( bFind )
        {
            actProccess++;
        }
        else
        {
            m_pauseSlaveFlag = 0;
            ChangeNextPattern();
        }
        break;
    case 2:
        if ( m_slvAtkMode == 1 )
        {
            m_pauseSlaveFlag = 0;
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss08_c::OnThinkWander
================
*/
void ccBoss08_c::OnThinkWander()
{
    int count;

    count = actCount++;
    if ( count >= 150 )
    {
        moveSpd = 0;
        ChangeNextPattern();
    }
    else
    {
        if ( !IsValidArea( pos ) )
        {
            moveDirc = centerDirc;
        }
        else if ( count % 80 == 0 )
        {
            moveDirc = ccRandF( PI );
        }
        moveSpd = 30.0f;
    }
    dirc[2] = moveDirc;
}

/*
================
ccBoss08_c::OnThinkLaser
================
*/
#ifdef NON_MATCHING // 004b4ca0 OnThinkLaser__10ccBoss08_cFv OPEN: 54 of 594 words, register/schedule: float-load order of the EntryFlash constants; exact with uninit set 11,13 (config/uninit.tsv row: source/boss08_c.cpp OnThinkLaser__10ccBoss08_cFv 11,13)
void ccBoss08_c::OnThinkLaser()
{
    int count;

    count = actCount++;
    switch ( actProccess )
    {
    case 0:
        if ( checkPartyAnnihilation() || compulsionGameOver )
        {
            ExecPattern( 2, -1, 0, 0 );
            break;
        }
        targetChar = SelectTarget( 0, 999999.0f );
        CalcTargetInfo();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 3000 );
        LockPlayer( 0 );
        _EraseEyeTargets();
        EraseCmndTarget();
        m_pauseSlaveFlag = 1;
        actCount = 0;
        actProccess++;
        break;
    case 1:
    {
        float t;
        int i;
        ccBoss08Eye *eye;
        float cp[4];
        float vp[4];

        if ( count <= 60 )
        {
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                t = eye[i].transparency;
                t -= 0.016666668f;
                if ( t < 0.0f )
                {
                    t = 0.0f;
                }
                eye[i].transparency = t;
                eye[i].setTransparency = t;
            }
            if ( count == 60 )
            {
                SetupRefrectLaserPos();
                sceVu0ApplyMatrix( vp, anm->lwMatrix, dmyEye->pos );
                ccCalcOffsetPos( cp, targetPos, targetDirc, 3000.0f,
                                 1500.0f );
                bossCam->SetMode( 5, 0.0f, 0, 0 );
                bossCam->SetFreeCamPosView( cp, vp );
                dirc[2] = targetDirc;
                actProccess++;
                actCount = 0;
            }
        }
        break;
    }
    case 2:
    {
        float t;
        int i;
        ccBoss08Eye *eye;

        if ( count <= 60 )
        {
            eye = (ccBoss08Eye *)slaveCtrl[0];
            for ( i = 0; i < 16; i++ )
            {
                t = eye[i].transparency;
                t += 0.016666668f;
                if ( t > 1.0f )
                {
                    t = 1.0f;
                }
                eye[i].transparency = t;
                eye[i].setTransparency = t;
            }
            if ( count == 60 )
            {
                actProccess++;
                actCount = 0;
            }
        }
        break;
    }
    case 3:
    {
        ccParticleForceFieldParam *ff;
        float genPos[4];

        sceVu0ApplyMatrix( genPos, anm->lwMatrix, dmyEye->pos );
        ff = g_energyChargeForceField;
        m_genEnergy = new ccParticleGenerator( &g_energyChargeGenerator[2],
                                               &ff[2], &ff[5], 0, 0 );
        sceVu0CopyVector( m_genEnergy->pos, genPos );
        m_genEnergy->distSW = 0;
        startParticleGenerator( m_genEnergy );
        actCount = 0;
        actProccess++;
        break;
    }
    case 4:
        if ( count == 60 )
        {
            m_genEnergy->ParticleKill();
            ccEntryScreenFlash( 10, 0x80e0ffff, SCREEN_WIDTH, SCREEN_HEIGHT );
            OffDraw();
            actProccess++;
        }
        break;
    case 5:
    {
        int tpNum;
        ccChar *tpCharTbl[16];
        float sp[4];
        float ep[4];
        float eyeCenter[4];
        ccIBossEff **effTbl;
        int aliveNum;
        int laserNum;
        int i;
        int k;
        ccChar *ch;

        tpNum = 0;
        sceVu0ApplyMatrix( eyeCenter, anm->lwMatrix, dmyEye->pos );
        effTbl = m_effLaser;
        aliveNum = 0;
        {
            int i;

            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ch && ch->condition.dead == 0 )
                {
                    aliveNum++;
                }
            }
        }
        laserNum = 16 / aliveNum;
        memset( effTbl, 0, sizeof( m_effLaser ) );
        sceVu0CopyVector( sp, eyeCenter );
        for ( i = 0; i < 3; i++ )
        {
            ch = ccPartyManager.memberChar[i];
            if ( ch && ch->condition.dead == 0 )
            {
                for ( k = 0; k < laserNum; k++ )
                {
                    CalcLaserTurningPoints( tpCharTbl, &tpNum );
                    sceVu0CopyVector( ep, ch->pos );
                    *effTbl = ccGetBossEffAdrs( ccBossEffRefrectionLaserCreate(
                        sp, ep, tpCharTbl, tpNum, _RefrectLaserCB ) );
                    effTbl++;
                }
            }
        }
        actProccess++;
        break;
    }
    case 6:
    {
        int allEnd;
        ccIBossEff **tbl;
        int i;

        allEnd = 1;
        tbl = m_effLaser;
        for ( i = 0; i < 16; i++ )
        {
            if ( *tbl && ( *tbl )->m_bEnabled )
            {
                allEnd = 0;
            }
            else
            {
                *tbl = 0;
            }
            tbl++;
        }
        if ( allEnd )
        {
            ccBossSkillDamage( this, targetPos, 58 );
            ResetRefrectLaserPos();
            OnDraw();
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            UnlockPlayer();
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            _EntryEyeTargets();
            EntryCmndTarget();
            m_pauseSlaveFlag = 0;
            ChangeAction( 0, 1, 0 );
        }
        break;
    }
    }
}
#endif

/*
================
ccBoss08_c::ChangeAction
================
*/
void ccBoss08_c::ChangeAction( short n, short forbid, int af )
{
    int i;
    ccBoss08Eye *eye;
    int chg;

    chg = 0;
    switch ( forbid )
    {
    case 0:
        if ( !actForbid )
        {
            chg = 1;
        }
        break;
    case 1:
        actForbid = 0;
        chg = 1;
        break;
    case 2:
        actForbid = forbid;
        chg = 1;
        break;
    case 3:
        actForbid = forbid;
        chg = 1;
        break;
    }
    if ( chg )
    {
        actNum = n;
        actProccess = 0;
        actCount = 0;
        eye = (ccBoss08Eye *)slaveCtrl[0];
        for ( i = 0; i < 16; i++ )
        {
            eye->Order( n );
            eye++;
        }
        if ( af )
        {
            if ( actAnmTbl[actNum] )
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] ), 0 );
                if ( !epitaph )
                {
                    if ( actNum == 12 )
                    {
                        epitaph = 1;
                    }
                }
            }
        }
    }
}

/*
================
ccBoss08_c::Slave
================
*/
void ccBoss08_c::Slave()
{
    ccBoss08KillerEye *eye;
    int m;
    ccBoss08Eye *tbl;

    tbl = (ccBoss08Eye *)slaveCtrl[0];
    for ( m = 16; m--; )
    {
        tbl->targetDirc = targetDirc;
        tbl->targetDist = targetDist;
        tbl->targetChar = targetChar;
        tbl->Main();
        tbl++;
    }
    m = 3;
    eye = m_killerEyeTbl;
    while ( m-- )
    {
        eye->Main();
        eye++;
    }
}

/*
================
ccBoss08_c::SetupSlave
================
*/
void ccBoss08_c::SetupSlave()
{
    float len = 0.0f; // recorded by the debug info; nothing reads it
    float dircY;
    float mat[4][4];
    float offset[4];
    ccBoss08Eye *eye;
    int i;

    ccTransPosW2P( posP, pos );
    eye = new ccBoss08Eye[16];
    slaveCtrl[0] = eye;
    slaveNum[0] = 16;
    for ( i = 0; i < 16; i++ )
    {
        eye->SetMaster( this, i );
        eye->OffExit();
        eye->Order( 0 );
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( offset );
        offset[0] = fabs( ccRandF( 1000.0f ) ) + 2000.0f;
        dircY = ccRandF( PI );
        if ( dircY < 0.5235988f )
        {
            dircY = 0.5235988f;
        }
        else if ( dircY > 2.617994f )
        {
            dircY = 2.617994f;
        }
        sceVu0RotMatrixY( mat, mat, -dircY );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0CopyVector( eye->m_posB, offset );
        ccTransPosW2P( eye->m_posBP, eye->m_posB );
        eye++;
    }
}

/*
================
ccBoss08_c::EntryKiller
================
*/
void ccBoss08_c::EntryKiller( int  )
{
    int alivedNum = 0; // recorded by the debug info; nothing reads it
    ccBoss08KillerEye *eye;
    int i;

    eye = m_killerEyeTbl;
    for ( i = 0; i < 3; i++ )
    {
        if ( eye->CheckExit() )
        {
            eye->Generate();
        }
        eye++;
    }
}

/*
================
ccBoss08_c::CalcTeraLaserPos
================
*/
void ccBoss08_c::CalcTeraLaserPos()
{
    float tpos[4];
    float tposP[4];
    float p[4];
    float offset[4];
    float mat[4][4];
    int i;
    float rot;
    ccBoss08Eye *eye = (ccBoss08Eye *)slaveCtrl[0];
    float RT[3] = { 1000.0f, 1500.0f, 2000.0f };
    float HD[4] = { 1000.0f, 750.0f, 500.0f, 250.0f };

    sceVu0CopyVector( tpos, targetPos );
    ccTransPosW2P( tposP, tpos );
    rot = 0.0f;
    for ( i = 0; i < 3; i++ )
    {
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = RT[0];
        offset[2] = HD[1];
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( p, tposP, offset );
        ccTransPosP2W( p, p );
        sceVu0CopyVector( eye[i].pos, p );
        rot += 2.0943952f;
        if ( rot > PI )
        {
            rot -= 6.2831855f;
        }
    }
    rot = 0.0f;
    for ( i = 3; i < 8; i++ )
    {
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = RT[1];
        offset[2] = HD[2];
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( p, tposP, offset );
        ccTransPosP2W( p, p );
        sceVu0CopyVector( eye[i].pos, p );
        rot += 1.2566371f;
        if ( rot > PI )
        {
            rot -= 6.2831855f;
        }
    }
    sceVu0CopyVector( p, tpos );
    rot = 0.0f;
    for ( i = 8; i < 16; i++ )
    {
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = RT[2];
        offset[2] = HD[3];
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( p, tposP, offset );
        ccTransPosP2W( p, p );
        sceVu0CopyVector( eye[i].pos, p );
        rot += 0.7853982f;
        if ( rot > PI )
        {
            rot -= 6.2831855f;
        }
    }
}

/*
================
ccBoss08_c::SetupRefrectLaserPos
================
*/
void ccBoss08_c::SetupRefrectLaserPos()
{
    int i;
    float tpos[4];
    float tposP[4];
    float p[4];
    float offset[4];
    float mat[4][4];
    ccBoss08Eye *eye = (ccBoss08Eye *)slaveCtrl[0];
    float RT[3] = { 1000.0f, 1500.0f, 2000.0f };
    float HD[4] = { 1000.0f, 2000.0f, 1000.0f, 250.0f };
    float rot;
    float BR;

    for ( i = 0; i < 16; i++ )
    {
        sceVu0CopyVector( eye[i].actPos, eye[i].pos );
    }
    sceVu0CopyVector( tpos, targetPos );
    ccTransPosW2P( tposP, tpos );
    BR = targetDirc - PI;
    if ( BR < -PI )
    {
        BR += 6.2831855f;
    }
    rot = BR - 1.5707964f;
    if ( rot < -PI )
    {
        rot += 6.2831855f;
    }
    for ( i = 0; i < 3; i++ )
    {
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = RT[0];
        offset[2] = HD[1];
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( p, tposP, offset );
        ccTransPosP2W( p, p );
        sceVu0CopyVector( eye[i].pos, p );
        rot += 1.5707964f;
        if ( rot > PI )
        {
            rot -= 6.2831855f;
        }
    }
    rot = BR - 1.5707964f;
    if ( rot < -PI )
    {
        rot += 6.2831855f;
    }
    for ( i = 3; i < 8; i++ )
    {
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = RT[1];
        offset[2] = HD[2];
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( p, tposP, offset );
        ccTransPosP2W( p, p );
        sceVu0CopyVector( eye[i].pos, p );
        rot += 0.7853982f;
        if ( rot > PI )
        {
            rot -= 6.2831855f;
        }
    }
    sceVu0CopyVector( p, tpos );
    rot = BR - 1.5707964f;
    if ( rot < -PI )
    {
        rot += 6.2831855f;
    }
    for ( i = 8; i < 16; i++ )
    {
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = RT[2];
        offset[2] = HD[3];
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( p, tposP, offset );
        ccTransPosP2W( p, p );
        sceVu0CopyVector( eye[i].pos, p );
        rot += 0.44879895f;
        if ( rot > PI )
        {
            rot -= 6.2831855f;
        }
    }
}

/*
================
ccBoss08_c::ResetRefrectLaserPos
================
*/
void ccBoss08_c::ResetRefrectLaserPos()
{
    int i;
    ccBoss08Eye *eye;

    eye = (ccBoss08Eye *)slaveCtrl[0];
    for ( i = 0; i < 16; i++ )
    {
        // retail never advances eye: every pass copies the first eye's position
        sceVu0CopyVector( eye->pos, eye->actPos );
    }
}

/*
================
ccBoss08_c::CalcLaserTurningPoints
================
*/
void ccBoss08_c::CalcLaserTurningPoints( ccChar * *chTbl, int *ptNum )
{
    int indexTbl[16];
    int index;
    int num;
    ccBoss08Eye *eye;

    eye = (ccBoss08Eye *)slaveCtrl[0];
    num = abs( ccRand() ) % 3 + 3;
    *ptNum = num;
    memset( indexTbl, 0, sizeof( indexTbl ) );
    while ( num-- )
    {
        index = abs( ccRand() % 16 );
        if ( indexTbl[index] )
        {
            for ( index = 0; index < 16; index++ )
            {
                if ( !indexTbl[index] )
                {
                    break;
                }
            }
        }
        indexTbl[index] = 1;
        *chTbl++ = &eye[index];
    }
}

/*
================
ccBoss08Eye::ccBoss08Eye
================
*/
ccBoss08Eye::ccBoss08Eye()
{
    int i;

    SetBaseParam( ccGetBossParam( 9 ), &param );
    actAnmTbl = boss08EyeAnmTbl;
    OffExit();
    OnDraw();
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x81" );
    anm = new ccAnm;
    ChangeAction( 0, 0, 4 );
    ccVu0ClearVector( pos );
    ccTransPosW2P( posP, pos );
    ccVu0ClearVector( m_posB );
    ccVu0ClearVector( m_posBP );
    ccVu0ClearVector( m_moveVectorB );
    m_moveSpdB = 0.0f;
    m_moveDircB = 0.0f;
    ccVu0ClearVector( m_rotDirc );
    for ( i = 0; i < 3; i++ )
    {
        m_rotDirc[i] = ccRandF( 0.017453292f );
    }
}

/*
================
ccBoss08Eye::~ccBoss08Eye
================
*/
ccBoss08Eye::~ccBoss08Eye()
{
    delete anm;
}

/*
================
ccBoss08Eye::Main
================
*/
void ccBoss08Eye::Main()
{
    targetChar = master->targetChar;
    ccBoss::Main();
}

/*
================
ccBoss08Eye::Move
================
*/
void ccBoss08Eye::Move()
{
    float spd;

    if ( !CheckActNum() )
    {
        CalcMasterCoord();
    }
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
ccBoss08Eye::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 004b6b40 PreDrawAnm__11ccBoss08EyeFv OPEN: 6 of 78 words, register/schedule: retail compares f12 against zero as c.eq.s f12,f0 and keeps the blend-3.33 result in f0 with zero in f1; compiled swaps both
void ccBoss08Eye::PreDrawAnm()
{
    if ( m_colorBlend != 0.0f )
    {
        ccDrawEnv::active->SetFogBlend( m_colorBlend, 0xffffff );
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotXYZ( pos, dirc );
        m_colorBlend -= 3.3333333f;
        if ( m_colorBlend < 0.0f )
        {
            m_colorBlend = 0.0f;
        }
    }
    else
    {
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotXYZ( pos, dirc );
    }
}
#endif

/*
================
ccBoss08Eye::Think
================
*/
void ccBoss08Eye::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 3:
        OnThinkLaser();
        break;
    case 5:
        OnThinkTeraLaser();
        break;
    default:
        ChangeAction( 0, 1, 4 );
        break;
    }
}

/*
================
ccBoss08Eye::OnThinkNeutral
================
*/
void ccBoss08Eye::OnThinkNeutral()
{
    float tposP[4];
    float mat[4][4];
    float offset[4];

    sceVu0CopyVector( tposP, master->posP );
    ccVu0ClearVector( dirc );
    dirc[0] = atan2f( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
    dirc[2] = ccGetDirc( posP, tposP );
    sceVu0CopyVector( offset, m_posB );
    sceVu0UnitMatrix( mat );
    sceVu0TransMatrix( mat, mat, offset );
    sceVu0RotMatrixX( mat, mat, m_rotDirc[0] );
    sceVu0RotMatrixY( mat, mat, m_rotDirc[1] );
    sceVu0RotMatrixZ( mat, mat, m_rotDirc[2] );
    ccVu0ClearVector( offset );
    sceVu0ApplyMatrix( m_posB, mat, offset );
}

/*
================
ccBoss08Eye::OnThinkTeraLaser
================
*/
void ccBoss08Eye::OnThinkTeraLaser()
{
    float tposP[4];

    ccTransPosW2P( tposP, targetPos );
    ccVu0ClearVector( dirc );
    dirc[0] = atan2f( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
    dirc[2] = ccGetDirc( posP, tposP );
}

/*
================
ccBoss08Eye::OnThinkLaser
================
*/
void ccBoss08Eye::OnThinkLaser()
{
    float tposP[4];

    sceVu0CopyVector( tposP, master->posP );
    ccVu0ClearVector( dirc );
    dirc[0] = atan2f( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
    dirc[2] = ccGetDirc( posP, tposP );
    ccVu0ClearVector( m_moveVectorB );
    m_moveSpdB = 0.0f;
}

/*
================
ccBoss08Eye::Order
================
*/
void ccBoss08Eye::Order( int cmd )
{
    if ( cmd != 23 )
    {
        ChangeAction( cmd, 3, 0 );
    }
    else
    {
        m_colorBlend = 100.0f;
    }
}

/*
================
ccBoss08Eye::CalcMasterCoord
================
*/
void ccBoss08Eye::CalcMasterCoord()
{
    float spd;
    ccBoss08_c *parent;
    float mposP[4];

    parent = (ccBoss08_c *)master;
    spd = m_moveSpdB;
    if ( spd != 0.0f )
    {
        m_posB[0] += spd * sinf( m_moveDircB );
        m_posB[1] -= spd * cosf( m_moveDircB );
    }
    sceVu0AddVector( m_posB, m_posB, m_moveVectorB );
    sceVu0ApplyMatrix( mposP, parent->anm->lwMatrix, parent->dmyEye->pos );
    ccTransPosW2P( mposP, mposP );
    sceVu0AddVector( posP, mposP, m_posB );
    ccTransPosP2W( pos, posP );
}

/*
================
ccBoss08KillerEye::ccBoss08KillerEye
================
*/
ccBoss08KillerEye::ccBoss08KillerEye()
{
    SetBaseParam( ccGetBossParam( 9 ), &param );
    actAnmTbl = boss08KillerEyeAnmTbl;
    OnExit();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] -= 500.0f;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x81" );
    anm = new ccAnm;
    anm->SetAnm( ccsc, actAnmTbl[0], 0 );
    InitAfterImage( anm, 64 );
    SetBlendTypeAfterImage( 1 );
    ENTRYAFTERIMAGE_T &t = m_eai;
    t.color = -1;
    m_pauseFlag = 0;
}

/*
================
ccBoss08KillerEye::~ccBoss08KillerEye
================
*/
ccBoss08KillerEye::~ccBoss08KillerEye()
{
    if ( anm )
    {
        delete anm;
    }
    anm = 0;
}

/*
================
ccBoss08KillerEye::Main
================
*/
void ccBoss08KillerEye::Main()
{
    ccBoss::Main();
}

/*
================
ccBoss08KillerEye::Affect
================
*/
void ccBoss08KillerEye::Affect()
{
    short hp;
    ccBossParamData *p;
    short mhp;
    short p0;

    hp = HP;
    mhp = maxHP;
    p0 = affectParam[0];
    if ( affectType == 21 || ( actForbid != 2 && !lockPlayer ) )
    {
        p = ccGetBossParam( base->id );
        switch ( affectType )
        {
        case 1:
        case 3:
            if ( !checkPartyAnnihilation() && !compulsionGameOver )
            {
                _DispDamage( p0 );
                if ( p0 >= 0 )
                {
                    _DispHitMark( affectPerson );
                    if ( cheatHP )
                    {
                        hp -= (short)( p0 / 10 );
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
                    HP = hp;
                    switch ( p->Exdefense )
                    {
                    case 1:
                        if ( ccSkillCheckType( affectParam[1] ) == 0 )
                        {
                            effResistantShield( this, 0, -1 );
                        }
                        break;
                    case 2:
                        if ( ccSkillCheckType( affectParam[1] ) == 1 )
                        {
                            effResistantShield( this, 0, -1 );
                        }
                        break;
                    }
                }
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}

/*
================
ccBoss08KillerEye::Generate
================
*/
void ccBoss08KillerEye::Generate()
{
    ccBoss08_c *parent;

    targetChar = ccPartyManager.memberChar[slaveID % 3];
    if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
    {
        targetChar = SelectTarget( 0, 999999.0f );
    }
    parent = (ccBoss08_c *)master;
    sceVu0ApplyMatrix( pos, parent->anm->lwMatrix, parent->dmyEye->pos );
    sceVu0CopyVector( dirc, parent->dirc );
    SetBaseParam( ccGetBossParam( 45 + slaveID % 3 ), &param );
    OnDraw();
    OffExit();
    OffBodyHit();
    transparency = 0.0f;
    setTransparency = 0.0f;
    ChangeAction( 3, 3, 4 );
}

/*
================
ccBoss08KillerEye::Think
================
*/
void ccBoss08KillerEye::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 4:
        OnThinkBodyPress();
        break;
    case 3:
        OnThinkGenerate();
        break;
    case 14:
        OnThinkDead();
        break;
    default:
        OnThinkNeutral();
        break;
    }
}

/*
================
ccBoss08KillerEye::Attack
================
*/
void ccBoss08KillerEye::Attack()
{
    switch ( base->id )
    {
    case 45:
        ExecPattern( 14, 0, 0, 0 );
        break;
    case 47:
        ExecPattern( 16, 0, 0, 0 );
        break;
    case 46:
        ExecPattern( 15, 0, 0, 0 );
        break;
    }
}

/*
================
ccBoss08KillerEye::ChangeNextPattern
================
*/
void ccBoss08KillerEye::ChangeNextPattern()
{
    if ( ( (ccBoss08_c *)master )->m_pauseSlaveFlag )
    {
        m_pauseFlag = 1;
        ExecPattern( 2, -1, 0, 0 );
    }
    else
    {
        m_pauseFlag = 0;
        ccBoss::ChangeNextPattern();
    }
}

/*
================
ccBoss08KillerEye::ExecPatternIndex
================
*/
int ccBoss08KillerEye::ExecPatternIndex( int *_patTbl, int _index )
{
    // the debug info records an and nothing reads it
    short an = 0;
    int pattern;
    int af;
    int index;

    index = _index;
    pattern = _patTbl[index++];
    af = 1;
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( pattern == -1 )
    {
        pattern = _patTbl[0];
        index = af;
    }
    patNum = pattern;
    switch ( pattern )
    {
    case 14:
    {
        int tbl[13] = { 196, 228, 260, 276, 200, 212, 232, 244, 264, 216, 236, 248, 268 };
        int num = 13;

        ccItemSkillRequest( this, targetChar, tbl[abs( ccRand() % num )], 0 );
        break;
    }
    case 16:
        ccItemSkillRequest( this, master, 154, 0 );
        break;
    case 15:
    {
        int tbl[3] = { 157, 160, 161 };
        int num = 3;

        ccItemSkillCompel( this, targetChar, tbl[abs( ccRand() % num )], 0 );
        break;
    }
    case 17:
        ChangeAction( 4, 3, 4 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( _patTbl, _index );
        break;
    }
    return index;
}

/*
================
ccBoss08KillerEye::OnThinkNeutral
================
*/
void ccBoss08KillerEye::OnThinkNeutral()
{
    ccBoss08_c *parent;
    float dmax;
    float dmin;
    float rot[4];

    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], targetDirc, 256 );
    if ( !stop && condition.hold == 0 )
    {
        if ( targetDist >= 100.0f )
        {
            moveSpd = 15.0f;
            moveDirc = targetDirc;
        }
        else
        {
            cameraGetRot( rot, camID );
            moveSpd = 3.0f;
            dmin = rot[2] - PI / 2;
            dmax = PI / 2 + rot[2];
            if ( dmin < -PI )
            {
                dmin += 2 * PI;
            }
            if ( dmax > PI )
            {
                dmax -= 2 * PI;
            }
            if ( moveDirc > dmax )
            {
                ccSetDirc( &moveDirc, dmax, 256 );
            }
            else if ( moveDirc < dmin )
            {
                ccSetDirc( &moveDirc, dmin, 256 );
            }
        }
    }
    parent = (ccBoss08_c *)master;
    if ( !parent->m_pauseSlaveFlag )
    {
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
}

// invented name: throws the eye along r at speed v and gives it a spin from
// the random number
inline void ccBoss08KillerEye::_SetShotMove( float *r, float v, int rnd )
{
    float d[4];
    float mat[4][4];

    ccVu0ClearVector( d );
    d[0] = 1.0f;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixX( mat, mat, r[0] );
    sceVu0RotMatrixY( mat, mat, -r[1] );
    sceVu0RotMatrixZ( mat, mat, r[2] );
    sceVu0ApplyMatrix( d, mat, d );
    sceVu0ScaleVector( moveVector, d, v );
    m_rotSpeed[0] = ( rnd >> 4 ) & 0xf000;
    m_rotSpeed[2] = ( rnd >> 8 ) & 0xf000;
}

/*
================
ccBoss08KillerEye::OnThinkGenerate
================
*/
#ifdef NON_MATCHING // 004b7f40 OnThinkGenerate__17ccBoss08KillerEyeFv OPEN: 9 of 506 words, register/schedule: retail keeps the faded transparency t in f21 and the direction copy in f20 (compiled swaps them) and adds the ACC in the other operand order (suba.s $f1,$f0); uninit finds no set; the table local is not in retail (an inlined helper may return it)
void ccBoss08KillerEye::OnThinkGenerate()
{
    float r[4];
    float t;
    int count;
    int *tbl;

    count = actCount++;
    switch ( actProccess )
    {
    case 0:
        ccVu0ClearVector( moveVector );
        if ( count < 91 )
        {
            t = transparency;
            t += 0.011111111f;
            if ( t >= 1.0f )
            {
                t = 1.0f;
            }
            ccVu0ClearVector( moveVector );
            ccCalcOffsetPos( moveVector, moveVector, dirc[2], 2.2222223f,
                             0.0f );
            transparency = t;
            setTransparency = t;
        }
        else if ( count == 120 )
        {
            float odds;
            float d;
            float oddsTbl[3] = { -1.0f, 0.0f, 1.0f };

            odds = oddsTbl[slaveID % 3];
            d = PI / 2 + dirc[2] + PI / 4 * odds;
            if ( d > PI )
            {
                d -= 2 * PI;
            }
            else if ( d < -PI )
            {
                d += 2 * PI;
            }
            ccVu0ClearVector( r );
            r[2] = d;
            count = rand() >> 3;
            _SetShotMove( r, 30.0f, count );
            actProccess++;
            actCount = 0;
        }
        break;
    case 1:
        if ( moveVector[2] < -7.0f && pos[2] <= 50.0f )
        {
            pos[2] = 50.0f;
            m_rotSpeed[0] = 0.8f * m_rotSpeed[0];
            m_rotSpeed[2] = 0.8f * m_rotSpeed[2];
            if ( abs( m_rotSpeed[0] ) < 16 )
            {
                m_rotSpeed[0] = 0;
            }
            if ( abs( m_rotSpeed[2] ) < 16 )
            {
                m_rotSpeed[2] = 0;
            }
            moveVector[0] *= 0.8f;
            moveVector[1] *= 0.8f;
            moveVector[2] *= -0.5f;
            if ( fabs( moveVector[0] ) < 4.0 )
            {
                moveVector[0] = 0;
            }
            if ( fabs( moveVector[1] ) < 4.0 )
            {
                moveVector[1] = 0;
            }
            if ( fabs( moveVector[2] ) < 16.0 )
            {
                ccVu0ClearVector( moveVector );
                actCount = 0;
                actProccess++;
                break;
            }
        }
        moveVector[2] -= 4.0f;
        dirc[0] = DEG2RAD( (short)( RAD2DEG( dirc[0] ) + m_rotSpeed[0] ) );
        dirc[2] = DEG2RAD( (short)( RAD2DEG( dirc[2] ) + m_rotSpeed[2] ) );
        break;
    case 2:
        if ( count >= 60 )
        {
            ccSetDirc( &dirc[2], targetDirc, 256 );
            ccSetDirc( &dirc[0], atan2f( posP[2] - targetPosP[2],
                                         ccGetDist( posP, targetPosP ) ),
                       256 );
            ccSetDist( &pos[2], 200.0f, 0.05f );
            if ( count >= 90 )
            {
                switch ( slaveID % 3 )
                {
                case 0:
                    tbl = boss08KillerEyeActTbl;
                    break;
                case 1:
                    tbl = boss08DownnerEyeActTbl;
                    break;
                case 2:
                    tbl = boss08RipsEyeActTbl;
                    break;
                }
                SetPatternTbl( tbl );
                patIndex = ExecPatternIndex( tbl, 0 );
                OnDraw();
                OffExit();
                OnBodyHit();
                ccEntryCmnd( this );
                HP = maxHP;
            }
        }
        break;
    }
}
#endif

/*
================
ccBoss08KillerEye::OnThinkBodyPress
================
*/
void ccBoss08KillerEye::OnThinkBodyPress()
{
    switch ( actProccess )
    {
    case 0:
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !targetChar )
            {
                ChangeNextPattern();
                break;
            }
            CalcTargetInfo();
        }
        sceVu0CopyVector( actPos, pos );
        EraseCmndTarget();
        ccSeOn( 64 );
        actProccess++;
        break;
    case 1:
    {
        float mat[4][4];
        float tposP[4];
        int count;

        targetChar->EntryAffect( this, 5, 0, 0, 0 );
        ccTransPosW2P( tposP, targetPos );
        ccVu0ClearVector( moveVector );
        moveVector[0] = 50.0f;
        dirc[1] = atan2f( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
        dirc[2] = ccGetDirc( posP, tposP );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, dirc[1] );
        sceVu0RotMatrixZ( mat, mat, dirc[2] );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0ApplyMatrix( moveVector, mat, moveVector );
        count = actCount++;
        if ( count & 1 )
        {
            EntryAfterImage( &m_eai );
        }
        if ( pos[2] <= targetPos[2] )
        {
            sceVu0CopyVector( pos, targetPos );
            sceVu0CopyVector( posP, tposP );
            ccBossSkillDamage( this, targetChar, 60 );
            ccSeOn( 63 );
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 2:
    {
        float mat[4][4];
        float tposP[4];
        int count;

        targetChar->EntryAffect( this, 5, 0, 0, 0 );
        ccTransPosW2P( tposP, actPos );
        dirc[1] = atan2f( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
        dirc[2] = ccGetDirc( posP, tposP );
        ccVu0ClearVector( moveVector );
        moveVector[0] = 50.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, dirc[1] );
        sceVu0RotMatrixZ( mat, mat, dirc[2] );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0ApplyMatrix( moveVector, mat, moveVector );
        count = actCount++;
        ccTransPosW2P( tposP, actPos );
        if ( count & 1 )
        {
            EntryAfterImage( &m_eai );
        }
        if ( ccGetDist3D( posP, tposP ) <= 60.0f )
        {
            sceVu0CopyVector( pos, actPos );
            sceVu0CopyVector( posP, tposP );
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
    }
}

/*
================
ccBoss08KillerEye::OnThinkDead
================
*/
void ccBoss08KillerEye::OnThinkDead()
{
    float t;

    switch ( actProccess )
    {
    case 0:
        ccVu0ClearVector( moveVector );
        moveSpd = 0;
        m_bossEff = ccBossEffRootDrainCreate( pos );
        ccDeleteCmnd( this );
        actProccess++;
        break;
    case 1:
        t = transparency;
        t -= 0.016666668f;
        if ( t <= 0.0f )
        {
            t = 0.0f;
        }
        transparency = t;
        setTransparency = t;
        if ( !ccBossEffRunning( m_bossEff ) )
        {
            OnExit();
        }
        break;
    }
}


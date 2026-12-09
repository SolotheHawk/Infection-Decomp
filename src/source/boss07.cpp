// boss07.cpp -- ccBoss07: the seventh phase boss

#include "source/boss07.h"
#include "source/areab0.h"
#include "source/boss02.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/gamectrl.h"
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
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>

// invented name: whether the effect manager still runs eff (retail loads the
// argument before the manager)
static inline unsigned char ccBossEffRunning( ccIBossEff *eff )
{
    return _g_bossEffManager->IsEnabledEffect( eff );
}

// invented name: one spike of the rain reaching ch (retail inlines it into
// _SpikeShotCB with cmn_thisPtr held in a register)
inline void ccBoss07::_SpikeShotHit( ccChar *ch, float *pos, int index )
{
    if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
    {
        ccBossSkillDamage( this, ch, 24 );
        if ( ( index & 7 ) == 0 )
        {
            ccSeOn3D( 171, pos );
            ccBossEffEruptionCreate( pos, 102, 100.0f, 10.0f );
        }
    }
}

// invented name: asks the menu to run an in-battle event stream (retail loads
// ccMenu once for the five stores)
static inline void ccRequestBossStream( ccMenuCtrl *menu, int num, int flag )
{
    menu->streamNum = num;
    menu->streamFlag = flag;
    menu->openReqNum = 0x104a;
    menu->mode = 0;
    menu->firstTime = 1;
}

// invented name: places the camera 1500 behind the target along dirc, 50 up
// (retail expands it in OnThinkSkill and OnThinkMagic)
// invented name: sets the protect points
static inline void ccSetBossPP( ccBossParam *param, int pp )
{
    param->PP = pp;
}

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
inline void ccBoss07::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

inline void ccBoss07::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
}

static inline void CalcSkillCameraPos( float *p, float *tpos, float tdirc )
{
    float offset[4];
    float mat[4][4];
    float tposP[4];

    ccVu0ClearVector( offset );
    offset[0] = 1500.0f;
    offset[2] = 50.0f;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixZ( mat, mat, tdirc );
    sceVu0ApplyMatrix( offset, mat, offset );
    ccTransPosW2P( tposP, tpos );
    sceVu0AddVector( p, tposP, offset );
    ccTransPosP2W( p, p );
}

ccBoss07 *ccBoss07::cmn_thisPtr;

static char *boss0xAnmTbl[28] =
{
    "ANM_ex71nut0", 0, 0, 0,
    "ANM_ex71atc0", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex7xnut0", "ANM_ex7xatc0", "ANM_ex7xdea0", 0,
    0, 0, 0, 0,
    0, "ANM_ex71in0", 0, 0,
    0, 0, 0, 0,
};

// the pattern tables: see ccBoss07::ExecPatternIndex for the codes
static int boss07NormalActTbl[32] =
{
    2, 90, 4, 1, 2, 150, 10, -1,
    3, 17, 2, 90, 14, 2, 60, 4,
    1, 3, 19, 2, 120, 10, -1, 2,
    150, 4, 2, 60, 1, 3, 21, -1,
};

static int boss07SuperActTbl[35] =
{
    2, 90, 20, 4, 1, 2, 90, 10,
    -1, 2, 150, 2, 60, 3, 19, 17,
    2, 90, 14, 2, 60, 4, 1, 3,
    15, 10, -1, 4, 2, 60, 1, 2,
    150, 21, -1,
};

static int boss07EpitaphActTbl[22] =
{
    2, 120, 4, 2, 60, 1, 3, 2,
    90, 19, 3, 2, 120, 10, -1, 3,
    11, 151, 2, 120, 21, -1,
};

/*
================
ccThBoss07Delete
================
*/
#ifdef NON_MATCHING // 004a2aa0 ccThBoss07Delete__FPv
static void ccThBoss07Delete( void *bs )
{
    delete (ccBoss07 *)bs;
}
#endif

/*
================
ccThBoss07
================
*/
#ifdef NON_MATCHING // 004a2ae0 ccThBoss07__FP6ccTscb
void ccThBoss07( ccTscb *tscb )
{
    ccBoss07 *bs;

    tscb->name = "BOSS07";
    bs = new ccBoss07;
    tscb->func = ccThBoss07Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do
    {
        tscb->Breath( 1 );
        font->SetType( 0 );
        bs->Main();
    } while ( !bs->CheckExit() );
    tscb->param[0] = 1;
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}
#endif

/*
================
ccBoss07::ccBoss07
================
*/
#ifdef NON_MATCHING // 004a2bc0 __ct__8ccBoss07Fv
ccBoss07::ccBoss07()
{
    SetBaseParam( ccGetBossParam( 6 ), &param );
    actAnmTbl = boss0xAnmTbl;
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
    ccsc = ccStream::GetCCSAdrs( "x71" );
    anm = new ccAnm;
    ChangeAction( 0, 0, 4 );
    anmw = new ccAnm;
    ccEntryCmnd( this );
    m_stageEff = -1;
    m_modeID = 0;
    m_modeCount = 0;
    m_effAura = 0;
    m_revengeTime = 0;
    m_revengeChar = 0;
    m_afterRevengeOff = 0;
    m_effDead = 0;
    m_reserveRevenge = 0;
    m_reserveChangeMode = -1;
    m_bPlayTearStream = 0;
    m_blendRate = 0;
    m_blendColor = 0x404080;
    cmn_thisPtr = this;
    InitAfterImage( anm, 30 );
    InitStageEffect();
    InitCenterPos();
    InitBossEffect( 32 );
    InitBossCamera( 200.0f, 1000.0f );
    ccStartBossBlur( bossBlur );
    ccSetBossBlurFunc( bossBlur, ccBoss03BlurParamCB );
    SetPatternMode( 0 );
    SetDefMode( 0 );
}
#endif

/*
================
ccBoss07::~ccBoss07
================
*/
#ifdef NON_MATCHING // 004a2f80 __dt__8ccBoss07Fv
ccBoss07::~ccBoss07()
{
    delete anmw;
    delete anm;
}
#endif

/*
================
ccBoss07::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 004a3030 ExecPatternIndex__8ccBoss07FPii
int ccBoss07::ExecPatternIndex( int *_patTbl, int _index )
{
    int i;
    int chNum;
    ccChar *chTbl[3];
    ccChar *ch;
    int n;
    int id;
    int pattern;
    int index;

    index = _index;
    pattern = _patTbl[index++];
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( pattern == -1 )
    {
        index = 1;
        pattern = _patTbl[0];
    }
    patNum = pattern;
    if ( pattern == 19 )
    {
        ChangeAction( 23, 3, 4 );
    }
    else if ( pattern == 10 || pattern == 11 || pattern == 9 )
    {
        if ( pattern == 9 || pattern == 10 )
        {
            n = patTbl[index++];
            if ( n < 0 )
            {
                abs( ccRand() );
                chNum = 0;
                for ( i = 0; i < 3; i++ )
                {
                    ch = ccPartyManager.memberChar[i];
                    if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
                    {
                        chTbl[chNum++] = ch;
                    }
                }
                if ( chNum == 0 )
                {
                    ExecPattern( 2, -1, 0, 0 );
                    return index;
                }
                targetChar = chTbl[abs( ccRand() ) % chNum];
            }
            else
            {
                targetChar = SelectTarget( n, 999999.0f );
            }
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
        if ( pattern == 10 )
        {
            int s[3] = { 157, 158, 160 };

            abs( ccRand() % 3 );
            ChangeAction( 22, 3, 4 );
        }
        else
        {
            id = patTbl[index++];
            ccItemSkillRequest( this, pattern == 9 ? targetChar : this, id, 1 );
            ExecPattern( 2, -2, 0, 0 );
        }
    }
    else if ( pattern == 1 )
    {
        if ( !CheckEpitaph() )
        {
            ChangeAction( 4, 3, 4 );
        }
        else
        {
            ChangeAction( 13, 3, 4 );
        }
    }
    else if ( pattern == 2 )
    {
        id = patTbl[index++];
        if ( id == -1 && checkPartyAnnihilation() == 0 )
        {
            id = 30;
        }
        m_stopTime = id;
        m_stopCounter = 0;
        if ( CheckEpitaph() )
        {
            ChangeAction( 12, 3, 4 );
        }
        else
        {
            ChangeAction( 0, 1, 4 );
        }
    }
    else if ( pattern == 15 )
    {
        ChangeAction( 5, 3, 4 );
    }
    else if ( pattern == 14 )
    {
        ChangeAction( 3, 3, 4 );
    }
    else if ( pattern == 20 )
    {
        ChangeAction( 25, 3, 4 );
    }
    else if ( pattern == 17 )
    {
        ChangeAction( 21, 3, 4 );
    }
    else if ( pattern == 21 )
    {
        ChangeAction( 6, 3, 4 );
    }
    else
    {
        index = ccBoss::ExecPatternIndex( _patTbl, _index );
    }
    return index;
}
#endif

/*
================
ccBoss07::SetPatternMode
================
*/
#ifdef NON_MATCHING // 004a36f0 SetPatternMode__8ccBoss07Fi
void ccBoss07::SetPatternMode( int m )
{
    int *tbl[3] = { boss07NormalActTbl, boss07SuperActTbl, boss07EpitaphActTbl };

    m_patternMode = m;
    SetPatternTbl( tbl[m] );
    patIndex = ExecPatternIndex( tbl[m], 0 );
}
#endif

/*
================
ccBoss07::OnMagicCamera
================
*/
#ifdef NON_MATCHING // 004a37a0 OnMagicCamera__8ccBoss07FPfPfPfi
void ccBoss07::OnMagicCamera( float *vp, float *d, float *offset, int id )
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
#endif

/*
================
ccBoss07::SetDefMode
================
*/
#ifdef NON_MATCHING // 004a3920 SetDefMode__8ccBoss07Fi
void ccBoss07::SetDefMode( int d )
{
    ccBossParamData *b;

    m_defMode = d;
    if ( d == 0 )
    {
        b = ccGetBossParam( 42 );
        base = &b->base;
        param.real = b->elm;
    }
    else if ( d == 1 )
    {
        b = ccGetBossParam( 43 );
        base = &b->base;
        param.real = b->elm;
    }
    else if ( d == 2 )
    {
        SetBaseParam( ccGetBossParam( 6 ), &param );
    }
}
#endif

/*
================
ccBoss07::Main
================
*/
#ifdef NON_MATCHING // 004a3aa0 Main__8ccBoss07Fv
void ccBoss07::Main()
{
    ccBoss::Main();
    condition.hold = 0;
    if ( lockPlayer && !CheckEpitaph() )
    {
        if ( ( (ccBossParam *)personality )->PPcount > 0 )
        {
            ( (ccBossParam *)personality )->PPcount++;
        }
    }
}
#endif

/*
================
ccBoss07::Affect
================
*/
#ifdef NON_MATCHING // 004a3b20 Affect__8ccBoss07Fv
void ccBoss07::Affect()
{
    short affectType;
    short mhp;
    short hp;
    short p0;

    if ( lockPlayer )
    {
        return;
    }
    if ( this->affectType != 21 )
    {
        if ( actForbid == 2 || lockPlayer )
        {
            return;
        }
    }
    switch ( this->affectType )
    {
    case 13:
        this->affectType = 0;
        break;
    case 21:
        OnThinkDrain();
        ccSetBossPP( (ccBossParam *)personality, -1 );
        ( (ccBossParam *)personality )->PPcount = 0;
        break;
    default:
        ccBoss::Affect();
        break;
    }
    affectType = this->affectType;
    if ( !CheckEpitaph() )
    {
        switch ( affectType )
        {
        case 1:
        case 3:
            if ( m_patternMode == 0 )
            {
                hp = GetPP();
                mhp = GetMaxPP();
                if ( hp >= mhp >> 1 )
                {
                    SetPatternMode( 1 );
                }
            }
            if ( !CheckEpitaph() )
            {
                switch ( m_defMode )
                {
                case 0:
                    p0 = affectParam[1];
                    if ( ccSkillCheckType( p0 ) == 0 )
                    {
                        effResistantShield( this, 0, -1 );
                    }
                    break;
                case 1:
                    p0 = affectParam[1];
                    if ( ccSkillCheckType( p0 ) == 1 )
                    {
                        effResistantShield( this, 1, -1 );
                    }
                    break;
                }
            }
            break;
        }
    }
}
#endif

/*
================
ccBoss07::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 004a3dd0 PreDrawAnm__8ccBoss07Fv
void ccBoss07::PreDrawAnm()
{
    if ( actNum != 21 || actProccess != 2 )
    {
        ccBoss::PreDrawAnm();
    }
    if ( actNum == 21 && m_blendRate > 0.0f )
    {
        ccDrawEnv::active->SetFogBlend( m_blendRate, m_blendColor );
    }
}
#endif

/*
================
ccBoss07::Think
================
*/
#ifdef NON_MATCHING // 004a3e70 Think__8ccBoss07Fv
void ccBoss07::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
    case 2:
        ChangeAction( 0, 1, 0 );
        break;
    case 3:
        OnThinkSpikeShot();
        break;
    case 4:
        OnThinkWave();
        break;
    case 5:
        OnThinkSacrifice();
        break;
    case 26:
        OnThinkPoison();
        break;
    case 11:
        OnThinkDrain();
        break;
    case 12:
        OnThinkEpitaph();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    case 14:
        OnThinkDead();
        break;
    case 20:
        OnThinkWander();
        break;
    case 17:
        OnThinkReturn();
        break;
    case 7:
        OnThinkDashCenter();
        break;
    case 18:
        OnThinkChase();
        break;
    case 21:
        OnThinkTransfer();
        break;
    case 22:
        OnThinkSkill();
        break;
    case 6:
        OnThinkPhantom();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 23:
        OnThinkMagic();
        break;
    case 25:
        OnThinkDataDrainAtk();
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkNeutral
================
*/
#ifdef NON_MATCHING // 004a4040 OnThinkNeutral__8ccBoss07Fv
void ccBoss07::OnThinkNeutral()
{
    ccSetDirc( &dirc[2], targetDirc, 256 );
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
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
#endif

/*
================
ccBoss07::OnThinkDrain
================
*/
#ifdef NON_MATCHING // 004a4190 OnThinkDrain__8ccBoss07Fv
void ccBoss07::OnThinkDrain()
{
    cheatHP = 0;
    ChangeAction( 12, 3, 4 );
    SetDefMode( 2 );
    HP = 7000;
    maxHP = 7000;
    SetPatternMode( 2 );
    moveSpd = 0;
    if ( m_effAura )
    {
        m_effAura->m_bEnabled = 0;
    }
    m_effAura = 0;
}
#endif

/*
================
ccBoss07::OnThinkDead
================
*/
#ifdef NON_MATCHING // 004a42d0 OnThinkDead__8ccBoss07Fv
void ccBoss07::OnThinkDead()
{
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    switch ( actProccess )
    {
    case 0:
        ccDeleteCmnd( this );
        m_effDead = BeginDeadEffect( 2000.0f, 2000.0f );
        actProccess++;
        break;
    case 1:
        if ( !ccBossEffRunning( m_effDead ) )
        {
            OnExit();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkSacrifice
================
*/
#ifdef NON_MATCHING // 004a43a0 OnThinkSacrifice__8ccBoss07Fv
void ccBoss07::OnThinkSacrifice()
{
    int pn;
    float tp[4];
    float offset[4];

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 2, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            LockPlayer( 1 );
            EraseCmndTarget();
            ccVu0ClearVector( offset );
            sceVu0CopyVector( tp, targetChar->pos );
            offset[0] = 1000.0f;
            offset[2] = 200.0f;
            tp[2] = 50.0f;
            dirc[2] = targetDirc;
            OnMagicCamera( tp, dirc, offset, 2 );
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 30, 15, 30000 );
            actProccess++;
        }
        break;
    case 1:
        if ( actCount++ == 30 )
        {
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 97, 1 << pn );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            EndStageEffect( m_stageEff, 0x64000000, 30 );
            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                targetChar->EntryAffect( this, 1, 9999, 0, 0 );
            }
            actProccess++;
        }
        break;
    case 3:
        if ( actCount++ == 60 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
            UnlockPlayer();
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkWave
================
*/
#ifdef NON_MATCHING // 004a46e0 OnThinkWave__8ccBoss07Fv
void ccBoss07::OnThinkWave()
{
    float v[4];
    unsigned int frameNow;

    switch ( actProccess )
    {
    case 0:
        anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
        anmw->frameSpd = 512;
        actProccess++;
        break;
    case 1:
        frameNow = anm->frameNow;
        if ( frameNow >= 40 )
        {
            if ( frameNow == 40 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
            }
            if ( actCount++ == 15 )
            {
                ccBossSkillDamage( this, pos, 23 );
            }
            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if ( bossCam )
            {
                bossCam->QuakeCam( v );
            }
            anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            worldman->SetActiveLayer( 3 );
            anmw->Draw();
            worldman->SetActiveLayer( 0 );
            if ( anmw && anmStatus )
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
ccBoss07::OnThinkSkill
================
*/
#ifdef NON_MATCHING // 004a48d0 OnThinkSkill__8ccBoss07Fv
void ccBoss07::OnThinkSkill()
{
    float vp[4];
    float cp[4];
    int cnt;

    cnt = actCount++;
    ccSetDirc( &dirc[2], targetDirc, 256 );
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
            sceVu0CopyVector( vp, targetPos );
            vp[2] = 200.0f;
            CalcSkillCameraPos( cp, targetPos, targetDirc );
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            bossCam->SetFreeCamPosView( cp, vp );
            EraseCmndTarget();
            LockPlayer( 1 );
            m_effStart = 0;
            actCount = 0;
            actProccess++;
        }
        break;
    case 1:
        if ( cnt == 60 )
        {
            int s[3] = { 157, 158, 160 };

            m_skillID = s[abs( ccRand() % 3 )];
            m_effStart = effSkillStart( this, m_skillID, 0, 0 );
        }
        if ( m_effStart && m_effStart->endFlag )
        {
            m_effStart = 0;
            EntryCmndTarget();
            ccItemSkillCompel( this, targetChar, m_skillID, 0 );
            EraseCmndTarget();
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( cnt == 50 )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 3:
        if ( cnt == 15 )
        {
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            UnlockPlayer();
            EntryCmndTarget();
            changeCamera( 2 );
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkDashCenter
================
*/
#ifdef NON_MATCHING // 004a4d10 OnThinkDashCenter__8ccBoss07Fv
void ccBoss07::OnThinkDashCenter()
{
    float tpP[4];

    SpdUp( 50.0f, 50.0f );
    switch ( actProccess )
    {
    case 0:
        EraseCmndTarget();
        actProccess++;
        ccSeOn3D( 229, pos );
        break;
    case 1:
        if ( ( actCount & 3 ) == 3 )
        {
            EntryAfterImage( 0 );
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
            actCount++;
        }
        break;
    case 2:
        EntryCmndTarget();
        ChangeNextPattern();
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkMagic
================
*/
#ifdef NON_MATCHING // 004a4ed0 OnThinkMagic__8ccBoss07Fv
void ccBoss07::OnThinkMagic()
{
    int cnt;
    int wt;
    float vp[4];
    float cp[4];
    float v[4];

    cnt = actCount++;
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
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 3000 );
            LockPlayer( 1 );
            EraseCmndTarget();
            sceVu0CopyVector( vp, targetPos );
            vp[2] = 200.0f;
            CalcSkillCameraPos( cp, targetPos, targetDirc );
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            bossCam->SetFreeCamPosView( cp, vp );
            actProccess++;
        }
        break;
    case 1:
        if ( cnt == 75 )
        {
            int tbl[2] = { 276, 284 };

            m_skillID = tbl[1];
            ccItemSkillRequest( this, targetChar, m_skillID, 1 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        switch ( m_skillID )
        {
        case 276:
        case 268:
            wt = 120;
            break;
        default:
            wt = 240;
            break;
        }
        if ( bossCam && cnt >= 100 && cnt <= 160 )
        {
            v[0] = 35.0f;
            v[1] = 35.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam( v );
            if ( ( cnt - 100 ) % 20 == 0 )
            {
                ccMenu->menuNoiz->SetNoizBs( 20 );
            }
        }
        if ( cnt == wt )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 3:
        if ( cnt == 15 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            EntryCmndTarget();
            UnlockPlayer();
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkPhantom
================
*/
#ifdef NON_MATCHING // 004a5310 OnThinkPhantom__8ccBoss07Fv
void ccBoss07::OnThinkPhantom()
{
    int id;
    ccChar *ch;
    float tPos[4];

    switch ( actProccess )
    {
    case 0:
        ch = plw.pw;
        if ( !ccCheckTarget( ch ) || ch->condition.dead != 0 )
        {
            ch = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( ch ) || ch->condition.dead != 0 )
            {
                ExecPattern( 2, -1, 0, 0 );
                return;
            }
        }
        sceVu0CopyVector( tPos, ch->pos );
        LockPlayer( 1 );
        EraseCmndTarget();
        id = ccBossEffPhantomCreate( tPos, centerDirc );
        m_effPhantom = ccGetBossEffAdrs( id );
        actProccess++;
        break;
    case 1:
        if ( m_effPhantom && !m_effPhantom->m_bEnabled )
        {
            ccBossSkillDamage( this, pos, 25 );
            UnlockPlayer();
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkDataDrainAtk
================
*/
#ifdef NON_MATCHING // 004a54e0 OnThinkDataDrainAtk__8ccBoss07Fv
void ccBoss07::OnThinkDataDrainAtk()
{
    int pn;

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 3, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            LockPlayer( 0 );
            EraseCmndTarget();
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 98, 1 << pn );
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            UnlockPlayer();
            EntryCmndTarget();
            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
            }
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkSpikeShot
================
*/
#ifdef NON_MATCHING // 004a56d0 OnThinkSpikeShot__8ccBoss07Fv
void ccBoss07::OnThinkSpikeShot()
{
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
            m_effSpike = ccGetBossEffAdrs( ccBossEffSpikeRainCreate( targetChar, this, _SpikeShotCB ) );
            actProccess++;
        }
        break;
    case 1:
        if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
        {
            targetChar->EntryAffect( this, 5, 0, 0, 0 );
        }
        if ( ccBossEffRunning( m_effSpike ) == 0 )
        {
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::_SpikeShotCB
================
*/
#ifdef NON_MATCHING // 004a5880 _SpikeShotCB__8ccBoss07FP6ccCharPfi
void ccBoss07::_SpikeShotCB( ccChar *ch, float *pos, int index )
{
    if ( cmn_thisPtr )
    {
        cmn_thisPtr->_SpikeShotHit( ch, pos, index );
    }
}
#endif

/*
================
ccBoss07::OnThinkWander
================
*/
#ifdef NON_MATCHING // 004a5940 OnThinkWander__8ccBoss07Fv
void ccBoss07::OnThinkWander()
{
    moveSpd = 5.0f;
    if ( stop || condition.hold )
    {
        moveSpd = 0;
    }
    else
    {
        if ( !IsValidArea( posP ) )
        {
            m_stopTime = 30;
            m_stopCounter = 0;
            ChangeAction( 15, 3, 4 );
        }
        switch ( actProccess )
        {
        case 0:
            moveDirc = ccRandF( PI );
            actCount = ccRand() % 30 + 60;
            actProccess++;
            break;
        case 1:
            if ( actCount-- == 0 )
            {
                ChangeAction( 15, 3, 4 );
            }
            break;
        }
        ccSetDirc( &dirc[2], moveDirc, 256 );
    }
}
#endif

/*
================
ccBoss07::OnThinkTransfer
================
*/
#ifdef NON_MATCHING // 004a5ac0 OnThinkTransfer__8ccBoss07Fv
void ccBoss07::OnThinkTransfer()
{
    float v[4];
    float offset[4];
    float mat[4][4];

    switch ( actProccess )
    {
    case 0:
        EraseCmndTarget();
        m_blendRate = 0;
        actProccess++;
        break;
    case 1:
        if ( anm->frameNow >= 90 )
        {
            ccRequestBossStream( ccMenu, 96, 0 );
            actProccess++;
        }
        break;
    case 2:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            UnlockPlayer();
            ccBossEffTransEffectCreate( pos );
            actProccess++;
        }
        break;
    case 3:
        if ( actProccess != 0 )
        {
            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if ( bossCam )
            {
                bossCam->QuakeCam( v );
            }
        }
        m_blendRate += 1.0f;
        if ( m_blendRate > 70.0f )
        {
            m_blendRate = 70.0f;
        }
        if ( anmStatus )
        {
            ccVu0ClearVector( offset );
            offset[0] = ccRandF( 2000.0f );
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( posP, centerPosP, offset );
            ccTransPosP2W( pos, posP );
            anm->SetAnm( ccsc, "ANM_ex71out0", 0 );
            ccBossEffTransEffectCreate( pos );
            actCount = 0;
            actProccess++;
        }
        break;
    case 4:
        if ( actCount++ == 45 )
        {
            ccBossEffTransEffectCreate( pos );
        }
        if ( actCount > 45 && actProccess != 0 )
        {
            float v[4];

            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if ( bossCam )
            {
                bossCam->QuakeCam( v );
            }
        }
        if ( anm->frameNow >= 80 && anm->frameNow <= 100 )
        {
            m_blendRate -= 3.5f;
        }
        if ( m_blendRate < 0.0f )
        {
            m_blendRate = 0;
        }
        if ( anmStatus )
        {
            if ( m_defMode == 0 )
            {
                SetDefMode( 1 );
            }
            else
            {
                SetDefMode( 0 );
            }
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkChase
================
*/
#ifdef NON_MATCHING // 004a5fa0 OnThinkChase__8ccBoss07Fv
void ccBoss07::OnThinkChase()
{
    int cnt;
    int targetDead;

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 3, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            moveDirc = targetDirc;
            moveSpd = 100.0f;
            EraseCmndTarget();
            actProccess++;
        }
        break;
    case 1:
        cnt = actCount++;
        if ( ( cnt & 3 ) == 0 )
        {
            EntryAfterImage( 0 );
            if ( cnt == 0 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        targetDead = 0;
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            targetDead = 1;
        }
        if ( targetDist <= 150.0f || cnt >= 150 || !IsValidArea( posP ) || targetDead )
        {
            actProccess++;
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss07::OnThinkEscape
================
*/
#ifdef NON_MATCHING // 004a61c0 OnThinkEscape__8ccBoss07Fv
void ccBoss07::OnThinkEscape()
{
    float md;
    float d;
    int cnt;

    cnt = actCount++;
    moveSpd = 30.0f;
    if ( ( cnt & 31 ) == 0 )
    {
        if ( (float)fabs( targetDirc - centerDirc ) < PI / 2 )
        {
            md = targetDirc - PI / 2;
        }
        else
        {
            md = targetDirc + PI / 2;
        }
        // a shipped bug: the wrapped angle goes to d, which nothing reads
        if ( md > PI )
        {
            d = md - PI * 2;
        }
        else if ( md < -PI )
        {
            md += PI * 2;
        }
        actDirc[2] = md;
    }
    ccSetDirc( &moveDirc, actDirc[2], 256 );
    if ( !IsValidArea( posP ) )
    {
        actDirc[2] = centerDirc;
    }
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
            return;
        }
        CalcTargetInfo();
        if ( !IsValidArea( posP ) )
        {
            moveDirc = centerDirc;
        }
        actProccess++;
        break;
    case 1:
        if ( cnt == 300 )
        {
            ChangeNextPattern();
            return;
        }
        if ( stop || condition.hold )
        {
            moveSpd = 0;
        }
        break;
    }
    dirc[2] = moveDirc;
}
#endif

/*
================
ccBoss07::OnThinkReturn
================
*/
#ifdef NON_MATCHING // 004a6470 OnThinkReturn__8ccBoss07Fv
void ccBoss07::OnThinkReturn()
{
    moveSpd = 5.0f;
    dirc[2] = moveDirc = centerDirc;
    if ( stop || condition.hold )
    {
        moveSpd = 0;
    }
    else
    {
        switch ( actProccess )
        {
        case 0:
            actCount = ccRand() % 30 + 90;
            actProccess++;
            break;
        case 1:
            if ( actCount-- == 0 )
            {
                m_stopTime = 30;
                m_stopCounter = 0;
                ChangeAction( 15, 3, 4 );
            }
            break;
        }
    }
}
#endif

/*
================
ccBoss07::OnThinkEpitaph
================
*/
#ifdef NON_MATCHING // 004a6580 OnThinkEpitaph__8ccBoss07Fv
void ccBoss07::OnThinkEpitaph()
{
    ccSetDirc( &dirc[2], targetDirc, 256 );
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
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
#endif

/*
================
ccBoss07::OnThinkEpitaphWave
================
*/
#ifdef NON_MATCHING // 004a66d0 OnThinkEpitaphWave__8ccBoss07Fv
void ccBoss07::OnThinkEpitaphWave()
{
    float v[4];
    int aws;

    switch ( actProccess )
    {
    case 0:
        anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunk( "ANM_xx11wave" ), 0 );
        anmw->frameSpd = 512;
        actProccess++;
        break;
    case 1:
        if ( actCount++ >= 29 )
        {
            if ( actCount == 30 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
                scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
            }
            else if ( actCount == 45 )
            {
                ccBossSkillDamage( this, pos, 23 );
            }
            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if ( bossCam )
            {
                bossCam->QuakeCam( v );
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( anmw, 1 );
            if ( anmStatus && aws )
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
ccBoss07::OnThinkPoison
================
*/
#ifdef NON_MATCHING // 004a6900 OnThinkPoison__8ccBoss07Fv
void ccBoss07::OnThinkPoison()
{
}
#endif


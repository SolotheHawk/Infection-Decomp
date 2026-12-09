// boss06.cpp -- ccBoss06: the sixth phase boss

#include "source/boss06.h"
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

static char *BOSS06AnmTbl[25] =
{
    "ANM_ex61nut0", "ANM_ex61dmg0", "ANM_ex61dmg1", "ANM_ex61atc0",
    "ANM_ex61atc1", "ANM_ex61mag0", 0, 0,
    0, 0, 0, 0,
    "ANM_ex6xnut0", "ANM_ex6xatc0", "ANM_ex6xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0,
};

// the pattern tables: see ccBoss06::ExecPatternIndex for the codes
static int boss06NormalActTbl[18] =
{
    2, 90, 4, 1, 3, 2, 60, 10,
    -1, 4, 1, 2, 120, 18, 2, 120,
    14, -1,
};

static int boss06SuperActTbl[1] = { -1 };

static int boss06ExpertActTbl[21] =
{
    2, 150, 17, 3, 10, -1, 2, 60,
    4, 15, 3, 2, 120, 18, 3, 14,
    2, 150, 4, 1, -1,
};

static int boss6EpitaphActTbl[18] =
{
    2, 90, 4, 1, 3, 2, 60, 18,
    1, 2, 60, 10, -1, 2, 60, 11,
    151, -1,
};

static float g_sinRot;

// invented name: the action animation table as an lvalue (in the constructor
// retail loads this before the table's address, as through an accessor that
// returns a reference; a plain assignment loads them in the other order)
static inline char **&ccActAnmTbl( ccBoss06 *boss )
{
    return boss->actAnmTbl;
}

// invented name: a flash over a w by h area from the screen's corner (retail
// loads w before h)
static inline void ccEntryScreenFlash( int t, int c0, float w, float h )
{
    scFadeDef->EntryFlash( t, c0, 0.0f, 0.0f, w, h );
}

// invented name: whether the effect manager still runs eff (retail loads the
// argument before the manager)
static inline unsigned char ccBossEffRunning( ccIBossEff *eff )
{
    return _g_bossEffManager->IsEnabledEffect( eff );
}

// invented name: puts camera 3 at offset, turned by d, from vp and looks at
// vp (retail expands it in OnThinkLightBall, OnThinkCharm and the other
// skill actions)
static inline void SetMagicCamera( float *vp, float *d, float *offset )
{
    float mat[4][4];
    float cp[4];
    float op[4];
    float vpP[4];
    float cpP[4];

    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -PI / 2 );
    sceVu0RotMatrixX( mat, mat, d[0] );
    sceVu0RotMatrixY( mat, mat, d[1] );
    sceVu0RotMatrixZ( mat, mat, d[2] );
    sceVu0ApplyMatrix( op, mat, offset );
    ccTransPosW2P( vpP, vp );
    sceVu0AddVector( cpP, op, vpP );
    ccTransPosP2W( cp, cpP );
    changeCamera( 3 );
    cameraSetPos( cp, 3 );
    cameraSetView( vp, 3 );
}

// invented name: lets the blur finish from where it is
static inline void EndBlur( ccBossBlur *blur )
{
    blur->m_enabled = 0;
    blur->m_endScale = blur->m_scale;
    blur->m_endRot = blur->m_rot;
    blur->m_endAbgr = blur->m_abgr;
}

/*
================
ccThBoss06Delete
================
*/
static void ccThBoss06Delete( void *bs )
{
    delete (ccBoss06 *)bs;
}

/*
================
ccBoss06BlurParamFuncCB
================
*/
static void ccBoss06BlurParamFuncCB( float *s, float *, unsigned int *abgr )
{
    float rot;

    rot = g_sinRot;
    rot += 0.034906585f;
    if ( rot > 3.1415927f )
    {
        rot -= 6.2831855f;
    }
    g_sinRot = rot;
    *s = 1.0f + 0.2f * sinf( rot );
    *abgr = 0x70808080;
}

/*
================
ccThBoss06
================
*/
void ccThBoss06( ccTscb *tscb )
{
    ccBoss06 *bs;

    tscb->name = "BOSS06";
    bs = new ccBoss06;
    tscb->func = ccThBoss06Delete;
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

/*
================
ccBoss06::ccBoss06
================
*/
ccBoss06::ccBoss06()
{
    SetBaseParam( ccGetBossParam( 5 ), &param );
    ccActAnmTbl( this ) = BOSS06AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] -= 500.0f;
    pos[2] += 50.0f;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x61" );
    anm = new ccAnm;
    ChangeAction( 0, 0, 1 );
    anmw = new ccAnm;
    anmBall = new ccAnm;
    anmBallCharge = new ccAnm;
    m_light = 0;
    ccEntryCmnd( this );
    m_effLaser = 0;
    m_effMagic = 0;
    m_effDead = 0;
    m_light = 0;
    m_lightRot = 0;
    m_stageEff = -1;
    ccVu0ClearVector( m_ballPos );
    m_bLaserEnd = 0;
    m_skillID = 0;
    m_effStart = 0;
    m_effDead = 0;
    m_prevActNum = 0;
    m_orgBlurParamFunc = 0;
    InitCenterPos();
    InitAfterImage( anm, 32 );
    InitBossEffect( 32 );
    InitStageEffect();
    InitBossCamera( 250.0f, 1000.0f );
    sceVu0CopyVector( m_transferPos, centerPos );
    ccStartBossBlur( bossBlur );
    ccSetBossBlurFunc( bossBlur, ccBoss03BlurParamCB );
    SetBlendTypeAfterImage( 0 );
    SetPatternMode( 0 );
}

/*
================
ccBoss06::~ccBoss06
================
*/
ccBoss06::~ccBoss06()
{
    delete anm;
    delete anmw;
    delete anmBallCharge;
    delete anmBall;
}

/*
================
ccBoss06::SetPatternMode
================
*/
void ccBoss06::SetPatternMode( int m )
{
    int *tbl[4] = { boss06NormalActTbl, boss06SuperActTbl, boss06ExpertActTbl,
                    boss6EpitaphActTbl };

    SetPatternTbl( tbl[m] );
    m_patMode = m;
    patIndex = ExecPatternIndex( tbl[m], 0 );
}

/*
================
ccBoss06::ExecPatternIndex
================
*/
int ccBoss06::ExecPatternIndex( int *_patTbl, int _index )
{
    int index;
    int pattern;
    // the debug info records an and a ccChar target; nothing reads them
    short an = 0;
    int af;
    int st;
    ccChar *target = 0;
    int id;
    int n;
    ccChar *chTbl[3];
    int chNum;
    int i;
    ccChar *ch;

    index = _index;
    pattern = _patTbl[index++];
    // where the index restarts when the table wraps (retail loads it here)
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
    case 2:
        st = patTbl[index++];
        if ( st == -1 && checkPartyAnnihilation() == 0 )
        {
            st = 30;
        }
        m_stopTime = st;
        m_stopCounter = 0;
        if ( CheckEpitaph() )
        {
            ChangeAction( 12, 3, 1 );
        }
        else
        {
            ChangeAction( 0, 1, 1 );
        }
        break;
    case 14:
        ChangeAction( 3, 3, 1 );
        break;
    case 15:
        ChangeAction( 5, 3, 1 );
        break;
    case 16:
        ChangeAction( 6, 3, 1 );
        break;
    case 1:
        if ( CheckEpitaph() )
        {
            ChangeAction( 13, 3, 1 );
        }
        else
        {
            ChangeAction( 4, 3, 1 );
        }
        break;
    case 9:
    case 11:
    case 10:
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
                    break;
                }
                int target;

                target = abs( ccRand() ) % chNum;
                targetChar = chTbl[target];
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
            ChangeAction( 22, 3, 1 );
        }
        else
        {
            id = patTbl[index++];
            ccItemSkillRequest( this, pattern == 9 ? targetChar : this, id, 1 );
            ExecPattern( 2, -2, 0, 0 );
        }
        break;
    case 17:
        ChangeAction( 23, 3, 1 );
        break;
    case 18:
        ChangeAction( 24, 3, 1 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( _patTbl, _index );
        break;
    }
    return index;
}

/*
================
ccBoss06::Main
================
*/
void ccBoss06::Main()
{
    ccBoss::Main();
    condition.hold = 0;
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
ccBoss06::Action
================
*/
void ccBoss06::Action()
{
}

/*
================
ccBoss06::Think
================
*/
void ccBoss06::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
    case 2:
        OnThinkDamage();
        break;
    case 3:
        OnThinkLightBall();
        break;
    case 4:
        OnThinkWave();
        break;
    case 5:
        OnThinkCharm();
        break;
    case 6:
        OnThinkEyeLaser();
        break;
    case 18:
        OnThinkChase();
        break;
    case 14:
        OnThinkDead();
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
    case 20:
        OnThinkBackDash();
        break;
    case 21:
        OnThinkTransfer();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 22:
        OnThinkSkill();
        break;
    case 23:
        OnThinkDataDrainAtk();
        break;
    case 24:
        OnThinkMagic();
        break;
    default:
        ChangeAction( 0, 0, 1 );
        break;
    }
}

/*
================
ccBoss06::Affect
================
*/
#ifdef NON_MATCHING // 0049f600 Affect__8ccBoss06Fv OPEN: 4 of 211 words, register/schedule: the registers of ccGetDmgActNum (exact when boss.h's helper returns with if/return rather than ?:)
void ccBoss06::Affect()
{
    short hp;
    short mhp;
    short p0;
    int stopCounter;
    int stopTime;

    hp = HP;
    mhp = maxHP;
    p0 = affectParam[0];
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
                    ccClearSpcCondition();
                    ClearCondition();
                    ChangeAction( 14, 2, 1 );
                }
                else if ( affectType == 1 && !CheckActNum() )
                {
                    stopCounter = m_stopCounter;
                    stopTime = m_stopTime;
                    ChangeAction( ccGetDmgActNum(), 0, 1 );
                    m_stopTime = stopTime;
                    m_stopCounter = stopCounter;
                }
                HP = hp;
                hp = GetPP();
                if ( hp >= GetMaxPP() >> 1 && m_patMode == 0 )
                {
                    SetPatternMode( 2 );
                }
            }
        }
        break;
    default:
        ccBoss::Affect();
        break;
    }
}
#endif

/*
================
ccBoss06::ChangeAction
================
*/
void ccBoss06::ChangeAction( short n, short forbid, int af )
{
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
        m_prevActNum = actNum;
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if ( af && actAnmTbl[actNum] )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] ), 0 );
            if ( !epitaph && actNum == 12 )
            {
                epitaph = 1;
            }
        }
    }
}

/*
================
ccBoss06::OnThinkNeutral
================
*/
void ccBoss06::OnThinkNeutral()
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

/*
================
ccBoss06::OnThinkDamage
================
*/
void ccBoss06::OnThinkDamage()
{
    int stopCounter;
    int stopTime;

    if ( actProccess == 0 )
    {
        actProccess++;
        if ( ccSys->count & 1 )
        {
            ccSeOn3DNote( 194, pos, 55 );
        }
        else
        {
            ccSeOn3DNote( 179, pos, 50 );
        }
    }
    stopCounter = m_stopCounter;
    stopTime = m_stopTime;
    if ( stopTime > 0 && stopTime != stopCounter )
    {
        stopCounter++;
    }
    if ( anmStatus )
    {
        ChangeAction( 0, 0, 1 );
    }
    m_stopTime = stopTime;
    m_stopCounter = stopCounter;
}

/*
================
ccBoss06::OnThinkChase
================
*/
void ccBoss06::OnThinkChase()
{
    int cnt;

    cnt = actCount++;
    if ( ( cnt & 3 ) == 0 )
    {
        SetBlendTypeAfterImage( 1 );
        EntryAfterImage( 0 );
        SetBlendTypeAfterImage( 0 );
        // never true: cnt is a multiple of 4 here
        if ( cnt == 1 )
        {
            ccSeOn3D( 224, pos );
        }
    }
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 4, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
            return;
        }
        CalcTargetInfo();
        EraseCmndTarget();
        moveDirc = targetDirc;
        moveSpd = 100.0f;
        actProccess++;
        break;
    case 1:
        if ( targetDist < 300.0f || cnt > 300 )
        {
            EntryCmndTarget();
            ChangeNextPattern();
            return;
        }
        break;
    }
    dirc[2] = moveDirc;
}

/*
================
ccBoss06::OnThinkSkill
================
*/
void ccBoss06::OnThinkSkill()
{
    float vp[4];
    float d[4];
    float offset[4];
    float height;

    ccSetDirc( &dirc[2], targetDirc, 256 );
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 4, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
            height = 200.0f;
            sceVu0CopyVector( vp, targetPos );
            vp[2] = height;
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            SetMagicCamera( vp, d, offset );

            int s[3] = { 157, 158, 160 };

            m_skillID = 161;
            m_effStart = effSkillStart( this, m_skillID, 0, 0 );
            EraseCmndTarget();
            LockPlayer( 1 );
            actProccess++;
        }
        break;
    case 1:
        if ( actCount++ >= 15 && m_effStart && m_effStart->endFlag )
        {
            EntryCmndTarget();
            ccItemSkillCompel( this, targetChar, m_skillID, 0 );
            EraseCmndTarget();
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ == 50 )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 3:
        if ( actCount++ == 15 )
        {
            UnlockPlayer();
            EntryCmndTarget();
            changeCamera( 2 );
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss06::OnThinkEscape
================
*/
void ccBoss06::OnThinkEscape()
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

/*
================
ccBoss06::OnThinkTransfer
================
*/
void ccBoss06::OnThinkTransfer()
{
    float t;

    switch ( actProccess )
    {
    case 0:
        EraseCmndTarget();
        if ( bossBlur )
        {
            m_orgBlurParamFunc = bossBlur->m_func;
            ccSetBossBlurFunc( bossBlur, ccBoss06BlurParamFuncCB );
            g_sinRot = -PI / 2;
        }
        actProccess++;
        break;
    case 1:
        t = setTransparency;
        t -= 1.0f / 90;
        if ( t < 0.0f )
        {
            t = 0.0f;
            sceVu0CopyVector( pos, m_transferPos );
            actProccess++;
        }
        transparency = t;
        setTransparency = t;
        break;
    case 2:
        t = setTransparency;
        t += 1.0f / 15;
        if ( t > 1.0f )
        {
            t = 1.0f;
            if ( bossBlur )
            {
                EndBlur( bossBlur );
            }
            else
            {
                EntryCmndTarget();
                ChangeAction( 0, 1, 0 );
            }
            actProccess++;
        }
        transparency = t;
        setTransparency = t;
        break;
    case 3:
        if ( bossBlur && bossBlur->m_exit )
        {
            EntryCmndTarget();
            ChangeAction( 0, 1, 0 );
            ccSetBossBlurFunc( bossBlur, m_orgBlurParamFunc );
            ccStartBossBlur( bossBlur );
            sceVu0CopyVector( m_transferPos, centerPos );
        }
        break;
    }
    ccSetDirc( &dirc[2], targetDirc, 256 );
}

/*
================
ccBoss06::OnThinkBackDash
================
*/
void ccBoss06::OnThinkBackDash()
{
    if ( actCount++ == 0 )
    {
        EraseCmndTarget();
        SpdUp( 150.0f, 150.0f );
        if ( !IsValidArea( posP ) )
        {
            float cr[4];

            cameraGetRot( cr, camID );
            moveDirc = cr[2] + PI;
            if ( moveDirc < -PI )
            {
                moveDirc += PI * 2;
            }
            else if ( moveDirc > PI )
            {
                moveDirc -= PI * 2;
            }
        }
    }
    else
    {
        if ( !IsValidArea( posP ) )
        {
            EntryCmndTarget();
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            ChangeAction( 0, 1, 0 );
            return;
        }
        if ( actCount % 10 == 0 )
        {
            float cr[4];
            float v[4];

            cameraGetRot( cr, camID );
            if ( actProccess )
            {
                moveDirc = cr[2] + 1.0471976f;
            }
            else
            {
                moveDirc = cr[2] - 1.0471976f;
            }
            actProccess ^= 1;
            if ( moveDirc < -PI )
            {
                moveDirc += PI * 2;
            }
            else if ( moveDirc > PI )
            {
                moveDirc -= PI * 2;
            }
            ccVu0ClearVector( v );
            v[0] = 3.0f * cosf( moveDirc );
            v[1] = 3.0f * sinf( moveDirc );
            effSmoke( pos, v, 8.0f, 60, 114, 512, 32 );
        }
        if ( actCount > 30 )
        {
            EntryCmndTarget();
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            ChangeAction( 0, 3, 0 );
        }
    }
    dirc[2] = moveDirc;
}

/*
================
ccBoss06::OnThinkLightBall
================
*/
void ccBoss06::OnThinkLightBall()
{
    worldman->SetActiveLayer( 3 );
    if ( anm->frameNow <= 40 && ( anm->frameNow & 3 ) == 0 )
    {
        ENTRYAFTERIMAGE_T t;

        t.color = -1;
        t.transSpd = -1.0f / 30;
        t.colorSpd = t.colorAlpha = 0;
        t.transparency = 1.0f;
        EntryAfterImage( &t );
    }
    switch ( actProccess )
    {
    case 0:
    {
        ccOmniLight *light;
        float vp[4];
        float d[4];
        float offset[4];

        m_ballSpeed = 100.0f;
        anmBallCharge->SetAnm( ccsc, "ANM_ex61efc0", 0 );
        anmBall->SetAnm( ccsc, "ANM_ex61efc1", 0 );
        sceVu0CopyVector( m_ballPos, pos );
        m_ballPos[2] = 550.0f;
        light = new ccOmniLight;
        ccSetColor( light->color, 0xffffff, 1.0f );
        light->intensity = 1.0f;
        light->farDownStart = 0.0f;
        light->SetFarDownEnd( 500.0f );
        ccAddLight( light );
        m_light = light;
        m_lightRot = ccRandF( PI );
        LockPlayer( 1 );
        EraseCmndTarget();
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
        sceVu0CopyVector( vp, pos );
        sceVu0CopyVector( d, dirc );
        d[2] = targetDirc;
        ccVu0ClearVector( offset );
        offset[0] = 2000.0f;
        vp[2] += 300.0f;
        SetMagicCamera( vp, d, offset );
        dirc[2] = targetDirc;
        actProccess++;
        break;
    }
    case 1:
        if ( anm->frameNow >= 20 )
        {
            int acs;
            float p[4];
            float mat[4][4];
            float offset[4];
            float rotZ;

            acs = anmBallCharge->AnimateForward();
            sceVu0CopyVector( p, pos );
            p[2] = 550.0f;
            anmBallCharge->SetMatrix_PosRotZYX( p, dirc );
            anmBallCharge->Draw();
            sceVu0CopyVector( p, pos );
            p[2] = 300.0f;
            rotZ = m_lightRot;
            rotZ += PI / 15;
            if ( rotZ > PI )
            {
                rotZ -= PI * 2;
            }
            m_lightRot = rotZ;
            ccVu0ClearVector( offset );
            offset[0] = 200.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, -PI / 2 );
            sceVu0RotMatrixZ( mat, mat, rotZ );
            sceVu0ApplyMatrix( offset, mat, offset );
            ccTransPosW2P( p, p );
            sceVu0AddVector( p, p, offset );
            ccTransPosP2W( p, p );
            m_light->SetTransMatrix( p );
            if ( acs )
            {
                ccDelLight( m_light );
                delete m_light;
                m_light = 0;
                actProccess++;
            }
        }
        break;
    case 2:
    {
        float v[4];
        float p[4];
        float mat[4][4];
        float tan;

        tan = atan2f( 550.0f, targetDist );
        ccVu0ClearVector( v );
        sceVu0UnitMatrix( mat );
        if ( tan < -PI )
        {
            tan += PI * 2;
        }
        if ( tan > PI )
        {
            tan -= PI * 2;
        }
        v[0] = m_ballSpeed;
        sceVu0RotMatrixY( mat, mat, tan );
        sceVu0RotMatrixZ( mat, mat, targetDirc );
        sceVu0RotMatrixZ( mat, mat, -PI / 2 );
        sceVu0ApplyMatrix( v, mat, v );
        ccTransPosW2P( p, m_ballPos );
        sceVu0AddVector( p, p, v );
        ccTransPosP2W( m_ballPos, p );
        anmBall->Animate();
        anmBall->SetMatrix_PosRotZYX( m_ballPos, dirc );
        anmBall->Draw();
        if ( anm->frameNow == 140 )
        {
            float vp[4];
            float d[4];
            float offset[4];

            sceVu0CopyVector( vp, targetPos );
            sceVu0CopyVector( d, dirc );
            ccVu0ClearVector( offset );
            offset[0] = 1500.0f;
            offset[2] = 100.0f;
            SetMagicCamera( vp, d, offset );
            vp[2] += 200.0f; // after the camera has taken vp: no effect
        }
        m_ballSpeed += 2.5f;
        if ( m_ballSpeed > 500.0f )
        {
            m_ballSpeed = 500.0f;
        }
        if ( m_ballPos[2] <= 0.0f )
        {
            actProccess++;
            ccBossSkillDamage( this, targetPos, 21 );
            m_ballPos[2] = 0.0f;
            ccBossEffLightBallShockCreate( m_ballPos );
            actCount = 0;
        }
        break;
    }
    case 3:
        if ( actCount++ >= 60 && anmStatus )
        {
            changeCamera( 2 );
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 4:
        if ( actCount++ == 15 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            EntryCmndTarget();
            UnlockPlayer();
            ChangeNextPattern();
        }
        break;
    }
    worldman->SetActiveLayer( 0 );
}

/*
================
ccBoss06::OnThinkWave
================
*/
void ccBoss06::OnThinkWave()
{
    float p[4];
    float s[4];
    float v[4];
    int aws;

    switch ( actProccess )
    {
    case 0:
        anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
        anmw->frameSpd = 512;
        actProccess++;
        break;
    case 1:
        if ( anm->frameNow >= 40 )
        {
            if ( anm->frameNow == 40 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
                ccEntryScreenFlash( 15, 0xe0ffff, 512.0f, 384.0f );
            }
            else if ( actCount++ == 15 )
            {
                condition.drainSP = 100;
                ccBossSkillDamage( this, pos, 22 );
                condition.drainHP = 0;
                condition.drainSP = 0;
            }
            aws = anmw->AnimateForward();
            sceVu0CopyVector( p, pos );
            p[2] += 50.0f;
            s[0] = s[1] = s[2] = 2.0f;
            s[3] = 1.0f;
            anmw->SetMatrix_PosRotZYXScale( p, dirc, s );
            DrawParts( anmw, 0 );
            if ( aws && anmStatus )
            {
                ChangeNextPattern();
            }
            if ( checkCameraShakeRange( pos ) )
            {
                v[0] = 35.0f;
                v[1] = 35.0f;
                v[2] = 35.0f;
                v[3] = 1.0f;
                if ( bossCam )
                {
                    bossCam->QuakeCam( v );
                }
            }
        }
        break;
    }
}

/*
================
ccBoss06::OnThinkCharm
================
*/
void ccBoss06::OnThinkCharm()
{
    unsigned int col;

    col = 0x64ff7fff;
    if ( ( anm->frameNow & 7 ) == 0 )
    {
        ENTRYAFTERIMAGE_T t;

        t.color = -1;
        t.colorAlpha = t.colorSpd = 0;
        t.transparency = 1.0f;
        t.transSpd = -1.0f / 30;
        EntryAfterImage( &t );
    }
    switch ( actProccess )
    {
    case 0:
    {
        int bAlived;
        int i;
        ccChar *ch;

        bAlived = 0;
        for ( i = 0; i < 3; i++ )
        {
            ch = ccPartyManager.memberChar[i];
            if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
            {
                bAlived = 1;
            }
        }
        if ( !bAlived )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            float d[4];
            float offset[4];
            float vp[4];

            LockPlayer( 1 );
            EraseCmndTarget();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( col, 15, 15, 30000 );
            dirc[2] = targetDirc;
            sceVu0CopyVector( vp, pos );
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            offset[2] = 150.0f;
            vp[2] += 200.0f;
            SetMagicCamera( vp, d, offset );
            actProccess++;
        }
        break;
    }
    case 1:
        if ( anm->frameNow == 95 )
        {
            int i;
            ccChar *ch;

            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
                {
                    ccItemSkillCompel( this, ch, 159, 0 );
                }
            }
        }
        else if ( anmStatus )
        {
            EndStageEffect( m_stageEff, col, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ == 15 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            changeCamera( 2 );
            UnlockPlayer();
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss06::OnThinkEyeLaser
================
*/
void ccBoss06::OnThinkEyeLaser()
{
    switch ( actProccess )
    {
    case 0:
    {
        ccObj *eye0;
        ccObj *eye1;
        float eyePos[2][4];
        float tpos[4];
        int id;

        sceVu0CopyVector( tpos, targetPos );
        eye0 = (ccObj *)anm->GetSubstAdrsF( "OBJ_dummy_r_eye", 0 );
        eye1 = (ccObj *)anm->GetSubstAdrsF( "OBJ_dummy_l_eye", 0 );
        eye0->SetLWMatrix();
        sceVu0CopyVector( eyePos[0], eye0->lwMatrix[3] );
        eye1->SetLWMatrix();
        sceVu0CopyVector( eyePos[1], eye1->lwMatrix[3] );
        id = ccBossEffLaserShotCreate( eyePos[0], tpos, 100.0f );
        ccBossEffLaserShotCreate( eyePos[1], tpos, 100.0f );
        m_effLaser = ccGetBossEffAdrs( id );
        actProccess++;
        break;
    }
    case 1:
        if ( !m_effLaser->m_bEnabled )
        {
            if ( ccCheckTarget( targetChar ) )
            {
                targetChar->EntryAffect( this, 1, 0, 0, 0 );
            }
            ChangeAction( 0, 1, 1 );
        }
        break;
    }
}

/*
================
ccBoss06::OnThinkDead
================
*/
void ccBoss06::OnThinkDead()
{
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

/*
================
ccBoss06::OnThinkDrain
================
*/
void ccBoss06::OnThinkDrain()
{
    cheatHP = 0;
    HP = 6000;
    maxHP = 6000;
    SetPatternMode( 3 );
    ChangeAction( 12, 3, 1 );
    moveSpd = 0;
}

/*
================
ccBoss06::OnThinkEpitaph
================
*/
void ccBoss06::OnThinkEpitaph()
{
    int count;

    count = actCount++;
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
ccBoss06::OnThinkEpitaphWave
================
*/
void ccBoss06::OnThinkEpitaphWave()
{
    float v[4];
    int aws;

    switch ( actProccess )
    {
    case 0:
        anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
        anmw->frameSpd = 512;
        actProccess++;
        break;
    case 1:
        if ( anm->frameNow >= 35 )
        {
            if ( actCount++ == 0 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 2.0f );
                scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
            }
            else if ( actCount == 15 )
            {
                condition.drainSP = 100;
                ccBossSkillDamage( this, pos, 22 );
                condition.drainHP = 0;
                condition.drainSP = 0;
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            anmw->Draw();
            if ( anmStatus && aws )
            {
                ChangeAction( 12, 3, 1 );
            }
            if ( checkCameraShakeRange( pos ) )
            {
                v[0] = 35.0f;
                v[1] = 35.0f;
                v[2] = 35.0f;
                v[3] = 1.0f;
                if ( bossCam )
                {
                    bossCam->QuakeCam( v );
                }
            }
        }
        break;
    }
}

/*
================
ccBoss06::OnThinkDataDrainAtk
================
*/
void ccBoss06::OnThinkDataDrainAtk()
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
            EraseCmndTarget();
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 92, 1 << pn );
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
            actProccess++;
        }
        break;
    }
}

/*
================
ccBoss06::OnThinkMagic
================
*/
void ccBoss06::OnThinkMagic()
{
    int cnt;
    int wt;
    float vp[4];
    float d[4];
    float offset[4];
    float height;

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
            height = 200.0f;
            sceVu0CopyVector( vp, targetPos );
            vp[2] = height;
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            SetMagicCamera( vp, d, offset );
            actProccess++;
        }
        break;
    case 1:
        if ( cnt == 15 )
        {
            int tbl[4] = { 228, 220, 204, 260 };

            m_skillID = tbl[abs( ccSys->count & 3 )];
            ccItemSkillRequest( this, targetChar, m_skillID, 1 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        switch ( m_skillID )
        {
        case 228:
            wt = 90;
            break;
        case 220:
            wt = 120;
            break;
        case 204:
            wt = 150;
            break;
        case 260:
            wt = 120;
            break;
        }
        if ( cnt == wt )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( cnt == 15 )
        {
            EntryCmndTarget();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            UnlockPlayer();
            changeCamera( 2 );
            ChangeNextPattern();
        }
        break;
    }
}


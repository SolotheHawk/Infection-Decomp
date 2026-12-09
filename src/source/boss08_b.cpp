// boss08_b.cpp -- ccBoss08_b: the eighth phase boss's second form, and its
// roots

#include "source/boss08_b.h"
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

// invented name: locks the menu (retail loads the menu before the constant)
static inline void ccForbidMenu( ccMenuCtrl *menu )
{
    menu->forbid = 1;
}

// invented name: a flash over a w by h area from the screen's corner (retail
// loads w before h)
static inline void ccEntryScreenFlash( int t, int c0, float w, float h )
{
    scFadeDef->EntryFlash( t, c0, 0.0f, 0.0f, w, h );
}

// invented name: lets the blur finish from where it is
static inline void EndBlur( ccBossBlur *blur )
{
    blur->m_enabled = 0;
    blur->m_endScale = blur->m_scale;
    blur->m_endRot = blur->m_rot;
    blur->m_endAbgr = blur->m_abgr;
}

// invented name: moves tpos by dist behind tdirc and height up
static inline void ccCalcOffsetPos( float *p, float *tpos, float tdirc,
                                    float dist, float height )
{
    float offset[4];
    float mat[4][4];
    float tposP[4];

    ccVu0ClearVector( offset );
    offset[0] = dist;
    offset[2] = height;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixZ( mat, mat, tdirc );
    sceVu0ApplyMatrix( offset, mat, offset );
    ccTransPosW2P( tposP, tpos );
    sceVu0AddVector( p, tposP, offset );
    ccTransPosP2W( p, p );
}

// invented names: the screen fader's test and removal of a stage effect
// (retail loads the effect's number before the fader)
static inline int ccCheckFade( int pn )
{
    return scFadeDef->CheckFade( pn );
}

static inline void ccDeleteFade( int pn )
{
    scFadeDef->DeleteFade( pn );
}

// invented name: a three-stage flash over the whole screen
static inline int ccEntryScreenFlash3( int t0, int t1, int t2, int c0 )
{
    return scFadeDef->EntryFlash3( t0, t1, t2, c0, 0, 0, 512.0f, 384.0f );
}

// invented name: gives a coordinate a local matrix (retail inlines it,
// holding the coordinate across the copy)
static inline void ccSetCoordMatrix( ccCoord *coord, float (*mat)[4] )
{
    sceVu0CopyMatrix( coord->matrix, mat );
    coord->matCalcSW = 1;
}

static int boss08BNormalActTbl[21] =
{
    2, 60, 4, 1, 2, 90, 17, 2,
    120, 16, 3, 18, 2, 150, 4, 1,
    3, 14, 2, 150, -1,
};

static int boss08BSuperActTbl[18] =
{
    2, 60, 4, 1, 2, 90, 17, 3,
    18, 2, 150, 4, 1, 3, 15, 2,
    150, -1,
};

static char *boss08bAnmTbl[24] =
{
    "ANM_ex8nut2", 0, "ANM_ex8bdmg0", "ANM_ex8act3",
};

static char *boss08RootAnmTblA[19] =
{
    "ANM_ex8nnut2", 0, 0, "ANM_ex8natc2",
};

static char *boss08RootAnmTblB[19] =
{
    "ANM_ex8nnut3", 0, 0, "ANM_ex8natc3",
};

// a pointer to a literal, so const; SetAnm takes it as char *
static const char *boss08DmgBarriar = "ANM_ex8bdmg0";

/*
================
boss08BBlurParamCB
================
*/
static void boss08BBlurParamCB( float *s, float *r, unsigned int *abgr )
{
    static float blurRad = 0.0f;

    blurRad += 0.10471976f;
    if ( blurRad > 3.1415927f )
    {
        blurRad -= 6.2831855f;
    }
    *s = 1.0f + 0.01f * sinf( blurRad );
    *r = 3.1415927f * ( sinf( blurRad ) / 1800.0f );
    *abgr = 0x48808080;
}

/*
================
ccThBoss08bDelete
================
*/
static void ccThBoss08bDelete( void *bs )
{
    delete (ccBoss08_b *)bs;
}

/*
================
ccThBoss08b_Main
================
*/
void ccThBoss08b_Main( ccTscb *tscb )
{
    ccBoss08_b *bs_b;

    bs_b = new ccBoss08_b;
    tscb->func = ccThBoss08bDelete;
    tscb->tmng = bs_b;
    tscb->param[1] = (int)bs_b;
    do
    {
        tscb->Breath( 1 );
        bs_b->Main();
    } while ( !bs_b->CheckExit() );
    delete bs_b;
}

/*
================
ccBoss08_b::ccBoss08_b
================
*/
ccBoss08_b::ccBoss08_b()
{
    int i;
    ccBoss08Root *roots;
    ENTRYAFTERIMAGE_T *t;

    SetBaseParam( ccGetBossParam( 8 ), &param );
    actAnmTbl = boss08bAnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] -= 500.0f;
    pos[2] += 10.0f;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x81" );
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_trall2", 0 ) );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    anmw = new ccAnm;
    anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
    m_anmRootL = new ccAnm;
    m_anmRootL->SetAnm( ccsc, "ANM_ex8natc4", 0 );
    m_cmpBarrier = new ccObj;
    m_cmpBarrier->Init( (ccObjChunk *)ccsc->GetChunkAdrsF( "OBJ_ex8bria", 0 ), 0, 0 );
    m_anmBarrier = new ccAnm;
    m_anmBarrier->SetAnm( ccsc, (char *)boss08DmgBarriar, 0 );
    ChangeAction( 0, 0, 4 );
    ccEntryCmnd( this );
    InitCenterPos();
    InitAfterImage( anm, 30 );
    InitStageEffect();
    InitBossCamera( 200.0f, 1000.0f );
    ccStartBossBlur( bossBlur );
    _InitElement();
    m_bBarriar = 0;
    m_reserveSetupBarrier = 0;
    m_flashBarrierFlag = 0;
    m_barriarAnmStatus = 0;
    t = &m_eaiRD;
    t->maxFrame = 20.0f;
    t->color = 0x505000;
    t->colorAlpha = 100.0f;
    t->colorSpd = 0;
    t->transparency = 1.0f;
    t->transSpd = -0.05f;
    ENTRYAFTERIMAGE_T &eai = m_eaiBodyPress;
    eai.maxFrame = 60.0f;
    eai.color = -1;
    eai.colorAlpha = eai.colorSpd = 0;
    eai.transparency = 0;
    eai.transSpd = 0.05f;
    SetPatternMode( 0 );
    roots = m_rootTbl;
    for ( i = 0; i < 5; i++ )
    {
        roots[i].SetMaster( this, i );
    }
}

/*
================
ccBoss08_b::~ccBoss08_b
================
*/
ccBoss08_b::~ccBoss08_b()
{
    delete anm;
    delete anmw;
    delete m_anmBarrier;
    delete m_anmRootL;
    delete m_cmpBarrier;
    delete clump;
}

/*
================
ccBoss08_b::Main
================
*/
void ccBoss08_b::Main()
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
        if ( lockPlayer )
        {
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) )
                {
                    ch->EntryAffect( this, 5, 0, 0, 0 );
                }
            }
            if ( _IsReserveForbidMenu( 1 ) )
            {
                if ( ccMenu->forbid == 0 )
                {
                    if ( ccMenu->CheckMenuType() == -1 )
                    {
                        ccForbidMenu( ccMenu );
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
        }
        DrawAfterImages();
        Slave();
        condition.hold = 0;
    }
}

/*
================
ccBoss08_b::Slave
================
*/
void ccBoss08_b::Slave()
{
    float v[4];
    ccBoss08Root *roots;
    int i;

    roots = m_rootTbl;
    for ( i = 0; i < 5; i++ )
    {
        roots->Main();
        if ( roots->m_quakeTime > 0 )
        {
            roots->m_quakeTime--;
            v[0] = v[1] = 30.0f;
            bossCam->QuakeCam( v );
        }
        roots++;
    }
}

/*
================
ccBoss08_b::Affect
================
*/
void ccBoss08_b::Affect()
{
    short hp;
    short mhp;
    short p0;

    if ( ( actNum == 22 && ( affectType == 7 || affectType == 9 ) )
         || ( actForbid != 2 && !lockPlayer ) )
    {
        hp = HP;
        mhp = maxHP;
        p0 = affectParam[0];
        switch ( affectType )
        {
        case 1:
        case 3:
            ccEntryFlyFontNew( 2, p0, pos, this, 1.0f, 1.0f );
            if ( m_bBarriar )
            {
                m_lifeCounter--;
                if ( m_lifeCounter <= 0 )
                {
                    ChangeAction( 14, 2, 4 );
                }
                else
                {
                    m_anmBarrier->SetAnm( ccsc, (char *)boss08DmgBarriar, 0 );
                    m_flashBarrierFlag = 1;
                    ccSeOn3D( 99, pos );
                }
            }
            else if ( p0 >= 0 )
            {
                _DispHitMark( affectPerson );
                hp -= p0;
                if ( hp > 0 )
                {
                    if ( m_patMode == 0 && hp <= mhp / 2 )
                    {
                        SetPatternMode( 1 );
                    }
                    if ( hp <= mhp / 5 )
                    {
                        m_reserveSetupBarrier = 1;
                        m_lifeCounter = 50;
                    }
                }
                HP = hp;
            }
            break;
        case 7:
        case 9:
            ccEntryFlyFontNum( 20, p0, pos, 1.4f, 1.5f, -20 );
            hp += p0;
            if ( hp > mhp )
            {
                hp = mhp;
            }
            HP = hp;
            break;
        case 13:
            ChangeAction( 11, 2, 4 );
            affectType = 0;
            maxHP = HP = mhp / 10;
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

/*
================
ccBoss08_b::Think
================
*/
void ccBoss08_b::Think()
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
    case 3:
        OnThinkWave();
        break;
    case 4:
        OnThinkBodyPress();
        break;
    case 5:
        OnThinkStarDust();
        break;
    case 14:
        OnThinkDie();
        break;
    case 20:
        OnThinkRandomDrive();
        break;
    case 6:
        OnThinkMagic();
        break;
    case 21:
        OnThinkSybly();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 22:
        OnThinkRootDrain();
        break;
    case 23:
        OnThinkSetupBarrier();
        break;
    default:
        ChangeAction( 0, 1, 4 );
        break;
    }
}

/*
================
ccBoss08_b::ChangeNextPattern
================
*/
void ccBoss08_b::ChangeNextPattern()
{
    if ( m_reserveSetupBarrier )
    {
        m_reserveSetupBarrier = 0;
        ExecPattern( 19, 0, 0, 0 );
    }
    else
    {
        ccBoss::ChangeNextPattern();
    }
}

/*
================
ccBoss08_b::SetPatternMode
================
*/
void ccBoss08_b::SetPatternMode( int m )
{
    int *tbl;

    tbl = 0;
    switch ( m )
    {
    case 0:
        tbl = boss08BNormalActTbl;
        break;
    case 1:
        tbl = boss08BSuperActTbl;
        break;
    }
    SetPatternTbl( tbl );
    m_patMode = m;
    patIndex = ExecPatternIndex( tbl, 0 );
}

/*
================
ccBoss08_b::ExecPatternIndex
================
*/
int ccBoss08_b::ExecPatternIndex( int *_patTbl, int _index )
{
    int index;
    int pattern;
    // the debug info records an; nothing reads it
    short an = 0;
    int af;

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
    case 19:
        ChangeAction( 23, 3, 4 );
        break;
    case 18:
        ChangeAction( 22, 3, 4 );
        break;
    case 17:
        ChangeAction( 21, 3, 4 );
        break;
    case 15:
        ChangeAction( 5, 3, 4 );
        break;
    case 16:
        ChangeAction( 4, 3, 4 );
        break;
    case 14:
        ChangeAction( 6, 3, 4 );
        break;
    case 1:
        ChangeAction( 3, 3, 4 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( _patTbl, _index );
        break;
    }
    return index;
}

/*
================
ccBoss08_b::ChangeAction
================
*/
void ccBoss08_b::ChangeAction( short n, short forbid, int af )
{
    ccBoss::ChangeAction( n, forbid, af );
}

/*
================
ccBoss08_b::PreDrawAnm
================
*/
void ccBoss08_b::PreDrawAnm()
{
    unsigned char banm;

    banm = actNum == 4 && actProccess;
    if ( !banm )
    {
        anmStatus = anm->AnimateForward();
    }
    anm->SetMatrix_PosRotZYX( pos, dirc );
    if ( m_bBarriar )
    {
        if ( m_flashBarrierFlag )
        {
            m_barriarAnmStatus = m_anmBarrier->AnimateForward();
            if ( !m_barriarAnmStatus )
            {
                ccObj *obj;

                obj = (ccObj *)anm->GetSubstAdrsF( "OBJ_ex8body2", 0 );
                ccSetCoordMatrix( m_anmBarrier, obj->lwMatrix );
                m_anmBarrier->localtp = setTransparency;
                m_anmBarrier->Draw();
                return;
            }
            m_flashBarrierFlag = 0;
        }
        ccObj *obj;

        obj = (ccObj *)anm->GetSubstAdrsF( "OBJ_ex8body2", 0 );
        ccSetCoordMatrix( m_cmpBarrier, obj->lwMatrix );
        m_cmpBarrier->SetTransparency( setTransparency );
        m_cmpBarrier->Draw( 1.0f );
    }
}

/*
================
ccBoss08_b::IsValidArea
================
*/
int ccBoss08_b::IsValidArea( float *_posP )
{
    float left;
    float right;
    float top;
    float bottom;

    left = centerPosP[0] - 2500.0f;
    right = centerPosP[0] + 2500.0f;
    top = centerPosP[1] - 2500.0f;
    bottom = centerPosP[1] + 2500.0f;
    if ( left <= _posP[0] && right >= _posP[0] && top <= _posP[1]
         && bottom >= _posP[1] )
    {
        return 1;
    }
    return 0;
}

/*
================
ccBoss08_b::OnMagicCamera
================
*/
void ccBoss08_b::OnMagicCamera( float *vp, float *d, float *offset, int id )
{
    float mat[4][4];
    float cp[4];
    float op[4];
    float vpP[4];
    float cpP[4];

    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixX( mat, mat, d[0] );
    sceVu0RotMatrixY( mat, mat, d[1] );
    sceVu0RotMatrixZ( mat, mat, d[2] );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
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
ccBoss08_b::OnThinkNeutral
================
*/
void ccBoss08_b::OnThinkNeutral()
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
ccBoss08_b::OnThinkDmg
================
*/
void ccBoss08_b::OnThinkDmg()
{
    ChangeAction( 0, 1, 0 );
}

/*
================
ccBoss08_b::OnThinkEscape
================
*/
void ccBoss08_b::OnThinkEscape()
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
ccBoss08_b::OnThinkSybly
================
*/
void ccBoss08_b::OnThinkSybly()
{
    switch ( actProccess )
    {
    case 0:
        float p[4];
        float offset[4];
        float d[4];

        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
        {
            ExecPattern( 2, -1, 0, 0 );
            break;
        }
        CalcTargetInfo();
        EraseCmndTarget();
        LockPlayer( 1 );
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 3000 );
        sceVu0CopyVector( p, targetChar->pos );
        ccVu0ClearVector( d );
        d[2] = centerDirc;
        ccVu0ClearVector( offset );
        offset[0] = 1500.0f;
        offset[2] = 300.0f;
        p[2] += 100.0f;
        OnMagicCamera( p, d, offset, 3 );
        actProccess++;
        break;
    case 1:
        if ( actCount++ == 15 )
        {
            int num;
            int i;

            num = abs( ccRand() ) % 3 + 1;
            for ( i = 0; i < num; i++ )
            {
                ccChar *ch;

                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) && !ch->condition.dead )
                {
                    ccItemSkillCompel( this, ch, 157, 0 );
                }
            }
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        actCount++;
        if ( actCount == 45 )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
        }
        else if ( actCount == 60 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            EntryCmndTarget();
            UnlockPlayer();
            changeCamera( 2 );
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss08_b::OnThinkWave
================
*/
void ccBoss08_b::OnThinkWave()
{
    switch ( actProccess )
    {
    case 0:
        if ( anm->frameNow == 1 )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
            {
                ExecPattern( 2, -1, 0, 0 );
                break;
            }
            CalcTargetInfo();
            anm->SetAnm( ccsc, "ANM_ex8act3", 0 );
            anmw->SetAnm( anmw->anmChunk, 0 );
            anmw->frameSpd = 0x200;
            actProccess++;
        }
        break;
    case 1:
        if ( anm->frameNow >= 105 )
        {
            float v[4];
            int aws;

            if ( anm->frameNow == 105 )
            {
                ccEntryScreenFlash( 15, 0x80e0ffff, 512.0f, 384.0f );
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
            }
            else if ( anm->frameNow == 110 )
            {
                ccBossSkillDamage( this, pos, 28 );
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

/*
================
ccBoss08_b::OnThinkStarDust
================
*/
void ccBoss08_b::OnThinkStarDust()
{
    switch ( actProccess )
    {
    case 0:
        float p[4];
        float d[4];
        float offset[4];

        targetChar = SelectTarget( 3, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
        {
            ExecPattern( 2, -1, 0, 0 );
            break;
        }
        CalcTargetInfo();
        sceVu0CopyVector( p, pos );
        p[2] = 200.0f;
        ccVu0ClearVector( d );
        d[2] = centerDirc;
        ccVu0ClearVector( offset );
        offset[0] = 2000.0f;
        offset[2] = 200.0f;
        OnMagicCamera( p, d, offset, 2 );
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 3000 );
        LockPlayer( 1 );
        EraseCmndTarget();
        actProccess++;
        EndBlur( &_g_bossEffManager->m_blur );
        break;
    case 1:
        if ( actCount++ == 15 )
        {
            float tpos[4];
            int id;

            sceVu0CopyVector( tpos, targetPos );
            id = ccBossEffStarDustFlashCreate( pos, tpos );
            m_effStar = ccGetBossEffAdrs( id );
            actProccess++;
        }
        break;
    case 2:
        if ( !m_effStar->m_bEnabled )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            ccBossSkillDamage( this, targetPos, 30 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( actCount++ == 30 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
            EntryCmndTarget();
            UnlockPlayer();
            ccStartBossBlur( &_g_bossEffManager->m_blur );
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss08_b::OnThinkBodyPress
================
*/
void ccBoss08_b::OnThinkBodyPress()
{
    int count;

    count = actCount++;
    switch ( actProccess )
    {
    case 0:
        if ( count == 0 )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
            {
                ExecPattern( 2, -1, 0, 0 );
            }
            else
            {
                float tposP[4];
                float d;

                CalcTargetInfo();
                LockPlayer( 1 );
                EraseCmndTarget();
                ccTransPosW2P( tposP, targetPos );
                d = ccGetDirc( tposP, centerPosP );
                ccCalcOffsetPos( actPos, targetPos, d, 500.0f, 0.0f );
                actCount = 0;
                actProccess++;
            }
        }
        break;
    case 1:
    {
        float tposP[4];

        ccTransPosW2P( tposP, actPos );
        moveDirc = ccGetDirc( posP, tposP );
        moveSpd = 100.0f;
        if ( ccGetDist( posP, tposP ) <= 130.0f )
        {
            BODYELEMENT_T *tbl;
            float d;
            float p2centerDirc;
            int half;
            float tposP[4];

            tbl = m_aiElements;
            half = 8;
            ccTransPosW2P( tposP, targetPos );
            p2centerDirc = ccGetDirc( tposP, centerPosP );
            for ( int i = 0; i < half; i++ )
            {
                d = p2centerDirc + PI * i / half;
                if ( d > PI )
                {
                    d -= PI * 2;
                }
                sceVu0CopyVector( tbl->pos, pos );
                tbl->rotFix = d;
                tbl->rot = p2centerDirc;
                tbl->transparency = 1.0f;
                tbl->status = 0;
                tbl++;
            }
            for ( int i = half; i < 16; i++ )
            {
                d = p2centerDirc - PI * ( i - half + 1 ) / half;
                if ( d < -PI )
                {
                    d += PI * 2;
                }
                sceVu0CopyVector( tbl->pos, pos );
                tbl->rotFix = d;
                tbl->rot = p2centerDirc;
                tbl->transparency = 1.0f;
                tbl->status = 0;
                tbl++;
            }
            m_aiElements[0].transparency = 1.0f;
            m_aiElements[0].status = 1;
            OffDraw();
            moveSpd = 0;
            actCount = 0;
            actProccess++;
        }
        if ( count & 1 )
        {
            EntryAfterImage( 0 );
        }
        dirc[2] = moveDirc;
        break;
    }
    case 2:
    {
        if ( count == 30 )
        {
            float cp[4];
            float vp[4];
            float tposP[4];
            float d;

            ccTransPosW2P( tposP, targetPos );
            d = ccGetDirc( tposP, centerPosP );
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            ccCalcOffsetPos( cp, targetPos, d, -400.0f, 10.0f );
            sceVu0CopyVector( vp, targetPos );
            vp[2] = 100.0f;
            bossCam->SetFreeCamPosView( cp, vp );
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 15, 3000, 3000 );
        }
        else if ( count == 45 )
        {
            ccSetBossBlurFunc( bossBlur, boss08BBlurParamCB );
            actCount = 0;
            actProccess++;
        }
        dirc[2] = targetDirc;
        BODYELEMENT_T &elm = m_aiElements[0];
        float tposP[4];
        float d;

        ccTransPosW2P( tposP, targetPos );
        d = ccGetDirc( tposP, centerPosP );
        ccVu0ClearVector( elm.dirc );
        elm.dirc[2] = ccGetDirc( centerPosP, tposP );
        ccCalcOffsetPos( elm.pos, targetPos, d, 500.0f, 0.0f );
        anm->Animate();
        anm->SetMatrix_PosRotZYX( elm.pos, elm.dirc );
        anm->Draw();
        break;
    }
    case 3:
    {
        if ( count <= 60 )
        {
            BODYELEMENT_T *elm;
            int half;
            float tposP[4];
            float elmPosP[4];
            int i;

            ccTransPosW2P( tposP, targetPos );
            elm = m_aiElements;
            for ( i = 0; i < 16; i++ )
            {
                elm->rot += elm->rotFix / 60.0f;
                if ( elm->rot > PI )
                {
                    elm->rot -= PI * 2;
                }
                else if ( elm->rot < -PI )
                {
                    elm->rot += PI * 2;
                }
                elm->transparency += 1.0f / 60.0f;
                if ( elm->transparency > 1.0f )
                {
                    elm->transparency = 1.0f;
                }
                ccTransPosW2P( elmPosP, elm->pos );
                ccVu0ClearVector( elm->dirc );
                elm->dirc[2] = ccGetDirc( elmPosP, tposP );
                elm++;
            }
            half = 30; // half of the 60 frames the elements take
            if ( count == half )
            {
                float cp[4];
                float vp[4];

                sceVu0CopyVector( vp, targetPos );
                ccCalcOffsetPos( cp, targetPos, centerDirc, 2500.0f, 2500.0f );
                bossCam->SetFreeCamPosView( cp, vp );
            }
        }
        else if ( count >= 90 )
        {
            BODYELEMENT_T *elm;
            int i;

            elm = m_aiElements;
            for ( i = 0; i < 16; i++ )
            {
                float t;

                t = elm->transparency - 1.0f / 30.0f;
                if ( t < 0.0f )
                {
                    t = 0.0f;
                }
                elm->transparency = t;
                elm++;
            }
            if ( count == 120 )
            {
                float cp[4];
                float d;
                float tposP[4];

                ccTransPosW2P( tposP, targetPos );
                d = ccGetDirc( tposP, centerPosP );
                ccCalcOffsetPos( cp, targetPos, d, 2000.0f, 1000.0f );
                if ( bossCam->ResetFlg == 5 )
                {
                    sceVu0CopyVector( bossCam->CamPos, cp );
                }
                ccSetBossBlurFunc( bossBlur, 0 );
                actCount = 0;
                actProccess++;
            }
        }
        BODYELEMENT_T *elm = m_aiElements;
        float elmPosP[4];
        float tposP[4];
        int i;

        ccTransPosW2P( tposP, targetPos );
        anm->Animate();
        for ( i = 0; i < 16; i++ )
        {
            ccCalcOffsetPos( elm->pos, targetPos, elm->rot, 1000.0f, 0.0f );
            ccTransPosW2P( elmPosP, elm->pos );
            elm->dirc[2] = ccGetDirc( elmPosP, tposP );
            anm->SetMatrix_PosRotZYX( elm->pos, elm->dirc );
            anm->localtp = elm->transparency;
            anm->Draw();
            elm++;
        }
        break;
    }
    case 4:
    {
        int bDraw;

        worldman->SetActiveLayer( 3 );
        bDraw = _DrawElement();
        worldman->SetActiveLayer( 0 );
        if ( count < 90 )
        {
            if ( ( count & 7 ) == 0 )
            {
                _EntryElement();
            }
        }
        else if ( !bDraw )
        {
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 5:
        OnDraw();
        setTransparency = transparency = 1.0f;
        EndStageEffect( m_stageEff, 0x64000000, 15 );
        actCount = 0;
        actProccess++;
        break;
    case 6:
        if ( count == 15 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            UnlockPlayer();
            EntryCmndTarget();
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss08_b::OnThinkDie
================
*/
void ccBoss08_b::OnThinkDie()
{
    switch ( actProccess )
    {
    case 0:
        float p[4];
        float d[4];
        float offset[4];

        EraseCmndTarget();
        LockPlayer( 0 );
        sceVu0CopyVector( p, pos );
        p[2] += 200.0f;
        ccVu0ClearVector( offset );
        offset[0] = 1500.0f;
        offset[2] = 200.0f;
        sceVu0CopyVector( d, dirc );
        OnMagicCamera( p, d, offset, 2 );
        m_stageEff = ccEntryScreenFlash3( 90, 0x7fff, 1, 0x80ffffff );
        actProccess++;
        break;
    case 1:
        int count;

        count = actCount++;
        if ( condition.hold == 0 && ccMenu->CheckMenuType() == -1 )
        {
            if ( ccCheckFade( m_stageEff ) )
            {
                ccDeleteFade( m_stageEff );
            }
            ccRequestBossStream( ccMenu, 85, 0 );
            OffDraw();
            actProccess++;
        }
        break;
    case 2:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
            OnExit();
            ccDeleteCmnd( this );
        }
        break;
    }
}

/*
================
ccBoss08_b::OnThinkMagic
================
*/
void ccBoss08_b::OnThinkMagic()
{
    switch ( actProccess )
    {
    case 0:
        float cp[4];
        float vp[4];

        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
        {
            ExecPattern( 2, -1, 0, 0 );
            break;
        }
        CalcTargetInfo();
        EraseCmndTarget();
        LockPlayer( 1 );
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 3000 );
        sceVu0CopyVector( vp, targetPos );
        ccCalcOffsetPos( cp, targetPos, targetDirc, 1500.0f, 500.0f );
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        bossCam->SetFreeCamPosView( cp, vp );
        actProccess++;
        break;
    case 1:
        if ( actCount++ == 15 )
        {
            ccItemSkillRequest( this, targetChar, 244, 0 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ == 150 )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( actCount++ == 15 )
        {
            UnlockPlayer();
            EntryCmndTarget();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            ChangeNextPattern();
            actProccess++;
        }
        break;
    }
}

/*
================
ccBoss08_b::OnThinkSetupBarrier
================
*/
void ccBoss08_b::OnThinkSetupBarrier()
{
    switch ( actProccess )
    {
    case 0:
        float p[4];
        float offset[4];
        ccBossParamData *b;

        LockPlayer( 1 );
        EraseCmndTarget();
        sceVu0CopyVector( p, pos );
        p[2] += 200.0f;
        ccVu0ClearVector( offset );
        offset[0] = 2000.0f;
        offset[2] = 200.0f;
        OnMagicCamera( p, dirc, offset, 2 );
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
        sceVu0CopyVector( p, pos );
        p[2] += 450.0f;
        m_bossEff = ccBossEffTransformCreate( p );
        b = ccGetBossParam( 48 );
        b->Exdefense = 3;
        base = &b->base;
        param.real = b->elm;
        actProccess++;
        break;
    case 1:
        if ( m_bossEff && !m_bossEff->m_bEnabled )
        {
            m_bossEff = 0;
            m_bBarriar = 1;
            EndStageEffect( m_stageEff, 0x64000000, 30 );
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ >= 30 )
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

/*
================
ccBoss08_b::OnThinkRandomDrive
================
*/
#ifdef NON_MATCHING // 004af6d0 OnThinkRandomDrive__10ccBoss08_bFv OPEN: 3 of 366 words, register/schedule: the first SpdDown call loads its 5.0 before the zero argument in retail
void ccBoss08_b::OnThinkRandomDrive()
{
    float mat[4][4];
    float offset[4];
    float tposP[4];

    if ( stop || condition.hold )
    {
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        return;
    }
    switch ( actProccess )
    {
    case 0:
        float next;

        if ( bossCam )
        {
            bossCam->lock = 1;
        }
        LockPlayer( 1 );
        moveSpd = 0;
        actProccess++;
        ccVu0ClearVector( m_rdInfo.tpos );
        m_rdInfo.nextDirc = 0;
        m_rdInfo.speed = 0;
        m_rdInfo.proccessCount = 0;
        m_rdInfo.aiCount = 0;
        next = ccGetDirc( centerPosP, posP );
        m_rdInfo.nextDirc = next;
        m_rdInfo.speed = 10.0f;
        ccVu0ClearVector( offset );
        offset[0] = 250.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0RotMatrixZ( mat, mat, next );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( m_rdInfo.tpos, posP, offset );
        ccTransPosP2W( m_rdInfo.tpos, m_rdInfo.tpos );
        break;
    case 1:
        switch ( m_rdInfo.proccessCount )
        {
        case 0:
            ccTransPosW2P( tposP, m_rdInfo.tpos );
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
                m_rdInfo.proccessCount++;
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
                m_rdInfo.proccessCount++;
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
        if ( m_rdInfo.aiCount++ == 2 )
        {
            m_rdInfo.aiCount = 0;
            EntryAfterImage( &m_eaiRD );
        }
        break;
    case 2:
        unsigned int rnd;

        rnd = ccRand() & 0xff;
        if ( rnd < 128 )
        {
            ChangeAction( 0, 1, 0 );
        }
        else if ( rnd < 240 )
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
        UnlockPlayer();
        if ( bossCam )
        {
            bossCam->lock = 0;
        }
        break;
    }
    ccSetDirc( &dirc[2], moveDirc, 256 );
}
#endif

/*
================
ccBoss08_b::_EntryElement
================
*/
void ccBoss08_b::_EntryElement()
{
    float d;
    float tposP[4];
    float sp[4];
    float ep[4];
    float v[4];
    int i;
    int n;
    BODYELEMENT_T *tbl;
    float offset[4];
    float mat[4][4];

    tbl = m_elementTbl;
    d = ccRandF( 3.1415927f );
    ccTransPosW2P( tposP, targetPos );
    for ( i = 0; i < 16; tbl++, i++ )
    {
        if ( tbl->status == 0 )
        {
            n = 1;
            tbl->status = n;
            ccVu0ClearVector( offset );
            sceVu0UnitMatrix( mat );
            offset[0] = 1000.0f;
            sceVu0RotMatrixZ( mat, mat, d );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( sp, tposP, offset );
            sceVu0SubVector( ep, tposP, offset );
            ccVu0ClearVector( offset );
            sceVu0UnitMatrix( mat );
            offset[0] = 133.33333f;
            sceVu0RotMatrixZ( mat, mat, ccGetDirc( sp, ep ) );
            sceVu0RotMatrixZ( mat, mat, -1.5707964f );
            sceVu0ApplyMatrix( v, mat, offset );
            ccTransPosP2W( tbl->sp, sp );
            ccTransPosP2W( tbl->ep, ep );
            sceVu0CopyVector( tbl->pos, tbl->sp );
            sceVu0CopyVector( tbl->v, v );
            tbl->pos[2] += 100.0f;
            tbl->transparency = 0.0f;
            tbl->count = 0;
            break;
        }
    }
}

/*
================
ccBoss08_b::_DrawElement
================
*/
int ccBoss08_b::_DrawElement()
{
    float elmP[4];
    float tpos[4];
    float tposP[4];
    float spP[4];
    float epP[4];
    float elmDirc[4];
    float v[4];
    BODYELEMENT_T *tbl;
    int i;
    int bDraw;
    float t;
    ccAnm *elmAnm;
    int count;
    // the debug info records dist and eai; nothing reads them
    float dist = 0.0f;
    ENTRYAFTERIMAGE_T *eai = 0;

    tbl = m_elementTbl;
    bDraw = 0;
    sceVu0CopyVector( tpos, targetPos );
    ccTransPosW2P( tposP, tpos );
    ccDrawEnv::active->shadowPacket = worldman->shadow;
    ccDrawEnv::active->shadowLength = 3.0f * base->height;
    ccDrawEnv::active->shadowAlpha = 0;
    for ( i = 0; i < 16; tbl++, i++ )
    {
        if ( tbl->status )
        {
            bDraw = 1;
            ccVu0ClearVector( elmDirc );
            ccTransPosW2P( spP, tbl->sp );
            elmDirc[2] = ccGetDirc( spP, tposP );
            elmDirc[0] = -1.5707964f;
            elmAnm = &tbl->anm;
            elmAnm->SetMatrix_PosRotXYZ( tbl->pos, elmDirc );
            elmAnm->localtp = tbl->transparency;
            elmAnm->Draw();
            ccTransPosW2P( elmP, tbl->pos );
            switch ( tbl->status )
            {
            case 1:
                ccTransPosW2P( spP, tbl->sp );
                t = ccGetDist( spP, elmP ) / 1000.0f;
                if ( t >= 1.0f )
                {
                    t = 1.0f;
                    tbl->status++;
                    ccBossSkillDamage( this, targetChar, 29 );
                }
                tbl->transparency = t;
                break;
            case 2:
                ccTransPosW2P( epP, tbl->ep );
                t = 1.0f - ccGetDist( tposP, elmP ) / 1000.0f;
                if ( t <= 0.0f )
                {
                    t = 0.0f;
                    tbl->status = 0;
                }
                tbl->transparency = t;
                break;
            }
            count = tbl->count++;
            if ( !( count & 3 ) )
            {
                sceVu0ScaleVector( v, tbl->v, 0.1f );
                effSmoke( tbl->pos, v, 8.0f, 60, 114, 512, 32 );
            }
            sceVu0AddVector( elmP, elmP, tbl->v );
            ccTransPosP2W( tbl->pos, elmP );
        }
    }
    return bDraw;
}

/*
================
ccBoss08_b::_InitElement
================
*/
void ccBoss08_b::_InitElement()
{
    BODYELEMENT_T *tbl;
    int i;
    ccAnm *a;

    tbl = m_elementTbl;
    for ( i = 0; i < 16; i++ )
    {
        a = &tbl->anm;
        a->SetAnm( anm->anmChunk, 0 );
        a->Animate();
        tbl->status = 0;
        tbl++;
    }
}

/*
================
ccBoss08_b::OnThinkRootDrain
================
*/
void ccBoss08_b::OnThinkRootDrain()
{
    char *anmTbl[3] = { "ANM_ex8natc0", "ANM_ex8nnut0", "ANM_ex8nend0" };
    int count;
    float d;

    count = actCount++;
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 1, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
        {
            ExecPattern( 2, -1, 0, 0 );
            return;
        }
        else
        {
            float tposP[4];

            CalcTargetInfo();
            LockPlayer( 1 );
            EraseCmndTarget();
            m_anmRootL->SetAnm( ccsc, "ANM_ex8natc4", 0 );
            m_rootTransparency = 0.0f;
            m_rootAnmStatus = 0;
            sceVu0CopyVector( m_oldPos, pos );
            ccTransPosW2P( tposP, targetPos );
            d = ccGetDirc( tposP, centerPosP );
            ccCalcOffsetPos( actPos, targetPos, d, 1500.0f, 0.0f );
            actCount = 0;
            actProccess++;
        }
        break;
    case 1:
    {
        float tposP[4];

        moveSpd = 100.0f;
        ccTransPosW2P( tposP, actPos );
        dirc[2] = moveDirc = ccGetDirc( posP, tposP );
        if ( ccGetDist( posP, tposP ) <= 120.0f )
        {
            moveSpd = 0.0f;
            actCount = 0;
            actProccess++;
        }
        if ( !( count & 1 ) )
        {
            EntryAfterImage( 0 );
        }
        break;
    }
    case 2:
        if ( count >= 60 )
        {
            float tposP[4];
            float cp[4];
            float vp[4];
            float d;

            sceVu0CopyVector( pos, actPos );
            ccTransPosW2P( posP, pos );
            ccTransPosW2P( tposP, targetPos );
            d = ccGetDirc( posP, tposP );
            ccCalcOffsetPos( cp, pos, d, 1000.0f, 50.0f );
            ccCalcOffsetPos( vp, cp, d, -100.0f, 0.0f );
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            bossCam->SetFreeCamPosView( cp, vp );
            moveSpd = 0.0f;
            dirc[2] = centerDirc;
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        dirc[2] = centerDirc;
        if ( anm->frameNow == 1 )
        {
            anm->SetAnm( ccsc, anmTbl[0], 0 );
            actProccess++;
        }
        break;
    case 4:
        if ( anm->frameNow == 29 )
        {
            float d[4];
            float v[4];
            int i;

            ccVu0ClearVector( d );
            d[1] = DEG2RAD( -16384 );
            effRadiateSomething( pos, d, 45.0f, 4, 4 );
            for ( i = 0; i < 4; i++ )
            {
                ccVu0ClearVector( v );
                v[2] = 2.5f * PI * i;
                effSmoke( pos, v, 8.0f, 60, 114, 512, 32 );
            }
            ccVu0ClearVector( v );
            v[0] = v[1] = 30.0f;
            v[2] = 50.0f;
            bossCam->QuakeCam( v );
        }
        if ( anmStatus )
        {
            anm->SetAnm( ccsc, anmTbl[1], 0 );
            SetupRoot();
            cameraGetPos( m_camPos, camID );
            cameraGetView( m_camView, camID );
            actCount = 0;
            actProccess++;
        }
        break;
    case 5:
        if ( !( count & 7 ) )
        {
            int index;

            index = EntryRoot();
            if ( index == -1 )
            {
                m_rootTransparency = 1.0f;
            }
        }
        if ( count >= 15 && count <= 40 )
        {
            float v[4];
            float cp[4];
            float vp[4];

            if ( count == 15 )
            {
                ccSetBossBlurFunc( bossBlur, boss08BBlurParamCB );
            }
            else if ( count == 40 )
            {
                ccSetBossBlurFunc( bossBlur, 0 );
                actCount = 0;
                actProccess++;
                break;
            }
            ccVu0ClearVector( v );
            ccCalcOffsetPos( v, v, targetDirc, 50.0f, 0.0f );
            sceVu0CopyVector( vp, bossCam->CamView );
            ccTransPosW2P( vp, vp );
            sceVu0AddVector( vp, vp, v );
            ccTransPosP2W( vp, vp );
            sceVu0CopyVector( cp, bossCam->CamPos );
            ccTransPosW2P( cp, cp );
            sceVu0AddVector( cp, cp, v );
            ccTransPosP2W( cp, cp );
            ccVu0ClearVector( actDirc );
            bossCam->SetFreeCamPosView( cp, vp );
        }
        break;
    case 6:
    {
        if ( count >= 60 )
        {
            float cp[4];
            float vp[4];
            float v[4];
            float cpP[4];
            float vpP[4];
            float d;

            if ( count == 60 )
            {
                sceVu0CopyVector( cp, bossCam->CamPos );
                ccCalcOffsetPos( actPos, pos, targetDirc, 800.0f, cp[2] );
                actDirc[2] = targetDirc;
                ccTransPosW2P( cpP, cp );
                ccTransPosW2P( vpP, actPos );
                actDirc[0] = ccGetDist( cpP, vpP );
            }
            sceVu0CopyVector( vp, actPos );
            d = 0.017453292f + actDirc[2];
            if ( d > PI )
            {
                d -= PI * 2;
            }
            actDirc[2] = d;
            ccVu0ClearVector( v );
            actDirc[0] += 70.0f / 3.0f;
            ccCalcOffsetPos( cp, actPos, d, actDirc[0], 0.0f );
            bossCam->SetFreeCamPosView( cp, vp );
        }
        if ( m_rootAnmStatus && count == 90 )
        {
            m_bossEff = ccBossEffRootDrainCreate( targetPos );
            sceVu0CopyVector( m_camPos, bossCam->CamPos );
            sceVu0CopyVector( m_camView, bossCam->CamView );
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 7:
    {
        float oldcpP[4];
        float oldvpP[4];
        float v[4];
        float cp[4];

        if ( m_bossEff )
        {
            if ( !m_bossEff->m_bEnabled )
            {
                m_bossEff = 0;
            }
            else if ( count >= 45 && count <= 95 && count % 5 == 0 )
            {
                condition.drainHP = 100;
                condition.drainSP = 100;
                ccBossSkillDamage( this, targetChar, 57 );
                condition.drainHP = 0;
                condition.drainSP = 0;
                if ( checkPartyAnnihilation() || compulsionGameOver )
                {
                    int i;
                    ccBoss08Root *roots;

                    roots = m_rootTbl;
                    for ( i = 0; i < 5; i++ )
                    {
                        roots[i].OnExit();
                    }
                    goto end; // the drain is over: leave as case 8 does
                }
            }
        }
        ccTransPosW2P( oldcpP, m_camPos );
        ccTransPosW2P( oldvpP, m_camView );
        d = ccGetDirc( oldvpP, oldcpP );
        ccVu0ClearVector( v );
        ccCalcOffsetPos( v, v, d, 10.0f / 3.0f, 0.0f );
        sceVu0CopyVector( cp, bossCam->CamPos );
        ccTransPosW2P( cp, cp );
        cp[2] += 5.0f / 3.0f;
        ccTransPosP2W( cp, cp );
        if ( bossCam->ResetFlg == 5 )
        {
            sceVu0CopyVector( bossCam->CamPos, cp );
        }
        if ( !m_bossEff )
        {
            int i;
            float t;
            ccBoss08Root *roots;

            roots = m_rootTbl;
            for ( i = 0; i < 5; i++ )
            {
                t = roots[i].transparency;
                t -= 1.0f / 30.0f;
                if ( t <= 0.0f )
                {
                    t = 0.0f;
                    roots[i].OnExit();
                }
                roots[i].setTransparency = roots[i].transparency = t;
            }
            t = m_rootTransparency;
            t -= 1.0f / 30.0f;
            if ( t <= 0.0f )
            {
                t = 0.0f;
            }
            if ( t > 0.0f )
            {
                actCount = 0;
            }
            if ( t == 0.0f && count == 45 )
            {
                float cp[4];
                float vp[4];

                actCount = 0;
                actProccess++;
                d = targetDirc;
                ccCalcOffsetPos( cp, pos, d, 1000.0f, 50.0f );
                ccCalcOffsetPos( vp, pos, targetDirc, 0.0f, 200.0f );
                bossCam->SetFreeCamPosView( cp, vp );
            }
            m_rootTransparency = t;
        }
        break;
    }
    case 8:
        if ( count == 30 )
        {
            anm->SetAnm( ccsc, anmTbl[2], 0 );
        }
        if ( anmStatus )
        {
        end:
            UnlockPlayer();
            EntryCmndTarget();
            if ( bossCam )
            {
                bossCam->SetMode( 6, 0.0f, 0, 0 );
            }
            ChangeNextPattern();
        }
        break;
    }
    if ( m_rootTransparency > 0.0f )
    {
        m_rootAnmStatus = m_anmRootL->AnimateForward();
        m_anmRootL->SetTransMatrix( targetPos );
        m_anmRootL->localtp = m_rootTransparency;
        m_anmRootL->Draw();
    }
}

/*
================
ccBoss08_b::SetupRoot
================
*/
void ccBoss08_b::SetupRoot()
{
    float tposP[4];
    float mat[4][4];
    float mat2[4][4];
    float offset[4];
    float rndOffset[4];
    float rp[4];
    float dist;
    int i;
    ccBoss08Root *roots;

    ccTransPosW2P( tposP, targetPos );
    dist = ccGetDist( posP, tposP );
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixZ( mat, mat, targetDirc );
    sceVu0RotMatrixZ( mat2, mat, -1.5707964f );
    roots = m_rootTbl;
    for ( i = 0; i < 5; i++ )
    {
        ccVu0ClearVector( offset );
        offset[0] = dist * ( i + 1 ) / 6.0f;
        sceVu0ApplyMatrix( offset, mat, offset );
        ccVu0ClearVector( rndOffset );
        rndOffset[0] = ccRandF( 100.0f );
        sceVu0ApplyMatrix( rndOffset, mat2, rndOffset );
        sceVu0AddVector( offset, offset, rndOffset );
        sceVu0AddVector( rp, posP, offset );
        ccTransPosP2W( rp, rp );
        sceVu0CopyVector( roots[i].pos, rp );
        sceVu0CopyVector( roots[i].dirc, dirc );
    }
}

/*
================
ccBoss08_b::EntryRoot
================
*/
int ccBoss08_b::EntryRoot()
{
    int index;
    int i;
    ccBoss08Root *roots;

    roots = m_rootTbl;
    index = -1;
    for ( i = 0; i < 5; i++ )
    {
        if ( roots[i].CheckExit() )
        {
            index = i;
            break;
        }
    }
    if ( index == -1 )
    {
        return -1;
    }
    roots[index].Order( 3 );
    return index;
}

/*
================
ccBoss08Root::ccBoss08Root
================
*/
ccBoss08Root::ccBoss08Root()
{
    SetBaseParam( ccGetBossParam( 8 ), &param );
    if ( ccRand() & 1 )
    {
        actAnmTbl = boss08RootAnmTblA;
    }
    else
    {
        actAnmTbl = boss08RootAnmTblB;
    }
    ccsc = ccStream::GetCCSAdrs( "x81" );
    anm = new ccAnm;
    anm->frameSpd = 512;
    OffBodyHit();
    OnDraw();
    OnExit();
    m_quakeTime = 0;
}

/*
================
ccBoss08Root::~ccBoss08Root
================
*/
ccBoss08Root::~ccBoss08Root()
{
    delete anm;
    anm = 0;
}

/*
================
ccBoss08Root::Order
================
*/
void ccBoss08Root::Order( int order )
{
    setTransparency = transparency = 1.0f;
    OffExit();
    ChangeAction( order, 3, 4 );
}

/*
================
ccBoss08Root::Think
================
*/
void ccBoss08Root::Think()
{
    float d[4];
    float t;

    switch ( actNum )
    {
    case 3:
        if ( anmStatus )
        {
            m_quakeTime = 30;
            ccVu0ClearVector( d );
            d[1] = DEG2RAD( -16384 );
            effRadiateSomething( pos, d, 45.0f, 4, 4 );
            ChangeAction( 0, 3, 4 );
        }
        break;
    case 14:
        t = transparency;
        t -= 1.0f / 15.0f;
        if ( t <= 0.0f )
        {
            t = 0.0f;
            OnExit();
        }
        setTransparency = transparency = t;
        break;
    }
}

/*
================
ccBoss08Root::PreDrawAnm
================
*/
void ccBoss08Root::PreDrawAnm()
{
    float s[4] = { 1.5f, 1.5f, 1.5f, 1.0f };

    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale( pos, dirc, s );
}


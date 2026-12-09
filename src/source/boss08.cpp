// boss08.cpp -- ccBoss08: the eighth phase boss and its seeds

#include "source/boss08.h"
#include "source/areab0.h"
#include "source/boss02.h"
#include "source/boss08_b.h"
#include "source/boss08_c.h"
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

// invented names: take a character's position and direction
inline void ccBoss08::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

inline void ccBoss08::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
}

// invented name: how many seeds the next scattering sows (retail finishes the
// index step before the store)
inline void ccBoss08::_SetEntrySeedNum( int num )
{
    m_entrySeedNum = num;
}

// invented name: one of the two damage actions, by the frame count (retail
// zero-extends the byte it gets)
static inline unsigned char ccGetDmgActNum()
{
    return ( ccSys->count & 1 ) ? 1 : 2;
}

// invented name: starts a hop of 1000 along d from where the boss stands
inline void ccBoss08::_SetJump( float d )
{
    float p[4];

    sceVu0CopyVector( m_jumpData.sp, pos );
    ccTransPosW2P( p, pos );
    p[0] += 1000.0f * cosf( d );
    p[1] += 1000.0f * sinf( d );
    ccTransPosP2W( m_jumpData.ep, p );
    ccTransPosW2P( p, pos );
    p[0] += 500.0f * cosf( d );
    p[1] += 500.0f * sinf( d );
    ccTransPosP2W( m_jumpData.cp, p );
    m_jumpData.cp[2] += 1000.0f;
    m_jumpData.time = 0;
}

// invented name: throws num of the seeds that are out of play
inline void ccBoss08::_ShotSeed( int num )
{
    ccBoss08Seed *s;
    int n;
    int i;

    s = m_seedTbl;
    for ( n = 0; n < num; n++ )
    {
        for ( i = 0; i < 8; i++ )
        {
            if ( s[i].CheckExit() )
            {
                s[i].Order( 3 );
                break;
            }
        }
    }
}

// invented name: makes the seeds in play targets again
inline void ccBoss08::_EntrySeedTargets()
{
    ccBoss08Seed *s;
    int i;

    s = m_seedTbl;
    for ( i = 0; i < 8; i++ )
    {
        if ( !s->CheckExit() )
        {
            s->EntryCmndTarget();
        }
        s++;
    }
}

// invented name: a point on the cubic Bezier curve p0..p3 at t
static inline void ccCalcBezier( float *p, float *p0, float *p1, float *p2,
                                 float *p3, float t )
{
    float s = 1.0f - t;
    float b0 = s * s * s;
    float b1 = 3.0f * s * s * t;
    float b2 = 3.0f * s * t * t;
    float b3 = t * t * t;

    p[0] = p0[0] * b0 + p1[0] * b1 + p2[0] * b2 + p3[0] * b3;
    p[1] = p0[1] * b0 + p1[1] * b1 + p2[1] * b2 + p3[1] * b3;
    p[2] = p0[2] * b0 + p1[2] * b1 + p2[2] * b2 + p3[2] * b3;
    p[3] = 1.0f;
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

// invented name: takes the seeds in play off the target list
inline void ccBoss08::_EraseSeedTargets()
{
    ccBoss08Seed *s;
    int i;

    s = m_seedTbl;
    for ( i = 0; i < 8; i++ )
    {
        if ( !s->CheckExit() )
        {
            s->EraseCmndTarget();
        }
        s++;
    }
}

// invented name: whether the menu lock asked for is n
inline int ccBoss08Seed::_IsReserveForbidMenu( int n )
{
    if ( bReserveForbidMenu == n )
    {
        return 1;
    }
    return 0;
}

// invented names: ccSprite inlines retail expands (as in sysdebug.cpp)
static inline void SetFontPos( ccFont *f, int x, int y )
{
    f->dx = x;
    f->dy = y;
}

static inline void SetFontRGB( ccFont *f, unsigned long col )
{
    f->color[0][0] = ( col & 0xff ) | ( col & 0xff00 ) << 24;
    f->color[0][1] = ( f->color[0][1] & 0xffffffff00000000 ) |
                     ( col & 0xff0000 ) >> 16;
}

static inline void SetFontColor( ccFont *f, int idx )
{
    SetFontRGB( f, ccSpriteColorTable[idx] );
}

// invented name: throws the seed along r at speed v and gives it a spin from
// the random number
inline void ccBoss08Seed::_SetShotMove( float *r, float v, int rnd )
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

// invented name: counts down to the next blink
inline int ccBoss08Seed::_CountBlink()
{
    if ( m_blinkTime )
    {
        if ( --m_blinkTime <= 0 )
        {
            m_blinkTime = 0;
            return 1;
        }
    }
    return 0;
}

ccBoss08 *ccBoss08::cmn_thisPtr;

static char *boss08AnmTbl[22] =
{
    "ANM_ex8nut1", 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, "ANM_ex8aatc0",
};

static char *boss08SeedAnmTbl[19] =
{
    "ANM_ex8aseed", 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0,
};

// the pattern table: see ccBoss08::ExecPatternIndex for the codes
static int boss08ActNormalTbl[15] =
{
    2, 60, 3, 15, 8, 2, 150, 14,
    2, 150, 1, 15, 8, 3, -1,
};

/*
================
ccThBoss08Delete
================
*/
#ifdef NON_MATCHING // 004a6910 ccThBoss08Delete__FPv
static void ccThBoss08Delete( void *bs )
{
    delete (ccBoss08 *)bs;
}
#endif

/*
================
ccThBoss08
================
*/
#ifdef NON_MATCHING // 004a6950 ccThBoss08__FP6ccTscb
void ccThBoss08( ccTscb *tscb )
{
    ccBoss08 *bs;

    tscb->name = "Boss08";
    bs = new ccBoss08;
    tscb->func = ccThBoss08Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do
    {
        tscb->Breath( 1 );
        bs->Main();
    } while ( !bs->CheckExit() );
    ccMenu->forbid = 0;
    ccMenu->forbidChatExcept = 0;
    scFadeDef->EntryFlash( 30, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
    delete bs;
    ccThBoss08b_Main( tscb );
    ccMenu->forbid = 0;
    ccMenu->forbidChatExcept = 0;
    worldman->SetLastStage();
    ccThBoss08c_Main( tscb );
    tscb->param[0] = 1;
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}
#endif

/*
================
ccBoss08::ccBoss08
================
*/
#ifdef NON_MATCHING // 004a6ac0 __ct__8ccBoss08Fv
ccBoss08::ccBoss08()
{
    int i;
    ccBoss08Seed *s;

    SetBaseParam( ccGetBossParam( 7 ), &param );
    actAnmTbl = boss08AnmTbl;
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
    anm = new ccAnm;
    ChangeAction( 0, 0, 4 );
    ccEntryCmnd( this );
    InitCenterPos();
    InitAfterImage( anm, 30 );
    InitBossEffect( 128 );
    InitStageEffect();
    m_scale = 1.0f;
    m_dmgCount = 0;
    m_preFlash = 0;
    m_effFlash = 0;
    ccVu0ClearVector( m_vibeOffset );
    _ChangeVibeType( 0 );
    m_blinkStatus = 0;
    m_pauseCntDownFlag = 0;
    m_deadFlag = 0;
    m_entrySeedNum = 1;
    cmn_thisPtr = this;
    SetPatternMode( 0 );
    s = m_seedTbl;
    for ( i = 0; i < 8; i++ )
    {
        s->SetMaster( this, i );
        s++;
    }
}
#endif

/*
================
ccBoss08::~ccBoss08
================
*/
#ifdef NON_MATCHING // 004a6e80 __dt__8ccBoss08Fv
ccBoss08::~ccBoss08()
{
    delete anm;
}
#endif

/*
================
ccBoss08::Main
================
*/
#ifdef NON_MATCHING // 004a6f40 Main__8ccBoss08Fv
void ccBoss08::Main()
{
    ccBoss::Main();
    condition.hold = 0;
}
#endif

/*
================
ccBoss08::Slave
================
*/
#ifdef NON_MATCHING // 004a6f70 Slave__8ccBoss08Fv
void ccBoss08::Slave()
{
    ccBoss08Seed *s;
    int num;

    s = m_seedTbl;
    num = 8;
    while ( num-- )
    {
        if ( !s->CheckExit() )
        {
            s->Main();
        }
        s++;
    }
}
#endif

/*
================
ccBoss08::Affect
================
*/
#ifdef NON_MATCHING // 004a7010 Affect__8ccBoss08Fv
void ccBoss08::Affect()
{
    short hp;
    short mhp;
    short p0;
    ccBoss08Seed *s;
    int i;

    if ( actForbid != 2 && !lockPlayer )
    {
        hp = HP;
        mhp = maxHP;
        p0 = affectParam[0];
        switch ( affectType )
        {
        case 1:
        case 3:
            if ( !checkPartyAnnihilation() && !compulsionGameOver )
            {
                ccEntryFlyFontNew( 2, p0, pos, this, 1.0f, 1.0f );
                ccHitMarkDisp( this, affectPerson );
                hp -= p0;
                if ( hp <= 0 )
                {
                    hp = 0;
                    m_pauseCntDownFlag = 1;
                    s = m_seedTbl;
                    for ( i = 0; i < 8; i++ )
                    {
                        if ( !s->CheckExit() )
                        {
                            s->ChangeAction( 14, 2, 4 );
                        }
                        s++;
                    }
                    ChangeAction( 14, 2, 4 );
                }
                else
                {
                    if ( m_preFlash == 0 )
                    {
                        m_dmgCount++;
                    }
                    if ( affectType == 1 )
                    {
                        ChangeAction( ccGetDmgActNum(), 0, 4 );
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
ccBoss08::Think
================
*/
#ifdef NON_MATCHING // 004a7340 Think__8ccBoss08Fv
void ccBoss08::Think()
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
        OnThinkFlash();
        break;
    case 4:
        OnThinkPollen();
        break;
    case 5:
        OnThinkBodyPress();
        break;
    case 6:
        OnThinkWave();
        break;
    case 14:
        OnThinkDie();
        break;
    case 20:
        OnThinkMagic();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 21:
        OnThinkSeed();
        break;
    default:
        ChangeAction( 0, 1, 4 );
        break;
    }
}
#endif

/*
================
ccBoss08::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 004a74a0 PreDrawAnm__8ccBoss08Fv
void ccBoss08::PreDrawAnm()
{
    float ms;
    float p[4];
    float s[4];
    int change;
    int blink;

    anmStatus = anm->AnimateForward();
    blink = m_blinkStatus;
    if ( blink )
    {
        ccDrawEnv::active->SetFogBlend( m_blend, m_blendColor );
        change = 0;
        m_blend += m_blendSpd;
        if ( m_blend > 100.0f )
        {
            change = 1;
            m_blend = 100.0f;
            m_blendSpd = -1.0f * ( 100.0f - m_baseBlend ) / m_blinkInterval;
        }
        if ( m_blend < m_baseBlend )
        {
            change = 1;
            m_blend = m_baseBlend;
            m_blendSpd = ( 100.0f - m_baseBlend ) / m_blinkInterval;
        }
        if ( change )
        {
            m_blinkInterval = 30.0f * m_blinkCount / m_blinkTime;
        }
        if ( --m_blinkCount < 0 )
        {
            m_blinkCount = 0;
        }
        m_baseBlend += 80.0f / m_blinkTime;
        if ( m_baseBlend > 80.0f )
        {
            m_baseBlend = 80.0f;
            m_blinkStatus = 0;
        }
    }
    if ( m_vibeChanged )
    {
        m_scale += 0.016666668f;
        switch ( m_vibeType )
        {
        case 0:
            ms = 1.0f;
            m_vibeChanged = 0;
            break;
        case 1:
            ms = 1.5f;
            break;
        case 2:
            ms = 2.0f;
            break;
        case 3:
            ms = 2.5f;
            break;
        default:
            ccASSERT( 0 );
            break;
        }
        if ( m_scale > ms )
        {
            m_scale = ms;
            m_vibeChanged = 0;
        }
    }
    sceVu0AddVector( p, m_vibeOffset, pos );
    if ( m_scale > 1.0f )
    {
        p[2] -= 100.0f * m_scale;
    }
    s[0] = s[1] = s[2] = m_scale;
    s[3] = 1.0f;
    anm->SetMatrix_PosRotZYXScale( p, dirc, s );
}
#endif

/*
================
ccBoss08::SendMessage
================
*/
#ifdef NON_MATCHING // 004a78b0 SendMessage__8ccBoss08FP12ccBoss08Seedi
void ccBoss08::SendMessage( ccBoss08Seed *seedPtr, int msg )
{
    ccBoss08Seed *s;
    float posP[4];
    float tposP[4];
    float targetRange;
    int i;

    switch ( msg )
    {
    case 0:
        s = m_seedTbl;
        targetRange = ccGetBossSkillParam( 31 )->targetRange;
        sceVu0CopyVector( posP, seedPtr->posP );
        for ( i = 0; i < 8; i++ )
        {
            if ( s != seedPtr )
            {
                sceVu0CopyVector( tposP, s->posP );
                if ( ccGetDist( posP, tposP ) <= targetRange && !s->m_explodeFlag )
                {
                    s->Order( 5 );
                }
            }
            s++;
        }
        break;
    }
}
#endif

/*
================
ccBoss08::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 004a79c0 ExecPatternIndex__8ccBoss08FPii
int ccBoss08::ExecPatternIndex( int *_patTbl, int _index )
{
    int index;
    int pattern;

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
    switch ( pattern )
    {
    case 15:
        _SetEntrySeedNum( _patTbl[index++] );
        ChangeAction( 21, 3, 4 );
        break;
    case 14:
        m_pauseCntDownFlag = 1;
        ChangeAction( 20, 3, 4 );
        break;
    case 1:
        ChangeAction( 6, 3, 4 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( _patTbl, _index );
        break;
    }
    return index;
}
#endif

/*
================
ccBoss08::SetPatternMode
================
*/
#ifdef NON_MATCHING // 004a7b10 SetPatternMode__8ccBoss08Fi
void ccBoss08::SetPatternMode( int mode )
{
    int *tbl = 0;

    switch ( mode )
    {
    case 0:
        tbl = boss08ActNormalTbl;
        break;
    }
    SetPatternTbl( tbl );
    m_patMode = mode;
    patIndex = ExecPatternIndex( tbl, 0 );
}
#endif

/*
================
ccBoss08::OnMagicCamera
================
*/
#ifdef NON_MATCHING // 004a7bc0 OnMagicCamera__8ccBoss08FPfPfPfi
void ccBoss08::OnMagicCamera( float *vp, float *d, float *offset, int id )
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
ccBoss08::OnThinkNeutral
================
*/
#ifdef NON_MATCHING // 004a7d40 OnThinkNeutral__8ccBoss08Fv
void ccBoss08::OnThinkNeutral()
{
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
ccBoss08::ChangeNextPattern
================
*/
#ifdef NON_MATCHING // 004a7e80 ChangeNextPattern__8ccBoss08Fv
void ccBoss08::ChangeNextPattern()
{
    m_pauseCntDownFlag = 0;
    ccBoss::ChangeNextPattern();
}
#endif

/*
================
ccBoss08::OnThinkDmg
================
*/
#ifdef NON_MATCHING // 004a7eb0 OnThinkDmg__8ccBoss08Fv
void ccBoss08::OnThinkDmg()
{
    ChangeAction( 0, 0, 0 );
}
#endif

/*
================
_calcJumpPos
================
*/
#ifdef NON_MATCHING // 004a7ef0 _calcJumpPos__FPfP10ccJumpData
static void _calcJumpPos( float *pos, ccJumpData *d )
{
    float t;
    float b[4];
    float T;
    float TT;
    float tt;
    float m[4][4];

    t = d->time;
    T = 1.0f - t;
    TT = T * T;
    tt = t * t;
    b[0] = TT * T;
    b[1] = 3.0f * TT * t;
    b[2] = 3.0f * T * tt;
    b[3] = t * tt;
    ccTransPosW2P( m[0], d->sp );
    ccTransPosW2P( m[1], d->cp );
    ccTransPosW2P( m[2], d->cp );
    ccTransPosW2P( m[3], d->ep );
    sceVu0ApplyMatrix( pos, m, b );
    ccTransPosP2W( pos, pos );
    pos[3] = 1.0f;
}
#endif

/*
================
ccBoss08::WaveFuncCB
================
*/
#ifdef NON_MATCHING // 004a7fe0 WaveFuncCB__8ccBoss08FP5ccAnmPf
void ccBoss08::WaveFuncCB( ccAnm *anm, float *pos )
{
    ccBossCam *cam;
    float v[4];

    if ( anm->frameNow == 8 )
    {
        ccBossSkillDamage( cmn_thisPtr, pos, 27 );
        cam = ccIBossEff::cmn_bossCam;
        if ( cam )
        {
            v[0] = 35.0f;
            v[1] = 25.0f;
            v[2] = 50.0f;
            v[3] = 1.0f;
            cam->QuakeCam( v );
        }
    }
}
#endif

/*
================
ccBoss08::OnThinkWave
================
*/
#ifdef NON_MATCHING // 004a8050 OnThinkWave__8ccBoss08Fv
void ccBoss08::OnThinkWave()
{
    dirc[2] = moveDirc;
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
            float d;

            CalcTargetInfo();
            EraseCmndTarget();
            d = centerDirc + 2.0943952f;
            if ( d > PI )
            {
                d -= PI * 2;
            }
            moveDirc = d;
            _SetJump( d );
            actProccess++;
        }
        break;
    case 1:
    case 2:
    case 3:
        m_jumpData.time += 0.04f;
        if ( m_jumpData.time >= 1.0f )
        {
            float d;

            d = moveDirc + 2.0943952f;
            if ( d > PI )
            {
                d -= PI * 2;
            }
            moveDirc = d;
            _SetJump( d );
            ccBossEffWaveShockCreate( pos, dirc, 1.0f );
            ccBossEffWaveCreate( pos, WaveFuncCB );
            actProccess++;
        }
        _calcJumpPos( pos, &m_jumpData );
        break;
    case 4:
        EntryCmndTarget();
        ChangeNextPattern();
        break;
    }
}
#endif

/*
================
ccBoss08::OnThinkEscape
================
*/
#ifdef NON_MATCHING // 004a8580 OnThinkEscape__8ccBoss08Fv
void ccBoss08::OnThinkEscape()
{
    float md;
    float d;
    int cnt;

    cnt = actCount++;
    moveSpd = 20.0f;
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
        if ( cnt == 90 )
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
ccBoss08::OnThinkSeed
================
*/
#ifdef NON_MATCHING // 004a8830 OnThinkSeed__8ccBoss08Fv
void ccBoss08::OnThinkSeed()
{
    int count;

    if ( anm->frameNow >= 50 )
    {
        count = actCount++;
        if ( count & 1 )
        {
            _ShotSeed( 1 );
            if ( actProccess == 0 )
            {
                ccParticleGeneratorParam *gen;
                ccParticleForceFieldParam *ff;
                float p[4];
                ccParticleGenerator *gp;

                gen = g_seedShotSmokeGen;
                ff = g_seedShotSmokeFF;
                sceVu0CopyVector( p, pos );
                p[2] += 500.0f;
                // the second field is the one after the first: retail steps ff here
                gp = new ccParticleGenerator( gen, ff++, ff, 0, 0 );
                if ( gp )
                {
                    sceVu0CopyVector( gp->pos, p );
                    gp->distSW = 0;
                    startParticleGenerator( gp );
                }
            }
            actProccess++;
        }
        if ( actProccess >= 3 && anmStatus )
        {
            ChangeNextPattern();
        }
    }
}
#endif

/*
================
ccBoss08::OnThinkFlash
================
*/
#ifdef NON_MATCHING // 004a8a70 OnThinkFlash__8ccBoss08Fv
void ccBoss08::OnThinkFlash()
{
    float gp[4];
    float vp[4];
    float p[4];
    float rp[4];
    float fp[4];
    int id;
    int i;
    ccChar *ch;
    float tposP[4];

    switch ( actProccess )
    {
    case 0:
        if ( stop || condition.hold )
        {
            return;
        }
        gp[0] = 5.0f;
        gp[1] = 1.0f;
        gp[2] = 500.0f;
        gp[3] = 0;
        vp[0] = 10.0f;
        vp[1] = 0.5f;
        vp[2] = 100.0f;
        vp[3] = 1.0f;
        rp[0] = 100.0f;
        rp[1] = 20.0f;
        rp[2] = 500.0f;
        rp[3] = 0.5f;
        fp[0] = 15.0f;
        fp[1] = 30.0f;
        fp[2] = 15.0f;
        fp[3] = 1.0f;
        sceVu0CopyVector( p, pos );
        id = ccBossEffEnergyGrowCreate( p, gp, vp, rp, fp, -1, 139 );
        m_effFlash = ccGetBossEffAdrs( id );
        LockPlayer( 0 );
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
        _BeginBlink( 300, 0xffffff );
        ccDeleteCmnd( this );
        actProccess++;
        break;
    case 1:
        if ( !m_blinkStatus )
        {
            m_effFlash->m_bEnabled = 0;
            UnlockPlayer();
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            ccBossEffFinalPhotonFlashCreate( pos );
            scFadeDef->EntryFlash3( 30, 15, 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f,
                                    384.0f );
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ch )
                {
                    sceVu0CopyVector( tposP, ch->posP );
                    if ( ccGetDist( posP, tposP ) < 500.0f )
                    {
                        ch->EntryAffect( this, 1, 0, 0, 0 );
                    }
                }
            }
            EntryCmndTarget();
            _EntrySeedTargets();
            _ChangeVibeType( 0 );
            ChangeAction( 0, 1, 4 );
        }
        break;
    }
}
#endif

/*
================
ccBoss08::OnThinkPollen
================
*/
#ifdef NON_MATCHING // 004a8de0 OnThinkPollen__8ccBoss08Fv
void ccBoss08::OnThinkPollen()
{
    float tpos[4];
    float sp[4];

    sceVu0CopyVector( tpos, targetPos );
    switch ( actProccess )
    {
    case 0:
        sceVu0CopyVector( sp, pos );
        sp[2] = 500.0f;
        ccBossEffPollenCreate( sp );
        actProccess++;
        break;
    case 1:
        if ( actCount++ == 30 )
        {
            if ( ccCheckTarget( targetChar ) )
            {
                ccSkillRequest( this, targetChar, 157 );
            }
            ChangeAction( 0, 1, 4 );
        }
        break;
    }
}
#endif

/*
================
ccBoss08::OnThinkBodyPress
================
*/
#ifdef NON_MATCHING // 004a8ee0 OnThinkBodyPress__8ccBoss08Fv
void ccBoss08::OnThinkBodyPress()
{
    float tpos[4];
    float offset[4];
    float mat[4][4];
    float param[4];
    float p1[4];
    float p2[4];

    ccVu0ClearVector( offset );
    sceVu0UnitMatrix( mat );
    sceVu0CopyVector( tpos, targetPos );
    if ( ccCheckTarget( targetChar ) )
    {
        targetChar->EntryAffect( this, 5, 30000, 0, 0 );
    }
    switch ( actProccess )
    {
    case 0:
        if ( anmStatus || anm->frameNow == 0 )
        {
            _InitPress();
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            actProccess++;
        }
        break;
    case 1:
        if ( targetDist < 50.0f )
        {
            if ( ccCheckTarget( targetChar ) )
            {
                targetChar->EntryAffect( this, 1, 0, 0, 0 );
            }
            sceVu0CopyVector( pos, tpos );
            param[0] = 1.0f;
            param[1] = 0.3f;
            param[2] = 20.0f;
            ccBossEffAutoSamonRingCreate( tpos, dirc, param, 203 );
        }
        else
        {
            sceVu0CopyVector( p1, m_prevPressPos );
            sceVu0CopyVector( p2, tpos );
            p1[2] += 500.0f;
            p2[2] += 500.0f;
            ccCalcBezier( pos, m_prevPressPos, p1, p2, tpos, m_splineTime );
            ccTransPosW2P( posP, pos );
            CalcTargetInfo();
            m_splineTime += 0.03f;
        }
        break;
    }
}
#endif

/*
================
ccBoss08::OnThinkDie
================
*/
#ifdef NON_MATCHING // 004a91f0 OnThinkDie__8ccBoss08Fv
void ccBoss08::OnThinkDie()
{
    float p[4];
    float d[4];
    float offset[4];
    int count;
    float cp[4];

    switch ( actProccess )
    {
    case 0:
        EraseCmndTarget();
        _EraseSeedTargets();
        LockPlayer( 0 );
        m_bossEff = ccGetBossEffAdrs( ccBossEffDeadCreate( pos, 0, 0 ) );
        dirc[2] = centerDirc;
        sceVu0CopyVector( p, pos );
        sceVu0CopyVector( d, dirc );
        ccVu0ClearVector( offset );
        offset[0] = 2000.0f;
        offset[2] = 50.0f;
        p[2] = 200.0f;
        OnMagicCamera( p, d, offset, 3 );
        m_pauseCntDownFlag = 1;
        m_stageEff = -1;
        actProccess++;
        break;
    case 1:
        count = actCount++;
        if ( count >= 60 )
        {
            cameraGetPos( cp, camID );
            ccCalcOffsetPos( cp, cp, centerDirc, 10.0f, 0.0f );
            cameraSetPos( cp, camID );
        }
        if ( count == 150 )
        {
            m_stageEff = scFadeDef->EntryFlash3( 90, 3000, 1, 0x80ffffff, 0.0f,
                                                 0.0f, 512.0f, 384.0f );
        }
        if ( m_bossEff && !m_bossEff->m_bEnabled )
        {
            m_bossEff = 0;
        }
        if ( count >= 250 )
        {
            scFadeDef->DeleteFade( m_stageEff );
            ccRequestBossStream( ccMenu, 100, 512 );
            OffDraw();
            actProccess++;
        }
        break;
    case 2:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            OnExit();
            ccDeleteCmnd( this );
            if ( bossCam )
            {
                changeCamera( 2 );
            }
            else
            {
                changeCamera( 1 );
            }
        }
        break;
    }
}
#endif

/*
================
ccBoss08::OnThinkMagic
================
*/
#ifdef NON_MATCHING // 004a95d0 OnThinkMagic__8ccBoss08Fv
void ccBoss08::OnThinkMagic()
{
    int count;
    float cp[4];
    float vp[4];
    float tposP[4];
    float d;

    count = actCount++;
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
        EraseCmndTarget();
        _EraseSeedTargets();
        LockPlayer( 1 );
        ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
        m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 3000 );
        ccTransPosW2P( tposP, targetPos );
        sceVu0CopyVector( vp, targetPos );
        vp[2] += 100.0f;
        d = ccGetDirc( tposP, centerPosP );
        ccCalcOffsetPos( cp, targetPos, d, 2500.0f, 500.0f );
        changeCamera( 3 );
        cameraSetPos( cp, camID );
        cameraSetView( vp, camID );
        actCount = 0;
        actProccess++;
        break;
    case 1:
        if ( count == 60 )
        {
            ccItemSkillRequest( this, targetChar, 252, 0 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( count == 160 )
        {
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            actCount = 0;
            actProccess++;
        }
        if ( count >= 95 )
        {
            float cp[4];

            switch ( count )
            {
            case 95:
            case 115:
            case 135:
            case 155:
                ccVu0ClearVector( actPos );
                actPos[2] = ccRandF( 100.0f, 50.0f );
                break;
            }
            cameraGetView( cp, camID );
            sceVu0AddVector( cp, cp, actPos );
            cameraSetView( cp, camID );
            actPos[2] *= -0.9f;
            if ( fabs( actPos[2] ) < 10.0 )
            {
                actPos[2] = 0;
            }
        }
        break;
    case 3:
        if ( count == 15 )
        {
            UnlockPlayer();
            EntryCmndTarget();
            _EntrySeedTargets();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            changeCamera( 1 );
            ChangeNextPattern();
            actProccess++;
        }
        break;
    }
}
#endif

/*
================
ccBoss08::_ChangeVibeType
================
*/
#ifdef NON_MATCHING // 004a9b10 _ChangeVibeType__8ccBoss08Fi
void ccBoss08::_ChangeVibeType( int n )
{
    m_vibeType = n;
    m_vibeChanged = 1;
    m_preFlash = 0;
    if ( n == 4 )
    {
        m_vibeChanged = 0;
        m_preFlash = 1;
        ChangeAction( 3, 3, 4 );
    }
}
#endif

/*
================
ccBoss08::_BeginBlink
================
*/
#ifdef NON_MATCHING // 004a9ba0 _BeginBlink__8ccBoss08FiUi
void ccBoss08::_BeginBlink( int time, unsigned int color )
{
    m_blinkCount = time;
    m_blinkTime = time;
    m_baseBlend = 0;
    m_blendColor = color;
    m_blendSpd = 80.0f / 30.0f;
    m_blinkInterval = 30.0f;
    m_blinkStatus = 1;
    m_blend = 0;
}
#endif

/*
================
ccBoss08::_InitPress
================
*/
#ifdef NON_MATCHING // 004a9c30 _InitPress__8ccBoss08Fv
void ccBoss08::_InitPress()
{
    sceVu0CopyVector( m_prevPressPos, pos );
    m_splineTime = 0;
}
#endif

/*
================
ccBoss08Seed::ccBoss08Seed
================
*/
#ifdef NON_MATCHING // 004a9c80 __ct__12ccBoss08SeedFv
ccBoss08Seed::ccBoss08Seed()
{
    ENTRYAFTERIMAGE_T *eai;

    SetBaseParam( ccGetBossParam( 44 ), &param );
    actAnmTbl = boss08SeedAnmTbl;
    ccVu0ClearVector( bodyHit.pos );
    bodyHit.radius = 300.0f;
    bodyHit.height = 300.0f;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x81" );
    anm = new ccAnm;
    ChangeAction( 0, 3, 4 );
    ccVu0ClearVector( pos );
    ccVu0ClearVector( dirc );
    InitAfterImage( anm, 256 );
    m_expCount = 150;
    m_blinkTime = 30;
    m_rangeOutFlag = 0;
    m_gpCharge = 0;
    eai = &m_eai;
    eai->color = 0x5050ff;
    eai->transparency = 1.0f;
    eai->transSpd = -1.0f / 30.0f;
    eai->colorAlpha = 100.0f;
    eai->ss[0] = eai->ss[1] = eai->ss[2] = 3.0f;
    eai->ss[3] = 1.0f;
    eai->es[0] = eai->es[1] = eai->es[2] = 9.0f;
    eai->es[3] = 1.0f;
    eai->scaleTime = 30.0f;
}
#endif

/*
================
ccBoss08Seed::~ccBoss08Seed
================
*/
#ifdef NON_MATCHING // 004a9f20 __dt__12ccBoss08SeedFv
ccBoss08Seed::~ccBoss08Seed()
{
    delete anm;
    anm = 0;
}
#endif

/*
================
ccBoss08Seed::Affect
================
*/
#ifdef NON_MATCHING // 004a9fb0 Affect__12ccBoss08SeedFv
void ccBoss08Seed::Affect()
{
    short hp;
    short mhp;
    short p0;
    ccEffectElement *eff;
    float s[4];

    if ( affectType == 21 || ( actForbid != 2 && !lockPlayer ) )
    {
        hp = HP;
        mhp = maxHP;
        p0 = affectParam[0];
        switch ( affectType )
        {
        case 1:
        case 3:
            ccEntryFlyFontNew( 2, p0, pos, this, 1.0f, 1.0f );
            if ( p0 >= 0 )
            {
                ccHitMarkDisp( this, affectPerson );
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
                else if ( affectType == 1 )
                {
                    ChangeAction( ccGetDmgActNum(), 0, 4 );
                }
                HP = hp;
            }
            if ( ccSkillCheckType( affectParam[1] ) == 1 )
            {
                eff = effResistantShield( this, 1, -1 );
                if ( eff )
                {
                    sceVu0CopyVector( s, eff->m_scale );
                    s[0] *= 0.25f;
                    sceVu0CopyVector( eff->m_scale, s );
                    sceVu0CopyVector( s, eff->m_offset );
                    s[2] -= 100.0f;
                    sceVu0CopyVector( eff->m_offset, s );
                }
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}
#endif

/*
================
ccBoss08Seed::Main
================
*/
#ifdef NON_MATCHING // 004aa270 Main__12ccBoss08SeedFv
void ccBoss08Seed::Main()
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
                    ch->EntryAffect( this, 5, 0, 0, 0 );
                }
            }
            if ( _IsReserveForbidMenu( 1 ) && ccMenu->forbid == 0 &&
                 ccMenu->CheckMenuType() == -1 )
            {
                ccMenu->forbid = 1;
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
        }
        DrawAfterImages();
        Slave();
        condition.hold = 0;
    }
}
#endif

/*
================
ccBoss08Seed::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 004aa5d0 PreDrawAnm__12ccBoss08SeedFv
void ccBoss08Seed::PreDrawAnm()
{
    float s[4];
    float p[4];

    ccVu0ClearVector( s );
    s[0] = s[1] = s[2] = 3.0f;
    sceVu0CopyVector( p, pos );
    p[2] += 50.0f;
    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale( p, dirc, s );
    anm->Draw();
}
#endif

/*
================
ccBoss08Seed::Think
================
*/
#ifdef NON_MATCHING // 004aa690 Think__12ccBoss08SeedFv
void ccBoss08Seed::Think()
{
    switch ( actNum )
    {
    case 3:
        OnThinkFly();
        break;
    case 4:
        OnThinkCountDown();
        break;
    case 5:
        OnThinkFire();
        break;
    case 14:
        OnThinkDead();
        break;
    }
}
#endif

/*
================
ccBoss08Seed::Order
================
*/
#ifdef NON_MATCHING // 004aa720 Order__12ccBoss08SeedFi
void ccBoss08Seed::Order( int order )
{
    ccBoss08 *p;
    float r[4];
    float v;
    ccParticleForceFieldParam *ff;

    p = (ccBoss08 *)master;
    switch ( order )
    {
    case 3:
        sceVu0CopyVector( pos, p->pos );
        pos[2] += 500.0f;
        v = 60.0f;
        ccVu0ClearVector( r );
        r[1] = 1.2566371f - ccRandF( 0.31415927f );
        r[2] = ccRandF( 3.1415927f );
        _SetShotMove( r, v, rand() >> 3 );
        OffExit();
        EraseCmndTarget();
        OnDraw();
        OnBodyHit();
        HP = maxHP;
        transparency = 1.0f;
        setTransparency = 1.0f;
        m_explodeFlag = 0;
        ChangeAction( 3, 3, 4 );
        break;
    case 4:
        ccEntryCmnd( this );
        m_expCount = 150;
        m_blinkTime = 30;
        ff = g_energyChargeForceField;
        m_gpCharge = new ccParticleGenerator( g_energyChargeGenerator, &ff[1],
                                              &ff[4], 0, 0 );
        m_gpCharge->distSW = 0;
        sceVu0CopyVector( m_gpCharge->pos, pos );
        startParticleGenerator( m_gpCharge );
        EntryCmndTarget();
        ChangeAction( 4, 3, 4 );
        break;
    case 5:
        if ( ccCheckParticleGenerator( m_gpCharge ) )
        {
            m_gpCharge->ParticleDelete();
        }
        m_gpCharge = 0;
        if ( !m_explodeFlag )
        {
            m_explodeFlag = 1;
            ChangeAction( 5, 3, 4 );
        }
        break;
    }
}
#endif

/*
================
ccBoss08Seed::OnThinkFly
================
*/
#ifdef NON_MATCHING // 004aab00 OnThinkFly__12ccBoss08SeedFv
void ccBoss08Seed::OnThinkFly()
{
    int count;
    float sp[4];
    float ep[4];
    float t;

    // the debug info records it; nothing reads it
    count = actCount++;
    if ( !m_rangeOutFlag && moveVector[2] < -7.0f )
    {
        if ( pos[2] <= 75.0f )
        {
            pos[2] = 50.0f;
            sceVu0CopyVector( sp, pos );
            sp[2] += 100.0f;
            sceVu0CopyVector( ep, pos );
            ep[2] -= 100.0f;
            if ( ccHitCheckLM( sp, ep, 0x20000000 ) == -1.0f )
            {
                m_rangeOutFlag = 1;
                return;
            }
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
                dirc[0] = 0;
                dirc[1] = 1.5707964f;
                Order( 4 );
                return;
            }
        }
    }
    else if ( m_rangeOutFlag )
    {
        t = transparency;
        t -= 1.0f / 15.0f;
        if ( t <= 0.0f )
        {
            t = 0;
            OnExit();
        }
        transparency = t;
        setTransparency = t;
    }
    moveVector[2] -= 4.0f;
    dirc[0] = DEG2RAD( (short)( RAD2DEG( dirc[0] ) + m_rotSpeed[0] ) );
    dirc[2] = DEG2RAD( (short)( RAD2DEG( dirc[2] ) + m_rotSpeed[2] ) );
}
#endif

/*
================
ccBoss08Seed::OnExit
================
*/
#ifdef NON_MATCHING // 004aaf70 OnExit__12ccBoss08SeedFv
void ccBoss08Seed::OnExit()
{
    exit = 1;
    OffDraw();
    OffBodyHit();
    m_rangeOutFlag = 0;
    ccDeleteCmnd( this );
    if ( ccCheckParticleGenerator( m_gpCharge ) )
    {
        m_gpCharge->ParticleDelete();
    }
    m_gpCharge = 0;
}
#endif

/*
================
ccBoss08Seed::OnThinkCountDown
================
*/
#ifdef NON_MATCHING // 004ab030 OnThinkCountDown__12ccBoss08SeedFv
void ccBoss08Seed::OnThinkCountDown()
{
    ccBoss08 *boss;
    float p[4];
    float offset[4];
    int fp[4];

    boss = (ccBoss08 *)master;
    ccVu0ClearVector( offset );
    sceVu0CopyVector( p, pos );
    offset[2] += 100.0f;
    if ( ccCalcTagPos( p, fp, offset ) )
    {
        font->SetType( 1 );
        SetFontColor( font, 7 );
        SetFontPos( font, fp[0], fp[1] );
        font->ctrl |= 0x10;
        font->MakeSignedNum( 2, ( m_expCount + 29 ) / 30.0f );
    }
    if ( !boss->m_pauseCntDownFlag )
    {
        if ( m_expCount-- <= 0 )
        {
            Order( 5 );
        }
        else if ( _CountBlink() )
        {
            float p[4];
            int blinkInterval;

            sceVu0CopyVector( p, pos );
            p[2] += 50.0f;
            EntryAfterImageAnm( anm, p, dirc, &m_eai );
            blinkInterval = m_expCount * 30 / 150;
            if ( blinkInterval < 10 )
            {
                blinkInterval = 10;
            }
            m_blinkTime = blinkInterval;
        }
    }
}
#endif

/*
================
ccBoss08Seed::OnThinkFire
================
*/
#ifdef NON_MATCHING // 004ab2d0 OnThinkFire__12ccBoss08SeedFv
void ccBoss08Seed::OnThinkFire()
{
    ccEffectElement *eff;
    ccBoss08 *p;

    switch ( actProccess )
    {
    case 0:
        m_effFlush = ccGetBossEffAdrs(
            ccBossEffFlushCreate( pos, 1000.0f, 0.0f ) );
        actProccess++;
        break;
    case 1:
        if ( !m_effFlush->m_bEnabled )
        {
            m_effFlush = 0;
            eff = effExplode3( pos, moveVector, 1.0f, 0 );
            ccSeOn3D( 35, pos );
            if ( eff )
            {
                eff->SetScaleAnm( 1.0f, 4.0f, 15.0f );
            }
            p = (ccBoss08 *)master;
            p->SendMessage( this, 0 );
            actProccess++;
            EraseCmndTarget();
            OffBodyHit();
        }
        break;
    case 2:
        if ( actCount++ == 15 )
        {
            ccBossSkillDamage( this, pos, 31 );
            OnExit();
        }
        break;
    }
}
#endif

/*
================
ccBoss08Seed::OnThinkDead
================
*/
#ifdef NON_MATCHING // 004ab490 OnThinkDead__12ccBoss08SeedFv
void ccBoss08Seed::OnThinkDead()
{
    float t;

    switch ( actProccess )
    {
    case 0:
        ccDeleteCmnd( this );
        OffBodyHit();
        actProccess++;
        break;
    case 1:
        t = transparency;
        t -= 1.0f / 30.0f;
        if ( t < 0.0f )
        {
            t = 0;
            OnExit();
        }
        transparency = t;
        setTransparency = t;
        break;
    }
}
#endif


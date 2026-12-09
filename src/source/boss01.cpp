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
#ifdef NON_MATCHING // 0047ca00 IsValidArea__8ccBoss01FPf
int ccBoss01::IsValidArea( float *_posP )
{
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkNeutral
================
*/
#ifdef NON_MATCHING // 0047ca50 OnThinkNeutral__8ccBoss01Fv
void ccBoss01::OnThinkNeutral()
{
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkDamage
================
*/
#ifdef NON_MATCHING // 0047cba0 OnThinkDamage__8ccBoss01Fv
void ccBoss01::OnThinkDamage()
{
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkEpitaphNeutral
================
*/
#ifdef NON_MATCHING // 0047cc20 OnThinkEpitaphNeutral__8ccBoss01Fv
void ccBoss01::OnThinkEpitaphNeutral()
{
    int count;                               // s0
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkEpitaphWave
================
*/
#ifdef NON_MATCHING // 0047cdc0 OnThinkEpitaphWave__8ccBoss01Fv
void ccBoss01::OnThinkEpitaphWave()
{
    float v[4];                              // sp+48
    int aws;                                 // v0
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkChase
================
*/
#ifdef NON_MATCHING // 0047d000 OnThinkChase__8ccBoss01Fv
void ccBoss01::OnThinkChase()
{
    int cnt;                                 // s0
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkEscape
================
*/
#ifdef NON_MATCHING // 0047d2f0 OnThinkEscape__8ccBoss01Fv
void ccBoss01::OnThinkEscape()
{
    int cnt;                                 // a1
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkRandDrive
================
*/
#ifdef NON_MATCHING // 0047d500 OnThinkRandDrive__8ccBoss01Fv
void ccBoss01::OnThinkRandDrive()
{
    unsigned int rnd;                        // v0
    float d;                                 // $f1
    float d;                                 // $f1
    float offset[4];                         // sp+112
    float mat[4][4];                         // sp+48
    float next;                              // $f20
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkReturn
================
*/
#ifdef NON_MATCHING // 0047dac0 OnThinkReturn__8ccBoss01Fv
void ccBoss01::OnThinkReturn()
{
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkWander
================
*/
#ifdef NON_MATCHING // 0047dbd0 OnThinkWander__8ccBoss01Fv
void ccBoss01::OnThinkWander()
{
    // TODO
}
#endif

/*
================
ccBoss01::OnThinkDash
================
*/
#ifdef NON_MATCHING // 0047ddf0 OnThinkDash__8ccBoss01Fv
void ccBoss01::OnThinkDash()
{
    float tpP[4];                            // sp+32
    // TODO
}
#endif

/*
================
ccBoss01::OnCrossAtk
================
*/
#ifdef NON_MATCHING // 0047e030 OnCrossAtk__8ccBoss01Fv
void ccBoss01::OnCrossAtk()
{
    // TODO
}
#endif

/*
================
ccBoss01::OnWaveAtk
================
*/
#ifdef NON_MATCHING // 0047e1a0 OnWaveAtk__8ccBoss01Fv
void ccBoss01::OnWaveAtk()
{
    int aws;                                 // v0
    float v[4];                              // sp+48
    // TODO
}
#endif

/*
================
ccBoss01::OnDataDrainAtk
================
*/
#ifdef NON_MATCHING // 0047e410 OnDataDrainAtk__8ccBoss01Fv
void ccBoss01::OnDataDrainAtk()
{
    int pn;                                  // v0
    int count;                               // s0
    // TODO
}
#endif

/*
================
ccBoss01::OnMagicAtk
================
*/
#ifdef NON_MATCHING // 0047e6a0 OnMagicAtk__8ccBoss01Fv
void ccBoss01::OnMagicAtk()
{
    ccLayer *revLayer;                       // s1
    float tpos[4];                           // sp+192
    int i;                                   // s2
    int allDead;                             // s1
    ccChar *ch;                              // v0
    int id;                                  // v0
    int id;                                  // v0
    float tpos[4];                           // sp+176
    float param[4];                          // sp+160
    float tdirc[4];                          // sp+144
    ccChar *ch;                              // v0
    int i;                                   // s3
    int id;                                  // v0
    int life;                                // s2
    int num;                                 // s1
    float outR;                              // $f21
    float genR;                              // sp+224
    float v;                                 // $f20
    float tpos[4];                           // sp+128
    float d[4];                              // sp+112
    // TODO
}
#endif


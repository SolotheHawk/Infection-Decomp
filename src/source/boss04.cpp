// boss04.cpp -- ccBoss04: the fourth boss

#include "source/boss04.h"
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
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>

static char *boss0xAnmTbl[26] =
{
    "ANM_ex41nut", 0, 0, 0,
    "ANM_ex41act2", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex4xnut", "ANM_ex4xact1", "ANM_ex4xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0,
};

// the pattern tables: see ccBoss04::ExecPatternIndex for the codes
static int boss04NormalActTbl[52] =
{
    2, 60, 4, 1, 2, 90, 17, 3,
    10, 0, 2, 60, 1, 6, 1000, 3,
    14, 3, 17, 10, 0, 2, 60, 4,
    2, 60, 1, 3, 6, 1000, 10, 0,
    2, 60, 17, 2, 90, 15, 2, 30,
    6, 1000, 2, 90, 4, 2, 90, 1,
    2, 120, 17, -1,
};

static int boss04SuperActTbl[50] =
{
    2, 60, 16, 3, 17, 2, 30, 10,
    0, 2, 90, 6, 1500, 4, 2, 60,
    1, 2, 60, 14, 2, 60, 17, 10,
    0, 2, 60, 17, 10, 0, 2, 60,
    17, 2, 90, 15, 2, 30, 6, 1000,
    2, 90, 4, 2, 90, 1, 2, 120,
    17, -1,
};

static int boss04EpitaphActTbl[31] =
{
    2, 60, 6, 1000, 3, 18, 2, 90,
    4, 1, 3, 3, 10, 0, 2, 90,
    17, 3, 18, 2, 90, 1, 3, 17,
    3, 11, 151, 2, 60, 3, -1,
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
inline void ccBoss04::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

inline void ccBoss04::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
}

// invented name: retail expands the layer and its text origin wherever a
// PRED_TEXT is made
inline PRED_TEXT::PRED_TEXT()
{
    layer = new ccLayer;
    layer->Init( 254, sysLayer.view );
    layer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f,
                           1.0f );
    ccVu0ClearVector( pos );
    ccVu0ClearVector( dirc );
}

inline PRED_TEXT::~PRED_TEXT()
{
    delete layer;
}

// invented name: starts the normal pattern table (retail inlines it)
inline void ccBoss04::SetPatternMode( int m )
{
    int *tbl;

    if ( m == 0 )
    {
        tbl = boss04NormalActTbl;
    }
    else if ( m == 1 )
    {
        tbl = boss04SuperActTbl;
    }
    else
    {
        tbl = boss04EpitaphActTbl;
    }
    SetPatternTbl( tbl );
    m_patMode = m;
    if ( !CheckEpitaph() && m_reservePred )
    {
        ExecPattern( 15, 0, 0, 0 );
    }
    else
    {
        m_reservePred = 0;
        patIndex = ExecPatternIndex( tbl, 0 );
    }
}

/*
================
ccThBoss04Delete
================
*/
static void ccThBoss04Delete( void *bs )
{
    delete (ccBoss04 *)bs;
}

/*
================
ccThBoss04
================
*/
void ccThBoss04( ccTscb *tscb )
{
    ccBoss04 *bs;

    tscb->name = "BOSS04";
    bs = new ccBoss04;
    tscb->func = ccThBoss04Delete;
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
ccBoss04::ccBoss04
================
*/
#ifdef NON_MATCHING // 00491c10 __ct__8ccBoss04Fv OPEN: 424 of 458 words, size: retail's inline new ccLayer (PRED_TEXT) also clears the sort list (sw zero,40) and the whole constructor runs unscheduled with this spilled to sp+40; ccLayer's default constructor leaves it uninitialised
ccBoss04::ccBoss04()
{
    ENTRYAFTERIMAGE_T *t;

    SetBaseParam( ccGetBossParam( 3 ), &param );
    actAnmTbl = boss0xAnmTbl;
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
    ccsc = ccStream::GetCCSAdrs( "x41" );
    clump = 0;
    clumpx = 0;
    clumpw = 0;
    anm = new ccAnm;
    ChangeAction( 0, 0, 4 );
    anmw = new ccAnm;
    m_effMagic = 0;
    actSubCount = 0;
    actSubProccess = 0;
    m_predInfo.Clear();
    m_stageEffId = -1;
    m_effDead = 0;
    m_effMagic = 0;
    m_skillID = 0;
    m_effStart = 0;
    m_reservePred = 0;
    ccEntryCmnd( this );
    InitBossEffect( 32 );
    InitCenterPos();
    InitStageEffect();
    InitBossCamera( 200.0f, 1500.0f );
    InitAfterImage( anm, 32 );
    t = &m_eai;
    t->maxFrame = 20.0f;
    t->color = -1;
    t->colorAlpha = 100.0f;
    t->colorSpd = 0;
    t->transparency = 1.0f;
    t->transSpd = -0.05f;
    ccStartBossBlur( bossBlur );
    ccSetBossBlurFunc( bossBlur, ccBoss03BlurParamCB );
    SetPatternMode( 0 );
}
#endif

/*
================
ccBoss04::~ccBoss04
================
*/
ccBoss04::~ccBoss04()
{
    delete anm;
    delete anmw;
}

/*
================
ccBoss04::Affect
================
*/
void ccBoss04::Affect()
{
    if ( affectType == 21 || ( actForbid != 2 && !lockPlayer ) )
    {
        ccBoss::Affect();
        switch ( affectType )
        {
        case 21:
            HP = 5000;
            maxHP = 5000;
            break;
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
        }
    }
}

/*
================
ccBoss04::Think
================
*/
void ccBoss04::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 7:
        OnThinkDashCenter();
        break;
    case 1:
        OnThinkDmg();
        break;
    case 2:
        OnThinkDmg();
        break;
    case 5:
        OnThinkExecPrediction();
        break;
    case 4:
        OnThinkWave();
        break;
    case 3:
        OnThinkPrediction();
        break;
    case 6:
        OnThinkDrainAtk();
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
    case 21:
        OnThinkTransfer();
        break;
    case 22:
        OnThinkBackDash();
        break;
    case 23:
        OnThinkJump();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 18:
        OnThinkChase();
        break;
    case 24:
        OnThinkSkill();
        break;
    case 25:
        OnThinkMagic();
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
}

/*
================
ccBoss04::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 004927d0 ExecPatternIndex__8ccBoss04FPii OPEN: 244 of 371 words, register/schedule: retail loads the constant 1 into v1 before the moveSpd store and reuses it for index = 1 and m_reservePred = 1 (one word more than ours); the locals an, af and a ccChar target are recorded but unused here
int ccBoss04::ExecPatternIndex( int *patTbl, int index )
{
    int pattern;
    int _index;
    int target;
    int id;
    int n;
    ccChar *chTbl[3];
    int chNum;
    int i;
    ccChar *ch;

    _index = index;
    pattern = patTbl[index++];
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( pattern == -1 )
    {
        index = 1;
        pattern = patTbl[0];
    }
    patNum = pattern;
    switch ( pattern )
    {
    case 14:
        m_reservePred = 1;
        ChangeAction( 3, 3, 4 );
        break;
    case 15:
        ChangeAction( 5, 3, 4 );
        m_reservePred = 0;
        break;
    case 9:
    case 11:
    case 10:
        if ( pattern == 9 || pattern == 10 )
        {
            target = patTbl[index++];
            if ( target < 0 )
            {
                abs( ccRand() );
                chNum = 0;
                for ( i = 0; i < 3; i++ )
                {
                    ch = ccPartyManager.memberChar[i];
                    if ( ccCheckTarget( ch ) && ch->condition.dead != 0 )
                    {
                        chTbl[chNum++] = ch;
                    }
                }
                if ( chNum == 0 )
                {
                    ExecPattern( 2, -1, 0, 0 );
                    return index;
                }
                n = abs( ccRand() );
                targetChar = chTbl[n % chNum];
            }
            else
            {
                targetChar = SelectTarget( target, 999999.0f );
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

            id = s[abs( ccRand() % 3 )];
            ChangeAction( 24, 3, 4 );
        }
        else
        {
            id = patTbl[index++];
            ccItemSkillRequest( this, pattern == 9 ? targetChar : this, id,
                                1 );
            ExecPattern( 2, -2, 0, 0 );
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
    case 16:
        ChangeAction( 6, 3, 4 );
        break;
    case 17:
        ChangeAction( 22, 3, 4 );
        break;
    case 18:
        ChangeAction( 25, 3, 4 );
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
ccBoss04::OnThinkNeutral
================
*/
void ccBoss04::OnThinkNeutral()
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
ccBoss04::OnThinkDmg
================
*/
#ifdef NON_MATCHING // 00492ef0 OnThinkDmg__8ccBoss04Fv OPEN: 3 of 49 words, register/schedule: retail loads SpdDown's 5.0f before the 0.0f after the if/else join
void ccBoss04::OnThinkDmg()
{
    if ( CheckEpitaph() )
    {
        ChangeAction( 12, 1, 4 );
    }
    else
    {
        ChangeAction( 0, 1, 4 );
    }
    SpdDown( 0.0f, 5.0f );
}
#endif

/*
================
ccBoss04::OnThinkWave
================
*/
#ifdef NON_MATCHING // 00492fc0 OnThinkWave__8ccBoss04Fv OPEN: 94 of 159 words, size: retail loads EntryFlash's 512.0f before the 384.0f (the same wall as boss01's OnThinkEpitaphWave) and has no nop between the constants; every later word shifts by one
void ccBoss04::OnThinkWave()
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
        if ( anm->frameNow == 25 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( anm->frameNow == 42 )
        {
            ccSeOn3D( 224, pos );
        }
        if ( anm->frameNow >= 44 )
        {
            if ( anm->frameNow == 45 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
                scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f,
                                       384.0f );
            }
            else if ( anm->frameNow == 59 )
            {
                ccBossSkillDamage( this, pos, 13 );
            }
            if ( checkCameraShakeRange( pos ) )
            {
                v[0] = 15.0f;
                v[1] = 15.0f;
                v[2] = 15.0f;
                v[3] = 1.0f;
                if ( bossCam )
                {
                    bossCam->QuakeCam( v );
                }
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( anmw, 0 );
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
ccBoss04::OnThinkDrain
================
*/
void ccBoss04::OnThinkDrain()
{
    cheatHP = 0;
    SetPatternMode( 2 );
    ChangeAction( 12, 3, 4 );
    moveSpd = 0;
}

/*
================
ccBoss04::OnThinkPrediction
================
*/
#ifdef NON_MATCHING // 00493370 OnThinkPrediction__8ccBoss04Fv
void ccBoss04::OnThinkPrediction()
{
    int i;                                   // s0
    int idTbl[4];                            // sp+160
    ccChar *ch;                              // v0
    float offset[4];                         // sp+144
    float d[4];                              // sp+128
    float vp[4];                             // sp+112
    // ccChar *ch;                              // s0
    int anmEnd;                              // v0
    // float vp[4];                             // sp+96
    float cp[4];                             // sp+80
    int cnt;                                 // v0
    // TODO
}
#endif

/*
================
ccBoss04::OnThinkDrainAtk
================
*/
void ccBoss04::OnThinkDrainAtk()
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
            ccRequestBossStream( ccMenu, 68, 1 << pn );
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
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
ccBoss04::OnThinkExecPrediction
================
*/
#ifdef NON_MATCHING // 00493cf0 OnThinkExecPrediction__8ccBoss04Fv
void ccBoss04::OnThinkExecPrediction()
{
    float t;                                 // $f20
    int bEnd;                                // a3
    int cnt;                                 // a0
    float cp[4];                             // sp+64
    float vp[4];                             // sp+48
    int count;                               // v0
    // TODO
}
#endif

/*
================
ccBoss04::OnMeteoSworm
================
*/
int ccBoss04::OnMeteoSworm()
{
    float t = 0.0f; // recorded by the debug info; nothing reads it
    int effId;
    float sp[4];
    float ep[4];
    float cp[4];
    float vp[4];

    if ( actSubProccess != 0 )
    {
        cameraSetView( m_predInfo.camView, 3 );
    }
    switch ( actSubProccess )
    {
    case 0:
        if ( actSubCount++ == 0 )
        {
            ccBossEffMagicSquareCreate( pos, 2 );
            OffDraw();
        }
        if ( actSubCount >= 30 )
        {
            CalcEffectCameraPos( targetPos, -1000.0f, sp );
            sceVu0CopyVector( ep, targetPos );
            sp[2] = 3000.0f;
            OnMagicCamera( 0 );
            cameraGetPos( cp, camID );
            cp[2] += 100.0f;
            cameraGetView( vp, camID );
            vp[2] += 200.0f;
            cameraSetPos( cp, camID );
            cameraSetView( vp, camID );
            effId = ccBossEffMeteoSwormCreate( sp, ep, 50, 500.0f, 50.0f,
                                               &m_predInfo.camView );
            m_effMagic = ccGetBossEffAdrs( effId );
            actSubProccess++;
        }
        break;
    case 1:
        if ( !m_effMagic->m_bEnabled )
        {
            ccBossSkillDamage( this, pos, 14 );
            OffMagicCamera( 0 );
            OnDraw();
            return 1;
        }
        break;
    }
    return 0;
}

/*
================
ccBoss04::OnIceBreak
================
*/
#ifdef NON_MATCHING // 00494560 OnIceBreak__8ccBoss04Fv
int ccBoss04::OnIceBreak()
{
    ccLayer *revLayer;                       // s1
    float tpos[4];                           // sp+192
    int i;                                   // s2
    int allDead;                             // s1
    ccChar *ch;                              // v0
    int id;                                  // v0
    // int id;                                  // v0
    // float tpos[4];                           // sp+176
    float param[4];                          // sp+160
    float tdirc[4];                          // sp+144
    // ccChar *ch;                              // v0
    // int i;                                   // s3
    // int id;                                  // v0
    int life;                                // s2
    int num;                                 // s1
    float outR;                              // $f21
    float genR;                              // sp+224
    float v;                                 // $f20
    // float tpos[4];                           // sp+128
    float d[4];                              // sp+112
    // TODO
}
#endif

/*
================
ccBoss04::OnThunderStorm
================
*/
#ifdef NON_MATCHING // 00494cc0 OnThunderStorm__8ccBoss04Fv OPEN: 78 of 142 words, register/schedule: retail loads EntryFlash's float arguments in another order and has no nop between the constants (the same wall as OnThinkWave); every later word shifts by one
int ccBoss04::OnThunderStorm()
{
    float tpos[4];
    float vp[4];
    float d[4];
    float offset[4];
    int id;

    sceVu0CopyVector( tpos, targetPos );
    switch ( actSubProccess )
    {
    case 0:
        if ( actSubCount++ == 0 )
        {
            ccBossEffMagicSquareCreate( pos, 1 );
        }
        else if ( actSubCount == 30 )
        {
            tpos[2] = 1000.0f;
            id = ccBossEffThunderStormCreate( targetPos, 200.0f, 16 );
            m_effMagic = ccGetBossEffAdrs( id );
            actSubProccess++;
            actSubCount = 0;
            OffDraw();
            scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f,
                                   384.0f );
            sceVu0CopyVector( vp, targetPos );
            sceVu0CopyVector( d, dirc );
            ccVu0ClearVector( offset );
            offset[0] = 1500.0f;
            offset[2] = 100.0f;
            vp[2] += 200.0f;
            OnMagicCamera( vp, d, offset, 3 );
        }
        break;
    case 1:
        if ( !m_effMagic->m_bEnabled )
        {
            ccBossSkillDamage( this, pos, 17 );
            OnDraw();
            OffMagicCamera( 0 );
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccBoss04::OnGroundQuake
================
*/
#ifdef NON_MATCHING // 00494f00 OnGroundQuake__8ccBoss04Fv OPEN: 145 of 144 words, size: retail inlines a camera helper that keeps centerDirc in f20 and its unrecorded temporaries (frame 240 for 224); the helper is not recovered
int ccBoss04::OnGroundQuake()
{
    float v[4];
    float offset[4];
    float d[4];
    float vp[4];
    float cp[4];
    float tpos[4];
    int id;

    sceVu0CopyVector( tpos, targetPos );
    switch ( actSubProccess )
    {
    case 0:
    {
        float mat[4][4];
        float tpP[4];
        float op[4];

        id = ccBossEffRockTowerCreate( tpos, 128 );
        m_effMagic = ccGetBossEffAdrs( id );
        OffDraw();
        sceVu0CopyVector( vp, targetPos );
        ccVu0ClearVector( d );
        d[2] = targetDirc;
        ccVu0ClearVector( offset );
        offset[0] = 1000.0f;
        offset[2] = 100.0f;
        vp[2] = 0;
        ccVu0ClearVector( op );
        op[0] = 1000.0f;
        op[2] = 500.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0RotMatrixZ( mat, mat, centerDirc );
        sceVu0ApplyMatrix( op, mat, op );
        ccTransPosW2P( tpP, targetPos );
        sceVu0AddVector( cp, tpP, op );
        ccTransPosP2W( cp, cp );
        bossCam->SetFreeCamPosView( cp, vp );
        actSubProccess++;
        actSubCount = 0;
        break;
    }
    case 1:
        ccVu0ClearVector( v );
        v[0] = 35.0f;
        v[1] = 35.0f;
        bossCam->QuakeCam( v );
        if ( !m_effMagic->m_bEnabled )
        {
            OnDraw();
            ccBossSkillDamage( this, pos, 16 );
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccBoss04::OnMagicCamera
================
*/
void ccBoss04::OnMagicCamera( ccChar *tp )
{
    float cpos[4];
    float tpos[4];
    float vp[4];

    if ( tp == 0 )
    {
        tp = targetChar;
    }
    changeCamera( 3 );
    if ( tp == targetChar || !ccCheckTarget( tp ) )
    {
        sceVu0CopyVector( tpos, targetPos );
    }
    else
    {
        sceVu0CopyVector( tpos, tp->pos );
    }
    sceVu0CopyVector( vp, tpos );
    vp[2] += 200.0f;
    CalcEffectCameraPos( tpos, 1500.0f, cpos );
    cameraSetPos( cpos, 3 );
    cameraSetView( vp, 3 );
    m_predInfo.Clear();
    sceVu0CopyVector( m_predInfo.camPos, cpos );
    sceVu0CopyVector( m_predInfo.camView, tpos );
}

/*
================
ccBoss04::OnMagicCamera
================
*/
void ccBoss04::OnMagicCamera( float *vp, float *d, float *offset, short cameraID )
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
    if ( cameraID == 2 )
    {
        if ( bossCam )
        {
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            bossCam->SetFreeCamPosView( cp, vp );
            cameraSetPos( cp, 3 );
        }
    }
    else
    {
        changeCamera( cameraID );
        cameraSetPos( cp, cameraID );
        cameraSetView( vp, cameraID );
    }
}

/*
================
ccBoss04::OffMagicCamera
================
*/
void ccBoss04::OffMagicCamera( int resetMode )
{
    if ( resetMode )
    {
        if ( bossCam )
        {
            bossCam->SetMode( 6, 0.0f, 0, 0 );
        }
    }
    else
    {
        changeCamera( 2 );
    }
}

/*
================
ccBoss04::OnThinkBackDash
================
*/
#ifdef NON_MATCHING // 004954b0 OnThinkBackDash__8ccBoss04Fv OPEN: 2 of 195 words, register/schedule: SpdUp's 150.0f arguments load into f13 then f12; retail loads f12 then copies it to f13
void ccBoss04::OnThinkBackDash()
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
            moveDirc = centerDirc;
        }
        if ( actCount % 10 == 0 )
        {
            float cr[4];
            float v[4];

            cameraGetRot( cr, camID );
            if ( actProccess )
            {
                moveDirc = PI / 3 + cr[2];
            }
            else
            {
                moveDirc = cr[2] - PI / 3;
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
            v[0] = cosf( moveDirc ) * 3.0f;
            v[1] = sinf( moveDirc ) * 3.0f;
            effSmoke( pos, v, 8.0f, 60, 114, 512, 32 );
        }
        if ( actCount > 30 )
        {
            EntryCmndTarget();
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            ChangeNextPattern();
        }
    }
}
#endif

/*
================
ccBoss04::OnThinkJump
================
*/
void ccBoss04::OnThinkJump()
{
}

/*
================
ccBoss04::OnThinkWander
================
*/
void ccBoss04::OnThinkWander()
{
    ChangeNextPattern();
}

/*
================
ccBoss04::OnThinkChase
================
*/
void ccBoss04::OnThinkChase()
{
    int cnt;

    switch ( actProccess )
    {
    case 0:
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead )
            {
                ChangeNextPattern();
                return;
            }
        }
        CalcTargetInfo();
        EraseCmndTarget();
        ccSeOnNote( 57, 55 );
        moveDirc = targetDirc;
        moveSpd = 100.0f;
        actProccess++;
        break;
    case 1:
        cnt = actCount++;
        if ( targetDist < 200.0f || cnt > 150 )
        {
            EntryCmndTarget();
            ChangeNextPattern();
            return;
        }
        if ( !IsValidArea( posP ) )
        {
            EntryCmndTarget();
            ExecPattern( 6, 500, 0, 0 );
            return;
        }
        if ( ( cnt & 3 ) == 0 )
        {
            EntryAfterImage( &m_eai );
            if ( cnt == 0 )
            {
                ccSeOn( 229 );
            }
        }
        break;
    }
    dirc[2] = moveDirc;
}

/*
================
ccBoss04::OnThinkEscape
================
*/
#ifdef NON_MATCHING // 00495a50 OnThinkEscape__8ccBoss04Fv OPEN: 116 of 127 words, size: retail loads the pi constant before targetDirc and keeps a centerDist < 1500 compare after IsValidArea whose result nothing reads (an inline helper not recovered)
void ccBoss04::OnThinkEscape()
{
    float d;

    switch ( actProccess )
    {
    case 0:
        d = PI + targetDirc;
        if ( d > PI )
        {
            d -= PI * 2;
        }
        else if ( d < -PI )
        {
            d += PI * 2;
        }
        IsValidArea( posP );
        moveSpd = 100.0f;
        actProccess++;
        break;
    case 1:
        if ( actCount++ > 149 || targetDist > 1500.0f )
        {
            ChangeNextPattern();
            return;
        }
        if ( actCount > 60 )
        {
            moveSpd = 50.0f;
        }
        if ( actCount > 29 && !IsValidArea( posP ) )
        {
            ExecPattern( 6, 1500, 0, 0 );
            return;
        }
        if ( stop || condition.hold )
        {
            moveSpd = 0;
        }
        break;
    }
    ccSetDirc( &dirc[2], moveDirc, 256 );
}
#endif

/*
================
ccBoss04::OnThinkTransfer
================
*/
#ifdef NON_MATCHING // 00495c50 OnThinkTransfer__8ccBoss04Fv
void ccBoss04::OnThinkTransfer()
{
    // ENTRYAFTERIMAGE_T t;                     // sp+224
    float p[4];                              // sp+208
    float rot;                               // $f1
    float d[4];                              // sp+192
    int type;                                // v0
    int life;                                // v0
    int num;                                 // v0
    float outR;                              // sp+304
    float genR;                              // sp+304
    float v;                                 // sp+304
    float mat[4][4];                         // sp+128
    float offset[4];                         // sp+112
    // ENTRYAFTERIMAGE_T t;                     // sp+32
    float rotZ;                              // $f1
    // float t;                                 // $f1
    // TODO
}
#endif

/*
================
ccBoss04::OnThinkEpitaph
================
*/
void ccBoss04::OnThinkEpitaph()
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
ccBoss04::OnThinkEpitaphWave
================
*/
#ifdef NON_MATCHING // 00496310 OnThinkEpitaphWave__8ccBoss04Fv OPEN: 4 of 158 words, register/schedule: retail loads EntryFlash's 512.0f before the 384.0f (the same wall as OnThinkWave)
void ccBoss04::OnThinkEpitaphWave()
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
        if ( anm->frameNow == 25 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( anm->frameNow == 35 )
        {
            ccSeOn3D( 224, pos );
        }
        if ( anm->frameNow >= 40 )
        {
            if ( anm->frameNow == 40 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
                scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f,
                                       384.0f );
            }
            else if ( anm->frameNow == 55 )
            {
                ccBossSkillDamage( this, pos, 13 );
            }
            if ( checkCameraShakeRange( pos ) )
            {
                v[0] = 15.0f;
                v[1] = 15.0f;
                v[2] = 15.0f;
                v[3] = 1.0f;
                if ( bossCam )
                {
                    bossCam->QuakeCam( v );
                }
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( anmw, 0 );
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
ccBoss04::OnThinkDashCenter
================
*/
void ccBoss04::OnThinkDashCenter()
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
            EntryAfterImage( &m_eai );
            if ( actCount == 3 )
            {
                ccSeOn3DNote( 57, pos, 55 );
                ccSeOn3D( 229, pos );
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

/*
================
ccBoss04::OnThinkDead
================
*/
#ifdef NON_MATCHING // 00496770 OnThinkDead__8ccBoss04Fv OPEN: 2 of 63 words, register/schedule: retail loads BeginDeadEffect's 2000.0f into f13 and copies it to f12; ours loads f12 and copies to f13
void ccBoss04::OnThinkDead()
{
    switch ( actProccess )
    {
    case 0:
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        ccDeleteCmnd( this );
        m_effDead = BeginDeadEffect( 2000.0f, 2000.0f );
        actProccess++;
        break;
    case 1:
        if ( m_effDead && m_effDead->m_bEnabled == 0 )
        {
            m_effDead = 0;
        }
        if ( anmStatus && m_effDead == 0 )
        {
            OnExit();
        }
        break;
    }
}
#endif

/*
================
ccBoss04::OnThinkSkill
================
*/
void ccBoss04::OnThinkSkill()
{
    float vp[4];
    float d[4];
    float offset[4];
    float height;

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
            height = 200.0f;
            sceVu0CopyVector( vp, targetPos );
            vp[2] = height;
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            OnMagicCamera( vp, d, offset, 3 );
            {
                int s[3] = { 157, 158, 160 };

                m_skillID = s[abs( ccRand() % 3 )];
                m_effStart = effSkillStart( this, m_skillID, 0, 0 );
            }
            EraseCmndTarget();
            LockPlayer( 1 );
            actProccess++;
        }
        break;
    case 1:
        if ( m_effStart && m_effStart->endFlag )
        {
            m_effStart = 0;
        }
        if ( actCount++ >= 30 && m_effStart == 0 )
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
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( actCount++ == 15 )
        {
            UnlockPlayer();
            EntryCmndTarget();
            changeCamera( 2 );
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss04::OnThinkMagic
================
*/
void ccBoss04::OnThinkMagic()
{
    float vp[4];
    float d[4];
    float offset[4];
    float height;
    int cnt;
    int wt;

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
            m_stageEffId = BeginStageEffect( 0x64000000, 15, 15, 3000 );
            LockPlayer( 1 );
            EraseCmndTarget();
            height = 200.0f;
            sceVu0CopyVector( vp, targetPos );
            vp[2] = height;
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            OnMagicCamera( vp, d, offset, 3 );
            actProccess++;
        }
        break;
    case 1:
        if ( cnt == 60 )
        {
            int tbl[4] = { 227, 219, 203, 259 };

            m_skillID = tbl[abs( ccSys->count & 3 )];
            ccItemSkillRequest( this, targetChar, m_skillID, 1 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        switch ( m_skillID )
        {
        case 227:
            wt = 60;
            break;
        case 219:
        case 203:
            wt = 150;
            break;
        case 259:
            wt = 90;
            break;
        }
        if ( cnt == wt )
        {
            EndStageEffect( m_stageEffId, 0x64000000, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( cnt == 15 )
        {
            EntryCmndTarget();
            UnlockPlayer();
            changeCamera( 2 );
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            ChangeNextPattern();
        }
        break;
    }
}

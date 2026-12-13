// boss05.cpp -- TODO: one-line purpose

#include "source/boss05.h"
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
#include <string.h>

static char *Boss05AnmTbl[25] =
{
    0, 0, 0, "ANM_ex51act1",
    0, 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex5xnut", "ANM_ex5xact", "ANM_ex5xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0,
};

static char *boss05SlaveAnmTbl1[25] =
{
    "ANM_ex51nut", 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex5xnut", 0, "ANM_ex5xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0,
};

static char *boss05SlaveAnmTbl2[25] =
{
    "ANM_ex52nut", 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex5xnut", 0, "ANM_ex5xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0,
};

// the pattern tables: see ccBoss::ExecPatternIndex for the codes
static int boss05NormalActTbl[39] =
{
    2, 90, 4, 2, 60, 1, 2, 150,
    10, -1, 2, 60, 3, 2, 150, 15,
    2, 60, 4, 2, 90, 1, 3, 17,
    2, 120, 10, -1, 2, 150, 4, 2,
    60, 1, 3, 2, 150, 16, -1,
};

static int boss05SuperActTbl[47] =
{
    2, 90, 18, 2, 120, 3, 4, 2,
    60, 1, 3, 10, -1, 4, 1, 2,
    120, 17, 2, 150, 4, 2, 90, 1,
    3, 15, 3, 10, -1, 17, 2, 60,
    4, 2, 60, 1, 3, 2, 60, 10,
    -1, 16, 2, 150, 4, 1, -1,
};

static int boss05EpitaphActTbl[26] =
{
    2, 90, 4, 2, 60, 1, 3, 10,
    -1, 2, 60, 3, 11, 151, 2, 150,
    3, 19, 2, 60, 4, 2, 60, 1,
    19, -1,
};

/*
================
ccBoss05EffValid
================
*/
// invented name: whether the effect manager still holds eff (retail loads the
// argument before the manager)
static inline unsigned char ccBoss05EffValid( ccIBossEff *eff )
{
    return _g_bossEffManager->IsValidAdrs( eff );
}

/*
================
ccBoss05Flash
================
*/
// invented name: the white flash of the wave and talk scenes (retail inlines
// it)
static inline void ccBoss05Flash( void )
{
    ccEntryScreenFlash( 15, 0x80e0ffff, SCREEN_WIDTH, SCREEN_HEIGHT );
}

/*
================
ccBoss05Param
================
*/
// invented name: the parameter block of a boss or one of its brothers
static inline ccBossParam *ccBoss05Param( ccChar *ch )
{
    return (ccBossParam *)ch->personality;
}

/*
================
ccBoss05SetTransparency
================
*/
// invented name: fades a brother (retail inlines it into OnThinkKerse)
static inline void ccBoss05SetTransparency( ccBoss05Brother *br, float t )
{
    br->transparency = t;
    br->setTransparency = t;
}

/*
================
ccBoss05PlaceBrother
================
*/
// invented name: puts a brother at a master-relative offset (retail inlines it
// into OnThinkDead)
static inline void ccBoss05PlaceBrother( ccBoss05Brother *br, float *offset )
{
    ( (ccBoss05 *)br->master )->TransPosB2W( br->pos, offset );
    sceVu0CopyVector( br->m_posB, offset );
}

/*
================
ccBoss05DeadCamera
================
*/
// invented name: puts the camera at offset (rotated by d) from the view point
// and switches to it (retail inlines it into OnThinkDead; compare
// ccBoss07::OnMagicCamera)
static inline void ccBoss05DeadCamera( float *vp, float *d, float *offset )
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
    changeCamera( 3 );
    cameraSetPos( cp, 3 );
    cameraSetView( vp, 3 );
}

/*
================
ccBoss05CopyPos
================
*/
// invented name: takes a character's position
static inline void ccBoss05CopyPos( ccBoss05 *b, ccChar *ch )
{
    sceVu0CopyVector( b->pos, ch->pos );
}

/*
================
ccBoss05CopyDirc
================
*/
// invented name: takes a character's direction
static inline void ccBoss05CopyDirc( ccBoss05 *b, ccChar *ch )
{
    sceVu0CopyVector( b->dirc, ch->dirc );
}

/*
================
ccThBoss05Delete
================
*/
static void ccThBoss05Delete( void *bs )
{
    delete (ccBoss05 *)bs;
}

/*
================
ccThBoss05
================
*/
void ccThBoss05( ccTscb *tscb )
{
    ccBoss05 *bs;

    tscb->name = "BOSS05";
    bs = new ccBoss05;
    tscb->func = ccThBoss05Delete;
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
ccBoss05::ccBoss05
================
*/
ccBoss05::ccBoss05()
{
    float tr[4];
    ccBoss05Brother *slv;

    SetBaseParam( ccGetBossParam( 4 ), &param );
    actAnmTbl = Boss05AnmTbl;
    OffExit();
    OnDraw();
    OnCheatHP();
    ccBoss05CopyPos( this, plw.pw );
    ccBoss05CopyDirc( this, plw.pw );
    pos[1] -= 500.0f;
    OffBodyHit();
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x51" );
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    clumpx = 0;
    clumpw = 0;
    anm = new ccAnm;
    anmw = new ccAnm;
    m_effDead = 0;
    slaveNum[0] = 2;
    slaveCtrl[0] = new ccBoss05Brother[2];
    slv = (ccBoss05Brother *)slaveCtrl[0];
    ccVu0ClearVector( tr );
    tr[0] = 300.0f;
    slv->Init( this, tr, 0 );
    ( (ccBoss05 *)slv->master )->TransPosB2W( slv->pos, tr );
    sceVu0CopyVector( slv->m_posB, tr );
    sceVu0CopyVector( slv->dirc, dirc );
    m_brotherP = slv;
    slv++;
    tr[0] = -300.0f;
    slv->Init( this, tr, 1 );
    ( (ccBoss05 *)slv->master )->TransPosB2W( slv->pos, tr );
    sceVu0CopyVector( slv->m_posB, tr );
    sceVu0CopyVector( slv->dirc, dirc );
    m_brotherM = slv;
    m_effStart = 0;
    m_skillID = 0;
    EntrySlave( 0, 0 );
    EntrySlave( 0, 0 );
    InitCenterPos();
    InitStageEffect();
    InitBossCamera( 200.0f, 1500.0f );
    ChangeAction( 0, 0, 4 );
    SetPatternMode( 0 );
}

/*
================
ccBoss05::~ccBoss05
================
*/
ccBoss05::~ccBoss05()
{
    delete anm;
    delete anmw;
    delete clump;
    delete[] (ccBoss05Brother *)slaveCtrl[0];
}

/*
================
ccBoss05::CalcRealEx
================
*/
void ccBoss05::CalcRealEx( int flag )
{
    int siz;
    ccBossParamData *dt;
    ccBossParam *b;

    dt = ccGetBossParam( base->id );
    b = (ccBossParam *)personality;
    b->real = dt->elm;
    if ( flag == 0 )
    {
        ConditionTimeCount();
    }
    ConditionBattleEffect();
    ccAddParamElement( &b->real, &b->temp, 32767, 0 );
    if ( flag == 0 && b->PPcount != 0 && b->PP >= 0
         && ( b->PPcount--, b->PPcount <= 0 ) )
    {
        b->PPcount = 0;
        b->PPrestore++;
        if ( b->PPrestore >= 2 )
        {
            b->PPrestore = 2;
            b->PP = dt->maxPP * 3 / 4;
        }
        else
        {
            b->PP = dt->maxPP / 2;
        }
        siz = 2;
        if ( base->id == 0 )
        {
            siz = 1;
        }
        effProtect( m_brotherP, 1, siz );
        ccMenu->SetProtect( 1, m_brotherP );
        effProtect( m_brotherM, 1, siz );
        ccMenu->SetProtect( 1, m_brotherM );
    }
    if ( flag == 0 && game->area != 0 )
    {
        DispConditionEffect();
    }
}

/*
================
ccBoss05::TransPosB2W
================
*/
void ccBoss05::TransPosB2W( float *o, float *i )
{
    float pvec[4];
    float mat[4][4];
    // the debug info records p; nothing reads it
    ccBoss05 *p = 0;

    sceVu0UnitMatrix( mat );
    sceVu0CopyVector( pvec, pos );
    sceVu0TransMatrix( mat, mat, pvec );
    sceVu0ApplyMatrix( o, mat, i );
}

/*
================
ccBoss05::PreDrawAnm
================
*/
void ccBoss05::PreDrawAnm()
{
    // the debug info records act; nothing reads it
    int act = 0;

    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYX( pos, dirc );
}

/*
================
ccBoss05::ExecPatternIndex
================
*/
int ccBoss05::ExecPatternIndex( int *patTbl, int index )
{
    int pattern;
    // the debug info records an; nothing reads it
    short an = 0;
    int af;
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
    // where the index restarts when the table wraps (retail loads it here)
    af = 1;
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( pattern == -1 )
    {
        pattern = patTbl[0];
        index = af;
    }
    patNum = pattern;
    switch ( pattern )
    {
    case 1:
        if ( CheckEpitaph() )
        {
            ChangeAction( 13, 3, 4 );
        }
        else
        {
            ChangeAction( 4, 3, 4 );
        }
        break;
    case 15:
        ChangeAction( 3, 3, 4 );
        break;
    case 16:
        ChangeAction( 5, 3, 4 );
        break;
    case 10:
        index++;
        ChangeAction( 20, 3, 4 );
        break;
    case 9:
    case 11:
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
            ChangeAction( 20, 3, 4 );
        }
        else
        {
            ccChar *target;

            id = patTbl[index++];
            target = pattern == 9 ? targetChar : this;
            if ( pattern == 11 )
            {
                ccItemSkillRequest( m_brotherM, m_brotherP, id, 0 );
                ccItemSkillRequest( m_brotherM, m_brotherM, id, 0 );
            }
            else
            {
                ccItemSkillRequest( m_brotherM, target, id, 0 );
            }
            ExecPattern( 2, 60, 0, 0 );
        }
        break;
    case 17:
        ChangeAction( 21, 3, 4 );
        break;
    case 18:
        ChangeAction( 6, 3, 4 );
        break;
    case 19:
        ChangeAction( 22, 3, 4 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( patTbl, _index );
        break;
    }
    return index;
}

/*
================
ccBoss05::SetPatternMode
================
*/
void ccBoss05::SetPatternMode( int m )
{
    int *tbl;

    tbl = 0;
    switch ( m )
    {
    case 0:
        tbl = boss05NormalActTbl;
        break;
    case 1:
        tbl = boss05SuperActTbl;
        break;
    case 2:
        tbl = boss05EpitaphActTbl;
        break;
    }
    SetPatternTbl( tbl );
    m_patMode = m;
    patIndex = ExecPatternIndex( tbl, 0 );
}

/*
================
ccBoss05::IsValidArea
================
*/
int ccBoss05::IsValidArea( float *_posP )
{
    float _pos[4];
    float mx;
    float my;
    float x;
    float y;

    ccTransPosP2W( _pos, _posP );
    mx = BOSS_AREA_RANGE + centerPos[0] - 500.0f;
    my = BOSS_AREA_RANGE + centerPos[1] - 500.0f;
    x = fabs( _pos[0] );
    y = fabs( _pos[1] );
    if ( x < mx && y < my )
    {
        return 1;
    }
    return 0;
}

/*
================
ccBoss05::Affect
================
*/
void ccBoss05::Affect()
{
    // TODO
}

/*
================
ccBoss05::Main
================
*/
void ccBoss05::Main()
{
    int y;
    int x;
    int i;
    ccChar *ch;

    if ( !exit )
    {
        CalcRealEx( 0 );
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
        if ( m_brotherP->condition.hold != 0 || m_brotherM->condition.hold != 0 )
        {
            condition.hold = 1;
        }
        else
        {
            condition.hold = 0;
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
                    ch->EntryAffect( this, 5, 32767, 0, 0 );
                }
            }
            x = bReserveForbidMenu == 1 ? 1 : 0;
            if ( x && ccMenu->forbid == 0 && ccMenu->CheckMenuType() == -1 )
            {
                ccMenu->Forbid();
                if ( bReserveForbidChatExcept )
                {
                    ccMenu->forbidChatExcept = 1;
                }
                bReserveForbidMenu = 0;
                bReserveForbidChatExcept = 0;
            }
            if ( ( (ccBossParam *)personality )->PPcount > 0 )
            {
                ( (ccBossParam *)personality )->PPcount++;
            }
        }
        else
        {
            y = bReserveForbidMenu == -1 ? 1 : 0;
            if ( y && ccMenu->CheckMenuType() == -1 )
            {
                ccMenu->forbid = 0;
                ccMenu->forbidChatExcept = 0;
                bReserveForbidMenu = 0;
                bReserveForbidChatExcept = 0;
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
        ccBoss05Param( m_brotherP )->PPcount = ccBoss05Param( this )->PPcount;
        ccBoss05Param( m_brotherM )->PPcount = ccBoss05Param( this )->PPcount;
        Slave();
        m_slaveHold = 0;
        if ( effSW )
        {
            DrawBossEffect();
        }
        if ( stageSW )
        {
            DrawStageEffect();
        }
        condition.hold = 0;
    }
}

/*
================
ccBoss05::Move
================
*/
void ccBoss05::Move()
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
}

/*
================
ccBoss05::ChangeAction
================
*/
void ccBoss05::ChangeAction( short act, short forbid, int af )
{
    ccBoss::ChangeAction( act, forbid, af );
    m_brotherP->Order( act );
    m_brotherM->Order( act );
    m_actSubCount = 0;
    m_actSubProccess = 0;
}

/*
================
ccBoss05::Think
================
*/
void ccBoss05::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
        OnThinkDmg();
        break;
    case 2:
        OnThinkDmg();
        break;
    case 3:
        OnThinkKerse();
        break;
    case 4:
        OnThinkWave();
        break;
    case 5:
        OnThinkTalk();
        break;
    case 6:
        OnThinkDataDrainAtk();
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
    case 15:
        OnThinkNeutral();
        break;
    case 18:
        OnThinkChase();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 20:
        OnThinkSkill();
        break;
    case 21:
        OnThinkTornade();
        break;
    case 7:
        OnThinkDashCenter();
        break;
    case 8:
        OnThinkWander();
        break;
    case 22:
        OnThinkMagic();
        break;
    default:
        ccASSERT( 0 );
        break;
    }
}

/*
================
ccBoss05::OnThinkNeutral
================
*/
void ccBoss05::OnThinkNeutral()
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
ccBoss05::OnThinkDrain
================
*/
void ccBoss05::OnThinkDrain()
{
    ChangeAction( 12, 3, 4 );
    SetPatternMode( 2 );
}

/*
================
ccBoss05::OnThinkDead
================
*/
void ccBoss05::OnThinkDead()
{
    float posB[4];
    float d;
    float mat[4][4];
    float vp[4];
    float offset[4];
    float dirc[4];

    switch ( actProccess )
    {
    case 0:
        OffBodyHit();
        m_brotherP->Order( 14 );
        m_brotherM->Order( 14 );
        d = centerDirc;
        d = PI / 2 + d;
        if ( d > PI )
        {
            d -= PI * 2;
        }
        ccVu0ClearVector( posB );
        posB[0] = 300.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, PI / 2 );
        sceVu0RotMatrixZ( mat, mat, d );
        sceVu0ApplyMatrix( posB, mat, posB );
        ccBoss05PlaceBrother( m_brotherP, posB );
        d = centerDirc - PI / 2;
        if ( d < -PI )
        {
            d += PI * 2;
        }
        ccVu0ClearVector( posB );
        posB[0] = 300.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, PI / 2 );
        sceVu0RotMatrixZ( mat, mat, d );
        sceVu0ApplyMatrix( posB, mat, posB );
        ccBoss05PlaceBrother( m_brotherM, posB );
        ccVu0ClearVector( dirc );
        ccVu0ClearVector( offset );
        sceVu0CopyVector( vp, pos );
        offset[0] = 3000.0f;
        offset[2] = 100.0f;
        vp[2] += 500.0f;
        dirc[2] = centerDirc;
        ccBoss05DeadCamera( vp, dirc, offset );
        actProccess++;
        break;
    case 1:
        break;
    }
}

/*
================
ccBoss05::OnThinkEscape
================
*/
void ccBoss05::OnThinkEscape()
{
    float md;
    float d;
    int cnt;

    cnt = actCount++;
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
    if ( !IsValidArea( posP ) )
    {
        actDirc[2] = centerDirc;
    }
    ccSetDirc( &moveDirc, actDirc[2], 256 );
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
            if ( !IsValidArea( posP ) )
            {
                moveDirc = centerDirc;
            }
            moveSpd = 100.0f;
            actProccess++;
        }
        break;
    case 1:
        if ( cnt >= 60 )
        {
            moveSpd = 30.0f;
        }
        if ( cnt == 300 )
        {
            ChangeNextPattern();
        }
        else if ( stop || condition.hold )
        {
            moveSpd = 0;
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkDmg
================
*/
void ccBoss05::OnThinkDmg()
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

/*
================
ccBoss05::OnThinkKerse
================
*/
void ccBoss05::OnThinkKerse()
{
    switch ( actProccess )
    {
    case 0:
    {
        float camPos[4];
        float camView[4];
        float camPosP[4];
        float talkPosP[4];

        targetChar = SelectTarget( 11, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            LockPlayer( 1 );
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
            m_transparency = 1.0f;
            transparency = 1.0f;
            setTransparency = 1.0f;
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            CalcEffectCameraPos( targetPos, 1500.0f, camPos );
            camPos[2] = 50.0f;
            sceVu0CopyVector( camView, targetPos );
            camView[2] = 200.0f;
            changeCamera( 3 );
            cameraSetPos( camPos, 3 );
            cameraSetView( camView, 3 );
            CalcEffectCameraPos( targetPos, -500.0f, m_talkPos );
            ccTransPosW2P( talkPosP, m_talkPos );
            ccTransPosW2P( camPosP, camPos );
            ccVu0ClearVector( m_talkDirc );
            m_talkDirc[2] = ccGetDirc( talkPosP, camPosP );
            actProccess++;
        }
        break;
    }
    case 1:
    {
        float t;

        t = m_transparency;
        ccBoss05SetTransparency( m_brotherP, t );
        ccBoss05SetTransparency( m_brotherM, t );
        if ( t - 0.06666667f < 0.0f )
        {
            m_brotherP->OffDraw();
            m_brotherM->OffDraw();
            m_transparency = 1.0f;
            actProccess++;
        }
        else
        {
            m_transparency = t - 0.06666667f;
        }
        break;
    }
    case 2:
    {
        float tpos[4];
        float t;

        if ( anm->frameNow == 75 )
        {
            ccSeOn( 234 );
        }
        else if ( anm->frameNow == 0 )
        {
            ccSeOnNote( 191, 50 );
            ccSeOn( 191 );
        }
        else if ( anm->frameNow >= 80 )
        {
            t = m_transparency;
            t -= 0.033333335f;
            if ( t < 0.0f )
            {
                t = 0.0f;
                sceVu0CopyVector( tpos, targetPos );
                m_effAdrs = ccGetBossEffAdrs( ccBossEffFinalPhotonFlashCreate( tpos ) );
                actCount = 0;
                actProccess++;
                m_transparency = 0.0f;
            }
            transparency = t;
            setTransparency = t;
            m_transparency = t;
        }
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( m_talkPos, m_talkDirc );
        Draw();
        break;
    }
    case 3:
        if ( actCount++ == 15 )
        {
            ccBossSkillDamage( m_brotherM, targetPos, 19 );
        }
        if ( m_effAdrs->m_bEnabled == 0 )
        {
            m_brotherP->OnDraw();
            m_brotherM->OnDraw();
            actCount = 0;
            actProccess++;
        }
        break;
    case 4:
    {
        float t;

        t = m_transparency;
        t += 0.06666667f;
        if ( t > 1.0f )
        {
            t = 1.0f;
            actProccess++;
        }
        m_transparency = t;
        ccBoss05SetTransparency( m_brotherP, t );
        ccBoss05SetTransparency( m_brotherM, t );
        break;
    }
    case 5:
        if ( actCount++ == 15 )
        {
            EndStageEffect( m_stageEff, 0x80000000, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 6:
        if ( actCount++ == 15 )
        {
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            changeCamera( 2 );
            UnlockPlayer();
            OffDraw();
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkWander
================
*/
void ccBoss05::OnThinkWander()
{
    switch ( actProccess )
    {
    case 0:
        actDirc[2] = ccRandF( PI );
        actProccess++;
        break;
    case 1:
        moveSpd = 30.0f;
        if ( !IsValidArea( posP ) )
        {
            ExecPattern( 6, 500, 0, 0 );
        }
        else
        {
            if ( stop || condition.hold != 0 )
            {
                moveSpd = 0;
            }
            else
            {
                ccSetDirc( &moveDirc, actDirc[2], 256 );
                dirc[2] = moveDirc;
            }
            if ( actCount++ == 120 )
            {
                ChangeNextPattern();
            }
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkMagic
================
*/
void ccBoss05::OnThinkMagic()
{
    int id;
    float vp[4];
    float d[4];
    float offset[4];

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
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
            LockPlayer( 1 );
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            actProccess++;
            sceVu0CopyVector( vp, targetPos );
            ccVu0ClearVector( d );
            ccVu0ClearVector( offset );
            d[2] = targetDirc;
            offset[0] = 1500.0f;
            offset[2] = 100.0f;
            vp[2] += 200.0f;
            ccBoss05DeadCamera( vp, d, offset );
        }
        break;
    case 1:
        if ( actCount++ == 15 )
        {
            int tbl[4] = { 200, 212, 232, 264 };

            id = tbl[abs( ccRand() ) & 3];
            ccItemSkillRequest( m_brotherM, targetChar, id, 0 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ == 60 )
        {
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( actCount++ == 15 )
        {
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            changeCamera( 2 );
            EndStageEffect( m_stageEff, 0x64000000, 15 );
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkDataDrainAtk
================
*/
void ccBoss05::OnThinkDataDrainAtk()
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
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 72, 1 << pn );
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            if ( ccCheckTarget( targetChar ) )
            {
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
            }
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkDashCenter
================
*/
void ccBoss05::OnThinkDashCenter()
{
    float tpP[4];

    SpdUp( 50.0f, 50.0f );
    switch ( actProccess )
    {
    case 0:
        m_brotherP->EraseCmndTarget();
        m_brotherM->EraseCmndTarget();
        actProccess++;
        ccSeOn3D( 229, pos );
        break;
    case 1:
        if ( ( actCount & 3 ) == 3 )
        {
            m_brotherM->EntryAfterImage( 0 );
            m_brotherP->EntryAfterImage( 0 );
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
            m_brotherP->EntryAffect( this, 5, 0, 0, 0 );
            m_brotherM->EntryAffect( this, 5, 0, 0, 0 );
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
        m_brotherP->EntryCmndTarget();
        m_brotherM->EntryCmndTarget();
        ChangeNextPattern();
        break;
    }
}

/*
================
ccBoss05::OnThinkTornade
================
*/
void ccBoss05::OnThinkTornade()
{
    float vp[4];
    float offset[4];
    float d[4];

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
            LockPlayer( 1 );
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            ccVu0ClearVector( d );
            ccVu0ClearVector( offset );
            sceVu0CopyVector( vp, targetPos );
            vp[2] += 200.0f;
            d[2] = targetDirc;
            offset[0] = 1500.0f;
            ccBoss05DeadCamera( vp, d, offset );
            actCount = 0;
            actProccess++;
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkSkill
================
*/
#ifdef NON_MATCHING // 0049a4e0 OnThinkSkill__8ccBoss05Fv OPEN: 32 of 316 words, register/schedule: s[4] init copy placement and stack slots
void ccBoss05::OnThinkSkill()
{
    int id;
    ccBoss *creator;
    float height;
    float vp[4];
    float d[4];
    float offset[4];

    ccSetDirc( &dirc[2], targetDirc, 256 );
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
            int s[4] = { 157, 158, 159, 160 };

            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            m_stageEff = BeginStageEffect( 0x64000000, 15, 15, 30000 );
            id = abs( ccRand() & 3 );
            m_skillID = s[id];
            if ( id < 2 )
            {
                creator = m_brotherP;
            }
            else
            {
                creator = m_brotherM;
            }
            m_effStart = effSkillStart( creator, m_skillID, 0, 0 );
            height = 200.0f;
            sceVu0CopyVector( vp, targetPos );
            vp[2] = height;
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            ccBoss05DeadCamera( vp, d, offset );
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            LockPlayer( 1 );
            actProccess++;
        }
        break;
    case 1:
        if ( actCount++ >= 15 && m_effStart && m_effStart->endFlag )
        {
            ccBoss *creator;
            int id;

            id = m_skillID;
            if ( id == 157 || id == 158 )
            {
                creator = m_brotherP;
            }
            else
            {
                creator = m_brotherM;
            }
            creator->EntryCmndTarget();
            ccItemSkillCompel( creator, targetChar, id, 0 );
            creator->EraseCmndTarget();
            m_effStart = 0;
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( actCount++ == 50 )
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
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ( (EVENTAREAB0 *)worldman->eventmap )->SwitchLayer();
            changeCamera( 2 );
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss05::OnThinkTalk
================
*/
void ccBoss05::OnThinkTalk()
{
    int pn;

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
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 71, 1 << pn );
            LockPlayer( 0 );
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            ccBossSkillDamage( m_brotherM, targetChar, 20 );
            ccBoss05Flash();
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkWave
================
*/
void ccBoss05::OnThinkWave()
{
    float v[4];
    float bpos0[4];
    float bpos1[4];
    float bdirc0[4];
    float bdirc1[4];
    int cnt;

    cnt = actCount++;
    if ( ( (ccBossParam *)personality )->PPcount > 0 )
    {
        ( (ccBossParam *)personality )->PPcount++;
    }
    switch ( actProccess )
    {
    case 0:
        m_brotherP->EraseCmndTarget();
        m_brotherM->EraseCmndTarget();
        m_brotherP->OffBodyHit();
        m_brotherM->OffBodyHit();
        actProccess++;
        break;
    case 1:
        if ( cnt >= 115 )
        {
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
            if ( cnt == 115 )
            {
                ccBoss05Flash();
                sceVu0CopyVector( bpos0, m_brotherP->pos );
                sceVu0CopyVector( bpos1, m_brotherM->pos );
                m_brotherP->CopyDircB( bdirc0 );
                m_brotherM->CopyDircB( bdirc1 );
                ccBossEffWaveShockCreate( bpos0, dirc, 1.0f );
                ccBossEffWaveShockCreate( bpos1, dirc, 1.0f );
            }
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkChase
================
*/
void ccBoss05::OnThinkChase()
{
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 7, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            moveSpd = 100.0f;
            m_brotherP->EraseCmndTarget();
            m_brotherM->EraseCmndTarget();
            actProccess++;
        }
        break;
    case 1:
        dirc[2] = moveDirc = targetDirc;
        sceVu0CopyVector( m_brotherP->dirc, dirc );
        sceVu0CopyVector( m_brotherM->dirc, dirc );
        if ( actCount++ == 60 || targetDist < 300.0f )
        {
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ChangeNextPattern();
        }
        else if ( !IsValidArea( posP ) )
        {
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ExecPattern( 6, 500, 0, 0 );
        }
        break;
    }
}

/*
================
ccBoss05::OnThinkEpitaph
================
*/
void ccBoss05::OnThinkEpitaph()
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
ccBoss05::OnThinkEpitaphWave
================
*/
void ccBoss05::OnThinkEpitaphWave()
{
    float v[4];
    float bpos0[4];
    float bpos1[4];
    float bdirc0[4];
    float bdirc1[4];
    int cnt;

    cnt = actCount++;
    switch ( actProccess )
    {
    case 0:
        m_brotherP->EraseCmndTarget();
        m_brotherM->EraseCmndTarget();
        m_brotherP->OffBodyHit();
        m_brotherM->OffBodyHit();
        actProccess++;
        break;
    case 1:
        if ( cnt >= 115 )
        {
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
            if ( cnt == 115 )
            {
                ccBoss05Flash();
                sceVu0CopyVector( bpos0, m_brotherP->pos );
                sceVu0CopyVector( bpos1, m_brotherM->pos );
                m_brotherP->CopyDircB( bdirc0 );
                m_brotherM->CopyDircB( bdirc1 );
                ccBossEffWaveShockCreate( bpos0, dirc, 1.0f );
                ccBossEffWaveShockCreate( bpos1, dirc, 1.0f );
            }
        }
        break;
    }
}

/*
================
ccBoss05::Slave
================
*/
void ccBoss05::Slave()
{
    ccBoss05Brother *br0;
    ccBoss05Brother *br1;
    float p0[4];
    float p1[4];

    br0 = m_brotherP;
    br1 = m_brotherM;
    sceVu0CopyVector( p0, br0->posP );
    sceVu0CopyVector( p1, br1->posP );
    br0->m_dircB[2] = ccGetDirc( p0, posP );
    br1->m_dircB[2] = ccGetDirc( p1, posP );
    br0->Main();
    br1->Main();
}

/*
================
ccBoss05::EntrySlave
================
*/
int ccBoss05::EntrySlave( int sn, int on )
{
    int ret;
    ccBoss05Brother *slv;
    int i;

    ret = -1;
    slv = (ccBoss05Brother *)slaveCtrl[sn];
    for ( i = 0; i < slaveNum[sn]; i++ )
    {
        if ( slv->CheckExit() )
        {
            slv->OffExit();
            slv->OnDraw();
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
ccBoss05::SendMessage
================
*/
#ifdef NON_MATCHING // 0049b680 SendMessage__8ccBoss05FP15ccBoss05Brotheri OPEN: 10 of 746 words, register/schedule: the P-brother flag test (five sites) loads the offset constant before the brother pointer
void ccBoss05::SendMessage( ccBoss05Brother *br, int msg )
{
    short shp;
    float hitOffset[4];
    float vp[4];
    float cp[4];
    short hp = br->HP;
    short mhp = br->maxHP;
    short p0 = br->affectParam[0];
    int atype = br->affectType;

    switch ( msg )
    {
    case 0:
        switch ( atype )
        {
        case 1:
        case 3:
            if ( checkPartyAnnihilation() || compulsionGameOver )
            {
                break;
            }
            if ( cheatHP )
            {
                hp -= p0 / 10;
                if ( hp < mhp / 2 )
                {
                    hp = mhp / 2;
                }
                if ( ( (ccBossParam *)br->personality )->PPcount >= 0 )
                {
                    ccBoss05Param( this )->PPcount = ( (ccBossParam *)br->personality )->PPcount;
                }
                if ( ( (ccBossParam *)br->personality )->PPcount == 300 )
                {
                    ccBoss05Brother *p;

                    p = m_brotherP;
                    if ( br == p )
                    {
                        p = m_brotherM;
                    }
                    effProtect( p, 0, 2 );
                    ccBoss05Param( p )->PP = 0;
                    ccBoss05Param( p )->PPcount = 300;
                }
                ccBoss05Param( this )->PP = br->GetPP();
                if ( br == m_brotherP )
                {
                    ccBoss05Param( m_brotherM )->PP = br->GetPP();
                }
                else
                {
                    ccBoss05Param( m_brotherP )->PP = br->GetPP();
                }
            }
            else
            {
                hp -= p0;
            }
            if ( hp <= 0 )
            {
                hp = 0;
                OffBossCamera();
                ccClearSpcCondition();
                LockPlayer( 0 );
                m_brotherP->EraseCmndTarget();
                m_brotherM->EraseCmndTarget();
                ccSqFade( 0, 0, 30, 3 );
                ChangeAction( 14, 2, 4 );
            }
            else if ( affectType == 1 )
            {
                ChangeAction( ccGetDmgActNum(), 0, 4 );
            }
            HP = hp;
            m_brotherP->HP = hp;
            m_brotherM->HP = hp;
            if ( m_patMode == 0 )
            {
                shp = GetPP();
                if ( shp >= ( GetMaxPP() >> 1 ) )
                {
                    SetPatternMode( 1 );
                }
            }
            break;
        case 7:
        case 9:
            ccEntryFlyFontNew( 20, p0, m_brotherP->pos, this, 1.0f, 1.0f );
            ccEntryFlyFontNew( 20, p0, m_brotherM->pos, this, 1.0f, 1.0f );
            hp += p0;
            if ( hp > mhp )
            {
                hp = mhp;
            }
            HP = hp;
            m_brotherP->HP = hp;
            m_brotherM->HP = hp;
            break;
        case 13:
            ChangeAction( 11, 2, 4 );
            br->affectType = 0;
            cheatHP = 0;
            break;
        case 21:
            m_brotherP->SetBaseParam( ccGetBossParam( 4 ), &param );
            m_brotherM->SetBaseParam( ccGetBossParam( 4 ), &param );
            HP = 6000;
            maxHP = 6000;
            ccBoss05Param( this )->PP = -1;
            ccBoss05Param( this )->PPcount = 0;
            ccBoss05Param( m_brotherP )->PP = -1;
            ccBoss05Param( m_brotherM )->PP = -1;
            ccBoss05Param( m_brotherP )->PPcount = 0;
            ccBoss05Param( m_brotherM )->PPcount = 0;
            m_brotherP->HP = 6000;
            m_brotherM->HP = 6000;
            m_brotherP->maxHP = 6000;
            m_brotherM->maxHP = 6000;
            break;
        }
        break;
    case 1:
    {
        ccBoss05Brother *p;

        sceVu0CopyVector( hitOffset, br->bodyHit.offset );
        if ( br != m_brotherP )
        {
            p = m_brotherP;
        }
        else
        {
            p = m_brotherM;
        }
        p->m_bTransInvOffset = 1;
        sceVu0CopyVector( p->m_invOffset, hitOffset );
        break;
    }
    case 5:
        if ( m_brotherP->m_sendMsgFlag[msg] && m_brotherM->m_sendMsgFlag[msg] )
        {
            sceVu0CopyVector( m_prevPos, pos );
            sceVu0CopyVector( pos, targetPos );
            sceVu0CopyVector( vp, pos );
            CalcEffectCameraPos( vp, 1500.0f, cp );
            cp[2] += 100.0f;
            vp[2] += 200.0f;
            cameraSetPos( cp, 3 );
            cameraSetView( vp, 3 );
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
        }
        break;
    case 6:
        if ( m_brotherP->m_sendMsgFlag[msg] && m_brotherM->m_sendMsgFlag[msg] )
        {
            changeCamera( 2 );
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    case 7:
        if ( m_brotherP->m_sendMsgFlag[msg] && m_brotherM->m_sendMsgFlag[msg] )
        {
            int tbl[4] = { 200, 212, 232, 264 };

            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                ccItemSkillRequest( m_brotherM, targetChar, tbl[abs( ccRand() & 3 )], 0 );
            }
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
        }
        break;
    case 2:
        if ( m_brotherP->m_sendMsgFlag[msg] && m_brotherM->m_sendMsgFlag[msg] )
        {
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
            ChangeNextPattern();
        }
        break;
    case 4:
        if ( m_brotherP->m_sendMsgFlag[msg] && m_brotherM->m_sendMsgFlag[msg] )
        {
            OnExit();
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
        }
        break;
    case 3:
        if ( br == m_brotherP )
        {
            m_brotherM->EntryAffect( br, 5, 0, 0, 0 );
        }
        else
        {
            m_brotherP->EntryAffect( br, 5, 0, 0, 0 );
        }
        break;
    }
}
#endif

/*
================
ccBoss05Brother::ccBoss05Brother
================
*/
ccBoss05Brother::ccBoss05Brother()
{
    m_parent = 0;
    memset( m_sendMsgFlag, 0, sizeof( m_sendMsgFlag ) );
}

/*
================
ccBoss05Brother::~ccBoss05Brother
================
*/
ccBoss05Brother::~ccBoss05Brother()
{
    delete anmw;
    anmw = 0;
    delete anm;
    anm = 0;
}

/*
================
ccBoss05Brother::Init
================
*/
#ifdef NON_MATCHING // 0049c410 Init__15ccBoss05BrotherFP8ccBoss05Pfi OPEN: 10 of 242 words, register/schedule: stack slots of the two inlined TransPosB2W instances are swapped
void ccBoss05Brother::Init( ccBoss05 *_master, float *offset, int id )
{
    ENTRYAFTERIMAGE_T *t;

    SetMaster( _master, id );
    if ( id == 0 )
    {
        SetBaseParam( ccGetBossParam( 40 ), &param );
    }
    else
    {
        SetBaseParam( ccGetBossParam( 41 ), &param );
    }
    ( (ccBoss05 *)master )->TransPosB2W( pos, offset );
    sceVu0CopyVector( m_posB, offset );
    _master->TransPosB2W( pos, offset );
    if ( id & 1 )
    {
        actAnmTbl = boss05SlaveAnmTbl2;
    }
    else
    {
        actAnmTbl = boss05SlaveAnmTbl1;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x51" );
    clump = 0;
    anm = new ccAnm;
    ChangeAction( 0, 0, 4 );
    anmw = new ccAnm;
    anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunkAdrsF( "ANM_xx11wave", 0 ), 0 );
    m_effDead = 0;
    m_parent = _master;
    m_fRad = 0;
    m_bWaveEnd = 0;
    m_bTransInvOffset = 0;
    m_moveSpdB = 0;
    m_moveDircB = 0;
    m_effDead = 0;
    m_fRadSpd = PI / 36;
    m_fRadAccel = PI / 18;
    m_bTornadeGenFlag = 0;
    ccVu0ClearVector( m_moveVectorB );
    ccVu0ClearVector( m_dircB );
    ccVu0ClearVector( m_tornadeStartPos );
    ccEntryCmnd( this );
    InitAfterImage( anm, 30 );
    t = &m_ai;
    t->maxFrame = 30.0f;
    t->color = -1;
    t->colorAlpha = 50.0f;
    t->colorSpd = 0;
    t->transparency = 0.5f;
    t->transSpd = ( t->transparency - 1.0f ) / t->maxFrame;
}
#endif

/*
================
ccBoss05Brother::Move
================
*/
void ccBoss05Brother::Move()
{
    float spd;
    ccBoss05 *parent;
    float mat[4][4];
    float spdB;
    float moveDircB;

    spdB = m_moveSpdB;
    moveDircB = m_moveDircB;
    parent = (ccBoss05 *)master;
    if ( spdB != 0 )
    {
        m_posB[0] += spdB * sinf( moveDircB );
        m_posB[1] -= spdB * cosf( moveDircB );
    }
    sceVu0UnitMatrix( mat );
    sceVu0TransMatrix( mat, mat, m_moveVectorB );
    sceVu0ApplyMatrix( m_posB, mat, m_posB );
    parent->TransPosB2W( pos, m_posB );
    ccTransPosW2P( posP, pos );
    spd = moveSpd;
    if ( spd != 0 )
    {
        posP[0] += spd * sinf( moveDirc );
        posP[1] -= spd * cosf( moveDirc );
    }
    sceVu0AddVector( posP, posP, moveVector );
    ccTransPosP2W( pos, posP );
    if ( m_bTransInvOffset )
    {
        sceVu0SubVector( pos, pos, m_invOffset );
        sceVu0SubVector( posP, posP, m_invOffset );
        m_bTransInvOffset = 0;
    }
}

/*
================
ccBoss05Brother::Main
================
*/
void ccBoss05Brother::Main()
{
    ccBoss::Main();
    condition.hold = 0;
    if ( m_parent->lockPlayer )
    {
        if ( ( (ccBossParam *)personality )->PPcount > 0 )
        {
            ( (ccBossParam *)personality )->PPcount++;
        }
    }
}

/*
================
ccBoss05Brother::Think
================
*/
void ccBoss05Brother::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 12:
        OnThinkEpitaph();
        break;
    case 4:
        OnThinkWave();
        break;
    case 21:
        OnThinkTornade();
        break;
    case 14:
        OnThinkDead();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    }
}

/*
================
ccBoss05Brother::OnThinkNeutral
================
*/
void ccBoss05Brother::OnThinkNeutral()
{
    float vm[4];
    float mat[4][4];
    ccBoss05 *parent;
    float centerDirc;

    parent = (ccBoss05 *)master;
    moveSpd = 0;
    if ( stop || condition.hold != 0 )
    {
        m_sendMsgFlag[3] = 1;
        m_parent->SendMessage( this, 3 );
    }
    else
    {
        sceVu0CopyVector( vm, parent->posP );
        centerDirc = ccGetDirc( posP, vm );
        ccSetDirc( &dirc[2], centerDirc, 256 );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, 0.017453292f );
        sceVu0ApplyMatrix( m_posB, mat, m_posB );
        m_posB[3] = 1.0f;
    }
}

/*
================
ccBoss05Brother::OnThinkEpitaph
================
*/
void ccBoss05Brother::OnThinkEpitaph()
{
    float vm[4];
    float mat[4][4];
    ccBoss05 *parent;
    float centerDirc;

    parent = (ccBoss05 *)master;
    moveSpd = 0;
    sceVu0CopyVector( vm, parent->posP );
    centerDirc = ccGetDirc( posP, vm );
    ccSetDirc( &dirc[2], centerDirc, 256 );
    if ( stop || condition.hold != 0 )
    {
        m_sendMsgFlag[3] = 1;
        m_parent->SendMessage( this, 3 );
    }
    else
    {
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, 0.017453292f );
        sceVu0ApplyMatrix( m_posB, mat, m_posB );
        m_posB[3] = 1.0f;
    }
}

/*
================
ccBoss05Brother::OnThinkEpitaphWave
================
*/
void ccBoss05Brother::OnThinkEpitaphWave()
{
    int aws;
    ccBoss05 *parent;
    float mposP[4];
    float mat[4][4];
    float rad;
    float centerDircB;
    float centerDircI;
    float centerDistB;

    parent = (ccBoss05 *)master;
    sceVu0CopyVector( mposP, parent->posP );
    centerDircB = ccGetDirc( posP, mposP );
    centerDircI = ccGetDirc( mposP, posP );
    centerDistB = ccGetDist( posP, mposP );
    sceVu0UnitMatrix( mat );
    switch ( actProccess )
    {
    case 0:
        m_fRadius = 20.0f;
        m_fRad = 0.0f;
        sceVu0CopyVector( m_prevPosB, m_posB );
        anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunkAdrsF( "ANM_xx11wave", 0 ), 0 );
        EraseCmndTarget();
        OffBodyHit();
        actProccess++;
        break;
    case 1:
        if ( centerDistB > 500.0f )
        {
            m_moveSpdB = 0;
            if ( actCount++ == 30 )
            {
                actProccess++;
                actCount = 0;
                sceVu0CopyVector( m_prevPosB, m_posB );
            }
        }
        else
        {
            m_moveDircB = centerDircI;
            m_moveSpdB = 50.0f;
        }
        break;
    case 2:
        if ( actCount++ == 5 )
        {
            actCount = 0;
            EntryAfterImage( &m_ai );
        }
        moveSpd = 0;
        m_fRad += 0.0872664675f;
        rad = m_fRad;
        if ( rad < -3.14159265f )
        {
            rad += 6.28318531f;
        }
        if ( rad > 3.14159265f )
        {
            rad -= 6.28318531f;
        }
        if ( m_fRad > 3.14159265f )
        {
            actProccess++;
            actCount = 0;
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_ex5xact", 0 ), 0 );
        }
        sceVu0RotMatrixZ( mat, mat, rad );
        sceVu0ApplyMatrix( m_posB, mat, m_prevPosB );
        break;
    case 3:
        if ( anm->frameNow == 15 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( anm->frameNow == 35 )
        {
            ccSeOn3D( 224, pos );
        }
        else if ( anm->frameNow >= 40 )
        {
            aws = anmw->AnimateForward();
            anmw->frameSpd = 512;
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( anmw, 0 );
            if ( anm->frameNow == 55 )
            {
                ccBossSkillDamage( this, pos, 18 );
            }
        }
        if ( anmStatus && aws )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( actAnmTbl[12], 0 ), 0 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 4:
        if ( actCount++ < 15 )
        {
            break;
        }
        m_moveSpdB = 50.0f;
        m_moveDircB = centerDircB;
        if ( centerDistB <= 300.0f )
        {
            m_bWaveEnd = 1;
            m_sendMsgFlag[2] = 1;
            m_parent->SendMessage( this, 2 );
            actProccess++;
            actCount = 0;
            m_moveSpdB = 0;
            EntryCmndTarget();
        }
        break;
    }
}

/*
================
ccBoss05Brother::OnThinkTornade
================
*/
#ifdef NON_MATCHING // 0049d320 OnThinkTornade__15ccBoss05BrotherFv OPEN: 302 of 339 words, call set: ccBoss05::SendMessage is still an empty parked stub, so -inline auto expands it away at its three callers in this body; the saved f20 (rad), frame and dircB/distB follow from it
void ccBoss05Brother::OnThinkTornade()
{
    float rad;
    float mpP[4];
    float mat[4][4];
    float distB;
    float dircB;

    sceVu0CopyVector( mpP, m_parent->posP );
    distB = ccGetDist( posP, mpP );
    dircB = ccGetDirc( posP, mpP );
    dirc[2] = dircB;
    switch ( actProccess )
    {
    case 0:
    {
        float t;

        if ( actCount++ < 15 )
        {
            break;
        }
        if ( actCount == 16 )
        {
            ccSeOnNote( 57, 55 );
        }
        t = setTransparency - 0.033333335f;
        if ( t <= 0.0f )
        {
            m_sendMsgFlag[5] = 1;
            m_parent->SendMessage( this, 5 );
            t = 0.0f;
            actCount = 0;
            actProccess++;
        }
        ccBoss05SetTransparency( this, t );
        m_fRad = 0.0f;
        m_fRadSpd = 0.008726646f;
        m_fRadAccel = 0.0034906587f;
        m_bTornadeGenFlag = 0;
        break;
    }
    case 1:
    {
        float t;

        if ( actCount++ < 15 )
        {
            break;
        }
        if ( actCount == 16 )
        {
            ccSeOnNote( 57, 55 );
        }
        t = setTransparency + 0.033333335f;
        if ( t > 1.0f )
        {
            t = 1.0f;
            actCount = 0;
            actProccess++;
        }
        ccBoss05SetTransparency( this, t );
        break;
    }
    case 2:
        if ( actCount++ < 211 )
        {
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, m_fRad );
            sceVu0ApplyMatrix( m_posB, mat, m_posB );

            rad = m_fRadSpd;
            if ( rad < -3.14159265f )
            {
                rad += 6.28318531f;
            }
            else if ( rad > 3.14159265f )
            {
                rad -= 6.28318531f;
            }
            m_fRad = rad;

            rad = m_fRadSpd;
            rad += m_fRadAccel;
            if ( rad >= 0.7853982f )
            {
                rad = 0.7853982f;
            }
            if ( actCount == 120 && m_bTornadeGenFlag == 0 )
            {
                m_bTornadeGenFlag = 1;
                m_sendMsgFlag[7] = 1;
                m_parent->SendMessage( this, 7 );
            }
            m_fRadSpd = rad;

            switch ( actCount )
            {
            case 32:
            case 52:
            case 72:
            case 87:
            case 99:
            case 111:
            case 121:
            case 130:
            case 139:
            case 146:
            case 152:
            case 157:
            case 162:
            case 167:
            case 171:
            case 175:
            case 179:
            case 182:
            case 186:
            case 190:
            case 193:
            case 197:
            case 201:
            case 204:
            case 207:
            case 211:
                ccSeOnNote( 169, 55 );
                break;
            }
        }
        else
        {
            actProccess++;
            m_sendMsgFlag[6] = 1;
            m_parent->SendMessage( this, 6 );
        }
        break;
    }
}
#endif

/*
================
ccBoss05Brother::OnThinkWave
================
*/
void ccBoss05Brother::OnThinkWave()
{
    int aws;
    ccBoss05 *parent;
    float mposP[4];
    float mat[4][4];
    float rad;
    float centerDircB;
    float centerDircI;
    float centerDistB;

    parent = (ccBoss05 *)master;
    sceVu0CopyVector( mposP, parent->posP );
    centerDircB = ccGetDirc( posP, mposP );
    centerDircI = ccGetDirc( mposP, posP );
    centerDistB = ccGetDist( posP, mposP );
    sceVu0UnitMatrix( mat );
    switch ( actProccess )
    {
    case 0:
        m_fRadius = 20.0f;
        m_fRad = 0.0f;
        sceVu0CopyVector( m_prevPosB, m_posB );
        anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunkAdrsF( "ANM_xx11wave", 0 ), 0 );
        EraseCmndTarget();
        OffBodyHit();
        actProccess++;
        break;
    case 1:
        if ( centerDistB > 500.0f )
        {
            m_moveSpdB = 0;
            if ( actCount++ == 30 )
            {
                actProccess++;
                actCount = 0;
                sceVu0CopyVector( m_prevPosB, m_posB );
                ccSeOn3DNote( 57, pos, 55 );
            }
        }
        else
        {
            m_moveDircB = centerDircI;
            m_moveSpdB = 50.0f;
        }
        break;
    case 2:
        if ( ( actCount++ & 3 ) == 0 )
        {
            EntryAfterImage( &m_ai );
            if ( actCount == 1 )
            {
                ccSeOn3D( 229, pos );
            }
        }
        moveSpd = 0;
        m_fRad += 0.0872664675f;
        rad = m_fRad;
        if ( rad < -3.14159265f )
        {
            rad += 6.28318531f;
        }
        if ( rad > 3.14159265f )
        {
            rad -= 6.28318531f;
        }
        if ( m_fRad > 3.14159265f )
        {
            actProccess++;
            actCount = 0;
            if ( !CheckSlaveID() )
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_ex51act2", 0 ), 0 );
            }
            else
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_ex52act2", 0 ), 0 );
            }
        }
        sceVu0RotMatrixZ( mat, mat, rad );
        sceVu0ApplyMatrix( m_posB, mat, m_prevPosB );
        break;
    case 3:
        if ( anm->frameNow == 15 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( anm->frameNow == 35 )
        {
            ccSeOn3D( 224, pos );
        }
        else if ( anm->frameNow >= 40 )
        {
            aws = anmw->AnimateForward();
            anmw->frameSpd = 512;
            anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( anmw, 0 );
            if ( anm->frameNow == 55 )
            {
                ccBossSkillDamage( this, pos, 18 );
            }
        }
        if ( anmStatus && aws )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( actAnmTbl[0], 0 ), 0 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 4:
        if ( actCount++ < 15 )
        {
            break;
        }
        m_moveSpdB = 50.0f;
        m_moveDircB = centerDircB;
        if ( centerDistB <= 300.0f )
        {
            m_bWaveEnd = 1;
            m_sendMsgFlag[2] = 1;
            m_parent->SendMessage( this, 2 );
            actProccess++;
            actCount = 0;
            m_moveSpdB = 0;
            EntryCmndTarget();
            OnBodyHit();
        }
        break;
    }
    ccSetDirc( &dirc[2], m_moveDircB, 256 );
}

/*
================
ccBoss05Brother::OnThinkDead
================
*/
void ccBoss05Brother::OnThinkDead()
{
    switch ( actProccess )
    {
    case 0:
        m_effDead = ccGetBossEffAdrs( ccBossEffDeadCreate( pos, pos, 0 ) );
        ccDeleteCmnd( this );
        actProccess++;
        break;
    case 1:
        if ( !ccBoss05EffValid( m_effDead ) )
        {
            m_sendMsgFlag[4] = 1;
            m_parent->SendMessage( this, 4 );
            OnExit();
            m_effDead = 0;
            actProccess++;
        }
        break;
    }
}

/*
================
ccBoss05Brother::Order
================
*/
void ccBoss05Brother::Order( int on )
{
    switch ( on )
    {
    case 0:
    case 15:
        ChangeAction( 0, 1, 4 );
        break;
    case 4:
        m_bWaveEnd = 0;
        anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunkAdrsF( "ANM_xx11wave", 0 ), 0 );
        ChangeAction( 4, 3, 4 );
        break;
    case 3:
    case 5:
        ChangeAction( 15, 3, 4 );
        break;
    case 14:
        ChangeAction( 14, 3, 4 );
        break;
    case 21:
        ChangeAction( 21, 3, 4 );
        break;
    case 12:
        ChangeAction( 12, 3, 4 );
        break;
    default:
        ChangeAction( on, 3, 4 );
        break;
    }
}

/*
================
ccBoss05Brother::Affect
================
*/
void ccBoss05Brother::Affect()
{
    // the debug info records it; nothing reads it
    ccBoss05 *p = m_parent;

    if ( affectType == 13 )
    {
        if ( !CheckEpitaph() )
        {
            m_sendMsgFlag[0] = 1;
            m_parent->SendMessage( this, 0 );
        }
    }
    else
    {
        m_sendMsgFlag[0] = 1;
        m_parent->SendMessage( this, 0 );
    }
    switch ( affectType )
    {
    case 1:
    case 3:
        switch ( base->id )
        {
        case 40:
        {
            float v[4];
            ccEffectElement *eff;

            if ( ccSkillCheckType( affectParam[1] ) == 0 )
            {
                eff = effResistantShield( this, 0, -1 );
                if ( eff )
                {
                    sceVu0CopyVector( v, eff->m_scale );
                    v[0] *= 0.5f;
                    v[2] *= 1.3f;
                    sceVu0CopyVector( eff->m_scale, v );
                    sceVu0CopyVector( v, eff->m_offset );
                    v[2] += 200.0f;
                    sceVu0CopyVector( eff->m_offset, v );
                }
            }
            break;
        }
        case 41:
        {
            float v[4];
            ccEffectElement *eff;

            if ( ccSkillCheckType( affectParam[1] ) == 1 )
            {
                eff = effResistantShield( this, 1, -1 );
                if ( eff )
                {
                    sceVu0CopyVector( v, eff->m_scale );
                    v[0] *= 0.5f;
                    v[2] *= 1.3f;
                    sceVu0CopyVector( eff->m_scale, v );
                    sceVu0CopyVector( v, eff->m_offset );
                    v[2] += 200.0f;
                    sceVu0CopyVector( eff->m_offset, v );
                }
            }
            break;
        }
        }
        if ( !checkPartyAnnihilation() && !compulsionGameOver )
        {
            _DispDamage( affectParam[0] );
            _DispHitMark( affectPerson );
        }
        break;
    case 5:
        stop = 1;
        break;
    case 6:
        stop = 0;
        break;
    }
}

/*
================
ccBoss05Brother::OnExit
================
*/
void ccBoss05Brother::OnExit()
{
    exit = 1;
    ccDeleteCmnd( this );
    OffBodyHit();
}


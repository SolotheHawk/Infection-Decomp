// boss02.cpp -- ccBoss02: the second boss, and its three summoning slaves

#include "source/boss02.h"
#include "source/areab0.h"
#include "source/BreakMirror.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/roottown.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static char *boss02AnmTbl[15] =
{
    "ANM_ex21nut0", "ANM_ex21dmg0", "ANM_ex21dmg0", "ANM_ex21nut0",
    "ANM_ex21nut0", 0, 0, "ANM_ex21dmg0",
    0, 0, 0, 0,
    "ANM_ex2xnut0", 0, "ANM_ex2xdea0",
};

static char *Mon1[15] = { "ANM_ex21mon1" };
static char *Mon2[15] = { "ANM_ex21mon2" };
static char *Mon3[15] = { "ANM_ex21mon3" };

// the pattern tables: see ccBoss::ExecPatternIndex for the codes
int Pattern[150] =
{
    6, 3, 25, 2, 11, 200, 7, 16, 26, 5, 1, 16, 3, 25, 27, 20,
    0, 26, 13, 25, 27, 20, 0, 26, 1, 16, 8, 5, 25, 27, 20, 0,
    26, 4, 25, 2, 11, 200, 7, 16, 26, 29, 1, 25, 27, 10, 28, 19,
    26, 6, 3, 1, 16, 5, 25, 10, 17, 26, 6, 1, 16, 6, 25, 2,
    11, 200, 7, 16, 26, 4, 25, 27, 20, 0, 26, 1, 25, 27, 10, 28,
    19, 26, 6, 1, 5, 21, 13, 25, 2, 11, 200, 7, 16, 26, 3, 25,
    27, 20, 0, 26, 1, 6, 29, 1, 16, 4, 1, 25, 27, 10, 28, 19,
    26, 6, 1, 5, 25, 27, 20, 0, 26, 16, 3, 1, 16, 21, 3, 1,
    25, 27, 10, 28, 19, 26, 6, 25, 2, 11, 400, 7, 26, 6, 5, 25,
    10, 17, 26, 6, 29, 30,
};

int EPITAPH_Pattern[53] =
{
    5, 1, 25, 27, 20, 0, 26, 5, 3, 2, 3, 16, 5, 4, 25, 27,
    20, 0, 26, 3, 1, 16, 3, 1, 25, 2, 11, 200, 7, 16, 26, 3,
    25, 27, 20, 0, 26, 2, 4, 5, 9, 25, 2, 11, 200, 7, 16, 26,
    1, 4, 13, 16, 29,
};

short Skill_VARIOUS_INIS[7] = { 156, 157, 158, 159, 160, 161, 162 };

short Skill_DOWNER_INIS[12] =
{
    163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174,
};

ccBoss02 *ccBoss02::THIS;

/*
================
ccBoss02Param
================
*/
// invented name: the parameter block of a boss
static inline ccBossParam *ccBoss02Param( ccChar *ch )
{
    return (ccBossParam *)ch->personality;
}

/*
================
ccSetBossBlurRot
================
*/
// invented name: sets the blur's rotation (sibling of ccSetBossBlurScale)
static inline void ccSetBossBlurRot( ccBossBlur *blur, float rot )
{
    blur->m_rot = rot;
}

/*
================
ccBoss02::_HoldPartyInRange
================
*/
// invented name: the party-wide loop of AllAttack (retail records none of its locals)
inline void ccBoss02::_HoldPartyInRange( int range )
{
    int i;
    ccChar *ch;
    float tp[4];

    for ( i = 0; i < 3; i++ )
    {
        ch = ccPartyManager.memberChar[i];
        if ( ccCheckTarget( ch ) )
        {
            sceVu0CopyVector( tp, ch->pos );
            if ( !( range < ccGetDist( pos, tp ) ) )
            {
                ch->EntryAffect( this, 5, -1, 0, 0 );
            }
        }
    }
}

/*
================
ccBoss02::_ThinkAct
================
*/
inline void ccBoss02::_ThinkAct()
{
    if ( !ExSpinBackFlg )
    {
        if ( endFlg == 0 && ActionStartFlg == 1.0f )
        {
            ActionEnd();
        }
        if ( endFlg == 1 && ActionStartFlg == 0.0f )
        {
            ActionDecision();
        }
    }
    if ( ccCheckTarget( targetChar ) )
    {
        if ( ActionStartFlg )
        {
            if ( condition.hold == 0 || ExSpinBackFlg || Escape )
            {
                SwitchActionPattern( MoveFlg );
            }
            else
            {
                moveSpd = 0;
            }
        }
    }
    else
    {
        SetCameraEyes();
        targetChar = RndTarget();
        if ( targetChar )
        {
            moveDirc = targetDirc;
        }
        if ( targetChar )
        {
            PosA = targetDist;
        }
    }
}

/*
================
ccBoss02::_CopyPos
================
*/
// invented name: takes a character's position
inline void ccBoss02::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

/*
================
ccBoss02::_CopyDirc
================
*/
// invented name: takes a character's direction
inline void ccBoss02::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
}

/*
================
ccThBoss02Delete
================
*/
static void ccThBoss02Delete( void *bs )
{
    delete (ccBoss02 *)bs;
}

/*
================
ccThBoss02
================
*/
void ccThBoss02( ccTscb *tscb )
{
    ccBoss02 *bs;

    tscb->name = "BOSS02";
    bs = new ccBoss02;
    tscb->func = ccThBoss02Delete;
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
ccBoss02::ccBoss02
================
*/
ccBoss02::ccBoss02()
{
    ccDummyPosChunk *dmy;
    ccBoss02Slave *slv;
    int PAT_NUM;
    int Num;
    int i;

    ActionStartFlg = 0.0f;
    m = 0.0f;
    PosB = 0.0f;
    PosA = 0.0f;
    cou = 0;
    DMGcou = 0;
    endFlg = 1;
    SubNO = 0;
    NO = 0;
    PFlg = 1;
    AFcou = 0;
    AFtiming = 3;
    MoveFlg = 0;
    MonsterID = 0;
    Alpha = 1.0f;
    ActionFlg = 0;
    EntryFlg = 0;
    bossCam = 0;
    EPITAPH_FLG = 0;
    ddFlg = 0;
    Escape = 0;
    PatEndFlg = 1;
    ExSpinBackFlg = 0;
    EscapeActCou = 0;
    DmgWait = 500;
    Dmgtime = 600;
    DmgCount = maxHP;
    BackStepDist = 0;
    NowMode = 0;
    LockTargetFlg = 2;
    ccVu0ClearVector( InitVector );
    targetPOS = &InitVector;
    THIS = this;
    MAXRangeX = 2200.0f;
    MAXRangeY = 2200.0f;
    Num = 0;
    PAT_NUM = 150;
    PatEndMode[0] = -1;
    PatEndMode[1] = -1;
    PatEndMode[2] = -1;
    for ( i = 0; i < PAT_NUM; i++ )
    {
        if ( Pattern[i] == 29 )
        {
            PatEndMode[Num] = i;
            Num++;
        }
    }
    SetBaseParam( ccGetBossParam( 1 ), &param );
    cheatHP = 1;
    actAnmTbl = boss02AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] += 1500.0f;
    pos[2] += 20.0f;
    Hipos = pos[2];
    InitBossCamera( 200.0f, 900.0f );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( 1 );
    ccsc = ccStream::GetCCSAdrs( "x21" );
    anm = new ccAnm;
    anm->SetAnm( ccsc, "ANM_ex21nut0", 0 );
    ChangeAction( 0, 0, 4 );
    t.color = 0x187500;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0.0f;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    InitBossEffect( 30 );
    InitAfterImage( anm, 40 );
    InitStageEffect();
    DefaultARGB = 0x30808080;
    ExARGB = 0x60808080;
    bossBlur = &_g_bossEffManager->m_blur;
    ccStartBossBlur( bossBlur );
    ccSetBossBlurColor( bossBlur, DefaultARGB );
    ccSetBossBlurScale( bossBlur, 1.01f );
    ccSetBossBlurRot( bossBlur, 0.02f );
    ccVu0ClearVector( QuakeVector );
    QuakeVector[0] = 5.0f;
    QuakeVector[1] = 5.0f;
    QuakeVector[2] = 5.0f;
    anmw = new ccAnm;
    anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
    slaveNum[0] = 3;
    slaveCtrl[0] = new ccBoss02Slave[3];
    slv = (ccBoss02Slave *)slaveCtrl[0];
    for ( i = 0; i < 3; i++ )
    {
        slv->SetMaster( this, i );
        slv->MyNo = i;
        slv++;
    }
    dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunkAdrsF( "DMY_center01", 0 );
    sceVu0CopyVector( vecCenter, dmy->pos );
    ccTransPosW2P( vecCenterP, vecCenter );
    bparam = ccBoss02Param( this );
    bdata = ccGetBossParam( 1 );
    ccEntryCmnd( this );
}

/*
================
ccBoss02::~ccBoss02
================
*/
ccBoss02::~ccBoss02()
{
    delete clump;
    delete anm;
    delete anmw;
    delete[] (ccBoss02Slave *)slaveCtrl[0];
}

/*
================
ccBoss02::Move
================
*/
void ccBoss02::Move()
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
    bodyHit.SetHitSW( bodyHitSW );
    if ( bodyHitSW )
    {
        sceVu0CopyVector( bodyHit.pos, pos );
        if ( bodyHit.CollisionDetection() )
        {
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
            pos[2] = Hipos;
        }
    }
}

/*
================
ccBoss02::Action
================
*/
#ifdef NON_MATCHING // 0047fad0 Action__8ccBoss02Fv OPEN: 214 of 964 words, register/schedule: retail holds this in s2 and the spawn-loop counter in s3 (compiled swaps them), and loads the 0/5.0f SpdDown pair in the other order in cases 3, 4, 5, 13 (uninit flags 5,13,15,22 do not close it)
void ccBoss02::Action()
{
    unsigned char check;
    ccBoss02Slave *slv;
    int pn;
    float Z;
    float tempPos[4];
    int i;

    check = 0;
    switch ( actNum )
    {
    case 1:
        switch ( actProccess )
        {
        case 0:
            ccSeOn3DNote( 195, pos, ccRand() % 4 + 63 );
            actProccess++;
            break;
        }
        if ( anmStatus )
        {
            if ( EPITAPH_FLG == 0 )
            {
                ChangeAction( 0, 0, 4 );
            }
            if ( EPITAPH_FLG == 1 )
            {
                ChangeAction( 12, 0, 4 );
            }
        }
        SpdDown( 0, 5.0f );
        break;
    case 2:
        switch ( actProccess )
        {
        case 0:
            ccSeOn3DNote( 195, pos, ccRand() % 4 + 67 );
            actProccess++;
            break;
        }
        if ( anmStatus )
        {
            if ( EPITAPH_FLG == 0 )
            {
                ChangeAction( 0, 0, 4 );
            }
            if ( EPITAPH_FLG == 1 )
            {
                ChangeAction( 12, 0, 4 );
            }
        }
        SpdDown( 0, 5.0f );
        break;
    case 7:
        switch ( actProccess )
        {
        case 0:
            anm->frameSpd = 3840;
            actProccess++;
            ccSetBossBlurColor( bossBlur, ExARGB );
            break;
        case 1:
            if ( actCount++ < 121 )
            {
                if ( anmStatus )
                {
                    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] ), 0 );
                    ccSeOn3DNote( 195, pos, ccRand() % 4 + 67 );
                }
            }
            else
            {
                ccSetBossBlurColor( bossBlur, DefaultARGB );
                anm->frameSpd = 256;
                actProccess++;
                ChangeAction( 0, 0, 4 );
            }
            break;
        }
        break;
    case 3:
        SpdDown( 0, 5.0f );
        switch ( actProccess )
        {
        case 0:
            Rotate = 0.1f;
            Dircsub = dirc[2];
            SubHi = pos[2];
            flg = -1;
            temphi = 0;
            moveDirc = 0;
            ccSetDirc( &dirc[2], targetDirc, 256 );
            EraseCmndTarget();
            actProccess++;
            break;
        case 1:
            if ( temphi < 25 )
            {
                moveVector[2] = 50.0f;
                temphi++;
                Rotate += 0.6f;
                dirc[2] = Dircsub + Rotate;
                if ( Rotate > 3.14 )
                {
                    flg = 1;
                    temphi++;
                    Rotate = -3.14f;
                }
            }
            else
            {
                ccSeOn3D( 224, pos );
                actProccess = 2;
            }
            break;
        case 2:
            AllAttack();
            break;
        }
        break;
    case 4:
        SetCameraEyes();
        switch ( actProccess )
        {
        case 0:
            SpdDown( 0, 5.0f );
            LockPlayer( 0 );
            break;
        }
        break;
    case 5:
        SetCameraEyes();
        SpdDown( 0, 5.0f );
        switch ( actProccess )
        {
        case 0:
            LockPlayer( 0 );
            slv = (ccBoss02Slave *)slaveCtrl[0];
            slv->EnemyAttackStream( MonsterID );
            actProccess = 1;
            break;
        case 1:
            if ( ccMenu->CheckMenuType() == -1 )
            {
                actProccess = 5;
                ccVu0ClearVector( ZoomVec );
                ccVu0ClearVector( tempPos );
                sceVu0UnitMatrix( CamMat );
                bossCam->SetMode( 5, 0.0f, 0, 0 );
                sceVu0RotMatrixZ( CamMat, CamMat, ccGetDirc( targetPos, pos ) );
                ZoomVec[1] += 1500.0f;
                ZoomVec[2] += 350.0f;
                sceVu0ApplyMatrix( tempPos, CamMat, ZoomVec );
                sceVu0AddVector( tempPos, targetPos, tempPos );
                bossCam->SetFreeCamPosView( tempPos, pos );
            }
            break;
        case 5:
            slv = (ccBoss02Slave *)slaveCtrl[0];
            for ( i = 0; i < 3; i++ )
            {
                slv->EndFlg = 0;
                slv->SetMonster( MonsterID );
                sceVu0CopyVector( slv->TargetPOS, *targetPOS );
                slv->bcamera = bossCam;
                EntrySlave( 0, 1 );
                slv++;
            }
            actProccess++;
        case 6:
            slv = (ccBoss02Slave *)slaveCtrl[0];
            for ( int i = 0; i < 3; i++ )
            {
                if ( slv->EndFlg == 0 )
                {
                    break;
                }
                if ( i == 2 && slv->EndFlg == 1 )
                {
                    check = 1;
                }
                slv++;
            }
            if ( check )
            {
                UnlockPlayer();
                bossCam->SetMode( 6, 0.0f, 0, 0 );
                actProccess = 0;
                cou = 0;
                endFlg = 0;
                ActionStartFlg = 1.0f;
                ExSpinBackFlg = 0;
                MonsterID++;
                if ( MonsterID == 3 )
                {
                    MonsterID = 0;
                }
                ChangeAction( 0, 1, 4 );
            }
            break;
        }
        break;
    case 6:
        SetCameraEyes();
        switch ( actProccess )
        {
        case 0:
            if ( ccCheckTarget( targetChar ) )
            {
                pn = ccPartyManager.CheckMemberID( targetChar->base->id );
                ccRequestBossStream( ccMenu, 42, 1 << pn );
                actProccess = 1;
            }
            else
            {
                actProccess = 5;
            }
            break;
        case 1:
            if ( ccMenu->CheckMenuType() == -1 )
            {
                ExSpinBackFlg = 0;
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
                ChangeAction( 0, 1, 4 );
                UnlockPlayer();
            }
            break;
        case 5:
            ExSpinBackFlg = 0;
            UnlockPlayer();
            ChangeAction( 0, 1, 4 );
            break;
        }
        break;
    case 11:
        cheatHP = 0;
        anm->SetAnm( ccsc, "ANM_ex2xnut0", 0 );
        ChangeAction( 12, 3, 4 );
        ResetData();
        NO = -1;
        break;
    case 13:
        SpdDown( 0, 5.0f );
        switch ( actProccess )
        {
        case 0:
            Rotate = 0.1f;
            Dircsub = dirc[2];
            SubHi = pos[2];
            flg = -1;
            temphi = 0;
            moveDirc = 0;
            ccSetDirc( &dirc[2], targetDirc, 256 );
            EraseCmndTarget();
            actProccess++;
            break;
        case 1:
            if ( temphi < 25 )
            {
                moveVector[2] = 50.0f;
                temphi++;
                Rotate += 0.6f;
                dirc[2] = Dircsub + Rotate;
                if ( Rotate > 3.14 )
                {
                    flg = 1;
                    temphi++;
                    Rotate = -3.14f;
                }
            }
            else
            {
                AllAttack();
            }
            break;
        }
        break;
    case 14:
        switch ( actProccess )
        {
        case 0:
            OffBodyHit();
            ccDeleteCmnd( this );
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            Alpha = 1.0f;
            DeadEff = BeginDeadEffect( 3500.0f, 100.0f );
            actProccess++;
            break;
        case 1:
            if ( DeadEff->m_bEnabled == 0 )
            {
                actProccess++;
            }
            break;
        case 2:
            if ( actCount++ == 30 )
            {
                OnExit();
            }
            break;
        }
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    case 0:
    case 8:
    case 12:
        break;
    }
}
#endif

/*
================
ccBoss02::Main
================
*/
void ccBoss02::Main()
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
            if ( _IsReserveForbidMenu( 1 ) )
            {
                if ( ccMenu->forbid == 0 )
                {
                    if ( ccMenu->CheckMenuType() == -1 )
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
            anmStatus = anm->AnimateForward();
            setTransparency = transparency = Alpha;
            anm->SetMatrix_PosRotZYX( pos, dirc );
            Draw();
            DrawAfterImages();
            DrawBossEffect();
        }
        Slave();
        condition.hold = 0;
    }
}

/*
================
ccBoss02::Affect
================
*/
#ifdef NON_MATCHING // 00480d90 Affect__8ccBoss02Fv OPEN: 224 of 242 words, size/frame: retail keeps a fifth saved register (s4 this, s0 hp, s1 mhp, s2 p0, s3 a sign-extended copy of p0 that ccEntryFlyFontNew, the p0 < 0 test and the cheatHP branch read while the other branch reads s2); compiled extends p0 in place, same wall as ccBoss::Affect
void ccBoss02::Affect()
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
            if ( !checkPartyAnnihilation() && !compulsionGameOver )
            {
                _DispDamage( p0 );
                if ( p0 >= 0 )
                {
                    _DispHitMark( affectPerson );
                    if ( cheatHP )
                    {
                        hp = hp - p0 / 10;
                        if ( hp < mhp / 2 )
                        {
                            hp = mhp / 2;
                        }
                    }
                    else
                    {
                        hp = hp - p0;
                    }
                    if ( hp <= 0 )
                    {
                        hp = 0;
                        ccClearSpcCondition();
                        ClearCondition();
                        ChangeAction( 14, 2, 4 );
                    }
                    else if ( affectType == 1 )
                    {
                        ChangeAction( ( ccSys->count & 1 ) ? 1 : 2, 0, 4 );
                    }
                    HP = hp;
                }
                skillID = affectParam[1];
                skillType = ccSkillCheckType( skillID );
                if ( skillType == 1 )
                {
                    effResistantShield( this, 1, -1 );
                }
            }
            break;
        case 7:
        case 9:
            ccEntryFlyFontNew( 20, p0, pos, this, 1.0f, 1.0f );
            hp = hp + p0;
            if ( hp > mhp )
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
            HP = maxHP = mhp / 10;
            ( (ccBossParam *)personality )->PP = -1;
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
ccBoss02::Think
================
*/
void ccBoss02::Think()
{
    AFcou++;
    if ( AFcou > AFtiming )
    {
        AFcou = 0;
    }
    DmgCheckCount();
    switch ( actNum )
    {
    case 0:
        _ThinkAct();
        break;
    case 1:
        ParticularCount();
        break;
    case 2:
        ParticularCount();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        break;
    case 11:
        EPITAPH_FLG = 1;
        NowMode = 3;
        break;
    case 12:
        _ThinkAct();
        break;
    default:
        ChangeAction( 0, 0, 4 );
        break;
    }
}

/*
================
ccBoss02::ResetData
================
*/
void ccBoss02::ResetData()
{
    if ( !lockPlayer && m_bEraseTarget )
    {
        OnBodyHit();
        EntryCmndTarget();
        EntryFlg = 0;
    }
    ActionFlg = 0;
    ActionStartFlg = 1.0f;
    cou = 0;
    moveSpd = 0.0f;
    endFlg = 0;
    PFlg = 1;
    EnyFlg = 1;
    Enyint = 0;
    Enyfloat = 0.0f;
    BackStepDist = 0;
    SpdUp( 0.0f, 5.0f );
    DmgCount = HP;
    ExSpinBackFlg = 0;
    EscapeActCou = 0;
}

/*
================
ccBoss02::ActionDecision
================
*/
void ccBoss02::ActionDecision()
{
    int CharFlg;

    ExSpinBackFlg = 0;
    if ( EPITAPH_FLG == 0 )
    {
        if ( bparam->PPcount == 0 && bdata->maxPP * 0.2 >= bparam->PP )
        {
            if ( NowMode != 0 )
            {
                NO = -1;
                NowMode = 0;
            }
        }
        else if ( bparam->PPcount == 0 && bdata->maxPP * 0.7 >= bparam->PP )
        {
            if ( NowMode != 1 )
            {
                NO = PatEndMode[0] + 1;
                NowMode = 1;
            }
        }
        else if ( NowMode != 2 )
        {
            NO = PatEndMode[1] + 1;
            NowMode = 2;
        }
    }
    switch ( EPITAPH_FLG )
    {
    case 0:
        if ( MoveFlg == 0 )
        {
            MoveFlg = Pattern[NO];
        }
        break;
    case 1:
        if ( MoveFlg == 0 )
        {
            MoveFlg = EPITAPH_Pattern[NO];
        }
        break;
    }
    if ( MoveFlg == 7 )
    {
        cou = 20;
    }
    CharFlg = LockTargetFlg;
    if ( CharFlg == 2 )
    {
        targetChar = RndTarget();
        if ( targetChar )
        {
            moveDirc = targetDirc;
        }
        if ( targetChar )
        {
            PosA = targetDist;
        }
    }
    else if ( CharFlg == 0 )
    {
        targetChar = RndTarget();
        if ( targetChar )
        {
            moveDirc = targetDirc;
        }
        if ( targetChar )
        {
            PosA = targetDist;
        }
        LockTargetFlg = 1;
    }
    else if ( CharFlg == 1 || CharFlg == 3 )
    {
        if ( !ccCheckTarget( targetChar ) )
        {
            targetChar = RndTarget();
            if ( targetChar )
            {
                moveDirc = targetDirc;
            }
            if ( targetChar )
            {
                PosA = targetDist;
            }
            LockTargetFlg = 3;
        }
        else if ( LockTargetFlg == 3 )
        {
            LockTargetFlg = 1;
        }
    }
    cou = 0;
    SubNO = 0;
    ActionStartFlg = 1.0f;
    if ( targetChar )
    {
        targetPOS = &targetChar->pos;
    }
    else
    {
        endFlg = 0;
        ActionStartFlg = 1.0f;
    }
    if ( Escape )
    {
        Escape = 0;
    }
}

/*
================
ccBoss02::ActionEnd
================
*/
void ccBoss02::ActionEnd()
{
    if ( targetChar )
    {
        NO++;
    }
    endFlg = 1;
    ActionStartFlg = 0.0f;
    if ( SubNO == 0 )
    {
        MoveFlg = 0;
    }
}

/*
================
ccBoss02::SwitchActionPattern
================
*/
void ccBoss02::SwitchActionPattern( int pattern )
{
    SetCameraEyes();
    if ( ddFlg == 0 )
    {
        float tempoff[4];
        ccParticleGenerator *gp;

        tempoff[0] = 0;
        tempoff[1] = 0;
        tempoff[2] = 200.0f;
        tempoff[3] = 1.0f;
        gp = new ccParticleGenerator( &InisFieldGenerator[2], &InisFieldForceField[0], &InisFieldForceField[1], 0, 0 );
        sceVu0CopyVector( gp->pos, tempoff );
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &InisFieldGenerator[3], &InisFieldForceField[0], &InisFieldForceField[2], 0, 0 );
        sceVu0CopyVector( gp->pos, tempoff );
        startParticleGenerator( gp );
        ddFlg = 1;
    }
    if ( ddFlg == 1 )
    {
        float tempoff[4];
        ccParticleGenerator *gp;

        tempoff[0] = 0;
        tempoff[1] = 0;
        tempoff[2] = 200.0f;
        tempoff[3] = 1.0f;
        gp = new ccParticleGenerator( &InisFieldGenerator[0], &InisFieldForceField[0], &InisFieldForceField[1], 0, 0 );
        sceVu0CopyVector( gp->pos, tempoff );
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &InisFieldGenerator[1], &InisFieldForceField[0], &InisFieldForceField[2], 0, 0 );
        sceVu0CopyVector( gp->pos, tempoff );
        startParticleGenerator( gp );
        ddFlg = -1;
    }
    switch ( pattern )
    {
    case 1:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == AFtiming )
        {
            EntryAfterImage( &t );
        }
        Pattern01();
        break;
    case 2:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == AFtiming )
        {
            EntryAfterImage( &t );
        }
        Pattern06();
        break;
    case 3:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == AFtiming )
        {
            EntryAfterImage( &t );
        }
        Pattern02();
        break;
    case 7:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == AFtiming )
        {
            EntryAfterImage( &t );
        }
        Pattern07();
        break;
    case 13:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == AFtiming )
        {
            EntryAfterImage( &t );
        }
        Pattern08();
        break;
    case 8:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == 1 )
        {
            EntryAfterImage( &t );
        }
        Pattern05( 2200 );
        break;
    case 9:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        Pattern05( 500 );
        break;
    case 10:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( AFcou == 1 )
        {
            EntryAfterImage( &t );
        }
        Pattern11( 2200 );
        break;
    case 11:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        if ( BackStepDist == 0 )
        {
            NO++;
            BackStepDist = Pattern[NO];
            if ( BackStepDist < 1 )
            {
                BackStepDist = 1;
            }
        }
        Pattern05( BackStepDist );
        break;
    case 4:
        Pattern03( 200 );
        break;
    case 5:
        Pattern03( 100 );
        break;
    case 6:
        Pattern03( 20 );
        break;
    case 22:
        Checkstate();
        break;
    case 16:
        if ( EPITAPH_FLG == 0 )
        {
            ChangeAction( 3, 1, 4 );
        }
        if ( EPITAPH_FLG == 1 )
        {
            ChangeAction( 13, 3, 4 );
        }
        ccSeOn3D( 223, pos );
        ExSpinBackFlg = 0;
        endFlg = 0;
        ActionStartFlg = 1.0f;
        break;
    case 17:
        MirrorPros = 0;
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        EnemyAttack();
        break;
    case 19:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        MagicSquare();
        break;
    case 20:
        SkillAttack();
        break;
    case 21:
        DataDrainAtk();
        break;
    case 25:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        Escape = 1;
        LockTarget();
        break;
    case 26:
        UnLockTarget();
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        break;
    case 27:
        Escape = 1;
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        ccSetBossBlurColor( bossBlur, ExARGB );
        LockPlayer( 0 );
        ResetData();
        break;
    case 28:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        ccSetBossBlurColor( bossBlur, DefaultARGB );
        ResetData();
        UnlockPlayer();
        break;
    case 29:
        switch ( NowMode )
        {
        case 0:
            NO = -1;
            break;
        case 1:
            NO = PatEndMode[0] + 1;
            break;
        case 2:
            NO = PatEndMode[1] + 1;
            break;
        case 3:
            NO = -1;
            break;
        }
        endFlg = 0;
        ActionStartFlg = 1.0f;
        PatEndFlg = 1;
        ExSpinBackFlg = 0;
        break;
    case 14:
        Pattern10();
        break;
    case 15:
        ExSpinBackFlg = 1;
        Pattern10();
        break;
    default:
        if ( EntryFlg != -1 )
        {
            EntryFlg = 1;
        }
        endFlg = 0;
        ActionStartFlg = 1.0f;
        ExSpinBackFlg = 0;
        PatEndFlg = 1;
        break;
    }
    if ( EntryFlg == 1 )
    {
        EraseCmndTarget();
        EntryFlg = -1;
    }
}

/*
================
ccBoss02::Pattern01
================
*/
void ccBoss02::Pattern01()
{
    moveDirc = targetDirc;
    PosB = ( PosA - PosB ) / 8.0f;
    SpdUp( PosB, 5.0f );
    if ( targetDist <= 500.0f )
    {
        ResetData();
    }
}

/*
================
ccBoss02::Pattern02
================
*/
void ccBoss02::Pattern02()
{
    int SwitchFlg;
    float dd;
    unsigned char Rand;
    float tp[4];

    if ( PFlg )
    {
        pDist = targetDist;
        PFlg = 0;
        SwitchFlg = ccRand() % 2;
        Rand = SwitchFlg != 0;
        cameraGetRot( tp, camID );
        dd = tp[2];
        if ( Rand == 1 )
        {
            moveDirc = dd - PI / 3;
        }
        else
        {
            moveDirc = PI / 3 + dd;
        }
    }
    SpdUp( 150.0f, 5.0f );
    if ( CheckRange( pos ) == 1 )
    {
        ResetData();
        SubNO = NO;
        MoveFlg = 14;
        Enyint = 0;
    }
    else if ( pDist + 900.0f < targetDist )
    {
        ResetData();
    }
}

/*
================
ccBoss02::Pattern03
================
*/
void ccBoss02::Pattern03( int time )
{
    cou++;
    if ( m_bEraseTarget )
    {
        OnBodyHit();
        EntryCmndTarget();
        EntryFlg = 0;
    }
    if ( time < cou )
    {
        ResetData();
    }
}

/*
================
ccBoss02::Pattern05
================
*/
void ccBoss02::Pattern05( int dist )
{
    float dd;
    float tp[4];

    if ( PFlg )
    {
        pDist = targetDist;
        PFlg = 0;
        cameraGetRot( tp, camID );
        dd = tp[2];
        if ( ActionFlg == 0 )
        {
            moveDirc = dd;
        }
        else
        {
            moveDirc = PI + dd;
        }
        if ( moveDirc > PI )
        {
            moveDirc -= 2 * PI;
        }
        if ( moveDirc < -PI )
        {
            moveDirc += 2 * PI;
        }
    }
    SpdUp( 200.0f, 30.0f );
    if ( CheckRange( pos ) == 1 )
    {
        ResetData();
        SubNO = NO;
        MoveFlg = 14;
        Enyint = 0;
    }
    else if ( pDist + dist < targetDist )
    {
        ResetData();
    }
}

/*
================
ccBoss02::Pattern06
================
*/
void ccBoss02::Pattern06()
{
    moveDirc = targetDirc;
    if ( targetDist <= 500.0f )
    {
        ResetData();
    }
    else if ( Enyint < 20 )
    {
        SpdUp( 150.0f, 50.0f );
        Enyint++;
    }
    else if ( targetDist < 900.0f )
    {
        SpdUp( 100.0f, 50.0f );
        Enyint = 30;
    }
}

/*
================
ccBoss02::Pattern07
================
*/
#ifdef NON_MATCHING // 00482e50 Pattern07__8ccBoss02Fv OPEN: 27 of 201 words, register/schedule: retail evaluates PI / RotPoint before loading Rot and SubRot
void ccBoss02::Pattern07()
{
    float RotPoint;
    float Mat[4][4];
    float Test[4];
    float sub[4];

    ccVu0ClearVector( Test );
    ccVu0ClearVector( sub );
    sceVu0UnitMatrix( Mat );
    RotPoint = 18.0f;
    if ( EnyFlg )
    {
        moveSpd = 0;
        moveDirc = 0;
        Rot = 0;
        SubRot = 0;
        Enyint = ccRand() % 2;
        Enyint = abs( Enyint );
        EnyFlg = 0;
        ccVu0ClearVector( SubVec );
        ccVu0ClearVector( RotVec );
        sceVu0CopyVector( RotVec, pos );
        if ( targetChar )
        {
            sceVu0CopyVector( SubVec, targetChar->pos );
        }
    }
    if ( Enyint == 1 )
    {
        Rot += PI / RotPoint;
    }
    else
    {
        Rot -= PI / RotPoint;
    }
    SubRot += PI / RotPoint;
    if ( Rot > PI )
    {
        Rot -= 2 * PI;
    }
    if ( Rot < -PI )
    {
        Rot += 2 * PI;
    }
    if ( 2 * PI - PI / RotPoint < SubRot )
    {
        ResetData();
    }
    sceVu0SubVector( sub, RotVec, SubVec );
    sceVu0RotMatrixZ( Mat, Mat, Rot );
    sceVu0ApplyMatrix( Test, Mat, sub );
    sceVu0AddVector( pos, Test, SubVec );
}
#endif

/*
================
ccBoss02::Pattern08
================
*/
void ccBoss02::Pattern08()
{
    int SwitchFlg;
    float tp[4];

    if ( cou == 0 )
    {
        if ( CheckRange( pos ) == 1 )
        {
            ActionFlg = 1;
        }
    }
    SpdUp( 150.0f, 150.0f );
    if ( cou > 30 )
    {
        ResetData();
    }
    else
    {
        if ( cou % 10 == 0 )
        {
            ccSeOn3DNote( 57, pos, 55 );
            cameraGetRot( tp, camID );
            if ( EnyFlg )
            {
                moveDirc = PI / 3 + tp[2];
                EnyFlg = 0;
            }
            else
            {
                moveDirc = tp[2] - PI / 3;
                EnyFlg = 1;
            }
            if ( ActionFlg == 1 )
            {
                moveDirc += PI;
            }
            if ( moveDirc > PI )
            {
                moveDirc -= 2 * PI;
            }
            if ( moveDirc < -PI )
            {
                moveDirc += 2 * PI;
            }
        }
        cou++;
        if ( ActionFlg == 0 )
        {
            if ( CheckRange( pos ) == 1 )
            {
                ResetData();
                SwitchFlg = ccRandF( 1.5f );
                if ( SwitchFlg < 0 )
                {
                    SubNO = NO;
                    MoveFlg = 14;
                    Enyint = 0;
                }
            }
        }
    }
}

/*
================
ccBoss02::Pattern10
================
*/
#ifdef NON_MATCHING // 00483450 Pattern10__8ccBoss02Fv OPEN: 25 of 427 words, register/schedule: PI / RotPoint evaluated before the Rot load (as Pattern07), RotPoint and Zrot registers, Alpha < 0 compare form
void ccBoss02::Pattern10()
{
    int WaitCount;
    float RotPoint;
    float APoint;
    float Zrot;
    float Mat[4][4];
    float Test[4];
    float sub[4];
    ccParticleGenerator *gp;

    ccVu0ClearVector( Test );
    ccVu0ClearVector( sub );
    sceVu0UnitMatrix( Mat );
    WaitCount = 40;
    RotPoint = 8.0f;
    APoint = 0.02f;
    Zrot = 0;
    switch ( EscapeActCou )
    {
    case 0:
        moveSpd = Zrot;
        moveDirc = Zrot;
        Rot = dirc[2];
        SubRot = Zrot;
        EnyFlg = 0;
        Alpha = 1.0f;
        EscapeActCou = 1;
        ccVu0ClearVector( SubVec );
        ccVu0ClearVector( RotVec );
        sceVu0CopyVector( RotVec, pos );
        if ( !ExSpinBackFlg )
        {
            OnBodyHit();
            EntryCmndTarget();
            cou = 0;
        }
        else
        {
            cou = WaitCount;
            EraseCmndTarget();
        }
        break;
    case 1:
        cou++;
        if ( cou >= WaitCount )
        {
            EscapeActCou = 2;
            gp = new ccParticleGenerator( &TornadoGenerator, TornadoForceField, &TornadoForceField[1], &TornadoForceField[2], 0 );
            sceVu0CopyVector( gp->pos, RotVec );
            if ( gp )
            {
                gp->distSW = 0;
            }
            startParticleGenerator( gp );
            EraseCmndTarget();
        }
        SetCameraEyes();
        break;
    case 2:
        Rot += PI / RotPoint;
        if ( Rot > PI )
        {
            Rot -= 2 * PI;
            ccSeOn3DNote( 169, pos, 52 );
        }
        if ( Rot < -PI )
        {
            Rot += 2 * PI;
        }
        dirc[2] = Rot;
        Alpha -= APoint;
        if ( Alpha < 0 )
        {
            Alpha = 0;
            EscapeActCou = 3;
            sub[0] = 1100.0f;
            sceVu0RotMatrixZ( Mat, Mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( Test, Mat, sub );
            sceVu0AddVector( pos, Test, SubVec );
            pos[2] = Hipos;
        }
        break;
    case 3:
        Alpha += APoint;
        Rot += PI / RotPoint;
        if ( Rot > PI )
        {
            Rot -= 2 * PI;
            ccSeOn3DNote( 169, pos, 48 );
        }
        if ( Rot < -PI )
        {
            Rot += 2 * PI;
        }
        dirc[2] = Rot;
        if ( 1.0 < Alpha )
        {
            Alpha = 1.0f;
            EscapeActCou = 4;
            cou = WaitCount - 10;
            OnBodyHit();
            EntryCmndTarget();
        }
        break;
    case 4:
        cou++;
        SetCameraEyes();
        if ( cou >= WaitCount )
        {
            EscapeActCou = 5;
        }
        break;
    case 5:
        if ( !ExSpinBackFlg )
        {
            NO--;
        }
        ResetData();
        MoveFlg = 0;
        break;
    default:
        EscapeActCou = 0;
        break;
    }
    if ( Alpha >= 1.0f )
    {
        Alpha = 1.0f;
    }
    if ( Alpha <= 0 )
    {
        Alpha = 0;
    }
}
#endif

/*
================
ccBoss02::Pattern11
================
*/
void ccBoss02::Pattern11( int dist )
{
    float dd;
    float tp[4];

    if ( cou == 0 )
    {
        if ( CheckRange( pos ) == 1 )
        {
            ActionFlg = 1;
            Enyint = 35;
        }
        cou++;
        if ( dist < targetDist )
        {
            ResetData();
            return;
        }
    }
    if ( PFlg )
    {
        pDist = targetDist;
        PFlg = 0;
        cameraGetRot( tp, camID );
        dd = tp[2];
        if ( ActionFlg == 0 )
        {
            moveDirc = dd;
        }
        else
        {
            moveDirc = PI + dd;
        }
        if ( moveDirc > PI )
        {
            moveDirc -= 2 * PI;
        }
        if ( moveDirc < -PI )
        {
            moveDirc += 2 * PI;
        }
    }
    CharALLHold();
    if ( dist < targetDist )
    {
        if ( !bossCam->CheckMoveCamera() )
        {
            ResetData();
        }
        else
        {
            moveSpd = 0;
        }
    }
    else
    {
        SpdUp( 250.0f, 5.0f );
    }
}

/*
================
ccBoss02::SkillAttack
================
*/
void ccBoss02::SkillAttack()
{
    float Z;
    float tempPos[4];
    float tempView[4];
    ccParticleGenerator *gp;
    int Skilltype;

    if ( ccCheckTarget( targetChar ) == 0 )
    {
        UnlockPlayer();
        ResetData();
        EntryCmndTarget();
    }
    else
    {
        if ( cou++ == 90 )
        {
            ccSetBossBlurColor( bossBlur, DefaultARGB );
            bossCam->SetMode( 6, 0.0f, 0, 0 );
            bossCam->Xrot = 0;
            UnlockPlayer();
            ResetData();
            EntryCmndTarget();
        }
        else if ( cou == 60 )
        {
            ccItemSkillRequest( this, targetChar, SkillID, 0 );
        }
        else if ( cou == 30 )
        {
            ccVu0ClearVector( ZoomVec );
            ZoomVec[2] += 250.0f;
            sceVu0AddVector( ZoomVec, ZoomVec, targetPos );
            gp = new ccParticleGenerator( &InisFieldGenerator[4], &InisFieldForceField[3], &InisFieldForceField[1], 0, 0 );
            sceVu0CopyVector( gp->pos, ZoomVec );
            if ( gp )
            {
                gp->distSW = 0;
            }
            startParticleGenerator( gp );
            ccSeOn3D( 225, targetPos );
            ccSeOn3D( 225, targetPos );
            ccSeOn3D( 235, targetPos );
        }
        else if ( cou == 1 )
        {
            LockPlayer( 0 );
            ccVu0ClearVector( ZoomVec );
            ccVu0ClearVector( ZoomView );
            sceVu0UnitMatrix( CamMat );
            cameraGetPos( CamPos, 2 );
            cameraGetView( CamView, 2 );
            sceVu0RotMatrixZ( CamMat, CamMat, ccGetDirc( targetPos, pos ) );
            bossCam->SetMode( 5, 0.0f, 0, 0 );
            ZoomVec[1] += 800.0f;
            ZoomVec[2] += 50.0f;
            Z = 250.0f;
            tempView[2] = Z;
            sceVu0AddVector( tempView, tempView, pos );
            sceVu0ApplyMatrix( tempPos, CamMat, ZoomVec );
            sceVu0AddVector( tempPos, targetPos, tempPos );
            bossCam->SetFreeCamPosView( tempPos, tempView );
            EraseCmndTarget();
            switch ( EPITAPH_FLG )
            {
            case 0:
                NO++;
                Skilltype = Pattern[NO];
                SkillID = GetRndSkill_INIS( Skilltype );
                break;
            case 1:
                NO++;
                Skilltype = EPITAPH_Pattern[NO];
                SkillID = GetRndSkill_INIS( Skilltype );
                break;
            }
        }
        else
        {
            bossCam->Xrot = 0.01f + bossCam->Xrot;
        }
    }
}

/*
================
ccBoss02::DataDrainAtk
================
*/
void ccBoss02::DataDrainAtk()
{
    LockPlayer( 0 );
    ChangeAction( 6, 0, 4 );
    ResetData();
}

/*
================
ccBoss02::GetRndSkill_INIS
================
*/
int ccBoss02::GetRndSkill_INIS( int atb )
{
    int NUM;

    switch ( atb )
    {
    case 0:
        NUM = abs( ccRand() % 7 );
        return Skill_VARIOUS_INIS[NUM];
    case 1:
        NUM = abs( ccRand() % 12 );
        return Skill_DOWNER_INIS[NUM];
    default:
        return 1;
    }
}

/*
================
ccBoss02::Checkstate
================
*/
void ccBoss02::Checkstate()
{
    if ( targetDist > 500.0f )
    {
        NO -= 2;
    }
    ResetData();
}

/*
================
ccBoss02::CheckRange
================
*/
unsigned char ccBoss02::CheckRange( float *pos )
{
    float PX;
    float PY;
    float MaxX;
    float MaxY;
    unsigned char PosFlg;

    PosFlg = 0;
    PX = fabs( pos[0] );
    PY = fabs( pos[1] );
    MaxX = MAXRangeX + fabs( vecCenter[0] );
    MaxY = MAXRangeY + fabs( vecCenter[1] );
    if ( PX > MaxX || PY > MaxY )
    {
        PosFlg = 1;
    }
    return PosFlg;
}

/*
================
ccBoss02::RndTarget
================
*/
#ifdef NON_MATCHING // 00484540 RndTarget__8ccBoss02Fv OPEN: 21 of 77 words, register/schedule: retail walks cmndPcRoot in a1 in both loops (pc is recorded in v0, n in a0) and compiles the Retake test without the extra nop; compiled swaps a0/a1
ccChar *ccBoss02::RndTarget()
{
    ccChar *target;
    int Retake;
    int num;
    int CharFlg;
    ccChar *pc;
    int n;

    Retake = 0;
    num = 0;
    for ( pc = cmndPcRoot; pc; pc = pc->cmndLink )
    {
        num++;
    }
    while ( 1 )
    {
        CharFlg = abs( ccRand() % 15 );
        target = SelectTarget( CharFlg, 999999.0f );
        if ( Retake > 0 && !target )
        {
            Retake--;
            ccInitRand();
            continue;
        }
        if ( Retake <= 0 && !target )
        {
            pc = cmndPcRoot;
            for ( n = 0; n < num; n++ )
            {
                if ( pc->HP > 0 )
                {
                    target = pc;
                    break;
                }
                pc = pc->cmndLink;
            }
        }
        break;
    }
    return target;
}
#endif

/*
================
ccBoss02::ParticularCount
================
*/
void ccBoss02::ParticularCount()
{
    switch ( MoveFlg )
    {
    case 4:
        cou += 2;
        break;
    case 5:
        cou++;
        break;
    case 14:
    case 15:
        cou++;
        break;
    }
}

/*
================
ccBoss02::SetCameraEyes
================
*/
void ccBoss02::SetCameraEyes()
{
    float Yrot;

    cameraGetRot( CamRot, camID );
    Yrot = CamRot[2];
    Yrot += PI;
    if ( Yrot > PI )
    {
        Yrot -= PI * 2;
    }
    if ( Yrot < -PI )
    {
        Yrot += PI * 2;
    }
    ccSetDirc( &dirc[2], Yrot, 256 );
}

/*
================
ccBoss02::CharALLHold
================
*/
void ccBoss02::CharALLHold()
{
    int i;
    ccChar *ch;

    for ( i = 0; i < 3; i++ )
    {
        ch = ccPartyManager.memberChar[i];
        if ( ccCheckTarget( ch ) )
        {
            ch->EntryAffect( this, 5, -1, 0, 0 );
        }
    }
}

/*
================
ccBoss02::LockTarget
================
*/
void ccBoss02::LockTarget()
{
    LockTargetFlg = 0;
    ResetData();
}

/*
================
ccBoss02::UnLockTarget
================
*/
void ccBoss02::UnLockTarget()
{
    LockTargetFlg = 2;
    ResetData();
}

/*
================
ccBoss02::DmgCheckCount
================
*/
void ccBoss02::DmgCheckCount()
{
    if ( actNum == 11 && EPITAPH_FLG == 0 )
    {
        DmgCount = HP;
    }
    else
    {
        switch ( EPITAPH_FLG )
        {
        case 0:
            if ( ( DmgCount - HP ) * 10 >= DmgWait * 2 )
            {
                if ( MoveFlg == 4 || MoveFlg == 5 || MoveFlg == 6 )
                {
                    DmgCount = HP;
                    ChangeAction( 0, 0, 4 );
                    MoveFlg = 15;
                    Enyint = 0;
                    ExSpinBackFlg = 1;
                    EraseCmndTarget();
                }
                else
                {
                    DmgCount = HP;
                    ExSpinBackFlg = 1;
                    if ( actNum < 3 )
                    {
                        ChangeAction( 0, 0, 4 );
                    }
                }
            }
            else if ( DmgCount - HP < 0 )
            {
                DmgCount = HP;
            }
            break;
        case 1:
            if ( DmgCount - HP >= DmgWait )
            {
                if ( MoveFlg == 4 || MoveFlg == 6 )
                {
                    DmgCount = HP;
                    ChangeAction( 12, 0, 4 );
                    ActionStartFlg = 1.0f;
                    MoveFlg = 15;
                    Enyint = 0;
                    ExSpinBackFlg = 1;
                    EraseCmndTarget();
                }
                else
                {
                    DmgCount = HP;
                    ExSpinBackFlg = 1;
                    ChangeAction( 12, 0, 4 );
                }
            }
            break;
        }
    }
}

/*
================
ccBoss02::MagicSquare
================
*/
void ccBoss02::MagicSquare()
{
    int n;
    // the debug info records Z; nothing reads it
    float Z = 0.0f;
    float tempPos[4];
    float tempView[4];
    float ansVec[4];

    switch ( cou )
    {
    case 0:
        LockPlayer( 0 );
        ccVu0ClearVector( ZoomVec );
        ccVu0ClearVector( ZoomView );
        sceVu0UnitMatrix( CamMat );
        cameraGetPos( CamPos, 2 );
        cameraGetView( CamView, 2 );
        sceVu0RotMatrixZ( CamMat, CamMat, dirc[2] );
        bossCam->SetMode( 5, 0.0f, 0, 0 );
        cou = 1;
        EnyFlg = 0;
        ccSetBossBlurColor( bossBlur, ExARGB );
        CamDist = ccGetDist( CamPos, pos );
        break;
    case 1:
        if ( !EnyFlg )
        {
            sceVu0UnitMatrix( CamMat );
            sceVu0RotMatrixZ( CamMat, CamMat, dirc[2] );
            ZoomVec[1] = -1500.0f;
            ZoomVec[2] = 200.0f;
            ZoomView[1] = 1.0f + ZoomVec[1];
            sceVu0ApplyMatrix( tempPos, CamMat, ZoomVec );
            sceVu0ApplyMatrix( tempView, CamMat, ZoomView );
            sceVu0AddVector( tempPos, pos, tempPos );
            sceVu0AddVector( tempView, CamView, tempView );
            bossCam->SetFreeCamPosView( tempPos, tempView );
            sceVu0SubVector( ansVec, pos, tempView );
            cou++;
        }
        break;
    case 2:
        if ( !EnyFlg )
        {
            ccSetBossBlurColor( bossBlur, DefaultARGB );
            EraseCmndTarget();
            Enyint = abs( ccRand() % 3 );
            ccBossEffMagicSquareCreate( pos, Enyint );
            THIS = this;
            Enyfloat = BeginStageEffect( 0x64000000, 15, 15, 32277 );
            ccVu0ClearVector( ZoomVec );
            ccVu0ClearVector( ZoomView );
            sceVu0UnitMatrix( CamMat );
            cameraGetPos( CamPos, 2 );
            cameraGetView( CamView, 2 );
            sceVu0RotMatrixZ( CamMat, CamMat, ccGetDirc( targetPos, pos ) );
            ZoomVec[1] += 700.0f;
            ZoomVec[2] += 50.0f;
            sceVu0ApplyMatrix( tempPos, CamMat, ZoomVec );
            sceVu0AddVector( tempPos, CamPos, tempPos );
            bossCam->SetFreeCamPosView( tempPos, pos );
            cou++;
        }
        break;
    case 50:
        if ( !EnyFlg )
        {
            ccVu0ClearVector( ZoomVec );
            ZoomVec[1] = 1150.0f;
            ZoomVec[2] = 150.0f;
            sceVu0ApplyMatrix( tempPos, CamMat, ZoomVec );
            sceVu0AddVector( tempPos, targetPos, tempPos );
            bossCam->SetFreeCamPosView( tempPos, pos );
            ZoomVec[1] += 90.0f;
            ZoomView[1] = ZoomVec[1] - 1.0f;
            EnyFlg = 1;
            cou = 1;
        }
        break;
    default:
        if ( !EnyFlg )
        {
            cou++;
            cameraGetPos( tempPos, 2 );
            tempPos[2] += 10.0f;
            bossCam->SetFreeCamPosView( tempPos, pos );
        }
        break;
    }
    if ( EnyFlg )
    {
        cou++;
        if ( cou == 10 )
        {
            switch ( Enyint )
            {
            case 0:
                IceAttack();
                break;
            case 1:
                ThunderAttack();
                break;
            case 2:
                BlazeAttack();
                break;
            }
            n = (int)Enyfloat;
            EndStageEffect( n, 0x64000000, 35 );
            ResetData();
            ChangeAction( 4, 3, 4 );
        }
    }
}

/*
================
ccBoss02::MagicDamage
================
*/
int ccBoss02::MagicDamage( float *, int mode )
{
    int flg;

    if ( THIS->Enyint == 0 )
    {
        ccBossSkillDamage( THIS, THIS->targetChar, mode );
    }
    THIS->Enyint++;
    if ( THIS->Enyint < 21 )
    {
        THIS->bossCam->QuakeCam( THIS->QuakeVector );
    }
    if ( THIS->Enyint == 60 )
    {
        THIS->ChangeAction( 0, 1, 4 );
        THIS->UnlockPlayer();
        THIS->bossCam->SetMode( 6, 0.0f, 0, 0 );
        flg = 1;
    }
    else
    {
        flg = 0;
    }
    return flg;
}

/*
================
ccBoss02::EnemyAttack
================
*/
void ccBoss02::EnemyAttack()
{
    unsigned char flg;

    flg = 0;
    if ( bdata->maxPP / 2 <= bparam->PP )
    {
        if ( (float)fabs( ccRand() % 101 ) < 30.0f )
        {
            flg = 1;
        }
        else
        {
            flg = 0;
        }
    }
    else
    {
        flg = 0;
    }
    ChangeAction( 5, 3, 4 );
}

/*
================
ccBoss02::AllAttack
================
*/
void ccBoss02::AllAttack()
{
    int aws;
    ccParticleGenerator *gp;
    int ID;
    float Trot[4];
    float Tsca[4];
    float Spoint[4];
    ccEffSamonRing *Sub1;

    switch ( flg )
    {
    case 1:
        if ( pos[2] <= -4.0f )
        {
            moveVector[2] = 0;
            pos[2] = -4.0f;
            flg++;
            anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunk( "ANM_xx11wave" ), 0 );
            QuakeVector[0] = 15.0f;
            QuakeVector[1] = 15.0f;
            QuakeVector[2] = 15.0f;
            SkAtk = ccGetBossSkillParam( 4 );
        }
        else if ( temphi )
        {
            moveVector[2] = -100.0f;
        }
        break;
    case 2:
        aws = (int)SkAtk->targetRange;
        _HoldPartyInRange( aws );
        actCount++;
        if ( actCount <= 50 )
        {
            bossCam->QuakeCam( QuakeVector );
        }
        if ( actCount == 3 )
        {
            scFadeDef->EntryFlash( 30, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
            ccBossEffWaveShockCreate( pos, dirc, 1.0f );
            EnyFlg = 0;
        }
        if ( actCount == 30 )
        {
            ccVu0ClearVector( Trot );
            ccVu0ClearVector( Tsca );
            Tsca[0] = Tsca[1] = Tsca[2] = Tsca[3] = 1.0f;
            Spoint[0] = Spoint[1] = Spoint[2] = Spoint[3] = 0.5f;
            ID = ccBossEffSamonRingCreate( pos, Trot, Tsca, 192 );
            Sub1 = (ccEffSamonRing *)ccGetBossEffAdrs( ID );
            Sub1->BurstTransparency( 0.02f );
            Sub1->BurstScale( Spoint );
            Sub1->EnyFlg = 1;
            gp = new ccParticleGenerator( &BurstGenerator[2], &BurstForceField[1], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, pos );
            if ( gp )
            {
                gp->distSW = 0;
            }
            startParticleGenerator( gp );
        }
        if ( actCount == 40 )
        {
            ccBossSkillDamage( this, pos, 4 );
        }
        if ( !( Hipos < pos[2] ) )
        {
            pos[2] += 2.0f;
        }
        aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX( pos, dirc );
        DrawParts( anmw, 0 );
        if ( aws )
        {
            pos[2] = Hipos;
            actProccess = 3;
            QuakeVector[0] = 5.0f;
            QuakeVector[1] = 5.0f;
            QuakeVector[2] = 5.0f;
            OnBodyHit();
            EntryCmndTarget();
            if ( EPITAPH_FLG == 0 )
            {
                ChangeAction( 0, 0, 4 );
            }
            if ( EPITAPH_FLG == 1 )
            {
                ChangeAction( 12, 3, 4 );
            }
        }
        break;
    }
}

/*
================
ccBoss02::IceAttack
================
*/
void ccBoss02::IceAttack()
{
    int n;
    float Rot2;
    float Rot;
    float Z;
    float Y;
    float Mat[4][4];
    float Vec[4][4];

    sceVu0UnitMatrix( Mat );
    ccVu0ClearVector( Vec[0] );
    ccVu0ClearVector( Vec[1] );
    ccVu0ClearVector( Vec[2] );
    ccVu0ClearVector( Vec[3] );
    Y = dirc[2] + ccRandF( 0.2f );
    if ( Y > PI )
    {
        Y -= 2 * PI;
    }
    if ( Y < -PI )
    {
        Y += 2 * PI;
    }
    sceVu0CopyVector( Vec[0], pos );
    for ( n = 0; n < 3; n++ )
    {
        sceVu0UnitMatrix( Mat );
        Y = ccRand() % 5 * 100 + 1200;
        Y = abs( Y );
        Vec[1][0] = Y;
        Z = ccRand() % 6 * 100;
        Z = abs( Z );
        Vec[2][0] = Z;
        Y = ccRand() % 5 * 100;
        Y = abs( Y );
        Vec[1][2] = 500.0f + Y;
        Y = ccRand() % 5 * 100;
        Y = abs( Y );
        Vec[2][2] = 800.0f + Y;
        sceVu0CopyVector( Vec[3], targetChar->pos );
        Vec[3][2] = 10.0f;
        switch ( n )
        {
        case 0:
            Vec[1][0] = Vec[1][0];
            Vec[2][0] = abs( ccRand() % 5 ) * 100 + 900;
            break;
        case 1:
            Vec[1][0] = -Vec[1][0];
            Vec[2][0] = -abs( ccRand() % 5 ) * 100 - 900;
            break;
        case 2:
            Vec[1][0] = Vec[1][0] * ( ccRandF( 1.0f ) + 0.5 );
            Vec[2][0] = Vec[2][0] * ccRandF( 0.3f );
            Y = abs( ccRand() % 5 ) * 100 + 1200;
            Vec[1][2] = 50.0f + Y;
            Y = abs( ccRand() % 5 ) * 100;
            Vec[2][2] = 100.0f + Y;
            break;
        }
        Rot2 = dirc[2];
        sceVu0RotMatrixZ( Mat, Mat, Rot2 );
        sceVu0ApplyMatrix( Vec[1], Mat, Vec[1] );
        sceVu0RotMatrixZ( Mat, Mat, -PI );
        sceVu0ApplyMatrix( Vec[2], Mat, Vec[2] );
        sceVu0AddVector( Vec[1], Vec[1], pos );
        sceVu0AddVector( Vec[2], Vec[2], Vec[3] );
        if ( n != 0 )
        {
            ccBossEffIceMissileCreate( Vec, 0, 0, 0 );
        }
        else
        {
            ccBossEffIceMissileCreate( Vec, 1, MagicDamage, bossCam );
        }
    }
}

/*
================
ccBoss02::ThunderAttack
================
*/
void ccBoss02::ThunderAttack()
{
    int n;
    // the debug info records Rot2; nothing reads it
    float Rot2 = 0.0f;
    float Rot;
    float Z;
    float Y;
    float Mat[4][4];
    float Vec[4][4];

    sceVu0UnitMatrix( Mat );
    ccVu0ClearVector( Vec[0] );
    ccVu0ClearVector( Vec[1] );
    ccVu0ClearVector( Vec[2] );
    ccVu0ClearVector( Vec[3] );
    Rot = dirc[2] + ccRandF( 0.2f );
    if ( Rot > PI )
    {
        Rot -= 2 * PI;
    }
    if ( Rot < -PI )
    {
        Rot += 2 * PI;
    }
    sceVu0CopyVector( Vec[0], pos );
    for ( n = 0; n < 3; n++ )
    {
        sceVu0UnitMatrix( Mat );
        Y = ccRand() % 5 * 100 + 1200;
        Y = abs( Y );
        Vec[1][0] = Y;
        Z = ccRand() % 6 * 100;
        Z = abs( Z );
        Vec[2][0] = Z;
        Y = ccRand() % 5 * 100;
        Y = abs( Y );
        Vec[1][2] = 500.0f + Y;
        Y = ccRand() % 5 * 100;
        Y = abs( Y );
        Vec[2][2] = 800.0f + Y;
        sceVu0CopyVector( Vec[3], targetChar->pos );
        Vec[3][2] = 10.0f;
        switch ( n )
        {
        case 0:
            Vec[1][0] = Vec[1][0];
            Vec[2][0] = ccRand() % 5 * 100 + 200;
            break;
        case 1:
            Vec[1][0] = -Vec[1][0];
            Vec[2][0] = -( ccRand() % 5 ) * 100 + 200;
            break;
        case 2:
            Vec[1][0] = Vec[1][0] * ( ccRandF( 1.0f ) + 0.5 );
            Vec[2][0] = Vec[2][0] * ccRandF( 0.3f );
            Rot = dirc[2];
            Y = ccRand() % 5 * 100 + 800;
            Y = abs( Y );
            Vec[1][2] = 50.0f + Y;
            Y = abs( ccRand() % 5 ) * 100;
            Vec[2][2] = 100.0f + Y;
            break;
        }
        sceVu0RotMatrixZ( Mat, Mat, Rot );
        sceVu0ApplyMatrix( Vec[1], Mat, Vec[1] );
        sceVu0ApplyMatrix( Vec[2], Mat, Vec[2] );
        sceVu0AddVector( Vec[1], Vec[1], pos );
        sceVu0AddVector( Vec[2], Vec[2], Vec[3] );
        if ( n != 0 )
        {
            ccBossEffLightningMissileCreate( Vec, 0, 0, 0 );
        }
        else
        {
            ccBossEffLightningMissileCreate( Vec, 1, MagicDamage, bossCam );
        }
    }
}

/*
================
ccBoss02::BlazeAttack
================
*/
void ccBoss02::BlazeAttack()
{
    int n;
    // the debug info records Rot2; nothing reads it
    float Rot2 = 0.0f;
    float Rot;
    float Z;
    float Y;
    float Mat[4][4];
    float Vec[4][4];

    sceVu0UnitMatrix( Mat );
    ccVu0ClearVector( Vec[0] );
    ccVu0ClearVector( Vec[1] );
    ccVu0ClearVector( Vec[2] );
    ccVu0ClearVector( Vec[3] );
    Rot = dirc[2] + ccRandF( 0.2f );
    if ( Rot > PI )
    {
        Rot -= 2 * PI;
    }
    if ( Rot < -PI )
    {
        Rot += 2 * PI;
    }
    sceVu0CopyVector( Vec[0], pos );
    for ( n = 0; n < 3; n++ )
    {
        sceVu0UnitMatrix( Mat );
        Y = ccRand() % 5 * 100 + 1200;
        Y = abs( Y );
        Vec[1][0] = Y;
        Z = ccRand() % 6 * 100;
        Z = abs( Z );
        Vec[2][0] = Z;
        Y = ccRand() % 5 * 100;
        Y = abs( Y );
        Vec[1][2] = 500.0f + Y;
        Y = ccRand() % 5 * 100;
        Y = abs( Y );
        Vec[2][2] = 800.0f + Y;
        sceVu0CopyVector( Vec[3], targetChar->pos );
        Vec[3][2] = 10.0f;
        switch ( n )
        {
        case 0:
            Vec[1][0] = Vec[1][0];
            Vec[2][0] = abs( ccRand() % 5 ) * 100 + 400;
            break;
        case 1:
            Vec[1][0] = -Vec[1][0];
            Vec[2][0] = -abs( ccRand() % 5 ) * 100 - 400;
            break;
        case 2:
            Vec[1][0] = Vec[1][0] * ( ccRandF( 1.0f ) + 0.5 );
            Vec[2][0] = Vec[2][0] * ccRandF( 0.3f );
            Rot = dirc[2];
            Y = ccRand() % 5 * 100 + 800;
            Y = abs( Y );
            Vec[1][2] = 50.0f + Y;
            Y = abs( ccRand() % 5 ) * 100;
            Vec[2][2] = 100.0f + Y;
            break;
        }
        sceVu0RotMatrixZ( Mat, Mat, Rot );
        sceVu0ApplyMatrix( Vec[1], Mat, Vec[1] );
        sceVu0ApplyMatrix( Vec[2], Mat, Vec[2] );
        sceVu0AddVector( Vec[1], Vec[1], pos );
        sceVu0AddVector( Vec[2], Vec[2], Vec[3] );
        if ( n != 0 )
        {
            ccBossEffBlazeMissileCreate( Vec, 0, 0, 0 );
        }
        else
        {
            ccBossEffBlazeMissileCreate( Vec, 1, MagicDamage, bossCam );
        }
    }
}

/*
================
ccBoss02::Slave
================
*/
void ccBoss02::Slave()
{
    int i;
    ccBoss02Slave *slv;
    int sn;

    for ( i = 0; i < 4; i++ )
    {
        if ( slaveNum[i] )
        {
            slv = (ccBoss02Slave *)slaveCtrl[i];
            for ( sn = 0; sn < slaveNum[i]; sn++ )
            {
                slv->Main();
                slv++;
            }
        }
    }
}

/*
================
ccBoss02::EntrySlave
================
*/
int ccBoss02::EntrySlave( int sn, int on )
{
    int ret;
    ccBoss02Slave *slv;
    int i;

    ret = -1;
    slv = (ccBoss02Slave *)slaveCtrl[sn];
    for ( i = 0; i < slaveNum[sn]; i++ )
    {
        if ( slv->CheckExit() )
        {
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
ccBoss02Slave::ccBoss02Slave
================
*/
ccBoss02Slave::ccBoss02Slave()
{
    ccBoss02Slave *setP;
    // the debug info records CMPSTR and n; nothing reads them
    char *CMPSTR = 0;
    int n = 0;

    samon = 0;
    flg = 0;
    EndFlg = 0;
    EffCmp = 0;
    EffAnm = 0;
    EnyFlg = 1;
    Dist = 0.0f;
    Dirc = 0.0f;
    Transparency = 1.0f;
    setP = this;
    SetBaseParam( ccGetBossParam( 10 ), &setP->param );
    OffDraw();
    ccsc = ccStream::GetCCSAdrs( "x21" );
    anm = new ccAnm;
    anm->SetAnm( ccsc, "ANM_ex21mon1", 0 );
    Mirror = new BreakMirror;
    Mirror->SlaveMaster = setP;
    QuakeVector[0] = 20.0f;
    QuakeVector[1] = 16.0f;
    QuakeVector[2] = 14.0f;
}

/*
================
ccBoss02Slave::SetMonster
================
*/
void ccBoss02Slave::SetMonster( int ID )
{
    switch ( ID )
    {
    case 0:
        actAnmTbl = Mon1;
        anm->SetAnm( ccsc, Mon1[0], 0 );
        Mirror->SetStream( ccsc, ID );
        break;
    case 1:
        actAnmTbl = Mon2;
        anm->SetAnm( ccsc, Mon2[0], 0 );
        Mirror->SetStream( ccsc, ID );
        break;
    case 2:
        actAnmTbl = Mon3;
        anm->SetAnm( ccsc, Mon3[0], 0 );
        Mirror->SetStream( ccsc, ID );
        break;
    }
    samonID = ID;
}

/*
================
ccBoss02Slave::EnemyAttackStream
================
*/
void ccBoss02Slave::EnemyAttackStream( int ID )
{
    switch ( ID )
    {
    case 0:
        ccRequestBossStream( ccMenu, 39, 0 );
        break;
    case 1:
        ccRequestBossStream( ccMenu, 40, 0 );
        break;
    case 2:
        ccRequestBossStream( ccMenu, 41, 0 );
        break;
    }
}

/*
================
ccBoss02Slave::~ccBoss02Slave
================
*/
ccBoss02Slave::~ccBoss02Slave()
{
    delete Mirror;
    delete clump;
    delete anm;
    if ( EffAnm )
    {
        delete EffAnm;
    }
    if ( EffCmp )
    {
        delete EffCmp;
    }
}

/*
================
ccBoss02Slave::SetStartPosition
================
*/
void ccBoss02Slave::SetStartPosition()
{
    float Yrot;
    // the debug info records ObjRot; nothing reads it
    float ObjRot = 0.0f;
    sceVu0FMATRIX Mat;
    float spd[4];
    float CamRot[4];

    cameraGetRot( CamRot, camID );
    Yrot = PI + CamRot[2];
    if ( Yrot > PI )
    {
        Yrot -= 2 * PI;
    }
    if ( Yrot < -PI )
    {
        Yrot += 2 * PI;
    }
    dirc[2] = Yrot;
    sceVu0UnitMatrix( Mat );
    ccVu0ClearVector( spd );
    switch ( slaveID )
    {
    case 0:
        spd[2] += 500.0f;
        sceVu0RotMatrixZ( Mat, Mat, Yrot );
        sceVu0ApplyMatrix( spd, Mat, spd );
        sceVu0AddVector( pos, pos, spd );
        StartCount = 0;
        spin[0] = ccRandF( 0.04f );
        spin[1] = ccRandF( 0.1f );
        spin[2] = ccRandF( 0.01f );
        scale[0] = 5.0f;
        scale[1] = 5.0f;
        scale[2] = 5.0f;
        sceVu0CopyVector( Pos, pos );
        Pos[2] += 150.0f;
        break;
    case 1:
        moveDirc = dirc[2];
        spd[0] += 500.0f;
        spd[2] += 500.0f;
        sceVu0RotMatrixZ( Mat, Mat, -PI );
        sceVu0RotMatrixZ( Mat, Mat, Yrot );
        sceVu0ApplyMatrix( spd, Mat, spd );
        sceVu0AddVector( pos, spd, pos );
        StartCount = 30;
        spin[0] = ccRandF( 0.01f );
        spin[1] = ccRandF( 0.2f );
        spin[2] = ccRandF( 0.3f );
        scale[0] = 5.0f;
        scale[1] = 5.0f;
        scale[2] = 5.0f;
        sceVu0CopyVector( Pos, pos );
        Pos[2] += 150.0f;
        break;
    case 2:
        spd[0] -= 500.0f;
        spd[2] = 500.0f;
        sceVu0RotMatrixZ( Mat, Mat, -PI );
        sceVu0RotMatrixZ( Mat, Mat, Yrot );
        sceVu0ApplyMatrix( spd, Mat, spd );
        sceVu0AddVector( pos, spd, pos );
        StartCount = 60;
        spin[0] = ccRandF( 0.03f );
        spin[1] = ccRandF( 0.09f );
        spin[2] = ccRandF( 0.3f );
        scale[0] = 5.0f;
        scale[1] = 5.0f;
        scale[2] = 5.0f;
        sceVu0CopyVector( Pos, pos );
        Pos[2] += 150.0f;
        break;
    }
}

/*
================
ccBoss02Slave::Think
================
*/
void ccBoss02Slave::Think()
{
    float Test[4];
    float sub[4];

    ccVu0ClearVector( Test );
    switch ( actNum )
    {
    case 0:
        if ( orderNum )
        {
            Transparency = 1.0f;
            EnyFlg = 1;
            sceVu0CopyVector( pos, master->pos );
            sceVu0CopyVector( dirc, master->dirc );
            dirc[2] -= PI;
            if ( dirc[2] > PI )
            {
                dirc[2] -= 2 * PI;
            }
            if ( dirc[2] < -PI )
            {
                dirc[2] += 2 * PI;
            }
            ccTransPosW2P( posP, pos );
            OnDraw();
            ChangeAction( 7, 0, 4 );
            ccVu0ClearVector( sub );
            ccVu0ClearVector( Rot );
            ccVu0ClearVector( scale );
            ccVu0ClearVector( moveVector );
        }
        GetMasterTarget();
        SetStartPosition();
        break;
    case 7:
        if ( 0 < StartCount )
        {
            StartCount--;
        }
        targetDirc = ccGetDirc( pos, TargetPOS );
        Dist = targetDist = ccGetDist( pos, TargetPOS );
        Dirc = targetDirc;
        if ( StartCount == 1 )
        {
            ccSeOn3DNote( 61, pos, 53 );
        }
        if ( StartCount <= 0 && flg == 0 )
        {
            SetLotate();
            SetTan();
            if ( samon )
            {
                samon->SetPosRot( Pos, dirc );
            }
        }
        if ( flg == 0 && targetDist < 70.0f )
        {
            flg = 1;
            OffDraw();
            EnemyBurst();
            QuakeTime = 40;
            QuakeVector[0] = 30.0f;
            QuakeVector[1] = 34.0f;
            QuakeVector[2] = 40.0f;
            ccBossSkillDamage( master, pos, 8 );
        }
        if ( flg )
        {
            Mirror->MainMirror();
            if ( QuakeTime == 20 )
            {
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 8.0f;
                QuakeVector[2] = 7.0f;
            }
            if ( QuakeTime-- >= 0 )
            {
                bcamera->QuakeCam( QuakeVector );
            }
            if ( Mirror->CheckAnmEnd() )
            {
                ChangeAction( 0, 0, 4 );
                flg = 0;
                EndFlg = 1;
                actNum = 0;
                OnExit();
                actAnmTbl = 0;
            }
        }
        break;
    }
}

/*
================
ccBoss02Slave::EnemyBurst
================
*/
void ccBoss02Slave::EnemyBurst()
{
    int ringID;
    ccEffSamonRing *Sub2;
    ccEffSamonRing *Sub1;
    ccParticleGenerator *gp;
    int ID;
    float offset[4];
    float Tpos[4];
    float Trot[4];
    float Tsca[4];
    float Spoint[4];
    float Vcam[4];

    gp = new ccParticleGenerator( &BurstGenerator[3], &BurstForceField[4], &BurstForceField[3], 0, 0 );
    sceVu0CopyVector( gp->pos, TargetPOS );
    startParticleGenerator( gp );
    ccVu0ClearVector( offset );
    offset[2] = 50.0f;
    sceVu0AddVector( offset, offset, TargetPOS );
    gp = new ccParticleGenerator( &BurstGenerator[4], &BurstForceField[5], 0, 0, 0 );
    sceVu0CopyVector( gp->pos, offset );
    startParticleGenerator( gp );
    if ( samon )
    {
        samon->BurstTransparency( 0.1f );
    }
    if ( samon )
    {
        samon->EnyFlg = 1;
    }
    cameraGetRot( Vcam, camID );
    ccVu0ClearVector( Trot );
    Trot[1] = PI / 4.0 + ccRandF( 0.2f );
    Trot[2] = PI / 5.0 + Vcam[2];
    if ( Trot[2] > PI )
    {
        Trot[2] -= 2 * PI;
    }
    if ( Trot[2] < -PI )
    {
        Trot[2] += 2 * PI;
    }
    sceVu0CopyVector( Tpos, Pos );
    sceVu0CopyVector( Tsca, scale );
    Tsca[0] = Tsca[1] = Tsca[2] = Tsca[3] = 1.5f;
    Spoint[0] = Spoint[1] = Spoint[2] = Spoint[3] = 0.5f;
    int IDlist[3] = { 191, 193, 191 };
    ringID = IDlist[samonID];
    ID = ccBossEffSamonRingCreate( Tpos, Trot, Tsca, ringID );
    Sub2 = (ccEffSamonRing *)ccGetBossEffAdrs( ID );
    Sub2->BurstTransparency( 0.04f );
    Sub2->BurstScale( Spoint );
    Sub2->EnyFlg = 1;
    Trot[0] = -Trot[0];
    Trot[2] += PI / 2;
    if ( Trot[2] > PI )
    {
        Trot[2] -= 2 * PI;
    }
    if ( Trot[2] < -PI )
    {
        Trot[2] += 2 * PI;
    }
    ID = ccBossEffSamonRingCreate( Tpos, Trot, Tsca, ringID );
    Sub1 = (ccEffSamonRing *)ccGetBossEffAdrs( ID );
    Sub1->BurstTransparency( 0.04f );
    Sub1->BurstScale( Spoint );
    Sub1->EnyFlg = 1;
    ccSeOn3DNote( 56, pos, 72 );
    ccSeOn3DNote( 66, pos, 45 );
}

/*
================
ccBoss02Slave::GetPosRot
================
*/
void ccBoss02Slave::GetPosRot( float (*Getpos)[4], float (*Getrot)[4] )
{
    *Getpos = pos;
    *Getrot = dirc;
}

/*
================
ccBoss02Slave::GetMasterTarget
================
*/
void ccBoss02Slave::GetMasterTarget()
{
    targetChar = master->targetChar;
}

/*
================
ccBoss02Slave::SetTan
================
*/
void ccBoss02Slave::SetTan()
{
    float tan;
    float Spd[4];
    float mtx[4][4];

    tan = atan2f( posP[2], Dist );
    if ( tan > PI )
    {
        tan -= 2 * PI;
    }
    if ( tan < -PI )
    {
        tan += 2 * PI;
    }
    sceVu0UnitMatrix( mtx );
    ccVu0ClearVector( Spd );
    ccVu0ClearVector( moveVector );
    sceVu0RotMatrixY( mtx, mtx, tan );
    sceVu0RotMatrixZ( mtx, mtx, Dirc );
    sceVu0RotMatrixZ( mtx, mtx, -PI / 2 );
    if ( Dist > 100.0f )
    {
        Spd[0] = 150.0f;
    }
    else
    {
        Spd[0] = 100.0f;
    }
    sceVu0ApplyMatrix( moveVector, mtx, Spd );
}

/*
================
ccBoss02Slave::SetLotate
================
*/
void ccBoss02Slave::SetLotate()
{
    dirc[0] += spin[0];
    dirc[2] += spin[2];
    if ( dirc[0] > PI )
    {
        dirc[0] -= 2 * PI;
    }
    if ( dirc[1] > PI )
    {
        dirc[1] -= 2 * PI;
    }
    if ( dirc[2] > PI )
    {
        dirc[2] -= 2 * PI;
    }
    if ( dirc[0] < -PI )
    {
        dirc[0] += 2 * PI;
    }
    if ( dirc[1] < -PI )
    {
        dirc[1] += 2 * PI;
    }
    if ( dirc[2] < -PI )
    {
        dirc[2] += 2 * PI;
    }
    sceVu0CopyVector( Pos, pos );
    Pos[2] += 150.0f;
}


// fellow.cpp -- the fellow class: its motion, its note handling, its skill use and its per-frame systems

#include "source/fellow.h"
#include "source/skill.h"
#include "source/party.h"
#include "source/player.h"
#include "source/personal.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/evmng.h"
#include "source/hit.h"
#include "source/world_man.h"
#include "system/libccs.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include <math.h>
#include <stdlib.h>

/*
================
ccFellow::~ccFellow
================
*/
ccFellow::~ccFellow()
{
    int n;

    delete anm;
    delete clump;
    n = ccSpcManager.CheckSpc( base->id );
    if ( n != -1 )
    {
        ccSpcManager.registry[n].charPtr = 0;
    }
    n = ccPartyManager.CheckMemberID( base->id );
    if ( n != -1 )
    {
        ccPartyManager.memberChar[n] = 0;
    }
}

/*
================
ccFellow::Initialize
================
*/
#ifdef NON_MATCHING // 0041ae80 Initialize__8ccFellowFPPc OPEN: 4 of 475 words, register/schedule: retail computes the StartPos vector address into a1 before this+0x40/0x60 into a0 in both sceVu0CopyVector calls (mine orders a0 first)
void ccFellow::Initialize( char * *mtbl )
{
    EVENTAREA_INFO *info;

    partyFlag = ccSpcManager.registry[SpcListNum].partyFlag;
    id = ccSpcManager.registry[SpcListNum].id;
    if ( partyFlag == 1 )
    {
        ccRestoreSpcCondition( this );
    }
    speed = ( (ccSpcParam *)personality )->velocity;
    followSW = 1;
    targetChar = 0;
    targetFlag = 0;
    dispWait = 0;
    atkDellay = ( rand() >> 3 ) & 0x1f;
    if ( HP == 0 )
    {
        SP = 0;
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
    }
    switch ( condition.dead )
    {
    case 5:
        condition.dead = 0;
        ghostFlag = 0;
        break;
    case 2:
    case 3:
    case 4:
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
        break;
    }
    skillID = 0;
    skillStatus = 0;
    ccVu0ZeroVector( diskOffset );
    sceVu0CopyVector( pos, StartPos[SpcListNum].pos );
    sceVu0CopyVector( dirc, StartPos[SpcListNum].dirc );
    if ( worldman->GetTransMode() )
    {
        worldman->GetTransCenter( diskOffset );
        sceVu0SubVector( diskOffset, pos, diskOffset );
        diskOffset[3] = 1.0f;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = ( (ccSpcParam *)personality )->base.width;
    bodyHit.height = ( (ccSpcParam *)personality )->base.height / 2.0f;
    bodyHit.type = 6;
    bodyHit.mask2 = 0x40000001;
    bodyHit.HitDisable();
    ccsc = ccSpcManager.registry[SpcListNum].body;
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    if ( worldman->GetFieldType() == 4 && game->dungeon == 0 )
    {
        goto field;
    }
    switch ( game->area )
    {
    case 1:
    field:
        if ( game->areaPrev == 0 )
        {
            info = worldman->GetEventAreaInfo();
            if ( ccCheckGtHack() && gateHackingOutID != -1 && volumeNum < 4 )
            {
                dispSW = 0;
                dispWait = 65;
                SetActNum( 2 );
                if ( condition.dead == 0 )
                {
                    bodyHit.HitEnable();
                }
            }
            else
            {
                transferLag = ( rand() % 4 ) * 5;
                SetActNum( 13 );
            }
        }
        else if ( game->areaPrev == 2 )
        {
            SetActNum( 2 );
            if ( condition.dead == 0 )
            {
                bodyHit.HitEnable();
            }
        }
        else
        {
            SetActNum( 2 );
            if ( condition.dead == 0 )
            {
                bodyHit.HitEnable();
            }
        }
        break;
    case 0:
        transferLag = ( rand() % 4 ) * 5;
        SetActNum( 13 );
        break;
    case 2:
        if ( worldman->warpFlag )
        {
            SetActNum( 13 );
        }
        else
        {
            SetActNum( 2 );
            if ( condition.dead == 0 )
            {
                bodyHit.HitEnable();
            }
        }
        break;
    default:
        SetActNum( 2 );
        if ( condition.dead == 0 )
        {
            bodyHit.HitEnable();
        }
        break;
    }
    motionTbl = mtbl;
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( motionTbl[actNum], 0 ), 0 );
    anm->SetNoteProcess( ccFellowCheckNote );
    objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
    if ( ( (ccSpcParam *)personality )->job == 4 )
    {
        objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_weaponr", 0, 0 );
    }
    else
    {
        objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
    }
    EquipWeapon();
    if ( dispSW && !( CheckBootStatus() & 4 ) )
    {
        ccEntryCmnd( this );
    }
    if ( CheckBootStatus() & 4 )
    {
        ccCheckGtHack();
    }
    affectFunc = fellowsAffectFunc;
    SetBootStatus( CheckBootStatus() );
    if ( actNum != 2 )
    {
        restraintSW = 1;
    }
}
#endif

/*
================
ccFellow::Main
================
*/
void ccFellow::Main()
{
    float dc[4];
    int p;

    nowFellowPtr = this;
    switch ( weaponChangeSW )
    {
    case 1:
        EquipWeapon();
        weaponChangeSW = -1;
        break;
    case -1:
        DeleteWeaponCCS();
        weaponChangeSW = 0;
        break;
    }
    if ( base->id == 8 && eventMng->puppetShow == 1 && CheckControlMode() == 1 && GetNoDeathFlag() == 1 )
    {
        p = -1;
    }
    else
    {
        p = condition.dead;
    }
    CalcReal( p );
    if ( CheckLevelUp() && actNum != 14 )
    {
        effLevelUp( this );
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    ccVu0ClearVector( movePos );
    if ( !ai->manualSW && worldman->GetTransMode() )
    {
        worldman->GetTransCenter( dc );
        ccTransPosW2P( dc, dc );
        sceVu0AddVector( posP, dc, diskOffset );
        posP[3] = 1.0f;
        ccTransPosP2W( pos, posP );
    }
    if ( condition.dead == 2 )
    {
        if ( cnt-- < 0 )
        {
            cnt = 0;
            anmFlag = 1;
            SetActNum( 10 );
            SetActNumOld( 10 );
            condition.dead = 3;
            effOpenBox( pos );
            effOpenBox( pos );
        }
    }
    if ( recallFlag && partyFlag < 0 && actNum == 14 )
    {
        recallFlag = 0;
        partyFlag = 1;
        SetActNum( 13 );
        ccAIRecall( ai );
    }
    if ( partyFlag == -2 && actNum == 14 )
    {
        ai->SysMsgWithdrawal();
        ccDeleteCmnd( this );
        bodyHit.~ccCharHit();
        exitFlag = 1;
        return;
    }
    if ( ai && !ccCheckGtHackAnm() )
    {
        ai->Brains();
    }
    if ( condition.hold || condition.sleep || condition.paralysis )
    {
        moveFlag = 0;
        nowSpeed = 0.0f;
    }
    else
    {
        Move();
    }
    HitCheck( movePos );
    pos[0] += movePos[0];
    pos[1] += movePos[1];
    pos[2] = ccLandHitCheck( pos, 0x20000001 );
    hitAttribute = checkHitResultAttlibute();
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    Action();
    anm->NoteProcess();
    anm->SetMatrix_PosRotZYX( pos, dirc );
    setTransparency = transparency = cloak;
    if ( dispSW )
    {
        if ( Draw() )
        {
            if ( ( condition.dead == 0 || ( ghostFlag == 1 && condition.dead == 4 ) )
                && actNum != 12 && actNum != 13 && actNum != 14 )
            {
                ArmsEffect();
            }
            else
            {
                ClearArmsEffect();
            }
        }
        else
        {
            ClearArmsEffect();
        }
    }
    if ( dispWait )
    {
        if ( --dispWait <= 0 )
        {
            dispWait = 0;
            dispSW = 1;
            ccEntryCmnd( this );
        }
    }
    if ( !ai->manualSW && worldman->GetTransMode() )
    {
        worldman->GetTransCenter( diskOffset );
        sceVu0SubVector( diskOffset, pos, diskOffset );
        diskOffset[3] = 1.0f;
    }
    condition.hold = 0;
    Privately();
    if ( moveFlag )
    {
        stopCnt = 0;
    }
    else if ( stopCnt < 32767 )
    {
        stopCnt++;
    }
    cycle++;
}

/*
================
ccFellow::Move
================
*/
void ccFellow::Move()
{
    float sp;
    float pow;
    float ff;

    ccTransPosW2P( posP, pos );
    if ( condition.dead == 2 || condition.dead == 3 )
    {
        return;
    }
    if ( moveFlag )
    {
        if ( skillStatus & 2 )
        {
            ccSkillRequest( this, 0, 0 );
        }
        pow = 1.0f;
    }
    else
    {
        pow = 0.0f;
    }
    ff = dirc[2];
    if ( runFlag == 0 )
    {
        sp = 3.0f;
    }
    else
    {
        sp = speed;
    }
    movePos[0] = pow * speedRate * ( condition.speedValue * sp * sinf( ff ) );
    movePos[1] = pow * speedRate * ( condition.speedValue * -sp * cosf( ff ) );
    nowSpeed = condition.speedValue * sp * ( pow * speedRate );
}

/*
================
ccFellow::Influence
================
*/
#ifdef NON_MATCHING // 0041bdb0 Influence__8ccFellowFv OPEN: 506 of 560 words, size/frame: retail keeps this in s5 behind the locals, passes the short parameter unextended in cases 1-4, and tests noDeathFlag after the survive block (a jump back into it); mine tests it inline
void ccFellow::Influence()
{
    short sp;
    short hp;
    short p0;
    ccCondition *cd;

    hp = HP;
    sp = SP;
    cd = &condition;
    p0 = affectParam[0];
    switch ( affectType )
    {
    case 1:
    case 3:
        ccEntryFlyFontNew( 2, p0, pos, this, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        ccHitMarkDisp( this, affectPerson );
        hp -= p0;
        if ( hp < 0 )
        {
            hp = 0;
        }
        if ( condition.dead != 0 )
        {
            break;
        }
        if ( partyFlag != 0 && ccMenu )
        {
            ccMenu->SetPanelBure( checkPartyMenberNum( base->id ), 10 );
        }
        if ( affectType == 1 && !targetFlag )
        {
            targetFlag = 1;
            followSW = 0;
            targetChar = affectPerson;
        }
        if ( hp > 0 || affectType == 1 )
        {
            if ( ccSkillCheck( this ) == 1 )
            {
                ccSkillRequest( this, 0, 0 );
            }
            if ( hp > 0 || ( hp == 0 && base->exp >= 1000 ) || noDeathFlag )
            {
                if ( actNum < 7 && affectType == 1 )
                {
                    SetActNum( ( ( rand() >> 3 ) & 1 ) + 7 );
                    pauseSW = 1;
                    stopFlag = 1;
                    moveFlag = 0;
                    trajectorySW = 0;
                }
                if ( ai && ( affectPerson->base->type & 0xe0 ) )
                {
                    ai->ChatMessageDamage( p0 );
                }
            }
            else
            {
                SetActNum( 9 );
                pauseSW = 1;
                stopFlag = 1;
                moveFlag = 0;
                skillStatus = 0;
                skillID = 0;
                restraintSW = 0;
                attack = 0;
                trajectorySW = 0;
                armsEffectSW = 0;
                cd->dead = 2;
                cnt = 90;
                bodyHit.HitDisable();
                ClearCondition( (ccSpcParam *)personality );
                sp = 0;
                ClearConditionEffect();
                ai->ChatMessageResurrectPlz();
                ccAISysMsgSendP( 0x1000c, -1, CheckSysMsgID(), 0xffff, 0, 30, -1, this );
            }
        }
        break;
    case 2:
    case 4:
        ccEntryFlyFontNew( 3, p0, pos, this, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        ccHitMarkDisp( this, affectPerson );
        if ( condition.dead == 0 )
        {
            sp -= p0;
            if ( sp < 0 )
            {
                sp = 0;
            }
        }
        break;
    case 7:
    case 9:
        if ( condition.dead != 0 )
        {
            p0 = -1;
        }
        ccEntryFlyFontNew( 20, p0, pos, this, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        hp += p0;
        if ( hp > maxHP )
        {
            hp = maxHP;
        }
        if ( base->id != affectPerson->base->id )
        {
            ai->AffectMessages( affectType, affectPerson, hp );
        }
        break;
    case 8:
    case 10:
        if ( condition.dead != 0 )
        {
            p0 = -1;
        }
        ccEntryFlyFontNew( 5, p0, pos, this, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        sp += p0;
        if ( sp > maxSP )
        {
            sp = maxSP;
        }
        break;
    case 20:
        if ( condition.dead == 0 || condition.dead == 5 )
        {
            break;
        }
        if ( actNum == 9 || actNum == 10 )
        {
            SetActNum( 2 );
        }
        skillID = 0;
        skillStatus = 0;
        cd->dead = 5;
        bodyHit.HitEnable();
        cnt = 0;
        cloak = 0.0f;
        if ( ccCheckTarget( affectPerson ) && base->id != affectPerson->base->id )
        {
            ai->AffectMessages( affectType, affectPerson, 0 );
        }
        ccAISysMsgDeleteDelay( 0x1000d, CheckSysMsgID(), CheckSysMsgID() );
        break;
    case 16:
    case 17:
        if ( ccCheckTarget( affectPerson ) && base->id != affectPerson->base->id )
        {
            ai->AffectMessages( affectType, affectPerson, 0 );
        }
        break;
    case 18:
        if ( ccCheckTarget( affectPerson ) && base->id != affectPerson->base->id )
        {
            ai->AffectMessages( affectType, affectPerson, affectParam[1] );
        }
        break;
    case 14:
        ai->Greeting( affectPerson, 0 );
        break;
    case 15:
        ai->Greeting( affectPerson, 1 );
        break;
    case 13:
        effAfterDrain( affectPerson, 0 );
        effDrainCtrl( affectPerson, this, 0, 5, 3 );
        effDrainCtrl( affectPerson, this, 1, 5, 3 );
        cd->poison = 5400;
        cd->paralysis = 450;
        conditionNum = 1;
        cd->sleep = 450;
        cd->confusion = 300;
        cd->charm = 300;
        cd->speed = 900;
        cd->speedValue = 0.5f;
        cd->curse = 5400;
        if ( hp > maxHP / 2 )
        {
            hp = maxHP / 2;
        }
        if ( sp > maxSP / 2 )
        {
            sp = maxSP / 2;
        }
        break;
    case 0:
        ai->talkFlag = 0;
        break;
    }
    if ( noDeathFlag )
    {
        if ( HP < hp )
        {
            HP = hp;
        }
        if ( SP < sp )
        {
            SP = sp;
        }
    }
    else
    {
        HP = hp;
        SP = sp;
    }
}
#endif

/*
================
ccFellow::Action
================
*/
#ifdef NON_MATCHING // 0041c670 Action__8ccFellowFv
void ccFellow::Action()
{
    float t;                                 // sp+160
    int endTime;                             // a0
    int startTime;                           // s1
    int waitTime;                            // v1
    // float t;                                 // sp+160 (listed again: an inner block's local of the same name)
    int exitTime;                            // v0
    // int endTime;                             // a0 (listed again: an inner block's local of the same name)
    // int startTime;                           // v0 (listed again: an inner block's local of the same name)
    // int waitTime;                            // v1 (listed again: an inner block's local of the same name)
    int FI_TIME;                             // v0
    int FI_WAIT;                             // v0
    // float t;                                 // $f21 (listed again: an inner block's local of the same name)
    // int FI_TIME;                             // v0 (listed again: an inner block's local of the same name)
    // float t;                                 // $f20 (listed again: an inner block's local of the same name)
    int FO_TIME;                             // v0
    // float t;                                 // $f20 (listed again: an inner block's local of the same name)
    int st;                                  // v0
    int mt;                                  // v1
    // TODO
}
#endif

/*
================
ccFellow::CheckNote
================
*/
void ccFellow::CheckNote( ccAnmNote *note )
{
    int dmg;

    switch ( note->event )
    {
    case 0x8001:
    case 0x8002:
    case 0x8003:
    case 0x8004:
        break;
    case 0x8005:
        if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 && targetChar->HP != 0 )
        {
            if ( ai->InArmsRange( DistanceToTarget( targetChar ) ) )
            {
                dmg = CalcBattleDamage( targetChar, skillID, 1.0f, -1 );
                targetChar->EntryAffect( this, 1, dmg, skillID, 0 );
                if ( ai && ( targetChar->base->type & 0xe0 ) )
                {
                    ai->ChatMessageAttack( targetChar, dmg, skillID );
                }
            }
            else
            {
                targetChar->EntryAffect( this, 1, -1, skillID, 0 );
            }
        }
        break;
    case 1:
    case 2:
        if ( dispSW )
        {
            ccSeSetParamSPC( note->param, this );
        }
        if ( actNum == 5 )
        {
            ccEffPawSmoke( this, speed );
        }
        break;
    case 3:
        break;
    }
}

/*
================
fellowsAffectFunc
================
*/
void fellowsAffectFunc( ccChar *p )
{
    ccFellow *fw = static_cast<ccFellow *>( p );
    fw->Influence();
}

/*
================
ccFellowCheckNote
================
*/
void ccFellowCheckNote( ccAnmNote *note )
{
    nowFellowPtr->CheckNote( note );
}

/*
================
ccFellow::UseSkill
================
*/
int ccFellow::UseSkill( int sid, ccChar *tp )
{
    ccCondition *cp = &condition;

    if ( condition.sleep || cp->paralysis || cp->charm || cp->confusion )
    {
        return 0;
    }
    if ( !CheckAction( 6 ) )
    {
        return 0;
    }
    targetChar = tp;
    distTg = DistanceToTarget( targetChar );
    if ( !ccSkillCostCheck( this, sid ) )
    {
        return -1;
    }
    if ( !ccSkillRangeCheck( sid, distTg ) )
    {
        return -1;
    }
    ccSkillRequest( this, targetChar, sid );
    return 1;
}

/*
================
ccFellow::Attack
================
*/
int ccFellow::Attack( ccChar *tp, int  )
{
    float dist;
    int result;
    int itemUse;

    result = 1;
    itemUse = 0;
    if ( skillID > 1 )
    {
        return result;
    }
    if ( ai->firstTime || cycle % 180 == 0 )
    {
        if ( condition.confusion == 0 && condition.charm == 0 )
        {
            if ( CheckAction( 6 ) || CheckAction( 7 ) )
            {
                if ( ai->CheckSkillMask() & 3 )
                {
                    result = ai->SelectAttackSkill( tp );
                    if ( result < 0 )
                    {
                        result = 1;
                    }
                    else
                    {
                        if ( result == 2 )
                        {
                            itemUse = 1;
                        }
                        result = SelectAttackSkillResult;
                    }
                }
            }
        }
    }
    targetChar = tp;
    dist = DistanceToTarget( targetChar );
    if ( result == 1 )
    {
        if ( !CheckAction( 3 ) )
        {
            return 0;
        }
        if ( skillID == 1 )
        {
            if ( tp->condition.dead == 1 )
            {
                ccSkillRequest( this, targetChar, 0 );
            }
            return 1;
        }
        if ( tp->condition.dead == 1 )
        {
            return 0;
        }
        if ( moveFlag )
        {
            if ( dist - nowSpeed < 30.0f )
            {
                goto request;
            }
            return -1;
        }
        if ( ai->InArmsRange( dist ) == 0 )
        {
            return -1;
        }
    }
    else if ( itemUse )
    {
        if ( !CheckAction( 7 ) )
        {
            return 0;
        }
        if ( !ccSkillRangeCheck( ccGetItemParam( result )->skillID, dist ) )
        {
            return -1;
        }
        if ( tp->condition.dead == 1 )
        {
            return 0;
        }
        if ( ai->UseItem( result, tp ) == 1 && ai->firstTime )
        {
            ai->firstTime = 0;
        }
        goto counted;
    }
    else
    {
        if ( !CheckAction( 6 ) )
        {
            return 0;
        }
        if ( !ccSkillRangeCheck( result, dist ) )
        {
            return -1;
        }
        if ( tp->condition.dead == 1 )
        {
            return 0;
        }
        if ( ai->firstTime )
        {
            ai->firstTime = 0;
        }
    }
request:
    ccSkillRequest( this, targetChar, result );
counted:
    ai->atkTargetCnt++;
    if ( itemUse )
    {
        ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, ccGetItemParam( result )->skillID ), targetChar );
    }
    else if ( result != 1 )
    {
        ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, result ), targetChar );
    }
    return 1;
}


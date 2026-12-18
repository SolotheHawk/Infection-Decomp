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
#ifdef NON_MATCHING // 0041c670 Action__8ccFellowFv OPEN: 1679 of 1753 words, register/schedule: three extra-move sites (first ccCheckTarget arg via v0, ccGetSkillParam arg via v1, SetActNum(2) via v1) shift every later word; retail also keeps a0/a1 free of temps where mine uses them
void ccFellow::Action()
{
    int st;
    int mt;

    if ( skillID == 1 && targetChar && ccCheckTarget( targetChar ) )
    {
        if ( condition.confusion == 0 && condition.charm == 0 && !( targetChar->base->type & 0xe0 ) )
        {
            ccSkillRequest( this, 0, 0 );
        }
        if ( condition.charm != 0 && !( targetChar->base->type & 0x700000f ) )
        {
            ccSkillRequest( this, 0, 0 );
        }
        if ( condition.confusion != 0 && !( targetChar->base->type & 0x70000ef ) )
        {
            ccSkillRequest( this, 0, 0 );
        }
    }
    if ( skillStatus & 1 )
    {
        if ( skillID != 180 && ( !targetChar || ccCheckTarget( targetChar ) == 0 || targetChar->condition.dead != 0 ) )
        {
            ccSkillRequest( this, 0, 0 );
            attack = 0;
        }
        else
        {
            switch ( skillID )
            {
            case 1:
            if ( actNum < 7 )
            {
                skillStatus ^= 1;
                skillStatus |= 2;
                SetActNum( 15 );
                anmFlag = 0;
                restraintSW = 1;
                attack = 1;
                atkAnmCnt = 0;
                trajectorySW = 1;
                moveFlag = 0;
                stopFlag = 1;
                runFlag = 0;
                FaceTarget();
                SetArmsEffectColor( skillID );
                ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, 1 ), targetChar );
            }
            break;
            default:
            {
            int skillType = ccGetSkillParam( skillID )->type;
            int checkType;

            if ( skillType & 0x100 )
            {
                SetActNum( 17 );
            }
            else if ( skillType & 0x200 )
            {
                SetActNum( 18 );
            }
            else if ( skillType & 0x400 )
            {
                SetActNum( 19 );
            }
            else if ( skillType & 0x800 )
            {
                SetActNum( 20 );
            }
            else if ( skillType & 0x1000 )
            {
                SetActNum( 21 );
            }
            else
            {
                break;
            }
            skillStatus ^= 1;
            skillStatus |= 2;
            SetActNumOld( -1 );
            anmFlag = 0;
            atkAnmCnt = 0;
            restraintSW = 1;
            trajectorySW = 1;
            moveFlag = 0;
            stopFlag = 1;
            runFlag = 0;
            FaceTarget();
            effSkillStart( this, skillID, ( skillStatus & 8 ) ? 1 : 0, 0 );
            SetArmsEffectColor( skillID );
            StartArmsEffect( skillID );
            if ( !ai->manualSW && condition.charm == 0 && condition.confusion == 0 )
            {
                checkType = ccSkillCheckType( skillID );
                if ( checkType == 0 || checkType == 1 )
                {
                    ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, skillID ), targetChar );
                }
            }
            break;
            }
            }
        }
    }
    else if ( skillStatus & 2 )
    {
        switch ( skillID )
        {
        case 1:
        if ( condition.sleep == 0 && condition.paralysis == 0 )
        {
            if ( attack == 1 || attack == 2 )
            {
                if ( actNum == 15 && anmFlag != 0 )
                {
                    if ( !targetChar || ccCheckTarget( targetChar ) == 0 || targetChar->condition.dead != 0 )
                    {
                        ccSkillRequest( this, 0, 0 );
                        attack = 0;
                    }
                    else if ( !ai->InArmsRange( DistanceToTarget( targetChar ) ) )
                    {
                        ccSkillRequest( this, 0, 0 );
                        attack = 0;
                    }
                    else
                    {
                        SetActNum( 16 );
                        SetActNumOld( -1 );
                        atkAnmCnt = 0;
                        anmFlag = 0;
                        restraintSW = 1;
                        trajectorySW = 1;
                        attack = 3;
                        FaceTarget();
                        if ( moveFlag )
                        {
                            moveFlag = 0;
                        }
                        ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, 1 ), targetChar );
                    }
                }
                else if ( actNum < 7 )
                {
                    attack = 3;
                }
            }
            else if ( attack == 3 )
            {
                if ( actNum < 5 && atkAnmCnt >= consecutiveCnt )
                {
                    attack = 4;
                }
            }
            else if ( attack == 4 )
            {
                if ( actNum < 7 )
                {
                    if ( !targetChar || ccCheckTarget( targetChar ) == 0 || targetChar->condition.dead != 0 )
                    {
                        ccSkillRequest( this, 0, 0 );
                        attack = 0;
                    }
                    else if ( !ai->InArmsRange( DistanceToTarget( targetChar ) ) )
                    {
                        ccSkillRequest( this, 0, 0 );
                        attack = 0;
                    }
                    else
                    {
                        SetActNum( 15 );
                        atkAnmCnt = 0;
                        anmFlag = 0;
                        restraintSW = 1;
                        trajectorySW = 1;
                        attack = 2;
                        FaceTarget();
                        if ( moveFlag )
                        {
                            moveFlag = 0;
                        }
                        ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, 1 ), targetChar );
                    }
                }
            }
        }
        break;
        }
    }
    else if ( skillStatus == 0 )
    {
        switch ( skillID )
        {
        case 1:
            skillID = 0;
            restraintSW = 0;
            attack = 0;
            trajectorySW = 0;
            break;
        default:
            attack = 0;
            break;
        }
    }
    if ( ( skillStatus & 2 ) && skillID == 1 )
    {
        atkAnmCnt++;
    }
    if ( !ai->manualSW && condition.hold == 0 && condition.sleep == 0 && condition.paralysis == 0 && condition.dead == 0 && actNum < 4 && game->inBattle != 1 )
    {
        if ( ++reactCnt > 450 )
        {
            reactCnt = rand() % 60;
            switch ( actNum )
            {
            case 0:
                SetActNum( 1 );
                IdleChat();
                break;
            case 2:
                SetActNum( 3 );
                IdleChat();
                break;
            }
        }
    }
    else
    {
        reactCnt = 0;
    }
    if ( anmFlag )
    {
        switch ( actNum )
        {
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            SettleMotion();
            armsEffectSW = 0;
            EndSkillMotion();
            break;
        case 15:
        case 16:
            SettleMotion();
            EndSkillMotion();
            break;
        case 1:
            SetActNum( 2 );
            break;
        case 3:
            SetActNum( 4 );
            break;
        case 12:
            SetActNum( 14 );
            restraintSW = 1;
            moveFlag = 0;
            trajectorySW = 0;
            actCnt = 0;
            break;
        case 13:
            SetActNum( 2 );
            SetActNumOld( 2 );
            restraintSW = 0;
            actCnt = 0;
            if ( !ai->manualSW )
            {
                ccEntryCmnd( this );
            }
            if ( condition.dead == 0 )
            {
                bodyHit.HitEnable();
            }
            break;
        case 0:
        case 2:
        case 5:
        case 9:
        case 10:
        case 11:
            break;
        default:
            SetActNum( 0 );
            pauseSW = 0;
            break;
        }
    }
    if ( condition.dead == 3 || condition.dead == 4 )
    {
        switch ( actNum )
        {
        case 10:
        {
            int FO_TIME = 50;
            float t;

            if ( cnt < FO_TIME )
            {
                t = (float)( FO_TIME - cnt ) / (float)FO_TIME;
                cnt++;
            }
            else if ( cnt >= FO_TIME )
            {
                anmFlag = 0;
                SetActNum( 2 );
                SetActNumOld( -1 );
                restraintSW = 1;
                moveFlag = 0;
                trajectorySW = 0;
                t = 0.0f;
                condition.dead = 4;
                cnt = 0;
                if ( checkPartyAnnihilation() )
                {
                    dispSW = 0;
                }
            }
            cloak = t;
        }
            break;
        case 0:
        case 2:
        case 5:
        case 6:
            if ( condition.dead == 4 && ghostFlag == 0 )
            {
                int FI_TIME = 30;
                float t;

                if ( cnt < FI_TIME )
                {
                    t = 0.5f * ( (float)cnt / (float)FI_TIME );
                    cnt++;
                }
                else if ( cnt >= FI_TIME )
                {
                    t = 0.5f;
                    restraintSW = 0;
                    cnt = 0;
                    ghostFlag = 1;
                    ClearArmsEffect();
                }
                cloak = t;
            }
            else
            {
                cloak = 0.5f;
            }
            break;
        }
    }
    if ( condition.dead == 5 )
    {
        int FI_WAIT = 18;
        int FI_TIME = 60;
        float t;

        if ( cnt < FI_WAIT )
        {
            t = 0.0f;
            cnt++;
        }
        else if ( cnt < FI_WAIT + FI_TIME )
        {
            t = (float)cnt / (float)( FI_WAIT + FI_TIME );
            cnt++;
        }
        else if ( cnt >= FI_WAIT + FI_TIME )
        {
            t = 1.0f;
            restraintSW = 0;
            cnt = 0;
            ghostFlag = 0;
            condition.dead = 0;
            ClearArmsEffect();
        }
        cloak = t;
    }
    st = stopFlag;
    if ( st == 1 && moveFlag == 1 )
    {
        stopFlag = 0;
        if ( actNum < 5 )
        {
            SetActNum( 6 );
        }
    }
    else if ( st == 0 && !moveFlag )
    {
        stopFlag = 1;
        if ( actNum == 5 || actNum == 6 )
        {
            if ( !game->area || ( ai && ai->manualSW ) || condition.dead == 4 )
            {
                SetActNum( 2 );
            }
            else
            {
                SetActNum( 0 );
            }
        }
    }
    if ( !stopFlag && moveFlag == 1 )
    {
        mt = runFlag;

        if ( mt == 1 && actNum == 6 )
        {
            SetActNum( 5 );
        }
        else if ( mt == 0 && actNum == 5 )
        {
            SetActNum( 6 );
        }
    }
    if ( moveFlag )
    {
        walkRunCnt++;
    }
    else
    {
        walkRunCnt = 0;
    }
    if ( ai && ai->manualSW && actNum == 0 )
    {
        SetActNum( 1 );
    }
    if ( actNumOld != actNum )
    {
        anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( motionTbl[actNum], 0 ), 0 );
    }
    if ( actNum == 5 )
    {
        anm->frameSpd = (unsigned short)( 256.0f * ( 1.375f * speedRate * condition.speedValue ) );
    }
    else if ( actNum == 6 )
    {
        anm->frameSpd = (unsigned short)( 256.0f * ( speedRate * condition.speedValue ) );
    }
    else
    {
        anm->frameSpd = 256;
    }
    anmFlag = anm->AnimateForward();
    switch ( actNum )
    {
    case 12:
    {
        int waitTime = 1;
        int startTime = 22;
        int endTime = 41;
        int exitTime = 141;
        float t = 0.0f;
        if ( actCnt == waitTime )
        {
            effTransfer( this );
            bodyHit.HitDisable();
        }
        else if ( actCnt >= exitTime )
        {
            anmFlag = 1;
        }
        else if ( actCnt >= startTime )
        {
            t = (float)( endTime - actCnt ) / 20.0f;
            if ( t < 0.0f )
            {
                t = 0.0f;
            }
        }
        if ( actCnt < startTime )
        {
            if ( ghostFlag )
            {
                cloak = 0.5f;
            }
            else
            {
                cloak = 1.0f;
            }
        }
        else
        {
            if ( ghostFlag )
            {
                t *= 0.5f;
            }
            cloak = t;
        }
    }
        break;
    case 13:
    {
        int waitTime;
        int startTime;
        int endTime;
        float t = 0.0f;
        if ( worldman->warpFlag )
        {
            waitTime = 0;
            startTime = 20;
            endTime = 40;
        }
        else
        {
            waitTime = 30;
            startTime = 50;
            endTime = 70;
        }
        if ( actCnt == waitTime )
        {
            if ( worldman->warpFlag )
            {
                effWarpTransfer( this );
            }
            else
            {
                effTransfer( this );
            }
        }
        else if ( actCnt > endTime )
        {
            anmFlag = 1;
            t = ghostFlag ? 0.5f : 1.0f;
        }
        else if ( actCnt > startTime )
        {
            t = (float)( actCnt - startTime ) / (float)( endTime - startTime );
            if ( t > 1.0f )
            {
                t = 1.0f;
            }
            if ( ghostFlag )
            {
                t *= 0.5f;
            }
        }
        if ( actCnt < startTime )
        {
            cloak = 0.0f;
        }
        else
        {
            cloak = t;
        }
    }
        break;
    }
    SetActNumOld( actNum );
    if ( transferLag > 0 )
    {
        transferLag--;
    }
    else
    {
        actCnt++;
    }
    if ( atkDellay > 0 )
    {
        atkDellay--;
    }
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


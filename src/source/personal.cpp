// personal.cpp -- TODO: one-line purpose

#include "source/personal.h"
#include "system/thread.h"
#include "source/spc.h"
#include "source/fellow.h"
#include "source/useitem.h"
#include "source/evmng.h"
#include "source/sdmng.h"
#include "source/entctrl.h"
#include "system/system.h"
#include "system/font.h"
#include "source/calc.h"
#include "source/enemy.h"
#include "source/boss.h"
#include "source/menu.h"
#include "source/camera.h"
#include "system/libhit.h"
#include "source/skill.h"
#include "source/gamectrl.h"
#include "source/party.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/roottown.h"
#include "system/libccs2.h"
#include "source/evmng.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "source/player.h"

// scratchpad work areas
struct S
{
    float dist;
    float distm;
    sceVu0FVECTOR posP0;
    sceVu0FVECTOR posP1;
    sceVu0FVECTOR posW0;
    sceVu0FVECTOR posW1;
    sceVu0FVECTOR posWS;
};
struct SP
{
    int nDmg;
    int limSP;
    int tHP;
    int mobT;
    int mobM;
    int sw;
    int cDmg;
    int cSP;
    int cArea;
    int mSP;
    int cItem;
    int sDmg[4];
    int sSP[4];
    int sArea[4];
    int sSkill[4];
    int sItem[4];
    int agDmg;
    int agSP;
    int agSkill;
    int agItem;
};

/*
================
SelectTalkRank
================
*/
// invented name: which of a message's three columns to say (60%, 30%, 10%);
// retail records no local for the draw or the choice
static inline int SelectTalkRank()
{
    int m = ( rand() >> 3 ) % 100;

    if ( m < 60 )
    {
        return 0;
    }
    if ( m < 90 )
    {
        return 1;
    }
    return 2;
}

/*
================
CountEnemySkill
================
*/
// invented name: how many of the enemy's skills are of a type
static inline int CountEnemySkill( ccEnemy *ep, int type )
{
    int c = 0;
    int i;

    for ( i = 0; i < ep->skillNum; i++ )
    {
        if ( ep->skillList[i].skiParam->type & type )
        {
            c++;
        }
    }
    return c;
}

/*
================
ccAI::ccAI
================
*/
#ifdef NON_MATCHING // 0057c5f0 __ct__4ccAIFi
ccAI::ccAI( int spcID )
{
    manualSW = 0;
    followSW = 0;
    targetFlag = 0;
    talkFlag = 0;
    runFlag = 0;
    battleFlag = 0;
    remoteFlag = 0;
    goBackFlag = 0;
    inviteFlag = 0;
    firstTime = 0;
    selfFlag = 0;
    chatCmdFlag = 0;
    strategy = strategyCMD = partyStrategy;
    skillMask = 0;
    chatRequest = 0;
    mode = 0;
    modeOld = 0;
    count = rand() >> 3;
    bodyPtr = 0;
    targetPtr = 0;
    targetPtrCCmd = 0;
    chatText[0] = 0;
    remoteCmd = 0;
    chatCmd = -1;
    chatCmdNew = -1;
    chatCmdSkill = 0;
    arrivalChatCnt = -1;
    chatRequest = 0;
    chatCmdTime = 0;
    atkDellay = 0;
    actType = 95;
    actTime = 0;
    actStep = 0;
    actCnt = 0;
    atkMsgCnt = ( rand() >> 3 ) & 7;
    dmgMsgCnt = ~atkMsgCnt & 7;
    actDummy = 0;
    actSkill = 1;
    lastMarker = 0;
    noMoveCnt = 0;
    gDeg = 0;
    gRotSp = 64;
    attackCycle = 0;
    atkTargetCnt = 0;
    detourCnt = 0;
    Imprint( spcID );
    navi.finishFlag = 1;
    sysMsg.id = -1;
    switch ( game->area )
    {
    case 2:
        if ( worldman->GetFieldType() != 4 || game->dungeon != 0 )
        {
            break;
        }
    case 1:
        if ( game->areaPrev == 0 )
        {
            if ( ccCheckGtHack() )
            {
                arrivalChatCnt = -1;
            }
            else
            {
                arrivalChatCnt = 150;
            }
        }
        break;
    case 0:
        arrivalChatCnt = 150;
        break;
    default:
        arrivalChatCnt = -1;
        break;
    }
}
#endif

/*
================
ccAI::Imprint
================
*/
#ifdef NON_MATCHING // 0057c9d0 Imprint__4ccAIFi
void ccAI::Imprint( int spcID )
{
    param = &spcAIParam[spcID];
}
#endif

/*
================
ccAI::Brains
================
*/
#ifdef NON_MATCHING // 0057ca00 Brains__4ccAIFv
int ccAI::Brains()
{
    int result;
    ccSpcChar *bp;
    float dirc[4];

    if ( !mode )
    {
        return -1;
    }
    bp = (ccSpcChar *)bodyPtr;
    if ( !bp )
    {
        return -1;
    }
    if ( (unsigned short)bp->base->type != 1 )
    {
        distPl = DistanceToTarget( getPartyMenberChar( 0 ) );
        if ( targetPtr )
        {
            dircTg = DirectionOfTarget( targetPtr );
        }
    }
    if ( talkFlag )
    {
        sceVu0CopyVector( dirc, bp->dirc );
        ccSetDirc( &dirc[2], DEG2RAD( gDeg ), 64 );
        sceVu0CopyVector( bp->dirc, dirc );
        return 0;
    }
    if ( sysMsg.id == -1 )
    {
        SysMsgEntry();
    }
    else
    {
        ReadSysMsg();
    }
    levelCheck();
    if ( bp->partyFlag == 1 )
    {
        ChatCommand();
    }
    else
    {
        skillMask = 3;
    }
    if ( bp->condition.dead == 0 )
    {
        if ( mode == 6 )
        {
            ChangeMode( 1, 0 );
        }
    }
    else if ( ( bp->condition.dead == 4 || bp->condition.dead == 5 ) && ( (ccFellow *)bp )->GetGhostFlag() != 0 )
    {
        if ( mode != 6 )
        {
            ChangeMode( 6, 0 );
        }
    }
    else
    {
        goto done;
    }
    if ( manualSW )
    {
        result = ManualControl();
    }
    else
    {
        switch ( game->area )
        {
        case 0:
            if ( game->field == 13 )
            {
                result = ActInField();
            }
            else
            {
                result = ActInTown();
            }
            break;
        case 1:
            result = ActInField();
            break;
        case 2:
            result = ActInDungeon();
            break;
        }
    }
done:
    ChatMessageSender();
    count++;
    if ( detourCnt > 0 )
    {
        detourCnt--;
    }
    return result;
}
#endif

/*
================
ccAI::ActInField
================
*/
#ifdef NON_MATCHING // 0057cd00 ActInField__4ccAIFv OPEN: 201 of 1262 words, register/schedule: this and cp swap s1/s2; walkRunCnt loads before the party member's id
int ccAI::ActInField()
{
    float dt;
    int n;
    float mp[4];
    ccCondition *cp;
    ccSpcChar *bp;
    ccChar *tt;

    bp = (ccSpcChar *)GetBody();
    cp = &bp->condition;
    sceVu0CopyVector( mp, bp->pos );
    ChatCommandExecute();
    if ( cp->sleep || cp->hold || cp->paralysis )
    {
        return 0;
    }
    if ( ChatCommandHealPlz() )
    {
        return 0;
    }
    if ( ChatCommandDeBuffPlz() )
    {
        return 0;
    }
    if ( ChatCommandBuffPlz() )
    {
        return 0;
    }
    switch ( mode )
    {
    case 1:
        n = Reconnoiter();
        if ( !n || ( !cp->charm && !cp->confusion && bp->partyFlag && ( bp->partyFlag != 1 || strategy == 3 ) ) )
        {
            atkTargetCnt = 0;
            if ( bp->partyFlag == 1 )
            {
                if ( cp->charm || cp->confusion )
                {
                    if ( followSW == 1 )
                    {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                }
                else
                {
                    switch ( strategy )
                    {
                    case 3:
                            if ( !game->inBattle )
                            {
                                if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                                {
                                    followSW = 1;
                                }
                                if ( followSW )
                                {
                                    FollowPlayer();
                                }
                                if ( goBackFlag != -1 && !CountTargetInArea( 224, 3000.0f ) && plw.pw->moveFlag && bp->moveFlag &&
                                     bp->walkRunCnt == checkPartyMenberNum( bp->base->id ) * 45 + 80 )
                                {
                                    ccAISysMsgDeleteDelay( 0x10014, sysMsg.GetID(), sysMsg.GetID() );
                                    ccAISysMsgSendP( 0x10014, -1, sysMsg.GetID(), sysMsg.GetID(), 0, ( rand() >> 3 ) % 4 * 11, -1, bodyPtr );
                                }
                            }
                            else
                            {
                                if ( goBackFlag != 1 && !CheckBossEntry( 0 ) && game->area == 1 && !( distPl <= 3500.0f ) )
                                {
                                    followSW = 1;
                                    goBackFlag = 1;
                                    ccAISysMsgDeleteDelay( 0x10013, sysMsg.GetID(), sysMsg.GetID() );
                                    ccAISysMsgSendP( 0x10013, -1, sysMsg.GetID(), sysMsg.GetID(), 0, 40, -1, bodyPtr );
                                }
                                if ( followSW && !goBackFlag )
                                {
                                    if ( distPl < 280.0f )
                                    {
                                        followSW = 0;
                                    }
                                    if ( DistanceToTarget( targetPtr ) < param->cautionRange )
                                    {
                                        followSW = 0;
                                    }
                                    if ( bp->stopFlag )
                                    {
                                        followSW = 0;
                                    }
                                    if ( !followSW )
                                    {
                                        bp->moveFlag = 0;
                                        bp->runFlag = 0;
                                    }
                                }
                                if ( followSW || goBackFlag )
                                {
                                    FollowPlayer();
                                }
                            }
                        break;
                    default:
                            if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                            {
                                followSW = 1;
                            }
                            if ( followSW || goBackFlag )
                            {
                                FollowPlayer();
                            }
                            if ( !game->inBattle )
                            {
                                if ( goBackFlag != -1 && !CountTargetInArea( 224, 3000.0f ) && plw.pw->moveFlag && bp->moveFlag &&
                                     bp->walkRunCnt == checkPartyMenberNum( bp->base->id ) * 45 + 80 )
                                {
                                    ccAISysMsgDeleteDelay( 0x10014, sysMsg.GetID(), sysMsg.GetID() );
                                    ccAISysMsgSendP( 0x10014, -1, sysMsg.GetID(), sysMsg.GetID(), 0, ( rand() >> 3 ) % 4 * 11, -1, bodyPtr );
                                }
                            }
                        break;
                    }
                }
            }
            else
            {
                if ( bp->moveFlag )
                {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
            }
        }
        break;
    case 2:
        if ( !Reconnoiter() )
        {
            atkTargetCnt = 0;
            if ( bp->partyFlag == 1 )
            {
                if ( cp->charm || cp->confusion )
                {
                    if ( followSW == 1 )
                    {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                }
                else
                {
                    switch ( strategy )
                    {
                    case 3:
                        if ( bp->skillID == 1 )
                        {
                            StopNormalAttack();
                        }
                        if ( !game->inBattle )
                        {
                            if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                            {
                                followSW = 1;
                            }
                            if ( followSW )
                            {
                                FollowPlayer();
                            }
                        }
                        else
                        {
                            if ( goBackFlag != 1 && !CheckBossEntry( 0 ) && game->area == 1 && !( distPl <= 3500.0f ) )
                            {
                                followSW = 1;
                                goBackFlag = 1;
                                ccAISysMsgDeleteDelay( 0x10013, sysMsg.GetID(), sysMsg.GetID() );
                                ccAISysMsgSendP( 0x10013, -1, sysMsg.GetID(), sysMsg.GetID(), 0, 40, -1, bodyPtr );
                            }
                            if ( followSW && !goBackFlag )
                            {
                                if ( distPl < 280.0f )
                                {
                                    followSW = 0;
                                }
                                if ( DistanceToTarget( targetPtr ) < param->cautionRange )
                                {
                                    followSW = 0;
                                }
                                if ( bp->stopFlag )
                                {
                                    followSW = 0;
                                }
                                if ( !followSW )
                                {
                                    bp->moveFlag = 0;
                                    bp->runFlag = 0;
                                }
                            }
                        }
                        break;
                    default:
                        if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                        {
                            followSW = 1;
                        }
                        break;
                    }
                    if ( followSW || goBackFlag )
                    {
                        FollowPlayer();
                    }
                    else
                    {
                        FollowTargetDirc( targetPtr );
                        ( (ccSpcChar *)bodyPtr )->moveFlag = 0;
                        ( (ccSpcChar *)bodyPtr )->runFlag = 0;
                    }
                }
            }
            else
            {
                FollowTargetDirc( targetPtr );
            }
        }
        break;
    case 3:
        if ( !cp->charm && !cp->confusion )
        {
            if ( bp->partyFlag == 1 )
            {
                if ( strategy == 3 )
                {
                    ChangeMode( 2, 0 );
                    return 0;
                }
                if ( strategy == 2 )
                {
                    if ( ( (ccSpcChar *)getPartyMenberChar( 0 ) )->CheckAction( 4 ) &&
                         !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                    {
                        ChangeMode( 1, 0 );
                        return 0;
                    }
                }
                else if ( strategy == 1 )
                {
                    tt = getPartyMenberChar( 0 )->targetChar;
                    if ( ccCheckTarget( tt ) && ( tt->base->type & 0xe0 ) && tt->condition.dead < 2 &&
                         targetPtr != tt && bp->CheckAction( 0 ) )
                    {
                        bp->targetChar = 0;
                        targetPtr = 0;
                        targetFlag = 0;
                    }
                }
            }
            if ( goBackFlag )
            {
                ChangeMode( 1, 0 );
                return 0;
            }
        }
        if ( targetFlag )
        {
            if ( !atkTargetCnt )
            {
                Reconnoiter();
            }
            if ( CheckTarget( targetPtr ) && targetPtr->condition.dead < 2 )
            {
                if ( ( targetPtr->base->type & 0xc0 ) || strategy == 1 || strategy == 4 || chatCmd == 11 ||
                     chatCmd == 5 || DistanceToTarget( targetPtr ) <= param->cautionRange )
                {
                    AttackTarget( targetPtr );
                }
                else
                {
                    goto drop;
                }
            }
            else if ( bp->CheckAction( 0 ) )
            {
            drop:
                atkTargetCnt = 0;
                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;
                if ( bp->moveFlag )
                {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
                if ( strategy == 4 )
                {
                    ChangeStrategyCMD( strategyCMD );
                }
            }
        }
        else if ( bp->skillID < 2 )
        {
            atkTargetCnt = 0;
            if ( Reconnoiter() )
            {
                break;
            }
        }
        attackCycle++;
        break;
    case 4:
        if ( goBackFlag )
        {
            ChangeMode( 1, 0 );
            return 0;
        }
        if ( ccSkillRangeCheck( chatCmdSkill, 50.0f + DistanceToTarget( targetPtr ) ) )
        {
            n = UseSkill( chatCmdSkill, targetPtr );
            if ( n == 1 )
            {
                if ( firstTime )
                {
                    firstTime = 0;
                }
                if ( targetPtr->base->type & 0xe0 )
                {
                    ChangeMode( 3, 0 );
                    ccAISysMsgSendP( 0x10008, -1, sysMsg.GetID(), sysMsg.GetID(), 0, 0,
                                     ccSkillDamageValue( bp, targetPtr, chatCmdSkill ), targetPtr );
                }
                else
                {
                    ChangeMode( 3, 0 );
                }
            }
            else if ( !n )
            {
                navi.finishFlag = 1;
                if ( bp->CheckAction( 0 ) )
                {
                    targetFlag = 0;
                    targetPtr = 0;
                    bp->targetChar = 0;
                }
                chatCmd = -1;
                chatCmdFlag = 0;
                ChangeMode( 3, 0 );
            }
        }
        else
        {
            FollowTarget( targetPtr );
        }
        break;
    case 5:
        if ( !cp->charm && !cp->confusion )
        {
            dt = DistanceToTarget( getPartyMenberChar( 0 ) );
            if ( !followSW && dt < 150.0f )
            {
                followSW = 1;
            }
            if ( followSW )
            {
                LeavePlayer();
                if ( !( (ccSpcChar *)bodyPtr )->moveFlag )
                {
                    followSW = 0;
                }
            }
            else if ( !( dt <= 260.0f ) )
            {
                if ( bp->CheckAction( 0 ) )
                {
                    bp->targetChar = 0;
                }
                targetPtr = 0;
                targetFlag = 0;
                ChangeMode( 1, 0 );
            }
            else
            {
                Reconnoiter();
            }
        }
        break;
    case 6:
        if ( ( (ccFellow *)bp )->GetGhostFlag() != 0 && bp->partyFlag == 1 )
        {
            if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
            {
                followSW = 1;
            }
            if ( followSW )
            {
                FollowPlayer();
            }
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccAI::ActInDungeon
================
*/
#ifdef NON_MATCHING // 0057e0c0 ActInDungeon__4ccAIFv OPEN: 266 of 1382 words, register/schedule: this, bp and cp rotate through s0-s2; walkRunCnt loads before the party member's id
int ccAI::ActInDungeon()
{
    float dt;
    int n;
    float mp[4];
    ccCondition *cp;
    ccSpcChar *bp;
    ccChar *tt;

    bp = (ccSpcChar *)GetBody();
    cp = &bp->condition;
    sceVu0CopyVector( mp, bp->pos );
    ChatCommandExecute();
    if ( cp->sleep || cp->hold || cp->paralysis )
    {
        return 0;
    }
    if ( ChatCommandHealPlz() )
    {
        return 0;
    }
    if ( ChatCommandDeBuffPlz() )
    {
        return 0;
    }
    if ( ChatCommandBuffPlz() )
    {
        return 0;
    }
    switch ( mode )
    {
    case 1:
        n = Reconnoiter();
        if ( !n || ( !cp->charm && !cp->confusion && bp->partyFlag && ( bp->partyFlag != 1 || strategy == 3 ) ) )
        {
            atkTargetCnt = 0;
            if ( bp->partyFlag == 1 )
            {
                if ( cp->charm || cp->confusion )
                {
                    if ( followSW == 1 )
                    {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                }
                else
                {
                    switch ( strategy )
                    {
                    case 3:
                        if ( !game->inBattle )
                        {
                            if ( !followSW && !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                            {
                                if ( CheckEyeLineToTarget( getPartyMenberChar( 0 ) ) )
                                {
                                    float s[4];
                                    float g[4];

                                    sceVu0CopyVector( s, bp->pos );
                                    sceVu0CopyVector( g, getPartyMenberChar( 0 )->pos );
                                    if ( navi.PathFindingInDungeon( s, g ) )
                                    {
                                        followSW = 1;
                                    }
                                }
                                else
                                {
                                    followSW = 1;
                                }
                            }
                            if ( navi.finishFlag )
                            {
                                FollowPlayer();
                            }
                            else
                            {
                                FollowBeacon();
                                if ( DistanceToTarget( getPartyMenberChar( 0 ) ) <= 150.0f )
                                {
                                    navi.finishFlag = 1;
                                }
                                else if ( !( count % 90 ) )
                                {
                                    float a[4];

                                    sceVu0CopyVector( a, getPartyMenberChar( 0 )->pos );
                                    if ( CheckGoalBeaconPos( a ) )
                                    {
                                        navi.finishFlag = 1;
                                    }
                                }
                            }
                            if ( goBackFlag != -1 && !CountTargetInArea( 224, 3000.0f ) && plw.pw->moveFlag && bp->moveFlag &&
                                 bp->walkRunCnt == checkPartyMenberNum( bp->base->id ) * 45 + 80 )
                            {
                                ccAISysMsgDeleteDelay( 0x10014, sysMsg.GetID(), sysMsg.GetID() );
                                ccAISysMsgSendP( 0x10014, -1, sysMsg.GetID(), sysMsg.GetID(), 0, ( rand() >> 3 ) % 4 * 11, -1, bp );
                            }
                        }
                        else
                        {
                            if ( followSW )
                            {
                                if ( distPl < 280.0f )
                                {
                                    followSW = 0;
                                }
                                if ( DistanceToTarget( targetPtr ) < param->cautionRange )
                                {
                                    followSW = 0;
                                }
                                if ( bp->stopFlag )
                                {
                                    followSW = 0;
                                }
                                if ( !followSW )
                                {
                                    bp->moveFlag = 0;
                                    bp->runFlag = 0;
                                }
                            }
                            if ( followSW )
                            {
                                if ( navi.finishFlag )
                                {
                                    FollowPlayer();
                                }
                                else
                                {
                                    FollowBeacon();
                                    if ( DistanceToTarget( getPartyMenberChar( 0 ) ) <= 150.0f )
                                    {
                                        navi.finishFlag = 1;
                                    }
                                    else if ( !( count % 90 ) )
                                    {
                                        float a[4];

                                        sceVu0CopyVector( a, getPartyMenberChar( 0 )->pos );
                                        if ( CheckGoalBeaconPos( a ) )
                                        {
                                            navi.finishFlag = 1;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    default:
                        if ( !followSW && !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                        {
                            if ( CheckEyeLineToTarget( getPartyMenberChar( 0 ) ) )
                            {
                                float s[4];
                                float g[4];

                                sceVu0CopyVector( s, bp->pos );
                                sceVu0CopyVector( g, getPartyMenberChar( 0 )->pos );
                                if ( navi.PathFindingInDungeon( s, g ) )
                                {
                                    followSW = 1;
                                }
                            }
                            else
                            {
                                followSW = 1;
                            }
                        }
                        if ( followSW || goBackFlag )
                        {
                            if ( navi.finishFlag )
                            {
                                FollowPlayer();
                            }
                            else
                            {
                                FollowBeacon();
                                if ( DistanceToTarget( getPartyMenberChar( 0 ) ) <= 150.0f )
                                {
                                    navi.finishFlag = 1;
                                }
                                else if ( !( count % 90 ) )
                                {
                                    float a[4];

                                    sceVu0CopyVector( a, getPartyMenberChar( 0 )->pos );
                                    if ( CheckGoalBeaconPos( a ) )
                                    {
                                        navi.finishFlag = 1;
                                    }
                                }
                            }
                        }
                        if ( !game->inBattle )
                        {
                            if ( goBackFlag != -1 && !CountTargetInArea( 224, 3000.0f ) && plw.pw->moveFlag && bp->moveFlag &&
                                 bp->walkRunCnt == checkPartyMenberNum( bp->base->id ) * 45 + 80 )
                            {
                                ccAISysMsgDeleteDelay( 0x10014, sysMsg.GetID(), sysMsg.GetID() );
                                ccAISysMsgSendP( 0x10014, -1, sysMsg.GetID(), sysMsg.GetID(), 0, ( rand() >> 3 ) % 4 * 11, -1, bp );
                            }
                        }
                        break;
                    }
                }
            }
            else
            {
                if ( bp->moveFlag )
                {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
            }
        }
        break;
    case 2:
        if ( !Reconnoiter() )
        {
            atkTargetCnt = 0;
            if ( bp->partyFlag == 1 )
            {
                if ( cp->charm || cp->confusion )
                {
                    if ( followSW == 1 )
                    {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                }
                else
                {
                    switch ( strategy )
                    {
                    case 3:
                        if ( bp->skillID == 1 )
                        {
                            StopNormalAttack();
                        }
                        if ( !game->inBattle )
                        {
                            if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                            {
                                followSW = 1;
                            }
                            if ( followSW )
                            {
                                FollowPlayer();
                            }
                        }
                        else
                        {
                            if ( followSW && !goBackFlag )
                            {
                                if ( distPl < 280.0f )
                                {
                                    followSW = 0;
                                }
                                if ( DistanceToTarget( targetPtr ) < param->cautionRange )
                                {
                                    followSW = 0;
                                }
                                if ( bp->stopFlag )
                                {
                                    followSW = 0;
                                }
                                if ( !followSW )
                                {
                                    bp->moveFlag = 0;
                                    bp->runFlag = 0;
                                }
                            }
                        }
                        break;
                    default:
                        if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                        {
                            followSW = 1;
                        }
                        break;
                    }
                    if ( followSW || goBackFlag )
                    {
                        FollowPlayer();
                    }
                    else
                    {
                        FollowTargetDirc( targetPtr );
                        ( (ccSpcChar *)bodyPtr )->moveFlag = 0;
                        ( (ccSpcChar *)bodyPtr )->runFlag = 0;
                    }
                }
            }
            else
            {
                FollowTargetDirc( targetPtr );
            }
        }
        break;
    case 3:
        if ( !cp->charm && !cp->confusion )
        {
            if ( bp->partyFlag == 1 )
            {
                if ( strategy == 3 )
                {
                    ChangeMode( 2, 0 );
                    return 0;
                }
                if ( strategy == 2 )
                {
                    if ( ( (ccSpcChar *)getPartyMenberChar( 0 ) )->CheckAction( 4 ) &&
                         !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
                    {
                        ChangeMode( 1, 0 );
                        return 0;
                    }
                }
                else if ( strategy == 1 )
                {
                    tt = getPartyMenberChar( 0 )->targetChar;
                    if ( ccCheckTarget( tt ) && ( tt->base->type & 0xe0 ) && tt->condition.dead < 2 &&
                         targetPtr != tt && bp->CheckAction( 0 ) )
                    {
                        bp->targetChar = 0;
                        targetPtr = 0;
                        targetFlag = 0;
                    }
                }
            }
            if ( goBackFlag )
            {
                ChangeMode( 1, 0 );
                return 0;
            }
        }
        if ( targetFlag )
        {
            if ( ccCheckTarget( targetPtr ) && targetPtr->condition.dead < 2 )
            {
                AttackTarget( targetPtr );
            }
            else if ( bp->CheckAction( 0 ) )
            {
                atkTargetCnt = 0;
                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;
                if ( strategy == 4 )
                {
                    ChangeStrategyCMD( strategyCMD );
                }
            }
        }
        else if ( bp->skillID < 2 )
        {
            if ( Reconnoiter() )
            {
                break;
            }
        }
        attackCycle++;
        break;
    case 4:
        if ( goBackFlag )
        {
            ChangeMode( 1, 0 );
            return 0;
        }
        if ( !chatCmdSkill || ccCheckTarget( targetPtr ) == 0 )
        {
            ChangeMode( 3, 0 );
            return 0;
        }
        if ( ccSkillRangeCheck( chatCmdSkill, 50.0f + DistanceToTarget( targetPtr ) ) )
        {
            n = UseSkill( chatCmdSkill, targetPtr );
            if ( n == 1 )
            {
                if ( firstTime )
                {
                    firstTime = 0;
                }
                if ( targetPtr->base->type & 0xe0 )
                {
                    ChangeMode( 3, 0 );
                    ccAISysMsgSendP( 0x10008, -1, sysMsg.GetID(), sysMsg.GetID(), 0, 0,
                                     ccSkillDamageValue( bp, targetPtr, chatCmdSkill ), targetPtr );
                }
                else
                {
                    ChangeMode( 3, 0 );
                }
            }
            else if ( !n )
            {
                navi.finishFlag = 1;
                if ( bp->CheckAction( 0 ) )
                {
                    targetFlag = 0;
                    targetPtr = 0;
                    bp->targetChar = 0;
                }
                chatCmd = -1;
                chatCmdFlag = 0;
                ChangeMode( 3, 0 );
            }
        }
        else
        {
            if ( navi.finishFlag )
            {
                FollowTarget( targetPtr );
            }
            else
            {
                FollowBeacon();
                if ( DistanceToTarget( targetPtr ) <= 150.0f )
                {
                    navi.finishFlag = 1;
                }
                else if ( !( count % 90 ) )
                {
                    float a[4];

                    sceVu0CopyVector( a, targetPtr->pos );
                    if ( CheckGoalBeaconPos( a ) )
                    {
                        navi.finishFlag = 1;
                    }
                }
            }
        }
        break;
    case 5:
        if ( !cp->charm && !cp->confusion )
        {
            dt = DistanceToTarget( getPartyMenberChar( 0 ) );
            if ( !followSW && dt < 150.0f )
            {
                followSW = 1;
            }
            if ( followSW )
            {
                if ( navi.finishFlag )
                {
                    LeavePlayer();
                }
                else
                {
                    FollowBeacon();
                }
                if ( !( (ccSpcChar *)bodyPtr )->moveFlag )
                {
                    followSW = 0;
                }
            }
            else if ( !( dt <= 260.0f ) )
            {
                if ( bp->CheckAction( 0 ) )
                {
                    bp->targetChar = 0;
                }
                targetPtr = 0;
                targetFlag = 0;
                ChangeMode( 1, 0 );
            }
            else
            {
                Reconnoiter();
            }
        }
        break;
    case 6:
        if ( bp->partyFlag == 1 )
        {
            if ( !( DistanceToTarget( getPartyMenberChar( 0 ) ) < 280.0f ) )
            {
                followSW = 1;
            }
            if ( followSW )
            {
                FollowPlayer();
            }
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccAI::ActInTown
================
*/
#ifdef NON_MATCHING // 0057f660 ActInTown__4ccAIFv
int ccAI::ActInTown()
{
    int n;
    ccDummyPosChunk *dp;
    int i;
    float dt;
    float dd = 0.0f; // the debug info records it; nothing reads it
    float mp[4];
    float tp[4];
    ccSpcChar *bp;
    ccSpcChar *leaderPtr;

    bp = (ccSpcChar *)bodyPtr;
    sceVu0CopyVector( mp, bp->pos );
    leaderPtr = (ccSpcChar *)getPartyMenberChar( 0 );
    if ( bp->recallFlag && bp->partyFlag < 0 && bp->actNum != 12 && bp->actNum != 13 && bp->actNum != 14 )
    {
        bp->recallFlag = 0;
        bp->partyFlag = 1;
        actTypeOld = actType;
        actType = 3;
        actCnt = 0;
        navi.finishFlag = 1;
    }
    if ( bp->partyFlag == -1 && bp->actNum != 12 && bp->actNum != 13 && bp->actNum != 14 )
    {
        bp->partyFlag = -2;
        actTime = 0;
        actTypeOld = actType;
        actType = 2;
        actCnt = 0;
        navi.finishFlag = 1;
        chatCmd = -1;
        chatCmdFlag = 0;
        if ( ccSpcRegistryNum() == 5 )
        {
            bp->moveFlag = 0;
            bp->runFlag = 0;
            actTypeOld = actType;
            actType = 1;
            actCnt = 0;
            actTime = ( rand() >> 3 ) % 10 * 4 + 30;
            ChatMessage( byebyeMessages[MessageIndex()], 0, 0, 0 );
        }
    }
    if ( chatCmdFlag > 0 )
    {
        switch ( chatCmd )
        {
        case 9:
            if ( actType != 3 && actType != 94 && actType != 97 )
            {
                navi.finishFlag = 1;
                actType = 3;
                ChangeMode( 1, 0 );
            }
            break;
        case 12:
            if ( actType )
            {
                navi.finishFlag = 1;
                actType = 0;
                ChangeMode( 1, 0 );
            }
            chatCmd = -1;
            chatCmdFlag = 0;
            break;
        }
    }
    switch ( mode )
    {
    case 1:
        switch ( actType )
        {
        case 0:
            bp->moveFlag = 0;
            bp->runFlag = 0;
            actTime = ( rand() >> 3 ) % 10 * 30 + 30;
            actTypeOld = actType;
            actType = 99;
            actCnt = 0;
            break;
        case 1:
            if ( --actTime <= 0 )
            {
                bp->TransferOut();
                actTypeOld = actType;
                actType = 98;
                actCnt = 0;
            }
            break;
        case 2:
            if ( navi.finishFlag )
            {
                TownNavigator( tp, mp, 1 );
            }
            if ( MoveP2P( mp, naviMapPtr[navi.route[navi.landmark]].pos, 1 ) < 50.0f )
            {
                navi.landmark++;
                if ( navi.step <= navi.landmark )
                {
                    navi.finishFlag = 1;
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                    actTypeOld = actType;
                    actType = 1;
                    actCnt = 0;
                    actTime = ( rand() >> 3 ) % 10 * 4 + 30;
                    ChatMessage( byebyeMessages[MessageIndex()], 0, 0, 0 );
                }
            }
            if ( noMoveCnt > 200 )
            {
                noMoveCnt = 0;
                navi.finishFlag = 1;
            }
            break;
        case 3:
            if ( ccCheckTarget( leaderPtr ) == 0 )
            {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if ( ( (ccSpcChar *)bodyPtr )->partyFlag != 1 )
            {
                navi.finishFlag = 1;
                actType = 0;
            }
            else
            {
                if ( DistanceToTarget( leaderPtr ) <= 200.0f )
                {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;
                    sceVu0CopyVector( tp, leaderPtr->pos );
                    SetTargetPosDirc( tp );
                    if ( leaderPtr->stopFlag )
                    {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 94;
                    actCnt = 0;
                    followSW = 1;
                    if ( inviteFlag )
                    {
                        ChatMessageReencounter();
                        inviteFlag = 0;
                    }
                }
                else
                {
                    if ( navi.finishFlag )
                    {
                        sceVu0CopyVector( tp, leaderPtr->pos );
                        TownNavigatorPos( mp, tp );
                    }
                    else
                    {
                        navi.GetDestination( tp );
                        if ( MoveP2P( mp, tp, 1 ) < 150.0f )
                        {
                            if ( !navi.finishFlag )
                            {
                                navi.landmark++;
                            }
                            if ( navi.step <= navi.landmark )
                            {
                                navi.finishFlag = 1;
                                lastMarker = navi.name;
                                sceVu0CopyVector( tp, leaderPtr->pos );
                                if ( GetRoutePoint( navi.step - 1 ) == ccNaviSearchNearLandmark( tp ) )
                                {
                                    if ( !( DistanceToTarget( leaderPtr ) <= 200.0f ) )
                                    {
                                        actTime = 0;
                                        actTypeOld = actType;
                                        actType = 94;
                                        actCnt = 0;
                                        followSW = 1;
                                        if ( inviteFlag )
                                        {
                                            ChatMessageReencounter();
                                            inviteFlag = 0;
                                        }
                                    }
                                }
                                else
                                {
                                    sceVu0CopyVector( tp, leaderPtr->pos );
                                    TownNavigatorPos( mp, tp );
                                }
                            }
                        }
                    }
                    if ( noMoveCnt > 200 )
                    {
                        navi.finishFlag = 1;
                        noMoveCnt = 0;
                    }
                    navi.DispNaviRoute( bp->SpcListNum );
                }
            }
            break;
        case 4:
            ccNaviGetLandmarkPos( tp, actDummy );
            if ( MoveP2P( mp, tp, 1 ) < 50.0f )
            {
                bp->moveFlag = 0;
                bp->runFlag = 0;
                actTime = ( rand() >> 3 ) % 10 * 30 + 30;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
            if ( noMoveCnt > 200 )
            {
                noMoveCnt = 0;
                actDummy = ccNaviSearchNearLandmarkN( mp, 3 );
            }
            break;
        case 5:
            if ( navi.finishFlag )
            {
                noMoveCnt = 0;
                TownNavigator( tp, mp, 2 );
                if ( lastMarker != 2 )
                {
                    ChatMessage( gotoWeaponShopMessages[MessageIndex()], 0, 0, 0 );
                }
            }
            goto walk;
        case 6:
            if ( navi.finishFlag )
            {
                noMoveCnt = 0;
                TownNavigator( tp, mp, 3 );
                if ( lastMarker != 3 )
                {
                    ChatMessage( gotoMagicShopMessages[MessageIndex()], 0, 0, 0 );
                }
            }
            goto walk;
        case 7:
            if ( navi.finishFlag )
            {
                noMoveCnt = 0;
                TownNavigator( tp, mp, 6 );
                if ( lastMarker != 6 )
                {
                    ChatMessage( gotoRecordShopMessages[MessageIndex()], 0, 0, 0 );
                }
            }
            goto walk;
        case 8:
            if ( navi.finishFlag )
            {
                noMoveCnt = 0;
                TownNavigator( tp, mp, 4 );
                if ( lastMarker != 4 )
                {
                    ChatMessage( gotoGoodsShopMessages[MessageIndex()], 0, 0, 0 );
                }
            }
            goto walk;
        case 9:
            if ( navi.finishFlag )
            {
                noMoveCnt = 0;
                TownNavigator( tp, mp, 5 );
                if ( lastMarker != 5 )
                {
                    ChatMessage( gotoFairyShopMessages[MessageIndex()], 0, 0, 0 );
                }
            }
            goto walk;
        case 10:
            if ( navi.finishFlag )
            {
                int n = ( rand() >> 3 ) % ( landMarkNum - 1 ) + 1;

                ccNaviGetLandmarkPos( tp, n );
                navi.RouteSearchByMap( mp, tp );
                ChatMessage( gotoEtcMessages[MessageIndex()], 0, 0, 0 );
                noMoveCnt = 0;
            }
            goto walk;
        case 11:
            if ( --actTime <= 0 )
            {
                actTime = 10;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
            break;
        case 12:
            ccNaviGetLandmarkPos( tp, actDummy );
            if ( MoveP2P( mp, tp, 1 ) < 50.0f )
            {
                bp->moveFlag = 0;
                bp->runFlag = 0;
                actTime = ( rand() >> 3 ) % 10 * 30 + 30;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
            if ( noMoveCnt > 200 )
            {
                noMoveCnt = 0;
                actDummy = ccNaviSearchNearLandmarkN( mp, 3 );
            }
            break;
        case 20:
        walk:
            navi.GetDestination( tp );
            if ( MoveP2P( mp, tp, 1 ) < 2.0f * ( (ccSpcParam *)bodyPtr->personality )->velocity )
            {
                if ( !navi.finishFlag )
                {
                    navi.landmark++;
                }
                if ( navi.step <= navi.landmark )
                {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;
                    i = navi.name;
                    if ( i )
                    {
                        dp = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( naviPointNameTable[i] );
                        SetTargetPosDirc( dp->pos );
                    }
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                    actTime = ( rand() >> 3 ) % 15 * 30 + 100;
                    actTypeOld = actType;
                    actType = 11;
                    actCnt = 0;
                }
            }
            navi.DispNaviRoute( bp->SpcListNum );
            if ( noMoveCnt > 200 )
            {
                navi.finishFlag = 1;
                noMoveCnt = 0;
                actTypeOld = actType;
                actType = 12;
                actCnt = 0;
                actDummy = ccNaviSearchNearLandmark( mp );
            }
            break;
        case 94:
            if ( ccCheckTarget( leaderPtr ) == 0 )
            {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if ( ( (ccSpcChar *)bodyPtr )->partyFlag != 1 )
            {
                navi.finishFlag = 1;
                actType = 0;
            }
            else
            {
                FollowTargetTown( leaderPtr );
                if ( DistanceToTarget( leaderPtr ) < 150.0f )
                {
                    if ( leaderPtr->stopFlag )
                    {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                    followSW = 0;
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 97;
                    actCnt = 0;
                }
                if ( noMoveCnt > 200 && !( DistanceToTarget( leaderPtr ) <= 500.0f ) )
                {
                    followSW = 0;
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
            }
            break;
        case 95:
            bp->moveFlag = 0;
            bp->runFlag = 0;
            actTime = 100;
            actTypeOld = actType;
            actType = 96;
            actCnt = 0;
            break;
        case 96:
            if ( bp->actNum != 13 || --actTime <= 0 )
            {
                if ( distPl < 280.0f )
                {
                    actTypeOld = actType;
                    actCnt = 0;
                    if ( inviteFlag && bp->CheckAction( 1 ) )
                    {
                        ChatMessageReencounter();
                        inviteFlag = 0;
                        actTime = 0;
                        actType = 94;
                        followSW = 1;
                    }
                    else
                    {
                        actTime = 100;
                        actType = 99;
                        followSW = 0;
                    }
                }
                else if ( inviteFlag )
                {
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
                else
                {
                    actTime = 10;
                    actTypeOld = actType;
                    actType = 99;
                    followSW = 0;
                    actCnt = 0;
                }
            }
            break;
        case 97:
            if ( ccCheckTarget( getPartyMenberChar( 0 ) ) == 0 )
            {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if ( ( (ccSpcChar *)bodyPtr )->partyFlag != 1 )
            {
                navi.finishFlag = 1;
                actType = 0;
            }
            else
            {
                FollowPlayer();
                if ( noMoveCnt > 200 && !( distPl <= 500.0f ) )
                {
                    followSW = 0;
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
            }
            break;
        case 98:
            break;
        case 99:
            if ( --actTime <= 0 )
            {
                n = ( rand() >> 3 ) % 6 + 5;
                if ( bodyPtr->base->id == 1 && n == 7 )
                {
                    actTime = 1;
                }
                else if ( actTypeOld == n )
                {
                    actTime = 1;
                }
                else
                {
                    actTime = 0;
                    actTypeOld = actType;
                    actType = n;
                    actCnt = 0;
                }
            }
            break;
        case 100:
            if ( bp->actNum == 2 )
            {
                actTime = 0;
                actTypeOld = actType;
                actType = 0;
                actCnt = 0;
            }
            break;
        case 101:
            if ( actTypeOld == 97 || --actTime <= 0 )
            {
                actTime = 0;
                actType = actTypeOld;
                actCnt = 0;
            }
            break;
        }
        actCnt++;
        sceVu0CopyVector( tp, bodyPtr->pos );
        if ( ( (ccSpcChar *)bodyPtr )->moveFlag && !(int)( tp[0] - posOld[0] ) && !(int)( tp[1] - posOld[1] ) &&
             noMoveCnt < 32767 )
        {
            noMoveCnt++;
        }
        sceVu0CopyVector( posOld, bodyPtr->pos );
        break;
    case 5:
        dt = DistanceToTarget( getPartyMenberChar( 0 ) );
        if ( !followSW && dt < 150.0f )
        {
            followSW = 1;
        }
        if ( followSW )
        {
            LeavePlayer();
            if ( !( dt < 170.0f ) && ( (ccSpcChar *)bodyPtr )->CheckAction( 2 ) )
            {
                sceVu0CopyVector( mp, bodyPtr->dirc );
                mp[2] = DEG2RAD( RAD2DEG( mp[2] ) + 0x8000 );
                sceVu0CopyVector( bodyPtr->dirc, mp );
                ( (ccSpcChar *)bodyPtr )->moveFlag = 0;
                ( (ccSpcChar *)bodyPtr )->runFlag = 0;
                followSW = 0;
            }
        }
        else if ( !( dt <= 260.0f ) )
        {
            if ( bp->CheckAction( 0 ) )
            {
                bp->targetChar = 0;
            }
            targetPtr = 0;
            targetFlag = 0;
            ChangeMode( 1, 0 );
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccAI::ManualControl
================
*/
#ifdef NON_MATCHING // 00580ef0 ManualControl__4ccAIFv
int ccAI::ManualControl()
{
    ccSpcChar *sp;
    float dirc[4];
    float pos[4];
    float tp[4];
    float dd = 0.0f; // the debug info records it; nothing reads it
    int rflag;

    sp = (ccSpcChar *)bodyPtr;
    sceVu0CopyVector( dirc, sp->dirc );
    sceVu0CopyVector( pos, sp->pos );
    switch ( remoteCmd )
    {
    case 0:
        sp->moveFlag = 0;
        sp->runFlag = 0;
        ccSetDirc( &dirc[2], DEG2RAD( gDeg ), gRotSp );
        if ( sp->stopFlag & ( gDeg == RAD2DEG( dirc[2] ) ) )
        {
            remoteFlag = 0;
        }
        else
        {
            remoteFlag = 1;
        }
        sceVu0CopyVector( sp->dirc, dirc );
        break;
    case 1:
    case 2:
        if ( remoteCmd == 2 )
        {
            rflag = 0;
        }
        else
        {
            rflag = 1;
        }
        if ( gPoint == -1 )
        {
            if ( MoveP2P( pos, gPos, rflag ) < 50.0f )
            {
                sp->moveFlag = 0;
                sp->runFlag = 0;
                remoteCmd = 0;
                remoteFlag = 1;
                gDeg = RAD2DEG( dirc[2] );
            }
        }
        else
        {
            if ( gPoint != -2 )
            {
                TownNavigatorPoint( gPos, pos, gPoint );
                gPoint = -2;
            }
            navi.GetDestination( tp );
            if ( MoveP2P( pos, tp, rflag ) < 50.0f )
            {
                if ( !navi.finishFlag )
                {
                    navi.landmark++;
                }
                if ( navi.step <= navi.landmark )
                {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;
                    sp->moveFlag = 0;
                    sp->runFlag = 0;
                    remoteCmd = 0;
                    remoteFlag = 1;
                    gDeg = RAD2DEG( dirc[2] );
                }
            }
        }
        break;
    case 3:
        if ( sp->actNum == 2 )
        {
            remoteCmd = 0;
            remoteFlag = 0;
        }
        else if ( sp->actNum == 14 )
        {
            sp->TransferIn();
            remoteFlag = 1;
        }
        else
        {
            remoteFlag = 1;
        }
        break;
    case 4:
        if ( sp->actNum == 14 )
        {
            remoteCmd = 0;
            remoteFlag = 0;
        }
        else if ( sp->actNum != 12 )
        {
            sp->TransferOut();
            remoteFlag = 1;
        }
        else
        {
            remoteFlag = 1;
        }
        break;
    case 5:
        if ( sp->actNum != 14 )
        {
            if ( sp->actNum != 12 )
            {
                sp->TransferOut();
                if ( sp->partyFlag == 1 )
                {
                    resignParty( sp->base->id );
                }
                else
                {
                    disbandSpc( sp->base->id );
                }
                sp->partyFlag = -2;
                remoteFlag = 1;
            }
            else
            {
                remoteFlag = 1;
            }
        }
        break;
    case 6:
        if ( sp->actNum != 14 )
        {
            sp->actNum = 14;
            sp->actNumOld = -1;
        }
        sp->transparency = 0.0f;
        sp->setTransparency = 0.0f;
        sp->cloak = 0.0f;
        remoteCmd = 0;
        remoteFlag = 0;
        break;
    case 7:
        if ( sp->actNum == 14 )
        {
            sp->actNum = 2;
            sp->actNumOld = -1;
            if ( sp->condition.dead == 0 || sp->condition.dead == 5 )
            {
                sp->bodyHit.HitEnable();
            }
        }
        sp->transparency = 1.0f;
        sp->setTransparency = 1.0f;
        sp->cloak = 1.0f;
        sp->dispSW = 1;
        remoteCmd = 0;
        remoteFlag = 0;
        break;
    }
    return 0;
}
#endif

/*
================
ccAI::SetDircZ
================
*/
#ifdef NON_MATCHING // 00581500 SetDircZ__4ccAIFUs
void ccAI::SetDircZ( unsigned short dd )
{
    float dirc[4];
    ccSpcChar *sp = (ccSpcChar *)bodyPtr;

    sceVu0CopyVector( dirc, sp->dirc );
    gDeg = dd;
    dirc[2] = DEG2RAD( dd );
    sceVu0CopyVector( sp->dirc, dirc );
}
#endif

/*
================
ccAI::FollowPlayer
================
*/
#ifdef NON_MATCHING // 00581580 FollowPlayer__4ccAIFv
void ccAI::FollowPlayer()
{
    short angle;
    float dist;
    float yy;
    float xx;
    float dd;
    float tp[4];
    float pp[4];
    float posP[4];
    float dirc[4];
    ccSpcChar *bp;
    ccSpcChar *lp;

    lp = (ccSpcChar *)getPartyMenberChar( 0 );
    bp = (ccSpcChar *)bodyPtr;
    if ( ccCheckTarget( lp ) == 0 )
    {
        bp->moveFlag = 0;
        bp->runFlag = 0;
        followSW = 0;
        goBackFlag = 0;
        return;
    }
    sceVu0CopyVector( posP, bp->posP );
    sceVu0CopyVector( dirc, bp->dirc );
    if ( bp->moveFlag )
    {
        sceVu0CopyVector( pp, lp->dirc );
        angle = RAD2DEG( pp[2] );
        int n = checkPartyMenberNum( bp->base->id );
        dd = DEG2RAD( angle + fpAngleOffset[n] );
        ccVu0ClearVector( tp );
        tp[0] += 200.0f * sinf( dd );
        tp[1] -= 200.0f * cosf( dd );
        xx = tp[0] - posP[0];
        yy = tp[1] - posP[1];
        dd = atan2f( yy, xx );
        angle = RAD2DEG( dd );
        dd = DEG2RAD( angle + 0x4000 );
        sceVu0SubVector( tp, tp, posP );
        tp[2] = 0.0f;
        dist = sqrtf( sceVu0InnerProduct( tp, tp ) );
        if ( distPl > 200.0f )
        {
            dirc[2] = dd;
        }
    }
    else
    {
        dist = distPl;
    }
    switch ( game->area )
    {
    case 2:
        if ( CheckFrontObstacle( dirc[2] ) )
        {
            float s[4];
            float g[4];

            sceVu0CopyVector( s, bp->pos );
            sceVu0CopyVector( g, lp->pos );
            if ( navi.PathFindingInDungeon( s, g ) > 0 )
            {
                return;
            }
            if ( bp->moveFlag )
            {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
            return;
        }
        break;
    case 1:
        {
            float g[4];

            sceVu0CopyVector( g, lp->pos );
            int n = CheckFrontObstacleF( g );
            if ( n > 0 )
            {
                if ( detourCnt <= 0 )
                {
                    dirc[2] = aiOpenDirc;
                    sceVu0CopyVector( bp->dirc, dirc );
                    if ( n == 2 )
                    {
                        detourCnt = 60;
                    }
                    else if ( detourCnt <= 0 )
                    {
                        detourCnt = 30;
                    }
                }
                else if ( n == 2 )
                {
                    detourCnt = 60;
                }
            }
            else if ( n == 0 && detourCnt > 5 )
            {
                detourCnt = 5;
            }
        }
        break;
    }
    if ( bp->moveFlag )
    {
        if ( dist < 70.0f || distPl < fpOkRange )
        {
            goBackFlag = 0;
            if ( lp->moveFlag == 1 && !lp->runFlag && dist > 20.0f )
            {
                bp->runFlag = 0;
            }
            else
            {
                sceVu0CopyVector( pp, lp->dirc );
                dirc[2] = pp[2];
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
        else
        {
            bp->moveFlag = 1;
            if ( dist < 50.0f && bp->runFlag == 1 )
            {
                bp->runFlag = 0;
            }
            else if ( dist > 250.0f && !bp->runFlag && ( !lp->moveFlag || lp->runFlag == 1 ) )
            {
                bp->runFlag = 1;
            }
        }
    }
    else if ( dist > 280.0f )
    {
        if ( bp->CheckAction( 1 ) )
        {
            bp->moveFlag = 1;
            if ( !lp->moveFlag || lp->runFlag == 1 )
            {
                bp->runFlag = 1;
            }
            if ( dist > 350.0f )
            {
                bp->runFlag = 1;
            }
        }
    }
    else
    {
        goBackFlag = 0;
        bp->moveFlag = 0;
    }
    if ( detourCnt <= 0 )
    {
        sceVu0CopyVector( bp->dirc, dirc );
    }
}
#endif

/*
================
ccAI::LeavePlayer
================
*/
#ifdef NON_MATCHING // 00581cb0 LeavePlayer__4ccAIFv
void ccAI::LeavePlayer()
{
    float dist;
    float dd;
    float tp[4];
    float pp[4];
    float posP[4];
    float dirc[4];
    ccSpcChar *bp;
    ccSpcChar *lp;

    lp = (ccSpcChar *)getPartyMenberChar( 0 );
    bp = (ccSpcChar *)bodyPtr;
    if ( ccCheckTarget( lp ) == 0 )
    {
        bp->moveFlag = 0;
        bp->runFlag = 0;
        followSW = 0;
        goBackFlag = 0;
        return;
    }
    sceVu0CopyVector( posP, bp->posP );
    sceVu0CopyVector( dirc, bp->dirc );
    sceVu0CopyVector( posP, bp->posP );
    sceVu0CopyVector( tp, lp->posP );
    sceVu0SubVector( pp, posP, tp );
    short angle = RAD2DEG( atan2f( pp[1], pp[0] ) );
    dd = DEG2RAD( angle + 0x4000 );
    dist = distPl;
    if ( bp->moveFlag )
    {
        if ( dist < 200.0f )
        {
            dirc[2] = dd;
        }
    }
    else
    {
        dirc[2] = dd;
    }
    switch ( game->area )
    {
    case 2:
        if ( CheckFrontObstacle( dirc[2] ) )
        {
            sceVu0CopyVector( posP, bp->pos );
            sceVu0CopyVector( tp, lp->pos );
            sceVu0SubVector( pp, posP, tp );
            sceVu0Normalize( pp, pp );
            sceVu0ScaleVector( pp, pp, 280.0f );
            if ( navi.PathFindingInDungeon( posP, pp ) )
            {
                return;
            }
            if ( bp->moveFlag )
            {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
            return;
        }
        break;
    }
    if ( bp->moveFlag )
    {
        if ( dist > 260.0f )
        {
            goBackFlag = 0;
            dirc[2] = DEG2RAD( RAD2DEG( dirc[2] ) + 0x8000 );
            sceVu0CopyVector( bp->dirc, dirc );
            bp->moveFlag = 0;
            bp->runFlag = 0;
        }
    }
    else if ( dist < 150.0f && bp->CheckAction( 1 ) )
    {
        bp->moveFlag = 1;
    }
    if ( bp->moveFlag )
    {
        sceVu0CopyVector( bp->dirc, dirc );
    }
}
#endif

/*
================
ccAI::FollowTarget
================
*/
#ifdef NON_MATCHING // 00582090 FollowTarget__4ccAIFP6ccChar
void ccAI::FollowTarget( ccChar *target )
{
    float ap[4];
    float tp[4];
    float posP[4];
    float dirc[4];

    if ( ccCheckTarget( target ) == 0 )
    {
        return;
    }
    sceVu0CopyVector( posP, bodyPtr->posP );
    sceVu0CopyVector( dirc, bodyPtr->dirc );
    sceVu0CopyVector( tp, target->pos );
    ccTransPosW2P( tp, tp );
    sceVu0SubVector( ap, tp, posP );
    short ds = RAD2DEG( atan2f( ap[1], ap[0] ) );
    ds += 0x4000;
    dircTg = DEG2RAD( ds );
    ap[2] = 0.0f;
    distTg = (int)( sqrtf( sceVu0InnerProduct( ap, ap ) ) - bodyPtr->GetBaseParam()->width -
                    target->GetBaseParam()->width );
    if ( ((ccSpcChar *)bodyPtr)->CheckAction( 2 ) && distTg > param->noTurnRange )
    {
        dirc[2] = dircTg;
    }
    switch ( game->area )
    {
    case 2:
        if ( CheckFrontObstacle( dirc[2] ) )
        {
            float s[4];
            float g[4];

            sceVu0CopyVector( s, bodyPtr->pos );
            sceVu0CopyVector( g, target->pos );
            if ( navi.PathFindingInDungeon( s, g ) )
            {
                return;
            }
            if ( ((ccSpcChar *)bodyPtr)->moveFlag )
            {
                ((ccSpcChar *)bodyPtr)->moveFlag = 0;
                ((ccSpcChar *)bodyPtr)->runFlag = 0;
            }
            return;
        }
        break;
    case 1:
        {
            float g[4];

            sceVu0CopyVector( g, target->pos );
            int n = CheckFrontObstacleF( g );
            if ( n > 0 )
            {
                if ( detourCnt <= 0 )
                {
                    dirc[2] = aiOpenDirc;
                    sceVu0CopyVector( bodyPtr->dirc, dirc );
                    if ( n == 2 )
                    {
                        detourCnt = 60;
                    }
                    else if ( detourCnt <= 0 )
                    {
                        detourCnt = 30;
                    }
                }
                else if ( n == 2 )
                {
                    detourCnt = 60;
                }
            }
            else if ( n == 0 && detourCnt > 5 )
            {
                detourCnt = 5;
            }
        }
        break;
    }
    if ( bodyPtr->skillID < 2 && detourCnt <= 0 )
    {
        sceVu0CopyVector( bodyPtr->dirc, dirc );
    }
    if ( mode == 2 )
    {
        if ( ((ccSpcChar *)bodyPtr)->moveFlag )
        {
            if ( distTg < param->stopRange )
            {
                ((ccSpcChar *)bodyPtr)->moveFlag = 0;
                ((ccSpcChar *)bodyPtr)->runFlag = 0;
                return;
            }
            if ( DistanceToTarget( getPartyMenberChar( 0 ) ) >= param->territory )
            {
                ((ccSpcChar *)bodyPtr)->moveFlag = 0;
                ((ccSpcChar *)bodyPtr)->runFlag = 0;
            }
            else
            {
                ((ccSpcChar *)bodyPtr)->runFlag = 1;
            }
        }
        else if ( ((ccSpcChar *)bodyPtr)->CheckAction( 1 ) )
        {
            if ( distTg > param->stopRange || DistanceToTarget( getPartyMenberChar( 0 ) ) < param->territory )
            {
                ((ccSpcChar *)bodyPtr)->moveFlag = 1;
                ((ccSpcChar *)bodyPtr)->runFlag = 1;
            }
        }
    }
    else
    {
        if ( ((ccSpcChar *)bodyPtr)->moveFlag )
        {
            if ( distTg < param->stopRange )
            {
                ((ccSpcChar *)bodyPtr)->moveFlag = 0;
                ((ccSpcChar *)bodyPtr)->runFlag = 0;
            }
            else
            {
                ((ccSpcChar *)bodyPtr)->runFlag = 1;
            }
        }
        else if ( ((ccSpcChar *)bodyPtr)->CheckAction( 1 ) && distTg > param->attackRange )
        {
            ((ccSpcChar *)bodyPtr)->moveFlag = 1;
            ((ccSpcChar *)bodyPtr)->runFlag = 1;
        }
    }
}
#endif

/*
================
ccAI::FollowTargetTown
================
*/
#ifdef NON_MATCHING // 005826b0 FollowTargetTown__4ccAIFP6ccChar
void ccAI::FollowTargetTown( ccChar *target )
{
    float ap[4];
    float tp[4];
    float posP[4];
    float dirc[4];

    if ( ccCheckTarget( target ) == 0 )
    {
        return;
    }
    sceVu0CopyVector( posP, bodyPtr->posP );
    sceVu0CopyVector( dirc, bodyPtr->dirc );
    sceVu0CopyVector( tp, target->pos );
    ccTransPosW2P( tp, tp );
    sceVu0SubVector( ap, tp, posP );
    short ds = RAD2DEG( atan2f( ap[1], ap[0] ) );
    ds += 0x4000;
    dircTg = DEG2RAD( ds );
    ap[2] = 0.0f;
    distTg = (int)( sqrtf( sceVu0InnerProduct( ap, ap ) ) - bodyPtr->GetBaseParam()->width -
                    target->GetBaseParam()->width );
    if ( ((ccSpcChar *)bodyPtr)->CheckAction( 2 ) && distTg > param->noTurnRange )
    {
        dirc[2] = dircTg;
    }
    sceVu0CopyVector( bodyPtr->dirc, dirc );
    if ( ((ccSpcChar *)bodyPtr)->moveFlag )
    {
        if ( distTg < 50.0f )
        {
            ((ccSpcChar *)bodyPtr)->moveFlag = 0;
            ((ccSpcChar *)bodyPtr)->runFlag = 0;
        }
    }
    else if ( ((ccSpcChar *)bodyPtr)->CheckAction( 1 ) && distTg > 180.0f )
    {
        ((ccSpcChar *)bodyPtr)->moveFlag = 1;
        ((ccSpcChar *)bodyPtr)->runFlag = 1;
    }
}
#endif

/*
================
ccAI::FollowBeacon
================
*/
#ifdef NON_MATCHING // 00582930 FollowBeacon__4ccAIFv
void ccAI::FollowBeacon()
{
    ccDummyPosChunk *dp;
    float dd;
    float mp[4];
    float tp[4];
    ccSpcChar *bp;

    bp = (ccSpcChar *)bodyPtr;
    sceVu0CopyVector( mp, bp->pos );
    navi.GetDestination( tp );
    dd = MoveP2P( mp, tp, 1 );
    if ( dd < 150.0f )
    {
        if ( !navi.finishFlag )
        {
            navi.landmark++;
        }
        if ( navi.step <= navi.landmark )
        {
            navi.finishFlag = 1;
            lastMarker = navi.name;
            if ( navi.name != 0 )
            {
                dp = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( naviPointNameTable[navi.name] );
                SetTargetPosDirc( dp->pos );
            }
            bp->moveFlag = 0;
            bp->runFlag = 0;
            if ( game->area == 0 )
            {
                actTime = ( rand() >> 3 ) % 15 * 30 + 100;
                actTypeOld = actType;
                actType = 11;
                actCnt = 0;
            }
        }
    }
}
#endif

/*
================
ccAI::FollowTargetDirc
================
*/
#ifdef NON_MATCHING // 00582ad0 FollowTargetDirc__4ccAIFP6ccChar
void ccAI::FollowTargetDirc( ccChar *target )
{
    float ap[4];
    float tp[4];
    float posP[4];
    float dirc[4];

    if ( ccCheckTarget( target ) != 0 && target->condition.dead != 1 )
    {
        sceVu0CopyVector( posP, bodyPtr->posP );
        sceVu0CopyVector( dirc, bodyPtr->dirc );
        sceVu0CopyVector( tp, target->posP );
        sceVu0SubVector( ap, tp, posP );
        short ds = RAD2DEG( atan2f( ap[1], ap[0] ) );
        ds += 0x4000;
        dircTg = DEG2RAD( ds );
        ap[2] = 0.0f;
        distTg = (int)( sqrtf( sceVu0InnerProduct( ap, ap ) ) - target->GetBaseParam()->width );
        if ( ((ccSpcChar *)bodyPtr)->CheckAction( 2 ) && distTg > param->noTurnRange )
        {
            dirc[2] = dircTg;
        }
        sceVu0CopyVector( bodyPtr->dirc, dirc );
    }
}
#endif

/*
================
ccAI::TownNavigator
================
*/
#ifdef NON_MATCHING // 00582c50 TownNavigator__4ccAIFPfPfi
int ccAI::TownNavigator( float *goal, float *start, int dest )
{
    ccNaviGetLandmarkPos( goal, ccNaviSearchLandmark( dest ) );
    return navi.RouteSearchByMap( start, goal );
}
#endif

/*
================
ccAI::TownNavigatorPoint
================
*/
#ifdef NON_MATCHING // 00582cc0 TownNavigatorPoint__4ccAIFPfPfi
int ccAI::TownNavigatorPoint( float *goal, float *start, int n )
{
    ccNaviGetLandmarkPos( goal, n );
    return navi.RouteSearchByMap( start, goal );
}
#endif

/*
================
ccAI::TownNavigatorPos
================
*/
#ifdef NON_MATCHING // 00582d20 TownNavigatorPos__4ccAIFPfPf
int ccAI::TownNavigatorPos( float *start, float *goal )
{
    return navi.RouteSearchByMap( start, goal );
}
#endif

/*
================
ccAI::MoveP2P
================
*/
#ifdef NON_MATCHING // 00582d50 MoveP2P__4ccAIFPfPfi
float ccAI::MoveP2P( float *p1, float *p2, int runFlag )
{
    float ap[4];
    float deg[4];
    float distP;
    float dircP;

    sceVu0CopyVector( deg, bodyPtr->dirc );
    sceVu0SubVector( ap, p2, p1 );
    short ds = RAD2DEG( atan2f( ap[0], -ap[1] ) );
    dircP = DEG2RAD( ds );
    ap[2] = 0.0f;
    distP = (int)( sqrtf( sceVu0InnerProduct( ap, ap ) ) - ( (ccSpcChar *)bodyPtr )->bodyHit.radius );
    if ( ( (ccSpcChar *)bodyPtr )->CheckAction( 2 ) &&
         distP >= ( (ccSpcParam *)bodyPtr->personality )->velocity )
    {
        deg[2] = dircP;
    }
    if ( !( (ccSpcChar *)bodyPtr )->moveFlag )
    {
        if ( ( (ccSpcChar *)bodyPtr )->CheckAction( 1 ) &&
             distP > ( (ccSpcParam *)bodyPtr->personality )->velocity )
        {
            ( (ccSpcChar *)bodyPtr )->moveFlag = 1;
            ( (ccSpcChar *)bodyPtr )->runFlag = runFlag != 0;
        }
    }
    else if ( runFlag )
    {
        ( (ccSpcChar *)bodyPtr )->runFlag = runFlag != 0;
    }
    sceVu0CopyVector( bodyPtr->dirc, deg );
    return distP;
}
#endif

/*
================
ccAI::DistanceToTarget
================
*/
#ifdef NON_MATCHING // 00582f50 DistanceToTarget__4ccAIFP6ccChar
float ccAI::DistanceToTarget( ccChar *tt )
{
    float result;
    float ap[4];
    float tp[4];

    result = 100000.0f;
    if ( ccCheckTarget( tt ) )
    {
        sceVu0CopyVector( ap, bodyPtr->posP );
        sceVu0CopyVector( tp, tt->posP );
        sceVu0SubVector( ap, tp, ap );
        ap[2] = 0.0f;
        ap[3] = 1.0f;
        result = sqrtf( sceVu0InnerProduct( ap, ap ) ) -
                 ( tt->GetBaseParam()->width + bodyPtr->GetBaseParam()->width );
    }
    return result;
}
#endif

/*
================
ccAI::DirectionOfTarget
================
*/
#ifdef NON_MATCHING // 00583030 DirectionOfTarget__4ccAIFP6ccChar
float ccAI::DirectionOfTarget( ccChar *tt )
{
    float ap[4];
    float tp[4];

    sceVu0CopyVector( ap, bodyPtr->posP );
    if ( !tt )
    {
        if ( targetPtr )
        {
            tt = targetPtr;
        }
        else
        {
            sceVu0CopyVector( ap, bodyPtr->dirc );
            return ap[2];
        }
    }
    sceVu0CopyVector( tp, tt->posP );
    sceVu0SubVector( ap, tp, ap );
    return atan2f( ap[0], -ap[1] );
}
#endif

/*
================
ccAI::SetTargetPosDirc
================
*/
#ifdef NON_MATCHING // 005830f0 SetTargetPosDirc__4ccAIFPf
void ccAI::SetTargetPosDirc( float *tp )
{
    float ap[4];
    float bp[4];

    ccTransPosW2P( bp, tp );
    sceVu0CopyVector( ap, bodyPtr->posP );
    sceVu0SubVector( ap, bp, ap );
    dircTg = atan2f( ap[0], -ap[1] );
    sceVu0CopyVector( ap, bodyPtr->dirc );
    ap[2] = dircTg;
    sceVu0CopyVector( bodyPtr->dirc, ap );
}
#endif

/*
================
ccAI::Greeting
================
*/
#ifdef NON_MATCHING // 00583190 Greeting__4ccAIFP6ccChari
void ccAI::Greeting( ccChar *target, int  )
{
    float ap[4];
    float tp[4];

    targetPtr = target;
    talkFlag = 1;
    sceVu0CopyVector( ap, bodyPtr->posP );
    sceVu0CopyVector( tp, targetPtr->posP );
    sceVu0SubVector( ap, tp, ap );
    gDeg = RAD2DEG( atan2f( ap[0], -ap[1] ) );
    ( (ccSpcChar *)bodyPtr )->moveFlag = 0;
    ( (ccSpcChar *)bodyPtr )->runFlag = 0;
}
#endif

/*
================
ccAI::ManualMode
================
*/
#ifdef NON_MATCHING // 00583270 ManualMode__4ccAIFv
void ccAI::ManualMode()
{
    float dirc[4];

    manualSW = 1;
    sceVu0CopyVector( dirc, bodyPtr->dirc );
    gDeg = RAD2DEG( dirc[2] );
    gRotSp = 64;
    remoteCmd = 0;
}
#endif

/*
================
ccAI::SetRemoteCmd
================
*/
#ifdef NON_MATCHING // 005832e0 SetRemoteCmd__4ccAIFi
void ccAI::SetRemoteCmd( int cmd )
{
    float dirc[4];

    remoteCmd = cmd;
    remoteFlag = 1;
    if ( cmd == 0 )
    {
        sceVu0CopyVector( dirc, bodyPtr->dirc );
        gDeg = RAD2DEG( dirc[2] );
    }
    else if ( cmd == 5 )
    {
        if ( !( (ccSpcChar *)bodyPtr )->partyFlag )
        {
            ( (ccSpcChar *)bodyPtr )->partyFlag = -2;
        }
    }
}
#endif

/*
================
ccAI::SetGoalPos
================
*/
#ifdef NON_MATCHING // 005833a0 SetGoalPos__4ccAIFPfi
void ccAI::SetGoalPos( float *v, int t )
{
    float pos[4];

    switch ( t )
    {
    case 0:
        gPoint = -1;
        break;
    case 1:
        sceVu0CopyVector( pos, bodyPtr->pos );
        navi.RouteSearchByMap( pos, v );
        gPoint = -2;
        break;
    }
    sceVu0CopyVector( gPos, v );
}
#endif

/*
================
ccAI::RequestChatCmd
================
*/
#ifdef NON_MATCHING // 00583440 RequestChatCmd__4ccAIFiP6ccChari
void ccAI::RequestChatCmd( int cmd, ccChar *tp, int skillID )
{
    ccCondition *cp;

    cp = &bodyPtr->condition;
    if ( bodyPtr->condition.paralysis || cp->sleep || cp->confusion || cp->charm )
    {
        ChatMessageConditionMinus();
        return;
    }
    switch ( cmd )
    {
    case 7:
        strategyCMD = 0;
    case 1:
        ChangeStrategy( 0 );
        skillMask = 0;
        break;
    case 8:
        strategyCMD = 1;
    case 2:
        ChangeStrategy( 1 );
        skillMask = 0;
        break;
    case 9:
        strategyCMD = 2;
    case 3:
        ChangeStrategy( 2 );
        skillMask = 0;
        break;
    case 10:
        strategyCMD = 3;
    case 4:
        ChangeStrategy( 3 );
        skillMask = 4;
        selfFlag = 1;
        break;
    case 0:
        if ( strategyCMD == 2 || strategyCMD == 0 || strategyCMD == 3 )
        {
            ChangeStrategyCMD( 0 );
        }
        skillMask = 3;
        break;
    case 13:
        if ( strategyCMD == 2 || strategyCMD == 0 || strategyCMD == 3 )
        {
            ChangeStrategyCMD( 0 );
        }
        skillMask = 1;
        break;
    case 14:
        if ( strategyCMD == 2 || strategyCMD == 0 || strategyCMD == 3 )
        {
            ChangeStrategyCMD( 0 );
        }
        skillMask = 2;
        break;
    case 15:
        skillMask = 0;
        break;
    case 16:
        skillMask = 4;
        selfFlag = 0;
        break;
    case 17:
        skillMask = 8;
        break;
    case 18:
        skillMask = 16;
        selfFlag = 0;
        break;
    case 11:
        ChangeStrategy( 4 );
        if ( ( (ccSpcParam *)bodyPtr->personality )->job == 5 )
        {
            skillMask = 3;
        }
        break;
    case 5:
    case 12:
    case 19:
        break;
    case 6:
    default:
        ChangeStrategy( 0 );
        skillMask = 0;
        break;
    }
    chatCmdNew = cmd;
    chatCmdSkill = skillID;
    targetPtrCCmd = tp;
    chatCmdFlag = -2;
}
#endif

/*
================
ccAI::ChatCommandFulfilCheck
================
*/
#ifdef NON_MATCHING // 00583750 ChatCommandFulfilCheck__4ccAIFv
int ccAI::ChatCommandFulfilCheck()
{
    ccCondition *cp;
    int n;
    int i;

    cp = &bodyPtr->condition;
    if ( bodyPtr->condition.dead )
    {
        if ( !( ( rand() >> 3 ) & 3 ) )
        {
            ChatMessageGhost();
        }
        goto deny;
    }
    if ( cp->paralysis || cp->sleep || cp->confusion || cp->charm )
    {
        ChatMessageConditionMinus();
        goto deny;
    }
    if ( chatCmdNew == 5 )
    {
        if ( !CheckSkillList( chatCmdSkill ) )
        {
            i = SearchItemListBySkill( chatCmdSkill );
            if ( i != -1 )
            {
                chatCmdNew = 99;
                chatCmdItem = i;
            }
            else
            {
                ChatMessageCanNot();
                goto deny;
            }
        }
        else if ( !ccSkillCostCheck( bodyPtr, chatCmdSkill ) )
        {
            i = SearchItemListBySkill( chatCmdSkill );
            if ( i != -1 )
            {
                chatCmdNew = 99;
                chatCmdItem = i;
            }
            else
            {
                ChatMessageOOM();
                goto deny;
            }
        }
        else
        {
            firstTime = 1;
        }
    }
    else if ( chatCmdNew == 13 || chatCmdNew == 14 || chatCmdNew == 0 )
    {
        if ( game->inBattle != 1 )
        {
            ChatMessageNoBattleModeDeny();
            goto deny;
        }
        if ( chatCmdNew == 13 )
    {
            if ( !CheckSkillList2( 0, 224 ) )
            {
                ChatMessageCanNot();
                goto deny;
            }
    }
    else if ( chatCmdNew == 14 )
    {
            if ( !CheckSkillList2( 1, 224 ) && !SearchItemListByMagicAttack() )
            {
                ChatMessageCanNot();
                goto deny;
            }
        }
        if ( chatCmdNew == 0 )
    {
            if ( !CheckSkillList2( 0, 224 ) && !CheckSkillList2( 1, 224 ) )
            {
                ChatMessageCanNot();
                goto deny;
            }
        }
        firstTime = 1;
    }
    else if ( chatCmdNew == 16 )
    {
        n = CheckHealParty( 1 );
        if ( n == -2 )
        {
            ChatMessageAccept();
            goto cancel;
        }
        if ( n == -1 )
        {
            ChatMessageOOM();
            goto deny;
        }
        if ( !n )
        {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if ( chatCmdNew == 18 )
    {
        if ( !CheckBuffSkillListNum() && !SearchItemListByBuff() )
        {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if ( chatCmdNew == 17 )
    {
        if ( game->inBattle != 1 )
        {
            ChatMessageNoBattleModeDeny();
            goto cancel;
        }
        if ( !CheckSkillList2( -2, 224 ) && !CheckItemList2( 7 ) )
        {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if ( chatCmdNew == 19 )
    {
        if ( game->area != 2 || ( worldman->GetFieldType() == 4 && game->dungeon == 0 ) )
        {
            ChatMessageDisableOcarinaDeny();
            goto cancel;
        }
        if ( !CheckItemList( 0xd0001 ) )
        {
            ChatMessageNoOcarinaDeny();
            goto deny;
        }
        if ( ( (ccSpcChar *)bodyPtr )->CheckAction( 0 ) != 1 || bodyPtr->skillID )
        {
            ChatMessageEquipNOT( 1 );
            goto cancel;
        }
    }
    return 1;
deny:
    if ( strategyCMD == 3 )
    {
        skillMask = 4;
        selfFlag = 1;
    }
    else
    {
        skillMask = 0;
    }
    chatCmd = -1;
    chatCmdFlag = -1;
    return 0;
cancel:
    if ( strategy == 3 )
    {
        skillMask = 4;
        selfFlag = 1;
    }
    else
    {
        skillMask = 0;
    }
    chatCmd = -1;
    chatCmdFlag = 0;
    return 0;
}
#endif

/*
================
ccAI::ChatCommand
================
*/
#ifdef NON_MATCHING // 00583d60 ChatCommand__4ccAIFv OPEN: 6 of 392 words, register/schedule: the first condition pointer sits in a0 (retail v1), and case 5 compares the two skill ids with the operands swapped
void ccAI::ChatCommand()
{
    ccCondition *cp;

    if ( !( (ccSpcChar *)bodyPtr )->SpcListNum && strategy )
    {
        strategy = 0;
    }
    if ( chatCmdFlag == 2 )
    {
        if ( ( (ccSpcChar *)bodyPtr )->CheckAction( 0 ) )
        {
            chatCmdFlag = 1;
        }
    }
    else if ( chatCmdFlag == -2 )
    {
        if ( !goBackFlag || distPl <= 1750.0f )
        {
            goBackFlag = 0;
            if ( chatCmd == chatCmdNew )
            {
                cp = &bodyPtr->condition;
                if ( bodyPtr->condition.dead )
                {
                    if ( !( ( rand() >> 3 ) & 3 ) )
                    {
                        ChatMessageGhost();
                    }
                }
                else if ( cp->paralysis || cp->sleep || cp->confusion || cp->charm )
                {
                    ChatMessageConditionMinus();
                }
                else
                {
                    firstTime = 1;
                    goto accept;
                }
                chatCmd = -1;
                chatCmdFlag = -1;
            }
            if ( ChatCommandFulfilCheck() )
            {
            accept:
                chatCmd = chatCmdNew;
                chatCmdTime = 0;
                chatCmdFlag = 2;
                ChatMessageChatCmdAccept( chatCmd );
                navi.finishFlag = 1;
                switch ( chatCmd )
                {
                case 3:
                case 9:
                    if ( game->area )
                    {
                        goBackFlag = 1;
                    }
                    break;
                case 12:
                case 19:
                    break;
                case 11:
                    if ( ( (ccSpcParam *)bodyPtr->personality )->job == 5 )
                    {
                        skillMask = 2;
                    }
                    break;
                }
            }
        }
    }
    if ( chatCmd != -1 )
    {
        switch ( chatCmd )
        {
        case 11:
            if ( ccCheckTarget( targetPtrCCmd ) == 0 || targetPtrCCmd->condition.dead )
            {
                goto reset;
            }
            if ( game->area != 2 )
            {
                if ( distPl <= 3500.0f )
                {
                    break;
                }
                goto reset;
            }
            break;
        case 5:
            if ( bodyPtr->skillID == chatCmdSkill && bodyPtr->targetChar == targetPtrCCmd )
            {
                goto reset;
            }
            cp = &bodyPtr->condition;
            if ( bodyPtr->condition.confusion || cp->charm )
            {
                goto reset;
            }
            break;
        case 3:
        case 9:
            if ( game->area == 0 )
            {
                if ( chatCmdTime >= 900 )
                {
                    goto reset;
                }
            }
            else if ( game->inBattle != 1 )
            {
                goto reset;
            }
            break;
        case 16:
        case 18:
            break;
        case 13:
        case 14:
        case 17:
        case 4:
        case 2:
        case 1:
            if ( game->inBattle != 1 )
            {
                if ( strategy != 3 )
                {
                    skillMask = 0;
                }
            reset:
                chatCmd = -1;
                chatCmdFlag = 0;
            }
            break;
        }
        chatCmdTime++;
    }
    if ( spcBattleCondition == 3 )
    {
        if ( strategy == 3 )
        {
            skillMask = 0;
            selfFlag = 0;
        }
        ChangeStrategyCMD( partyStrategy );
        if ( strategy == 3 )
        {
            skillMask = 4;
            selfFlag = 1;
        }
        else
        {
            skillMask &= ~3;
            selfFlag = 0;
        }
        if ( chatCmd != 16 && chatCmd != 18 )
        {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
    }
    else if ( spcBattleCondition == 1 )
    {
        if ( strategy == 3 )
        {
            skillMask = 4;
            selfFlag = 1;
        }
    }
    if ( spcBattleCondition == 5 && battleFlag )
    {
        ChatMessageVictory();
        battleFlag = 0;
    }
}
#endif

/*
================
ccAI::CureSPC
================
*/
#ifdef NON_MATCHING // 00584380 CureSPC__4ccAIFP6ccChari
int ccAI::CureSPC( ccChar *target, int sid )
{
    int c;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar *tp;
    ccSpcChar *op;

    if ( selfFlag && target != bodyPtr )
    {
        return 0;
    }
    tp = (ccSpcChar *)target;
    if ( sid == 0 )
    {
        c = CheckConditionMinus( tp, -3 );
    }
    else
    {
        c = CheckConditionMinus( tp, sid );
    }
    if ( !c )
    {
        return 0;
    }
    r = ccSkillRecoveryCheck( c );
    if ( r == 178 )
    {
        nm = 0x30000;
    }
    else if ( r == 179 )
    {
        nm = 0x40000;
    }
    else
    {
        return 0;
    }
    if ( CheckSolution( nm, tp ) )
    {
        return 0;
    }
    if ( CheckSkillList( r ) && ccSkillCostCheck( bodyPtr, r ) )
    {
        if ( !selfFlag && game->inBattle != 1 )
        {
            op = (ccSpcChar *)CheckSkillOtherSPC( r );
            if ( op && checkSkillOtherSPCFlag == -1 && ( rand() >> 3 ) & 1 )
            {
                nm2 = tp->CheckSysMsgID();
                if ( r == 178 )
                {
                    nm2 |= 0x90000;
                }
                else if ( r == 179 )
                {
                    nm2 |= 0xa0000;
                }
                ccAISysMsgSend( nm2, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30 );
                return 0;
            }
        }
        SysMsgFromMeToMe( nm, tp, 30, 0, 0 );
        if ( firstTime )
        {
            firstTime = 0;
        }
        return 1;
    }
    iid = SearchItemListBySkill( r );
    if ( iid == -1 )
    {
        return 0;
    }
    if ( !selfFlag && game->inBattle != 1 )
    {
        op = (ccSpcChar *)CheckSkillOtherSPC( r );
        if ( op && ( checkSkillOtherSPCFlag == -1 || ( rand() >> 3 ) & 1 ) )
        {
            nm2 = tp->CheckSysMsgID();
            if ( checkSkillOtherSPCFlag != -1 )
            {
                if ( r == 178 )
                {
                    nm2 |= 0x90000;
                }
                else if ( r == 179 )
                {
                    nm2 |= 0xa0000;
                }
            }
            else
            {
                if ( r == 178 )
                {
                    nm2 |= 0x30000;
                }
                else if ( r == 179 )
                {
                    nm2 |= 0x40000;
                }
            }
            ccAISysMsgSendP( nm2, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                             checkSkillOtherSPCFlag, 0 );
            return 0;
        }
    }
    if ( r == 178 )
    {
        nm = 0x90000;
    }
    else if ( r == 179 )
    {
        nm = 0xa0000;
    }
    SysMsgFromMeToMe( nm, tp, 30, iid, 0 );
    if ( firstTime )
    {
        firstTime = 0;
    }
    return 1;
}
#endif

/*
================
SpcID
================
*/
// invented name: the party member's number, as the short it is
static inline short SpcID( ccChar *cp )
{
    return cp->base->id;
}

/*
================
ccAI::CureOtherSPC
================
*/
#ifdef NON_MATCHING // 00584820 CureOtherSPC__4ccAIFi
int ccAI::CureOtherSPC( int sid )
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar *op;
    ccSpcChar *tp;
    ccCondition *cd;

    if ( selfFlag )
    {
        return 0;
    }
    for ( i = 0; i < 3; i++ )
    {
        if ( getPartyMenberID( i ) != SpcID( bodyPtr ) )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            if ( tp && tp->partyFlag > 0 )
            {
                cd = &tp->condition;
                if ( cd->dead == 0 || cd->dead == 5 )
                {
                    if ( sid == 0 )
                    {
                        c = CheckConditionMinus( tp, -3 );
                    }
                    else
                    {
                        c = CheckConditionMinus( tp, sid );
                    }
                    if ( !c )
                    {
                        continue;
                    }
                    r = ccSkillRecoveryCheck( c );
                    if ( r == 178 )
                    {
                        nm = 0x30000;
                    }
                    else if ( r == 179 )
                    {
                        nm = 0x40000;
                    }
                    else
                    {
                        continue;
                    }
                    if ( CheckSolution( nm, tp ) )
                    {
                        continue;
                    }
                    if ( CheckSkillList( r ) && ccSkillCostCheck( bodyPtr, r ) )
                    {
                        SysMsgFromMeToMe( nm, tp, 30, 0, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                    iid = SearchItemListBySkill( r );
                    if ( iid != -1 )
                    {
                        if ( !selfFlag && game->inBattle != 1 )
                        {
                            op = (ccSpcChar *)CheckSkillOtherSPC( r );
                            if ( op && ( checkSkillOtherSPCFlag == -1 || ( rand() >> 3 ) & 1 ) )
                            {
                                nm2 = tp->CheckSysMsgID();
                                if ( checkSkillOtherSPCFlag != -1 )
                                {
                                    if ( r == 178 )
                                    {
                                        nm2 |= 0x90000;
                                    }
                                    else if ( r == 179 )
                                    {
                                        nm2 |= 0xa0000;
                                    }
                                }
                                else
                                {
                                    if ( r == 178 )
                                    {
                                        nm2 |= 0x30000;
                                    }
                                    else if ( r == 179 )
                                    {
                                        nm2 |= 0x40000;
                                    }
                                }
                                ccAISysMsgSendP( nm2, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                                                 checkSkillOtherSPCFlag, 0 );
                                continue;
                            }
                        }
                        if ( r == 178 )
                        {
                            nm = 0x90000;
                        }
                        else if ( r == 179 )
                        {
                            nm = 0xa0000;
                        }
                        SysMsgFromMeToMe( nm, tp, 30, iid, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::CureOnlyCharmConfusionOtherSPC
================
*/
#ifdef NON_MATCHING // 00584c50 CureOnlyCharmConfusionOtherSPC__4ccAIFv
int ccAI::CureOnlyCharmConfusionOtherSPC()
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar *op;
    ccSpcChar *tp;
    ccCondition *cd;

    if ( selfFlag )
    {
        return 0;
    }
    for ( i = 0; i < 3; i++ )
    {
        if ( getPartyMenberID( i ) != SpcID( bodyPtr ) )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            if ( tp && tp->partyFlag > 0 )
            {
                cd = &tp->condition;
                if ( cd->dead == 0 || cd->dead == 5 )
                {
                    if ( cd->charm )
                    {
                        c = 159;
                    }
                    else if ( cd->confusion )
                    {
                        c = 161;
                    }
                    else
                    {
                        continue;
                    }
                    r = ccSkillRecoveryCheck( c );
                    if ( r == 178 )
                    {
                        nm = 0x30000;
                    }
                    else if ( r == 179 )
                    {
                        nm = 0x40000;
                    }
                    else
                    {
                        continue;
                    }
                    if ( CheckSolution( nm, tp ) )
                    {
                        continue;
                    }
                    if ( CheckSkillList( r ) && ccSkillCostCheck( bodyPtr, r ) )
                    {
                        SysMsgFromMeToMe( nm, tp, 30, 0, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                    iid = SearchItemListBySkill( r );
                    if ( iid != -1 )
                    {
                        if ( game->inBattle != 1 )
                        {
                            op = (ccSpcChar *)CheckSkillOtherSPC( r );
                            if ( op && ( checkSkillOtherSPCFlag == -1 || ( rand() >> 3 ) & 1 ) )
                            {
                                nm2 = tp->CheckSysMsgID();
                                if ( checkSkillOtherSPCFlag != -1 )
                                {
                                    if ( r == 178 )
                                    {
                                        nm2 |= 0x90000;
                                    }
                                    else if ( r == 179 )
                                    {
                                        nm2 |= 0xa0000;
                                    }
                                }
                                else
                                {
                                    if ( r == 178 )
                                    {
                                        nm2 |= 0x30000;
                                    }
                                    else if ( r == 179 )
                                    {
                                        nm2 |= 0x40000;
                                    }
                                }
                                ccAISysMsgSendP( nm2, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                                                 checkSkillOtherSPCFlag, 0 );
                                continue;
                            }
                        }
                        if ( r == 178 )
                        {
                            nm = 0x90000;
                        }
                        else if ( r == 179 )
                        {
                            nm = 0xa0000;
                        }
                        SysMsgFromMeToMe( nm, tp, 30, iid, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::CureOnlyParalysisSleepOtherSPC
================
*/
#ifdef NON_MATCHING // 00585050 CureOnlyParalysisSleepOtherSPC__4ccAIFv
int ccAI::CureOnlyParalysisSleepOtherSPC()
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar *op;
    ccSpcChar *tp;
    ccCondition *cd;

    if ( selfFlag )
    {
        return 0;
    }
    for ( i = 0; i < 3; i++ )
    {
        if ( getPartyMenberID( i ) != SpcID( bodyPtr ) )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            if ( tp && tp->partyFlag > 0 )
            {
                cd = &tp->condition;
                if ( cd->dead == 0 || cd->dead == 5 )
                {
                    if ( cd->paralysis )
                    {
                        c = 157;
                    }
                    else if ( cd->sleep )
                    {
                        c = 160;
                    }
                    else
                    {
                        continue;
                    }
                    r = ccSkillRecoveryCheck( c );
                    if ( r == 178 )
                    {
                        nm = 0x30000;
                    }
                    else if ( r == 179 )
                    {
                        nm = 0x40000;
                    }
                    else
                    {
                        continue;
                    }
                    if ( CheckSolution( nm, tp ) )
                    {
                        continue;
                    }
                    if ( CheckSkillList( r ) && ccSkillCostCheck( bodyPtr, r ) )
                    {
                        SysMsgFromMeToMe( nm, tp, 30, 0, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                    iid = SearchItemListBySkill( r );
                    if ( iid != -1 )
                    {
                        if ( game->inBattle != 1 )
                        {
                            op = (ccSpcChar *)CheckSkillOtherSPC( r );
                            if ( op && ( checkSkillOtherSPCFlag == -1 || ( rand() >> 3 ) & 1 ) )
                            {
                                nm2 = tp->CheckSysMsgID();
                                if ( checkSkillOtherSPCFlag != -1 )
                                {
                                    if ( r == 178 )
                                    {
                                        nm2 |= 0x90000;
                                    }
                                    else if ( r == 179 )
                                    {
                                        nm2 |= 0xa0000;
                                    }
                                }
                                else
                                {
                                    if ( r == 178 )
                                    {
                                        nm2 |= 0x30000;
                                    }
                                    else if ( r == 179 )
                                    {
                                        nm2 |= 0x40000;
                                    }
                                }
                                ccAISysMsgSendP( nm2, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                                                 checkSkillOtherSPCFlag, 0 );
                                continue;
                            }
                        }
                        if ( r == 178 )
                        {
                            nm = 0x90000;
                        }
                        else if ( r == 179 )
                        {
                            nm = 0xa0000;
                        }
                        SysMsgFromMeToMe( nm, tp, 30, iid, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::CurePoisonSPC
================
*/
#ifdef NON_MATCHING // 00585450 CurePoisonSPC__4ccAIFv
int ccAI::CurePoisonSPC()
{
    int i;
    int nm2;
    int sid;
    int iid;
    int mhp;
    ccSpcChar *op;
    ccSpcChar *cp;
    ccSpcChar *tp;
    ccCondition *cd;

    mhp = 9999;
    tp = 0;
    if ( selfFlag )
    {
        tp = (ccSpcChar *)bodyPtr;
        if ( !tp->condition.poison )
        {
            return 0;
        }
        if ( CheckSolution( 0x30000, tp ) )
        {
            return 0;
        }
    }
    else
    {
        for ( i = 0; i < 3; i++ )
        {
            cp = (ccSpcChar *)getPartyMenberChar( i );
            if ( cp && cp->partyFlag > 0 )
            {
                cd = &cp->condition;
                if ( cd->dead == 0 || cd->dead == 5 )
                {
                    if ( cd->poison && !CheckSolution( 0x30000, cp ) && cp->HP < mhp )
                    {
                        mhp = cp->HP;
                        tp = cp;
                    }
                }
            }
        }
    }
    if ( !tp )
    {
        return 0;
    }
    sid = ccSkillRecoveryCheck( 156 );
    if ( CheckSkillList( sid ) && ccSkillCostCheck( bodyPtr, sid ) )
    {
        SysMsgFromMeToMe( 0x30000, tp, 30, 0, 0 );
        if ( firstTime )
        {
            firstTime = 0;
        }
        return 1;
    }
    iid = SearchItemListBySkill( sid );
    if ( iid == -1 )
    {
        return 0;
    }
    if ( !selfFlag && game->inBattle != 1 )
    {
        op = (ccSpcChar *)CheckSkillOtherSPC( sid );
        if ( op && ( checkSkillOtherSPCFlag == -1 || ( rand() >> 3 ) & 1 ) )
        {
            nm2 = tp->CheckSysMsgID();
            if ( checkSkillOtherSPCFlag != -1 )
            {
                nm2 |= 0x90000;
            }
            else
            {
                nm2 |= 0x30000;
            }
            ccAISysMsgSendP( nm2, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                             checkSkillOtherSPCFlag, 0 );
            return 0;
        }
    }
    SysMsgFromMeToMe( 0x90000, tp, 30, iid, 0 );
    if ( firstTime )
    {
        firstTime = 0;
    }
    return 1;
}
#endif

/*
================
ccAI::ChatCommandDeBuffPlz
================
*/
#ifdef NON_MATCHING // 005857c0 ChatCommandDeBuffPlz__4ccAIFv
int ccAI::ChatCommandDeBuffPlz()
{
    int i;
    int j;
    int si;
    int sid;
    int debuffSkillMax;
    short *myTbl;
    ccCondition *cd;

    if ( !( skillMask & 8 ) )
    {
        return 0;
    }
    if ( !firstTime && count % 55 != 0 )
    {
        return 0;
    }
    cd = &bodyPtr->condition;
    if ( bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead )
    {
        return 0;
    }
    if ( bodyPtr->skillID > 1 )
    {
        return 0;
    }
    if ( CheckSchedule() )
    {
        return 0;
    }
    if ( !( debuffSkillMax = CheckDebuffSkillListNum() ) && !( sid = SearchItemListByDebuff() ) )
    {
        return 0;
    }
    myTbl = spcDebuffPriorityType[debuffTableIndex[bodyPtr->base->id]];
    for ( i = 0; i < 9; i++ )
    {
        if ( myTbl[i] < 0 )
        {
            if ( myTbl[i] == -1 )
            {
                for ( j = 0; j < 6; j++ )
                {
                    if ( DebuffForUnusedEnemy( debuffSkillAbilityTable[j] ) )
                    {
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
            else if ( myTbl[i] == -2 )
            {
                si = worldman->GetFieldAttrb();
                if ( DebuffForUnusedEnemy( debuffSkillAttributeTable[si] ) )
                {
                    if ( firstTime )
                    {
                        firstTime = 0;
                    }
                    return 1;
                }
                for ( j = 0; j < 6; j++ )
                {
                    if ( j != worldman->GetFieldAttrb() )
                    {
                        if ( DebuffForUnusedEnemy( debuffSkillAttributeTable[j] ) )
                        {
                            if ( firstTime )
                            {
                                firstTime = 0;
                            }
                            return 1;
                        }
                    }
                }
            }
        }
        else if ( DebuffForUnusedEnemy( myTbl[i] ) )
        {
            if ( firstTime )
            {
                firstTime = 0;
            }
            return 1;
        }
    }
    if ( game->inBattle != 1 )
    {
        if ( strategy == 3 )
        {
            selfFlag = 1;
            skillMask = 4;
        }
        else
        {
            skillMask = 0;
        }
        if ( chatCmd == 17 )
        {
            chatCmd = -1;
            chatCmdFlag = 0;
            if ( firstTime )
            {
                firstTime = 0;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::ChatCommandBuffPlz
================
*/
#ifdef NON_MATCHING // 00585c70 ChatCommandBuffPlz__4ccAIFv
int ccAI::ChatCommandBuffPlz()
{
    int i;
    int j;
    int si;
    int sid;
    int buffSkillMax;
    int result = 0;
    short *myTbl;
    ccCondition *cd;

    if ( !( skillMask & 0x10 ) )
    {
        return result;
    }
    if ( !firstTime && count % 90 != 0 )
    {
        return 0;
    }
    cd = &bodyPtr->condition;
    if ( bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead )
    {
        return 0;
    }
    if ( bodyPtr->skillID > 1 )
    {
        return 0;
    }
    if ( CheckSchedule() )
    {
        return 0;
    }
    if ( !( buffSkillMax = CheckBuffSkillListNum() ) && !( sid = SearchItemListByBuff() ) )
    {
        return 0;
    }
    myTbl = spcBuffPriorityType[buffTableIndex[bodyPtr->base->id]];
    for ( i = 0; i < 5; i++ )
    {
        if ( myTbl[i] < 0 )
        {
            if ( myTbl[i] == -1 )
            {
                for ( j = 0; j < 6; j++ )
                {
                    if ( BuffForUnusedFellow( buffSkillAbilityTable[j] ) )
                    {
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        result = 1;
                        goto done;
                    }
                }
            }
            else if ( myTbl[i] == -2 )
            {
                si = worldman->GetFieldAttrb();
                if ( BuffForUnusedFellow( buffSkillAttributeTable[si] ) )
                {
                    if ( firstTime )
                    {
                        firstTime = 0;
                    }
                    result = 1;
                    goto done;
                }
                for ( j = 0; j < 6; j++ )
                {
                    if ( j != worldman->GetFieldAttrb() )
                    {
                        if ( BuffForUnusedFellow( buffSkillAttributeTable[j] ) )
                        {
                            if ( firstTime )
                            {
                                firstTime = 0;
                            }
                            result = 1;
                            goto done;
                        }
                    }
                }
            }
        }
        else if ( BuffForUnusedFellow( myTbl[i] ) )
        {
            if ( firstTime )
            {
                firstTime = 0;
            }
            result = 1;
            goto done;
        }
    }
done:
    if ( game->inBattle != 1 )
    {
        if ( strategy == 3 )
        {
            selfFlag = 1;
            skillMask = 4;
        }
        else
        {
            skillMask = 0;
        }
        if ( chatCmd == 18 )
        {
            chatCmd = -1;
            chatCmdFlag = 0;
            if ( firstTime )
            {
                firstTime = 0;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAI::ChatMessage
================
*/
#ifdef NON_MATCHING // 00586130 ChatMessage__4ccAIFPcPcPcPc
void ccAI::ChatMessage( char *message, char *temp, char *arg1, char *arg2 )
{
    if ( !manualSW && message )
    {
        ChatMessageModify( message, temp, arg1, arg2 );
        chatRequest = 1;
    }
}
#endif

/*
================
ccAI::ChatMessageModify
================
*/
#ifdef NON_MATCHING // 00586190 ChatMessageModify__4ccAIFPcPcPcPc
void ccAI::ChatMessageModify( char *message, char *name, char *arg1, char *arg2 )
{
    int n;
    char *mp;
    char *np;

    n = 0;
    mp = message;
    np = chatText;
    while ( *mp )
    {
        if ( *mp == '#' )
        {
            if ( mp[1] == '0' )
            {
                strcpy( np, getPartyMenberChar( 0 )->base->name );
                while ( *np )
                {
                    np++;
                    n++;
                }
                mp += 2;
            }
            else if ( mp[1] == '1' )
            {
                if ( name )
                {
                    strcpy( np, name );
                }
                else
                {
                    strcpy( np, getPartyMenberChar( 0 )->base->name );
                }
                while ( *np )
                {
                    np++;
                    n++;
                }
                mp += 2;
            }
            else if ( mp[1] == 'a' )
            {
                if ( arg1 )
                {
                    strcpy( np, arg1 );
                }
                else
                {
                    strcpy( np, " " );
                }
                while ( *np )
                {
                    np++;
                    n++;
                }
                mp += 2;
            }
            else if ( mp[1] == 'b' )
            {
                if ( arg2 )
                {
                    strcpy( np, arg2 );
                }
                else
                {
                    strcpy( np, " " );
                }
                while ( *np )
                {
                    np++;
                    n++;
                }
                mp += 2;
            }
        }
        else
        {
            *np = *mp;
            mp++;
            np++;
            n++;
        }
        if ( n >= 79 )
        {
            break;
        }
    }
    *np = 0;
}
#endif

/*
================
ccAI::ChatMessageSender
================
*/
#ifdef NON_MATCHING // 00586420 ChatMessageSender__4ccAIFv
void ccAI::ChatMessageSender()
{
    if ( !checkPartyAnnihilation() )
    {
        if ( chatRequest )
        {
            ccChat->OpenChat( GetBody(), chatText );
            chatRequest = 0;
        }
        if ( arrivalChatCnt >= 0 )
        {
            if ( arrivalChatCnt == 0 && !game->inBattle )
            {
                switch ( game->area )
                {
                case 2:
                    if ( worldman->GetFieldType() != 4 || game->dungeon )
                    {
                        break;
                    }
                case 1:
                    if ( !game->areaPrev )
                    {
                        if ( ccCheckGtHack() )
                        {
                            ChatMessageEnteredField();
                        }
                        else
                        {
                            ChatMessageEnteredField();
                        }
                    }
                    break;
                case 0:
                    ChatMessageEnteredTown();
                    break;
                }
            }
            arrivalChatCnt--;
        }
    }
}
#endif

/*
================
ccAI::AffectMessages
================
*/
#ifdef NON_MATCHING // 00586570 AffectMessages__4ccAIFiP6ccChari
void ccAI::AffectMessages( int words, ccChar *pp, int sid )
{
    switch ( words )
    {
    case 7:
    case 8:
    case 16:
        ChatMessageThanksHeal( pp, sid );
        break;
    case 20:
        ChatMessageThanksResurrect( pp );
        break;
    case 17:
        ChatMessageThanksBuff( pp );
        break;
    case 18:
        ChatMessageConditionModify( sid );
        break;
    }
}
#endif

/*
================
ccAI::AttackTarget
================
*/
#ifdef NON_MATCHING // 00586630 AttackTarget__4ccAIFP6ccChar
void ccAI::AttackTarget( ccChar *target )
{
    ccSpcChar *bp;
    float a[4];

    bp = (ccSpcChar *)bodyPtr;
    if ( !bp->condition.confusion && !bp->condition.charm )
    {
        if ( targetPtr && ( targetPtr->base->type & 0x700000f ) )
        {
            targetFlag = 0;
            if ( bp->skillID == 1 )
            {
                StopNormalAttack();
            }
            return;
        }
    }
    else if ( bp->condition.charm )
    {
        if ( targetPtr && ( targetPtr->base->type & 0xe0 ) )
        {
            targetFlag = 0;
            if ( bp->skillID == 1 )
            {
                StopNormalAttack();
            }
            return;
        }
    }
    if ( bp->partyFlag == 1 )
    {
        if ( goBackFlag )
        {
            return;
        }
        if ( !CheckBossEntry( 0 ) && game->area == 1 && distPl > 3500.0f )
        {
            goBackFlag = 1;
            ccAISysMsgDeleteDelay( 0x10013, sysMsg.GetID(), sysMsg.GetID() );
            ccAISysMsgSendP( 0x10013, -1, sysMsg.GetID(), sysMsg.GetID(), 0, 40, -1, bp );
            followSW = 1;
            targetFlag = 0;
            targetPtr = 0;
            if ( bp->CheckAction( 0 ) )
            {
                bp->targetChar = 0;
            }
            return;
        }
    }
    if ( navi.finishFlag )
    {
        FollowTarget( target );
    }
    else
    {
        FollowBeacon();
        if ( DistanceToTarget( target ) <= 150.0f )
        {
            navi.finishFlag = 1;
        }
        else if ( count % 90 == 0 )
        {
            sceVu0CopyVector( a, target->pos );
            if ( CheckGoalBeaconPos( a ) )
            {
                navi.finishFlag = 1;
            }
        }
    }
    if ( bp->base->type & 1 )
    {
        ( (ccPlayer *)bodyPtr )->Attack( target, strategy );
    }
    else if ( bp->base->type & 4 )
    {
        ( (ccFellow *)bodyPtr )->Attack( target, strategy );
    }
}
#endif

/*
================
ccAI::SearchTarget
================
*/
#ifdef NON_MATCHING // 00586a50 SearchTarget__4ccAIFii
ccChar *ccAI::SearchTarget( int targetType, int forceFlag )
{
    ccChar *rp;

    if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 )
    {
        switch ( strategy )
        {
        case 0:
        case 3:
            rp = SearchTargetNear( targetType, forceFlag );
            break;
        case 1:
            rp = getPartyMenberChar( 0 )->targetChar;
            if ( ccCheckTarget( rp ) && !rp->condition.dead )
            {
                if ( rp->GetBaseParam()->type & bodyPtr->GetBaseParam()->type )
                {
                    rp = 0;
                }
            }
            else
            {
                rp = 0;
            }
            if ( !rp )
            {
                rp = SearchTargetNear( targetType, forceFlag );
            }
            break;
        case 2:
            rp = SearchTargetNear( targetType, forceFlag );
            break;
        default:
            rp = SearchTargetNear( targetType, forceFlag );
            break;
        }
    }
    else
    {
        rp = SearchTargetNear( targetType, forceFlag );
    }
    return rp;
}
#endif

/*
================
ccAI::SearchTargetNear
================
*/
#ifdef NON_MATCHING // 00586bd0 SearchTargetNear__4ccAIFii
ccChar *ccAI::SearchTargetNear( int mask, int mode )
{
    float zOfst = 0.8f;
    ccCondition *cp;
    ccChar *ret;
    ccChar *cmnd;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    ret = 0;
    sceVu0CopyVector( s->posP0, bodyPtr->posP );
    sceVu0CopyVector( s->posW0, bodyPtr->pos );
    s->posW0[2] += zOfst * bodyPtr->GetBaseParam()->height;
    s->distm = -1.0f;
    cp = &bodyPtr->condition;
    if ( cp->charm )
    {
        if ( mask & 6 )
        {
            mask = 224;
        }
        else if ( mask & 0xe0 )
        {
            mask = 6;
        }
    }
    if ( cp->confusion )
    {
        mask = 230;
    }
    if ( mask & 6 && cmndPcRoot )
    {
        for ( cmnd = cmndPcRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( mask & cmnd->base->type && cmnd != bodyPtr && cmnd->condition.dead < 2 && ( (ccSpcChar *)cmnd )->partyFlag )
            {
                if ( game->area == 2 )
                {
                    sceVu0CopyVector( s->posWS, s->posW0 );
                    sceVu0CopyVector( s->posW1, cmnd->pos );
                    s->posW1[2] += zOfst * bodyPtr->GetBaseParam()->height;
                    if ( ccHitCheckLM( s->posWS, s->posW1, 8 ) != -1.0f )
                    {
                        continue;
                    }
                }
                sceVu0CopyVector( s->posP1, cmnd->posP );
                sceVu0SubVector( s->posP1, s->posP1, s->posP0 );
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->posP1, s->posP1 ) );
                if ( !mode && !( s->dist < param->cautionRange ) )
                {
                    continue;
                }
                if ( s->distm >= s->dist || s->distm < 0.0f )
                {
                    ret = cmnd;
                    s->distm = s->dist;
                }
            }
        }
    }
    if ( mask & 0xe0 && cmndEneRoot )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( mask & cmnd->base->type && cmnd != bodyPtr && cmnd->condition.dead < 2 )
            {
                if ( game->area == 2 )
                {
                    sceVu0CopyVector( s->posWS, s->posW0 );
                    sceVu0CopyVector( s->posW1, cmnd->pos );
                    s->posW1[2] += zOfst * bodyPtr->GetBaseParam()->height;
                    if ( ccHitCheckLM( s->posWS, s->posW1, 8 ) != -1.0f )
                    {
                        continue;
                    }
                }
                sceVu0CopyVector( s->posP1, cmnd->posP );
                sceVu0SubVector( s->posP1, s->posP1, s->posP0 );
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->posP1, s->posP1 ) );
                if ( CheckBossEntry( 0 ) || ( ( mode || s->dist < param->cautionRange ) && ( s->distm >= s->dist || s->distm < 0.0f ) ) )
                {
                    ret = cmnd;
                    s->distm = s->dist;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}
#endif

/*
================
ccAI::CountTargetInArea
================
*/
#ifdef NON_MATCHING // 00587060 CountTargetInArea__4ccAIFif
int ccAI::CountTargetInArea( int mask, float range )
{
    float zOfst = 0.8f;
    ccCondition *cp;
    ccChar *cmnd;
    ccEntryObj *cmndE;
    int result;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    sceVu0CopyVector( s->posP0, bodyPtr->posP );
    sceVu0CopyVector( s->posW0, bodyPtr->pos );
    s->posW0[2] += zOfst * bodyPtr->GetBaseParam()->height;
    cp = &bodyPtr->condition;
    if ( cp->charm )
    {
        if ( mask & 6 )
        {
            mask = 224;
        }
        else if ( mask & 0xe0 )
        {
            mask = 6;
        }
    }
    if ( cp->confusion )
    {
        mask = 230;
    }
    if ( mask & 6 && cmndPcRoot )
    {
        for ( cmnd = cmndPcRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( mask & cmnd->base->type && cmnd != bodyPtr && !cmnd->condition.dead )
            {
                if ( game->area == 2 )
                {
                    sceVu0CopyVector( s->posWS, s->posW0 );
                    sceVu0CopyVector( s->posW1, cmnd->pos );
                    s->posW1[2] += zOfst * bodyPtr->GetBaseParam()->height;
                    if ( ccHitCheckLM( s->posWS, s->posW1, 8 ) != -1.0f )
                    {
                        continue;
                    }
                }
                sceVu0CopyVector( s->posP1, cmnd->posP );
                sceVu0SubVector( s->posP1, s->posP1, s->posP0 );
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->posP1, s->posP1 ) );
                if ( s->dist <= range )
                {
                    result++;
                }
            }
        }
    }
    if ( mask & 0xe0 && g_entCtrl->enNum )
    {
        for ( cmndE = g_entCtrl->enHead; cmndE; cmndE = cmndE->next )
        {
            if ( mask & cmndE->base->type && cmndE != bodyPtr && cmndE->condition.dead < 2 )
            {
                if ( game->area == 2 )
                {
                    sceVu0CopyVector( s->posWS, s->posW0 );
                    sceVu0CopyVector( s->posW1, cmndE->pos );
                    s->posW1[2] += zOfst * bodyPtr->GetBaseParam()->height;
                    if ( ccHitCheckLM( s->posWS, s->posW1, 8 ) != -1.0f )
                    {
                        continue;
                    }
                }
                sceVu0CopyVector( s->posP1, cmndE->pos );
                ccTransPosW2P( s->posP1, s->posP1 );
                sceVu0SubVector( s->posP1, s->posP1, s->posP0 );
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->posP1, s->posP1 ) );
                if ( s->dist <= range )
                {
                    result++;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#endif

/*
================
ccAI::levelCheck
================
*/
#ifdef NON_MATCHING // 00587440 levelCheck__4ccAIFv
int ccAI::levelCheck()
{
    ccSpcChar *bp;
    int result = 0;

    bp = (ccSpcChar *)bodyPtr;
    if ( !manualSW && bp->actNum != 14 )
    {
        if ( bp->base->level < levelOld )
        {
            ccAISysMsgSendP( 0x10009, -1, bp->CheckSysMsgID(), 0xffff, 0, 30, -1, bp );
            result = -1;
        }
        else if ( levelOld < bp->base->level )
        {
            ccAISysMsgSendP( 0x1000a, -1, bp->CheckSysMsgID(), 0xffff, 0, 30, -1, bp );
            result = 1;
        }
    }
    levelOld = bp->base->level;
    return result;
}
#endif

/*
================
ccAI::SearchDebuffUnusedEnemy
================
*/
#ifdef NON_MATCHING // 00587550 SearchDebuffUnusedEnemy__4ccAIFi
ccChar *ccAI::SearchDebuffUnusedEnemy( int skill )
{
    float zOfst = 0.8f;
    ccChar *ret;
    ccChar *cmnd;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    ret = 0;
    sceVu0CopyVector( s->posP0, bodyPtr->posP );
    sceVu0CopyVector( s->posW0, bodyPtr->pos );
    s->posW0[2] += zOfst * bodyPtr->GetBaseParam()->height;
    s->distm = -1.0f;
    if ( cmndEneRoot )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( cmnd->condition.dead < 2 )
            {
                if ( game->area == 2 )
                {
                    sceVu0CopyVector( s->posWS, s->posW0 );
                    sceVu0CopyVector( s->posW1, cmnd->pos );
                    s->posW1[2] += zOfst * bodyPtr->GetBaseParam()->height;
                    if ( ccHitCheckLM( s->posWS, s->posW1, 8 ) != -1.0f )
                    {
                        continue;
                    }
                }
                if ( CheckTargetConditionBySkill( cmnd, skill ) )
                {
                    continue;
                }
                sceVu0CopyVector( s->posP1, cmnd->posP );
                sceVu0SubVector( s->posP1, s->posP1, s->posP0 );
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->posP1, s->posP1 ) );
                if ( s->dist < param->cautionRange && ( s->distm >= s->dist || s->distm < 0.0f ) )
                {
                    ret = cmnd;
                    s->distm = s->dist;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}
#endif

/*
================
ccAI::SearchBuffUnusedFellow
================
*/
#ifdef NON_MATCHING // 00587790 SearchBuffUnusedFellow__4ccAIFi
ccChar *ccAI::SearchBuffUnusedFellow( int skill )
{
    float zOfst = 0.8f;
    ccChar *ret;
    ccChar *cmnd;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    ret = 0;
    sceVu0CopyVector( s->posP0, bodyPtr->posP );
    sceVu0CopyVector( s->posW0, bodyPtr->pos );
    s->posW0[2] += zOfst * bodyPtr->GetBaseParam()->height;
    s->distm = -1.0f;
    if ( cmndPcRoot )
    {
        for ( cmnd = cmndPcRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( !cmnd->condition.dead )
            {
                if ( game->area == 2 )
                {
                    sceVu0CopyVector( s->posWS, s->posW0 );
                    sceVu0CopyVector( s->posW1, cmnd->pos );
                    s->posW1[2] += zOfst * bodyPtr->GetBaseParam()->height;
                    if ( ccHitCheckLM( s->posWS, s->posW1, 8 ) != -1.0f )
                    {
                        continue;
                    }
                }
                if ( CheckTargetConditionBySkill( cmnd, skill ) )
                {
                    continue;
                }
                sceVu0CopyVector( s->posP1, cmnd->posP );
                sceVu0SubVector( s->posP1, s->posP1, s->posP0 );
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->posP1, s->posP1 ) );
                if ( s->dist < param->cautionRange && ( s->distm >= s->dist || s->distm < 0.0f ) )
                {
                    ret = cmnd;
                    s->distm = s->dist;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}
#endif

/*
================
ccAI::CheckTarget
================
*/
#ifdef NON_MATCHING // 005879d0 CheckTarget__4ccAIFP6ccChar
int ccAI::CheckTarget( ccChar *tp )
{
    return ccCheckTarget( tp );
}
#endif

/*
================
SkillListOf
================
*/
// invented name: a character's row of the save's skill lists (retail loads the
// id and then the save before indexing, as for a helper's arguments)
static inline short *SkillListOf( ccSaveData *sd, int id )
{
    return sd->skillList[id];
}

/*
================
ccAI::CheckSkillList
================
*/
#ifdef NON_MATCHING // 00587a00 CheckSkillList__4ccAIFi
int ccAI::CheckSkillList( int skillID )
{
    short *sl = SkillListOf( saveData, bodyPtr->base->id );
    int i;

    for ( i = 0; i < 20; i++ )
    {
        if ( sl[i] == skillID )
        {
            return 1;
        }
    }
    return 0;
}
#endif

/*
================
ccAI::CheckSkillList2
================
*/
#ifdef NON_MATCHING // 00587a70 CheckSkillList2__4ccAIFii
int ccAI::CheckSkillList2( int stype, int ttype )
{
    int i;
    int result = 0;
    short *sl = SkillListOf( saveData, bodyPtr->base->id );

    for ( i = 0; i < 20; i++ )
    {
        if ( sl[i] != -1 && ccSkillCheckType( sl[i] ) == stype && ccGetSkillParam( sl[i] )->targetType & ttype )
        {
            result++;
        }
    }
    return result;
}
#endif

/*
================
ccAI::CheckBuffSkillListNum
================
*/
#ifdef NON_MATCHING // 00587b60 CheckBuffSkillListNum__4ccAIFv
int ccAI::CheckBuffSkillListNum()
{
    int i;
    int j;
    int result = 0;
    short *sl = SkillListOf( saveData, bodyPtr->base->id );

    for ( i = 0; i < 20; i++ )
    {
        j = sl[i];
        if ( j != -1 && !( j == 178 || j == 179 || j == 180 ) && ccSkillCheckType( j ) == 2 )
        {
            result++;
        }
    }
    return result;
}
#endif

/*
================
ccAI::CheckDebuffSkillListNum
================
*/
#ifdef NON_MATCHING // 00587c20 CheckDebuffSkillListNum__4ccAIFv
int ccAI::CheckDebuffSkillListNum()
{
    int i;
    int j;
    int result = 0;
    short *sl = SkillListOf( saveData, bodyPtr->base->id );

    for ( i = 0; i < 20; i++ )
    {
        j = sl[i];
        if ( j != -1 && ccSkillCheckType( j ) == -2 )
        {
            result++;
        }
    }
    return result;
}
#endif

/*
================
ccAI::CheckHealHpSkill
================
*/
#ifdef NON_MATCHING // 00587cd0 CheckHealHpSkill__4ccAIFv OPEN: 8 of 84 words, register/schedule: the skill list walk takes other registers
int ccAI::CheckHealHpSkill()
{
    int i;
    int chp;
    int result = 0;
    short *sl = SkillListOf( saveData, bodyPtr->base->id );
    int sid;
    int j = 0; // the debug info records it; nothing reads it

    for ( i = 0; i < 20; i++ )
    {
        sid = sl[i];
        if ( sid != -1 && ( sid == 150 || sid == 151 || sid == 152 || sid == 153 || sid == 154 || sid == 155 ) && ccSkillCostCheck( bodyPtr, sid ) )
        {
            switch ( sid )
            {
            case 150:
            case 153:
                chp = 150;
                break;
            case 151:
            case 154:
                chp = 400;
                break;
            case 152:
            case 155:
                chp = 9999;
                break;
            }
            if ( result < chp )
            {
                result = chp;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAI::CheckHealParty
================
*/
#ifdef NON_MATCHING // 00587e20 CheckHealParty__4ccAIFi
int ccAI::CheckHealParty( int flag )
{
    int i;
    int j = 0; // the debug info records it; nothing reads it
    int n;
    int m;
    int m2;
    int m3;
    int result;
    short *sl;
    ccChar *pp;
    ccCondition *cp;
    ccItemList *il;

    for ( i = 0, m = 0; i < 3; i++ )
    {
        pp = getPartyMenberChar( i );
        if ( pp )
        {
            cp = &pp->condition;
            if ( pp->condition.dead )
            {
                m |= 1;
            }
            if ( !pp->condition.dead && CheckNeedHealing( pp, flag ) )
            {
                m |= 2;
            }
            if ( !cp->dead && CheckConditionMinus( pp, -1 ) )
            {
                m |= 4;
            }
            if ( !cp->dead && CheckConditionMinus( pp, -2 ) )
            {
                m |= 8;
            }
        }
    }
    if ( !m )
    {
        return -2;
    }
    m2 = m;
    m3 = 0;
    sl = SkillListOf( saveData, bodyPtr->base->id );
    for ( i = 0; i < 20; i++ )
    {
        if ( sl[i] != -1 )
        {
            if ( sl[i] == 180 )
            {
                if ( ccSkillCostCheck( bodyPtr, sl[i] ) )
                {
                    m &= ~1;
                }
                else
                {
                    m3 |= 1;
                }
            }
            else if ( (unsigned int)( sl[i] - 150 ) <= 4 || sl[i] == 155 )
            {
                if ( ccSkillCostCheck( bodyPtr, sl[i] ) )
                {
                    m &= ~2;
                }
                else
                {
                    m3 |= 2;
                }
            }
            else if ( sl[i] == 178 )
            {
                if ( ccSkillCostCheck( bodyPtr, sl[i] ) )
                {
                    m &= ~4;
                }
                else
                {
                    m3 |= 4;
                }
            }
            else if ( sl[i] == 179 )
            {
                if ( ccSkillCostCheck( bodyPtr, sl[i] ) )
                {
                    m &= ~8;
                }
                else
                {
                    m3 |= 8;
                }
            }
        }
    }
    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( CheckUsableItem( il[i].category << 16 ) && il[i].id != -1 )
        {
            n = ( il[i].category << 16 ) | il[i].id;
            if ( ccGetItemParam( n )->skillID == 180 )
            {
                m &= ~1;
            }
            if ( il[i].category == 0 && ( il[i].id == 21 || il[i].id == 22 ) )
            {
                m &= ~2;
            }
            if ( ccGetSkillParam( ccGetItemParam( n )->skillID )->type & 0x40000 )
            {
                m &= ~2;
            }
            if ( ccGetItemParam( n )->skillID == 178 )
            {
                m &= ~4;
            }
            if ( ccGetItemParam( n )->skillID == 179 )
            {
                m &= ~8;
            }
        }
    }
    if ( !m )
    {
        result = 2;
    }
    else if ( m != m2 )
    {
        result = 1;
    }
    else if ( m == m2 )
    {
        if ( m3 )
        {
            result = -1;
        }
        else
        {
            result = 0;
        }
    }
    return result;
}
#endif

/*
================
ccAI::SearchHealSkill
================
*/
#ifdef NON_MATCHING // 005882a0 SearchHealSkill__4ccAIFP6ccChar
int ccAI::SearchHealSkill( ccChar *tp )
{
    short *sl;
    int m;
    int n;
    int result;
    int nhp;
    int rhp;
    int thp;
    int mhp;
    int i;

    thp = 9999;
    mhp = 0;
    n = m = -1;
    result = 0;
    nhp = tp->maxHP - tp->GetHP();
    sl = SkillListOf( saveData, bodyPtr->base->id );
    for ( i = 0; i < 20; i++ )
    {
        if ( sl[i] != -1 )
        {
            switch ( sl[i] )
            {
            case 150:
            case 153:
                rhp = 150;
                break;
            case 151:
            case 154:
                rhp = 400;
                break;
            case 152:
            case 155:
                rhp = tp->maxHP;
                break;
            default:
                rhp = 0;
                break;
            }
            if ( rhp && ccSkillCostCheck( bodyPtr, sl[i] ) )
            {
                if ( nhp <= rhp )
                {
                    if ( thp >= rhp )
                    {
                        n = sl[i];
                        thp = rhp;
                    }
                }
                else if ( rhp > mhp )
                {
                    m = sl[i];
                    mhp = rhp;
                }
            }
        }
    }
    if ( n != -1 )
    {
        result = n;
    }
    else if ( m != -1 )
    {
        result = m;
    }
    return result;
}
#endif

/*
================
ccAI::CheckUsableItem
================
*/
#ifdef NON_MATCHING // 00588480 CheckUsableItem__4ccAIFi
int ccAI::CheckUsableItem( int itemID )
{
    int result;
    int c = itemID >> 16;

    switch ( c )
    {
    case ITEM_CATEGORY10:
    case ITEM_CATEGORY11:
    case ITEM_CATEGORY12:
    case ITEM_CATEGORY13:
    case ITEM_CATEGORY14:
    case ITEM_CATEGORY_IMPORTANT:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
#endif

/*
================
ccAI::CheckItemList
================
*/
#ifdef NON_MATCHING // 005884d0 CheckItemList__4ccAIFi
int ccAI::CheckItemList( int itemID )
{
    ccItemList *il;
    int n = itemID & 0xffff;
    int c = itemID >> 16;
    int i;

    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( c == il[i].category && n == il[i].id )
        {
            return il[i].num;
        }
    }
    return 0;
}
#endif

/*
================
IsUsableItemCode
================
*/
// invented name: whether an item code's category is one of the six the party
// can use (retail builds the code's upper half before it tests it)
static inline int IsUsableItemCode( int code )
{
    switch ( code >> 16 )
    {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 1;
    default:
        return 0;
    }
}

/*
================
ccAI::CheckItemList2
================
*/
#ifdef NON_MATCHING // 00588560 CheckItemList2__4ccAIFi
int ccAI::CheckItemList2( int itype )
{
    int i;
    int sid;
    int m;
    int result;
    ccSkillParam *sp;
    ccItemParam *ip;
    ccItemList *il;

    il = saveData->GetItemList( bodyPtr->base->id );
    result = 0;
    for ( i = 0; i < 40; i++ )
    {
        if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 )
        {
            m = ( il[i].category << 16 ) | il[i].id;
            ip = ccGetItemParam( m );
            sid = ip->skillID;
            sp = sid != -1 ? ccGetSkillParam( sid ) : 0;
            switch ( itype )
            {
            case 0:
                if ( sid == 180 )
                {
                    result++;
                }
                break;
            case 1:
                if ( !il[i].category && ( il[i].id == 21 || il[i].id == 22 ) )
                {
                    result++;
                }
                break;
            case 2:
                if ( sp && sp->type & 0x40000 )
                {
                    result++;
                }
                break;
            case 3:
                if ( !il[i].category && ( il[i].id == 21 || il[i].id == 22 || il[i].id == 18 || il[i].id == 19 || il[i].id == 20 ) )
                {
                    result++;
                }
                break;
            case 4:
                if ( sid == 178 )
                {
                    result++;
                }
                break;
            case 5:
                if ( sid == 179 )
                {
                    result++;
                }
                break;
            case 6:
                if ( sp && sp->type & 0x10000 )
                {
                    result++;
                }
                break;
            case 7:
                if ( sp && sp->type & 0x20000 )
                {
                    result++;
                }
                break;
            case 8:
                if ( sp && sp->atk > 0 && sp->targetType & 0xe0 )
                {
                    result++;
                }
                break;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAI::ConsumeItemList
================
*/
#ifdef NON_MATCHING // 00588860 ConsumeItemList__4ccAIFi
int ccAI::ConsumeItemList( int itemID )
{
    ccItemList *il;
    int n;
    int i;
    int c;

    n = itemID & 0xffff;
    c = itemID >> 16;
    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( c != il[i].category || n != il[i].id )
        {
            continue;
        }
        if ( --il[i].num <= 0 )
        {
            il[i].id = -1;
            il[i].category = -1;
            il[i].num = 0;
        }
        return il[i].num;
    }
    return -1;
}
#endif

/*
================
ccAI::SearchItemListBySkill
================
*/
#ifdef NON_MATCHING // 00588920 SearchItemListBySkill__4ccAIFi
int ccAI::SearchItemListBySkill( int n )
{
    int i;
    int result;
    int m;
    ccItemList *il;

    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 && il[i].num )
        {
            result = m = ( il[i].category << 16 ) | il[i].id;
            if ( ccGetItemParam( result )->skillID == n )
            {
                return result;
            }
        }
    }
    return -1;
}
#endif

/*
================
ccAI::SearchItemListByHeal
================
*/
#ifdef NON_MATCHING // 00588a50 SearchItemListByHeal__4ccAIFi
int ccAI::SearchItemListByHeal( int n )
{
    int i;
    int m;
    int result = -1;
    ccItemList *il;

    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 && il[i].num )
        {
            m = ( il[i].category << 16 ) | il[i].id;
            if ( ccGetSkillParam( ccGetItemParam( m )->skillID )->type & 0x40000 )
            {
                switch ( ccGetItemParam( m )->skillID )
                {
                case 150:
                case 153:
                    if ( n <= 150 )
                    {
                        return m;
                    }
                    result = m;
                    break;
                case 151:
                case 154:
                    if ( n > 150 && n <= 400 )
                    {
                        return m;
                    }
                    result = m;
                    break;
                case 152:
                case 155:
                    if ( n > 800 )
                    {
                        return m;
                    }
                    result = m;
                    break;
                case 295:
                    if ( n > 400 && n <= 800 )
                    {
                        return m;
                    }
                    result = m;
                    break;
                }
            }
            else if ( il[i].category == 10 && ( il[i].id == 21 || il[i].id == 22 ) )
            {
                if ( n > 800 )
                {
                    return m;
                }
                result = m;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAI::SearchItemListByBuff
================
*/
#ifdef NON_MATCHING // 00588d30 SearchItemListByBuff__4ccAIFv
int ccAI::SearchItemListByBuff()
{
    int i;
    int s;
    int m;
    ccItemList *il;

    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 && il[i].num )
        {
            m = ( il[i].category << 16 ) | il[i].id;
            s = ccGetItemParam( m )->skillID;
            if ( ccGetSkillParam( s )->type & 0x10000 && s != 178 && s != 179 && s != 180 )
            {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::SearchItemListByDebuff
================
*/
#ifdef NON_MATCHING // 00588e90 SearchItemListByDebuff__4ccAIFv
int ccAI::SearchItemListByDebuff()
{
    int m;
    int i;
    ccItemList *il;

    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 && il[i].num )
        {
            m = ( il[i].category << 16 ) | il[i].id;
            if ( ccGetSkillParam( ccGetItemParam( m )->skillID )->type & 0x20000 )
            {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::SearchItemListByMagicAttack
================
*/
#ifdef NON_MATCHING // 00588fc0 SearchItemListByMagicAttack__4ccAIFv
int ccAI::SearchItemListByMagicAttack()
{
    int m;
    int i;
    ccItemList *il;

    il = saveData->GetItemList( bodyPtr->base->id );
    for ( i = 0; i < 40; i++ )
    {
        if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 && il[i].num )
        {
            m = ( il[i].category << 16 ) | il[i].id;
            if ( ccSkillCheckType( ccGetSkillParam( ccGetItemParam( m )->skillID ) ) == 1 )
            {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::StopNormalAttack
================
*/
#ifdef NON_MATCHING // 005890f0 StopNormalAttack__4ccAIFv
int ccAI::StopNormalAttack()
{
    int result = bodyPtr->skillID;

    if ( result == 1 )
    {
        ccSkillRequest( bodyPtr, 0, 0 );
    }
    return result;
}
#endif

/*
================
ccAI::UseSkill
================
*/
#ifdef NON_MATCHING // 00589140 UseSkill__4ccAIFiP6ccChar
int ccAI::UseSkill( int sid, ccChar *target )
{
    int result = 0;
    ccSpcChar *bp;

    if ( sid < 0 || sid >= 304 )
    {
        return 0;
    }
    bp = (ccSpcChar *)bodyPtr;
    if ( !bp->CheckAction( 3 ) )
    {
        return -1;
    }
    if ( target && ccCheckTarget( target ) )
    {
        if ( target->condition.dead == 0 )
        {
            if ( !( bp->base->type & 1 ) && bp->base->type & 4 )
            {
                result = ( (ccFellow *)bodyPtr )->UseSkill( sid, target );
                if ( result == -1 )
                {
                    FollowTarget( target );
                }
                else if ( result == 1 && chatCmd == 5 )
                {
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            goto done;
        }
        else if ( sid == 180 && target->condition.dead != 0 && target->condition.dead != 5 )
        {
            if ( !( bp->base->type & 1 ) && bp->base->type & 4 )
            {
                result = ( (ccFellow *)bodyPtr )->UseSkill( sid, target );
                if ( result == -1 )
                {
                    FollowTarget( target );
                }
                else if ( result == 1 && chatCmd == 5 )
                {
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            goto done;
        }
    }
    if ( chatCmd != -1 )
    {
        chatCmd = -1;
        chatCmdFlag = 0;
        if ( strategyCMD == 5 )
        {
            ChangeStrategyCMD( strategyCMD );
        }
    }
    targetFlag = 0;
    targetPtr = 0;
    if ( bp->CheckAction( 0 ) )
    {
        bp->targetChar = 0;
    }
done:
    return result;
}
#endif

/*
================
ccAI::UseItem
================
*/
#ifdef NON_MATCHING // 00589410 UseItem__4ccAIFiP6ccChar
int ccAI::UseItem( int iid, ccChar *target )
{
    ccCondition *cp;
    ccSpcChar *bp;
    int result = 0;
    int c;
    int i = 0; // the debug info records it; nothing reads it

    bp = (ccSpcChar *)bodyPtr;
    cp = &bp->condition;
    if ( !cp->sleep && !cp->hold && !cp->paralysis && !cp->charm && !cp->confusion )
    {
        c = iid >> 16;
        if ( IsUsableItemCode( iid ) && CheckItemList( iid ) && ccCheckTarget( target ) &&
             ( target->condition.dead <= 1 || ( target->condition.dead && ccGetItemParam( iid )->skillID == 180 ) ) )
        {
            ccUseItemRequest( bodyPtr, target, iid, 0 );
            ConsumeItemList( iid );
            if ( chatCmd == 99 )
            {
                chatCmd = -1;
                chatCmdFlag = 0;
            }
            switch ( c )
            {
            case 10:
                switch ( iid & 0xffff )
                {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    break;
                default:
                    result = 1;
                    break;
                }
                break;
            case 11:
                result = 1;
                break;
            case 13:
            case 14:
            case 15:
                break;
            default:
                result = 1;
                break;
            }
            goto done;
        }
    }
    if ( chatCmd != -1 )
    {
        chatCmd = -1;
        chatCmdFlag = 0;
    }
    targetFlag = 0;
    targetPtr = 0;
    if ( bp->CheckAction( 0 ) )
    {
        bp->targetChar = 0;
    }
done:
    return result;
}
#endif

/*
================
ccAI::ChangeMode
================
*/
#ifdef NON_MATCHING // 00589740 ChangeMode__4ccAIFii
void ccAI::ChangeMode( int n, int f )
{
    int i;

    if ( mode == n )
    {
        return;
    }
    if ( !f )
    {
        i = sysMsg.id;
        if ( i == -1 )
        {
            return;
        }
        ccAISysMsgSend( n | 0xc0000, mode, i, i, 0, 0 );
    }
    modeOld = mode;
    mode = n;
    if ( n == 3 )
    {
        battleFlag = 1;
        attackCycle = 0;
    }
    else if ( n == 1 )
    {
        battleFlag = -1;
    }
}
#endif

/*
================
ccAI::CheckNeedHealing
================
*/
#ifdef NON_MATCHING // 00589820 CheckNeedHealing__4ccAIFP6ccChari OPEN: 4 of 58 words, register/schedule: the heal limit (maxHP scaled by healRate) takes other registers
int ccAI::CheckNeedHealing( ccChar *tp, int flag )
{
    ccCondition *cd;
    int n;
    int result = 0;

    if ( !tp )
    {
        tp = bodyPtr;
    }
    cd = &tp->condition;
    if ( cd->dead != 0 && cd->dead != 5 )
    {
        return 0;
    }
    if ( flag || game->inBattle != 1 || ( strategy == 3 && bodyPtr == tp ) )
    {
        n = tp->maxHP;
    }
    else
    {
        n = tp->maxHP;
        n = spcAIParam[bodyPtr->base->id].healRate * n / 100;
    }
    if ( tp->HP < n )
    {
        result = 1;
    }
    return result;
}
#endif

/*
================
ccAI::CheckConditionMinus
================
*/
#ifdef NON_MATCHING // 00589910 CheckConditionMinus__4ccAIFP6ccChari
int ccAI::CheckConditionMinus( ccChar *p, int n )
{
    int result = 0;
    ccAttribute *ap;
    ccBattleAbility *bp;
    ccCondition *cp;

    if ( !p )
    {
        p = bodyPtr;
    }
    cp = &p->condition;
    if ( p->condition.dead != 0 && p->condition.dead != 5 )
    {
        return 0;
    }
    if ( p->base->type & 0x60 )
    {
        bp = &( (ccEnemyParam *)p->personality )->temp.battleAbility;
        ap = &( (ccEnemyParam *)p->personality )->temp.attribute;
    }
    else if ( p->base->type & 0x80 )
    {
        bp = &( (ccBossParam *)p->personality )->temp.battleAbility;
        ap = &( (ccBossParam *)p->personality )->temp.attribute;
    }
    else if ( p->base->type & 4 )
    {
        bp = &( (ccSpcParam *)p->personality )->temp.battleAbility;
        ap = &( (ccSpcParam *)p->personality )->temp.attribute;
    }
    else
    {
        return 0;
    }
    if ( n == -1 )
    {
        if ( ap->soil < 0 )
        {
            result = 169;
        }
        if ( ap->water < 0 )
        {
            result = 170;
        }
        if ( ap->fire < 0 )
        {
            result = 171;
        }
        if ( ap->wind < 0 )
        {
            result = 172;
        }
        if ( ap->thunder < 0 )
        {
            result = 173;
        }
        if ( ap->dark < 0 )
        {
            result = 174;
        }
        if ( bp->pAtk < 0 )
        {
            result = 163;
        }
        if ( bp->pDef < 0 )
        {
            result = 164;
        }
        if ( bp->pHit < 0 )
        {
            result = 165;
        }
        if ( cp->poison )
        {
            result = 156;
        }
        if ( cp->speedValue < 1.0f )
        {
            result = 158;
        }
        if ( cp->paralysis )
        {
            result = 157;
        }
    }
    else if ( n == -2 )
    {
        if ( bp->mAtk < 0 )
        {
            result = 166;
        }
        if ( bp->mDef < 0 )
        {
            result = 167;
        }
        if ( bp->mHit < 0 )
        {
            result = 168;
        }
        if ( cp->curse )
        {
            result = 162;
        }
        if ( cp->sleep )
        {
            result = 160;
        }
        if ( cp->confusion )
        {
            result = 161;
        }
        if ( cp->charm )
        {
            result = 159;
        }
    }
    else if ( n == -3 )
    {
        if ( ap->soil < 0 )
        {
            result = 169;
        }
        if ( ap->water < 0 )
        {
            result = 170;
        }
        if ( ap->fire < 0 )
        {
            result = 171;
        }
        if ( ap->wind < 0 )
        {
            result = 172;
        }
        if ( ap->thunder < 0 )
        {
            result = 173;
        }
        if ( ap->dark < 0 )
        {
            result = 174;
        }
        if ( bp->pAtk < 0 )
        {
            result = 163;
        }
        if ( bp->pDef < 0 )
        {
            result = 164;
        }
        if ( bp->pHit < 0 )
        {
            result = 165;
        }
        if ( bp->mAtk < 0 )
        {
            result = 166;
        }
        if ( bp->mDef < 0 )
        {
            result = 167;
        }
        if ( bp->mHit < 0 )
        {
            result = 168;
        }
        if ( cp->speedValue < 1.0f )
        {
            result = 158;
        }
        if ( cp->curse )
        {
            result = 162;
        }
        if ( cp->paralysis )
        {
            result = 157;
        }
        if ( cp->sleep )
        {
            result = 160;
        }
        if ( cp->poison )
        {
            result = 156;
        }
        if ( cp->confusion )
        {
            result = 161;
        }
        if ( cp->charm )
        {
            result = 159;
        }
    }
    else
    {
        switch ( n )
        {
        case 156:
            if ( cp->poison )
            {
                result = 156;
            }
            break;
        case 157:
            if ( cp->paralysis )
            {
                result = 157;
            }
            break;
        case 158:
            if ( cp->speedValue < 1.0f )
            {
                result = 158;
            }
            break;
        case 159:
            if ( cp->charm )
            {
                result = 159;
            }
            break;
        case 160:
            if ( cp->sleep )
            {
                result = 160;
            }
            break;
        case 161:
            if ( cp->confusion )
            {
                result = 161;
            }
            break;
        case 163:
            if ( bp->pAtk < 0 )
            {
                result = 163;
            }
            break;
        case 162:
            if ( cp->curse )
            {
                result = 162;
            }
            break;
        case 164:
            if ( bp->pDef < 0 )
            {
                result = 164;
            }
            break;
        case 165:
            if ( bp->pHit < 0 )
            {
                result = 165;
            }
            break;
        case 166:
            if ( bp->mAtk < 0 )
            {
                result = 166;
            }
            break;
        case 167:
            if ( bp->mDef < 0 )
            {
                result = 167;
            }
            break;
        case 168:
            if ( bp->mHit < 0 )
            {
                result = 168;
            }
            break;
        case 169:
            if ( ap->soil < 0 )
            {
                result = 169;
            }
            break;
        case 170:
            if ( ap->water < 0 )
            {
                result = 170;
            }
            break;
        case 171:
            if ( ap->fire < 0 )
            {
                result = 171;
            }
            break;
        case 172:
            if ( ap->wind < 0 )
            {
                result = 172;
            }
            break;
        case 173:
            if ( ap->thunder < 0 )
            {
                result = 173;
            }
            break;
        case 174:
            if ( ap->dark < 0 )
            {
                result = 174;
            }
            break;
        }
    }
    return result;
}
#endif

/*
================
ccAI::CheckFrontObstacle
================
*/
#ifdef NON_MATCHING // 00589e90 CheckFrontObstacle__4ccAIFf
int ccAI::CheckFrontObstacle( float d )
{
    float dd;
    float sp[4];
    float ep[4];
    ccSpcChar *bp;

    bp = (ccSpcChar *)bodyPtr;
    sceVu0CopyVector( sp, bp->pos );
    if ( d == -999.0f )
    {
        sceVu0CopyVector( ep, bp->dirc );
    }
    else
    {
        ep[2] = d;
    }
    sp[2] += 99.0f;
    dd = bp->bodyHit.radius + 1.1f * bp->speed;
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd != -1.0f )
    {
        return 1;
    }
    return 0;
}
#endif

/*
================
ccAI::CheckFrontObstacleF
================
*/
#ifdef NON_MATCHING // 00589fe0 CheckFrontObstacleF__4ccAIFPf
int ccAI::CheckFrontObstacleF( float *goal )
{
    ccSpcChar *bp;
    float pp[4];
    float sp[4];
    float ep[4];
    float rt[4];
    char tt[6];
    float dd;
    float hh;
    float ww;
    short d;
    int result;

    result = 0;
    bp = (ccSpcChar *)bodyPtr;
    hh = bp->bodyHit.height;
    ww = CFOFP * bp->bodyHit.radius;
    sceVu0CopyVector( pp, bp->pos );
    sceVu0SubVector( sp, goal, pp );
    ccVu0ZeroVector( rt );
    d = RAD2DEG( atan2f( sp[1], sp[0] ) );
    d += 0x4000;
    rt[2] = DEG2RAD( d );
    pp[2] += hh;
    sceVu0CopyVector( sp, pp );
    dd = 1.5f * ww;
    ep[0] = dd * sinf( rt[2] );
    ep[1] = -1.0f * dd * cosf( rt[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        return result;
    }
    sceVu0CopyVector( sp, pp );
    dd = ww * sqrt( 2.0 );
    ep[2] = DEG2RAD( RAD2DEG( rt[2] ) - 0x2000 );
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        sceVu0CopyVector( sp, ep );
        sceVu0CopyVector( ep, goal );
        dd = ccHitCheckLM( sp, ep, 1 );
        if ( dd == -1.0f )
        {
            tt[0] = 0;
        }
        else
        {
            tt[0] = 1;
        }
    }
    else
    {
        tt[0] = 2;
    }
    sceVu0CopyVector( sp, pp );
    dd = ww * sqrt( 2.0 );
    ep[2] = DEG2RAD( RAD2DEG( rt[2] ) + 0x2000 );
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        sceVu0CopyVector( sp, ep );
        sceVu0CopyVector( ep, goal );
        dd = ccHitCheckLM( sp, ep, 1 );
        if ( dd == -1.0f )
        {
            tt[1] = 0;
        }
        else
        {
            tt[1] = 1;
        }
    }
    else
    {
        tt[1] = 2;
    }
    sceVu0CopyVector( sp, pp );
    dd = ww * sqrt( 5.0 );
    ep[2] = DEG2RAD( RAD2DEG( rt[2] ) - RAD2DEG( atan2( 2.0, 1.0 ) ) );
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        sceVu0CopyVector( sp, ep );
        sceVu0CopyVector( ep, goal );
        dd = ccHitCheckLM( sp, ep, 1 );
        if ( dd == -1.0f )
        {
            tt[2] = 0;
        }
        else
        {
            tt[2] = 1;
        }
    }
    else
    {
        tt[2] = 2;
    }
    sceVu0CopyVector( sp, pp );
    dd = ww * sqrt( 5.0 );
    ep[2] = DEG2RAD( RAD2DEG( rt[2] ) + RAD2DEG( atan2( 2.0, 1.0 ) ) );
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        sceVu0CopyVector( sp, ep );
        sceVu0CopyVector( ep, goal );
        dd = ccHitCheckLM( sp, ep, 1 );
        if ( dd == -1.0f )
        {
            tt[3] = 0;
        }
        else
        {
            tt[3] = 1;
        }
    }
    else
    {
        tt[3] = 2;
    }
    sceVu0CopyVector( sp, pp );
    dd = 2.0f * ww;
    ep[2] = DEG2RAD( RAD2DEG( rt[2] ) - 0x4800 );
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        sceVu0CopyVector( sp, ep );
        sceVu0CopyVector( ep, goal );
        dd = ccHitCheckLM( sp, ep, 1 );
        if ( dd == -1.0f )
        {
            tt[4] = 0;
        }
        else
        {
            tt[4] = 1;
        }
    }
    else
    {
        tt[4] = 2;
    }
    sceVu0CopyVector( sp, pp );
    dd = 2.0f * ww;
    ep[2] = DEG2RAD( RAD2DEG( rt[2] ) + 0x4800 );
    ep[0] = dd * sinf( ep[2] );
    ep[1] = -1.0f * dd * cosf( ep[2] );
    ep[2] = 0.0f;
    sceVu0AddVector( ep, ep, sp );
    ep[3] = 1.0f;
    dd = ccHitCheckLM( sp, ep, 1 );
    if ( dd == -1.0f )
    {
        sceVu0CopyVector( sp, ep );
        sceVu0CopyVector( ep, goal );
        dd = ccHitCheckLM( sp, ep, 1 );
        if ( dd == -1.0f )
        {
            tt[5] = 0;
        }
        else
        {
            tt[5] = 1;
        }
    }
    else
    {
        tt[5] = 2;
    }
    result = 1;
    if ( tt[0] != 2 )
    {
        if ( tt[1] == 0 && tt[0] != 0 )
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) + 0x2000 );
        }
        else
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) - 0x2000 );
        }
    }
    else if ( tt[1] != 2 )
    {
        if ( tt[2] == 0 && tt[1] != 0 )
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) - RAD2DEG( atan2( 2.0, 1.0 ) ) );
        }
        else
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) + 0x2000 );
        }
    }
    else if ( tt[2] != 2 )
    {
        if ( tt[3] == 0 && tt[2] != 0 )
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) + RAD2DEG( atan2( 2.0, 1.0 ) ) );
        }
        else
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) - RAD2DEG( atan2( 2.0, 1.0 ) ) );
        }
    }
    else if ( tt[3] != 2 )
    {
        if ( tt[4] == 0 && tt[3] != 0 )
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) - 0x4800 );
        }
        else
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) + RAD2DEG( atan2( 2.0, 1.0 ) ) );
        }
    }
    else if ( tt[4] != 2 )
    {
        result = 2;
        if ( tt[5] == 0 && tt[4] != 0 )
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) + 0x4800 );
        }
        else
        {
            aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) - 0x4800 );
        }
    }
    else if ( tt[5] != 2 )
    {
        result = 2;
        aiOpenDirc = DEG2RAD( RAD2DEG( rt[2] ) + 0x4800 );
    }
    else
    {
        result = -1;
    }
    return result;
}
#endif

/*
================
ccAI::SysMsgEntry
================
*/
#ifdef NON_MATCHING // 0058ae50 SysMsgEntry__4ccAIFv
void ccAI::SysMsgEntry()
{
    ccAISysMsgEntry( this, &sysMsg );
}
#endif

/*
================
ccAI::SysMsgWithdrawal
================
*/
#ifdef NON_MATCHING // 0058ae80 SysMsgWithdrawal__4ccAIFv
void ccAI::SysMsgWithdrawal()
{
    ccAISysMsgWithdrawal( sysMsg.id );
}
#endif

/*
================
ccAI::ReadSysMsg
================
*/
#ifdef NON_MATCHING // 0058aeb0 ReadSysMsg__4ccAIFv OPEN: 4 of 983 words, register/schedule: the dead fellow's name and HP against maxHP / 3 load in another order; matches with inline ccChar::GetName() and GetMaxHP() in common.h
int ccAI::ReadSysMsg()
{
    ccAISysMsg *m;
    int n;
    int of;
    int result;
    ccChar *sp;
    ccChar *tp;

    of = 0;
    result = 0;
    while ( sysMsg.msgNum )
    {
        m = &sysMsg.msgBuff[sysMsg.msgTop];
        if ( m->sender == sysMsg.id )
        {
            of = 1;
        }
        sp = ccAISysMsgCheckEntryChar( m->sender );
        switch ( m->name & 0xffff0000 )
        {
        case 0:
            switch ( m->name & 0xffff )
            {
            case 6:
                if ( ( (ccSpcChar *)bodyPtr )->partyFlag && ( (ccSpcChar *)bodyPtr )->CheckAction( 5 ) )
                {
                    ( (ccSpcChar *)bodyPtr )->actNum = 1;
                    if ( !of )
                    {
                        ccAISysMsgSend( 0x10002, -1, sysMsg.id, m->sender, 0, 0 );
                    }
                }
                break;
            case 7:
                if ( ( (ccSpcChar *)bodyPtr )->partyFlag )
                {
                    ( (ccSpcChar *)bodyPtr )->TransferOut();
                    if ( !of )
                    {
                        ccAISysMsgSend( 0x10002, -1, sysMsg.id, m->sender, 0, 0 );
                    }
                }
                break;
            case 23:
            case 24:
                break;
            }
            break;
        case 0x10000:
            if ( !ocarinaUseFlag )
            {
                switch ( m->name & 0xffff )
                {
                case 1:
                    ccAISysMsgSend( 0x10003, -1, sysMsg.id, m->sender, 0, 0 );
                    break;
                case 4:
                    if ( mode == 1 || mode == 2 )
                    {
                        if ( !of )
                        {
                            ChangeMode( 5, 0 );
                            if ( !navi.finishFlag )
                            {
                                navi.finishFlag = 1;
                            }
                            ccAISysMsgSend( 0x10002, -1, sysMsg.id, m->sender, 0, 0 );
                        }
                    }
                    else
                    {
                        ccAISysMsgSend( 0x10003, -1, sysMsg.id, m->sender, 0, 0 );
                    }
                    break;
                case 9:
                    if ( of )
                    {
                        ChatMessageLevelDown();
                    }
                    break;
                case 10:
                    if ( of )
                    {
                        ChatMessageLevelUp();
                    }
                    else
                    {
                        ccAISysMsgSendP( 0x1000b, -1, sysMsg.id, sysMsg.id, 0, 15, -1, m->pointer );
                    }
                    break;
                case 11:
                    ChatMessageGratsLevelUp( (ccChar *)m->pointer );
                    break;
                case 12:
                    if ( of )
                    {
                        ccAISysMsgDeleteDelay( 0x1000d, sysMsg.id, sysMsg.id );
                        ccAISysMsgSendP( 0x1000d, -1, sysMsg.id, sysMsg.id, 0, 60, -1, bodyPtr );
                    }
                    else
                    {
                        ChatMessageDeadOtherFellow( ( (ccChar *)m->pointer )->GetBaseParam()->name );
                    }
                    break;
                case 13:
                    if ( bodyPtr->condition.dead == 2 || bodyPtr->condition.dead == 3 || bodyPtr->condition.dead == 4 )
                    {
                        if ( ( rand() >> 3 ) & 1 )
                        {
                            ChatMessageGhostCondition();
                        }
                        ccAISysMsgSendP( 0x1000d, -1, sysMsg.id, sysMsg.id, 0, 90, -1, bodyPtr );
                    }
                    break;
                case 14:
                    ChatMessageQuitPucciguso();
                    break;
                case 15:
                    if ( !of && game->inBattle != 1 )
                    {
                        ChatMessageOpenTrapBox();
                    }
                    break;
                case 16:
                    if ( !of && game->inBattle != 1 )
                    {
                        ChatMessageOpenTreasureBox();
                    }
                    break;
                case 17:
                    if ( game->inBattle != 1 )
                    {
                        ChatMessagePresentOtherFellow( (ccChar *)m->pointer );
                    }
                    break;
                case 18:
                    if ( CheckConditionMinus( bodyPtr, -3 ) )
                    {
                        if ( ( rand() >> 3 ) & 1 )
                        {
                            ChatMessageTreatmentPlz();
                        }
                        ccAISysMsgSendP( 0x10012, -1, m->sender, m->receiver, 0, 150, -1, m->pointer );
                    }
                    break;
                case 19:
                    if ( goBackFlag )
                    {
                        ChatMessageWaitPlz();
                        ccAISysMsgSendP( 0x10013, -1, m->sender, m->receiver, 0, 300, -1, m->pointer );
                    }
                    break;
                case 20:
                    if ( ( (ccSpcChar *)bodyPtr )->moveFlag )
                    {
                        if ( game->inBattle != 1 )
                        {
                            if ( goBackFlag != -1 )
                            {
                                ChatMessageWalkingTalk();
                            }
                            ccAISysMsgSendP( 0x10014, -1, m->sender, m->receiver, 0, ( rand() >> 3 ) % 3 * 11 + 300, -1,
                                             m->pointer );
                        }
                    }
                    break;
                case 21:
                    if ( game->area )
                    {
                        if ( ( (ccSpcChar *)bodyPtr )->CheckAction( 1 ) )
                        {
                            if ( game->inBattle != 1 )
                            {
                                if ( ( (ccFellow *)bodyPtr )->GetGhostFlag() == 0 )
                                {
                                    ChatMessageNeutral();
                                }
                                ccAISysMsgSendP( 0x10015, -1, m->sender, m->receiver, 0, ( rand() >> 3 ) % 3 * 11 + 500, -1,
                                                 m->pointer );
                            }
                        }
                    }
                    break;
                case 22:
                    if ( bodyPtr->maxHP / 3 > bodyPtr->GetHP() && !( CheckSkillMask() & 4 ) )
                    {
                        if ( ( (ccFellow *)bodyPtr )->GetGhostFlag() == 0 )
                        {
                            ChatMessageHealPlz();
                        }
                        ccAISysMsgSendP( 0x10016, -1, m->sender, m->receiver, 0, ( rand() >> 3 ) % 3 * 11 + 500, -1,
                                         m->pointer );
                    }
                    break;
                }
            }
            break;
        case 0x20000:
            if ( !ocarinaUseFlag )
            {
                n = m->name & 0xffff;
                tp = ccAISysMsgCheckEntryChar( n );
                result = UseSkill( SearchHealSkill( tp ), tp );
                if ( result == -1 )
                {
                    ccAISysMsgSend( m->name, m->state, m->sender, m->receiver, m->priority, 45 );
                }
                else if ( result == 1 )
                {
                    if ( sysMsg.id != n )
                    {
                        ChatMessageHealStart();
                    }
                }
                if ( chatCmd == 16 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        case 0x30000:
            if ( !ocarinaUseFlag )
            {
                n = m->name & 0xffff;
                tp = ccAISysMsgCheckEntryChar( n );
                result = UseSkill( 178, tp );
                if ( result == -1 )
                {
                    ccAISysMsgSend( m->name, m->state, m->sender, m->receiver, m->priority, 45 );
                }
                else if ( result == 1 )
                {
                    if ( sysMsg.id != n )
                    {
                        ChatMessageCureStart();
                    }
                }
                if ( chatCmd == 16 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        case 0x40000:
            if ( !ocarinaUseFlag )
            {
                n = m->name & 0xffff;
                tp = ccAISysMsgCheckEntryChar( n );
                result = UseSkill( 179, tp );
                if ( result == -1 )
                {
                    ccAISysMsgSend( m->name, m->state, m->sender, m->receiver, m->priority, 45 );
                }
                else if ( result == 1 )
                {
                    if ( sysMsg.id != n )
                    {
                        ChatMessageCureStart();
                    }
                }
                if ( chatCmd == 16 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        case 0x50000:
            if ( !ocarinaUseFlag )
            {
                n = m->name & 0xffff;
                tp = ccAISysMsgCheckEntryChar( n );
                result = UseSkill( 180, tp );
                if ( result == -1 )
                {
                    ccAISysMsgSend( m->name, m->state, m->sender, m->receiver, m->priority, 45 );
                }
                else if ( result == 1 )
                {
                    if ( sysMsg.id != n )
                    {
                        ChatMessageResurrectStart();
                    }
                }
                if ( chatCmd == 16 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        case 0x60000:
            if ( !ocarinaUseFlag )
            {
                result = UseSkill( m->param, (ccChar *)m->pointer );
                if ( result == -1 )
                {
                    ccAISysMsgSendP( m->name, m->state, m->sender, m->receiver, m->priority, 45, m->param, m->pointer );
                }
                if ( chatCmd == 18 || chatCmd == 17 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        case 0x70000:
            if ( !ocarinaUseFlag )
            {
                result = UseItem( m->param, (ccChar *)m->pointer );
                if ( chatCmd == 16 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        case 0x80000:
        case 0x90000:
        case 0xa0000:
        case 0xb0000:
            if ( !ocarinaUseFlag )
            {
                n = m->name & 0xffff;
                tp = ccAISysMsgCheckEntryChar( n );
                result = UseItem( m->param, tp );
                if ( result == 1 && sysMsg.id != n )
                {
                    switch ( m->name & 0xffff0000 )
                    {
                    case 0x80000:
                        ChatMessageHealStart();
                        break;
                    case 0x90000:
                    case 0xa0000:
                        ChatMessageCureStart();
                        break;
                    case 0xb0000:
                        ChatMessageResurrectStart();
                        break;
                    }
                }
                if ( chatCmd == 16 )
                {
                    if ( game->inBattle != 1 )
                    {
                        skillMask = 0;
                        chatCmd = -1;
                        chatCmdFlag = 0;
                    }
                }
            }
            break;
        }
        sysMsg.msgNum--;
        if ( sysMsg.msgTop == sysMsg.msgTail )
        {
            if ( ++sysMsg.msgTail >= sysMsg.msgMax )
            {
                sysMsg.msgTail = 0;
            }
        }
        if ( ++sysMsg.msgTop >= sysMsg.msgMax )
        {
            sysMsg.msgTop = 0;
        }
    }
    return result;
}
#endif

/*
================
ccAI::ReadSysMsg2
================
*/
#ifdef NON_MATCHING // 0058be10 ReadSysMsg2__4ccAIFv
int ccAI::ReadSysMsg2()
{
    ccAISysMsg *m;
    int of;
    int result = 0;
    ccChar *sp;

    while ( sysMsg.msgNum )
    {
        m = &sysMsg.msgBuff[sysMsg.msgTop];
        if ( m->sender == sysMsg.id )
        {
            of = 1;
        }
        sp = ccAISysMsgCheckEntryChar( m->sender );
        sysMsg.msgNum--;
        if ( sysMsg.msgTop == sysMsg.msgTail )
        {
            if ( ++sysMsg.msgTail >= sysMsg.msgMax )
            {
                sysMsg.msgTail = 0;
            }
        }
        if ( ++sysMsg.msgTop >= sysMsg.msgMax )
        {
            sysMsg.msgTop = 0;
        }
    }
    return result;
}
#endif

/*
================
ccAISystem::ccAISystem
================
*/
#ifdef NON_MATCHING // 0058bee0 __ct__10ccAISystemFv
ccAISystem::ccAISystem()
{
    int i;

    time = 0;
    entryNum = 0;
    nextID = 0;
    historyTop = 0;
    ocarinaUseFlag = 0;
    for ( i = 0; i < 16; i++ )
    {
        msgBuff[i].state = 0;
        msgBuff[i].name = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        msgHistory[i].name = -1;
    }
    for ( i = 0; i < 5; i++ )
    {
        entry[i] = 0;
    }
}
#endif

/*
================
ccAISystem::AddEntry
================
*/
#ifdef NON_MATCHING // 0058bfa0 AddEntry__10ccAISystemFP4ccAIP9ccAIEntry
int ccAISystem::AddEntry( ccAI *a, ccAIEntry *p )
{
    int i;
    int j;

    if ( entryNum >= 5 )
    {
        return -1;
    }
    for ( i = 0; i < 5; i++ )
    {
        if ( entry[i] == 0 )
        {
            break;
        }
    }
retry:
    for ( j = 0; j < 5; j++ )
    {
        if ( entry[j] && entry[j]->id == nextID )
        {
            nextID++;
            nextID &= 0x7fff;
            goto retry;
        }
    }
    entry[i] = p;
    p->id = nextID;
    p->msgMax = 10;
    p->msgNum = 0;
    p->msgTop = 0;
    p->msgTail = 0;
    entryAI[i] = a;
    nextID++;
    entryNum++;
    return entry[i]->id;
}
#endif

/*
================
ccAISystem::SendMessage
================
*/
#ifdef NON_MATCHING // 0058c0b0 SendMessage__10ccAISystemFP10ccAISysMsg OPEN: 9 of 239 words, register/schedule: the copy of the message takes other registers
int ccAISystem::SendMessage( ccAISysMsg *m )
{
    int i;
    int result = 0;

    if ( m->deliveryTime != time )
    {
        return -1;
    }
    if ( !GetEntryAI( m->sender ) )
    {
        m->name = -1;
        m->state = 0;
        return -1;
    }
    if ( m->priority )
    {
        if ( m->receiver == 0xffff )
        {
            for ( i = 0; i < 5; i++ )
            {
                if ( entry[i] && ccAISysMsgReceiveTop( entry[i], m ) )
                {
                    result = 1;
                }
            }
        }
        else if ( GetEntryAI( m->receiver ) )
        {
            if ( ccAISysMsgReceiveTop( entry[GetEntryIndex( m->receiver )], m ) )
            {
                result = 1;
            }
        }
    }
    else
    {
        if ( m->receiver == 0xffff )
        {
            for ( i = 0; i < 5; i++ )
            {
                if ( entry[i] && ccAISysMsgReceiveTail( entry[i], m ) )
                {
                    result = 1;
                }
            }
        }
        else if ( GetEntryAI( m->receiver ) )
        {
            if ( ccAISysMsgReceiveTail( entry[GetEntryIndex( m->receiver )], m ) )
            {
                result = 1;
            }
        }
    }
    if ( result )
    {
        msgHistory[historyTop] = *m;
        if ( ++historyTop >= 16 )
        {
            historyTop = 0;
        }
    }
    m->name = -1;
    m->state = 0;
    return result;
}
#endif

/*
================
ccAISystem::SearchHistoryMessage
================
*/
#ifdef NON_MATCHING // 0058c470 SearchHistoryMessage__10ccAISystemFUii
ccAISysMsg *ccAISystem::SearchHistoryMessage( unsigned int n, int t )
{
    int i;
    int c;
    unsigned int e;

    if ( t == -1 )
    {
        for ( i = 0; i < 16; i++ )
        {
            if ( msgHistory[i].name == n )
            {
                return &msgHistory[i];
            }
        }
    }
    else
    {
        e = time - t;
        i = historyTop - 1;
        if ( i < 0 )
        {
            i = 15;
        }
        c = 0;
        while ( msgHistory[i].deliveryTime >= e )
        {
            if ( msgHistory[i].name == n )
            {
                return &msgHistory[i];
            }
            i--;
            if ( i < 0 )
            {
                i = 15;
            }
            if ( ++c >= 16 )
            {
                break;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAISystem::SearchHistoryMessageP
================
*/
#ifdef NON_MATCHING // 0058c560 SearchHistoryMessageP__10ccAISystemFUiiiPv
ccAISysMsg *ccAISystem::SearchHistoryMessageP( unsigned int n, int p, int t, void *ptr )
{
    int i;
    int c;
    unsigned int e;

    if ( t == -1 )
    {
        for ( i = 0; i < 16; i++ )
        {
            if ( msgHistory[i].name == n && msgHistory[i].param == p && ( ptr == 0 || msgHistory[i].pointer == ptr ) )
            {
                return &msgHistory[i];
            }
        }
    }
    else
    {
        e = time - t;
        i = historyTop - 1;
        if ( i < 0 )
        {
            i = 15;
        }
        c = 0;
        while ( msgHistory[i].deliveryTime >= e )
        {
            if ( msgHistory[i].name == n && msgHistory[i].param == p && ( ptr == 0 || msgHistory[i].pointer == ptr ) )
            {
                return &msgHistory[i];
            }
            i--;
            if ( i < 0 )
            {
                i = 15;
            }
            if ( ++c >= 16 )
            {
                break;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAISystem::CalcEstimateDamage
================
*/
#ifdef NON_MATCHING // 0058c6a0 CalcEstimateDamage__10ccAISystemFP6ccChari
int ccAISystem::CalcEstimateDamage( ccChar *p, int t )
{
    int i;
    int c;
    int result = 0;
    unsigned int e;

    if ( t == -1 )
    {
        for ( i = 0; i < 16; i++ )
        {
            if ( msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p )
            {
                result += msgHistory[i].param;
            }
        }
    }
    else
    {
        e = time - t;
        i = historyTop - 1;
        if ( i < 0 )
        {
            i = 15;
        }
        c = 0;
        while ( msgHistory[i].deliveryTime >= e )
        {
            if ( msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p )
            {
                result += msgHistory[i].param;
            }
            if ( --i < 0 )
            {
                i = 15;
            }
            if ( ++c >= 16 )
            {
                break;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAISystem::DeleteDelayMessage
================
*/
#ifdef NON_MATCHING // 0058c7b0 DeleteDelayMessage__10ccAISystemFUiUsUs
int ccAISystem::DeleteDelayMessage( unsigned int n, unsigned short s, unsigned short r )
{
    int num = 0;
    int i;

    for ( i = 0; i < 16; i++ )
    {
        if ( !msgBuff[i].state )
        {
            continue;
        }
        if ( msgBuff[i].name != n )
        {
            continue;
        }
        if ( s != 0xffff && msgBuff[i].sender != s )
        {
            continue;
        }
        if ( r != 0xffff && msgBuff[i].receiver != r )
        {
            continue;
        }
        msgBuff[i].state = 0;
        num++;
    }
    return num;
}
#endif

/*
================
ccAISystem::SendQueuedMessages

Invented name: the AI thread's pass over the queued messages.
================
*/
inline void ccAISystem::SendQueuedMessages()
{
    int i;

    for ( i = 0; i < 16; i++ )
    {
        if ( msgBuff[i].state )
        {
            if ( SendMessage( &msgBuff[i] ) == 1 )
            {
                msgBuff[i].name = -1;
                msgBuff[i].state = 0;
            }
        }
    }
}

/*
================
ccThAISystem
================
*/
#ifdef NON_MATCHING // 0058c850 ccThAISystem__FPv
void ccThAISystem( void *data )
{
    ccTscb *tsm = (ccTscb *)data;

    tsm->name = "AI_SYSTEM";
    tsm->func = ccThAISystemDelete;
    tsm->tmng = 0;
    ccAISys = new ccAISystem;
    while ( 1 )
    {
        tsm->Breath( 1 );
        ccAISys->time++;
        ccAISys->SendQueuedMessages();
    }
}
#endif

/*
================
ccThAISystemDelete
================
*/
#ifdef NON_MATCHING // 0058c950 ccThAISystemDelete__FPv
void ccThAISystemDelete( void * )
{
    delete ccAISys;
}
#endif

/*
================
ccAISysMsgReceiveTop
================
*/
#ifdef NON_MATCHING // 0058c980 ccAISysMsgReceiveTop__FP9ccAIEntryP10ccAISysMsg
int ccAISysMsgReceiveTop( ccAIEntry *receiver, ccAISysMsg *message )
{
    ccAISysMsg *mp;
    int result = 0;

    if ( receiver->msgNum < receiver->msgMax )
    {
        receiver->msgNum++;
        result = 1;
    }
    else
    {
        if ( --receiver->msgTail < 0 )
        {
            receiver->msgTail = 9;
        }
    }
    if ( --receiver->msgTop < 0 )
    {
        receiver->msgTop = 9;
    }
    mp = &receiver->msgBuff[receiver->msgTop];
    *mp = *message;
    return result;
}
#endif

/*
================
ccAISysMsgReceiveTail
================
*/
#ifdef NON_MATCHING // 0058ca50 ccAISysMsgReceiveTail__FP9ccAIEntryP10ccAISysMsg
int ccAISysMsgReceiveTail( ccAIEntry *receiver, ccAISysMsg *message )
{
    ccAISysMsg *mp;
    int result = 0;

    if ( receiver->msgNum < receiver->msgMax )
    {
        receiver->msgNum++;
        if ( receiver->msgNum > 1 )
        {
            if ( ++receiver->msgTail >= 10 )
            {
                receiver->msgTail = 0;
            }
        }
        mp = &receiver->msgBuff[receiver->msgTail];
        *mp = *message;
        result = 1;
    }
    return result;
}
#endif

/*
================
ccAISysMsgSend
================
*/
#ifdef NON_MATCHING // 0058cb10 ccAISysMsgSend__FisUsUsUsUs
int ccAISysMsgSend( int name, short , unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime )
{
    ccAISysMsg *msg = ccAISys->GetFreeMessage();

    if ( msg )
    {
        msg->name = name;
        msg->param = 0;
        msg->sender = sender;
        msg->receiver = receiver;
        msg->priority = priority;
        msg->deliveryTime = ccAISys->GetTime() + delayTime;
        return ccAISys->SendMessage( msg );
    }
    return -1;
}
#endif

/*
================
ccAISysMsgSendP
================
*/
#ifdef NON_MATCHING // 0058cbe0 ccAISysMsgSendP__FisUsUsUsUsiPv
int ccAISysMsgSendP( int name, short , unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void *ptr )
{
    ccAISysMsg *msg = ccAISys->GetFreeMessage();

    if ( msg )
    {
        msg->name = name;
        msg->param = param;
        msg->pointer = ptr;
        msg->sender = sender;
        msg->receiver = receiver;
        msg->priority = priority;
        msg->deliveryTime = ccAISys->GetTime() + delayTime;
        return ccAISys->SendMessage( msg );
    }
    return -1;
}
#endif

/*
================
ccAISysMsgEntry
================
*/
#ifdef NON_MATCHING // 0058ccc0 ccAISysMsgEntry__FP4ccAIP9ccAIEntry
int ccAISysMsgEntry( ccAI *a, ccAIEntry *p )
{
    return ccAISys->AddEntry( a, p );
}
#endif

/*
================
ccAISysMsgWithdrawal
================
*/
#ifdef NON_MATCHING // 0058ccf0 ccAISysMsgWithdrawal__Fi
void ccAISysMsgWithdrawal( int id )
{
    ccAISys->DeleteEntry( id );
}
#endif

/*
================
ccAISysMsgCheckEntryChar
================
*/
#ifdef NON_MATCHING // 0058cd70 ccAISysMsgCheckEntryChar__Fi
ccChar *ccAISysMsgCheckEntryChar( int n )
{
    return ccAISys->GetEntryChar( n );
}
#endif

/*
================
ccAISysMsgDeleteDelay
================
*/
#ifdef NON_MATCHING // 0058cdd0 ccAISysMsgDeleteDelay__FUiUsUs
int ccAISysMsgDeleteDelay( unsigned int n, unsigned short s, unsigned short r )
{
    return ccAISys->DeleteDelayMessage( n, s, r );
}
#endif

/*
================
ccAI::ChatCommandExecute
================
*/
#ifdef NON_MATCHING // 0058ce10 ChatCommandExecute__4ccAIFv OPEN: 74 of 615 words, register/schedule: this and tp take each other's saved register (retail s1 and s2)
int ccAI::ChatCommandExecute()
{
    ccSpcChar *bp;
    ccCondition *cp;
    ccChar *tp;

    if ( chatCmdFlag != 2 && chatCmdFlag != 1 )
    {
        return 0;
    }
    bp = (ccSpcChar *)bodyPtr;
    cp = &bp->condition;
    if ( bp->partyFlag != 1 )
    {
        return 0;
    }
    if ( mode == 6 )
    {
        return 0;
    }
    if ( cp->confusion || cp->sleep || cp->charm || cp->hold || cp->paralysis )
    {
        return 0;
    }
    if ( goBackFlag )
    {
        return 0;
    }
    switch ( chatCmd )
    {
    case 11:
        if ( targetPtr == targetPtrCCmd && mode == 3 )
        {
            break;
        }
        if ( bp->skillID == 1 )
        {
            StopNormalAttack();
        }
        if ( !bp->skillID )
        {
            targetFlag = 1;
            targetPtr = targetPtrCCmd;
            if ( bp->CheckAction( 0 ) )
            {
                bp->targetChar = targetPtr;
            }
            ChangeMode( 3, 0 );
        }
        break;
    case 2:
    case 8:
        tp = getPartyMenberChar( 0 )->targetChar;
        if ( ccCheckTarget( tp ) && ( tp->base->type & 0xe0 ) && tp->condition.dead < 2 && targetPtr != tp )
        {
            if ( bp->skillID == 1 )
            {
                StopNormalAttack();
            }
            if ( !bp->skillID )
            {
                targetFlag = 0;
                targetPtr = 0;
            }
        }
        break;
    case 4:
    case 10:
        if ( game->inBattle == 1 )
        {
            if ( bp->skillID == 1 )
            {
                StopNormalAttack();
            }
            if ( ( !followSW || !goBackFlag ) && mode != 5 )
            {
                targetFlag = 0;
                followSW = 0;
                targetPtr = 0;
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
            if ( mode != 1 && mode != 2 && mode != 5 )
            {
                ChangeMode( 1, 0 );
            }
        }
        return 0;
    case 5:
        if ( mode != 4 )
        {
            if ( bp->skillID == 1 )
            {
                StopNormalAttack();
            }
            if ( !bp->skillID )
            {
                ChangeMode( 4, 0 );
                navi.finishFlag = 1;
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if ( bp->CheckAction( 0 ) )
                {
                    bp->targetChar = targetPtr;
                }
            }
        }
        else
        {
            if ( targetPtr != targetPtrCCmd )
            {
                navi.finishFlag = 1;
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if ( bp->CheckAction( 0 ) )
                {
                    bp->targetChar = targetPtr;
                }
            }
            if ( ccCheckTarget( targetPtr ) == 0 )
            {
                navi.finishFlag = 1;
                targetFlag = 0;
                targetPtr = 0;
                if ( bp->CheckAction( 0 ) )
                {
                    bp->targetChar = 0;
                }
                chatCmd = -1;
                chatCmdFlag = 0;
                ChangeMode( 1, 0 );
            }
        }
        break;
    case 99:
        if ( bp->skillID == 1 )
        {
            StopNormalAttack();
        }
        if ( !bp->skillID )
        {
            if ( UseItem( chatCmdItem, targetPtrCCmd ) )
            {
                if ( firstTime )
                {
                    firstTime = 0;
                }
                return 0;
            }
        }
        break;
    case 19:
        if ( !ocarinaUseFlag && eventMng->puppetShow != 1 && !ccAISys->SearchHistoryMessage( 7, 90 ) &&
             !ccAISys->GetMessageByName( 7 ) )
        {
            if ( bp->skillID == 1 )
            {
                StopNormalAttack();
            }
            if ( ccMenu->CheckMenuType() == -1 && !bp->skillID && bp->CheckAction( 0 ) )
            {
                ccUseItemRequest( bodyPtr, bodyPtr, 0xd0001, 0 );
                ConsumeItemList( 0xd0001 );
                ChatMessageUseOcarina();
                if ( !plw.pw->ai->manualSW )
                {
                    plw.pw->ManualModeAI( 0 );
                }
                ccAISysMsgSend( 6, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), -1, 0, 1 );
                ccAISysMsgSend( 7, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), -1, 0, 50 );
                ocarinaUseFlag = bodyPtr->base->id;
                chatCmd = -1;
                chatCmdFlag = 0;
                return 0;
            }
        }
        else
        {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
        break;
    }
    return 1;
}
#endif

/*
================
ccAI::ChatMessageAttackTarget
================
*/
#ifdef NON_MATCHING // 0058d7b0 ChatMessageAttackTarget__4ccAIFP6ccChar OPEN: 9 of 291 words, register/schedule: name arguments load in another order (6 words with inline GetName, GetMaxHP, GetLevel, GetHP in common.h)
int ccAI::ChatMessageAttackTarget( ccChar *tp )
{
    int result = 0;
    ccSpcChar *bp;
    int n;
    int a;

    bp = (ccSpcChar *)bodyPtr;
    if ( bp->partyFlag == 1 )
    {
        if ( tp && !( tp->base->type & 0xe0 ) )
        {
            return 0;
        }
        if ( tp && !( tp->base->type & 0xc0 ) )
        {
            n = bp->base->id;
            a = tp->CheckCharAttribute( 0 );
            if ( a != -1 && ( rand() >> 3 ) & 1 )
            {
                ChatMessageAttributeFollow( a );
                result = 4;
                return result;
            }
            if ( CountTargetInArea( 224, 1000.0f ) > 5 )
            {
                if ( n == 3 || n == 9 || n == 10 || n == 11 || n == 12 || n == 15 )
                {
                    ChatMessageALotOfEnemy();
                    result = 5;
                    return result;
                }
            }
            else if ( CountEnemySkill( (ccEnemy *)tp, 0x20000 ) &&
                      ( n == 2 || n == 5 || n == 6 || n == 9 || n == 13 || n == 14 || n == 17 ) )
            {
                ChatMessageConditionModifyEnemy();
                result = 6;
                return result;
            }
        }
        if ( !tp && !( tp = targetPtr ) )
        {
            return 0;
        }
        if ( ( rand() >> 3 ) % 3 )
        {
            if ( tp->base->level - bp->base->level > 2 )
            {
                ChatMessage( timidMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
                result = 1;
            }
            else if ( tp->base->level - bp->base->level < -2 )
            {
                ChatMessage( bullMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
                result = 2;
            }
            else
            {
                ChatMessage( dashForEnemyMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
                result = 3;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAI::MessageIndex
================
*/
#ifdef NON_MATCHING // 0058dc40 MessageIndex__4ccAIFv
int ccAI::MessageIndex()
{
    int result = bodyPtr->base->id;

    if ( result == 1 && saveData->talkNum[1] )
    {
        result = 18;
    }
    return result;
}
#endif

/*
================
ccAI::ChatMessageAccept
================
*/
#ifdef NON_MATCHING // 0058dc80 ChatMessageAccept__4ccAIFv
void ccAI::ChatMessageAccept()
{
    int n;
    int m;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 7 )
    {
        m = ( rand() >> 3 ) % 100;
        if ( m < 60 )
        {
            n = 0;
        }
        else if ( m < 90 )
        {
            n = 1;
        }
        else
        {
            n = 2;
        }
        ChatMessage( chatCmdAcceptMessages[MessageIndex()][n], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageHealStart
================
*/
#ifdef NON_MATCHING // 0058ddd0 ChatMessageHealStart__4ccAIFv
void ccAI::ChatMessageHealStart()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 7 )
    {
        ChatMessage( chatCmdHealStartMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageCureStart
================
*/
#ifdef NON_MATCHING // 0058deb0 ChatMessageCureStart__4ccAIFv
void ccAI::ChatMessageCureStart()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 7 )
    {
        ChatMessage( chatCmdCureStartMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageResurrectStart
================
*/
#ifdef NON_MATCHING // 0058df90 ChatMessageResurrectStart__4ccAIFv
void ccAI::ChatMessageResurrectStart()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 7 )
    {
        ChatMessage( chatCmdResurrectStartMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageOOM
================
*/
#ifdef NON_MATCHING // 0058e070 ChatMessageOOM__4ccAIFv
void ccAI::ChatMessageOOM()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( shortOfSpMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageCanNot
================
*/
#ifdef NON_MATCHING // 0058e130 ChatMessageCanNot__4ccAIFv
void ccAI::ChatMessageCanNot()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdNothingDenyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageNoBattleModeDeny
================
*/
#ifdef NON_MATCHING // 0058e1f0 ChatMessageNoBattleModeDeny__4ccAIFv
void ccAI::ChatMessageNoBattleModeDeny()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdNoBattleModeDenyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageGhost
================
*/
#ifdef NON_MATCHING // 0058e2b0 ChatMessageGhost__4ccAIFv
void ccAI::ChatMessageGhost()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 7 )
    {
        ChatMessage( chatCmdGhostDenyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageConditionMinus
================
*/
#ifdef NON_MATCHING // 0058e390 ChatMessageConditionMinus__4ccAIFv
void ccAI::ChatMessageConditionMinus()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( conditionRedMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageThanksHeal
================
*/
#ifdef NON_MATCHING // 0058e450 ChatMessageThanksHeal__4ccAIFP6ccChari
void ccAI::ChatMessageThanksHeal( ccChar *tp, int hp )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        if ( ( rand() >> 3 ) & 7 )
        {
            ChatMessage( thxHealMessages[MessageIndex()], tp->base->name, 0, 0 );
        }
    }
    if ( hp > bp->HP / 2 || CheckSkillMask() & 4 )
    {
        ccAISysMsgDeleteDelay( 0x10016, sysMsg.GetID(), sysMsg.GetID() );
    }
}
#endif

/*
================
ccAI::ChatMessageThanksResurrect
================
*/
#ifdef NON_MATCHING // 0058e5b0 ChatMessageThanksResurrect__4ccAIFP6ccChar
void ccAI::ChatMessageThanksResurrect( ccChar *tp )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( thxResurrectMessages[MessageIndex()], tp->base->name, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageThanksBuff
================
*/
#ifdef NON_MATCHING // 0058e680 ChatMessageThanksBuff__4ccAIFP6ccChar
void ccAI::ChatMessageThanksBuff( ccChar *tp )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( thxBuffMessages[MessageIndex()], tp->base->name, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageUseOcarina
================
*/
#ifdef NON_MATCHING // 0058e750 ChatMessageUseOcarina__4ccAIFv
void ccAI::ChatMessageUseOcarina()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdUseOcarinaMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageNoOcarinaDeny
================
*/
#ifdef NON_MATCHING // 0058e810 ChatMessageNoOcarinaDeny__4ccAIFv
void ccAI::ChatMessageNoOcarinaDeny()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdNoOcarinaDenyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageDisableOcarinaDeny
================
*/
#ifdef NON_MATCHING // 0058e8d0 ChatMessageDisableOcarinaDeny__4ccAIFv
void ccAI::ChatMessageDisableOcarinaDeny()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdDisableOcarinaDenyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageEnteredField
================
*/
#ifdef NON_MATCHING // 0058e990 ChatMessageEnteredField__4ccAIFv
void ccAI::ChatMessageEnteredField()
{
    int n;
    int m;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 7 )
    {
        m = ( rand() >> 3 ) % 100;
        if ( m < 60 )
        {
            n = 0;
        }
        else if ( m < 90 )
        {
            n = 1;
        }
        else
        {
            n = 2;
        }
        ChatMessage( enteredFieldMessages[MessageIndex()][n], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageVictory
================
*/
#ifdef NON_MATCHING // 0058eae0 ChatMessageVictory__4ccAIFv
void ccAI::ChatMessageVictory()
{
    int n;
    int m;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && !( ( rand() >> 3 ) & 3 ) )
    {
        m = ( rand() >> 3 ) % 100;
        if ( m < 60 )
        {
            n = 0;
        }
        else if ( m < 90 )
        {
            n = 1;
        }
        else
        {
            n = 2;
        }
        ChatMessage( victoryMessages[MessageIndex()][n], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageNeutral
================
*/
#ifdef NON_MATCHING // 0058ec30 ChatMessageNeutral__4ccAIFv OPEN: 12 of 530 words, register/schedule: HP against maxHP / 3, the level test and the name arguments load in another order (4 words with inline GetName, GetMaxHP, GetLevel in common.h)
void ccAI::ChatMessageNeutral()
{
    ccSpcChar *bp;
    ccSpcChar *tp;
    int i;
    int m;
    int n;
    int pn;
    int mep;
    int tep;

    if ( game->inBattle || manualSW )
    {
        return;
    }
    bp = (ccSpcChar *)bodyPtr;
    if ( !game->inBattle && bp->partyFlag == 1 )
    {
        if ( bp->GetHP() < bp->maxHP / 3 && !( CheckSkillMask() & 4 ) )
        {
            if ( !ccAISys->GetMessageByType( 0x10000, GetEntryID() ) )
            {
                ccAISysMsgSendP( 0x10016, 0, sysMsg.GetID(), sysMsg.GetID(), 0, ( ( rand() >> 3 ) % 4 ) * 11, -1, bodyPtr );
            }
        }
        else if ( bp->HP > bp->HP / 2 || CheckSkillMask() & 4 )
        {
            ccAISysMsgDeleteDelay( 0x10016, sysMsg.GetID(), sysMsg.GetID() );
        }
        if ( ( rand() >> 3 ) & 7 )
        {
            switch ( bp->base->id )
            {
            case 11:
                if ( ( rand() >> 3 ) & 1 )
                {
                    pn = getPartyMenberNum();
                    m = checkPartyMenberNum( 11 );
                    if ( pn < 3 )
                    {
                        tp = (ccSpcChar *)getPartyMenberChar( 0 );
                    }
                    else
                    {
                        i = 0;
                        do
                        {
                            n = ( rand() >> 3 ) % pn;
                            if ( ++i >= 5 )
                            {
                                goto first11;
                            }
                        } while ( m == n );
                        goto talk11;
                    first11:
                        n = 0;
                    talk11:
                        tp = (ccSpcChar *)getPartyMenberChar( n );
                    }
                    if ( bp->base->level + 1 < tp->base->level )
                    {
                        ChatMessageFellowIsHighLevel( tp->base->name );
                        if ( bp->CheckAction( 1 ) )
                        {
                            float r[4];

                            sceVu0CopyVector( r, bp->dirc );
                            r[2] = DirectionOfTarget( tp );
                            sceVu0CopyVector( bp->dirc, r );
                        }
                        return;
                    }
                }
                break;
            case 12:
                if ( ( rand() >> 3 ) & 1 )
                {
                    pn = getPartyMenberNum();
                    m = checkPartyMenberNum( 12 );
                    if ( pn < 3 )
                    {
                        tp = (ccSpcChar *)getPartyMenberChar( 0 );
                    }
                    else
                    {
                        i = 0;
                        do
                        {
                            n = ( rand() >> 3 ) % pn;
                            if ( ++i >= 5 )
                            {
                                goto first12;
                            }
                        } while ( m == n );
                        goto talk12;
                    first12:
                        n = 0;
                    talk12:
                        tp = (ccSpcChar *)getPartyMenberChar( n );
                    }
                    mep = ccGetEquipParam( ( (ccSpcParam *)bp->personality )->job, ( (ccSpcParam *)bp->personality )->equipment.weapon )->price;
                    tep = ccGetEquipParam( ( (ccSpcParam *)tp->personality )->job, ( (ccSpcParam *)tp->personality )->equipment.weapon )->price;
                    if ( mep < tep )
                    {
                        ChatMessageBetterWeapon( tp->base->name );
                        if ( bp->CheckAction( 1 ) )
                        {
                            float r[4];

                            sceVu0CopyVector( r, bp->dirc );
                            r[2] = DirectionOfTarget( tp );
                            sceVu0CopyVector( bp->dirc, r );
                        }
                        return;
                    }
                    else if ( tep < mep )
                    {
                        ChatMessageWorseWeaponMessages( tp->base->name );
                        if ( bp->CheckAction( 1 ) )
                        {
                            float r[4];

                            sceVu0CopyVector( r, bp->dirc );
                            r[2] = DirectionOfTarget( tp );
                            sceVu0CopyVector( bp->dirc, r );
                        }
                        return;
                    }
                }
                break;
            }
            m = ( rand() >> 3 ) % 100;
            if ( m < 60 )
            {
                n = 0;
            }
            else if ( m < 90 )
            {
                n = 1;
            }
            else
            {
                n = 2;
            }
            ChatMessage( neutralMessages[MessageIndex()][n], 0, 0, 0 );
        }
    }
}
#endif

/*
================
ccAI::ChatMessageHealPlz
================
*/
#ifdef NON_MATCHING // 0058f480 ChatMessageHealPlz__4ccAIFv
void ccAI::ChatMessageHealPlz()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( healPlzMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageTreatmentPlz
================
*/
#ifdef NON_MATCHING // 0058f540 ChatMessageTreatmentPlz__4ccAIFv
void ccAI::ChatMessageTreatmentPlz()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( treatmentPlzMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageResurrectPlz
================
*/
#ifdef NON_MATCHING // 0058f600 ChatMessageResurrectPlz__4ccAIFv
void ccAI::ChatMessageResurrectPlz()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( resurrectPlzMessages[MessageIndex()], 0, 0, 0 );
    }
    ccAISysMsgDeleteDelay( 0x10016, sysMsg.GetID(), sysMsg.GetID() );
}
#endif

/*
================
ccAI::ChatMessageReencounter
================
*/
#ifdef NON_MATCHING // 0058f6e0 ChatMessageReencounter__4ccAIFv
void ccAI::ChatMessageReencounter()
{
    int n;
    int m;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        m = ( rand() >> 3 ) % 100;
        if ( m < 60 )
        {
            n = 0;
        }
        else if ( m < 90 )
        {
            n = 1;
        }
        else
        {
            n = 2;
        }
        ChatMessage( reencounterMessages[MessageIndex()][n], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageEnteredTown
================
*/
#ifdef NON_MATCHING // 0058f810 ChatMessageEnteredTown__4ccAIFv
void ccAI::ChatMessageEnteredTown()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        switch ( game->server )
        {
        case 0:
            ChatMessage( arriveDeltaMessages[MessageIndex()], 0, 0, 0 );
            break;
        case 1:
            ChatMessage( arriveThetaMessages[MessageIndex()], 0, 0, 0 );
            break;
        case 2:
            ChatMessage( arriveLambdaMessages[MessageIndex()], 0, 0, 0 );
            break;
        case 3:
            ChatMessage( arriveSigmaMessages[MessageIndex()], 0, 0, 0 );
            break;
        case 4:
            ChatMessage( arriveOmegaMessages[MessageIndex()], 0, 0, 0 );
            break;
        }
    }
}
#endif

/*
================
ccAI::ChatMessageChatCmdAccept
================
*/
#ifdef NON_MATCHING // 0058fb40 ChatMessageChatCmdAccept__4ccAIFi
void ccAI::ChatMessageChatCmdAccept( int cmd )
{
    switch ( cmd )
    {
    case 4:
    case 10:
        if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 )
        {
            ChatMessage( chatCmdStandbyAcceptMessages[MessageIndex()], 0, 0, 0 );
        }
        break;
    case 17:
        if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 )
        {
            ChatMessage( chatCmdDebuffAcceptMessages[MessageIndex()], 0, 0, 0 );
        }
        break;
    case 18:
        if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 )
        {
            ChatMessage( chatCmdBuffAcceptMessages[MessageIndex()], 0, 0, 0 );
        }
        break;
    case 0:
    case 13:
    case 14:
        if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 )
        {
            switch ( chatCmd )
            {
            case 0:
                ChatMessage( chatCmdUseAllAttackSkillAcceptMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
                break;
            case 13:
                if ( ( rand() >> 3 ) & 7 )
                {
                    ChatMessage( chatCmdUsePhysicalSkillAcceptMessages[MessageIndex()], 0, 0, 0 );
                }
                break;
            case 14:
                if ( ( rand() >> 3 ) & 7 )
                {
                    ChatMessage( chatCmdUseMagicSkillAcceptMessages[MessageIndex()], 0, 0, 0 );
                }
                break;
            }
        }
        break;
    case 15:
        if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 )
        {
            ChatMessage( chatCmdNotUseSkillAcceptMessages[MessageIndex()], 0, 0, 0 );
        }
        break;
    case 16:
        ChatMessageHealPlzAccept();
        break;
    case 5:
        ChatMessageSkillAccept();
        break;
    case 11:
        ChatMessageAssignAccept();
        break;
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 12:
    default:
        if ( ( (ccSpcChar *)bodyPtr )->partyFlag == 1 && ( rand() >> 3 ) & 7 )
        {
            ChatMessage( SelectMessage( chatCmdAcceptMessages, SelectTalkRank() ), 0, 0, 0 );
        }
        break;
    }
}
#endif

/*
================
ccAI::ChatMessageDamage
================
*/
#ifdef NON_MATCHING // 005901d0 ChatMessageDamage__4ccAIFi
void ccAI::ChatMessageDamage( int dmg )
{
    int fatal;
    int max;
    int small;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( ++dmgMsgCnt > 2 )
    {
        dmgMsgCnt = 0;
    }
    if ( bp->partyFlag == 1 && !dmgMsgCnt )
    {
        max = bp->maxHP;
        fatal = max / 3;
        small = max / 100;
        if ( small <= 0 )
        {
            small = 1;
        }
        if ( dmg > fatal )
        {
            if ( ( rand() >> 3 ) & 1 )
            {
                ChatMessage( fatalDamagedMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
            }
        }
        else if ( dmg < small && max > 30 )
        {
            if ( ( rand() >> 3 ) & 1 )
            {
                ChatMessage( smallDamagedMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
            }
        }
        else if ( dmg > 9 )
        {
            if ( ( rand() >> 3 ) & 1 )
            {
                ChatMessage( damagedMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
            }
        }
    }
    max = bp->maxHP;
    if ( bp->HP - dmg < max / 3 && !( CheckSkillMask() & 4 ) )
    {
        if ( !ccAISys->GetMessageByType( 0x10000, GetEntryID() ) )
        {
            ccAISysMsgSendP( 0x10016, 0, sysMsg.GetID(), sysMsg.GetID(), 0, ( ( rand() >> 3 ) % 4 ) * 11, -1, bodyPtr );
        }
    }
    else if ( bp->HP - dmg > bp->HP / 2 || CheckSkillMask() & 4 )
    {
        ccAISysMsgDeleteDelay( 0x10016, sysMsg.GetID(), sysMsg.GetID() );
    }
}
#endif

/*
================
ccAI::ChatMessageAttack
================
*/
#ifdef NON_MATCHING // 00590790 ChatMessageAttack__4ccAIFP6ccCharii
void ccAI::ChatMessageAttack( ccChar *tp, int dmg, int sid )
{
    int atr;
    int fatal;
    int max;
    int small;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( dmg < 0 )
    {
        return;
    }
    if ( ++atkMsgCnt > 2 )
    {
        atkMsgCnt = 0;
    }
    if ( bp->partyFlag != 1 )
    {
        return;
    }
    if ( sid > 1 && ( tp->base->type & 0xe0 ) )
    {
        atr = ccSkillAttributeCheck( sid );
        if ( atr != -1 && atkMsgCnt >= 0 && dmg == 0 && tp->CheckCharAttribute( 0 ) == atr )
        {
            ChatMessageAttributeGuard( atr );
            atkMsgCnt = -3;
            return;
        }
    }
    if ( !atkMsgCnt )
    {
        max = tp->maxHP;
        fatal = max / 3;
        small = max / 100;
        if ( small <= 0 )
        {
            small = 1;
        }
        if ( dmg > fatal )
        {
            if ( ( rand() >> 3 ) & 1 )
            {
                ChatMessage( attackFatalHitMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
            }
        }
        else if ( dmg < small && max > 30 )
        {
            if ( tp->base->type & 0xc0 )
            {
                if ( !( ( rand() >> 3 ) & 3 ) )
                {
                    ChatMessage( attackSmallHitMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
                }
            }
            else
            {
                if ( ( rand() >> 3 ) & 1 )
                {
                    ChatMessage( attackSmallHitMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
                }
            }
        }
        else
        {
            if ( ( rand() >> 3 ) & 1 )
            {
                ChatMessage( attackHitMessages[MessageIndex()][( rand() >> 3 ) % 3], 0, 0, 0 );
            }
        }
    }
}
#endif

/*
================
ccAI::ChatMessageEquipOK
================
*/
#ifdef NON_MATCHING // 00590c90 ChatMessageEquipOK__4ccAIFv
void ccAI::ChatMessageEquipOK()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( changeEquipOkMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageEquipNOT
================
*/
#ifdef NON_MATCHING // 00590d50 ChatMessageEquipNOT__4ccAIFi
void ccAI::ChatMessageEquipNOT( int stat )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        if ( stat == 1 )
        {
            ChatMessage( changeEquipNotSkillMessages[MessageIndex()], 0, 0, 0 );
        }
        else
        {
            ChatMessage( changeEquipNotEtcMessages[MessageIndex()], 0, 0, 0 );
        }
    }
}
#endif

/*
================
ccAI::ChatMessageAttributeCritical
================
*/
#ifdef NON_MATCHING // 00590ea0 ChatMessageAttributeCritical__4ccAIFv
void ccAI::ChatMessageAttributeCritical()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( attributeCriticalMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageAttributeGuard
================
*/
#ifdef NON_MATCHING // 00590f60 ChatMessageAttributeGuard__4ccAIFi
void ccAI::ChatMessageAttributeGuard( int atype )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( attributeGuardMessages[MessageIndex()], 0, getAttributeStr( atype, 0 ), 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageAttributeFollow
================
*/
#ifdef NON_MATCHING // 00591040 ChatMessageAttributeFollow__4ccAIFi
void ccAI::ChatMessageAttributeFollow( int atype )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( attributeFollowMessages[MessageIndex()], 0, getAttributeStr( atype, 0 ), getAttributeStr( atype, 1 ) );
    }
}
#endif

/*
================
ccAI::ChatMessageHealPlzAccept
================
*/
#ifdef NON_MATCHING // 00591140 ChatMessageHealPlzAccept__4ccAIFv
void ccAI::ChatMessageHealPlzAccept()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdHealPlzAcceptMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageSkillAccept
================
*/
#ifdef NON_MATCHING // 00591200 ChatMessageSkillAccept__4ccAIFv
void ccAI::ChatMessageSkillAccept()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdSkillAcceptMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageAssignAccept
================
*/
#ifdef NON_MATCHING // 005912c0 ChatMessageAssignAccept__4ccAIFv
void ccAI::ChatMessageAssignAccept()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( chatCmdAssignAcceptMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageConditionModify
================
*/
#ifdef NON_MATCHING // 00591380 ChatMessageConditionModify__4ccAIFi
void ccAI::ChatMessageConditionModify( int condition )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag != 1 )
    {
        return;
    }
    switch ( condition )
    {
    case 156:
    case 162:
        ChatMessage( poisonCurseMessages[MessageIndex()], 0, 0, 0 );
        ccAISysMsgDeleteDelay( 0x10012, sysMsg.GetID(), sysMsg.GetID() );
        ccAISysMsgSendP( 0x10012, 0, sysMsg.GetID(), sysMsg.GetID(), 0, 150, -1, bp );
        break;
    case 157:
    case 160:
        ChatMessage( paralysisSleepMessages[MessageIndex()], 0, 0, 0 );
        ccAISysMsgDeleteDelay( 0x10012, sysMsg.GetID(), sysMsg.GetID() );
        ccAISysMsgSendP( 0x10012, 0, sysMsg.GetID(), sysMsg.GetID(), 0, 150, -1, bp );
        break;
    case 159:
    case 161:
        ChatMessage( charmConfusionMessages[MessageIndex()], 0, 0, 0 );
        ccAISysMsgDeleteDelay( 0x10012, sysMsg.GetID(), sysMsg.GetID() );
        ccAISysMsgSendP( 0x10012, 0, sysMsg.GetID(), sysMsg.GetID(), 0, 150, -1, bp );
        break;
    default:
        ccAISysMsgDeleteDelay( 0x10012, sysMsg.GetID(), sysMsg.GetID() );
        ccAISysMsgSendP( 0x10012, 0, sysMsg.GetID(), sysMsg.GetID(), 0, 150, -1, bp );
        break;
    }
}
#endif

/*
================
ccAI::ChatMessageWaitPlz
================
*/
#ifdef NON_MATCHING // 005918f0 ChatMessageWaitPlz__4ccAIFv
void ccAI::ChatMessageWaitPlz()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 1 )
    {
        ChatMessage( waitPlzMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageGhostCondition
================
*/
#ifdef NON_MATCHING // 005919d0 ChatMessageGhostCondition__4ccAIFv
void ccAI::ChatMessageGhostCondition()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( ghostConditionMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageLevelDown
================
*/
#ifdef NON_MATCHING // 00591a90 ChatMessageLevelDown__4ccAIFv
void ccAI::ChatMessageLevelDown()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( levelDownMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageLevelUp
================
*/
#ifdef NON_MATCHING // 00591b50 ChatMessageLevelUp__4ccAIFv
void ccAI::ChatMessageLevelUp()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( levelUpMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessagePresentOtherFellow
================
*/
#ifdef NON_MATCHING // 00591c10 ChatMessagePresentOtherFellow__4ccAIFP6ccChar
void ccAI::ChatMessagePresentOtherFellow( ccChar *tp )
{
    float r[4];
    ccSpcChar *bp;

    if ( !CheckTarget( tp ) )
    {
        return;
    }
    bp = (ccSpcChar *)bodyPtr;
    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 1 )
    {
        ChatMessage( presentOtherFellowMessages[MessageIndex()], tp->base->name, 0, 0 );
        if ( bp->CheckAction( 1 ) )
        {
            sceVu0CopyVector( r, bp->dirc );
            r[2] = DirectionOfTarget( getPartyMenberChar( 0 ) );
            sceVu0CopyVector( bp->dirc, r );
        }
    }
}
#endif

/*
================
ccAI::ChatMessageDeadOtherFellow
================
*/
#ifdef NON_MATCHING // 00591e00 ChatMessageDeadOtherFellow__4ccAIFPc
void ccAI::ChatMessageDeadOtherFellow( char *tname )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( deadOtherFellowMessages[MessageIndex()], tname, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageOpenTrapBox
================
*/
#ifdef NON_MATCHING // 00591ec0 ChatMessageOpenTrapBox__4ccAIFv
void ccAI::ChatMessageOpenTrapBox()
{
    float r[4];
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( openTrapBoxMessages[MessageIndex()], 0, 0, 0 );
        if ( bp->CheckAction( 1 ) )
        {
            sceVu0CopyVector( r, bp->dirc );
            r[2] = DirectionOfTarget( getPartyMenberChar( 0 ) );
            sceVu0CopyVector( bp->dirc, r );
        }
    }
}
#endif

/*
================
ccAI::ChatMessageQuitPucciguso
================
*/
#ifdef NON_MATCHING // 00592070 ChatMessageQuitPucciguso__4ccAIFv
void ccAI::ChatMessageQuitPucciguso()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && ( rand() >> 3 ) & 1 )
    {
        ChatMessage( quitPuccigusoMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageConditionModifyEnemy
================
*/
#ifdef NON_MATCHING // 00592150 ChatMessageConditionModifyEnemy__4ccAIFv
void ccAI::ChatMessageConditionModifyEnemy()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( conditionModifyEnemyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageOpenTreasureBox
================
*/
#ifdef NON_MATCHING // 00592210 ChatMessageOpenTreasureBox__4ccAIFv
void ccAI::ChatMessageOpenTreasureBox()
{
    float r[4];
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 && !( ( rand() >> 3 ) % 3 ) )
    {
        ChatMessage( openTreasureBoxMessages[MessageIndex()], 0, 0, 0 );
        if ( bp->CheckAction( 1 ) )
        {
            sceVu0CopyVector( r, bp->dirc );
            r[2] = DirectionOfTarget( getPartyMenberChar( 0 ) );
            sceVu0CopyVector( bp->dirc, r );
        }
    }
}
#endif

/*
================
ccAI::ChatMessageALotOfEnemy
================
*/
#ifdef NON_MATCHING // 005923f0 ChatMessageALotOfEnemy__4ccAIFv
void ccAI::ChatMessageALotOfEnemy()
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( aLotOfEnemyMessages[MessageIndex()], 0, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageBetterWeapon
================
*/
#ifdef NON_MATCHING // 005924b0 ChatMessageBetterWeapon__4ccAIFPc
void ccAI::ChatMessageBetterWeapon( char *tname )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->base->id == 12 && bp->partyFlag == 1 )
    {
        ChatMessage( betterWeaponMessages[( rand() >> 3 ) % 3], tname, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageWorseWeaponMessages
================
*/
#ifdef NON_MATCHING // 00592590 ChatMessageWorseWeaponMessages__4ccAIFPc
void ccAI::ChatMessageWorseWeaponMessages( char *tname )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->base->id == 12 && bp->partyFlag == 1 )
    {
        ChatMessage( worseWeaponMessages[( rand() >> 3 ) % 3], tname, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageFellowIsHighLevel
================
*/
#ifdef NON_MATCHING // 00592670 ChatMessageFellowIsHighLevel__4ccAIFPc
void ccAI::ChatMessageFellowIsHighLevel( char *tname )
{
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->base->id == 11 && bp->partyFlag == 1 )
    {
        ChatMessage( fellowIsHighLevelMessages[( rand() >> 3 ) % 3], tname, 0, 0 );
    }
}
#endif

/*
================
ccAI::ChatMessageGratsLevelUp
================
*/
#ifdef NON_MATCHING // 00592750 ChatMessageGratsLevelUp__4ccAIFP6ccChar
void ccAI::ChatMessageGratsLevelUp( ccChar *tp )
{
    float r[4];
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        ChatMessage( gratsLevelUpMessages[MessageIndex()], tp->base->name, 0, 0 );
        if ( bp->CheckAction( 1 ) )
        {
            sceVu0CopyVector( r, bp->dirc );
            r[2] = DirectionOfTarget( tp );
            sceVu0CopyVector( bp->dirc, r );
        }
    }
}
#endif

/*
================
ccAI::ChatMessageWalkingTalk
================
*/
#ifdef NON_MATCHING // 00592900 ChatMessageWalkingTalk__4ccAIFv OPEN: 7 of 103 words, register/schedule: the message table arguments load in another order
void ccAI::ChatMessageWalkingTalk()
{
    int i = 0;
    int tt;
    int mn;
    int pn;
    ccSpcChar *bp = (ccSpcChar *)bodyPtr;

    if ( bp->partyFlag == 1 )
    {
        pn = getPartyMenberNum();
        mn = checkPartyMenberNum( bp->base->id );
        if ( pn < 3 )
        {
            tt = 0;
        }
        else
        {
            do
            {
                tt = ( rand() >> 3 ) % pn;
                if ( ++i >= 5 )
                {
                    goto first;
                }
            } while ( tt == mn );
            goto talk;
        first:
            tt = 0;
        talk:;
        }
        ChatMessage( walkingTalkMessages[MessageIndex()][( rand() >> 3 ) % 3], getPartyMenberChar( tt )->base->name, 0, 0 );
    }
}
#endif

/*
================
ccAI::Reconnoiter
================
*/
#ifdef NON_MATCHING // 00592aa0 Reconnoiter__4ccAIFv
int ccAI::Reconnoiter()
{
    int result;
    ccSpcChar *bp;
    ccCondition *cp;
    ccChar *tt;

    result = 0;
    tt = 0;
    bp = (ccSpcChar *)bodyPtr;
    cp = &bp->condition;
    if ( bp->partyFlag == 1 )
    {
        if ( ocarinaUseFlag )
        {
            result = 0;
        }
        else if ( goBackFlag )
        {
            result = 0;
        }
        else if ( pgRideFlag == 1 )
        {
            result = 0;
        }
        else if ( strategy == 0 || bp->condition.charm || bp->condition.confusion || strategy == 3 )
        {
            tt = SearchTarget( 224, 0 );
        }
        else if ( strategy == 1 )
        {
            tt = getPartyMenberChar( 0 )->targetChar;
            if ( !ccCheckTarget( tt ) || ( tt->base->type & 0x700000f ) ||
                 ( tt->condition.dead != 0 && tt->condition.dead != 1 ) )
            {
                tt = SearchTarget( 224, 0 );
            }
        }
        else if ( strategy == 2 )
        {
            if ( mode == 1 || mode == 3 )
            {
                if ( ( (ccSpcChar *)getPartyMenberChar( 0 ) )->CheckAction( 4 ) )
                {
                    tt = 0;
                }
                else if ( ( (ccSpcChar *)getPartyMenberChar( 0 ) )->stopCnt < 15 )
                {
                    tt = 0;
                }
                else
                {
                    tt = SearchTarget( 224, 0 );
                }
            }
            else
            {
                tt = SearchTarget( 224, 0 );
            }
        }
        else if ( strategy == 4 )
        {
            if ( targetPtr != targetPtrCCmd || mode != 3 )
            {
                if ( bp->skillID == 1 )
                {
                    StopNormalAttack();
                }
                if ( !bp->skillID )
                {
                    followSW = 0;
                    targetFlag = 1;
                    targetPtr = targetPtrCCmd;
                    if ( bp->CheckAction( 0 ) )
                    {
                        bp->targetChar = targetPtr;
                    }
                    ChangeMode( 3, 0 );
                }
            }
            tt = targetPtr;
        }
    }
    else
    {
        tt = SearchTarget( 224, 0 );
    }
    if ( tt )
    {
        if ( !bp->CheckAction( 0 ) )
        {
            return 0;
        }
        if ( cp->charm || cp->confusion || !bp->partyFlag )
        {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;
            navi.finishFlag = 1;
            distTg = DistanceToTarget( tt );
            if ( mode != 3 )
            {
                ChangeMode( 3, 0 );
                result = 1;
            }
            return result;
        }
        if ( strategy == 1 )
        {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;
            navi.finishFlag = 1;
            distTg = DistanceToTarget( tt );
            if ( mode != 3 )
            {
                ChangeMode( 3, 0 );
                result = 1;
                ChatMessageAttackTarget( 0 );
            }
        }
        else if ( strategy == 3 )
        {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget( tt );
        }
        else if ( strategy == 4 )
        {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget( tt );
        }
        else
        {
            if ( DistanceToTarget( tt ) <= param->territory )
            {
                if ( mode != 3 )
                {
                    ChangeMode( 3, 0 );
                    result = 1;
                    ChatMessageAttackTarget( tt );
                }
                bp->targetChar = tt;
                targetPtr = tt;
                targetFlag = 1;
                followSW = 0;
                navi.finishFlag = 1;
                distTg = DistanceToTarget( tt );
            }
            else if ( mode == 2 && !( tt->base->type & 0xc0 ) && DistanceToTarget( tt ) > param->cautionRange )
            {
                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;
                followSW = 0;
                navi.finishFlag = 1;
                if ( mode != 1 )
                {
                    ChangeMode( 1, 0 );
                    result = 1;
                }
            }
            else
            {
                bp->targetChar = tt;
                targetPtr = tt;
                targetFlag = 1;
                followSW = 0;
                navi.finishFlag = 1;
                distTg = DistanceToTarget( tt );
                if ( tt->base->type & 0xc0 )
                {
                    if ( mode != 3 )
                    {
                        ChangeMode( 3, 0 );
                        result = 1;
                        ChatMessageAttackTarget( 0 );
                    }
                }
                else
                {
                    if ( mode != 2 )
                    {
                        ChangeMode( 2, 0 );
                        result = 1;
                    }
                }
            }
        }
    }
    else if ( mode != 1 && mode != 5 )
    {
        if ( bp->CheckAction( 0 ) )
        {
            bp->targetChar = 0;
            targetPtr = 0;
            targetFlag = 0;
            followSW = 0;
            navi.finishFlag = 1;
            if ( mode != 1 )
            {
                ChangeMode( 1, 0 );
                result = 1;
            }
        }
    }
    return result;
}
#endif

/*
================
ccAI::ChangeStrategyCMD
================
*/
#ifdef NON_MATCHING // 00593770 ChangeStrategyCMD__4ccAIFi
void ccAI::ChangeStrategyCMD( int n )
{
    strategyCMD = n;
    strategy = n;
}
#endif

/*
================
ccAI::ChangeStrategy
================
*/
#ifdef NON_MATCHING // 00593780 ChangeStrategy__4ccAIFi
void ccAI::ChangeStrategy( int n )
{
    if ( ( (ccSpcChar *)bodyPtr )->SpcListNum )
    {
        strategy = n;
    }
}
#endif

/*
================
ccAI::CheckTargetConditionBySkill
================
*/
#ifdef NON_MATCHING // 005937a0 CheckTargetConditionBySkill__4ccAIFP6ccChari
int ccAI::CheckTargetConditionBySkill( ccChar *tp, int sid )
{
    return ccCheckTargetConditionBySkill( tp, sid );
}
#endif

/*
================
ccAI::DebuffForUnusedEnemy
================
*/
#ifdef NON_MATCHING // 005937d0 DebuffForUnusedEnemy__4ccAIFi OPEN: 4 of 322 words, register/schedule: retail loads ccAISys after the message name at both history searches
int ccAI::DebuffForUnusedEnemy( int skillID )
{
    int si = 0;
    ccChar *p;
    int m = 0; // the debug info records it; nothing reads it
    int nm;
    int iid;

    if ( CheckSkillList( skillID ) && ccSkillCostCheck( bodyPtr, skillID ) )
    {
        si = 1;
    }
    iid = SearchItemListBySkill( skillID );
    if ( iid != -1 )
    {
        si = 2;
    }
    if ( si )
    {
        p = SearchDebuffUnusedEnemy( skillID );
        if ( !p )
        {
            return 0;
        }
        if ( si == 1 )
        {
            if ( ccAISys->SearchHistoryMessageP( 0x60000, skillID, 90, p ) ||
                 ccAISys->GetMessageByPointer( 0x60000, skillID, p ) )
            {
                return 0;
            }
            nm = ( (ccSpcChar *)bodyPtr )->CheckSysMsgID();
            ccAISysMsgSendP( 0x60000, -1, nm, nm, 0, 30, skillID, p );
        }
        else if ( si == 2 )
        {
            if ( ccAISys->SearchHistoryMessageP( 0x70000, iid, 180, p ) ||
                 ccAISys->GetMessageByPointer( 0x70000, iid, p ) )
            {
                return 0;
            }
            nm = ( (ccSpcChar *)bodyPtr )->CheckSysMsgID();
            ccAISysMsgSendP( 0x70000, -1, nm, nm, 0, 30, iid, p );
        }
        return 1;
    }
    return 0;
}
#endif

/*
================
ccAI::BuffForUnusedFellow
================
*/
#ifdef NON_MATCHING // 00593ce0 BuffForUnusedFellow__4ccAIFi OPEN: 4 of 322 words, register/schedule: retail loads ccAISys after the message name at both history searches
int ccAI::BuffForUnusedFellow( int skillID )
{
    int si = 0;
    ccChar *p;
    int m = 0; // the debug info records it; nothing reads it
    int nm;
    int iid;

    if ( CheckSkillList( skillID ) && ccSkillCostCheck( bodyPtr, skillID ) )
    {
        si = 1;
    }
    iid = SearchItemListBySkill( skillID );
    if ( iid != -1 )
    {
        si = 2;
    }
    if ( si )
    {
        p = SearchBuffUnusedFellow( skillID );
        if ( !p )
        {
            return 0;
        }
        if ( si == 1 )
        {
            if ( ccAISys->SearchHistoryMessageP( 0x60000, skillID, 90, p ) ||
                 ccAISys->GetMessageByPointer( 0x60000, skillID, p ) )
            {
                return 0;
            }
            nm = ( (ccSpcChar *)bodyPtr )->CheckSysMsgID();
            ccAISysMsgSendP( 0x60000, -1, nm, nm, 0, 30, skillID, p );
        }
        else if ( si == 2 )
        {
            if ( ccAISys->SearchHistoryMessageP( 0x70000, iid, 180, p ) ||
                 ccAISys->GetMessageByPointer( 0x70000, iid, p ) )
            {
                return 0;
            }
            nm = ( (ccSpcChar *)bodyPtr )->CheckSysMsgID();
            ccAISysMsgSendP( 0x70000, -1, nm, nm, 0, 30, iid, p );
        }
        return 1;
    }
    return 0;
}
#endif

/*
================
ccAI::SelectAttackSkill
================
*/
#ifdef NON_MATCHING // 005941f0 SelectAttackSkill__4ccAIFP6ccChar OPEN: 171 of 804 words, register/schedule: this, tp and rFlag take other saved registers; also the third recompute of the SP limit is folded, the last rFlag test is bgez (retail slti) and the firstTime test lacks andi
int ccAI::SelectAttackSkill( ccChar *tp )
{
    int rFlag;
    int i;
    int sid;
    SP *sp;
    short *sl;
    int result;
    int beFlag;
    ccItemList *il;
    int j;
    int k;
    int max;

    result = -1;
    rFlag = -1;
    beFlag = 0;
    SelectAttackSkillResult = -1;
    if ( !tp->base->type )
    {
        return result;
    }
    i = 0;
    sl = SkillListOf( saveData, bodyPtr->base->id );
    for ( max = 0; max < 20; max++ )
    {
        sid = sl[max];
        if ( sid != -1 && ccSkillCheckType( sid ) == 0 && ccSkillCostCheck( bodyPtr, sid ) )
        {
            i++;
        }
    }
    if ( !i )
    {
        i = 0;
        sl = SkillListOf( saveData, bodyPtr->base->id );
        for ( max = 0; max < 20; max++ )
        {
            sid = sl[max];
            if ( sid != -1 && ccSkillCheckType( sid ) == 1 && ccSkillCostCheck( bodyPtr, sid ) )
            {
                i++;
            }
        }
        if ( !i && !CheckItemList2( 8 ) )
        {
            return -1;
        }
    }
    sp = (SP *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)sp + ( ( sizeof( SP ) + 15 ) & ~15 );
    for ( i = 0; i < 4; i++ )
    {
        sp->sDmg[i] = 0;
        sp->sSP[i] = 99999;
        sp->sArea[i] = 0;
        sp->sSkill[i] = -1;
        sp->sItem[i] = -1;
    }
    sp->agDmg = 0;
    sp->agSP = 99999;
    sp->agSkill = -1;
    sp->agItem = -1;
    if ( ( rand() >> 3 ) % 100 < 22 )
    {
        rFlag = ( rand() >> 3 ) % 4 + 1;
    }
    if ( CheckBossEntry( 0 ) )
    {
        beFlag = 1;
    }
    if ( beFlag && rFlag == 4 )
    {
        rFlag = 1;
    }
    sp->tHP = tp->HP;
    sp->tHP -= ccAISys->CalcEstimateDamage( tp, 5 );
    if ( sp->tHP <= 0 )
    {
        goto end;
    }
    sp->mSP = bodyPtr->SP;
    sp->nDmg = ccSkillDamageValue( bodyPtr, tp, 1 );
    if ( sp->tHP < sp->nDmg * 3 && param->mercy && !firstTime && ( (ccSpcParam *)bodyPtr->personality )->job != 5 )
    {
        goto end;
    }
    if ( sp->mSP < bodyPtr->maxSP * param->savingSP / 100 )
    {
        if ( sp->mSP < param->savingSP * bodyPtr->maxSP / 400 )
        {
            goto items;
        }
        sp->limSP = bodyPtr->maxSP * param->savingSP / 400;
    }
    else
    {
        sp->limSP = sp->mSP;
    }
    sl = SkillListOf( saveData, bodyPtr->base->id );
    if ( CheckSkillMask() & 2 )
    {
        for ( i = 0; i < 20; i++ )
        {
            sid = sl[i];
            if ( sid != -1 && ccSkillCheckType( sid ) == 1 && !( sid == 2 || sid == 3 || sid == 4 ) && sid != 5 )
            {
                sp->cSP = ccGetSkillParam( sid )->cost;
                if ( sp->cSP <= sp->limSP )
                {
                    sp->cDmg = ccSkillDamageValue( bodyPtr, tp, sid );
                    for ( j = 0; j < 4; j++ )
                    {
                        if ( sp->cDmg >= sp->sDmg[j] )
                        {
                            if ( !sp->sDmg[j] || sp->cSP <= sp->sSP[j] )
                            {
                            insert1:
                                if ( ( (ccSpcParam *)bodyPtr->personality )->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] ||
                                     sp->tHP >= sp->cDmg || firstTime )
                                {
                                for ( k = 3; k > j; k-- )
                                {
                                    sp->sDmg[k] = sp->sDmg[k - 1];
                                    sp->sSP[k] = sp->sSP[k - 1];
                                    sp->sSkill[k] = sp->sSkill[k - 1];
                                }
                                sp->sDmg[j] = sp->cDmg;
                                sp->sSP[j] = sp->cSP;
                                sp->sSkill[j] = sid;
                                break;
                                }
                            }
                            else
                            {
                                int dmm = sp->cDmg / sp->sDmg[j];
                                int spm = sp->cSP / sp->sSP[j];

                                if ( dmm >= spm )
                                {
                                    goto insert1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ( ( (ccSpcParam *)bodyPtr->personality )->job != 5 && CheckSkillMask() & 1 )
    {
        for ( i = 0; i < 20; i++ )
        {
            sid = sl[i];
            if ( sid != -1 && ccSkillCheckType( sid ) == 0 )
            {
                sp->cSP = ccGetSkillParam( sid )->cost;
                if ( sp->cSP <= sp->limSP )
                {
                    sp->cDmg = ccSkillDamageValue( bodyPtr, tp, sid );
                    for ( j = 0; j < 4; j++ )
                    {
                        if ( sp->cDmg >= sp->sDmg[j] )
                        {
                            if ( !sp->sDmg[j] || sp->cSP <= sp->sSP[j] )
                            {
                            insert2:
                                if ( !param->mercy || sp->tHP >= sp->sDmg[j] ||
                                     sp->tHP >= sp->cDmg || firstTime )
                                {
                                for ( k = 3; k > j; k-- )
                                {
                                    sp->sDmg[k] = sp->sDmg[k - 1];
                                    sp->sSP[k] = sp->sSP[k - 1];
                                    sp->sSkill[k] = sp->sSkill[k - 1];
                                }
                                sp->sDmg[j] = sp->cDmg;
                                sp->sSP[j] = sp->cSP;
                                sp->sSkill[j] = sid;
                                break;
                                }
                            }
                            else
                            {
                                int dmm = sp->cDmg / sp->sDmg[j];
                                int spm = sp->cSP / sp->sSP[j];

                                if ( dmm >= spm )
                                {
                                    goto insert2;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
items:
    if ( CheckSkillMask() & 2 )
    {
        il = saveData->GetItemList( bodyPtr->base->id );
        for ( i = 0; i < 40; i++ )
        {
            if ( IsUsableItemCode( il[i].category << 16 ) && il[i].id != -1 )
            {
                sp->cItem = ( il[i].category << 16 ) | il[i].id;
                sid = ccGetItemParam( sp->cItem )->skillID;
                if ( ccSkillCheckType( sid ) == 1 )
                {
                    sp->cDmg = ccSkillDamageValue( bodyPtr, tp, sid );
                    for ( j = 0; j < 4; j++ )
                    {
                        if ( sp->cDmg >= sp->sDmg[j] )
                        {
                            if ( ( (ccSpcParam *)bodyPtr->personality )->job == 5 || !param->mercy ||
                                 sp->tHP >= sp->sDmg[j] || sp->cDmg <= sp->tHP )
                            {
                                for ( k = 3; k > j; k-- )
                                {
                                    sp->sDmg[k] = sp->sDmg[k - 1];
                                    sp->sSP[k] = sp->sSP[k - 1];
                                    sp->sSkill[k] = sp->sSkill[k - 1];
                                    sp->sItem[k] = sp->sItem[k - 1];
                                }
                                sp->sDmg[j] = sp->cDmg;
                                sp->sSP[k] = 0;
                                sp->sSkill[k] = sid;
                                sp->sItem[j] = sp->cItem;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if ( rFlag == 4 )
    {
        if ( sp->agSkill == -1 && sp->agItem == -1 )
        {
            rFlag = ( rand() >> 3 ) % 3 + 1;
        }
        else
        {
            if ( !sp->agSP )
            {
                sp->sw = 2;
                SelectAttackSkillResult = sp->agItem;
                result = sp->sw;
            }
            else
            {
                sp->sw = 1;
                SelectAttackSkillResult = sp->agSkill;
                result = sp->sw;
            }
            goto done;
        }
    }
    if ( rFlag != -1 )
    {
        for ( ;; )
        {
            if ( sp->sSkill[rFlag] == -1 && sp->sItem[rFlag] == -1 )
            {
                break;
            }
            if ( !sp->sSP[rFlag] )
            {
                sp->sw = 2;
                SelectAttackSkillResult = sp->sItem[rFlag];
                result = sp->sw;
            }
            else
            {
                sp->sw = 1;
                SelectAttackSkillResult = sp->sSkill[rFlag];
                result = sp->sw;
            }
            if ( !beFlag || sp->sDmg[rFlag] )
            {
                goto done;
            }
            if ( --rFlag < 0 )
            {
                result = -2;
                goto done;
            }
        }
    }
    if ( !firstTime && sp->sDmg[0] <= 0 )
    {
        result = -2;
    }
    if ( sp->sItem[0] != -1 )
    {
        sp->sw = 2;
        SelectAttackSkillResult = sp->sItem[0];
        if ( result != -2 )
        {
            result = sp->sw;
        }
    }
    else if ( sp->sSkill[0] != -1 )
    {
        sp->sw = 1;
        SelectAttackSkillResult = sp->sSkill[0];
        if ( result != -2 )
        {
            result = sp->sw;
        }
    }
    else
    {
        result = -1;
        sp->sw = 0;
    }
done:
    if ( result == -2 )
    {
        result = -1;
    }
end:
    ccSys->spadAdrs = (unsigned int)sp;
    return result;
}
#endif

/*
================
ccAI::CheckSkillMask
================
*/
#ifdef NON_MATCHING // 00594e80 CheckSkillMask__4ccAIFv
int ccAI::CheckSkillMask()
{
    return skillMask;
}
#endif

/*
================
ccSkillDamageValue
================
*/
#ifdef NON_MATCHING // 00594e90 ccSkillDamageValue__FP6ccCharP6ccChari
int ccSkillDamageValue( ccChar *cp, ccChar *tp, int sid )
{
    int dmg;
    int tt;
    int job;
    float dmgRate;
    int atr;

    dmgRate = 1.0f;
    SkillDamageValueAttributeCritical = 0;
    SkillDamageValueAttributeGuard = 0;
    if ( ccCheckTarget( tp ) == 0 || tp->condition.dead )
    {
        return 0;
    }
    if ( ( cp->base->type & 5 ) && ( tp->base->type & 0xe0 ) )
    {
        atr = ccSkillAttributeCheck( sid );
        if ( atr != -1 )
        {
            if ( tp->CheckCharAttribute( 1 ) == atr )
            {
                dmgRate = 2.0f;
                SkillDamageValueAttributeCritical = 1;
            }
            else if ( tp->CheckCharAttribute( 0 ) == atr )
            {
                SkillDamageValueAttributeGuard = 1;
            }
        }
    }
    dmg = cp->CalcBattleDamage( tp, sid, dmgRate, 0 );
    tt = ccGetSkillParam( sid )->type;
    if ( tt & 1 )
    {
        job = ( (ccSpcParam *)cp->personality )->job;
        switch ( job )
        {
        case 0:
            if ( tt & 0x400 )
            {
                dmg *= 4;
            }
            else if ( tt & 0x800 )
            {
                dmg *= 6;
            }
            else if ( tt & 0x1000 )
            {
                dmg *= 16;
            }
            break;
        case 1:
            if ( tt & 0x400 )
            {
                dmg *= 2;
            }
            else if ( tt & 0x1000 )
            {
                dmg *= 4;
            }
            break;
        case 2:
            if ( tt & 0x800 )
            {
                dmg *= 3;
            }
            else if ( tt & 0x1000 )
            {
                dmg *= 3;
            }
            break;
        case 3:
            if ( tt & 0x800 )
            {
                dmg *= 2;
            }
            break;
        case 4:
            if ( tt & 0x400 )
            {
                dmg *= 3;
            }
            else if ( tt & 0x800 )
            {
                dmg *= 4;
            }
            else if ( tt & 0x1000 )
            {
                dmg *= 2;
            }
            break;
        }
    }
    else if ( tt & 2 )
    {
        switch ( sid )
        {
        case 194:
        case 195:
        case 196:
            dmg *= sid - 192;
            break;
        case 226:
        case 227:
        case 228:
            dmg *= sid - 224;
            break;
        case 258:
        case 259:
        case 260:
            dmg *= sid - 256;
            break;
        case 274:
        case 275:
        case 276:
            dmg *= sid - 272;
            break;
        case 197:
        case 198:
        case 199:
        case 200:
        case 209:
        case 210:
        case 211:
        case 212:
        case 229:
        case 230:
        case 231:
        case 232:
        case 241:
        case 242:
        case 243:
        case 244:
        case 261:
        case 262:
        case 263:
        case 264:
            dmg *= 9;
            break;
        case 202:
        case 203:
        case 204:
            dmg *= sid - 200;
            break;
        case 218:
        case 219:
        case 220:
            dmg *= sid - 216;
            break;
        case 250:
        case 251:
        case 252:
            dmg *= sid - 248;
            break;
        case 282:
        case 283:
        case 284:
            dmg *= sid - 280;
            break;
        }
    }
    return dmg;
}
#endif

/*
================
ccAI::CheckSkillOtherSPC
================
*/
#ifdef NON_MATCHING // 00595400 CheckSkillOtherSPC__4ccAIFi
ccChar *ccAI::CheckSkillOtherSPC( int sid )
{
    ccSpcChar *tp;
    ccCondition *cd;
    int i;
    int mk;
    int myID;

    checkSkillOtherSPCFlag = -1;
    if ( getPartyMenberNum() < 3 )
    {
        return 0;
    }
    myID = checkPartyMenberNum( bodyPtr->base->id );
    for ( i = 1; i < 3; i++ )
    {
        if ( i != myID )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            if ( tp )
            {
                cd = &tp->condition;
                if ( ( tp->condition.dead == 0 || tp->condition.dead == 5 ) && !cd->hold && !cd->sleep &&
                     !cd->paralysis && !cd->charm && !cd->confusion && tp->ai->skillMask )
                {
                    switch ( ccSkillCheckType( sid ) )
                    {
                    case 0:
                        mk = 1;
                        break;
                    case 1:
                        mk = 2;
                        break;
                    case 2:
                        mk = 16;
                        break;
                    case 3:
                        mk = 4;
                        break;
                    case -2:
                        mk = 8;
                        break;
                    default:
                        continue;
                    }
                    if ( mk & tp->ai->skillMask && !tp->ai->CheckHealingSchedule() )
                    {
                        if ( tp->ai->CheckSkillList( sid ) && ccSkillCostCheck( tp, sid ) )
                        {
                            return tp;
                        }
                        checkSkillOtherSPCFlag = tp->ai->SearchItemListBySkill( sid );
                        if ( checkSkillOtherSPCFlag != -1 )
                        {
                            return tp;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::CheckHealSkillOtherSPC
================
*/
#ifdef NON_MATCHING // 005957b0 CheckHealSkillOtherSPC__4ccAIFi
ccChar *ccAI::CheckHealSkillOtherSPC( int hp )
{
    ccSpcChar *tp;
    ccCondition *cd;
    int i;
    int myID;

    checkHealSkillOtherSPCFlag = -1;
    if ( getPartyMenberNum() < 3 )
    {
        return 0;
    }
    myID = checkPartyMenberNum( bodyPtr->base->id );
    for ( i = 1; i < 3; i++ )
    {
        if ( i != myID )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            if ( tp )
            {
                cd = &tp->condition;
                if ( !tp->condition.dead && !cd->sleep && !cd->hold && !cd->paralysis && !cd->charm && !cd->confusion &&
                     tp->ai->skillMask & 4 && !tp->ai->CheckHealingSchedule() )
                {
                    if ( tp->ai->CheckHealHpSkill() > hp )
                    {
                        return tp;
                    }
                    checkHealSkillOtherSPCFlag = tp->ai->SearchItemListByHeal( hp );
                    if ( checkHealSkillOtherSPCFlag != -1 )
                    {
                        return tp;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::CheckBossEntry
================
*/
#ifdef NON_MATCHING // 00595940 CheckBossEntry__4ccAIFi OPEN: 7 of 32 words, register/schedule: the arms of the target-type choice are laid out the other way round and cmndEneRoot loads before it
ccChar *ccAI::CheckBossEntry( int n )
{
    ccChar *result = 0;
    int targetType;
    ccChar *cmndE = cmndEneRoot;

    switch ( n )
    {
    default:
        targetType = 0x80;
        break;
    case 0:
        targetType = 0xc0;
        break;
    }
    for ( ; cmndE; cmndE = cmndE->cmndLink )
    {
        if ( targetType & cmndE->base->type )
        {
            if ( !( cmndE->base->type & 0x80 ) )
            {
                ccEntryObj *ep = (ccEntryObj *)cmndE;

                if ( ep->entParam.entRoot )
                {
                    continue;
                }
            }
            result = cmndE;
            break;
        }
    }
    return result;
}
#endif

/*
================
ccAI::CheckSolution
================
*/
#ifdef NON_MATCHING // 005959c0 CheckSolution__4ccAIFiP6ccChar
int ccAI::CheckSolution( int n, ccChar *tp )
{
    int nm;
    int nm2;
    int c;

    c = tp ? ( (ccSpcChar *)tp )->CheckSysMsgID() : 0;
    switch ( n & 0xffff0000 )
    {
    case 0x20000:
    case 0x80000:
        nm = c | 0x20000;
        nm2 = c | 0x80000;
        break;
    case 0x30000:
    case 0x90000:
        nm = c | 0x30000;
        nm2 = c | 0x90000;
        break;
    case 0x40000:
    case 0xa0000:
        nm = c | 0x40000;
        nm2 = c | 0xa0000;
        break;
    case 0x50000:
    case 0xb0000:
        nm = c | 0x50000;
        nm2 = c | 0xb0000;
        break;
    default:
        return 0;
    }
    if ( ccAISys->SearchHistoryMessage( nm, 90 ) || ccAISys->GetMessageByName( nm ) ||
         ccAISys->SearchHistoryMessage( nm2, 180 ) || ccAISys->GetMessageByName( nm2 ) )
    {
        return 1;
    }
    return 0;
}
#endif

/*
================
ccAI::CheckHealingSchedule
================
*/
#ifdef NON_MATCHING // 00595bf0 CheckHealingSchedule__4ccAIFv
int ccAI::CheckHealingSchedule()
{
    unsigned short m;

    m = sysMsg.id;
    if ( ccAISys->GetMessageByType( 0x20000, m ) )
    {
        return 0x20000;
    }
    if ( ccAISys->GetMessageByType( 0x80000, m ) )
    {
        return 0x80000;
    }
    if ( ccAISys->GetMessageByType( 0x30000, m ) )
    {
        return 0x30000;
    }
    if ( ccAISys->GetMessageByType( 0x90000, m ) )
    {
        return 0x90000;
    }
    if ( ccAISys->GetMessageByType( 0x40000, m ) )
    {
        return 0x40000;
    }
    if ( ccAISys->GetMessageByType( 0xa0000, m ) )
    {
        return 0xa0000;
    }
    if ( ccAISys->GetMessageByType( 0x50000, m ) )
    {
        return 0x50000;
    }
    if ( ccAISys->GetMessageByType( 0xb0000, m ) )
    {
        return 0xb0000;
    }
    return 0;
}
#endif

/*
================
ccAI::CheckSchedule
================
*/
#ifdef NON_MATCHING // 00596040 CheckSchedule__4ccAIFv
int ccAI::CheckSchedule()
{
    int n;
    unsigned short m;

    m = sysMsg.id;
    n = CheckHealingSchedule();
    if ( n )
    {
        return n;
    }
    if ( ccAISys->GetMessageByType( 0x60000, m ) )
    {
        return 0x60000;
    }
    if ( ccAISys->GetMessageByType( 0x70000, m ) )
    {
        return 0x70000;
    }
    return 0;
}
#endif

/*
================
ccAI::SysMsgFromMeToMe
================
*/
#ifdef NON_MATCHING // 005961a0 SysMsgFromMeToMe__4ccAIFiP6ccChariiP6ccChar
int ccAI::SysMsgFromMeToMe( int n, ccChar *tp, int t, int p, ccChar *pp )
{
    int me;
    int nm;

    nm = n | ( (ccSpcChar *)tp )->CheckSysMsgID();
    me = ( (ccSpcChar *)bodyPtr )->CheckSysMsgID();
    return ccAISysMsgSendP( nm, -1, me, me, 0, t, p, pp );
}
#endif

/*
================
ccAI::ChatCommandHealPlz
================
*/
#ifdef NON_MATCHING // 005962d0 ChatCommandHealPlz__4ccAIFv
int ccAI::ChatCommandHealPlz()
{
    ccCondition *cd;
    int result = 0;

    if ( !( skillMask & 4 ) )
    {
        return result;
    }
    cd = &bodyPtr->condition;
    if ( bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead )
    {
        return result;
    }
    if ( bodyPtr->skillID > 1 )
    {
        return result;
    }
    if ( CheckHealingSchedule() )
    {
        return 0;
    }
    if ( game->inBattle == 1 )
    {
        result = HealPlzBattleMode();
    }
    else
    {
        result = HealPlzNormalMode();
    }
    if ( game->inBattle != 1 )
    {
        if ( strategy == 3 )
        {
            selfFlag = 1;
            skillMask = 4;
        }
        else
        {
            skillMask = 0;
        }
        if ( chatCmd == 16 )
        {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
    }
    if ( firstTime )
    {
        firstTime = 0;
    }
    return result;
}
#endif

/*
================
ccAI::ResurrectSPC
================
*/
#ifdef NON_MATCHING // 00596490 ResurrectSPC__4ccAIFv
int ccAI::ResurrectSPC()
{
    int i;
    int nm;
    int sid;
    int iid;
    ccSpcChar *op;
    ccSpcChar *tp;
    ccCondition *cd;

    if ( selfFlag )
    {
        return 0;
    }
    iid = SearchItemListBySkill( 180 );
    sid = CheckSkillList( 180 ) && ccSkillCostCheck( bodyPtr, 180 ) ? 1 : 0;
    if ( iid == -1 && !sid )
    {
        return 0;
    }
    for ( i = 0; i < getPartyMenberNum(); i++ )
    {
        if ( getPartyMenberID( i ) != SpcID( bodyPtr ) )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            if ( tp )
            {
                cd = &tp->condition;
                if ( tp->condition.dead != 0 && tp->condition.dead != 5 && !CheckSolution( 0x50000, tp ) )
                {
                    if ( sid == 1 )
                    {
                        SysMsgFromMeToMe( 0x50000, tp, 30, 0, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                    else if ( iid != -1 )
                    {
                        if ( game->inBattle != 1 )
                        {
                            op = (ccSpcChar *)CheckSkillOtherSPC( 180 );
                            if ( op && ( checkSkillOtherSPCFlag == -1 || ( rand() >> 3 ) & 1 ) )
                            {
                                nm = tp->CheckSysMsgID();
                                if ( checkSkillOtherSPCFlag != -1 )
                                {
                                    nm |= 0xb0000;
                                }
                                else
                                {
                                    nm |= 0x50000;
                                }
                                ccAISysMsgSendP( nm, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                                                 checkSkillOtherSPCFlag, 0 );
                                return 0;
                            }
                        }
                        SysMsgFromMeToMe( 0xb0000, tp, 30, iid, 0 );
                        if ( firstTime )
                        {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccAI::IsHPUnderRate

Invented name: HealSPC asks this of each member it may heal. A null member
means the AI's own body.
================
*/
inline int ccAI::IsHPUnderRate( ccChar *cp, float rate )
{
    int result = 0;

    if ( !cp )
    {
        cp = bodyPtr;
    }
    if ( cp->condition.dead != 0 && cp->condition.dead != 5 )
    {
        return 0;
    }
    if ( (int)( rate * cp->maxHP / 100.0f ) > cp->HP )
    {
        result = 1;
    }
    return result;
}

/*
================
ccAI::HealSPC
================
*/
#ifdef NON_MATCHING // 00596b00 HealSPC__4ccAIFP6ccCharf
int ccAI::HealSPC( ccChar *target, float rate )
{
    int i;
    int nm;
    int iid;
    int result = 0;
    int mhp;
    ccSpcChar *tp;
    ccSpcChar *cp;
    ccSpcChar *op;
    ccCondition *cd;

    mhp = 9999;
    tp = 0;
    if ( selfFlag )
    {
        target = bodyPtr;
    }
    if ( !target )
    {
        for ( i = 0; i < 3; i++ )
        {
            cp = (ccSpcChar *)getPartyMenberChar( i );
            if ( cp && cp->partyFlag > 0 )
            {
                cd = &cp->condition;
                if ( ( cp->condition.dead == 0 || cp->condition.dead == 5 ) && IsHPUnderRate( cp, rate ) &&
                     !CheckSolution( 0x20000, cp ) && cp->HP < mhp )
                {
                    mhp = cp->HP;
                    tp = cp;
                }
            }
        }
    }
    else
    {
        if ( !IsHPUnderRate( target, rate ) )
        {
            return 0;
        }
        if ( CheckSolution( 0x20000, target ) )
        {
            return 0;
        }
        tp = (ccSpcChar *)target;
    }
    if ( !tp )
    {
        return 0;
    }
    if ( CheckHealHpSkill() )
    {
        if ( !selfFlag && game->inBattle != 1 )
        {
            op = (ccSpcChar *)CheckHealSkillOtherSPC( 1 );
            if ( op && checkHealSkillOtherSPCFlag == -1 && ( rand() >> 3 ) & 1 )
            {
                nm = tp->CheckSysMsgID() | 0x20000;
                ccAISysMsgSend( nm, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30 );
                return 0;
            }
        }
        SysMsgFromMeToMe( 0x20000, tp, 30, 0, 0 );
        if ( firstTime )
        {
            firstTime = 0;
        }
        return 1;
    }
    else
    {
        iid = SearchItemListByHeal( tp->maxHP - tp->GetHP() );
        if ( iid == -1 )
        {
            return 0;
        }
        if ( !selfFlag && game->inBattle != 1 )
        {
            op = (ccSpcChar *)CheckHealSkillOtherSPC( 1 );
            if ( op && ( checkHealSkillOtherSPCFlag == -1 || ( rand() >> 3 ) ) )
            {
                nm = tp->CheckSysMsgID();
                if ( checkHealSkillOtherSPCFlag != -1 )
                {
                    nm |= 0x80000;
                }
                else
                {
                    nm |= 0x20000;
                }
                ccAISysMsgSendP( nm, -1, ( (ccSpcChar *)bodyPtr )->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30,
                                 checkHealSkillOtherSPCFlag, 0 );
                return 0;
            }
        }
        SysMsgFromMeToMe( 0x80000, tp, 30, iid, 0 );
    }
    if ( firstTime )
    {
        firstTime = 0;
    }
    return 1;
}
#endif

/*
================
ccAI::HealPlzNormalMode
================
*/
#ifdef NON_MATCHING // 005972d0 HealPlzNormalMode__4ccAIFv
int ccAI::HealPlzNormalMode()
{
    if ( CureOnlyCharmConfusionOtherSPC() )
    {
        return 1;
    }
    if ( ResurrectSPC() )
    {
        return 1;
    }
    if ( CurePoisonSPC() )
    {
        return 1;
    }
    if ( HealSPC( 0, 100.0f ) )
    {
        return 1;
    }
    if ( CureOnlyParalysisSleepOtherSPC() )
    {
        return 1;
    }
    if ( CureSPC( getPartyMenberChar( 0 ), 0 ) )
    {
        return 1;
    }
    if ( CureSPC( bodyPtr, 0 ) )
    {
        return 1;
    }
    return CureOtherSPC( 0 ) != 0;
}
#endif

/*
================
ccAI::HealPlzBattleMode
================
*/
#ifdef NON_MATCHING // 00597410 HealPlzBattleMode__4ccAIFv
int ccAI::HealPlzBattleMode()
{
    if ( ResurrectSPC() )
    {
        return 1;
    }
    if ( CureOnlyCharmConfusionOtherSPC() )
    {
        return 1;
    }
    if ( HealSPC( 0, chatCmdFlag == 2 ? 100.0f : 33.333f ) )
    {
        return 1;
    }
    if ( CureOnlyParalysisSleepOtherSPC() )
    {
        return 1;
    }
    if ( CurePoisonSPC() )
    {
        return 1;
    }
    if ( CureSPC( getPartyMenberChar( 0 ), 0 ) )
    {
        return 1;
    }
    if ( CureSPC( bodyPtr, 0 ) )
    {
        return 1;
    }
    if ( CureOtherSPC( 0 ) )
    {
        return 1;
    }
    return HealSPC( 0, 75.0f ) != 0;
}
#endif

/*
================
ccAI::CheckGoalBeaconPos
================
*/
#ifdef NON_MATCHING // 005975b0 CheckGoalBeaconPos__4ccAIFPf
int ccAI::CheckGoalBeaconPos( float *p )
{
    float t[4];
    short gx;
    short gy;
    short px;
    short py;

    worldman->Get2DPos( p, t );
    px = (short)t[0];
    py = (short)t[1];
    navi.CheckBeaconPos2D( t, navi.beacon.num - 1 );
    gx = (short)t[0];
    gy = (short)t[1];
    if ( px != gx || py != gy )
    {
        return 1;
    }
    return 0;
}
#endif

/*
================
ccAI::CheckEyeLineToTarget
================
*/
#ifdef NON_MATCHING // 005976c0 CheckEyeLineToTarget__4ccAIFP6ccChar
float ccAI::CheckEyeLineToTarget( ccChar *tp )
{
    float a[4];
    float b[4];
    float d;

    sceVu0CopyVector( a, bodyPtr->pos );
    sceVu0CopyVector( b, tp->pos );
    a[2] += bodyPtr->base->height * 0.75f;
    b[2] = a[2];
    d = ccHitCheckLM( a, b, 8 );
    return d;
}
#endif

/*
================
getAttributeStr
================
*/
#ifdef NON_MATCHING // 00597760 getAttributeStr__Fii
char *getAttributeStr( int atype, int sw )
{
    char *result;
    int i = 0; // the debug info records it; nothing reads it

    if ( atype < 2 )
    {
        atype = 0;
    }
    else if ( atype > 7 )
    {
        atype = 1;
    }
    if ( sw )
    {
        result = attributeStrTbl2[atype];
    }
    else
    {
        result = attributeStrTbl[atype];
    }
    return result;
}
#endif


// fellow.cpp -- the fellow class: its motion, its note handling, its skill use and its per-frame systems

#include "source/fellow.h"
#include "source/skill.h"
#include "source/party.h"
#include "source/player.h"
#include "source/personal.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/gamectrl.h"
#include "system/libccs.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include <math.h>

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
#ifdef NON_MATCHING // 0041ae80 Initialize__8ccFellowFPPc
void ccFellow::Initialize( char * *mtbl )
{
    EVENTAREA_INFO *info;                    // v0
    // TODO
}
#endif

/*
================
ccFellow::Main
================
*/
#ifdef NON_MATCHING // 0041b5f0 Main__8ccFellowFv
void ccFellow::Main()
{
    float dc[4];                             // sp+32
    int p;                                   // v0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 0041bdb0 Influence__8ccFellowFv
void ccFellow::Influence()
{
    short sp;                                // v0
    short hp;                                // v0
    short p0;                                // v0
    ccCondition *cd;                         // v0
    // TODO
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

// invented name: stand-in for an inline ccAI method (personal.h is not this
// unit's header); distTg stands in when the target distance is -1
static inline unsigned char InArmsRange( ccAI *a, float dist )
{
    if ( dist == -1.0f )
    {
        return a->distTg <= a->param->armsRange;
    }
    return dist <= a->param->armsRange;
}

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
            if ( InArmsRange( ai, DistanceToTarget( targetChar ) ) )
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
#ifdef NON_MATCHING // 0041e590 Attack__8ccFellowFP6ccChari
int ccFellow::Attack( ccChar *tp, int  )
{
    float dist;                              // $f20
    int itemUse;                             // s1
    int result;                              // s0
    int a;                                   // v0
    int n;                                   // v0
    // TODO
}
#endif


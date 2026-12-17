// fellow.cpp -- the fellow class: its motion, its note handling, its skill use and its per-frame systems

#include "source/fellow.h"
#include "source/skill.h"
#include "source/party.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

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
#ifdef NON_MATCHING // 0041bc50 Move__8ccFellowFv
void ccFellow::Move()
{
    float pow;                               // $f21
    float sp;                                // $f20
    float ff;                                // $f22
    // TODO
}
#endif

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

/*
================
ccFellow::CheckNote
================
*/
#ifdef NON_MATCHING // 0041e1e0 CheckNote__8ccFellowFP9ccAnmNote
void ccFellow::CheckNote( ccAnmNote *note )
{
    int dmg;                                 // s1
    // TODO
}
#endif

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


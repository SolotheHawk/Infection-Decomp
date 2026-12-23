// player.cpp -- TODO: one-line purpose

#include "source/player.h"
#include "source/pgrider.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/skill.h"
#include "source/ccnavi.h"
#include "source/world_man.h"
#include "source/hit.h"
#include "system/thread.h"
#include "system/system.h"
#include "system/libccs.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/libhit.h"

/*
================
ccThPlayer
================
*/
void ccThPlayer( void *data )
{
    int cmd;
    ccPlayer *pw;
    ccTscb *tsm;
    tsm = (ccTscb *)data;
    tsm->name = "PLAYER";
    tsm->SetDelete( ccThPlayerDelete, 0 );
    pw = (ccPlayer *)tsm->GetParam( 0 );
    cmd = tsm->GetParam( 1 ); // the command ccPlayerStart passed; nothing reads it
    pgRideFlag = 0;
    pgR = 0;
    if ( game->area == 0 )
    {
        ccSetNaviMap();
    }
    pw->tptr = tsm;
    while ( 1 )
    {
        tsm->Breath( 1 );
        pw->Main();
    }
}

/*
================
ccPlayerStart
================
*/
ccSpcChar *ccPlayerStart( int listNum, int cmd )
{
    ccTscb *fTscb;
    plw.pw = new ccPlayer( listNum );
    fTscb = ccStartThread( ccThPlayer, 49, 4096 );
    fTscb->SetParam( 0, (int)plw.pw );
    fTscb->param[1] = cmd;
    return plw.pw;
}

/*
================
ccThPlayerDelete
================
*/
void ccThPlayerDelete( void * )
{
    delete plw.pw;
}

/*
================
ccPlayer::ccPlayer
================
*/
#ifdef NON_MATCHING // 00597910 __ct__8ccPlayerFi
ccPlayer::ccPlayer( int listNum )
{
    ccAnmClumpList *clp;                     // s2
    ccClutChunk *adrs1;                      // s1
    ccClutChunk *adrs0;                      // s0
    EVENTAREA_INFO *info;                    // v0
    // TODO
}
#endif

/*
================
ccPlayer::~ccPlayer
================
*/
ccPlayer::~ccPlayer()
{
    int n;
    delete anm;
    delete clump;
    if ( ghoCam )
    {
        delete ghoCam;
    }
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
ccPlayer::Main
================
*/
#ifdef NON_MATCHING // 00598310 Main__8ccPlayerFv
void ccPlayer::Main()
{
    int n;                                   // v0
    float pow;                               // $f1
    float sp;                                // $f21
    float ff;                                // $f20
    float dc[4];                             // sp+48
    // TODO
}
#endif

/*
================
ccPlayer::ControlMove
================
*/
#ifdef NON_MATCHING // 00598af0 ControlMove__8ccPlayerFv
int ccPlayer::ControlMove()
{
    short deg;                               // s0
    short cd;                                // v0
    short jd;                                // s0
    short yy;                                // v0
    short xx;                                // v0
    float pow;                               // $f21
    float dd;                                // sp+80
    float sp;                                // $f22
    float ff;                                // $f20
    float rr;                                // $f20
    float tp[4];                             // sp+64
    // TODO
}
#endif

/*
================
ccPlayer::PadLeverPower
================
*/
#ifdef NON_MATCHING // 005992b0 PadLeverPower__8ccPlayerFf
float ccPlayer::PadLeverPower( float p )
{
    short cd;                                // s0
    short jd;                                // v1
    // TODO
}
#endif

/*
================
ccPlayer::AnimCtrl
================
*/
#ifdef NON_MATCHING // 005993c0 AnimCtrl__8ccPlayerFv
void ccPlayer::AnimCtrl()
{
    float t;                                 // sp+96
    int endTime;                             // a0
    int startTime;                           // s0
    int waitTime;                            // v1
    // float t;                                 // sp+96 (listed again: an inner block's local of the same name)
    int exitTime;                            // v0
    // int endTime;                             // a0 (listed again: an inner block's local of the same name)
    // int startTime;                           // v0 (listed again: an inner block's local of the same name)
    // int waitTime;                            // v1 (listed again: an inner block's local of the same name)
    int FI_TIME;                             // v0
    int FI_WAIT;                             // v0
    // float t;                                 // $f20 (listed again: an inner block's local of the same name)
    // int FI_TIME;                             // v0 (listed again: an inner block's local of the same name)
    // float t;                                 // $f21 (listed again: an inner block's local of the same name)
    int FO_TIME;                             // v0
    // float t;                                 // $f21 (listed again: an inner block's local of the same name)
    int st;                                  // v0
    int mt;                                  // v1
    // TODO
}
#endif

/*
================
ccPlayer::SetTargetDirc
================
*/
#ifdef NON_MATCHING // 0059aa90 SetTargetDirc__8ccPlayerFv
void ccPlayer::SetTargetDirc()
{
    float tp[4];                             // sp+32
    // TODO
}
#endif

/*
================
ccPlayer::SetTargetDist
================
*/
#ifdef NON_MATCHING // 0059ab80 SetTargetDist__8ccPlayerFv
void ccPlayer::SetTargetDist()
{
    float bp[4];                             // sp+64
    float ap[4];                             // sp+48
    ccChar *tp;                              // v0
    // TODO
}
#endif

/*
================
Influence
================
*/
#ifdef NON_MATCHING // 0059ac50 Influence__FP6ccChar
static void Influence( ccChar *p )
{
    float pos[4];                            // sp+112
    short p0;                                // v0
    short sp;                                // v0
    short hp;                                // v0
    ccCondition *cd;                         // v0
    ccPlayer *pw;                            // v0
    // TODO
}
#endif

/*
================
ccPlayer::CollisionTest
================
*/
void ccPlayer::CollisionTest()
{
    posP[2] = pos[2] = ccLandHitCheck( pos, 0x20000001 );
    if ( !dneFlag && hitResultNum && ( hitResultNearest.face.attlibute & 0x80000 ) )
    {
        worldman->Enter( pos );
    }
}

/*
================
ccPlayer::MapLoopAdjustPos
================
*/
void ccPlayer::MapLoopAdjustPos()
{
    worldman->AddCenter( movePos[0], movePos[1] );
    if ( W2MPos( pos, pos ) )
    {
        CollisionTest();
    }
}

/*
================
ccPlayer::W2MPos
================
*/
int ccPlayer::W2MPos( float *mp, float *wp )
{
    float tp[4];
    int result;
    result = 0;
    sceVu0CopyVector( tp, wp );
    if ( tp[0] < worldman->minx )
    {
        tp[0] += worldman->maxx - worldman->minx;
        result = 1;
    }
    else if ( tp[0] > worldman->maxx )
    {
        tp[0] += worldman->minx - worldman->maxx;
        result = 1;
    }
    if ( tp[1] < worldman->miny )
    {
        tp[1] += worldman->maxy - worldman->miny;
        result = 1;
    }
    else if ( tp[1] > worldman->maxy )
    {
        tp[1] += worldman->miny - worldman->maxy;
        result = 1;
    }
    tp[2] = wp[2];
    tp[3] = 1.0f;
    sceVu0CopyVector( mp, tp );
    return result;
}

/*
================
ccPlayer::W2PPos
================
*/
int ccPlayer::W2PPos( float *pp, float *wp )
{
    float tp[4];
    float halfY;
    float halfX;
    int result;
    result = 0;
    sceVu0SubVector( tp, wp, pos );
    tp[3] = 1.0f;
    halfX = ( worldman->minx + worldman->maxx ) / 2.0f;
    halfY = ( worldman->miny + worldman->maxy ) / 2.0f;
    if ( tp[0] < worldman->minx - halfX )
    {
        tp[0] += worldman->maxx - worldman->minx;
        result = 1;
    }
    else if ( tp[0] > worldman->maxx - halfX )
    {
        tp[0] += worldman->minx - worldman->maxx;
        result = 1;
    }
    if ( tp[1] < worldman->miny - halfY )
    {
        tp[1] += worldman->maxy - worldman->miny;
        result = 1;
    }
    else if ( tp[1] > worldman->maxy - halfY )
    {
        tp[1] += worldman->miny - worldman->maxy;
        result = 1;
    }
    tp[2] = wp[2];
    sceVu0CopyVector( pp, tp );
    return result;
}

/*
================
ccPlayer::P2WPos
================
*/
int ccPlayer::P2WPos( float *wp, float *pp )
{
    float halfX;
    float tp[4];
    float halfY;
    int result;
    result = 0;
    sceVu0AddVector( tp, pp, pos );
    tp[3] = 1.0f;
    halfX = ( worldman->minx + worldman->maxx ) / 2.0f;
    halfY = ( worldman->miny + worldman->maxy ) / 2.0f;
    if ( pos[0] < halfX )
    {
        if ( pp[0] > worldman->maxx - halfX )
        {
            tp[0] += worldman->minx - worldman->maxx;
            result = 1;
        }
    }
    else if ( pp[0] < worldman->minx - halfX )
    {
        tp[0] += worldman->maxx - worldman->minx;
        result = 1;
    }
    if ( pos[1] < halfY )
    {
        if ( pp[1] > worldman->maxy - halfY )
        {
            tp[1] += worldman->miny - worldman->maxy;
            result = 1;
        }
    }
    else if ( pp[1] < worldman->miny - halfY )
    {
        tp[1] += worldman->maxy - worldman->miny;
        result = 1;
    }
    tp[2] = pp[2];
    sceVu0CopyVector( wp, tp );
    return result;
}

/*
================
ccSetGroundHeight
================
*/
float ccSetGroundHeight( float x, float y )
{
    return worldman->GetHeight( x, y );
}

/*
================
ccTransPosW2M
================
*/
int ccTransPosW2M( float *m, float *w )
{
    return plw.pw->W2MPos( m, w );
}

/*
================
ccTransPosW2P
================
*/
int ccTransPosW2P( float *p, float *w )
{
    return plw.pw->W2PPos( p, w );
}

/*
================
ccTransPosP2W
================
*/
int ccTransPosP2W( float *w, float *p )
{
    return plw.pw->P2WPos( w, p );
}

/*
================
ccTransPosFW2LW
================
*/
int ccTransPosFW2LW( float *lw, float *fw )
{
    plw.pw->W2PPos( lw, fw );
    return plw.pw->P2WPos( lw, lw );
}

/*
================
ccPlayer::CameraPosCalc
================
*/
#ifdef NON_MATCHING // 0059ba20 CameraPosCalc__8ccPlayerFv
void ccPlayer::CameraPosCalc()
{
    float playerCamOffset;                   // sp+32
    // TODO
}
#endif

/*
================
ccPlayer::CameraPosSet
================
*/
#ifdef NON_MATCHING // 0059bac0 CameraPosSet__8ccPlayerFv
void ccPlayer::CameraPosSet()
{
    // TODO
}
#endif

/*
================
ccPlayer::GateHackingOut
================
*/
#ifdef NON_MATCHING // 0059bc00 GateHackingOut__8ccPlayerFv
void ccPlayer::GateHackingOut()
{
    float tt[4];                             // sp+96
    // float tt[4];                             // sp+80 (listed again: an inner block's local of the same name)
    ccStream *ccsp;                          // s1
    char tempName[20];                       // sp+48
    // TODO
}
#endif

/*
================
ccPlayer::ResultOfConditions
================
*/
void ccPlayer::ResultOfConditions()
{
    if ( condition.sleep || condition.paralysis || condition.hold || condition.dead == 2 || condition.dead == 3 )
    {
        inactiveSW = 1;
    }
    else
    {
        inactiveSW = 0;
    }
}

/*
================
ccPlayer::CheckNote
================
*/
#ifdef NON_MATCHING // 0059c300 CheckNote__8ccPlayerFP9ccAnmNote
void ccPlayer::CheckNote( ccAnmNote *note )
{
    // TODO
}
#endif

/*
================
ccPlayerCheckNote
================
*/
void ccPlayerCheckNote( ccAnmNote *note )
{
    plw.pw->CheckNote( note );
}

/*
================
ccPlayer::Attack
================
*/
#ifdef NON_MATCHING // 0059c580 Attack__8ccPlayerFP6ccChari
int ccPlayer::Attack( ccChar *tp, int  )
{
    float dist;                              // $f20
    int itemUse;                             // s1
    int result;                              // s0
    int n;                                   // v0
    // TODO
}
#endif

/*
================
ccPlayer::DamageActuate
================
*/
void ccPlayer::DamageActuate( int dmg )
{
    int lv;
    if ( actNum != 14 && dmg > 0 )
    {
        if ( dmg < 10 )
        {
            lv = 0;
        }
        else if ( dmg < 100 )
        {
            lv = 1;
        }
        else
        {
            lv = 2;
        }
        ccSys->pad[0].SetActuater( 1, DamActuTbl[lv], 100 );
    }
}

/*
================
ccPlayer::AttackCancel
================
*/
#ifdef NON_MATCHING // 0059cad0 AttackCancel__8ccPlayerFv
void ccPlayer::AttackCancel()
{
    // TODO
}
#endif

/*
================
ccPlayer::BreakSomething
================
*/
#ifdef NON_MATCHING // 0059cbd0 BreakSomething__8ccPlayerFP6ccChar
void ccPlayer::BreakSomething( ccChar *tp )
{
    // TODO
}
#endif

/*
================
ccCheckGtHackAnm
================
*/
int ccCheckGtHackAnm()
{
    return ghoFlag;
}

/*
================
ccPlayerMenuCheck
================
*/
int ccPlayerMenuCheck()
{
    if ( checkPartyAnnihilation() )
    {
        return 0;
    }
    if ( ccSkillCheck( plw.pw ) > 1 )
    {
        return 0;
    }
    if ( plw.pw->actNum == 12 || plw.pw->actNum == 13 )
    {
        return 0;
    }
    return 1;
}


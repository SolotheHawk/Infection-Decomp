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
#include "source/personal.h"
#include "source/gamectrl.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/menu.h"
#include "source/evmng.h"
#include "source/spc.h"
#include "source/sdmng.h"
#include <math.h>
#include <string.h>

static void Influence( ccChar *p );

float tsp = 3.1f;
short DamActuTbl[3] = { 64, 128, 255 };
int ghoFlag;
ccAnm *ghoCam;
ccObj *ghoCamPosM;
ccObj *ghoCamPosC;
ccObj *ghoCamPosV;
float ghoCamArmsT;
int dneFlag;
int pgRideFlag;

static char playerAnimTbl[26][21] =
{
    "ANM_ctu1nut0",
    "ANM_ctu1nut1",
    "ANM_ctu1nut2",
    "ANM_ctu1nut3",
    "ANM_ctu1nut4",
    "ANM_ctu1run0",
    "ANM_ctu1wal0",
    "ANM_ctu1dmg0",
    "ANM_ctu1dmg1",
    "ANM_ctu1dwn0",
    "ANM_ctu1dwn0",
    "ANM_ctu1nut2",
    "ANM_ctu1nut2",
    "ANM_ctu1nut2",
    "ANM_ctu1nut2",
    "ANM_ctu1atc0",
    "ANM_ctu1atc1",
    "ANM_ctu1mag0",
    "ANM_ctu1mag1",
    "ANM_ctu1ski2",
    "ANM_ctu1ski3",
    "ANM_ctu1ski4",
    "ANM_ctu1nut2",
    "ANM_ctu1nut2",
    "ANM_ctu1hac4b",
    "ANM_ctu1atc0",
};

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
ccPlayer::ccPlayer( int listNum )
{
    EVENTAREA_INFO *info;
    ccClutChunk *adrs0;
    ccClutChunk *adrs1;
    ccAnmClumpList *clp;
    dneFlag = 0;
    SetBaseParam( ccGetCharParam( 0 ) );
    SpcListNum = listNum;
    partyFlag = ccSpcManager.registry[SpcListNum].partyFlag;
    id = ccSpcManager.registry[SpcListNum].id;
    if ( partyFlag == 1 )
    {
        ccRestoreSpcCondition( this );
    }
    speed = GetSpcParam()->velocity;
    cameraFlag = 0;
    progCtrlFlag = 0;
    ctrlType = 0;
    angleL = 0.0f;
    targetCount = 0;
    actOneTwoCnt = 0;
    stressMeter = 0;
    ghoFlag = 0;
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
    sceVu0CopyVector( posP, FZeroPosition );
    SetPos( StartPos[SpcListNum].pos );
    SetDirc( StartPos[SpcListNum].dirc );
    worldman->SetCenter( pos[0], pos[1] );
    ccVu0ClearVector( angle );
    ccVu0ClearVector( movePos );
    if ( worldman->GetTransMode() )
    {
        worldman->GetTransCenter( diskOffset );
        sceVu0SubVector( diskOffset, pos, diskOffset );
        diskOffset[3] = 1.0f;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = GetSpcParam()->base.width;
    bodyHit.height = 95.0f;
    bodyHit.type = 7;
    bodyHit.mask2 = 0x40000001;
    bodyHit.HitDisable();
    ccsc = ccSpcManager.registry[SpcListNum].body;
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_trall" ) );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    ghoCam = 0;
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
                ghoFlag = 1;
                SetActNum( 24 );
                if ( condition.dead == 0 )
                {
                    bodyHit.HitEnable();
                }
            }
            else
            {
                transferLag = 1;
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
        transferLag = 1;
        SetActNum( 13 );
        break;
    case 2:
        if ( worldman->warpFlag )
        {
            SetActNum( 13 );
            cameraSoftResetParam( RAD2DEG( dirc[2] ), 0x5e8, -1.0f );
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
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( playerAnimTbl[actNum] ), 0 );
    anm->SetNoteProcess( ccPlayerCheckNote );
    objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
    objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
    EquipWeapon();
    if ( !( CheckBootStatus() & 4 ) )
    {
        ccEntryCmnd( this );
    }
    affectFunc = Influence;
    SetBootStatus( CheckBootStatus() );
    if ( actNum != 2 )
    {
        restraintSW = 1;
    }
    installSW = saveData->plcol != 0;
    if ( !installSW )
    {
        adrs0 = (ccClutChunk *)ccsc->GetChunk( "CLT_ctu1body" );
        adrs1 = (ccClutChunk *)ccsc->GetChunk( "CLT_ctu1bodyc1" );
        clp = anm->clumpListRoot;
        while ( 1 )
        {
            clp->clump->Duplicate( 0x3800 );
            clp->clump->ChangeClut( adrs1, adrs0 );
            if ( clp->next )
            {
                clp = clp->next;
            }
            else
            {
                break;
            }
        }
    }
}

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
void ccPlayer::Main()
{
    int n;
    float pow;
    float sp;
    float ff;
    float dc[4];
    if ( ai->sysMsg.id == -1 )
    {
        ai->SysMsgEntry();
    }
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
    CalcReal( condition.dead );
    ResultOfConditions();
    if ( CheckLevelUp() && actNum != 14 )
    {
        effLevelUp( this );
    }
    if ( ai )
    {
        ai->levelCheck();
    }
    ccVu0ClearVector( movePos );
    if ( actNum == 24 || actNum == 23 )
    {
        GateHackingOut();
    }
    else
    {
        if ( !ai->manualSW && worldman->GetTransMode() )
        {
            worldman->GetTransCenter( dc );
            W2PPos( dc, dc );
            sceVu0AddVector( posP, dc, diskOffset );
            posP[3] = 1.0f;
            P2WPos( pos, posP );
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
        if ( checkPartyAnnihilation() )
        {
            moveFlag = 0;
            runFlag = 0;
        }
        else if ( ai->manualSW || condition.charm || condition.confusion )
        {
            ai->Brains();
            if ( condition.hold || condition.sleep || condition.paralysis )
            {
                moveFlag = 0;
            }
            if ( moveFlag )
            {
                if ( runFlag )
                {
                    pow = 100.0f;
                }
                else
                {
                    pow = 140.0f;
                }
            }
            else
            {
                pow = 0.0f;
            }
            ff = dirc[2];
            if ( !runFlag )
            {
                speedRate = pow / 140.0f;
                sp = speedRate * ( condition.speedValue * tsp );
            }
            else
            {
                speedRate = pow / 100.0f;
                sp = speedRate * ( condition.speedValue * speed );
            }
            nowSpeed = sp;
            movePos[0] = sp * sinf( ff );
            movePos[1] = -sp * cosf( ff );
        }
        else
        {
            if ( progCtrlFlag == 0 && ( condition.dead == 0 || condition.dead == 4 || condition.dead == 5 ) )
            {
                ControlMove();
            }
            ai->targetFlag = 0;
            ai->ReadSysMsg2();
        }
        if ( progCtrlFlag == 0 )
        {
            n = HitCheck( movePos );
            if ( ( n & 3 ) == 3 )
            {
                stressMeter += 2;
                if ( stressMeter > 100 )
                {
                    stressMeter = 50;
                    ccAISysMsgSend( 0x10004, -1, CheckSysMsgID(), 0xffff, 0, 0 );
                }
            }
            else
            {
                stressMeter -= 8;
                if ( stressMeter < 0 )
                {
                    stressMeter = 0;
                }
            }
        }
        pos[0] += movePos[0];
        pos[1] += movePos[1];
        CollisionTest();
        hitAttribute = checkHitResultAttlibute();
        MapLoopAdjustPos();
    }
    CameraPosCalc();
    CameraPosSet();
    AnimCtrl();
    anm->SetMatrix_PosRotZYX( pos, dirc );
    plw.attack = attack;
    plw.pauseSW = pauseSW;
    sceVu0CopyVector( plw.camPos, activeCamPtr->pos );
    if ( lostHeadFlag )
    {
        setTransparency = transparency = 0.0f;
    }
    else
    {
        setTransparency = transparency = cloak;
    }
    if ( actNum == 24 || actNum == 23 )
    {
        objHandL->SetTransparency( ghoCamArmsT );
        objHandR->SetTransparency( ghoCamArmsT );
    }
    if ( dispSW )
    {
        if ( Draw() )
        {
            if ( ( condition.dead == 0 || ( ghostFlag == 1 && condition.dead == 4 ) )
                && actNum != 12 && actNum != 13 && actNum != 14 && actNum != 24 )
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
    if ( !ai->manualSW && worldman->GetTransMode() )
    {
        worldman->GetTransCenter( diskOffset );
        sceVu0SubVector( diskOffset, pos, diskOffset );
        diskOffset[3] = 1.0f;
    }
    condition.hold = 0;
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
ccPlayer::ControlMove
================
*/
int ccPlayer::ControlMove()
{
    float tp[4];
    float rr;
    float ff;
    float sp;
    float dd;
    float pow;
    short xx = 0;                            // v0; recorded, nothing reads it
    short yy;
    short jd;
    short cd;
    short deg;
    if ( condition.hold || condition.sleep || condition.paralysis )
    {
        moveFlag = 0;
        return 0;
    }
    deg = RAD2DEG( fPI + dirc[2] ) - 0x8000;
    pow = PadLeverPower( (unsigned int)ccSys->pad[0].powL );
    if ( inactiveSW == 1 )
    {
        pow = 0.0f;
    }
    nowSpeed = 0.0f;
    switch ( ctrlType )
    {
    case 0:
        speedRate = pow / 255.0f;
        if ( skillID < 2 )
        {
            if ( skillID == 1 && attack == 1 )
            {
                break;
            }
            if ( skillID == 0 && ( pauseSW || restraintSW ) )
            {
                break;
            }
            if ( pow )
            {
                if ( skillStatus & 2 )
                {
                    ccSkillRequest( this, 0, 0 );
                }
                moveFlag = 1;
                if ( pow > 230.0f )
                {
                    runFlag = 1;
                }
                else
                {
                    runFlag = 0;
                }
                rr = ccSys->pad[0].dircL;
                if ( activeCamPtr->resetFlag )
                {
                    cd = RAD2DEG( activeCamPtr->resetDirc ) - RAD2DEG( rr );
                    if ( cd > -2048 && cd < 2048 )
                    {
                        rr = PI;
                    }
                    else
                    {
                        activeCamPtr->resetFlag = 0;
                    }
                }
                jd = RAD2DEG( PI + rr );
                cameraGetRot( tp, camID );
                yy = RAD2DEG( tp[2] );
                deg = yy - jd;
                ff = DEG2RAD( deg );
                if ( !runFlag )
                {
                    speedRate = pow / 140.0f;
                    if ( speedRate > 1.3f )
                    {
                        speedRate = 1.3f;
                    }
                    sp = speedRate * ( condition.speedValue * tsp );
                }
                else
                {
                    sp = speedRate * ( condition.speedValue * speed );
                }
                nowSpeed = sp;
                movePos[0] = sp * sinf( ff );
                movePos[1] = -sp * cosf( ff );
            }
            else
            {
                moveFlag = 0;
            }
        }
        break;
    case 1:
        if ( skillID < 2 )
        {
            if ( skillID == 0 && ( pauseSW || restraintSW ) )
            {
                break;
            }
            if ( pow )
            {
                if ( skillStatus )
                {
                    skillStatus = 0;
                    ccSkillRequest( this, 0, 0 );
                }
                moveFlag = 1;
                rr = ccSys->pad[0].dircL;
                dd = sinf( rr );
                if ( fabs( dd ) < 0.4f )
                {
                    dd = 0.0f;
                }
                else if ( dd < 0.0f )
                {
                    dd = 5.0f * ( 0.4f + dd ) * pow;
                }
                else
                {
                    dd = 5.0f * ( dd - 0.4f ) * pow;
                }
                sp = pow * -cosf( rr );
                speedRate = fabs( sp ) / 255.0;
                deg += (short)dd;
                ff = DEG2RAD( deg );
                movePos[0] = condition.speedValue * speed * ( ( sp / 255.0f ) * sinf( ff ) );
                movePos[1] = condition.speedValue * -speed * ( ( sp / 255.0f ) * cosf( ff ) );
                pos[0] += condition.speedValue * speed * ( ( sp / 255.0f ) * sinf( ff ) );
                pos[1] -= condition.speedValue * speed * ( ( sp / 255.0f ) * cosf( ff ) );
            }
            else
            {
                moveFlag = 0;
            }
        }
        break;
    default:
        movePos[0] = condition.speedValue * -speed * ( pow * sinf( ccSys->pad[0].dircL ) );
        movePos[1] = condition.speedValue * -speed * ( pow * cosf( ccSys->pad[0].dircL ) );
        pos[0] -= condition.speedValue * speed * ( pow * sinf( ccSys->pad[0].dircL ) );
        pos[1] -= condition.speedValue * speed * ( pow * cosf( ccSys->pad[0].dircL ) );
        break;
    }
    if ( checkCameraType() != 1 && pow )
    {
        dirc[2] = DEG2RAD( deg );
    }
    return 1;
}

/*
================
ccPlayer::PadLeverPower
================
*/
float ccPlayer::PadLeverPower( float p )
{
    short cd;
    short jd;
    jd = (short)p;
    if ( jd < 64 )
    {
        cd = 0;
        targetCount = 0;
    }
    else if ( jd < 128 )
    {
        cd = ( jd - 64 ) * 3 / 2 + 32;
        if ( targetCount < 4 )
        {
            targetCount++;
            if ( cmndTarget )
            {
                cd = 0;
            }
        }
    }
    else if ( jd >= 128 )
    {
        // the top of the lever curve: slope 1 from 128
        cd = ( jd - 128 ) + 128;
        if ( targetCount < 4 )
        {
            targetCount++;
            if ( cmndTarget )
            {
                cd = 0;
            }
        }
    }
    return cd;
}

/*
================
ccPlayer::AnimCtrl
================
*/
#ifdef NON_MATCHING // 005993c0 AnimCtrl__8ccPlayerFv MATCH-PENDING: R17, a goto places the no-motion block after the skill case; no structured spelling found
void ccPlayer::AnimCtrl()
{
    int st;                                  // v0
    int mt;                                  // v1

    SetTargetDist();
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
    if ( pauseSW )
    {
        switch ( actNum )
        {
        case 5:
        case 6:
            if ( !game->area )
            {
                SetActNum( 2 );
            }
            else
            {
                SetActNum( 0 );
            }
            restraintSW = 0;
            attack = 0;
            stopFlag = 1;
            moveFlag = 0;
            runFlag = 0;
            trajectorySW = 0;
            break;
        }
    }
    if ( skillStatus & 1 )
    {
        if ( skillID != 180 && ( !targetChar || ccCheckTarget( targetChar ) == 0 ) )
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
                    if ( attack == 1 )
                    {
                        SetActNum( 16 );
                        attack = 2;
                    }
                    else
                    {
                        SetActNum( 15 );
                        attack = 1;
                    }
                    atkAnmCnt = 0;
                    anmFlag = 0;
                    restraintSW = 1;
                    trajectorySW = 1;
                    moveFlag = 0;
                    stopFlag = 1;
                    runFlag = 0;
                    SetTargetDirc();
                    SetArmsEffectColor( skillID );
                    ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, 1 ), targetChar );
                }
                break;
            default:
                mt = ccGetSkillParam( skillID )->type;
                if ( mt & 0x100 )
                {
                    SetActNum( 17 );
                }
                else if ( mt & 0x200 )
                {
                    SetActNum( 18 );
                }
                else if ( mt & 0x400 )
                {
                    SetActNum( 19 );
                }
                else if ( mt & 0x800 )
                {
                    SetActNum( 20 );
                }
                else if ( mt & 0x1000 )
                {
                    SetActNum( 21 );
                }
                else
                {
                    goto noMotion;
                }
                skillStatus ^= 1;
                skillStatus |= 2;
                SetActNumOld( -1 );
                atkAnmCnt = 0;
                anmFlag = 0;
                restraintSW = 1;
                trajectorySW = 1;
                moveFlag = 0;
                stopFlag = 1;
                runFlag = 0;
                SetTargetDirc();
                effSkillStart( this, skillID, ( skillStatus & 8 ) ? 1 : 0, 0 );
                SetArmsEffectColor( skillID );
                StartArmsEffect( skillID );
                if ( !ai->manualSW && condition.charm == 0 && condition.confusion == 0 )
                {
                    st = ccSkillCheckType( skillID );
                    if ( st == 0 || st == 1 )
                    {
                        ccAISysMsgSendP( 0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue( this, targetChar, skillID ), targetChar );
                    }
                }
                break;
            noMotion:
                if ( actNumOld != 24 )
                {
                    SetActNum( 24 );
                    anmFlag = 0;
                    restraintSW = 1;
                    trajectorySW = 0;
                }
                break;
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
                if ( attack < 3 )
                {
                    if ( actNum == 0 || ( ( actNum == 15 || actNum == 16 ) && anmFlag ) )
                    {
                        ccSkillRequest( this, 0, 0 );
                        actOneTwoCnt = 30;
                    }
                }
                else if ( attack == 3 )
                {
                    if ( condition.dead )
                    {
                        ccSkillRequest( this, 0, 0 );
                        attack = 0;
                    }
                    else if ( actNum < 5 && atkAnmCnt >= 50 )
                    {
                        attack = 4;
                    }
                }
                else if ( attack == 4 )
                {
                    if ( actNum < 7 )
                    {
                        if ( !ai->InArmsRange( DistanceToTarget( targetChar ) ) )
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
                            SetTargetDirc();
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
            trajectorySW = 0;
            break;
        }
    }
    if ( ( skillStatus & 2 ) && skillID == 1 )
    {
        atkAnmCnt++;
    }
    if ( checkCameraType() != 1 && !ai->manualSW && condition.hold == 0 && condition.sleep == 0 && condition.paralysis == 0 && condition.dead == 0 && actNum < 4 && game->inBattle != 1 )
    {
        if ( ++reactCnt > 450 )
        {
            reactCnt = rand() % 60;
            switch ( actNum )
            {
            case 0:
                SetActNum( 1 );
                break;
            case 2:
                SetActNum( 3 );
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
        case 19:
        case 20:
        case 21:
            SettleMotion();
            armsEffectSW = 0;
            EndSkillMotion();
            break;
        case 15:
        case 16:
        case 17:
        case 18:
            SettleMotion();
            EndSkillMotion();
            break;
        case 24:
            SetActNum( 23 );
            break;
        default:
            SetActNum( 0 );
            restraintSW = 0;
            break;
        case 12:
            SetActNum( 14 );
            restraintSW = 1;
            moveFlag = 0;
            trajectorySW = 0;
            break;
        case 13:
            SetActNum( 2 );
            SetActNumOld( 2 );
            restraintSW = 0;
            if ( !ai->manualSW )
            {
                ccEntryCmnd( this );
            }
            if ( condition.dead == 0 )
            {
                bodyHit.HitEnable();
            }
            break;
        case 1:
            SetActNum( 2 );
            restraintSW = 0;
            break;
        case 3:
            SetActNum( 4 );
            restraintSW = 0;
            break;
        case 0:
        case 2:
        case 5:
        case 9:
        case 10:
        case 11:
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
            break;
        }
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
    if ( stopFlag == 1 && moveFlag == 1 )
    {
        stopFlag = 0;
        // the original asks for the run and then always for the walk
        if ( restraintSW )
        {
            SetActNum( 5 );
        }
        SetActNum( 6 );
    }
    else if ( stopFlag == 0 && !moveFlag )
    {
        stopFlag = 1;
        runFlag = 0;
        if ( actNum == 6 || actNum == 5 )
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
        if ( runFlag == 1 && actNum == 6 )
        {
            SetActNum( 5 );
        }
        else if ( runFlag == 0 && actNum == 5 )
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
        anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( playerAnimTbl[actNum] ), 0 );
    }
    if ( actNum == 5 )
    {
        anm->frameSpd = 256.0f * ( 1.375f * speedRate * condition.speedValue );
    }
    else if ( actNum == 6 )
    {
        anm->frameSpd = 256.0f * ( 1.1f * speedRate * condition.speedValue );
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
        int startTime = 21;
        int endTime = 41;
        int exitTime = 140;
        float t = 0.0f;

        if ( actCnt == waitTime )
        {
            effTransfer( this );
            bodyHit.HitDisable();
        }
        else if ( actCnt > exitTime )
        {
            anmFlag = 1;
        }
        else if ( actCnt > startTime )
        {
            t = (float)( endTime - actCnt ) / (float)( endTime - startTime );
            if ( t < 0.0f )
            {
                t = 0.0f;
            }
        }
        if ( actCnt <= startTime )
        {
            cloak = 1.0f;
        }
        else
        {
            cloak = t;
        }
        break;
    }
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
            if ( ghostFlag )
            {
                t = 0.5f;
            }
            else
            {
                t = 1.0f;
            }
        }
        else if ( actCnt > startTime )
        {
            t = (float)( actCnt - startTime ) / (float)( endTime - startTime );
            if ( !( t <= 1.0f ) )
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
        break;
    }
    }
    SetActNumOld( actNum );
    anm->NoteProcess();
    if ( transferLag > 0 )
    {
        transferLag--;
    }
    else
    {
        actCnt++;
    }
    if ( actOneTwoCnt > 0 )
    {
        if ( --actOneTwoCnt <= 0 )
        {
            actOneTwoCnt = 0;
            attack = 0;
        }
    }
}
#endif

/*
================
ccPlayer::SetTargetDirc
================
*/
void ccPlayer::SetTargetDirc()
{
    float tp[4];
    if ( ccCheckTarget( targetChar ) && targetChar != this )
    {
        if ( targetChar->condition.dead == 0 )
        {
            sceVu0CopyVector( tp, targetChar->pos );
            dircTg = atan2f( tp[0] - pos[0], -1.0f * ( tp[1] - pos[1] ) );
            if ( checkCameraType() != 1 )
            {
                dirc[2] = dircTg;
            }
            if ( ai->manualSW == 1 )
            {
                ai->SetDircZ( RAD2DEG( dirc[2] ) );
            }
        }
        else
        {
            targetChar = 0;
        }
    }
}

/*
================
ccPlayer::SetTargetDist
================
*/
void ccPlayer::SetTargetDist()
{
    float ap[4];
    float bp[4];
    ccChar *tp;
    tp = targetChar;
    if ( ccCheckTarget( tp ) )
    {
        if ( tp->condition.dead == 0 )
        {
            sceVu0CopyVector( ap, pos );
            sceVu0CopyVector( bp, tp->pos );
            sceVu0SubVector( ap, bp, ap );
            ap[2] = 0.0f;
            ap[3] = 1.0f;
            distTg = (int)( sqrtf( sceVu0InnerProduct( ap, ap ) ) - tp->GetBaseParam()->width );
        }
        else
        {
            targetChar = 0;
        }
    }
}

/*
================
Influence
================
*/
#ifdef NON_MATCHING // 0059ac50 Influence__FP6ccChar OPEN: 179 of 443 words, register/schedule: hp/sp take an extension on the maxHP/maxSP stores retail omits, affectPerson loads after p at both ccHitMarkDisp calls, slti v1 for at, maxHP/maxSP read after hp/sp in case 13
static void Influence( ccChar *p )
{
    short hp;                                // v0
    short sp;                                // v0
    ccCondition *cd;                         // v0
    short p0;                                // v0
    float pos[4];                            // sp+112
    ccPlayer *pw;                            // v0

    pw = (ccPlayer *)p;
    hp = pw->HP;
    sp = pw->SP;
    sceVu0CopyVector( pos, pw->pos );
    cd = &pw->condition;
    p0 = pw->affectParam[0];
    switch ( pw->affectType )
    {
    case 1:
    case 3:
        ccEntryFlyFontNew( 2, p0, pos, pw, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        ccHitMarkDisp( pw, pw->affectPerson );
        pw->DamageActuate( p0 );
        if ( pw->partyFlag != 0 && pw->actNum != 14 && ccMenu )
        {
            ccMenu->SetPanelBure( 0, 10 );
        }
        if ( pw->condition.dead != 0 )
        {
            break;
        }
        hp -= p0;
        if ( hp < 0 )
        {
            hp = 0;
        }
        if ( hp <= 0 || pw->affectType == 1 )
        {
            if ( ccSkillCheck( pw ) == 1 )
            {
                ccSkillRequest( pw, 0, 0 );
            }
            if ( hp > 0 || ( hp == 0 && pw->base->exp >= 1000 ) )
            {
            survive:
                if ( pw->actNum < 7 && pw->affectType == 1 )
                {
                    pw->SetDamageMotion( ( ( rand() >> 3 ) & 1 ) + 7 );
                }
            }
            else if ( pw->noDeathFlag )
            {
                goto survive;
            }
            else
            {
                pw->SetActNum( 9 );
                pw->restraintSW = 1;
                pw->stopFlag = 1;
                pw->moveFlag = 0;
                pw->skillStatus = 0;
                pw->skillID = 0;
                pw->trajectorySW = 0;
                pw->armsEffectSW = 0;
                cd->dead = 2;
                pw->cnt = 90;
                pw->bodyHit.HitDisable();
                pw->ClearCondition( (ccSpcParam *)pw->personality );
                sp = 0;
                pw->ClearConditionEffect();
                ccAISysMsgSendP( 0x1000c, -1, pw->CheckSysMsgID(), 0xffff, 0, 30, -1, pw );
            }
        }
        break;
    case 2:
    case 4:
        ccEntryFlyFontNew( 3, p0, pos, pw, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        ccHitMarkDisp( pw, pw->affectPerson );
        if ( pw->condition.dead == 0 )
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
        if ( pw->condition.dead != 0 )
        {
            p0 = -1;
        }
        ccEntryFlyFontNew( 20, p0, pos, pw, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        hp += p0;
        if ( hp > pw->maxHP )
        {
            hp = pw->maxHP;
        }
        break;
    case 8:
    case 10:
        if ( pw->condition.dead != 0 )
        {
            p0 = -1;
        }
        ccEntryFlyFontNew( 5, p0, pos, pw, 1.0f, 1.0f );
        if ( p0 == -1 )
        {
            break;
        }
        sp += p0;
        if ( sp > pw->maxSP )
        {
            sp = pw->maxSP;
        }
        break;
    case 20:
        if ( pw->condition.dead != 0 && pw->condition.dead != 5 )
        {
            if ( pw->actNum == 9 || pw->actNum == 10 )
            {
                pw->SetActNum( 2 );
            }
            pw->skillID = 0;
            pw->skillStatus = 0;
            cd->dead = 5;
            pw->bodyHit.HitEnable();
            pw->cnt = 0;
            pw->cloak = 0.0f;
        }
        break;
    case 13:
        effAfterDrain( pw, 0 );
        effDrainCtrl( pw->affectPerson, pw, 0, 5, 3 );
        effDrainCtrl( pw->affectPerson, pw, 1, 5, 3 );
        cd->poison = 5400;
        cd->paralysis = 450;
        pw->conditionNum = 1;
        cd->sleep = 450;
        cd->confusion = 300;
        cd->charm = 300;
        cd->speed = 900;
        cd->speedValue = 0.5f;
        cd->curse = 5400;
        if ( hp > pw->maxHP / 2 )
        {
            hp = pw->maxHP / 2;
        }
        if ( sp > pw->maxSP / 2 )
        {
            sp = pw->maxSP / 2;
        }
        break;
    case 0:
        break;
    }
    if ( pw->noDeathFlag )
    {
        if ( pw->HP < hp )
        {
            pw->HP = hp;
        }
        if ( pw->SP < sp )
        {
            pw->SP = sp;
        }
    }
    else
    {
        pw->HP = hp;
        pw->SP = sp;
    }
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
void ccPlayer::CameraPosCalc()
{
    float playerCamOffset;
    if ( !cameraFlag )
    {
        playerCamOffset = 140.0f;
        sceVu0CopyVector( posView, pos );
        posView[2] += playerCamOffset;
        posView[3] = 1.0f;
        sceVu0CopyVector( posEye, pos );
        posEye[2] += playerCamOffset;
        posEye[3] = 1.0f;
        angle[2] = dirc[2];
    }
}

/*
================
ccPlayer::CameraPosSet
================
*/
void ccPlayer::CameraPosSet()
{
    if ( !cameraFlag )
    {
        switch ( activeCamPtr->type )
        {
        case 1:
            cameraSetEyeLevel( posEye, angle );
            if ( checkCameraID() == 1 )
            {
                lostHeadFlag = 1;
                dirc[2] = angle[2];
            }
            else
            {
                lostHeadFlag = 0;
            }
            break;
        case 2:
            cameraSetManual( posView );
            lostHeadFlag = 0;
            break;
        case 3:
        default:
            cameraSetManual( posView );
            lostHeadFlag = 0;
            break;
        }
    }
    cameraSet();
}

/*
================
ccPlayer::GateHackingOut
================
*/
void ccPlayer::GateHackingOut()
{
    switch ( progCtrlFlag )
    {
    case 0:
    {
        ccStream *ccsp;                          // s1
        char tempName[20];                       // sp+48
        float tt[4];                             // sp+80

        ghoCam = new ccAnm;
        strcpy( tempName, "x" );
        strcat( tempName, ccGateHackOutCcsName() );
        ccsp = ccStream::GetCCSAdrs( tempName );
        strcpy( tempName, "ANM_str" );
        strcat( tempName, ccGateHackOutCcsName() );
        strcat( tempName, "0" );
        ghoCam->SetAnm( (ccAnmChunk *)ccsp->GetChunk( tempName ), 0 );
        ghoCamPosC = (ccObj *)ghoCam->GetSubst( "OBJ_marker_cam1" );
        ghoCamPosV = (ccObj *)ghoCam->GetSubst( "OBJ_marker_target0" );
        ghoCamPosM = (ccObj *)ghoCam->GetSubst( "OBJ_marker_man0" );
        changeCamera( 3 );
        ghoCam->Animate();
        sceVu0ApplyMatrix( tt, ghoCamPosC->parent->matrix, ghoCamPosC->matrix[3] );
        cameraSetPos( tt, camID );
        sceVu0CopyVector( posCam, tt );
        sceVu0ApplyMatrix( tt, ghoCamPosV->parent->matrix, ghoCamPosV->matrix[3] );
        cameraSetView( tt, camID );
        sceVu0CopyVector( posView, tt );
        sceVu0ApplyMatrix( tt, ghoCamPosM->parent->matrix, ghoCamPosM->matrix[3] );
        sceVu0CopyVector( pos, tt );
        cameraParamChange( posCam, posView );
        ghoCamArmsT = 0.0f;
        cnt = 0;
        speedRate = 1.0f;
        cameraFlag = 1;
        camOfsZ = 100.0f;
        stopFlag = 1;
        moveFlag = 0;
        objHandL->dispSW = 0;
        objHandR->dispSW = 0;
        progCtrlFlag++;
        break;
    }
    case 1:
    {
        float tt[4];                             // sp+96

        if ( ghoCam->AnimateForward() )
        {
            progCtrlFlag = 7;
            objHandL->dispSW = 3;
            objHandR->dispSW = 3;
        }
        sceVu0ApplyMatrix( tt, ghoCamPosC->parent->matrix, ghoCamPosC->matrix[3] );
        cameraSetPos( tt, camID );
        sceVu0CopyVector( posCam, tt );
        sceVu0ApplyMatrix( tt, ghoCamPosV->parent->matrix, ghoCamPosV->matrix[3] );
        cameraSetView( tt, camID );
        sceVu0CopyVector( posView, tt );
        sceVu0ApplyMatrix( tt, ghoCamPosM->parent->matrix, ghoCamPosM->matrix[3] );
        sceVu0CopyVector( pos, tt );
        cameraParamChange( posCam, posView );
        break;
    }
    case 2:
        if ( cnt > 40 )
        {
            cnt = 0;
            progCtrlFlag++;
        }
        else
        {
            cnt++;
        }
        break;
    case 3:
        if ( cnt > 110 )
        {
            progCtrlFlag++;
        }
        else
        {
            cnt++;
        }
        break;
    case 4:
        if ( speedRate == 1.0f )
        {
            progCtrlFlag++;
            cnt = 0;
        }
        else
        {
            speedRate += ( 1.0f - speedRate ) / 7.5f;
            if ( 1.0f - speedRate < 0.029296875f )
            {
                speedRate = 1.0f;
            }
        }
        break;
    case 5:
        if ( camOfsZ == 120.0f )
        {
            progCtrlFlag++;
            cnt = 0;
        }
        else
        {
            camOfsZ += 1.25f * ( 120.0f - camOfsZ );
            if ( camOfsZ > 120.0f )
            {
                camOfsZ = 120.0f;
            }
        }
        break;
    case 6:
        progCtrlFlag++;
        cnt = 0;
        break;
    case 7:
        if ( actNum == 23 && ghoCamArmsT >= 1.0f )
        {
            progCtrlFlag++;
            cnt = 0;
        }
        else
        {
            cnt++;
            ghoCamArmsT += 0.1f;
            if ( ghoCamArmsT >= 1.0f )
            {
                ghoCamArmsT = 1.0f;
            }
        }
        break;
    case 8:
        changeCamera( 1 );
        cameraSetPos( posCam, camID );
        cameraSetView( posView, camID );
        cameraParamChange( posCam, posView );
        SetActNum( 2 );
        restraintSW = 0;
        cameraFlag = 0;
        progCtrlFlag = 0;
        ghoFlag = 0;
        delete ghoCam;
        ghoCam = 0;
        break;
    }
}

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
void ccPlayer::CheckNote( ccAnmNote *note )
{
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
            SetTargetDist();
            if ( distTg <= 450.0f )
            {
                targetChar->EntryAffect( this, 1, CalcBattleDamage( targetChar, skillID, 1.0f, -1 ), skillID, 0 );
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
int ccPlayer::Attack( ccChar *tp, int  )
{
    int n;
    int result;
    int itemUse;
    float dist;
    result = 1;
    itemUse = 0;
    if ( skillID > 1 )
    {
        return result;
    }
    if ( cycle % 180 == 0 )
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
        n = ai->UseItem( result, tp ); // nothing reads it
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
void ccPlayer::AttackCancel()
{
    if ( actNum == 15 || actNum == 16 || actNum == 25 )
    {
        if ( actNum == 25 )
        {
            restraintSW = 0;
        }
        else
        {
            restraintSW = 1;
        }
        SetActNum( 0 );
        SetActNumOld( -1 );
        armsEffectSW = 0;
        trajectorySW = 0;
        moveFlag = 0;
        runFlag = 0;
    }
}

/*
================
ccPlayer::BreakSomething
================
*/
void ccPlayer::BreakSomething( ccChar *tp )
{
    SetActNum( 25 );
    SetActNumOld( -1 );
    armsEffectSW = 0;
    restraintSW = 1;
    trajectorySW = 1;
    moveFlag = 0;
    runFlag = 0;
    targetChar = tp;
    SetTargetDirc();
    SetArmsEffectColor( 1 );
}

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


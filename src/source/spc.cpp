// spc.cpp -- the party characters (SPC) and their registry: equipment, arms
// effects, hit checks, invitation into and out of the party

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "source/spc.h"
#include "source/LvUpPar.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/ccnavi.h"
#include "source/common.h"
#include "source/evmng.h"
#include "source/fellow01.h"
#include "source/fellow02.h"
#include "source/fellow03.h"
#include "source/fellow04.h"
#include "source/fellow05.h"
#include "source/fellow06.h"
#include "source/fellow07.h"
#include "source/fellow08.h"
#include "source/fellow09.h"
#include "source/fellow10.h"
#include "source/fellow11.h"
#include "source/fellow12.h"
#include "source/fellow13.h"
#include "source/fellow14.h"
#include "source/fellow15.h"
#include "source/fellow16.h"
#include "source/fellow17.h"
#include "source/filelib.h"
#include "source/gamectrl.h"
#include "source/gmgate.h"
#include "source/hit.h"
#include "source/lattice.h"
#include "source/menumsg.h"
#include "source/message.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/personal.h"
#include "source/player.h"
#include "source/sdmng.h"
#include "source/skill.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/libhit.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "system/thread.h"
#include "sdk/libvu0.h"

ccSPC ccSpcManager;
STPOS StartPos[5];

// the factory of each party character, by character id
static ccSpcChar *( *ccSpcStart[18] )( int listNum, int cmd ) =
{
    ccPlayerStart,   ccFellow01Start, ccFellow02Start, ccFellow03Start,
    ccFellow04Start, ccFellow05Start, ccFellow06Start, ccFellow07Start,
    ccFellow08Start, ccFellow09Start, ccFellow10Start, ccFellow11Start,
    ccFellow12Start, ccFellow13Start, ccFellow14Start, ccFellow15Start,
    ccFellow16Start, ccFellow17Start
};

char *GateHackOutCcsName[27] =
{
    "7404cam", "7407cam", "7408cam", "7410cam", "7412cam", "7424cam",
    "7429cam", "7430cam", "7431cam", "7433cam", "7435cam", "7437cam",
    "7447cam", "7451cam", "7453cam", "7454cam", "7456cam", "7457cam",
    "7467cam", "7476cam", "7477cam", "7478cam", "7479cam", "7480cam",
    "7481cam", "7482cam", "7484cam"
};

// the angle of each registry's invitation point from the gate's direction
unsigned short inviteOffsetTbl[5] = { 0, 0x2000, 0xe000, 0x4000, 0xa000 };

short spcOpnCnt = 60;
ccFileList GateHackOutFileList = { 18, 0 };
int partyStrategy;
unsigned char spcConditionEffectFlag;
int spcMotherFlag;
ccFileList spcTempFileList;
int gateHackingOutID;
short spcCheckInBattleOld;
short spcBattleCondition;

/*
================
ccVectorLength2D
================
*/
// invented name: the length of a position's XY part (retail inlines it; its
// vector copy is no local of the caller)
inline float ccVectorLength2D( float *pos )
{
    float temp[4];

    sceVu0CopyVector( temp, pos );
    temp[2] = 0.0f;
    temp[3] = 1.0f;
    return sqrtf( sceVu0InnerProduct( temp, temp ) );
}

/*
================
ccSPC::SearchFreeRegistry
================
*/
// invented name: the index of the first unused registry, -1 when all are used
inline int ccSPC::SearchFreeRegistry()
{
    int i;

    for ( i = 0; i < 5; i++ )
    {
        if ( registry[i].id == -1 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
ccSPC::LoadBodyCcs
================
*/
// invented name: queues a character's body file and returns its stream
inline ccStream *ccSPC::LoadBodyCcs( int spcID )
{
    if ( spcID < 0 )
    {
        return 0;
    }
    spcTempFileList.category = 9;
    spcTempFileList.name = ccGetCharParam( (unsigned short)spcID )->base.ccsname;
    ccLoadFLAddOne( &spcTempFileList );
    return ccStream::GetCCSAdrs( ccGetCharParam( (unsigned short)spcID )->base.ccsname );
}

/*
================
ccSPC::LoadWeaponCcs
================
*/
// invented name: queues a weapon's file and returns its stream
inline ccStream *ccSPC::LoadWeaponCcs( int listNum, int weaponID )
{
    ccEquipmentParam *ep;
    ccSPCRegistry *rp;

    if ( weaponID < 0 )
    {
        return 0;
    }
    rp = &registry[listNum];
    spcTempFileList.category = 7;
    ep = ccGetJobWeaponParam( ccGetCharParam( rp->id )->job, weaponID );
    spcTempFileList.name = ep->ccsname;
    ccLoadFLAddOne( &spcTempFileList );
    return ccStream::GetCCSAdrs( ep->ccsname );
}

/*
================
ccSPC::Sleep
================
*/
// invented name: stops every registered character and puts its thread to sleep
inline void ccSPC::Sleep()
{
    int i;
    ccSpcChar *sp;

    for ( i = 0; i < 5; i++ )
    {
        if ( registry[i].id != -1 )
        {
            sp = registry[i].charPtr;
            sp->moveFlag = 0;
            sp->stopFlag = 1;
            sp->runFlag = 0;
            ccDeleteCmnd( sp );
            ccSleepThread( sp->tptr );
        }
    }
}

/*
================
ccSetParamWeapon
================
*/
// invented name: records a weapon in a character's parameters (retail loads
// the weapon before the parameters, as for a helper's arguments)
inline void ccSetParamWeapon( ccSpcParam *param, short weaponID )
{
    param->equipment.weapon = weaponID;
}

#ifdef NON_MATCHING
/*
================
ccSpcChar::ResetArmsEffect
================
*/
// invented name: restarts the arms effect's trails
inline void ccSpcChar::ResetArmsEffect()
{
    if ( weaponPos[0] || weaponPos[1] || weaponPos[2] || weaponPos[3] )
    {
        switch ( ( (ccSpcParam *)personality )->job )
        {
        case 0:
            weaponEffR->iNum = 0;
            weaponEffR->iFlag = 0;
            weaponEffL->iNum = 0;
            weaponEffL->iFlag = 0;
            break;
        case 1:
        case 2:
        case 4:
        case 5:
            weaponEffR->iNum = 0;
            weaponEffR->iFlag = 0;
            break;
        case 3:
            weaponEffL->iNum = 0;
            weaponEffL->iFlag = 0;
            break;
        }
    }
}
#endif

/*
================
ccSpcChar::ccSpcChar
================
*/
ccSpcChar::ccSpcChar()
{
    int i;

    pauseSW = 0;
    dispSW = 1;
    restraintSW = 0;
    moveFlag = 0;
    stopFlag = 1;
    runFlag = 0;
    ghostFlag = 0;
    noDeathFlag = 0;
    weaponChangeSW = 0;
    exitFlag = 0;
    trajectorySW = 0;
    recallFlag = 0;
    lostHeadFlag = 0;
    partyFlag = 0;
    armsEffectSW = 0;
    status = 0;
    actNum = 0;
    actNumOld = 0;
    atkAnmCnt = 0;
    anmFlag = 0;
    deathCnt = 0;
    actCnt = 0;
    reactCnt = 0;
    stopCnt = 0;
    transferLag = 0;
    speed = 0.0f;
    speedRate = 1.0f;
    nowSpeed = 0.0f;
    cloak = 1.0f;
    cnt = 0;
    id = -1;
    cycle = rand() >> 3;
    consecutiveCnt = 30;
    walkRunCnt = 0;
    attack = 0;
    ai = 0;
    modelWeaponL = 0;
    modelWeaponR = 0;
    weaponEffL = 0;
    weaponEffR = 0;
    for ( i = 0; i < 4; i++ )
    {
        weaponPos[i] = 0;
    }
}

/*
================
ccSpcChar::~ccSpcChar
================
*/
ccSpcChar::~ccSpcChar()
{
    if ( modelWeaponL )
    {
        delete modelWeaponL;
    }
    if ( modelWeaponR )
    {
        delete modelWeaponR;
    }
    if ( weaponEffL )
    {
        delete weaponEffL;
    }
    if ( weaponEffR )
    {
        delete weaponEffR;
    }
    if ( ai )
    {
        delete ai;
    }
}

/*
================
ccSpcChar::SetActNum
================
*/
void ccSpcChar::SetActNum( int n )
{
    actNum = n;
}

/*
================
ccSpcChar::SetActNumOld
================
*/
void ccSpcChar::SetActNumOld( int n )
{
    actNumOld = n;
}

/*
================
ccSpcChar::EquipWeapon
================
*/
void ccSpcChar::EquipWeapon()
{
    char name[32];

    if ( weaponChangeSW == 1 )
    {
        ccsWeapon = ccSpcManager.registry[SpcListNum].weaponNew;
        ccSetParamWeapon( (ccSpcParam *)personality,
                          ccSpcManager.registry[SpcListNum].equip.weapon );
    }
    else
    {
        ccsWeapon = ccSpcManager.registry[SpcListNum].weapon;
        ccSpcManager.ClearReserveWeapon( SpcListNum );
    }
    switch ( ( (ccSpcParam *)personality )->job )
    {
    case 1:
    case 2:
        ccMakeModelName( name, ccsWeapon->ccsName, 0 );
        if ( modelWeaponR )
        {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( name ) );
        objHandR->SetModel( modelWeaponR );
        weaponPos[0] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w01", 1 );
        weaponPos[1] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w02", 1 );
        if ( weaponEffR == 0 )
        {
            weaponEffR = new ccLattice( 2, 0 );
        }
        break;
    case 0:
        ccMakeModelName( name, ccsWeapon->ccsName, 1 );
        if ( modelWeaponR )
        {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( name ) );
        objHandR->SetModel( modelWeaponR );
        ccMakeModelName( name, ccsWeapon->ccsName, 2 );
        if ( modelWeaponL )
        {
            delete modelWeaponL;
        }
        modelWeaponL = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( name ) );
        objHandL->SetModel( modelWeaponL );
        weaponPos[0] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w01", 1 );
        weaponPos[1] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w02", 1 );
        weaponPos[2] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w03", 1 );
        weaponPos[3] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w04", 1 );
        if ( weaponEffL == 0 )
        {
            weaponEffL = new ccLattice( 2, 0 );
        }
        if ( weaponEffR == 0 )
        {
            weaponEffR = new ccLattice( 2, 0 );
        }
        break;
    case 3:
        ccMakeModelName( name, ccsWeapon->ccsName, 0 );
        if ( modelWeaponL )
        {
            delete modelWeaponL;
        }
        modelWeaponL = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( name ) );
        objHandL->SetModel( modelWeaponL );
        weaponPos[0] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w01", 1 );
        weaponPos[1] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w02", 1 );
        if ( weaponEffL == 0 )
        {
            weaponEffL = new ccLattice( 2, 0 );
        }
        break;
    case 5:
        ccMakeModelName( name, ccsWeapon->ccsName, 0 );
        if ( modelWeaponR )
        {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( name ) );
        objHandR->SetModel( modelWeaponR );
        weaponPos[0] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w01", 1 );
        weaponPos[1] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w02", 1 );
        if ( weaponEffR == 0 )
        {
            weaponEffR = new ccLattice( 2, 0 );
        }
        break;
    case 4:
        ccMakeModelName( name, ccsWeapon->ccsName, 0 );
        if ( modelWeaponR )
        {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( name ) );
        objHandR->SetModel( modelWeaponR );
        weaponPos[0] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w02", 1 );
        weaponPos[1] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w01", 1 );
        weaponPos[2] = (ccDummyPosRotChunk *)ccsWeapon->GetChunkAdrsF( "DMY_xdummy_w03", 1 );
        if ( weaponEffR == 0 )
        {
            weaponEffR = new ccLattice( 3, 0 );
        }
        break;
    default:
        ccASSERT( 0 );
    }
}

/*
================
ccSpcChar::DeleteWeaponCCS
================
*/
void ccSpcChar::DeleteWeaponCCS()
{
    ccSpcManager.ChangeWeaponOldNewCcs( SpcListNum );
}

/*
================
ccSpcChar::ArmsEffect
================
*/
void ccSpcChar::ArmsEffect()
{
    int asw;

    if ( weaponPos[0] || weaponPos[1] || weaponPos[2] || weaponPos[3] )
    {
        switch ( ( (ccSpcParam *)personality )->job )
        {
        case 0:
            sceVu0ApplyMatrix( weaponEffPos[0], objHandR->lwMatrix, weaponPos[0]->pos );
            sceVu0ApplyMatrix( weaponEffPos[1], objHandL->lwMatrix, weaponPos[1]->pos );
            sceVu0ApplyMatrix( weaponEffPos[2], objHandR->lwMatrix, weaponPos[2]->pos );
            sceVu0ApplyMatrix( weaponEffPos[3], objHandL->lwMatrix, weaponPos[3]->pos );
            weaponEffPos[0][3] = 1.0f;
            weaponEffPos[1][3] = 1.0f;
            weaponEffPos[2][3] = 1.0f;
            weaponEffPos[3][3] = 1.0f;
            weaponEffR->ClearCnt();
            weaponEffL->ClearCnt();
            asw = ccGetEquipParam( 0, ( (ccSpcParam *)personality )->equipment.weapon )->auraSW;
            if ( trajectorySW || asw != -1 )
            {
                weaponEffR->NextVertex();
                weaponEffR->SetPos( weaponEffPos[0], 0 );
                weaponEffR->SetPos( weaponEffPos[2], 1 );
                weaponEffL->NextVertex();
                weaponEffL->SetPos( weaponEffPos[1], 0 );
                weaponEffL->SetPos( weaponEffPos[3], 1 );
                if ( !GetTrajectorySW() || ( GetTrajectorySW() == 1 && asw != -1 && skillID == 1 ) )
                {
                    _SetArmsEffectColor( asw );
                }
            }
            weaponEffR->Disp();
            weaponEffL->Disp();
            break;
        case 4:
            sceVu0ApplyMatrix( weaponEffPos[0], objHandR->lwMatrix, weaponPos[0]->pos );
            sceVu0ApplyMatrix( weaponEffPos[1], objHandR->lwMatrix, weaponPos[1]->pos );
            sceVu0ApplyMatrix( weaponEffPos[2], objHandR->lwMatrix, weaponPos[2]->pos );
            weaponEffPos[0][3] = 1.0f;
            weaponEffPos[1][3] = 1.0f;
            weaponEffPos[3][3] = 1.0f;
            weaponEffR->ClearCnt();
            asw = ccGetEquipParam( 4, ( (ccSpcParam *)personality )->equipment.weapon )->auraSW;
            if ( trajectorySW || asw != -1 )
            {
                weaponEffR->NextVertex();
                weaponEffR->SetPos( weaponEffPos[1], 0 );
                weaponEffR->SetPos( weaponEffPos[0], 1 );
                weaponEffR->SetPos( weaponEffPos[2], 2 );
                if ( !GetTrajectorySW() || ( GetTrajectorySW() == 1 && asw != -1 && skillID == 1 ) )
                {
                    _SetArmsEffectColor( asw );
                }
            }
            weaponEffR->Disp();
            break;
        case 1:
            asw = ccGetEquipParam( 1, ( (ccSpcParam *)personality )->equipment.weapon )->auraSW;
            goto sword;
        case 2:
            asw = ccGetEquipParam( 2, ( (ccSpcParam *)personality )->equipment.weapon )->auraSW;
            goto sword;
        case 5:
            asw = ccGetEquipParam( 5, ( (ccSpcParam *)personality )->equipment.weapon )->auraSW;
        sword:
            sceVu0ApplyMatrix( weaponEffPos[0], objHandR->lwMatrix, weaponPos[0]->pos );
            sceVu0ApplyMatrix( weaponEffPos[1], objHandR->lwMatrix, weaponPos[1]->pos );
            weaponEffPos[0][3] = 1.0f;
            weaponEffPos[1][3] = 1.0f;
            weaponEffR->ClearCnt();
            if ( trajectorySW || asw != -1 )
            {
                weaponEffR->NextVertex();
                weaponEffR->SetPos( weaponEffPos[1], 0 );
                weaponEffR->SetPos( weaponEffPos[0], 1 );
                if ( !GetTrajectorySW() || ( GetTrajectorySW() == 1 && asw != -1 && skillID == 1 ) )
                {
                    _SetArmsEffectColor( asw );
                }
            }
            weaponEffR->Disp();
            break;
        case 3:
            sceVu0ApplyMatrix( weaponEffPos[0], objHandL->lwMatrix, weaponPos[0]->pos );
            sceVu0ApplyMatrix( weaponEffPos[1], objHandL->lwMatrix, weaponPos[1]->pos );
            weaponEffPos[0][3] = 1.0f;
            weaponEffPos[1][3] = 1.0f;
            weaponEffL->ClearCnt();
            asw = ccGetEquipParam( 3, ( (ccSpcParam *)personality )->equipment.weapon )->auraSW;
            if ( trajectorySW || asw != -1 )
            {
                weaponEffL->NextVertex();
                weaponEffL->SetPos( weaponEffPos[1], 0 );
                weaponEffL->SetPos( weaponEffPos[0], 1 );
                if ( !GetTrajectorySW() || ( GetTrajectorySW() == 1 && asw != -1 && skillID == 1 ) )
                {
                    _SetArmsEffectColor( asw );
                }
            }
            weaponEffL->Disp();
            break;
        default:
            ccASSERT( 0 );
        }
    }
}

/*
================
ccSpcChar::ClearArmsEffect
================
*/
// OPEN: 11 of 41 words, register/schedule: retail loads the lattice pointer
// before the constant. Exact when the four stores are a ccLattice inline
// setting cFlag = 1, which lattice.h lacks (checked on a scratch copy).
#ifdef NON_MATCHING // 0059e3b0 ClearArmsEffect__9ccSpcCharFv
void ccSpcChar::ClearArmsEffect()
{
    if ( weaponPos[0] || weaponPos[1] || weaponPos[2] || weaponPos[3] )
    {
        switch ( ( (ccSpcParam *)personality )->job )
        {
        case 0:
            weaponEffR->cFlag = 1;
            weaponEffL->cFlag = 1;
            break;
        case 1:
        case 2:
        case 4:
        case 5:
            weaponEffR->cFlag = 1;
            break;
        case 3:
            weaponEffL->cFlag = 1;
            break;
        }
    }
}
#endif

/*
================
ccSpcChar::SetArmsEffectColor
================
*/
void ccSpcChar::SetArmsEffectColor( int sid )
{
    int c;

    c = ccSkillCheckTypeAttribute( ccGetSkillParam( sid )->type );
    _SetArmsEffectColor( c );
}

/*
================
ccSpcChar::_SetArmsEffectColor
================
*/
void ccSpcChar::_SetArmsEffectColor( int c )
{
    switch ( ( (ccSpcParam *)personality )->job )
    {
    case 0:
        weaponEffL->color = c;
        weaponEffR->color = c;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        weaponEffR->color = c;
        break;
    case 3:
        weaponEffL->color = c;
        break;
    default:
        ccASSERT( 0 );
    }
}

/*
================
ccSpcChar::StartArmsEffect
================
*/
void ccSpcChar::StartArmsEffect( int sid )
{
    int n;

    if ( ccSkillCheckType( sid ) == 0 )
    {
        n = ccGetArmsEffectAttribute( ccSkillCheckTypeAttribute( ccGetSkillParam( sid )->type ) );
        if ( n )
        {
            if ( armsEffectSW == 0 )
            {
                armsEffectSW = 1;
                switch ( ( (ccSpcParam *)personality )->job )
                {
                case 0:
                    startParticleEffect2( &weaponEffPos[0], &weaponEffPos[2], n, &armsEffectSW );
                    startParticleEffect2( &weaponEffPos[1], &weaponEffPos[3], n, &armsEffectSW );
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    startParticleEffect2( &weaponEffPos[0], &weaponEffPos[1], n, &armsEffectSW );
                    break;
                default:
                    ccASSERT( 0 );
                }
            }
        }
        else
        {
            armsEffectSW = 0;
        }
    }
}

/*
================
ccSpcChar::CheckAction
================
*/
int ccSpcChar::CheckAction( int actType )
{
    switch ( actType )
    {
    case 0:
        if ( skillStatus == 0 && actNum < 7 )
        {
            return 1;
        }
        break;
    case 3:
        if ( skillID < 2 )
        {
            if ( actNum == 15 || actNum == 16 )
            {
                return 1;
            }
            if ( skillStatus == 0 && actNum < 7 )
            {
                return 1;
            }
        }
        break;
    case 6:
    case 7:
        if ( skillID < 2 )
        {
            if ( actNum == 15 || actNum == 16 )
            {
                return 1;
            }
            if ( skillStatus == 0 && actNum < 9 )
            {
                return 1;
            }
        }
        break;
    case 1:
        if ( skillID < 2 && skillStatus == 0 && actNum < 5 )
        {
            return 1;
        }
        break;
    case 2:
        if ( actNum != 15 && actNum != 16 && actNum != 7 && actNum != 8 && actNum != 9 )
        {
            return 1;
        }
        break;
    case 4:
        if ( skillID < 2 && skillStatus == 0 && ( actNum == 6 || actNum == 5 ) )
        {
            return 1;
        }
        break;
    case 5:
        if ( actNum == 0 )
        {
            return 1;
        }
        break;
    }
    return 0;
}

/*
================
ccSpcChar::DistanceToTarget
================
*/
// OPEN: 16 of 48 words, register/schedule: this and tt swap registers and the
// base loads come early. Exact when both widths go through an inline accessor
// ccCharBaseParam *GetBaseParam() of ccChar, which common.h lacks (checked on
// a scratch copy).
#ifdef NON_MATCHING // 0059e860 DistanceToTarget__9ccSpcCharFP6ccChar
float ccSpcChar::DistanceToTarget( ccChar *tt )
{
    float result;
    float ap[4];
    float tp[4];

    result = 100000.0f;
    if ( ccCheckTarget( tt ) )
    {
        sceVu0CopyVector( tp, tt->posP );
        sceVu0SubVector( ap, tp, posP );
        ap[2] = 0.0f;
        ap[3] = 1.0f;
        result = sqrtf( sceVu0InnerProduct( ap, ap ) ) -
                 ( tt->base->width + base->width );
    }
    return result;
}
#endif

/*
================
ccSpcChar::CheckBootStatus
================
*/
int ccSpcChar::CheckBootStatus()
{
    return ccSpcManager.registry[SpcListNum].bootParam;
}

/*
================
ccSpcChar::SetBootStatus
================
*/
void ccSpcChar::SetBootStatus( int cmd )
{
    if ( ( cmd & 4 ) && ai )
    {
        ai->ManualMode();
    }
    if ( cmd & 1 )
    {
        actNum = 2;
        if ( condition.dead == 0 )
        {
            bodyHit.HitEnable();
        }
    }
    if ( cmd & 2 )
    {
        actNum = 14;
        transferLag = 0;
        transparency = 0.0f;
        cloak = 0.0f;
        bodyHit.HitDisable();
    }
    if ( cmd & 8 )
    {
        actNum = 13;
        transferLag = 1;
        transparency = 0.0f;
        cloak = 0.0f;
        bodyHit.HitDisable();
    }
}

/*
================
ccSpcChar::RequestChatCmd
================
*/
void ccSpcChar::RequestChatCmd( int cmd, ccChar *tp, int sid )
{
    if ( ai )
    {
        ai->RequestChatCmd( cmd, tp, sid );
    }
}

/*
================
ccSpcChar::TransferIn
================
*/
void ccSpcChar::TransferIn()
{
    actNum = 13;
    actNumOld = 13;
    actCnt = 0;
}

/*
================
ccSpcChar::TransferOut
================
*/
void ccSpcChar::TransferOut()
{
    if ( dispSW && cloak != 0.0f )
    {
        ConditionAdjustment();
        if ( condition.dead == 4 || ( actNum != 2 && actNum != 4 ) )
        {
            actNum = 12;
            actNumOld = -1;
        }
        else
        {
            actNum = 12;
            actNumOld = 12;
        }
        anmFlag = 0;
        actCnt = 0;
        moveFlag = 0;
        bodyHit.HitDisable();
    }
    if ( ai )
    {
        if ( !ai->manualSW )
        {
            ccDeleteCmnd( this );
        }
    }
    else
    {
        ccDeleteCmnd( this );
    }
}

/*
================
ccSpcChar::ManualModeAI
================
*/
void ccSpcChar::ManualModeAI( int ev )
{
    if ( ev == 1 && checkPartyAnnihilation() == 0 )
    {
        if ( condition.dead )
        {
            condition.dead = 0;
            cloak = 1.0f;
            ghostFlag = 0;
            bodyHit.HitEnable();
        }
        if ( actNum == 9 || actNum == 10 || actNum == 11 )
        {
            actNum = 2;
            actNumOld = -1;
        }
    }
    if ( ai )
    {
        ai->ManualMode();
    }
}

/*
================
ccSpcChar::ConditionAdjustment
================
*/
void ccSpcChar::ConditionAdjustment()
{
    switch ( condition.dead )
    {
    case 5:
        HP = maxHP;
        SP = 0;
        bodyHit.HitEnable();
        condition.dead = 0;
        ghostFlag = 0;
        cloak = 1.0f;
        restraintSW = 0;
        cnt = 0;
        if ( actNum != 2 )
        {
            actNum = 2;
            actNumOld = -1;
        }
        break;
    case 2:
    case 3:
    case 4:
        HP = 0;
        SP = 0;
        bodyHit.HitDisable();
        ClearCondition( (ccSpcParam *)personality );
        ClearConditionEffect();
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
        restraintSW = 0;
        moveFlag = 0;
        trajectorySW = 0;
        cnt = 0;
        if ( actNum == 9 || actNum == 10 )
        {
            actNum = 2;
            actNumOld = -1;
        }
        break;
    }
}

/*
================
ccSpcChar::HitCheck
================
*/
int ccSpcChar::HitCheck( float *movePos )
{
    int result;
    int msk;
    float dd;
    float spd;
    float ap[4];
    float bp[4];
    float hp1[4];
    float hp2[4];

    result = 0;
    sceVu0CopyVector( hp1, movePos );
    hp1[0] += pos[0];
    hp1[1] += pos[1];
    hp1[2] += pos[2];
    hp1[3] = 1.0f;
    hp1[2] = ccLandHitCheck( hp1, 0x20000001 );
    sceVu0CopyVector( bodyHit.pos, hp1 );
    bodyHit.radius = base->width + nowSpeed;
    if ( !( base->type & 1 ) && game->area == 1 && !worldman->CheckEventArea() )
    {
        dd = ccVectorLength2D( posP );
        if ( dd > 7000.0f )
        {
            return result;
        }
    }
    if ( actNum == 14 || condition.dead == 4 )
    {
        bodyHit.HitDisable();
    }
    if ( CheckControlMode() )
    {
        msk = bodyHit.mask;
        bodyHit.mask = -8;
    }
    if ( bodyHit.CollisionDetection() )
    {
        if ( hitResultCharType & 2 )
        {
            result |= 1;
        }
        sceVu0AddVector( hp1, movePos, bodyHit.offset );
        hp1[0] += pos[0];
        hp1[1] += pos[1];
        hp1[2] += pos[2];
        hp1[3] = 1.0f;
        hp1[2] = ccLandHitCheck( hp1, 0x20000001 );
        sceVu0CopyVector( bodyHit.pos, hp1 );
        if ( bodyHit.CollisionDetection() )
        {
            if ( hitResultCharType & 2 )
            {
                result |= 1;
            }
            sceVu0AddVector( hp2, hp1, bodyHit.offset );
            hp2[2] = ccLandHitCheck( hp2, 0x20000001 );
            hp2[3] = 1.0f;
            sceVu0AddVector( hp1, hp1, hp2 );
            sceVu0ScaleVector( hp1, hp1, 0.5f );
            hp1[3] = 1.0f;
            hp1[2] = ccLandHitCheck( hp1, 0x20000001 );
        }
        sceVu0CopyVector( ap, pos );
        sceVu0CopyVector( bp, hp1 );
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        if ( ccHitCheckLM2( ap, bp, 0x40000001 ) != -1.0f )
        {
            ccVu0ClearVector( movePos );
        }
        else
        {
            sceVu0SubVector( movePos, hp1, pos );
            sceVu0SubVector( ap, hp1, pos );
            ap[2] = 0.0f;
            ap[3] = sqrtf( sceVu0InnerProduct( ap, ap ) );
        }
        sceVu0CopyVector( ap, pos );
        sceVu0AddVector( bp, pos, movePos );
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        bp[3] = 1.0f;
        if ( ccHitCheckLM2( ap, bp, 0x40000001 ) != -1.0f )
        {
            ccVu0ClearVector( movePos );
        }
        spd = runFlag ? 8.0f : 1.0f;
        if ( movePos[0] < spd && movePos[0] > -spd && movePos[1] < spd && movePos[1] > -spd )
        {
            result |= 2;
        }
    }
    else
    {
        sceVu0CopyVector( ap, pos );
        sceVu0CopyVector( bp, hp1 );
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        if ( ccHitCheckLM2( ap, bp, 0x40000001 ) != -1.0f )
        {
            ccVu0ClearVector( movePos );
        }
    }
    if ( CheckControlMode() )
    {
        bodyHit.mask = msk;
    }
    return result;
}

/*
================
ccSpcChar::CheckSpRegeneSpeed
================
*/
int ccSpcChar::CheckSpRegeneSpeed()
{
    if ( moveFlag || skillID )
    {
        return 0;
    }
    return 1;
}

/*
================
ccSpcChar::CheckChangeEquip
================
*/
int ccSpcChar::CheckChangeEquip()
{
    if ( condition.hold )
    {
        return 1;
    }
    if ( condition.sleep )
    {
        return 2;
    }
    if ( condition.paralysis )
    {
        return 3;
    }
    if ( condition.charm )
    {
        return 4;
    }
    if ( condition.confusion )
    {
        return 5;
    }
    if ( skillID > 1 )
    {
        return 7;
    }
    if ( actNum == 12 || actNum == 13 )
    {
        return 8;
    }
    if ( actNum == 14 )
    {
        return 9;
    }
    return 0;
}

/*
================
ccSpcChar::ChangeEquipReport
================
*/
void ccSpcChar::ChangeEquipReport( int stat )
{
    if ( base->id )
    {
        switch ( stat )
        {
        case 0:
            ai->ChatMessageEquipOK();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
            ai->ChatMessageEquipNOT( 0 );
            break;
        case 7:
            ai->ChatMessageEquipNOT( 1 );
            break;
        }
    }
}

/*
================
ccSpcChar::CheckSysMsgID
================
*/
int ccSpcChar::CheckSysMsgID()
{
    int result;

    result = -1;
    if ( ai )
    {
        result = ai->sysMsg.id;
    }
    return result;
}

/*
================
ccSpcChar::CheckControlMode
================
*/
int ccSpcChar::CheckControlMode()
{
    int result;

    result = 0;
    if ( ai )
    {
        result = ai->manualSW;
    }
    return result;
}

/*
================
ccSPC::~ccSPC
================
*/
ccSPC::~ccSPC()
{
    int i;

    for ( i = 0; i < 3; i++ )
    {
        ccPartyManager.memberChar[i] = 0;
    }
}

/*
================
ccSPC::Initialise
================
*/
void ccSPC::Initialise()
{
    int i;
    ccSPCRegistry *rp;

    registryNum = 1;
    spcConditionEffectFlag = 1;
    registry[0].id = (unsigned short)ccGetCharParam( 0 )->base.id;
    registry[0].partyFlag = 1;
    registry[0].bootParam = 0;
    registry[0].reserveWeapon = -1;
    registry[0].oldWeapon = -1;
    registry[0].equip.head = registry[0].equip.body = registry[0].equip.arm =
        registry[0].equip.leg = registry[0].equip.weapon = -1;
    registry[0].charPtr = 0;
    registry[0].body = 0;
    registry[0].weapon = 0;
    registry[0].weaponNew = 0;
    for ( i = 1; i < 5; i++ )
    {
        rp = &registry[i];
        rp->id = -1;
        rp->partyFlag = 0;
        rp->bootParam = 0;
        rp->reserveWeapon = -1;
        rp->oldWeapon = -1;
        rp->equip.head = rp->equip.body = rp->equip.arm = rp->equip.leg = rp->equip.weapon = -1;
        rp->charPtr = 0;
        rp->body = 0;
        rp->weapon = 0;
        rp->weaponNew = 0;
    }
}

/*
================
ccSPC::CheckSpc
================
*/
int ccSPC::CheckSpc( int spcID )
{
    int i;

    for ( i = 0; i < 5; i++ )
    {
        if ( registry[i].id == (unsigned short)spcID )
        {
            return i;
        }
    }
    return -1;
}

/*
================
ccSPC::EntrySpc
================
*/
int ccSPC::EntrySpc( int spcID )
{
    ccSPCRegistry *rp;
    int n;

    if ( registryNum == 5 )
    {
        return -1;
    }
    n = CheckSpc( spcID );
    if ( n != -1 )
    {
        return n;
    }
    n = SearchFreeRegistry();
    registryNum++;
    rp = &registry[n];
    rp->id = (unsigned short)spcID;
    return n;
}

/*
================
ccSPC::DelSpc
================
*/
void ccSPC::DelSpc( int listNum )
{
    ccSPCRegistry *rp;

    rp = &registry[listNum];
    DelWeaponCcs( listNum, rp->equip.weapon );
    rp->equip.weapon = -1;
    rp->weapon = 0;
    DelBodyCcs( rp->id );
    rp->body = 0;
    rp->id = -1;
    rp->partyFlag = 0;
    rp->bootParam = 0;
    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->equip.head = rp->equip.body = rp->equip.arm = rp->equip.leg = rp->equip.weapon = -1;
    rp->charPtr = 0;
    rp->body = 0;
    rp->weapon = 0;
    rp->weaponNew = 0;
    registryNum--;
}

/*
================
ccSPC::DelBodyCcs
================
*/
void ccSPC::DelBodyCcs( int spcID )
{
    if ( spcID >= 0 )
    {
        spcTempFileList.category = 9;
        spcTempFileList.name = ccGetCharParam( (unsigned short)spcID )->base.ccsname;
        ccFileListDeleteOne( &spcTempFileList );
    }
}

/*
================
ccSPC::DelWeaponCcs
================
*/
void ccSPC::DelWeaponCcs( int listNum, int weaponID )
{
    ccEquipmentParam *ep;
    ccSPCRegistry *rp;

    if ( weaponID >= 0 )
    {
        rp = &registry[listNum];
        spcTempFileList.category = 7;
        ep = ccGetJobWeaponParam( ccGetCharParam( rp->id )->job, weaponID );
        spcTempFileList.name = ep->ccsname;
        ccFileListDeleteOne( &spcTempFileList );
    }
}

/*
================
ccSPC::ChangeEquip
================
*/
void ccSPC::ChangeEquip( int category, int listNum, int newEquipID )
{
    switch ( category )
    {
    case 6:
        ChangeHelmet( listNum, newEquipID );
        break;
    case 7:
        ChangeArmor( listNum, newEquipID );
        break;
    case 8:
        ChangeGlove( listNum, newEquipID );
        break;
    case 9:
        ChangeBoots( listNum, newEquipID );
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        ChangeWeapon( listNum, newEquipID );
        break;
    }
}

/*
================
ccSPC::ChangeHelmet
================
*/
void ccSPC::ChangeHelmet( int listNum, int newHelmetID )
{
    ccSPCRegistry *rp;
    int oldHelmet;

    rp = &registry[listNum];
    oldHelmet = rp->equip.head;
    if ( oldHelmet != newHelmetID )
    {
        rp->equip.head = newHelmetID;
    }
}

/*
================
ccSPC::ChangeArmor
================
*/
void ccSPC::ChangeArmor( int listNum, int newArmorID )
{
    ccSPCRegistry *rp;
    int oldArmor;

    rp = &registry[listNum];
    oldArmor = rp->equip.body;
    if ( oldArmor != newArmorID )
    {
        rp->equip.body = newArmorID;
    }
}

/*
================
ccSPC::ChangeGlove
================
*/
void ccSPC::ChangeGlove( int listNum, int newGloveID )
{
    ccSPCRegistry *rp;
    int oldGlove;

    rp = &registry[listNum];
    oldGlove = rp->equip.arm;
    if ( oldGlove != newGloveID )
    {
        rp->equip.arm = newGloveID;
    }
}

/*
================
ccSPC::ChangeBoots
================
*/
void ccSPC::ChangeBoots( int listNum, int newBootsID )
{
    ccSPCRegistry *rp;
    int oldBoots;

    rp = &registry[listNum];
    oldBoots = rp->equip.leg;
    if ( oldBoots != newBootsID )
    {
        rp->equip.leg = newBootsID;
    }
}

/*
================
ccSPC::ChangeWeapon
================
*/
void ccSPC::ChangeWeapon( int listNum, int newWeaponID )
{
    ccSPCRegistry *rp;
    int reserveWeapon;
    int oldWeapon;

    rp = &registry[listNum];
    oldWeapon = rp->equip.weapon;
    reserveWeapon = rp->reserveWeapon;
    if ( reserveWeapon == -1 )
    {
        if ( oldWeapon == newWeaponID )
        {
            return;
        }
    }
    else if ( oldWeapon == newWeaponID )
    {
        DelWeaponCcs( listNum, reserveWeapon );
        rp->equip.weapon = rp->oldWeapon;
        rp->reserveWeapon = -1;
        rp->oldWeapon = -1;
        rp->weaponNew = 0;
        rp->charPtr->weaponChangeSW = 0;
        return;
    }
    else
    {
        if ( reserveWeapon == newWeaponID )
        {
            return;
        }
        DelWeaponCcs( listNum, reserveWeapon );
    }
    rp->reserveWeapon = newWeaponID;
    if ( rp->oldWeapon == -1 )
    {
        rp->oldWeapon = rp->equip.weapon;
    }
    rp->equip.weapon = newWeaponID;
    if ( rp->charPtr )
    {
        rp->weaponNew = LoadWeaponCcs( listNum, newWeaponID );
        rp->charPtr->weaponChangeSW = 1;
    }
    else
    {
        rp->weapon = LoadWeaponCcs( listNum, newWeaponID );
    }
}

/*
================
ccSPC::ChangeWeaponOldNewCcs
================
*/
void ccSPC::ChangeWeaponOldNewCcs( int listNum )
{
    ccSPCRegistry *rp;

    rp = &registry[listNum];
    DelWeaponCcs( listNum, rp->oldWeapon );
    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->weapon = rp->weaponNew;
    rp->weaponNew = 0;
}

/*
================
ccSPC::ClearReserveWeapon
================
*/
void ccSPC::ClearReserveWeapon( int listNum )
{
    ccSPCRegistry *rp;

    rp = &registry[listNum];
    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->weaponNew = 0;
}

/*
================
ccSPC::SetParty
================
*/
// OPEN: 32 of 49 words, register/schedule: retail keeps i in a2, j in a3 and
// the member id in t0; retail records n in v0 with no visible use. Tried every
// declaration order, n holding the member id, swapped compare operands.
#ifdef NON_MATCHING // 0059fe80 SetParty__5ccSPCFv
void ccSPC::SetParty()
{
    int i;
    int j;
    int n = 0;  // the debug info records it; nothing reads it

    for ( i = 0; i < 3; i++ )
    {
        if ( ccPartyManager.memberID[i] != -1 )
        {
            for ( j = 0; j < 5; j++ )
            {
                if ( ccPartyManager.memberID[i] == registry[j].id )
                {
                    goto found;
                }
            }
            ccASSERT( 0 );
        found:
            ccPartyManager.memberChar[i] = registry[j].charPtr;
        }
    }
}
#endif

/*
================
ccGetStartPositions
================
*/
void ccGetStartPositions( int f1, int f2, int f3 )
{
    STPOS *sp;
    int i;
    int n;
    int spcID;

    sp = StartPos;
    sp[0].type = 0.0f;
    sp[1].type = f1;
    sp[2].type = f2;
    sp[3].type = f3;
    // the world places each STPOS: its position follows the leading float
    worldman->SetCharPosition( (float *)&sp[0], (float *)&sp[1],
                               (float *)&sp[2], (float *)&sp[3] );
    sp[0].pos[0] = sp[0].xp;
    sp[0].pos[1] = sp[0].yp;
    sp[0].pos[2] = sp[0].zp;
    sp[0].pos[3] = 1.0f;
    *(u_long128 *)sp[0].dirc = 0;
    sp[0].dirc[2] = sp[0].rot_z;
    for ( i = 1; i < 5; i++ )
    {
        spcID = ccSpcManager.registry[i].id;
        if ( spcID != -1 )
        {
            n = ccPartyManager.CheckMemberID( spcID );
            if ( n == -1 )
            {
                ccVu0ClearVector( sp[i].pos );
                *(u_long128 *)sp[i].dirc = 0;
            }
            else
            {
                sp[i].pos[0] = sp[n].xp;
                sp[i].pos[1] = sp[n].yp;
                sp[i].pos[2] = sp[n].zp;
                sp[i].pos[3] = 1.0f;
                *(u_long128 *)sp[i].dirc = 0;
                sp[i].dirc[2] = sp[n].rot_z;
            }
        }
    }
}

/*
================
ccSPC::Reboot
================
*/
#ifdef NON_MATCHING
// invented name: reloads a registry's files and recreates its character
inline ccSpcChar *ccSPC::BootRegistry( int listNum, int spcID )
{
    ccSPCRegistry *rp;

    rp = &registry[listNum];
    rp->charPtr = 0;
    rp->body = 0;
    rp->weapon = 0;
    rp->body = ccStream::GetCCSAdrs( ccGetCharParam( rp->id )->base.ccsname );
    rp->equip = ccGetCharParam( rp->id )->equipment;
    rp->weapon = ccStream::GetCCSAdrs(
        ccGetJobWeaponParam( ccGetCharParam( rp->id )->job, rp->equip.weapon )->ccsname );
    return ccSpcStart[( spcID & 0xffff )]( listNum, 0 );
}
#endif

// OPEN: 54 of 125 words, register/schedule: retail forms &registry[i].charPtr
// in s3 before the clearing stores, ours keeps the i * 44 offset. Tried the
// body without a helper (130 words), BootRegistry taking a pointer or a
// reference (130), a local registry pointer (54, kept).
#ifdef NON_MATCHING // 005a00d0 Reboot__5ccSPCFv
void ccSPC::Reboot()
{
    int i;
    int spcID;
    ccSpcChar *sp;
    ccAI *ap;

    for ( i = 0; i < 5; i++ )
    {
        spcID = registry[i].id;
        if ( spcID != -1 )
        {
            sp = registry[i].charPtr = BootRegistry( i, spcID );
            ap = new ccAI( ( spcID & 0xffff ) );
            sp->ai = ap;
            sp->ai->bodyPtr = sp;
            sp->ai->levelOld = sp->base->level;
            sp->ai->ChangeMode( 1, 1 );
            if ( sp->CheckBootStatus() & 4 )
            {
                sp->ai->ManualMode();
            }
        }
    }
    SetParty();
}
#endif

/*
================
ccSPC::DeleteNoPartyMember
================
*/
void ccSPC::DeleteNoPartyMember()
{
}

/*
================
ccSPC::Wakeup
================
*/
// OPEN: 58 of 148 words, size differs. Exact with two inlines the headers lack
// (checked on a scratch copy): one of ccLattice setting iNum = 0 and iFlag = 0,
// for ResetArmsEffect's stores, and an id accessor of ccAIEntry, for
// CheckSysMsgID (without it, 6 words: its result lands in v0, retail's in v1).
#ifdef NON_MATCHING // 005a02e0 Wakeup__5ccSPCFv
void ccSPC::Wakeup()
{
    int i;
    int spcID;
    ccSpcChar *sp;

    for ( i = 0; i < 5; i++ )
    {
        spcID = registry[i].id;
        if ( spcID != -1 )
        {
            sp = registry[i].charPtr;
            if ( sp->partyFlag == 1 )
            {
                sp->skillID = 0;
                sp->skillStatus = 0;
                sp->actNum = 0;
                sp->actNumOld = -1;
                sp->armsEffectSW = 0;
                sp->restraintSW = 0;
                sp->trajectorySW = 0;
                sp->pauseSW = 0;
                sp->moveFlag = 0;
                sp->stopFlag = 1;
                sp->runFlag = 0;
                sp->ConditionAdjustment();
                sp->ResetArmsEffect();
                ccEntryCmnd( sp );
                ccWakeThread( sp->tptr );
            }
        }
    }
    ccAISysMsgSend( 0x1000e, -1, registry[0].charPtr->CheckSysMsgID(), 0xffff, 0, 15 );
}
#endif

/*
================
ccThSpc
================
*/
// OPEN: 2 of 104 words, extension: retail reads game->inBattle for
// spcCheckInBattleOld with lw, the member read narrows to lh. Exact with an
// inline int GetInBattle() of ccGame, which mother.h lacks (checked on a
// scratch copy).
#ifdef NON_MATCHING // 005a0530 ccThSpc__FPv
void ccThSpc( void *data )
{
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "SPC";
    tsm->func = ccThSpcDelete;
    tsm->tmng = 0;
    spcMotherFlag = 0;
    ccSpcConditionEffectON();
    ccSpcSetOperation();
    ccStartThread( ccThAISystem, 48, 0x800 );
    SetPathFindingMap();
    spcCheckInBattleOld = game->inBattle;
    while ( 1 )
    {
        ccSpcCheckLevelUp();
        ccSpcSetOperation();
        ccSpcShoutOperationName();
        switch ( game->inBattle )
        {
        case 0:
            if ( spcCheckInBattleOld == 2 )
            {
                spcBattleCondition = 5;
            }
            else if ( spcCheckInBattleOld == 0 )
            {
                spcBattleCondition = 0;
            }
            else
            {
                spcBattleCondition = 0;
            }
            break;
        case 1:
            if ( spcCheckInBattleOld == 0 )
            {
                spcBattleCondition = 1;
            }
            else if ( spcCheckInBattleOld == 1 )
            {
                spcBattleCondition = 2;
            }
            else
            {
                spcBattleCondition = 2;
            }
            break;
        case 2:
            if ( spcCheckInBattleOld == 1 )
            {
                spcBattleCondition = 3;
            }
            else if ( spcCheckInBattleOld == 2 )
            {
                spcBattleCondition = 4;
            }
            else
            {
                spcBattleCondition = 4;
            }
            break;
        }
        spcCheckInBattleOld = game->inBattle;
        tsm->Breath( 1 );
    }
}
#endif

/*
================
ccThSpcDelete
================
*/
void ccThSpcDelete( void * )
{
    int i;

    for ( i = 0; i < 5; i++ )
    {
        ccSpcManager.registry[i].bootParam = 0;
    }
}

/*
================
rebootSpcManager
================
*/
void rebootSpcManager()
{
    spcMotherFlag = 1;
    ccSpcManager.Reboot();
    spcMotherFlag = 0;
}

/*
================
ccSpcSleep
================
*/
void ccSpcSleep()
{
    ccSpcManager.Sleep();
}

/*
================
ccSpcWakeup
================
*/
void ccSpcWakeup()
{
    ccSpcManager.Wakeup();
}

/*
================
ccSpcConditionEffectON
================
*/
void ccSpcConditionEffectON()
{
    spcConditionEffectFlag = 1;
}

/*
================
ccSpcConditionEffectOFF
================
*/
void ccSpcConditionEffectOFF()
{
    spcConditionEffectFlag = 0;
}

/*
================
ccSpcConditionEffectSW
================
*/
unsigned char ccSpcConditionEffectSW()
{
    return spcConditionEffectFlag;
}

/*
================
ccSpcGetCharPtr
================
*/
ccChar *ccSpcGetCharPtr( int n )
{
    return ccSpcManager.registry[n].charPtr;
}

/*
================
inviteSpc
================
*/
#ifdef NON_MATCHING
// invented name: loads a newly entered character's body and equipment
inline void ccSPC::LoadSpc( int listNum, int spcID )
{
    ccSPCRegistry *rp;

    rp = &registry[listNum];
    rp->body = LoadBodyCcs( spcID );
    ChangeHelmet( listNum, ccGetCharParam( rp->id )->equipment.head );
    ChangeArmor( listNum, ccGetCharParam( rp->id )->equipment.body );
    ChangeGlove( listNum, ccGetCharParam( rp->id )->equipment.arm );
    ChangeBoots( listNum, ccGetCharParam( rp->id )->equipment.leg );
    ChangeWeapon( listNum, ccGetCharParam( rp->id )->equipment.weapon );
}
#endif

// OPEN: 31 of 412 words, register/schedule: registers only (retail ap in s0 and
// sw in s3; ours sw in s0, ap in s1). All 24 declaration orders tried.
#ifdef NON_MATCHING // 005a08e0 inviteSpc__Fi
ccChar *inviteSpc( int spcID )
{
    ccAI *ap;
    ccSpcChar *sw;
    int angle;
    int listNum;

    listNum = ccSpcManager.CheckSpc( spcID );
    if ( listNum == -1 )
    {
        listNum = ccSpcManager.EntrySpc( spcID );
        if ( listNum != -1 )
        {
            ccSpcManager.LoadSpc( listNum, spcID );
        }
        if ( listNum == -1 )
        {
            return 0;
        }
        ccGetChgatePosDirc( StartPos[listNum].pos, StartPos[listNum].dirc );
        angle = DEG2RAD( (short)( RAD2DEG( StartPos[listNum].dirc[2] ) + inviteOffsetTbl[listNum] ) );
        StartPos[listNum].pos[0] += 150.0f * sinf( angle );
        StartPos[listNum].pos[1] -= 150.0f * cosf( angle );
        StartPos[listNum].pos[3] = 1.0f;
        StartPos[listNum].dirc[2] = DEG2RAD( (short)( RAD2DEG( StartPos[listNum].dirc[2] ) + 0x8000 ) );
        ccSpcManager.registry[listNum].partyFlag = 1;
        sw = ccSpcStart[( spcID & 0xffff )]( listNum, 0 );
        ccSpcManager.registry[listNum].charPtr = sw;
        if ( ( spcID & 0xffff ) )
        {
            ap = new ccAI( ( spcID & 0xffff ) );
            sw->ai = ap;
            sw->ai->bodyPtr = sw;
            sw->ai->levelOld = sw->base->level;
            sw->ai->ChangeMode( 1, 1 );
            if ( sw->CheckBootStatus() & 4 )
            {
                sw->ai->ManualMode();
            }
            ap->inviteFlag = 1;
            ap->actType = 95;
            ap->arrivalChatCnt = -1;
        }
    }
    else
    {
        ccSpcManager.registry[listNum].partyFlag = 1;
        sw = ccSpcManager.registry[listNum].charPtr;
        if ( sw )
        {
            if ( sw->partyFlag == -2 )
            {
                sw->recallFlag = 1;
            }
            else if ( sw->partyFlag == -1 )
            {
                sw->recallFlag = 0;
                sw->partyFlag = 1;
            }
            else if ( sw->partyFlag == 0 )
            {
                sw->partyFlag = 1;
            }
        }
    }
    return sw;
}
#endif

/*
================
disbandSpc
================
*/
void disbandSpc( int spcID )
{
    ccSpcChar *sw;
    int listNum;

    listNum = ccSpcManager.CheckSpc( spcID );
    ccSpcManager.registry[listNum].partyFlag = 0;
    sw = ccSpcManager.registry[listNum].charPtr;
    if ( sw )
    {
        if ( sw->recallFlag )
        {
            sw->partyFlag = -2;
            sw->recallFlag = 0;
        }
        else
        {
            sw->partyFlag = -1;
        }
    }
}

/*
================
expulsionSpc
================
*/
void expulsionSpc( int listNum )
{
    int partyCheck;

    partyCheck = ccPartyManager.CheckMemberID( ccSpcManager.GetID( listNum ) );
    if ( partyCheck != -1 )
    {
        ccPartyManager.DelMember( partyCheck );
    }
}

/*
================
ccAddRequestFileListSpc
================
*/
void ccAddRequestFileListSpc()
{
    char tempName[20];
    EVENTAREA_INFO *info;
    int evn;
    int spcID;
    int i;

    for ( i = 0; i < 5; i++ )
    {
        spcID = ccSpcManager.registry[i].id;
        if ( spcID != -1 )
        {
            spcTempFileList.category = 9;
            spcTempFileList.name = ccGetCharParam( (unsigned short)spcID )->base.ccsname;
            ccAddFileListOne( &spcTempFileList );
            ccAddRequestFileListEquip( spcID );
        }
    }
    if ( ( game->area == 1 || ( worldman->GetFieldType() == 4 && game->dungeon == 0 ) ) && game->areaPrev == 0 )
    {
        info = worldman->GetEventAreaInfo();
        if ( ccCheckGtHack() )
        {
            evn = game->field;
            switch ( evn )
            {
            case 19:
                gateHackingOutID = 0;
                break;
            case 22:
                gateHackingOutID = 1;
                break;
            case 23:
                gateHackingOutID = 2;
                break;
            case 25:
                gateHackingOutID = 3;
                break;
            case 27:
                gateHackingOutID = 4;
                break;
            case 16:
                gateHackingOutID = 5;
                break;
            case 44:
                gateHackingOutID = 6;
                break;
            case 45:
                gateHackingOutID = 7;
                break;
            case 46:
                gateHackingOutID = 8;
                break;
            case 48:
                gateHackingOutID = 9;
                break;
            case 50:
                gateHackingOutID = 10;
                break;
            case 52:
                gateHackingOutID = 11;
                break;
            case 66:
                gateHackingOutID = 12;
                break;
            case 71:
                gateHackingOutID = 13;
                break;
            case 73:
                gateHackingOutID = 14;
                break;
            case 74:
                gateHackingOutID = 15;
                break;
            case 76:
                gateHackingOutID = 16;
                break;
            case 77:
                gateHackingOutID = 17;
                break;
            case 91:
                gateHackingOutID = 18;
                break;
            default:
                gateHackingOutID = -1;
                break;
            }
            if ( gateHackingOutID != -1 )
            {
                strcpy( tempName, "x" );
                strcat( tempName, GateHackOutCcsName[gateHackingOutID] );
                strcat( tempName, ".ccs" );
                GateHackOutFileList.name = tempName;
                ccAddFileListOne( &GateHackOutFileList );
            }
        }
    }
}

/*
================
ccGateHackOutCcsName
================
*/
char *ccGateHackOutCcsName()
{
    return GateHackOutCcsName[gateHackingOutID];
}

/*
================
ccAddRequestFileListEquip
================
*/
void ccAddRequestFileListEquip( int spcID )
{
    ccEquipmentParam *ep;
    int id;
    ccEquipment *param;

    param = &ccGetCharParam( spcID )->equipment;
    id = param->weapon;
    ep = ccGetJobWeaponParam( ccGetCharParam( spcID )->job, id );
    spcTempFileList.category = 7;
    if ( ( spcTempFileList.name = ep->ccsname ) != 0 )
    {
        ccAddFileListOne( &spcTempFileList );
    }
}

/*
================
ccMakeModelName
================
*/
void ccMakeModelName( char *name, char *file, int cmd )
{
    ccMakeName( "MDL_", name, file, cmd );
}

/*
================
ccMakeName
================
*/
void ccMakeName( char *header, char *name, char *file, int cmd )
{
    strcpy( name, header );
    strcat( name, file );
    switch ( cmd )
    {
    case 1:
        strcat( name, "r" );
        break;
    case 2:
        strcat( name, "l" );
        break;
    }
}

/*
================
ccSpcRegistryNum
================
*/
int ccSpcRegistryNum()
{
    return ccSpcManager.registryNum;
}

/*
================
ccSpcCheckLevelUp
================
*/
// OPEN: does not compile: needs extern ccLevelUpTbl LevelUpParamTbl[18]; in
// LvUpPar.h. Checked on a scratch copy of the headers: as written 6 of 107
// words (register/schedule); exact when the two party bit tests are inline
// accessors of ccSaveData returning partyMemberFlag & ( 1 << n ) and
// partyMemberExp & ( 1 << n ).
#ifdef NON_MATCHING // 005a1630 ccSpcCheckLevelUp__Fv
#if 0 // does not compile until the header declares it
void ccSpcCheckLevelUp()
{
    int n;
    ccSpcParam *p;
    ccLevelUpTbl *tbl;
    ccCharParamElement *elm;

    if ( game->area == 0 )
    {
        return;
    }
    for ( n = 1; n < 18; n++ )
    {
        if ( ( saveData->partyMemberFlag & ( 1 << n ) ) &&
             ( saveData->partyMemberExp & ( 1 << n ) ) &&
             checkPartyMenberNum( n ) == -1 )
        {
            p = &saveData->spcParam[n];
            tbl = &LevelUpParamTbl[p->base.id];
            elm = &p->elm;
            while ( p->base.exp - 999 > 0 )
            {
                p->base.exp -= 1000;
                p->base.level++;
                ccAddBattleAbility( &elm->battleAbility, &tbl->battleAbility, 999, 0 );
                ccAddAttribute( &elm->attribute, &tbl->attribute, 999, 0 );
                ccAddTolerance( &elm->tolerance, &tbl->tolerance, 999, 0 );
                p->maxHP += tbl->maxHP;
                p->maxSP += tbl->maxSP;
                if ( p->base.level >= 99 )
                {
                    p->base.level = 99;
                    p->base.exp = 0;
                    break;
                }
            }
        }
    }
}
#endif
#endif

/*
================
ccSpcShoutOperationName
================
*/
// OPEN: does not compile: needs extern ccChatMsg *ccChat; in message.h. Exact
// as written on a scratch copy of the headers carrying that declaration.
#ifdef NON_MATCHING // 005a17e0 ccSpcShoutOperationName__Fv
#if 0 // does not compile until the header declares it
void ccSpcShoutOperationName()
{
    char chatText[40];

    if ( game->area != 0 && getPartyMenberNum() > 1 )
    {
        switch ( game->inBattle )
        {
        case 0:
        case 2:
            spcOpnCnt = 60;
            break;
        case 1:
            if ( eventMng->puppetShow == 0 )
            {
                if ( spcOpnCnt == 20 )
                {
                    strcpy( chatText, ccKanjiStrSeparate( chatActionStr[0], 5 ) );
                    strcat( chatText, ccKanjiStrSeparate( chatMenuStr, saveData->tactics + 1 ) );
                    strcat( chatText, ccKanjiStrSeparate( chatActionStr[0], 6 ) );
                    ccChat->OpenChat( getPartyMenberChar( 0 ), chatText );
                }
                if ( spcOpnCnt > 0 )
                {
                    spcOpnCnt--;
                }
            }
            break;
        }
    }
    else
    {
        spcOpnCnt = 60;
    }
}
#endif
#endif

/*
================
ccSpcSetOperation
================
*/
void ccSpcSetOperation()
{
    switch ( saveData->tactics )
    {
    case 10:
        partyStrategy = 3;
        break;
    case 9:
        partyStrategy = 2;
        break;
    case 8:
        partyStrategy = 1;
        break;
    case 7:
    default:
        partyStrategy = 0;
        break;
    }
}

/*
================
ccSpcMessageOpenTrapBox
================
*/
// OPEN: 6 of 23 words, register/schedule: CheckSysMsgID's inlined result lands
// in v0, retail's in v1. Exact when CheckSysMsgID reads ai->sysMsg.id through
// an id accessor of ccAIEntry, which camera.h lacks (checked on a scratch
// copy).
#ifdef NON_MATCHING // 005a19b0 ccSpcMessageOpenTrapBox__Fv
void ccSpcMessageOpenTrapBox()
{
    ccAISysMsgSend( 0x1000f, -1, plw.pw->CheckSysMsgID(), 0xffff, 0, 30 );
}
#endif

/*
================
ccSpcMessageOpenTreasureBox
================
*/
// OPEN: 6 of 23 words, register/schedule: CheckSysMsgID's inlined result lands
// in v0, retail's in v1. Exact when CheckSysMsgID reads ai->sysMsg.id through
// an id accessor of ccAIEntry, which camera.h lacks (checked on a scratch
// copy).
#ifdef NON_MATCHING // 005a1a10 ccSpcMessageOpenTreasureBox__Fv
void ccSpcMessageOpenTreasureBox()
{
    ccAISysMsgSend( 0x10010, -1, plw.pw->CheckSysMsgID(), 0xffff, 0, 30 );
}
#endif

/*
================
ccSpcMessagePresentOtherFellow
================
*/
void ccSpcMessagePresentOtherFellow( ccChar *target )
{
    ccSpcChar *tp;
    int i;
    int n;
    int m;

    if ( getPartyMenberNum() < 3 )
    {
        return;
    }
    n = checkPartyMenberNum( target->base->id );
    if ( n == -1 )
    {
        return;
    }
    for ( i = 0; i < 3; i++ )
    {
        if ( i != 0 && i != n )
        {
            tp = (ccSpcChar *)getPartyMenberChar( i );
            m = tp->CheckSysMsgID();
            ccAISysMsgSendP( 0x10011, -1, m, m, 0, 30, -1, target );
        }
    }
}

// __sinit_spc.cpp: the compiler's static initializer for this unit's globals


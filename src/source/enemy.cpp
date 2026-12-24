// enemy.cpp -- the enemy base class: thinking, targeting, movement, skills and damage

#include "source/enemy.h"
#include "source/calc.h"
#include "source/hit.h"
#include "system/libhit.h"
#include "source/enesub.h"
#include "source/gamectrl.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "system/system.h"
#include <math.h>
#include <string.h>
#include "sdk/libvu0.h"
#include "source/spc.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"

// dispEnemy's scratch block
struct S
{   // size 0x70
    float m1[4][4];                              // 0x00
    float v1[4];                                 // 0x40
    float r1[4];                                 // 0x50
    float p1[4];                                 // 0x60
};

// selectTarget's scratch blocks
struct S1
{   // size 0x10
    float dist;                                  // 0x00
    short hp;                                    // 0x04
    short level;                                 // 0x06
    short patk;                                  // 0x08
    short pdef;                                  // 0x0a
    short matk;                                  // 0x0c
    short mdef;                                  // 0x0e
};

struct S0
{   // size 0x90
    float tp[4];                                 // 0x00
    float ep[4];                                 // 0x10
    float mp[4];                                 // 0x20
    S1 s1[6];                                    // 0x30
};

static ccEnemy *ccEnemyNoteChar;

// invented name: counts one more kill of enemy id in the save data, up to 99
static inline void ccAddEnemyKillCount( ccSaveData *sd, int id )
{
    sd->enemyKillCount[id]++;
    if ( sd->enemyKillCount[id] > 99 )
    {
        sd->enemyKillCount[id] = 99;
    }
}

// invented name: records where enemy id was last killed
static inline void ccSetEnemyKillArea( ccSaveData *sd, int id, int server, int a, int b, int c )
{
    sd->enemyKillArea[id][0] = server;
    sd->enemyKillArea[id][1] = a;
    sd->enemyKillArea[id][2] = b;
    sd->enemyKillArea[id][3] = c;
}

/*
================
ccEnemyInfluence
================
*/
void ccEnemyInfluence( ccChar *p )
{
    ccEnemy *ew;

    ew = (ccEnemy *)p;
    ew->affectFlag = 1;
    if ( ew->affectEnemy() )
    {
        ew->drainFlag = 1;
    }
}

/*
================
ccEnemyCheckNote
================
*/
void ccEnemyCheckNote( ccAnmNote *note )
{
    float lpos[4];
    int ctg;
    ccEnemy *ene;

    ene = ccEnemyNoteChar;
    ctg = ccEntryRaceTbl[ene->race].seCategory;
    switch ( note->event )
    {
    case 0x8001:
    case 0x8004:
    case 3:
        break;
    case 0x8002:
        sceVu0CopyVector( lpos, ene->pos );
        if ( checkCameraShakeRange( lpos ) )
        {
            switch ( note->param )
            {
            case 0:
                cameraShake( 0, 2, 20, 2 );
                break;
            case 1:
                cameraShake( 1, 2, 20, 2 );
                break;
            case 2:
                cameraShake( 2, 2, 20, 2 );
                break;
            }
        }
        break;
    case 0x8003:
        ene->startSkill();
        break;
    case 0x8005:
        ene->affectSkill();
        break;
    case 1:
        ccSeSetParamEnemy( note->param, ene, ctg );
        break;
    case 2:
        ccSeSetParamEnemy( note->param, ene, ctg );
        break;
    }
    ene->note( note );
}

/*
================
ccEnemy::ccEnemy
================
*/
ccEnemy::ccEnemy()
{
    targetFlag = actionFlag = drainFlag = moveFlag = madFlag = virusFlag = 0;
    optFlag0 = optFlag1 = 0;
    targetPtr = 0;
    crisisRate = 0.0f;
    targetDist = 0.0f;
    targetDirc = 0.0f;
    transparency = 0.0f;
    setTransparency = 0.0f;
    fadeFlag = 1;
    fadeCnt = 30;
    hitSpd = 1.0f;
    radCnt = 0.0f;
    speed = 0.0f;
    maxSpd = 0.0f;
    hitCnt = 0;
    atkNum = 0;
    atkCnt = 0;
    atkDellay = 0;
    drainCnt = 0;
    damageCnt = 0;
    zoffs = 0.0f;
    yoffs = 0.0f;
    frameNum = 0;
    anmFlag = 0;
    lifeRate = 1.0f;
    skillId = 0;
    skillParam = 0;
    skillTarget = 0;
    clearSkillList();
}

/*
================
ccEnemy::main
================
*/
unsigned char ccEnemy::main()
{
    mycon = &condition;
    if ( drainCnt )
    {
        drainCnt--;
        if ( drainCnt )
        {
            mycon->hold = 1;
        }
        else
        {
            mycon->dead = 0;
        }
    }
    if ( mycon->dead == 3 )
    {
        g_entCtrl->entryEnemyObject( this );
        return 1;
    }
    if ( freeze() )
    {
        clearConditionEnemy();
        if ( cmndFlag == 1 )
        {
            return 1;
        }
        if ( mycon->dead == 2 || mycon->dead == 3 )
        {
            return 1;
        }
        clearTarget();
        setAct( 0 );
        speed = 0.0f;
        anmNum = 6;
        anmNumOld = 0;
        return 0;
    }
    routineEnemy();
    checkEnemy();
    if ( drainFlag )
    {
        ccAddEnemyKillCount( saveData, eneId );
        ccSetEnemyKillArea( saveData, eneId, game->server, worldman->A, worldman->B, worldman->C );
        clearConditionEnemy();
        deleteCmnd( 1 );
        entryDrainEnemy();
        return 1;
    }
    think();
    interruptThink();
    action();
    condition.hold = 0;
    moveEnemy();
    animEnemy();
    if ( dispSW )
    {
        dispEnemy();
    }
    exclusive();
    return 0;
}

/*
================
ccEnemy::initEnemyCCS
================
*/
void ccEnemy::initEnemyCCS( ccEntry *ent )
{
    ccEnemyParamData *dt;
    char anmName[30];
    int bid;

    anmTbl = ent->anm;
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_trall" ) );
    ccEntryChangeCLUT( ent, clump );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( ent->anm[6] ), 0 );
    anm->SetNoteProcess( ccEnemyCheckNote );
    bid = ccCheckMiddleBoss( eneId );
    if ( bid >= 0 )
    {
        ccsc2 = ent->ccsc2;
        clump2 = new ccClump( (ccClumpChunk *)ccsc2->GetChunk( "CMP_trall" ) );
        anm2 = new ccAnm;
        anm2->ApplyClump( clump2, ccsc2 );
        ccGetNameBossAnm( anmTbl[6], anmName );
        anm2->SetAnm( (ccAnmChunk *)ccsc2->GetChunk( anmName ), 0 );
        anm2->SetShadowSw( 0 );
        ccs2Flag = 1;
        fadeFlag = 0;
        transparency = 1.0f;
        setTransparency = 1.0f;
        dt = ccGetEnemyParam( eneId );
        if ( dt->maxPP != -1 )
        {
            virusFlag = 1;
        }
    }
    else
    {
        ccsc2 = 0;
        clump2 = 0;
        anm2 = 0;
        ccs2Flag = 0;
    }
}

/*
================
ccEnemy::initEnemy
================
*/
void ccEnemy::initEnemy( ccEntry *ent )
{
    float lpos[4];
    float lposP[4];
    ccEntryParam *lep;

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    eneId = lep->id;
    ccGetEnemyRace( eneId, &race, &raceId );
    enePart = lep->param[3];
    ccsc = ent->ccsc;
    sceVu0CopyVector( lpos, lep->pos );
    sceVu0CopyVector( pos, lpos );
    ccTransPosW2P( lposP, lpos );
    sceVu0CopyVector( posP, lposP );
    sceVu0CopyVector( bpos, lpos );
    sceVu0CopyVector( dirc, lep->dirc );
    sceVu0CopyVector( mdirc, lep->dirc );
    clearTarget();
    SetBaseParam( ccGetEnemyParam( eneId ), &eParam );
    bParam = base;
    tParam = &enemyTbl[eneId].think;
    sParam = &enemyTbl[eneId].skill;
    atkDellay = ( ccRand() & 63 ) + 32;
    initEnemyCCS( ent );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2.0f;
    bodyHit.type = bParam->type;
    bodyHit.mask2 = 0x40000002;
    bodyHit.SetHitSW( 1 );
    affectFunc = ccEnemyInfluence;
    initSkillList();
    eneSmoke = ccCheckDustColor( this );
    eneRand = ccRand();
}

/*
================
ccEnemy::setAct
================
*/
void ccEnemy::setAct( int act )
{
    short actNumOld;

    actNumOld = actNum;
    switch ( act )
    {
    case 6:
        if ( selectAttack() )
        {
            actNum = 6;
        }
        else if ( targetDist > tParam->atkRangeB )
        {
            actNum = 3;
        }
        else
        {
            actNum = 0;
        }
        break;
    case 1:
        if ( eventMng->puppetShow )
        {
            if ( !atkDellay && selectAttack() )
            {
                actNum = 6;
            }
            else
            {
                actNum = 0;
            }
        }
        else if ( raceId > 0 && !atkDellay && selectAttack() )
        {
            actNum = 6;
        }
        else
        {
            actNum = 1;
        }
        break;
    default:
        actNum = act;
        break;
    }
    if ( actNum != actNumOld )
    {
        actCnt = 0;
    }
}

/*
================
ccEnemy::clearConditionEnemy
================
*/
void ccEnemy::clearConditionEnemy()
{
    ClearCondition( &eParam );
    ClearConditionEffect();
}

/*
================
ccEnemy::checkCrisisRate
================
*/
void ccEnemy::checkCrisisRate()
{
    if ( tParam->atkRangeA == 0.0f )
    {
        return;
    }
    if ( eventMng->puppetShow )
    {
        crisisRate = 0.0f;
    }
    else
    {
        crisisRate = targetDist / tParam->atkRangeA;
        if ( crisisRate > 1.0f )
        {
            crisisRate = 1.0f;
        }
        if ( crisisRate < 0.0f )
        {
            crisisRate = 0.0f;
        }
        crisisRate = 1.0f - crisisRate;
        if ( crisisRate < 0.1f )
        {
            crisisRate = 0.1f;
        }
        if ( crisisRate > 1.0f )
        {
            crisisRate = 0.99f;
        }
    }
}

/*
================
ccEnemy::checkEnemy
================
*/
void ccEnemy::checkEnemy()
{
    ccCharBaseParam *lbp;
    ccChar *ltg;
    float mp[4];
    float tp[4];

    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    sceVu0CopyVector( mp, posP );
    ccTransPosW2P( tp, bpos );
    baseDirc = ccGetDirc( mp, tp );
    baseDist = ccGetDist( mp, tp ) - bParam->width;
    if ( targetFlag )
    {
        if ( actNum == 6 && skillTarget && skillTarget != this )
        {
            ltg = skillTarget;
        }
        else
        {
            ltg = targetPtr;
        }
        if ( isValidTarget( ltg ) == 0 )
        {
            clearTarget();
        }
        else if ( ltg == this )
        {
            if ( !( actCnt & 4 ) )
            {
                switch ( ccCheckObjectSize( this ) )
                {
                case 4:
                    ccSetRadDisperse( &targetDirc, PI / 2 );
                    break;
                case 3:
                    ccSetRadDisperse( &targetDirc, PI / 4 );
                    break;
                case 1:
                    ccSetRadDisperse( &targetDirc, PI / 10 );
                    break;
                }
            }
            targetDist = 0.0f;
            crisisRate = 0.5f;
        }
        else
        {
            sceVu0CopyVector( tp, ltg->posP );
            targetDirc = ccGetDirc( mp, tp );
            targetDist = ccGetDist( mp, tp );
            lbp = ltg->base;
            targetDist -= bParam->width + lbp->width;
            checkCrisisRate();
        }
    }
}

/*
================
ccEnemy::routineEnemy
================
*/
void ccEnemy::routineEnemy()
{
    // recorded in the debug info (sp+32); nothing in the bytes reads it
    float lmh;
    float lhp;

    CalcReal( 0 );
    lhp = HP;
    lifeRate = lhp / maxHP;
    maxSpd = mycon->speedValue * ( tParam->maxSpd * hitSpd );
    if ( atkDellay > 0 )
    {
        atkDellay--;
    }
    if ( eventMng->puppetShow && atkDellay > 0 )
    {
        atkDellay--;
    }
    if ( actNum != 7 && damageCnt > 0 )
    {
        damageCnt--;
    }
}

/*
================
ccEnemy::affectEnemy
================
*/
#ifdef NON_MATCHING // 00433a70 affectEnemy__7ccEnemyFv OPEN: 114 of 263 words, register/schedule: msp sign-extends; with a ccChar GetMaxSP() accessor in common.h and GetHP/GetMaxHP/GetSP it is 15 of 260, only mhp and afp swapped
unsigned char ccEnemy::affectEnemy()
{
    short nhp;
    short nsp;
    short mhp;
    short msp;
    short afp;
    float dpos[4];
    ccChar *afc;
    short lsid;
    int lexd;
    ccEnemyParamData *lep;
    ccBattleAbility *tbt;
    ccBattleAbility *tbtElm;

    nhp = HP;
    mhp = maxHP;
    nsp = SP;
    msp = maxSP;
    afp = affectParam[0];
    switch ( affectType )
    {
    case 13:
        return 1;
    case 7:
    case 9:
        nhp += afp;
        if ( nhp > mhp )
        {
            nhp = mhp;
        }
        sceVu0CopyVector( dpos, pos );
        ccEntryFlyFontNew( 20, afp, dpos, this, 1.0f, 1.0f );
        break;
    case 1:
    case 3:
        sceVu0CopyVector( dpos, pos );
        ccEntryFlyFontNew( 2, afp, dpos, this, 1.0f, 1.0f );
        DispHitMark( affectPerson );
        if ( afp >= 0 )
        {
            afc = affectPerson;
            if ( ( afc->base->type & 4 ) && !( (ccSpcChar *)afc )->partyFlag )
            {
                afp = 0;
            }
            if ( virusFlag )
            {
                nhp -= (short)( afp / 10 );
                if ( nhp < mhp / 2 )
                {
                    nhp = mhp / 2;
                }
            }
            else
            {
                nhp -= afp;
                if ( nhp < 0 )
                {
                    nhp = 0;
                }
            }
        }
        selectTarget();
        break;
    case 10:
        nsp += afp;
        if ( nsp > msp )
        {
            nsp = msp;
        }
        sceVu0CopyVector( dpos, pos );
        ccEntryFlyFontNew( 5, afp, dpos, this, 1.0f, 1.0f );
        break;
    case 4:
        nsp -= afp;
        if ( nsp < 0 )
        {
            nsp = 0;
        }
        sceVu0CopyVector( dpos, pos );
        ccEntryFlyFontNew( 3, afp, dpos, this, 1.0f, 1.0f );
        break;
    case 20:
        if ( mycon->dead == 2 )
        {
            nhp = mhp;
            nsp = 0;
        }
        break;
    case 0:
        break;
    }
    HP = nhp;
    SP = nsp;
    switch ( affectType )
    {
    case 1:
        lep = ccGetEnemyParam( eneId );
        tbt = &eParam.real.battleAbility;
        tbtElm = &lep->elm.battleAbility;
        lexd = lep->Exdefense;
        lsid = affectParam[1];
        switch ( ccSkillCheckType( lsid ) )
        {
        default:
        case 0:
            if ( ( lexd & 1 ) && tbt->pDef >= tbtElm->pDef )
            {
                effResistantShield( this, 0, -1 );
            }
            break;
        case 1:
            if ( ( lexd & 2 ) && tbt->mDef >= tbtElm->mDef )
            {
                effResistantShield( this, 1, -1 );
            }
            break;
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccEnemy::moveEnemy
================
*/
void ccEnemy::moveEnemy()
{
    int i;
    int cRateA;
    float lcs;
    float lcd;
    float lcc;
    float lf;
    float mvec[4];
    float lpos[4];
    float lposP[4];
    float hp1[4];
    float ap[4];
    float bp[4];
    int retry;
    int result;
    float mm;
    float ss;
    float ff;
    float overSpeed;
    int correctRate;
    int cRateB;

    cRateB = 128;
    lcs = speed / 30.0f;
    if ( lcs > 1.0f )
    {
        lcs = 0.6f + lcs;
        bodyHit.radius *= lcs;
        if ( bodyHit.radius > 600.0f )
        {
            bodyHit.radius = 600.0f;
        }
        cRateB = 32;
    }
    lcd = speed;
    ff = mdirc[2];
    for ( retry = 0; retry < 6; retry++ )
    {
        ccVu0ClearVector( mvec );
        mvec[0] = lcd * sinf( ff );
        mvec[1] = -( lcd * cosf( ff ) );
        ccTransPosW2P( lposP, pos );
        sceVu0AddVector( lposP, lposP, mvec );
        lposP[3] = 1.0f;
        ccTransPosP2W( lpos, lposP );
        lpos[2] -= zoffs;
        lf = ccLandHitCheck( lpos, 0x20000002 );
        lpos[2] = lposP[2] = zoffs + lf;
        sceVu0CopyVector( bodyHit.pos, lpos );
        result = bodyHit.CollisionDetection();
        if ( !result )
        {
            break;
        }
        sceVu0AddVector( lpos, mvec, bodyHit.offset );
        sceVu0AddVector( lpos, lpos, pos );
        lpos[3] = 1.0f;
        mm = ccGetDirc( pos, lpos );
        ccSetDirc( &ff, mm, cRateB );
        lcc = 1.0f - 0.0005f * bParam->width;
        lcd *= lcc;
        if ( retry == 4 && bodyHit.radius > 200.0f )
        {
            bodyHit.radius = 200.0f;
            ccSetDirc( &ff, mdirc[2], cRateB >> 1 );
            lcd *= 2.0f;
            cRateB >>= 2;
        }
        else
        {
            bodyHit.radius *= 0.9f;
        }
        if ( bParam->height >= 300.0f )
        {
            bodyHit.height *= 0.9f;
        }
    }
    sceVu0CopyVector( hp1, lpos );
    ccTransPosW2P( lposP, pos );
    ccTransPosP2W( lpos, lposP );
    sceVu0CopyVector( ap, lpos );
    sceVu0CopyVector( bp, hp1 );
    lf = bParam->height / 2.0f;
    ap[2] += lf;
    bp[2] += lf;
    lf = ccHitCheckLM2( ap, bp, 0x40000002 );
    if ( lf != -1.0f )
    {
        ccVu0ZeroVector( mvec );
    }
    else
    {
        sceVu0SubVector( mvec, hp1, lpos );
    }
    sceVu0AddVector( lpos, lpos, mvec );
    sceVu0AddVector( lposP, lposP, mvec );
    if ( retry )
    {
        if ( result > 1 )
        {
            ccSetDist( &speed, 0.0f, 0.1f );
            sceVu0ScaleVector( mvec, mvec, 0.5f );
            sceVu0SubVector( lpos, lpos, mvec );
            sceVu0SubVector( lposP, lposP, mvec );
        }
        lf = ccGetDircChgF( ff, mm, cRateB );
        ss = 0.1308997f * retry;
        if ( lf < 0.0f )
        {
            ss *= -1.0f;
        }
        overSpeed = speed / maxSpd;
        if ( overSpeed > 1.0f )
        {
            overSpeed = 1.0f;
        }
        ss *= overSpeed;
        overSpeed = 1.0f + 0.05f * hitCnt;
        ss *= overSpeed;
        correctRate = ccCheckObjectSize( this );
        switch ( correctRate )
        {
        case 4:
            cRateA = cRateB >> 2;
            break;
        case 3:
            cRateA = cRateB >> 1;
            cRateB <<= 1;
            break;
        case 1:
        default:
            cRateA = cRateB << 2;
            cRateB <<= 4;
            break;
        }
        ss = ccPiLimit( mdirc[2] + ss );
        if ( speed )
        {
            ccSetDirc( &mdirc[2], ff, cRateA );
            ccSetDirc( &mdirc[2], ss, cRateB );
        }
    }
    if ( !retry )
    {
        hitCnt = 0;
        optFlag1 = ccRand() & 1;
    }
    else
    {
        hitCnt++;
    }
    if ( retry )
    {
        for ( i = 0; i < retry; i++ )
        {
            ccSetDist( &hitSpd, 0.8f, 0.06f );
        }
    }
    else
    {
        ccSetDist( &hitSpd, 1.0f, 0.06f );
    }
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2.0f;
    sceVu0CopyVector( pos, lpos );
    sceVu0CopyVector( posP, lposP );
    sceVu0CopyVector( bodyHit.pos, pos );
}

/*
================
ccEnemy::animEnemy
================
*/
#ifdef NON_MATCHING // 00434560 animEnemy__7ccEnemyFv MATCH-PENDING: R17, byte-exact only with a cast on strcpy's destination, which only makes its address load first
void ccEnemy::animEnemy()
{
    unsigned short lspd;
    short lact;
    float lcr;
    float lspf;
    char anmName1[30];
    char anmName2[30];

    if ( anmNumOld != anmNum )
    {
        strcpy( (char *)anmName1, anmTbl[anmNum] );
        anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmName1 ), 0 );
        if ( ccs2Flag )
        {
            ccGetNameBossAnm( anmName1, anmName2 );
            anm2->SetAnm( (ccAnmChunk *)ccsc2->GetChunk( anmName2 ), 0 );
        }
    }
    lspd = 256;
    if ( tParam->anmSpd != 1.0f )
    {
        switch ( moveFlag )
        {
        default:
        case 0:
            if ( !mycon->dead && actNum != 6 )
            {
                lspf = 1.0f + crisisRate;
                lspd = 256.0f * lspf;
            }
            break;
        case 1:
            lspf = speed / maxSpd;
            lspd = tParam->anmSpd * ( 256.0f * lspf );
            break;
        case 2:
            lact = actNum;
            actNum = 0;
            selectTarget( 0 );
            lcr = targetDist / 400.0f;
            if ( lcr > 1.0f )
            {
                lcr = 1.0f;
            }
            if ( lcr < 0.0f )
            {
                lcr = 0.0f;
            }
            lcr = 1.0f - lcr;
            lspd = 256.0f + 512.0f * lcr;
            actNum = lact;
            selectTarget();
            break;
        }
    }
    if ( lspd < 64 )
    {
        lspd = 64;
    }
    anm->frameSpd = lspd;
    if ( ccs2Flag )
    {
        anm2->frameSpd = lspd;
    }
    frameNum = anm->frameNow;
    anmFlag = anm->AnimateForward();
    noteEnemy();
    anmNumOld = anmNum;
    if ( ccs2Flag )
    {
        anm2->Animate();
    }
}
#endif

/*
================
ccEnemy::noteEnemy
================
*/
void ccEnemy::noteEnemy()
{
    ccEnemyNoteChar = this;
    anm->NoteProcess();
}

/*
================
ccEnemy::dispEnemy
================
*/
void ccEnemy::dispEnemy()
{
    float lofs[4];
    float ltrans;
    S *s;
    float lmat[4][4];

    sceVu0UnitMatrix( lmat );
    sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( -16384 ) );
    ccVu0ClearVector( lofs );
    lofs[0] = yoffs;
    sceVu0ApplyMatrix( lofs, lmat, lofs );

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0UnitMatrix( s->m1 );
    sceVu0RotMatrix( s->m1, s->m1, dirc );
    sceVu0CopyVector( s->v1, lofs );
    sceVu0ApplyMatrix( s->v1, s->m1, s->v1 );
    sceVu0CopyVector( s->p1, pos );
    sceVu0AddVector( s->p1, s->v1, s->p1 );
    s->p1[3] = 1.0f;
    sceVu0TransMatrix( anm->matrix, s->m1, s->p1 );
    anm->matCalcSW = 1;
    if ( ccs2Flag )
    {
        sceVu0TransMatrix( anm2->matrix, s->m1, s->p1 );
        anm2->matCalcSW = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    if ( ccs2Flag )
    {
        ltrans = ccGetCameraTransparency( pos, bParam->width, bParam->height, 7000.0f, 600.0f );
        anm2->localtp = ltrans * setTransparency;
    }
    if ( ccs2Flag )
    {
        worldman->SetActiveLayer( 5 );
        anm2->Draw();
        worldman->SetActiveLayer( 0 );
    }
    Draw();
}

/*
================
ccEnemy::defaultThink
================
*/
void ccEnemy::defaultThink()
{
    if ( tParam->atkRangeA != 0.0f && ( actCnt & 3 ) == 1 && actNum != 6 )
    {
        selectTarget( 0 );
        if ( targetDist > tParam->atkRangeA )
        {
            selectTarget();
        }
    }
    switch ( actNum )
    {
    case 0:
        actCnt++;
        if ( mycon->paralysis || mycon->sleep || ( mycon->hold && eventMng->puppetShow ) )
        {
            break;
        }
        if ( mycon->hold )
        {
            if ( damageCnt && !atkDellay && targetFlag && targetDist < tParam->atkRangeC && raceId )
            {
                setAct( 6 );
            }
        }
        else if ( targetFlag )
        {
            if ( targetDist > tParam->atkRangeC )
            {
                if ( actCnt > 30 )
                {
                    setAct( 3 );
                }
            }
            else if ( tParam->atkRangeA && targetDist < tParam->atkRangeA )
            {
                setAct( 1 );
            }
            else if ( !atkDellay )
            {
                setAct( 6 );
            }
        }
        else if ( selectTarget() )
        {
            setAct( 3 );
        }
        else if ( ( actCnt & 63 ) == 63 && ( ccRand() & 1 ) )
        {
            setAct( 2 );
        }
        break;
    case 1:
        actCnt++;
        if ( targetFlag )
        {
            if ( targetDist > tParam->atkRangeB && actCnt > 16 )
            {
                if ( !raceId )
                {
                    setAct( 6 );
                }
                else if ( !atkDellay || lifeRate < 0.5f || ( ccRand() & 1 ) )
                {
                    setAct( 6 );
                }
                else
                {
                    atkDellay >>= 1;
                    setAct( 5 );
                }
            }
            if ( actCnt > 240 || ( actCnt > 90 && hitCnt > 90 ) )
            {
                setAct( 6 );
                if ( actNum == 6 )
                {
                    hitCnt = 0;
                }
            }
            if ( !atkDellay && raceId && actCnt > 16 )
            {
                if ( !mycon->hold )
                {
                    if ( selectAttack() )
                    {
                        setAct( 6 );
                    }
                }
                else if ( damageCnt )
                {
                    setAct( 6 );
                }
            }
        }
        else
        {
            setAct( 5 );
        }
        break;
    case 2:
        actCnt++;
        if ( !(unsigned char)actCnt && ( ccRand() & 3 ) )
        {
            setAct( 5 );
        }
        if ( selectTarget() )
        {
            setAct( 3 );
        }
        break;
    case 3:
        actCnt++;
        if ( targetFlag )
        {
            if ( targetDist < tParam->atkRangeB )
            {
                setAct( 5 );
            }
        }
        else
        {
            setAct( 5 );
        }
        if ( actCnt > 240 && !( ccRand() & 7 ) )
        {
            setAct( 5 );
        }
        break;
    case 4:
        actCnt++;
        if ( baseDist > tParam->territory )
        {
            if ( actCnt > 240 && !( actCnt & 31 ) && ( ccRand() & 1 ) )
            {
                setAct( 5 );
            }
        }
        else
        {
            setAct( 5 );
        }
        break;
    case 5:
        actCnt++;
        if ( speed < 1.0f )
        {
            speed = 0.0f;
            setAct( 0 );
        }
        break;
    case 6:
        if ( !actCnt )
        {
            actionFlag = 0;
        }
        actCnt++;
        if ( atkNum == 4 || atkNum == 5 )
        {
            if ( ccSkillRangeCheck( skillParam, targetDist ) )
            {
                targetPtr->EntryAffect( this, 5, 0, 0, 0 );
            }
        }
        if ( actionFlag || actCnt > 240 )
        {
            setAct( 0 );
            actionFlag = 0;
            setInterval();
        }
        break;
    case 7:
        if ( !actCnt )
        {
            actionFlag = 0;
        }
        actCnt++;
        damageCnt++;
        if ( actionFlag )
        {
            if ( mycon->paralysis || mycon->sleep || ( mycon->hold && eventMng->puppetShow ) )
            {
                setAct( 0 );
            }
            else if ( tParam->atkRangeA != 0.0f )
            {
                if ( !raceId || lifeRate < 0.5f || !( ccRand() & 3 ) )
                {
                    selectTarget( ccRand() % 3 );
                    setAct( 1 );
                }
                else
                {
                    setAct( 0 );
                }
            }
            else if ( !atkDellay && selectTarget() )
            {
                setAct( 6 );
            }
            else
            {
                setAct( 0 );
            }
            actionFlag = 0;
        }
        else if ( actCnt > 240 )
        {
            setAct( 0 );
        }
        break;
    case 8:
    case 9:
        actCnt++;
        break;
    }
}

/*
================
ccEnemy::interruptThink
================
*/
void ccEnemy::interruptThink()
{
    if ( targetFlag && actNum != 6 && targetDist > tParam->viewRange )
    {
        clearTarget();
        speed = 0.0f;
        setAct( 0 );
    }
    if ( baseDist > tParam->area )
    {
        switch ( actNum )
        {
        case 0:
            clearTarget();
            setAct( 4 );
            break;
        case 1:
        case 2:
        case 3:
            clearTarget();
            setAct( 4 );
            break;
        }
    }
    if ( !madFlag )
    {
        if ( mycon->charm || mycon->confusion )
        {
            madFlag = 1;
        }
    }
    else if ( !mycon->charm && !mycon->confusion )
    {
        madFlag = 0;
        selectTarget();
    }
    if ( madFlag )
    {
        selectTarget();
        if ( targetPtr == this )
        {
            if ( atkDellay > 0 )
            {
                atkDellay--;
            }
            if ( ( actNum == 1 || actNum == 3 ) && !atkDellay )
            {
                setAct( 6 );
            }
        }
    }
    if ( mycon->hold || mycon->paralysis || mycon->sleep )
    {
        speed = 0.0f;
    }
    if ( ( mycon->paralysis || mycon->sleep || ( mycon->hold && eventMng->puppetShow ) )
         && actNum != 6 && actNum != 7 && actNum != 8 && actNum != 9 )
    {
        clearTarget();
        setAct( 0 );
    }
    if ( affectFlag )
    {
        switch ( affectType )
        {
        case 1:
            if ( HP > 0 )
            {
                if ( base->level > 30 )
                {
                    if ( !damageCnt && affectParam[0] > 0 && actNum != 6 && actNum != 7 )
                    {
                        setAct( 7 );
                    }
                }
                else if ( affectParam[0] > 0 && actNum != 6 && actNum != 7 )
                {
                    setAct( 7 );
                }
            }
            else
            {
                setAct( 8 );
            }
            break;
        case 3:
            if ( HP <= 0 )
            {
                setAct( 8 );
            }
            break;
        case 7:
        case 9:
        case 4:
        case 10:
            break;
        case 20:
            if ( mycon->dead == 2 )
            {
                mycon->dead = 0;
                setAct( 0 );
            }
            break;
        case 0:
            break;
        }
        affectFlag = 0;
    }
    if ( HP <= 0 && actNum < 8 )
    {
        setAct( 8 );
    }
    switch ( actNum )
    {
    case 8:
        if ( !actCnt )
        {
            mycon->dead = 2;
            ClearCondition( &eParam );
            ClearConditionEffect();
        }
        if ( actCnt > 90 )
        {
            setAct( 9 );
            ClearCondition( &eParam );
            ClearConditionEffect();
            deleteCmnd( 1 );
            ccExpDistributor( base->level );
            fadeFlag = 2;
            fadeCnt = 30;
            ccAddEnemyKillCount( saveData, eneId );
            ccSetEnemyKillArea( saveData, eneId, game->server, worldman->A, worldman->B, worldman->C );
        }
        break;
    case 9:
        if ( actCnt > 30 )
        {
            mycon->dead = 3;
        }
        break;
    }
}

/*
================
ccEnemy::entryDrainEnemy
================
*/
void ccEnemy::entryDrainEnemy()
{
    ccChar *ch;
    short dc;
    ccCondition *lc;
    int lid;
    ccEntryParam ep;
    // recorded in the debug info; nothing in the bytes uses it
    ccEntry *ent;

    lid = ccGetDrainId( eneId );
    ccEntryParamCopy( &ep, &entParam );
    sceVu0CopyVector( ep.pos, pos );
    sceVu0CopyVector( ep.dirc, dirc );
    ep.type = 0;
    ep.id = lid;
    ch = g_entCtrl->entryObject( &ep, 1 );
    ch->transparency = 1.0f;
    ch->setTransparency = 1.0f;
    fadeFlag = 0;
    lc = &ch->condition;
    lc->dead = 1;
    dc = ccCheckDrainEnemy( lid ) ? 60 : 30;
    ( (ccEnemy *)ch )->drainCnt = dc;
    effAfterDrain( ch, -1 );
}

/*
================
ccEnemy::startSkill
================
*/
void ccEnemy::startSkill()
{
    if ( atkNum != 0 && atkNum != 1 )
    {
        effSkillStart( this, skillParam, 0, 0 );
        switch ( atkNum )
        {
        case 2:
        case 3:
            ccSkillRequest( this, skillTarget, skillId );
            break;
        case 4:
        case 5:
            ccSkillCostConsume( this, skillParam );
            break;
        }
    }
}

/*
================
ccEnemy::affectSkill
================
*/
void ccEnemy::affectSkill()
{
    if ( isValidTarget( skillTarget ) != 0 && ccSkillRangeCheck( skillParam, targetDist ) )
    {
        SkillDamage( skillTarget );
    }
}

/*
================
ccEnemy::clearSkillList
================
*/
void ccEnemy::clearSkillList()
{
    int i;
    ccEnemySkill *lst;

    for ( i = 0; i < 6; i++ )
    {
        lst = &skillList[i];
        lst->atkFlag = 0;
        lst->intFlag = 0;
        lst->rangeFlag = 0;
        lst->costFlag = 0;
        lst->atkId = -1;
        lst->skiId = -1;
        lst->percentage = 0.0f;
        lst->skiParam = 0;
        lst->skiTarget = 0;
    }
    skillNum = 0;
}

/*
================
ccEnemy::initSkillList
================
*/
void ccEnemy::initSkillList()
{
    int num;
    char *lanm;
    int aflag;
    int sflag;
    ccEnemySkill *lst;
    int sid;
    ccSkillParam *spp;

    skillNum = 0;
    for ( num = 0; num < 6; num++ )
    {
        lanm = anmTbl[num];
        if ( *lanm )
        {
            aflag = 1;
        }
        else
        {
            aflag = 0;
        }
        switch ( num )
        {
        case 0:
        case 1:
        case 4:
        case 5:
            sid = -1;
            switch ( num )
            {
            case 0:
                spp = &sParam->atc0;
                break;
            case 1:
                spp = &sParam->atc1;
                break;
            case 4:
                spp = &sParam->ski0;
                break;
            case 5:
                spp = &sParam->ski1;
                break;
            }
            if ( spp->type == -1 )
            {
                sflag = 0;
            }
            else
            {
                sflag = 1;
            }
            break;
        case 2:
            sid = sParam->mag0;
            spp = ccGetSkillParam( sid );
            if ( !sid )
            {
                sflag = 0;
            }
            else
            {
                sflag = 1;
            }
            break;
        case 3:
            sid = sParam->mag1;
            spp = ccGetSkillParam( sid );
            if ( !sid )
            {
                sflag = 0;
            }
            else
            {
                sflag = 1;
            }
            break;
        }
        if ( aflag && sflag )
        {
            lst = &skillList[skillNum];
            lst->atkId = num;
            lst->skiId = sid;
            lst->skiParam = spp;
            skillNum++;
        }
    }
    setSkillRate();
}

/*
================
ccEnemy::setSkillRate
================
*/
void ccEnemy::setSkillRate()
{
    int i;
    float ltotal;
    float lrate[6];
    ccEnemySkill *lst;

    ltotal = 0.0f;
    for ( i = 0; i < skillNum; i++ )
    {
        lrate[i] = 1.0f / (float)skillNum;
        lst = &skillList[i];
        switch ( lst->skiId )
        {
        case 156:
        case 157:
        case 158:
        case 159:
        case 160:
        case 161:
        case 162:
            lrate[i] *= 1.3f;
            break;
        case 175:
        case 176:
        case 177:
            lrate[i] *= 1.5f;
            break;
        case 150:
        case 151:
        case 152:
        case 153:
        case 154:
        case 155:
        case 180:
            lrate[i] *= 0.0f;
            break;
        }
        ltotal += lrate[i];
    }
    for ( i = 0; i < skillNum; i++ )
    {
        lst = &skillList[i];
        lst->percentage = lrate[i] / ltotal;
    }
}

/*
================
ccEnemy::checkSkillList
================
*/
int ccEnemy::checkSkillList()
{
    ccEnemySkill *lst;
    int sid;
    ccSkillParam *spp;
    ccChar *ltg;
    int i;
    int lsnum;

    lsnum = 0;
    for ( i = 0; i < skillNum; i++ )
    {
        lst = &skillList[i];
        switch ( lst->atkId )
        {
        case 0:
            sid = -1;
            spp = lst->skiParam;
            break;
        case 1:
            sid = -1;
            spp = lst->skiParam;
            break;
        case 2:
            sid = lst->skiId;
            spp = ccGetSkillParam( sid );
            break;
        case 3:
            sid = lst->skiId;
            spp = ccGetSkillParam( sid );
            break;
        case 4:
            sid = -1;
            spp = lst->skiParam;
            break;
        case 5:
            sid = -1;
            spp = lst->skiParam;
            break;
        }
        if ( sid == 180 )
        {
            lst->intFlag = 1;
            ltg = ccSearchNearPerson( this, 96, 2, spp->triggerRange );
            if ( ltg )
            {
                lst->rangeFlag = 1;
            }
            else
            {
                lst->rangeFlag = 0;
            }
        }
        else if ( spp->type & 0x40000 )
        {
            lst->intFlag = 1;
            ltg = selectSkillTarget( sid, spp );
            if ( ltg )
            {
                lst->rangeFlag = 1;
            }
            else
            {
                lst->rangeFlag = 0;
            }
        }
        else if ( spp->type & 0x20000 )
        {
            lst->intFlag = 0;
            ltg = selectSkillTarget( sid, spp );
            if ( ltg )
            {
                lst->rangeFlag = 1;
            }
            else
            {
                lst->rangeFlag = 0;
            }
        }
        else if ( spp->type & 0x10000 )
        {
            lst->intFlag = 0;
            ltg = selectSkillTarget( sid, spp );
            if ( ltg )
            {
                lst->rangeFlag = 1;
            }
            else
            {
                lst->rangeFlag = 0;
            }
        }
        else
        {
            lst->intFlag = 0;
            ltg = targetPtr;
            if ( ccSkillRangeCheck( spp, targetDist ) )
            {
                lst->rangeFlag = 1;
            }
            else
            {
                lst->rangeFlag = 0;
            }
        }
        if ( ccSkillCostCheck( this, spp ) )
        {
            lst->costFlag = 1;
        }
        else
        {
            lst->costFlag = 0;
        }
        if ( lst->rangeFlag && lst->costFlag )
        {
            lst->atkFlag = 1;
            lst->skiId = sid;
            lst->skiParam = spp;
            lst->skiTarget = ltg;
            lsnum++;
        }
        else
        {
            lst->atkFlag = 0;
        }
    }
    return lsnum;
}

/*
================
ccEnemy::checkSkillRange
================
*/
unsigned char ccEnemy::checkSkillRange( ccChar *ch, float range )
{
    struct S0
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    unsigned char ret;
    S0 *s0;

    ret = 0;
    s0 = (S0 *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s0 + 1 );
    sceVu0CopyVector( s0->pos0, posP );
    if ( !ch->condition.dead )
    {
        if ( ch == this )
        {
            ret = 1;
        }
        else
        {
            sceVu0CopyVector( s0->pos1, ch->posP );
            sceVu0SubVector( s0->pos1, s0->pos1, s0->pos0 );
            s0->pos1[2] = 0.0f;
            s0->pos1[3] = 1.0f;
            s0->dist = sqrtf( sceVu0InnerProduct( s0->pos1, s0->pos1 ) );
            if ( s0->dist < range )
            {
                ret = 1;
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s0;
    return ret;
}

/*
================
ccEnemy::selectSkillTarget
================
*/
ccChar *ccEnemy::selectSkillTarget( int sid, ccSkillParam *spp )
{
    ccTolerance *tot;
    float perMin;
    float per;
    ccChar *ret;
    ccChar *cmnd;

    ret = 0;
    perMin = -1.0f;
    if ( sid == -1 )
    {
        return 0;
    }
    if ( spp->type & 0x40000 )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = ccNextCmnd( cmnd ) )
        {
            if ( checkSkillRange( cmnd, spp->triggerRange ) )
            {
                per = ( (ccEnemy *)cmnd )->lifeRate;
                if ( per < 0.5f && ( perMin > per || -1.0f == perMin ) )
                {
                    ret = cmnd;
                    perMin = per;
                }
            }
        }
    }
    else if ( spp->type & 0x10000 )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = ccNextCmnd( cmnd ) )
        {
            if ( checkSkillRange( cmnd, spp->triggerRange ) && !ccCheckTargetConditionBySkill( cmnd, sid ) )
            {
                return cmnd;
            }
        }
    }
    else if ( spp->type & 0x20000 )
    {
        for ( cmnd = cmndPcRoot; cmnd; cmnd = ccNextCmnd( cmnd ) )
        {
            if ( checkSkillRange( cmnd, spp->triggerRange ) && !ccCheckTargetConditionBySkill( cmnd, sid )
                 && ccCheckConditionSkillSuccess( cmnd, sid ) )
            {
                if ( ( (ccSpcChar *)cmnd )->noDeathFlag )
                {
                    per = 2000.0f;
                }
                else
                {
                    tot = &( (ccSpcParam *)cmnd->personality )->real.tolerance;
                    per = tot->body + tot->spirit;
                }
                if ( perMin > per || -1.0f == perMin )
                {
                    ret = cmnd;
                    perMin = per;
                }
            }
        }
    }
    return ret;
}

/*
================
ccEnemy::selectAttack
================
*/
unsigned char ccEnemy::selectAttack()
{
    float lpt;
    float lsp[6];
    float lper;
    int lsnum;
    int i;
    ccEnemySkill *lst;
    int lsi;

    if ( mycon->paralysis || mycon->sleep )
    {
        return 0;
    }
    lsnum = checkSkillList();
    if ( mycon->charm || mycon->confusion )
    {
        lst = &skillList[0];
        if ( lst->atkFlag )
        {
            skillId = -1;
            skillParam = lst->skiParam;
            skillTarget = targetPtr;
            atkNum = anmNum = lst->atkId;
        }
        else
        {
            return 0;
        }
        return 1;
    }
    if ( !lsnum )
    {
        return 0;
    }
    for ( lsi = 0; lsi < skillNum; lsi++ )
    {
        lst = &skillList[lsi];
        if ( lst->intFlag && lst->atkFlag )
        {
            skillId = lst->skiId;
            skillParam = lst->skiParam;
            skillTarget = lst->skiTarget;
            atkNum = anmNum = lst->atkId;
            return 1;
        }
    }
    lpt = 0.0f;
    for ( lsi = 0; lsi < skillNum; lsi++ )
    {
        lst = &skillList[lsi];
        if ( lst->atkFlag )
        {
            lpt += lst->percentage;
        }
    }
    for ( lsi = 0; lsi < skillNum; lsi++ )
    {
        lst = &skillList[lsi];
        if ( lst->atkFlag )
        {
            lsp[lsi] = lst->percentage / lpt;
        }
        else
        {
            lsp[lsi] = 0.0f;
        }
    }
    lper = 0.5f + ccRandF( 0.5f );
    lpt = 0.0f;
    for ( lsi = 0; lsi < skillNum; lsi++ )
    {
        if ( lsp[lsi] )
        {
            lpt += lsp[lsi];
            if ( lper < lpt )
            {
                i = lsi;
                goto found;
            }
        }
    }
    return 0;
found:
    lst = &skillList[i];
    if ( lst->atkFlag )
    {
        skillId = lst->skiId;
        skillParam = lst->skiParam;
        skillTarget = lst->skiTarget;
        atkNum = anmNum = lst->atkId;
        return 1;
    }
    return 0;
}

/*
================
ccEnemy::setInterval
================
*/
void ccEnemy::setInterval()
{
    atkDellay = tParam->attackDelay + ccCheckActiveEnemy() * 8;
}

/*
================
ccEnemy::clearTarget
================
*/
void ccEnemy::clearTarget()
{
    targetFlag = 0;
    targetDirc = mdirc[2] = dirc[2];
}

/*
================
ccEnemy::selectTarget
================
*/
#ifdef NON_MATCHING // 00436cb0 selectTarget__7ccEnemyFi OPEN: 23 of 319 words, register/schedule: pcnum and sw swap s2 and s0, the member base s0 sits in s3 where retail names it v0
unsigned char ccEnemy::selectTarget( int lttype )
{
    float fmin;
    short art;
    short min;
    float fart;
    int alivenum;
    int min_index;
    int pcnum;
    int index;
    ccCondition *tcon;
    ccBattleAbility *tba;
    ccChar *tt;
    S1 *sw;
    S0 *s0;

    tt = cmndPcRoot;
    pcnum = 0;
    alivenum = 0;
    for ( ; tt; tt = ccNextCmnd( tt ) )
    {
        tcon = &tt->condition;
        if ( !tcon->dead )
        {
            alivenum++;
        }
        pcnum++;
    }
    if ( pcnum > 6 )
    {
        pcnum = 6;
    }
    if ( ( !alivenum || !pcnum ) && !actNum )
    {
        targetFlag = 0;
        targetDirc = mdirc[2] = dirc[2];
        ClearCondition( &eParam );
        ClearConditionEffect();
        if ( !pgRideFlag )
        {
            actCnt = 1;
        }
        return 0;
    }
    if ( mycon->charm )
    {
        tt = ccSearchNearPerson( this, 96, 0, tParam->viewRange );
        if ( tt )
        {
            targetFlag = 1;
            targetPtr = tt;
            return 1;
        }
    }
    if ( mycon->confusion )
    {
        tt = ccSearchNearPerson( this, 99, 0, tParam->viewRange );
        if ( tt )
        {
            targetFlag = 1;
            targetPtr = tt;
            return 1;
        }
    }

    s0 = (S0 *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s0 + 1 );
    sceVu0CopyVector( s0->mp, pos );
    tt = cmndPcRoot;
    for ( index = 0; index < pcnum; index++ )
    {
        sw = &s0->s1[index];
        sceVu0CopyVector( s0->ep, tt->pos );
        sw->dist = ccGetDist( s0->mp, s0->ep );
        sw->hp = tt->HP;
        if ( !tt->condition.dead && sw->dist < tParam->viewRange )
        {
            if ( ( (ccSpcChar *)tt )->noDeathFlag && pcnum != 1 )
            {
                sw->dist = 0.0f;
            }
            sw->level = tt->base->level;
            tba = &( (ccSpcParam *)tt->personality )->real.battleAbility;
            sw->patk = tba->pAtk;
            sw->pdef = tba->pDef;
            sw->matk = tba->mAtk;
            sw->mdef = tba->mDef;
        }
        else
        {
            sw->dist = 0.0f;
        }
        tt = ccNextCmnd( tt );
    }
    if ( !lttype )
    {
        fmin = tParam->viewRange;
        min_index = -1;
        for ( index = 0; index < pcnum; index++ )
        {
            sw = &s0->s1[index];
            fart = sw->dist;
            if ( fart && fart < fmin )
            {
                fmin = fart;
                min_index = index;
            }
        }
    }
    else
    {
        min = 32767;
        min_index = -1;
        for ( index = 0; index < pcnum; index++ )
        {
            sw = &s0->s1[index];
            if ( sw->dist )
            {
                switch ( lttype )
                {
                case 0:
                    break;
                case 1:
                    art = sw->hp;
                    break;
                case 2:
                    art = sw->level;
                    break;
                }
                if ( art < min )
                {
                    min = art;
                    min_index = index;
                }
            }
        }
    }
    if ( min_index < 0 )
    {
        tt = ccSearchNearPerson( this, 3, 0, tParam->viewRange );
        if ( tt )
        {
            targetFlag = 1;
            targetPtr = tt;
        }
    }
    else
    {
        targetFlag = 1;
        tt = cmndPcRoot;
        for ( index = 0; index < min_index; index++ )
        {
            tt = ccNextCmnd( tt );
        }
        targetPtr = tt;
    }
    ccSys->spadAdrs = (unsigned int)s0;
    if ( targetFlag )
    {
        checkEnemy();
        return 1;
    }
    return 0;
}
#endif

/*
================
ccEnemy::selectTarget
================
*/
unsigned char ccEnemy::selectTarget()
{
    return selectTarget( tParam->targetType );
}

/*
================
ccEnemy::actMove
================
*/
void ccEnemy::actMove( float targetMd, float paramMd, float targetDd, float paramDd, float targetSpd, float paramSpd, float paramReduce )
{
    float radS;
    float rad1;
    float rad0;

    if ( paramReduce )
    {
        rad0 = mdirc[2];
        rad1 = rad0;
        if ( paramMd < 0.0f )
        {
            ccSetRad( &rad1, targetMd, -0.3f );
        }
        else
        {
            ccSetRad( &rad1, targetMd, 0.3f );
        }
        radS = rad1 - rad0;
        if ( radS > PI )
        {
            radS -= PI * 2;
        }
        if ( radS < -PI )
        {
            radS += PI * 2;
        }
        if ( radS < 0.0f )
        {
            radS = -radS;
        }
        targetSpd -= targetSpd * ( radS / ( PI * paramReduce ) );
        if ( targetSpd < 0.0f )
        {
            targetSpd = 0.0f;
        }
    }
    if ( paramSpd )
    {
        ccSetDist( &speed, targetSpd, paramSpd );
    }
    if ( paramMd )
    {
        ccSetRad( &mdirc[2], targetMd, paramMd );
    }
    if ( paramDd )
    {
        ccSetRad( &dirc[2], targetDd, paramDd );
    }
}

/*
================
ccEnemy::actFollow
================
*/
void ccEnemy::actFollow( float tMd, float pMd, float tSpd, float pSpd, float pRed )
{
    actMove( tMd, pMd, tMd, pMd, tSpd, pSpd, pRed );
}

/*
================
ccEnemy::actSlide
================
*/
void ccEnemy::actSlide( float tMd, float pMd, float tSpd, float pSpd, float pRed )
{
    actMove( dirc[2], pMd, tMd, pMd, tSpd, pSpd, pRed );
}

/*
================
ccEnemy::actEscape
================
*/
void ccEnemy::actEscape()
{
    float escReduce;
    int escType;

    if ( !raceId )
    {
        actEscapeX();
    }
    else
    {
        switch ( ccCheckObjectSize( this ) )
        {
        case 4:
            escReduce = 1.0f;
            break;
        case 3:
            escReduce = 0.8f;
            break;
        case 1:
        default:
            escReduce = 0.4f;
            break;
        }
        if ( !actCnt )
        {
            optFlag0 = ccRand() & 1;
            optFlag1 = ccRand() & 1;
        }
        switch ( optFlag0 )
        {
        case 0:
            escType = 0;
            break;
        case 1:
            switch ( optFlag1 )
            {
            case 0:
                escType = 1;
                break;
            case 1:
                escType = 2;
                break;
            }
            break;
        }
        actEscape( escType, escReduce );
    }
}

/*
================
ccEnemy::actEscape
================
*/
void ccEnemy::actEscape( int escType, float escReduce )
{
    float lp;
    float escapeParam;
    float crisisRaise;
    float crisisDirc;
    float crisisSpeed;

    if ( tParam->atkRangeA < 100.0f )
    {
        crisisRate = 0.8f;
    }
    if ( !raceId )
    {
        actEscapeX();
    }
    else
    {
        if ( mycon->hold )
        {
            escReduce /= 1.5f;
        }
        escapeParam = 1.0f;
        crisisRaise = 10.0f * crisisRate;
        crisisRaise = escapeParam * ( crisisRaise * crisisRaise ) / 100.0f;
        crisisSpeed = maxSpd + maxSpd * crisisRaise;
        crisisDirc = ccPiLimit( PI + targetDirc );
        if ( crisisRate < 0.4f )
        {
            lp = ccRandF( PI / 10 ) + PI * 0.4f * ( 1.0f - crisisRate );
            if ( ( eneRand >> 1 ) & 1 )
            {
                lp *= -1.0f;
            }
        }
        else if ( crisisRate < 0.8f )
        {
            lp = PI * 0.4f * crisisRate;
            if ( !( ( eneRand >> 1 ) & 1 ) )
            {
                lp *= -1.0f;
            }
        }
        else
        {
            lp = 0.0f;
        }
        crisisDirc = ccPiLimit( crisisDirc + lp );
        switch ( escType )
        {
        default:
        case 0:
            actMove( crisisDirc, crisisRate / 5.0f * escReduce, crisisDirc, 0.1f * escReduce, crisisSpeed,
                     crisisRate / 10.0f * escReduce, escReduce );
            break;
        case 1:
            actMove( crisisDirc, crisisRate / 5.0f * escReduce, targetDirc, 0.05f * escReduce, crisisSpeed,
                     crisisRate / 10.0f * escReduce, escReduce );
            break;
        case 2:
            actSlide( crisisDirc, 0.05f * escReduce, crisisSpeed, crisisRate / 10.0f * escReduce, escReduce );
            break;
        }
    }
}

/*
================
ccEnemy::actEscapeX
================
*/
void ccEnemy::actEscapeX()
{
    float lp;
    float escapeParam;
    float crisisRaise;
    float crisisParam;
    float crisisSpeed;
    float crisisDirc;

    if ( actCnt > 60 )
    {
        if ( selectAttack() )
        {
            setAct( 6 );
            actFollow( targetDirc, 0.3f, 0.0f, 0.3f, 0.0f );
        }
        else
        {
            setAct( 5 );
        }
        return;
    }
    escapeParam = 1.1f + ccRandF( 0.2f );
    crisisRaise = 10.0f * crisisRate;
    crisisParam = escapeParam * ( crisisRaise * crisisRaise ) / 100.0f;
    crisisSpeed = maxSpd + maxSpd * crisisParam;
    crisisDirc = ccPiLimit( PI + targetDirc );
    if ( crisisRate < 0.4f )
    {
        lp = ccRandF( PI / 10 ) + PI * 0.4f * ( 1.0f - crisisRate );
        if ( ( eneRand >> 1 ) & 1 )
        {
            lp *= -1.0f;
        }
    }
    else if ( crisisRate < 0.8f )
    {
        lp = PI * 0.4f * crisisRate;
        if ( !( ( eneRand >> 1 ) & 1 ) )
        {
            lp *= -1.0f;
        }
    }
    else
    {
        lp = 0.0f;
    }
    crisisDirc = ccPiLimit( crisisDirc + lp );
    actMove( crisisDirc, 0.2f, crisisDirc, 0.5f, crisisSpeed, crisisRate, 2.0f );
}


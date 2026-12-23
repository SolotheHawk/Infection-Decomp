// enemy.cpp -- TODO: one-line purpose

#include "source/enemy.h"
#include "source/calc.h"
#include "source/enesub.h"
#include "source/gamectrl.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/effect2.h"
#include "source/spc.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"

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
    if ( tParam->atkRangeA != 0.0f )
    {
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
#ifdef NON_MATCHING // 00433e80 moveEnemy__7ccEnemyFv
void ccEnemy::moveEnemy()
{
    int i;                                   // s0
    int cRateB;                              // s2
    int cRateA;                              // s0
    float lcs;                               // $f1
    float lcd;                               // $f20
    float lcc;                               // sp+208
    float lf;                                // sp+208
    float bp[4];                             // sp+176
    float ap[4];                             // sp+160
    float hp1[4];                            // sp+144
    int retry;                               // s1
    int result;                              // s0
    float lposP[4];                          // sp+128
    float lpos[4];                           // sp+112
    float mvec[4];                           // sp+96
    float mm;                                // $f21
    float ss;                                // $f20
    float ff;                                // sp+204
    float overSpeed;                         // $f1
    int correctRate;                         // v0
    // TODO
}
#endif

/*
================
ccEnemy::animEnemy
================
*/
#ifdef NON_MATCHING // 00434560 animEnemy__7ccEnemyFv
void ccEnemy::animEnemy()
{
    short lact;                              // s1
    float lcr;                               // $f2
    unsigned short lspd;                     // s0
    float lspf;                              // sp+128
    char anmName2[30];                       // sp+96
    char anmName1[30];                       // sp+64
    // TODO
}
#endif

/*
================
ccEnemy::noteEnemy
================
*/
#ifdef NON_MATCHING // 00434880 noteEnemy__7ccEnemyFv
void ccEnemy::noteEnemy()
{
    // TODO
}
#endif

/*
================
ccEnemy::dispEnemy
================
*/
#ifdef NON_MATCHING // 004348b0 dispEnemy__7ccEnemyFv
void ccEnemy::dispEnemy()
{
    float ltrans;                            // sp+128
    S *s;                                    // v0
    float lmat[4][4];                        // sp+64
    float lofs[4];                           // sp+48
    // TODO
}
#endif

/*
================
ccEnemy::defaultThink
================
*/
#ifdef NON_MATCHING // 00434ac0 defaultThink__7ccEnemyFv
void ccEnemy::defaultThink()
{
    // TODO
}
#endif

/*
================
ccEnemy::interruptThink
================
*/
#ifdef NON_MATCHING // 004353f0 interruptThink__7ccEnemyFv
void ccEnemy::interruptThink()
{
    // TODO
}
#endif

/*
================
ccEnemy::entryDrainEnemy
================
*/
#ifdef NON_MATCHING // 004359e0 entryDrainEnemy__7ccEnemyFv
void ccEnemy::entryDrainEnemy()
{
    short dc;                                // v0
    ccCondition *lc;                         // v0
    int lid;                                 // s1
    ccEntryParam ep;                         // sp+64
    ccEntry *ent;                            // v0
    ccChar *ch;                              // s0
    // TODO
}
#endif

/*
================
ccEnemy::startSkill
================
*/
#ifdef NON_MATCHING // 00435ac0 startSkill__7ccEnemyFv
void ccEnemy::startSkill()
{
    // TODO
}
#endif

/*
================
ccEnemy::affectSkill
================
*/
#ifdef NON_MATCHING // 00435b80 affectSkill__7ccEnemyFv
void ccEnemy::affectSkill()
{
    // TODO
}
#endif

/*
================
ccEnemy::clearSkillList
================
*/
#ifdef NON_MATCHING // 00435c40 clearSkillList__7ccEnemyFv
void ccEnemy::clearSkillList()
{
    int i;                                   // a1
    ccEnemySkill *lst;                       // v0
    // TODO
}
#endif

/*
================
ccEnemy::initSkillList
================
*/
#ifdef NON_MATCHING // 00435cf0 initSkillList__7ccEnemyFv
void ccEnemy::initSkillList()
{
    ccSkillParam *spp;                       // v0
    int sid;                                 // s2
    ccEnemySkill *lst;                       // v0
    int sflag;                               // a1
    int aflag;                               // s1
    char *lanm;                              // v0
    int num;                                 // s0
    // TODO
}
#endif

/*
================
ccEnemy::setSkillRate
================
*/
#ifdef NON_MATCHING // 00435ef0 setSkillRate__7ccEnemyFv
void ccEnemy::setSkillRate()
{
    int i;                                   // v1
    float ltotal;                            // sp+32
    float lrate[6];                          // sp
    ccEnemySkill *lst;                       // v0
    // TODO
}
#endif

/*
================
ccEnemy::checkSkillList
================
*/
#ifdef NON_MATCHING // 004360d0 checkSkillList__7ccEnemyFv
int ccEnemy::checkSkillList()
{
    int lsnum;                               // s6
    int i;                                   // s4
    ccChar *ltg;                             // s3
    ccSkillParam *spp;                       // s2
    int sid;                                 // s1
    ccEnemySkill *lst;                       // s0
    // TODO
}
#endif

/*
================
ccEnemy::checkSkillRange
================
*/
#ifdef NON_MATCHING // 004365a0 checkSkillRange__7ccEnemyFP6ccCharf
unsigned char ccEnemy::checkSkillRange( ccChar *ch, float range )
{
    unsigned char ret;                       // s0
    S0 *s0;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemy::selectSkillTarget
================
*/
#ifdef NON_MATCHING // 004366a0 selectSkillTarget__7ccEnemyFiP12ccSkillParam
ccChar *ccEnemy::selectSkillTarget( int sid, ccSkillParam *spp )
{
    ccTolerance *tot;                        // v0
    float perMin;                            // sp+112
    float per;                               // $f1
    ccChar *ret;                             // s0
    ccChar *cmnd;                            // v0
    // TODO
}
#endif

/*
================
ccEnemy::selectAttack
================
*/
#ifdef NON_MATCHING // 00436940 selectAttack__7ccEnemyFv
unsigned char ccEnemy::selectAttack()
{
    int lsi;                                 // v1
    float lpt;                               // sp+64
    float lsp[6];                            // sp+32
    float lper;                              // $f1
    int lsnum;                               // v0
    int i;                                   // v0
    ccEnemySkill *lst;                       // v0
    // TODO
}
#endif

/*
================
ccEnemy::setInterval
================
*/
#ifdef NON_MATCHING // 00436c40 setInterval__7ccEnemyFv
void ccEnemy::setInterval()
{
    // TODO
}
#endif

/*
================
ccEnemy::clearTarget
================
*/
#ifdef NON_MATCHING // 00436c80 clearTarget__7ccEnemyFv
void ccEnemy::clearTarget()
{
    // TODO
}
#endif

/*
================
ccEnemy::selectTarget
================
*/
#ifdef NON_MATCHING // 00436cb0 selectTarget__7ccEnemyFi
unsigned char ccEnemy::selectTarget( int lttype )
{
    short art;                               // s7
    short min;                               // a1
    float fart;                              // sp+144
    float fmin;                              // $f1
    int alivenum;                            // v1
    int min_index;                           // v0
    int pcnum;                               // s2
    int index;                               // s1
    ccCondition *tcon;                       // v0
    ccBattleAbility *tba;                    // v0
    ccChar *tt;                              // v0
    S1 *sw;                                  // s0
    S0 *s0;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemy::selectTarget
================
*/
#ifdef NON_MATCHING // 004371b0 selectTarget__7ccEnemyFv
unsigned char ccEnemy::selectTarget()
{
    // TODO
}
#endif

/*
================
ccEnemy::actMove
================
*/
#ifdef NON_MATCHING // 004371e0 actMove__7ccEnemyFfffffff
void ccEnemy::actMove( float targetMd, float paramMd, float targetDd, float paramDd, float targetSpd, float paramSpd, float paramReduce )
{
    float radS;                              // $f1
    float rad1;                              // sp+76
    float rad0;                              // sp+80
    // TODO
}
#endif

/*
================
ccEnemy::actFollow
================
*/
#ifdef NON_MATCHING // 00437420 actFollow__7ccEnemyFfffff
void ccEnemy::actFollow( float tMd, float pMd, float tSpd, float pSpd, float pRed )
{
    // TODO
}
#endif

/*
================
ccEnemy::actSlide
================
*/
#ifdef NON_MATCHING // 00437460 actSlide__7ccEnemyFfffff
void ccEnemy::actSlide( float tMd, float pMd, float tSpd, float pSpd, float pRed )
{
    // TODO
}
#endif

/*
================
ccEnemy::actEscape
================
*/
#ifdef NON_MATCHING // 004374a0 actEscape__7ccEnemyFv
void ccEnemy::actEscape()
{
    float escReduce;                         // $f20
    int escType;                             // s0
    // TODO
}
#endif

/*
================
ccEnemy::actEscape
================
*/
#ifdef NON_MATCHING // 00437610 actEscape__7ccEnemyFif
void ccEnemy::actEscape( int escType, float escReduce )
{
    float lp;                                // $f1
    float escapeParam;                       // sp+64
    float crisisRaise;                       // sp+64
    float crisisSpeed;                       // $f21
    float crisisDirc;                        // $f20
    // TODO
}
#endif

/*
================
ccEnemy::actEscapeX
================
*/
#ifdef NON_MATCHING // 00437960 actEscapeX__7ccEnemyFv
void ccEnemy::actEscapeX()
{
    float lp;                                // $f1
    float escapeParam;                       // $f2
    float crisisRaise;                       // sp+48
    float crisisParam;                       // sp+48
    float crisisSpeed;                       // $f20
    float crisisDirc;                        // $f21
    // TODO
}
#endif


// boss03.cpp -- ccBoss03: the third phase boss (leaf and laser)

#include "source/boss03.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/enesub.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/evmng.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// invented name: a boss slave seen as a leaf
static inline ccBoss03Leaf *AsLeaf( ccBoss *b )
{
    return (ccBoss03Leaf *)b;
}

/*
================
ccThBoss03Delete
================
*/
static void ccThBoss03Delete( void *bs )
{
    delete (ccBoss03 *)bs;
}

/*
================
ccThBoss03
================
*/
void ccThBoss03( ccTscb *tscb )
{
    ccBoss03 *bs;

    tscb->name = "BOSS03";
    bs = new ccBoss03;
    tscb->func = ccThBoss03Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do
    {
        tscb->Breath( 1 );
        bs->Main();
    } while ( !bs->CheckExit() );
    tscb->param[0] = 1;
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

static int boss03EpitaphActTbl[30] =
{
    3, 2, 30, 10, 3, 2, 30, 4,
    2, 30, 1, 2, 30, 3, 2, 30,
    9, 3, 250, 6, 1500, 2, 30, 4,
    2, 30, 1, 2, 30, -1,
};

static char *Boss03SlaveAnmTbl[24] =
{
    "ANM_ex31atc0", 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, "ANM_ex31atc0",
    0, 0, 0, 0,
};

static char *Boss03AnmTbl[32] =
{
    "ANM_ex31nut0", 0, 0, 0,
    "ANM_ex31atc3", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex3xnut0", "ANM_ex3xatc0", "ANM_ex3xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, "ANM_ex31atc2", "ANM_ex31grow", 0,
    0, 0, 0, 0,
};

/*
================
ccBoss03::_ClearLeafHold
================
*/
// invented name: clears the hold flag of every leaf (retail expands it into Main)
inline void ccBoss03::_ClearLeafHold()
{
    ccBoss03Leaf *slv;
    int i;

    slv = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        slv->condition.hold = 0;
        slv++;
    }
}

/*
================
ccBoss03::_CopyPos
================
*/
// invented name: takes a character's position
inline void ccBoss03::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

/*
================
ccBoss03::_CopyDirc
================
*/
// invented name: takes a character's direction
inline void ccBoss03::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
}

/*
================
ccBoss03::_EntryLeaf
================
*/
// invented name: orders the first leaf that has not dropped yet, and returns its slave id (-1: none)
inline int ccBoss03::_EntryLeaf( int on )
{
    ccBoss03Leaf *slv;
    int i;
    int id;

    id = -1;
    slv = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( !slv->m_bDrop )
        {
            slv->m_actCnt = 0;
            slv->OffExit();
            slv->Order( on );
            id = slv->CheckSlaveID();
            break;
        }
        slv++;
    }
    return id;
}

/*
================
ccBoss03::_EntryLeaves
================
*/
// invented name: orders twelve leaves that have not dropped yet
inline void ccBoss03::_EntryLeaves( int on )
{
    ccBoss03Leaf *slv;
    int i;
    int n;

    for ( n = 0; n < 12; n++ )
    {
        slv = (ccBoss03Leaf *)slaveCtrl[0];
        for ( i = 0; i < slaveNum[0]; i++ )
        {
            if ( !slv->m_bDrop )
            {
                slv->m_actCnt = 0;
                slv->OffExit();
                slv->Order( on );
                slv->CheckSlaveID();
                break;
            }
            slv++;
        }
    }
}

// invented name: pauses a particle generator
static inline void ccPauseParticle( ccParticleGenerator *g )
{
    g->pauseFlag = 1;
}

// invented name: selects a particle generator's texture
static inline void ccSetParticleTexMod( ccParticleGenerator *g, short t )
{
    g->pTexMod = t;
}

// invented name: resumes a particle generator
static inline void ccResumeParticle( ccParticleGenerator *g )
{
    g->pauseFlag = 0;
}

// invented name: shifts a leaf sideways in player space (the side by its slave
// ID) and stores the shifted player-space position in posP
static inline void _ShiftLeafPos( ccBoss *ch )
{
    float tposP[4];
    float offset[4];
    float dist;

    ccVu0ClearVector( offset );
    if ( ch->CheckSlaveID() & 1 )
    {
        dist = 137.6f;
    }
    else
    {
        dist = -137.6f;
    }
    offset[0] = dist * cosf( ch->dirc[2] );
    offset[1] = dist * sinf( ch->dirc[2] );
    ccTransPosW2P( tposP, ch->pos );
    sceVu0AddVector( tposP, tposP, offset );
    ccTransPosP2W( ch->pos, tposP );
    sceVu0CopyVector( ch->posP, tposP );
}

// invented name: replaces a coordinate's local matrix and marks its world matrix stale
static inline void _SetCoordMatrix( ccCoord *c, float (*m)[4] )
{
    sceVu0CopyMatrix( c->matrix, m );
    c->matCalcSW = 1;
}

// invented name: the world position of an object (retail inlines it where a boss reads one)
static inline void _GetObjPos( ccObj *ob, float *p )
{
    ob->SetLWMatrix();
    sceVu0CopyVector( p, ob->lwMatrix[3] );
}

/*
================
ccBoss03::_OrderDroppedLeaves
================
*/
// invented name: orders every leaf that has dropped and is still in play
inline void ccBoss03::_OrderDroppedLeaves( int on )
{
    ccBoss03Leaf *slv;
    int i;

    slv = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        if ( slv->m_bDrop && !slv->CheckExit() )
        {
            slv->Order( on );
        }
        slv++;
    }
}

/*
================
ccBoss03::_CountDroppedLeaves
================
*/
// invented name: counts the leaves that have dropped
inline int ccBoss03::_CountDroppedLeaves( ccBoss03Leaf *slv )
{
    int i;
    int n;

    for ( i = 0, n = 0; i < 12; i++ )
    {
        if ( slv->m_bDrop )
        {
            n++;
        }
        slv++;
    }
    return n;
}

/*
================
ccBoss03::ccBoss03
================
*/
ccBoss03::ccBoss03()
{
    ENTRYAFTERIMAGE_T *t;
    ccBoss03Leaf *slv;
    int i;

    SetBaseParam( ccGetBossParam( 2 ), &param );
    actAnmTbl = Boss03AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] -= 500.0f;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x31" );
    clump = 0;
    m_clumpx = 0;
    m_clumpw = 0;
    anm = new ccAnm;
    m_anmw = new ccAnm;
    m_actCnt = 0;
    m_growInterval = 0;
    m_bEpitaph = 0;
    m_camID = 1;
    m_bDropping = 0;
    m_laserFlash = -1;
    m_breserveLaser = 0;
    m_bExplosion = 0;
    m_bPrepareExplodeAll = 0;
    m_bHighDrive = 0;
    m_bLaserOnece = 0;
    m_laserCount = 0;
    memset( m_atkCount, 0, sizeof( m_atkCount ) );
    m_atkWait = abs( ccRand() & 31 );
    m_stopTime = 0;
    m_stopCounter = 0;
    m_dmgCount = 100;
    m_bReserveLeafDrop = 0;
    m_explodeLeafNum = 0;
    m_leafGrowSE = -1;
    m_bNoLeaf = 0;
    ccBoss03Leaf::cmn_ccsc = ccscEff;
    slaveNum[0] = 12;
    slaveCtrl[0] = new ccBoss03Leaf[12];
    slv = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        slv->SetMaster( this, i );
        slv++;
    }
    ccEntryCmnd( this );
    ChangeAction( 0, 3, 4 );
    ENTRYAFTERIMAGE_T ai;

    ai.color = 0xffffff;
    ai.colorAlpha = 100.0f;
    ai.colorSpd = 0;
    ai.maxFrame = 60.0f;
    ai.transparency = 0.5f;
    ai.transSpd = ( ai.transparency - 1.0f ) / ai.maxFrame;
    memcpy( &m_aiLaser, &ai, sizeof( ai ) );
    t = &m_eai;
    t->maxFrame = 20.0f;
    t->color = -1;
    t->colorAlpha = 100.0f;
    t->colorSpd = 0;
    t->transparency = 1.0f;
    t->transSpd = -0.05f;
    InitBossEffect( 64 );
    InitCenterPos();
    InitStageEffect();
    InitAfterImage( anm, 5 );
    ccStartBossBlur( bossBlur );
    ccSetBossBlurColor( bossBlur, 0x48808080 );
    ccSetBossBlurScale( bossBlur, 1.01f );
    m_blurRad = 0;
    m_blurScale = 1.005f;
    SetPatternTbl( boss03EpitaphActTbl );
    m_bReserveLeafDrop = 1;
}

/*
================
ccBoss03::~ccBoss03
================
*/
ccBoss03::~ccBoss03()
{
    delete anm;
    delete m_anmw;
    delete[] (ccBoss03Leaf *)slaveCtrl[0];
}

/*
================
ccBoss03::CalcCamera
================
*/
void ccBoss03::CalcCamera()
{
    float vecPos[4];

    if ( m_camID == 3 )
    {
        float rad;

        rad = 5.759587f + dirc[2];
        switch ( actNum )
        {
        case 27:
        {
            float mat[4][4];
            float vec[4];
            float vecView[4];

            if ( rad > PI )
            {
                rad -= PI * 2;
            }
            if ( rad < -PI )
            {
                rad += PI * 2;
            }
            vec[0] = -pos[0];
            vec[1] = -pos[1];
            vec[2] = -pos[2];
            vec[3] = 1.0f;
            sceVu0UnitMatrix( mat );
            sceVu0TransMatrix( mat, mat, vec );
            sceVu0RotMatrixY( mat, mat, 0.2617994f );
            sceVu0RotMatrixZ( mat, mat, rad );
            sceVu0TransMatrix( mat, mat, pos );
            sceVu0CopyVector( vecPos, pos );
            sceVu0CopyVector( vecView, pos );
            vecPos[0] += 1.0f;
            vecPos[1] += 1.0f;
            vecPos[2] += 1500.0f;
            sceVu0ApplyMatrix( vecPos, mat, vecPos );
            cameraSetPos( vecPos, 3 );
            cameraSetView( vecView, 3 );
            break;
        }
        {
            float cp[4];
            float cv[4];
            float offset[4];
            float mat[4][4];

        case 28:
        {
            ccVu0ClearVector( offset );
            sceVu0UnitMatrix( mat );
            offset[0] = 2000.0f;
            sceVu0RotMatrixZ( mat, mat, -PI / 2 );
            sceVu0RotMatrixZ( mat, mat, targetDirc );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( cp, pos, offset );
            cp[2] = 100.0f;
            sceVu0CopyVector( cv, pos );
            cameraSetPos( cp, 3 );
            cameraSetView( cv, 3 );
            break;
        }
        case 25:
            if ( actProccess == 0 )
            {
                dirc[2] = centerDirc;
                sceVu0UnitMatrix( mat );
                sceVu0RotMatrixZ( mat, mat, dirc[2] );
                sceVu0CopyVector( vecPos, pos );
                vecPos[0] += 0.1f;
                vecPos[1] -= 1000.0f;
                vecPos[2] = 50.0f;
                sceVu0SubVector( vecPos, vecPos, pos );
                sceVu0ApplyMatrix( vecPos, mat, vecPos );
                sceVu0AddVector( vecPos, vecPos, pos );
                cameraSetPos( vecPos, 3 );
                cameraSetView( pos, 3 );
            }
            else if ( actProccess == 2 )
            {
                int r;
                float vecView[4];
                ccChar *pc;
                float dr;
                float vt[4];

                if ( anm->frameNow < 135 && actCount++ == 15 )
                {
                    actCount = 0;
                }
                else if ( anm->frameNow == 135 )
                {
                    sceVu0CopyVector( m_vecPrevLaser, pos );
                    pc = cmndPcRoot;
                    sceVu0CopyVector( vecPos, pc->pos );
                    pos[0] = vecPos[0];
                    pos[1] = vecPos[1];
                    ccSetDirc( &dirc[2], centerDirc, 256 );
                    m_camID = 3;
                    sceVu0UnitMatrix( mat );
                    sceVu0RotMatrixZ( mat, mat, dirc[2] );
                    sceVu0CopyVector( vecPos, pos );
                    vecPos[0] += 0.1f;
                    vecPos[1] -= 1000.0f;
                    vecPos[2] = 50.0f;
                    sceVu0SubVector( vecPos, vecPos, pos );
                    sceVu0ApplyMatrix( vecPos, mat, vecPos );
                    sceVu0AddVector( vecPos, vecPos, pos );
                    cameraSetPos( vecPos, 3 );
                    sceVu0CopyVector( vecView, pos );
                    vecView[2] = 10.0f;
                    cameraSetView( vecView, 3 );
                    m_camCount = 0;
                    m_laserFlash = scFadeDef->EntryFlash3( 80, 80, 20, 0x80e0ffff, 0, 0, 512.0f, 384.0f );
                }
                r = ccRand();
                if ( anm->frameNow >= 150 )
                {
                    m_camCount++;
                    dr = ccRandF();
                    if ( dr < -PI )
                    {
                        dr += PI * 2;
                    }
                    if ( dr > PI )
                    {
                        dr -= PI * 2;
                    }
                    sceVu0CopyVector( vt, pos );
                    vt[2] = 10.0f;
                    vt[2] += sinf( dr ) * 100.0f;
                    cameraSetView( vt, 3 );
                }
            }
            break;
        }
        }
    }
}

/*
================
ccBoss03::SetupLaserShock
================
*/
#ifdef NON_MATCHING // 00489920 SetupLaserShock__8ccBoss03Fv OPEN: 22 of 224 words, register/schedule: register allocation differs
void ccBoss03::SetupLaserShock()
{
    int li;
    int i;
    int len;
    int index;
    char *c;
    ccChunkIndex *idx;
    ccSubstSearchResult res( 64 );
    ccBoss03LaserShock *shock;
    ccBoss03Leaf *leaf;
    ccObj *obj;

    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    shock = m_laserShock;
    if ( actNum != 25 )
    {
        return;
    }
    anm->GetSubstAdrs( "OBJ_ex31les*", &res );
    for ( i = 0; i < res.num; i++ )
    {
        obj = (ccObj *)res.tbl[i].adrs;
        idx = obj->index;
        len = strlen( idx->name );
        c = &idx->name[len - 2];
        if ( c[0] == '0' && c[1] == '0' )
        {
            li = 0;
        }
        else if ( c[0] == '0' && c[1] == '5' )
        {
            li = 1;
        }
        else if ( c[0] == '1' && c[1] == '0' )
        {
            li = 2;
        }
        else if ( c[0] == '1' && c[1] == '5' )
        {
            li = 3;
        }
        else if ( c[0] == '2' && c[1] == '0' )
        {
            li = 4;
        }
        else if ( c[0] == '2' && c[1] == '5' )
        {
            li = 5;
        }
        else if ( c[0] == '3' && c[1] == '0' )
        {
            li = 6;
        }
        else if ( c[0] == '3' && c[1] == '5' )
        {
            li = 7;
        }
        else if ( c[0] == '4' && c[1] == '0' )
        {
            li = 8;
        }
        else if ( c[0] == '4' && c[1] == '5' )
        {
            li = 9;
        }
        else if ( c[0] == '5' && c[1] == '0' )
        {
            li = 10;
        }
        else if ( c[0] == '5' && c[1] == '5' )
        {
            li = 11;
        }
        else
        {
            li = -1;
        }
        if ( li != -1 )
        {
            if ( li & 1 )
            {
                index = li - 1;
            }
            else
            {
                index = li + 1;
            }
            shock[li].Init( obj, leaf[index].m_objLeaf, li );
        }
    }
    m_shockIdx = 0;

}
#endif

/*
================
ccBoss03::Main
================
*/
void ccBoss03::Main()
{
    switch ( actNum )
    {
    case 0:
    case 12:
    case 22:
    case 21:
    case 29:
        m_atkWait--;
        if ( m_atkWait < 0 )
        {
            m_atkWait = 0;
        }
        break;
    }
    ccBoss::Main();
    CalcCamera();
    condition.hold = 0;
    _ClearLeafHold();
}

/*
================
ccBoss03::Affect
================
*/
void ccBoss03::Affect()
{
    short hp;
    short mhp;
    short p0;

    mhp = maxHP;
    hp = HP;
    p0 = affectParam[0];
    if ( !lockPlayer )
    {
        switch ( affectType )
        {
        case 13:
            ChangeAction( 11, 2, 4 );
            affectType = 0;
            HP = 4500;
            maxHP = 4500;
            ccSetBossPP( (ccBossParam *)personality, -1 );
            ccSetBossPPcount( (ccBossParam *)personality, 0 );
            if ( m_leafGrowSE != -1 )
            {
                ccSeOffLoop( 230, m_leafGrowSE );
            }
            break;
        case 1:
        case 3:
            ccEntryFlyFontNum( 2, p0, pos, 1.4f, 1.5f, -20 );
            if ( p0 >= 0 )
            {
                _DispHitMark( affectPerson );
                if ( cheatHP )
                {
                    hp -= p0 / 10;
                    if ( hp < mhp / 2 )
                    {
                        hp = mhp / 2;
                    }
                }
                else
                {
                    hp -= p0;
                }
                if ( hp < 1 )
                {
                    hp = 0;
                    ClearCondition();
                    ChangeAction( 14, 2, 4 );
                }
                else if ( affectType == 1 )
                {
                    ChangeAction( ccGetDmgActNum(), 0, 4 );
                }
                HP = hp;
            }
            if ( !CheckEpitaph() && !m_bHighDrive )
            {
                if ( ( hp = GetPP() ) >= GetMaxPP() >> 1 )
                {
                    m_breserveLaser = 1;
                    m_bHighDrive = 1;
                }
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}

/*
================
ccBoss03::CheckEpitaph
================
*/
int ccBoss03::CheckEpitaph()
{
    return m_bEpitaph;
}

/*
================
ccBoss03::Action
================
*/
void ccBoss03::Action()
{
}

/*
================
ccBoss03::Think
================
*/
void ccBoss03::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
        OnThinkDmg0();
        break;
    case 2:
        OnThinkDmg0();
        break;
    case 7:
        OnThinkDash();
        break;
    case 20:
        OnThinkLeafDrop();
        break;
    case 23:
        OnThinkLeafCountDown();
        break;
    case 4:
        OnThinkWave();
        break;
    case 25:
        OnThinkLaser();
        break;
    case 12:
        OnThinkEpitaph();
        break;
    case 14:
        OnThinkDie();
        break;
    case 26:
        OnThinkLeafGrow();
        break;
    case 21:
        OnThinkWander();
        break;
    case 27:
        OnThinkRise();
        break;
    case 28:
        OnThinkFall();
        break;
    case 22:
        OnThinkStop();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 29:
        OnThinkReturn();
        break;
    case 30:
        OnThinkDestroyLeaf();
        break;
    case 31:
        OnThinkNeedle();
        break;
    case 5:
        OnThinkDataDrainAtk();
        break;
    case 18:
        OnThinkChase();
        break;
    case 11:
        OnThinkDataDrain();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    }
}

/*
================
ccBoss03::Slave
================
*/
void ccBoss03::Slave()
{
    int i;
    ccBoss03Leaf *slv;
    int sn;

    for ( i = 0; i < 4; i++ )
    {
        if ( slaveNum[i] )
        {
            slv = (ccBoss03Leaf *)slaveCtrl[i];
            for ( sn = 0; sn < slaveNum[i]; sn++ )
            {
                if ( !slv->CheckExit() )
                {
                    slv->OnDraw();
                }
                slv->Main();
                slv++;
            }
        }
    }
}

/*
================
ccBoss03::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 0048a3b0 ExecPatternIndex__8ccBoss03FPii OPEN: 13 of 231 words, register/schedule: retail steps index before it stores m_stopTime; with the byte cleared the float constants shift it (`uninit`: 4 at best)
// invented name: a search range no distance reaches
static const float BOSS03_ANY_DIST = 999999.0f;

int ccBoss03::ExecPatternIndex( int *tbl, int _index )
{
    int id;
    ccChar *target;
    int index;
    int action;

    index = _index;
    action = tbl[index++];
    if ( action == -1 )
    {
        index = 1;
        _index = index;
        action = tbl[0];
    }
    patNum = action;
    switch ( action )
    {
    case 2:
        m_stopTime = tbl[index++];
        m_stopCounter = 0;
        ChangeAction( 12, 3, 4 );
        break;
    case 1:
        if ( CheckEpitaph() )
        {
            ChangeAction( 13, 3, 4 );
        }
        else
        {
            ChangeAction( 4, 3, 4 );
        }
        break;
    case 9:
    case 11:
    case 10:
        if ( action == 9 || action == 10 )
        {
            targetChar = SelectTarget( patTbl[index++], BOSS03_ANY_DIST );
        }
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            targetChar = SelectTarget( 3, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
            {
                ExecPattern( 2, 30, 0, 0 );
                return _index;
            }
        }
        CalcTargetInfo();
        if ( action == 10 )
        {
            int s[3] = { 157, 158, 160 };

            id = s[abs( ccRand() % 3 )];
        }
        else
        {
            id = patTbl[index++];
            // a choice on the action whose value nothing uses (retail branches and
            // does nothing in either arm)
            action == 9 ? 1 : 0;
        }
        ccItemSkillCompel( this, targetChar, id, 1 );
        ExecPattern( 2, -2, 0, 0 );
        break;
    default:
        index = ccBoss::ExecPatternIndex( tbl, _index );
        break;
    }
    return index;
}
#endif

/*
================
ccBoss03::ChangeAction
================
*/
#ifdef NON_MATCHING // 0048a750 ChangeAction__8ccBoss03Fssi OPEN: 5 of 108 words, register/schedule: retail evaluates the InitAfterImage count (m_aiMngr.maxAfterImgs) before this and anm; matches with a ccBossAfterImageManager accessor GetMaxAfterImgs() (header change, pending)
void ccBoss03::ChangeAction( short n, short forbid, int af )
{
    int chg;

    chg = 0;
    switch ( forbid )
    {
    case 0:
        if ( !actForbid )
        {
            chg = 1;
        }
        break;
    case 1:
        actForbid = 0;
        chg = 1;
        break;
    case 2:
        actForbid = forbid;
        chg = 1;
        break;
    case 3:
        actForbid = forbid;
        chg = 1;
        break;
    }
    if ( chg )
    {
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if ( af && actNum != 25 && actAnmTbl[actNum] )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] ), 0 );
            if ( !CheckEpitaph() )
            {
                SetupLeafObjPtr();
            }
            if ( actNum == 0 )
            {
                m_bIsNeutralAnm = 1;
            }
            else if ( actNum == 12 )
            {
                if ( m_bUseAfterImage )
                {
                    InitAfterImage( anm, m_aiMngr.maxAfterImgs );
                }
            }
            else
            {
                m_bIsNeutralAnm = 0;
            }
        }
    }
}
#endif

/*
================
ccBoss03::SetupLeafObjPtr
================
*/
void ccBoss03::SetupLeafObjPtr()
{
    int leafidx;
    ccBoss03Leaf *slv;
    int i;
    ccBoss03Leaf *leaf;
    ccSubstSearchResult res( 64 );
    ccSubstSearchResult res2( 64 );
    ccSubstSearchResult res3( 64 );

    slv = (ccBoss03Leaf *)slaveCtrl[0];
    if ( slv )
    {
        anm->GetSubstAdrs( "EXT_ex31leaf*", &res );
        anm->GetSubstAdrs( "OBJ_ex31ligh", &res2 );
        anm->GetSubstAdrs( "OBJ_ex31les*", &res3 );
        if ( res.num == 0 )
        {
            for ( i = 0; i < 12; i++ )
            {
                slv[i].m_objLeaf = 0;
            }
        }
        else
        {
            for ( i = 0; i < 12; i++ )
            {
                leafidx = _GetLeafIndex( &res.tbl[i] );
                slv[leafidx].m_objLeaf = (ccObj *)res.tbl[i].adrs;
                leaf = &slv[leafidx];
                leaf->m_objLight = (ccObj *)res2.tbl[i].adrs;
            }
        }
        if ( res2.num == 0 )
        {
            for ( i = 0; i < 12; i++ )
            {
                slv[i].m_objLight = 0;
            }
        }
        else
        {
            for ( i = 0; i < 12; i++ )
            {
                leafidx = _GetLeafIndex( &res.tbl[i] );
                slv[leafidx].m_objLight = (ccObj *)res2.tbl[i].adrs;
            }
        }
    }
}


/*
================
ccBoss03::_GetLeafIndex
================
*/
#ifdef NON_MATCHING // 0048abf0 _GetLeafIndex__8ccBoss03FP16ccSubstSearchTbl OPEN: 158 of 193 words, control flow: the switch's case-to-arm order differs (retail's 2816 test branches to the arm this build places after the 3584 arm)
int ccBoss03::_GetLeafIndex( ccSubstSearchTbl *tbl )
{
    ccChunkIndex *index;
    int len;
    char *c;
    char *name;

    switch ( tbl->ccstag )
    {
    case 0x900:
        index = ( (ccClump *)tbl->adrs )->index;
        break;
    case 0x100:
        index = ( (ccObj *)tbl->adrs )->index;
        break;
    case 0x800:
        index = ( (ccCam *)tbl->adrs )->index;
        break;
    case 0x200:
        index = ( (ccMaterial *)tbl->adrs )->chunk->index;
        break;
    case 0xb00:
        break;
    case 0xe00:
        index = ( (ccEffObj *)tbl->adrs )->index;
        break;
    case 0xd00:
        index = ( (ccPart *)tbl->adrs )->index;
        break;
    default:
        index = 0;
        break;
    }
    name = index->name;
    len = strlen( name );
    if ( len < 2 )
    {
        return -1;
    }
    c = &name[len - 2];
    if ( c[0] == 'a' && c[1] == 'f' )
    {
        return 0;
    }
    if ( c[0] == '0' && c[1] == '1' )
    {
        return 1;
    }
    if ( c[0] == '0' && c[1] == '2' )
    {
        return 2;
    }
    if ( c[0] == '0' && c[1] == '3' )
    {
        return 3;
    }
    if ( c[0] == '0' && c[1] == '4' )
    {
        return 4;
    }
    if ( c[0] == '0' && c[1] == '5' )
    {
        return 5;
    }
    if ( c[0] == '0' && c[1] == '6' )
    {
        return 6;
    }
    if ( c[0] == '0' && c[1] == '7' )
    {
        return 7;
    }
    if ( c[0] == '0' && c[1] == '8' )
    {
        return 8;
    }
    if ( c[0] == '0' && c[1] == '9' )
    {
        return 9;
    }
    if ( c[0] == '1' && c[1] == '0' )
    {
        return 10;
    }
    if ( c[0] == '1' && c[1] == '1' )
    {
        return 11;
    }
    return -1;
}
#endif

/*
================
ccBoss03::OnFireEnd
================
*/
void ccBoss03::OnFireEnd()
{
    ccBoss03Leaf *leaf;
    int i;
    ccSkillParam *srcParam;
    ccSkillParam newParam;
    int expNum;

    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        if ( leaf->m_bDrop && leaf->CheckExit() == 0 )
        {
            return;
        }
        leaf++;
    }
    m_bExplosion = 0;
    ChangeAction( 28, 3, 4 );
    srcParam = ccGetBossSkillParam( 10 );
    newParam = *srcParam;
    expNum = m_explodeLeafNum;
    newParam.atk = expNum * 300 / 7;
    ccBossSkillDamage( this, targetPos, &newParam );
    ccSetBossBlurColor( bossBlur, 0x48808080 );
}


/*
================
ccBoss03::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 0048b0e0 PreDrawAnm__8ccBoss03Fv OPEN: 206 of 228 words, size: retail materializes m_growInterval-- == 0 as a boolean (li v0,1; movn v0,zero,v1) before the branch; the 4-word difference shifts the rest
void ccBoss03::PreDrawAnm()
{
    switch ( actNum )
    {
    case 26:
        if ( m_growInterval-- == 0 )
        {
            anmStatus = anm->AnimateForward();
            m_growInterval = 3;
        }
        anm->SetMatrix_PosRotZYX( pos, dirc );
        anm->localtp = 1.0f;
        break;
    case 25:
        if ( actProccess != 1 )
        {
            anmStatus = anm->AnimateForward();
            anm->SetMatrix_PosRotZYX( pos, dirc );
        }
        if ( actProccess == 2 && anm->frameNow >= 100 )
        {
            int cnt;
            int i;
            ccBoss03LaserShock *shock;

            cnt = ( anm->frameNow - 100 ) / 15 * 2;
            if ( cnt > 11 )
            {
                cnt = 11;
            }
            shock = m_laserShock;
            for ( i = 0; i <= cnt; i++ )
            {
                shock->SetDirc( dirc );
                shock->Draw();
                shock++;
            }
        }
        break;
    default:
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, dirc );
        break;
    }
    if ( CheckEpitaph() == 0 && actNum != 26 )
    {
        ccBoss03Leaf *leaf;

        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        if ( leaf->m_objLeaf )
        {
            int i;

            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->m_bDrop )
                {
                    leaf->m_objLeaf->SetTransparency( 0.0f );
                }
                leaf++;
            }
        }
        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        if ( leaf->m_objLight )
        {
            int i;

            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->m_bDrop )
                {
                    leaf->m_objLight->SetTransparency( 0.0f );
                }
                leaf++;
            }
        }
    }
}
#endif


/*
================
ccBoss03::OnExitLeaf
================
*/
void ccBoss03::OnExitLeaf()
{
    int act;
    int i;
    ccBoss03Leaf *leaf;

    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    act = CheckActNum();
    if ( act == 27 || act == 28 )
    {
        return;
    }
    for ( i = 0; i < 12; i++ )
    {
        if ( !leaf->m_bDrop || !leaf->CheckExit() )
        {
            return;
        }
        leaf++;
    }
    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        leaf->m_bDrop = 0;
        leaf++;
    }
    ChangeAction( 26, 3, 4 );
    m_bNoLeaf = 0;
}


/*
================
ccBoss03::OnThinkNeutral
================
*/
void ccBoss03::OnThinkNeutral()
{
    ccBoss03Leaf *leaf;
    int i;

    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], targetDirc, 256 );
    if ( actCount++ == 0 )
    {
        m_atkWait = abs( ccRand() & 0x3d );
    }
    moveSpd = 0;
    targetChar = SelectTarget( 0, 999999.0f );
    if ( targetChar == 0 )
    {
        if ( m_bPrepareExplodeAll )
        {
            leaf = (ccBoss03Leaf *)slaveCtrl[0];
            for ( i = 0; i < 12; i++ )
            {
                leaf[i].Order( 27 );
            }
        }
        return;
    }
    CalcTargetInfo();
    if ( m_dmgCount == 0 )
    {
        ChangeAction( 31, 3, 4 );
        m_dmgCount = ( ccRand() & 0x1f ) + 50;
    }
    else if ( m_bPrepareExplodeAll )
    {
        ChangeAction( 27, 3, 4 );
        m_bPrepareExplodeAll = 0;
    }
    else if ( m_bDropping )
    {
        ChangeAction( 20, 3, 4 );
    }
    else if ( m_breserveLaser )
    {
        if ( _CountDroppedLeaves( (ccBoss03Leaf *)slaveCtrl[0] ) == 0 )
        {
            if ( m_bHighDrive && m_laserCount > 0 )
            {
                ChangeAction( 5, 3, 4 );
                m_laserCount = 0;
                m_breserveLaser = 0;
                m_bReserveLeafDrop = 1;
            }
            else
            {
                ChangeAction( 25, 3, 4 );
                m_breserveLaser = 0;
                m_bReserveLeafDrop = 1;
                m_laserCount++;
            }
        }
        else
        {
            ChangeAction( 30, 3, 4 );
        }
    }
    else if ( m_bReserveLeafDrop )
    {
        if ( _CountDroppedLeaves( (ccBoss03Leaf *)slaveCtrl[0] ) == 12 )
        {
            if ( GetPP() > GetMaxPP() >> 2 )
            {
                m_breserveLaser = 1;
            }
            else
            {
                m_bReserveLeafDrop = 1;
            }
            ChangeAction( 26, 3, 4 );
        }
        else
        {
            m_bReserveLeafDrop = 0;
            ChangeAction( 20, 3, 4 );
        }
    }
    else
    {
        m_bReserveLeafDrop = 1;
        ChangeAction( 20, 3, 4 );
    }
}


/*
================
ccBoss03::OnThinkEpitaph
================
*/
void ccBoss03::OnThinkEpitaph()
{
    int count;

    count = actCount++;
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], targetDirc, 256 );
    if ( m_stopTime > 0 )
    {
        if ( m_stopCounter++ <= m_stopTime )
        {
            return;
        }
        m_stopTime = 0;
    }
    else if ( m_stopTime == -1 )
    {
        return;
    }
    else if ( m_stopTime == -2 )
    {
        if ( skillID != 0 )
        {
            return;
        }
        m_stopTime = 0;
    }
    targetChar = SelectTarget( 0, 999999.0f );
    if ( ccCheckTarget( targetChar ) )
    {
        CalcTargetInfo();
        ChangeNextPattern();
    }
}

/*
================
ccBoss03::OnThinkDataDrain
================
*/
void ccBoss03::OnThinkDataDrain()
{
    ccBoss03Leaf *leaf;
    int i;

    cheatHP = 0;
    m_bEpitaph = 1;
    ChangeAction( 12, 3, 4 );
    moveSpd = 0;
    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        leaf->Order( 27 );
        leaf++;
    }
}

/*
================
ccBoss03::OnThinkChase
================
*/
#ifdef NON_MATCHING // 0048bd50 OnThinkChase__8ccBoss03Fv OPEN: 8 of 158 words, register/schedule: retail loads SetFade's first argument (m_fade at 136) before the two constants, this build after them
void ccBoss03::OnThinkChase()
{
    int cnt;

    cnt = actCount++;
    switch ( actProccess )
    {
    case 0:
        SpdUp( 150.0f, 150.0f );
        EraseCmndTarget();
        m_animateChase.SetFade( transparency, 0.5f, 15.0f );
        ccSeOn3D( 229, pos );
        actProccess++;
        break;
    case 1:
        if ( ( cnt & 3 ) == 3 )
        {
            EntryAfterImage( &m_eai );
            if ( cnt == 6 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        if ( ccCheckTarget( targetChar ) )
        {
            moveDirc = targetDirc;
            if ( targetDist < 150.0f )
            {
                ChangeNextPattern();
                goto chaseEnd;
            }
        }
        else
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) )
            {
                ExecPattern( 2, -1, 0, 0 );
                goto chaseEnd;
            }
            CalcTargetInfo();
        }
        if ( cnt >= 120 )
        {
            actProccess++;
        }
        dirc[2] = moveDirc;
        m_animateChase.AnimateFade();
        setTransparency = m_animateChase.m_transparency;
        break;
    case 2:
    chaseEnd:
        setTransparency = 1.0f;
        EntryCmndTarget();
        break;
    }
}
#endif

/*
================
ccBoss03::OnThinkEpitaphWave
================
*/
void ccBoss03::OnThinkEpitaphWave()
{
    int aws;

    switch ( actProccess )
    {
    case 0:
        m_anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunk( "ANM_xx11wave" ), 0 );
        actProccess++;
        ccSeOn3D( 223, pos );
        break;
    case 1:
        if ( actCount++ == 60 )
        {
            ccBossSkillDamage( this, pos, 12 );
        }
        if ( anm->frameNow == 30 )
        {
            ccSeOn3D( 224, pos );
        }
        if ( actCount >= 35 )
        {
            if ( actCount == 36 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
                scFadeDef->EntryFlash( 15, 0x80e0ffff, 0, 0, 512.0f, 384.0f );
            }
            aws = m_anmw->AnimateForward();
            m_anmw->frameSpd = 512;
            m_anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( m_anmw, 0 );
            if ( aws && anmStatus )
            {
                ChangeAction( 12, 3, 4 );
            }
        }
        break;
    }
    SpdDown( 0, 5.0f );
}

/*
================
ccBoss03::OnThinkDataDrainAtk
================
*/
void ccBoss03::OnThinkDataDrainAtk()
{
    int pn;

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ChangeAction( 0, 3, 4 );
        }
        else
        {
            CalcTargetInfo();
            LockPlayer( 0 );
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 46, 1 << pn );
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            if ( ccCheckTarget( targetChar ) )
            {
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
            }
            UnlockPlayer();
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
}

/*
================
ccBoss03::OnThinkNeedle
================
*/
void ccBoss03::OnThinkNeedle()
{
    float npos[4];
    float nposP[4];
    float mr[4][4];
    float ep[4];
    float epr[4];
    float pr[4];
    float tpos[4];
    float v = 0.0f; // the debug info records v and vr; nothing reads them
    float vr = 0.0f;

    sceVu0UnitMatrix( mr );
    npos[0] = 0;
    npos[1] = -465.0f;
    npos[2] = 200.0f;
    npos[3] = 1.0f;
    sceVu0TransMatrix( mr, mr, npos );
    sceVu0RotMatrixZ( mr, mr, dirc[2] );
    sceVu0TransMatrix( mr, mr, posP );
    ccVu0ClearVector( nposP );
    sceVu0ApplyMatrix( nposP, mr, nposP );
    ccTransPosP2W( npos, nposP );
    switch ( actProccess )
    {
    case 0:
        if ( ccCheckTarget( targetChar ) == 0 )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !targetChar )
            {
                ChangeAction( 0, 3, 0 );
                return;
            }
        }
        actProccess++;
        break;
    case 1:
        if ( actCount++ > 20 )
        {
            sceVu0CopyVector( tpos, targetPos );
            sceVu0CopyVector( ep, tpos );
            ccVu0ClearVector( pr );
            ccVu0ClearVector( epr );
            epr[0] = 500.0f;
            ccBossEffNeedleCreate( npos, 0, 50.0f, 0.3f, 128, 3, 15, 15 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        if ( actCount++ == 2 )
        {
            ccBossSkillDamage( this, npos, 11 );
        }
        if ( actCount >= 35 )
        {
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
}

/*
================
ccBoss03::OnThinkDie
================
*/
void ccBoss03::OnThinkDie()
{
    int fadeEnd;

    switch ( actProccess )
    {
    case 0:
        ccDeleteCmnd( this );
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        m_effDead = BeginDeadEffect( 2500.0f, 2500.0f );
        m_animateDead.SetFade( 1.0f, 0, 30.0f );
        actProccess++;
        break;
    case 1:
        if ( m_effDead && !m_effDead->m_bEnabled )
        {
            m_effDead = 0;
            actProccess++;
        }
        break;
    case 2:
        setTransparency = transparency = m_animateDead.m_transparency;
        fadeEnd = m_animateDead.AnimateFade();
        if ( fadeEnd )
        {
            OnExit();
        }
        break;
    }
}

/*
================
ccBoss03::OnThinkReturn
================
*/
void ccBoss03::OnThinkReturn()
{
    SpdUp( 10.0f, 10.0f );
    if ( stop || condition.hold )
    {
        moveSpd = 0;
    }
    else
    {
        if ( !IsValidArea( posP ) )
        {
            moveDirc = centerDirc;
        }
        else if ( centerDist <= 100.0f )
        {
            m_stopTime = 0;
            m_stopCounter = 0;
            ChangeAction( 22, 3, 4 );
        }
        ccSetDirc( &dirc[2], moveDirc, 256 );
    }
}

/*
================
ccBoss03::OnThinkStop
================
*/
#ifdef NON_MATCHING // 0048c8f0 OnThinkStop__8ccBoss03Fv OPEN: 64 of 72 words, size: retail tests the countdown at -27864 with a halfword load before the word decrement, this build tests the word
void ccBoss03::OnThinkStop()
{
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( m_stopTime )
    {
        m_stopTime--;
    }
    if ( !m_stopTime && anm->frameNow == 0 )
    {
        if ( CheckEpitaph() )
        {
            ChangeAction( 12, 3, 4 );
        }
        else
        {
            ChangeAction( 0, 3, 4 );
        }
        m_stopTime = 0;
        m_stopCounter = 0;
    }
}
#endif

/*
================
ccBoss03::OnThinkWander
================
*/
void ccBoss03::OnThinkWander()
{
    SpdUp( 10.0f, 10.0f );
    if ( stop || condition.hold )
    {
        moveSpd = 0;
        return;
    }
    if ( !IsValidArea( posP ) )
    {
        if ( !CheckEpitaph() )
        {
            ChangeAction( 29, 3, 4 );
            return;
        }
    }
    else
    {
        if ( actCount++ == 0 )
        {
            moveDirc = centerDirc + ccRandF();
            if ( moveDirc < -PI )
            {
                moveDirc += PI * 2;
            }
            if ( moveDirc > PI )
            {
                moveDirc -= PI * 2;
            }
            actProccess = ( ccRand() & 31 ) + 90;
        }
        if ( actCount >= actProccess )
        {
            moveSpd = 0;
            if ( !CheckEpitaph() )
            {
                m_stopTime = 0;
                m_stopCounter = 0;
                ChangeAction( 22, 3, 4 );
                return;
            }
        }
        else
        {
            ccSetDirc( &dirc[2], moveDirc, 256 );
            return;
        }
    }
    ChangeNextPattern();
}

/*
================
ccBoss03::OnThinkDash
================
*/
void ccBoss03::OnThinkDash()
{
    float tpP[4];

    SpdUp( 50.0f, 50.0f );
    switch ( actProccess )
    {
    case 0:
        EraseCmndTarget();
        actProccess++;
        ccSeOn3D( 229, pos );
    case 1:
        if ( ( actCount & 3 ) == 3 )
        {
            EntryAfterImage( &m_eai );
            if ( actCount == 6 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        if ( actCount > 120 )
        {
            actProccess++;
        }
        else
        {
            sceVu0CopyVector( tpP, dashPos );
            ccTransPosW2P( tpP, tpP );
            moveDirc = ccGetDirc( posP, tpP );
            if ( ccGetDist( posP, tpP ) < 100.0f )
            {
                actProccess++;
            }
            dirc[2] = moveDirc;
            actCount++;
        }
        break;
    case 2:
        EntryCmndTarget();
        ChangeNextPattern();
        setTransparency = 1.0f;
        break;
    }
}

/*
================
ccBoss03::OnThinkEscape
================
*/
void ccBoss03::OnThinkEscape()
{
    float d;
    int cnt;

    cnt = actCount++;
    if ( cnt > 120 )
    {
        EntryCmndTarget();
        ChangeNextPattern();
        return;
    }
    moveSpd = 30.0f;
    if ( stop || condition.hold )
    {
        moveSpd = 0;
        return;
    }
    if ( cnt == 0 )
    {
        actDirc[0] = moveDirc = centerDirc + ccRandF( PI );
        actDirc[2] = moveDirc;
        if ( moveDirc > PI )
        {
            moveDirc -= PI * 2;
        }
        else if ( moveDirc < -PI )
        {
            moveDirc += PI * 2;
        }
        sceVu0CopyVector( actPos, pos );
    }
    if ( ( cnt & 31 ) == 31 )
    {
        actProccess ^= 1;
        if ( actProccess )
        {
            d = PI / 6 + actDirc[2];
        }
        else
        {
            d = actDirc[2] - PI / 6;
        }
        if ( d > PI )
        {
            d -= PI * 2;
        }
        else if ( d < -PI )
        {
            d += PI * 2;
        }
        actDirc[0] = d;
    }
    ccSetDirc( &moveDirc, dirc[0], 512 );
    if ( !IsValidArea( posP ) )
    {
        ChangeNextPattern();
    }
    else
    {
        dirc[2] = moveDirc;
    }
}

/*
================
ccBoss03::OnThinkWave
================
*/
void ccBoss03::OnThinkWave()
{
    int aws;

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ == 0 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( actCount == 30 )
        {
            ccSeOn3D( 224, pos );
        }
        if ( actCount == 35 )
        {
            m_anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
            actCount = 0;
            actProccess++;
            scFadeDef->EntryFlash( 15, 0x80e0ffff, 0, 0, 512.0f, 384.0f );
            ccBossEffWaveShockCreate( pos, dirc, 1.0f );
        }
        break;
    case 1:
        if ( actCount++ == 25 )
        {
            ccBossSkillDamage( this, pos, 12 );
        }
        m_anmw->frameSpd = 512;
        aws = m_anmw->AnimateForward();
        m_anmw->SetMatrix_PosRotZYX( pos, dirc );
        worldman->SetActiveLayer( 3 );
        m_anmw->Draw();
        worldman->SetActiveLayer( 5 );
        if ( anmStatus && aws )
        {
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
    SpdDown( 0, 5.0f );
}

/*
================
ccBoss03::OnThinkLeafDrop
================
*/
void ccBoss03::OnThinkLeafDrop()
{
    int ln;
    int num;
    int proccess = 0; // the debug info records it; nothing reads it

    SpdUp( 10.0f, 10.0f );
    m_bDropping = 1;
    ccSetDirc( &dirc[2], moveDirc, 256 );
    if ( stop || condition.hold )
    {
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        if ( actProccess++ > 60 )
        {
            ChangeAction( 4, 3, 4 );
            return;
        }
    }
    if ( centerDist > 1490.0f )
    {
        moveDirc = PI / 2 + centerDirc - PI / 18;
        ccSetDirc( &dirc[2], moveDirc, 256 );
        return;
    }
    if ( centerDist < 1480.0f )
    {
        moveDirc = PI / 2 + centerDirc + PI / 2 * ( 1.0f - centerDist / 1500.0f );
    }
    else
    {
        moveDirc = PI / 2 + centerDirc;
    }
    if ( m_actCnt++ >= 60 )
    {
        m_actCnt = 0;
        ln = _EntryLeaf( 24 );
        num = ln;
        if ( ln == -1 )
        {
            m_actCnt = 0;
            m_bNoLeaf = 1;
            if ( GetPP() > GetMaxPP() >> 2 )
            {
                m_breserveLaser = 1;
            }
            else
            {
                m_bReserveLeafDrop = 1;
            }
            ChangeAction( 0, 3, 4 );
        }
        else if ( abs( num % 6 ) == 0 )
        {
            ChangeAction( 4, 3, 4 );
        }
        else if ( num == 5 )
        {
            int skillID[3] = { 157, 158, 160 };

            targetChar = SelectTarget( 3, 999999.0f );
            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                ccItemSkillCompel( this, targetChar, skillID[abs( ccRand() % 3 )], 0 );
            }
            ChangeAction( 22, 3, 4 );
        }
    }
}


/*
================
ccBoss03::OnThinkLeafCountDown
================
*/
void ccBoss03::OnThinkLeafCountDown()
{
    if ( m_actCnt++ >= 0 )
    {
        _OrderDroppedLeaves( 25 );
        ChangeAction( 0, 3, 4 );
        m_actCnt = 0;
    }
}

/*
================
ccBoss03::OnThinkLeafGrow
================
*/
void ccBoss03::OnThinkLeafGrow()
{
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( actCount == 1 )
    {
        ccBoss03Leaf *leaf;
        int i;

        SetupLeafObjPtr();
        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        for ( i = 0; i < 12; i++ )
        {
            leaf->Order( 29 );
            leaf++;
        }
        m_leafGrowSE = ccSeOn3DLoop( 230, pos );
    }
    if ( actCount++ == 0 )
    {
        m_growInterval = 0;
    }
    if ( anmStatus )
    {
        ccBoss03Leaf *leaf;
        int i;

        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        for ( i = 0; i < 12; i++ )
        {
            leaf->Order( 30 );
            leaf++;
        }
        m_bDropping = 0;
        if ( m_leafGrowSE != -1 )
        {
            ccSeOffLoop( 230, m_leafGrowSE );
        }
        m_leafGrowSE = -1;
        ChangeAction( 0, 3, 4 );
    }
}


/*
================
ccBoss03::OnThinkDmg0
================
*/
void ccBoss03::OnThinkDmg0()
{
}

/*
================
ccBoss03::OnThinkDestroyLeaf
================
*/
void ccBoss03::OnThinkDestroyLeaf()
{
    int i = 0; // the debug info records it; nothing reads it
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( anm->frameNow == 0 && actCount++ == 0 )
    {
        _EntryLeaves( 28 );
    }
}

/*
================
ccBoss03::OnThinkLaser
================
*/
void ccBoss03::OnThinkLaser()
{
    float laserP[4];
    ccBoss03LaserShock *shock;
    int i;
    ccAnmChunk *ach;

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ == 0 )
        {
            LockPlayer( 1 );
            EraseCmndTarget();
            changeCamera( 3 );
            m_camID = 3;
            ccVu0ClearVector( moveVector );
            moveSpd = 0;
            sceVu0CopyVector( m_vecPrevLaser, pos );
            sceVu0CopyVector( m_vecPrevDirc, dirc );
        }
        if ( actCount == 5 )
        {
            ccSeOn( 223 );
        }
        if ( pos[2] >= 1500.0f )
        {
            if ( anm->frameNow == 0 )
            {
                actProccess++;
                actCount = 0;
            }
            moveVector[2] = 0;
        }
        else
        {
            moveVector[2] = 50.0f;
        }
        break;
    case 1:
        if ( actCount++ == 0 )
        {
            ach = (ccAnmChunk *)ccsc->GetChunkAdrsF( actAnmTbl[actNum], 0 );
            anm->SetAnm( ach, 0 );
            anm->Animate();
            SetupLeafObjPtr();
            SetupLaserShock();
            shock = m_laserShock;
            for ( i = 0; i < 12; i++ )
            {
                _GetObjPos( shock->obj, laserP );
                shock++;
                ccBossEffThunderCreate( laserP );
            }
            ccSeOn( 68 );
        }
        else if ( actCount == 40 )
        {
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        if ( anmStatus )
        {
            pos[2] = 0;
            actProccess++;
            actCount = 0;
            sceVu0CopyVector( pos, m_vecPrevLaser );
            sceVu0CopyVector( dirc, m_vecPrevDirc );
            pos[2] = 0;
            moveVector[2] = 0;
        }
        break;
    case 3:
        if ( pos[2] <= 0.0f )
        {
            ccBossSkillDamage( this, targetPos, 9 );
            moveVector[2] = 0;
            pos[2] = 0;
            m_camID = 1;
            changeCamera( 1 );
            UnlockPlayer();
            EntryCmndTarget();
            ChangeAction( 0, 3, 4 );
            actProccess++;
        }
        break;
    }
    if ( actProccess )
    {
        switch ( anm->frameNow )
        {
        case 120:
        case 135:
        case 150:
        case 165:
        case 175:
        case 190:
            ccSeOnNote( 61, 72 );
            break;
        case 127:
        case 142:
        case 157:
        case 172:
        case 187:
        case 202:
            ccSeOnNote( 56, 70 );
            break;
        case 222:
            ccSeOn( 40 );
            break;
        }
    }
}

/*
================
ccBoss03::OnThinkRise
================
*/
void ccBoss03::OnThinkRise()
{
    ccBoss03Leaf *leaf;
    int i;

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ == 0 )
        {
            m_explodeLeafNum = 0;
            ccSetBossBlurColor( bossBlur, 0x60808080 );
            changeCamera( 3 );
            m_camID = 3;
            ccVu0ClearVector( moveVector );
            moveSpd = 0;
            LockPlayer( 1 );
            EraseCmndTarget();
            ccSeOnNote( 61, 36 );
        }
        moveVector[2] = 250.0f;
        if ( pos[2] >= 5000.0f )
        {
            moveVector[2] = 0;
            actProccess++;
            actCount = 0;
        }
        else if ( pos[2] >= 2000.0f )
        {
            moveVector[2] = 10.0f + ( 5000.0f - pos[2] ) / 6.0f;
        }
        break;
    case 1:
        moveVector[2] = 0;
        if ( actCount++ >= 15 )
        {
            actCount = 0;
            actProccess++;
        }
        break;
    default:
        actCount++;
        if ( actProccess == 2 && actCount >= 5 )
        {
            scFadeDef->EntryFlash2( 60, 60, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
            actProccess++;
        }
        if ( actCount == 5 )
        {
            actCount = 0;
            leaf = (ccBoss03Leaf *)slaveCtrl[0];
            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->CheckExit() == 0 && leaf->m_bDrop && leaf->m_bExplode == 0 )
                {
                    leaf->Order( 26 );
                    m_explodeLeafNum++;
                    return;
                }
                leaf++;
            }
        }
        break;
    }
}

/*
================
ccBoss03::OnThinkFall
================
*/
#ifdef NON_MATCHING // 0048e3d0 OnThinkFall__8ccBoss03Fv MATCH-PENDING: R17, exact only through AsLeaf, a cast-only helper used at this one site while the same cast elsewhere stays plain (a steering device); without it 5 words open
void ccBoss03::OnThinkFall()
{
    int i;
    ccBoss03Leaf *leaf;

    switch ( actProccess )
    {
    case 0:
        moveVector[2] = -50.0f;
        if ( pos[2] <= 0.0f )
        {
            moveVector[2] = 0;
            actProccess++;
            pos[2] = m_fPrevRise;
        }
        break;
    case 1:
        moveVector[2] = 0;
        if ( actCount++ >= 30 )
        {
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        changeCamera( 1 );
        m_camID = 1;
        UnlockPlayer();
        EntryCmndTarget();
        pos[2] = 0;
        leaf = AsLeaf( slaveCtrl[0] );
        if ( _CountDroppedLeaves( leaf ) == 12 )
        {
            for ( i = 0; i < 12; i++ )
            {
                leaf[i].m_bDrop = 0;
            }
            ChangeAction( 26, 3, 4 );
        }
        else
        {
            ChangeAction( 0, 3, 4 );
        }
        actProccess++;
        break;
    }
}
#endif

/*
================
ccBoss03Leaf::ccBoss03Leaf
================
*/
ccBoss03Leaf::ccBoss03Leaf()
{
    ENTRYAFTERIMAGE_T *eai;

    SetBaseParam( ccGetBossParam( 11 ), &param );
    cheatHP = 0;
    actAnmTbl = Boss03SlaveAnmTbl;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 300.0f;
    bodyHit.height = 300.0f;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x31" );
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_ex31leaf", 0 ) );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    ChangeAction( 0, 3, 4 );
    m_effExp = 0;
    m_cmpShock = 0;
    m_effExp = new ccEffObj( (ccEffChunk *)ccscEff->GetChunkAdrsF( "EFF_ex31exp2", 0 ) );
    m_cmpShock = new ccClump( (ccClumpChunk *)ccscEff->GetChunkAdrsF( "CMP_ex31les2", 0 ) );
    m_bAnmEnd = 0;
    m_actCnt = 0;
    m_bPrepareExplode = 0;
    m_bBlink = 0;
    m_blinkInterval = 0;
    m_bExplode = 0;
    m_charge = 0;
    m_animateBlink.m_scale[2] = 0;
    m_animateBlink.m_scale[1] = 0;
    m_animateBlink.m_scale[0] = 0;
    m_animateBlink.m_transparency = 0;
    m_bDrop = 0;
    eai = &m_eai;
    eai->color = 0x5050ff;
    eai->transparency = 0.5f;
    eai->transSpd = -0.016666668f;
    eai->colorAlpha = 100.0f;
    eai->ss[0] = eai->ss[1] = eai->ss[2] = eai->ss[3] = 1.0f;
    eai->es[0] = 1.0f;
    eai->es[1] = 4.0f;
    eai->es[2] = 2.0f;
    eai->es[3] = 1.0f;
    eai->scaleTime = 30.0f;
    InitAfterImage( anm, 256 );
}

/*
================
ccBoss03Leaf::~ccBoss03Leaf
================
*/
ccBoss03Leaf::~ccBoss03Leaf()
{
    delete anm;
    delete m_effExp;
    delete m_cmpShock;
    delete clump;
}

/*
================
ccBoss03Leaf::Move
================
*/
void ccBoss03Leaf::Move()
{
    float spd;

    ccTransPosW2P( posP, pos );
    spd = moveSpd;
    if ( spd != 0.0f )
    {
        posP[0] += spd * sinf( moveDirc );
        posP[1] -= spd * cosf( moveDirc );
    }
    sceVu0AddVector( posP, posP, moveVector );
    ccTransPosP2W( pos, posP );
    bodyHit.SetHitSW( bodyHitSW );
    if ( bodyHitSW )
    {
        sceVu0CopyVector( bodyHit.pos, pos );
        if ( bodyHit.CollisionDetection() )
        {
            bodyHit.offset[2] = 0;
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
        }
    }
}

/*
================
ccBoss03Leaf::Main
================
*/
void ccBoss03Leaf::Main()
{
    if ( !exit )
    {
        CalcReal( 0 );
        CalcTargetInfo();
        if ( stop )
        {
            stopCount++;
            if ( stopCount > 60 )
            {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0;
        }
        else
        {
            stopCount = 0;
        }
        Think();
        Action();
        Move();
        if ( drawSW )
        {
            PreDrawAnm();
            Draw();
            DrawAfterImages();
        }
        Slave();
    }
}

/*
================
ccBoss03Leaf::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 0048efd0 PreDrawAnm__12ccBoss03LeafFv OPEN: 3 of 140 words, register/schedule: case 19 loads anm before the 1.0f constant, ours after
void ccBoss03Leaf::PreDrawAnm()
{
    switch ( actNum )
    {
    case 19:
        anm->localtp = 1.0f;
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, m_vecRot );
        break;
    case 21:
        m_exp.SetMatrix_PosRotZYX( pos, dirc );
        anmStatus = m_exp.Draw();
        break;
    case 14:
        anmStatus = anm->AnimateForward();
        anm->localtp = 0;
        break;
    case 23:
        m_transparency -= m_transSpd;
        if ( m_transparency < 0.0f )
        {
            m_transparency = 0.0f;
        }
        setTransparency = transparency = m_transparency;
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, m_vecRot );
        break;
    default:
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, dirc );
        break;
    }
}
#endif

/*
================
ccBoss03Leaf::Affect
================
*/
void ccBoss03Leaf::Affect()
{
    short hp;
    short mhp;
    short p0;

    if ( !lockPlayer )
    {
        mhp = maxHP;
        hp = HP;
        p0 = affectParam[0];
        switch ( affectType )
        {
        case 1:
        case 3:
            ccEntryFlyFontNum( 2, p0, pos, 1.4f, 1.5f, -20 );
            if ( p0 >= 0 )
            {
                if ( cheatHP )
                {
                    hp -= p0 / 10;
                    if ( hp < mhp / 2 )
                    {
                        hp = mhp / 2;
                    }
                }
                else
                {
                    hp -= p0;
                }
                if ( hp < 1 )
                {
                    hp = 0;
                    ClearCondition();
                    ChangeAction( 14, 2, 4 );
                }
                else if ( affectType == 1 )
                {
                    ChangeAction( ccGetDmgActNum(), 0, 4 );
                }
                HP = hp;
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}

/*
================
ccBoss03Leaf::Think
================
*/
void ccBoss03Leaf::Think()
{
    switch ( actNum )
    {
    case 0:
        if ( orderNum )
        {
            sceVu0CopyVector( pos, master->pos );
            sceVu0CopyVector( dirc, master->dirc );
            OnDraw();
            m_actCnt = 0;
            ChangeAction( 19, 3, 4 );
        }
        break;
    case 7:
        if ( actCount++ > 120 )
        {
            OnExit();
            OffDraw();
            ChangeAction( 0, 3, 4 );
        }
        break;
    case 14:
        OnThinkDie();
        break;
    case 19:
        OnThinkDrop();
        break;
    case 21:
        OnThinkFire();
        break;
    case 22:
        OnThinkCountDown();
        break;
    case 23:
        OnThinkDestroy();
        break;
    }
}

/*
================
ccBoss03Leaf::DeadEffect
================
*/
void ccBoss03Leaf::DeadEffect()
{
    float param[4];
    float p[4];
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccParticleGenerator *gp;

    ccSeOn3DNote( 104, pos, 36 );
    gen = g_leafDeadGen;
    ff = g_leafDeadFF;
    gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    gp->pTexMod = 108;
    startParticleGenerator( gp );
    ccVu0ClearVector( param );
    param[0] = 0.5f;
    param[1] = 1.0f;
    param[3] = 40.0f;
    sceVu0CopyVector( p, pos );
    p[2] += 50.0f;
    ccBossEffAutoSamonRingCreate( p, dirc, param, 195 );
}

/*
================
ccBoss03Leaf::OnThinkDie
================
*/
void ccBoss03Leaf::OnThinkDie()
{
    switch ( actProccess )
    {
    case 0:
        m_exitAlpha = 1.0f;
        actProccess++;
        ccDeleteCmnd( this );
        if ( m_leafMarker.m_bInitAtOnce )
        {
            m_leafMarker.m_forbid = 1;
            ccPauseParticle( m_leafMarker.m_gpSmoke );
            ccPauseParticle( m_leafMarker.m_gpSmoke2 );
        }
        ClearCondition();
        DeadEffect();
        break;
    case 1:
        m_exitAlpha -= 0.033333335f;
        if ( m_exitAlpha < 0.0f )
        {
            m_exitAlpha = 0.0f;
            OnExit();
        }
        setTransparency = transparency = m_exitAlpha;
        break;
    default:
        actProccess = 1;
        break;
    }
}

/*
================
ccBoss03Leaf::Init
================
*/
void ccBoss03Leaf::Init()
{
    float vec[4];

    ccVu0ClearVector( vec );
    _GetObjPos( m_objLeaf, pos );
    pos[2] = 0;
    sceVu0CopyVector( dirc, master->dirc );
    sceVu0CopyVector( m_vecRot, dirc );
    sceVu0UnitMatrix( m_matDrop );
    vec[2] = dirc[2];
    sceVu0RotMatrix( m_matDrop, m_matDrop, vec );
    if ( slaveID & 1 )
    {
        anm->SetAnm( ccsc, "ANM_ex31atc1", 0 );
    }
    else
    {
        anm->SetAnm( ccsc, "ANM_ex31atc0", 0 );
    }
    sceVu0CopyMatrix( m_matLeaf, m_objLeaf->lwMatrix );
    m_bAnmEnd = 0;
    HP = maxHP;
    m_bDrop = 1;
    m_bExplode = 0;
}

/*
================
ccBoss03Leaf::OnThinkDrop
================
*/
void ccBoss03Leaf::OnThinkDrop()
{
    float p[4];

    if ( anmStatus )
    {
        SetBlinkTime( 30 );
        m_expCntr = 450;
        m_expAlpha = 0;
        m_expBaseAlpha = 0;
        m_expAlphaSpd = 100.0f / m_expCntr;
        m_actCnt = 0;
        m_bPrepareExplode = 0;
        m_expScale = 1.0f;
        m_expScaleSpd = 1.0f / m_expCntr;
        SetBlinkTime( 30 );
        ChangeAction( 22, 3, 4 );
        _ShiftLeafPos( this );
        sceVu0CopyVector( bodyHit.pos, pos );
        sceVu0CopyVector( p, pos );
        if ( CheckSlaveID() & 1 )
        {
            anm->SetAnm( ccsc, "ANM_ex31lea1", 0 );
        }
        else
        {
            anm->SetAnm( ccsc, "ANM_ex31lea0", 0 );
        }
        ccEnemyEffDust( p, 30, 4.0f );
        ccSeOn3DNote( 56, pos, 72 );
        if ( m_leafMarker.m_bInitAtOnce )
        {
            m_leafMarker.m_forbid = 0;
            ccResumeParticle( m_leafMarker.m_gpSmoke );
            ccResumeParticle( m_leafMarker.m_gpSmoke2 );
        }
        ccEntryCmnd( this );
    }
}

/*
================
ccBoss03Leaf::OnThinkFire
================
*/
void ccBoss03Leaf::OnThinkFire()
{
    if ( anmStatus )
    {
        OnExit();
        ( (ccBoss03 *)master )->OnFireEnd();
    }
}

/*
================
ccBoss03Leaf::OnThinkCountDown
================
*/
#ifdef NON_MATCHING // 0048fd50 OnThinkCountDown__12ccBoss03LeafFv OPEN: 325 of 407 words, size: retail keeps the dead chain of n (10 - x * 10 / 450 / 2 as char, then a bare slti against 11) that no spelling keeps; the font colour load takes a0/a1 where retail has a2/a3
void ccBoss03Leaf::OnThinkCountDown()
{
    float p[4];
    float offset[4];
    int fp[4];
    float mp[4];
    float s[4];
    char n;
    ccBoss03 *parent;

    parent = (ccBoss03 *)master;
    if ( !m_bPrepareExplode && actCount++ >= 0 )
    {
        if ( CheckBlink() )
        {
            SetBlinkTime( m_expCntr * 30 / 450u );
            if ( m_bBlink )
            {
                n = m_expCntr * 10 / 450 / 2;
                n = 10 - n;
            }
            EntryAfterImageAnm( anm, pos, dirc, &m_eai );
        }
        if ( m_blinkBaseTime )
        {
            m_expAlphaSpd = ( 100.0f - m_expBaseAlpha ) / m_blinkBaseTime;
            m_expScaleSpd = 0.5f / m_blinkBaseTime;
        }
        if ( m_bBlink )
        {
            m_expAlpha -= m_expAlphaSpd;
            m_expScale -= m_expScaleSpd;
        }
        else
        {
            m_expAlpha += m_expAlphaSpd;
            m_expScale += m_expScaleSpd;
        }
        if ( m_expScale < 1.0f )
        {
            m_expScale = 1.0f;
        }
        m_expBaseAlpha += 0.11111111f;
        if ( m_expBaseAlpha > 50.0f )
        {
            m_expBaseAlpha = 50.0f;
        }
        if ( m_expAlpha > 100.0f )
        {
            m_expAlpha = 100.0f;
        }
        else if ( m_expAlpha < m_expBaseAlpha )
        {
            m_expAlpha = m_expBaseAlpha;
        }
        if ( m_expCntr-- == 0 )
        {
            m_expCntr = 0;
            PrepareExplode();
            if ( parent->CheckActNum() != 27 )
            {
                parent->m_fPrevRise = parent->pos[2];
                if ( parent->CheckActNum() == 4 )
                {
                    parent->m_bPrepareExplodeAll = 1;
                }
                else if ( parent->stop || parent->condition.hold )
                {
                    parent->m_bPrepareExplodeAll = 1;
                }
                else
                {
                    parent->m_bExplosion = 1;
                    parent->moveSpd = 0;
                    parent->ChangeAction( 27, 3, 4 );
                    parent->m_bPrepareExplodeAll = 0;
                }
            }
            ccDeleteCmnd( this );
        }
    }
    ccVu0ClearVector( offset );
    sceVu0CopyVector( p, pos );
    offset[2] += 100.0f;
    if ( ccCalcTagPos( p, fp, offset ) )
    {
        font->SetType( 1 );
        SetFontColor( font, 7 );
        SetFontPos( font, fp[0], fp[1] );
        font->ctrl |= 0x10;
        font->MakeSignedNum( 2, ( m_expCntr + 29 ) / 30.0f );
    }
    ccVu0ClearVector( offset );
    ccVu0ClearVector( s );
    ccVu0ClearVector( mp );
    sceVu0CopyVector( mp, pos );
    s[2] = 3.0f;
    s[1] = 3.0f;
    s[0] = 3.0f;
    m_leafMarker.m_transparency = m_expAlpha / 100.0f;
    sceVu0CopyVector( m_leafMarker.m_pos, mp );
    sceVu0CopyVector( m_leafMarker.m_scale, s );
    m_leafMarker.Draw();
}
#endif

/*
================
ccBoss03Leaf::OnThinkDestroy
================
*/
void ccBoss03Leaf::OnThinkDestroy()
{
    if ( anmStatus )
    {
        OnExit();
    }
}

/*
================
ccBoss03Leaf::OnExit
================
*/
#ifdef NON_MATCHING // 004903f0 OnExit__12ccBoss03LeafFv MATCH-PENDING: R17, local m is not in retail (an inline helper's parameter holds master)
void ccBoss03Leaf::OnExit()
{
    exit = 1;
    ccBoss *m = master;
    if ( !m->CheckEpitaph() )
    {
        ( (ccBoss03 *)m )->OnExitLeaf();
    }
    ccDeleteCmnd( this );
    m_bPrepareExplode = 0;
}
#endif

/*
================
ccBoss03Leaf::PrepareExplode
================
*/
void ccBoss03Leaf::PrepareExplode()
{
    sceVu0UnitMatrix( m_matScale );
    sceVu0CopyMatrix( m_matExp, m_matScale );
    m_matScale[0][0] = m_matScale[1][1] = m_matScale[2][2] = 1.5f;
    m_bPrepareExplode = 1;
    ccDeleteCmnd( this );
    m_fShockScale = 1.0f;
    m_effExp->Init( (ccEffChunk *)ccscEff->GetChunkAdrsF( "EFF_ex31exp2", 0 ) );
    m_exp.Init();
    if ( m_leafMarker.m_bInitAtOnce )
    {
        m_leafMarker.m_forbid = 1;
        ccPauseParticle( m_leafMarker.m_gpSmoke );
        ccPauseParticle( m_leafMarker.m_gpSmoke2 );
    }
    ClearCondition();
}

/*
================
ccBoss03Leaf::Order
================
*/
#ifdef NON_MATCHING // 004905d0 Order__12ccBoss03LeafFi OPEN: 23 of 406 words, register/schedule: case 28 keeps 1.0f in $f1 across the anmChunk loads, ours loads it after (the 1.0f of m_transparency is shared in retail)
void ccBoss03Leaf::Order( int n )
{
    float lpos[4];
    ccParticleForceFieldParam *ff;

    orderNum = n;
    switch ( n )
    {
    case 24:
        m_actCnt = 0;
        ChangeAction( 19, 3, 4 );
        Init();
        ccSeOn3DNote( 169, pos, 50 );
        m_leafMarker.InitAtOnce();
        sceVu0CopyVector( m_leafMarker.m_pos, pos );
        setTransparency = transparency = 1.0f;
        break;
    case 25:
        SetBlinkTime( 30 );
        m_expCntr = 450;
        m_expAlpha = 0;
        m_expBaseAlpha = 0;
        m_expAlphaSpd = 100.0f / m_expCntr;
        m_actCnt = 0;
        m_bPrepareExplode = 0;
        m_expScale = 1.0f;
        m_expScaleSpd = 1.0f / m_expCntr;
        SetBlinkTime( 30 );
        ChangeAction( 22, 3, 4 );
        break;
    case 26:
        m_actCnt = 0;
        m_bExplode = 1;
        PrepareExplode();
        ChangeAction( 21, 3, 4 );
        ccSeOnNote( 35, 53 );
        ccSeOn( 56 );
        break;
    case 27:
        if ( m_charge && ccCheckParticleGenerator( m_charge ) )
        {
            m_charge->ParticleKill();
            m_charge = 0;
        }
        if ( m_leafMarker.m_bInitAtOnce )
        {
            m_leafMarker.m_forbid = 1;
            ccPauseParticle( m_leafMarker.m_gpSmoke );
            ccPauseParticle( m_leafMarker.m_gpSmoke2 );
        }
        OnExit();
        break;
    case 28:
        Init();
        m_transparency = 1.0f;
        m_transSpd = 1.0f / anm->anmChunk->frameMax;
        ChangeAction( 23, 3, 4 );
        break;
    case 29:
        ff = g_energyChargeForceField;
        if ( m_charge && ccCheckParticleGenerator( m_charge ) )
        {
            m_charge->ParticleKill();
        }
        _GetObjPos( m_objLeaf, lpos );
        m_charge = new ccParticleGenerator( &g_energyChargeGenerator[1], &ff[0], &ff[3], 0, 0 );
        sceVu0CopyVector( m_charge->pos, lpos );
        startParticleGenerator( m_charge );
        break;
    case 30:
        if ( m_charge && ccCheckParticleGenerator( m_charge ) )
        {
            m_charge->ParticleKill();
            m_charge = 0;
        }
        break;
    }
}
#endif

/*
================
ccBoss03Leaf::ChangeAction
================
*/
void ccBoss03Leaf::ChangeAction( short act, short forbid, int af )
{
    ccBoss::ChangeAction( act, forbid, af );
    if ( af != 0 && actNum == 21 )
    {
        anm->SetAnm( (ccAnmChunk *)ccscEff->GetChunkAdrsF( "ANM_ex31exp1", 0 ), 0 );
    }
    anmStatus = 0;
}

/*
================
ccBoss03Leaf::CheckBlink
================
*/
int ccBoss03Leaf::CheckBlink()
{
    if ( m_blinkInterval-- <= 0 )
    {
        m_blinkInterval = 0;
        m_bBlink ^= 1;
        return 1;
    }
    return 0;
}

/*
================
ccBoss03Leaf::SetBlinkTime
================
*/
void ccBoss03Leaf::SetBlinkTime( unsigned int t )
{
    m_blinkInterval = t;
    m_blinkBaseTime = t;
}

/*
================
ccBoss03LeafExplode::ccBoss03LeafExplode
================
*/
ccBoss03LeafExplode::ccBoss03LeafExplode()
{
    ccStream *ccs;

    ccs = ccStream::GetCCSAdrs( "xeffect" );
    m_eff = new ccEffObj( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_ex31exp2", 0 ) );
    m_exp = new ccObj( (ccObjChunk *)ccs->GetChunkAdrsF( "OBJ_ex31exp1", 0 ) );
}

/*
================
ccBoss03LeafExplode::~ccBoss03LeafExplode
================
*/
ccBoss03LeafExplode::~ccBoss03LeafExplode()
{
    delete m_eff;
    delete m_exp;
}

/*
================
ccBoss03LeafExplode::Init
================
*/
void ccBoss03LeafExplode::Init()
{
    m_stEff.alpha = m_stEff.baseAlpha = 0.8f;
    m_stEff.alphaSpd = -0.05f;
    m_stEff.scaleMax = 60.0f;
    m_stEff.scaleSpd = 5.0f;
    m_stEff.scale = 0.0f;
    m_stExp = m_stEff;
    m_stExp.alpha = 1.0f;
}

/*
================
ccBoss03LeafExplode::Draw
================
*/
int ccBoss03LeafExplode::Draw()
{
    float mat[4][4];
    float vec[4];

    m_stEff.scale += m_stEff.scaleSpd;
    if ( m_stEff.scale >= m_stEff.scaleMax )
    {
        m_stEff.alpha += m_stEff.alphaSpd;
    }
    if ( m_stEff.alpha > 1.0f )
    {
        m_stEff.alpha = 1.0f;
    }
    else if ( m_stEff.alpha < 0 )
    {
        m_stEff.alpha = 0;
    }
    sceVu0UnitMatrix( mat );
    sceVu0CopyVector( vec, pos );
    vec[2] += 100.0f;
    mat[0][0] = mat[1][1] = mat[2][2] = m_stEff.scale;
    m_eff->eff.transparency = m_stEff.alpha;
    m_eff->eff.scaleX = m_stEff.scale;
    m_eff->eff.scaleY = m_stEff.scale;
    m_eff->SetTransMatrix( vec );
    m_eff->SetLWMatrix();
    m_eff->eff.Draw( m_eff->lwMatrix[3], 0 );
    m_stExp.scale += m_stExp.scaleSpd;
    if ( m_stExp.scale >= m_stExp.scaleMax )
    {
        m_stExp.alpha += m_stExp.alphaSpd;
    }
    if ( m_stExp.alpha > 1.0f )
    {
        m_stExp.alpha = 1.0f;
    }
    else if ( m_stExp.alpha < 0 )
    {
        m_stExp.alpha = 0;
    }
    mat[0][0] = mat[1][1] = mat[2][2] = m_stExp.scale;
    m_exp->SetTransMatrix( pos );
    sceVu0MulMatrix( mat, m_exp->matrix, mat );
    _SetCoordMatrix( m_exp, mat );
    m_exp->SetTransparency( m_stExp.alpha );
    m_exp->Draw( 1.0f );
    if ( m_stExp.alpha )
    {
        return 0;
    }
    return 1;
}

/*
================
ccBoss03LeafExplode::SetMatrix_PosRotZYX
================
*/
void ccBoss03LeafExplode::SetMatrix_PosRotZYX( float *_pos, float *_rot )
{
    sceVu0CopyVector( pos, _pos );
    sceVu0CopyVector( dirc, _rot );
}

/*
================
ccBoss03LaserShock::ccBoss03LaserShock
================
*/
ccBoss03LaserShock::ccBoss03LaserShock()
{
    m_ccs = ccStream::GetCCSAdrs( "xeffect" );
    obj = 0;
    eff = 0;
    transparency = 1.0f;
    eff = new ccEffObj( (ccEffChunk *)m_ccs->GetChunkAdrsF( "EFF_ex31les2", 0 ) );
}

/*
================
ccBoss03LaserShock::~ccBoss03LaserShock
================
*/
ccBoss03LaserShock::~ccBoss03LaserShock()
{
    delete eff;
}

/*
================
ccBoss03LaserShock::Init
================
*/
#ifdef NON_MATCHING // 004913a0 Init__18ccBoss03LaserShockFP5ccObjP5ccObji MATCH-PENDING: R17, local ob is not in retail (an inline helper's parameter holds the object)
void ccBoss03LaserShock::Init( ccObj *o, ccObj *l, int idx )
{
    m_index = idx;
    obj = o;
    leaf = l;
    transparency = 1.0f;
    ccObj *ob = obj;
    if ( ob->parent == 0 )
    {
        sceVu0CopyMatrix( ob->lwMatrix, ob->matrix );
        ob->matCalcSW = 0;
    }
    else
    {
        ob->_SetLWMatrix();
    }
    sceVu0CopyVector( basePos, ob->lwMatrix[3] );
    m_bDraw = 0;
    m_actCount = 0;
}
#endif

/*
================
ccBoss03LaserShock::SetDirc
================
*/
void ccBoss03LaserShock::SetDirc( float *d )
{
    sceVu0CopyVector( dirc, d );
}

/*
================
ccBoss03LaserShock::Draw
================
*/
float ccBoss03LaserShock::Draw()
{
    float sp[4];
    float ep[4];
    float lp[4];
    float mat[4][4];
    int bdraw;
    float spd[4];
    float rot[4];
    float v;

    bdraw = 0;
    _GetObjPos( obj, sp );
    _GetObjPos( leaf, lp );
    sceVu0CopyVector( ep, sp );
    ep[2] -= 2000.0f;
    sceVu0SubVector( ep, ep, sp );
    sceVu0RotMatrix( mat, leaf->matrix, dirc );
    sceVu0ApplyMatrix( ep, mat, ep );
    sceVu0AddVector( ep, ep, sp );
    if ( ccHitCheckLM( sp, ep, 0x20000000 ) != -1.0f )
    {
        transparency -= 0.01f;
        if ( transparency < 0 )
        {
            bdraw = 1;
            transparency = 0;
        }
        eff->eff.transparency = transparency;
        eff->eff.scaleX = eff->eff.scaleY = 6.0f;
        eff->SetTransMatrix( ep );
        eff->SetLWMatrix();
        eff->eff.Draw( eff->lwMatrix[3], 0 );
        if ( m_actCount++ == 5 && m_index % 3 == 0 )
        {
            v = 45.0f;
            ccVu0ClearVector( rot );
            ccVu0ClearVector( spd );
            spd[2] = 10.0f;
            ccParticleExplode( ep, spd, 5.0f, 1 );
            spd[2] = 15.0f;
            ccParticleExplode( ep, spd, 5.0f, 1 );
            rot[0] = DEG2RAD( -16384 );
            rot[2] = ccRandF( 3.1415927f );
            effSmokeRock( ep, rot, v, 2, 2, -1 );
            m_actCount = 0;
        }
    }
    m_bDraw = bdraw;
    return bdraw;
}

/*
================
ccLeafMark::ccLeafMark
================
*/
ccLeafMark::ccLeafMark()
{
    m_gpSmoke = 0;
    m_gpSmoke2 = 0;
    m_bInitAtOnce = 0;
}

/*
================
ccLeafMark::~ccLeafMark
================
*/
ccLeafMark::~ccLeafMark()
{
    if ( m_gpSmoke && ccCheckParticleGenerator( m_gpSmoke ) )
    {
        ccResumeParticle( m_gpSmoke );
        m_gpSmoke->ParticleKill();
    }
    if ( m_gpSmoke2 && ccCheckParticleGenerator( m_gpSmoke2 ) )
    {
        ccResumeParticle( m_gpSmoke2 );
        m_gpSmoke2->ParticleKill();
    }
}

/*
================
ccLeafMark::Draw
================
*/
void ccLeafMark::Draw()
{
}

/*
================
ccLeafMark::InitAtOnce
================
*/
void ccLeafMark::InitAtOnce()
{
    ccParticleGeneratorParam *gp;
    ccParticleForceFieldParam *ff;

    if ( !m_bInitAtOnce )
    {
        m_bInitAtOnce = 1;
        gp = g_leafMarkerGen;
        ff = g_leafMarkerFF;
        m_gpSmoke = new ccParticleGenerator( gp, ff++, ff, 0, 0 );
        m_gpSmoke->SyncPos( m_pos );
        ccSetParticleTexMod( m_gpSmoke, 102 );
        m_gpSmoke2 = new ccParticleGenerator( gp, ff++, ff, 0, 0 );
        m_gpSmoke2->gSyncFlag = 1;
        m_gpSmoke2->SyncPos( m_pos );
        ccSetParticleTexMod( m_gpSmoke2, 102 );
        startParticleGenerator( m_gpSmoke );
        startParticleGenerator( m_gpSmoke2 );
        ccPauseParticle( m_gpSmoke );
        ccPauseParticle( m_gpSmoke2 );
    }
}


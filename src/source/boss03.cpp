// boss03.cpp -- ccBoss03: the third phase boss (leaf and laser)

#include "source/boss03.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/party.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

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

// invented names: the blur's switch-on, color and scale
static inline void ccStartBossBlur( ccBossBlur *blur )
{
    blur->m_enabled = 1;
    blur->m_exit = 0;
}

static inline void ccSetBossBlurColor( ccBossBlur *blur, unsigned int abgr )
{
    blur->m_abgr = abgr;
}

static inline void ccSetBossBlurScale( ccBossBlur *blur, float scale )
{
    blur->m_scale = scale;
}

// invented names: take a character's position and direction
inline void ccBoss03::_CopyPos( ccChar *ch )
{
    sceVu0CopyVector( pos, ch->pos );
}

inline void ccBoss03::_CopyDirc( ccChar *ch )
{
    sceVu0CopyVector( dirc, ch->dirc );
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
#ifdef NON_MATCHING // 00489180 __dt__8ccBoss03Fv
ccBoss03::~ccBoss03()
{
    // TODO
}
#endif

/*
================
ccBoss03::CalcCamera
================
*/
#ifdef NON_MATCHING // 00489280 CalcCamera__8ccBoss03Fv
void ccBoss03::CalcCamera()
{
    float vt[4];                             // sp+288
    float dr;                                // $f20
    int r;                                   // v0
    float vecView[4];                        // sp+272
    ccChar *pc;                              // v0
    float mat[4][4];                         // sp+208
    float offset[4];                         // sp+192
    float cv[4];                             // sp+176
    float cp[4];                             // sp+160
    float vecView[4];                        // sp+144
    float rad;                               // $f20
    float vec[4];                            // sp+128
    float mat[4][4];                         // sp+64
    float vecPos[4];                         // sp+48
    // TODO
}
#endif

/*
================
ccBoss03::SetupLaserShock
================
*/
#ifdef NON_MATCHING // 00489920 SetupLaserShock__8ccBoss03Fv
void ccBoss03::SetupLaserShock()
{
    int li;                                  // v1
    int i;                                   // s0
    int len;                                 // v0
    int index;                               // v0
    char *c;                                 // v1
    ccChunkIndex *idx;                       // s5
    ccSubstSearchResult res;                 // sp+120
    ccBoss03LaserShock *shock;               // s4
    ccBoss03Leaf *leaf;                      // s3
    ccObj *obj;                              // s2
    // TODO
}
#endif

/*
================
ccBoss03::Main
================
*/
#ifdef NON_MATCHING // 00489ca0 Main__8ccBoss03Fv
void ccBoss03::Main()
{
    // TODO
}
#endif

/*
================
ccBoss03::Affect
================
*/
#ifdef NON_MATCHING // 00489d90 Affect__8ccBoss03Fv
void ccBoss03::Affect()
{
    short p0;                                // v0
    short hp;                                // s0
    short mhp;                               // v0
    // TODO
}
#endif

/*
================
ccBoss03::CheckEpitaph
================
*/
#ifdef NON_MATCHING // 0048a0c0 CheckEpitaph__8ccBoss03Fv
int ccBoss03::CheckEpitaph()
{
    // TODO
}
#endif

/*
================
ccBoss03::Action
================
*/
#ifdef NON_MATCHING // 0048a0e0 Action__8ccBoss03Fv
void ccBoss03::Action()
{
    // TODO
}
#endif

/*
================
ccBoss03::Think
================
*/
#ifdef NON_MATCHING // 0048a0f0 Think__8ccBoss03Fv
void ccBoss03::Think()
{
    // TODO
}
#endif

/*
================
ccBoss03::Slave
================
*/
#ifdef NON_MATCHING // 0048a2a0 Slave__8ccBoss03Fv
void ccBoss03::Slave()
{
    int sn;                                  // s2
    ccBoss03Leaf *slv;                       // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBoss03::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 0048a3b0 ExecPatternIndex__8ccBoss03FPii
int ccBoss03::ExecPatternIndex( int *tbl, int _index )
{
    int s[3];                                // sp+80
    int id;                                  // v0
    ccChar *target;                          // v0
    int action;                              // s1
    int index;                               // s0
    // TODO
}
#endif

/*
================
ccBoss03::ChangeAction
================
*/
#ifdef NON_MATCHING // 0048a750 ChangeAction__8ccBoss03Fssi
void ccBoss03::ChangeAction( short n, short forbid, int af )
{
    int chg;                                 // t1
    // TODO
}
#endif

/*
================
ccBoss03::SetupLeafObjPtr
================
*/
#ifdef NON_MATCHING // 0048a900 SetupLeafObjPtr__8ccBoss03Fv
void ccBoss03::SetupLeafObjPtr()
{
    int leafidx;                             // v0
    int i;                                   // s1
    ccBoss03Leaf *slv;                       // s0
    ccBoss03Leaf *leaf;                      // v0
    ccSubstSearchResult res3;                // sp+104
    ccSubstSearchResult res2;                // sp+96
    ccSubstSearchResult res;                 // sp+88
    // TODO
}
#endif

/*
================
ccBoss03::_GetLeafIndex
================
*/
#ifdef NON_MATCHING // 0048abf0 _GetLeafIndex__8ccBoss03FP16ccSubstSearchTbl
int ccBoss03::_GetLeafIndex( ccSubstSearchTbl *tbl )
{
    ccChunkIndex *index;                     // a0
    int len;                                 // v0
    char *c;                                 // v0
    char *name;                              // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnFireEnd
================
*/
#ifdef NON_MATCHING // 0048af00 OnFireEnd__8ccBoss03Fv
void ccBoss03::OnFireEnd()
{
    int expNum;                              // v0
    ccSkillParam newParam;                   // sp+64
    ccSkillParam *srcParam;                  // v0
    int i;                                   // s1
    ccBoss03Leaf *leaf;                      // s0
    // TODO
}
#endif

/*
================
ccBoss03::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 0048b0e0 PreDrawAnm__8ccBoss03Fv
void ccBoss03::PreDrawAnm()
{
    int i;                                   // a2
    int i;                                   // a2
    ccBoss03Leaf *leaf;                      // a1
    int cnt;                                 // s3
    int i;                                   // s2
    ccBoss03LaserShock *shock;               // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnExitLeaf
================
*/
#ifdef NON_MATCHING // 0048b470 OnExitLeaf__8ccBoss03Fv
void ccBoss03::OnExitLeaf()
{
    int act;                                 // v0
    ccBoss03Leaf *leaf;                      // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkNeutral
================
*/
#ifdef NON_MATCHING // 0048b5c0 OnThinkNeutral__8ccBoss03Fv
void ccBoss03::OnThinkNeutral()
{
    int i;                                   // s1
    ccBoss03Leaf *leaf;                      // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkEpitaph
================
*/
#ifdef NON_MATCHING // 0048bb30 OnThinkEpitaph__8ccBoss03Fv
void ccBoss03::OnThinkEpitaph()
{
    int count;                               // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkDataDrain
================
*/
#ifdef NON_MATCHING // 0048bc90 OnThinkDataDrain__8ccBoss03Fv
void ccBoss03::OnThinkDataDrain()
{
    int i;                                   // s1
    ccBoss03Leaf *leaf;                      // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkChase
================
*/
#ifdef NON_MATCHING // 0048bd50 OnThinkChase__8ccBoss03Fv
void ccBoss03::OnThinkChase()
{
    int cnt;                                 // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkEpitaphWave
================
*/
#ifdef NON_MATCHING // 0048bfd0 OnThinkEpitaphWave__8ccBoss03Fv
void ccBoss03::OnThinkEpitaphWave()
{
    int aws;                                 // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkDataDrainAtk
================
*/
#ifdef NON_MATCHING // 0048c220 OnThinkDataDrainAtk__8ccBoss03Fv
void ccBoss03::OnThinkDataDrainAtk()
{
    int pn;                                  // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkNeedle
================
*/
#ifdef NON_MATCHING // 0048c3f0 OnThinkNeedle__8ccBoss03Fv
void ccBoss03::OnThinkNeedle()
{
    float vr;                                // sp+192
    float v;                                 // sp+192
    float tpos[4];                           // sp+176
    float pr[4];                             // sp+160
    float epr[4];                            // sp+144
    float ep[4];                             // sp+128
    float mr[4][4];                          // sp+64
    float nposP[4];                          // sp+48
    float npos[4];                           // sp+32
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkDie
================
*/
#ifdef NON_MATCHING // 0048c670 OnThinkDie__8ccBoss03Fv
void ccBoss03::OnThinkDie()
{
    int fadeEnd;                             // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkReturn
================
*/
#ifdef NON_MATCHING // 0048c7d0 OnThinkReturn__8ccBoss03Fv
void ccBoss03::OnThinkReturn()
{
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkStop
================
*/
#ifdef NON_MATCHING // 0048c8f0 OnThinkStop__8ccBoss03Fv
void ccBoss03::OnThinkStop()
{
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkWander
================
*/
#ifdef NON_MATCHING // 0048ca10 OnThinkWander__8ccBoss03Fv
void ccBoss03::OnThinkWander()
{
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkDash
================
*/
#ifdef NON_MATCHING // 0048cc70 OnThinkDash__8ccBoss03Fv
void ccBoss03::OnThinkDash()
{
    float tpP[4];                            // sp+32
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkEscape
================
*/
#ifdef NON_MATCHING // 0048ce40 OnThinkEscape__8ccBoss03Fv
void ccBoss03::OnThinkEscape()
{
    float d;                                 // $f1
    int cnt;                                 // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkWave
================
*/
#ifdef NON_MATCHING // 0048d0e0 OnThinkWave__8ccBoss03Fv
void ccBoss03::OnThinkWave()
{
    int aws;                                 // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkLeafDrop
================
*/
#ifdef NON_MATCHING // 0048d340 OnThinkLeafDrop__8ccBoss03Fv
void ccBoss03::OnThinkLeafDrop()
{
    int skillID[3];                          // sp+48
    int ln;                                  // v0
    int num;                                 // s0
    int proccess;                            // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkLeafCountDown
================
*/
#ifdef NON_MATCHING // 0048d820 OnThinkLeafCountDown__8ccBoss03Fv
void ccBoss03::OnThinkLeafCountDown()
{
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkLeafGrow
================
*/
#ifdef NON_MATCHING // 0048d930 OnThinkLeafGrow__8ccBoss03Fv
void ccBoss03::OnThinkLeafGrow()
{
    int i;                                   // s2
    ccBoss03Leaf *leaf;                      // s1
    int i;                                   // s2
    ccBoss03Leaf *leaf;                      // s1
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkDmg0
================
*/
#ifdef NON_MATCHING // 0048dae0 OnThinkDmg0__8ccBoss03Fv
void ccBoss03::OnThinkDmg0()
{
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkDestroyLeaf
================
*/
#ifdef NON_MATCHING // 0048daf0 OnThinkDestroyLeaf__8ccBoss03Fv
void ccBoss03::OnThinkDestroyLeaf()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkLaser
================
*/
#ifdef NON_MATCHING // 0048dc30 OnThinkLaser__8ccBoss03Fv
void ccBoss03::OnThinkLaser()
{
    int i;                                   // s2
    float laserP[4];                         // sp+80
    ccBoss03LaserShock *shock;               // s1
    ccAnmChunk *ach;                         // v0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkRise
================
*/
#ifdef NON_MATCHING // 0048e0e0 OnThinkRise__8ccBoss03Fv
void ccBoss03::OnThinkRise()
{
    int i;                                   // s1
    ccBoss03Leaf *leaf;                      // s0
    // TODO
}
#endif

/*
================
ccBoss03::OnThinkFall
================
*/
#ifdef NON_MATCHING // 0048e3d0 OnThinkFall__8ccBoss03Fv
void ccBoss03::OnThinkFall()
{
    int i;                                   // a0
    ccBoss03Leaf *leaf;                      // v0
    // TODO
}
#endif

/*
================
ccBoss03Leaf::ccBoss03Leaf
================
*/
#ifdef NON_MATCHING // 0048e5f0 __ct__12ccBoss03LeafFv
ccBoss03Leaf::ccBoss03Leaf()
{
    ENTRYAFTERIMAGE_T *eai;                  // a0
    // TODO
}
#endif

/*
================
ccBoss03Leaf::~ccBoss03Leaf
================
*/
#ifdef NON_MATCHING // 0048ec50 __dt__12ccBoss03LeafFv
ccBoss03Leaf::~ccBoss03Leaf()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::Move
================
*/
#ifdef NON_MATCHING // 0048ed50 Move__12ccBoss03LeafFv
void ccBoss03Leaf::Move()
{
    float spd;                               // sp+48
    // TODO
}
#endif

/*
================
ccBoss03Leaf::Main
================
*/
#ifdef NON_MATCHING // 0048ee80 Main__12ccBoss03LeafFv
void ccBoss03Leaf::Main()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 0048efd0 PreDrawAnm__12ccBoss03LeafFv
void ccBoss03Leaf::PreDrawAnm()
{
    ccBoss03 *parent;                        // v0
    // TODO
}
#endif

/*
================
ccBoss03Leaf::Affect
================
*/
#ifdef NON_MATCHING // 0048f200 Affect__12ccBoss03LeafFv
void ccBoss03Leaf::Affect()
{
    short p0;                                // v0
    short hp;                                // s0
    short mhp;                               // v0
    // TODO
}
#endif

/*
================
ccBoss03Leaf::Think
================
*/
#ifdef NON_MATCHING // 0048f3f0 Think__12ccBoss03LeafFv
void ccBoss03Leaf::Think()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::DeadEffect
================
*/
#ifdef NON_MATCHING // 0048f5c0 DeadEffect__12ccBoss03LeafFv
void ccBoss03Leaf::DeadEffect()
{
    float p[4];                              // sp+80
    float param[4];                          // sp+64
    ccParticleForceFieldParam *ff;           // s2
    ccParticleGeneratorParam *gen;           // s1
    ccParticleGenerator *gp;                 // s1
    // TODO
}
#endif

/*
================
ccBoss03Leaf::OnThinkDie
================
*/
#ifdef NON_MATCHING // 0048f6e0 OnThinkDie__12ccBoss03LeafFv
void ccBoss03Leaf::OnThinkDie()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::Init
================
*/
#ifdef NON_MATCHING // 0048f860 Init__12ccBoss03LeafFv
void ccBoss03Leaf::Init()
{
    float vec[4];                            // sp+48
    // TODO
}
#endif

/*
================
ccBoss03Leaf::OnThinkDrop
================
*/
#ifdef NON_MATCHING // 0048f9f0 OnThinkDrop__12ccBoss03LeafFv
void ccBoss03Leaf::OnThinkDrop()
{
    float p[4];                              // sp+48
    // TODO
}
#endif

/*
================
ccBoss03Leaf::OnThinkFire
================
*/
#ifdef NON_MATCHING // 0048fcf0 OnThinkFire__12ccBoss03LeafFv
void ccBoss03Leaf::OnThinkFire()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::OnThinkCountDown
================
*/
#ifdef NON_MATCHING // 0048fd50 OnThinkCountDown__12ccBoss03LeafFv
void ccBoss03Leaf::OnThinkCountDown()
{
    float s[4];                              // sp+112
    float mp[4];                             // sp+96
    int fp[4];                               // sp+80
    float offset[4];                         // sp+64
    float p[4];                              // sp+48
    char n;                                  // v0
    ccBoss03 *parent;                        // s0
    // TODO
}
#endif

/*
================
ccBoss03Leaf::OnThinkDestroy
================
*/
#ifdef NON_MATCHING // 004903b0 OnThinkDestroy__12ccBoss03LeafFv
void ccBoss03Leaf::OnThinkDestroy()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::OnExit
================
*/
#ifdef NON_MATCHING // 004903f0 OnExit__12ccBoss03LeafFv
void ccBoss03Leaf::OnExit()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::PrepareExplode
================
*/
#ifdef NON_MATCHING // 00490470 PrepareExplode__12ccBoss03LeafFv
void ccBoss03Leaf::PrepareExplode()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::Order
================
*/
#ifdef NON_MATCHING // 004905d0 Order__12ccBoss03LeafFi
void ccBoss03Leaf::Order( int n )
{
    float lpos[4];                           // sp+64
    ccParticleForceFieldParam *ff;           // s1
    // TODO
}
#endif

/*
================
ccBoss03Leaf::ChangeAction
================
*/
#ifdef NON_MATCHING // 00490c30 ChangeAction__12ccBoss03LeafFssi
void ccBoss03Leaf::ChangeAction( short act, short forbid, int af )
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::CheckBlink
================
*/
#ifdef NON_MATCHING // 00490cb0 CheckBlink__12ccBoss03LeafFv
int ccBoss03Leaf::CheckBlink()
{
    // TODO
}
#endif

/*
================
ccBoss03Leaf::SetBlinkTime
================
*/
#ifdef NON_MATCHING // 00490d10 SetBlinkTime__12ccBoss03LeafFUi
void ccBoss03Leaf::SetBlinkTime( unsigned int t )
{
    // TODO
}
#endif

/*
================
ccBoss03LeafExplode::ccBoss03LeafExplode
================
*/
#ifdef NON_MATCHING // 00490d30 __ct__19ccBoss03LeafExplodeFv
ccBoss03LeafExplode::ccBoss03LeafExplode()
{
    ccStream *ccs;                           // s0
    // TODO
}
#endif

/*
================
ccBoss03LeafExplode::~ccBoss03LeafExplode
================
*/
#ifdef NON_MATCHING // 00490e40 __dt__19ccBoss03LeafExplodeFv
ccBoss03LeafExplode::~ccBoss03LeafExplode()
{
    // TODO
}
#endif

/*
================
ccBoss03LeafExplode::Init
================
*/
#ifdef NON_MATCHING // 00490ec0 Init__19ccBoss03LeafExplodeFv
void ccBoss03LeafExplode::Init()
{
    // TODO
}
#endif

/*
================
ccBoss03LeafExplode::Draw
================
*/
#ifdef NON_MATCHING // 00490f30 Draw__19ccBoss03LeafExplodeFv
int ccBoss03LeafExplode::Draw()
{
    float vec[4];                            // sp+144
    float mat[4][4];                         // sp+80
    // TODO
}
#endif

/*
================
ccBoss03LeafExplode::SetMatrix_PosRotZYX
================
*/
#ifdef NON_MATCHING // 00491230 SetMatrix_PosRotZYX__19ccBoss03LeafExplodeFPfPf
void ccBoss03LeafExplode::SetMatrix_PosRotZYX( float *_pos, float *_rot )
{
    // TODO
}
#endif

/*
================
ccBoss03LaserShock::ccBoss03LaserShock
================
*/
#ifdef NON_MATCHING // 00491280 __ct__18ccBoss03LaserShockFv
ccBoss03LaserShock::ccBoss03LaserShock()
{
    // TODO
}
#endif

/*
================
ccBoss03LaserShock::~ccBoss03LaserShock
================
*/
#ifdef NON_MATCHING // 00491330 __dt__18ccBoss03LaserShockFv
ccBoss03LaserShock::~ccBoss03LaserShock()
{
    // TODO
}
#endif

/*
================
ccBoss03LaserShock::Init
================
*/
#ifdef NON_MATCHING // 004913a0 Init__18ccBoss03LaserShockFP5ccObjP5ccObji
void ccBoss03LaserShock::Init( ccObj *o, ccObj *l, int idx )
{
    // TODO
}
#endif

/*
================
ccBoss03LaserShock::SetDirc
================
*/
#ifdef NON_MATCHING // 00491430 SetDirc__18ccBoss03LaserShockFPf
void ccBoss03LaserShock::SetDirc( float *d )
{
    // TODO
}
#endif

/*
================
ccBoss03LaserShock::Draw
================
*/
#ifdef NON_MATCHING // 00491460 Draw__18ccBoss03LaserShockFv
float ccBoss03LaserShock::Draw()
{
    float v;                                 // $f20
    float rot[4];                            // sp+208
    float spd[4];                            // sp+192
    float mat[4][4];                         // sp+128
    int bdraw;                               // s0
    float lp[4];                             // sp+112
    float ep[4];                             // sp+96
    float sp[4];                             // sp+80
    // TODO
}
#endif

/*
================
ccLeafMark::ccLeafMark
================
*/
#ifdef NON_MATCHING // 004917b0 __ct__10ccLeafMarkFv
ccLeafMark::ccLeafMark()
{
    // TODO
}
#endif

/*
================
ccLeafMark::~ccLeafMark
================
*/
#ifdef NON_MATCHING // 00491860 __dt__10ccLeafMarkFv
ccLeafMark::~ccLeafMark()
{
    // TODO
}
#endif

/*
================
ccLeafMark::Draw
================
*/
#ifdef NON_MATCHING // 00491940 Draw__10ccLeafMarkFv
void ccLeafMark::Draw()
{
    // TODO
}
#endif

/*
================
ccLeafMark::InitAtOnce
================
*/
#ifdef NON_MATCHING // 00491950 InitAtOnce__10ccLeafMarkFv
void ccLeafMark::InitAtOnce()
{
    ccParticleForceFieldParam *ff;           // s1
    ccParticleGeneratorParam *gp;            // s0
    // TODO
}
#endif


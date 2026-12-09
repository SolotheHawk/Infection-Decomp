// boss08_b.cpp -- ccBoss08_b: the eighth phase boss's second form, and its
// roots

#include "source/boss08_b.h"
#include "source/areab0.h"
#include "source/boss02.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/evmng.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>

// invented name: locks the menu (retail loads the menu before the constant)
static inline void ccForbidMenu( ccMenuCtrl *menu )
{
    menu->forbid = 1;
}

/*
================
boss08BBlurParamCB
================
*/
static void boss08BBlurParamCB( float *s, float *r, unsigned int *abgr )
{
    static float blurRad = 0.0f;

    blurRad += 0.10471976f;
    if ( blurRad > 3.1415927f )
    {
        blurRad -= 6.2831855f;
    }
    *s = 1.0f + 0.01f * sinf( blurRad );
    *r = 3.1415927f * ( sinf( blurRad ) / 1800.0f );
    *abgr = 0x48808080;
}

/*
================
ccThBoss08bDelete
================
*/
static void ccThBoss08bDelete( void *bs )
{
    delete (ccBoss08_b *)bs;
}

/*
================
ccThBoss08b_Main
================
*/
void ccThBoss08b_Main( ccTscb *tscb )
{
    ccBoss08_b *bs_b;

    bs_b = new ccBoss08_b;
    tscb->func = ccThBoss08bDelete;
    tscb->tmng = bs_b;
    tscb->param[1] = (int)bs_b;
    do
    {
        tscb->Breath( 1 );
        bs_b->Main();
    } while ( !bs_b->CheckExit() );
    delete bs_b;
}

/*
================
ccBoss08_b::ccBoss08_b
================
*/
#ifdef NON_MATCHING // 004ab7c0 __ct__10ccBoss08_bFv
ccBoss08_b::ccBoss08_b()
{
    int i;                                   // s0
    ccBoss08Root *roots;                     // v0
    // ENTRYAFTERIMAGE_T &eai;                  // v1
    ENTRYAFTERIMAGE_T *t;                    // v1
    // TODO
}
#endif

/*
================
ccBoss08_b::~ccBoss08_b
================
*/
ccBoss08_b::~ccBoss08_b()
{
    delete anm;
    delete anmw;
    delete m_anmBarrier;
    delete m_anmRootL;
    delete m_cmpBarrier;
    delete clump;
}

/*
================
ccBoss08_b::Main
================
*/
void ccBoss08_b::Main()
{
    int i;
    ccChar *ch;

    if ( !exit )
    {
        CalcReal( 0 );
        CalcTargetInfo();
        ccTransPosW2P( centerPosP, centerPos );
        centerDist = ccGetDist( posP, centerPosP );
        centerDirc = ccGetDirc( posP, centerPosP );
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
        if ( lockPlayer )
        {
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) )
                {
                    ch->EntryAffect( this, 5, 0, 0, 0 );
                }
            }
            if ( _IsReserveForbidMenu( 1 ) )
            {
                if ( ccMenu->forbid == 0 )
                {
                    if ( ccMenu->CheckMenuType() == -1 )
                    {
                        ccForbidMenu( ccMenu );
                        if ( bReserveForbidChatExcept )
                        {
                            ccMenu->forbidChatExcept = 1;
                        }
                        bReserveForbidMenu = 0;
                        bReserveForbidChatExcept = 0;
                    }
                }
            }
        }
        else
        {
            if ( _IsReserveForbidMenu( -1 ) )
            {
                if ( ccMenu->CheckMenuType() == -1 )
                {
                    ccMenu->forbid = 0;
                    ccMenu->forbidChatExcept = 0;
                    bReserveForbidMenu = 0;
                    bReserveForbidChatExcept = 0;
                }
            }
        }
        Move();
        if ( bossCam )
        {
            if ( bossCamSW )
            {
                bossCam->CamMain();
            }
        }
        if ( stageSW )
        {
            DrawStageEffect();
        }
        if ( drawSW )
        {
            PreDrawAnm();
            Draw();
        }
        DrawAfterImages();
        Slave();
        condition.hold = 0;
    }
}

/*
================
ccBoss08_b::Slave
================
*/
void ccBoss08_b::Slave()
{
    float v[4];
    ccBoss08Root *roots;
    int i;

    roots = m_rootTbl;
    for ( i = 0; i < 5; i++ )
    {
        roots->Main();
        if ( roots->m_quakeTime > 0 )
        {
            roots->m_quakeTime--;
            v[0] = v[1] = 30.0f;
            bossCam->QuakeCam( v );
        }
        roots++;
    }
}

/*
================
ccBoss08_b::Affect
================
*/
#ifdef NON_MATCHING // 004ac650 Affect__10ccBoss08_bFv
void ccBoss08_b::Affect()
{
    short p0;                                // v0
    short mhp;                               // v0
    short hp;                                // v0
    // TODO
}
#endif

/*
================
ccBoss08_b::Think
================
*/
#ifdef NON_MATCHING // 004aca30 Think__10ccBoss08_bFv
void ccBoss08_b::Think()
{
    // TODO
}
#endif

/*
================
ccBoss08_b::ChangeNextPattern
================
*/
#ifdef NON_MATCHING // 004acbd0 ChangeNextPattern__10ccBoss08_bFv
void ccBoss08_b::ChangeNextPattern()
{
    // TODO
}
#endif

/*
================
ccBoss08_b::SetPatternMode
================
*/
#ifdef NON_MATCHING // 004acc50 SetPatternMode__10ccBoss08_bFi
void ccBoss08_b::SetPatternMode( int m )
{
    int *tbl;                                // s0
    // TODO
}
#endif

/*
================
ccBoss08_b::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 004acd20 ExecPatternIndex__10ccBoss08_bFPii
int ccBoss08_b::ExecPatternIndex( int *_patTbl, int _index )
{
    short an;                                // v0
    int af;                                  // a3
    int pattern;                             // v1
    int index;                               // s0
    // TODO
}
#endif

/*
================
ccBoss08_b::ChangeAction
================
*/
#ifdef NON_MATCHING // 004acf20 ChangeAction__10ccBoss08_bFssi
void ccBoss08_b::ChangeAction( short n, short forbid, int af )
{
    // TODO
}
#endif

/*
================
ccBoss08_b::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 004acf40 PreDrawAnm__10ccBoss08_bFv
void ccBoss08_b::PreDrawAnm()
{
    ccObj *obj;                              // v0
    // ccObj *obj;                              // v0
    unsigned char banm;                      // v0
    // TODO
}
#endif

/*
================
ccBoss08_b::IsValidArea
================
*/
#ifdef NON_MATCHING // 004ad160 IsValidArea__10ccBoss08_bFPf
int ccBoss08_b::IsValidArea( float *_posP )
{
    float bottom;                            // $f2
    float top;                               // $f1
    float right;                             // sp
    float left;                              // sp
    // TODO
}
#endif

/*
================
ccBoss08_b::OnMagicCamera
================
*/
#ifdef NON_MATCHING // 004ad1f0 OnMagicCamera__10ccBoss08_bFPfPfPfi
void ccBoss08_b::OnMagicCamera( float *vp, float *d, float *offset, int id )
{
    float cpP[4];                            // sp+208
    float vpP[4];                            // sp+192
    float op[4];                             // sp+176
    float cp[4];                             // sp+160
    float mat[4][4];                         // sp+96
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkNeutral
================
*/
#ifdef NON_MATCHING // 004ad370 OnThinkNeutral__10ccBoss08_bFv
void ccBoss08_b::OnThinkNeutral()
{
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkDmg
================
*/
#ifdef NON_MATCHING // 004ad4c0 OnThinkDmg__10ccBoss08_bFv
void ccBoss08_b::OnThinkDmg()
{
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkEscape
================
*/
#ifdef NON_MATCHING // 004ad500 OnThinkEscape__10ccBoss08_bFv
void ccBoss08_b::OnThinkEscape()
{
    float md;                                // $f1
    float d;                                 // sp+48
    int cnt;                                 // s0
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkSybly
================
*/
#ifdef NON_MATCHING // 004ad7b0 OnThinkSybly__10ccBoss08_bFv
void ccBoss08_b::OnThinkSybly()
{
    int i;                                   // s1
    int num;                                 // s0
    ccChar *ch;                              // v0
    float d[4];                              // sp+112
    float offset[4];                         // sp+96
    float p[4];                              // sp+80
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkWave
================
*/
#ifdef NON_MATCHING // 004adaf0 OnThinkWave__10ccBoss08_bFv
void ccBoss08_b::OnThinkWave()
{
    int aws;                                 // v0
    float v[4];                              // sp+48
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkStarDust
================
*/
#ifdef NON_MATCHING // 004addc0 OnThinkStarDust__10ccBoss08_bFv
void ccBoss08_b::OnThinkStarDust()
{
    float tpos[4];                           // sp+80
    float offset[4];                         // sp+64
    float d[4];                              // sp+48
    float p[4];                              // sp+32
    int id;                                  // v0
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkBodyPress
================
*/
#ifdef NON_MATCHING // 004ae0f0 OnThinkBodyPress__10ccBoss08_bFv
void ccBoss08_b::OnThinkBodyPress()
{
    int bDraw;                               // s2
    int i;                                   // s2
    float tposP[4];                          // sp+336
    float elmPosP[4];                        // sp+320
    BODYELEMENT_T *elm;                      // s1
    // float tposP[4];                          // sp+304
    float d;                                 // $f20
    float cp[4];                             // sp+288
    // int i;                                   // a0
    // BODYELEMENT_T *elm;                      // v1
    float t;                                 // $f1
    float vp[4];                             // sp+272
    // float cp[4];                             // sp+256
    // int i;                                   // s3
    // float elmPosP[4];                        // sp+240
    // float tposP[4];                          // sp+224
    int half;                                // v0
    // BODYELEMENT_T *elm;                      // s2
    // BODYELEMENT_T &elm;                      // s1
    // float tposP[4];                          // sp+208
    // float d;                                 // $f20
    // float d;                                 // $f20
    // float tposP[4];                          // sp+192
    // float vp[4];                             // sp+176
    // float cp[4];                             // sp+160
    // int i;                                   // s4
    // int i;                                   // s4
    // float tposP[4];                          // sp+144
    // int half;                                // s3
    float p2centerDirc;                      // $f20
    // float d;                                 // $f21
    BODYELEMENT_T *tbl;                      // s2
    // float tposP[4];                          // sp+128
    // float tposP[4];                          // sp+112
    // float d;                                 // $f20
    int count;                               // s1
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkDie
================
*/
#ifdef NON_MATCHING // 004aee60 OnThinkDie__10ccBoss08_bFv
void ccBoss08_b::OnThinkDie()
{
    int count;                               // v0
    float offset[4];                         // sp+64
    float d[4];                              // sp+48
    float p[4];                              // sp+32
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkMagic
================
*/
#ifdef NON_MATCHING // 004af0b0 OnThinkMagic__10ccBoss08_bFv
void ccBoss08_b::OnThinkMagic()
{
    float vp[4];                             // sp+64
    float cp[4];                             // sp+48
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkSetupBarrier
================
*/
#ifdef NON_MATCHING // 004af410 OnThinkSetupBarrier__10ccBoss08_bFv
void ccBoss08_b::OnThinkSetupBarrier()
{
    ccBossParamData *b;                      // v0
    float offset[4];                         // sp+48
    float p[4];                              // sp+32
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkRandomDrive
================
*/
#ifdef NON_MATCHING // 004af6d0 OnThinkRandomDrive__10ccBoss08_bFv
void ccBoss08_b::OnThinkRandomDrive()
{
    unsigned int rnd;                        // v0
    float d;                                 // $f1
    // float d;                                 // $f1
    float tposP[4];                          // sp+128
    float offset[4];                         // sp+112
    float mat[4][4];                         // sp+48
    float next;                              // $f20
    // TODO
}
#endif

/*
================
ccBoss08_b::_EntryElement
================
*/
#ifdef NON_MATCHING // 004afc90 _EntryElement__10ccBoss08_bFv
void ccBoss08_b::_EntryElement()
{
    float d;                                 // $f20
    float mat[4][4];                         // sp+144
    float offset[4];                         // sp+128
    BODYELEMENT_T *tbl;                      // s0
    int n;                                   // v0
    int i;                                   // a0
    float v[4];                              // sp+112
    float ep[4];                             // sp+96
    float sp[4];                             // sp+80
    float tposP[4];                          // sp+64
    // TODO
}
#endif

/*
================
ccBoss08_b::_DrawElement
================
*/
#ifdef NON_MATCHING // 004afe80 _DrawElement__10ccBoss08_bFv
int ccBoss08_b::_DrawElement()
{
    float v[4];                              // sp+208
    int count;                               // v1
    ccAnm *elmAnm;                           // s4
    int bDraw;                               // s2
    float elmDirc[4];                        // sp+192
    float t;                                 // $f20
    float epP[4];                            // sp+176
    float spP[4];                            // sp+160
    float tposP[4];                          // sp+144
    float tpos[4];                           // sp+128
    float elmP[4];                           // sp+112
    float dist;                              // sp+224
    int i;                                   // s1
    BODYELEMENT_T *tbl;                      // s0
    ENTRYAFTERIMAGE_T *eai;                  // v0
    // TODO
}
#endif

/*
================
ccBoss08_b::_InitElement
================
*/
#ifdef NON_MATCHING // 004b0170 _InitElement__10ccBoss08_bFv
void ccBoss08_b::_InitElement()
{
    ccAnm *a;                                // s2
    int i;                                   // s1
    BODYELEMENT_T *tbl;                      // s0
    // TODO
}
#endif

/*
================
ccBoss08_b::OnThinkRootDrain
================
*/
#ifdef NON_MATCHING // 004b0220 OnThinkRootDrain__10ccBoss08_bFv
void ccBoss08_b::OnThinkRootDrain()
{
    float vp[4];                             // sp+416
    float cp[4];                             // sp+400
    int i;                                   // s2
    float t;                                 // sp+1312
    ccBoss08Root *roots;                     // v0
    // float cp[4];                             // sp+384
    float v[4];                              // sp+368
    float oldvpP[4];                         // sp+352
    float oldcpP[4];                         // sp+336
    // int i;                                   // s1
    // ccBoss08Root *roots;                     // v0
    float d;                                 // $f20
    float vpP[4];                            // sp+320
    float cpP[4];                            // sp+304
    // float v[4];                              // sp+288
    // float vp[4];                             // sp+272
    // float cp[4];                             // sp+256
    // float vp[4];                             // sp+240
    // float cp[4];                             // sp+224
    // float v[4];                              // sp+208
    int index;                               // v0
    // int i;                                   // s1
    // float v[4];                              // sp+192
    // float d[4];                              // sp+176
    // float vp[4];                             // sp+160
    // float cp[4];                             // sp+144
    // float d;                                 // $f20
    float tposP[4];                          // sp+128
    // float tposP[4];                          // sp+112
    // float tposP[4];                          // sp+96
    // float d;                                 // $f20
    int count;                               // s1
    char * anmTbl[3];                        // sp+1296
    // TODO
}
#endif

/*
================
ccBoss08_b::SetupRoot
================
*/
#ifdef NON_MATCHING // 004b13e0 SetupRoot__10ccBoss08_bFv
void ccBoss08_b::SetupRoot()
{
    int i;                                   // s0
    ccBoss08Root *roots;                     // v0
    float rp[4];                             // sp+256
    float rndOffset[4];                      // sp+240
    float offset[4];                         // sp+224
    float mat2[4][4];                        // sp+160
    float mat[4][4];                         // sp+96
    float dist;                              // $f20
    float tposP[4];                          // sp+80
    // TODO
}
#endif

/*
================
ccBoss08_b::EntryRoot
================
*/
#ifdef NON_MATCHING // 004b15d0 EntryRoot__10ccBoss08_bFv
int ccBoss08_b::EntryRoot()
{
    int i;                                   // s1
    int index;                               // s0
    ccBoss08Root *roots;                     // v0
    // TODO
}
#endif

/*
================
ccBoss08Root::ccBoss08Root
================
*/
#ifdef NON_MATCHING // 004b16e0 __ct__12ccBoss08RootFv
ccBoss08Root::ccBoss08Root()
{
    // TODO
}
#endif

/*
================
ccBoss08Root::~ccBoss08Root
================
*/
#ifdef NON_MATCHING // 004b1840 __dt__12ccBoss08RootFv
ccBoss08Root::~ccBoss08Root()
{
    // TODO
}
#endif

/*
================
ccBoss08Root::Order
================
*/
#ifdef NON_MATCHING // 004b18d0 Order__12ccBoss08RootFi
void ccBoss08Root::Order( int order )
{
    // TODO
}
#endif

/*
================
ccBoss08Root::Think
================
*/
#ifdef NON_MATCHING // 004b1950 Think__12ccBoss08RootFv
void ccBoss08Root::Think()
{
    float t;                                 // sp+64
    float d[4];                              // sp+48
    // TODO
}
#endif

/*
================
ccBoss08Root::PreDrawAnm
================
*/
#ifdef NON_MATCHING // 004b1a80 PreDrawAnm__12ccBoss08RootFv
void ccBoss08Root::PreDrawAnm()
{
    float s[4];                              // sp+32
    // TODO
}
#endif


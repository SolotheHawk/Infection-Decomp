// boss03.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS03_H
#define BOSS03_H

#include "source/boss.h"
#include "source/effect2.h"
#include "sdk/sce.h"

class ccStream;
class ccObj;
class ccClump;
class ccEffObj;
class ccParticleGenerator;
struct ccSubstSearchTbl;
class ccAnm;
class ccIBossEff;
class ccTscb;

class ccLeafMark : public ccAnimateObject
{   // size 0x140
public:
    void InitAtOnce();
    ~ccLeafMark();
    void Draw();
    ccLeafMark();

    ccParticleGenerator *m_gpSmoke;              // 0x130
    ccParticleGenerator *m_gpSmoke2;             // 0x134
    int m_forbid;                                // 0x138
    int m_bInitAtOnce;                           // 0x13c
};

struct DRAWSTATUS
{   // size 0x18
    float alpha;                                 // 0x00
    float baseAlpha;                             // 0x04
    float alphaSpd;                              // 0x08
    float scaleMax;                              // 0x0c
    float scaleSpd;                              // 0x10
    float scale;                                 // 0x14
};

class ccBoss03LeafExplode
{   // size 0x70
public:
    ccBoss03LeafExplode();
    int Draw();
    void SetMatrix_PosRotZYX( float *_pos, float *_rot );
    void Init();

    ccStream *ccs;                               // 0x00
    ccEffObj *m_eff;                             // 0x04
    ccObj *m_exp;                                // 0x08
    sceVu0FVECTOR pos;                           // 0x10
    float dirc[4];                               // 0x20
    DRAWSTATUS m_stEff;                          // 0x30
    DRAWSTATUS m_stExp;                          // 0x48
    virtual ~ccBoss03LeafExplode();              // the vptr: 0x60
};

class ccBoss03Leaf : public ccBoss
{   // size 0x29810
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss03Leaf();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void ChangeAction( short act, short forbid, int af );
    virtual void OnExit();
    virtual void Order( int n );
    virtual void Think();
    int CheckBlink();
    void OnThinkDie();
    ccBoss03Leaf();
    void OnThinkDrop();
    void OnThinkDestroy();
    void Init();
    void SetBlinkTime( unsigned int t );
    void PrepareExplode();
    void OnThinkCountDown();
    void DeadEffect();
    void OnThinkFire();
    static ccStream *cmn_ccsc;

    ccObj *m_objLeaf;                            // 0x29350
    ccObj *m_objLight;                           // 0x29354
    ccClump *m_cmpLeaf;                          // 0x29358
    ccEffObj *m_effExp;                          // 0x2935c
    ccClump *m_cmpShock;                         // 0x29360
    ccLeafMark m_leafMarker __attribute__( ( aligned( 16 ) ) ); // 0x29370
    ccAnimateObject m_animateBlink;              // 0x294b0
    ccBoss03LeafExplode m_exp;                   // 0x295e0
    ccParticleGenerator *m_charge;               // 0x29650
    ENTRYAFTERIMAGE_T m_eai __attribute__( ( aligned( 16 ) ) ); // 0x29660
    int m_actCnt;                                // 0x296b0
    int m_bAnmEnd;                               // 0x296b4
    int m_expCntr;                               // 0x296b8
    float m_expAlpha;                            // 0x296bc
    float m_expAlphaSpd;                         // 0x296c0
    float m_expBaseAlpha;                        // 0x296c4
    float m_expScale;                            // 0x296c8
    float m_expScaleSpd;                         // 0x296cc
    float m_vecRot[4];                           // 0x296d0
    float m_matDrop[4][4];                       // 0x296e0
    float m_matLeaf[4][4];                       // 0x29720
    float m_matScale[4][4];                      // 0x29760
    float m_matExp[4][4];                        // 0x297a0
    int m_bPrepareExplode;                       // 0x297e0
    int m_bDrop;                                 // 0x297e4
    int m_blinkInterval;                         // 0x297e8
    int m_blinkBaseTime;                         // 0x297ec
    int m_bBlink;                                // 0x297f0
    int m_bExplode;                              // 0x297f4
    float m_fShockScale;                         // 0x297f8
    float m_transparency;                        // 0x297fc
    float m_transSpd;                            // 0x29800
    float m_exitAlpha;                           // 0x29804
};

class ccBoss03LaserShock
{   // size 0x40
public:
    float Draw();
    ~ccBoss03LaserShock();
    void Init( ccObj *o, ccObj *l, int idx );
    void SetDirc( float *d );
    ccBoss03LaserShock();

    ccStream *m_ccs;                             // 0x00
    ccObj *obj;                                  // 0x04
    ccEffObj *eff;                               // 0x08
    ccObj *leaf;                                 // 0x0c
    float dirc[4];                               // 0x10
    float basePos[4];                            // 0x20
    int m_index;                                 // 0x30
    float transparency;                          // 0x34
    int m_bDraw;                                 // 0x38
    int m_actCount;                              // 0x3c
};

class ccBoss03 : public ccBoss
{   // size 0x52a60
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss03();
    virtual void Main();
    virtual void Affect();
    virtual void ChangeAction( short n, short forbid, int af );
    virtual int ExecPatternIndex( int *tbl, int _index );
    virtual int CheckEpitaph();
    virtual void Action();
    virtual void Think();
    virtual void Slave();
    void OnExitLeaf();
    // invented name: tells the boss that a leaf has left, unless it is in its epitaph
    void _NotifyLeafExit()
    {
        if ( !CheckEpitaph() )
        {
            OnExitLeaf();
        }
    }
    void OnThinkEpitaphWave();
    void SetupLeafObjPtr();
    void OnThinkLaser();
    void OnThinkDash();
    void OnThinkDie();
    void OnFireEnd();
    int _GetLeafIndex( ccSubstSearchTbl *tbl );
    void OnThinkDestroyLeaf();
    ccBoss03();
    void OnThinkReturn();
    void OnThinkEscape();
    void OnThinkFall();
    void OnThinkNeutral();
    void OnThinkDataDrain();
    void OnThinkLeafCountDown();
    void OnThinkEpitaph();
    void OnThinkDmg0();
    void OnThinkWave();
    void OnThinkRise();
    void OnThinkNeedle();
    void OnThinkStop();
    // invented name: the stop countdown and its frame counter start together
    void SetStopTime( int t )
    {
        m_stopTime = t;
        m_stopCounter = 0;
    }
    void CalcCamera();
    void SetupLaserShock();
    void OnThinkDataDrainAtk();
    void OnThinkWander();
    void OnThinkChase();
    void OnThinkLeafGrow();
    void OnThinkLeafDrop();
    // invented names: take a character's position and direction
    void _CopyPos( ccChar *ch );
    void _CopyDirc( ccChar *ch );
    // invented name: clears the hold flag of every leaf
    void _ClearLeafHold();
    // invented name: orders the first leaf that has not dropped yet, returns its slave id
    int _EntryLeaf( int on );
    // invented name: orders twelve leaves that have not dropped yet
    void _EntryLeaves( int on );
    // invented name: orders every leaf that has dropped and is still in play
    void _OrderDroppedLeaves( int on );
    // invented name: the twelve leaves
    ccBoss03Leaf *GetLeaves() { return (ccBoss03Leaf *)slaveCtrl[0]; }
    // invented name: counts the leaves that have dropped
    int _CountDroppedLeaves( ccBoss03Leaf *slv );

    ccClump *m_clumpx;                           // 0x29350
    ccClump *m_clumpw;                           // 0x29354
    ccAnm *m_anmw;                               // 0x29358
    ccEffObj *m_effShock;                        // 0x2935c
    ENTRYAFTERIMAGE_T m_aiLaser;                 // 0x29360
    ccBossAfterImageManager m_aiMngr;            // 0x293b0
    ccIBossEff *m_effDead;                       // 0x52400
    ccAnimateObject m_animateDead __attribute__( ( aligned( 16 ) ) ); // 0x52410
    ccAnimateObject m_animateChase;              // 0x52540
    ENTRYAFTERIMAGE_T m_eai;                     // 0x52670
    int m_actCnt;                                // 0x526c0
    int m_atkCount[3];                           // 0x526c4
    int m_bIsNeutralAnm;                         // 0x526d0
    int m_atkWait;                               // 0x526d4
    float m_fPrevRise;                           // 0x526d8
    int m_laserFlash;                            // 0x526dc
    unsigned int m_growInterval;                 // 0x526e0
    // invented name: counts the wait between two steps of the growing animation down and tells whether it was over
    // (PreDrawAnm: retail makes the test a 0 or 1 value before it branches, as an inline function returning one does)
    int IsGrowTime() { return m_growInterval-- == 0 ? 1 : 0; }
    int m_bEpitaph;                              // 0x526e4
    int m_camID;                                 // 0x526e8
    int m_shockIdx;                              // 0x526ec
    int m_bPrepareExplodeAll;                    // 0x526f0
    int m_bDropping;                             // 0x526f4
    int m_breserveLaser;                         // 0x526f8
    int m_bExplosion;                            // 0x526fc
    int m_dmgCount;                              // 0x52700
    int m_bHighDrive;                            // 0x52704
    int m_bLaserOnece;                           // 0x52708
    int m_bReserveLeafDrop;                      // 0x5270c
    int m_explodeLeafNum;                        // 0x52710
    int m_laserCount;                            // 0x52714
    int m_laserChargeSE;                         // 0x52718
    int m_leafGrowSE;                            // 0x5271c
    float m_blurRad;                             // 0x52720
    float m_blurScale;                           // 0x52724
    ccBoss03LaserShock m_laserShock[12] __attribute__( ( aligned( 16 ) ) ); // 0x52730
    int m_bNoLeaf;                               // 0x52a30
    int m_camCount;                              // 0x52a34
    sceVu0FVECTOR m_vecPrevLaser;                // 0x52a40
    float m_vecPrevDirc[4];                      // 0x52a50
};
void ccThBoss03( ccTscb *tscb );

#endif // BOSS03_H

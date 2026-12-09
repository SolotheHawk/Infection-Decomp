// boss08_b.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS08_B_H
#define BOSS08_B_H

#include "source/boss.h"
#include "system/libccs2.h"
#include "sdk/sce.h"

class ccAnm;
class ccObj;
class ccIBossEff;
class ccTscb;

class ccBoss08Root : public ccBoss
{   // size 0x29360
public:
    virtual void PreDrawAnm();
    virtual ~ccBoss08Root();
    virtual void Order( int order );
    virtual void Think();
    ccBoss08Root();

    int m_quakeTime;                             // 0x29350
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct BODYELEMENT_T
{   // size 0x180
    float pos[4];                                // 0x00
    float sp[4];                                 // 0x10
    float ep[4];                                 // 0x20
    float v[4];                                  // 0x30
    int status;                                  // 0x40
    float transparency;                          // 0x44
    ccAnm anm __attribute__( ( aligned( 16 ) ) ); // 0x50
    int count;                                   // 0x160
    float rot;                                   // 0x164
    float rotFix;                                // 0x168
    sceVu0FVECTOR dirc;                          // 0x170
};

struct RDINFO_T
{   // size 0x20
    float tpos[4];                               // 0x00
    float nextDirc;                              // 0x10
    float speed;                                 // 0x14
    int aiCount;                                 // 0x18
    int proccessCount;                           // 0x1c
};

class ccBoss08_b : public ccBoss
{   // size 0xfa5e0
public:

    struct BODYELEMENT_T
    {   // size 0x180
        ~BODYELEMENT_T();
        BODYELEMENT_T();

        float pos[4];                                // 0x00
        float sp[4];                                 // 0x10
        float ep[4];                                 // 0x20
        float v[4];                                  // 0x30
        int status;                                  // 0x40
        float transparency;                          // 0x44
        ccAnm anm __attribute__( ( aligned( 16 ) ) ); // 0x50
        int count;                                   // 0x160
        float rot;                                   // 0x164
        float rotFix;                                // 0x168
        sceVu0FVECTOR dirc;                          // 0x170
    };
    virtual void PreDrawAnm();
    virtual int IsValidArea( float *_posP );
    virtual ~ccBoss08_b();
    virtual void Main();
    virtual void Affect();
    virtual void ChangeAction( short n, short forbid, int af );
    virtual int ExecPatternIndex( int *_patTbl, int _index );
    virtual void ChangeNextPattern();
    virtual void Think();
    virtual void Slave();
    int EntryRoot();
    void SetPatternMode( int m );
    void OnThinkWave();
    void OnThinkSybly();
    void OnThinkEscape();
    void OnThinkRootDrain();
    int _DrawElement();
    void _EntryElement();
    void OnThinkBodyPress();
    void OnThinkNeutral();
    void SetupRoot();
    void OnThinkDmg();
    void _InitElement();
    void OnThinkDie();
    void OnThinkStarDust();
    ccBoss08_b();
    void OnThinkRandomDrive();
    void OnThinkSetupBarrier();
    void OnMagicCamera( float *vp, float *d, float *offset, int id );
    void OnThinkMagic();

    // invented name: plays name on the barrier (retail loads the name before
    // the barrier)
    void _SetBarrierAnm( char *name ) { m_anmBarrier->SetAnm( ccsc, name, 0 ); }

    // invented name: the hit mark for a blow from ch (retail loads ch before
    // this)
    void _DispHitMark( ccChar *ch ) { ccHitMarkDisp( this, ch ); }

    // invented names: take another character's position and direction
    // (retail loads the other one before this)
    void _CopyPos( ccChar *ch ) { sceVu0CopyVector( pos, ch->pos ); }
    void _CopyDirc( ccChar *ch ) { sceVu0CopyVector( dirc, ch->dirc ); }

    // invented name: whether the menu lock asked for is n
    int _IsReserveForbidMenu( int n )
    {
        if ( bReserveForbidMenu == n )
        {
            return 1;
        }
        return 0;
    }

    ccAnm *anmw;                                 // 0x29350
    ccAnm *m_anmBarrier;                         // 0x29354
    ccObj *m_cmpBarrier;                         // 0x29358
    int m_stageEff;                              // 0x2935c
    ccIBossEff *m_effStar;                       // 0x29360
    ccIBossEff *m_bossEff;                       // 0x29364
    ENTRYAFTERIMAGE_T m_eai __attribute__( ( aligned( 16 ) ) ); // 0x29370
    ENTRYAFTERIMAGE_T m_eaiRD;                   // 0x293c0
    int m_bBarriar;                              // 0x29410
    int m_barriarAnmStatus;                      // 0x29414
    int m_patMode;                               // 0x29418
    sceVu0FVECTOR m_oldPos;                      // 0x29420
    float m_rootTransparency;                    // 0x29430
    int m_reserveSetupBarrier;                   // 0x29434
    int m_flashBarrierFlag;                      // 0x29438
    int m_lifeCounter;                           // 0x2943c
    float m_camPos[4];                           // 0x29440
    float m_camView[4];                          // 0x29450
    ENTRYAFTERIMAGE_T m_eaiBodyPress;            // 0x29460
    int m_rootAnmStatus;                         // 0x294b0
    ccBoss08Root m_rootTbl[5];                   // 0x294c0
    ccAnm *m_anmRootL;                           // 0xf75a0
    int m_rootIndex;                             // 0xf75a4
    BODYELEMENT_T m_elementTbl[16];              // 0xf75b0
    BODYELEMENT_T m_aiElements[16];              // 0xf8db0
    int m_bDrawElementsFlag;                     // 0xfa5b0
    RDINFO_T m_rdInfo __attribute__( ( aligned( 16 ) ) ); // 0xfa5c0
};
void ccThBoss08b_Main( ccTscb *tscb );

#endif // BOSS08_B_H

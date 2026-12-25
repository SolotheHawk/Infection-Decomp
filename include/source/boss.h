// boss.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSS_H
#define BOSS_H

#include "source/common.h"
#include "source/gamectrl.h"
#include "source/player.h"
#include "system/font.h"
#include "sdk/sce.h"
#include "system/libhit.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/system.h"

class ccChar;
class ccClump;
// invented name: how far from the arena's centre a boss may go. A typed
// constant, not a #define: retail loads it before the centre it is added to
static const float BOSS_AREA_RANGE = 3000.0f;

class ccBoss;
class ccBossAfterImageEx;
struct ENTRYAFTERIMAGE_T;
class ccAnm;
class ccIBossEff;
class ccBossBlur;
class ccBossCam;
class ccStream;
class ccBossAfterImageManager;
class ccLayer;
class ccScFade;
class ccTscb;
struct ccSkillParam;

struct ccBossParamData
{   // size 0x68
    ccCharBaseParam base;                        // 0x00
    short maxHP;                                 // 0x24
    short maxSP;                                 // 0x26
    ccCharParamElement elm;                      // 0x28
    ccBattleEffect beff;                         // 0x48
    short maxPP;                                 // 0x52
    short pDefPP;                                // 0x54
    short mDefPP;                                // 0x56
    int item[3];                                 // 0x58
    short Exdefense;                             // 0x64
};

struct ccBossParam
{   // size 0x66
    ccCharParamElement real;                     // 0x00
    ccCharParamElement temp;                     // 0x20
    ccCharParamElement time;                     // 0x40
    short PP;                                    // 0x60
    short PPcount;                               // 0x62
    short PPrestore;                             // 0x64
};
// invented name: sets the protect points
static inline void ccSetBossPP( ccBossParam *param, int pp )
{
    param->PP = pp;
}
// invented name: sets the protect-point counter (retail loads personality
// again for it, after the PP store: ccBoss03::Affect)
static inline void ccSetBossPPcount( ccBossParam *param, int n )
{
    param->PPcount = n;
}

// invented name: one of the two damage actions, by the frame count (retail
// zero-extends the byte it gets)
static inline unsigned char ccGetDmgActNum()
{
    if ( ccSys->count & 1 )
    {
        return 1;
    }
    return 2;
}

struct ENTRYAFTERIMAGE_T
{   // size 0x50
    unsigned int color;                          // 0x00
    float colorAlpha;                            // 0x04
    float colorSpd;                              // 0x08
    float maxFrame;                              // 0x0c
    float transparency;                          // 0x10
    float transSpd;                              // 0x14
    sceVu0FVECTOR ss;                            // 0x20
    float es[4];                                 // 0x30
    float scaleTime;                             // 0x40

    // retail expands it wherever one is made: color -1, everything else 0
    ENTRYAFTERIMAGE_T()
    {
        color = -1;
        colorAlpha = 0;
        colorSpd = 0;
        maxFrame = 0;
        transparency = 0;
        transSpd = 0;
        ccVu0ClearVector( ss );
        ccVu0ClearVector( es );
        scaleTime = 0;
    }
};

class ccBossAfterImageEx : public ccCoord
{   // size 0x290
public:
    ~ccBossAfterImageEx();
    void Init( ccAnm *l_anm, float *p, float *d, ENTRYAFTERIMAGE_T *eai, unsigned int  );
    int Draw();
    void Release();
    ccBossAfterImageEx();

    // invented name: ccBoss's constructor, which expands the manager's, adds the image's address in the order a member
    // function's object has
    void SetManager( ccBossAfterImageManager *m ) { m_mngr = m; }

    ccBossAfterImageManager *m_mngr;             // 0x90
    ccAnm m_anm __attribute__( ( aligned( 16 ) ) ); // 0xa0
    float m_pos[4];                              // 0x1b0
    float m_dirc[4];                             // 0x1c0
    float m_scale[4];                            // 0x1d0
    ENTRYAFTERIMAGE_T m_eai;                     // 0x1e0
    int m_bDrawing;                              // 0x230
    sceVu0FMATRIX dbg_mat;                       // 0x240
    void (*m_preDrawCB)(ccAnm *);                // 0x280
};

class ccBossAfterImageManager
{   // size 0x29050
public:
    ccBossAfterImageManager();
    void Release();
    // invented name: ccBoss03::ChangeAction reads the count through it
    int GetMaxAfterImgs() { return maxAfterImgs; }
    ccBossAfterImageEx *EntryAfterImageAnm( ccAnm *a, ENTRYAFTERIMAGE_T *eai, float *p, float *d );
    // invented name: draws every live after-image (retail inlines it into ccBoss::DrawAfterImages)
    void DrawAll()
    {
        int n;
        ccBossAfterImageEx *img;
        int i;

        if ( bInitialized )
        {
            n = maxAfterImgs;
            img = afterImgs;
            for ( i = 0; i < n; i++ )
            {
                if ( img->m_bDrawing )
                {
                    img->Draw();
                }
                img++;
            }
        }
    }

    ccBossAfterImageEx afterImgs[256];           // 0x00
    float pos[4];                                // 0x29000
    float dirc[4];                               // 0x29010
    int maxAfterImgs;                            // 0x29020
    int bInitialized;                            // 0x29024
    int blendType;                               // 0x29028
    sceVu0FVECTOR m_shadowVector;                // 0x29030
    float m_shadowLength;                        // 0x29040
    void (*m_setPreDrawCB)(ccAnm *);             // 0x29044
    virtual ~ccBossAfterImageManager();          // the vptr: 0x29048
};

class ccBoss : public ccChar
{   // size 0x29350
public:
    int CheckStageEffect( int id );
    void DrawStageEffect();
    void DrawBossEffect();
    int BeginStageEffect( int rgba, int t0, int t1, int t2 );
    void Draw();
    void SetBlendTypeAfterImage( unsigned char t );
    void EndStageEffect( int &id, int rgba, int t );
    void OffBossCamera();
    void CalcEffectCameraPos( float *tpos, float d, float *p );
    ccBoss();
    ccBossAfterImageEx *EntryAfterImage( ENTRYAFTERIMAGE_T *eai );
    void LockPlayer( int chatExcept );
    void InitBossCamera( float height, float depth );
    ccIBossEff *BeginDeadEffect( float dist, float height );
    void EraseCmndTarget();
    void InitAfterImage( ccAnm *, int  );
    void UnlockPlayer();
    void DrawAfterImages();
    void ReleaseAfterImage();
    ccBossAfterImageEx *EntryAfterImageAnm( ccAnm *a, float *p, float *d, ENTRYAFTERIMAGE_T *eai );
    void EntryCmndTarget();
    // invented name: whether the command target was taken off (ccBossSkillDamage puts it back afterwards)
    int GetEraseTarget() { return m_bEraseTarget; }
    void InitStageEffect();
    void InitBossEffect( int  );
    void InitCenterPos();
    // invented name: flies the number of a blow's damage up from the boss
    void _DispDamage( int num )
    {
        ccEntryFlyFontNew( 2, num, pos, this, 1.0f, 1.0f );
    }
    // invented name: whether the menu lock asked for is n
    int _IsReserveForbidMenu( int n )
    {
        if ( bReserveForbidMenu == n )
        {
            return 1;
        }
        return 0;
    }

    ccBossParam param;                           // 0xe0
    ccBossBlur *bossBlur;                        // 0x148
    ccBossCam *bossCam;                          // 0x14c
    int bossCamSW;                               // 0x150
    ccStream *ccscEff;                           // 0x154
    sceVu0FVECTOR targetPos;                     // 0x160
    float targetPosP[4];                         // 0x170
    float targetDist;                            // 0x180
    float targetDirc;                            // 0x184
    float moveSpd;                               // 0x188
    float moveDirc;                              // 0x18c
    float moveVector[4];                         // 0x190
    short stopCount;                             // 0x1a0
    short actNum;                                // 0x1a2
    short actProccess;                           // 0x1a4
    short actCount;                              // 0x1a6
    char * *actAnmTbl;                           // 0x1a8

    sceVu0FVECTOR actPos;                        // 0x1b0
    float actDirc[4];                            // 0x1c0
    char actForbid;                              // 0x1d0
    char anmStatus;                              // 0x1d1
    char stop;                                   // 0x1d2
    char cheatHP;                                // 0x1d3
    char exit;                                   // 0x1d4
    char drawSW;                                 // 0x1d5
    char bodyHitSW;                              // 0x1d6
    char lockPlayer;                             // 0x1d7
    char epitaph;                                // 0x1d8
    int menuForbid;                              // 0x1dc
    float centerPos[4];                          // 0x1e0
    float centerPosP[4];                         // 0x1f0
    float centerDist;                            // 0x200
    float centerDirc;                            // 0x204
    int *patTbl;                                 // 0x208
    int patIndex;                                // 0x20c
    int patNum;                                  // 0x210
    int waitPatNum;                              // 0x214
    sceVu0FVECTOR dashPos;                       // 0x220
    float dashPrevPos[4];                        // 0x230
    ccCharHit bodyHit;                           // 0x240
    ccBoss * slaveCtrl[4];                       // 0x290
    int slaveNum[4];                             // 0x2a0
    ccBoss *master;                              // 0x2b0
    int slaveID;                                 // 0x2b4
    int orderNum;                                // 0x2b8
    int m_bEraseTarget;                          // 0x2bc
    int m_bBodyHitOnErase;                       // 0x2c0
    ccBossAfterImageManager m_aiMngr;            // 0x2d0
    unsigned char m_bUseAfterImage;              // 0x29320
    char drawAfterImageSW;                       // 0x29321
    // the vptr is at 0x29324: the first virtual is declared here (ccBoss's constructor stores __vt__6ccBoss
    // there, and virtual calls load it from there)
    virtual void PreDrawAnm();
    virtual ccChar *SelectTarget( int targetType, float radius );
    virtual int IsValidArea( float *_posP );
    virtual void CalcTargetInfo();
    virtual ~ccBoss();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void ChangeAction( short n, short forbid, int af );
    virtual int CheckActNum() { return actNum; }
    virtual void DrawParts( ccAnm *pa, int cf );
    virtual void DrawPartsClump( ccClump *pa );
    virtual void ExecPattern( int pat, int p0, int p1, int p2 );
    virtual int ExecPatternIndex( int *patTbl, int index );
    virtual void SetPatternTbl( int *tbl ) { patTbl = tbl; patIndex = 0; }
    virtual void ChangeNextPattern();
    virtual int CheckEpitaph() { return epitaph; }
    virtual int CheckExit() { return exit; }
    virtual void OffExit() { exit = 0; }
    virtual void OnExit() { exit = 1; }
    virtual void OffDraw() { drawSW = 0; }
    virtual void OnDraw() { drawSW = 1; }
    virtual void OffBodyHit() { bodyHitSW = 0; }
    virtual void OnBodyHit() { bodyHitSW = 1; }
    virtual void OffCheatHP() { cheatHP = 0; }
    virtual void OnCheatHP() { cheatHP = 1; }
    virtual short GetPP() { return ( (ccBossParam *)personality )->PP; }
    virtual short GetMaxPP() { return ccGetBossParam( base->id )->maxPP; }
    virtual void SpdUp( float ms, float rate );
    virtual void SpdDown( float ms, float rate );
    virtual void SetMaster( ccBoss *m, int n ) { master = m; slaveID = n; }
    virtual void Order( int on ) { orderNum = on; }
    virtual int CheckSlaveID() { return slaveID; }
    virtual void Action() {}
    virtual void Think() {}
    virtual void Slave() {}
    int m_stopTime;                              // 0x29328
    int m_stopCounter;                           // 0x2932c
    char useBossEffect;                          // 0x29330
    char effSW;                                  // 0x29331
    int bReserveForbidMenu;                      // 0x29334
    int bReserveForbidChatExcept;                // 0x29338
    char stageSW;                                // 0x2933c
    ccLayer *stageLayer;                         // 0x29340
    ccScFade *scStageFade;                       // 0x29344
    char useStageEff;                            // 0x29348
    int bStageEffFlag;                           // 0x2934c
};

struct CinemaDataSet
{   // size 0x10
    float TopX;                                  // 0x00
    float TopY;                                  // 0x04
    float BotX;                                  // 0x08
    float BotY;                                  // 0x0c
};

struct ccDispDrainBoss
{   // size 0x14
    int eflag;                                   // 0x00
    ccClump *cmp;                                // 0x04
    ccAnm *anm;                                  // 0x08
    ccClump *cmpd;                               // 0x0c
    ccAnm *anmd;                                 // 0x10
};

struct CINEMASKILLNAME_T
{   // size 0xc
    char *ccsName;                               // 0x00
    char *texName;                               // 0x04
    int nameIndex;                               // 0x08
};
void ccSetFileListBoss( int bn );
ccTscb *ccBossEntryStart( int bn );
int ccBossSkillDamage( ccBoss *attacker, ccChar *target, int skillID );
int ccBossSkillDamage( ccBoss *attacker, float *tPos, ccSkillParam *skillParam );
ccSkillParam *ccGetBossSkillParam( int skillID );
int ccBossSkillDamage( ccBoss *attacker, float *tPos, int skillID );

extern ccSkillParam BossSkillTbl[];

// invented name: moves tpos by dist behind tdirc and height up
static inline void ccCalcOffsetPos( float *p, float *tpos, float tdirc,
                                    float dist, float height )
{
    float offset[4];
    float mat[4][4];
    float tposP[4];

    ccVu0ClearVector( offset );
    offset[0] = dist;
    offset[2] = height;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixZ( mat, mat, tdirc );
    sceVu0ApplyMatrix( offset, mat, offset );
    ccTransPosW2P( tposP, tpos );
    sceVu0AddVector( p, tposP, offset );
    ccTransPosP2W( p, p );
}

// invented name: a boss's parameters
static inline ccBossParam *ccGetBossParam( ccChar *ch )
{
    return (ccBossParam *)ch->personality;
}

#endif // BOSS_H

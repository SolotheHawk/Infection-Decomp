// effect.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef EFFECT_H
#define EFFECT_H

#include "sdk/sce.h"
#include "source/particle.h"

class ccChar;
class ccEffect;
class ccLayer;
class ccEffect2;
struct ccSkillParam;
class ccEff;

class ccEffect
{   // size 0xc0
public:
    void FadeInOut( int fadeInTime, int fadeOutTime, int life );
    void MainStr();
    void InitEffect( int effectID, int sw );
    void FadeIn( int fadeInTime, int tt );
    void FadeOut( int fadeOutTime, int tt );
    void Main();
    // invented names: the effect as a ccEff, and its speed vector
    ccEff *GetEff() { return (ccEff *)effPtr; }
    void SetSpeed( float *p ) { sceVu0CopyVector( speed, p ); }
    // invented name: the character the effect follows, and where it stands now (one source line in retail at
    // every site); defined in effect.cpp, its only user
    void SetTarget( ccChar *t );

    sceVu0FVECTOR pos;                           // 0x00
    sceVu0FVECTOR offset;                        // 0x10
    sceVu0FVECTOR rot;                           // 0x20
    sceVu0FVECTOR speed;                         // 0x30
    sceVu0FVECTOR scale;                         // 0x40
    sceVu0FVECTOR posT;                          // 0x50
    unsigned char distSW : 1;                    // 0x60
    unsigned char dispSW : 1;                    // 0x60
    unsigned char pauseSW : 1;                   // 0x60
    unsigned char endFlag : 1;                   // 0x60
    unsigned char zyxFlag : 1;                   // 0x60
    int level : 4;                               // 0x60
    int param;                                   // 0x64
    int flags;                                   // 0x68
    short id;                                    // 0x6c
    short status;                                // 0x6e
    short lifeTime;                              // 0x70
    short age;                                   // 0x72
    short cnt;                                   // 0x74
    unsigned short texAnmPat;                    // 0x76
    unsigned short rotSpeed[4];                  // 0x78
    float velocity;                              // 0x80
    float transparency;                          // 0x84
    ccChar *targetPtr;                           // 0x88
    void *effPtr;                                // 0x8c
    float (*posPtr)[4];                          // 0x90
    float (*rotPtr)[4];                          // 0x94
    ccEffect *linkPtr;                           // 0x98
    ccLayer *layer;                              // 0x9c
    FreeTemp temp[4];                            // 0xa0
    unsigned int sn;                             // 0xb0
};

class ccEffectCtrl
{   // size 0x2c0
public:
    void MainStr();
    ~ccEffectCtrl();
    ccEffectCtrl( int sw );
    void Main();
    // invented name: starts effect e in the first free slot, or returns 0 (retail inlines it in ccNewEffect)
    ccEffect *NewEffect( int e );
    // invented name: the streaming pool's NewEffect; a layer goes to the slot (retail inlines it in effHitMarkStr)
    ccEffect *NewEffectStr( int e, ccLayer *lp );
    // invented name: starts effect e in the first free slot of the thunder pool, or returns 0 (retail inlines it in ccEffect::Main)
    ccEffect2 *NewEffect2( int e );

    ccEffect *eff;                              // 0x00
    ccEffect2 *eff2;                             // 0x04
    int strFlag;                                 // 0x08
    void * adrs[173];                            // 0x0c
};

inline ccEffect *ccEffectCtrl::NewEffect( int e )
{
    int i;
    ccEffect *ep;

    ep = 0;
    for ( i = 0; i < 500; i++ )
    {
        if ( !eff[i].status )
        {
            ep = &eff[i];
            ep->InitEffect( e, 0 );
            break;
        }
    }
    return ep;
}

inline ccEffect *ccEffectCtrl::NewEffectStr( int e, ccLayer *lp )
{
    ccEffect *ep;
    int i;

    ep = 0;
    for ( i = 0; i < 50; i++ )
    {
        if ( !eff[i].status )
        {
            ep = &eff[i];
            ep->InitEffect( e, 1 );
            if ( lp )
            {
                ep->layer = lp;
            }
            break;
        }
    }
    return ep;
}

class ccEffect2
{   // size 0x14
public:
    void InitEffect( int effectID );
    void Main();

    unsigned char endFlag : 1;                   // 0x00
    short id;                                    // 0x02
    short status;                                // 0x04
    short lifeTime;                              // 0x06
    short age;                                   // 0x08
    short cnt;                                   // 0x0a
    ccChar *targetPtr;                           // 0x0c
    void *effPtr;                                // 0x10
};

inline ccEffect2 *ccEffectCtrl::NewEffect2( int e )
{
    ccEffect2 *ep;
    int i;

    ep = 0;
    for ( i = 0; i < 100; i++ )
    {
        if ( !eff2[i].status )
        {
            ep = &eff2[i];
            ep->InitEffect( e );
            break;
        }
    }
    return ep;
}

struct ccEffThunderData
{   // size 0x40
    float DefaultAngle;                          // 0x00
    float RandAngle;                             // 0x04
    float DefaultScale;                          // 0x08
    float RandScale;                             // 0x0c
    int Mode;                                    // 0x10
    unsigned char EFF_SW;                        // 0x14
    sceVu0FVECTOR RndPoint;                      // 0x20
    float OffSet[4];                             // 0x30
};

struct ccEffectTbl
{   // size 0xc
    char *ccs;                                   // 0x00
    char *anm;                                   // 0x04
    int type;                                    // 0x08
};

struct ccEffTimeTbl
{   // size 0x2
    signed char time;                            // 0x00
    signed char param;                           // 0x01
};
ccEffect *effTransferRing( ccChar *t, float offZ );
ccEffect *effSmokeIce( float *p, float *r, float v, float s, int n );
ccEffect *effSmokeLeaf( float *p, float *r, float v, float s, int n );
ccEffect *effWoodFragment( float *p, float *d, float v, float r, int n, int c );
void ccThEffectStr( void *data );
ccEffect *effSkillExecCircle( ccChar *tp, float *ofst, int atr, int flag );
int effCrushEgg( float *p, int c );
ccEffect *effCure( ccChar *tp );
ccEffect *effHitMark( float *pos );
ccEffect *effAfterDrain( ccChar *target, int size );
ccEffect *effSkillExecRing( ccChar *tp, float *ofst, int atr, int flag );
int effCheckAttributeGuardEntry( ccChar *tp );
int effUseSymbol( float *p );
ccEffect *effWarpTransfer( ccChar *t );
ccEffect *effSmokeElectric( float *p, float *r, float v, float s, int n );
ccEffect *effRadiateSomething2( float *p, float *r, float v, int atr, int n );
ccEffect *effAbilityDown( ccChar *tp, int ab );
ccEffect *effPhysicalSkillHitShockWave( float *p, int atr );
void ccThEffect( void *data );
ccEffect *effSkillChargeObject( ccChar *tp, int atr, int lvl );
ccEffect *effSmmonsFragment( sceVu0FVECTOR p, sceVu0FVECTOR r, float v, int num, int atr );
ccEffect *effTransferStr( float *pos, float offZ, ccLayer *layerPtr );
void ccQuaternionToMatrix( float (*m)[4], float *q );
ccEffect *effFlareRing( float *pos, int col );
void ccThEffectStrDelete( void * );
ccEffect *effAttributeCritical( ccChar *target );
ccEffect *effStackRangeRing( float *pos, int range );
void effSkillTornadeThunderPos( float *tpos, float *offset, int level );
ccEffect *effSBLockonMark( float *p );
ccEffect *effUpheavalFragment( sceVu0FVECTOR p, sceVu0FVECTOR r, float v, int n, int atr );
ccEffect *effSanity( ccChar *tp );
ccEffect *effSummonsShockWave( float *p, int atr, int lvl );
ccEffect *effPotFragment( float *p, float *d, float v, float r, int n, int c );
ccEffect *effHitPhoton( float *pos, float *rot );
void effSkillTornadeObjPos( float *tpos, float *offset, float *v, int atr );
ccEffect *effSkillStartEffect( ccChar *tp, int atr, int sw );
ccEffect *effDrainCtrl( ccChar *ap, ccChar *bp, int type, int time, int num );
ccEffect *effSBStackNum( float *p );
ccEffect *effSummonsRing( float *p, int atr, int lvl, int sw );
ccEffect *effLevelUp( ccChar *t );
int effMagicAttackSign( ccChar *tp, int atr );
void effSkillTornadeObjectPos( float *tpos, float *v, int atr, int level );
ccEffect *effRemoveTrap( float *p, int t1, int t2 );
ccEffect *effHugeFlareRing( float *pos, int col );
void effSkillTornadeObjectPos( float *tpos, float *offset, float *v, int atr, int level );
int effCrushBarrel( float *p, int c );
ccEffect *effTCDrillMissile( float *p, float *c, int size );
ccEffect *effSkillTornadeRingsPos( float *tpos, int atr, int level );
int effDungeonEntrance( float *p, int *sw, int col );
ccEffect *effResurrect( ccChar *tp );
ccEffect *effHeal( ccChar *target, int level );
ccEffect *effSkillExecForceRing2( ccChar *tp, int atr, int flag );
ccEffect *effSkillExecForceRing( ccChar *tp, int atr, int flag );
int effDelAttributeGuardEntry( ccChar *tp );
ccEffect *effDrain( ccChar *ap, ccChar *bp, int type, int num );
ccEffect *effEggshellFragment( float *p, float *d, float v, float r, int n, int c );
void ccThEffectDelete( void * );
ccEffect *effHitMarkStr( float *pos, float *rot, ccLayer *layerPtr );
ccEffect *effSummonsElement( float *p, float ofs, float dd, int atr, int sp );
ccEffect *effDarkSmoke( float *p, float *r, float v, int n );
int effAddAttributeGuardEntry( ccChar *tp );
int effFountain( float *p, int *sw );
int effSmokeN( float *pos, float *speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out );
void effSkillTornadeThunderPos( float *tpos, int level );
ccEffect *effSmokeRock( float *p, float *r, float v, int n, int c, int  );
int effBossRoomEntrance( float *p, int *sw );
int effCrushPot( float *p, int c );
ccEffect *effMeteoFireBall2( float *p, ccChar *t, int atr );
ccEffect *effHitRing( float *pos, float *rot );
ccEffect *effBoneFragment( float *p, float *d, float v, float r, int n, int c );
ccEffect *effRadiateSomething( float *p, float *r, float v, int atr, int n );
ccEffect *effSkillStart( ccChar *tp, ccSkillParam *skp, int item, int sw );
ccEffect *ccNewEffect( int e );
ccEffect *effSkillExecSummonsCircle( ccChar *tp, float *ofst, int atr, int flag );
ccEffect *effHealSkill( ccChar *target, int id );
ccEffect *effUpheavalFlash( float *p, sceVu0FVECTOR r, float v, int n, int atr );
ccEffect *effProtect( ccChar *target, int sw, int size );
int ccEffPawSmoke( ccChar *tp, float speed );
int effSmoke( float *pos, float *speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out );
ccEffect *effSmokeSparks( float *p, float *r, float v, float s, int n );
ccEffect *effAttributeGuard( ccChar *target, ccChar *attacker );
int effOpenBox( float *pos );
ccEffect *effSkillTornadeRingsPos( float *tpos, float *offset, int atr, int level );
void effSkillBreakSE( float *pos, int attr );
int effGrowPG( ccChar *tp );
ccEffect *effVirusCrystal( float *pos );
ccEffect *effSkillStart( ccChar *tp, int id, int item, int sw );
void ccSetQuaternion( float *q, float *v, float w );
int effStatueOfGod( float *p, int *sw );
ccEffect *effSmokeSmoke( float *p, float *r, float v, float s, int n );
ccEffect *effOpenTrapBox( float *p, int bc, int sc );
ccEffect *effEvolvePG( ccChar *tp );
ccEffect *effAbilityUp( ccChar *tp, int ab );
void effSkillChargeObj( ccChar *tp, float r, int atr, int *sw, int wait );
ccEffect *effSkillTornadeRings( ccChar *tp, int atr, int level );
ccEffect *effIceRock( float *p, float *r, float v, float s, int n );
int effCrushCorpse( float *p, int c );
void effSkillTornadeSmoke( float *tpos, float *offset, int atr, int  );
int checkEffAbilityColor( int ab );
ccEffect *effTransfer( ccChar *t );
ccEffect *effSBLockon( float *p );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccEffectTbl effectTbl[173];
extern ccEffectTbl effectTbl2[4];
extern ccEffectTbl effectStrTbl[4];
extern ccParticleForceFieldParam ccpffpSmoke1;
extern ccParticleForceFieldParam ccpffpSmoke2;
extern ccParticleForceFieldParam ccpffpSmoke3;
extern ccParticleForceFieldParam ccpffpSmoke4;
extern ccParticleForceFieldParam skillTornadeSmokePFF1[4];
extern ccParticleForceFieldParam skillTornadeSmokePFF2[4];
extern ccParticleForceFieldParam skillTornadeSmokePFF3[4];
extern ccEffThunderData skillThunderEff;
extern ccEffThunderData skillThunderEff2;
extern ccEffTimeTbl tt10Tbl[8];
extern ccEffTimeTbl tt20Tbl[10];
extern ccEffTimeTbl tt30Tbl[12];
extern ccEffTimeTbl tt40Tbl[14];
extern ccEffTimeTbl *tornadeThunderTbl[16];
extern int tableAbilityUpS1[7];
extern int tableAbilityUpS2[7];
extern int tableAbilityUpS3[7];
extern int tableAbilityUpS4[7];
extern int tableAbilityDownS1[7];
extern int tableAbilityDownS2[7];
extern int tableAbilityDownS3[7];
extern ccParticleForceFieldParam hitPhotonDummyF1;
extern ccParticleForceFieldParam hitPhotonDummyF2;
extern int effDungeonEntranceColor[7];
extern int strEffectStopFlag;
extern ccLayer *effSBL;
class ccClutChunk;
extern ccClutChunk *hitMarkStrClut;
extern ccClutChunk *hitRingStrClut1;
extern ccClutChunk *hitRingStrClut2;
extern ccChar *effAttributeGuardEntry[20];
extern ccParticleForceField ccpfSmoke1;
extern ccParticleForceField ccpfSmoke2;
extern ccParticleForceField ccpfSmoke3;
extern ccParticleForceField ccpfSmoke4;
extern ccParticleGenerator ccpgSmoke;
extern ccParticleGenerator ccpgPawSmoke;
extern ccParticleGenerator hitPhotonDummyG;
extern ccParticleGenerator hitPhotonDummyStrG;

#endif // EFFECT_H

// particle.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef PARTICLE_H
#define PARTICLE_H

#include "sdk/sce.h"

struct ccParticleGeneratorParam;
struct ccParticleForceFieldParam;
class ccParticleGenerator;
class ccParticleForceField;
class ccLayer;
class ccChar;
class ccParticle;
class ccConditionEffect;

class ccParticleGenerator
{   // size 0x100
public:
    void ParticleKill();
    void Main();
    ~ccParticleGenerator();
    void ParticleDelete();
    ccParticleGenerator( ccParticleGeneratorParam *p, ccParticleForceFieldParam *f1, ccParticleForceFieldParam *f2, ccParticleForceFieldParam *f3, ccParticleForceFieldParam *f4 );
    void *Generate();
    // invented name: ties the generator to a position (retail inlines it in kyviaCore::ActionStart)
    void SyncPos( float *p ) { syncPosType = 0; syncPos = p; }
    // invented name: ties the generator to a rotation (retail inlines it in ccBossEffBlazeMissile::ccBossEffBlazeMissile)
    void SyncRot( float *r ) { syncRot = r; }
    // invented name: pauses or resumes the generator (retail inlines it in ccBossKyvia04::SwitchGateON/OFF)
    void SetPause( int f ) { pauseFlag = f; }
    // invented name: sets the distance switch (retail inlines it in ccBossKyvia04::InitWallGpStart)
    void SetDistSW( int f ) { distSW = f; }
    // invented name: sets the generator's sync switch, as SetDistSW does the distance one (retail inlines it in
    // ccDarkBallElement's constructor, loading the generator before the value)
    void SetGSync( int f ) { gSyncFlag = f; }
    // invented name: places the generator (retail inlines it in effect2's elements, working out the position
    // argument before it loads the generator)
    void SetPos( float *p ) { sceVu0CopyVector( pos, p ); }

    ccParticleGeneratorParam *param;             // 0x00
    unsigned char distSW : 1;                    // 0x04
    unsigned char gSyncFlag : 1;                 // 0x04
    unsigned char pSyncFlag : 1;                 // 0x04
    unsigned char pStopFlag : 1;                 // 0x04
    unsigned char syncPosType : 1;               // 0x04
    unsigned char syncPosType2 : 1;              // 0x04
    int strFlag : 2;                             // 0x04
    unsigned char pauseFlag : 1;                 // 0x05
    short pCnt;                                  // 0x06
    short gAge;                                  // 0x08
    short gLife;                                 // 0x0a
    short pLife;                                 // 0x0c
    short pNum;                                  // 0x0e
    short regularlyOfst;                         // 0x10
    float *syncRot;                              // 0x14
    float *syncPos;                              // 0x18
    float *syncPos2;                              // 0x1c
    int *syncSW;                                 // 0x20
    float gRate;                                 // 0x24
    float gRateCnt;                              // 0x28
    short pTexMod;                               // 0x2c
    ccParticleGenerator *next;                   // 0x30
    ccParticleForceField * ff[4];                // 0x34
    ccLayer *layer;                              // 0x44
    sceVu0FVECTOR rot;                           // 0x50
    float pos[4];                                // 0x60
    float pos2[4];                               // 0x70
    float offset[4];                             // 0x80
    float offset2[4];                            // 0x90
    float velocity[4];                           // 0xa0
    float mat[4][4];                             // 0xb0
    char killFlag;                               // 0xf0
    char endFlag;                                // 0xf1
    unsigned int sn;                             // 0xf4
};

struct ccParticleForceFieldParam
{   // size 0x20
    unsigned char calcType : 1;                  // 0x00
    unsigned char fieldType;                     // 0x01
    unsigned char forceType;                     // 0x02
    unsigned short rotate;                       // 0x04
    float radius;                                // 0x08
    sceVu0FVECTOR force;                         // 0x10
};

class ccParticle
{   // size 0xb0
public:
    void Setup( ccParticleGenerator *genPtr, int pTex, int patNum, int distCheck );
    void MainStr();
    void Main();
    // invented names: take the table's style and animation type (retail inlines them in Setup)
    void SetStyle( char s )
    {
        style = s;
        endFlag = 0;
        fadeFlag = 0;
    }
    void SetAnmType( char a ) { anmType = a; }

    int style : 3;                               // 0x00
    unsigned char distSW : 1;                    // 0x00
    unsigned char dispSW : 1;                    // 0x00
    unsigned char endFlag : 1;                   // 0x00
    unsigned char killFlag : 1;                  // 0x00
    unsigned char syncFlag : 1;                  // 0x00
    int fadeFlag : 4;                            // 0x00
    int anmType : 4;                             // 0x00
    int strFlag : 4;                             // 0x00
    ccParticleGenerator *gene;                   // 0x04
    void *pChar;                                 // 0x08
    ccLayer *layer;                              // 0x0c
    unsigned int sn;                             // 0x10
    unsigned short anmPat;                       // 0x14
    short texID;                                 // 0x16
    sceVu0FVECTOR pos;                           // 0x20
    float rot[4];                                // 0x30
    float offset[4];                             // 0x40
    float dirc[4];                               // 0x50
    float scale[4];                              // 0x60
    float velocity[4];                           // 0x70
    float transparency;                          // 0x80
    float speed;                                 // 0x84
    float size;                                  // 0x88
    float temp;                                  // 0x8c
    short color;                                 // 0x90
    short fadeInD;                               // 0x92
    short fadeOutD;                              // 0x94
    short lifeTime;                              // 0x96
    short age;                                   // 0x98
    short cnt;                                   // 0x9a
    unsigned short rotate[4];                    // 0x9c
    short ofstD;                                 // 0xa4
    short ofstR;                                 // 0xa6
};

class ccConditionEffect
{   // size 0x20
public:
    ~ccConditionEffect();
    ccConditionEffect( ccChar *cp, int num );

    ccParticleGenerator * gene[5];               // 0x00
    void *eff;                                   // 0x14
    unsigned int effSN;                          // 0x18
    int now;                                     // 0x1c
};

class ccParticleForceField
{   // size 0x30
public:
    // inline constructor (retail has no out-of-line copy): kyviaCore's constructor stores the param first
    ccParticleForceField() { param = 0; }
    // invented form: retail stores the parameter pointer straight into the new field
    ccParticleForceField( ccParticleForceFieldParam *p ) { param = p; }
    int Calc( void *p );

    ccParticleForceFieldParam *param;            // 0x00
    sceVu0FVECTOR pos;                           // 0x10
    float scale[4];                              // 0x20
};

class ccParticleCtrl
{   // size 0x18
public:
    ~ccParticleCtrl();
    void InitParticleCtrl( int sw );
    void FreeParticleCtrl();
    void DelGenerator( ccParticleGenerator *p );
    ccParticle *GenerateParticle();
    void Main();
    ccParticleCtrl( int n );
    // invented name: appends a generator to the list (retail inlines it in ccParticleCtrlAddGenerator)
    void AddGenerator( ccParticleGenerator *gp )
    {
        gp->next = 0;
        if ( !gTop )
        {
            gTop = gp;
        }
        if ( gTail )
        {
            gTail->next = gp;
        }
        gTail = gp;
        gNum++;
    }
    // invented name: whether the generator is in the list (retail inlines it in ccCheckParticleGenerator)
    int HasGenerator( ccParticleGenerator *gp )
    {
        ccParticleGenerator *g;

        if ( !gTop || !gp )
        {
            return 0;
        }
        for ( g = gTop; g; g = g->next )
        {
            if ( g == gp )
            {
                return 1;
            }
        }
        return 0;
    }

    ccParticleGenerator *gTop;                   // 0x00
    ccParticleGenerator *gTail;                  // 0x04
    ccParticle *pWork;                           // 0x08
    short gNum;                                  // 0x0c
    short pNum;                                  // 0x0e
    short pMax;                                  // 0x10
    short strFlag;                               // 0x12
    int particleSearch;                          // 0x14
};

struct ccParticleGeneratorParam
{   // size 0x38
    unsigned short gType : 4;                    // 0x00
    unsigned short rType : 4;                    // 0x00
    unsigned short dType : 4;                    // 0x00
    unsigned char gSync : 1;                     // 0x01
    unsigned char pSync : 1;                     // 0x01
    unsigned char pRotRnd : 1;                   // 0x01
    unsigned short pPatRnd : 4;                  // 0x02
    short gLife;                                 // 0x04
    float gRadius;                               // 0x08
    short pLife;                                 // 0x0c
    short pTex;                                  // 0x0e
    short pDirc;                                 // 0x10
    short pRange;                                // 0x12
    float pIV;                                   // 0x14
    float pGenRate;                              // 0x18
    float gRadiusRR;                             // 0x1c
    float pLifeRR;                               // 0x20
    float pIVRR;                                 // 0x24
    short pDircRR;                               // 0x28
    short pRangeRR;                              // 0x2a
    short pFadeIn;                               // 0x2c
    short pFadeOut;                              // 0x2e
    short ffNum[4];                              // 0x30
};

struct ccParticleEffectParam
{   // size 0x20
    short sync[4];                               // 0x00
    short geneNum[4];                            // 0x08
    float offset[4];                             // 0x10
};

union FreeTemp
{   // size 0x4
    float f;                                     // 0x00
    int i;                                       // 0x00
    short s[2];                                  // 0x00
    char c[4];                                   // 0x00
};

struct P_CCS
{   // size 0x8
    char *ccs;                                   // 0x00
    char *anm;                                   // 0x04
};

struct ccParticleParam
{   // size 0x2
    unsigned short style : 4;                    // 0x00
    unsigned short anm : 4;                      // 0x00
    unsigned short pat : 8;                      // 0x00
};
void deleteConditionEffect( ccConditionEffect *ep );
void ccParticleCtrlAddGenerator( ccParticleGenerator *gp );
void *ccParticleAdrs( int t );
void ccParticleAttributeCritical( ccChar *target );
void ccParticleAttributeGuard( ccChar *target, ccChar *attacker );
ccParticle *ccParticleSetup( int t, float *p, int life, int pat, ccParticleGenerator *gp );
void ccParticleNoDamage( ccChar *target );
ccParticle *ccParticleCtrlGenerateParticle();
void ccParticleHitMark( float *pos );
void startParticleEffect2( float (*s)[4], float (*e)[4], int num, int *sw );
void killConditionEffect( ccConditionEffect *ep );
void ccParticleCtrlParticleCountUp();
void ccParticleDying( ccChar *target );
void ccThParticleStrDelete( void * );
void ccParticleExplode( float *pos, float *speed, float scale, int type );
void startParticleGenerator( ccParticleGenerator *gp );
void ccParticleCritical( ccChar *target );
void startParticleEffect( ccChar *cp, int num );
void ccParticleHeal( ccChar *target, int  );
void ccThParticle( void *data );
int ccCheckParticleGenerator( ccParticleGenerator *gp );
ccConditionEffect *setConditionEffect( ccChar *cp );
void ccThParticleDelete( void * );

// parameter tables retail's code reaches (defined in the data section, owner not yet identified)
extern ccParticleParam particleTbl[];
extern ccParticleGeneratorParam particleGeneratorTbl[];
extern ccParticleForceFieldParam particleForceFieldTbl[];
extern ccParticleEffectParam particleEffectTbl[];
extern P_CCS particleCcsAnmTbl[];

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern float Polyhedron82Table[42][4];
extern ccParticle particles[2000];
extern ccParticle particlesStr[150];
extern void *particleCcsAdrs[245];

#endif // PARTICLE_H

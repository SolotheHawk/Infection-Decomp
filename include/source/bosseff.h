// bosseff.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSSEFF_H
#define BOSSEFF_H

#include "source/boss.h"
#include "sdk/sce.h"
#include "system/libcc3d.h"
#include "source/particle.h"
#include "system/libccs2.h"

class ccBossCam;
class ccIBossEff;
class ccBossEffCinemaFade;
class ccLayer;
class ccBufferSampling;
struct CinemaDataSet;
struct CINEMASKILLNAME_T;
class ccScFade;
class ccMask;
class ccEff;
class ccAnm;
class ccClump;
class ccStream;
struct CONNECTION_T;
class ccParticleGenerator;
struct LASER_T;
class ccBossEffLaserRain;
class ccObj;
class ccOmniLight;
struct NEEDLESHOT_T;
class ccEffChunk;
class ccClutChunk;
struct PHOTON_T;
struct TOWER_T;
struct ThunderData;
class ccBossEffThunder2;
struct THUNDER_T;
class ccChar;
struct STAR_T;
class ccBossEffStarDustFlash;
class ccBossEffLaserRain2;
struct FOTON_T;
class ccBossBlur;
class ccEffSamonRing;
struct ENERGY_T;
struct NEEDLE_T;
class ccEffObj;
struct METEO_T;
struct HeDataSet;

class ccIBossEff
{   // size 0x10
public:
    static ccBossCam *cmn_bossCam;

    unsigned char m_bEnabled;                    // 0x00
    int m_actCount;                              // 0x04
    int m_actProccess;                           // 0x08

    ccIBossEff() { m_bEnabled = 0; m_actProccess = 0; m_actCount = 0; }
    virtual void Draw() = 0;
    virtual ~ccIBossEff() {}
};

class ccBossBlur
{   // size 0x30
public:
    void Main();

    ccLayer *m_defLayer;                         // 0x00
    ccLayer *m_setLayer;                         // 0x04
    ccBufferSampling *m_bs;                      // 0x08
    float m_scale;                               // 0x0c
    float m_endScale;                            // 0x10
    float m_rot;                                 // 0x14
    float m_endRot;                              // 0x18
    unsigned int m_abgr;                         // 0x1c
    unsigned int m_endAbgr;                      // 0x20
    int m_enabled;                               // 0x24
    int m_exit;                                  // 0x28
    void (*m_func)(float *, float *, unsigned int *); // 0x2c

    // invented: retail's ccBossEffManager destructor expands it (defined in bosseff.cpp)
    ~ccBossBlur();
};
// invented names: the blur's switch-on, parameter callback, color and scale
static inline void ccStartBossBlur( ccBossBlur *blur )
{
    blur->m_enabled = 1;
    blur->m_exit = 0;
}

static inline void ccSetBossBlurFunc( ccBossBlur *blur,
                                      void (*func)( float *, float *,
                                                    unsigned int * ) )
{
    blur->m_func = func;
}

static inline void ccSetBossBlurColor( ccBossBlur *blur, unsigned int abgr )
{
    blur->m_abgr = abgr;
}

static inline void ccSetBossBlurScale( ccBossBlur *blur, float scale )
{
    blur->m_scale = scale;
}

// invented name: lets the blur finish from where it is
static inline void ccEndBossBlur( ccBossBlur *blur )
{
    blur->m_enabled = 0;
    blur->m_endScale = blur->m_scale;
    blur->m_endRot = blur->m_rot;
    blur->m_endAbgr = blur->m_abgr;
}

class ccBossEffManager
{   // size 0x1038
public:
    ccBossEffManager();
    void Draw();
    unsigned char IsValidAdrs( ccIBossEff *eff );
    unsigned char IsEnabledEffect( ccIBossEff *eff );
    void OnCinemaMode( int skillID );
    void Init();
    void Release();
    void OffCinemaMode();
    ~ccBossEffManager();
    void DeleteAllEffects();

    ccBossEffCinemaFade *m_cinema;               // 0x00
    ccBossBlur m_blur;                           // 0x04
    ccIBossEff * m_effTbl[1024];                 // 0x34
    unsigned char m_bInitialized;                // 0x1034
};

class ccBossEffCinemaFade : public ccIBossEff
{   // size 0x60
public:
    virtual void Draw();
    virtual ~ccBossEffCinemaFade();
    ccBossEffCinemaFade( CinemaDataSet *Data );
    void CinemaOff();
    void SetupSkillName( CINEMASKILLNAME_T *c );
    void Init( CinemaDataSet * );
    void CinemaOn( int skillID );
    void Clear();

    int CineMode;                                // 0x10
    ccLayer *m_layer;                            // 0x14
    ccScFade *scfade;                            // 0x18
    ccMask *m_name;                              // 0x1c
    CINEMASKILLNAME_T *m_cinemaName;             // 0x20
    float m_texTransparency;                     // 0x24
    int m_drawNameFlag;                          // 0x28
    CinemaDataSet CinemaData;                    // 0x2c
    CinemaDataSet NowCinemaData;                 // 0x3c
    CinemaDataSet tempDat;                       // 0x4c
    int CinemaHight;                             // 0x5c
};

class ccBossEffEnergySprash : public ccIBossEff
{   // size 0x3050
public:

    struct ELEMENT_T
    {   // size 0x30
        float pos[4];                                // 0x00
        float velocity[4];                           // 0x10
        float scale;                                 // 0x20
        float transparency;                          // 0x24
        int life;                                    // 0x28
        int status;                                  // 0x2c
    };
    ccEff *m_eff;                                // 0x10
    sceVu0FVECTOR m_genPos;                      // 0x20
    float m_genDirc[4];                          // 0x30
    int m_genRate;                               // 0x40
    int m_life;                                  // 0x44
    ELEMENT_T m_elmTbl[256] __attribute__( ( aligned( 16 ) ) ); // 0x50
};

class ccBossEffMeteo2 : public ccIBossEff
{   // size 0xa0
public:
    virtual void Draw();
    virtual ~ccBossEffMeteo2();
    void Init( float *sp, float *ep, float v, int (*cbFunc)(float *), float accel );
    void Move();

    int (*m_cbFunc)(float *);                    // 0x10
    ccAnm *m_anmFire;                            // 0x14
    ccClump *m_cmpLight;                         // 0x18
    ccStream *m_ccsc;                            // 0x1c
    float m_pos[4];                              // 0x20
    float m_sp[4];                               // 0x30
    float m_ep[4];                               // 0x40
    float m_endHeight;                           // 0x50
    sceVu0FVECTOR m_velocity;                    // 0x60
    float m_accel[4];                            // 0x70
    float m_dirc[4];                             // 0x80
    int m_endFlag;                               // 0x90
    float m_rotLight;                            // 0x94
};

class ccBossEffThunder3 : public ccIBossEff
{   // size 0x110
public:

    struct CONNECTION_T
    {   // size 0x10
        float pos[4];                                // 0x00
    };
    virtual void Draw();
    virtual ~ccBossEffThunder3();
    ccBossEffThunder3( float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int type );

    sceVu0FVECTOR m_pos;                         // 0x10
    sceVu0FVECTOR m_sp;                          // 0x20
    sceVu0FVECTOR m_ep;                          // 0x30
    float (*m_spSync)[4];                        // 0x40
    float (*m_epSync)[4];                        // 0x44
    float m_transparency;                        // 0x48
    float m_scale;                               // 0x4c
    int m_anmIndex;                              // 0x50
    int m_actProccess;                           // 0x54
    int m_tblNum;                                // 0x58
    int m_life;                                  // 0x5c
    ccClump m_thunder;                           // 0x60
    CONNECTION_T *m_coTbl;                       // 0x100
};

class ccBossEffLightningMissile : public ccIBossEff
{   // size 0xf0
public:
    virtual void Draw();
    virtual ~ccBossEffLightningMissile();
    ccBossEffLightningMissile( float (*vec)[4], int ModelFlg, int (*func)(float *, int), ccBossCam *Cam );
    void Spline();

    float Pos[4];                                // 0x10
    float Rot[4];                                // 0x20
    float Scale[4];                              // 0x30
    float offset[4];                             // 0x40
    float Vec1[4];                               // 0x50
    float Vec2[4];                               // 0x60
    float Vec3[4];                               // 0x70
    float Vec4[4];                               // 0x80
    ccBossCam *bossCam;                          // 0x90
    ccParticleGenerator *Pgp;                    // 0x94
    ccParticleGenerator *Pgp2;                   // 0x98
    ccParticleGenerator *Pgp3;                   // 0x9c
    int (*m_cbFunc)(float *, int);               // 0xa0
    sceVu0FVECTOR QuakeVector;                   // 0xb0
    float t;                                     // 0xc0
    unsigned char EnyFlg;                        // 0xc4
    int Flg;                                     // 0xc8
    int *FlgP;                                   // 0xcc
    int Enyint;                                  // 0xd0
    float Transparency;                          // 0xd4
    int NO;                                      // 0xd8
    ccStream *Effccsc;                           // 0xdc
    ccClump *EffCmp;                             // 0xe0
    ccClump *EffEobj;                            // 0xe4
    ccAnm *EffAnm;                               // 0xe8
};

class ccBossEffExplode : public ccIBossEff
{   // size 0x50
public:
    virtual void Draw();
    virtual ~ccBossEffExplode();
    ccBossEffExplode( float *p );

    ccAnm *anm;                                  // 0x10
    ccClump *cmpDome;                            // 0x14
    sceVu0FVECTOR pos;                           // 0x20
    float scale[4];                              // 0x30
    float transparency;                          // 0x40
};

class ccBossEffTransEffect : public ccIBossEff
{   // size 0x30
public:
    sceVu0FVECTOR m_pos;                         // 0x10
    int m_actCount;                              // 0x20
};

struct TOWER_T
{   // size 0xe0
    ccClump tower;                               // 0x00
    float pos[4];                                // 0xa0
    float scale[4];                              // 0xb0
    float dirc[4];                               // 0xc0
    float transparency;                          // 0xd0
    int interval;                                // 0xd4
    int status;                                  // 0xd8
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccBossEffMeteoriteMissile : public ccIBossEff
{   // size 0x280
public:
    virtual void Draw();
    virtual ~ccBossEffMeteoriteMissile();
    void Spline( float *Pos, float *Vec1, float *Vec2, float *Vec3, float *Vec4, float t );
    ccBossEffMeteoriteMissile( float (*POS)[4], float range, int IN, int OUT, int (*func)(float *), ccBossCam *Cam );

    float Pos[4];                                // 0x10
    float Rot[4];                                // 0x20
    float Scale[4];                              // 0x30
    float offset[4];                             // 0x40
    float (*Start)[4];                           // 0x50
    float (*Pos2)[4];                            // 0x54
    float (*Pos3)[4];                            // 0x58
    float (*End)[4];                             // 0x5c
    float (*NowPos)[4];                          // 0x60
    sceVu0FVECTOR VecCenter;                     // 0x70
    float Renge;                                 // 0x80
    int INnum;                                   // 0x84
    int OUTnum;                                  // 0x88
    ccBossCam *bossCam;                          // 0x8c
    ccParticleGenerator *Pgp;                    // 0x90
    ccParticleGenerator * Pgptemp[30];           // 0x94
    ccParticleGenerator * Pgptemp2[30];          // 0x10c
    ccParticleGenerator * Pgptemp3[30];          // 0x184
    ccParticleGenerator *Pgp2;                   // 0x1fc
    ccParticleForceField FF;                     // 0x200
    int (*m_cbFunc)(float *);                    // 0x230
    sceVu0FVECTOR QuakeVector;                   // 0x240
    float *t;                                    // 0x250
    float *Time;                                 // 0x254
    unsigned char *EnyFlg;                       // 0x258
    int Flg;                                     // 0x25c
    int *FlgP;                                   // 0x260
    int *Enyint;                                 // 0x264
    float Transparency;                          // 0x268
    int NO;                                      // 0x26c
    ccStream *Effccsc;                           // 0x270
    ccClump *EffCmp;                             // 0x274
    ccClump *EffEobj;                            // 0x278
    ccAnm *EffAnm;                               // 0x27c
};

class ccBossEffLaserRain : public ccIBossEff
{   // size 0x6240
public:

    struct LASER_T
    {   // size 0x310

        struct CONNECTION_T
        {   // size 0x20
            sceVu0FVECTOR pos;                           // 0x00
            float transparency;                          // 0x10
            int coStatus;                                // 0x14
        };
        CONNECTION_T co[16];                         // 0x00
        sceVu0FVECTOR sp;                            // 0x200
        sceVu0FVECTOR ep;                            // 0x210
        sceVu0FVECTOR velocity;                      // 0x220
        sceVu0FVECTOR dirc;                          // 0x230
        sceVu0FMATRIX coMat;                         // 0x240
        sceVu0FMATRIX headMat;                       // 0x280
        sceVu0FMATRIX headMat2;                      // 0x2c0
        int status;                                  // 0x300
        int interval;                                // 0x304
    };
    virtual void Draw();
    virtual ~ccBossEffLaserRain();
    void _LaserHit( ccBossEffLaserRain::LASER_T * );
    ccBossEffLaserRain( float *tpos );
    void _Init( ccBossEffLaserRain::LASER_T * );
    void _Entry( int num );

    ccObj *m_laserWhite;                         // 0x10
    ccObj *m_laserBlue;                          // 0x14
    ccAnm *m_anmHead;                            // 0x18
    ccClump *m_cmpHead;                          // 0x1c
    int m_actCount;                              // 0x20
    sceVu0FVECTOR m_targetPos;                   // 0x30
    LASER_T m_laserTbl[32];                      // 0x40
};

struct SPIKE_T
{   // size 0xe0
    ccClump spike;                               // 0x00
    float transparency;                          // 0xa0
    sceVu0FVECTOR velocity;                      // 0xb0
    float pos[4];                                // 0xc0
    int status;                                  // 0xd0
    int interval;                                // 0xd4
    float rot;                                   // 0xd8
};

class ccEffSamonRing : public ccIBossEff
{   // size 0x80
public:
    virtual void Draw();
    virtual ~ccEffSamonRing();
    void BurstTransparency( float trans );
    void SetPosRot( float *pos, float *rot );
    void BurstScale( float *scale );
    ccEffSamonRing( float *VP, float *VR, float *VS, int Mode );
    void SetModel( int Mode );
    // invented name: marks the ring as an enemy's
    void SetEnemy( int f ) { EnyFlg = f; }

    float Pos[4];                                // 0x10
    float Rot[4];                                // 0x20
    float Scale[4];                              // 0x30
    float Spoint[4];                             // 0x40
    char *CMPSTR;                                // 0x50
    char *CLUTSTR;                               // 0x54
    char *CLUT;                                  // 0x58
    char *CCSSTR;                                // 0x5c
    unsigned char EnyFlg;                        // 0x60
    int Flg;                                     // 0x64
    int *FlgP;                                   // 0x68
    float Transparency;                          // 0x6c
    float Tpoint;                                // 0x70
    ccStream *Effccsc;                           // 0x74
    ccClump *EffCmp;                             // 0x78
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccBossEffIceBreak : public ccIBossEff
{   // size 0x40
public:
    virtual void Draw();
    virtual ~ccBossEffIceBreak();
    ccBossEffIceBreak( float *tPos, float scale );

    ccClump *m_cmpIce;                           // 0x10
    int m_count;                                 // 0x14
    int m_proccess;                              // 0x18
    float m_scale;                               // 0x1c
    sceVu0FVECTOR m_tPos;                        // 0x20
    float m_transparency;                        // 0x30
    ccParticleGenerator *m_gp;                   // 0x34
};

struct METEO_T
{   // size 0xc0
    char enabled;                                // 0x00
    int interval;                                // 0x04
    ccBossEffMeteo2 meteo;                       // 0x10
    char bSEOn;                                  // 0xb0
    short pad;                                   // 0xb2 (named so in the retail debug info)
};

class ccBossEffLight : public ccIBossEff
{   // size 0xc0
public:
    virtual void Draw();
    virtual ~ccBossEffLight();
    ccBossEffLight( float *vec, int setmode, int settime, int setdelay );

    float Pos[4];                                // 0x10
    float Rot[4];                                // 0x20
    float Scale[4];                              // 0x30
    float offset[4];                             // 0x40
    float Lpos[4];                               // 0x50
    float Lrot[4];                               // 0x60
    float Vec[4];                                // 0x70
    float CamRot[4];                             // 0x80
    unsigned char EnyFlg;                        // 0x90
    int Enyint;                                  // 0x94
    float Enyfloat;                              // 0x98
    ccOmniLight *light;                          // 0x9c
    ccOmniLight *light2;                         // 0xa0
    ccOmniLight *light3;                         // 0xa4
    int Time;                                    // 0xa8
    int count;                                   // 0xac
    int count2;                                  // 0xb0
    int Delay;                                   // 0xb4
    int Mode;                                    // 0xb8
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccBossEffMeteo : public ccIBossEff
{   // size 0x70
public:
    float Pos[4];                                // 0x10
    float Vec1[4];                               // 0x20
    float Vec2[4];                               // 0x30
    float Vec3[4];                               // 0x40
    float Vec4[4];                               // 0x50
    ccParticleGenerator *Pgp;                    // 0x60
    float t;                                     // 0x64
    int (*m_cbFunc)(float *);                    // 0x68
    ccClump *m_mdl;                              // 0x6c
};

class ccBossEffNeedleShot : public ccIBossEff
{   // size 0x18
public:
    NEEDLESHOT_T *needle;                        // 0x10
    int needleNum;                               // 0x14
};

class ccBossEffThunder2 : public ccIBossEff
{   // size 0x230
public:

    struct CONNECTION_T
    {   // size 0x30
        ccEff *thunder;                              // 0x00
        ccClump *bow;                                // 0x04
        sceVu0FVECTOR pos;                           // 0x10
        int index;                                   // 0x20
    };
    virtual void Draw();
    virtual ~ccBossEffThunder2();
    ccBossEffThunder2( float *pos, float , int type );
    int Shock();

    ccEffChunk *m_eChunk;                        // 0x10
    ccClutChunk *m_eClut;                        // 0x14
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_eTransparency;                       // 0x30
    float m_eScale;                              // 0x34
    int m_actProccess;                           // 0x38
    int m_actCount;                              // 0x3c
    int m_anmIndex;                              // 0x40
    int m_bShock;                                // 0x44
    CONNECTION_T m_connection[10];               // 0x50
};

class ccBossEffDead : public ccIBossEff
{   // size 0x60
public:
    ccBossEffDead( float *pos, float *ran, int time );
    virtual void Draw();
    virtual ~ccBossEffDead();

    ccParticleGenerator *Pgp;                    // 0x10
    ccParticleGenerator *Pgp2;                   // 0x14
    ccParticleGenerator *Pgp3;                   // 0x18
    ccParticleGenerator *Pgp4;                   // 0x1c
    ccParticleGenerator *Pgp5;                   // 0x20
    sceVu0FVECTOR Pos;                           // 0x30
    float Ran[4];                                // 0x40
    float Time;                                  // 0x50
    int EffStep;                                 // 0x54
    int EffCount;                                // 0x58
};

class ccBossEffPhotonShot : public ccIBossEff
{   // size 0x160
public:
    // retail has no vtable for it: it is only ever a member of PHOTON_T, never constructed
    virtual void Draw();
    float m_pos[4];                              // 0x10
    float m_tpos[4];                             // 0x20
    float m_velocity[4];                         // 0x30
    ccAnm m_photon;                              // 0x40
    ccParticleGenerator *m_gp;                   // 0x150
    float m_scale;                               // 0x154
    float m_length;                              // 0x158
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct PHOTON_T
{   // size 0x170
    ccBossEffPhotonShot photon;                  // 0x00
    int interval;                                // 0x160
    int status;                                  // 0x164
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccBossEffPhotonRain : public ccIBossEff
{   // size 0x18
public:
    PHOTON_T *m_photonTbl;                       // 0x10
    int m_tblNum;                                // 0x14
};

class ccBossEffRockTower : public ccIBossEff
{   // size 0x40
public:

    struct TOWER_T
    {   // size 0xe0
        TOWER_T();
        ~TOWER_T();

        ccClump tower;                               // 0x00
        float pos[4];                                // 0xa0
        float scale[4];                              // 0xb0
        float dirc[4];                               // 0xc0
        float transparency;                          // 0xd0
        int interval;                                // 0xd4
        int status;                                  // 0xd8
    } __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout
    virtual void Draw();
    virtual ~ccBossEffRockTower();
    ccBossEffRockTower( float *pos, int num );

    TOWER_T *m_towerTbl;                         // 0x10
    int m_actCount;                              // 0x14
    int m_actProccess;                           // 0x18
    int m_tblNum;                                // 0x1c
    float m_camView[4];                          // 0x20
    float m_camShakeWidth[4];                    // 0x30
};

class ccBossEffPhantom : public ccIBossEff
{   // size 0x4f0
public:

    struct ELEMENT_T
    {   // size 0x50
        ccParticleGenerator *gp;                     // 0x00
        sceVu0FVECTOR pos;                           // 0x10
        float basePos[4];                            // 0x20
        float velocity[4];                           // 0x30
        int status;                                  // 0x40
        float rot;                                   // 0x44
        int interval;                                // 0x48
        int colorIndex;                              // 0x4c
    };
    virtual void Draw();
    virtual ~ccBossEffPhantom();
    ccBossEffPhantom( float *pos, float dirc );
    void InitRadiateParam();
    void ChangePtclGenerator();
    void InitFall( ELEMENT_T *tbl ); // invented: loop of Draw case 4, no locals recorded

    ccEff *m_corona;                             // 0x10
    ELEMENT_T m_elements[14];                    // 0x20
    float m_scale;                               // 0x480
    float m_radius;                              // 0x484
    sceVu0FVECTOR m_pos;                         // 0x490
    float m_posP[4];                             // 0x4a0
    float m_camPos[4];                           // 0x4b0
    float m_basePos[4];                          // 0x4c0
    int m_actProccess;                           // 0x4d0
    int m_actCount;                              // 0x4d4
    float ELEMENT_RADIUS;                        // 0x4d8
    int m_radiateTime;                           // 0x4dc
    int m_firstExplodeFlag;                      // 0x4e0
    float m_camDirc;                             // 0x4e4
};

struct BIRST_T
{   // size 0x20
    sceVu0FVECTOR pos;                           // 0x00
    int enabled;                                 // 0x10
};

class ccBossEffTraceLaser : public ccIBossEff
{   // size 0x150
public:
    ccClump *m_laser;                            // 0x10
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_posE[4];                             // 0x30
    float m_transparency;                        // 0x40
    float m_laserRot;                            // 0x44
    int m_actCount;                              // 0x48
    int m_enabled;                               // 0x4c
    BIRST_T m_birstTbl[8];                       // 0x50
};

struct LAY_T
{   // size 0x20
    float dirc[4];                               // 0x00
    float alpha;                                 // 0x10
    int status;                                  // 0x14
    int count;                                   // 0x18
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccBossEffTransform : public ccIBossEff
{   // size 0x140
public:
    virtual void Draw();
    virtual ~ccBossEffTransform();
    ccBossEffTransform( float *pos );
    void EntryLay( int n );

    ccParticleGenerator *m_gp;                   // 0x10
    ccClump *m_cmpLay;                           // 0x14
    sceVu0FVECTOR m_pos;                         // 0x20
    int m_count;                                 // 0x30
    int m_proccess;                              // 0x34
    LAY_T m_layTbl[8] __attribute__( ( aligned( 16 ) ) ); // 0x40
};

class ccBossEffEnergyGrow2 : public ccIBossEff
{   // size 0x50
public:
    virtual void Draw();
    virtual ~ccBossEffEnergyGrow2();
    ccBossEffEnergyGrow2( float *pos );

    ccAnm *m_shock;                              // 0x10
    ccEff *m_effPhoton;                          // 0x14
    ccEff *m_effPhotonW;                         // 0x18
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_dirc[4];                             // 0x30
    float m_scale;                               // 0x40
    float m_transparency;                        // 0x44
    int m_actCount;                              // 0x48
    int m_actProccess;                           // 0x4c
};

struct ThunderData
{   // size 0x40
    float DefaultAngle;                          // 0x00
    float RandAngle;                             // 0x04
    int DefaultScale;                            // 0x08
    int RandScale;                               // 0x0c
    int Mode;                                    // 0x10
    unsigned char EFF_SW;                        // 0x14
    sceVu0FVECTOR RndPoint;                      // 0x20
    float OffSet[4];                             // 0x30
};

class ccBossEffThunderbolt : public ccIBossEff
{   // size 0x110
public:
    virtual void Draw();
    virtual ~ccBossEffThunderbolt();
    void SetBreakPoint();
    ccBossEffThunderbolt( float *vec, int SetTime, int Ran, short num, ThunderData *dat );
    void UnitPoint();

    float CenterPos[4];                          // 0x10
    float TopPos[4];                             // 0x20
    float (*Spot)[4];                            // 0x30
    float (*Pos)[4];                             // 0x34
    float (*Scale)[4];                           // 0x38
    int TopRange;                                // 0x3c
    int BottomRange;                             // 0x40
    int Thunder_Mode;                            // 0x44
    short Num;                                   // 0x48
    unsigned char flg;                           // 0x4a
    unsigned char flg2;                          // 0x4b
    short *BreakPoint;                           // 0x4c
    int hoge;                                    // 0x50
    ThunderData DefaultData;                     // 0x60
    float DefaultAngle;                          // 0xa0
    float RandAngle;                             // 0xa4
    int DefaultScale;                            // 0xa8
    int RandScale;                               // 0xac
    float RndPoint[4];                           // 0xb0
    float SpMat[4][4];                           // 0xc0
    ccStream *Effccsc;                           // 0x100
    ccClump *EffCmp;                             // 0x104
    int Time;                                    // 0x108
    unsigned char EndFlg;                        // 0x10c
};

class ccBossEffThunderStorm : public ccIBossEff
{   // size 0x40
public:

    struct THUNDER_T
    {   // size 0xc
        ccBossEffThunder2 *thunder;                  // 0x00
        char status;                                 // 0x04
        int interval;                                // 0x08
    };
    virtual void Draw();
    virtual ~ccBossEffThunderStorm();
    ccBossEffThunderStorm( float *sp, float radius, int num );

    THUNDER_T *m_tbl;                            // 0x10
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_radius;                              // 0x30
    int m_num;                                   // 0x34
    int m_actCount;                              // 0x38
};

class ccBossEffRefrectionLaser : public ccIBossEff
{   // size 0x250
public:

    struct CONNECTION_T
    {   // size 0x20
        sceVu0FVECTOR pos;                           // 0x00
        float transparency;                          // 0x10
        int status;                                  // 0x14
    };
    virtual void Draw();
    virtual ~ccBossEffRefrectionLaser();
    ccBossEffRefrectionLaser( float *sp, float *ep, ccChar * *refChar, int tpNum, void (*func)(ccChar *) );
    void OffEnabled();

    CONNECTION_T m_connection[16];               // 0x10
    void (*m_func)(ccChar *);                    // 0x210
    ccChar * *m_refCharTbl;                      // 0x214
    ccObj *m_laserBlue;                          // 0x218
    ccObj *m_laserWhite;                         // 0x21c
    ccAnm *m_anmHead;                            // 0x220
    ccClump *m_cmpHead;                          // 0x224
    sceVu0FVECTOR m_pos;                         // 0x230
    float (*m_refPoints)[4];                     // 0x240
    int m_refNum;                                // 0x244
    int m_refIndex;                              // 0x248
    float m_spd;                                 // 0x24c
};

struct ENERGY_T
{   // size 0x40
    float transparency;                          // 0x00
    sceVu0FVECTOR pos;                           // 0x10
    short status;                                // 0x20
    short anmIndex;                              // 0x22
    float velocity;                              // 0x24
    float fadeIn;                                // 0x28
    float fadeOut;                               // 0x2c
    float noFade;                                // 0x30
};

class ccBossEffStarDustFlash : public ccIBossEff
{   // size 0x190
public:

    struct STAR_T
    {   // size 0x40
        float transparency;                          // 0x00
        sceVu0FVECTOR p;                             // 0x10
        float bp[4];                                 // 0x20
        short status;                                // 0x30
        short interval;                              // 0x32
        float dist3D;                                // 0x34
        float scale;                                 // 0x38
        float velocity;                              // 0x3c
    };
    virtual void Draw();
    virtual ~ccBossEffStarDustFlash();
    ccBossEffStarDustFlash( float *p, float *tp );
    void _Generate();
    void _Birst();
    void _CameraDown();
    void _Fall();
    void _Concentrate( ccBossEffStarDustFlash::STAR_T * );

    STAR_T *m_starTbl;                           // 0x10
    ccEff m_star __attribute__( ( aligned( 16 ) ) ); // 0x20
    int m_tblNum;                                // 0x90
    int m_actCount;                              // 0x94
    int m_actProccess;                           // 0x98
    float m_scale;                               // 0x9c
    float m_pos[4];                              // 0xa0
    float m_cp[4];                               // 0xb0
    int m_energyUp;                              // 0xc0
    float m_camV;                                // 0xc4
    float m_camA;                                // 0xc8
    sceVu0FVECTOR m_targetPos;                   // 0xd0
    float m_camPos[4];                           // 0xe0
    ccEff m_energy;                              // 0xf0
    float m_transparency;                        // 0x160
    float m_eScale;                              // 0x164
    float m_camRot;                              // 0x168
    int m_oldCamID;                              // 0x16c
    ccIBossEff *m_effRain;                       // 0x170
    int m_blurEnabled;                           // 0x174
    float m_blurScale;                           // 0x178
    float m_blurRot;                             // 0x17c
    unsigned int m_blurABGR;                     // 0x180
    void (*m_blurFunc)(float *, float *, unsigned int *); // 0x184
};

class ccBossEffIceMissile : public ccIBossEff
{   // size 0xf0
public:
    virtual void Draw();
    virtual ~ccBossEffIceMissile();
    void Spline();
    ccBossEffIceMissile( float (*vec)[4], int ModelFlg, int (*func)(float *, int), ccBossCam *Cam );

    float Pos[4];                                // 0x10
    float Rot[4];                                // 0x20
    float Scale[4];                              // 0x30
    float offset[4];                             // 0x40
    float Vec1[4];                               // 0x50
    float Vec2[4];                               // 0x60
    float Vec3[4];                               // 0x70
    float Vec4[4];                               // 0x80
    ccBossCam *bossCam;                          // 0x90
    sceVu0FVECTOR QuakeVector;                   // 0xa0
    ccParticleGenerator *Pgp;                    // 0xb0
    int (*m_cbFunc)(float *, int);               // 0xb4
    float t;                                     // 0xb8
    unsigned char EnyFlg;                        // 0xbc
    int Flg;                                     // 0xc0
    int *FlgP;                                   // 0xc4
    int Enyint;                                  // 0xc8
    float Transparency;                          // 0xcc
    int NO;                                      // 0xd0
    ccStream *Effccsc;                           // 0xd4
    ccClump *EffCmp;                             // 0xd8
    ccClump *EffEobj;                            // 0xdc
    ccAnm *EffAnm;                               // 0xe0
    ccAnm *EffAnm2;                              // 0xe4
};

class ccBossEffLaserRain2 : public ccIBossEff
{   // size 0x50
public:

    struct LASER_T
    {   // size 0x310

        struct CONNECTION_T
        {   // size 0x20
            sceVu0FVECTOR pos;                           // 0x00
            float transparency;                          // 0x10
            int coStatus;                                // 0x14
        };
        CONNECTION_T co[16];                         // 0x00
        sceVu0FVECTOR sp;                            // 0x200
        sceVu0FVECTOR ep;                            // 0x210
        sceVu0FVECTOR velocity;                      // 0x220
        sceVu0FVECTOR dirc;                          // 0x230
        sceVu0FMATRIX coMat;                         // 0x240
        sceVu0FMATRIX headMat;                       // 0x280
        sceVu0FMATRIX headMat2;                      // 0x2c0
        int status;                                  // 0x300
        int interval;                                // 0x304
    };
    virtual void Draw();
    virtual ~ccBossEffLaserRain2();
    void _Entry( int num );
    void _LaserHit( ccBossEffLaserRain2::LASER_T * );
    ccBossEffLaserRain2( float *tpos, float range, float (*posTbl)[4], int posTblNum );
    void _Init( ccBossEffLaserRain2::LASER_T * );

    ccObj *m_laserWhite;                         // 0x10
    ccObj *m_laserBlue;                          // 0x14
    ccAnm *m_anmHead;                            // 0x18
    ccClump *m_cmpHead;                          // 0x1c
    int m_actCount;                              // 0x20
    sceVu0FVECTOR m_targetPos;                   // 0x30
    int m_laserNum;                              // 0x40
    float m_range;                               // 0x44
    LASER_T *m_laserTbl;                         // 0x48
};

class ccBossEffRefrectLaser2 : public ccIBossEff
{   // size 0xd850
public:

    struct LASER_T
    {   // size 0x6c0

        struct CONNECTION_T
        {   // size 0x60
            float pos[4];                                // 0x00
            float transparency;                          // 0x10
            int status;                                  // 0x14
            sceVu0FMATRIX mat;                           // 0x20
        };
        CONNECTION_T co[16];                         // 0x00
        float sp[4];                                 // 0x600
        float ep[4];                                 // 0x610
        float headMat[4][4];                         // 0x620
        float headMat2[4][4];                        // 0x660
        int status;                                  // 0x6a0
        int refIndex;                                // 0x6a4
        sceVu0FVECTOR velocity;                      // 0x6b0
    };
    ccObj *m_laserWhite;                         // 0x10
    ccObj *m_laserBlue;                          // 0x14
    ccAnm *m_anmHead;                            // 0x18
    ccClump *m_cmpHead;                          // 0x1c
    int m_actCount;                              // 0x20
    float (*m_refPosTbl)[4];                     // 0x24
    int m_refPosNum;                             // 0x28
    LASER_T m_laserTbl[32] __attribute__( ( aligned( 8 ) ) ); // 0x30
    float m_sp[4];                               // 0xd830
    float m_ep[4];                               // 0xd840
};

class ccBossEffBrightMagicSquare : public ccIBossEff
{   // size 0x60
public:

    struct FOTON_T
    {   // size 0x60
        ccParticleGenerator *gp;                     // 0x00
        ccEff *foton;                                // 0x04
        sceVu0FVECTOR pos;                           // 0x10
        float cpos[4];                               // 0x20
        float dirc[4];                               // 0x30
        int interval;                                // 0x40
        char enabled;                                // 0x44
        float transparency;                          // 0x48
        char bf;                                     // 0x4c
        float radius;                                // 0x50
        int life;                                    // 0x54
    };
    virtual void Draw();
    virtual ~ccBossEffBrightMagicSquare();
    ccBossEffBrightMagicSquare( float *sp, float *dirc, float velocity, float genR, float outR, int num, int life, int type );

    float m_cpos[4];                             // 0x10
    FOTON_T *m_tbl;                              // 0x20
    sceVu0FVECTOR m_dirc;                        // 0x30
    float m_velocity;                            // 0x40
    float m_genR;                                // 0x44
    float m_outR;                                // 0x48
    int m_tblNum;                                // 0x4c
    int m_type;                                  // 0x50
    int m_actCount;                              // 0x54
    int m_maxLife;                               // 0x58
};

class ccBossEffLaserShot : public ccIBossEff
{   // size 0x60
public:
    virtual void Draw();
    virtual ~ccBossEffLaserShot();
    ccBossEffLaserShot( float *sp, float *ep, float v );

    ccClump *m_laser;                            // 0x10
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_sp[4];                               // 0x30
    float m_ep[4];                               // 0x40
    float m_velocity[4];                         // 0x50
};

class ccBossEffMagicalBall : public ccIBossEff
{   // size 0xd0
public:
    ccBossEffMagicalBall( float ran, float *pos, ccBossBlur *blur, int (*cbFunc)(float *, int) );
    virtual void Draw();
    virtual ~ccBossEffMagicalBall();
    void DrawPlasma();
    void Spline( float *pos, float *p1, float *p2, float *p3, float *p4, float time );
    void SetSpPoint();
    void InitData( float ran, float *Setpos, ccBossBlur *pblur, int (*func)(float *, int) );

    int (*m_cbFunc)(float *, int);               // 0x10
    int Delay;                                   // 0x14
    int NUM;                                     // 0x18
    ccStream *Effccsc;                           // 0x1c
    ccClump *EffCmp;                             // 0x20
    ccAnm *EffAnm;                               // 0x24
    ccEff *PlaEff;                               // 0x28
    int EffMode;                                 // 0x2c
    sceVu0FVECTOR Pos;                           // 0x30
    sceVu0FVECTOR Rot;                           // 0x40
    sceVu0FVECTOR Scale;                         // 0x50
    ccBossBlur *blur;                            // 0x60
    unsigned int ABGR;                           // 0x64
    int DePoint;                                 // 0x68
    float DeScale;                               // 0x6c
    float (*SBpoint1)[4];                        // 0x70
    float (*SBpoint2)[4];                        // 0x74
    float (*SBpoint3)[4];                        // 0x78
    float (*RndSBpoint1)[4];                     // 0x7c
    float (*RndSBpoint2)[4];                     // 0x80
    float (*RndSBpoint3)[4];                     // 0x84
    float *time;                                 // 0x88
    int *Mode;                                   // 0x8c
    float ScalePoint;                            // 0x90
    float MaxScale;                              // 0x94
    float *SetT;                                 // 0x98
    float *TempT;                                // 0x9c
    unsigned int color;                          // 0xa0
    float Transparency;                          // 0xa4
    int Count;                                   // 0xa8
    int CFLG;                                    // 0xac
    int BlurDelay;                               // 0xb0
    ccParticleGenerator * *Plasma_gp;            // 0xb4
    ccParticleGenerator * *Plasma_gp2;           // 0xb8
    float (*PlaPos)[4];                          // 0xbc
    float (*PlaPos2)[4];                         // 0xc0
};

class ccBossEffBlazeMissile : public ccIBossEff
{   // size 0xf0
public:
    virtual void Draw();
    virtual ~ccBossEffBlazeMissile();
    void Spline();
    ccBossEffBlazeMissile( float (*vec)[4], int ModelFlg, int (*func)(float *, int), ccBossCam *Cam );

    float Pos[4];                                // 0x10
    float Rot[4];                                // 0x20
    float Scale[4];                              // 0x30
    float offset[4];                             // 0x40
    float Vec1[4];                               // 0x50
    float Vec2[4];                               // 0x60
    float Vec3[4];                               // 0x70
    float Vec4[4];                               // 0x80
    ccBossCam *bossCam;                          // 0x90
    sceVu0FVECTOR QuakeVector;                   // 0xa0
    ccParticleGenerator *Pgp;                    // 0xb0
    ccParticleGenerator *Pgp2;                   // 0xb4
    int (*m_cbFunc)(float *, int);               // 0xb8
    float t;                                     // 0xbc
    unsigned char EnyFlg;                        // 0xc0
    int Flg;                                     // 0xc4
    int *FlgP;                                   // 0xc8
    int Enyint;                                  // 0xcc
    float Transparency;                          // 0xd0
    int NO;                                      // 0xd4
    ccStream *Effccsc;                           // 0xd8
    ccClump *EffCmp;                             // 0xdc
    ccClump *EffEobj;                            // 0xe0
    ccAnm *EffAnm;                               // 0xe4
    ccAnm *EffAnm2;                              // 0xe8
};

class ccBossEffFinalPhotonFlash : public ccIBossEff
{   // size 0x50
public:
    ccBossEffFinalPhotonFlash( float *pos );
    virtual void Draw();
    virtual ~ccBossEffFinalPhotonFlash();
    void Explode();

    ccEff *m_corona;                             // 0x10
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_scale;                               // 0x30
    int m_actCount;                              // 0x34
    int m_actProccess;                           // 0x38
    int m_flashSE;                               // 0x3c
    int m_expSE;                                 // 0x40
    ccClump *m_aura;                             // 0x44
};

class ccBossEffAutoSamonRing : public ccIBossEff
{   // size 0x20
public:
    ccBossEffAutoSamonRing( float *pos, float *dirc, float *param, int type );
    virtual void Draw();
    virtual ~ccBossEffAutoSamonRing();

    ccEffSamonRing *m_ring;                      // 0x10
    float m_scale;                               // 0x14
    float m_maxScale;                            // 0x18
    float m_scaleSpd;                            // 0x1c
};

class ccBossEffSample : public ccIBossEff
{   // size 0x10
public:
};

class ccBossEffEnergyGrow : public ccIBossEff
{   // size 0xf0
public:
    virtual void Draw();
    virtual ~ccBossEffEnergyGrow();
    ccBossEffEnergyGrow( float *pos, float *gp, float *vp, float *rp, float *fp, int life, int type );
    void _Entry( int n );

    ccEff m_energy;                              // 0x10
    ENERGY_T *m_energyTbl;                       // 0x80
    int m_tblNum;                                // 0x84
    sceVu0FVECTOR m_pos;                         // 0x90
    int m_life;                                  // 0xa0
    int m_genV;                                  // 0xa4
    int m_genA;                                  // 0xa8
    float m_genRnd;                              // 0xac
    float m_movV;                                // 0xb0
    float m_movA;                                // 0xb4
    float m_movMax;                              // 0xb8
    float m_movRnd;                              // 0xbc
    float m_radius;                              // 0xc0
    float m_radV;                                // 0xc4
    float m_radMax;                              // 0xc8
    float m_radRnd;                              // 0xcc
    float m_fadeIn;                              // 0xd0
    float m_noFade;                              // 0xd4
    float m_fadeOut;                             // 0xd8
    float m_fadeRnd;                             // 0xdc
    ccIBossEff *m_effRain;                       // 0xe0
};

class ccBossEffDrain : public ccIBossEff
{   // size 0x50
public:
    virtual void Draw();
    virtual ~ccBossEffDrain();
    ccBossEffDrain( float *pos );             // inline in retail (defined in bosseff.cpp)

    ccParticleGenerator *m_gp;                   // 0x10
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_radius[4];                           // 0x30
    float m_time;                                // 0x40
    int m_proccess;                              // 0x44
    int m_count;                                 // 0x48
};

class ccBossEffAuraGenerator : public ccIBossEff
{   // size 0x1c
public:
    ccParticleGenerator *m_gp;                   // 0x10
    ccChar *m_targetChar;                        // 0x14
    ccEff *m_aura;                               // 0x18
};

class ccBossEffEruption : public ccIBossEff
{   // size 0x10
public:
    ccBossEffEruption( float *pos, short tex );
    virtual void Draw();
    virtual ~ccBossEffEruption();

};

class ccBossEffNeedle : public ccIBossEff
{   // size 0x60
public:

    struct NEEDLE_T
    {   // size 0x20
        ccObj *needle;                               // 0x00
        sceVu0FVECTOR dirc;                          // 0x10
    };
    virtual void Draw();
    virtual ~ccBossEffNeedle();
    ccBossEffNeedle( float *p, float l, float v, float a, int n, short t1, short t2, short  );

    NEEDLE_T *needle;                            // 0x10
    sceVu0FVECTOR pos;                           // 0x20
    float length;                                // 0x30
    float velocity;                              // 0x34
    float transparency;                          // 0x38
    int needleNum;                               // 0x3c
    float trans1;                                // 0x40
    float trans2;                                // 0x44
    float trans3;                                // 0x48
    int actProccess;                             // 0x4c
    char breturn;                                // 0x50
};

class ccBossEffRoringFoton : public ccIBossEff
{   // size 0x90
public:

    struct FOTON_T
    {   // size 0x30
        float pos[4];                                // 0x00
        float dirc[4];                               // 0x10
        unsigned short pat;                          // 0x20
        unsigned short patNum;                       // 0x22
        ccEff *foton;                                // 0x24
        ccParticleGenerator *gp;                     // 0x28
    } __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout
    float m_pos[4];                              // 0x10
    float m_spd[4];                              // 0x20
    float m_rot[4];                              // 0x30
    float m_mat[4][4];                           // 0x40
    float m_radius;                              // 0x80
    int m_actCount;                              // 0x84
    int m_tblNum;                                // 0x88
    FOTON_T *m_foton;                            // 0x8c
};

struct NEEDLESHOT_T
{   // size 0x50
    ccObj *needle;                               // 0x00
    sceVu0FVECTOR pos;                           // 0x10
    float dirc[4];                               // 0x20
    float velocity[4];                           // 0x30
    int life;                                    // 0x40
    float transparency;                          // 0x44
    char dead;                                   // 0x48
};

class ccBossEffWave : public ccIBossEff
{   // size 0x40
public:
    ccBossEffWave( float *pos, void (*func)(ccAnm *, float *) );
    virtual void Draw();
    virtual ~ccBossEffWave();

    ccAnm *m_anmWave;                            // 0x10
    sceVu0FVECTOR m_pos;                         // 0x20
    void (*m_func)(ccAnm *, float *);            // 0x30
};

class ccBossEffThunder : public ccIBossEff
{   // size 0x40
public:
    ccEffObj *eff;                               // 0x10
    sceVu0FVECTOR pos;                           // 0x20
    float velocity[4];                           // 0x30
};

class ccBossEffMeteoSworm : public ccIBossEff
{   // size 0x70
public:

    struct METEO_T
    {   // size 0xc0
        ~METEO_T();
        METEO_T();

        char enabled;                                // 0x00
        int interval;                                // 0x04
        ccBossEffMeteo2 meteo;                       // 0x10
        char bSEOn;                                  // 0xb0
        short pad;                                   // 0xb2 (named so in the retail debug info)
    };
    virtual void Draw();
    virtual ~ccBossEffMeteoSworm();
    ccBossEffMeteoSworm( float *sp, float *ep, int n, float radius, float v, float (*syncPos)[4] );

    float m_startPos[4];                         // 0x10
    float m_endPos[4];                           // 0x20
    ccOmniLight *m_light;                        // 0x30
    float (*m_syncPos)[4];                       // 0x34
    sceVu0FVECTOR m_camPos;                      // 0x40
    float m_camView[4];                          // 0x50
    int m_camStatus;                             // 0x60
    METEO_T *m_meteoTbl;                         // 0x64
    int m_meteoNum;                              // 0x68
};

class ccBossEffWaveShock : public ccIBossEff
{   // size 0x40
public:
    ccBossEffWaveShock( float *vp, float s );
    virtual void Draw();
    virtual ~ccBossEffWaveShock();

    sceVu0FVECTOR pos;                           // 0x10
    sceVu0FVECTOR dirc;                          // 0x20
    ccAnm *anm;                                  // 0x30
    float scale;                                 // 0x34
};

struct HeDataSet
{   // size 0x14
    ccBossBlur *blur;                            // 0x00
    ccBossCam *bossCam;                          // 0x04
    void (*cbFunc)(ccChar *);                    // 0x08
    ccChar *target;                              // 0x0c
    int KyviaLV;                                 // 0x10
};

class ccBossEffLightBallShock : public ccIBossEff
{   // size 0x40
public:
    ccBossEffLightBallShock( float *vp );
    virtual void Draw();
    virtual ~ccBossEffLightBallShock();

    ccClump *m_dome;                             // 0x10
    float m_transparency;                        // 0x14
    sceVu0FVECTOR m_pos;                         // 0x20
    float m_scale;                               // 0x30
    int m_actCount;                              // 0x34
};

class HellSpecialExpress : public ccIBossEff
{   // size 0x1b0
public:
    virtual void Draw();
    virtual ~HellSpecialExpress();
    HellSpecialExpress( float *pos, HeDataSet *dataSet );  // inline in retail (defined in bosseff.cpp)
    void Clear();
    void Init( float *pos, HeDataSet *dataSet );
    int HellStartScene();
    void Spline( float *pos, float *p1, float *p2, float *p3, float *p4, float time );

    HeDataSet HellDataSet;                       // 0x10
    ccParticleGenerator * Sgp[5];                // 0x24
    ccParticleGenerator * Kgp[5];                // 0x38
    ccParticleGenerator * Pgp[5];                // 0x4c
    ccParticleGenerator *Ogp;                    // 0x60
    sceVu0FVECTOR Spoint1;                       // 0x70
    float Spoint2[4];                            // 0x80
    float Spoint3[4];                            // 0x90
    float Spoint4[4];                            // 0xa0
    ccChar *target;                              // 0xb0
    sceVu0FVECTOR targetCamPos;                  // 0xc0
    float Pos[5][4];                             // 0xd0
    int DCount[5];                               // 0x120
    float time[5];                               // 0x134
    int ActProccess[5];                          // 0x148
    int EndCount;                                // 0x15c
    int SoulNum;                                 // 0x160
    int HellAct;                                 // 0x164
    int HellCou;                                 // 0x168
    ccStream *ccsc;                              // 0x16c
    ccAnm *BungAnm;                              // 0x170
    unsigned char BungStartFlg;                  // 0x174
    sceVu0FVECTOR BungPos;                       // 0x180
    float BungRot[4];                            // 0x190
    float BungScale[4];                          // 0x1a0
};

class ccBossEffSpikeRain : public ccIBossEff
{   // size 0x1c50
public:

    struct SPIKE_T
    {   // size 0xe0
        ~SPIKE_T();
        SPIKE_T();

        ccClump spike;                               // 0x00
        float transparency;                          // 0xa0
        sceVu0FVECTOR velocity;                      // 0xb0
        float pos[4];                                // 0xc0
        int status;                                  // 0xd0
        int interval;                                // 0xd4
        float rot;                                   // 0xd8
    };
    virtual void Draw();
    virtual ~ccBossEffSpikeRain();
    ccBossEffSpikeRain( ccChar *ch, ccChar *master, void (*funcCB)(ccChar *, float *, int) );

    SPIKE_T m_spikeTbl[32];                      // 0x10
    ccChar *m_targetChar;                        // 0x1c10
    sceVu0FVECTOR m_tpos;                        // 0x1c20
    float m_tposP[4];                            // 0x1c30
    short m_dmg;                                 // 0x1c40
    ccChar *m_master;                            // 0x1c44
    void (*m_funcCB)(ccChar *, float *, int);    // 0x1c48
    int m_fallSEOne;                             // 0x1c4c
};

class ccBossEffFlush : public ccIBossEff
{   // size 0x30
public:
    ccBossEffFlush( float ss, float es, float *pos );
    virtual void Draw();
    virtual ~ccBossEffFlush();

    float m_ss;                                  // 0x10
    float m_es;                                  // 0x14
    float m_scale;                               // 0x18
    ccEff *m_corona;                             // 0x1c
    float m_pos[4];                              // 0x20
};

class ccBossEffTeraLaser : public ccIBossEff
{   // size 0xa0
public:
    virtual void Draw();
    virtual ~ccBossEffTeraLaser();
    ccBossEffTeraLaser( float *pos, float *dirc, float *scale, float *tpos, int (*funcCB)(float *) );

    ccClump *m_cmpLaser;                         // 0x10
    ccAnm *m_anmShock;                           // 0x14
    ccIBossEff *m_energyGrow;                    // 0x18
    ccEff *m_auraLay;                            // 0x1c
    float m_pos[4];                              // 0x20
    float m_targetPos[4];                        // 0x30
    float m_dirc[4];                             // 0x40
    float m_scale[4];                            // 0x50
    float m_camPos[4];                           // 0x60
    float m_camView[4];                          // 0x70
    float m_rotBasePos[4];                       // 0x80
    float m_radius;                              // 0x90
    float m_rot;                                 // 0x94
    float m_laserBlend;                          // 0x98
    int (*m_funcCB)(float *);                    // 0x9c
};
int ccBossEffForceGeneratorCreate( float *pos, float *dirc, float velocity, float genR, float outR, int num, int life, int type );
int ccBossEffNeedleCreate( float *p, float l, float v, float a, int n, short t1, short t2, short t3 );
int ccBossEffIceBreakCreate( float *tpos, float scale );
int ccBossEffExplode2Create( float *pos );
int ccBossEffIceMissileCreate( float (*Bdata)[4], int flg, int (*cbFunc)(float *, int), ccBossCam *Cam );
int ccBossEffTransEffectCreate( float *pos );
int ccBossEffFlushCreate( float *pos, float ss, float es );
int ccBossEffWaveCreate( float *pos, void (*func)(ccAnm *, float *) );
void ccBoss03BlurParamCB( float *s, float *r, unsigned int *abgr );
int ccBossEffDeadCreate( float *pos, float *ran, int time );
int ccBossEffFinalPhotonFlashCreate( float *pos );
int ccBossEffMeteoriteMissileCreate( float (*Bdata)[4], float ren, int IN, int OUT, int (*cbFunc)(float *), ccBossCam *Cam );
int ccBossEffPhantomCreate( float *pos, float dirc );
int ccBossEffLightCreate( float *vec, int mode, int time, int delay );
void ccBossEffGenerateEyeCreate( float *pos );
void ccThBossEffectDelete( void *data );
int HellSpecialExpressCreate( float *pos, HeDataSet *func );
int ccBossEffRockTowerCreate( float *pos, int num );
void ccThBossEffect( void *data );
int ccBossEffEnergyGrowCreate( float *pos, float *gp, float *vp, float *rp, float *fp, int life, int type );
int ccBossEffSamonRingCreate( float *pos, float *rot, float *scale, int mode );
ccIBossEff *ccBossEffRootDrainCreate( float *pos );
int ccBossEffExplodeCreate( float *pos );
int ccBossEffLightBallShockCreate( float *pos );
int ccBossEffLaserShotCreate( float *sp, float *ep, float v );
ccIBossEff *ccBossEffLaserRainCreate2( float *tpos, float range, float (*posTbl)[4], int tblNum );
int ccBossEffAutoSamonRingCreate( float *pos, float *dirc, float *param, int type );
int ccBossEffPollenCreate( float *pos );
int ccBossEffEruptionCreate( float *pos, short tex, float , float  );
ccIBossEff *ccBossEffTeraLaserCreate( float *pos, float *dirc, float *scale, float *tpos, int (*func)(float *) );
int ccBossEffMeteoSwormCreate( float *sp, float *ep, int n, float radius, float v, float (*syncPos)[4] );
int ccBossEffThunderCreate( float *pos );
int ccBossEffMagicalBallCreate( float ren, float *pos, ccBossBlur *blur, int (*cbFunc)(float *, int) );
int ccBossEffWaveShockCreate( float *pos, float *, float scale );
int ccBossEffSpikeRainCreate( ccChar *ch, ccChar *master, void (*funcCB)(ccChar *, float *, int) );
int ccBossEffRefrectionLaserCreate( float *sp, float *ep, ccChar * *tp, int tpNum, void (*func)(ccChar *) );
ccIBossEff *ccBossEffTransformCreate( float *pos );
int ccBossEffLightningMissileCreate( float (*Bdata)[4], int flg, int (*cbFunc)(float *, int), ccBossCam *Cam );
int ccBossEffThunderStormCreate( float *pos, float radius, int n );
int ccBossEffThunder3Create( float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int col );
int ccBossEffStarDustFlashCreate( float *pos, float *targetPos );
int ccBossEffMagicSquareCreate( float *pos, int Mode );
int ccBossEffBlazeMissileCreate( float (*Bdata)[4], int flg, int (*cbFunc)(float *, int), ccBossCam *Cam );
ccIBossEff *ccGetBossEffAdrs( int n );
int ccBossEffThunderboltCreate( float *vec, int time, int ran, short num, ThunderData *dat );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern CINEMASKILLNAME_T _g_cinemaSkillName[72];
extern ccBossEffManager *_g_bossEffManager;

// invented name: whether the effect manager still runs eff (retail loads the
// argument before the manager)
static inline unsigned char ccBossEffRunning( ccIBossEff *eff )
{
    return _g_bossEffManager->IsEnabledEffect( eff );
}

// invented name: puts a new effect in the manager's first free slot; returns its index, or -1 when the table is
// full (every Create function expands it)
static inline int ccBossEffEntry( ccIBossEff *eff )
{
    ccIBossEff * *tbl;
    int slot;
    int i;

    tbl = _g_bossEffManager->m_effTbl;
    slot = -1;
    for ( i = 0; i < 1024; i++ )
    {
        if ( tbl[i] == 0 )
        {
            slot = i;
            tbl[i] = eff;
            break;
        }
    }
    return slot;
}

// needs to move to efftblB.h with the rest of that module's globals
extern ccParticleGeneratorParam g_thunderGenerator;
extern ccParticleGeneratorParam g_eruptionGenerator;

#endif // BOSSEFF_H

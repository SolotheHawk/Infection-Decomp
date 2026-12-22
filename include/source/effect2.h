// effect2.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef EFFECT2_H
#define EFFECT2_H

#include "sdk/sce.h"
#include "source/effect.h"
#include "system/libcc3d.h"
#include "system/system.h"
#include <string.h>

class ccSkill;
class ccChar;
struct ccEffThunderData;
struct THUNDER_T;
class ccStream;
class ccClump;
class ccEffectElementManager;
class ccEffectElement;
class ccParticleGenerator;
class ccAnm;
class ccDrawElement;
class ccRingElement;
class ccThunderElement;
struct ELEMENT_T;
class ccMagicCircleElement;
struct BALL_T;
class ccDarkSummonsElement;
class ccDarkBallElement;
class ccEff;
class ccFallElement;
struct STAR_T;
struct NEEDLE_T;
struct ENERGY_T;

class ccAnimateObject
{   // size 0x130
public:
    // retail expands it wherever one is made: vectors 0, scale and transparency 1
    ccAnimateObject()
    {
        ccVu0ClearVector( m_pos );
        ccVu0ClearVector( m_dirc );
        ccVu0ClearVector( m_speed );
        ccVu0ClearVector( m_sp );
        ccVu0ClearVector( m_ep );
        ccVu0ClearVector( m_offset );
        ccVu0ClearVector( m_startScale );
        ccVu0ClearVector( m_endScale );
        ccVu0ClearVector( m_scaleAccel );
        ccVu0ClearVector( m_accel );
        ccVu0ClearVector( m_startSpeed );
        ccVu0ClearVector( m_endSpeed );
        m_scale[3] = 1;
        m_scale[2] = 1;
        m_scale[1] = 1;
        m_scale[0] = 1;
        m_transparency = 1;
        m_fadeFlag = 0;
        m_scaleFlag = 0;
        m_startFade = 0;
        m_accelFlag = 0;
        m_posFlag = 0;
        m_endFade = 0;
        m_fadeAccel = 0;
    }
    // invented name: one scale for the three axes (retail inlines it, loading the object once)
    void SetScale( float s ) { m_scale[0] = m_scale[1] = m_scale[2] = s; }
    void SetScaleAnm( float *ss, float *es, float time );
    int AnimatePos();
    int AnimateScale();
    int AnimateFade();
    void SetFade( float st, float et, float time );
    int AnimateSpeed();
    void SetScaleAnm( float ss, float es, float time );
    // invented name: places the object (retail inlines it; with the position passed to a function
    // effEnergyGrow keeps its registers)
    void SetPos( float *pos ) { sceVu0CopyVector( m_pos, pos ); }
    // invented names: move from sp to ep, or change the speed from ss to es, in time frames (retail
    // inlines them: the convergence element's moves)
    void SetPosAnm( float *sp, float *ep, float time )
    {
        ccVu0ClearVector( m_speed );
        sceVu0SubVector( m_speed, ep, sp );
        sceVu0ScaleVector( m_speed, m_speed, 1.0f / time );
        sceVu0CopyVector( m_sp, sp );
        sceVu0CopyVector( m_ep, ep );
        m_posFlag = 1;
    }
    void SetSpeedAnm( float *ss, float *es, float time )
    {
        ccVu0ClearVector( m_accel );
        sceVu0SubVector( m_accel, es, ss );
        sceVu0ScaleVector( m_accel, m_accel, 1.0f / time );
        sceVu0CopyVector( m_startSpeed, ss );
        sceVu0CopyVector( m_endSpeed, es );
        sceVu0CopyVector( m_speed, ss );
        m_accelFlag = 1;
    }

    float m_startFade;                           // 0x00
    float m_endFade;                             // 0x04
    float m_fadeSpd;                             // 0x08
    float m_fadeAccel;                           // 0x0c
    int m_fadeFlag;                              // 0x10
    sceVu0FVECTOR m_startScale;                  // 0x20
    float m_endScale[4];                         // 0x30
    float m_scaleSpd[4];                         // 0x40
    float m_scaleAccel[4];                       // 0x50
    int m_scaleFlag;                             // 0x60
    sceVu0FVECTOR m_accel;                       // 0x70
    float m_startSpeed[4];                       // 0x80
    float m_endSpeed[4];                         // 0x90
    int m_posFlag;                               // 0xa0
    int m_accelFlag;                             // 0xa4
    sceVu0FVECTOR m_pos;                         // 0xb0
    float m_dirc[4];                             // 0xc0
    float m_offset[4];                           // 0xd0
    float m_speed[4];                            // 0xe0
    float m_sp[4];                               // 0xf0
    float m_ep[4];                               // 0x100
    float m_scale[4];                            // 0x110
    float m_transparency;                        // 0x120
};

class ccEffectElement : public ccAnimateObject
{   // size 0x190
public:

    ccSkill *m_skillPtr;                         // 0x130
    ccChar *m_target;                            // 0x134
    int m_level;                                 // 0x138
    int m_endFlag;                               // 0x13c
    int m_delFlag;                               // 0x140
    int m_life;                                  // 0x144
    int m_attr;                                  // 0x148
    int m_count;                                 // 0x14c
    int m_proccess;                              // 0x150
    int m_status[4];                             // 0x154
    int m_interval;                              // 0x164
    sceVu0FVECTOR m_accel;                       // 0x170
    float (*m_syncPos)[4];                       // 0x180
    float (*m_syncDirc)[4];                      // 0x184

    ccEffectElement()
    {
        m_endFlag = 0;
        m_delFlag = 0;
        m_level = 1;
        m_target = 0;
        m_life = -1;
        m_attr = 0;
        m_count = 0;
        m_proccess = 0;
        memset( m_status, 0, sizeof( m_status ) );
        m_syncPos = 0;
        m_syncDirc = 0;
        m_count = 0;
        m_proccess = 0;
        m_skillPtr = 0;
        ccVu0ClearVector( m_accel );
    }
    virtual void Main() = 0;
    virtual ~ccEffectElement() {}
};

class ccThunderBoltElement : public ccEffectElement
{   // size 0x290
public:

    struct THUNDER_T
    {   // size 0x20
        sceVu0FVECTOR spot;                          // 0x00
        int breakPoint;                              // 0x10
    };
    virtual void Main();
    virtual ~ccThunderBoltElement();
    void SetBreakPoint();
    ccThunderBoltElement( float *vec, int SetTime, float Ran, int num, ccEffThunderData *dat );
    void UnitPoint();
    void Draw();

    THUNDER_T *m_thunderTbl;                     // 0x190
    sceVu0FVECTOR CenterPos;                     // 0x1a0
    float TopPos[4];                             // 0x1b0
    float (*Pos)[4];                             // 0x1c0
    float (*Scale)[4];                           // 0x1c4
    float TopRange;                              // 0x1c8
    float BottomRange;                           // 0x1cc
    int Thunder_Mode;                            // 0x1d0
    int Num;                                     // 0x1d4
    unsigned char flg;                           // 0x1d8
    unsigned char flg2;                          // 0x1d9
    int hoge;                                    // 0x1dc
    ccEffThunderData DefaultData;                // 0x1e0
    float DefaultAngle;                          // 0x220
    float RandAngle;                             // 0x224
    int DefaultScale;                            // 0x228
    int RandScale;                               // 0x22c
    float RndPoint[4];                           // 0x230
    float SpMat[4][4];                           // 0x240
    ccStream *Effccsc;                           // 0x280
    ccClump *EffCmp;                             // 0x284
    int Time;                                    // 0x288
    unsigned char EndFlg;                        // 0x28c
};

class ccEffectElementManager
{   // size 0x1000
public:
    void Main();
    ccEffectElementManager();
    ~ccEffectElementManager();
    static ccEffectElementManager *m_instance;
    // invented names: the manager, made on first use, and the putting of an element into a free slot
    // (false with the table full); retail inlines both into every function that makes an element
    static ccEffectElementManager *Instance()
    {
        if ( !m_instance )
        {
            m_instance = new ccEffectElementManager;
        }
        return m_instance;
    }
    bool Entry( ccEffectElement *eff )
    {
        int index;
        int i;

        index = -1;
        for ( i = 0; i < 1024; i++ )
        {
            if ( !m_effTbl[i] )
            {
                index = i;
                m_effTbl[i] = eff;
                break;
            }
        }
        if ( index == -1 )
        {
            return false;
        }
        return true;
    }

    ccEffectElement * m_effTbl[1024];            // 0x00
};

class ccDrawElement : public ccEffectElement
{   // size 0x190
public:
    virtual void Main();
    virtual ~ccDrawElement() {}
    virtual void Draw() = 0;
};

class ccStarElement : public ccDrawElement
{   // size 0x210
public:
    virtual ~ccStarElement();
    virtual void Draw();
    ccStarElement();

    ccEff m_star;                                // 0x190
    ccParticleGenerator *m_gpSm;                 // 0x200
    ccParticleGenerator *m_gpTail;               // 0x204
    ccParticleGenerator *m_gpTail2;              // 0x208
};

class ccResistantShieldElement : public ccEffectElement
{   // size 0x1a0
public:
    virtual void Main();
    virtual ~ccResistantShieldElement();
    ccResistantShieldElement( ccChar *ch, int type );

    ccAnm *m_anmShield;                          // 0x190
    ccChar *m_targetChar;                        // 0x194
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccLightBallElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccLightBallElement();
    virtual void Draw();
    void Init( float *pos, short attr );

    ccParticleGenerator *m_gpBall;               // 0x190
    ccClump *m_cmpBall;                          // 0x194
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct BALL_T
{   // size 0x1e0
    ccLightBallElement elm;                      // 0x00
    float spP[4];                                // 0x1a0
    float epP[4];                                // 0x1b0
    float cpP[4];                                // 0x1c0
    int status;                                  // 0x1d0
    float splineTime;                            // 0x1d4
    float addTime;                               // 0x1d8
    int timeMode;                                // 0x1dc
};

class ccDarkBatElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccDarkBatElement();
    virtual void Draw();
    ccDarkBatElement();

    ccAnm *m_anmBat;                             // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccMoveElement : public ccEffectElement
{   // size 0x5a0
public:
    ccMoveElement()
    {
        int i;

        for ( i = 0; i < 256; i++ )
        {
            m_drawElmTbl[i] = 0;
        }
    }
    virtual void Main();
    virtual ~ccMoveElement() {}

    ccDrawElement * m_drawElmTbl[256];           // 0x190
    int m_elmNum;                                // 0x590
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccTreeUpheavalMngrElement : public ccMoveElement
{   // size 0x720
public:
    virtual void Main();
    virtual ~ccTreeUpheavalMngrElement();
    ccTreeUpheavalMngrElement( ccSkill *skillPtr, int level );
    ccEffectElement *_EntryLevel4( int s );
    void _SetupLevel3();
    void _Level4();
    void _SetupLevel4();
    void _Level3();

    ccSkill *m_skillPtr;                         // 0x5a0
    ccClump *m_bigTree;                          // 0x5a4
    sceVu0FVECTOR m_treeOffset;                  // 0x5b0
    ccAnm *m_anmRoots;                           // 0x5c0
    ccAnimateObject m_treeAnimate __attribute__( ( aligned( 16 ) ) ); // 0x5d0
    ccParticleGenerator *m_gpLeaf;               // 0x700
    sceVu0FVECTOR m_tPos;                        // 0x710
};

class ccFireElement : public ccDrawElement
{   // size 0x1b0
public:
    virtual ~ccFireElement();
    virtual void Draw();
    ccFireElement();

    ccAnm *m_anmFire;                            // 0x190
    ccClump *m_cmpKasa;                          // 0x194
    float m_kasaRot;                             // 0x198
    int m_syncSW;                                // 0x19c
    int m_count;                                 // 0x1a0
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccThunderElement : public ccDrawElement
{   // size 0x430
public:

    struct CONNECTION_T
    {   // size 0x20
        float pos[4];                                // 0x00
        float posP[4];                               // 0x10
    };
    virtual ~ccThunderElement();
    virtual void Draw();
    ccThunderElement();

    ccClump *m_bow;                              // 0x190
    CONNECTION_T m_connection[20] __attribute__( ( aligned( 16 ) ) ); // 0x1a0
    int m_anmIndex;                              // 0x420
    int m_bShock;                                // 0x424
};

class ccAutoRingElement : public ccDrawElement
{   // size 0x1a0
public:
    ccRingElement *m_ring;                       // 0x190
    float m_scaleSpd;                            // 0x194
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccDarkElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccDarkElement();
    virtual void Draw();
    ccDarkElement();

    ccClump *m_cmpDark;                          // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccFireBallElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccFireBallElement();
    virtual void Draw();
    ccFireBallElement();

    ccAnm *m_anmBall;                            // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccDarkUpheavalMngrElement : public ccMoveElement
{   // size 0x5c0
public:
    virtual void Main();
    virtual ~ccDarkUpheavalMngrElement();
    ccDarkUpheavalMngrElement( ccSkill *skillPtr, int level );
    ccEffectElement *_Entry( int s );

    ccSkill *m_skillPtr;                         // 0x5a0
    sceVu0FVECTOR m_tPos;                        // 0x5b0
};

class ccThunderFallElement : public ccMoveElement
{   // size 0x5c0
public:

    struct ELEMENT_T
    {   // size 0xc
        ccThunderElement *elm;                       // 0x00
        int interval;                                // 0x04
        int status;                                  // 0x08
    };
    virtual void Main();
    virtual ~ccThunderFallElement();
    void Shock( float *pos );
    ccThunderFallElement( ccSkill *skillPtr, int level );

    ELEMENT_T *m_elements;                       // 0x5a0
    ccSkill *m_skillPtr;                         // 0x5a4
    sceVu0FVECTOR m_tPos;                        // 0x5b0
};

struct S_THUNDER_T
{   // size 0x8
    ccThunderElement *thunder;                   // 0x00
    int status;                                  // 0x04
};

class ccTornadeElement : public ccEffectElement
{   // size 0x210
public:
    virtual void Main();
    virtual ~ccTornadeElement();
    ccTornadeElement( ccSkill *skillPtr, int level );
    void _Level4();
    void _Level3();
    // invented name: makes the next of the tornado's rings in the element of a skill's parameters (retail inlines
    // it in the levels)
    void _Rings( ccSkillParam *param, int level );

    ccSkill *m_skillPtr;                         // 0x190
    sceVu0FMATRIX m_offsets;                     // 0x1a0
    int m_index;                                 // 0x1e0
    sceVu0FVECTOR m_tPos;                        // 0x1f0
    short m_skillType;                           // 0x200
};

class ccPlasmaBallElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccPlasmaBallElement();
    virtual void Draw();
    ccPlasmaBallElement();

    ccAnm *m_anmBall;                            // 0x190
    float m_orgScale;                            // 0x194
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccConvergenceElement : public ccMoveElement
{   // size 0x5d0
public:

    struct ELEMENT_T
    {   // size 0x40
        ccDrawElement *elm;                          // 0x00
        int interval;                                // 0x04
        float cp[2][4] __attribute__( ( aligned( 16 ) ) ); // 0x10
        float time;                                  // 0x30
        int status;                                  // 0x34
        int life;                                    // 0x38
        // invented name: used only by the parked ccConvergenceElement::Main
        // (MATCH-PENDING)
        ccDrawElement *GetElm() { return elm; }
    };
    virtual void Main();
    virtual ~ccConvergenceElement();
    ccConvergenceElement( ccSkill *skillPtr, int attr, int level );
    void MoveSE( float *pos );
    void ShockSE();
    void Shock4( float *_pos );
    void Shock3( float *_pos );

    ELEMENT_T *m_elements;                       // 0x5a0
    ccSkill *m_skillPtr;                         // 0x5a4
    int m_generateSEOne;                         // 0x5a8
    int m_moveSEOne;                             // 0x5ac
    int m_shockSEOne;                            // 0x5b0
    sceVu0FVECTOR m_tPos;                        // 0x5c0
};

class ccIceUpheavalMngrElement : public ccMoveElement
{   // size 0xaf0
public:

    struct ELEMENT_T
    {   // size 0x8
        ccEffectElement *elm;                        // 0x00
        int status;                                  // 0x04
    };
    virtual void Main();
    virtual ~ccIceUpheavalMngrElement();
    void Delete();
    ccIceUpheavalMngrElement( ccSkill *skillPtr, int level );
    int _Entry( int elmMax, int cnt );
    void _Level3();
    void _Level4();
    void _SetupLevel4();
    void _SetupLevel3();

    ccSkill *m_skillPtr;                         // 0x5a0
    ELEMENT_T m_elements[128];                   // 0x5a4
    ccEffectElement *m_bigIce;                   // 0x9a4
    ccAnimateObject m_animateBigIce __attribute__( ( aligned( 16 ) ) ); // 0x9b0
    float m_tPos[4];                             // 0xae0
};

class ccThunderSummonsElement : public ccMoveElement
{   // size 0x1fd0
public:

    struct THUNDER_T
    {   // size 0x440
        ~THUNDER_T();
        THUNDER_T();

        ccThunderElement elm;                        // 0x00
        int status;                                  // 0x430
    };
    virtual void Main();
    virtual ~ccThunderSummonsElement();
    void _Init();
    void _EntryThunder( int num );
    ccThunderSummonsElement( ccSkill *skillPtr, int level );

    THUNDER_T m_thunderTbl[6];                   // 0x5a0
    S_THUNDER_T m_smallThunderTbl[16];           // 0x1f20
    float m_basePos[4];                          // 0x1fa0
    int m_shockSEOne;                            // 0x1fb0
    sceVu0FVECTOR m_tPos;                        // 0x1fc0
};

class ccFallElement : public ccMoveElement
{   // size 0x5c0
public:

    struct ELEMENT_T
    {   // size 0x1c
        ccDrawElement *elm;                          // 0x00
        float height;                                // 0x04
        float radius;                                // 0x08
        float rad;                                   // 0x0c
        int interval;                                // 0x10
        int status;                                  // 0x14
        int seOn;                                    // 0x18
    };
    virtual void Main();
    virtual ~ccFallElement();
    ccFallElement( ccSkill *skillPtr, int atr, int level );
    void Shock( float *pos );

    float SPIRAL_RADIUS;                         // 0x5a0
    float SPIRAL_HEIGHT;                         // 0x5a4
    int m_hitCheck;                              // 0x5a8
    float m_velocity;                            // 0x5ac
    ccSkill *m_skillPtr;                         // 0x5b0
    int m_iceShockSEOne;                         // 0x5b4
    ELEMENT_T *m_elements;                       // 0x5b8
};

class ccIceElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccIceElement();
    virtual void Draw();
    ccIceElement( int type );

    ccClump *m_cmpIce;                           // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccRockElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccRockElement();
    virtual void Draw();
    ccRockElement();

    ccClump *m_cmpRock;                          // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccSummonsSystemElement : public ccMoveElement
{   // size 0x5b0
public:
    virtual void Main();
    virtual ~ccSummonsSystemElement();
    ccSummonsSystemElement( ccSkill *skillPtr, int attr, int level );

    ccMagicCircleElement *m_effCircle;           // 0x5a0
    ccEffectElement *m_effSummon;                // 0x5a4
    ccSkill *m_skillPtr;                         // 0x5a8
};

class ccDarkSummonsElement : public ccMoveElement
{   // size 0x5d0
public:

    struct BALL_T
    {   // size 0x1e0
        ~BALL_T();
        BALL_T();

        ccLightBallElement elm;                      // 0x00
        float spP[4];                                // 0x1a0
        float epP[4];                                // 0x1b0
        float cpP[4];                                // 0x1c0
        int status;                                  // 0x1d0
        float splineTime;                            // 0x1d4
        float addTime;                               // 0x1d8
        int timeMode;                                // 0x1dc
    };

    struct ELEMENT_T
    {   // size 0x200
        ELEMENT_T();
        ~ELEMENT_T();

        ccDarkBatElement elm;                        // 0x00
        int status;                                  // 0x1a0
        sceVu0FVECTOR spP;                           // 0x1b0
        float epP[4];                                // 0x1c0
        float cpP[2][4];                             // 0x1d0
        float splineTime;                            // 0x1f0
        int timeMode;                                // 0x1f4
    };
    virtual void Main();
    virtual ~ccDarkSummonsElement();
    void EntryBat();
    ccDarkSummonsElement( ccSkill *skillPtr, int level );
    void EntryBall( int num );
    void CalcSplinePoint( ccDarkSummonsElement::BALL_T * );

    ELEMENT_T *m_elements;                       // 0x5a0
    int m_batGenerateSE;                         // 0x5a4
    int m_batShockSE;                            // 0x5a8
    int m_smokeGenerateSEOne;                    // 0x5ac
    BALL_T *m_ballTbl;                           // 0x5b0
    ccDarkBallElement *m_darkBall;               // 0x5b4
    sceVu0FVECTOR m_tPos;                        // 0x5c0
};

class ccDarkBallElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccDarkBallElement();
    virtual void Draw();
    ccDarkBallElement();

    ccParticleGenerator *m_gpStar;               // 0x190
    ccParticleGenerator *m_gpConv;               // 0x194
    ccEff *m_effDark;                            // 0x198
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccRingElement : public ccDrawElement
{   // size 0x200
public:
    virtual ~ccRingElement();
    virtual void Draw();
    void SetModel( int Mode );
    ccRingElement( float *VP, float *VR, float *VS, int Mode );

    sceVu0FVECTOR Pos;                           // 0x190
    sceVu0FVECTOR Rot;                           // 0x1a0
    sceVu0FVECTOR Scale;                         // 0x1b0
    sceVu0FVECTOR Spoint;                        // 0x1c0
    char *CMPSTR;                                // 0x1d0
    char *CLUTSTR;                               // 0x1d4
    char *CLUT;                                  // 0x1d8
    unsigned char EnyFlg;                        // 0x1dc
    int Flg;                                     // 0x1e0
    int *FlgP;                                   // 0x1e4
    float Transparency;                          // 0x1e8
    float Tpoint;                                // 0x1ec
    ccStream *Effccsc;                           // 0x1f0
    ccClump *EffCmp;                             // 0x1f4
};

class ccBubbleElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccBubbleElement();
    virtual void Draw();
    ccBubbleElement();

    ccEff *m_bubble;                             // 0x190
    unsigned int m_pat;                          // 0x194
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccWaterSummonsElement : public ccMoveElement
{   // size 0x5c0
public:

    struct ELEMENT_T
    {   // size 0x1b0
        ELEMENT_T();
        ~ELEMENT_T();

        ccBubbleElement elm;                         // 0x00
        int interval;                                // 0x1a0
    };
    virtual void Main();
    virtual ~ccWaterSummonsElement();
    ccWaterSummonsElement( ccSkill *skillPtr, int level );
    void Level4();
    void Level3();

    ELEMENT_T *m_elements;                       // 0x5a0
    ccParticleGenerator *m_gp;                   // 0x5a4
    ccFallElement *m_iceFall;                    // 0x5a8
    sceVu0FVECTOR m_tPos;                        // 0x5b0
};

class ccFireSummonElement : public ccMoveElement
{   // size 0x5c0
public:

    struct ELEMENT_T
    {   // size 0x8
        ccEffectElement *elm;                        // 0x00
        int interval;                                // 0x04
    };
    virtual void Main();
    virtual ~ccFireSummonElement();
    ccFireSummonElement( ccSkill *skillPtr, int level );

    ELEMENT_T *m_elements;                       // 0x5a0
    sceVu0FVECTOR m_tPos;                        // 0x5b0
};

class ccSoilSummonsElement : public ccMoveElement
{   // size 0x5c0
public:

    struct ELEMENT_T
    {   // size 0x1b0
        ~ELEMENT_T();
        ELEMENT_T();

        ccRockElement elm;                           // 0x00
        int status;                                  // 0x1a0
        int interval;                                // 0x1a4
    };
    virtual void Main();
    virtual ~ccSoilSummonsElement();
    ccSoilSummonsElement( ccSkill *skillPtr, int level );

    ELEMENT_T *m_elements;                       // 0x5a0
    sceVu0FVECTOR m_tPos;                        // 0x5b0
};

class ccMagicCircleElement : public ccDrawElement
{   // size 0x1b0
public:
    virtual ~ccMagicCircleElement();
    virtual void Draw();
    ccMagicCircleElement( int attr );
    // invented names: grows or fades the circle towards a limit in the given time
    void ScaleTo( float limit, float time )
    {
        m_scaleSpd = limit / time;
        m_scaleLimit = limit;
    }
    void FadeTo( float limit, float time )
    {
        m_fadeLimit = limit;
        m_fadeSpd = limit / time;
    }
    // invented name: fades the circle out over the given time (retail has no out-of-line copy)
    void FadeOut( float limit, float time )
    {
        m_fadeLimit = limit;
        limit = m_transparency - limit;
        if ( limit <= 0.0f )
        {
            m_fadeSpd = 0.0f;
        }
        else
        {
            m_fadeSpd = limit / -time;
        }
    }

    ccClump *m_cmpCircle;                        // 0x190
    float m_scaleSpd;                            // 0x194
    float m_scaleLimit;                          // 0x198
    float m_fadeSpd;                             // 0x19c
    float m_fadeLimit;                           // 0x1a0
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccGoblinSummonsElement : public ccMoveElement
{   // size 0x5e0
public:

    struct ELEMENT_T
    {   // size 0x2b0
        ELEMENT_T();
        ~ELEMENT_T();

        ccParticleGenerator *gp;                     // 0x00
        ccStarElement star __attribute__( ( aligned( 16 ) ) ); // 0x10
        int status;                                  // 0x220
        sceVu0FVECTOR pos;                           // 0x230
        float splineTime;                            // 0x240
        float splineSpd;                             // 0x244
        float cp[2][4] __attribute__( ( aligned( 16 ) ) ); // 0x250
        float cpP[2][4];                             // 0x270
        float ep[4];                                 // 0x290
        float epP[4];                                // 0x2a0
    };

    struct STAR_T
    {   // size 0x220
        STAR_T();
        ~STAR_T();

        ccStarElement elm;                           // 0x00
        int interval;                                // 0x210
        int status;                                  // 0x214
    } __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
    virtual void Main();
    virtual ~ccGoblinSummonsElement();
    ccGoblinSummonsElement( ccSkill *skillPtr, int level );
    void _EntryElement( int n );

    float m_genPos[4];                           // 0x5a0
    float m_genPosP[4];                          // 0x5b0
    ELEMENT_T *m_elements;                       // 0x5c0
    STAR_T *m_starTbl;                           // 0x5c4
    sceVu0FVECTOR m_tPos;                        // 0x5d0
};

class ccNeedleElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccNeedleElement();
    virtual void Draw();
    ccNeedleElement();

    ccClump *m_needle;                           // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ROOTS_T
{   // size 0x10
    float pos[4];                                // 0x00
};

class ccTreeSummonsElement : public ccMoveElement
{   // size 0x650
public:

    struct NEEDLE_T
    {   // size 0x1e0
        NEEDLE_T();
        ~NEEDLE_T();

        ccNeedleElement elm;                         // 0x00
        int interval;                                // 0x1a0
        int status;                                  // 0x1a4
        float cp[2][4] __attribute__( ( aligned( 16 ) ) ); // 0x1b0
        float splineTime;                            // 0x1d0
    };
    virtual void Main();
    virtual ~ccTreeSummonsElement();
    ccTreeSummonsElement( ccSkill *skillPtr, int level );

    NEEDLE_T *m_needleTbl;                       // 0x5a0
    ROOTS_T m_rootsTbl[8] __attribute__( ( aligned( 16 ) ) ); // 0x5b0
    ccParticleGenerator *m_gpLeaf;               // 0x630
    ccClump *m_cmpTree;                          // 0x634
    ccAnm *m_anmRoots;                           // 0x638
    float m_treeAlpha;                           // 0x63c
    float m_tPos[4];                             // 0x640
};

class ccBlantchElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccBlantchElement();
    virtual void Draw();
    ccBlantchElement();

    ccClump *m_cmpTree;                          // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccExplodeElement : public ccDrawElement
{   // size 0x1a0
public:
    virtual ~ccExplodeElement();
    virtual void Draw();
    ccExplodeElement( int attr );

    ccAnm *m_anm;                                // 0x190
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccEnergyGrowElement : public ccDrawElement
{   // size 0x250
public:
    virtual void Main();
    virtual ~ccEnergyGrowElement();
    virtual void Draw();
    void _Entry( int n );
    ccEnergyGrowElement( float *gp, float *vp, float *rp, float *fp, int type );

    ccEff m_energy;                              // 0x190
    ENERGY_T *m_energyTbl;                       // 0x200
    int m_tblNum;                                // 0x204
    int m_genV;                                  // 0x208
    int m_genA;                                  // 0x20c
    float m_genRnd;                              // 0x210
    float m_movV;                                // 0x214
    float m_movA;                                // 0x218
    float m_movMax;                              // 0x21c
    float m_movRnd;                              // 0x220
    float m_radius;                              // 0x224
    float m_radV;                                // 0x228
    float m_radMax;                              // 0x22c
    float m_radRnd;                              // 0x230
    float m_fadeIn;                              // 0x234
    float m_noFade;                              // 0x238
    float m_fadeOut;                             // 0x23c
    float m_fadeRnd;                             // 0x240
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

class ccSoilUpheavalMngrElement : public ccMoveElement
{   // size 0x5c0
public:
    virtual void Main();
    virtual ~ccSoilUpheavalMngrElement();
    void _Level4();
    void _Level3();
    ccEffectElement *_Entry( int s );
    // retail has no out-of-line copy: expanded in ccUpheavalElementGenerate
    ccSoilUpheavalMngrElement( ccSkill *skillPtr, int level );

    ccSkill *m_skillPtr;                         // 0x5a0
    sceVu0FVECTOR m_tPos;                        // 0x5b0
};

class ccDarkHandElement : public ccDrawElement
{   // size 0x1b0
public:
    virtual ~ccDarkHandElement();
    virtual void Draw();
    ccDarkHandElement();

    ccAnm *m_hand;                               // 0x190
    sceVu0FVECTOR m_offset;                      // 0x1a0
};

class ccTornadeObjectCtrlElement : public ccEffectElement
{   // size 0x1a0
public:
    ccEffectElement *m_element;                  // 0x190
    short m_rotSpeed[4];                         // 0x194
    float m_radius;                              // 0x19c
};

class ccTreeUpheavalElement : public ccDrawElement
{   // size 0x230
public:
    virtual ~ccTreeUpheavalElement();
    virtual void Draw();
    ccTreeUpheavalElement( int type );

    ccClump m_tree;                              // 0x190
};

class ccSoilUpheavalElement : public ccDrawElement
{   // size 0x230
public:
    virtual ~ccSoilUpheavalElement();
    virtual void Draw();
    ccSoilUpheavalElement( int type );
    // invented name: the fragments, light and flash of the rock bursting from the ground
    void _Burst();

    ccClump m_rock;                              // 0x190
};
ccEffectElement *effResistantShield( ccChar *ch, int type, float *scale );
ccEffectElement *ccSkillTornadeElementsGenerate( ccSkill *skillPtr, int level );
ccEffectElement *ccUpheavalElementGenerate( ccSkill *skillPtr, int level );
ccEffectElement *ccConvergenceElementGenerate( ccSkill *skillPtr, int attr, int level );
void effSummonRingElement( float *pos, float *dirc, int type );
void effThunderShock( float *pos, int type );
ccEffectElement *ccFallElementGenerate( ccSkill *skillPtr, int atr, int level );
ccEffectElement *ccSummonsElementGenerate( ccSkill *skillPtr, int attr, int level );
ccEffectElement *effExplode3( float *pos, float *spd, float scale, int attr );
ccEffectElement *effResistantShield( ccChar *ch, int type, int size );
ccEffectElement *effEnergyGrow( float *pos, float *gp, float *vp, float *rp, float *fp, int life, int type );

#endif // EFFECT2_H

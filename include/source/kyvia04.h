// kyvia04.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef KYVIA04_H
#define KYVIA04_H

#include "source/boss.h"
#include "sdk/sce.h"
#include "source/bosseff.h"

class ccChar;
class ccBossKyvia04;
class kyviaCore;
class ccBossEffCinemaFade;
class ccClump;
class ccAnm;
class ccParticleGenerator;
class ccCoord;
class ccTscb;

class ccBossKyvia04 : public ccBoss
{   // size 0x29890
public:
    virtual ~ccBossKyvia04();
    virtual void Main();
    virtual void Move();
    virtual void Action();
    virtual void Think();
    virtual void Slave();
    void ThunderboltAtk();
    ccChar *KyviaRndTarget();
    int CheckDmgSmokeEff();
    void InitWallGpStart();
    void SwitchDeadCheck();
    void SwitchActionPattern();
    void DeadKyviaCam();
    void KyviaSwitchActionPattern();
    int CheckCorePoint();
    void CheckDiscMove();
    void SwitchGateOFF( int gateNum );
    void HandAtk();
    void SwitchGateON( int gateNum );
    void DeadKyviaRipus();
    void TogetherCharPos( float *Pos, int ExFlg );
    ccBossKyvia04( int kLv );
    void BIGMegidFlame();
    void DeadCheck();
    void LightAtk();
    void SetBPos();
    // invented name: the point at time t on the spline through p1..p4, t being Btime when it is 0 (retail
    // inlines it in LightAtk; t2 and t3 are its own temporaries, which the debug info does not record)
    void SplinePoint( float *out, float *p1, float *p2, float *p3, float *p4, float t )
    {
        float b1;
        float b2;
        float b3;
        float b4;
        float t2;
        float t3;

        if ( t == 0.0f )
        {
            t = Btime;
        }
        t2 = t * t;
        t3 = t2 * t;
        b1 = t3 * -0.5f + t2 - t * 0.5f;
        b2 = t3 * 1.5f + t2 * -2.5f + 1.0f;
        b3 = t * 0.5f + ( t3 * -1.5f + t2 * 2.0f );
        b4 = t3 * 0.5f - t2 * 0.5f;
        out[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
        out[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
        out[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
        out[3] = 1.0f;
    }
    int KyviaScene();
    static int KyviaMagicalBallDamage( float *pos, int atkFlg );
    unsigned char ThunderSound();
    void Skill_Atk();
    void MegidFlame();
    void HellE_Atk();
    static void Kyvia_HellE_Damage( ccChar *target );
    static int KyviaMagicDamage( float * );
    int EntrySlave( int sn, int on );
    void ThunderDmg();
    void DeadKyviaVoice();
    void MagicBallAtk();
    static ccBossKyvia04 *KYVIATHIS;
    static kyviaCore *CORE_THIS;

    ccBossEffCinemaFade *CinemaFade;             // 0x29350
    ccClump *clumpx;                             // 0x29354
    ccClump *clumpw;                             // 0x29358
    ccAnm *anmw;                                 // 0x2935c
    ccAnm *DiscAnm;                              // 0x29360
    sceVu0FVECTOR DiscPos;                       // 0x29370
    short DiscLV;                                // 0x29380
    short DiscMaxLV;                             // 0x29382
    sceVu0FVECTOR CamPos;                        // 0x29390
    float dummypos[4];                           // 0x293a0
    float tesPOS[4];                             // 0x293b0
    float tesDIRC[4];                            // 0x293c0
    float SndPOS_L[4];                           // 0x293d0
    float SndPOS_R[4];                           // 0x293e0
    int AtkPatMode;                              // 0x293f0
    sceVu0FVECTOR LPos;                          // 0x29400
    float LOffset[4];                            // 0x29410
    float LPoint[6][4];                          // 0x29420
    float LChar[3][4];                           // 0x29480
    float LBpos[3][4];                           // 0x294b0
    float LBposSub[3][4];                        // 0x294e0
    ccParticleGenerator *gp;                     // 0x29510
    ccParticleGenerator * Bgp[3];                // 0x29514
    ccParticleGenerator * Bgp2[3];               // 0x29520
    float Btime;                                 // 0x2952c
    float AddTime;                               // 0x29530
    float SubBtime;                              // 0x29534
    int ThunderType;                             // 0x29538
    int ThunderTime;                             // 0x2953c
    ThunderData dat;                             // 0x29540
    ThunderData Sdat;                            // 0x29580
    short T_NUM;                                 // 0x295c0
    int T_Range;                                 // 0x295c4
    ccParticleGenerator *ThunderGp;              // 0x295c8
    int MaxHP;                                   // 0x295cc
    int SwitchHp;                                // 0x295d0
    int HpProccess;                              // 0x295d4
    int DmgAnmFlg;                               // 0x295d8
    sceVu0FVECTOR DedDmgVec;                     // 0x295e0
    float DeadSetPos[4];                         // 0x295f0
    ccParticleGenerator * DmgGp[4];              // 0x29600
    ccParticleGenerator *DeadGp;                 // 0x29610
    ccParticleGenerator * RebirthGp[6];          // 0x29614
    float CamRotX;                               // 0x2962c
    unsigned char EffCameraFlg;                  // 0x29630
    sceVu0FVECTOR MoveTransfer;                  // 0x29640
    float Z;                                     // 0x29650
    float Y;                                     // 0x29654
    float X;                                     // 0x29658
    sceVu0FMATRIX Atk_mat;                       // 0x29660
    float Atk_vec[4];                            // 0x296a0
    float QuakeVector[4];                        // 0x296b0
    int timeMode;                                // 0x296c0
    int BeamCount;                               // 0x296c4
    sceVu0FVECTOR SPoint;                        // 0x296d0
    kyviaCore *SlaveCore;                        // 0x296e0
    sceVu0FMATRIX CoreAppearPos;                 // 0x296f0
    int CoreLvCount;                             // 0x29730
    sceVu0FMATRIX WallPos;                       // 0x29740
    float WallPos2[4][4];                        // 0x29780
    ccParticleGenerator * WallGp[4];             // 0x297c0
    ccParticleGenerator * WallGp2[4];            // 0x297d0
    ccParticleGenerator * CoreAppGp[4];          // 0x297e0
    ccParticleGenerator * CoreAppGp2[4];         // 0x297f0
    int WallGpFlg;                               // 0x29800
    ENTRYAFTERIMAGE_T t __attribute__( ( aligned( 16 ) ) ); // 0x29810
    unsigned char StFlg;                         // 0x29860
    int AFcou;                                   // 0x29864
    int AFtiming;                                // 0x29868
    unsigned int DefaultARGB;                    // 0x2986c
    unsigned int ExARGB;                         // 0x29870
    ccCoord *coord;                              // 0x29874
    short WaitDiscCount;                         // 0x29878
    unsigned char LiveFlg;                       // 0x2987a
    unsigned char FightFlg;                      // 0x2987b
    short NowPoint;                              // 0x2987c
    short MaxPoint;                              // 0x2987e
    int StageID;                                 // 0x29880
    int FadeNum;                                 // 0x29884
};
void ccThKyvia04( ccTscb *tscb );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern short Skill_KYVIA_VARIOUS[7];

#endif // KYVIA04_H

// kyvia01.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef KYVIA01_H
#define KYVIA01_H

#include "source/boss.h"
#include "sdk/sce.h"

class kyviaCore;
class ccClump;
class ccAnm;
class ccParticleGenerator;
class ccCoord;
class ccTscb;

class ccBossKyvia01 : public ccBoss
{   // size 0x296a0
public:
    virtual ~ccBossKyvia01();
    virtual void Main();
    virtual void Action();
    virtual void Think();
    virtual void Slave();
    void CheckDiscMove();
    void HandAtk();
    ccBossKyvia01( int kLv );
    void LightAtk();
    void SetBPos();
    int CheckDmgSmokeEff();
    void SwitchDeadCheck();
    void SwitchActionPattern();
    void DeadKyviaCam();
    void DeadKyviaVoice();
    int EntrySlave( int sn, int on );
    static int KyviaMagicDamage( float * );
    void MegidFlame();
    static kyviaCore *CORE_THIS;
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

    ccClump *clumpx;                             // 0x29350
    ccClump *clumpw;                             // 0x29354
    ccAnm *anmw;                                 // 0x29358
    ccAnm *DiscAnm;                              // 0x2935c
    float DiscPos[4];                            // 0x29360
    short DiscLV;                                // 0x29370
    short DiscMaxLV;                             // 0x29372
    sceVu0FVECTOR CamPos;                        // 0x29380
    float dummypos[4];                           // 0x29390
    float tesPOS[4];                             // 0x293a0
    float tesDIRC[4];                            // 0x293b0
    float SndPOS_L[4];                           // 0x293c0
    float SndPOS_R[4];                           // 0x293d0
    int AtkPatMode;                              // 0x293e0
    sceVu0FVECTOR LPos;                          // 0x293f0
    float LOffset[4];                            // 0x29400
    float LPoint[6][4];                          // 0x29410
    float LChar[3][4];                           // 0x29470
    float LBpos[3][4];                           // 0x294a0
    float LBposSub[3][4];                        // 0x294d0
    ccParticleGenerator *gp;                     // 0x29500
    ccParticleGenerator * Bgp[3];                // 0x29504
    ccParticleGenerator * Bgp2[3];               // 0x29510
    float Btime;                                 // 0x2951c
    float AddTime;                               // 0x29520
    float SubBtime;                              // 0x29524
    int MaxHP;                                   // 0x29528
    int SwitchHp;                                // 0x2952c
    int HpProccess;                              // 0x29530
    int DmgAnmFlg;                               // 0x29534
    sceVu0FVECTOR DedDmgVec;                     // 0x29540
    ccParticleGenerator * DmgGp[4];              // 0x29550
    ccParticleGenerator *DeadGp;                 // 0x29560
    float CamRotX;                               // 0x29564
    unsigned char EffCameraFlg;                  // 0x29568
    sceVu0FVECTOR MoveTransfer;                  // 0x29570
    float Z;                                     // 0x29580
    float Y;                                     // 0x29584
    float X;                                     // 0x29588
    sceVu0FMATRIX Atk_mat;                       // 0x29590
    float Atk_vec[4];                            // 0x295d0
    float QuakeVector[4];                        // 0x295e0
    int timeMode;                                // 0x295f0
    int BeamCount;                               // 0x295f4
    sceVu0FVECTOR SPoint;                        // 0x29600
    kyviaCore *SlaveCore;                        // 0x29610
    ENTRYAFTERIMAGE_T t __attribute__( ( aligned( 16 ) ) ); // 0x29620
    unsigned char StFlg;                         // 0x29670
    int AFcou;                                   // 0x29674
    int AFtiming;                                // 0x29678
    unsigned int DefaultARGB;                    // 0x2967c
    unsigned int ExARGB;                         // 0x29680
    ccCoord *coord;                              // 0x29684
    short WaitDiscCount;                         // 0x29688
    unsigned char LiveFlg;                       // 0x2968a
    short NowPoint;                              // 0x2968c
    short MaxPoint;                              // 0x2968e
    unsigned char DiscExFlg;                     // 0x29690
};
void ccThKyvia01( ccTscb *tscb );

#endif // KYVIA01_H

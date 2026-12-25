// bosscam.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOSSCAM_H
#define BOSSCAM_H

#include "sdk/sce.h"

class ccChar;

class ccBossCam
{   // size 0x140
public:
    // invented name: retail's kyvia constructors load the value before the camera, as a helper's argument
    void SetZrotControl( unsigned char f ) { ZrotControlFlg = f; }

    void SetRotXLimit( float rot );
    void QuakeCam( float *vec );
    void SetMode( int mode, float SetRenge, float *SetHi, ccChar *tmpchar );
    void SetTransfer();
    int CheckMoveCamera();
    void Pad_Control();
    void GetPosViewDirc( float *SetRot );
    ~ccBossCam();
    ccBossCam( float *pos, float (*view)[4] );
    void SetFreeCamPosView( float *pos, float *view );
    void CamMain();
    // invented name: sets InitLock (retail evaluates the camera before the value, as an inline setter does)
    void SetInitLock( unsigned char f ) { InitLock = f; }
    float CamZRotDeg2Dad( short memDircZ, short deg );

    unsigned char lock;                          // 0x00
    unsigned char InitLock;                      // 0x01
    unsigned char QuakeFlg;                      // 0x02
    unsigned char RenXrotFlg;                    // 0x03
    int ResetFlg;                                // 0x04
    sceVu0FVECTOR CamView;                       // 0x10
    float CamPos[4];                             // 0x20
    float CamRot[4];                             // 0x30
    float TempCamView[4];                        // 0x40
    float TempCamPos[4];                         // 0x50
    float TempCamRot[4];                         // 0x60
    float NewPos[4];                             // 0x70
    float OldPos[4];                             // 0x80
    float (*PView)[4];                           // 0x90
    float (*PPos)[4];                            // 0x94
    float (*TempPPos)[4];                        // 0x98
    sceVu0FVECTOR transfer;                      // 0xa0
    float MoveTransfer[4];                       // 0xb0
    float Quakevector[4];                        // 0xc0
    int Range;                                   // 0xd0
    int HiRange;                                 // 0xd4
    float MaxRenge;                              // 0xd8
    float Xrot;                                  // 0xdc
    // invented name: the camera's X rotation (retail loads it ahead of the constants it is compared with)
    float GetXrot() { return Xrot; }
    short deg;                                   // 0xe0
    short memDircZ;                              // 0xe2
    short RemitRotMax;                           // 0xe4
    short RemitRot;                              // 0xe6
    int count;                                   // 0xe8
    int Pushcount;                               // 0xec
    float RotZ[4];                               // 0xf0
    float ZrotCont;                              // 0x100
    float BasisRot;                              // 0x104
    float LimitRot;                              // 0x108
    int CameraType;                              // 0x10c
    float ExVec[4];                              // 0x110
    unsigned char ExFlg;                         // 0x120
    float ExTransfer;                            // 0x124
    char ExLock;                                 // 0x128
    unsigned char ZrotControlFlg;                // 0x129
    ccChar *tempChar;                            // 0x12c
    float (*test)[4];                            // 0x130
};

#endif // BOSSCAM_H

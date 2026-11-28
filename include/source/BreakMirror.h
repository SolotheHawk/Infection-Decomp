// BreakMirror.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BREAKMIRROR_H
#define BREAKMIRROR_H

class ccStream;
class ccClump;
class ccBoss02Slave;

class BreakMirror
{   // size 0x16f0
public:
    void SetData();
    void Mbreak();
    void SetStream( ccStream *Setccs, int ID );
    unsigned char CheckAnmEnd();
    void MainMirror();
    ~BreakMirror();
    BreakMirror();
    void EndData();

    ccClump * Mirclump[60];                      // 0x00
    char * CluName[5];                           // 0xf0
    int flg;                                     // 0x104
    int cou;                                     // 0x108
    ccStream *ccsc;                              // 0x10c
    char f;                                      // 0x110
    unsigned char SetPointFlg;                   // 0x111
    float g;                                     // 0x114
    float dt;                                    // 0x118
    float bound;                                 // 0x11c
    float V0[60];                                // 0x120
    float theta[60];                             // 0x210
    float Zrot[60];                              // 0x300
    float AX;                                    // 0x3f0
    float AZ;                                    // 0x3f4
    float VX[60];                                // 0x3f8
    float VZ[60];                                // 0x4e8
    float X[60];                                 // 0x5d8
    float Z[60];                                 // 0x6c8
    float spin[60][4] __attribute__( ( aligned( 16 ) ) ); // 0x7c0
    float m_pos[60][4];                          // 0xb80
    float m_rot[60][4];                          // 0xf40
    float m_scale[60][4];                        // 0x1300
    float Nut_Pos[4];                            // 0x16c0
    float Nut_Rot[4];                            // 0x16d0
    ccBoss02Slave *SlaveMaster;                  // 0x16e0
};

#endif // BREAKMIRROR_H

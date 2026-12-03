// lattice.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LATTICE_H
#define LATTICE_H

#include "source/camera.h"
#include "sdk/sce.h"

union ccQW;

class ccLattice
{   // size 0x740
public:
    void Disp();
    void NextVertex();
    void Init( int n, int c );
    void ClearCnt();
    ccLattice( int n, int c );
    void MakePacket( int x, int a, int b, int k );
    ~ccLattice();
    void SetPos( float *pos, int number );
    void SendPacket();
    // invented names: ask for a clear (ccSpcChar::ClearArmsEffect), and restart the vertex count
    // (ccSpcChar::ResetArmsEffect); retail loads the lattice pointer before the stored constant
    void RequestClear() { cFlag = 1; }
    void ResetCnt()
    {
        iNum = 0;
        iFlag = 0;
    }
    // invented name: clears every vertex's calculated flags
    void ClearCalcFlag()
    {
        int i;
        int j;

        for ( i = 0; i < maxX; i++ )
        {
            for ( j = 0; j < maxY; j++ )
            {
                vertex[i].calcFlag[j] = 0;
            }
        }
    }

    short nFlag;                                 // 0x00
    short num;                                   // 0x02
    int color;                                   // 0x04
    int packetSize;                              // 0x08
    float sortZ;                                 // 0x0c
    short maxX;                                  // 0x10
    short maxY;                                  // 0x12
    short subdivisionX;                          // 0x14
    short subdivisionY;                          // 0x16
    short alpha;                                 // 0x18
    short flip;                                  // 0x1a
    ccLatticeVertex vertex[16];                  // 0x20
    u_long128 *colorTbl;                         // 0x720
    ccQW *packetTop;                             // 0x724
    short iNum;                                  // 0x728
    short iFlag;                                 // 0x72a
    short cFlag;                                 // 0x72c
    short head;                                  // 0x72e
    short tail;                                  // 0x730
};

#endif // LATTICE_H

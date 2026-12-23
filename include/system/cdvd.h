// cdvd.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef CDVD_H
#define CDVD_H

#include "sdk/sce.h"

struct sceCdRMode;

class ccCdvd
{   // size 0x1c4
public:
    ccCdvd();
    int ReadSt( unsigned int sectSize, void *buf );
    int Read2( unsigned int lsn, unsigned int sectSize, void *buf );
    void StStart( unsigned int lsn );
    void StInit();
    // invented names: the read mode's fields (retail loads ccCd before the spindle constant, ccCdInit)
    void SetTryCount( unsigned char n ) { cdMode.trycount = n; }
    void SetSpindle( unsigned char n ) { cdMode.spindlctrl = n; }
    void SetDataPattern( unsigned char n ) { cdMode.datapattern = n; }

    sceCdRMode cdMode;                           // 0x00
    unsigned int sectNum;                        // 0x04
    unsigned int readlsn;                        // 0x08
    sceCdlFILE fpData;                           // 0x0c
    sceCdlFILE fpSound;                          // 0x30
    sceCdlFILE fpStream[5];                      // 0x54
    sceCdlFILE fpStreamP[5];                     // 0x108
    sceCdCLOCK clock;                            // 0x1bc
};
void ccLoadModule( char *name, int args, char *argp );
void ccCdInit();
extern ccCdvd *ccCd;    // cdvd.cpp

int ccCdStRead( unsigned int sectSize, void *buf, unsigned int breath, unsigned int &readlsn, sceCdRMode &cdMode );

#endif // CDVD_H

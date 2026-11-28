// sysframe.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSFRAME_H
#define SYSFRAME_H

struct ccFBTex;
struct ccFBSwapTbl;
struct ccBltGrpTbl;
class ccBltGrpChunk;

struct ccFBTex
{   // size 0x14
    ccFBTex *next;                               // 0x00
    ccFBTex *back;                               // 0x04
    int adrs;                                    // 0x08
    int size;                                    // 0x0c
    short type;                                  // 0x10
    short pad0;                                  // 0x12 (named so in the retail debug info)
};

struct ccFBPage
{   // size 0x4
    short adrs;                                  // 0x00
    short count;                                 // 0x02
};

class ccFrameBuffer
{   // size 0x84c
public:
    ccFrameBuffer();

    ccFBTex root;                                // 0x00
    ccFBTex free;                                // 0x14
    ccFBTex page;                                // 0x28
    ccFBSwapTbl *swapTblRoot;                    // 0x3c
    unsigned int bltGrpNum;                      // 0x40
    ccBltGrpTbl *bltGrpTbl;                      // 0x44
    ccFBPage fbPage[512];                        // 0x48
    ccBltGrpChunk *bltGrpChunkRoot;              // 0x848
};
int ccGetTexBuffSizeSub( unsigned char psm, unsigned short w, unsigned short h );
short ccGetBuffAdrs( unsigned char type, short fx, short fy );
short ccGetPageAdrs( unsigned char type, short fx, short fy );
unsigned int ccGetTexTransSize( unsigned char psm, unsigned short w, unsigned short h );
unsigned short ccGetTexTransW( unsigned char psm, unsigned short w );

#endif // SYSFRAME_H

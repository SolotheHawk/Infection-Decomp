// sysblt.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSBLT_H
#define SYSBLT_H

#include "sdk/sce.h"

class ccLayer;
class ccBltData;
struct _sceDmaTag;

class ccBltGrp
{   // size 0x8
public:
    void SetBuffAdrs( short adrs );
    void AddLoadImageDL( ccLayer *layer );
    ccBltGrp();
    ~ccBltGrp();
    void AddBltInfo( ccBltData *blt );

    ccBltData *infoRoot;                         // 0x00
    ccBltData *infoEnd;                          // 0x04
};

// invented name: ccBltData::flag's lock bit: a locked image isn't sent
#define CC_BLT_LOCK 0x02

class ccBltData
{   // size 0x28
public:
    void MakePacketLoadDataSub( ccLayer *layer, _sceDmaTag *tag );
    void SetDataAdrs( u_long128 *dataAdrs );
    void MakePacketLoadDataSub( ccLayer *layer, int num, _sceDmaTag *tag );
    void Init( unsigned char type, unsigned char psm, unsigned short w, unsigned short h );
    void LoadData();
    ccBltData();
    // invented inline: allocates an image already set up (ccKanji::Init)
    ccBltData( unsigned char type, unsigned char psm, unsigned short w, unsigned short h ) { Init( type, psm, w, h ); }
    ~ccBltData();
    // invented name: the image's GS base pointers, both the same (retail inlines it in the texture and clut
    // chunks' SetBuffAdrs, holding the block's address once)
    void SetBuffBase( short adrs ) { bitbltbuf.DBP = bitbltbuf.SBP = adrs; }
    // invented names: send the image (or num images from this one) unless it is locked (retail inlines both
    // in ccBltGrpChunk::MakePacketLoadData, num read before the lock bit)
    void SendUnlocked( ccLayer *layer, _sceDmaTag *tag = 0 )
    {
        if ( ~flag & CC_BLT_LOCK )
        {
            MakePacketLoadDataSub( layer, tag );
        }
    }
    void SendUnlocked( ccLayer *layer, int num, _sceDmaTag *tag = 0 )
    {
        if ( ~flag & CC_BLT_LOCK )
        {
            MakePacketLoadDataSub( layer, num, tag );
        }
    }

    ccBltData *next;                             // 0x00
    u_long128 *dataAdrs;                         // 0x04
    unsigned int dataSize;                       // 0x08
    short buffSize;                              // 0x0c
    unsigned char type;                          // 0x0e
    unsigned char flag;                          // 0x0f
    sceGsBitbltbuf bitbltbuf;                    // 0x10
    sceGsTrxreg trxreg;                          // 0x18
    unsigned char dupFlag;                       // 0x20
};

#endif // SYSBLT_H

// sysdl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSDL_H
#define SYSDL_H

#include "sdk/sce.h"

struct ccDrawPacketTag;
struct _sceDmaTag;
class ccDrawPacket;
struct ccDrawPacketGrp;

struct ccDrawPacketTag
{   // size 0x10
    ccDrawPacketTag *next;                       // 0x00
    ccDrawPacketTag * *grpRootPtr;               // 0x04
    unsigned int size;                           // 0x08
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

class ccDrawPacket
{   // size 0x10
public:
    ccDrawPacket() {}
    // retail expands the call of Init into InitCCSys's `new` (no local holds the packet)
    ccDrawPacket( int size ) { Init( size ); }
    ccDrawPacketTag *GetFreeWork( int size, ccDrawPacketTag * & );
    static void UnifyFreeWorkAll();
    void Init( int size );
    static _sceDmaTag *SearchFreeWork( int size, ccDrawPacketTag * &grpRoot, int csize1 );
    static void *GetCheckWork( int size, ccDrawPacketTag * &grpRoot, int csize1 );  // invented name (inline, below)
    static void *MakeCheckTag( int size, ccDrawPacketTag * &grpRoot, int csize1 );  // invented name (inline, below)
    void UnifyFreeWork();   // invented name: merges neighbouring free tags (inline, sysdl.cpp)
    static void FreeTag( ccDrawPacketTag *tag, unsigned int size );  // invented name (inline, sysdl.cpp)
    static void ReleaseCheckWork( int size );  // invented name (inline, sysdl.cpp)
    static unsigned short delGrpNum;
    static ccDrawPacketTag *checkTag;
    static int checkSize;
    static ccDrawPacketTag * *checkRoot;
    static unsigned char *checkAdrs;
    static ccDrawPacketTag * delGrpTbl[64];
    static ccDrawPacket *root;

    ccDrawPacket *next;                          // 0x00
    ccDrawPacketTag *searchTop;                  // 0x04
    ccDrawPacketTag *workTop;                    // 0x08
    ccDrawPacketTag *workEnd;                    // 0x0c
};

struct ccDrawPacketGrp
{   // size 0xc
    ccDrawPacketTag *grpRoot;                    // 0x00
    _sceDmaTag *dtag0;                           // 0x04
    _sceDmaTag *dtag1;                           // 0x08
};

class ccDrawPacketCtrl
{   // size 0x20
public:
    void *GetWork( int size );
    ccDrawPacketCtrl();
    // inline in retail: ~ccLayer expands it at 0x108470 (a null test on &packetCtrl, the used group's tags
    // unlinked, the drawn group's tags queued in ccDrawPacket::delGrpTbl). Its existence alone shapes every
    // inline ccLayer constructor: the layer under construction stays in a stack slot (ccLayer( pri, view )
    // in WORLD_MAN::GO, ccNoiz, fontInit, ccShadowPacket) and new tests __nw's result directly. The body
    // goes in with syslayer.cpp, its one user
    ~ccDrawPacketCtrl();
    void AddPacketBack(_sceDmaTag *, _sceDmaTag *);
    // invented name, the mirror of AddPacketBack (merged copy at 0x108160): puts a tag list in front of the
    // group being built. A tag whose id is refe, ref, refs or call (mask 0x39) names its data elsewhere, so the
    // link goes in the tag after its qwc of data
    void AddPacketFront( _sceDmaTag *headTag, _sceDmaTag *tailTag );

    // invented name: empties the drawn group, makes it the one built next, and draws the other (retail inlines it
    // in ccLayer::AddAll)
    inline void SwapGrp();

    ccDrawPacketGrp *useGrp;                     // 0x00
    ccDrawPacketGrp *drawGrp;                    // 0x04
    ccDrawPacketGrp grp[2];                      // 0x08
};

// invented name: size bytes behind a new tag for the group, which becomes the area checked last. Its own function: the
// caller's size isn't changed (ccRasterNoize::MakePacket works its sum out again for SearchFreeWork)
inline void *ccDrawPacket::MakeCheckTag( int size, ccDrawPacketTag * &grpRoot, int csize1 )
{
    ccDrawPacketTag *tag;
    unsigned char *adrs;

    tag = (ccDrawPacketTag *)checkAdrs;
    checkTag->size = checkAdrs - (unsigned char *)checkTag;
    csize1 += sizeof( ccDrawPacketTag );
    tag->size = csize1;
    tag->grpRootPtr = &grpRoot;
    tag->next = grpRoot;
    grpRoot = tag;
    size += 16;
    adrs = (unsigned char *)tag + size;
    csize1 -= size;
    if ( (unsigned int)csize1 <= sizeof( ccDrawPacketTag ) * 2 )
    {
        checkSize = 0;
    }
    else
    {
        checkAdrs = adrs;
        checkSize = csize1 - sizeof( ccDrawPacketTag );
        checkRoot = &grpRoot;
        checkTag = tag;
    }
    return tag + 1;
}

// invented name: size bytes of packet work for the group whose tags hang off grpRoot, from the area checked last
// when it has room (csize1: what is left there); no out-of-line copy survives
inline void *ccDrawPacket::GetCheckWork( int size, ccDrawPacketTag * &grpRoot, int csize1 )
{
    unsigned char *adrs;

    if ( !csize1 || csize1 < size )
    {
        return SearchFreeWork( size, grpRoot, csize1 );
    }
    if ( checkRoot != &grpRoot )
    {
        return MakeCheckTag( size, grpRoot, csize1 );
    }
    checkSize = csize1 - size;
    adrs = checkAdrs;
    checkAdrs = adrs + size;
    return adrs;
}

inline void ccDrawPacketCtrl::AddPacketFront( _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    _sceDmaTag *tag;

    if ( useGrp->dtag0 )
    {
        tag = tailTag;
        if ( ( 1 << ( tag->id >> 4 ) ) & 0x39 )
        {
            tag += tag->qwc + 1;
        }
        tag->next = useGrp->dtag0;
        useGrp->dtag0 = headTag;
    }
    else
    {
        useGrp->dtag0 = headTag;
        useGrp->dtag1 = tailTag;
    }
}

#endif // SYSDL_H

// sysdl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSDL_H
#define SYSDL_H

#include "sdk/sce.h"

struct ccDrawPacketTag;
class ccDrawPacket;
struct ccDrawPacketGrp;

class ccDrawPacket
{   // size 0x10
public:
    ccDrawPacketTag *GetFreeWork( int size, ccDrawPacketTag * & );
    static void UnifyFreeWorkAll();
    void Init( int size );
    static _sceDmaTag *SearchFreeWork( int size, ccDrawPacketTag * &grpRoot, int csize1 );
    static void *GetCheckWork( int size, ccDrawPacketTag * &grpRoot, int csize1 );  // invented name (inline, sysdl.cpp)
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
    void AddPacketBack(_sceDmaTag *, _sceDmaTag *);
    // invented name, the mirror of AddPacketBack (merged copy at 0x108160): puts a tag list in front of the
    // group being built. A tag whose id is refe, ref, refs or call (mask 0x39) names its data elsewhere, so the
    // link goes in the tag after its qwc of data. Inline, defined in fade.cpp, its one user so far: a body
    // here moves area01's EVENTAREA01 constructor (AGENTS.md, inline context)
    void AddPacketFront( _sceDmaTag *headTag, _sceDmaTag *tailTag );

    ccDrawPacketGrp *useGrp;                     // 0x00
    ccDrawPacketGrp *drawGrp;                    // 0x04
    ccDrawPacketGrp grp[2];                      // 0x08
};

#endif // SYSDL_H

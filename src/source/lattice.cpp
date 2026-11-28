// lattice.cpp -- ccLattice: a grid of vertices drawn as GS packets (its trail kept in a 16-entry ring)

#include "source/lattice.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "system/sysmem.h"
#include "system/syslayer.h"

static unsigned long latticeGIFtag2[2] = { 0x44, 0x42 };
static unsigned long latticeGIFtag3[2] = { 0x4026400000008000, 0x5151 };
static unsigned long latticeGIFtag11[2] = { 0x3000000000000001, 0xeee };

// each colour code's RGBA, one word per channel pair
static unsigned long latticeAttributeColorTable[8][2] =
{
    { 0x000000f0000000f0UL, 0x00000080000000f0UL },
    { 0x000000f000000000UL, 0x00000080000000f0UL },
    { 0x00000080000000f0UL, 0x0000008000000000UL },
    { 0x0000000000000000UL, 0x00000080000000f0UL },
    { 0x00000000000000f0UL, 0x0000008000000000UL },
    { 0x000000f000000000UL, 0x0000008000000000UL },
    { 0x000000f0000000f0UL, 0x0000008000000000UL },
    { 0x00000000000000f0UL, 0x00000080000000f0UL },
};

/*
================
ccLattice::ccLattice
================
*/
ccLattice::ccLattice( int n, int c )
{
    Init( n, c );
}

/*
================
ccLattice::~ccLattice
================
*/
ccLattice::~ccLattice()
{
    if ( packetTop )
    {
        delete packetTop;
    }
}

/*
================
ccLattice::Init
================
*/
void ccLattice::Init( int n, int c )
{
    int i;
    int j;

    nFlag = 0;
    num = 0;
    color = c;
    packetSize = 0;
    sortZ = 0.0f;
    maxX = 16;
    maxY = n;
    subdivisionX = 0;
    subdivisionY = 0;
    alpha = 48;
    head = 0;
    tail = 0;
    iNum = 0;
    iFlag = 0;
    cFlag = 0;
    colorTbl = (u_long128 *)latticeAttributeColorTable[color];
    packetTop = 0;
    for ( i = 0; i < maxX; i++ )
    {
        vertex[i].cnt = 0;
        for ( j = 0; j < maxY; j++ )
        {
            vertex[i].calcFlag[j] = 0;
        }
    }
}

/*
================
ccLattice::ClearCnt
================
*/
void ccLattice::ClearCnt()
{
    int i;

    if ( cFlag == 1 )
    {
        for ( i = 0; i < maxX; i++ )
        {
            vertex[i].cnt = 0;
        }
        cFlag = 0;
        tail = head;
    }
}

/*
================
ccLattice::MakePacket
================
*/
#ifdef NON_MATCHING // 00579cb0 MakePacket__9ccLatticeFiiii
// open: not started (scratchpad frame with VU0 transform, sceVu0RotTransPers, GS packet words)
void ccLattice::MakePacket( int x, int a, int b, int k )
{
    unsigned int kick;                       // s0
    int n;                                   // a1
    int ptr;                                 // v1
    // TODO
}
#endif

/*
================
ccLattice::SendPacket
================
*/
#ifdef NON_MATCHING // 0057a0e0 SendPacket__9ccLatticeFv
// 3 words off: retail loads sortZ ($f12) before ccLayer::active for the Add call; every other word matches
void ccLattice::SendPacket()
{
    ccLayer *alp;
    unsigned int qwc;
    ccQW *pack;
    int j;
    int i;

    if ( iFlag && num >= 2 )
    {
        pack = packetTop + packetSize * flip;
        qwc = ( ( num * 4 + 6 ) * 16 + 15u ) >> 4;
        pack[0].ul128 = 0;
        pack[0].ul64[0] = qwc + 0x1fffffff;
        pack[0].ui32[2] = 0x11000000;
        pack[0].ui32[3] = 0x50000000 | ( num * 4 + 5 );
        pack[1].ul64[0] = latticeGIFtag11[0];
        pack[1].ul64[1] = latticeGIFtag11[1];
        pack[2].ul64[0] = 0x73001;
        pack[2].ul64[1] = 71;
        pack[3].ul64[0] = ccSys->zbuf_1;
        pack[3].ul64[1] = 78;
        pack[4].ul64[0] = latticeGIFtag2[0];
        pack[4].ul64[1] = latticeGIFtag2[1];
        pack[5].ul64[0] = latticeGIFtag3[0];
        pack[5].ul64[1] = latticeGIFtag3[1];
        pack[5].ui32[0] |= num;
        sortZ = sortZ / ( 2.0f * num );
        alp = ccLayer::active;
        worldman->SetActiveLayer( 3 );
        ccLayer::active->sort.Add( sortZ, (_sceDmaTag *)pack, (_sceDmaTag *)pack );
        ccLayer::active = alp;
    }
    nFlag = 0;
    num = 0;
    sortZ = 0.0f;
    for ( i = 0; i < maxX; i++ )
    {
        for ( j = 0; j < maxY; j++ )
        {
            vertex[i].calcFlag[j] = 0;
        }
    }
    flip = ( flip + 1 ) & 1;
}
#endif

/*
================
ccLattice::SetPos
================
*/
void ccLattice::SetPos( float *pos, int number )
{
    sceVu0CopyVector( vertex[head].pos[number], pos );
    if ( nFlag )
    {
        sceVu0CopyVector( vertex[tail].pos[number], pos );
    }
}

/*
================
ccLattice::NextVertex
================
*/
void ccLattice::NextVertex()
{
    if ( head == tail )
    {
        nFlag = 1;
    }
    if ( --head < 0 )
    {
        head = maxX - 1;
    }
    if ( head == tail )
    {
        if ( --tail < 0 )
        {
            tail = maxX - 1;
        }
    }
    vertex[head].cnt = 6;
    if ( !iFlag )
    {
        if ( ++iNum >= 16 )
        {
            iFlag = 1;
        }
    }
}

/*
================
ccLattice::Disp
================
*/
void ccLattice::Disp()
{
    int i;
    int j;
    int x1;
    int y1;
    int y2;
    ccLayer *alp;

    if ( head != tail )
    {
        if ( !packetTop )
        {
            sortZ = 0.0f;
            flip = 0;
            packetSize = maxX * ( maxY - 1 ) * 4 + 6;
            packetTop = (ccQW *)ccMalloc( packetSize * 32 );
        }
        alp = ccLayer::active;
        worldman->SetActiveLayer( 3 );
        y1 = 0;
        MakePacket( head, y1, 1, 1 );
        for ( ;; )
        {
            y2 = y1 + 1;
            x1 = head + 1;
            if ( x1 >= 16 )
            {
                x1 = 0;
            }
            while ( x1 != tail )
            {
                MakePacket( x1, y1, y2, 0 );
                x1++;
                if ( x1 >= 16 )
                {
                    x1 = 0;
                }
            }
            MakePacket( x1, y1, y2, 0 );
            y1++;
            if ( y1 >= maxY - 1 )
            {
                break;
            }
            MakePacket( head, y1, y1 + 1, 1 );
        }
    }
    // retail restores the active layer even when head == tail, where alp was never read
    SendPacket();
    ccLayer::active = alp;
    for ( i = 0, j = 0; i < 16; i++ )
    {
        if ( vertex[i].cnt > 0 )
        {
            if ( --vertex[i].cnt <= 0 )
            {
                vertex[i].cnt = 0;
                j++;
                if ( --tail < 0 )
                {
                    tail = 15;
                }
            }
        }
        else
        {
            j++;
        }
    }
    if ( j == 16 && head != tail )
    {
        tail = head;
    }
}


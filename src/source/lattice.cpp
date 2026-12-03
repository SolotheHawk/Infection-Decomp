// lattice.cpp -- ccLattice: a grid of vertices drawn as GS packets (its trail kept in a 16-entry ring)

#include "source/lattice.h"
#include "source/mother.h"
#include "source/player.h"
#include "system/sysview.h"
#include "system/system.h"
#include "sdk/libvu0.h"
#include <stdlib.h>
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
#ifdef NON_MATCHING // 00579cb0 MakePacket__9ccLatticeFiiii OPEN: 187 of 267 words, size: retail keeps an unsigned z > 0xffffffff test
// Open: MW folds "v1.i32[2] > 0xffffffffu" away here, retail has li -1, sltu, bnez; and retail
// gives kick s0 and the scratchpad frame s1, this build the reverse. The rest is retail's,
// block for block.
// one strip's scratchpad frame (unit-private)
class S
{   // size 0x50
public:
    ccQW *pack;                                  // 0x00
    ccQW v1;                                     // 0x10
    ccQW v2;                                     // 0x20
    ccQW c;                                      // 0x30
    sceVu0FVECTOR tp;                            // 0x40
};

void ccLattice::MakePacket( int x, int a, int b, int k )
{
    S *s;
    int ptr;
    int n;
    unsigned int kick;

    kick = 0;
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof( S );
    if ( vertex[x].calcFlag[a] )
    {
        sceVu0CopyVector( s->v1.fv, (float *)vertex[x].pos2[a] );
    }
    else
    {
        ccTransPosFW2LW( s->tp, vertex[x].pos[a] );
        sceVu0RotTransPers( s->v1.i32, ccLayer::active->view->world_screen,
                            s->tp, 0 );
        sceVu0CopyVector( (float *)vertex[x].pos2[a], s->v1.fv );
        vertex[x].calcFlag[a] = 1;
        sortZ += vertex[x].pos[a][2];
    }
    if ( vertex[x].calcFlag[b] )
    {
        sceVu0CopyVector( s->v2.fv, (float *)vertex[x].pos2[b] );
    }
    else
    {
        ccTransPosFW2LW( s->tp, vertex[x].pos[b] );
        sceVu0RotTransPers( s->v2.i32, ccLayer::active->view->world_screen,
                            s->tp, 0 );
        sceVu0CopyVector( (float *)vertex[x].pos2[b], s->v2.fv );
        vertex[x].calcFlag[b] = 1;
        sortZ += vertex[x].pos[b][2];
    }
    if ( s->v1.i32[2] > 0xffffffffu || s->v1.i32[2] < 0 || s->v2.i32[2] < 0 )
    {
        kick = 0x8000;
    }
    s->v1.i32[0] -= 0x7000;
    s->v1.i32[1] -= 0x7200;
    s->v2.i32[0] -= 0x7000;
    s->v2.i32[1] -= 0x7200;
    if ( abs( s->v1.i32[0] ) > 0x2800 || abs( s->v1.i32[1] ) > 0x2400
         || abs( s->v2.i32[0] ) > 0x2800 || abs( s->v2.i32[1] ) > 0x2400 )
    {
        kick = 0x8000;
    }
    if ( vertex[x].cnt < 5 )
    {
        n = alpha * vertex[x].cnt / 5;
    }
    else
    {
        n = alpha;
    }
    s->c.ul128 = *(u_long128 *)latticeAttributeColorTable[color & 0xf];
    s->c.i32[3] = n;
    ptr = num * 4 + 6;
    s->pack = packetTop + packetSize * flip;
    if ( k )
    {
        kick = 0x8000;
    }
    s->pack[ptr++].ul128 = s->c.ul128;
    s->pack[ptr].ul128 = 0;
    s->pack[ptr].i32[0] = s->v1.i32[0] + 0x7000;
    s->pack[ptr].i32[1] = s->v1.i32[1] + 0x7200;
    s->pack[ptr].i32[2] = s->v1.i32[2];
    s->pack[ptr++].i32[3] = kick;
    s->pack[ptr++].ul128 = s->c.ul128;
    s->pack[ptr].ul128 = 0;
    s->pack[ptr].i32[0] = s->v2.i32[0] + 0x7000;
    s->pack[ptr].i32[1] = s->v2.i32[1] + 0x7200;
    s->pack[ptr].i32[2] = s->v2.i32[2];
    s->pack[ptr].i32[3] = kick;
    num++;
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccLattice::SendPacket
================
*/
void ccLattice::SendPacket()
{
    ccLayer *alp;
    unsigned int qwc;
    ccQW *pack;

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
        ccLayer::AddActive( sortZ, (_sceDmaTag *)pack, (_sceDmaTag *)pack );
        ccLayer::active = alp;
    }
    nFlag = 0;
    num = 0;
    sortZ = 0.0f;
    ClearCalcFlag();
    flip = ( flip + 1 ) & 1;
}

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
    int n = 0;     // the debug info records n; nothing reads it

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


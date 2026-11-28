// lattice.cpp -- TODO: one-line purpose

#include "source/lattice.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "system/sysmem.h"
#include "system/syslayer.h"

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
void ccLattice::SendPacket()
{
    ccLayer *alp;                            // v0
    unsigned int qwc;                        // v1
    ccQW *pack;                              // s0
    // TODO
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


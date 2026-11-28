// sysframe.cpp -- the GS frame buffer: texture sizes, block and page addresses

#include "system/sysframe.h"

// halts on a write to address 0, then a nop (invented name: the engine's own macro isn't recorded;
// every engine halt in retail is this store followed by an unschedulable nop)
#define ccASSERT( x ) if ( !( x ) ) { *(int *)0 = 0; asm( "nop" ); }

// block numbers inside a page, by block row and column: -1 where the page has no such block
static short psmct32Tbl[4][8] =
{
    { 0, 1, -1, 5, -1, -1, -1, 21 },
    { 2, 3, -1, 7, -1, -1, -1, 23 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { 10, 11, -1, 15, -1, -1, -1, 31 },
};
static short psmct16Tbl[8][4] =
{
    { 0, 2, -1, 10 }, { 1, 3, -1, 11 }, { -1, -1, -1, -1 }, { 5, 7, -1, 15 },
    { -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { 21, 23, -1, 31 },
};
static short psmct16sTbl[8][4] =
{
    { 0, 2, -1, 18 }, { 1, 3, -1, 19 }, { -1, -1, -1, -1 }, { 9, 11, -1, 27 },
    { -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { 13, 15, -1, 31 },
};
static short psmt8Tbl[4][8] =
{
    { 0, 1, -1, 5, -1, -1, -1, 21 },
    { 2, 3, -1, 7, -1, -1, -1, 23 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { 10, 11, -1, 15, -1, -1, -1, 31 },
};
static short psmt4Tbl[8][4] =
{
    { 0, 2, -1, 10 }, { 1, 3, -1, 11 }, { -1, -1, -1, -1 }, { 5, 7, -1, 15 },
    { -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { 21, 23, -1, 31 },
};

// the GS block arrangement inside a page, by block row and column
static signed char BlockTbl_32[4][8] =
{
    { 0, 1, 4, 5, 16, 17, 20, 21 },
    { 2, 3, 6, 7, 18, 19, 22, 23 },
    { 8, 9, 12, 13, 24, 25, 28, 29 },
    { 10, 11, 14, 15, 26, 27, 30, 31 },
};
static signed char BlockTbl_z32[4][8] =
{
    { 24, 25, 28, 29, 8, 9, 12, 13 },
    { 26, 27, 30, 31, 10, 11, 14, 15 },
    { 16, 17, 20, 21, 0, 1, 4, 5 },
    { 19, 19, 22, 23, 2, 3, 6, 7 },     // 19, 19: so in retail (the GS has 18, 19)
};
static signed char BlockTbl_16[8][4] =
{
    { 0, 2, 8, 10 }, { 1, 3, 9, 11 }, { 4, 6, 12, 14 }, { 5, 7, 13, 15 },
    { 16, 18, 24, 26 }, { 17, 19, 25, 27 }, { 20, 22, 28, 30 }, { 21, 23, 29, 31 },
};
static signed char BlockTbl_16S[8][4] =
{
    { 0, 2, 16, 18 }, { 1, 3, 17, 19 }, { 8, 10, 24, 26 }, { 9, 11, 25, 27 },
    { 4, 6, 20, 22 }, { 5, 7, 21, 23 }, { 12, 14, 28, 30 }, { 13, 15, 29, 31 },
};

/*
================
ccGetTexBuffSizeSub
================
*/
int ccGetTexBuffSizeSub( unsigned char psm, unsigned short w, unsigned short h )
{
    int p;
    int s;

    switch ( psm )
    {
    default:
        ccASSERT( 0 );
        // falls through
    case 0:     // SCE_GS_PSMCT32
        s = psmct32Tbl[( ( h - 1 ) & 31 ) / 8][( ( w - 1 ) & 63 ) / 8];
        p = ( ( w + 63 ) / 64 ) * ( ( h + 31 ) / 32 );
        break;
    case 2:     // SCE_GS_PSMCT16
        s = psmct16Tbl[( ( h - 1 ) & 63 ) / 8][( ( w - 1 ) & 63 ) / 16];
        p = ( ( w + 63 ) / 64 ) * ( ( h + 63 ) / 64 );
        break;
    case 10:    // SCE_GS_PSMCT16S
        s = psmct16sTbl[( ( h - 1 ) & 63 ) / 8][( ( w - 1 ) & 63 ) / 16];
        p = ( ( w + 63 ) / 64 ) * ( ( h + 63 ) / 64 );
        break;
    case 19:    // SCE_GS_PSMT8
        s = psmt8Tbl[( ( h - 1 ) & 63 ) / 16][( ( w - 1 ) & 127 ) / 16];
        p = ( ( w + 127 ) / 128 ) * ( ( h + 63 ) / 64 );
        break;
    case 20:    // SCE_GS_PSMT4
        s = psmt4Tbl[( ( h - 1 ) & 127 ) / 16][( ( w - 1 ) & 127 ) / 32];
        p = ( ( w + 127 ) / 128 ) * ( ( h + 127 ) / 128 );
        break;
    }
    return s - 31 + p * 32;
}

/*
================
ccGetTexTransSize
================
*/
unsigned int ccGetTexTransSize( unsigned char psm, unsigned short w, unsigned short h )
{
    unsigned int bsize;

    switch ( psm )
    {
    default:
        bsize = 32;
        break;
    case 2:     // SCE_GS_PSMCT16
    case 10:    // SCE_GS_PSMCT16S
    case 50:    // SCE_GS_PSMZ16
    case 58:    // SCE_GS_PSMZ16S
        bsize = 16;
        break;
    case 19:    // SCE_GS_PSMT8
    case 27:    // SCE_GS_PSMT8H
        bsize = 8;
        break;
    case 20:    // SCE_GS_PSMT4
    case 36:    // SCE_GS_PSMT4HL
    case 44:    // SCE_GS_PSMT4HH
        bsize = 4;
        break;
    }
    return ( w * h * bsize + 127 ) / 128;
}

/*
================
ccGetTexTransW
================
*/
unsigned short ccGetTexTransW( unsigned char psm, unsigned short w )
{
    switch ( psm )
    {
    default:
        return ( w + 63 ) >> 6;
    case 19:    // SCE_GS_PSMT8
    case 20:    // SCE_GS_PSMT4
        return ( ( w + 127 ) >> 7 ) * 2;
    }
}

/*
================
ccFrameBuffer::ccFrameBuffer
================
*/
ccFrameBuffer::ccFrameBuffer()
{
    int i;

    root.next = &free;
    root.back = 0;
    root.adrs = 0;
    root.size = 0;
    root.type = 1;
    free.next = 0;
    free.back = &root;
    free.adrs = 0;
    free.size = 0x4000;
    free.type = 0;
    page.next = 0;
    page.back = 0;
    page.adrs = 0;
    page.size = 0;
    page.type = 7;
    swapTblRoot = 0;
    bltGrpNum = 0;
    bltGrpTbl = 0;
    bltGrpChunkRoot = 0;
    for ( i = 0; i < 512; i++ )
    {
        fbPage[i].adrs = -1;
        fbPage[i].count = 0;
    }
}

/*
================
ccGetBuffAdrs
================
*/
short ccGetBuffAdrs( unsigned char type, short fx, short fy )
{
    signed char *btbl;
    unsigned int dx;
    unsigned int dy;

    switch ( type )
    {
    case 0:     // SCE_GS_PSMCT32
    case 1:     // SCE_GS_PSMCT24
        btbl = &BlockTbl_32[0][0];
        dx = 8;
        dy = 8;
        break;
    case 48:    // SCE_GS_PSMZ32
    case 49:    // SCE_GS_PSMZ24
        btbl = &BlockTbl_z32[0][0];
        dx = 8;
        dy = 8;
        break;
    case 2:     // SCE_GS_PSMCT16
        btbl = &BlockTbl_16[0][0];
        dx = 16;
        dy = 4;
        break;
    case 10:    // SCE_GS_PSMCT16S
        btbl = &BlockTbl_16S[0][0];
        dx = 16;
        dy = 4;
        break;
    case 19:    // SCE_GS_PSMT8
        btbl = &BlockTbl_32[0][0];
        dx = 8;
        dy = 8;
        break;
    case 20:    // SCE_GS_PSMT4
        btbl = &BlockTbl_16[0][0];
        dx = 16;
        dy = 4;
        break;
    default:
        ccASSERT( 0 );
        break;
    }
    return ( fy / 32 + fx / 64 * 32 ) * 32 + btbl[( fy % 32 ) / dy * ( 64 / dx ) + ( fx % 64 ) / dx];
}

/*
================
ccGetPageAdrs
================
*/
short ccGetPageAdrs( unsigned char type, short fx, short fy )
{
    switch ( type )
    {
    case 0:     // SCE_GS_PSMCT32
    case 1:     // SCE_GS_PSMCT24
    case 48:    // SCE_GS_PSMZ32
    case 49:    // SCE_GS_PSMZ24
    case 2:     // SCE_GS_PSMCT16
    case 10:    // SCE_GS_PSMCT16S
    case 19:    // SCE_GS_PSMT8
    case 20:    // SCE_GS_PSMT4
        break;
    default:
        ccASSERT( 0 );
        break;
    }
    return fy / 32 + fx / 64 * 32;
}


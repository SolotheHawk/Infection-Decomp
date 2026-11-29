// ringbuff.cpp -- a ring of fixed-size blocks, filled by one thread and read by another

#include "system/ringbuff.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/sysmem.h"
#include "sdk/eekernel.h"

/*
================
ccRingBufferTh::NextBlock
================
*/
inline BlockInfo *ccRingBufferTh::NextBlock( BlockInfo *b )
{
    BlockInfo *n = b + 1;

    return n < blockInfo + blockNum ? n : blockInfo;
}

/*
================
ccRingBufferTh::ccRingBufferTh
================
*/
ccRingBufferTh::ccRingBufferTh()
{
    wbend = 0;
    wbptr = 0;
    rbend = 0;
    rbptr = 0;
    buffAdrs = 0;
    buffSize = 0;
    blockInfo = 0;
    blockSize = 0;
    blockNum = 0;
    wsema = -1;
    rsema = -1;
    wblock = 0;
    rblock = 0;
    buffType = 0;
    exitWrite = 0;
    overCheck = 0;
}

/*
================
ccRingBufferTh::~ccRingBufferTh
================
*/
ccRingBufferTh::~ccRingBufferTh()
{
    CloseBuffer();
}

/*
================
ccRingBufferTh::OpenData
================
*/
void ccRingBufferTh::OpenData( void *adrs )
{
    CloseBuffer();
    blockSize = ( 0xffffffff - (unsigned int)adrs ) & ~0x40;
    blockNum = 1;
    buffSize = blockSize;
    buffMine = 0;
    buffAdrs = (char *)adrs;
    blockInfo = (BlockInfo *)ccMemalign( 128, sizeof( BlockInfo ) );
    exitWrite = 0;
    ResetBuffer();
    buffType = 2;
    SetWriteBlock( CheckWriteBlock( 0 ) );
    EndWriteBlock();
}

/*
================
ccRingBufferTh::OpenBufferData
================
*/
void ccRingBufferTh::OpenBufferData( void *adrs, unsigned int size, unsigned int bsize )
{
    unsigned int bnum;

    bnum = ( size + bsize - 1 ) / bsize;
    OpenBuffer( adrs, bsize, bnum );
    buffType = 1;
}

/*
================
ccRingBufferTh::OpenBuffer
================
*/
void ccRingBufferTh::OpenBuffer( unsigned int bsize, unsigned int bnum )
{
    OpenBuffer( 0, bsize, bnum );
}

/*
================
ccRingBufferTh::OpenBuffer
================
*/
void ccRingBufferTh::OpenBuffer( void *adrs, unsigned int bsize, unsigned int bnum )
{
    SemaParam sema;

    CloseBuffer();
    sema.currentCount = 1;
    sema.maxCount = 1;
    sema.initCount = 0;
    wsema = CreateSema( &sema );
    rsema = CreateSema( &sema );
    blockSize = bsize;
    blockNum = bnum;
    buffSize = bsize * bnum;
    if ( adrs )
    {
        buffMine = 0;
        buffAdrs = (char *)adrs;
    }
    else
    {
        buffMine = 1;
        buffAdrs = (char *)ccMemalign( 128, buffSize );
    }
    blockInfo = (BlockInfo *)ccMemalign( 128, bnum * sizeof( BlockInfo ) );
    exitWrite = 0;
    ResetBuffer();
    buffType = 0;
}

/*
================
ccRingBufferTh::CloseBuffer
================
*/
void ccRingBufferTh::CloseBuffer()
{
    if ( wsema != -1 )
    {
        DeleteSema( wsema );
        wsema = -1;
    }
    if ( rsema != -1 )
    {
        DeleteSema( rsema );
        rsema = -1;
    }
    ccFree( blockInfo );
    blockInfo = 0;
    if ( buffMine && buffAdrs )
    {
        ccFree( buffAdrs );
    }
    buffMine = 0;
    buffAdrs = 0;
    buffSize = 0;
}

/*
================
ccRingBufferTh::ResetBuffer
================
*/
void ccRingBufferTh::ResetBuffer()
{
    unsigned int i;

    rbyte = 0;
    wbyte = 0;
    wbend = 0;
    wbptr = 0;
    rbend = 0;
    rbptr = 0;
    wblock = blockInfo;
    rblock = blockInfo;
    if ( blockInfo )
    {
        for ( i = 0; i < blockNum; i++ )
        {
            blockInfo[i].size = 0;
            blockInfo[i].adrs = buffAdrs + blockSize * i;
            blockInfo[i].state = 0;
        }
    }
}

/*
================
ccRingBufferTh::CheckCancelWriteBlock
================
*/
int ccRingBufferTh::CheckCancelWriteBlock()
{
    return exitWrite;
}

/*
================
ccRingBufferTh::EndWriteBlock
================
*/
void ccRingBufferTh::EndWriteBlock()
{
    int f;

    f = DIntr();
    if ( wbend )
    {
        wblock->size = wbptr - wblock->adrs;
        wblock->state = 2;
        wbyte += wblock->size;
        wblock = NextBlock( wblock );
        wbptr = 0;
        wbend = 0;
    }
    exitWrite = 0;
    if ( f )
    {
        EIntr();
    }
}

/*
================
ccRingBufferTh::CheckWriteBlock
================
*/
#ifdef NON_MATCHING // 00156170 CheckWriteBlock__14ccRingBufferThFPPc MATCH-PENDING: exact through ccASSERT (R18 inline asm nop)
unsigned int ccRingBufferTh::CheckWriteBlock( char * *wadrs )
{
    unsigned int wsize;
    int f;

    f = DIntr();
    if ( wbend )
    {
        wsize = wbend - wbptr;
        if ( wsize != 0 )
        {
            goto done;
        }
        wblock->size = wbptr - wblock->adrs;
        wblock->state = 1;
        wbyte += wblock->size;
        wblock = NextBlock( wblock );
        wbend = 0;
    }
    if ( f )
    {
        EIntr();
    }
    while ( wblock->state )
    {
        ccBreathThread( 1 );
    }
    f = DIntr();
    wbptr = wblock->adrs;
    wbend = wblock->adrs + blockSize;
    wsize = blockSize;
done:
    if ( f )
    {
        EIntr();
    }
    if ( wadrs )
    {
        *wadrs = wbptr;
    }
    ccASSERT( !wblock->state );
    return wsize;
}
#endif

/*
================
ccRingBufferTh::SetWriteBlock
================
*/
void ccRingBufferTh::SetWriteBlock( unsigned int wsize )
{
    wbptr += wsize;
}

/*
================
ccRingBufferTh::CancelReadBlock
================
*/
// 00156300 CancelReadBlock__14ccRingBufferThFv: 55 words differ. Retail tests rblock->state twice through
// separate loads (the second via a precomputed &rblock->state in a1), keeps rblock in a2 for the size
// store, and uses movz for the wrap; this body compiles to a CSE'd state load and a branch for the wrap
#ifdef NON_MATCHING // 00156300 CancelReadBlock__14ccRingBufferThFv
void ccRingBufferTh::CancelReadBlock()
{
    int f;

    f = DIntr();
    while ( rblock->state != 2 )
    {
        if ( rblock->state == 0 )
        {
            exitWrite = 1;
            if ( f )
            {
                EIntr();
            }
            while ( !rblock->state )
            {
                ccBreathThread( 1 );
            }
            f = DIntr();
        }
        else
        {
            rblock->size = 0;
            rblock->state = 0;
            rblock = NextBlock( rblock );
        }
    }
    if ( f )
    {
        EIntr();
    }
}
#endif

/*
================
ccRingBufferTh::EndReadBlock
================
*/
void ccRingBufferTh::EndReadBlock()
{
    int f;

    f = DIntr();
    if ( rbend )
    {
        if ( buffType == 0 )
        {
            rbyte += rblock->size;
            rblock->size = 0;
            rblock->state = 0;
        }
        rblock = NextBlock( rblock );
        rbptr = 0;
        rbend = 0;
    }
    if ( f )
    {
        EIntr();
    }
}

/*
================
ccRingBufferTh::CheckReadBlock
================
*/
unsigned int ccRingBufferTh::CheckReadBlock( char * *radrs )
{
    unsigned int rsize;
    int f;

    f = DIntr();
    if ( rbend )
    {
        rsize = rbend - rbptr;
        if ( rsize != 0 || rblock->state == 2 )
        {
            goto done;
        }
        if ( buffType == 0 )
        {
            rbyte += rblock->size;
            rblock->size = 0;
            rblock->state = 0;
        }
        rblock = NextBlock( rblock );
        rbend = 0;
    }
    if ( f )
    {
        EIntr();
    }
    while ( !rblock->state )
    {
        ccBreathThread( 1 );
    }
    f = DIntr();
    rbptr = rblock->adrs;
    rbend = rblock->adrs + blockSize;
    rsize = rblock->size;
done:
    if ( f )
    {
        EIntr();
    }
    if ( radrs )
    {
        *radrs = rbptr;
    }
    return rsize;
}

/*
================
ccRingBufferTh::SetReadBlock
================
*/
void ccRingBufferTh::SetReadBlock( unsigned int rsize )
{
    rbptr += rsize;
}

/*
================
ccRingBufferTh::GetReadPointer
================
*/
void *ccRingBufferTh::GetReadPointer()
{
    if ( buffType )
    {
        return rbptr;
    }
    return 0;
}

/*
================
ccRingBufferTh::SetReadPointer
================
*/
void ccRingBufferTh::SetReadPointer( void *adrs )
{
    rblock = &blockInfo[( (char *)adrs - buffAdrs ) / blockSize];
    rbptr = (char *)adrs;
    rbend = rblock->adrs + blockSize;
}

/*
================
ccRingBufferTh::ReadU8
================
*/
unsigned char ccRingBufferTh::ReadU8()
{
    if ( rbptr < rbend || CheckReadBlock( 0 ) )
    {
        return *(unsigned char *)rbptr++;
    }
    return 0;
}

/*
================
ccRingBufferTh::ReadU16
================
*/
unsigned short ccRingBufferTh::ReadU16()
{
    char *p;

    if ( rbptr < rbend || CheckReadBlock( 0 ) )
    {
        p = rbptr;
        rbptr = p + 2;
        return *(unsigned short *)p;
    }
    return 0;
}

/*
================
ccRingBufferTh::ReadS16
================
*/
short ccRingBufferTh::ReadS16()
{
    char *p;

    if ( rbptr < rbend || CheckReadBlock( 0 ) )
    {
        p = rbptr;
        rbptr = p + 2;
        return *(short *)p;
    }
    return 0;
}

/*
================
ccRingBufferTh::ReadU32
================
*/
unsigned int ccRingBufferTh::ReadU32()
{
    char *p;

    if ( rbptr < rbend || CheckReadBlock( 0 ) )
    {
        p = rbptr;
        rbptr = p + 4;
        return *(unsigned int *)p;
    }
    return 0;
}

/*
================
ccRingBufferTh::ReadS32
================
*/
int ccRingBufferTh::ReadS32()
{
    char *p;

    if ( rbptr < rbend || CheckReadBlock( 0 ) )
    {
        p = rbptr;
        rbptr = p + 4;
        return *(int *)p;
    }
    return 0;
}

/*
================
ccRingBufferTh::ReadFloat
================
*/
float ccRingBufferTh::ReadFloat()
{
    char *p;

    if ( rbptr < rbend || CheckReadBlock( 0 ) )
    {
        p = rbptr;
        rbptr = p + 4;
        return *(float *)p;
    }
    return 0.0f;
}

/*
================
ccRingBufferTh::ReadStruct
================
*/
void ccRingBufferTh::ReadStruct( void *data, unsigned int size )
{
    char *p;
    unsigned int i;
    unsigned int size1;
    unsigned int rsize;

    while ( size )
    {
        if ( rbptr >= rbend && size > CheckReadBlock( 0 ) )
        {
            continue;
        }
        rsize = rbend - rbptr;
        size1 = rsize < size ? rsize : size;
        size -= size1;
        if ( !size1 )
        {
            continue;
        }
        for ( i = 0; i < size1 / 4; i++ )
        {
            p = rbptr;
            rbptr = p + 4;
            *(unsigned int *)data = *(unsigned int *)p;
            data = (char *)data + 4;
        }
        if ( size1 / 2 % 2 )
        {
            p = rbptr;
            rbptr = p + 2;
            *(unsigned short *)data = *(unsigned short *)p;
            data = (char *)data + 2;
        }
        if ( size1 % 2 )
        {
            p = rbptr;
            rbptr = p + 1;
            *(unsigned char *)data = *(unsigned char *)p;
            data = (char *)data + 1;
        }
    }
}

/*
================
ccRingBufferTh::ReadPadding
================
*/
void ccRingBufferTh::ReadPadding( int val )
{
    if ( val )
    {
        rbptr = (char *)( ( (unsigned int)rbptr + ( val - 1 ) ) & ~( val - 1 ) );
    }
}

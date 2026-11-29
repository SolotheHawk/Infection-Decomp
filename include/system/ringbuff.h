// ringbuff.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef RINGBUFF_H
#define RINGBUFF_H

struct BlockInfo;

class ccRingBufferTh
{   // size 0x40
public:
    void OpenData( void *adrs );
    void EndWriteBlock();
    unsigned short ReadU16();
    short ReadS16();
    unsigned char ReadU8();
    void OpenBuffer( unsigned int bsize, unsigned int bnum );
    void SetReadPointer( void *adrs );
    void ReadPadding( int val );
    int ReadS32();
    int CheckCancelWriteBlock();
    unsigned int ReadU32();
    ccRingBufferTh();
    void OpenBuffer( void *adrs, unsigned int bsize, unsigned int bnum );
    float ReadFloat();
    void ResetBuffer();
    void *GetReadPointer();
    ~ccRingBufferTh();
    void CloseBuffer();
    void SetReadBlock( unsigned int rsize );
    void ReadStruct( void *data, unsigned int size );
    unsigned int CheckReadBlock( char * *radrs );
    void EndReadBlock();
    unsigned int CheckWriteBlock( char * *wadrs );
    void OpenBufferData( void *adrs, unsigned int size, unsigned int bsize );
    void SetWriteBlock( unsigned int wsize );
    void CancelReadBlock();

    unsigned int buffSize;                       // 0x00
    char *buffAdrs;                              // 0x04
    unsigned char buffType;                      // 0x08
    unsigned char buffMine;                      // 0x09
    char exitWrite;                              // 0x0a
    BlockInfo *wblock;                           // 0x0c
    char *wbptr;                                 // 0x10
    char *wbend;                                 // 0x14
    int wsema;                                   // 0x18
    unsigned int wbyte;                          // 0x1c
    BlockInfo *rblock;                           // 0x20
    char *rbptr;                                 // 0x24
    char *rbend;                                 // 0x28
    int rsema;                                   // 0x2c
    unsigned int rbyte;                          // 0x30
    unsigned int blockSize;                      // 0x34
    unsigned short blockNum;                     // 0x38
    short overCheck;                             // 0x3a
    BlockInfo *blockInfo;                        // 0x3c

    // next block of the ring, wrapping at the end (invented name: not in the debug info)
    BlockInfo *NextBlock( BlockInfo *b );
    // the write and read semaphores, one count each (invented name: not in the debug info)
    void CreateSemas();
};

#endif // RINGBUFF_H

// sysmem.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSMEM_H
#define SYSMEM_H

#include "system/system.h"

class ccHeapFree;
class ccHeap;

class ccHeapFree
{   // size 0x10
public:
    static ccHeapFree *SearchFree( unsigned int l_size );
    void AddTbl( unsigned int l_size );
    void DelTbl();
    static ccHeapFreeList2 freeTbl[257];
    // invented name: empties every free list (InitFirst records no index for
    // its loop, so the loop is an inline function's)
    static void InitTbl()
    {
        for ( int i = 0; i < 257; i++ )
        {
            freeTbl[i].Init();
        }
    }

    ccHeapFreeList2 list;                        // 0x00
    ccHeap *heap;                                // 0x08
    unsigned int size;                           // 0x0c
};

class ccHeap
{   // size 0x10
public:
    static void InitFirst();
    static unsigned int useEndB;
    static unsigned int useMax;
    static ccHeap *heapEnd;
    static ccHeap *heapNow;
    static ccHeap *heapTop;
    static unsigned int useEnd;
    static unsigned int useSize;

    ccHeap *before;                              // 0x00
    ccHeap *next;                                // 0x04
    unsigned int size;                           // 0x08
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

// unlinks a free block from its freeTbl list (invented name: inline, no out-of-line copy survives)
inline void ccHeapFree::DelTbl()
{
    if ( &list != list.next )
    {
        list.next->before = list.before;
        list.before->next = list.next;
    }
}

int ccMemReduce( void *adrs, unsigned int newsize );
void *ccMalloc( unsigned int size );
void *ccMemalign( unsigned int align, unsigned int size );
void operator delete( void *adrs );
void ccFree( void *adrs );
void *ccMemalignB( unsigned int align, unsigned int size );
void *ccMallocB( unsigned int size );
void *operator new( unsigned int size );

#endif // SYSMEM_H

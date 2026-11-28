// sysmem.cpp -- the heap: blocks linked by address, free gaps kept in size-binned freeTbl lists
//
// Each block starts with a ccHeap header. A gap of 32 bytes or more between two blocks holds a
// ccHeapFree, listed in freeTbl[size / 16] below 4096 bytes and in freeTbl[256], by address, above.
// Ordinary allocations take the first fitting gap; flag 2 allocates from the top of the heap down.

#include "system/sysmem.h"
#include "sdk/eekernel.h"

#ifdef NON_MATCHING
// pending shared declarations: malloc belongs in <stdlib.h> (include/ has none yet); _stack_size and
// _end (linker-defined: their addresses are the values) are recorded as system.cpp's, void *[0]
extern "C" void *malloc( unsigned int size );
extern void *_stack_size[];
extern void *_end[];
#endif

// halts on a write to address 0, then a nop (invented name: the engine's own macro isn't recorded;
// every engine halt in retail is this store followed by an unschedulable nop)
#define ccASSERT( x ) if ( !( x ) ) { *(int *)0 = 0; asm( "nop" ); }

ccHeap *ccHeap::heapTop;
ccHeap *ccHeap::heapEnd;
ccHeap *ccHeap::heapNow;
unsigned int ccHeap::useEnd;
unsigned int ccHeap::useEndB;
unsigned int ccHeap::useMax;
unsigned int ccHeap::useSize;
ccHeapFreeList2 ccHeapFree::freeTbl[257];

/*
================
ccHeap::InitFirst
================
*/
// open: 55 words, register/schedule. Retail keeps ht/he in a3/t0 (this: t4/t5), counts the unrolled
// freeTbl loop in a1 with the byte offset in a0 (swapped here) and schedules the useSize/useMax stores
// among the he/ht masks. The heap_size spelling is the only one tried that keeps retail's
// ( _stack_size + 0x1000 ) + _end + 0x1000 order unfolded.
#ifdef NON_MATCHING // 00100370 InitFirst__6ccHeapFv
void ccHeap::InitFirst()
{
    ccHeapFree *free;
    ccHeap *he;
    ccHeap *ht;
    int heap_size;

    ccASSERT( (int)_stack_size == 0x8000 );
    heap_size = 0x1ffe000 - ( (int)( (char *)_end + ( (int)_stack_size + 0x1000 ) ) + 0x1000 );
    ht = (ccHeap *)malloc( heap_size - 16 );
    ccASSERT( ht );
    he = (ccHeap *)( (unsigned int)ht + heap_size ) - 1;
    ht = (ccHeap *)( ( (unsigned int)ht + 15 ) & ~15 );
    he = (ccHeap *)( (unsigned int)( he - 1 ) & ~15 );
    useSize = 0;
    useMax = 0;
    heapTop = ht;
    useEnd = (unsigned int)( ht + 1 );
    heapEnd = he;
    heapNow = ht;
    useEndB = (unsigned int)he;
    for ( int i = 0; i < 257; i++ )
    {
        ccHeapFree::freeTbl[i].next = ccHeapFree::freeTbl[i].before = &ccHeapFree::freeTbl[i];
    }
    ht->before = 0;
    ht->next = he;
    ht->size = sizeof( ccHeap );
    he->before = ht;
    he->next = 0;
    he->size = sizeof( ccHeap );
    free = (ccHeapFree *)( ht + 1 );
    free->heap = ht;
    free->AddTbl( (unsigned int)he - (unsigned int)free );
}
#endif

/*
================
ccHeapFree::SearchFree
================
*/
ccHeapFree *ccHeapFree::SearchFree( unsigned int l_size )
{
    ccHeapFreeList2 *lend;
    ccHeapFreeList2 *lnow;

    if ( l_size < 4096 )
    {
        for ( lnow = &freeTbl[l_size >> 4], lend = &freeTbl[256]; lnow < lend; lnow++ )
        {
            if ( lnow != lnow->next )
            {
                return (ccHeapFree *)lnow->next;
            }
        }
    }
    lend = &freeTbl[256];
    for ( lnow = lend->next; lnow != lend; lnow = lnow->next )
    {
        if ( ( (ccHeapFree *)lnow )->size >= l_size )
        {
            return (ccHeapFree *)lnow;
        }
    }
    return 0;
}

/*
================
ccHeapFree::AddTbl
================
*/
void ccHeapFree::AddTbl( unsigned int l_size )
{
    ccHeapFreeList2 *ltop;
    ccHeapFreeList2 *lnow;

    if ( l_size < 4096 )
    {
        size = l_size;
        ltop = &freeTbl[l_size >> 4];
        if ( &list <= ltop->next )
        {
            list.next = ltop->next;
            list.before = ltop;
            ltop->next->before = &list;
            ltop->next = &list;
            return;
        }
        // shipped as is: the walk starts at the list's tail and steps forward, so it only ever
        // tests the last block
        for ( lnow = ltop->before; lnow != ltop; lnow = lnow->next )
        {
            if ( lnow < &list )
            {
                list.next = lnow->next;
                list.before = lnow;
                lnow->next->before = &list;
                lnow->next = &list;
                return;
            }
        }
        list.next = ltop->next;
        list.before = ltop;
        ltop->next->before = &list;
        ltop->next = &list;
    }
    else
    {
        size = l_size;
        ltop = &freeTbl[256];
        for ( lnow = ltop->next; lnow != ltop; lnow = lnow->next )
        {
            if ( &list < lnow )
            {
                list.next = lnow;
                list.before = lnow->before;
                lnow->before->next = &list;
                lnow->before = &list;
                return;
            }
        }
        list.next = ltop;
        list.before = ltop->before;
        ltop->before->next = &list;
        ltop->before = &list;
    }
}

/*
================
_ccMalloc
================
*/
static void *_ccMalloc( unsigned int align, unsigned int size, unsigned int, int flag )
{
    unsigned int al;
    ccHeap *top;
    unsigned int fsize;
    ccHeapFree *free;
    ccHeap *now;
    ccHeap *next;
    ccHeap *before;
    int dif;

    dif = DIntr();
    size = ( align + sizeof( ccHeap ) + 15 + size ) & ~15;
    if ( !( flag & 2 ) )
    {
        if ( !( free = ccHeapFree::SearchFree( size ) ) )
        {
            if ( dif )
            {
                EIntr();
            }
            if ( flag & 1 )
            {
                return 0;
            }
halt:
            ccASSERT( 0 );
        }
        before = free->heap;
        next = before->next;
        now = (ccHeap *)free;
        free->DelTbl();
    }
    else
    {
        top = ccHeap::heapTop;
        before = ccHeap::heapEnd;
        do
        {
            next = before;
            before = before->before;
            free = (ccHeapFree *)( (unsigned int)before + before->size );
            fsize = (unsigned int)next - (unsigned int)free;
        } while ( fsize < size && before != top );
        if ( (unsigned int)free < ccHeap::useEndB && fsize >= 32 )
        {
            free->DelTbl();
        }
        now = (ccHeap *)( (unsigned int)next - size );
        if ( (unsigned int)now < ccHeap::useEnd )
        {
            if ( dif )
            {
                EIntr();
            }
            if ( flag & 1 )
            {
                return 0;
            }
            goto halt;  // shares the halt above
        }
    }
    if ( align )
    {
        al = ( (unsigned int)( now + 1 ) ) & ( align - 1 );
        if ( al )
        {
            now = (ccHeap *)( (unsigned int)now + align - al );
            size -= align - al;
        }
    }
    now->size = size;
    now->before = before;
    now->next = next;
    next->before = now;
    before->next = now;
    ccHeap::useSize += size;
    if ( ccHeap::useMax < ccHeap::useSize )
    {
        ccHeap::useMax = ccHeap::useSize;
    }
    if ( !( flag & 2 ) )
    {
        free = (ccHeapFree *)( (unsigned int)now + size );
        if ( ccHeap::useEnd < (unsigned int)free )
        {
            ccHeap::useEnd = (unsigned int)free;
        }
        fsize = (unsigned int)next - (unsigned int)free;
        if ( fsize >= 32 )
        {
            free->AddTbl( fsize );
            free->heap = now;
        }
        free = (ccHeapFree *)( (unsigned int)before + before->size );
        fsize = (unsigned int)now - (unsigned int)free;
        if ( fsize >= 32 )
        {
            free->AddTbl( fsize );
            free->heap = before;
        }
    }
    else if ( (unsigned int)now < ccHeap::useEndB )
    {
        ccHeap::useEndB = (unsigned int)now;
        free = (ccHeapFree *)( (unsigned int)before + before->size );
        fsize = (unsigned int)now - (unsigned int)free;
        if ( fsize >= 32 )
        {
            free->AddTbl( fsize );
            free->heap = before;
        }
    }
    if ( dif )
    {
        EIntr();
    }
    return now + 1;
}

/*
================
_ccFree
================
*/
static void _ccFree( void *adrs )
{
    ccHeap *next;
    ccHeap *before;
    ccHeap *now;
    int dif;

    if ( !adrs )
    {
        return;
    }
    dif = DIntr();
    now = (ccHeap *)adrs - 1;
    before = now->before;
    next = now->next;
    before->next = next;
    next->before = before;
    ccHeap::useSize -= now->size;
    if ( (unsigned int)now < ccHeap::useEnd )
    {
        unsigned int size;
        ccHeapFree *free;

        if ( ccHeap::useEnd == (unsigned int)now + now->size )
        {
            ccHeap::useEnd = (unsigned int)before + before->size;
        }
        free = (ccHeapFree *)( (unsigned int)now + now->size );
        if ( (unsigned int)next - (unsigned int)free >= 32 )
        {
            free->DelTbl();
        }
        free = (ccHeapFree *)( (unsigned int)before + before->size );
        if ( (unsigned int)now - (unsigned int)free >= 32 )
        {
            free->DelTbl();
        }
        size = (unsigned int)next - (unsigned int)free;
        if ( size >= 32 )
        {
            free->AddTbl( size );
            free->heap = before;
        }
    }
    else if ( ccHeap::useEndB == (unsigned int)now )
    {
        unsigned int size;
        ccHeapFree *free;

        free = (ccHeapFree *)( (unsigned int)before + before->size );
        if ( (unsigned int)now - (unsigned int)free >= 32 )
        {
            free->DelTbl();
        }
        free = (ccHeapFree *)( (unsigned int)before + before->size );
        size = (unsigned int)next - (unsigned int)free;
        if ( size >= 32 )
        {
            free->AddTbl( size );
            free->heap = before;
        }
        ccHeap::useEndB = (unsigned int)next;
    }
    if ( dif )
    {
        EIntr();
    }
}

/*
================
ccMemReduce
================
*/
int ccMemReduce( void *adrs, unsigned int newsize )
{
    unsigned int size;
    ccHeapFree *free;
    ccHeap *next;
    int dif;
    ccHeap *now;

    now = (ccHeap *)adrs - 1;
    newsize = ( newsize + sizeof( ccHeap ) + 15 ) & ~15;
    if ( newsize == now->size )
    {
        return 0;
    }
    dif = DIntr();
    next = now->next;
    ccHeap::useSize -= now->size - newsize;
    if ( (unsigned int)now < ccHeap::useEnd )
    {
        if ( ccHeap::useEnd == (unsigned int)now + now->size )
        {
            ccHeap::useEnd = (unsigned int)now + newsize;
        }
        free = (ccHeapFree *)( (unsigned int)now + now->size );
        size = (unsigned int)next - (unsigned int)free;
        if ( size >= 32 )
        {
            free->DelTbl();
        }
        free = (ccHeapFree *)( (unsigned int)now + newsize );
        size = (unsigned int)next - (unsigned int)free;
        if ( size >= 32 )
        {
            free->AddTbl( size );
            free->heap = now;
        }
    }
    else if ( ccHeap::useEndB == (unsigned int)now )
    {
        ccHeap::useEndB = (unsigned int)next;
    }
    now->size = newsize;
    if ( dif )
    {
        EIntr();
    }
    return 1;
}

/*
================
ccMalloc
================
*/
void *ccMalloc( unsigned int size )
{
    return _ccMalloc( 0, size, 0, 0 );
}

/*
================
ccMallocB
================
*/
void *ccMallocB( unsigned int size )
{
    return _ccMalloc( 0, size, 0, 2 );
}

/*
================
ccMemalign
================
*/
void *ccMemalign( unsigned int align, unsigned int size )
{
    return _ccMalloc( align, size, 0, 0 );
}

/*
================
ccMemalignB
================
*/
void *ccMemalignB( unsigned int align, unsigned int size )
{
    return _ccMalloc( align, size, 0, 2 );
}

/*
================
ccFree
================
*/
void ccFree( void *adrs )
{
    _ccFree( adrs );
}

/*
================
new
================
*/
void *operator new( unsigned int size )
{
    return _ccMalloc( 0, size, 0, 0 );
}

/*
================
delete
================
*/
void operator delete( void *adrs )
{
    _ccFree( adrs );
}


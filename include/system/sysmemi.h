// sysmemi.h -- the allocator as the engine's own units see it (invented name: the original header's
// name isn't recorded)
//
// Evidence: sysblt, sysdl, syslayer, syspcm and system call sysmem.cpp's _ccMalloc and _ccFree
// directly (the retail relocations), with the arguments sysmem.cpp's own wrappers pass, while the game
// units and libcc3d call the out-of-line ccMalloc, ccFree and operator delete. These engine units saw
// the wrappers inline. sysmem.cpp itself defines _ccMalloc and _ccFree static and doesn't include this.

#ifndef SYSMEMI_H
#define SYSMEMI_H

#include "system/sysmem.h"

void *_ccMalloc( unsigned int align, unsigned int size, unsigned int, int flag );
void _ccFree( void *adrs );

inline void *ccMalloc( unsigned int size )
{
    return _ccMalloc( 0, size, 0, 0 );
}

inline void *ccMallocB( unsigned int size )
{
    return _ccMalloc( 0, size, 0, 2 );
}

inline void *ccMemalign( unsigned int align, unsigned int size )
{
    return _ccMalloc( align, size, 0, 0 );
}

inline void *ccMemalignB( unsigned int align, unsigned int size )
{
    return _ccMalloc( align, size, 0, 2 );
}

inline void ccFree( void *adrs )
{
    _ccFree( adrs );
}

inline void *operator new( unsigned int size )
{
    return _ccMalloc( 0, size, 0, 0 );
}

inline void operator delete( void *adrs )
{
    _ccFree( adrs );
}

#endif // SYSMEMI_H

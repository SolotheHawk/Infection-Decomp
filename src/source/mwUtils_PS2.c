// mwUtils_PS2.c -- Metrowerks runtime start-up: C++ static initialisation and overlay loading

#include "source/mwUtils_PS2.h"
#include <string.h>
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"

/*
================
mwInit
================
*/
void mwInit( void )
{
    __initialize_cpp_rts( __static_init, __static_init_end,
        __exception_table_start__, __exception_table_end__ );
}

/*
================
mwBload
================
*/
// parked: retail stores argp[0] through the address it passes
// (addiu a2,sp,80; sb v0,0(a2)), this stores sp-relative first (the same in mpeg.cpp)
#ifdef NON_MATCHING // 001001c0 mwBload OPEN: 2 words, retail stores argp[0] through the address register it passes to sceDevctl; any pointer cast on the store (*(unsigned char *)argp = 16) reproduces it, a no-op cast on an unsigned char[16] and so a steering cast until a source reason is found
int mwBload( char *pFilePath, void *pAddress )
{
    int rfd;
    void *pBuffer;  // recorded by the debug info, never used
    int size;
    int size2;
    unsigned char argp[16];

    size = 0;
    rfd = sceOpen( pFilePath, SCE_RDONLY );
    if ( rfd >= 0 )
    {
        size = sceLseek( rfd, 0, SCE_SEEK_END );
        sceLseek( rfd, 0, SCE_SEEK_SET );
    }
    if ( size > 0 )
    {
        size2 = size;
        argp[0] = 16;
        sceDevctl( "cdrom0:", 0x4382, argp, 1, 0, 0 );
        size = sceRead( rfd, pAddress, size );
        if ( size >= 0 && size != size2 )
        {
            size = -1;
        }
    }
    if ( rfd >= 0 )
    {
        sceClose( rfd );
    }
    return size;
}
#endif

/*
================
mwLoadOverlay
================
*/
// parked: byte-exact only with bss and header locals, which retail's debug info doesn't record (a
// fakematch: the original kept the values in compiler temporaries)
#ifdef NON_MATCHING // 001002c0 mwLoadOverlay MATCH-PENDING: needs bss and header locals retail doesn't record
int mwLoadOverlay( char *pFilePath, void *pAddress )
{
    int size;
    int result;

    result = 0;
    size = mwBload( pFilePath, pAddress );
    if ( size > 0 )
    {
        unsigned int bss;
        struct mwOverlayHeader *header;

        header = (struct mwOverlayHeader *)pAddress;
        bss = header->sz_bss;
        FlushCache( 2 );
        if ( bss )
        {
            pAddress = (char *)pAddress + size;
            memset( pAddress, 0, bss );
        }
        __initialize_cpp_rts( (void **)header->_static_init,
            (void **)header->_static_init_end, 0, 0 );
        result = 1;
    }
    return result;
}
#endif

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
// complete, but fcheck can't confirm it: retail's linker left no relocations against the
// linker-defined tables (__static_init, __exception_table_start__, ...), so the four
// lui/addiu pairs read "relocated here only" though their values equal the retail symbols'
#ifdef NON_MATCHING // 00100180 mwInit
void mwInit( void )
{
    __initialize_cpp_rts( __static_init, __static_init_end,
        __exception_table_start__, __exception_table_end__ );
}
#endif

/*
================
mwBload
================
*/
// parked: needs sceOpen, sceLseek, sceRead, sceClose, sceDevctl (and SCE_RDONLY, SCE_SEEK_*)
// declared in sdk/sce.h. Open: retail stores argp[0] through the address it passes
// (addiu a2,sp,80; sb v0,0(a2)), this stores sp-relative first (the same in mpeg.cpp)
#ifdef NON_MATCHING // 001001c0 mwBload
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
// parked: needs FlushCache and memset declared in sdk/sce.h. With them it is byte-exact,
// but MATCH-PENDING: retail's debug info records no bss or header local
#ifdef NON_MATCHING // 001002c0 mwLoadOverlay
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

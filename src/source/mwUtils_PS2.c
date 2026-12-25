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
#ifdef NON_MATCHING // 001001c0 mwBload MATCH-PENDING: R17, byte-exact only with a cast on the argp[0] store, which makes it go through the address register passed to sceDevctl (the same in mpeg.cpp's ccDecodeMpeg); argp[0], *argp and inline helpers leave 2 words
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
        *(unsigned char *)argp = 16;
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
mwInitOverlay
================
*/
// invented name: clears the bss behind the size bytes loaded and runs the static initializers. A helper,
// as retail's debug info records no local for the header or the size of the bss
static inline void mwInitOverlay( void *pAddress, int size )
{
    struct mwOverlayHeader *header;
    unsigned int bss;

    header = (struct mwOverlayHeader *)pAddress;
    bss = header->sz_bss;
    FlushCache( 2 );
    if ( bss )
    {
        memset( pAddress = (char *)pAddress + size, 0, bss );
    }
    __initialize_cpp_rts( (void **)header->_static_init, (void **)header->_static_init_end, 0, 0 );
}

/*
================
mwLoadOverlay
================
*/
int mwLoadOverlay( char *pFilePath, void *pAddress )
{
    int size;
    int result;

    result = 0;
    size = mwBload( pFilePath, pAddress );
    if ( size > 0 )
    {
        mwInitOverlay( pAddress, size );
        result = 1;
    }
    return result;
}

// sifdev.h -- IOP file and device access
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available);
// valid C, so the C unit mwUtils_PS2.c can include it

#ifndef SIFDEV_H
#define SIFDEV_H

#define SCE_RDONLY      0x0001
#define SCE_SEEK_SET    0
#define SCE_SEEK_END    2

#ifdef __cplusplus
extern "C" {
#endif

int sceOpen( const char *filename, int flag, ... );
int sceClose( int fd );
int sceRead( int fd, void *buf, int nbyte );
int sceLseek( int fd, int offset, int where );
int sceDevctl( const char *devname, int cmd, const void *arg, unsigned int arglen, void *bufp,
               unsigned int buflen );
int sceFsReset( void );
int sceSifInitIopHeap( void );
void *sceSifAllocIopHeap( int size );
int sceSifFreeIopHeap( void *addr );

#ifdef __cplusplus
}
#endif

#endif // SIFDEV_H

// libsd.h -- the sound library's remote procedure call into the IOP
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBSD_H
#define LIBSD_H

#ifdef __cplusplus
extern "C" {
#endif

int sceSdRemote( int entry, ... );
int sceSdRemoteInit( void );

#ifdef __cplusplus
}
#endif

#endif // LIBSD_H

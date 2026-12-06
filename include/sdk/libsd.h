// libsd.h -- the sound library's remote procedure call into the IOP
// SCE SDK declarations, written from the SDK's documented interface (no SDK headers are available)

#ifndef LIBSD_H
#define LIBSD_H

#ifdef __cplusplus
extern "C" {
#endif

int sceSdRemote( int entry, ... );

#ifdef __cplusplus
}
#endif

#endif // LIBSD_H

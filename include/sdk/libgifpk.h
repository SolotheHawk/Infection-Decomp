// libgifpk.h -- the GIF packet builder
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBGIFPK_H
#define LIBGIFPK_H

#include "sdk/eetypes.h"

#ifdef __cplusplus
extern "C" {
#endif

struct sceGifPacket;  // sdk/sce.h (layout from the retail debug info)

int sceGifPkInit( struct sceGifPacket *pk, u_long128 *base );
void sceGifPkReset( struct sceGifPacket *pk );
void sceGifPkCnt( struct sceGifPacket *pk, unsigned int mode, unsigned int id, unsigned int addr );
void sceGifPkRef( struct sceGifPacket *pk, u_long128 *data, unsigned int qwc, unsigned int mode, unsigned int id,
                  unsigned int addr );
void sceGifPkEnd( struct sceGifPacket *pk, unsigned int mode, unsigned int id, unsigned int addr );
void sceGifPkTerminate( struct sceGifPacket *pk );
void sceGifPkOpenGifTag( struct sceGifPacket *pk, u_long128 gifTag );
void sceGifPkCloseGifTag( struct sceGifPacket *pk );
void sceGifPkAddGsAD( struct sceGifPacket *pk, int addr, unsigned long data );
u_long128 *sceGifPkReserve( struct sceGifPacket *pk, int qwc );

#ifdef __cplusplus
}
#endif

#endif // LIBGIFPK_H

// libdma.h -- the DMA library
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBDMA_H
#define LIBDMA_H

#ifdef __cplusplus
extern "C" {
#endif

struct sceDmaChan;  // sdk/sce.h (layout from the retail debug info)

struct sceDmaChan *sceDmaGetChan( int id );
int sceDmaSend( struct sceDmaChan *d, void *tag );

int sceDmaReset( int mode );

#ifdef __cplusplus
}
#endif

#endif // LIBDMA_H

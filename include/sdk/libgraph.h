// libgraph.h -- the GS library: image loads and path synchronization
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "sdk/eetypes.h"

#ifdef __cplusplus
extern "C" {
#endif

struct sceGsLoadImage;  // sdk/sce.h (layout from the retail debug info)

int sceGsSetDefLoadImage( struct sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w,
                          short h );
int sceGsExecLoadImage( struct sceGsLoadImage *lp, u_long128 *srcaddr );
int sceGsSyncPath( int mode, int timeout );
int sceGsSyncV( int mode );
void *sceGsSyncVCallback( int ( *func )() );

#ifdef __cplusplus
}
#endif

#endif // LIBGRAPH_H

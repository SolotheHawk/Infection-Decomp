// libgraph.h -- the GS library: image loads and path synchronization
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "sdk/eetypes.h"

#ifdef __cplusplus
extern "C" {
#endif

struct sceGsDBuff;      // sdk/sce.h
struct sceGsDrawEnv1;   // sdk/sce.h
struct sceGsLoadImage;  // sdk/sce.h (layout from the retail debug info)

int sceGsSetDefLoadImage( struct sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w,
                          short h );
int sceGsExecLoadImage( struct sceGsLoadImage *lp, u_long128 *srcaddr );
int sceGsSyncPath( int mode, int timeout );
int sceGsSyncV( int mode );
void *sceGsSyncVCallback( int ( *func )() );

void sceGsResetPath( void );
void sceGsResetGraph( short mode, short inter, short omode, short ffmode );
void sceGsSetDefDBuff( struct sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear );
void sceGsSetHalfOffset( struct sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff );
void sceGsSwapDBuff( struct sceGsDBuff *db, int id );
int sceDevVif0Reset( void );
int sceDevVu0Reset( void );

#ifdef __cplusplus
}
#endif

#endif // LIBGRAPH_H

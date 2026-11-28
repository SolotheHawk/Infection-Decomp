// sifrpc.h -- SIF RPC and IOP control
// SCE SDK declarations, written from the SDK's documented interface (no SDK headers are available)

#ifndef SIFRPC_H
#define SIFRPC_H

#ifdef __cplusplus
extern "C" {
#endif

void sceSifInitRpc( unsigned int mode );
int sceSifRebootIop( const char *img );
int sceSifSyncIop( void );
int sceSifLoadModule( const char *filename, int args, const char *argp );

#ifdef __cplusplus
}
#endif

#endif // SIFRPC_H

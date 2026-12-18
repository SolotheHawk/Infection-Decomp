// sifrpc.h -- SIF RPC and IOP control
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef SIFRPC_H
#define SIFRPC_H

#ifdef __cplusplus
extern "C" {
#endif

struct sceSifDmaData;  // sdk/sce.h
struct _sif_rpc_data;  // source/sndSYS.h, its one user
struct _sif_client_data;

void sceSifInitRpc( unsigned int mode );
int sceSifRebootIop( const char *img );
int sceSifSyncIop( void );
int sceSifLoadModule( const char *filename, int args, const char *argp );
unsigned int sceSifSetDma( struct sceSifDmaData *sdd, int len );
int sceSifDmaStat( unsigned int id );
int sceSifBindRpc( struct _sif_rpc_data *bind, unsigned int rid, unsigned int mode );
int sceSifCallRpc( struct _sif_client_data *cd, unsigned int fno, int mode, ... );
int sceSifCheckStatRpc( struct _sif_client_data *cd );

#ifdef __cplusplus
}
#endif

#endif // SIFRPC_H

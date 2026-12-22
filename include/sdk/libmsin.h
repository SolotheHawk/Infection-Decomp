// libmsin.h -- the MIDI stream input library (CSL), fed from the EE
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBMSIN_H
#define LIBMSIN_H

#ifdef __cplusplus
extern "C" {
#endif

struct sceCslCtx;  // sdk/sce.h

int sceMSIn_Init( struct sceCslCtx *ctx );
int sceMSIn_PutMsg( struct sceCslCtx *ctx, int port, unsigned int msg );
int sceMSIn_PutHsMsg( struct sceCslCtx *ctx, int port, struct sceMSInHsMsg *msg );

#ifdef __cplusplus
}
#endif

#endif // LIBMSIN_H

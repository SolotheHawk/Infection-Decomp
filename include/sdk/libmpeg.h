// libmpeg.h -- the MPEG2 decoder library
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBMPEG_H
#define LIBMPEG_H

#ifdef __cplusplus
extern "C" {
#endif

struct sceIpuRGB32;
struct sceMpeg;         // sdk/sce.h (layouts from the retail debug info)
union sceMpegCbData;

// callback types for sceMpegAddCallback
enum
{
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6
};

typedef int ( *sceMpegCallback )( struct sceMpeg *, union sceMpegCbData *, void * );

int sceMpegInit( void );
int sceMpegDemuxPssRing( struct sceMpeg *mp, unsigned char *data, int size, unsigned char *ring_buf, int ring_size );
int sceMpegCreate( struct sceMpeg *mp, unsigned char *work_area, int work_area_size );
int sceMpegDelete( struct sceMpeg *mp );
int sceMpegReset( struct sceMpeg *mp );
int sceMpegGetPicture( struct sceMpeg *mp, struct sceIpuRGB32 *rgb32, int mbcount );
int sceMpegIsEnd( struct sceMpeg *mp );
int sceMpegIsRefBuffEmpty( struct sceMpeg *mp );
sceMpegCallback sceMpegAddCallback( struct sceMpeg *mp, int type, sceMpegCallback cb, void *data );
sceMpegCallback sceMpegAddStrCallback( struct sceMpeg *mp, unsigned char str, int ch, sceMpegCallback cb, void *data );

#ifdef __cplusplus
}
#endif

#endif // LIBMPEG_H

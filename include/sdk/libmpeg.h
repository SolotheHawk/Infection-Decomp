// libmpeg.h -- the MPEG2 decoder library
// SCE SDK declarations, written from the SDK's documented interface (no SDK headers are available)

#ifndef LIBMPEG_H
#define LIBMPEG_H

#ifdef __cplusplus
extern "C" {
#endif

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
int sceMpegCreate( struct sceMpeg *mp, unsigned char *work_area, int work_area_size );
int sceMpegDelete( struct sceMpeg *mp );
int sceMpegReset( struct sceMpeg *mp );
int sceMpegIsEnd( struct sceMpeg *mp );
int sceMpegIsRefBuffEmpty( struct sceMpeg *mp );
sceMpegCallback sceMpegAddCallback( struct sceMpeg *mp, int type, sceMpegCallback cb, void *data );
sceMpegCallback sceMpegAddStrCallback( struct sceMpeg *mp, unsigned char str, int ch, sceMpegCallback cb, void *data );

#ifdef __cplusplus
}
#endif

#endif // LIBMPEG_H

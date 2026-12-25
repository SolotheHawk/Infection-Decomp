// mpeg.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MPEG_H
#define MPEG_H

#include "sdk/sce.h"
#include "system/system.h"
#include "system/thread.h"

struct TimeStamp;
struct VoData;
struct VoTag;
struct VoBuf;
struct StrFile;
struct VideoDec;
struct sceMpegCbDataStr;
struct sceMpeg;
struct ReadBuf;
struct ViBuf;
struct AudioDec;
union sceMpegCbData;
struct sceMpegCbDataTimeStamp;
struct sceMpegCbDataError;

struct ViBuf
{   // size 0x60
    u_long128 *data;                             // 0x00
    u_long128 *tag;                              // 0x04
    int n;                                       // 0x08
    int dmaStart;                                // 0x0c
    int dmaN;                                    // 0x10
    int readBytes;                               // 0x14
    int buffSize;                                // 0x18
    sceIpuDmaEnv env;                            // 0x1c
    int sema;                                    // 0x40
    int isActive;                                // 0x44
    long totalBytes;                             // 0x48
    TimeStamp *ts;                               // 0x50
    int n_ts;                                    // 0x54
    int count_ts;                                // 0x58
    int wt_ts;                                   // 0x5c
};

struct TimeStamp
{   // size 0x18
    long pts;                                    // 0x00
    long dts;                                    // 0x08
    int pos;                                     // 0x10
    int len;                                     // 0x14
};

struct VideoDec
{   // size 0xb8
    sceMpeg mpeg;                                // 0x00
    ViBuf vibuf;                                 // 0x48
    unsigned int state;                          // 0xa8
    int sema;                                    // 0xac
    int hid_endimage;                            // 0xb0
    int hid_vblank;                              // 0xb4
};

struct VoBuf
{   // size 0x14
    VoData *data;                                // 0x00
    VoTag *tag;                                  // 0x04
    int write;                                   // 0x08
    volatile int count;                          // 0x0c  // volatile: shared with the interrupt handlers; retail rereads it (vblankHandler, handler_endimage)
    int size;                                    // 0x10
};

struct StrFile
{   // size 0x34
    int isOnCD;                                  // 0x00
    int size;                                    // 0x04
    sceCdlFILE fp;                               // 0x08
    unsigned char *iopBuf;                       // 0x2c
    int fd;                                      // 0x30
};

struct SpuStreamHeader
{   // size 0x20
    char id[4];                                  // 0x00
    int size;                                    // 0x04
    int type;                                    // 0x08
    int rate;                                    // 0x0c
    int ch;                                      // 0x10
    int interSize;                               // 0x14
    int loopStart;                               // 0x18
    int loopEnd;                                 // 0x1c
};

struct SpuStreamBody
{   // size 0x8
    char id[4];                                  // 0x00
    int size;                                    // 0x04
};

struct AudioDec
{   // size 0x5c
    int state;                                   // 0x00
    SpuStreamHeader sshd;                        // 0x04
    SpuStreamBody ssbd;                          // 0x24
    int hdrCount;                                // 0x2c
    unsigned char *data;                         // 0x30
    int put;                                     // 0x34
    int count;                                   // 0x38
    int size;                                    // 0x3c
    int totalBytes;                              // 0x40
    int iopBuff;                                 // 0x44
    int iopBuffSize;                             // 0x48
    int iopLastPos;                              // 0x4c
    int iopPausePos;                             // 0x50
    int totalBytesSent;                          // 0x54
    int iopZero;                                 // 0x58
};

struct ReadBuf
{   // size 0x5000c
    unsigned char data[327680];                  // 0x00
    int put;                                     // 0x50000
    int count;                                   // 0x50004
    int size;                                    // 0x50008
};

struct VoData
{   // size 0x151800
    unsigned char v[1382400];                    // 0x00
};

union QWORD
{   // size 0x10
    u_long128 q;                                 // 0x00
    unsigned long l[2];                          // 0x00
    unsigned int i[4];                           // 0x00
    unsigned short s[8];                         // 0x00
    unsigned char c[16];                         // 0x00
};

struct VoTag
{   // size 0x40440
    int status;                                  // 0x00
    int dummy[15];                               // 0x04
    unsigned int v[2][32896];                    // 0x40
};
// INVENTED NAME: the bytes the decoder still holds (queued DMA and unread input), read under the buffer's
// semaphore. Retail records no local for the sum, so it lives in an inline helper.
inline int viBufPending( ViBuf *f )
{
    int pending;

    WaitSema( f->sema );
    pending = f->readBytes + ( f->dmaN << 11 );
    SignalSema( f->sema );
    return pending;
}

// INVENTED NAME: empties the output ring. A helper because retail's videoDecMain loads the global voBuf once
// for both stores.
inline void voBufClear( VoBuf *f )
{
    f->count = 0;
    f->write = 0;
}

void startDisplay( int waitEven );
int voBufIsFull( VoBuf *f );
void switchThread();
int strFileClose( StrFile *file );
unsigned int videoDecGetState( VideoDec *vd );
int videoCallback( sceMpeg *, sceMpegCbDataStr *str, void *data );
void readBufCreate( ReadBuf *b );
int handler_endimage( int  );
int videoDecIsFlushed( VideoDec *vd );
void proceedAudio();
void videoDecMain( VideoDec *vd );
void viBufBeginPut( ViBuf *f, unsigned char * *ptr0, int *len0, unsigned char * *ptr1, int *len1 );
int decBs0( VideoDec *vd );
void voBufCreate( VoBuf *f, int size );
int audioDecSendToIOP( AudioDec *ad );
void audioDecEndPut( AudioDec *ad, int size );
void voBufDelete( VoBuf *f );
int viBufStopDMA( ViBuf *f );
int readBufEndPut( ReadBuf *b, int size );
int mpegStopDMA( sceMpeg *, sceMpegCbData *, void * );
void videoDecAbort( VideoDec *vd );
void videoDecBeginPut( VideoDec *vd, unsigned char * *ptr0, int *len0, unsigned char * *ptr1, int *len1 );
int ccDecodeMpeg( char *name, unsigned int flag );
int strFileOpen( StrFile *file, char *filename );
void readBufDelete( ReadBuf * );
int audioDecIsPreset( AudioDec *ad );
void setImageTag( unsigned int *tags, void *image, int index, int image_w, int image_h );
void audioDecReset( AudioDec *ad );
int mpegTS( sceMpeg *, sceMpegCbDataTimeStamp *cbts, void * );
int viBufAddDMA( ViBuf *f );
int readBufEndGet( ReadBuf *b, int size );
void videoDecReset( VideoDec *vd );
void videoDecEndPut( VideoDec *vd, int size );
int videoDecPutTs( VideoDec *vd, long pts_val, long dts_val, unsigned char *start, int len );
int pcmCallback( sceMpeg *, sceMpegCbDataStr *str, void *data );
int readBufBeginPut( ReadBuf *b, unsigned char * *ptr );
int mpegRestartDMA( sceMpeg *, sceMpegCbData *, void * );
int mpegError( sceMpeg *, sceMpegCbDataError *, void * );
int viBufRestartDMA( ViBuf *f );
int videoDecDelete( VideoDec *vd );
int viBufGetTs( ViBuf *f, TimeStamp *ts );
int audioDecDelete( AudioDec *ad );
int viBufModifyPts( ViBuf *f, TimeStamp *new_ts );
int audioDecCreate( AudioDec *ad, unsigned char *buff, int buffSize, int iopBuffSize );
int viBufReset( ViBuf *f );
int mpegNodata( sceMpeg *, sceMpegCbData *, void * );
int vblankHandler();
int videoDecCreate( VideoDec *vd, unsigned char *mpegWork, int mpegWorkSize, u_long128 *data, u_long128 *tag, int tagSize, TimeStamp *pts, int n_pts );
int videoDecSetStream( VideoDec *vd, int strType, int ch, int (*cb)(sceMpeg *, sceMpegCbData *, void *), void *data );
void endDisplay();
void audioDecStart( AudioDec *ad );
int videoDecFlush( VideoDec *vd );
void audioDecBeginPut( AudioDec *ad, unsigned char * *ptr0, int *len0, unsigned char * *ptr1, int *len1 );
int strFileRead( StrFile *file, void *buff, int size );
int readBufBeginGet( ReadBuf *b, unsigned char * *ptr );

// INVENTED NAME: creates a binary semaphore. Retail's videoDecCreate records no SemaParam local, so the parameter block is
// an inline helper's.
inline int createBinarySema()
{
    SemaParam param;

    param.initCount = 1;
    param.maxCount = 1;
    return CreateSema( &param );
}

// INVENTED NAME: waits one frame when a screen change is pending, then switches the system to vblank mode. Retail keeps
// the ccSys pointer in a saved register across the ccBreathThread call and records no local for it.
inline void startVblankMode( ccSystem *sys )
{
    if ( sys->changeScreen_hf >= 0 )
    {
        ccBreathThread( 1 );
    }
    sys->vblankMode = 1;
}

// INVENTED NAME: the next free picture slot of the output ring, or 0 when the ring is full.
inline VoData *voBufBeginPut( VoBuf *f )
{
    if ( voBufIsFull( f ) )
    {
        return 0;
    }
    return f->data + f->write;
}

// INVENTED NAME: whether the output ring holds no picture
inline int voBufIsEmpty( VoBuf *f )
{
    return f->count == 0;
}

// INVENTED NAME: the oldest picture's tag, or 0 when the ring is empty
inline VoTag *voBufGetTag( VoBuf *f )
{
    if ( voBufIsEmpty( f ) )
    {
        return 0;
    }
    return &f->tag[( f->write - f->count + f->size ) % f->size];
}

// INVENTED NAME: publishes the slot voBufBeginPut returned; the display side drains it in handler_endimage.
inline void voBufEndPut( VoBuf *f )
{
    DIntr();
    f->tag[f->write].status = 2;
    f->count++;
    f->write = ( f->write + 1 ) % f->size;
    EIntr();
}

// INVENTED NAME: queues one timestamp for the input just written, unless the ring is full. A helper because
// retail's videoDecPutTs reaches the timestamp's fields through registers and keeps ViBuf in a register.
inline int viBufPutTs( ViBuf *f, TimeStamp *ts )
{
    int ret = 0;

    WaitSema( f->sema );
    if ( f->count_ts < f->n_ts )
    {
        viBufModifyPts( f, ts );
        if ( ts->pts >= 0 || ts->dts >= 0 )
        {
            f->ts[f->wt_ts].pts = ts->pts;
            f->ts[f->wt_ts].dts = ts->dts;
            f->ts[f->wt_ts].pos = ts->pos;
            f->ts[f->wt_ts].len = ts->len;
            f->count_ts++;
            f->wt_ts = ( f->wt_ts + 1 ) % f->n_ts;
        }
        ret = 1;
    }
    SignalSema( f->sema );
    return ret;
}

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int isWithAudio;
extern ReadBuf *readBuf;
extern VideoDec *videoDec;
extern AudioDec *audioDec;
extern VoBuf *voBuf;
class ccTscb;
extern ccTscb *wakeTesb;
extern int videoDecTh;
extern int defMainTh;
extern int isCountVblank;
extern int vblankCount;
extern int isFrameEnd;
extern int oddeven;
extern int handler_error;
extern int isStrFileInit;
extern StrFile infile;

#endif // MPEG_H

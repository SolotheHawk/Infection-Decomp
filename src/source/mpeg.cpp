// mpeg.cpp -- MPEG movie playback: stream reader, video/audio decoders, IPU/DMA ring buffers

#include "source/mpeg.h"
#include "source/sndlib.h"
#include "source/sdmng.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "system/sysview.h"
#include "system/thread.h"
#include "system/cdvd.h"
#include "sdk/sifdev.h"
#include "sdk/libcdvd.h"
#include "sdk/libsd.h"
#include "sdk/libmpeg.h"
#include "sdk/eeregs.h"
#include "sdk/libgifpk.h"
#include "sdk/libdma.h"
#include "system/syslayer.h"
#include "sdk/sifrpc.h"
#include <string.h>

#ifdef NON_MATCHING
// R18 helpers pending in include/system/system.h (invented names): retail ends every interrupt handler with
// sync and ei, and reads the gp register for ThreadParam::gpReg (addiu %0,$gp,0, no relocation)
#define ccExitHandler() asm __volatile__( "sync \n ei" )

static inline char *ccGetGP()
{
    char *g;
    asm __volatile__( "addiu %0, $gp, 0" : "=r"( g ) );
    return g;
}
#endif

static int copy2area( unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1 );
// the stream header the decoder collects before the audio data: SpuStreamHeader, then SpuStreamBody
#define AUDIO_HDR_SIZE ( sizeof( SpuStreamHeader ) + sizeof( SpuStreamBody ) )

static char _0_buf[2048];
static unsigned char *mpegWork;
static u_long128 *viBufData;
static u_long128 *viBufTag;
static TimeStamp *timeStamp;
static unsigned char *audioBuff;
static char *defMainStack;
static char *videoDecStack;
static unsigned int mpegWorkSize;
static signed char thEndFlag;
static signed char retFlag;
static int sendToIOP( int dst, unsigned char *src, int size );
static void iopGetArea( int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos );
static int sendToIOP2area( int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1 );
static void changeInputVolume( unsigned int val );
static int cpy2area( unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1 );
static void initAll( char *bsfilename );
static void termAll();
static int isAudioOK();
static int readMpeg( VideoDec *vd, ReadBuf *rb, StrFile *file );

/*
================
ccDecodeMpeg
================
*/
#ifdef NON_MATCHING // 00409df0 ccDecodeMpeg__FPcUi OPEN: 2 of 107 words, register/schedule: retail forms the address of argp before the byte store
int ccDecodeMpeg( char *name, unsigned int flag )
{
    unsigned char argp[16];                  // sp+64

    argp[0] = 16;
    sceDevctl( "cdrom0:", 0x4382, argp, 1, 0, 0 );
    ccSys->zbuffSw = 0;
    ccSys->SetScreenMode( 640, 448, 2 );
    startVblankMode( ccSys );
    sceGsSyncVCallback( vblankHandler );
    isWithAudio = flag & 1;
    if ( ccSys->spadSw )
    {
        ccSys->spadAdrs = ccSys->spadWork = (unsigned int)ccMalloc( 16384 );
        ccSys->spadSw = 0;
    }
    initAll( name );
    retFlag = 0;
    thEndFlag = 0;
    while ( !thEndFlag )
    {
        ccBreathThread( 1 );
    }
    termAll();
    ccBreathThread( 1 );
    if ( ccSys->spadSw != 1 )
    {
        ccFree( (void *)ccSys->spadWork );
        ccSys->spadAdrs = ccSys->spadWork = 0x70000000;
        ccSys->spadSw = 1;
    }
    ccSys->zbuffSw = 1;
    ccSys->SetScreenMode( 512, 448, 0 );
    return retFlag;
}
#endif

/*
================
defMain
================
*/
static int defMain( void * )
{
    readMpeg( videoDec, readBuf, &infile );
    SleepThread();
    return 0;
}

/*
================
readMpeg
================
*/
#ifdef NON_MATCHING // 00409fe0 readMpeg__FP8VideoDecP7ReadBufP7StrFile OPEN: 110 of 169 words, register/schedule: vd, rb and readrest land in s3/s2/s1 instead of s2/s1/s3
static int readMpeg( VideoDec *vd, ReadBuf *rb, StrFile *file )
{
    int isPaused = 0;                        // recorded in the debug info; nothing reads it
    unsigned int pushed = 0;                 // recorded in the debug info; nothing reads it
    unsigned int button_old = 0;             // recorded in the debug info; nothing reads it
    int isStarted;                           // s5
    int proceed;                             // s4
    int count;                               // s4
    int writerest;                           // s0
    int readrest;                            // s3
    int getsize;                             // v0
    int putsize;                             // v0
    unsigned char *put_ptr;                  // sp+136
    unsigned char *get_ptr;                  // sp+140
    unsigned int ctrlmask;                   // v0

    writerest = file->size;
    readrest = writerest;
    isStarted = 0;
    while ( writerest > 4 && videoDecGetState( vd ) != 3 )
    {
        ctrlmask = ccSys->pad[0].push;
        if ( ctrlmask != 0 && vd->mpeg.frameCount > 10
            && ( ctrlmask & ( saveData->assignPADok | saveData->assignPADcancel | 0x800 ) ) != 0 )
        {
            videoDecAbort( videoDec );
            retFlag = -1;
        }
        putsize = readBufBeginPut( rb, &put_ptr );
        if ( readrest > 0 && putsize >= 0x10000 )
        {
            proceed = strFileRead( file, put_ptr, putsize );
            readBufEndPut( rb, proceed );
            readrest -= proceed;
        }
        switchThread();
        getsize = readBufBeginGet( rb, &get_ptr );
        if ( getsize > 0 )
        {
            count = sceMpegDemuxPssRing( &vd->mpeg, get_ptr, getsize, rb->data, rb->size );
            readBufEndGet( rb, count );
            writerest -= count;
        }
        proceedAudio();
        if ( !isStarted && voBufIsFull( voBuf ) && isAudioOK() )
        {
            startDisplay( 1 );
            if ( isWithAudio )
            {
                audioDecStart( audioDec );
            }
            isStarted = 1;
        }
    }
    while ( !videoDecFlush( vd ) )
    {
        switchThread();
    }
    while ( !videoDecIsFlushed( vd ) && videoDecGetState( vd ) != 3 )
    {
        switchThread();
    }
    endDisplay();
    if ( isWithAudio )
    {
        audioDecReset( audioDec );
    }
    thEndFlag = 1;
    return 1;
}
#endif

/*
================
switchThread
================
*/
void switchThread()
{
    RotateThreadReadyQueue( 20 );
}

/*
================
isAudioOK
================
*/
static int isAudioOK()
{
    if ( isWithAudio )
    {
        return audioDecIsPreset( audioDec );
    }
    return 1;
}

/*
================
WakeThread
================
*/
static void WakeThread( ccTscb * )
{
    while ( 1 )
    {
        if ( defMainTh )
        {
            ResumeThread( defMainTh );
        }
        if ( videoDecTh )
        {
            ResumeThread( videoDecTh );
        }
        ccBreathThread( 1 );
    }
}

/*
================
initAll
================
*/
#ifdef NON_MATCHING // 0040a340 initAll__FPc OPEN: 188 of 205 words, size/frame: retail keeps seven saved registers (frame 176 against 80), reads D_CTRL/D_STAT through lui at/-8192 addresses and keeps mpegWorkSize in a register; the gp reads are the pending R18 helper ccGetGP
static void initAll( char *bsfilename )
{
    ThreadParam th_param;                    // sp+128

    *D_CTRL |= 3;
    *D_STAT = 4;
    readBuf = (ReadBuf *)ccMemalign( 128, 0x5000c );
    readBufCreate( readBuf );
    sceMpegInit();
    mpegWorkSize = 0x2fa4d0;
    mpegWork = (unsigned char *)ccMemalign( 128, mpegWorkSize );
    timeStamp = (TimeStamp *)ccMemalign( 128, 0x3000 );
    viBufData = (u_long128 *)ccMemalign( 128, 0x80000 );
    viBufTag = (u_long128 *)ccMemalign( 128, 0x1010 );
    videoDec = (VideoDec *)ccMemalign( 128, sizeof( VideoDec ) );
    videoDecCreate( videoDec, mpegWork, mpegWorkSize, viBufData, viBufTag, 256, timeStamp, 512 );
    audioBuff = (unsigned char *)ccMemalign( 128, 0xc000 );
    audioDec = (AudioDec *)ccMemalign( 128, sizeof( AudioDec ) );
    audioDecCreate( audioDec, audioBuff, 0xc000, 0x6000 );
    videoDecSetStream( videoDec, 0, 0, (sceMpegCallback)videoCallback, readBuf );
    if ( isWithAudio )
    {
        videoDecSetStream( videoDec, 2, 0, (sceMpegCallback)pcmCallback, readBuf );
    }
    voBuf = (VoBuf *)ccMemalign( 128, sizeof( VoBuf ) );
    voBufCreate( voBuf, 2 );
    wakeTesb = ccStartThread( (void (*)( void * ))WakeThread, 3, 2048 );
    wakeTesb->name = "MPEG WAKE";
    defMainStack = (char *)ccMalloc( 0x4000 );
    th_param.entry = (void *)defMain;
    th_param.stack = defMainStack;
    th_param.stackSize = 0x4000;
    th_param.initPriority = 20;
    th_param.gpReg = ccGetGP();
    th_param.option = 0;
    defMainTh = CreateThread( &th_param );
    videoDecStack = (char *)ccMalloc( 0x4000 );
    th_param.entry = (void *)videoDecMain;
    th_param.stack = videoDecStack;
    th_param.stackSize = 0x4000;
    th_param.initPriority = 20;
    th_param.gpReg = ccGetGP();
    th_param.option = 0;
    videoDecTh = CreateThread( &th_param );
    while ( !strFileOpen( &infile, bsfilename ) )
    {
    }
    videoDec->hid_endimage = AddDmacHandler( 2, handler_endimage, 0 );
    EnableDmac( 2 );
    StartThread( defMainTh, 0 );
    StartThread( videoDecTh, videoDec );
}
#endif

/*
================
termAll
================
*/
static void termAll()
{
    voBufDelete( voBuf );
    ccFree( voBuf );
    readBufDelete( readBuf );
    ccFree( readBuf );
    TerminateThread( videoDecTh );
    DeleteThread( videoDecTh );
    ccFree( videoDecStack );
    TerminateThread( defMainTh );
    DeleteThread( defMainTh );
    ccFree( defMainStack );
    ccDeleteThread( wakeTesb );
    DisableDmac( 2 );
    RemoveDmacHandler( 2, videoDec->hid_endimage );
    audioDecDelete( audioDec );
    ccFree( audioBuff );
    videoDecDelete( videoDec );
    ccFree( audioDec );
    ccFree( videoDec );
    ccFree( viBufTag );
    ccFree( viBufData );
    ccFree( timeStamp );
    ccFree( mpegWork );
    strFileClose( &infile );
}

/*
================
proceedAudio
================
*/
void proceedAudio()
{
    audioDecSendToIOP( audioDec );
}

/*
================
voBufCreate
================
*/
void voBufCreate( VoBuf *f, int size )
{
    int i;
    f->data = (VoData *)( (unsigned int)ccMemalign( 128, size * sizeof( VoData ) ) & 0x0fffffff | 0x20000000 );
    f->tag = (VoTag *)ccMemalign( 128, size * sizeof( VoTag ) );
    f->size = size;
    f->count = 0;
    f->write = 0;
    for ( i = 0; i < size; i++ )
    {
        f->tag[i].status = 0;
    }
}

/*
================
voBufDelete
================
*/
void voBufDelete( VoBuf *f )
{
    ccFree( f->tag );
    ccFree( (void *)( (unsigned int)f->data & 0x0fffffff ) );
}

/*
================
voBufIsFull
================
*/
int voBufIsFull( VoBuf *f )
{
    return f->count == f->size;
}

/*
================
setImageTag
================
*/
#ifdef NON_MATCHING // 0040a940 setImageTag__FPUiPviii OPEN: 101 of 253 words, register/schedule: saved registers allocate differently (mbx/dbp/image_w/image_h)
void setImageTag( unsigned int *tags, void *image, int index, int image_w, int image_h )
{
    sceGifPacket packet;                     // sp+144
    int mby = image_h >> 4;                  // s0
    int mbx = image_w >> 4;                  // s6
    unsigned long giftag[2] = { 0x1000000000000000, 0xe };      // sp+160
    unsigned long giftag_eop[2] = { 0x1000000000008000, 0xe };  // sp+176
    int spos[4];                             // sp+192
    unsigned long *tag;                      // v0
    int j;                                   // s2
    int i;                                   // s1
    unsigned int xdir;                       // v0
    unsigned int rrh;                        // v0
    unsigned int rrw;                        // v0
    unsigned int dsay;                       // v0
    unsigned int dsax;                       // v0
    unsigned int dir;                        // v0
    unsigned int dpsm;                       // v0
    unsigned int dbw;                        // v0
    unsigned int dbp;                        // s7

    sceGifPkInit( &packet, (u_long128 *)( (unsigned int)tags & 0x0fffffff | 0x20000000 ) );
    sceGifPkReset( &packet );
    dbp = ccSys->buffEndAdrs;
    dbw = 12;
    dpsm = 0;
    if ( index == 0 )
    {
        sceGifPkCnt( &packet, 0, 0, 0 );
        sceGifPkOpenGifTag( &packet, *(u_long128 *)giftag );
        sceGifPkAddGsAD( &packet, 0x50, (unsigned long)dbp << 32 | (unsigned long)dbw << 48 | (unsigned long)dpsm << 56 );
        rrw = 16;
        rrh = 16;
        sceGifPkAddGsAD( &packet, 0x52, (unsigned long)rrw | (unsigned long)rrh << 32 );
        sceGifPkCloseGifTag( &packet );
        for ( i = 0; i < mbx; i++ )
        {
            for ( j = 0; j < mby; j++ )
            {
                sceGifPkCnt( &packet, 0, 0, 0 );
                sceGifPkOpenGifTag( &packet, *(u_long128 *)giftag );
                dsax = i * 16;
                dsay = j * 16;
                dir = 0;
                sceGifPkAddGsAD( &packet, 0x51, (unsigned long)dsax << 32 | (unsigned long)dsay << 48 | (unsigned long)dir << 59 );
                xdir = 0;
                sceGifPkAddGsAD( &packet, 0x53, xdir );
                sceGifPkCloseGifTag( &packet );
                tag = (unsigned long *)sceGifPkReserve( &packet, 4 );
                tag[0] = (unsigned long)0x08000000 << 32 | 64;
                tag[1] = 0;
                sceGifPkRef( &packet, (u_long128 *)( (unsigned int)image & 0x0fffffff ), 64, 0, 0, 0 );
                image = (unsigned char *)image + 1024;
            }
        }
    }
    sceGifPkEnd( &packet, 0, 0, 0 );
    ccLayer::active->view->GetScreenClip( spos );
    sceGifPkOpenGifTag( &packet, *(u_long128 *)giftag_eop );
    sceGifPkAddGsAD( &packet, 0x3f, 0 );
    sceGifPkAddGsAD( &packet, 0x14, 0x60 );
    sceGifPkAddGsAD( &packet, 6, (unsigned long)dbp | (unsigned long)dbw << 14 | (unsigned long)dpsm << 20 | 10UL << 26 | 10UL << 30 | 1UL << 35 );
    sceGifPkAddGsAD( &packet, 0x47, 0x30000 );
    sceGifPkAddGsAD( &packet, 0x4e, 1UL << 32 );
    sceGifPkAddGsAD( &packet, 1, 0x80808080 );
    sceGifPkAddGsAD( &packet, 0, 0x116 );
    sceGifPkAddGsAD( &packet, 3, 0x80008 );
    sceGifPkAddGsAD( &packet, 5, (long)spos[0] | (long)spos[1] << 16 );
    sceGifPkAddGsAD( &packet, 3, (long)( image_w * 16 + 8 ) | (long)( image_h * 16 + 8 ) << 16 );
    sceGifPkAddGsAD( &packet, 5, (long)spos[2] | (long)spos[3] << 16 );
    sceGifPkCloseGifTag( &packet );
    sceGifPkTerminate( &packet );
}
#endif

/*
================
vblankHandler
================
*/
#ifdef NON_MATCHING // 0040ad40 vblankHandler__Fv OPEN: 101 of 141 words, control flow: retail tests voBuf->count with xor/sltiu (an == compare against a zero constant) and builds the tag at one join; sync and ei are the pending R18 helper ccExitHandler on each return
int vblankHandler()
{
    sceDmaChan *dmaGif_loadimage;
    VoTag *tag;

    ccSys->frameRateCnt++;
    dmaGif_loadimage = sceDmaGetChan( 2 );
    oddeven = ( *GS_CSR >> 13 ) & 1;
    if ( isCountVblank )
    {
        vblankCount++;
        handler_error = sceGsSyncPath( 1, 0 );
        if ( handler_error == 0 )
        {
            if ( voBuf->count == 0 )
            {
                tag = 0;
            }
            else
            {
                tag = &voBuf->tag[( voBuf->write - voBuf->count + voBuf->size ) % voBuf->size];
            }
            if ( tag == 0 )
            {
                ccExitHandler();
 return 0;
            }
            if ( oddeven == 0 && tag->status == 2 )
            {
                ccSys->SwapDoubleBuffer( 0 );
                sceGsSyncPath( 0, 0 );
                sceDmaSend( dmaGif_loadimage, tag->v[0] );
                tag->status = 1;
            }
            else if ( oddeven == 1 && tag->status == 1 )
            {
                ccSys->SwapDoubleBuffer( 0 );
                sceGsSyncPath( 0, 0 );
                sceDmaSend( dmaGif_loadimage, tag->v[1] );
                tag->status = 0;
                isFrameEnd = 1;
            }
            else
            {
                ccExitHandler();
 return 0;
            }
            if ( defMainTh )
            {
                iSuspendThread( defMainTh );
            }
            if ( videoDecTh )
            {
                iSuspendThread( videoDecTh );
            }
            ccExitHandler();
 return 1;
        }
    }
    ccExitHandler();
 return 0;
}
#endif

/*
================
handler_endimage
================
*/
#ifdef NON_MATCHING // 0040af60 handler_endimage__Fi OPEN: 12 of 16 words, schedule: retail reloads voBuf->count before the decrement; sync and ei are the pending R18 helper ccExitHandler
int handler_endimage( int )
{
    if ( isFrameEnd )
    {
        if ( voBuf->count > 0 )
        {
            voBuf->count--;
        }
        isFrameEnd = 0;
    }
    ccExitHandler();
    return 0;
}
#endif

/*
================
startDisplay
================
*/
void startDisplay( int waitEven )
{
    while ( waitEven == sceGsSyncV( 0 ) )
    {
    }
    isCountVblank = 1;
    vblankCount = 0;
}

/*
================
endDisplay
================
*/
void endDisplay()
{
    isCountVblank = 0;
}

/*
================
videoCallback
================
*/
#ifdef NON_MATCHING // 0040b010 videoCallback__FP7sceMpegP16sceMpegCbDataStrPv OPEN: 8 of 75 words, register/schedule: ps1/s0/s1 land in s3/s1/s0 instead of s0/s1/s3
int videoCallback( sceMpeg *, sceMpegCbDataStr *str, void *data )
{
    int len;                                 // s0
    unsigned char *pd0;                      // sp+96
    unsigned char *pd1;                      // sp+100
    int d0;                                  // sp+104
    int d1;                                  // sp+108
    unsigned char *pd0Unc;                   // v0
    unsigned char *pd1Unc;                   // v0
    int s1;                                  // s1
    int s0;                                  // v0
    unsigned char *ps1;                      // s0
    unsigned char *ps0;                      // v0
    ReadBuf *rb;                             // v0

    rb = (ReadBuf *)data;
    ps1 = rb->data;
    ps0 = str->data;
    s0 = rb->data + rb->size - ps0;
    if ( str->len < s0 )
    {
        s0 = str->len;
    }
    s1 = str->len - s0;
    videoDecBeginPut( videoDec, &pd0, &d0, &pd1, &d1 );
    pd0Unc = (unsigned char *)( (unsigned int)pd0 & 0x0fffffff | 0x20000000 );
    pd1Unc = (unsigned char *)( (unsigned int)pd1 & 0x0fffffff | 0x20000000 );
    len = copy2area( pd0Unc, d0, pd1Unc, d1, ps0, s0, ps1, s1 );
    if ( len > 0 )
    {
        videoDecPutTs( videoDec, str->pts, str->dts, pd0, len );
    }
    videoDecEndPut( videoDec, len );
    if ( len > 0 )
    {
        return 1;
    }
    return 0;
}
#endif

/*
================
pcmCallback
================
*/
int pcmCallback( sceMpeg *, sceMpegCbDataStr *str, void *data )
{
    ReadBuf *rb;
    unsigned char *ps1;
    unsigned char *ps0;
    int s0;
    int s1;
    unsigned char *pd0;
    unsigned char *pd1;
    int d0;
    int d1;
    int len;
    int ret;
    rb = (ReadBuf *)data;
    ps1 = rb->data;
    ps0 = str->data;
    ps0 += 4;
    if ( ps0 >= rb->data + rb->size )
    {
        ps0 -= rb->size;
    }
    len = str->len - 4;
    s0 = rb->data + rb->size - ps0;
    if ( len < s0 )
    {
        s0 = len;
    }
    s1 = len - s0;
    audioDecBeginPut( audioDec, &pd0, &d0, &pd1, &d1 );
    ret = copy2area( pd0, d0, pd1, d1, ps0, s0, ps1, s1 );
    audioDecEndPut( audioDec, ret );
    if ( ret > 0 )
    {
        return 1;
    }
    return 0;
}

/*
================
copy2area
================
*/
static int copy2area( unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1 )
{
    if ( d0 + d1 < s0 + s1 )
    {
        return 0;
    }
    if ( s0 >= d0 )
    {
        memcpy( pd0, ps0, d0 );
        memcpy( pd1, ps0 + d0, s0 - d0 );
        memcpy( pd1 + s0 - d0, ps1, s1 );
    }
    else if ( s1 >= d0 - s0 )
    {
        memcpy( pd0, ps0, s0 );
        memcpy( pd0 + s0, ps1, d0 - s0 );
        memcpy( pd1, ps1 + d0 - s0, s1 - ( d0 - s0 ) );
    }
    else
    {
        memcpy( pd0, ps0, s0 );
        memcpy( pd0 + s0, ps1, s1 );
    }
    return s0 + s1;
}

/*
================
readBufCreate
================
*/
void readBufCreate( ReadBuf *b )
{
    b->count = 0;
    b->put = 0;
    b->size = sizeof( b->data );
}

/*
================
readBufDelete
================
*/
void readBufDelete( ReadBuf * )
{
}

/*
================
readBufBeginPut
================
*/
int readBufBeginPut( ReadBuf *b, unsigned char * *ptr )
{
    int size;
    size = b->size - b->count;
    if ( size )
    {
        *ptr = b->data + b->put;
    }
    return size;
}

/*
================
readBufEndPut
================
*/
int readBufEndPut( ReadBuf *b, int size )
{
    int size_ok;
    size_ok = b->size - b->count;
    size = size < size_ok ? size : size_ok;
    b->put = ( b->put + size ) % b->size;
    b->count += size;
    return size;
}

/*
================
readBufBeginGet
================
*/
int readBufBeginGet( ReadBuf *b, unsigned char * *ptr )
{
    if ( b->count )
    {
        *ptr = b->data + ( b->put - b->count + b->size ) % b->size;
    }
    return b->count;
}

/*
================
readBufEndGet
================
*/
int readBufEndGet( ReadBuf *b, int size )
{
    int size_ok;
    size_ok = b->count;
    size = size < size_ok ? size : size_ok;
    b->count -= size;
    return size;
}

/*
================
strFileOpen
================
*/
int strFileOpen( StrFile *file, char *filename )
{
    sceCdRMode mode;
    char fn[256];
    char fn2[128];
    int ret = 0;                             // recorded in the debug info; nothing reads it
    file->isOnCD = 1;
    strcpy( fn2, filename );
    strupr( fn2 );
    strcpy( fn, "\\PSS\\" );
    strcat( fn, fn2 );
    strcat( fn, ";1" );
    if ( file->isOnCD )
    {
        if ( !isStrFileInit )
        {
            while ( sceCdDiskReady( 0 ) != SCECdComplete )
            {
            }
            isStrFileInit = 1;
        }
        file->iopBuf = (unsigned char *)sceSifAllocIopHeap( 0x28010 );
        sceCdStInit( 80, 5, ( (unsigned int)file->iopBuf + 15 ) & ~15 );
        while ( !sceCdSearchFile( &file->fp, fn ) )
        {
        }
        file->size = file->fp.size;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        while ( !sceCdStStart( file->fp.lsn, &mode ) )
        {
        }
    }
    else
    {
        file->fd = sceOpen( fn, SCE_RDONLY );
        if ( file->fd < 0 )
        {
            return 0;
        }
        file->size = sceLseek( file->fd, 0, SCE_SEEK_END );
        if ( file->size < 0 )
        {
            sceClose( file->fd );
            return 0;
        }
        if ( sceLseek( file->fd, 0, SCE_SEEK_SET ) < 0 )
        {
            sceClose( file->fd );
            return 0;
        }
    }
    return 1;
}

/*
================
strFileClose
================
*/
int strFileClose( StrFile *file )
{
    if ( file->isOnCD )
    {
        sceCdStStop();
        sceSifFreeIopHeap( file->iopBuf );
    }
    else
    {
        sceClose( file->fd );
    }
    return 1;
}

/*
================
strFileRead
================
*/
int strFileRead( StrFile *file, void *buff, int size )
{
    sceCdRMode mode;
    int count;
    if ( file->isOnCD )
    {
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        ccCdStRead( size >> 11, buff, 0, file->fp.lsn, mode );
        count = size & ~2047;
    }
    else
    {
        count = sceRead( file->fd, buff, size );
    }
    return count;
}

/*
================
viBufReset
================
*/
#ifdef NON_MATCHING // 0040b840 viBufReset__FP5ViBuf OPEN: 20 of 106 words, register/schedule: the tag stores compute the address after the value in retail
int viBufReset( ViBuf *f )
{
    int i;                                   // v0

    f->dmaStart = 0;
    f->dmaN = 0;
    f->readBytes = 0;
    f->isActive = 1;
    f->count_ts = 0;
    f->wt_ts = 0;
    for ( i = 0; i < f->n_ts; i++ )
    {
        f->ts[i].pts = -1;
        f->ts[i].dts = -1;
        f->ts[i].pos = 0;
        f->ts[i].len = 0;
    }
    for ( i = 0; i < f->n; i++ )
    {
        ( (QWORD *)f->tag )[i].l[0] = ( (unsigned long)( ( (unsigned int)f->data + i * 2048 ) & 0x0fffffff ) << 32 ) | 0x30000080;
    }
    ( (QWORD *)f->tag )[i].l[0] = ( (unsigned long)( (unsigned int)f->tag & 0x0fffffff ) << 32 ) | 0x20000000;
    *D4_QWC = 0;
    *D4_MADR = (unsigned int)f->data & 0x0fffffff;
    *D4_TADR = (unsigned int)f->tag & 0x0fffffff;
    DIntr();
    DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
    *D4_CHCR = 5;
    DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
    EIntr();
    return 1;
}
#endif

/*
================
viBufBeginPut
================
*/
#ifdef NON_MATCHING // 0040b9f0 viBufBeginPut__FP5ViBufPPUcPiPPUcPi OPEN: 21 of 67 words, register/schedule: retail computes (dmaStart + dmaN) << 11 first, before the free-block count
void viBufBeginPut( ViBuf *f, unsigned char * *ptr0, int *len0, unsigned char * *ptr1, int *len1 )
{
    int fn;                                  // v0
    int fs;                                  // v0
    int en;                                  // a0
    int es;                                  // v1

    WaitSema( f->sema );
    fn = f->dmaStart + f->dmaN;
    fs = ( f->n - 2 - f->dmaN ) << 11;
    en = fs - f->readBytes;
    es = ( ( fn << 11 ) + f->readBytes ) % f->buffSize;
    if ( f->buffSize - es >= en )
    {
        *ptr0 = (unsigned char *)f->data + es;
        *len0 = en;
        *ptr1 = 0;
        *len1 = 0;
    }
    else
    {
        *ptr0 = (unsigned char *)f->data + es;
        *len0 = f->buffSize - es;
        *ptr1 = (unsigned char *)f->data;
        *len1 = en - ( f->buffSize - es );
    }
    SignalSema( f->sema );
}
#endif

/*
================
viBufAddDMA
================
*/
#ifdef NON_MATCHING // 0040bb00 viBufAddDMA__FP5ViBuf OPEN: 35 of 200 words, register/schedule: the tag stores compute the address after the value in retail; i and the loop temporaries land in a3/a2 instead of a2/a3
int viBufAddDMA( ViBuf *f )
{
    int read_n;                              // v0
    int read_start;                          // v0
    int consume;                             // v1
    unsigned int d4chcr;                     // s0
    int isNewData;                           // s1
    int last;                                // a2
    int id;                                  // v0
    int index;                               // v0
    int i;                                   // a2
    isNewData = 0;
    WaitSema( f->sema );
    if ( f->isActive == 0 )
    {
        return 0;
    }
    DIntr();
    DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
    *D4_CHCR = 5;
    DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
    EIntr();
    d4chcr = *D4_CHCR;
    read_start = *D4_MADR;
    if ( read_start == (int)( (unsigned int)f->tag + ( f->n + 1 ) * 16 & 0x0fffffff ) )
    {
        read_start = 0;
    }
    else
    {
        read_start = ( (unsigned int)read_start - (unsigned int)f->data ) >> 11;
    }
    consume = ( read_start + f->n - f->dmaStart ) % f->n;
    f->dmaStart = ( f->dmaStart + consume ) % f->n;
    f->dmaN -= consume;
    index = ( f->dmaStart + f->dmaN ) % f->n;
    read_n = f->readBytes / 2048;
    f->readBytes %= 2048;
    if ( read_n > 0 )
    {
        last = ( f->n + ( f->dmaStart + f->dmaN - 1 ) ) % f->n;
        ( (QWORD *)f->tag )[last].l[0] = (unsigned long)( (unsigned int)f->data + last * 2048 ) << 32 | 0x30000080;
        isNewData = 1;
    }
    for ( i = 0; i < read_n; i++ )
    {
        id = i == read_n - 1 ? 0 : 3;
        ( (QWORD *)f->tag )[index].l[0] = (unsigned long)( (unsigned int)f->data + index * 2048 ) << 32 | (unsigned long)id << 28 | 0x80;
        index = ( index + 1 ) % f->n;
    }
    f->dmaN += read_n;
    if ( f->dmaN != 0 )
    {
        if ( isNewData )
        {
            d4chcr = d4chcr & 0x0fffffff | 0x30000000;
        }
        DIntr();
        DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
        *D4_CHCR = d4chcr | 0x100;
        DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
        EIntr();
    }
    SignalSema( f->sema );
    return 1;
}
#endif

/*
================
viBufStopDMA
================
*/
int viBufStopDMA( ViBuf *f )
{
    WaitSema( f->sema );
    f->isActive = 0;
    DIntr();
    DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
    *D4_CHCR = 5;
    DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
    EIntr();
    f->env.d4madr = *D4_MADR;
    f->env.d4tadr = *D4_TADR;
    f->env.d4qwc = *D4_QWC;
    f->env.d4chcr = *D4_CHCR;
    while ( *IPU_CTRL & 0xf0 )
    {
    }
    DIntr();
    DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
    *D3_CHCR = 0;
    DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
    EIntr();
    f->env.d3madr = *D3_MADR;
    f->env.d3qwc = *D3_QWC;
    f->env.d3chcr = *D3_CHCR;
    f->env.ipubp = *IPU_BP;
    f->env.ipuctrl = *IPU_CTRL;
    SignalSema( f->sema );
    return 1;
}

/*
================
viBufRestartDMA
================
*/
#ifdef NON_MATCHING // 0040bfa0 viBufRestartDMA__FP5ViBuf OPEN: 243 of 259 words, register/schedule, size or frame: retail keeps f in s1 and d3chcr | 0x100 in s6 across DIntr (frame 128 against 112); the locals take other registers
int viBufRestartDMA( ViBuf *f )
{
    int bp;
    int fp;
    int ifc;
    unsigned int d4madr_next;
    unsigned int d4qwc_next;
    unsigned int d4tadr_next;
    unsigned int d4chcr_next;
    int index;
    int index_next;
    int id;

    bp = f->env.ipubp & 0x7f;
    fp = ( f->env.ipubp >> 16 ) & 3;
    ifc = ( f->env.ipubp >> 8 ) & 0xf;
    d4madr_next = f->env.d4madr - ( fp + ifc ) * 16;
    d4qwc_next = f->env.d4qwc + fp + ifc;
    d4tadr_next = f->env.d4tadr;
    d4chcr_next = f->env.d4chcr | 0x100;
    WaitSema( f->sema );
    if ( d4madr_next < (unsigned int)f->data )
    {
        d4qwc_next = ( (unsigned int)f->data - d4madr_next ) >> 4;
        d4madr_next += f->n * 2048;
        d4tadr_next = (unsigned int)f->tag & 0x0fffffff;
        if ( f->env.d4madr == (unsigned int)f->data || f->env.d4madr == (unsigned int)f->data + f->n * 2048 )
        {
            id = 0;
        }
        else
        {
            id = 3;
        }
        d4chcr_next = ( f->env.d4chcr & 0x0fffffff | (unsigned int)id << 28 ) | 0x100;
        index = ( f->n - f->dmaStart ) % f->n;
        if ( index < 0 || index >= f->dmaN )
        {
            f->dmaStart = f->n - 1;
            f->dmaN++;
        }
    }
    else
    {
        if ( f->env.d4madr == ( (unsigned int)f->tag + ( f->n + 1 ) * 16 & 0x0fffffff ) )
        {
            index = 0;
        }
        else
        {
            index = ( f->env.d4madr - (unsigned int)f->data ) >> 11;
        }
        if ( d4madr_next == ( (unsigned int)f->tag + ( f->n + 1 ) * 16 & 0x0fffffff ) )
        {
            index_next = 0;
        }
        else
        {
            index_next = ( d4madr_next - (unsigned int)f->data ) >> 11;
        }
        if ( index != index_next )
        {
            d4tadr_next = ( (unsigned int)f->tag + index * 16 ) & 0x0fffffff;
            d4qwc_next = ( (unsigned int)f->data + index * 2048 - d4madr_next ) >> 4;
            if ( (unsigned int)f->data + ( f->env.d4madr - (unsigned int)f->data ) % ( f->n * 2048 ) ==
                 (unsigned int)f->data + ( ( f->dmaStart + f->dmaN ) % f->n ) * 2048 )
            {
                id = 0;
            }
            else
            {
                id = 3;
            }
            d4chcr_next = ( f->env.d4chcr & 0x0fffffff | (unsigned int)id << 28 ) | 0x100;
            index = ( index_next + f->n - f->dmaStart ) % f->n;
            if ( index < 0 || index >= f->dmaN )
            {
                f->dmaStart = index_next;
                f->dmaN++;
            }
        }
    }
    if ( f->env.d3madr && f->env.d3qwc )
    {
        *D3_MADR = f->env.d3madr;
        *D3_QWC = f->env.d3qwc;
        DIntr();
        DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
        *D3_CHCR = f->env.d3chcr | 0x100;
        DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
        EIntr();
    }
    if ( f->dmaN )
    {
        while ( *IPU_CTRL & 0x80000000 )
        {
        }
        do
        {
            *IPU_CMD = bp;
        } while ( *IPU_CTRL & 0x80000000 );
    }
    *D4_MADR = d4madr_next;
    *D4_TADR = d4tadr_next;
    *D4_QWC = d4qwc_next;
    if ( f->dmaN )
    {
        DIntr();
        DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
        *D4_CHCR = d4chcr_next;
        DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
        EIntr();
    }
    *IPU_CTRL = f->env.ipuctrl;
    f->isActive = 1;
    SignalSema( f->sema );
    return 1;
}
#endif

/*
================
viBufModifyPts
================
*/
#ifdef NON_MATCHING // 0040c3b0 viBufModifyPts__FP5ViBufP9TimeStamp OPEN: 12 of 89 words, register/schedule: ts->len, ts->pos and new_ts->pos load into different temporaries
int viBufModifyPts( ViBuf *f, TimeStamp *new_ts )
{
    TimeStamp *ts;                           // v1
    int rd;                                  // a2
    int datasize;                            // a3
    int loop;                                // t0
    int len;                                 // v0

    rd = ( f->n_ts + ( f->wt_ts - f->count_ts ) ) % f->n_ts;
    datasize = f->n << 11;
    loop = 1;
    if ( f->count_ts > 0 )
    {
        while ( loop )
        {
            ts = &f->ts[rd];
            if ( ts->len == 0 || new_ts->len == 0 )
            {
                break;
            }
            if ( ( ts->pos + datasize - new_ts->pos ) % datasize < new_ts->len )
            {
                len = ts->len;
                len = len < new_ts->pos + new_ts->len - ts->pos ? len : new_ts->pos + new_ts->len - ts->pos;
                ts->pos = ( ts->pos + len ) % datasize;
                ts->len -= len;
                if ( ts->len == 0 )
                {
                    if ( ts->pts >= 0 )
                    {
                        ts->pts = -1;
                        ts->dts = -1;
                        ts->pos = 0;
                        ts->len = 0;
                    }
                    f->count_ts = f->count_ts - 1 < 0 ? 0 : f->count_ts - 1;
                }
            }
            else
            {
                loop = 0;
            }
            rd = ( rd + 1 ) % f->n_ts;
        }
    }
    return 0;
}
#endif

/*
================
viBufGetTs
================
*/
#ifdef NON_MATCHING // 0040c520 viBufGetTs__FP5ViBufP9TimeStamp OPEN: 53 of 118 words, register/schedule: d4madr/ipubp/bp and isEnd land in other registers than retail, and the second modulo is signed in retail
int viBufGetTs( ViBuf *f, TimeStamp *ts )
{
    unsigned int d4madr;                     // v1
    unsigned int ipubp;                      // a1
    int bp;                                  // s3
    int fp;                                  // v0
    int ifc;                                 // v0
    unsigned int d4madr_next;                // v0
    unsigned int stop;                       // v0
    int datasize;                            // v0
    int isEnd;                               // s4
    int tscount;                             // v1
    int wt;                                  // a0
    int i;                                   // a1
    int rd;                                  // a3

    d4madr = *D4_MADR;
    ipubp = *IPU_BP;
    stop = f->env.ipubp;
    bp = stop & 0x7f;
    fp = ( ipubp >> 16 ) & 3;
    ifc = ( ipubp >> 8 ) & 0xf;
    d4madr_next = d4madr - ( fp + ifc ) * 16;
    datasize = f->n << 11;
    isEnd = 0;
    WaitSema( f->sema );
    ts->pts = -1;
    ts->dts = -1;
    stop = ( datasize + ( d4madr_next + ( bp >> 3 ) ) - (unsigned int)f->data ) % datasize;
    tscount = f->count_ts;
    wt = f->wt_ts;
    for ( i = 0; i < tscount && !isEnd; i++ )
    {
        rd = ( i + ( f->n_ts + ( wt - tscount ) ) ) % f->n_ts;
        if ( ( (int)stop + datasize - f->ts[rd].pos ) % datasize < f->ts[rd].len )
        {
            ts->pts = f->ts[rd].pts;
            ts->dts = f->ts[rd].dts;
            f->ts[rd].pts = -1;
            f->ts[rd].dts = -1;
            isEnd = 1;
            f->count_ts -= f->count_ts > 0 ? isEnd : f->count_ts;
        }
    }
    SignalSema( f->sema );
    return 1;
}
#endif

/*
================
videoDecCreate
================
*/
int videoDecCreate( VideoDec *vd, unsigned char *mpegWork, int mpegWorkSize, u_long128 *data, u_long128 *tag, int tagSize, TimeStamp *pts, int n_pts )
{
    sceMpegCreate( &vd->mpeg, mpegWork, mpegWorkSize );
    sceMpegAddCallback( &vd->mpeg, sceMpegCbError, (sceMpegCallback)mpegError, 0 );
    sceMpegAddCallback( &vd->mpeg, sceMpegCbNodata, mpegNodata, 0 );
    sceMpegAddCallback( &vd->mpeg, sceMpegCbStopDMA, mpegStopDMA, 0 );
    sceMpegAddCallback( &vd->mpeg, sceMpegCbRestartDMA, mpegRestartDMA, 0 );
    sceMpegAddCallback( &vd->mpeg, sceMpegCbTimeStamp, (sceMpegCallback)mpegTS, 0 );
    videoDecReset( vd );
    vd->vibuf.data = data;
    vd->vibuf.tag = (u_long128 *)( (unsigned int)tag & 0x0fffffff | 0x20000000 );
    vd->vibuf.n = tagSize;
    vd->vibuf.buffSize = tagSize << 11;
    vd->vibuf.ts = pts;
    vd->vibuf.n_ts = n_pts;
    vd->vibuf.sema = createBinarySema();
    viBufReset( &vd->vibuf );
    vd->vibuf.totalBytes = 0;
    return 1;
}

/*
================
videoDecSetStream
================
*/
int videoDecSetStream( VideoDec *vd, int strType, int ch, int (*cb)(sceMpeg *, sceMpegCbData *, void *), void *data )
{
    sceMpegAddStrCallback( &vd->mpeg, strType, ch, cb, data );
    return 1;
}

/*
================
videoDecBeginPut
================
*/
void videoDecBeginPut( VideoDec *vd, unsigned char * *ptr0, int *len0, unsigned char * *ptr1, int *len1 )
{
    viBufBeginPut( &vd->vibuf, ptr0, len0, ptr1, len1 );
}

/*
================
videoDecEndPut
================
*/
void videoDecEndPut( VideoDec *vd, int size )
{
    WaitSema( vd->vibuf.sema );
    vd->vibuf.readBytes += size;
    vd->vibuf.totalBytes += size;
    SignalSema( vd->vibuf.sema );
}

/*
================
videoDecReset
================
*/
void videoDecReset( VideoDec *vd )
{
    vd->state = 0;
}

/*
================
videoDecDelete
================
*/
int videoDecDelete( VideoDec *vd )
{
    DIntr();
    DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
    *D4_CHCR = 5;
    DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
    EIntr();
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema( vd->vibuf.sema );
    sceMpegDelete( &vd->mpeg );
    return 1;
}

/*
================
videoDecAbort
================
*/
void videoDecAbort( VideoDec *vd )
{
    vd->state = 1;
}

/*
================
videoDecGetState
================
*/
unsigned int videoDecGetState( VideoDec *vd )
{
    return vd->state;
}

/*
================
videoDecPutTs
================
*/
#ifdef NON_MATCHING // 0040ca10 videoDecPutTs__FP8VideoDecllPUci OPEN: 86 of 93 words, call set: the parked viBufModifyPts body is inlined here by -n; retail calls it out of line
int videoDecPutTs( VideoDec *vd, long pts_val, long dts_val, unsigned char *start, int len )
{
    TimeStamp ts;                            // sp+96

    ts.pts = pts_val;
    ts.dts = dts_val;
    ts.pos = start - (unsigned char *)vd->vibuf.data;
    ts.len = len;
    return viBufPutTs( &vd->vibuf, &ts );
}
#endif

/*
================
videoDecFlush
================
*/
int videoDecFlush( VideoDec *vd )
{
    unsigned char *pd0;
    unsigned char *pd1;
    unsigned char seq_end_code[4] = { 0x00, 0x00, 0x01, 0xb7 };
    int d0;
    int d1;
    unsigned char *pd0Unc;
    unsigned char *pd1Unc;
    int len;
    viBufBeginPut( &vd->vibuf, &pd0, &d0, &pd1, &d1 );
    if ( d0 + d1 < 4 )
    {
        return 0;
    }
    pd0Unc = (unsigned char *)( (unsigned int)pd0 & 0x0fffffff | 0x20000000 );
    pd1Unc = (unsigned char *)( (unsigned int)pd1 & 0x0fffffff | 0x20000000 );
    len = cpy2area( pd0Unc, d0, pd1Unc, d1, seq_end_code, 4, 0, 0 );
    videoDecEndPut( videoDec, len );
    WaitSema( vd->vibuf.sema );
    vd->vibuf.readBytes = ( vd->vibuf.readBytes + 2047 ) / 2048 * 2048;
    SignalSema( vd->vibuf.sema );
    if ( vd->state == 0 )
    {
        vd->state = 2;
    }
    return 1;
}

/*
================
videoDecIsFlushed
================
*/
int videoDecIsFlushed( VideoDec *vd )
{
    return viBufPending( &vd->vibuf ) == 0 && sceMpegIsRefBuffEmpty( &vd->mpeg );
}

/*
================
videoDecMain
================
*/
void videoDecMain( VideoDec *vd )
{
    viBufReset( &vd->vibuf );
    voBufClear( voBuf );
    decBs0( vd );
    while ( voBuf->count )
    {
    }
    vd->state = 3;
}

/*
================
decBs0
================
*/
int decBs0( VideoDec *vd )
{
    int i;
    int image_w;
    int image_h;
    sceMpeg *mp;
    int status;
    int ret;
    sceIpuRGB32 *rgb32;
    VoData *voData;
    mp = &vd->mpeg;
    status = 1;
    while ( !sceMpegIsEnd( mp ) )
    {
        if ( vd->state == 1 )
        {
            status = -1;
            break;
        }
        while ( ( voData = voBufBeginPut( voBuf ) ) == 0 )
        {
            RotateThreadReadyQueue( 20 );
        }
        rgb32 = (sceIpuRGB32 *)voData->v;
        ret = sceMpegGetPicture( mp, rgb32, 1350 );
        if ( mp->frameCount == 0 )
        {
            image_w = mp->width;
            image_h = mp->height;
            for ( i = 0; i < voBuf->size; i++ )
            {
                setImageTag( voBuf->tag[i].v[0], voBuf->data[i].v, 0, image_w, image_h );
                setImageTag( voBuf->tag[i].v[1], voBuf->data[i].v, 1, image_w, image_h );
            }
        }
        voBufEndPut( voBuf );
        RotateThreadReadyQueue( 20 );
    }
    sceMpegReset( mp );
    return status;
}

/*
================
mpegError
================
*/
int mpegError( sceMpeg *, sceMpegCbDataError *, void * )
{
    return 1;
}

/*
================
mpegNodata
================
*/
int mpegNodata( sceMpeg *, sceMpegCbData *, void * )
{
    RotateThreadReadyQueue( 20 );
    viBufAddDMA( &videoDec->vibuf );
    return 1;
}

/*
================
mpegStopDMA
================
*/
int mpegStopDMA( sceMpeg *, sceMpegCbData *, void * )
{
    viBufStopDMA( &videoDec->vibuf );
    return 1;
}

/*
================
mpegRestartDMA
================
*/
int mpegRestartDMA( sceMpeg *, sceMpegCbData *, void * )
{
    viBufRestartDMA( &videoDec->vibuf );
    return 1;
}

/*
================
mpegTS
================
*/
int mpegTS( sceMpeg *, sceMpegCbDataTimeStamp *cbts, void * )
{
    TimeStamp ts;
    viBufGetTs( &videoDec->vibuf, &ts );
    cbts->pts = ts.pts;
    cbts->dts = ts.dts;
    return 1;
}

/*
================
cpy2area
================
*/
static int cpy2area( unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1 )
{
    if ( d0 + d1 < s0 + s1 )
    {
        return 0;
    }
    if ( s0 >= d0 )
    {
        memcpy( pd0, ps0, d0 );
        memcpy( pd1, ps0 + d0, s0 - d0 );
        memcpy( pd1 + s0 - d0, ps1, s1 );
    }
    else if ( s1 >= d0 - s0 )
    {
        memcpy( pd0, ps0, s0 );
        memcpy( pd0 + s0, ps1, d0 - s0 );
        memcpy( pd1, ps1 + d0 - s0, s1 - ( d0 - s0 ) );
    }
    else
    {
        memcpy( pd0, ps0, s0 );
        memcpy( pd0 + s0, ps1, s1 );
    }
    return s0 + s1;
}

/*
================
audioDecCreate
================
*/
int audioDecCreate( AudioDec *ad, unsigned char *buff, int buffSize, int iopBuffSize )
{
    ad->state = 0;
    ad->hdrCount = 0;
    ad->data = buff;
    ad->put = 0;
    ad->count = 0;
    ad->size = buffSize;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopBuffSize = iopBuffSize;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
    ad->iopBuff = (int)sceSifAllocIopHeap( iopBuffSize );
    if ( ad->iopBuff < 0 )
    {
        return 0;
    }
    ad->iopZero = (int)sceSifAllocIopHeap( 2048 );
    if ( ad->iopZero < 0 )
    {
        return 0;
    }
    memset( _0_buf, 0, 2048 );
    sendToIOP( ad->iopZero, (unsigned char *)_0_buf, 2048 );
    return 1;
}

/*
================
audioDecDelete
================
*/
int audioDecDelete( AudioDec *ad )
{
    sceSifFreeIopHeap( (void *)ad->iopBuff );
    sceSifFreeIopHeap( (void *)ad->iopZero );
    return 1;
}

/*
================
audioDecStart
================
*/
void audioDecStart( AudioDec *ad )
{
    changeInputVolume( 32767 );
    sceSdRemote( 1, 0x80e0, 0, 19, ad->iopBuff, ad->iopBuffSize / 1024 * 1024, ad->iopBuff + ad->iopPausePos );
    ad->state = 2;
}

/*
================
audioDecReset
================
*/
void audioDecReset( AudioDec *ad )
{
    ad->state = 3;
    changeInputVolume( 0 );
    ad->iopPausePos = ( sceSdRemote( 1, 0x80e0, 0, 2, 0, 0 ) & 0x00ffffff ) - ad->iopBuff;
    sceSdRemote( 1, 0x80d0, 0, 0, ad->iopZero, 16384, 2048 );
    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
}

/*
================
audioDecBeginPut
================
*/
void audioDecBeginPut( AudioDec *ad, unsigned char * *ptr0, int *len0, unsigned char * *ptr1, int *len1 )
{
    int len;
    if ( ad->state == 0 )
    {
        *ptr0 = (unsigned char *)&ad->sshd + ad->hdrCount;
        *len0 = AUDIO_HDR_SIZE - ad->hdrCount;
        *ptr1 = ad->data;
        *len1 = ad->size;
    }
    else
    {
        len = ad->size - ad->count;
        if ( ad->size - ad->put >= len )
        {
            *ptr0 = ad->data + ad->put;
            *len0 = len;
            *ptr1 = 0;
            *len1 = 0;
        }
        else
        {
            *ptr0 = ad->data + ad->put;
            *len0 = ad->size - ad->put;
            *ptr1 = ad->data;
            *len1 = len - ( ad->size - ad->put );
        }
    }
}

/*
================
audioDecEndPut
================
*/
void audioDecEndPut( AudioDec *ad, int size )
{
    int hdr_add;
    if ( ad->state == 0 )
    {
        hdr_add = AUDIO_HDR_SIZE - ad->hdrCount < size ? AUDIO_HDR_SIZE - ad->hdrCount : size;
        ad->hdrCount += hdr_add;
        if ( ad->hdrCount >= AUDIO_HDR_SIZE )
        {
            ad->state = 1;
        }
        size -= hdr_add;
    }
    ad->put = ( ad->put + size ) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}

/*
================
audioDecIsPreset
================
*/
int audioDecIsPreset( AudioDec *ad )
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}

/*
================
audioDecSendToIOP
================
*/
int audioDecSendToIOP( AudioDec *ad )
{
    int pos;
    int countAdj;
    int count_sent;
    int s1;
    int s0;
    unsigned char *ps1;
    unsigned char *ps0;
    int pd0;
    int pd1;
    int d0;
    int d1;
    count_sent = 0;
    switch ( ad->state )
    {
    case 0:
        return 0;
    case 1:
        pd0 = ad->iopBuff + ad->totalBytesSent % ad->iopBuffSize;
        d0 = ad->iopBuffSize - ad->totalBytesSent;
        pd1 = 0;
        d1 = 0;
        break;
    case 2:
        pos = ( sceSdRemote( 1, 0x8100, 0 ) & 0x00ffffff ) - ad->iopBuff;
        iopGetArea( &pd0, &d0, &pd1, &d1, ad, pos );
        break;
    case 3:
        return 0;
    }
    ps0 = ad->data + ( ad->put - ad->count + ad->size ) % ad->size;
    countAdj = ad->count / 1024 * 1024;
    s0 = ad->data + ad->size - ps0;
    if ( countAdj < s0 )
    {
        s0 = countAdj;
    }
    s1 = countAdj - s0;
    ps1 = ad->data;
    if ( d0 + d1 >= 1024 && s0 + s1 >= 1024 )
    {
        count_sent = sendToIOP2area( pd0, d0, pd1, d1, ps0, s0, ps1, s1 );
    }
    ad->count -= count_sent;
    ad->totalBytesSent += count_sent;
    ad->iopLastPos = ( ad->iopLastPos + count_sent ) % ad->iopBuffSize;
    return count_sent;
}

/*
================
iopGetArea
================
*/
static void iopGetArea( int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos )
{
    int len;
    len = ( pos + ad->iopBuffSize - ad->iopLastPos - 1024 ) % ad->iopBuffSize / 1024 * 1024;
    if ( ad->iopBuffSize - ad->iopLastPos >= len )
    {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = len;
        *pd1 = 0;
        *d1 = 0;
    }
    else
    {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = ad->iopBuffSize - ad->iopLastPos;
        *pd1 = ad->iopBuff;
        *d1 = len - ( ad->iopBuffSize - ad->iopLastPos );
    }
}

/*
================
sendToIOP2area
================
*/
static int sendToIOP2area( int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1 )
{
    int diff;
    if ( d0 + d1 < s0 + s1 )
    {
        diff = s0 + s1 - ( d0 + d1 );
        if ( diff >= s1 )
        {
            s0 -= diff - s1;
            s1 = 0;
        }
        else
        {
            s1 -= diff;
        }
    }
    if ( s0 >= d0 )
    {
        sendToIOP( pd0, ps0, d0 );
        sendToIOP( pd1, ps0 + d0, s0 - d0 );
        sendToIOP( pd1 + s0 - d0, ps1, s1 );
    }
    else if ( s1 >= d0 - s0 )
    {
        sendToIOP( pd0, ps0, s0 );
        sendToIOP( pd0 + s0, ps1, d0 - s0 );
        sendToIOP( pd1, ps1 + d0 - s0, s1 - ( d0 - s0 ) );
    }
    else
    {
        sendToIOP( pd0, ps0, s0 );
        sendToIOP( pd0 + s0, ps1, s1 );
    }
    return s0 + s1;
}

/*
================
sendToIOP
================
*/
static int sendToIOP( int dst, unsigned char *src, int size )
{
    int did;
    sceSifDmaData transData;
    if ( size <= 0 )
    {
        return 0;
    }
    transData.data = (unsigned int)src;
    transData.addr = dst;
    transData.size = size;
    transData.mode = 0;
    FlushCache( 0 );
    did = sceSifSetDma( &transData, 1 );
    while ( sceSifDmaStat( did ) >= 0 )
    {
    }
    return size;
}

/*
================
changeInputVolume
================
*/
static void changeInputVolume( unsigned int val )
{
    ccSetInputVol( val );
}


// ungzip.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef UNGZIP_H
#define UNGZIP_H

#include "system/ringbuff.h"

class ccUngzip;

class ccUngzip
{   // size 0x44
public:

    struct huft
    {   // size 0x8
        unsigned char e;                             // 0x00
        unsigned char b;                             // 0x01
        union
        {
            unsigned short n;                            // 0x00
            huft *t;                                     // 0x00
        } v;
    };
    ~ccUngzip();
    unsigned int Decode( unsigned int  );
    ccUngzip();
    int inflate();
    void SetBuffer( ccRingBufferTh *_rb, ccRingBufferTh *_wb );
    unsigned int updcrc( unsigned char *s, unsigned int n );
    int inflate_codes( ccUngzip::huft *, ccUngzip::huft *, int , int  );
    void flush_window();
    int inflate_fixed();
    int GetMethod( int  );
    int huft_build( unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, ccUngzip::huft * *, int * );
    int inflate_block( int *e );
    int inflate_stored();
    int huft_free( ccUngzip::huft * );
    int inflate_dynamic();
    // next byte of the input, reading the next block when the current one is used up (invented name)
    unsigned char GetByte();

    ccRingBufferTh *rb;                          // 0x00
    ccRingBufferTh *wb;                          // 0x04
    int method;                                  // 0x08
    unsigned int flags;                          // 0x0c
    unsigned int time_stamp;                     // 0x10
    char *ifname;                                // 0x14
    int exit_code;                               // 0x18
    unsigned int WSIZE;                          // 0x1c
    unsigned char *window;                       // 0x20
    unsigned char *window2;                      // 0x24
    unsigned int outcnt;                         // 0x28
    unsigned int bytes_out;                      // 0x2c
    char *progname;                              // 0x30
    unsigned int inptr;                          // 0x34
    unsigned char *inbuf;                        // 0x38
    unsigned int insize;                         // 0x3c
    unsigned int crc;                            // 0x40
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern unsigned short mask_bits[17];
extern int lbits;
extern int dbits;
extern unsigned int bb;
extern unsigned int bk;
extern unsigned int hufts;

// newlib's stderr, as <stdio.h> reaches it: no SDK headers survive
struct _reent
{
    int _errno;
    void *_stdin;
    void *_stdout;
    void *_stderr;
};
extern struct _reent *_impure_ptr __attribute__( ( section( ".data" ) ) );
extern "C" int fprintf( void *stream, const char *format, ... );

#endif // UNGZIP_H

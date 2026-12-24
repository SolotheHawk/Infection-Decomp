// ungzip.cpp -- the gzip decompressor over two ring buffers, after gzip's inflate

#include "system/ungzip.h"
#include "system/sysmem.h"
#include "system/system.h"
#include <string.h>

// gzip's type names
typedef unsigned int ulg;

#define NEEDBITS( n ) { while ( k < ( n ) ) { b |= (ulg)GetByte() << k; k += 8; } }
#define DUMPBITS( n ) { b >>= ( n ); k -= ( n ); }
// four little-endian bytes as a number
#define SH( p ) ( (unsigned short)(unsigned char)( ( p )[0] ) | ( (unsigned short)(unsigned char)( ( p )[1] ) << 8 ) )
#define LG( p ) ( (unsigned int)( SH( p ) ) | ( (unsigned int)( SH( ( p ) + 2 ) ) << 16 ) )

#define GZIP_MAGIC ( (char const *)"\037\213" )
#define OLD_GZIP_MAGIC ( (char const *)"\037\236" )
#define DEFLATED 8
#define BMAX 16
#define N_MAX 288

unsigned short mask_bits[17] =
{
    0x0000,
    0x0001, 0x0003, 0x0007, 0x000f, 0x001f, 0x003f, 0x007f, 0x00ff,
    0x01ff, 0x03ff, 0x07ff, 0x0fff, 0x1fff, 0x3fff, 0x7fff, 0xffff
};
int lbits = 9;
int dbits = 6;
unsigned int bb;
unsigned int bk;
unsigned int hufts;

static unsigned int border[19] =
{
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15
};
static unsigned short cplens[31] =
{
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258, 0, 0
};
static unsigned short cplext[31] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 99, 99
};
static unsigned short cpdist[30] =
{
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
    257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145,
    8193, 12289, 16385, 24577
};
static unsigned short cpdext[30] =
{
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
    7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13
};

static const unsigned int crc_32_tab[256] =
{
    0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
    0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
    0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
    0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
    0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
    0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
    0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
    0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
    0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
    0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
    0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
    0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
    0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
    0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
    0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
    0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
    0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
    0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
    0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
    0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
    0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
    0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
    0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
    0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
    0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
    0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
    0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
    0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
    0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d,
};

/*
================
ccBzero
================
*/
// invented name: clears n bytes
static inline void ccBzero( void *adrs, int n )
{
    char *s = (char *)adrs;

    while ( n )
    {
        *s++ = 0;
        n--;
    }
}

/*
================
ccUngzip::GetByte
================
*/
// invented name: the next byte of the input, reading the ring buffer's next block when this one is used up
inline unsigned char ccUngzip::GetByte()
{
    if ( inptr >= insize )
    {
        rb->SetReadBlock( inptr );
        insize = rb->CheckReadBlock( (char **)&inbuf );
        ccASSERT( insize != 0 );
        inptr = 0;
    }
    return inbuf[inptr++];
}

/*
================
ccUngzip::ccUngzip
================
*/
ccUngzip::ccUngzip()
{
    ifname = "";
    progname = "ccUngzip";
    bytes_out = 0;
    exit_code = 0;
    time_stamp = 0;
    crc = 0xffffffff;
    window2 = 0;
    window = 0;
    WSIZE = 0;
    insize = 0;
    inptr = 0;
    outcnt = 0;
}

/*
================
ccUngzip::~ccUngzip
================
*/
ccUngzip::~ccUngzip()
{
    ccFree( window );
}

/*
================
ccUngzip::SetBuffer
================
*/
void ccUngzip::SetBuffer( ccRingBufferTh *_rb, ccRingBufferTh *_wb )
{
    rb = _rb;
    wb = _wb;
}

/*
================
ccUngzip::Decode
================
*/
unsigned int ccUngzip::Decode( unsigned int )
{
    int res;
    unsigned char buf[16];
    int n;
    unsigned int orig_len;
    unsigned int orig_crc;

    bytes_out = 0;
    exit_code = 0;
    time_stamp = 0;
    crc = 0xffffffff;
    insize = rb->CheckReadBlock( (char **)&inbuf );
    inptr = 0;
    if ( wb->buffType != 2 )
    {
        WSIZE = wb->blockSize;
        window = (unsigned char *)ccMalloc( WSIZE );
        wb->CheckWriteBlock( (char **)&window2 );
        outcnt = 0;
    }
    else
    {
        WSIZE = wb->blockSize;
        wb->CheckWriteBlock( (char **)&window );
        window2 = 0;
        outcnt = 0;
    }
    GetMethod( 0 );
    ccASSERT( method >= 0 );
    updcrc( 0, 0 );
    if ( method == DEFLATED )
    {
        res = inflate();
        if ( res == -1 )
        {
            wb->EndWriteBlock();
            rb->CancelReadBlock();
            rb->EndReadBlock();
            ccFree( window );
            window = 0;
            return bytes_out;
        }
    }
    for ( n = 0; n < 8; n++ )
    {
        buf[n] = GetByte();
    }
    orig_crc = LG( buf );
    orig_len = LG( buf + 4 );
    updcrc( (unsigned char *)-1, 0 );
    rb->EndReadBlock();
    wb->EndWriteBlock();
    ccFree( window );
    window = 0;
    return bytes_out;
}

/*
================
ccUngzip::updcrc
================
*/
unsigned int ccUngzip::updcrc( unsigned char *s, unsigned int n )
{
    unsigned int c;

    if ( s == 0 )
    {
        c = 0xffffffff;
    }
    else
    {
        c = crc;
        if ( n )
        {
            do
            {
                c = crc_32_tab[( (int)c ^ ( *s++ ) ) & 0xff] ^ ( c >> 8 );
            } while ( --n );
        }
    }
    crc = c;
    return c ^ 0xffffffff;
}

/*
================
ccUngzip::GetMethod
================
*/
int ccUngzip::GetMethod( int )
{
    char magic[2];
    char c;
    unsigned int len;
    unsigned int stamp;

    method = -1;
    magic[0] = (char)GetByte();
    magic[1] = (char)GetByte();
    // the shipped test of the old magic compares both bytes with its first one
    if ( magic[0] == GZIP_MAGIC[0] && magic[1] == GZIP_MAGIC[1]
        || magic[0] == OLD_GZIP_MAGIC[0] && magic[1] == OLD_GZIP_MAGIC[0] )
    {
        method = GetByte();
        if ( method != DEFLATED )
        {
            exit_code = 1;
            return -1;
        }
        flags = GetByte();
        stamp = GetByte();
        stamp |= (unsigned int)GetByte() << 8;
        stamp |= (unsigned int)GetByte() << 16;
        stamp |= (unsigned int)GetByte() << 24;
        if ( stamp != 0 )
        {
            time_stamp = stamp;
        }
        GetByte();
        GetByte();
        if ( flags & 4 )
        {
            len = GetByte();
            len |= (unsigned int)GetByte() << 8;
            while ( len-- )
            {
                GetByte();
            }
        }
        if ( flags & 8 )
        {
            do
            {
                c = (char)GetByte();
            } while ( c != 0 );
        }
        if ( flags & 0x10 )
        {
            while ( GetByte() != 0 )
            {
            }
        }
    }
    return method;
}

/*
================
ccUngzip::flush_window
================
*/
void ccUngzip::flush_window()
{
    unsigned int i;

    if ( outcnt == 0 )
    {
        return;
    }
    updcrc( window, outcnt );
    if ( window2 != 0 )
    {
        for ( i = 0; i < outcnt; i++ )
        {
            window2[i] = window[i];
        }
        wb->SetWriteBlock( outcnt );
        bytes_out += (ulg)outcnt;
        outcnt = 0;
        WSIZE = wb->CheckWriteBlock( (char **)&window2 );
        ccASSERT( WSIZE != 0 );
    }
    else
    {
        window += outcnt;
        bytes_out += (ulg)outcnt;
        outcnt = 0;
    }
}

/*
================
ccUngzip::huft_build
================
*/
int ccUngzip::huft_build( unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, ccUngzip::huft **t, int *m )
{
    unsigned int a;
    unsigned int c[BMAX + 1];
    unsigned int f;
    int g;
    int h;
    unsigned int i;
    unsigned int j;
    int k;
    int l;
    unsigned int *p;
    huft *q;
    huft r;
    huft *u[BMAX];
    unsigned int v[N_MAX];
    int w;
    unsigned int x[BMAX + 1];
    unsigned int *xp;
    int y;
    unsigned int z;

    ccBzero( c, sizeof( c ) );
    p = b;
    i = n;
    do
    {
        c[*p++]++;
    } while ( --i );
    if ( c[0] == n )
    {
        *t = 0;
        *m = 0;
        return 0;
    }

    l = *m;
    for ( j = 1; j <= BMAX; j++ )
    {
        if ( c[j] )
        {
            break;
        }
    }
    k = j;
    if ( (unsigned int)l < j )
    {
        l = j;
    }
    for ( i = BMAX; i; i-- )
    {
        if ( c[i] )
        {
            break;
        }
    }
    g = i;
    if ( (unsigned int)l > i )
    {
        l = i;
    }
    *m = l;

    for ( y = 1 << j; j < i; j++, y <<= 1 )
    {
        if ( ( y -= c[j] ) < 0 )
        {
            return 2;
        }
    }
    if ( ( y -= c[i] ) < 0 )
    {
        return 2;
    }
    c[i] += y;

    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while ( --i )
    {
        *xp++ = ( j += *p++ );
    }

    p = b;
    i = 0;
    do
    {
        if ( ( j = *p++ ) != 0 )
        {
            v[x[j]++] = i;
        }
    } while ( ++i < n );

    x[0] = i = 0;
    p = v;
    h = -1;
    w = -l;
    u[0] = 0;
    q = 0;
    z = 0;

    for ( ; k <= g; k++ )
    {
        a = c[k];
        while ( a-- )
        {
            while ( k > w + l )
            {
                h++;
                w += l;
                z = ( z = g - w ) > (unsigned int)l ? l : z;
                if ( ( f = 1 << ( j = k - w ) ) > a + 1 )
                {
                    f -= a + 1;
                    xp = c + k;
                    while ( ++j < z )
                    {
                        if ( ( f <<= 1 ) <= *++xp )
                        {
                            break;
                        }
                        f -= *xp;
                    }
                }
                z = 1 << j;

                if ( ( q = (huft *)ccMalloc( ( z + 1 ) * sizeof( huft ) ) ) == 0 )
                {
                    if ( h )
                    {
                        huft_free( u[0] );
                    }
                    return 3;
                }
                hufts += z + 1;
                *t = q + 1;
                *( t = &( q->v.t ) ) = 0;
                u[h] = ++q;

                if ( h )
                {
                    x[h] = i;
                    r.b = (unsigned char)l;
                    r.e = (unsigned char)( 16 + j );
                    r.v.t = q;
                    j = i >> ( w - l );
                    u[h - 1][j] = r;
                }
            }

            r.b = (unsigned char)( k - w );
            if ( p >= v + n )
            {
                r.e = 99;
            }
            else if ( *p < s )
            {
                r.e = (unsigned char)( *p < 256 ? 16 : 15 );
                r.v.n = (unsigned short)( *p );
                p++;
            }
            else
            {
                r.e = (unsigned char)e[*p - s];
                r.v.n = d[*p++ - s];
            }

            f = 1 << ( k - w );
            for ( j = i >> w; j < z; j += f )
            {
                q[j] = r;
            }

            for ( j = 1 << ( k - 1 ); i & j; j >>= 1 )
            {
                i ^= j;
            }
            i ^= j;

            while ( ( i & ( ( 1 << w ) - 1 ) ) != x[h] )
            {
                h--;
                w -= l;
            }
        }
    }
    return y != 0 && g != 1;
}

/*
================
ccUngzip::huft_free
================
*/
int ccUngzip::huft_free( ccUngzip::huft *t )
{
    huft *q;
    huft *p;

    p = t;
    while ( p != 0 )
    {
        q = ( --p )->v.t;
        ccFree( p );
        p = q;
    }
    return 0;
}

/*
================
ccUngzip::inflate_codes
================
*/
int ccUngzip::inflate_codes( ccUngzip::huft *tl, ccUngzip::huft *td, int bl, int bd )
{
    unsigned int e;
    unsigned int n;
    unsigned int d;
    unsigned int w;
    huft *t;
    unsigned int ml;
    unsigned int md;
    unsigned int b;
    unsigned int k;

    b = bb;
    k = bk;
    w = outcnt;
    ml = mask_bits[bl];
    md = mask_bits[bd];
    for ( ;; )
    {
        NEEDBITS( (unsigned int)bl )
        if ( ( e = ( t = tl + ( (unsigned int)b & ml ) )->e ) > 16 )
        {
            do
            {
                if ( e == 99 )
                {
                    return 1;
                }
                DUMPBITS( t->b )
                e -= 16;
                NEEDBITS( e )
            } while ( ( e = ( t = t->v.t + ( (unsigned int)b & mask_bits[e] ) )->e ) > 16 );
        }
        DUMPBITS( t->b )
        if ( e == 16 )
        {
            window[w++] = (unsigned char)t->v.n;
            if ( w == WSIZE )
            {
                outcnt = w;
                flush_window();
                w = 0;
            }
        }
        else
        {
            if ( e == 15 )
            {
                break;
            }
            NEEDBITS( e )
            n = t->v.n + ( (unsigned int)b & mask_bits[e] );
            DUMPBITS( e )

            NEEDBITS( (unsigned int)bd )
            if ( ( e = ( t = td + ( (unsigned int)b & md ) )->e ) > 16 )
            {
                do
                {
                    if ( e == 99 )
                    {
                        return 1;
                    }
                    DUMPBITS( t->b )
                    e -= 16;
                    NEEDBITS( e )
                } while ( ( e = ( t = t->v.t + ( (unsigned int)b & mask_bits[e] ) )->e ) > 16 );
            }
            DUMPBITS( t->b )
            NEEDBITS( e )
            d = w - t->v.n - ( (unsigned int)b & mask_bits[e] );
            DUMPBITS( e )

            do
            {
                n -= ( e = ( e = WSIZE - ( ( d &= WSIZE - 1 ) > w ? d : w ) ) > n ? n : e );
                if ( w - d >= e )
                {
                    memcpy( window + w, window + d, e );
                    w += e;
                    d += e;
                }
                else
                {
                    do
                    {
                        window[w++] = window[d++];
                    } while ( --e );
                }
                if ( w == WSIZE )
                {
                    outcnt = w;
                    flush_window();
                    w = 0;
                }
            } while ( n );
        }
    }

    outcnt = w;
    bb = b;
    bk = k;
    return 0;
}

/*
================
ccUngzip::inflate_stored
================
*/
int ccUngzip::inflate_stored()
{
    unsigned int n;
    unsigned int w;
    unsigned int b;
    unsigned int k;

    b = bb;
    k = bk;
    w = outcnt;
    n = k & 7;
    DUMPBITS( n )

    NEEDBITS( 16 )
    n = (unsigned int)b & 0xffff;
    DUMPBITS( 16 )
    NEEDBITS( 16 )
    if ( n != (unsigned int)( ( ~b ) & 0xffff ) )
    {
        return 1;
    }
    DUMPBITS( 16 )

    while ( n-- )
    {
        NEEDBITS( 8 )
        window[w++] = (unsigned char)b;
        if ( w == WSIZE )
        {
            outcnt = w;
            flush_window();
            w = 0;
        }
        DUMPBITS( 8 )
    }

    outcnt = w;
    bb = b;
    bk = k;
    return 0;
}

/*
================
ccUngzip::inflate_fixed
================
*/
int ccUngzip::inflate_fixed()
{
    int i;
    huft *tl;
    huft *td;
    int bl;
    int bd;
    unsigned int l[N_MAX];

    for ( i = 0; i < 144; i++ )
    {
        l[i] = 8;
    }
    for ( ; i < 256; i++ )
    {
        l[i] = 9;
    }
    for ( ; i < 280; i++ )
    {
        l[i] = 7;
    }
    for ( ; i < N_MAX; i++ )
    {
        l[i] = 8;
    }
    bl = 7;
    if ( ( i = huft_build( l, N_MAX, 257, cplens, cplext, &tl, &bl ) ) != 0 )
    {
        return i;
    }

    for ( i = 0; i < 30; i++ )
    {
        l[i] = 5;
    }
    bd = 5;
    if ( ( i = huft_build( l, 30, 0, cpdist, cpdext, &td, &bd ) ) > 1 )
    {
        huft_free( tl );
        return i;
    }

    if ( inflate_codes( tl, td, bl, bd ) )
    {
        return 1;
    }

    huft_free( tl );
    huft_free( td );
    return 0;
}

/*
================
ccUngzip::inflate_dynamic
================
*/
int ccUngzip::inflate_dynamic()
{
    int i;
    unsigned int j;
    unsigned int l;
    unsigned int m;
    unsigned int n;
    huft *tl;
    huft *td;
    int bl;
    int bd;
    unsigned int nb;
    unsigned int nl;
    unsigned int nd;
    unsigned int ll[286 + 30];
    unsigned int b;
    unsigned int k;

    b = bb;
    k = bk;

    NEEDBITS( 5 )
    nl = 257 + ( (unsigned int)b & 0x1f );
    DUMPBITS( 5 )
    NEEDBITS( 5 )
    nd = 1 + ( (unsigned int)b & 0x1f );
    DUMPBITS( 5 )
    NEEDBITS( 4 )
    nb = 4 + ( (unsigned int)b & 0xf );
    DUMPBITS( 4 )
    if ( nl > 286 || nd > 30 )
    {
        return 1;
    }

    for ( j = 0; j < nb; j++ )
    {
        NEEDBITS( 3 )
        ll[border[j]] = (unsigned int)b & 7;
        DUMPBITS( 3 )
    }
    for ( ; j < 19; j++ )
    {
        ll[border[j]] = 0;
    }

    bl = 7;
    if ( ( i = huft_build( ll, 19, 19, 0, 0, &tl, &bl ) ) != 0 )
    {
        if ( i == 1 )
        {
            huft_free( tl );
        }
        return i;
    }

    n = nl + nd;
    m = mask_bits[bl];
    l = 0;
    i = 0;
    while ( (unsigned int)i < n )
    {
        NEEDBITS( (unsigned int)bl )
        j = ( td = tl + ( (unsigned int)b & m ) )->b;
        DUMPBITS( j )
        j = td->v.n;
        if ( j < 16 )
        {
            ll[i++] = l = j;
        }
        else if ( j == 16 )
        {
            NEEDBITS( 2 )
            j = 3 + ( (unsigned int)b & 3 );
            DUMPBITS( 2 )
            if ( (unsigned int)i + j > n )
            {
                return 1;
            }
            while ( j-- )
            {
                ll[i++] = l;
            }
        }
        else if ( j == 17 )
        {
            NEEDBITS( 3 )
            j = 3 + ( (unsigned int)b & 7 );
            DUMPBITS( 3 )
            if ( (unsigned int)i + j > n )
            {
                return 1;
            }
            while ( j-- )
            {
                ll[i++] = 0;
            }
            l = 0;
        }
        else
        {
            NEEDBITS( 7 )
            j = 11 + ( (unsigned int)b & 0x7f );
            DUMPBITS( 7 )
            if ( (unsigned int)i + j > n )
            {
                return 1;
            }
            while ( j-- )
            {
                ll[i++] = 0;
            }
            l = 0;
        }
    }

    huft_free( tl );
    bb = b;
    bk = k;

    bl = lbits;
    if ( ( i = huft_build( ll, nl, 257, cplens, cplext, &tl, &bl ) ) != 0 )
    {
        if ( i == 1 )
        {
            fprintf( _impure_ptr->_stderr, " incomplete literal tree\n" );
            huft_free( tl );
        }
        return i;
    }
    bd = dbits;
    if ( ( i = huft_build( ll + nl, nd, 0, cpdist, cpdext, &td, &bd ) ) != 0 )
    {
        if ( i == 1 )
        {
            fprintf( _impure_ptr->_stderr, " incomplete distance tree\n" );
            huft_free( td );
        }
        huft_free( tl );
        return i;
    }

    if ( inflate_codes( tl, td, bl, bd ) )
    {
        return 1;
    }

    huft_free( tl );
    huft_free( td );
    return 0;
}

/*
================
ccUngzip::inflate_block
================
*/
int ccUngzip::inflate_block( int *e )
{
    unsigned int b;
    unsigned int k;
    unsigned int t;

    b = bb;
    k = bk;
    NEEDBITS( 1 )
    *e = (int)b & 1;
    DUMPBITS( 1 )
    NEEDBITS( 2 )
    t = (unsigned int)b & 3;
    DUMPBITS( 2 )
    bb = b;
    bk = k;
    if ( t == 2 )
    {
        return inflate_dynamic();
    }
    if ( t == 0 )
    {
        return inflate_stored();
    }
    if ( t == 1 )
    {
        return inflate_fixed();
    }
    return 2;
}

/*
================
ccUngzip::inflate
================
*/
int ccUngzip::inflate()
{
    unsigned int h;
    int r;
    int e;

    outcnt = 0;
    bk = 0;
    bb = 0;
    h = 0;
    do
    {
        if ( wb->CheckCancelWriteBlock() )
        {
            return -1;
        }
        hufts = 0;
        if ( ( r = inflate_block( &e ) ) != 0 )
        {
            return r;
        }
        if ( hufts > h )
        {
            h = hufts;
        }
    } while ( !e );
    while ( bk >= 8 )
    {
        bk -= 8;
        inptr--;
    }
    flush_window();
    return 0;
}

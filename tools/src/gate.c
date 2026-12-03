/*
 * gate.c -- the byte gate.
 *
 *   gate [--init]
 *
 * Reads build/gate/<overlay>.bin and .mask, written by `fcheck -p` from the compiled objects:
 * bytes rebuilt from source where the mask is set. Every other byte falls back to retail.
 * The resulting image of each overlay (the ELF's main segment; each whole .PRG file, which loads
 * header and all at 0x400800) is hashed with SHA-1
 * and compared with the contract in config/gate.sha1. The retail files are hashed too, so a
 * contract that doesn't belong to the configured original is caught.
 *
 * Prints per overlay: hash status and how many bytes came from source; then the success line
 *   GATE OK: <n> bytes from source (<pct>% of game code)
 * or GATE FAILED. Exit status 0 only on success.
 * --init writes config/gate.sha1 from the retail files (do this once).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16( const uint8_t *p ) { return p[0] | p[1] << 8; }
static void die( const char *m, const char *a ) { fprintf( stderr, "gate: %s%s%s\nGATE FAILED\n", m, a ? ": " : "", a ? a : "" ); exit( 1 ); }

/* ---------------------------------------------------------------- SHA-1 */

typedef struct { uint32_t h[5]; uint64_t len; uint8_t buf[64]; uint32_t n; } Sha1;

static uint32_t Rol( uint32_t x, int k ) { return x << k | x >> ( 32 - k ); }

static void Sha1Block( Sha1 *s, const uint8_t *p )
{
    uint32_t w[80], a, b, c, d, e, t;
    int i;
    for ( i = 0; i < 16; i++ ) w[i] = (uint32_t)p[i * 4] << 24 | p[i * 4 + 1] << 16 | p[i * 4 + 2] << 8 | p[i * 4 + 3];
    for ( ; i < 80; i++ ) w[i] = Rol( w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1 );
    a = s->h[0]; b = s->h[1]; c = s->h[2]; d = s->h[3]; e = s->h[4];
    for ( i = 0; i < 80; i++ )
    {
        uint32_t f, k;
        if ( i < 20 ) { f = ( b & c ) | ( ~b & d ); k = 0x5a827999; }
        else if ( i < 40 ) { f = b ^ c ^ d; k = 0x6ed9eba1; }
        else if ( i < 60 ) { f = ( b & c ) | ( b & d ) | ( c & d ); k = 0x8f1bbcdc; }
        else { f = b ^ c ^ d; k = 0xca62c1d6; }
        t = Rol( a, 5 ) + f + e + k + w[i];
        e = d; d = c; c = Rol( b, 30 ); b = a; a = t;
    }
    s->h[0] += a; s->h[1] += b; s->h[2] += c; s->h[3] += d; s->h[4] += e;
}

static void Sha1Hex( const uint8_t *data, uint32_t len, char out[41] )
{
    Sha1 s = { { 0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0 }, 0, { 0 }, 0 };
    uint8_t tail[128];
    uint32_t i, rem = len % 64, tl;
    uint64_t bits = (uint64_t)len * 8;
    for ( i = 0; i + 64 <= len; i += 64 ) Sha1Block( &s, data + i );
    memset( tail, 0, sizeof tail );
    memcpy( tail, data + len - rem, rem );
    tail[rem] = 0x80;
    tl = rem < 56 ? 64 : 128;
    for ( i = 0; i < 8; i++ ) tail[tl - 1 - i] = (uint8_t)( bits >> ( i * 8 ) );
    Sha1Block( &s, tail );
    if ( tl == 128 ) Sha1Block( &s, tail + 64 );
    for ( i = 0; i < 5; i++ ) sprintf( out + i * 8, "%08x", s.h[i] );
}

/* ---------------------------------------------------------------- images */

static uint8_t *Slurp( const char *path, long *size )
{
    FILE *f = fopen( path, "rb" );
    uint8_t *b;
    if ( !f ) return NULL;
    fseek( f, 0, SEEK_END ); *size = ftell( f ); fseek( f, 0, SEEK_SET );
    if ( *size < 0 || !( b = malloc( *size ? *size : 1 ) ) ) { fclose( f ); return NULL; }
    if ( fread( b, 1, *size, f ) != (size_t)*size ) { fclose( f ); free( b ); return NULL; }
    fclose( f );
    return b;
}

#define NUM_OVL 5
static const char *g_name[NUM_OVL] = { "main", "gcmn", "demo", "desktop", "toppage" };
static const char *g_file[NUM_OVL] = { NULL, "DATA/GCMN.PRG", "DATA/DEMO.PRG", "DATA/DESKTOP.PRG", "DATA/TOPPAGE.PRG" };

int main( int argc, char **argv )
{
    char root[1024], path[1200];
    uint8_t *retail[NUM_OVL];
    uint32_t size[NUM_OVL], base[NUM_OVL];
    char contract[NUM_OVL][41];
    long fsize;
    int o, init = argc > 1 && !strcmp( argv[1], "--init" ), ok = 1;
    uint64_t fromSource = 0, gameBytes = 0;

    {
        ssize_t n = readlink( "/proc/self/exe", root, sizeof root - 1 );
        char *s;
        if ( n <= 0 ) die( "cannot locate repository", NULL );
        root[n] = 0;
        for ( int up = 0; up < 3 && ( s = strrchr( root, '/' ) ); up++ ) *s = 0;
    }

    /* retail: main section of the ELF, each overlay's text + data */
    {
        uint8_t *elf;
        uint32_t shoff, shnum, i;
        const uint8_t *shstr;
        snprintf( path, sizeof path, "%s/iso/SLUS_202.67", root );
        if ( !( elf = Slurp( path, &fsize ) ) ) die( "cannot read", path );
        shoff = rd32( elf + 0x20 ); shnum = rd16( elf + 0x30 );
        shstr = elf + rd32( elf + shoff + rd16( elf + 0x32 ) * 40 + 16 );
        retail[0] = NULL;
        for ( i = 0; i < shnum; i++ )
        {
            const uint8_t *sh = elf + shoff + i * 40;
            if ( !strcmp( (const char *)shstr + rd32( sh ), "main" ) )
            { retail[0] = elf + rd32( sh + 16 ); size[0] = rd32( sh + 20 ); base[0] = rd32( sh + 12 ); }
        }
        if ( !retail[0] ) die( "no main section", NULL );
    }
    for ( o = 1; o < NUM_OVL; o++ )
    {
        uint8_t *prg;
        snprintf( path, sizeof path, "%s/iso/%s", root, g_file[o] );
        if ( !( prg = Slurp( path, &fsize ) ) || memcmp( prg, "MWo3", 4 ) ) die( "bad overlay", path );
        /* the whole file loads at its load address, header included */
        retail[o] = prg;
        base[o] = rd32( prg + 8 );
        size[o] = (uint32_t)fsize;
    }

    snprintf( path, sizeof path, "%s/config/gate.sha1", root );
    if ( init )
    {
        FILE *f = fopen( path, "w" );
        if ( !f ) die( "cannot write", path );
        for ( o = 0; o < NUM_OVL; o++ )
        {
            char h[41];
            Sha1Hex( retail[o], size[o], h );
            fprintf( f, "%s %s %08x %u\n", h, g_name[o], base[o], size[o] );
            printf( "%s %s\n", h, g_name[o] );
        }
        fclose( f );
        return 0;
    }
    {
        FILE *f = fopen( path, "r" );
        char line[256];
        int n = 0;
        if ( !f ) die( "no contract; run gate --init once", path );
        while ( fgets( line, sizeof line, f ) && n < NUM_OVL ) { memcpy( contract[n], line, 40 ); contract[n][40] = 0; n++; }
        fclose( f );
        if ( n != NUM_OVL ) die( "contract incomplete", path );
    }

    /* game-code bytes, the denominator for coverage */
    {
        FILE *f;
        char line[2048];
        snprintf( path, sizeof path, "%s/config/functions.tsv", root );
        if ( !( f = fopen( path, "r" ) ) ) die( "cannot read", path );
        while ( fgets( line, sizeof line, f ) )
        {
            char *k = line;
            int col;
            unsigned sz = 0;
            if ( line[0] == '#' ) continue;
            for ( col = 0; col < 4 && k; col++ ) { if ( col == 2 ) sz = (unsigned)strtoul( k, NULL, 10 ); k = strchr( k, '\t' ); if ( k ) k++; }
            if ( k && ( !strncmp( k, "game\t", 5 ) || !strncmp( k, "inline\t", 7 ) ) ) gameBytes += sz;
        }
        fclose( f );
    }

    for ( o = 0; o < NUM_OVL; o++ )
    {
        char hr[41], hb[41];
        uint8_t *patch, *mask, *img = malloc( size[o] );
        if ( !img ) die( "out of memory", g_name[o] );
        long ps = 0, ms = 0;
        uint32_t i, src = 0;

        Sha1Hex( retail[o], size[o], hr );
        if ( strcmp( hr, contract[o] ) ) { printf( "%-8s retail file does not match the contract (%s)\n", g_name[o], hr ); ok = 0; continue; }

        snprintf( path, sizeof path, "%s/build/gate/%s.bin", root, g_name[o] );
        patch = Slurp( path, &ps );
        snprintf( path, sizeof path, "%s/build/gate/%s.mask", root, g_name[o] );
        mask = Slurp( path, &ms );
        if ( !patch && !mask )
        {
            /* no image from this build (no compiled object reaches this image): everything is fallback */
            memcpy( img, retail[o], size[o] );
        }
        else if ( !patch || !mask || ps != (long)size[o] || ms != (long)size[o] )
            die( "image from this build is incomplete or the wrong size", g_name[o] );
        else
            for ( i = 0; i < size[o]; i++ )
            {
                img[i] = mask[i] ? patch[i] : retail[o][i];
                src += mask[i] != 0;
            }
        Sha1Hex( img, size[o], hb );
        printf( "%-8s %s  %8u of %8u bytes from source  %s\n", g_name[o], hb, src, size[o],
                strcmp( hb, contract[o] ) ? "MISMATCH" : "ok" );
        if ( strcmp( hb, contract[o] ) )
        {
            for ( i = 0; i < size[o]; i++ )
                if ( img[i] != retail[o][i] ) { printf( "         first difference at %08x\n", base[o] + i ); break; }
            ok = 0;
        }
        fromSource += src;
        free( img ); free( patch ); free( mask );
    }
    if ( !ok ) { printf( "GATE FAILED\n" ); return 1; }
    printf( "GATE OK: %llu bytes from source (%.2f%% of game code)\n", (unsigned long long)fromSource,
            gameBytes ? 100.0 * fromSource / gameBytes : 0.0 );
    return 0;
}

/*
 * lit -- what a retail literal holds
 *
 *   lit ELF XREF OVERLAY ADDR...
 *
 * For each address (hex), the retail object that covers it in that overlay's section (an anonymous `@N`
 * literal, a string, a float constant, a switch table, a named table) is decoded:
 *   - words the retail relocation table relocates (R_MIPS_32) print as the symbol they point into, `sym+0xOFF`
 *     (a switch table's cases: offsets into the function);
 *   - else a NUL-terminated run of printable or Shift-JIS bytes prints as a C string (escapes for the rest);
 *   - else 4 bytes print as a float, 8 as a double, anything longer as words.
 * Main's bytes come from the ELF; an overlay's from iso/DATA/<OVERLAY>.PRG (the whole file loads at 0x400800).
 * XREF is build/xref.tsv (overlay, address, type, symbol), as tools/scripts/common.sh writes it.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static uint8_t *g_elf, *g_prg;
static long g_prgSize;
static uint32_t g_symOff, g_nsym, g_strOff, g_mainOff, g_mainAddr, g_mainSize;
static int g_shndx; /* the overlay's section */

static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16( const uint8_t *p ) { return p[0] | p[1] << 8; }

static uint8_t *Load( const char *path, long *size )
{
    FILE *f = fopen( path, "rb" );
    uint8_t *b;
    if ( !f ) return NULL;
    fseek( f, 0, SEEK_END ); *size = ftell( f ); fseek( f, 0, SEEK_SET );
    b = malloc( *size );
    if ( fread( b, 1, *size, f ) != (size_t)*size ) { fclose( f ); free( b ); return NULL; }
    fclose( f );
    return b;
}

/* the image bytes at ADDR, N of them, or NULL */
static const uint8_t *At( uint32_t addr, uint32_t n )
{
    if ( g_prg )
    {
        if ( addr < 0x400800 || addr - 0x400800 + n > (uint32_t)g_prgSize ) return NULL;
        return g_prg + ( addr - 0x400800 );
    }
    if ( addr < g_mainAddr || addr + n > g_mainAddr + g_mainSize ) return NULL;
    return g_elf + g_mainOff + ( addr - g_mainAddr );
}

/* the symbol of this overlay's section covering ADDR: an object or function, else the nearest below */
static int Covering( uint32_t addr, uint32_t *start, uint32_t *size )
{
    int best = -1;
    uint32_t i, bv = 0;
    for ( i = 1; i < g_nsym; i++ )
    {
        const uint8_t *s = g_elf + g_symOff + i * 16;
        uint32_t v = rd32( s + 4 ), sz = rd32( s + 8 );
        int t = s[12] & 0xf;
        if ( rd16( s + 14 ) != g_shndx || ( t != 1 && t != 2 ) || v > addr ) continue;
        if ( addr < v + ( sz ? sz : 1 ) && ( best < 0 || v >= bv ) ) { best = i; bv = v; }
    }
    if ( best >= 0 )
    {
        *start = bv;
        *size = rd32( g_elf + g_symOff + best * 16 + 8 );
    }
    return best;
}

static const char *Name( int i ) { return (const char *)g_elf + g_strOff + rd32( g_elf + g_symOff + i * 16 ); }

typedef struct { uint32_t addr; } Rel;
static Rel *g_rel;
static int g_nrel;

static int Relocated( uint32_t addr )
{
    int lo = 0, hi = g_nrel - 1;
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2;
        if ( g_rel[mid].addr == addr ) return 1;
        if ( g_rel[mid].addr < addr ) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}

static int CmpRel( const void *a, const void *b )
{
    uint32_t x = ( (const Rel *)a )->addr, y = ( (const Rel *)b )->addr;
    return x < y ? -1 : x > y;
}

static void LoadRels( const char *xref, const char *ovl )
{
    FILE *f = fopen( xref, "r" );
    char line[1024];
    int cap = 0;
    if ( !f ) { fprintf( stderr, "lit: no %s (run tools/scripts/disasm once to build it)\n", xref ); exit( 2 ); }
    while ( fgets( line, sizeof line, f ) )
    {
        char o[32], type[32];
        unsigned a;
        if ( sscanf( line, "%31[^\t]\t%x\t%31[^\t]", o, &a, type ) != 3 ) continue;
        if ( strcmp( o, ovl ) || strcmp( type, "R_MIPS_32" ) ) continue;
        if ( g_nrel == cap ) { cap = cap ? cap * 2 : 4096; g_rel = realloc( g_rel, cap * sizeof *g_rel ); }
        g_rel[g_nrel++].addr = a;
    }
    fclose( f );
    qsort( g_rel, g_nrel, sizeof *g_rel, CmpRel );
}

/* a pointer's target as `sym+0xOFF` */
static void PrintTarget( uint32_t v )
{
    uint32_t st, sz;
    int s = Covering( v, &st, &sz );
    if ( s >= 0 && v - st < ( sz ? sz : 1 ) + 0x10000 ) printf( "%s+0x%x", Name( s ), v - st );
    else printf( "0x%08x", v );
}

static int IsText( const uint8_t *p, uint32_t n )
{
    uint32_t i, len;
    for ( len = 0; len < n && p[len]; len++ ) ;
    if ( len == 0 || len == n ) return 0; /* no NUL inside: not a C string */
    for ( i = 0; i < len; i++ )
        if ( !( isprint( p[i] ) || p[i] == '\n' || p[i] == '\t' || p[i] >= 0x80 ) ) return 0;
    for ( i = len; i < n; i++ ) if ( p[i] ) return 0; /* the rest is alignment padding */
    return 1;
}

static void Decode( uint32_t addr )
{
    uint32_t st, sz, i, k;
    int s = Covering( addr, &st, &sz );
    const uint8_t *p;
    int rel = 0;
    static uint32_t done[256];
    static int ndone;
    if ( s < 0 || sz == 0 ) { printf( "%08x: no object covers it\n", addr ); return; }
    for ( k = 0; k < (uint32_t)ndone; k++ ) if ( done[k] == st ) return; /* one object reached twice */
    if ( ndone < 256 ) done[ndone++] = st;
    if ( !( p = At( st, sz ) ) ) { printf( "%08x: %s outside the image\n", addr, Name( s ) ); return; }
    printf( "%s  %08x  %u bytes", Name( s ), st, sz );
    if ( addr != st ) printf( "  (+0x%x)", addr - st );
    for ( k = 0; k + 4 <= sz; k += 4 ) if ( Relocated( st + k ) ) rel = 1;
    if ( rel )
    {
        printf( "  table:\n" );
        for ( k = 0; k + 4 <= sz; k += 4 )
        {
            printf( "    [%u] ", k / 4 );
            if ( Relocated( st + k ) ) PrintTarget( rd32( p + k ) ); else printf( "0x%08x", rd32( p + k ) );
            printf( "\n" );
        }
        return;
    }
    if ( IsText( p, sz ) )
    {
        printf( "  \"" );
        for ( i = 0; p[i]; i++ )
        {
            if ( p[i] == '"' || p[i] == '\\' ) printf( "\\%c", p[i] );
            else if ( p[i] == '\n' ) printf( "\\n" );
            else if ( p[i] == '\t' ) printf( "\\t" );
            else if ( p[i] >= 0x80 ) printf( "\\x%02x", p[i] );
            else putchar( p[i] );
        }
        printf( "\"\n" );
        return;
    }
    if ( sz == 4 )
    {
        float f; memcpy( &f, p, 4 );
        printf( "  float %.9g (0x%08x)\n", f, rd32( p ) );
        return;
    }
    if ( sz == 8 )
    {
        double d; memcpy( &d, p, 8 );
        printf( "  double %.17g\n", d );
        return;
    }
    printf( "\n" );
    for ( k = 0; k < sz; k += 16 )
    {
        printf( "    +%03x", k );
        for ( i = k; i < k + 16 && i + 4 <= sz; i += 4 ) printf( " %08x", rd32( p + i ) );
        for ( ; i < k + 16 && i < sz; i++ ) printf( " %02x", p[i] );
        printf( "\n" );
    }
}

int main( int argc, char **argv )
{
    long size;
    uint32_t shoff, shnum, shstr, i;
    char prg[512];
    const char *secName;
    int a;

    if ( argc < 5 )
    {
        fprintf( stderr, "usage: lit ELF XREF OVERLAY ADDR...   (OVERLAY: main, gcmn, demo, desktop, toppage)\n" );
        return 2;
    }
    if ( !( g_elf = Load( argv[1], &size ) ) ) { fprintf( stderr, "lit: cannot read %s\n", argv[1] ); return 2; }
    shoff = rd32( g_elf + 0x20 ); shnum = rd16( g_elf + 0x30 );
    shstr = rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    g_shndx = -1;
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = (const char *)g_elf + shstr + rd32( sh );
        if ( rd32( sh + 4 ) == 2 ) { g_symOff = rd32( sh + 16 ); g_nsym = rd32( sh + 20 ) / 16; g_strOff = rd32( g_elf + shoff + rd32( sh + 24 ) * 40 + 16 ); }
        if ( !strcmp( n, "main" ) ) { g_mainOff = rd32( sh + 16 ); g_mainAddr = rd32( sh + 12 ); g_mainSize = rd32( sh + 20 ); }
        secName = strcmp( argv[3], "main" ) ? NULL : "main";
        if ( !strcmp( argv[3], "main" ) ? !strcmp( n, "main" ) : ( !strncmp( n, argv[3], strlen( argv[3] ) ) && !strcmp( n + strlen( argv[3] ), ".prg" ) ) )
            g_shndx = i;
    }
    (void)secName;
    if ( g_shndx < 0 ) { fprintf( stderr, "lit: no section for overlay %s\n", argv[3] ); return 2; }
    if ( strcmp( argv[3], "main" ) )
    {
        char up[32];
        for ( i = 0; argv[3][i] && i < sizeof up - 1; i++ ) up[i] = toupper( (unsigned char)argv[3][i] );
        up[i] = 0;
        snprintf( prg, sizeof prg, "iso/DATA/%s.PRG", up );
        if ( !( g_prg = Load( prg, &g_prgSize ) ) ) { fprintf( stderr, "lit: cannot read %s\n", prg ); return 2; }
    }
    LoadRels( argv[2], argv[3] );
    for ( a = 4; a < argc; a++ ) Decode( (uint32_t)strtoul( argv[a], NULL, 16 ) );
    return 0;
}

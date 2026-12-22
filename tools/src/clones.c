/* clones    retail functions whose code nearly repeats another function's: a body to port instead of writing afresh.
 *           Usage: clones ELF PRGDIR functions.tsv MATCHED [MIN%]
 *           MATCHED: "unit<TAB>symbol" lines (the functions already matched). For every other target function prints
 *           its best matched relative, else its best unmatched one, when the similarity reaches MIN (default 70):
 *             unit  symbol  size  similarity%  matched|open  relative's unit  relative's symbol  relative's size
 *           Similarity: shared runs of 4 instructions (opcodes only, registers and immediates dropped) over the
 *           larger function's runs. A lead for a reader, never evidence of a match. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define RUN 4
#define MINWORDS 12
typedef struct { char *ovl, *unit, *sym; uint32_t addr, size; int matched, n; uint32_t *run; } Fn;
typedef struct { char name[16]; unsigned char *p; uint32_t base; long len; } Img;

static void die( const char *m, const char *a ) { fprintf( stderr, "clones: %s %s\n", m, a ); exit( 2 ); }

static unsigned char *slurp( const char *path, long *len ) {
    FILE *f = fopen( path, "rb" );
    unsigned char *p;
    if ( !f ) die( "can't open", path );
    fseek( f, 0, SEEK_END ); *len = ftell( f ); rewind( f );
    p = malloc( *len + 1 );
    if ( !p || fread( p, 1, *len, f ) != (size_t)*len ) die( "can't read", path );
    p[*len] = 0; fclose( f );
    return p;
}
static uint32_t rd32( const unsigned char *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* the instruction without its registers and immediate */
static uint32_t opOf( uint32_t w ) {
    uint32_t op = w >> 26;
    if ( w == 0 ) return 0;
    if ( op == 0 ) return 0x100 | ( w & 63 );
    if ( op == 1 ) return 0x200 | ( w >> 16 & 31 );
    if ( op == 0x11 || op == 0x12 ) return op << 12 | ( w >> 21 & 31 ) << 6 | ( ( w >> 21 & 31 ) >= 16 ? w & 63 : 0 );
    if ( op == 0x1c ) return op << 12 | ( w & 0x7ff );
    return 0x400 | op;
}
static int cmpU( const void *a, const void *b ) { uint32_t x = *(uint32_t *)a, y = *(uint32_t *)b; return x < y ? -1 : x > y; }

static int shared( const Fn *a, const Fn *b ) {
    int i = 0, j = 0, c = 0;
    while ( i < a->n && j < b->n )
        if ( a->run[i] == b->run[j] ) c++, i++, j++;
        else if ( a->run[i] < b->run[j] ) i++;
        else j++;
    return c;
}

int main( int argc, char **argv ) {
    static const char *ov[] = { "gcmn", "demo", "desktop", "toppage" }, *file[] = { "GCMN", "DEMO", "DESKTOP", "TOPPAGE" };
    Img img[5];
    Fn *fn = calloc( 8192, sizeof *fn );
    char path[1024], *line, *save, *mt, **key;
    long len;
    int i, j, k, nfn = 0, nkey = 0, min = argc > 5 ? atoi( argv[5] ) : 70;
    if ( argc < 5 ) die( "usage: clones ELF PRGDIR functions.tsv MATCHED [MIN%]", "" );
    { unsigned char *e = slurp( argv[1], &len ), *ph = e + rd32( e + 28 );   /* main: the first program header */
      strcpy( img[0].name, "main" ); img[0].p = e + rd32( ph + 4 ); img[0].base = rd32( ph + 8 ); img[0].len = rd32( ph + 16 ); }
    for ( i = 0; i < 4; i++ ) {
        snprintf( path, sizeof path, "%s/%s.PRG", argv[2], file[i] );
        strcpy( img[i + 1].name, ov[i] ); img[i + 1].p = slurp( path, &img[i + 1].len ); img[i + 1].base = 0x400800;
    }
    mt = (char *)slurp( argv[4], &len );
    key = calloc( len + 1, sizeof *key );
    for ( line = strtok_r( mt, "\n", &save ); line; line = strtok_r( 0, "\n", &save ) ) key[nkey++] = line;

    { char *t = (char *)slurp( argv[3], &len ), *f[7], *q;
      for ( line = strtok_r( t, "\n", &save ); line; line = strtok_r( 0, "\n", &save ) ) {
        Fn *a = &fn[nfn]; Img *im = 0; uint32_t h, *op; int nw;
        if ( *line == '#' ) continue;
        for ( q = line, k = 0; k < 7; k++ ) { f[k] = q; q = strchr( q, '\t' ); if ( q ) *q++ = 0; else break; }
        if ( k < 6 || ( strcmp( f[4], "game" ) && strcmp( f[4], "inline" ) ) ) continue;
        if ( nfn == 8192 ) die( "too many functions", "" );
        a->ovl = f[0]; a->addr = strtoul( f[1], 0, 16 ); a->size = strtoul( f[2], 0, 10 ); a->unit = f[3]; a->sym = f[6];
        for ( i = 0; i < 5; i++ ) if ( !strcmp( img[i].name, a->ovl ) ) im = &img[i];
        if ( !im || a->addr < im->base || a->addr - im->base + a->size > im->len ) die( "outside its image:", a->sym );
        nfn++;
        nw = a->size / 4;
        op = malloc( ( nw + 1 ) * 4 ); a->run = malloc( ( nw + 1 ) * 4 );
        for ( i = 0; i < nw; i++ ) op[i] = opOf( rd32( im->p + ( a->addr - im->base ) + i * 4 ) );
        for ( i = 0; i + RUN <= nw; i++ ) {
            for ( h = 2166136261u, k = 0; k < RUN; k++ ) h = ( h ^ op[i + k] ) * 16777619u, h ^= h >> 15;
            a->run[a->n++] = h;
        }
        free( op );
        qsort( a->run, a->n, 4, cmpU );
        snprintf( path, sizeof path, "%s\t%s", a->unit, a->sym );
        for ( i = 0; i < nkey; i++ ) if ( !strcmp( key[i], path ) ) { a->matched = 1; break; }
      } }

    for ( i = 0; i < nfn; i++ ) {
        int best[2] = { -1, -1 }, sim[2] = { 0, 0 }, w;
        if ( fn[i].matched || fn[i].size < MINWORDS * 4 ) continue;
        for ( j = 0; j < nfn; j++ ) {
            int hi = fn[i].n > fn[j].n ? fn[i].n : fn[j].n, lo = fn[i].n + fn[j].n - hi, s;
            if ( j == i || lo * 100 < min * hi ) continue;
            s = shared( &fn[i], &fn[j] ) * 100 / hi; w = !fn[j].matched;
            if ( s > sim[w] ) sim[w] = s, best[w] = j;
        }
        w = sim[0] >= min ? 0 : 1;
        if ( sim[w] < min || best[w] < 0 ) continue;
        printf( "%s\t%s\t%u\t%d\t%s\t%s\t%s\t%u\n", fn[i].unit, fn[i].sym, fn[i].size, sim[w], w ? "open" : "matched",
                fn[best[w]].unit, fn[best[w]].sym, fn[best[w]].size );
    }
    return 0;
}

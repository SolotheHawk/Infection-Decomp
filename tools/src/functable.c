/*
 * functable.c -- build config/functions.tsv from the retail ELF and `dwarf1 units`.
 *
 *   functable ELF UNITS.tsv config/original-asm.tsv > config/functions.tsv
 *
 * One row per function symbol: overlay, address, size, unit, kind, name, mangled symbol.
 *   overlay  main | gcmn | demo | desktop | toppage
 *   unit     the original source file, shortened: source/area01.cpp, system/main.cpp,
 *            msl/vector, sdk (SCE libraries: no debug info, ee-gcc), asm/crt0.s
 *   kind     game   CyberConnect2 code compiled by mwccps2: decompilation target
 *            msl    Metrowerks Standard Library: prebuilt, not a target
 *            sdk    SCE library code: prebuilt, not a target (AGENTS.md ruling)
 *            asm    hand-written assembly (ORIGINAL-ASM): an assembly file's functions, and the ones
 *                   config/original-asm.tsv lists with their evidence
 *
 * Overlay membership comes from the symbol's section index; symbols with a
 * processor-specific index (MW-merged inline copies) take it from their debug unit's
 * position in link order, where every overlay restarts at its load address.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *g_elf;
static uint16_t rd16( const uint8_t *p ) { return p[0] | p[1] << 8; }
static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static void die( const char *m ) { fprintf( stderr, "functable: %s\n", m ); exit( 1 ); }

static const char *g_ovl[] = { "main", "gcmn", "demo", "desktop", "toppage" };

typedef struct
{
    char     ovl[16];
    uint32_t addr, size;
    char     unit[200];
    int      isRange;     /* an assembly unit's address range, not a function */
    char     name[256];
    char     mangled[512];
    int      used;
} Unit;

static Unit *g_u;
static int   g_nu;

static void ShortUnit( const char *path, char *out, size_t cap )
{
    const char *p;
    if ( ( p = strstr( path, "\\prog\\" ) ) )
    {
        snprintf( out, cap, "%s", p + 6 );
        for ( char *c = out; *c; c++ ) if ( *c == '\\' ) *c = '/';
        if ( strstr( out, ".s" ) && out[strlen( out ) - 1] == 's' && out[strlen( out ) - 2] == '.' )
        {
            char t[160];
            snprintf( t, sizeof t, "asm/%s", strrchr( out, '/' ) ? strrchr( out, '/' ) + 1 : out );
            snprintf( out, cap, "%s", t );
        }
        return;
    }
    if ( strstr( path, "\\Msl\\" ) )
    {
        p = strrchr( path, '\\' );
        snprintf( out, cap, "msl/%s", p ? p + 1 : path );
        return;
    }
    p = strrchr( path, '\\' );
    snprintf( out, cap, "cw/%s", p ? p + 1 : path );
}

static void LoadUnits( const char *path )
{
    FILE *f = fopen( path, "r" );
    char line[2048];
    int cap = 8192, seg = -1;
    uint32_t prevEnd = 0;
    if ( !f ) die( "cannot open units file" );
    g_u = calloc( cap, sizeof( Unit ) );
    while ( fgets( line, sizeof line, f ) )
    {
        char *fld[7], *s = line;
        int n = 0;
        Unit *u;
        if ( line[0] == '#' ) continue;
        line[strcspn( line, "\n" )] = 0;
        while ( n < 7 ) { fld[n++] = s; s = strchr( s, '\t' ); if ( !s ) break; *s++ = 0; }
        if ( n < 6 ) continue;
        if ( g_nu == cap ) die( "too many units" );
        u = &g_u[g_nu++];
        u->addr = (uint32_t)strtoul( fld[1], NULL, 16 );
        u->size = (uint32_t)strtoul( fld[2], NULL, 10 );
        /* link order: main first, then each overlay restarting at 0x400800 */
        if ( seg < 0 ) seg = 0;
        if ( !strcmp( fld[0], "-" ) )
        {
            /* data-only unit: a name to resolve against, never a function or range */
            ShortUnit( fld[3], u->unit, sizeof u->unit );
            snprintf( u->ovl, sizeof u->ovl, "-" );
            u->isRange = 1;
            u->size = 0;
            continue;
        }
        if ( u->addr >= 0x400800 && ( seg == 0 || u->addr + 0x1000 < prevEnd ) ) seg++;
        prevEnd = u->addr + u->size;
        snprintf( u->ovl, sizeof u->ovl, "%s", g_ovl[seg < 5 ? seg : 4] );
        ShortUnit( fld[3], u->unit, sizeof u->unit );
        snprintf( u->name, sizeof u->name, "%s", fld[4] );
        snprintf( u->mangled, sizeof u->mangled, "%s", fld[5][0] ? fld[5] : fld[4] );
        u->isRange = n > 6 && !strcmp( fld[6], "unit" );
    }
    fclose( f );
}

static char *g_asm; /* config/original-asm.tsv: symbol, unit, evidence */
static int   g_asmUsed;

static int IsOriginalAsm( const char *sym, const char *unit )
{
    char row[800];
    const char *p;

    snprintf( row, sizeof row, "\n%s\t%s\t", sym, unit );
    p = strstr( g_asm, row );
    return p && p[strlen( row )] != '\n' && p[strlen( row )] != 0; /* a row without evidence doesn't count */
}

static void LoadAsm( const char *path )
{
    FILE *f = fopen( path, "rb" );
    long n;

    if ( !f ) die( "cannot open the original-assembly table" );
    fseek( f, 0, SEEK_END ); n = ftell( f ); rewind( f );
    g_asm = calloc( n + 2, 1 );
    g_asm[0] = '\n';
    if ( fread( g_asm + 1, 1, n, f ) != (size_t)n ) die( "short read" );
    fclose( f );
}

int main( int argc, char **argv )
{
    FILE *f;
    long size;
    uint32_t shoff, shnum, i, symOff = 0, symSize = 0, strOff = 0;
    const uint8_t *shstr;
    int secOvl[64];
    int missing = 0, sizeDiff = 0, rows = 0;

    if ( argc != 4 ) { fprintf( stderr, "usage: functable ELF UNITS.tsv ORIGINAL-ASM.tsv\n" ); return 2; }
    LoadAsm( argv[3] );
    f = fopen( argv[1], "rb" );
    if ( !f ) die( "cannot open ELF" );
    fseek( f, 0, SEEK_END ); size = ftell( f ); fseek( f, 0, SEEK_SET );
    g_elf = malloc( size );
    if ( fread( g_elf, 1, size, f ) != (size_t)size ) die( "short read" );
    fclose( f );
    LoadUnits( argv[2] );

    shoff = rd32( g_elf + 0x20 ); shnum = rd16( g_elf + 0x30 );
    shstr = g_elf + rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    for ( i = 0; i < shnum && i < 64; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = (const char *)shstr + rd32( sh );
        secOvl[i] = -1;
        if ( !strcmp( n, "main" ) ) secOvl[i] = 0;
        else if ( !strcmp( n, "gcmn.prg" ) ) secOvl[i] = 1;
        else if ( !strcmp( n, "demo.prg" ) ) secOvl[i] = 2;
        else if ( !strcmp( n, "desktop.prg" ) ) secOvl[i] = 3;
        else if ( !strcmp( n, "toppage.prg" ) ) secOvl[i] = 4;
        if ( !strcmp( n, ".symtab" ) ) { symOff = rd32( sh + 16 ); symSize = rd32( sh + 20 ); }
        if ( !strcmp( n, ".strtab" ) ) strOff = rd32( sh + 16 );
    }
    if ( !symOff ) die( "no .symtab" );

    printf( "#overlay\taddr\tsize\tunit\tkind\tname\tsymbol\n" );
    for ( i = 0; i < symSize / 16; i++ )
    {
        const uint8_t *s = g_elf + symOff + i * 16;
        const char *sym = (const char *)g_elf + strOff + rd32( s );
        uint32_t addr = rd32( s + 4 ), sz = rd32( s + 8 );
        uint16_t shndx = rd16( s + 14 );
        int ovl = shndx < 64 ? secOvl[shndx] : -1, j;
        Unit *u = NULL;
        const char *kind;
        if ( ( s[12] & 0xf ) != 2 ) continue; /* STT_FUNC */
        for ( j = 0; j < g_nu; j++ )
            if ( !g_u[j].isRange && g_u[j].addr == addr && !strcmp( g_u[j].mangled, sym ) &&
                 ( ovl < 0 || !strcmp( g_u[j].ovl, g_ovl[ovl] ) ) && !g_u[j].used )
            { u = &g_u[j]; break; }
        if ( u ) u->used = 1;
        if ( !u ) /* inside an assembly unit's range? */
            for ( j = 0; j < g_nu; j++ )
                if ( g_u[j].isRange && addr >= g_u[j].addr && addr < g_u[j].addr + g_u[j].size ) { u = &g_u[j]; break; }
        if ( ovl < 0 )
        {
            if ( u ) { for ( ovl = 0; ovl < 5 && strcmp( g_ovl[ovl], u->ovl ); ovl++ ) ; }
            else if ( addr < 0x400800 ) ovl = 0;
            else { fprintf( stderr, "warning: cannot place %s @%08x\n", sym, addr ); continue; }
        }
        if ( !u && !strncmp( sym, "__sinit_", 8 ) )
        {
            /* compiler-generated static initializer: resolve the bare file name to its unit */
            const char *file = sym + 8, *unitPath = NULL;
            char guess[200];
            for ( j = 0; j < g_nu && !unitPath; j++ )
            {
                const char *b = strrchr( g_u[j].unit, '/' );
                if ( b && !strcmp( b + 1, file ) ) unitPath = g_u[j].unit;
            }
            if ( !unitPath ) { snprintf( guess, sizeof guess, "?/%s", file ); unitPath = guess; }
            printf( "%s\t%08x\t%u\t%s\t%s\t%s\t%s\n", g_ovl[ovl], addr, sz, unitPath,
                    !strncmp( unitPath, "msl/", 4 ) ? "msl" : "game", sym, sym );
            rows++;
            continue;
        }
        if ( !u && ( s[12] >> 4 ) == 13 )
        {
            /* MW-merged inline copy: owning unit not recorded. Game code, except the members of Metrowerks' own
               std classes (exception, logic_error, length_error), which are its library's */
            printf( "%s\t%08x\t%u\t?\t%s\t%s\t%s\n", g_ovl[ovl], addr, sz, strstr( sym, "Q23std" ) ? "msl" : "inline", sym, sym );
            rows++;
            continue;
        }
        if ( !u ) kind = "sdk";
        else if ( !strncmp( u->unit, "msl/", 4 ) || !strncmp( u->unit, "cw/", 3 ) ) kind = "msl";
        else if ( !strncmp( u->unit, "asm/", 4 ) ) kind = "asm";
        else if ( IsOriginalAsm( sym, u->unit ) ) { kind = "asm"; g_asmUsed++; }
        else kind = "game";
        if ( u && !u->isRange && u->size != sz ) sizeDiff++;
        printf( "%s\t%08x\t%u\t%s\t%s\t%s\t%s\n", g_ovl[ovl], addr, sz, u ? u->unit : "sdk", kind,
                u ? u->name : sym, sym );
        rows++;
    }
    for ( i = 0; i < (uint32_t)g_nu; i++ )
        if ( !g_u[i].used && !g_u[i].isRange ) { missing++; fprintf( stderr, "debug-only (no symbol): %s %08x %s\n", g_u[i].ovl, g_u[i].addr, g_u[i].mangled ); }
    for ( char *p = g_asm; ( p = strchr( p, '\n' ) ); p++ ) if ( p[1] && p[1] != '#' ) g_asmUsed--;
    if ( g_asmUsed ) die( "a row of the original-assembly table names no function of its unit, or has no evidence" );
    fprintf( stderr, "%d rows, %d debug functions without symbol, %d size differences\n", rows, missing, sizeDiff );
    return 0;
}

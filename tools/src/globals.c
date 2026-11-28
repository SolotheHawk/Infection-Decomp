/*
 * globals: every named global data object of the retail ELF, with its declaration (from the debug info),
 * its address and the unit that defines it, for extern declarations in the module headers.
 *
 *   globals ELF FUNCTIONS.TSV    one row per global: unit, name, declaration, address, evidence
 *
 * The debug info records a global in every unit that uses it, the same way in each, so it can't say which
 * unit defines it. The data layout can: the linker appends each object's data in link order, so a unit's
 * data sits together. Each unit's own anonymous literals (@N) and file statics, which its functions'
 * relocations reach, mark where its data lies in each section. A global between two marks of one unit,
 * which that unit's debug info also records, is that unit's ("layout"). Small data has no such marks:
 * there a unit's globals form one run in address order, and the defining unit records every global of its
 * run, so a global goes to the recording unit with the longest unbroken run of recorded neighbours through
 * it ("run N"); a tie is "?". The marks are checked first.
 *
 * Mangled names (class static members: declared in their class) are left out. The last column says "abs"
 * for a global of 8 bytes or less outside the gp-addressed small data: MW reaches such a declaration
 * gp-relative unless it is placed in .data, so its extern needs the section attribute (volumeNum).
 */
#define DWARF1_NO_MAIN
#include "dwarf1.c"

typedef struct { int ovl; uint32_t addr, size; char unit[96]; } Fn;
typedef struct { uint16_t shndx; uint32_t value; const char *unit; } Anchor;
typedef struct { const char *name; const char *unit; const Entry *e; } Rec;

static Fn     *g_fn;
static int     g_nfn;
static Anchor *g_an;
static int     g_nan;
static Rec    *g_rec;
static int     g_nrec;

static const char *g_ovlSec[] = { "main", "gcmn.prg", "demo.prg", "desktop.prg", "toppage.prg" };
static const char *g_ovlTsv[] = { "main", "gcmn", "demo", "desktop", "toppage" };

static int CmpFn( const void *a, const void *b )
{
    const Fn *x = a, *y = b;
    if ( x->ovl != y->ovl ) return x->ovl - y->ovl;
    return ( x->addr > y->addr ) - ( x->addr < y->addr );
}

static int CmpAnchor( const void *a, const void *b )
{
    const Anchor *x = a, *y = b;
    if ( x->shndx != y->shndx ) return x->shndx - y->shndx;
    return ( x->value > y->value ) - ( x->value < y->value );
}

static int CmpRec( const void *a, const void *b ) { return strcmp( ( (const Rec *)a )->name, ( (const Rec *)b )->name ); }

static void LoadFunctions( const char *path )
{
    FILE *f = fopen( path, "r" );
    char line[2048];
    if ( !f ) die( "cannot read function table" );
    while ( fgets( line, sizeof line, f ) )
    {
        char ovl[32], unit[96];
        unsigned addr, size;
        int o;
        if ( line[0] == '#' || sscanf( line, "%31[^\t]\t%x\t%u\t%95[^\t]", ovl, &addr, &size, unit ) != 4 ) continue;
        for ( o = 0; o < 5 && strcmp( ovl, g_ovlTsv[o] ); o++ ) ;
        if ( o == 5 ) continue;
        g_fn = realloc( g_fn, ( g_nfn + 1 ) * sizeof *g_fn );
        g_fn[g_nfn].ovl = o; g_fn[g_nfn].addr = addr; g_fn[g_nfn].size = size;
        snprintf( g_fn[g_nfn].unit, sizeof g_fn[g_nfn].unit, "%s", unit );
        g_nfn++;
    }
    fclose( f );
    qsort( g_fn, g_nfn, sizeof *g_fn, CmpFn );
}

/* the unit of the function containing ovl:addr, or NULL */
static const char *UnitAt( int ovl, uint32_t addr )
{
    int lo = 0, hi = g_nfn - 1;
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2;
        const Fn *f = &g_fn[mid];
        if ( f->ovl < ovl || ( f->ovl == ovl && f->addr + f->size <= addr ) ) lo = mid + 1;
        else if ( f->ovl > ovl || f->addr > addr ) hi = mid - 1;
        else return f->unit;
    }
    return NULL;
}

/* a compile unit's name as the function table spells units (D:\usr\RpgUS\prog\source\x.cpp: source/x.cpp) */
static void UnitName( const char *path, char *out, size_t cap )
{
    const char *p = strstr( path, "\\prog\\" );
    snprintf( out, cap, "%s", p ? p + 6 : path );
    for ( char *c = out; *c; c++ ) if ( *c == '\\' ) *c = '/';
}

/* every unit-level TAG_global_variable, by name */
static void CollectRecords( void )
{
    int i;
    for ( i = 0; i < g_numEnt; i++ )
    {
        Entry *cu = &g_ent[i], *e;
        char un[160];
        if ( cu->tag != TAG_compile_unit || !Name( cu ) ) continue;
        UnitName( Name( cu ), un, sizeof un );
        for ( e = FirstChild( cu ); e; e = NextChild( cu, e ) )
        {
            if ( e->tag != TAG_global_variable || !Name( e ) ) continue;
            g_rec = realloc( g_rec, ( g_nrec + 1 ) * sizeof *g_rec );
            g_rec[g_nrec].name = Name( e ); g_rec[g_nrec].unit = strdup( un ); g_rec[g_nrec].e = e;
            g_nrec++;
        }
    }
    qsort( g_rec, g_nrec, sizeof *g_rec, CmpRec );
}

static int RecFirst( const char *name )
{
    int lo = 0, hi = g_nrec - 1, hit = -1;
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2, c = strcmp( g_rec[mid].name, name );
        if ( c < 0 ) lo = mid + 1;
        else { if ( !c ) hit = mid; hi = mid - 1; }
    }
    return hit;
}

static int Records( const char *name, const char *unit )
{
    int k = RecFirst( name );
    for ( ; k >= 0 && k < g_nrec && !strcmp( g_rec[k].name, name ); k++ )
        if ( !strcmp( g_rec[k].unit, unit ) ) return 1;
    return 0;
}

int main( int argc, char **argv )
{
    uint32_t shoff, shnum, i, symOff = 0, nsym = 0, strOff = 0;
    const uint8_t *shstr;
    if ( argc < 3 ) { fprintf( stderr, "usage: globals ELF FUNCTIONS.TSV\n" ); return 2; }
    LoadElf( argv[1] );
    ParseAll();
    LoadFunctions( argv[2] );
    CollectRecords();

    shoff = rd32( g_elf + 0x20 ); shnum = rd16( g_elf + 0x30 );
    shstr = g_elf + rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        if ( rd32( sh + 4 ) == 2 ) { symOff = rd32( sh + 16 ); nsym = rd32( sh + 20 ) / 16; strOff = rd32( g_elf + shoff + rd32( sh + 24 ) * 40 + 16 ); }
    }
    if ( !symOff ) die( "no .symtab" );
#define SYM( k ) ( g_elf + symOff + (k) * 16 )
#define SYMNAME( k ) ( (const char *)g_elf + strOff + rd32( SYM( k ) ) )

    /* anchors: the local data a unit's functions reach through their relocations */
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = (const char *)shstr + rd32( sh );
        uint32_t k, cnt;
        int o;
        if ( rd32( sh + 4 ) != 9 || strncmp( n, ".rel", 4 ) ) continue;
        for ( o = 0; o < 5 && strcmp( n + 4, g_ovlSec[o] ); o++ ) ;
        if ( o == 5 ) continue;
        cnt = rd32( sh + 20 ) / 8;
        for ( k = 0; k < cnt; k++ )
        {
            const uint8_t *r = g_elf + rd32( sh + 16 ) + k * 8;
            uint32_t s = rd32( r + 4 ) >> 8;
            const uint8_t *sym = SYM( s );
            const char *unit;
            if ( ( sym[12] >> 4 ) != 0 || !rd16( sym + 14 ) || rd16( sym + 14 ) >= 0xff00 ) continue; /* local, defined */
            if ( ( sym[12] & 0xf ) != 1 && SYMNAME( s )[0] != '@' ) continue;                         /* data */
            if ( !( unit = UnitAt( o, rd32( r ) ) ) ) continue;
            g_an = realloc( g_an, ( g_nan + 1 ) * sizeof *g_an );
            g_an[g_nan].shndx = rd16( sym + 14 ); g_an[g_nan].value = rd32( sym + 4 ); g_an[g_nan].unit = unit;
            g_nan++;
        }
    }
    qsort( g_an, g_nan, sizeof *g_an, CmpAnchor );

    /* the globals with debug info, in address order per section */
    typedef struct { uint32_t sym; uint16_t sh; uint32_t v; int rec, nrec; } G;
    G *g = NULL;
    int ng = 0;
    for ( i = 1; i < nsym; i++ )
    {
        const uint8_t *sym = SYM( i );
        const char *name = SYMNAME( i );
        int r, k, n = 0;
        if ( ( sym[12] & 0xf ) != 1 || ( sym[12] >> 4 ) != 1 || !rd16( sym + 14 ) || rd16( sym + 14 ) >= 0xff00 ) continue;
        if ( strstr( name, "__" ) || ( r = RecFirst( name ) ) < 0 ) continue;  /* class statics; SDK data */
        for ( k = r; k < g_nrec && !strcmp( g_rec[k].name, name ); k++ ) n++;
        g = realloc( g, ( ng + 1 ) * sizeof *g );
        g[ng].sym = i; g[ng].sh = rd16( sym + 14 ); g[ng].v = rd32( sym + 4 ); g[ng].rec = r; g[ng].nrec = n;
        ng++;
    }
    for ( int a = 1; a < ng; a++ ) /* insertion sort by (section, address): the symbol table is hashed */
        for ( int b = a; b > 0 && ( g[b - 1].sh > g[b].sh || ( g[b - 1].sh == g[b].sh && g[b - 1].v > g[b].v ) ); b-- )
        { G t = g[b]; g[b] = g[b - 1]; g[b - 1] = t; }

    uint32_t gp = 0;
    for ( i = 0; i < shnum; i++ )
        if ( !strcmp( (const char *)shstr + rd32( g_elf + shoff + i * 40 ), ".reginfo" ) )
            gp = rd32( g_elf + rd32( g_elf + shoff + i * 40 + 16 ) + 20 );
    if ( !gp ) die( "no gp value in .reginfo" );
    printf( "#unit\tname\tdeclaration\taddress\tevidence\tplacement\n" );
    for ( int x = 0; x < ng; x++ )
    {
        const char *name = SYMNAME( g[x].sym ), *below = NULL, *above = NULL, *unit = NULL;
        char how[64] = "no evidence", type[512], decl[640];
        uint16_t sh = g[x].sh;
        uint32_t v = g[x].v;
        int lo = 0, hi = g_nan - 1, best = 0, tie = 0;
        while ( lo <= hi )
        {
            int mid = ( lo + hi ) / 2;
            if ( g_an[mid].shndx < sh || ( g_an[mid].shndx == sh && g_an[mid].value <= v ) ) lo = mid + 1;
            else hi = mid - 1;
        }
        if ( hi >= 0 && g_an[hi].shndx == sh ) below = g_an[hi].unit;
        if ( lo < g_nan && g_an[lo].shndx == sh ) above = g_an[lo].unit;
        if ( below && above && !strcmp( below, above ) && Records( name, below ) ) { unit = below; snprintf( how, sizeof how, "layout" ); }
        else
            /* the longest run of neighbours the same unit records */
            for ( int k = g[x].rec; k < g[x].rec + g[x].nrec; k++ )
            {
                const char *u = g_rec[k].unit;
                int len = 1, y;
                for ( y = x - 1; y >= 0 && g[y].sh == sh && Records( SYMNAME( g[y].sym ), u ); y-- ) len++;
                for ( y = x + 1; y < ng && g[y].sh == sh && Records( SYMNAME( g[y].sym ), u ); y++ ) len++;
                if ( len > best ) { best = len; unit = u; tie = 0; }
                else if ( len == best && strcmp( u, unit ) ) tie = 1;
            }
        if ( tie ) unit = NULL;
        else if ( unit && !strcmp( how, "no evidence" ) ) snprintf( how, sizeof how, "run %d", best );
        TypeOfAttr( g_rec[g[x].rec].e, type, sizeof type );
        Decl( type, name, decl, sizeof decl );
        {
            uint32_t size = rd32( SYM( g[x].sym ) + 8 );
            int small = v >= gp - 0x8000 && v < gp + 0x8000;
            printf( "%s\t%s\t%s\t%08x\t%s\t%s\n", unit ? unit : "?", name, decl, v, unit ? how : tie ? "tie" : "no evidence",
                    size && size <= 8 && !small ? "abs" : "" );
        }
    }
    free( g );
    return 0;
}

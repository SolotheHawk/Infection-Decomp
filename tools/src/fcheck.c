/*
 * fcheck.c -- compare compiled functions with retail, relocation by relocation.
 *
 *   fcheck [-v] [-q] [-d] [-U | -u UNIT] [-s SYMBOL] [-p PATCHDIR] OBJ...
 *
 * For every function symbol in the objects that config/functions.tsv knows:
 *   - every word without a relocation must equal retail's word;
 *   - every relocated word must have a retail relocation of the same type at the same place,
 *     equal bits outside the relocated field, and the same referent:
 *       named target   same symbol name and the same addend;
 *       @N / section   (anonymous literals, whose numbers differ per unit) the same bytes
 *                      at the target, so a pooled string or float constant is checked by content;
 *   - the sizes must agree.
 * The function's final bytes are then rebuilt from the object by applying its relocations with
 * retail addresses. With -p, those rebuilt bytes are written into images of main and each
 * overlay (PATCHDIR/<overlay>.bin), which `gate` hashes.
 *
 * Prints one line per function: MATCH, or DIFF with the count of differing words, "N of M words". That count is by
 * offset, so one inserted word makes every later word differ; ", K unpaired" follows when lining the two sides up by
 * content leaves fewer words over (branch offsets and relocated fields left out). K is what tells progress.
 * -v prints the word table of each non-matching function. Exit status 1 if any function differs.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define R_MIPS_32       2
#define R_MIPS_26       4
#define R_MIPS_HI16     5
#define R_MIPS_LO16     6
#define R_MIPS_GPREL16  7

static uint16_t rd16( const uint8_t *p ) { return p[0] | p[1] << 8; }
static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static void     wr32( uint8_t *p, uint32_t v ) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static void     die( const char *m, const char *a ) { fprintf( stderr, "fcheck: %s%s%s\n", m, a ? ": " : "", a ? a : "" ); exit( 2 ); }

static uint8_t *Slurp( const char *path, long *size )
{
    FILE *f = fopen( path, "rb" );
    uint8_t *b;
    if ( !f ) return NULL;
    fseek( f, 0, SEEK_END ); *size = ftell( f ); fseek( f, 0, SEEK_SET );
    b = malloc( *size + 1 );
    if ( fread( b, 1, *size, f ) != (size_t)*size ) die( "short read", path );
    fclose( f );
    return b;
}

/* ---------------------------------------------------------------- retail */

enum { OVL_MAIN, OVL_GCMN, OVL_DEMO, OVL_DESKTOP, OVL_TOPPAGE, NUM_OVL };
static const char *g_ovlName[NUM_OVL] = { "main", "gcmn", "demo", "desktop", "toppage" };
static const char *g_ovlSec[NUM_OVL]  = { "main", "gcmn.prg", "demo.prg", "desktop.prg", "toppage.prg" };
static const char *g_ovlFile[NUM_OVL] = { NULL, "DATA/GCMN.PRG", "DATA/DEMO.PRG", "DATA/DESKTOP.PRG", "DATA/TOPPAGE.PRG" };

typedef struct { uint32_t addr; uint8_t type; uint32_t sym; } RRel;   /* retail relocation */

typedef struct
{
    uint8_t  *img;       /* loaded bytes (text + data), starting at base */
    uint32_t  base, size;
    RRel     *rel;
    int       nrel;
    uint8_t  *patch;     /* -p: rebuilt image */
    uint8_t  *mask;      /* -p: 1 where patch holds bytes rebuilt from source */
    uint32_t  shndx;     /* the retail ELF section that holds it */
} Image;

static uint8_t *g_relf;
static uint32_t g_rsym, g_rnsym, g_rstr, g_gp;
static Image    g_ovl[NUM_OVL];

static const char *RSymName( uint32_t i ) { return (const char *)g_relf + g_rstr + rd32( g_relf + g_rsym + i * 16 ); }
static uint32_t    RSymValue( uint32_t i ) { return rd32( g_relf + g_rsym + i * 16 + 4 ); }

static int CmpRRel( const void *a, const void *b )
{
    const RRel *x = a, *y = b;
    return x->addr < y->addr ? -1 : x->addr > y->addr;
}

static void LoadRetail( const char *isoDir )
{
    char path[1024];
    long size;
    uint32_t shoff, shnum, i;
    const uint8_t *shstr;
    int o;

    snprintf( path, sizeof path, "%s/SLUS_202.67", isoDir );
    g_relf = Slurp( path, &size );
    if ( !g_relf ) die( "cannot read retail ELF", path );
    shoff = rd32( g_relf + 0x20 ); shnum = rd16( g_relf + 0x30 );
    shstr = g_relf + rd32( g_relf + shoff + rd16( g_relf + 0x32 ) * 40 + 16 );
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_relf + shoff + i * 40;
        const char *n = (const char *)shstr + rd32( sh );
        if ( !strcmp( n, ".symtab" ) ) { g_rsym = rd32( sh + 16 ); g_rnsym = rd32( sh + 20 ) / 16; }
        if ( !strcmp( n, ".strtab" ) ) g_rstr = rd32( sh + 16 );
        if ( !strcmp( n, ".reginfo" ) ) g_gp = rd32( g_relf + rd32( sh + 16 ) + 20 );
        for ( o = 0; o < NUM_OVL; o++ )
        {
            if ( !strcmp( n, g_ovlSec[o] ) )
            {
                g_ovl[o].base = rd32( sh + 12 );
                g_ovl[o].shndx = i;
                if ( o == OVL_MAIN ) { g_ovl[o].img = g_relf + rd32( sh + 16 ); g_ovl[o].size = rd32( sh + 20 ); }
            }
            if ( n[0] == '.' && !strncmp( n, ".rel", 4 ) && !strcmp( n + 4, g_ovlSec[o] ) )
            {
                uint32_t k, cnt = rd32( sh + 20 ) / 8;
                const uint8_t *r = g_relf + rd32( sh + 16 );
                g_ovl[o].rel = malloc( cnt * sizeof( RRel ) );
                for ( k = 0; k < cnt; k++ )
                {
                    g_ovl[o].rel[k].addr = rd32( r + k * 8 );
                    g_ovl[o].rel[k].type = r[k * 8 + 4];
                    g_ovl[o].rel[k].sym  = rd32( r + k * 8 + 4 ) >> 8;
                }
                g_ovl[o].nrel = cnt;
                qsort( g_ovl[o].rel, cnt, sizeof( RRel ), CmpRRel );
            }
        }
    }
    for ( o = OVL_GCMN; o < NUM_OVL; o++ )
    {
        uint8_t *prg;
        snprintf( path, sizeof path, "%s/%s", isoDir, g_ovlFile[o] );
        prg = Slurp( path, &size );
        if ( !prg || memcmp( prg, "MWo3", 4 ) ) die( "bad overlay", path );
        /* MWo3: the whole file loads at its load address, the 0x40-byte header included
           (magic, id, load address, sizes, init addresses, name); the first function follows it */
        g_ovl[o].base = rd32( prg + 8 );
        g_ovl[o].img  = prg;
        g_ovl[o].size = (uint32_t)size;
    }
    if ( !g_gp ) die( "no gp value in .reginfo", NULL );
}

static RRel *FindRRel( int o, uint32_t addr, uint8_t type )
{
    int lo = 0, hi = g_ovl[o].nrel - 1;
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2;
        if ( g_ovl[o].rel[mid].addr < addr ) lo = mid + 1;
        else hi = mid - 1;
    }
    /* several relocations can share one address; pick the one with the asked type, else any */
    {
        int k, any = -1;
        for ( k = lo; k < g_ovl[o].nrel && g_ovl[o].rel[k].addr == addr; k++ )
        {
            if ( g_ovl[o].rel[k].type == type ) return &g_ovl[o].rel[k];
            if ( any < 0 ) any = k;
        }
        return any >= 0 ? &g_ovl[o].rel[any] : NULL;
    }
}

static uint8_t *RetailAt( int o, uint32_t addr, uint32_t len )
{
    int k;
    if ( addr >= g_ovl[o].base && addr + len <= g_ovl[o].base + g_ovl[o].size ) return g_ovl[o].img + ( addr - g_ovl[o].base );
    /* a referent in main is visible from every overlay */
    for ( k = 0; k < NUM_OVL; k++ )
        if ( k == OVL_MAIN && addr >= g_ovl[k].base && addr + len <= g_ovl[k].base + g_ovl[k].size )
            return g_ovl[k].img + ( addr - g_ovl[k].base );
    return NULL;
}

/* ---------------------------------------------------------------- function table */

typedef struct { int ovl; uint32_t addr, size; char unit[128]; char sym[512]; } Func;
static Func *g_fn;
static int   g_nfn;

static void LoadTable( const char *path )
{
    FILE *f = fopen( path, "r" );
    char line[2048];
    int cap = 8192;
    if ( !f ) die( "cannot open", path );
    g_fn = calloc( cap, sizeof( Func ) );
    while ( fgets( line, sizeof line, f ) )
    {
        char *fld[7], *s = line;
        int n = 0, o;
        if ( line[0] == '#' ) continue;
        line[strcspn( line, "\n" )] = 0;
        while ( n < 7 ) { fld[n++] = s; s = strchr( s, '\t' ); if ( !s ) break; *s++ = 0; }
        if ( n < 7 || g_nfn == cap ) continue;
        for ( o = 0; o < NUM_OVL && strcmp( g_ovlName[o], fld[0] ); o++ ) ;
        g_fn[g_nfn].ovl = o;
        g_fn[g_nfn].addr = (uint32_t)strtoul( fld[1], NULL, 16 );
        g_fn[g_nfn].size = (uint32_t)strtoul( fld[2], NULL, 10 );
        snprintf( g_fn[g_nfn].unit, 128, "%s", fld[3] );
        snprintf( g_fn[g_nfn].sym, 512, "%s", fld[6] );
        g_nfn++;
    }
    fclose( f );
}

/* config/groups.tsv: files compiled inside another one, whose object holds their functions */
static char g_grp[64][2][128];
static int  g_ngrp;

static void LoadGroups( const char *path )
{
    FILE *f = fopen( path, "r" );
    char line[512];
    if ( !f ) die( "cannot open", path );
    while ( fgets( line, sizeof line, f ) )
        if ( line[0] != '#' && sscanf( line, "%127s %127s", g_grp[g_ngrp][0], g_grp[g_ngrp][1] ) == 2 &&
             ++g_ngrp == (int)( sizeof g_grp / sizeof *g_grp ) ) die( "too many rows", path );
    fclose( f );
}

/* the file UNIT is compiled in */
static const char *HostOf( const char *unit )
{
    int i;
    for ( i = 0; i < g_ngrp; i++ ) if ( !strcmp( g_grp[i][0], unit ) ) return g_grp[i][1];
    return unit;
}

/* the file of UNIT's group that retail's table gives function SYM to, or NULL */
static const char *GroupUnit( const char *sym, const char *unit )
{
    int i;
    for ( i = 0; i < g_nfn; i++ )
        if ( !strcmp( g_fn[i].sym, sym ) && !strcmp( HostOf( g_fn[i].unit ), HostOf( unit ) ) ) return g_fn[i].unit;
    return NULL;
}

static const char *g_onlyUnit, *g_onlySym;
static int g_curOvl = -1; /* the overlay of the object being checked, to tell one inline copy per overlay apart */

static Func *LookupFunc( const char *sym, const char *objUnit )
{
    int i;
    Func *hit = NULL;
    int nhit = 0;
    for ( i = 0; i < g_nfn; i++ )
    {
        if ( strcmp( g_fn[i].sym, sym ) ) continue;
        /* header-defined inline functions (unit source/boss.h, or ? for merged copies) come out of
           whichever unit uses them */
        if ( objUnit && strcmp( g_fn[i].unit, objUnit ) && strcmp( g_fn[i].unit, "?" ) &&
             !( strlen( g_fn[i].unit ) > 2 && !strcmp( g_fn[i].unit + strlen( g_fn[i].unit ) - 2, ".h" ) ) ) continue;
        hit = &g_fn[i];
        nhit++;
    }
    if ( nhit > 1 && g_curOvl >= 0 )
    {
        /* a merged inline copy exists once per overlay that expands it (ccKanji's constructor in desktop and in
           demo): the copy in the object's own overlay is the one the object stands for */
        hit = NULL; nhit = 0;
        for ( i = 0; i < g_nfn; i++ )
        {
            if ( strcmp( g_fn[i].sym, sym ) || g_fn[i].ovl != g_curOvl || strcmp( g_fn[i].unit, "?" ) ) continue;
            hit = &g_fn[i];
            nhit++;
        }
    }
    return nhit == 1 ? hit : NULL;
}

/* ---------------------------------------------------------------- objects */

typedef struct
{
    uint8_t  *b;
    uint32_t  shoff, shnum, sym, nsym, str, shstr;
} Obj;

/* referent name of an object symbol: "" for anonymous (@N, section) targets */
static int IsAnonName( const char *n ) { return n[0] == 0 || n[0] == '@' || n[0] == '.'; }

static const uint8_t *Sh( const Obj *o, uint32_t i ) { return o->b + o->shoff + i * 40; }
static const char    *ShName( const Obj *o, uint32_t i ) { return (const char *)o->b + o->shstr + rd32( Sh( o, i ) ); }
static const uint8_t *Sym( const Obj *o, uint32_t i ) { return o->b + o->sym + i * 16; }
static const char    *SymName( const Obj *o, uint32_t i ) { return (const char *)o->b + o->str + rd32( Sym( o, i ) ); }

static int g_verbose, g_quiet, g_ndiff, g_nmatch, g_nskip;
static char g_patchDir[1024];
static const char *g_curUnit; /* the unit of the object being checked */
static char g_tag[256];      /* -U: the unit, printed before each function's line */
static int  g_autoUnit;      /* -U: each object's unit from its path (build/obj/source/x.o: source/x.cpp or .c) */

/* retail symbol indices sorted by name (built once): lookups by name are binary searches, not scans */
static uint32_t *g_rbyName;

static int CmpRSymName( const void *a, const void *b )
{
    int c = strcmp( RSymName( *(const uint32_t *)a ), RSymName( *(const uint32_t *)b ) );
    return c ? c : ( *(const uint32_t *)a > *(const uint32_t *)b ) - ( *(const uint32_t *)a < *(const uint32_t *)b );
}

/* the first index in g_rbyName whose symbol is named `name` (several may share it: file statics), or -1 */
static int RSymFirst( const char *name )
{
    int lo = 0, hi = (int)g_rnsym - 2, hit = -1;
    if ( !g_rbyName )
    {
        uint32_t i;
        g_rbyName = malloc( ( g_rnsym - 1 ) * sizeof *g_rbyName );
        for ( i = 1; i < g_rnsym; i++ ) g_rbyName[i - 1] = i;
        qsort( g_rbyName, g_rnsym - 1, sizeof *g_rbyName, CmpRSymName );
    }
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2, c = strcmp( RSymName( g_rbyName[mid] ), name );
        if ( c < 0 ) lo = mid + 1;
        else { if ( !c ) hit = mid; hi = mid - 1; }
    }
    return hit;
}

/* the object's REL entry at section `shndx` offset `off` (any type); returns its symbol index + 1, or 0 */
static uint32_t ObjRelAt( const Obj *ob, uint32_t shndx, uint32_t off, uint8_t *type )
{
    uint32_t k, j;
    for ( k = 1; k < ob->shnum; k++ )
    {
        const uint8_t *sh = Sh( ob, k );
        if ( rd32( sh + 4 ) != 9 || rd32( sh + 28 ) != shndx ) continue;
        for ( j = 0; j < rd32( sh + 20 ) / 8; j++ )
        {
            const uint8_t *r = ob->b + rd32( sh + 16 ) + j * 8;
            if ( rd32( r ) == off ) { *type = r[4]; return ( rd32( r + 4 ) >> 8 ) + 1; }
        }
    }
    return 0;
}

/* several retail objects can share a name (file statics: three units each have a markPosTbl and markerTbl1..4):
   the one nearest NEAR, the retail address of the object holding the pointer, is the same unit's copy */
static int RSymByNameNear( const char *name, uint32_t near, uint32_t *value )
{
    int k = RSymFirst( name ), found = 0;
    uint32_t best = 0;
    for ( ; k >= 0 && k < (int)g_rnsym - 1 && !strcmp( RSymName( g_rbyName[k] ), name ); k++ )
    {
        uint32_t v = RSymValue( g_rbyName[k] ), d, bd;
        if ( rd16( g_relf + g_rsym + g_rbyName[k] * 16 + 14 ) == 0 ) continue;
        d = v > near ? v - near : near - v; bd = best > near ? best - near : near - best;
        if ( !found || d < bd ) { best = v; found = 1; }
    }
    if ( found ) *value = best;
    return found;
}

/* the retail address an object symbol + addend stands for: a named symbol through retail's symbol of that
   name, a place inside a function's section (a switch's case label) through the function table */
static int RetailAddrOf( const Obj *ob, uint32_t symIdx, int32_t add, uint32_t *addr, uint32_t near )
{
    const uint8_t *s = Sym( ob, symIdx );
    const char *n = SymName( ob, symIdx );
    uint16_t shndx = rd16( s + 14 );
    uint32_t i, v;
    if ( ( s[12] & 0xf ) != 3 && !IsAnonName( n ) )
    {
        if ( !RSymByNameNear( n, near, &v ) ) return 0;
        *addr = v + add;
        return 1;
    }
    add += rd32( s + 4 );
    for ( i = 1; i < ob->nsym; i++ )
    {
        const uint8_t *f = Sym( ob, i );
        Func *fn;
        if ( ( f[12] & 0xf ) != 2 || rd16( f + 14 ) != shndx ) continue; /* STT_FUNC in that section */
        if ( (uint32_t)add < rd32( f + 4 ) || (uint32_t)add >= rd32( f + 4 ) + rd32( f + 8 ) ) continue;
        if ( !( fn = LookupFunc( SymName( ob, i ), g_curUnit ) ) ) return 0;
        *addr = fn->addr + ( add - rd32( f + 4 ) );
        return 1;
    }
    return 0;
}

typedef struct { uint32_t off; uint8_t type; uint32_t sym; } ORel;

/* a pointer to an anonymous target (a string literal): 1 if what it points at, up to its NUL, equals the
   bytes at retail's pointer value (looked up in overlay o, then in main), 0 if they differ, -1 if the
   object's target can't be read */
static int SamePointee( const Obj *ob, uint32_t symIdx, uint32_t add, uint32_t rptr, int o, int alt )
{
    const uint8_t *ts = Sym( ob, symIdx ), *tsec, *a, *b;
    uint32_t at, n;
    if ( rd16( ts + 14 ) == 0 || rd16( ts + 14 ) >= ob->shnum ) return -1;
    tsec = Sh( ob, rd16( ts + 14 ) );
    at = rd32( ts + 4 ) + add;
    if ( rd32( tsec + 4 ) == 8 || at >= rd32( tsec + 20 ) ) return -1;
    a = ob->b + rd32( tsec + 16 ) + at;
    for ( n = 0; at + n < rd32( tsec + 20 ) && a[n] && n < 4096; n++ ) ;
    b = RetailAt( o, rptr, n + 1 );
    if ( !b && alt >= 0 ) b = RetailAt( alt, rptr, n + 1 );
    return b && !memcmp( a, b, n + 1 );
}

/* a function's static local is named `name$N`, N a counter of what the unit compiled before it: the same
   static in retail and in a unit built from fewer or more functions differs only in N, which no source spells */
static int SameStaticLocal( const char *a, const char *b )
{
    const char *da = strrchr( a, '$' ), *db = strrchr( b, '$' );
    if ( !da || !db || da - a != db - b || strncmp( a, b, da - a ) ) return 0;
    if ( !da[1] || !db[1] || strspn( da + 1, "0123456789" ) != strlen( da + 1 ) || strspn( db + 1, "0123456789" ) != strlen( db + 1 ) ) return 0;
    return 1;
}

/* compare referents; returns NULL if equal, else a short reason */
static const char *SameReferent( const Obj *ob, const ORel *orl, int32_t oadd, const RRel *rr, uint32_t rtarget, int o )
{
    const uint8_t *s = Sym( ob, orl->sym );
    const char *on = SymName( ob, orl->sym );
    uint16_t shndx = rd16( s + 14 );
    static char why[600];

    if ( ( s[12] & 0xf ) == 3 ) on = ""; /* STT_SECTION */
    if ( !IsAnonName( on ) )
    {
        const char *rn = RSymName( rr->sym );
        if ( strcmp( on, rn ) && !SameStaticLocal( on, rn ) ) { snprintf( why, sizeof why, "-> %s, retail %s", on, rn ); return why; }
        if ( (uint32_t)( (int32_t)RSymValue( rr->sym ) + oadd ) != rtarget )
        {
            snprintf( why, sizeof why, "-> %s%+d, retail %s%+d", on, oadd, rn, (int)( rtarget - RSymValue( rr->sym ) ) );
            return why;
        }
        return NULL;
    }
    /* anonymous: compare the bytes the reference points at */
    if ( shndx == 0 || shndx >= ob->shnum ) return "anonymous referent with no section";
    {
        const uint8_t *sec = Sh( ob, shndx );
        uint32_t secType = rd32( sec + 4 ), secSize = rd32( sec + 20 );
        uint32_t at = rd32( s + 4 ) + oadd, len = rd32( s + 8 ), k;
        const uint8_t *od, *rd;
        if ( secType == 8 ) /* .bss/.sbss: no content to compare; accept, the data pass checks layout */
            return NULL;
        if ( at >= secSize ) return "referent past its section";
        od = ob->b + rd32( sec + 16 ) + at;
        if ( !len || at - rd32( s + 4 ) >= len ) /* unknown extent: a string, else one doubleword */
        {
            for ( len = 0; at + len < secSize && od[len] && len < 256; len++ ) ;
            len = ( len >= 1 && at + len < secSize ) ? len + 1 : ( secSize - at < 8 ? secSize - at : 8 );
        }
        else
            len -= at - rd32( s + 4 );
        rd = RetailAt( o, rtarget, len );
        if ( !rd ) { snprintf( why, sizeof why, "-> retail %08x outside image", rtarget ); return why; }
        for ( k = 0; k < len; k++ )
        {
            /* a word the object relocates (a switch table's case addresses) is compared by its target */
            uint8_t rtype;
            uint32_t rs = ( ( at + k ) & 3 ) == 0 && k + 4 <= len ? ObjRelAt( ob, shndx, at + k, &rtype ) : 0;
            if ( rs && rtype == R_MIPS_32 )
            {
                uint32_t want;
                int named = RetailAddrOf( ob, rs - 1, (int32_t)rd32( od + k ), &want, rtarget );
                /* a table of string pointers (char *names[] = { "...", ... }) points at anonymous literals */
                if ( named ? want != rd32( rd + k ) : SamePointee( ob, rs - 1, rd32( od + k ), rd32( rd + k ), o, OVL_MAIN ) != 1 )
                {
                    snprintf( why, sizeof why, "-> %s+%d: word %u points elsewhere than retail %08x's (%s)", ShName( ob, shndx ),
                              at, k / 4, rtarget, named ? "named target" : SamePointee( ob, rs - 1, rd32( od + k ), rd32( rd + k ), o, OVL_MAIN ) < 0 ? "target unreadable" : "different bytes" );
                    return why;
                }
                k += 3;
                continue;
            }
            if ( od[k] != rd[k] )
            {
                snprintf( why, sizeof why, "-> %s+%d: %u bytes differ from retail %08x (%s)", ShName( ob, shndx ), at,
                          len, rtarget, RSymName( rr->sym ) );
                return why;
            }
        }
        return NULL;
    }
}

/* the addend of an object HI16/LO16 relocation: paired with the next LO16 of the same symbol (a LO16 with
   the HI16 before it), the two halves combined; returns 0 when it has no partner (the addend is then its
   own half alone) */
static int ObjHiLoAddend( const ORel *rel, int nrel, const ORel *orl, const uint8_t *text, uint32_t ow, int32_t *add, uint32_t *partner )
{
    uint32_t ohi = orl->type == R_MIPS_HI16 ? ow : 0, olo = orl->type == R_MIPS_LO16 ? ow : 0;
    int m, found = 0;
    for ( m = 0; m < nrel; m++ )
    {
        const ORel *p = &rel[m];
        if ( p->sym != orl->sym ) continue;
        if ( orl->type == R_MIPS_HI16 && p->type == R_MIPS_LO16 && p->off > orl->off ) { olo = rd32( text + p->off ); found = 1; if ( partner ) *partner = p->off; break; }
        if ( orl->type == R_MIPS_LO16 && p->type == R_MIPS_HI16 && p->off < orl->off ) { ohi = rd32( text + p->off ); found = 1; if ( partner ) *partner = p->off; }
    }
    *add = (int32_t)( ( ohi & 0xffff ) << 16 ) + (int16_t)( olo & 0xffff );
    return found;
}

/* a HI16 or LO16 word with the address `full` written into its field (HI16 rounded for the signed LO16) */
static uint32_t HiLoField( uint32_t ow, uint8_t type, uint32_t full )
{
    return type == R_MIPS_HI16 ? ( ow & 0xffff0000 ) | ( ( ( full + 0x8000 ) >> 16 ) & 0xffff )
                               : ( ow & 0xffff0000 ) | ( full & 0xffff );
}

/* a word relocated against a symbol the object leaves undefined and retail defines without leaving a
   relocation (linker-generated: __static_init, __exception_table_start__, ...): the word as the linker made
   it, from the retail symbol's value; 0 if the symbol isn't such a one */
static int LinkerWord( const Obj *ob, const ORel *rel, int nrel, const ORel *orl, const uint8_t *text, uint32_t ow,
                       uint32_t *out )
{
    const uint8_t *s = Sym( ob, orl->sym );
    uint32_t v;
    int32_t add;
    int k;
    if ( rd16( s + 14 ) != 0 ) return 0;
    /* only a symbol the linker makes: NOTYPE in retail's table (__static_init, _end, ...), never a function or
       object, whose missing relocation means the words differ. The linker's absolute values (_stack_size)
       sit in the table as undefined with their value set; an undefined one it never set reads 0 or -1 */
    for ( k = RSymFirst( SymName( ob, orl->sym ) ); k >= 0 && k < (int)g_rnsym - 1 && !strcmp( RSymName( g_rbyName[k] ), SymName( ob, orl->sym ) ); k++ )
    {
        const uint8_t *rs = g_relf + g_rsym + g_rbyName[k] * 16;
        if ( ( rs[12] & 0xf ) == 0
             && ( rd16( rs + 14 ) != 0 || ( rd32( rs + 4 ) != 0 && rd32( rs + 4 ) != 0xffffffff ) ) ) break;
    }
    if ( k < 0 || k >= (int)g_rnsym - 1 || strcmp( RSymName( g_rbyName[k] ), SymName( ob, orl->sym ) ) ) return 0;
    v = RSymValue( g_rbyName[k] );
    switch ( orl->type )
    {
    case R_MIPS_32:
        *out = v + ow;
        return 1;
    case R_MIPS_HI16:
    case R_MIPS_LO16:
        if ( !ObjHiLoAddend( rel, nrel, orl, text, ow, &add, NULL ) ) return 0;
        *out = HiLoField( ow, orl->type, v + add );
        return 1;
    }
    return 0;
}

/* a retail symbol that is undefined with value 0 in its own table and named like a VU1 microprogram (mc_DrawTri,
   mc0_CheckBoundingBox, mc03b_DrawModel, ...): the linker leaves it to the VU loader */
static int IsVuLabel( uint32_t rsym )
{
    const uint8_t *rs = g_relf + g_rsym + rsym * 16;
    const char *n = RSymName( rsym );
    return rd16( rs + 14 ) == 0 && rd32( rs + 4 ) == 0 && ( rs[12] & 0xf ) == 0 && n[0] == 'm' && n[1] == 'c' &&
           ( n[2] == '_' || ( n[2] >= '0' && n[2] <= '9' ) );
}

/* what an instruction is apart from where it sits: a branch without its offset, a relocated word (type, else -1)
   without its field but with the name it refers to, minus the counters a compile numbers by itself (@123, name$123) */
static uint64_t WordKey( uint32_t w, int type, const char *name )
{
    uint32_t op = w >> 26;
    uint64_t h = 1469598103934665603ull;
    if ( type == R_MIPS_32 ) w = 0;
    else if ( type == R_MIPS_26 ) w &= 0xfc000000;
    else if ( type >= 0 || op == 1 || ( op >= 4 && op <= 7 ) || ( op >= 20 && op <= 23 ) || ( op == 17 && ( w >> 21 & 31 ) == 8 ) )
        w &= 0xffff0000;
    h = ( h ^ w ) * 1099511628211ull;
    h = ( h ^ (uint32_t)type ) * 1099511628211ull;
    for ( ; type >= 0 && *name; name++ )
    {
        h = ( h ^ (uint8_t)*name ) * 1099511628211ull;
        if ( *name == '@' || *name == '$' ) name += strspn( name + 1, "0123456789" );
    }
    return h;
}

/* the words of the longer side left over when the longest common run of keys is paired */
static int Unpaired( const uint64_t *a, int na, const uint64_t *b, int nb )
{
    int *run = calloc( nb + 1, sizeof *run ), i, j, common;
    for ( i = 0; i < na; i++ )
    {
        int diag = 0; /* the row before, one column back */
        for ( j = 1; j <= nb; j++ )
        {
            int up = run[j];
            if ( a[i] == b[j - 1] ) run[j] = diag + 1;
            else if ( run[j - 1] > up ) run[j] = run[j - 1];
            diag = up;
        }
    }
    common = run[nb];
    free( run );
    return ( na > nb ? na : nb ) - common;
}

static void CheckFunc( const Obj *ob, uint32_t symIdx, const char *objUnit )
{
    const uint8_t *s = Sym( ob, symIdx );
    const char *name = SymName( ob, symIdx );
    uint16_t shndx = rd16( s + 14 );
    uint32_t value = rd32( s + 4 ), size = rd32( s + 8 );
    Func *fn = LookupFunc( name, objUnit );
    const uint8_t *text;
    ORel *rel = NULL;
    int nrel = 0, bad = 0;
    uint32_t i, k, nwords;
    uint8_t *built;
    const uint8_t *ret;
    char ( *lines )[160] = NULL; /* -v: one line per word */
    int nl = 0;
    uint64_t *okey, *rkey;       /* each side's words by content, for the unpaired count */
    int sameKey = 0;             /* words that differ in place though their keys agree: a referent, a branch target */

    if ( g_onlySym && strcmp( name, g_onlySym ) ) return;
    /* another file's function in the object of a group */
    if ( !fn && objUnit && GroupUnit( name, objUnit ) ) return;
    if ( !fn ) { if ( !g_quiet ) printf( "%s%sSKIP  %s (not in function table%s)\n", g_tag, g_tag[0] ? "\t" : "", name, objUnit ? " for this unit" : "" ); g_nskip++; return; }
    ret = RetailAt( fn->ovl, fn->addr, fn->size );
    if ( !ret ) die( "function outside retail image", name );
    text = ob->b + rd32( Sh( ob, shndx ) + 16 ) + value;

    /* this function's relocations */
    for ( k = 1; k < ob->shnum; k++ )
    {
        const uint8_t *sh = Sh( ob, k );
        uint32_t j, cnt;
        if ( rd32( sh + 4 ) != 9 || rd32( sh + 28 ) != shndx ) continue; /* SHT_REL against our section */
        cnt = rd32( sh + 20 ) / 8;
        for ( j = 0; j < cnt; j++ )
        {
            const uint8_t *r = ob->b + rd32( sh + 16 ) + j * 8;
            uint32_t off = rd32( r );
            if ( off < value || off >= value + size ) continue;
            rel = realloc( rel, ( nrel + 1 ) * sizeof( ORel ) );
            rel[nrel].off = off - value; rel[nrel].type = r[4]; rel[nrel].sym = rd32( r + 4 ) >> 8;
            nrel++;
        }
    }

    nwords = ( size > fn->size ? size : fn->size ) / 4;
    built = calloc( 1, nwords * 4 + 4 );
    if ( g_verbose ) lines = calloc( nwords + 1, sizeof *lines );
    okey = calloc( nwords + 1, sizeof *okey );
    rkey = calloc( nwords + 1, sizeof *rkey );
    memcpy( built, text, size );
    if ( size != fn->size ) bad++;

    for ( i = 0; i < nwords; i++ )
    {
        uint32_t addr = fn->addr + i * 4;
        uint32_t ow = i * 4 < size ? rd32( text + i * 4 ) : 0, rw = i * 4 < fn->size ? rd32( ret + i * 4 ) : 0;
        ORel *orl = NULL;
        RRel *rr;
        const char *why = NULL;
        uint32_t mask = 0xffffffff, final0 = 0;
        int ok;
        for ( k = 0; k < (uint32_t)nrel; k++ ) if ( rel[k].off == i * 4 ) { orl = &rel[k]; break; }
        rr = FindRRel( fn->ovl, addr, orl ? orl->type : 0 );
        if ( rr && ( rr->addr != addr ) ) rr = NULL;

        if ( i * 4 >= size || i * 4 >= fn->size ) ok = 0, why = "size";
        else if ( !orl && !rr ) ok = ow == rw;
        else if ( orl && !rr && LinkerWord( ob, rel, nrel, orl, text, ow, &final0 ) )
        {
            /* the retail linker resolved a linker-defined symbol (__static_init, ...) and left no relocation:
               the word, relocated with that symbol's retail value, must equal retail's */
            ok = final0 == rw;
            if ( ok ) wr32( built + i * 4, final0 );
            else why = "linker-defined symbol: rebuilt word differs";
        }
        else if ( !orl || !rr ) { ok = 0; why = orl ? "relocated here only" : "retail relocates this word"; }
        else if ( orl->type != rr->type ) { ok = 0; why = "relocation type differs"; }
        else
        {
            int32_t oadd = 0;
            uint32_t rtarget = 0, final = ow;
            switch ( orl->type )
            {
            case R_MIPS_26:
                mask = 0xfc000000;
                oadd = (int32_t)( ( ow & 0x3ffffff ) << 2 );
                rtarget = ( ( rw & 0x3ffffff ) << 2 ) | ( addr & 0xf0000000 );
                final = ( ow & mask ) | ( ( ( RSymValue( rr->sym ) + oadd ) >> 2 ) & 0x3ffffff );
                break;
            case R_MIPS_GPREL16:
                mask = 0xffff0000;
                oadd = (int16_t)( ow & 0xffff );
                rtarget = g_gp + (int16_t)( rw & 0xffff );
                final = ( ow & mask ) | ( ( RSymValue( rr->sym ) + oadd - g_gp ) & 0xffff );
                break;
            case R_MIPS_HI16:
            case R_MIPS_LO16:
            {
                /* pair HI16 with the next LO16 of the same symbol (and LO16 with its HI16) on both sides */
                uint32_t rhi = 0, rlo = 0, m;
                int found;
                mask = 0xffff0000;
                {
                    uint32_t po = 0;
                    found = 0;
                    if ( ObjHiLoAddend( rel, nrel, orl, text, ow, &oadd, &po ) )
                    {
                        /* retail: first the partner at the same place as the object's (one lui can serve several
                           LO16s of a symbol at different offsets; both sides must pair the same two words) */
                        uint32_t a2 = addr + ( po - orl->off );
                        RRel *q = FindRRel( fn->ovl, a2, orl->type == R_MIPS_HI16 ? R_MIPS_LO16 : R_MIPS_HI16 );
                        const uint8_t *w = RetailAt( fn->ovl, a2, 4 );
                        if ( q && q->addr == a2 && q->sym == rr->sym && q->type != orl->type && w )
                        {
                            if ( orl->type == R_MIPS_HI16 ) { rhi = rw; rlo = rd32( w ); }
                            else { rhi = rd32( w ); rlo = rw; }
                            found = 1;
                        }
                    }
                }
                /* else the same pairing over its own relocations, by symbol, anywhere in the function
                   (a lui can be scheduled far from its addiu, and one lui can serve several) */
                for ( m = 0; !found && ( orl->type == R_MIPS_HI16 ? addr + m * 4 < fn->addr + fn->size : addr >= fn->addr + m * 4 ); m++ )
                {
                    uint32_t a2 = orl->type == R_MIPS_HI16 ? addr + m * 4 : addr - m * 4;
                    RRel *q = FindRRel( fn->ovl, a2, orl->type == R_MIPS_HI16 ? R_MIPS_LO16 : R_MIPS_HI16 );
                    const uint8_t *w = RetailAt( fn->ovl, a2, 4 );
                    if ( q && q->addr == a2 && q->sym == rr->sym && q->type != orl->type && w )
                    {
                        if ( orl->type == R_MIPS_HI16 ) { rhi = rw; rlo = rd32( w ); }
                        else { rhi = rd32( w ); rlo = rw; }
                        found = 1;
                    }
                }
                rtarget = ( ( rhi & 0xffff ) << 16 ) + (int16_t)( rlo & 0xffff );
                /* a VU1 microprogram label (mc_*, undefined in retail's table too): the offset into the program
                   is a VU address the loader fixes up, which no source spells; take retail's addend */
                if ( found && IsVuLabel( rr->sym ) ) oadd = (int32_t)rtarget;
                final = HiLoField( ow, orl->type, RSymValue( rr->sym ) + oadd );
                if ( !found ) { why = "unpaired retail HI16/LO16"; }
                break;
            }
            case R_MIPS_32:
                mask = 0;
                oadd = (int32_t)ow;
                rtarget = rw;
                final = RSymValue( rr->sym ) + oadd;
                break;
            default:
                why = "unsupported relocation type";
            }
            ok = !why && ( ow & mask ) == ( rw & mask );
            if ( ok )
            {
                why = SameReferent( ob, orl, oadd, rr, rtarget, fn->ovl );
                if ( why ) ok = 0;
                else
                {
                    /* named targets were rebuilt from the symbol; anonymous ones take retail's address,
                       which SameReferent has just shown holds the same bytes */
                    if ( IsAnonName( SymName( ob, orl->sym ) ) || ( Sym( ob, orl->sym )[12] & 0xf ) == 3 ) final = rw;
                    wr32( built + i * 4, final );
                    if ( final != rw ) { ok = 0; why = "rebuilt word differs"; }
                }
            }
            else if ( !why )
                why = "instruction differs";
        }
        okey[i] = WordKey( ow, orl ? orl->type : -1, orl ? SymName( ob, orl->sym ) : "" );
        rkey[i] = WordKey( rw, rr ? rr->type : -1, rr ? RSymName( rr->sym ) : "" );
        if ( !ok ) { bad++; sameKey += okey[i] == rkey[i]; }
        if ( lines )
            snprintf( lines[nl++], 160, "%4x %c %08x | %08x %s%s%s", i * 4, ok ? ' ' : '*', rw, ow,
                      orl ? SymName( ob, orl->sym ) : "", why ? "  " : "", why ? why : "" );
    }

    if ( !bad )
    {
        g_nmatch++;
        if ( !g_quiet ) printf( "%s%sMATCH %s\n", g_tag, g_tag[0] ? "\t" : "", name );
        if ( g_patchDir[0] && g_ovl[fn->ovl].patch )
        {
            memcpy( g_ovl[fn->ovl].patch + ( fn->addr - g_ovl[fn->ovl].base ), built, fn->size );
            memset( g_ovl[fn->ovl].mask + ( fn->addr - g_ovl[fn->ovl].base ), 1, fn->size );
        }
    }
    else
    {
        /* never 0: what is left when everything pairs is a referent, a literal or a branch target */
        int un = Unpaired( rkey, fn->size / 4, okey, size / 4 ) + ( size == fn->size ? sameKey : 0 );
        if ( un < 1 ) un = 1;
        g_ndiff++;
        printf( "%s%sDIFF  %s  %d of %u words", g_tag, g_tag[0] ? "\t" : "", name, bad, nwords );
        if ( size != fn->size ) printf( "  (size differs%s", un < bad ? "" : ")" );
        if ( un < bad ) printf( "%s%d unpaired)", size != fn->size ? ", " : "  (", un );
        printf( "\n" );
        if ( g_verbose ) for ( k = 0; k < (uint32_t)nl; k++ ) printf( "    %s\n", lines[k] );
    }
    free( okey );
    free( rkey );
    free( built );
    free( rel );
    free( lines );
}

/* -d: a data object the object defines against retail's object of the same name. Every byte must equal
   retail's, except words the object relocates, which must point where retail's word points. A file static
   (several retail copies of one name) passes if one copy agrees. */
static int g_data, g_dmatch, g_ddiff;

/* -d: every global data object defined so far, to catch one name defined by two units (a link error) */
typedef struct { char name[256]; char obj[256]; } GDef;
static GDef *g_gdef;
static int g_ngdef, g_ndup;

static void NoteGlobal( const char *name, const char *obj )
{
    int i;
    for ( i = 0; i < g_ngdef; i++ )
        if ( !strcmp( g_gdef[i].name, name ) )
        {
            if ( strcmp( g_gdef[i].obj, obj ) )
            {
                printf( "DATA DUP   %s  defined in %s and %s\n", name, g_gdef[i].obj, obj );
                g_ndup++;
            }
            return;
        }
    g_gdef = realloc( g_gdef, ( g_ngdef + 1 ) * sizeof *g_gdef );
    snprintf( g_gdef[g_ngdef].name, sizeof g_gdef[g_ngdef].name, "%s", name );
    snprintf( g_gdef[g_ngdef].obj, sizeof g_gdef[g_ngdef].obj, "%s", obj );
    g_ngdef++;
}

/* an object's unit without its extension, from its path (build/obj/source/area03.o, build/parked/source/area03.o:
   source/area03); 0 if the path isn't under an obj/ or parked/ directory */
static int ObjStem( const char *objPath, char *u, size_t cap )
{
    const char *p = strstr( objPath, "obj/" ), *q = strstr( objPath, "parked/" );
    size_t n;
    if ( !p && !q ) return 0;
    snprintf( u, cap, "%s", p ? p + 4 : q + 7 );
    n = strlen( u );
    if ( n < 2 || strcmp( u + n - 2, ".o" ) ) return 0;
    u[n - 2] = 0;
    return 1;
}

/* -U: the object's unit as the function table names it: src/STEM.c or src/STEM.CPP (source/sndSYS.CPP) when that
 * file exists, else STEM.cpp */
static int ObjUnit( const char *root, const char *objPath, char *unit, size_t cap )
{
    static const char *ext[] = { "c", "CPP" };
    char stem[256], path[1024];
    FILE *f;
    size_t i;
    if ( !ObjStem( objPath, stem, sizeof stem ) ) return 0;
    for ( i = 0; i < sizeof ext / sizeof *ext; i++ )
    {
        snprintf( path, sizeof path, "%s/src/%s.%s", root, stem, ext[i] );
        if ( ( f = fopen( path, "r" ) ) ) { fclose( f ); snprintf( unit, cap, "%s.%s", stem, ext[i] ); return 1; }
    }
    snprintf( unit, cap, "%s.cpp", stem );
    return 1;
}

/* the overlay an object's unit belongs to, or -1 */
static int UnitOvl( const char *objPath )
{
    char u[256];
    int i;
    if ( !ObjStem( objPath, u, sizeof u ) ) return -1;
    for ( i = 0; i < g_nfn; i++ )
        if ( !strncmp( g_fn[i].unit, u, strlen( u ) ) && g_fn[i].unit[strlen( u )] == '.' ) return g_fn[i].ovl;
    return -1;
}

static void CheckData( const Obj *ob, uint32_t symIdx, int unitOvl )
{
    const uint8_t *s = Sym( ob, symIdx );
    const char *name = SymName( ob, symIdx );
    uint16_t shndx = rd16( s + 14 );
    const uint8_t *sec = Sh( ob, shndx );
    uint32_t value = rd32( s + 4 ), size = rd32( s + 8 ), i, k;
    const uint8_t *od;
    char why[256] = "no retail object of this name";
    int ncand = 0;

    if ( g_onlySym && strcmp( name, g_onlySym ) ) return;
    int bss = rd32( sec + 4 ) == 8; /* no content: name and size, and retail's must be zero where it has bytes */
    od = bss ? NULL : ob->b + rd32( sec + 16 ) + value;
    /* retail objects of this name; a static local (`name$N`) by name up to its counter, as SameReferent */
    uint32_t cand[64];
    int nc = 0;
    for ( int c = RSymFirst( name ); c >= 0 && c < (int)g_rnsym - 1 && !strcmp( RSymName( g_rbyName[c] ), name ) && nc < 64; c++ )
        cand[nc++] = g_rbyName[c];
    if ( !nc && strchr( name, '$' ) )
        for ( i = 1; i < g_rnsym && nc < 64; i++ )
            if ( SameStaticLocal( RSymName( i ), name ) ) cand[nc++] = i;
    for ( int c = 0; c < nc; c++ )
    {
        const uint8_t *r = g_relf + g_rsym + ( i = cand[c] ) * 16;
        uint32_t raddr = rd32( r + 4 ), rsize = rd32( r + 8 );
        int o, ovl = -1;
        const uint8_t *rd;
        if ( ( r[12] & 0xf ) != 1 ) continue; /* STT_OBJECT */
        for ( o = 0; o < NUM_OVL; o++ ) if ( g_ovl[o].shndx == rd16( r + 14 ) ) ovl = o;
        if ( ovl < 0 ) continue;
        ncand++;
        if ( rsize != size ) { snprintf( why, sizeof why, "size %u, retail %u", size, rsize ); continue; }
        if ( bss )
        {
            if ( ( rd = RetailAt( ovl, raddr, size ) ) )
                for ( k = 0; k < size && !rd[k]; k++ ) {}
            else k = size;
            if ( k < size ) { snprintf( why, sizeof why, "uninitialized, retail +%u is %02x", k, rd[k] ); continue; }
            g_dmatch++; if ( !g_quiet ) printf( "DATA MATCH %s\n", name );
            return;
        }
        if ( !( rd = RetailAt( ovl, raddr, size ) ) ) { snprintf( why, sizeof why, "retail %08x outside image", raddr ); continue; }
        for ( k = 0; k < size; k++ )
        {
            uint8_t rtype;
            uint32_t rs = ( k & 3 ) == 0 && k + 4 <= size ? ObjRelAt( ob, shndx, value + k, &rtype ) : 0;
            if ( rs && rtype == R_MIPS_32 )
            {
                uint32_t want;
                if ( !RetailAddrOf( ob, rs - 1, (int32_t)rd32( od + k ), &want, raddr ) )
                {
                    /* an anonymous target (a string literal): compare what it points at by content; the target
                       may sit in the unit's overlay while the object itself is in main's small data */
                    int same = SamePointee( ob, rs - 1, rd32( od + k ), rd32( rd + k ), unitOvl >= 0 ? unitOvl : ovl, ovl );
                    /* a file static this unit never uses has no retail copy of its own: the copies left are other
                       units', and their strings sit in those units' overlays */
                    for ( o = 0; same == 0 && ( r[12] >> 4 ) == 0 && o < NUM_OVL; o++ )
                        same = SamePointee( ob, rs - 1, rd32( od + k ), rd32( rd + k ), o, -1 );
                    if ( same < 0 ) { snprintf( why, sizeof why, "+%u: pointer with no resolvable target", k ); break; }
                    if ( !same ) { snprintf( why, sizeof why, "+%u: points at different bytes (retail %08x)", k, rd32( rd + k ) ); break; }
                }
                else if ( want != rd32( rd + k ) ) { snprintf( why, sizeof why, "+%u: points elsewhere than retail", k ); break; }
                k += 3;
                continue;
            }
            if ( od[k] != rd[k] ) { snprintf( why, sizeof why, "+%u: %02x, retail %02x (at %08x)", k, od[k], rd[k], raddr + k ); break; }
        }
        if ( k >= size ) { g_dmatch++; if ( !g_quiet ) printf( "DATA MATCH %s\n", name ); return; }
    }
    g_ddiff++;
    printf( "DATA DIFF  %s  %s%s\n", name, why, ncand > 1 ? " (no retail copy agrees)" : "" );
}

static void CheckObj( const char *path, const char *unit )
{
    Obj ob;
    long size;
    uint32_t i;
    memset( &ob, 0, sizeof ob );
    ob.b = Slurp( path, &size );
    if ( !ob.b || memcmp( ob.b, "\177ELF", 4 ) ) die( "not an ELF object", path );
    g_curUnit = unit;
    g_curOvl = UnitOvl( path );
    ob.shoff = rd32( ob.b + 0x20 ); ob.shnum = rd16( ob.b + 0x30 );
    ob.shstr = rd32( Sh( &ob, rd16( ob.b + 0x32 ) ) + 16 );
    for ( i = 0; i < ob.shnum; i++ )
        if ( rd32( Sh( &ob, i ) + 4 ) == 2 ) /* SHT_SYMTAB */
        {
            ob.sym = rd32( Sh( &ob, i ) + 16 ); ob.nsym = rd32( Sh( &ob, i ) + 20 ) / 16;
            ob.str = rd32( Sh( &ob, rd32( Sh( &ob, i ) + 24 ) ) + 16 );
        }
    for ( i = 0; i < ob.nsym; i++ )
    {
        const uint8_t *s = Sym( &ob, i );
        if ( !g_data && ( s[12] & 0xf ) == 2 && rd16( s + 14 ) && rd16( s + 14 ) < 0xff00 ) /* defined STT_FUNC */
        {
            const char *u = g_autoUnit && unit ? GroupUnit( SymName( &ob, i ), unit ) : NULL;
            if ( g_autoUnit && unit ) snprintf( g_tag, sizeof g_tag, "%s", u ? u : unit );
            CheckFunc( &ob, i, u ? u : unit );
        }
        else if ( g_data && ( s[12] & 0xf ) == 1 && rd16( s + 14 ) && rd16( s + 14 ) < 0xff00 && rd32( s + 8 ) &&
                  !IsAnonName( SymName( &ob, i ) ) ) /* a named, defined STT_OBJECT */
        {
            CheckData( &ob, i, UnitOvl( path ) );
            if ( ( s[12] >> 4 ) == 1 ) NoteGlobal( SymName( &ob, i ), path ); /* STB_GLOBAL */
        }
    }
    free( ob.b );
}

int main( int argc, char **argv )
{
    const char *root = getenv( "DECOMP_ROOT" );
    char path[1024], self[1024];
    int i, o;
    if ( !root )
    {
        /* the repository is two levels above this binary (tools/build/fcheck) */
        ssize_t n = readlink( "/proc/self/exe", self, sizeof self - 1 );
        char *s;
        if ( n <= 0 ) die( "cannot locate repository; set DECOMP_ROOT", NULL );
        self[n] = 0;
        for ( int up = 0; up < 3 && ( s = strrchr( self, '/' ) ); up++ ) *s = 0;
        root = self;
    }
    for ( i = 1; i < argc && argv[i][0] == '-'; i++ )
    {
        if ( !strcmp( argv[i], "-v" ) ) g_verbose = 1;
        else if ( !strcmp( argv[i], "-q" ) ) g_quiet = 1;
        else if ( !strcmp( argv[i], "-d" ) ) g_data = 1;
        else if ( !strcmp( argv[i], "-U" ) ) g_autoUnit = 1;
        else if ( !strcmp( argv[i], "-u" ) && i + 1 < argc ) g_onlyUnit = argv[++i];
        else if ( !strcmp( argv[i], "-s" ) && i + 1 < argc ) g_onlySym = argv[++i];
        else if ( !strcmp( argv[i], "-p" ) && i + 1 < argc ) snprintf( g_patchDir, sizeof g_patchDir, "%s", argv[++i] );
        else die( "unknown option", argv[i] );
    }
    if ( i >= argc ) { fprintf( stderr, "usage: fcheck [-v] [-q] [-d] [-U | -u UNIT] [-s SYM] [-p DIR] OBJ...\n" ); return 2; }
    snprintf( path, sizeof path, "%s/iso", root );
    LoadRetail( path );
    snprintf( path, sizeof path, "%s/config/functions.tsv", root );
    LoadTable( path );
    snprintf( path, sizeof path, "%s/config/groups.tsv", root );
    LoadGroups( path );
    if ( g_patchDir[0] )
        for ( o = 0; o < NUM_OVL; o++ )
        {
            FILE *f;
            /* start from the image as written so far by earlier runs, else zeroes: never from retail */
            g_ovl[o].patch = calloc( 1, g_ovl[o].size );
            g_ovl[o].mask = calloc( 1, g_ovl[o].size );
            snprintf( path, sizeof path, "%s/%s.bin", g_patchDir, g_ovlName[o] );
            if ( ( f = fopen( path, "rb" ) ) ) { if ( fread( g_ovl[o].patch, 1, g_ovl[o].size, f ) ) {} fclose( f ); }
            snprintf( path, sizeof path, "%s/%s.mask", g_patchDir, g_ovlName[o] );
            if ( ( f = fopen( path, "rb" ) ) ) { if ( fread( g_ovl[o].mask, 1, g_ovl[o].size, f ) ) {} fclose( f ); }
        }
    for ( ; i < argc; i++ )
    {
        char unit[256];
        if ( g_autoUnit && ObjUnit( root, argv[i], unit, sizeof unit ) )
        {
            snprintf( g_tag, sizeof g_tag, "%s", unit );
            CheckObj( argv[i], unit );
        }
        else CheckObj( argv[i], g_onlyUnit );
    }
    if ( g_patchDir[0] )
        for ( o = 0; o < NUM_OVL; o++ )
        {
            FILE *f;
            snprintf( path, sizeof path, "%s/%s.bin", g_patchDir, g_ovlName[o] );
            if ( !( f = fopen( path, "wb" ) ) || fwrite( g_ovl[o].patch, 1, g_ovl[o].size, f ) != g_ovl[o].size ) die( "cannot write", path );
            fclose( f );
            snprintf( path, sizeof path, "%s/%s.mask", g_patchDir, g_ovlName[o] );
            if ( !( f = fopen( path, "wb" ) ) || fwrite( g_ovl[o].mask, 1, g_ovl[o].size, f ) != g_ovl[o].size ) die( "cannot write", path );
            fclose( f );
        }
    if ( !g_data && ( !g_quiet || g_ndiff ) ) printf( "%d match, %d differ, %d skipped\n", g_nmatch, g_ndiff, g_nskip );
    if ( g_data ) printf( "data: %d match, %d differ, %d defined twice\n", g_dmatch, g_ddiff, g_ndup );
    return g_ndiff || g_ddiff || g_ndup ? 1 : 0;
}

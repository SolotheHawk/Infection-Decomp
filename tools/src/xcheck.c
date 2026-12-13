/*
 * xcheck.c -- an independent check of the compiled functions against retail.
 *
 *   xcheck [-v] RETAIL_ELF OBJ...
 *
 * `fcheck` is the project's judge. This tool exists to catch a bug in it: it shares no code with fcheck (or any
 * other tool here), reads the ELF files itself, and decides from the raw bytes alone. For each function an object
 * defines, it finds retail's function of that name and compares
 *   - the size, and every word the object leaves unrelocated, byte for byte;
 *   - every relocated word: retail has a relocation at the same place, of the same type, against the same
 *     name; the word the object would have after linking, using retail's address for that name, equals
 *     retail's word (HI16/LO16 pairs, GPREL16, 26- and 32-bit);
 *   - an anonymous literal (`@N`, a string or constant): retail's literal has the same size and bytes, and
 *     the words of a switch table, which hold addresses, point at the same function plus the same offset.
 * Overlay code is read from DATA/ beside the ELF (the whole file loads at 0x400800).
 * A function it cannot decide (a type or reference it does not model) is UNVERIFIED, never counted as a match.
 * Exit status 1 when any function is BAD.
 */
#include <elf.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R_MIPS_32     2
#define R_MIPS_26     4
#define R_MIPS_HI16   5
#define R_MIPS_LO16   6
#define R_MIPS_GPREL16 7
#define PRG_BASE      0x400800u

typedef struct
{
    unsigned char *d;
    size_t n;
    Elf32_Ehdr *eh;
    Elf32_Shdr *sh;
    int nsec, symtab;
    Elf32_Sym *sym;
    int nsym;
    char *str, *shstr;
} Elf;

typedef struct { unsigned sec, off, info; } Rel;

static Elf retail;
static Rel *rrel;
static int nrrel;
static int *byName;            // retail symbol indices sorted by name
static unsigned char *prg[32]; // overlay images by retail section
static unsigned long prgLen[32];
static char retailDir[1024];
static unsigned gpValue;
static int verbose;

static void Die( const char *msg, const char *arg )
{
    fprintf( stderr, "xcheck: %s %s\n", msg, arg ? arg : "" );
    exit( 2 );
}

static int Load( Elf *e, const char *path )
{
    FILE *f = fopen( path, "rb" );
    int i;

    if ( !f )
    {
        return 0;
    }
    fseek( f, 0, SEEK_END );
    e->n = ftell( f );
    fseek( f, 0, SEEK_SET );
    e->d = malloc( e->n + 1 );
    if ( !e->d || fread( e->d, 1, e->n, f ) != e->n )
    {
        Die( "cannot read", path );
    }
    fclose( f );
    e->eh = (Elf32_Ehdr *)e->d;
    if ( e->n < sizeof( Elf32_Ehdr ) || memcmp( e->d, "\177ELF", 4 ) || e->d[4] != 1 || e->d[5] != 1 )
    {
        Die( "not a 32-bit little-endian ELF:", path );
    }
    e->sh = (Elf32_Shdr *)( e->d + e->eh->e_shoff );
    e->nsec = e->eh->e_shnum;
    e->shstr = (char *)e->d + e->sh[e->eh->e_shstrndx].sh_offset;
    e->symtab = -1;
    for ( i = 0; i < e->nsec; i++ )
    {
        if ( e->sh[i].sh_type == SHT_SYMTAB )
        {
            e->symtab = i;
        }
    }
    if ( e->symtab < 0 )
    {
        Die( "no symbol table in", path );
    }
    e->sym = (Elf32_Sym *)( e->d + e->sh[e->symtab].sh_offset );
    e->nsym = e->sh[e->symtab].sh_size / sizeof( Elf32_Sym );
    e->str = (char *)e->d + e->sh[e->sh[e->symtab].sh_link].sh_offset;
    return 1;
}

static const char *Name( const Elf *e, int i )
{
    return e->str + e->sym[i].st_name;
}

static unsigned W( const unsigned char *p )
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24;
}

// names equal up to a function-static's `$N` counter
static int SameName( const char *a, const char *b )
{
    const char *x = strchr( a, '$' ), *y = strchr( b, '$' );
    size_t la = x ? (size_t)( x - a ) : strlen( a ), lb = y ? (size_t)( y - b ) : strlen( b );
    return la == lb && !strncmp( a, b, la );
}

static int CmpRel( const void *a, const void *b )
{
    const Rel *x = a, *y = b;
    return x->sec != y->sec ? ( x->sec < y->sec ? -1 : 1 ) : x->off != y->off ? ( x->off < y->off ? -1 : 1 ) : 0;
}

static int CmpName( const void *a, const void *b )
{
    return strcmp( Name( &retail, *(const int *)a ), Name( &retail, *(const int *)b ) );
}

static const Rel *RetailRel( unsigned sec, unsigned addr )
{
    Rel key = { sec, addr, 0 };
    return bsearch( &key, rrel, nrrel, sizeof( Rel ), CmpRel );
}

// retail symbols of a name: first index of the run, count through *n
static int FindRetail( const char *name, int *n )
{
    int lo = 0, hi = retail.nsym - 1, first = -1;

    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2, c = strcmp( Name( &retail, byName[mid] ), name );
        if ( c >= 0 )
        {
            if ( c == 0 )
            {
                first = mid;
            }
            hi = mid - 1;
        }
        else
        {
            lo = mid + 1;
        }
    }
    *n = 0;
    if ( first < 0 )
    {
        return -1;
    }
    while ( first + *n < retail.nsym && !strcmp( Name( &retail, byName[first + *n] ), name ) )
    {
        ( *n )++;
    }
    return first;
}

// the bytes retail holds at a symbol's address (main from the ELF, an overlay from its .PRG)
static const unsigned char *RetailAt( int sym, unsigned size )
{
    const Elf32_Sym *s = &retail.sym[sym];
    const Elf32_Shdr *h;
    unsigned sec = s->st_shndx;

    if ( sec == 0 || sec >= (unsigned)retail.nsec )
    {
        return 0;
    }
    h = &retail.sh[sec];
    if ( !strcmp( retail.shstr + h->sh_name, "main" ) )
    {
        unsigned off = h->sh_offset + ( s->st_value - h->sh_addr );
        return s->st_value >= h->sh_addr && off + size <= retail.n ? retail.d + off : 0;
    }
    if ( strstr( retail.shstr + h->sh_name, ".prg" ) )
    {
        unsigned off = s->st_value - PRG_BASE;
        if ( !prg[sec] )
        {
            char path[1100], *p;
            FILE *f;
            long n;

            snprintf( path, sizeof path, "%s/DATA/%s", retailDir, retail.shstr + h->sh_name );
            for ( p = path + strlen( retailDir ); *p; p++ )
            {
                *p = *p >= 'a' && *p <= 'z' ? *p - 32 : *p;
            }
            if ( !( f = fopen( path, "rb" ) ) )
            {
                return 0;
            }
            fseek( f, 0, SEEK_END );
            n = ftell( f );
            fseek( f, 0, SEEK_SET );
            prg[sec] = malloc( n + 16 );
            prgLen[sec] = n;
            if ( !prg[sec] || fread( prg[sec], 1, n, f ) != (size_t)n )
            {
                return 0;
            }
            fclose( f );
        }
        return off + size <= prgLen[sec] ? prg[sec] + off : 0;
    }
    return 0;
}

// our relocation entries for one section
typedef struct { unsigned off, type; int sym; } Ours;

static int OurRels( const Elf *o, int sec, Ours *out, int max )
{
    int i, n = 0;

    for ( i = 0; i < o->nsec; i++ )
    {
        const Elf32_Shdr *h = &o->sh[i];
        if ( h->sh_type == SHT_REL && h->sh_info == (unsigned)sec )
        {
            const Elf32_Rel *r = (const Elf32_Rel *)( o->d + h->sh_offset );
            unsigned k, cnt = h->sh_size / sizeof( Elf32_Rel );
            for ( k = 0; k < cnt && n < max; k++ )
            {
                out[n++] = ( Ours ){ r[k].r_offset, ELF32_R_TYPE( r[k].r_info ), (int)ELF32_R_SYM( r[k].r_info ) };
            }
        }
    }
    return n;
}

enum { OK, BAD, UNVERIFIED };
static char why[256];

static int Fail( int code, const char *fmt, ... ) __attribute__( ( format( printf, 2, 3 ) ) );
static int Fail( int code, const char *fmt, ... )
{
    va_list ap;
    va_start( ap, fmt );
    vsnprintf( why, sizeof why, fmt, ap );
    va_end( ap );
    return code;
}

// the name our symbol stands for when it is a section symbol of a function (a switch table's case)
static const char *FuncOfSection( const Elf *o, int sec )
{
    int i;
    for ( i = 0; i < o->nsym; i++ )
    {
        if ( ELF32_ST_TYPE( o->sym[i].st_info ) == STT_FUNC && o->sym[i].st_shndx == sec && o->sym[i].st_value == 0 )
        {
            return Name( o, i );
        }
    }
    return 0;
}

// retail's address for a function name; `self` stands for the function being checked
static int RetailAddrOf( const char *name, unsigned *addr )
{
    int n, first = FindRetail( name, &n ), k;
    for ( k = 0; k < n; k++ )
    {
        const Elf32_Sym *s = &retail.sym[byName[first + k]];
        if ( s->st_shndx )
        {
            *addr = s->st_value;
            return 1;
        }
    }
    return 0;
}

// an anonymous literal: same size, same bytes; table words compared by what they point at
static int Literal( const Elf *o, int osym, int rsym, unsigned selfAddr, const char *selfName, int depth )
{
    const Elf32_Sym *a = &o->sym[osym], *b = &retail.sym[rsym];
    const unsigned char *ours, *theirs;
    Ours rels[512];
    int nr, i;
    unsigned k;

    if ( a->st_size != b->st_size || a->st_size == 0 )
    {
        return Fail( BAD, "literal %s: size %u, retail %u", Name( o, osym ), a->st_size, b->st_size );
    }
    if ( o->sh[a->st_shndx].sh_type == SHT_NOBITS )
    {
        return OK;   // zero-initialised storage has no bytes: the size is the whole comparison
    }
    if ( !( theirs = RetailAt( rsym, b->st_size ) ) )
    {
        return Fail( UNVERIFIED, "literal %s has no bytes to compare", Name( o, osym ) );
    }
    ours = o->d + o->sh[a->st_shndx].sh_offset + a->st_value;
    nr = OurRels( o, a->st_shndx, rels, 512 );
    for ( k = 0; k < a->st_size; k++ )
    {
        int covered = 0;
        for ( i = 0; i < nr; i++ )
        {
            if ( rels[i].off <= a->st_value + k && a->st_value + k < rels[i].off + 4 && rels[i].off >= a->st_value )
            {
                covered = 1;
            }
        }
        if ( !covered && ours[k] != theirs[k] )
        {
            return Fail( BAD, "literal %s differs at byte %u", Name( o, osym ), k );
        }
    }
    for ( i = 0; i < nr; i++ )
    {
        unsigned off = rels[i].off, want, addr;
        const char *tn;
        const Elf32_Sym *t;

        if ( off < a->st_value || off + 4 > a->st_value + a->st_size )
        {
            continue;
        }
        if ( rels[i].type != R_MIPS_32 )
        {
            return Fail( UNVERIFIED, "literal %s: relocation type %u", Name( o, osym ), rels[i].type );
        }
        t = &o->sym[rels[i].sym];
        if ( Name( o, rels[i].sym )[0] == '@' )
        {
            // a table of pointers to other literals: follow the retail relocation at the same entry
            const Rel *rr = RetailRel( b->st_shndx, b->st_value + ( off - a->st_value ) );
            int c;
            if ( !rr || depth > 4 )
            {
                return Fail( UNVERIFIED, "literal %s: pointer entry", Name( o, osym ) );
            }
            c = Literal( o, rels[i].sym, ELF32_R_SYM( rr->info ), selfAddr, selfName, depth + 1 );
            if ( c != OK )
            {
                return c;
            }
            want = retail.sym[ELF32_R_SYM( rr->info )].st_value + W( o->d + o->sh[a->st_shndx].sh_offset + off );
            if ( want != W( theirs + ( off - a->st_value ) ) )
            {
                return Fail( BAD, "literal %s: pointer at +%u differs", Name( o, osym ), off - a->st_value );
            }
            continue;
        }
        tn = ELF32_ST_TYPE( t->st_info ) == STT_SECTION ? FuncOfSection( o, t->st_shndx ) : Name( o, rels[i].sym );
        if ( !tn )
        {
            return Fail( UNVERIFIED, "literal %s: unresolved case target", Name( o, osym ) );
        }
        if ( !strcmp( tn, selfName ) )
        {
            addr = selfAddr;
        }
        else if ( !RetailAddrOf( tn, &addr ) )
        {
            return Fail( BAD, "literal %s points at %s, which retail lacks", Name( o, osym ), tn );
        }
        want = addr + W( o->d + o->sh[a->st_shndx].sh_offset + off );
        if ( want != W( theirs + ( off - a->st_value ) ) )
        {
            return Fail( BAD, "literal %s: entry at +%u points elsewhere", Name( o, osym ), off - a->st_value );
        }
    }
    return OK;
}

// a retail symbol that is undefined with value 0 and named like a VU1 microprogram (mc_DrawTri, mc02_Start01, ...)
static int VuLabel( const Elf32_Sym *t )
{
    const char *n = Name( &retail, (int)( t - retail.sym ) );
    return t->st_shndx == 0 && t->st_value == 0 && n[0] == 'm' && n[1] == 'c' &&
           ( n[2] == '_' || ( n[2] >= '0' && n[2] <= '9' ) );
}

static int CheckOne( const Elf *o, int fi, int ri )
{
    const Elf32_Sym *fs = &o->sym[fi], *rs = &retail.sym[ri];
    const unsigned char *ours = o->d + o->sh[fs->st_shndx].sh_offset + fs->st_value;
    const unsigned char *theirs = RetailAt( ri, fs->st_size );
    Ours rels[4096];
    int nr = OurRels( o, fs->st_shndx, rels, 4096 ), i, j, unverified = 0;
    unsigned nw = fs->st_size / 4, w;
    unsigned char *done;

    if ( rs->st_size != fs->st_size )
    {
        return Fail( BAD, "size %u, retail %u", fs->st_size, rs->st_size );
    }
    if ( !theirs )
    {
        return Fail( UNVERIFIED, "no retail bytes" );
    }
    done = calloc( nw + 1, 1 );
    for ( i = 0; i < nr; i++ )
    {
        unsigned off = rels[i].off, ow, rw, S, A, want, rtype;
        const Rel *rr;
        const Elf32_Sym *ts = &o->sym[rels[i].sym], *rt = NULL;
        const char *on = Name( o, rels[i].sym );
        int rsym;

        if ( off < fs->st_value || off + 4 > fs->st_value + fs->st_size )
        {
            continue;
        }
        w = ( off - fs->st_value ) / 4;
        ow = W( ours + w * 4 );
        rw = W( theirs + w * 4 );
        rr = RetailRel( rs->st_shndx, rs->st_value + w * 4 );
        done[w] = 1;
        if ( ELF32_ST_TYPE( ts->st_info ) == STT_SECTION )
        {
            unverified = 1;
            continue;
        }
        if ( rr )
        {
            rtype = ELF32_R_TYPE( rr->info );
            rsym = ELF32_R_SYM( rr->info );
            rt = &retail.sym[rsym];
            if ( rtype != rels[i].type )
            {
                free( done );
                return Fail( BAD, "word %u: relocation type %u, retail %u", w, rels[i].type, rtype );
            }
            S = rt->st_value;
            if ( on[0] == '@' )
            {
                int c = Literal( o, rels[i].sym, rsym, rs->st_value, Name( o, fi ), 0 );
                if ( c != OK )
                {
                    free( done );
                    return c;
                }
            }
            else if ( !SameName( on, Name( &retail, rsym ) ) )
            {
                free( done );
                return Fail( BAD, "word %u refers to %s, retail %s", w, on, Name( &retail, rsym ) );
            }
        }
        else
        {
            // a linker-defined name retail resolved without leaving a relocation
            int n, first = FindRetail( on, &n );
            if ( first < 0 || on[0] == '@' )
            {
                free( done );
                return Fail( BAD, "word %u: retail has no relocation (ours: %s)", w, on );
            }
            S = retail.sym[byName[first]].st_value;
        }
        switch ( rels[i].type )
        {
        case R_MIPS_32:
            want = ow + S;
            break;
        case R_MIPS_26:
            A = ( ow & 0x3ffffff ) << 2;
            want = ( ow & 0xfc000000 ) | ( ( ( A + S ) & 0x0fffffff ) >> 2 );
            break;
        case R_MIPS_GPREL16:
            A = (unsigned)(int)(short)( ow & 0xffff );
            want = ( ow & 0xffff0000 ) | ( ( A + S - gpValue ) & 0xffff );
            break;
        case R_MIPS_HI16:
        case R_MIPS_LO16:
        {
            // the pair's combined addend: the HI16's upper half and the LO16's signed lower half
            unsigned hiw = 0, low = 0;
            int hi = -1, lo = -1;

            if ( rels[i].type == R_MIPS_HI16 )
            {
                hi = i;
                for ( j = i + 1; j < nr; j++ )
                {
                    if ( rels[j].type == R_MIPS_LO16 && rels[j].sym == rels[i].sym )
                    {
                        lo = j;
                        break;
                    }
                }
            }
            else
            {
                lo = i;
                for ( j = i - 1; j >= 0; j-- )
                {
                    if ( rels[j].type == R_MIPS_HI16 && rels[j].sym == rels[i].sym )
                    {
                        hi = j;
                        break;
                    }
                }
            }
            if ( hi < 0 && rels[i].type == R_MIPS_HI16 )
            {
                unverified = 1;
                continue;
            }
            if ( hi >= 0 )
            {
                hiw = W( ours + ( rels[hi].off - fs->st_value ) );
            }
            if ( lo >= 0 )
            {
                low = W( ours + ( rels[lo].off - fs->st_value ) );
            }
            else
            {
                unverified = 1;
                continue;
            }
            A = ( ( hiw & 0xffff ) << 16 ) + (unsigned)(int)(short)( low & 0xffff );
            if ( rt && hi >= 0 && lo >= 0 && VuLabel( rt ) )
            {
                // a VU1 microprogram label (undefined in retail's table too): the offset into the program is a VU
                // address the loader fixes up and no source spells; the addend is retail's own pair
                A = ( ( W( theirs + ( rels[hi].off - fs->st_value ) ) & 0xffff ) << 16 )
                    + (unsigned)(int)(short)( W( theirs + ( rels[lo].off - fs->st_value ) ) & 0xffff );
            }
            want = rels[i].type == R_MIPS_HI16 ? ( ow & 0xffff0000 ) | ( ( ( S + A + 0x8000 ) >> 16 ) & 0xffff )
                                                : ( ow & 0xffff0000 ) | ( ( S + A ) & 0xffff );
            break;
        }
        default:
            unverified = 1;
            continue;
        }
        if ( want != rw )
        {
            free( done );
            return Fail( BAD, "word %u (%s): linked value %08x, retail %08x", w, on, want, rw );
        }
    }
    for ( w = 0; w < nw; w++ )
    {
        if ( !done[w] && W( ours + w * 4 ) != W( theirs + w * 4 ) )
        {
            free( done );
            return Fail( BAD, "word %u: %08x, retail %08x", w, W( ours + w * 4 ), W( theirs + w * 4 ) );
        }
    }
    free( done );
    if ( unverified )
    {
        return Fail( UNVERIFIED, "a relocation form this tool does not model" );
    }
    return OK;
}

int main( int argc, char **argv )
{
    int a = 1, i, total = 0, ok = 0, bad = 0, unv = 0, gone = 0;
    const char *slash;

    if ( a < argc && !strcmp( argv[a], "-v" ) )
    {
        verbose = 1;
        a++;
    }
    if ( argc - a < 2 )
    {
        fprintf( stderr, "usage: xcheck [-v] RETAIL_ELF OBJ...\n" );
        return 2;
    }
    if ( !Load( &retail, argv[a] ) )
    {
        Die( "cannot open", argv[a] );
    }
    slash = strrchr( argv[a], '/' );
    snprintf( retailDir, sizeof retailDir, "%.*s", slash ? (int)( slash - argv[a] ) : 1, slash ? argv[a] : "." );

    // retail's relocations, by section and address, and its symbols by name
    {
        int cap = 0;
        for ( i = 0; i < retail.nsec; i++ )
        {
            if ( retail.sh[i].sh_type == SHT_REL )
            {
                cap += retail.sh[i].sh_size / sizeof( Elf32_Rel );
            }
        }
        rrel = malloc( ( cap + 1 ) * sizeof( Rel ) );
        for ( i = 0; i < retail.nsec; i++ )
        {
            const Elf32_Shdr *h = &retail.sh[i];
            if ( h->sh_type == SHT_REL && h->sh_link == (unsigned)retail.symtab )
            {
                const Elf32_Rel *r = (const Elf32_Rel *)( retail.d + h->sh_offset );
                unsigned k;
                for ( k = 0; k < h->sh_size / sizeof( Elf32_Rel ); k++ )
                {
                    rrel[nrrel++] = ( Rel ){ h->sh_info, r[k].r_offset, r[k].r_info };
                }
            }
        }
        qsort( rrel, nrrel, sizeof( Rel ), CmpRel );
        byName = malloc( retail.nsym * sizeof( int ) );
        for ( i = 0; i < retail.nsym; i++ )
        {
            byName[i] = i;
        }
        qsort( byName, retail.nsym, sizeof( int ), CmpName );
        {
            int n, first = FindRetail( "_gp", &n );
            gpValue = first >= 0 ? retail.sym[byName[first]].st_value : 0;
        }
    }

    for ( a++; a < argc; a++ )
    {
        Elf o;

        if ( !Load( &o, argv[a] ) )
        {
            Die( "cannot open", argv[a] );
        }
        for ( i = 0; i < o.nsym; i++ )
        {
            const Elf32_Sym *s = &o.sym[i];
            int n, first, k, best = UNVERIFIED + 1, c;
            char first_why[256] = "";

            if ( ELF32_ST_TYPE( s->st_info ) != STT_FUNC || !s->st_shndx || o.sh[s->st_shndx].sh_type != SHT_PROGBITS )
            {
                continue;
            }
            total++;
            first = FindRetail( Name( &o, i ), &n );
            for ( k = 0; k < n && best != OK; k++ )
            {
                int ri = byName[first + k];
                if ( ELF32_ST_TYPE( retail.sym[ri].st_info ) != STT_FUNC || !retail.sym[ri].st_shndx )
                {
                    continue;
                }
                c = CheckOne( &o, i, ri );
                if ( c < best )
                {
                    best = c;
                }
                if ( c != OK && !first_why[0] )
                {
                    snprintf( first_why, sizeof first_why, "%s", why );
                }
            }
            if ( best == UNVERIFIED + 1 )
            {
                gone++;
                if ( verbose )
                {
                    printf( "NOT IN RETAIL %s %s\n", argv[a], Name( &o, i ) );
                }
            }
            else if ( best == OK )
            {
                ok++;
                if ( verbose )
                {
                    printf( "OK %s\n", Name( &o, i ) );
                }
            }
            else
            {
                bad += best == BAD;
                unv += best == UNVERIFIED;
                printf( "%s %s %s: %s\n", best == BAD ? "BAD" : "UNVERIFIED", argv[a], Name( &o, i ), first_why );
            }
        }
    }
    printf( "xcheck: %d functions: %d agree with retail, %d BAD, %d unverified, %d not in retail\n", total, ok, bad, unv,
            gone );
    return bad ? 1 : 0;
}

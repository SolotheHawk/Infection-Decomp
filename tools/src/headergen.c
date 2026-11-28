/*
 * headergen.c -- bootstrap the shared headers from the retail debug info, symbols and vtables.
 *
 *   headergen ELF FUNCTIONS.tsv OUTDIR        writes OUTDIR/<dir>/<unit>.h, OUTDIR/sdk/sce.h,
 *                                            OUTDIR/../build/headergen/{refs.cpp,expected.txt,report.txt}
 *
 * A one-time bootstrap: once generated and committed, the headers are hand-maintained source.
 *
 * Where each declaration goes (evidence first):
 *   - a class goes to the header of the unit that defines its methods; when one of its methods
 *     was compiled from a header (the unit is source/boss.h), that original header name is used;
 *   - a type with no methods goes to the header of the first unit (link order) that defines it;
 *     SCE library types (sce*, _sce*) go to sdk/sce.h, reconstructed, as no SDK headers are available;
 *   - names the debug info gives several different layouts (S, packet_*, ...) are unit-private:
 *     not shared, listed in report.txt for their units to define (rules R1 allows unit-private types);
 *   - compiler-anonymous types (@anonN, @class) are written inline where they are used;
 *   - a nested class (seen as Q2Outer5Inner in mangled names) is declared inside its outer class.
 * Classes get: bases, data members at their offsets, virtuals in vtable slot order (from each
 * __vt__ symbol's relocations), the other methods, and static data members (from symbols).
 * Free functions get prototypes in their unit's header.
 *
 * refs.cpp takes the address of every declared function; compiling it and reading back the
 * relocation names checks each declaration's mangled name against retail (expected.txt).
 */
#define DWARF1_NO_MAIN
#include "dwarf1.c"

#include <errno.h>
#include <stdarg.h>
#include <sys/stat.h>

/* same shortening as functable: D:\usr\RpgUS\prog\source\x.cpp -> source/x.cpp */
static void ShortUnitName( const char *path, char *out, size_t cap )
{
    const char *p = strstr( path, "\\prog\\" );
    char *c;
    if ( p ) { snprintf( out, cap, "%s", p + 6 ); for ( c = out; *c; c++ ) if ( *c == '\\' ) *c = '/'; return; }
    p = strrchr( path, '\\' );
    snprintf( out, cap, "%s%s", strstr( path, "\\Msl\\" ) ? "msl/" : "cw/", p ? p + 1 : path );
}

/* ---------------------------------------------------------------- symbols and vtables */

typedef struct { uint32_t addr, size; uint8_t type, bind; uint16_t shndx; const char *name; } Sym;
static Sym     *g_sym;
static uint32_t g_nsym;

typedef struct { uint32_t addr; uint32_t sym; } Rel32;
static Rel32   *g_rel32;
static int      g_nrel32;

static int CmpRel( const void *a, const void *b )
{
    const Rel32 *x = a, *y = b;
    return x->addr < y->addr ? -1 : x->addr > y->addr;
}

static void LoadSymbols( void )
{
    uint32_t shoff = rd32( g_elf + 0x20 ), shnum = rd16( g_elf + 0x30 ), i;
    const uint8_t *shstr = g_elf + rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    uint32_t symOff = 0, symSize = 0, strOff = 0;
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = (const char *)shstr + rd32( sh );
        if ( !strcmp( n, ".symtab" ) ) { symOff = rd32( sh + 16 ); symSize = rd32( sh + 20 ); }
        if ( !strcmp( n, ".strtab" ) ) strOff = rd32( sh + 16 );
    }
    g_nsym = symSize / 16;
    g_sym = calloc( g_nsym, sizeof( Sym ) );
    for ( i = 0; i < g_nsym; i++ )
    {
        const uint8_t *s = g_elf + symOff + i * 16;
        g_sym[i].name = (const char *)g_elf + strOff + rd32( s );
        g_sym[i].addr = rd32( s + 4 );
        g_sym[i].size = rd32( s + 8 );
        g_sym[i].type = s[12] & 0xf;
        g_sym[i].bind = s[12] >> 4;
        g_sym[i].shndx = rd16( s + 14 );
    }
    /* R_MIPS_32 relocations of main (vtables live there) */
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = (const char *)shstr + rd32( sh );
        uint32_t k, cnt;
        if ( strncmp( n, ".rel", 4 ) || rd32( sh + 4 ) != 9 ) continue;
        cnt = rd32( sh + 20 ) / 8;
        for ( k = 0; k < cnt; k++ )
        {
            const uint8_t *r = g_elf + rd32( sh + 16 ) + k * 8;
            if ( r[4] != 2 ) continue;
            g_rel32 = realloc( g_rel32, ( g_nrel32 + 1 ) * sizeof( Rel32 ) );
            g_rel32[g_nrel32].addr = rd32( r );
            g_rel32[g_nrel32].sym = rd32( r + 4 ) >> 8;
            g_nrel32++;
        }
    }
    qsort( g_rel32, g_nrel32, sizeof( Rel32 ), CmpRel );
}

/* ---------------------------------------------------------------- MW mangled names */

/* split "Name__<qual>F<params>" into its base name, qualifying class path and the rest;
   returns 0 for a name that isn't mangled */
typedef struct
{
    char base[256];
    char cls[8][128];   /* outermost first */
    int  ncls;
    int  isConst;       /* C before F */
    int  isStatic;      /* S before F: a static member function */
    int  isFunc;
    const char *params; /* after F */
} Mangled;

static const char *ParseQual( const char *p, Mangled *m )
{
    if ( *p == 'Q' && isdigit( (unsigned char)p[1] ) )
    {
        int n = p[1] - '0', k;
        p += 2;
        for ( k = 0; k < n; k++ )
        {
            int len = 0;
            while ( isdigit( (unsigned char)*p ) ) len = len * 10 + ( *p++ - '0' );
            if ( m->ncls < 8 ) snprintf( m->cls[m->ncls++], 128, "%.*s", len, p );
            p += len;
        }
        return p;
    }
    if ( isdigit( (unsigned char)*p ) )
    {
        int len = 0;
        while ( isdigit( (unsigned char)*p ) ) len = len * 10 + ( *p++ - '0' );
        if ( m->ncls < 8 ) snprintf( m->cls[m->ncls++], 128, "%.*s", len, p );
        return p + len;
    }
    return p;
}

static int Demangle( const char *sym, Mangled *m )
{
    const char *p = sym + ( sym[0] == '_' && sym[1] == '_' ? 2 : 0 ), *sep;
    memset( m, 0, sizeof *m );
    /* the separator is the first "__" after the base name (special names start with "__") */
    for ( sep = strstr( p, "__" ); sep && !( sep[2] == 'F' || sep[2] == 'Q' || isdigit( (unsigned char)sep[2] ) ); sep = strstr( sep + 1, "__" ) ) ;
    if ( !sep ) return 0;
    snprintf( m->base, sizeof m->base, "%.*s", (int)( sep - sym ), sym );
    p = ParseQual( sep + 2, m );
    if ( *p == 'C' && p[1] == 'F' ) { m->isConst = 1; p++; }
    if ( *p == 'S' && p[1] == 'F' ) { m->isStatic = 1; p++; }
    if ( *p == 'F' ) { m->isFunc = 1; m->params = p + 1; }
    return 1;
}

static void QualOfMangled( const Mangled *m, char *out, size_t cap )
{
    int k;
    out[0] = 0;
    for ( k = 0; k < m->ncls; k++ ) { if ( k ) strncat( out, "::", cap - strlen( out ) - 1 ); strncat( out, m->cls[k], cap - strlen( out ) - 1 ); }
}

/* ---------------------------------------------------------------- the model */

typedef struct Type Type;
struct Type
{
    char   name[128];
    Entry *e;               /* canonical definition */
    int    shared;          /* 0: unit-private or anonymous */
    char   header[200];     /* include path relative to OUTDIR, e.g. source/menuwin.h */
    Type  *outer;           /* nesting */
    int    emitted, visiting;
    char   kw[8];           /* class / struct / union / enum / typedef */
    int    strong;          /* placement backed by method evidence: never moved to break a cycle */
    int    nested;          /* declared inside outer; FindType (top-level names) skips it */
    /* layout plan, from simulating the PS2 ABI against retail's member offsets */
    int    planned, align;  /* align: the type's alignment as the plan makes it */
    int    isUnion;
    int    vptrBefore;      /* member index the virtual declarations precede (vptr lands there), -1 = top */
    int    classAlign;      /* > 0: __attribute__((aligned)) on the class */
    int    memberAlign[256];/* > 0: __attribute__((aligned)) on that member */
    int    memberVu[256];   /* 1: spell the member with its SCE VU type (sceVu0FVECTOR, ...) */
    int    gapBefore[257];  /* bytes of unknown range before member i (index n = tail) */
    int    gapOffset[257];
    int    conflict;
    int    msl;             /* an MSL (C++ standard library) type: never shared, never nested */
};

static Type *g_types;
static int   g_ntypes;

static Type *FindType( const char *name )
{
    int i;
    for ( i = 0; i < g_ntypes; i++ ) if ( !g_types[i].nested && !strcmp( g_types[i].name, name ) ) return &g_types[i];
    return NULL;
}

static Type *FindNested( const Type *outer, const char *name )
{
    int i;
    for ( i = 0; i < g_ntypes; i++ ) if ( g_types[i].nested && g_types[i].outer == outer && !strcmp( g_types[i].name, name ) ) return &g_types[i];
    return NULL;
}

/* qualified name of a type, Outer::Inner */
static void QualName( const Type *t, char *out, size_t cap );

typedef struct { char unit[200]; char kind[16]; char name[256]; char sym[512]; char ovl[16]; } Fn;
static Fn  *g_fn;
static int  g_nfn;

static void LoadFunctions( const char *path )
{
    FILE *f = fopen( path, "r" );
    char line[2048];
    if ( !f ) die( "cannot open functions.tsv" );
    while ( fgets( line, sizeof line, f ) )
    {
        char *fld[7], *s = line;
        int n = 0;
        if ( line[0] == '#' ) continue;
        line[strcspn( line, "\n" )] = 0;
        while ( n < 7 ) { fld[n++] = s; s = strchr( s, '\t' ); if ( !s ) break; *s++ = 0; }
        if ( n < 7 ) continue;
        g_fn = realloc( g_fn, ( g_nfn + 1 ) * sizeof( Fn ) );
        snprintf( g_fn[g_nfn].ovl, 16, "%s", fld[0] );
        snprintf( g_fn[g_nfn].unit, 200, "%s", fld[3] );
        snprintf( g_fn[g_nfn].kind, 16, "%s", fld[4] );
        snprintf( g_fn[g_nfn].name, 256, "%s", fld[5] );
        snprintf( g_fn[g_nfn].sym, 512, "%s", fld[6] );
        g_nfn++;
    }
    fclose( f );
}

static int CountMembers( const Entry *t )
{
    int n = 0;
    Entry *c;
    for ( c = FirstChild( t ); c; c = NextChild( t, c ) ) n++;
    return n;
}

static const char *UnitOfCu( const Entry *cu, char *buf, size_t cap )
{
    const char *n = Name( cu );
    if ( !n ) return NULL;
    ShortUnitName( n, buf, cap );
    return buf;
}

/* ---------------------------------------------------------------- collection */

static int IsSdkName( const char *n ) { return !strncmp( n, "sce", 3 ) || !strncmp( n, "_sce", 4 ); }

static void HeaderOfUnit( const char *unit, char *out, size_t cap )
{
    const char *dot = strrchr( unit, '.' );
    if ( dot && !strcmp( dot, ".h" ) ) { snprintf( out, cap, "%s", unit ); return; }
    snprintf( out, cap, "%.*s.h", dot ? (int)( dot - unit ) : (int)strlen( unit ), unit );
}

/* the Inner-named, complete entry that one of outer's members references (through pointers/arrays) */
static Entry *MemberTypeNamed( const Entry *outer, const char *name )
{
    Entry *c;
    for ( c = FirstChild( outer ); c; c = NextChild( outer, c ) )
    {
        Attr a;
        Entry *t = NULL;
        if ( c->tag != TAG_member ) continue;
        if ( GetAttr( c, AT_user_def_type, &a ) ) t = At( rd32( a.val ) );
        else if ( GetAttr( c, AT_mod_u_d_type, &a ) ) t = At( rd32( a.val + a.len - 4 ) );
        while ( t && ( t->tag == TAG_pointer_type || t->tag == TAG_array_type ) )
        {
            if ( t->tag == TAG_pointer_type )
            {
                if ( GetAttr( t, AT_user_def_type, &a ) ) t = At( rd32( a.val ) );
                else if ( GetAttr( t, AT_mod_u_d_type, &a ) ) t = At( rd32( a.val + a.len - 4 ) );
                else t = NULL;
                continue;
            }
            {
                Attr sd;
                const uint8_t *p;
                if ( !GetAttr( t, AT_subscr_data, &sd ) ) { t = NULL; break; }
                p = sd.val;
                while ( p < sd.val + sd.len && *p == 0 ) p += 11;
                if ( p < sd.val + sd.len && *p == 8 && rd16( p + 1 ) == AT_user_def_type ) t = At( rd32( p + 3 ) );
                else if ( p < sd.val + sd.len && *p == 8 && rd16( p + 1 ) == AT_mod_u_d_type ) t = At( rd32( p + 3 + 2 + rd16( p + 3 ) - 4 ) );
                else t = NULL;
            }
        }
        if ( t && Name( t ) && !strcmp( Name( t ), name ) )
        {
            if ( U32( t, AT_byte_size, 0 ) ) return t;
            /* a declaration: the complete definition is the next entry of that name in the same unit */
            {
                int i = (int)( t - g_ent ) + 1;
                for ( ; i < g_numEnt && g_ent[i].tag != TAG_compile_unit; i++ )
                    if ( IsTypeTag( g_ent[i].tag ) && Name( &g_ent[i] ) && !strcmp( Name( &g_ent[i] ), name ) && U32( &g_ent[i], AT_byte_size, 0 ) )
                        return &g_ent[i];
            }
        }
    }
    return NULL;
}

/* does any game function have this class as its outermost qualifier? */
static int HasMethods( const char *cls )
{
    int j;
    size_t n = strlen( cls );
    char pat[160];
    snprintf( pat, sizeof pat, "%zu%s", n, cls );
    for ( j = 0; j < g_nfn; j++ )
    {
        const char *q;
        if ( strcmp( g_fn[j].kind, "game" ) && strcmp( g_fn[j].kind, "inline" ) ) continue;
        if ( ( q = strstr( g_fn[j].sym, "__" ) ) && strstr( q, pat ) ) { Mangled m; if ( Demangle( g_fn[j].sym, &m ) && m.ncls && !strcmp( m.cls[0], cls ) ) return 1; }
    }
    return 0;
}

static int HasBase( const Entry *agg )
{
    Entry *c;
    for ( c = FirstChild( agg ); c; c = NextChild( agg, c ) ) if ( c->tag == TAG_inheritance ) return 1;
    return 0;
}

static Type *MakeNested( Type *out, const char *name, Entry *def )
{
    Type *in;
    if ( g_ntypes == 4096 ) die( "too many types" );
    in = &g_types[g_ntypes++];
    memset( in, 0, sizeof *in );
    snprintf( in->name, sizeof in->name, "%s", name );
    in->e = def;
    in->shared = 1;
    in->nested = 1;
    in->outer = out;
    snprintf( in->kw, sizeof in->kw, "%s", def->tag == TAG_class_type ? "class" : def->tag == TAG_union_type ? "union" : "struct" );
    return in;
}

/* name of a non-shared named type that agg embeds by value (through arrays, typedefs, anonymous members) */
static const char *EmbedsPrivate( const Type *ctx, const Entry *agg, int depth )
{
    Entry *c;
    Attr a;
    if ( depth > 6 ) return NULL;
    if ( agg->tag == TAG_typedef )
    {
        Entry *t = GetAttr( agg, AT_user_def_type, &a ) ? At( rd32( a.val ) ) : NULL;
        if ( !t ) return NULL;
        if ( Name( t ) && Name( t )[0] != '@' ) { Type *ty = FindType( Name( t ) ); return ty && !ty->shared ? ty->name : NULL; }
        return EmbedsPrivate( ctx, t, depth + 1 );
    }
    for ( c = FirstChild( agg ); c; c = NextChild( agg, c ) )
    {
        Entry *t;
        if ( c->tag != TAG_member && c->tag != TAG_inheritance ) continue;
        if ( !GetAttr( c, AT_user_def_type, &a ) ) continue; /* pointers come through mod_u_d_type: fine */
        t = At( rd32( a.val ) );
        while ( t && t->tag == TAG_array_type )
        {
            Attr sd;
            const uint8_t *p;
            if ( !GetAttr( t, AT_subscr_data, &sd ) ) { t = NULL; break; }
            p = sd.val;
            while ( p < sd.val + sd.len && *p == 0 ) p += 11;
            if ( p < sd.val + sd.len && *p == 8 && rd16( p + 1 ) == AT_user_def_type ) t = At( rd32( p + 3 ) );
            else t = NULL;
        }
        if ( !t || t->tag == TAG_pointer_type ) continue;
        if ( Name( t ) && Name( t )[0] != '@' )
        {
            Type *ty;
            if ( ctx && FindNested( ctx, Name( t ) ) ) continue; /* our own nested type */
            ty = FindType( Name( t ) );
            if ( ty && !ty->shared ) return ty->name;
        }
        else if ( t->tag == TAG_structure_type || t->tag == TAG_union_type || t->tag == TAG_class_type )
        {
            const char *w = EmbedsPrivate( ctx, t, depth + 1 );
            if ( w ) return w;
        }
    }
    return NULL;
}

static void Collect( FILE *report )
{
    int i;
    const Entry *cu = NULL;
    char unitBuf[200];
    g_types = calloc( 4096, sizeof( Type ) );

    /* names MSL's own units define (std::vector and its helpers): MSL headers declare them, not us */
    static char msl[512][64];
    int nmsl = 0;
    for ( i = 0; i < g_numEnt; i++ )
    {
        Entry *e = &g_ent[i];
        const char *n;
        if ( e->tag == TAG_compile_unit ) { cu = e; continue; }
        if ( !IsTypeTag( e->tag ) || !( n = Name( e ) ) || n[0] == '@' ) continue;
        if ( cu && UnitOfCu( cu, unitBuf, sizeof unitBuf ) && ( !strncmp( unitBuf, "msl/", 4 ) || !strncmp( unitBuf, "cw/", 3 ) ) )
        {
            int k;
            for ( k = 0; k < nmsl && strcmp( msl[k], n ); k++ ) ;
            if ( k == nmsl && nmsl < 512 ) snprintf( msl[nmsl++], 64, "%s", n );
        }
    }
    cu = NULL;
    /* 1. one canonical definition per name; names with several layouts are unit-private */
    for ( i = 0; i < g_numEnt; i++ )
    {
        Entry *e = &g_ent[i];
        const char *n;
        Type *t;
        uint32_t size;
        if ( e->tag == TAG_compile_unit ) { cu = e; continue; }
        if ( !IsTypeTag( e->tag ) || !( n = Name( e ) ) || n[0] == '@' ) continue;
        size = U32( e, AT_byte_size, 0 );
        if ( e->tag != TAG_typedef && e->tag != TAG_enumeration_type && !size ) continue; /* declaration only */
        if ( cu && UnitOfCu( cu, unitBuf, sizeof unitBuf ) && ( !strncmp( unitBuf, "msl/", 4 ) || !strncmp( unitBuf, "cw/", 3 ) ) )
            continue; /* MSL's own types come from MSL headers */
        t = FindType( n );
        if ( !t )
        {
            int k, isMsl = 0;
            for ( k = 0; k < nmsl; k++ ) if ( !strcmp( msl[k], n ) ) isMsl = 1;
            if ( g_ntypes == 4096 ) die( "too many types" );
            t = &g_types[g_ntypes++];
            snprintf( t->name, sizeof t->name, "%s", n );
            t->e = e;
            t->shared = 1;
            snprintf( t->kw, sizeof t->kw, "%s", e->tag == TAG_class_type ? "class" : e->tag == TAG_structure_type ? "struct" :
                      e->tag == TAG_union_type ? "union" : e->tag == TAG_enumeration_type ? "enum" : "typedef" );
            if ( IsSdkName( n ) ) snprintf( t->header, sizeof t->header, "sdk/sce.h" );
            else if ( cu && UnitOfCu( cu, unitBuf, sizeof unitBuf ) ) HeaderOfUnit( unitBuf, t->header, sizeof t->header );
            if ( isMsl ) { t->shared = 0; t->msl = 1; fprintf( report, "MSL type, not declared here: %s\n", n ); }
            continue;
        }
        if ( t->e->tag != e->tag || ( size && U32( t->e, AT_byte_size, 0 ) && size != U32( t->e, AT_byte_size, 0 ) ) )
        {
            if ( t->shared ) fprintf( report, "unit-private (several layouts): %s\n", n );
            t->shared = 0;
        }
        else if ( CountMembers( e ) > CountMembers( t->e ) )
            t->e = e;
    }

    /* nested types: each (Outer, Inner) seen in a mangled name is the Inner-named entry that Outer's
       members reference; several outer classes can each have their own ELEMENT_T */
    for ( i = 0; i < (int)g_nsym * 2; i++ )
    {
        Mangled m;
        int k, j;
        if ( i >= (int)g_nsym )
        {
            /* second sweep: Q-qualified names inside parameter lists (huft_free__8ccUngzipFPQ28ccUngzip4huft) */
            Mangled whole;
            const char *q;
            if ( !Demangle( g_sym[i - g_nsym].name, &whole ) || !whole.params ) continue;
            memset( &m, 0, sizeof m );
            for ( q = whole.params; ( q = strchr( q, 'Q' ) ); q++ )
            {
                if ( !isdigit( (unsigned char)q[1] ) || !isdigit( (unsigned char)q[2] ) ) continue;
                memset( &m, 0, sizeof m );
                ParseQual( q, &m );
                break;
            }
            if ( m.ncls < 2 ) continue;
        }
        else if ( !Demangle( g_sym[i].name, &m ) || m.ncls < 2 ) continue;
        for ( k = 1; k < m.ncls; k++ )
        {
            Type *out = FindType( m.cls[0] );
            Entry *def;
            for ( j = 1; j < k && out; j++ ) out = FindNested( out, m.cls[j] );
            if ( !out || FindNested( out, m.cls[k] ) ) continue;
            if ( !( def = MemberTypeNamed( out->e, m.cls[k] ) ) )
            {
                /* no member uses it: the only definition of that name, if there is one, is this one */
                Type *top = FindType( m.cls[k] );
                if ( top && top->shared && top->e->tag != TAG_typedef && top->e->tag != TAG_enumeration_type )
                {
                    top->nested = 1;
                    top->outer = out;
                    fprintf( report, "nested %s::%s (mangled names; the top-level definition moved inside)\n", out->name, m.cls[k] );
                    continue;
                }
                fprintf( report, "nested %s::%s: no definition found, not declared\n", out->name, m.cls[k] );
                continue;
            }
            MakeNested( out, m.cls[k], def );
            fprintf( report, "nested %s::%s (mangled names)\n", out->name, m.cls[k] );
        }
    }
    /* inferred: a name with several layouts that a C++ class's members reference is that class's nested
       type (plain C structs reusing names, packet_* style, stay unit-private); nested types can nest further */
    {
        int n0 = g_ntypes, start = 0, pass;
        for ( pass = 0; pass < 4; pass++ )
        {
        int end = g_ntypes;
        for ( i = start; i < end; i++ )
        {
            Type *t = &g_types[i];
            Type *top = t;
            Entry *c;
            int g = 0;
            while ( top->outer && g++ < 8 ) top = top->outer;
            if ( t->e->tag == TAG_typedef || t->e->tag == TAG_enumeration_type || !( HasMethods( top->name ) || HasBase( top->e ) ) ) continue;
            for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
            {
                int k;
                for ( k = 0; k < n0; k++ )
                {
                    Type *p = &g_types[k];
                    Entry *def;
                    if ( p->shared || p->nested || p->msl || p == t || FindNested( t, p->name ) ) continue;
                    if ( !( def = MemberTypeNamed( t->e, p->name ) ) ) continue;
                    MakeNested( t, p->name, def );
                    fprintf( report, "nested %s::%s (inferred: a reused name, referenced by its members)\n", t->name, p->name );
                }
                break; /* MemberTypeNamed already scans every member */
            }
        }
        if ( end == g_ntypes ) break;
        start = pass == 0 ? 0 : end; /* first pass covers everything; later passes only the new nested types */
        if ( pass == 0 ) start = n0;
        }
    }
    /* class-key: MW's debug info tags every C++ aggregate class_type, so the original keyword is lost;
       plain data (no methods, no bases) is written struct, the rest class */
    for ( i = 0; i < g_ntypes; i++ )
    {
        Type *t = &g_types[i];
        if ( t->e->tag != TAG_class_type ) continue;
        snprintf( t->kw, sizeof t->kw, "%s", ( !t->nested && HasMethods( t->name ) ) || HasBase( t->e ) ? "class" : "struct" );
    }
    /* 1b. a shared type that embeds a unit-private one by value can't be shared either */
    {
        int changed = 1, guard = 0;
        while ( changed && guard++ < 32 )
        {
            changed = 0;
            for ( i = 0; i < g_ntypes; i++ )
            {
                Type *t = &g_types[i];
                const char *why = NULL;
                if ( t->shared && !t->nested && ( why = EmbedsPrivate( t, t->e, 0 ) ) )
                {
                    fprintf( report, "unit-private (embeds unit-private %s): %s\n", why, t->name );
                    t->shared = 0;
                    changed = 1;
                }
            }
        }
    }

    /* 2. classes with methods move to their method unit's header; nesting from Q-names */
    for ( i = 0; i < g_ntypes; i++ )
    {
        Type *t = &g_types[i];
        int j, best = 0;
        char bestUnit[200] = "", hdrUnit[200] = "";
        typedef struct { char unit[200]; int n; } Cnt;
        static Cnt cnt[64];
        int ncnt = 0;
        if ( !t->shared || t->e->tag == TAG_typedef || t->e->tag == TAG_enumeration_type ) continue;
        for ( j = 0; j < g_nfn; j++ )
        {
            Mangled m;
            int k;
            if ( strcmp( g_fn[j].kind, "game" ) && strcmp( g_fn[j].kind, "inline" ) ) continue;
            if ( !Demangle( g_fn[j].sym, &m ) || m.ncls != 1 || strcmp( m.cls[0], t->name ) ) continue;
            if ( !strcmp( g_fn[j].unit, "?" ) ) continue;
            if ( strstr( g_fn[j].unit, ".h" ) ) snprintf( hdrUnit, sizeof hdrUnit, "%s", g_fn[j].unit );
            for ( k = 0; k < ncnt && strcmp( cnt[k].unit, g_fn[j].unit ); k++ ) ;
            if ( k == ncnt && ncnt < 64 ) { snprintf( cnt[ncnt].unit, 200, "%s", g_fn[j].unit ); cnt[ncnt++].n = 0; }
            if ( k < 64 ) cnt[k].n++;
        }
        for ( j = 0; j < ncnt; j++ ) if ( cnt[j].n > best ) { best = cnt[j].n; snprintf( bestUnit, sizeof bestUnit, "%s", cnt[j].unit ); }
        if ( hdrUnit[0] ) snprintf( t->header, sizeof t->header, "%s", hdrUnit );
        else if ( bestUnit[0] ) HeaderOfUnit( bestUnit, t->header, sizeof t->header );
        t->strong = hdrUnit[0] || bestUnit[0];
    }
    /* outer may itself be nested or moved: settle headers along the chain */
    for ( i = 0; i < g_ntypes; i++ )
    {
        Type *t = &g_types[i], *o = t->outer;
        int guard = 0;
        while ( o && o->outer && guard++ < 8 ) o = o->outer;
        if ( o ) snprintf( t->header, sizeof t->header, "%s", o->header );
    }
}

static Entry *FuncEntry( const char *sym );

/* ---------------------------------------------------------------- header cycles */

static Type *Outermost( Type *t ) { int g = 0; while ( t && t->outer && g++ < 8 ) t = t->outer; return t; }

/* the named shared type a reference resolves to; *viaPtr is set when it is reached through a pointer/reference */
static Type *TypeOfRef( const Entry *ref, int *viaPtr )
{
    Attr a;
    Entry *t = NULL;
    int guard = 0;
    *viaPtr = 0;
    if ( GetAttr( ref, AT_user_def_type, &a ) ) t = At( rd32( a.val ) );
    else if ( GetAttr( ref, AT_mod_u_d_type, &a ) )
    {
        int k;
        t = At( rd32( a.val + a.len - 4 ) );
        for ( k = 0; k < (int)a.len - 4; k++ ) if ( a.val[k] == 1 || a.val[k] == 2 ) *viaPtr = 1;
    }
    while ( t && guard++ < 8 )
    {
        if ( t->tag == TAG_pointer_type )
        {
            *viaPtr = 1;
            if ( GetAttr( t, AT_user_def_type, &a ) ) t = At( rd32( a.val ) );
            else if ( GetAttr( t, AT_mod_u_d_type, &a ) ) t = At( rd32( a.val + a.len - 4 ) );
            else return NULL;
            continue;
        }
        if ( t->tag == TAG_array_type )
        {
            Attr sd;
            const uint8_t *p, *end;
            Entry *el = NULL;
            if ( !GetAttr( t, AT_subscr_data, &sd ) ) return NULL;
            p = sd.val; end = sd.val + sd.len;
            while ( p < end )
            {
                uint8_t fmt = *p++;
                if ( fmt == 0 ) { p += 10; continue; }
                if ( fmt == 8 )
                {
                    uint16_t at = rd16( p );
                    if ( at == AT_user_def_type ) el = At( rd32( p + 2 ) );
                    else if ( at == AT_mod_u_d_type ) { uint16_t n = rd16( p + 2 ); el = At( rd32( p + 4 + n - 4 ) ); *viaPtr = 1; }
                }
                break;
            }
            t = el;
            continue;
        }
        break;
    }
    if ( !t || !Name( t ) || Name( t )[0] == '@' ) return NULL;
    {
        Type *ty = FindType( Name( t ) );
        return ty && ty->shared ? ty : NULL;
    }
}

static Type *TypeOfRefAny( const Entry *ref, int *viaPtr )
{
    /* TypeOfRef's resolution, keeping non-shared types too */
    int i, saved[4096] = { 0 };
    Type *r;
    for ( i = 0; i < g_ntypes && i < 4096; i++ ) { saved[i] = g_types[i].shared; if ( !g_types[i].nested ) g_types[i].shared = 1; }
    r = TypeOfRef( ref, viaPtr );
    for ( i = 0; i < g_ntypes && i < 4096; i++ ) g_types[i].shared = saved[i];
    return r;
}

typedef struct { Type *from, *to; } Dep;
static Dep *g_dep;
static int  g_ndep, g_capdep;

static void AddDep( Type *from, const Entry *ref, int inSignature )
{
    int ptr;
    Type *to = TypeOfRef( ref, &ptr );
    if ( !to ) return;
    /* a class reached through a pointer, or named in a signature, only needs a forward declaration */
    if ( ( ptr || inSignature ) && to->e->tag != TAG_typedef && to->e->tag != TAG_enumeration_type && !to->outer ) return;
    from = Outermost( from ); to = Outermost( to );
    if ( from == to ) return;
    if ( g_ndep == g_capdep ) { g_capdep = g_capdep ? g_capdep * 2 : 4096; g_dep = realloc( g_dep, g_capdep * sizeof( Dep ) ); }
    g_dep[g_ndep].from = from; g_dep[g_ndep].to = to; g_ndep++;
}

static void DepsOfMembers( Type *t, const Entry *agg )
{
    Entry *c;
    for ( c = FirstChild( agg ); c; c = NextChild( agg, c ) )
    {
        Attr a;
        if ( c->tag == TAG_inheritance ) AddDep( t, c, 0 );
        if ( c->tag != TAG_member ) continue;
        if ( GetAttr( c, AT_user_def_type, &a ) )
        {
            Entry *ut = At( rd32( a.val ) );
            if ( ut && ( !Name( ut ) || Name( ut )[0] == '@' ) && ut->tag != TAG_pointer_type && ut->tag != TAG_array_type )
            { DepsOfMembers( t, ut ); continue; } /* anonymous aggregate: written inline */
        }
        AddDep( t, c, 0 );
    }
}

static void CollectDeps( void )
{
    int i, j;
    for ( i = 0; i < g_ntypes; i++ )
    {
        Type *t = &g_types[i];
        if ( !t->shared ) continue;
        if ( t->e->tag == TAG_typedef )
        {
            Attr a;
            Entry *target = GetAttr( t->e, AT_user_def_type, &a ) ? At( rd32( a.val ) ) : NULL;
            if ( target && ( !Name( target ) || Name( target )[0] == '@' ) &&
                 ( target->tag == TAG_structure_type || target->tag == TAG_union_type || target->tag == TAG_class_type ) )
                DepsOfMembers( t, target );
            else
                AddDep( t, t->e, 0 );
        }
        else if ( t->e->tag != TAG_enumeration_type ) DepsOfMembers( t, t->e );
    }
    for ( j = 0; j < g_nfn; j++ )
    {
        Mangled m;
        Entry *f, *c;
        Type *t;
        if ( strcmp( g_fn[j].kind, "game" ) && strcmp( g_fn[j].kind, "inline" ) ) continue;
        if ( !Demangle( g_fn[j].sym, &m ) || !m.ncls || !( t = FindType( m.cls[0] ) ) || !t->shared ) continue;
        if ( !( f = FuncEntry( g_fn[j].sym ) ) ) continue;
        AddDep( t, f, 1 );
        for ( c = FirstChild( f ); c; c = NextChild( f, c ) ) if ( c->tag == TAG_formal_parameter ) AddDep( t, c, 1 );
    }
}

/* header-level DFS; returns the number of dependency indices on a cycle written to path */
static int FindCycle( int *path, int cap )
{
    int nh = 0, i, j;
    static char names[1024][200];
    static int color[1024], parentDep[1024], parentNode[1024];
    int stack[1024], top;
    for ( i = 0; i < g_ntypes; i++ )
    {
        if ( !g_types[i].shared ) continue;
        for ( j = 0; j < nh && strcmp( names[j], g_types[i].header ); j++ ) ;
        if ( j == nh && nh < 1024 ) snprintf( names[nh++], 200, "%s", g_types[i].header );
    }
    memset( color, 0, sizeof color );
    for ( i = 0; i < nh; i++ )
    {
        if ( color[i] ) continue;
        /* iterative DFS with explicit edge cursor */
        static int cursor[1024];
        top = 0; stack[top++] = i; color[i] = 1; cursor[i] = 0;
        while ( top )
        {
            int u = stack[top - 1], d;
            for ( d = cursor[u]; d < g_ndep; d++ )
                if ( !strcmp( g_dep[d].from->header, names[u] ) && strcmp( g_dep[d].to->header, names[u] ) ) break;
            if ( d >= g_ndep ) { color[u] = 2; top--; continue; }
            cursor[u] = d + 1;
            {
                int v;
                for ( v = 0; v < nh && strcmp( names[v], g_dep[d].to->header ); v++ ) ;
                if ( v == nh ) continue;
                if ( color[v] == 1 )
                {
                    /* back edge u->v: the cycle is v .. u -> v */
                    int n = 0, w = u;
                    path[n++] = d;
                    while ( w != v && n < cap ) { path[n++] = parentDep[w]; w = parentNode[w]; }
                    return n;
                }
                if ( !color[v] ) { color[v] = 1; cursor[v] = 0; parentDep[v] = d; parentNode[v] = u; stack[top++] = v; }
            }
        }
    }
    return 0;
}

static void MoveType( Type *t, const char *header, FILE *report, const char *why )
{
    int i;
    fprintf( report, "moved %s: %s -> %s (%s)\n", t->name, t->header, header, why );
    snprintf( t->header, sizeof t->header, "%s", header );
    for ( i = 0; i < g_ntypes; i++ ) if ( Outermost( &g_types[i] ) == t ) snprintf( g_types[i].header, sizeof g_types[i].header, "%s", header );
}

static void BreakCycles( FILE *report )
{
    int path[1024], iter, moved = 0;
    CollectDeps();
    for ( iter = 0; iter < 5000; iter++ )
    {
        int n = FindCycle( path, 1024 ), k, done = 0;
        if ( !n ) break;
        /* prefer moving a weakly placed type the cycle depends on into the header that needs it */
        for ( k = 0; k < n && !done; k++ )
        {
            Dep *d = &g_dep[path[k]];
            if ( !d->to->strong && strcmp( d->to->header, "sdk/sce.h" ) ) { MoveType( d->to, d->from->header, report, "cycle" ); done = 1; }
        }
        for ( k = 0; k < n && !done; k++ )
        {
            Dep *d = &g_dep[path[k]];
            if ( !d->from->strong && strcmp( d->from->header, "sdk/sce.h" ) ) { MoveType( d->from, d->to->header, report, "cycle" ); done = 1; }
        }
        if ( !done )
        {
            /* both ends backed by method evidence: merge the dependency into the needing header and say so */
            Dep *d = &g_dep[path[0]];
            fprintf( report, "UNRESOLVED cycle through %s (%s) -> %s (%s): moved anyway\n", d->from->name, d->from->header, d->to->name, d->to->header );
            MoveType( d->to, d->from->header, report, "cycle between evidence-placed classes" );
        }
        moved++;
    }
    fprintf( report, "%d moves to break header cycles%s\n", moved, iter == 5000 ? " (GAVE UP)" : "" );
}

/* ---------------------------------------------------------------- layout

   Simulate each aggregate with MW PS2 sizes and alignments (measured: long is 8 bytes, u_long128 16,
   enums 4, pointers 4) and explain every difference from retail's member offsets:
     a 4-byte gap in a class that introduces virtuals      vptr: MW places it where the first
                                                            virtual is declared among the members
     16-byte alignment of float[4], int[4], float[4][4]    the SCE VU types (sceVu0FVECTOR, ...)
     other extra alignment                                 __attribute__((aligned(N)))
     anything else                                         an unk_<offset> placeholder range (R27)
   and a size beyond the last member as class alignment or a tail placeholder. */

static int RoundUp( int x, int a ) { return a > 1 ? ( x + a - 1 ) / a * a : x; }

static void PlanLayout( Type *t );
static int  AlignOfEntry( const Entry *ty );
static void ArraySizeAlign( const Entry *arr, int *size, int *align );

static int FundAlign( uint16_t ft )
{
    switch ( ft )
    {
    case 0x01: case 0x02: case 0x03: case 0x15: return 1;
    case 0x04: case 0x05: case 0x06: return 2;
    case 0x0a: case 0x0b: case 0x0c: case 0x0f: case 0x10: case 0x8008: case 0x8108: case 0x8208: return 8;
    case 0xa510: return 16;
    default: return 4;
    }
}

static int FundSize( uint16_t ft )
{
    switch ( ft )
    {
    case 0x01: case 0x02: case 0x03: case 0x15: return 1;
    case 0x04: case 0x05: case 0x06: return 2;
    case 0x0a: case 0x0b: case 0x0c: case 0x0f: case 0x10: case 0x8008: case 0x8108: case 0x8208: return 8;
    case 0xa510: return 16;
    default: return 4;
    }
}

/* size and alignment of whatever type attribute an entry (member, typedef) carries */
static void SizeAlignOfAttr( const Entry *e, int *size, int *align )
{
    Attr a;
    *size = 4; *align = 4;
    if ( GetAttr( e, AT_fund_type, &a ) ) { *size = FundSize( rd16( a.val ) ); *align = FundAlign( rd16( a.val ) ); return; }
    if ( GetAttr( e, AT_mod_fund_type, &a ) || GetAttr( e, AT_mod_u_d_type, &a ) )
    {
        int k, ptr = 0, isFund = a.at == AT_mod_fund_type;
        for ( k = 0; k < (int)a.len - ( isFund ? 2 : 4 ); k++ ) if ( a.val[k] == 1 || a.val[k] == 2 ) ptr = 1;
        if ( ptr ) return;
        if ( isFund ) { *size = FundSize( rd16( a.val + a.len - 2 ) ); *align = FundAlign( rd16( a.val + a.len - 2 ) ); return; }
        {
            Entry *t = At( rd32( a.val + a.len - 4 ) );
            if ( t ) { *size = (int)U32( t, AT_byte_size, 4 ); *align = AlignOfEntry( t ); }
        }
        return;
    }
    if ( GetAttr( e, AT_user_def_type, &a ) )
    {
        Entry *t = At( rd32( a.val ) );
        if ( !t ) return;
        if ( t->tag == TAG_pointer_type ) return;
        if ( t->tag == TAG_array_type ) { ArraySizeAlign( t, size, align ); return; }
        *size = (int)U32( t, AT_byte_size, 4 );
        *align = AlignOfEntry( t );
        if ( t->tag == TAG_enumeration_type ) { *align = 4; *size = 4; }
    }
}

static void ArraySizeAlign( const Entry *arr, int *size, int *align )
{
    /* an array type entry as if it were a member's type */
    Entry fake;
    uint8_t buf[16];
    (void)fake; (void)buf;
    {
        Attr sd;
        const uint8_t *p, *end;
        int n = 1;
        *size = 4; *align = 4;
        if ( !GetAttr( arr, AT_subscr_data, &sd ) ) return;
        p = sd.val; end = sd.val + sd.len;
        while ( p < end )
        {
            uint8_t fmt = *p++;
            if ( fmt == 0 ) { n *= (int32_t)rd32( p + 6 ) + 1; p += 10; continue; }
            if ( fmt == 8 )
            {
                uint16_t at = rd16( p );
                int es = 4, ea = 4;
                if ( at == AT_fund_type ) { es = FundSize( rd16( p + 2 ) ); ea = FundAlign( rd16( p + 2 ) ); }
                else if ( at == AT_user_def_type )
                {
                    Entry *el = At( rd32( p + 2 ) );
                    if ( el && el->tag == TAG_array_type ) ArraySizeAlign( el, &es, &ea );
                    else if ( el && el->tag != TAG_pointer_type ) { es = (int)U32( el, AT_byte_size, 4 ); ea = AlignOfEntry( el ); }
                }
                *size = n * es; *align = ea;
            }
            break;
        }
    }
}

/* the alignment a type has once its plan is applied */
static int AlignOfEntry( const Entry *ty )
{
    Type *t;
    Entry *c;
    int al = 1;
    if ( !ty ) return 4;
    if ( ty->tag == TAG_pointer_type || ty->tag == TAG_enumeration_type ) return 4;
    if ( ty->tag == TAG_typedef ) { int s, a; SizeAlignOfAttr( ty, &s, &a ); return a; }
    if ( ty->tag == TAG_array_type ) { int s, a; ArraySizeAlign( ty, &s, &a ); return a; }
    if ( Name( ty ) && Name( ty )[0] != '@' && ( t = FindType( Name( ty ) ) ) && t->e == ty ) { PlanLayout( t ); return t->align; }
    for ( c = FirstChild( ty ); c; c = NextChild( ty, c ) )
    {
        int s, a;
        if ( c->tag != TAG_member && c->tag != TAG_inheritance ) continue;
        SizeAlignOfAttr( c, &s, &a );
        if ( a > al ) al = a;
    }
    return al;
}

static int IsVuShape( const Entry *member, const char **vuName )
{
    /* float[4], int[4], float[4][4], int[4][4] */
    char type[512];
    TypeOfAttr( member, type, sizeof type );
    if ( !strcmp( type, "float [4]" ) ) { *vuName = "sceVu0FVECTOR"; return 1; }
    if ( !strcmp( type, "int [4]" ) ) { *vuName = "sceVu0IVECTOR"; return 1; }
    if ( !strcmp( type, "float [4][4]" ) ) { *vuName = "sceVu0FMATRIX"; return 1; }
    if ( !strcmp( type, "int [4][4]" ) ) { *vuName = "sceVu0IMATRIX"; return 1; }
    return 0;
}

static int IntroducesVptr( const Type *t );

static int HasVtableSym( const char *cls )
{
    char vt[300];
    uint32_t i;
    snprintf( vt, sizeof vt, "__vt__%zu%s", strlen( cls ), cls );
    for ( i = 0; i < g_nsym; i++ ) if ( g_sym[i].type == 1 && !strcmp( g_sym[i].name, vt ) ) return 1;
    return 0;
}

static int IsPolymorphic( const Type *t )
{
    Entry *c;
    if ( HasVtableSym( t->name ) ) return 1;
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
    {
        int ptr;
        Type *b;
        if ( c->tag != TAG_inheritance ) continue;
        if ( ( b = TypeOfRef( c, &ptr ) ) && IsPolymorphic( b ) ) return 1;
    }
    return 0;
}

static int IntroducesVptr( const Type *t )
{
    Entry *c;
    if ( !IsPolymorphic( t ) ) return 0;
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
    {
        int ptr;
        Type *b;
        if ( c->tag != TAG_inheritance ) continue;
        if ( ( b = TypeOfRef( c, &ptr ) ) && IsPolymorphic( b ) ) return 0;
    }
    return 1;
}

static void PlanLayout( Type *t )
{
    Entry *c;
    int cur = 0, maxAlign = 1, i = 0, size, vptrPending, hasBits = 0, nmem = 0, allZero = 1, k;
    if ( t->planned ) return;
    t->planned = 1;
    t->vptrBefore = -1;
    t->align = 4;
    if ( t->e->tag == TAG_typedef || t->e->tag == TAG_enumeration_type ) { int s; SizeAlignOfAttr( t->e, &s, &t->align ); if ( t->e->tag == TAG_enumeration_type ) t->align = 4; return; }
    size = (int)U32( t->e, AT_byte_size, 0 );
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
    {
        if ( c->tag == TAG_inheritance ) allZero = 0;
        if ( c->tag != TAG_member ) continue;
        nmem++;
        if ( MemberOffset( c ) ) allZero = 0;
        if ( U32( c, AT_bit_size, 0 ) ) hasBits = 1;
    }
    if ( nmem >= 2 && allZero )
    {
        /* every member at offset 0: a union (MW's debug info tags it class_type) */
        t->isUnion = 1;
        snprintf( t->kw, sizeof t->kw, "union" );
        t->align = AlignOfEntry( NULL ) * 0 + 1;
        for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) ) { int s, a; if ( c->tag == TAG_member ) { SizeAlignOfAttr( c, &s, &a ); if ( a > t->align ) t->align = a; } }
        if ( RoundUp( size, t->align ) != size ) t->conflict = 1;
        return;
    }
    vptrPending = IntroducesVptr( t );
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
    {
        int s, a;
        if ( c->tag != TAG_inheritance ) continue;
        SizeAlignOfAttr( c, &s, &a );
        if ( a > maxAlign ) maxAlign = a;
        {
            /* an empty base (no members, no vptr) takes no space: MW's empty-base optimization */
            int ptr;
            Type *b = TypeOfRef( c, &ptr );
            int empty = b && !FirstChild( b->e ) && !IsPolymorphic( b );
            if ( !empty ) cur = (int)MemberOffset( c ) + s;
        }
    }
    (void)hasBits;
    for ( c = FirstChild( t->e ); c && i < 256; c = NextChild( t->e, c ) )
    {
        int s, a, act, nat, p;
        const char *vu;
        if ( c->tag != TAG_member ) continue;
        SizeAlignOfAttr( c, &s, &a );
        act = (int)MemberOffset( c );
        if ( U32( c, AT_bit_size, 0 ) )
        {
            /* a bitfield's offset is its storage unit's: it occupies its declared type there, and
               bitfields sharing a unit share the offset */
            /* MW packs by the bytes the bits use: six bits of an unsigned short at 0xa0 leave 0xa1 free
               (ccObj::partFlag); bit offsets count from the least significant bit */
            int used = (int)( ( U32( c, AT_bit_offset, 0 ) + U32( c, AT_bit_size, 0 ) + 7 ) / 8 );
            if ( a > maxAlign ) maxAlign = a;
            if ( act + used > cur ) cur = act + used;
            (void)s;
            i++;
            continue;
        }
        nat = RoundUp( cur, a );
        if ( act > nat && vptrPending && act == RoundUp( RoundUp( cur, 4 ) + 4, a ) )
        {
            t->vptrBefore = i;
            vptrPending = 0;
            nat = act;
            if ( maxAlign < 4 ) maxAlign = 4;
        }
        if ( act > nat )
        {
            /* a VU-shaped member takes the SDK's 16-byte type when 16 explains the gap (8 might too);
               an aligned() on the member would override the type's alignment, so never both */
            if ( IsVuShape( c, &vu ) && RoundUp( cur, 16 ) == act ) p = 16;
            else for ( p = a * 2; p <= 128; p *= 2 ) if ( RoundUp( cur, p ) == act ) break;
            if ( p <= 128 )
            {
                if ( p == 16 && IsVuShape( c, &vu ) ) t->memberVu[i] = 1;
                else t->memberAlign[i] = p;
                a = p;
            }
            else { t->gapBefore[i] = act - nat; t->gapOffset[i] = nat; }
        }
        else if ( act < nat ) t->conflict = 1;
        else if ( a == 4 && IsVuShape( c, &vu ) && act % 16 == 0 && size % 16 == 0 ) { /* aligned by luck: no evidence either way */ }
        if ( a > maxAlign ) maxAlign = a;
        cur = act + s;
        i++;
    }
    if ( vptrPending )
    {
        /* virtuals declared after every data member */
        if ( RoundUp( RoundUp( cur, 4 ) + 4, maxAlign ) <= size ) { cur = RoundUp( cur, 4 ) + 4; t->vptrBefore = i; if ( maxAlign < 4 ) maxAlign = 4; }
    }
    if ( !nmem && !FirstChild( t->e ) && size == 1 && !IntroducesVptr( t ) ) { t->align = 1; return; } /* empty class */
    if ( RoundUp( cur, maxAlign ) < size )
    {
        int p;
        for ( p = maxAlign * 2; p <= 128; p *= 2 ) if ( RoundUp( cur, p ) == size ) break;
        if ( p <= 128 )
        {
            /* a float[4] member that a 16-byte class alignment explains is the VU type */
            int any = 0;
            if ( p == 16 )
            {
                int j = 0;
                for ( c = FirstChild( t->e ); c && j < 256; c = NextChild( t->e, c ) )
                {
                    const char *vu;
                    if ( c->tag != TAG_member ) continue;
                    if ( IsVuShape( c, &vu ) && MemberOffset( c ) % 16 == 0 && !t->memberAlign[j] ) { t->memberVu[j] = 1; any = 1; }
                    j++;
                }
            }
            if ( any ) maxAlign = 16;
            else t->classAlign = p, maxAlign = p;
        }
        else { t->gapBefore[i] = size - cur; t->gapOffset[i] = cur; }
    }
    else if ( RoundUp( cur, maxAlign ) > size ) t->conflict = 1;
    for ( k = 0; k < 256; k++ ) if ( t->memberAlign[k] > maxAlign ) maxAlign = t->memberAlign[k];
    t->align = maxAlign;
}

/* ---------------------------------------------------------------- emission */

typedef struct Header_
{
    char  path[200];
    char *body;
    size_t len, cap;
    char  incs[256][200];
    int   nincs;
    char  fwds[1024][140];
    int   nfwds;
    int   isC;
    struct Header_ *real_;  /* side buffer of a class body: dependencies go to the real header */
} Header;

static Header g_hdr[512];
static int    g_nhdr;
static FILE  *g_refs, *g_expect, *g_report, *g_layout, *g_decls;

static Header *HeaderFor( const char *path )
{
    int i;
    for ( i = 0; i < g_nhdr; i++ ) if ( !strcmp( g_hdr[i].path, path ) ) return &g_hdr[i];
    if ( g_nhdr == 512 ) die( "too many headers" );
    snprintf( g_hdr[g_nhdr].path, 200, "%s", path );
    return &g_hdr[g_nhdr++];
}

static Header *Root( Header *h ) { while ( h->real_ ) h = h->real_; return h; }

static void Append( Header *h, const char *text, size_t n )
{
    if ( h->len + n + 1 > h->cap ) { h->cap = ( h->len + n + 1 ) * 2; h->body = realloc( h->body, h->cap ); }
    memcpy( h->body + h->len, text, n );
    h->len += n;
    h->body[h->len] = 0;
}

static void Emit( Header *h, const char *fmt, ... ) __attribute__( ( format( printf, 2, 3 ) ) );
static void Emit( Header *h, const char *fmt, ... )
{
    va_list ap;
    int n;
    char tmp[4096];
    va_start( ap, fmt );
    n = vsnprintf( tmp, sizeof tmp, fmt, ap );
    va_end( ap );
    if ( h->len + n + 1 > h->cap ) { h->cap = ( h->cap + n + 1 ) * 2; h->body = realloc( h->body, h->cap ); }
    memcpy( h->body + h->len, tmp, n + 1 );
    h->len += n;
}

static void AddInclude( Header *h, const char *path )
{
    int i;
    h = Root( h );
    if ( !strcmp( h->path, path ) ) return;
    for ( i = 0; i < h->nincs; i++ ) if ( !strcmp( h->incs[i], path ) ) return;
    if ( h->nincs < 256 ) snprintf( h->incs[h->nincs++], 200, "%s", path );
}

static void AddForward( Header *h, const Type *t )
{
    int i;
    char decl[140];
    h = Root( h );
    if ( t->e->tag == TAG_typedef || t->e->tag == TAG_enumeration_type || t->outer ) { if ( strcmp( t->header, h->path ) ) AddInclude( h, t->header ); return; }
    snprintf( decl, sizeof decl, "%s %s;", t->kw, t->name );
    for ( i = 0; i < h->nfwds; i++ ) if ( !strcmp( h->fwds[i], decl ) ) return;
    if ( h->nfwds < 1024 ) snprintf( h->fwds[h->nfwds++], 140, "%s", decl );
}

static void EmitType( Header *h, Type *t, int depth );

/* make every type a declaration uses available: by value -> defined first (same header) or included;
   by pointer/reference -> forward declared */
static void Need( Header *h, const Entry *ref, int byValue )
{
    Attr a;
    int ptr;
    Type *ty;
    h = Root( h );
    if ( ( GetAttr( ref, AT_fund_type, &a ) && rd16( a.val ) == 0xa510 ) ||
         ( GetAttr( ref, AT_mod_fund_type, &a ) && rd16( a.val + a.len - 2 ) == 0xa510 ) )
        AddInclude( h, "sdk/sce.h" );
    /* resolves through pointers, arrays and arrays of arrays to the named shared type */
    if ( !( ty = TypeOfRef( ref, &ptr ) ) )
    {
        /* a pointer to a unit-private class still needs its name declared */
        Type *any = TypeOfRefAny( ref, &ptr );
        if ( any && ptr && !any->msl && !any->shared && any->e->tag != TAG_typedef && any->e->tag != TAG_enumeration_type )
        {
            int i;
            char decl[140];
            snprintf( decl, sizeof decl, "%s %s;", any->kw, any->name );
            for ( i = 0; i < h->nfwds; i++ ) if ( !strcmp( h->fwds[i], decl ) ) return;
            if ( h->nfwds < 1024 ) snprintf( h->fwds[h->nfwds++], 140, "%s", decl );
        }
        return;
    }
    if ( byValue && !ptr )
    {
        if ( strcmp( ty->header, h->path ) ) AddInclude( h, ty->header );
        else if ( !ty->nested ) EmitType( h, ty, 0 );
    }
    else
        AddForward( h, ty );
}

/* declaration text for a function from its debug entry; NULL if none */
/* mangled name -> debug entry, for functions and global variables (first definition wins) */
typedef struct { const char *name; Entry *e; } NameIx;
static NameIx *g_fix, *g_vix;
static int     g_nfix, g_nvix;

static int CmpIx( const void *a, const void *b ) { return strcmp( ( (const NameIx *)a )->name, ( (const NameIx *)b )->name ); }

static void BuildIndex( void )
{
    int i;
    Attr a;
    g_fix = malloc( g_numEnt * sizeof( NameIx ) );
    g_vix = malloc( g_numEnt * sizeof( NameIx ) );
    for ( i = 0; i < g_numEnt; i++ )
    {
        if ( !GetAttr( &g_ent[i], AT_MW_mangled, &a ) )
        {
            /* C functions carry no mangled name: index by plain name */
            if ( IsFunc( &g_ent[i] ) && Name( &g_ent[i] ) && GetAttr( &g_ent[i], AT_low_pc, &a ) )
            { g_fix[g_nfix].name = Name( &g_ent[i] ); g_fix[g_nfix++].e = &g_ent[i]; }
            continue;
        }
        if ( IsFunc( &g_ent[i] ) ) { g_fix[g_nfix].name = (const char *)a.val; g_fix[g_nfix++].e = &g_ent[i]; }
        else if ( g_ent[i].tag == TAG_global_variable ) { g_vix[g_nvix].name = (const char *)a.val; g_vix[g_nvix++].e = &g_ent[i]; }
    }
    qsort( g_fix, g_nfix, sizeof( NameIx ), CmpIx );
    qsort( g_vix, g_nvix, sizeof( NameIx ), CmpIx );
}

static Entry *Lookup( NameIx *ix, int n, const char *name )
{
    int lo = 0, hi = n - 1;
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2, c = strcmp( ix[mid].name, name );
        if ( !c )
        {
            while ( mid > 0 && !strcmp( ix[mid - 1].name, name ) ) mid--; /* first in link order */
            return ix[mid].e;
        }
        if ( c < 0 ) lo = mid + 1; else hi = mid - 1;
    }
    return NULL;
}

static Entry *FuncEntry( const char *sym ) { return Lookup( g_fix, g_nfix, sym ); }

static int DemangleParamList( const char *p, char types[][600], int max, int *n );
static int SameTypeLoosely( const char *a, const char *b );

static char g_lastRet[512], g_lastTypes[1024];   /* FuncDecl's return type and parameter types, for refs */

static void FuncDecl( Header *h, const Entry *f, const Mangled *m, const char *declName, int isMember, char *out, size_t cap )
{
    char ret[512], buf[640];
    Entry *c;
    size_t l;
    int first = 1, special = !strcmp( m->base, "__ct" ) || !strcmp( m->base, "__dt" );
    g_lastTypes[0] = 0;
    if ( special ) { ret[0] = 0; g_lastRet[0] = 0; }
    else { TypeOfAttr( f, ret, sizeof ret ); Need( h, f, 1 ); snprintf( g_lastRet, sizeof g_lastRet, "%s", ret ); strncat( ret, " ", sizeof ret - strlen( ret ) - 1 ); }
    snprintf( out, cap, "%s%s(", ret, declName );
    {
        /* parameter types from the mangled name (exact, with const and every parameter), names from
           the debug info matched in order by type; a parameter the debug info dropped stays unnamed */
        static char mt[64][600];
        int nm, k, dwN = 0, di = 0;
        const Entry *dw[64];
        int usable = m->params && DemangleParamList( m->params, mt, 64, &nm );
        /* a qualified type the generator didn't declare (a nested type no member references) can't be
           written: fall back to the debug info's types */
        for ( k = 0; usable && k < nm; k++ )
        {
            const char *q = strstr( mt[k], "::" );
            if ( q )
            {
                char outer[160], inner[160];
                const char *w = mt[k];
                Type *o;
                if ( !strncmp( w, "const ", 6 ) ) w += 6;
                snprintf( outer, sizeof outer, "%.*s", (int)( q - w ), w );
                snprintf( inner, sizeof inner, "%.*s", (int)strcspn( q + 2, " *&:" ), q + 2 );
                if ( !( o = FindType( outer ) ) || !FindNested( o, inner ) ) usable = 0;
            }
            if ( strstr( mt[k], "u_long128" ) ) AddInclude( h, "sdk/sce.h" );
        }
        if ( usable )
        {
            for ( c = FirstChild( f ); c && dwN < 64; c = NextChild( f, c ) )
                if ( c->tag == TAG_formal_parameter && !( isMember && Name( c ) && !strcmp( Name( c ), "this" ) ) ) { dw[dwN++] = c; Need( h, c, 1 ); }
            for ( k = 0; k < nm; k++ )
            {
                char dt[512];
                const char *pn = "";
                if ( !strcmp( mt[k], "..." ) )
                {
                    l = strlen( out ); snprintf( out + l, cap - l, "%s...", k ? ", " : "" );
                    l = strlen( g_lastTypes ); snprintf( g_lastTypes + l, sizeof g_lastTypes - l, "%s...", k ? ", " : "" );
                    continue;
                }
                if ( di < dwN )
                {
                    TypeOfAttr( dw[di], dt, sizeof dt );
                    if ( SameTypeLoosely( dt, mt[k] ) ) { pn = Name( dw[di] ) ? Name( dw[di] ) : ""; di++; }
                }
                /* a class named only in the mangling still needs declaring */
                {
                    char word[160];
                    const char *w = mt[k];
                    Type *ty;
                    if ( !strncmp( w, "const ", 6 ) ) w += 6;
                    snprintf( word, sizeof word, "%.*s", (int)strcspn( w, " *&:" ), w );
                    if ( ( ty = FindType( word ) ) && ty->shared )
                    {
                        if ( strchr( w, '*' ) || strchr( w, '&' ) ) AddForward( h, ty );
                        else if ( strcmp( ty->header, Root( h )->path ) ) AddInclude( h, ty->header );
                    }
                }
                Decl( mt[k], pn, buf, sizeof buf );
                l = strlen( out ); snprintf( out + l, cap - l, "%s%s", k ? ", " : "", buf );
                Decl( mt[k], "", buf, sizeof buf );
                l = strlen( g_lastTypes ); snprintf( g_lastTypes + l, sizeof g_lastTypes - l, "%s%s", k ? ", " : "", buf );
            }
            if ( di < dwN ) fprintf( g_report, "debug parameters not matched to mangled types: %s\n", declName );
            l = strlen( out );
            snprintf( out + l, cap - l, "%s)%s", !nm && !isMember ? "void" : "", m->isConst ? " const" : "" );
            return;
        }
    }
    for ( c = FirstChild( f ); c; c = NextChild( f, c ) )
    {
        if ( c->tag == TAG_formal_parameter )
        {
            char type[512];
            const char *pn = Name( c );
            if ( isMember && pn && !strcmp( pn, "this" ) ) continue;
            TypeOfAttr( c, type, sizeof type );
            Need( h, c, 1 );
            Decl( type, pn ? pn : "", buf, sizeof buf );
            l = strlen( out );
            snprintf( out + l, cap - l, "%s%s", first ? "" : ", ", buf );
            Decl( type, "", buf, sizeof buf );
            l = strlen( g_lastTypes );
            snprintf( g_lastTypes + l, sizeof g_lastTypes - l, "%s%s", first ? "" : ", ", buf );
            first = 0;
        }
        else if ( c->tag == TAG_unspecified_params )
        {
            l = strlen( out );
            snprintf( out + l, cap - l, "%s...", first ? "" : ", " );
            l = strlen( g_lastTypes );
            snprintf( g_lastTypes + l, sizeof g_lastTypes - l, "%s...", first ? "" : ", " );
            first = 0;
        }
    }
    l = strlen( out );
    snprintf( out + l, cap - l, "%s)%s", first && !isMember ? "void" : "", m->isConst ? " const" : "" );
}

/* MW parameter list -> C++ parameter types (no names): enough for declarations without debug info */
static const char *DemangleType( const char *p, char *out, size_t cap )
{
    char pre[64] = "", base[512] = "", post[64] = "";
    int ptr = 0;
    out[0] = 0;
    for ( ;; )
    {
        if ( *p == 'P' ) { strncat( post, " *", sizeof post - strlen( post ) - 1 ); p++; ptr = 1; }
        else if ( *p == 'R' ) { strncat( post, " &", sizeof post - strlen( post ) - 1 ); p++; ptr = 1; }
        else if ( *p == 'C' ) { if ( ptr ) strncat( post, " const", sizeof post - strlen( post ) - 1 ); else strncat( pre, "const ", sizeof pre - strlen( pre ) - 1 ); p++; }
        else if ( *p == 'V' ) { strncat( pre, "volatile ", sizeof pre - strlen( pre ) - 1 ); p++; }
        else break;
    }
    {
        /* MW writes modifiers outermost first: P C i is "const int *"; reverse the pointer suffix */
        char rev[64] = "";
        int n = (int)strlen( post );
        while ( n > 0 )
        {
            int k = n - 1;
            while ( k > 0 && post[k] != ' ' ) k--;
            strncat( rev, post + k, n - k );
            n = k;
        }
        snprintf( post, sizeof post, "%s", rev );
    }
    if ( *p == 'A' || *p == 'F' )
    {
        /* arrays (A<n>_T) and functions (F<params>_R) become declarator forms with @ for the name:
           P A4_f -> "float (*@)[4]", P F v _ s -> "short (*@)()"; one pointer/reference level, or none */
        char dims[128] = "", elem[600], params[600] = "";
        int nptr = 0;
        const char *q;
        for ( q = post; *q; q++ ) if ( *q == '*' || *q == '&' ) nptr++;
        if ( nptr > 1 || strstr( post, "const" ) ) return NULL;
        if ( *p == 'A' )
        {
            while ( *p == 'A' )
            {
                int n = 0;
                p++;
                while ( isdigit( (unsigned char)*p ) ) n = n * 10 + ( *p++ - '0' );
                if ( *p++ != '_' ) return NULL;
                snprintf( dims + strlen( dims ), sizeof dims - strlen( dims ), "[%d]", n );
            }
            if ( !( p = DemangleType( p, elem, sizeof elem ) ) || strchr( elem, '@' ) ) return NULL;
            if ( nptr ) snprintf( out, cap, "%s%s (%c@)%s", pre, elem, strchr( post, '&' ) ? '&' : '*', dims );
            else snprintf( out, cap, "%s%s @%s", pre, elem, dims );
            return p;
        }
        p++;
        if ( *p == 'v' && p[1] == '_' ) p++;
        else
            while ( *p && *p != '_' )
            {
                char t[600];
                if ( !( p = DemangleType( p, t, sizeof t ) ) || strchr( t, '@' ) ) return NULL;
                if ( params[0] ) strncat( params, ", ", sizeof params - strlen( params ) - 1 );
                strncat( params, t, sizeof params - strlen( params ) - 1 );
            }
        if ( *p++ != '_' || !( p = DemangleType( p, elem, sizeof elem ) ) || strchr( elem, '@' ) ) return NULL;
        snprintf( out, cap, "%s (%s@)(%s)", elem, nptr ? ( strchr( post, '&' ) ? "&" : "*" ) : "", params );
        return p;
    }
    switch ( *p )
    {
    case 'U':
        p++;
        snprintf( base, sizeof base, "unsigned %s", *p == 'i' ? "int" : *p == 's' ? "short" : *p == 'c' ? "char" : *p == 'l' ? "long" : *p == 'x' ? "long long" : "?" );
        p++;
        break;
    case 'S': p++; snprintf( base, sizeof base, "signed %s", *p == 'c' ? "char" : "?" ); p++; break;
    case 'i': snprintf( base, sizeof base, "int" ); p++; break;
    case 's': snprintf( base, sizeof base, "short" ); p++; break;
    case 'c': snprintf( base, sizeof base, "char" ); p++; break;
    case 'l': snprintf( base, sizeof base, "long" ); p++; break;
    case 'x': snprintf( base, sizeof base, "long long" ); p++; break;
    case 'f': snprintf( base, sizeof base, "float" ); p++; break;
    case 'd': snprintf( base, sizeof base, "double" ); p++; break;
    case 'b': snprintf( base, sizeof base, "bool" ); p++; break;
    case 'v': snprintf( base, sizeof base, "void" ); p++; break;
    case 'w': snprintf( base, sizeof base, "wchar_t" ); p++; break;
    case 'Q':
    {
        Mangled m;
        int k;
        memset( &m, 0, sizeof m );
        p = ParseQual( p, &m );
        for ( k = 0; k < m.ncls; k++ ) { if ( k ) strncat( base, "::", sizeof base - strlen( base ) - 1 ); strncat( base, m.cls[k], sizeof base - strlen( base ) - 1 ); }
        break;
    }
    default:
        if ( *p == '1' && !isdigit( (unsigned char)p[1] ) && !( p[1] && FindType( (char[]){ p[1], 0 } ) ) )
        {
            /* MW's code for its 128-bit integer (videoDecCreate's u_long128 *data is "P1"), unless
               a one-letter type of that name exists */
            snprintf( base, sizeof base, "u_long128" );
            p++;
        }
        else if ( isdigit( (unsigned char)*p ) )
        {
            int len = 0;
            while ( isdigit( (unsigned char)*p ) ) len = len * 10 + ( *p++ - '0' );
            snprintf( base, sizeof base, "%.*s", len, p );
            p += len;
        }
        else return NULL; /* function pointers, arrays, templates: give up */
    }
    snprintf( out, cap, "%s%s%s", pre, base, post );
    return p;
}

/* parameter types of a mangled list, one per slot; 0 if any type can't be read */
static int DemangleParamList( const char *p, char types[][600], int max, int *n )
{
    *n = 0;
    if ( !strcmp( p, "v" ) ) return 1;
    while ( *p )
    {
        if ( *p == 'e' ) { if ( *n < max ) snprintf( types[( *n )++], 600, "..." ); return 1; }
        if ( *n >= max || !( p = DemangleType( p, types[*n], 600 ) ) ) return 0;
        ( *n )++;
    }
    return 1;
}

/* compare types ignoring cv-qualifiers and spacing: the debug info drops const */
static int SameTypeLoosely( const char *a, const char *b )
{
    char x[600], y[600];
    char da[600], db[600];
    const char *srcs[2] = { da, db };
    char *dsts[2] = { x, y };
    int k;
    Decl( a, "", da, sizeof da );
    Decl( b, "", db, sizeof db );
    for ( k = 0; k < 2; k++ )
    {
        const char *p = srcs[k];
        char *o = dsts[k];
        while ( *p )
        {
            if ( !strncmp( p, "const", 5 ) && !( isalnum( (unsigned char)p[5] ) || p[5] == '_' ) ) { p += 5; continue; }
            if ( !strncmp( p, "volatile", 8 ) && !( isalnum( (unsigned char)p[8] ) || p[8] == '_' ) ) { p += 8; continue; }
            if ( *p != ' ' ) *o++ = *p;
            p++;
        }
        *o = 0;
    }
    /* the debug info writes int for MW's signed int, and long for long: same */
    return !strcmp( x, y );
}

static int DemangleParams( const char *p, char *out, size_t cap )
{
    char t[600];
    int first = 1;
    out[0] = 0;
    if ( !strcmp( p, "v" ) ) return 1;
    while ( *p )
    {
        if ( *p == 'e' ) { strncat( out, first ? "..." : ", ...", cap - strlen( out ) - 1 ); return 1; }
        if ( !( p = DemangleType( p, t, sizeof t ) ) ) return 0;
        if ( !first ) strncat( out, ", ", cap - strlen( out ) - 1 );
        strncat( out, t, cap - strlen( out ) - 1 );
        first = 0;
    }
    return 1;
}

static void SpecialName( const Mangled *m, const char *cls, char *out, size_t cap )
{
    static const struct { const char *mw, *op; } ops[] = {
        { "__as", "operator=" }, { "__eq", "operator==" }, { "__ne", "operator!=" }, { "__pl", "operator+" },
        { "__mi", "operator-" }, { "__ml", "operator*" }, { "__dv", "operator/" }, { "__apl", "operator+=" },
        { "__ami", "operator-=" }, { "__amu", "operator*=" }, { "__adv", "operator/=" }, { "__vc", "operator[]" },
        { "__cl", "operator()" }, { "__lt", "operator<" }, { "__gt", "operator>" }, { "__nw", "operator new" },
        { "__dl", "operator delete" }, { "__nwa", "operator new[]" }, { "__dla", "operator delete[]" }, { NULL, NULL } };
    int i;
    if ( !strcmp( m->base, "__ct" ) ) { snprintf( out, cap, "%s", cls ); return; }
    if ( !strcmp( m->base, "__dt" ) ) { snprintf( out, cap, "~%s", cls ); return; }
    for ( i = 0; ops[i].mw; i++ ) if ( !strcmp( m->base, ops[i].mw ) ) { snprintf( out, cap, "%s", ops[i].op ); return; }
    snprintf( out, cap, "%s", m->base );
}

/* qualified C++ name of a type, Outer::Inner */
static void QualName( const Type *t, char *out, size_t cap )
{
    if ( t->outer ) { char o[256]; QualName( t->outer, o, sizeof o ); snprintf( out, cap, "%s::%s", o, t->name ); }
    else snprintf( out, cap, "%s", t->name );
}

static int IsVirtualSlotOf( const char *sym, const Type *t, int *slotOut )
{
    /* is sym in this class's own vtable? */
    char vt[300];
    uint32_t i;
    char q[256];
    QualName( t, q, sizeof q );
    (void)q;
    snprintf( vt, sizeof vt, "__vt__%zu%s", strlen( t->name ), t->name );
    for ( i = 0; i < g_nsym; i++ )
    {
        int lo = 0, hi = g_nrel32 - 1, k;
        if ( g_sym[i].type != 1 || strcmp( g_sym[i].name, vt ) ) continue;
        while ( lo <= hi ) { int mid = ( lo + hi ) / 2; if ( g_rel32[mid].addr < g_sym[i].addr ) lo = mid + 1; else hi = mid - 1; }
        for ( k = lo; k < g_nrel32 && g_rel32[k].addr < g_sym[i].addr + g_sym[i].size; k++ )
            if ( !strcmp( g_sym[g_rel32[k].sym].name, sym ) ) { *slotOut = (int)( g_rel32[k].addr - g_sym[i].addr ); return 1; }
    }
    return 0;
}

static void EmitMembers( Header *h, Type *t, int depth );

/* refs.cpp is at file scope: a nested type named inside a member's signature needs its class */
static void QualifyNested( const Type *t, char *text, size_t cap )
{
    int i;
    char q[256];
    QualName( t, q, sizeof q );
    for ( i = 0; i < g_ntypes; i++ )
    {
        const Type *n = &g_types[i];
        char out[1024];
        const char *p = text;
        size_t nl = strlen( n->name ), o = 0;
        if ( !n->nested || n->outer != t ) continue;
        while ( *p && o < sizeof out - 300 )
        {
            if ( !strncmp( p, n->name, nl ) && ( p == text || !( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' || p[-1] == ':' ) ) &&
                 !( isalnum( (unsigned char)p[nl] ) || p[nl] == '_' ) )
            {
                o += snprintf( out + o, sizeof out - o, "%s::%s", q, n->name );
                p += nl;
            }
            else out[o++] = *p++;
        }
        out[o] = 0;
        snprintf( text, cap, "%s", out );
    }
}

static void DepsFirst( Header *h, const Entry *agg )
{
    Entry *c;
    for ( c = FirstChild( agg ); c; c = NextChild( agg, c ) )
    {
        Attr a;
        if ( c->tag != TAG_member && c->tag != TAG_inheritance ) continue;
        if ( GetAttr( c, AT_user_def_type, &a ) )
        {
            Entry *ut = At( rd32( a.val ) );
            if ( ut && ( !Name( ut ) || Name( ut )[0] == '@' ) && ( ut->tag == TAG_structure_type || ut->tag == TAG_union_type || ut->tag == TAG_class_type ) )
            { DepsFirst( h, ut ); continue; }
        }
        Need( h, c, 1 );
    }
}

static void EmitAnonymous( Header *h, const Entry *te, const char *memberName, int depth )
{
    Type tmp;
    memset( &tmp, 0, sizeof tmp );
    tmp.e = (Entry *)te;
    PlanLayout( &tmp ); /* MW tags unions class_type: the plan finds them by their offsets */
    snprintf( tmp.kw, sizeof tmp.kw, "%s", te->tag == TAG_union_type || tmp.isUnion ? "union" : "struct" );
    Emit( h, "%*s%s\n%*s{\n", depth * 4, "", tmp.kw, depth * 4, "" );
    EmitMembers( h, &tmp, depth + 1 );
    Emit( h, "%*s} %s;\n", depth * 4, "", memberName );
}

static const char *g_virtBlock; /* EmitClass's virtual declarations, placed where the vptr goes */

static void EmitMembers( Header *h, Type *t, int depth )
{
    Entry *c;
    int idx = -1;
    const char *virt = g_virtBlock;
    g_virtBlock = NULL;
    PlanLayout( t );
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
    {
        char type[512], decl[700];
        const char *mn = Name( c );
        Attr a;
        Entry *ut = NULL;
        const char *vu = NULL;
        if ( c->tag != TAG_member ) continue;
        idx++;
        if ( virt && idx == t->vptrBefore ) { Append( h, "\n", 1 ); Append( h, virt, strlen( virt ) ); Append( h, "\n", 1 ); virt = NULL; }
        if ( idx < 257 && t->gapBefore[idx] )
            Emit( h, "%*sunsigned char unk_%x[%d];%*s// 0x%02x: unknown range (retail layout)\n", depth * 4, "", t->gapOffset[idx],
                  t->gapBefore[idx], 20, "", t->gapOffset[idx] );
        if ( idx < 256 && t->memberVu[idx] ) { IsVuShape( c, &vu ); AddInclude( h, "sdk/sce.h" ); }
        if ( GetAttr( c, AT_user_def_type, &a ) ) ut = At( rd32( a.val ) );
        if ( ut && ( ut->tag == TAG_structure_type || ut->tag == TAG_union_type || ut->tag == TAG_class_type ) &&
             ( !Name( ut ) || Name( ut )[0] == '@' ) )
        {
            EmitAnonymous( h, ut, mn ? mn : "", depth );
            continue;
        }
        Need( h, c, 1 );
        TypeOfAttr( c, type, sizeof type );
        {
            /* a member named like a type hides the type in class scope (newlib's struct _atexit *_atexit):
               spell such a type with its class-key, as C code does with its struct tag */
            Entry *o;
            char word[160];
            size_t wl = strcspn( type, " *&[(" );
            snprintf( word, sizeof word, "%.*s", (int)wl, type );
            for ( o = FirstChild( t->e ); o; o = NextChild( t->e, o ) )
                if ( o->tag == TAG_member && Name( o ) && !strcmp( Name( o ), word ) )
                {
                    Type *ty = FindType( word );
                    char t2[600];
                    snprintf( t2, sizeof t2, "%s %s", ty ? ty->kw : "struct", type );
                    snprintf( type, sizeof type, "%s", t2 );
                    break;
                }
        }
        if ( vu ) snprintf( type, sizeof type, "%s", vu );
        Decl( type, mn ? mn : "?", decl, sizeof decl );
        if ( idx < 256 && t->memberAlign[idx] )
        {
            char d2[760];
            snprintf( d2, sizeof d2, "%s __attribute__( ( aligned( %d ) ) )", decl, t->memberAlign[idx] );
            snprintf( decl, sizeof decl, "%s", d2 );
        }
        if ( U32( c, AT_bit_size, 0 ) )
            Emit( h, "%*s%s : %u;%*s// 0x%02x\n", depth * 4, "", decl, U32( c, AT_bit_size, 0 ),
                  (int)( 40 - (int)strlen( decl ) > 1 ? 40 - (int)strlen( decl ) : 1 ), "", MemberOffset( c ) );
        else
            Emit( h, "%*s%s;%*s// 0x%02x%s\n", depth * 4, "", decl,
                  (int)( 44 - (int)strlen( decl ) > 1 ? 44 - (int)strlen( decl ) : 1 ), "", MemberOffset( c ),
                  mn && !strncmp( mn, "pad", 3 ) ? " (named so in the retail debug info)" : "" );
    }
    idx++;
    if ( idx < 257 && t->gapBefore[idx] )
        Emit( h, "%*sunsigned char unk_%x[%d];%*s// 0x%02x: unknown range (retail layout)\n", depth * 4, "", t->gapOffset[idx],
              t->gapBefore[idx], 20, "", t->gapOffset[idx] );
    if ( virt ) { Append( h, "\n", 1 ); Append( h, virt, strlen( virt ) ); Append( h, "\n", 1 ); }
}

static void EmitClass( Header *h, Type *t, int depth )
{
    Entry *c;
    int nb = 0, j, nvirt = 0, i;
    char q[256];
    typedef struct { int slot; char text[900]; } Decl_;
    /* per call, not static: emitting a signature can emit a dependency class, which re-enters here */
    Decl_ *virt = calloc( 256, sizeof( Decl_ ) ), *other = calloc( 512, sizeof( Decl_ ) );
    int nother = 0;

    Header side, *real = h;
    memset( &side, 0, sizeof side );
    snprintf( side.path, sizeof side.path, "%s", h->path );
    side.real_ = h;
    h = &side;
    QualName( t, q, sizeof q );
    /* bases first */
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) ) if ( c->tag == TAG_inheritance ) Need( h, c, 1 );
    /* nested classes are defined inside: make their dependencies available before we open */
    Emit( h, "\n%*s%s %s", depth * 4, "", t->kw, t->name );
    for ( c = FirstChild( t->e ); c; c = NextChild( t->e, c ) )
        if ( c->tag == TAG_inheritance )
        {
            char type[512];
            TypeOfAttr( c, type, sizeof type );
            Emit( h, "%s public %s", nb++ ? "," : " :", type );
        }
    Emit( h, "\n%*s{   // size 0x%x\n", depth * 4, "", U32( t->e, AT_byte_size, 0 ) );
    if ( !strcmp( t->kw, "class" ) ) Emit( h, "%*spublic:\n", depth * 4, "" );

    /* nested types */
    for ( i = 0; i < g_ntypes; i++ ) if ( g_types[i].nested && g_types[i].outer == t && !g_types[i].emitted ) EmitType( h, &g_types[i], depth + 1 );

    /* methods */
    for ( j = 0; j < g_nfn; j++ )
    {
        Mangled m;
        Entry *f;
        char name[300], text[900];
        int slot, k, dup = 0;
        if ( strcmp( g_fn[j].kind, "game" ) && strcmp( g_fn[j].kind, "inline" ) ) continue;
        {
            char mq[512];
            if ( !Demangle( g_fn[j].sym, &m ) || !m.isFunc || !m.ncls ) continue;
            QualOfMangled( &m, mq, sizeof mq );
            if ( strcmp( mq, q ) ) continue;
        }
        SpecialName( &m, t->name, name, sizeof name );
        f = FuncEntry( g_fn[j].sym );
        if ( f )
        {
            /* static comes from the mangling (S before F): MW leaves out 'this' when a body doesn't use it */
            int isStatic = m.isStatic;
            FuncDecl( h, f, &m, name, 1, text, sizeof text );
            if ( isStatic ) { char t2[900]; snprintf( t2, sizeof t2, "static %s", text ); snprintf( text, sizeof text, "%s", t2 ); }
        }
        else if ( m.params && DemangleParams( m.params, text + 600, 300 ) )
        {
            char ps[300];
            snprintf( ps, sizeof ps, "%s", text + 600 );
            /* no debug entry: the return type is unknown unless it's a constructor/destructor */
            if ( strcmp( m.base, "__ct" ) && strcmp( m.base, "__dt" ) )
                fprintf( g_report, "no debug signature, return type guessed void: %s\n", g_fn[j].sym );
            snprintf( text, 600, "%s%s(%s)%s", strcmp( m.base, "__ct" ) && strcmp( m.base, "__dt" ) ? "void " : "", name, ps, m.isConst ? " const" : "" );
        }
        else
        {
            snprintf( text, sizeof text, "%s( /* TODO: params of %s */ )", name, g_fn[j].sym );
            fprintf( g_report, "no debug signature: %s\n", g_fn[j].sym );
        }
        {
            /* the definition head for scaffold: Q::name(...), without static */
            const char *body = !strncmp( text, "static ", 7 ) ? text + 7 : text;
            const char *at = strstr( body, name );
            if ( at ) fprintf( g_decls, "%s\t%.*s%s::%s\n", g_fn[j].sym, (int)( at - body ), body, q, at );
        }
        for ( k = 0; k < nother; k++ ) if ( !strcmp( other[k].text, text ) ) dup = 1;
        for ( k = 0; k < nvirt; k++ ) if ( !strcmp( virt[k].text, text ) ) dup = 1;
        if ( dup ) continue; /* e.g. a constructor emitted in several overlays */
        if ( IsVirtualSlotOf( g_fn[j].sym, t, &slot ) && nvirt < 256 ) { virt[nvirt].slot = slot; snprintf( virt[nvirt++].text, 900, "%s", text ); }
        else
        {
            if ( nother < 512 ) snprintf( other[nother++].text, 900, "%s", text );
            /* a typed pointer to it makes the compiler reference its mangled name: ctors, dtors and
               virtuals can't be referenced this way, nor members without a debug signature */
            if ( f && g_lastRet[0] && !strchr( g_lastRet, '@' ) )
            {
                static int nref;
                QualifyNested( t, g_lastRet, sizeof g_lastRet );
                QualifyNested( t, g_lastTypes, sizeof g_lastTypes );
                if ( m.isStatic ) fprintf( g_refs, "%s (*g_ref%d)(%s) = &%s::%s;\n", g_lastRet, nref++, g_lastTypes, q, name );
                else fprintf( g_refs, "%s (%s::*g_ref%d)(%s)%s = &%s::%s;\n", g_lastRet, q, nref++, g_lastTypes, m.isConst ? " const" : "", q, name );
                fprintf( g_expect, "%s\n", g_fn[j].sym );
            }
        }
    }
    /* virtuals in slot order */
    for ( i = 1; i < nvirt; i++ ) for ( j = i; j > 0 && virt[j].slot < virt[j - 1].slot; j-- ) { Decl_ tmp = virt[j]; virt[j] = virt[j - 1]; virt[j - 1] = tmp; }
    PlanLayout( t );
    char *block = calloc( 1, 65536 );
    {
        size_t bl = 0;
        for ( i = 0; i < nvirt; i++ )
            bl += snprintf( block + bl, 65536 - bl, "%*svirtual %s;\n", ( depth + 1 ) * 4, "", virt[i].text );
        if ( bl ) block[bl - 1] = 0; /* EmitMembers adds the newline */
        if ( t->vptrBefore >= 0 && nvirt ) g_virtBlock = block;
        else if ( nvirt ) { Append( h, block, strlen( block ) ); Append( h, "\n", 1 ); }
    }
    for ( i = 0; i < nother; i++ ) Emit( h, "%*s%s;\n", ( depth + 1 ) * 4, "", other[i].text );

    /* static data members: OBJECT symbols name__<n>Class */
    for ( i = 0; i < (int)g_nsym; i++ )
    {
        Mangled m;
        int k;
        char mq[512];
        if ( g_sym[i].type != 1 || !Demangle( g_sym[i].name, &m ) || m.isFunc || !m.ncls ) continue;
        QualOfMangled( &m, mq, sizeof mq );
        if ( strcmp( mq, q ) ) continue;
        if ( !strncmp( m.base, "__vt", 4 ) || !strncmp( m.base, "__RTTI", 6 ) || !strncmp( m.base, "__ti", 4 ) ) continue;
        /* the type comes from the debug entry of that variable, if any */
        {
            Entry *v = Lookup( g_vix, g_nvix, g_sym[i].name );
            (void)k;
            if ( v )
            {
                char type[512], decl[700];
                Need( h, v, 1 );
                TypeOfAttr( v, type, sizeof type );
                Decl( type, m.base, decl, sizeof decl );
                Emit( h, "%*sstatic %s;\n", ( depth + 1 ) * 4, "", decl );
            }
            else Emit( h, "%*s// static %s: type unknown (%s)\n", ( depth + 1 ) * 4, "", m.base, g_sym[i].name );
        }
    }
    if ( nvirt + nother ) Emit( h, "\n" );
    {
        static int nl;
        fprintf( g_layout, "typedef char g_size%d[ sizeof( %s ) == 0x%x ? 1 : -1 ]; // %s\n", nl++, q, U32( t->e, AT_byte_size, 0 ), q );
    }
    EmitMembers( h, t, depth + 1 );
    if ( t->classAlign ) Emit( h, "%*s} __attribute__( ( aligned( %d ) ) ); // alignment from the retail layout\n", depth * 4, "", t->classAlign );
    else Emit( h, "%*s};\n", depth * 4, "" );
    if ( t->conflict ) fprintf( g_report, "LAYOUT CONFLICT (a member sits before where the ABI puts it): %s\n", q );
    /* every dependency has been written to the real header by now: the body follows it */
    if ( side.body ) Append( real, side.body, side.len );
    free( side.body );
    free( virt );
    free( other );
    free( block );
}

static void EmitType( Header *h, Type *t, int depth )
{
    if ( t->emitted || t->visiting ) return;
    if ( !depth && t->outer ) return; /* emitted inside its outer class */
    t->visiting = 1;
    if ( t->e->tag == TAG_typedef )
    {
        char type[512], decl[700];
        Attr a;
        Entry *target = GetAttr( t->e, AT_user_def_type, &a ) ? At( rd32( a.val ) ) : NULL;
        if ( target && ( target->tag == TAG_structure_type || target->tag == TAG_union_type || target->tag == TAG_class_type ) &&
             ( !Name( target ) || Name( target )[0] == '@' ) )
        {
            /* typedef struct { ... } name; */
            Type tmp;
            Header side;
            memset( &tmp, 0, sizeof tmp );
            memset( &side, 0, sizeof side );
            snprintf( side.path, sizeof side.path, "%s", h->path );
            side.real_ = Root( h );
            tmp.e = target;
            DepsFirst( Root( h ), target );
            Emit( &side, "\n%*stypedef %s\n%*s{   // size 0x%x\n", depth * 4, "", target->tag == TAG_union_type ? "union" : "struct",
                  depth * 4, "", U32( target, AT_byte_size, 0 ) );
            EmitMembers( &side, &tmp, depth + 1 );
            Emit( &side, "%*s} %s;\n", depth * 4, "", t->name );
            {
                static int nt;
                char qn[256];
                QualName( t, qn, sizeof qn );
                fprintf( g_layout, "typedef char g_tsize%d[ sizeof( %s ) == 0x%x ? 1 : -1 ]; // %s\n", nt++, qn, U32( target, AT_byte_size, 0 ), qn );
            }
            Append( h, side.body, side.len );
            free( side.body );
            t->visiting = 0;
            t->emitted = 1;
            return;
        }
        Need( h, t->e, 1 );
        TypeOfAttr( t->e, type, sizeof type );
        Decl( type, t->name, decl, sizeof decl );
        Emit( h, "\n%*stypedef %s;\n", depth * 4, "", decl );
    }
    else if ( t->e->tag == TAG_enumeration_type )
    {
        Attr a;
        Emit( h, "\n%*senum %s\n%*s{\n", depth * 4, "", t->name, depth * 4, "" );
        if ( GetAttr( t->e, AT_element_list, &a ) )
        {
            const uint8_t *items[2048], *p = a.val, *end = a.val + a.len;
            int k = 0;
            while ( p < end && k < 2048 ) { items[k++] = p; p += 4 + strlen( (const char *)p + 4 ) + 1; }
            while ( k-- ) Emit( h, "%*s%s = %d,\n", ( depth + 1 ) * 4, "", (const char *)items[k] + 4, (int32_t)rd32( items[k] ) );
        }
        Emit( h, "%*s};\n", depth * 4, "" );
    }
    else
        EmitClass( h, t, depth );
    t->visiting = 0;
    t->emitted = 1;
}

static void EmitFreeFunctions( void )
{
    int j;
    for ( j = 0; j < g_nfn; j++ )
    {
        Mangled m;
        Entry *f;
        Header *h;
        char hp[200], text[900], name[300];
        int isC;
        if ( strcmp( g_fn[j].kind, "game" ) || !strcmp( g_fn[j].unit, "?" ) || strncmp( g_fn[j].sym, "__sinit_", 8 ) == 0 ) continue;
        isC = !Demangle( g_fn[j].sym, &m );
        if ( !isC && ( m.ncls || !m.isFunc ) ) continue;
        if ( !( f = FuncEntry( g_fn[j].sym ) ) ) continue;
        if ( f->tag == TAG_subroutine ) continue; /* static: declared in its own unit */
        HeaderOfUnit( g_fn[j].unit, hp, sizeof hp );
        h = HeaderFor( hp );
        if ( isC ) { memset( &m, 0, sizeof m ); snprintf( m.base, sizeof m.base, "%s", g_fn[j].sym ); h->isC = 1; }
        SpecialName( &m, "", name, sizeof name );
        FuncDecl( h, f, &m, name, 0, text, sizeof text );
        Emit( h, "%s%s;\n", isC ? "extern \"C\" " : "", text );
        fprintf( g_decls, "%s\t%s\n", g_fn[j].sym, text );
        if ( g_lastRet[0] && !strchr( g_lastRet, '@' ) )
        {
            static int nfref;
            fprintf( g_refs, "%s (*g_fref%d)(%s) = &%s;\n", g_lastRet, nfref++, g_lastTypes, isC ? g_fn[j].sym : name );
            fprintf( g_expect, "%s\n", g_fn[j].sym );
        }
    }
}

static void MkdirP( const char *path )
{
    char tmp[1024], *p;
    snprintf( tmp, sizeof tmp, "%s", path );
    for ( p = tmp + 1; *p; p++ ) if ( *p == '/' ) { *p = 0; mkdir( tmp, 0755 ); *p = '/'; }
}

static void WriteHeaders( const char *outDir )
{
    int i, k;
    for ( i = 0; i < g_nhdr; i++ )
    {
        Header *h = &g_hdr[i];
        char path[1200], guard[256], *g;
        FILE *f;
        const char *base = strrchr( h->path, '/' ) ? strrchr( h->path, '/' ) + 1 : h->path;
        snprintf( path, sizeof path, "%s/%s", outDir, h->path );
        MkdirP( path );
        if ( !( f = fopen( path, "w" ) ) ) die( "cannot write header" );
        snprintf( guard, sizeof guard, "%s", base );
        for ( g = guard; *g; g++ ) *g = isalnum( (unsigned char)*g ) ? toupper( (unsigned char)*g ) : '_';
        fprintf( f, "// %s -- %s\n//\n// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.\n\n",
                 base, !strcmp( h->path, "sdk/sce.h" ) ? "SCE library declarations, reconstructed from retail debug info (no SDK headers available)"
                                                      : "declarations shared by this module" );
        fprintf( f, "// The debug info doesn't record class vs struct: plain data is written struct, the rest class;\n"
                    "// member access isn't recorded either, so everything is public.\n\n" );
        fprintf( f, "#ifndef %s\n#define %s\n\n", guard, guard );
        for ( k = 0; k < h->nincs; k++ ) fprintf( f, "#include \"%s\"\n", h->incs[k] );
        if ( h->nincs ) fprintf( f, "\n" );
        if ( !strcmp( h->path, "sdk/sce.h" ) )
            fprintf( f, "// eetypes.h: MW records every 128-bit integer with one debug type; SCE's name for it\n"
                        "typedef unsigned int u_long128 __attribute__( ( mode( TI ) ) );\n\n"
                        "// libvu0.h: the VU vector and matrix types, 16-byte aligned; the debug info records them\n"
                        "// as plain arrays, the retail layouts show the alignment\n"
                        "typedef int   sceVu0IVECTOR[4] __attribute__( ( aligned( 16 ) ) );\n"
                        "typedef float sceVu0FVECTOR[4] __attribute__( ( aligned( 16 ) ) );\n"
                        "typedef float sceVu0FMATRIX[4][4] __attribute__( ( aligned( 16 ) ) );\n"
                        "typedef int   sceVu0IMATRIX[4][4] __attribute__( ( aligned( 16 ) ) );\n\n" );
        for ( k = 0; k < h->nfwds; k++ ) fprintf( f, "%s\n", h->fwds[k] );
        fprintf( f, "%s\n#endif // %s\n", h->body ? h->body : "", guard );
        fclose( f );
    }
}

int main( int argc, char **argv )
{
    char path[1200];
    int i;
    if ( argc != 4 ) { fprintf( stderr, "usage: headergen ELF FUNCTIONS.tsv OUTDIR\n" ); return 2; }
    LoadElf( argv[1] );
    ParseAll();
    LoadSymbols();
    LoadFunctions( argv[2] );
    BuildIndex();
    mkdir( "build", 0755 );
    mkdir( "build/headergen", 0755 );
    g_report = fopen( "build/headergen/report.txt", "w" );
    g_refs = fopen( "build/headergen/refs.cpp", "w" );
    g_expect = fopen( "build/headergen/expected.txt", "w" );
    g_layout = fopen( "build/headergen/layout.cpp", "w" );
    g_decls = fopen( "build/headergen/decls.tsv", "w" );
    if ( !g_report || !g_refs || !g_expect || !g_layout || !g_decls ) die( "cannot write build/headergen" );
    Collect( g_report );
    BreakCycles( g_report );
    for ( i = 0; i < g_ntypes; i++ ) if ( g_types[i].shared ) PlanLayout( &g_types[i] );
    /* emit every shared type into its header (dependencies first, through Need) */
    for ( i = 0; i < g_ntypes; i++ )
        if ( g_types[i].shared && !g_types[i].outer ) EmitType( HeaderFor( g_types[i].header ), &g_types[i], 0 );
    EmitFreeFunctions();
    WriteHeaders( argv[3] );
    /* refs.cpp: include everything, take every declared function's address */
    {
        FILE *r = fopen( "build/headergen/refs.cpp.head", "w" );
        for ( i = 0; i < g_nhdr; i++ ) fprintf( r, "#include \"%s\"\n", g_hdr[i].path );
        fclose( r );
    }
    fclose( g_refs );
    fclose( g_expect );
    fclose( g_layout );
    fclose( g_decls );
    fprintf( g_report, "%d types, %d headers\n", g_ntypes, g_nhdr );
    fclose( g_report );
    snprintf( path, sizeof path, "%d types into %d headers; see build/headergen/report.txt", g_ntypes, g_nhdr );
    puts( path );
    return 0;
}

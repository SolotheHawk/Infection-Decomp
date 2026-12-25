/*
 * dwarf1.c -- read the Metrowerks DWARF 1 debug info of the retail ELF.
 *
 *   dwarf1 units  ELF               one line per function: overlay, addr, size, unit, name, mangled
 *   dwarf1 func   ELF NAME|ADDR     C-like prototype, parameters, locals and blocks of one function
 *   dwarf1 type   ELF NAME          C-like layout of a struct/class/union/enum/typedef
 *   dwarf1 types  ELF UNIT          every named aggregate referenced by one unit's functions
 *   dwarf1 raw    ELF OFFSET        raw attribute dump of one entry and its children
 *
 * Metrowerks emits one compile unit per function; the unit's name is the source file.
 * Little-endian ELF32 only.
 */
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the command-line modes: unused when another tool includes this file as a library (DWARF1_NO_MAIN) */
#ifdef DWARF1_NO_MAIN
#define MODE static __attribute__( ( unused ) )
#else
#define MODE static
#endif

/* tags */
#define TAG_array_type          0x01
#define TAG_class_type          0x02
#define TAG_enumeration_type    0x04
#define TAG_formal_parameter    0x05
#define TAG_global_subroutine   0x06
#define TAG_global_variable     0x07
#define TAG_lexical_block       0x0b
#define TAG_local_variable      0x0c
#define TAG_member              0x0d
#define TAG_pointer_type        0x0f
#define TAG_compile_unit        0x11
#define TAG_structure_type      0x13
#define TAG_subroutine          0x14
#define TAG_subroutine_type     0x15
#define TAG_typedef             0x16
#define TAG_union_type          0x17
#define TAG_unspecified_params  0x18
#define TAG_inheritance         0x1c
#define TAG_ptr_to_member_type  0x1f
#define TAG_MW_overlay          0x4080

/* attributes (name << 4 | form) */
#define AT_sibling          0x0012
#define AT_location         0x0023
#define AT_name             0x0038
#define AT_fund_type        0x0055
#define AT_mod_fund_type    0x0063
#define AT_user_def_type    0x0072
#define AT_mod_u_d_type     0x0083
#define AT_subscr_data      0x00a3
#define AT_byte_size        0x00b6
#define AT_bit_offset       0x00c5
#define AT_bit_size         0x00d6
#define AT_element_list     0x00f4
#define AT_low_pc           0x0111
#define AT_high_pc          0x0121
#define AT_member           0x0142
#define AT_MW_mangled       0x2008
#define AT_MW_overlay_id    0x2296
#define AT_MW_overlay_name  0x22a8

typedef struct
{
    uint32_t off;       /* offset in .debug */
    uint32_t len;
    uint16_t tag;
    uint32_t sibling;   /* absolute offset, 0 if none */
    int      overlay;   /* 0 = main */
} Entry;

static uint8_t  *g_elf;
static uint8_t  *g_dbg;
static uint32_t  g_dbgSize;
static Entry    *g_ent;
static int       g_numEnt;
static char      g_ovlName[8][32] = { "main" };

static uint16_t rd16( const uint8_t *p ) { return p[0] | p[1] << 8; }
static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static void die( const char *msg ) { fprintf( stderr, "dwarf1: %s\n", msg ); exit( 1 ); }

/* ---------------------------------------------------------------- ELF */

/* an object (`-g` gives each function its own section) has one .debug section per section of code or data,
   each referring to the others through .rel.debug: join them in section order and apply the R_MIPS_32
   relocations against .debug sections, so references are offsets into the joined buffer as in a linked ELF */
static void LinkObjDebug( uint32_t shoff, uint32_t shnum, const uint8_t *shstr )
{
    uint32_t *base = calloc( shnum, 4 ), total = 0, i, k, symtab = 0;
    uint8_t *buf;
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        if ( rd32( sh + 4 ) == 2 ) symtab = i;
        if ( !strcmp( (const char *)shstr + rd32( sh ), ".debug" ) ) { base[i] = total; total += rd32( sh + 20 ); }
    }
    buf = malloc( total ? total : 1 );
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        if ( !strcmp( (const char *)shstr + rd32( sh ), ".debug" ) ) memcpy( buf + base[i], g_elf + rd32( sh + 16 ), rd32( sh + 20 ) );
    }
    for ( i = 0; i < shnum && symtab; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40, *tsh, *syms, *r;
        uint32_t tgt = rd32( sh + 28 );
        if ( rd32( sh + 4 ) != 9 || tgt >= shnum ) continue; /* SHT_REL */
        tsh = g_elf + shoff + tgt * 40;
        if ( strcmp( (const char *)shstr + rd32( tsh ), ".debug" ) ) continue;
        syms = g_elf + rd32( g_elf + shoff + symtab * 40 + 16 );
        for ( k = 0; k < rd32( sh + 20 ) / 8; k++ )
        {
            const uint8_t *sym;
            uint32_t at, ss;
            r = g_elf + rd32( sh + 16 ) + k * 8;
            if ( ( rd32( r + 4 ) & 0xff ) != 2 ) continue; /* R_MIPS_32 */
            sym = syms + ( rd32( r + 4 ) >> 8 ) * 16;
            ss = rd16( sym + 14 );
            if ( ss >= shnum || strcmp( (const char *)shstr + rd32( g_elf + shoff + ss * 40 ), ".debug" ) ) continue;
            at = base[tgt] + rd32( r );
            if ( at + 4 > total ) continue;
            {
                uint32_t v = rd32( buf + at ) + rd32( sym + 4 ) + base[ss];
                buf[at] = v; buf[at + 1] = v >> 8; buf[at + 2] = v >> 16; buf[at + 3] = v >> 24;
            }
        }
    }
    g_dbg = buf; g_dbgSize = total;
    free( base );
}

static void LoadElf( const char *path )
{
    FILE *f = fopen( path, "rb" );
    long  size;
    uint32_t shoff, shnum, shstrndx, i;
    const uint8_t *sh, *shstr;

    if ( !f ) die( "cannot open ELF" );
    fseek( f, 0, SEEK_END ); size = ftell( f ); fseek( f, 0, SEEK_SET );
    g_elf = malloc( size );
    if ( fread( g_elf, 1, size, f ) != (size_t)size ) die( "short read" );
    fclose( f );

    shoff = rd32( g_elf + 0x20 ); shnum = rd16( g_elf + 0x30 ); shstrndx = rd16( g_elf + 0x32 );
    shstr = g_elf + rd32( g_elf + shoff + shstrndx * 40 + 16 );
    for ( i = 0; i < shnum; i++ )
    {
        sh = g_elf + shoff + i * 40;
        if ( !strcmp( (const char *)shstr + rd32( sh ), ".debug" ) )
        {
            g_dbg = g_elf + rd32( sh + 16 );
            g_dbgSize = rd32( sh + 20 );
        }
    }
    if ( rd16( g_elf + 0x10 ) == 1 ) LinkObjDebug( shoff, shnum, shstr ); /* ET_REL: an object */
    if ( !g_dbg ) die( "no .debug section" );
}

/* ---------------------------------------------------------------- entries */

typedef struct { uint16_t at; const uint8_t *val; uint32_t len; } Attr;

/* iterate attributes of entry e; returns 0 when done */
static int NextAttr( const Entry *e, const uint8_t **cursor, Attr *a )
{
    const uint8_t *p = *cursor, *end = g_dbg + e->off + e->len;
    if ( p >= end ) return 0;
    a->at = rd16( p ); p += 2;
    switch ( a->at & 0xf )
    {
    case 1: case 2: case 6: a->val = p; a->len = 4; p += 4; break;
    case 5: a->val = p; a->len = 2; p += 2; break;
    case 7: a->val = p; a->len = 8; p += 8; break;
    case 3: a->len = rd16( p ); a->val = p + 2; p += 2 + a->len; break;
    case 4: a->len = rd32( p ); a->val = p + 4; p += 4 + a->len; break;
    case 8: a->val = p; a->len = strlen( (const char *)p ); p += a->len + 1; break;
    default: return 0;
    }
    *cursor = p;
    return 1;
}

static int GetAttr( const Entry *e, uint16_t at, Attr *out )
{
    const uint8_t *c = g_dbg + e->off + 6;
    Attr a;
    while ( NextAttr( e, &c, &a ) )
        if ( a.at == at ) { *out = a; return 1; }
    return 0;
}

static const char *Name( const Entry *e )
{
    Attr a;
    return GetAttr( e, AT_name, &a ) ? (const char *)a.val : NULL;
}

static uint32_t U32( const Entry *e, uint16_t at, uint32_t dflt )
{
    Attr a;
    if ( !GetAttr( e, at, &a ) ) return dflt;
    return a.len == 2 ? rd16( a.val ) : rd32( a.val );
}

static void ParseAll( void )
{
    uint32_t p = 0;
    int cap = 1 << 19, overlay = 0;
    g_ent = malloc( cap * sizeof( Entry ) );
    while ( p + 4 <= g_dbgSize )
    {
        uint32_t len = rd32( g_dbg + p );
        Entry *e;
        Attr a;
        if ( len < 8 ) { p += len < 4 ? 4 : len; continue; }
        if ( g_numEnt == cap ) { cap *= 2; g_ent = realloc( g_ent, cap * sizeof( Entry ) ); }
        e = &g_ent[g_numEnt++];
        e->off = p; e->len = len; e->tag = rd16( g_dbg + p + 4 );
        e->sibling = U32( e, AT_sibling, 0 );
        if ( e->tag == TAG_MW_overlay )
        {
            overlay = (int)U32( e, AT_MW_overlay_id, 0 );
            if ( overlay > 0 && overlay < 8 && GetAttr( e, AT_MW_overlay_name, &a ) )
                snprintf( g_ovlName[overlay], 32, "%s", (const char *)a.val );
        }
        e->overlay = overlay;
        p += len;
    }
}

static Entry *At( uint32_t off )
{
    int lo = 0, hi = g_numEnt - 1;
    while ( lo <= hi )
    {
        int mid = ( lo + hi ) / 2;
        if ( g_ent[mid].off == off ) return &g_ent[mid];
        if ( g_ent[mid].off < off ) lo = mid + 1; else hi = mid - 1;
    }
    return NULL;
}

/* children: entries after e, up to e's sibling, walking sibling links */
static Entry *FirstChild( const Entry *e )
{
    Entry *c = (Entry *)e + 1;
    if ( c >= g_ent + g_numEnt || !e->sibling || c->off >= e->sibling ) return NULL;
    return c;
}

static Entry *NextChild( const Entry *parent, const Entry *c )
{
    Entry *n;
    if ( !c->sibling || c->sibling >= parent->sibling ) return NULL;
    n = At( c->sibling );
    if ( !n ) /* sibling may point at a null entry: take the next real one */
    {
        int i = (int)( c - g_ent ) + 1;
        while ( i < g_numEnt && g_ent[i].off < c->sibling ) i++;
        if ( i >= g_numEnt || g_ent[i].off >= parent->sibling ) return NULL;
        n = &g_ent[i];
    }
    return n;
}

/* ---------------------------------------------------------------- types */

static const char *FundName( uint16_t ft )
{
    switch ( ft )
    {
    case 0x01: return "char";
    case 0x02: return "signed char";
    case 0x03: return "unsigned char";
    case 0x04: return "short";
    case 0x05: return "short";
    case 0x06: return "unsigned short";
    case 0x07: return "int";
    case 0x08: return "int";
    case 0x09: return "unsigned int";
    case 0x0a: return "long";
    case 0x0b: return "long";
    case 0x0c: return "unsigned long";
    case 0x0d: return "void *";
    case 0x0e: return "float";
    case 0x0f: return "double";
    case 0x10: return "long double";
    case 0x14: return "void";
    case 0x15: return "bool";
    case 0x8008: return "long long";
    case 0x8108: return "signed long long";
    case 0x8208: return "unsigned long long";
    case 0xa510: return "u_long128"; /* MW records every 128-bit integer as 0xa510; SCE spells it u_long128 */
    }
    {
        static char buf[8][24];
        static int  n;
        char *b = buf[n++ & 7];
        snprintf( b, 24, "__ft_%04x", ft );
        return b;
    }
}

static void TypeName( const Entry *e, char *out, size_t cap );

/* render a type reference by entry offset */
static void UdtName( uint32_t ref, char *out, size_t cap )
{
    Entry *t = At( ref );
    if ( !t ) { snprintf( out, cap, "<?%x>", ref ); return; }
    TypeName( t, out, cap );
}

/* modifiers come first in the block, innermost last; apply outermost-last order */
static void ApplyMods( const uint8_t *mods, int n, char *base, size_t cap )
{
    char tmp[512];
    int i;
    for ( i = n - 1; i >= 0; i-- )
    {
        char *at = strchr( base, '@' );
        if ( at && ( mods[i] == 1 || mods[i] == 2 ) )
        {
            /* function type "R (@)(P)": a pointer goes on the declarator, "R (*@)(P)" */
            snprintf( tmp, sizeof tmp, "%.*s%c%s", (int)( at - base ), base, mods[i] == 1 ? '*' : '&', at );
            snprintf( base, cap, "%s", tmp );
            continue;
        }
        switch ( mods[i] )
        {
        case 1: snprintf( tmp, sizeof tmp, "%s *", base ); break;
        case 2: snprintf( tmp, sizeof tmp, "%s &", base ); break;
        case 3: snprintf( tmp, sizeof tmp, "const %s", base ); break;
        case 4: snprintf( tmp, sizeof tmp, "volatile %s", base ); break;
        default: snprintf( tmp, sizeof tmp, "%s /*mod%d*/", base, mods[i] ); break;
        }
        snprintf( base, cap, "%s", tmp );
    }
}

/* An entry's type attribute (variables, members, parameters, returns, typedefs, pointer types): one of
   fund_type, user_def_type, mod_fund_type (modifiers, then a fundamental type) or mod_u_d_type
   (modifiers, then an entry reference). Returns 0 for an entry without one (void). */
static int TypeAttr( const Entry *e, Attr *out )
{
    return GetAttr( e, AT_fund_type, out ) || GetAttr( e, AT_user_def_type, out ) ||
           GetAttr( e, AT_mod_fund_type, out ) || GetAttr( e, AT_mod_u_d_type, out );
}

/* The entry a type attribute refers to (NULL for a fundamental type), and whether a pointer or
   reference modifier comes between. */
static inline Entry *AttrTarget( const Attr *a, int *viaPtr )
{
    int k, mods = a->at == AT_mod_fund_type ? (int)a->len - 2 : a->at == AT_mod_u_d_type ? (int)a->len - 4 : 0;
    *viaPtr = 0;
    for ( k = 0; k < mods; k++ ) if ( a->val[k] == 1 || a->val[k] == 2 ) *viaPtr = 1;
    if ( a->at == AT_user_def_type ) return At( rd32( a->val ) );
    if ( a->at == AT_mod_u_d_type ) return At( rd32( a->val + a->len - 4 ) );
    return NULL;
}

/* The fundamental type a type attribute names, or 0 if it names an entry. */
static inline uint16_t AttrFund( const Attr *a )
{
    if ( a->at == AT_fund_type ) return rd16( a->val );
    if ( a->at == AT_mod_fund_type ) return rd16( a->val + a->len - 2 );
    return 0;
}

/* An array type: its dimensions and its element type. The subscript data holds one FT_C_C entry
   (format 0: index type, low, high bound) per dimension, then the element type as an attribute
   (format 8), which is returned in the same form GetAttr gives. Other formats don't occur here. */
typedef struct
{
    int     ndims;
    int32_t dims[8];    /* element counts, outermost first */
    Attr    elem;
    int     hasElem;
} ArrayShape;

static int GetArrayShape( const Entry *arr, ArrayShape *s )
{
    Attr a;
    const uint8_t *p, *end;
    memset( s, 0, sizeof *s );
    if ( !GetAttr( arr, AT_subscr_data, &a ) ) return 0;
    p = a.val; end = a.val + a.len;
    while ( p < end )
    {
        uint8_t fmt = *p++;
        if ( fmt == 0 )
        {
            /* C arrays start at 0: the count is the high bound + 1 (a zero-length array has high -1) */
            if ( s->ndims < 8 ) s->dims[s->ndims++] = (int32_t)rd32( p + 6 ) + 1;
            p += 10;
        }
        else if ( fmt == 8 )
        {
            s->elem.at = rd16( p ); p += 2;
            switch ( s->elem.at )
            {
            case AT_fund_type: s->elem.val = p; s->elem.len = 2; break;
            case AT_user_def_type: s->elem.val = p; s->elem.len = 4; break;
            case AT_mod_fund_type:
            case AT_mod_u_d_type: s->elem.len = rd16( p ); s->elem.val = p + 2; break;
            default: return 0;
            }
            s->hasElem = 1;
            return 1;
        }
        else
            return 0;
    }
    return 0;
}

/* the type a type attribute names, as text (see Decl for the "[n]" and "@" forms) */
static void TypeFromAttr( const Attr *a, char *out, size_t cap )
{
    switch ( a->at )
    {
    case AT_fund_type: snprintf( out, cap, "%s", FundName( rd16( a->val ) ) ); return;
    case AT_user_def_type: UdtName( rd32( a->val ), out, cap ); return;
    case AT_mod_fund_type:
        snprintf( out, cap, "%s", FundName( rd16( a->val + a->len - 2 ) ) );
        ApplyMods( a->val, (int)a->len - 2, out, cap );
        return;
    case AT_mod_u_d_type:
        UdtName( rd32( a->val + a->len - 4 ), out, cap );
        ApplyMods( a->val, (int)a->len - 4, out, cap );
        return;
    }
    snprintf( out, cap, "void" );
}

/* the type carried by an entry's type attribute (variables, members, params, returns) */
static int TypeOfAttr( const Entry *e, char *out, size_t cap )
{
    Attr a;
    if ( !TypeAttr( e, &a ) ) { snprintf( out, cap, "void" ); return 0; }
    TypeFromAttr( &a, out, cap );
    return 1;
}

static void ArrayDims( const Entry *e, char *dims, size_t cap, char *elem, size_t ecap )
{
    ArrayShape s;
    int k;
    dims[0] = 0;
    snprintf( elem, ecap, "?" );
    GetArrayShape( e, &s );
    for ( k = 0; k < s.ndims; k++ )
    {
        size_t l = strlen( dims );
        snprintf( dims + l, cap - l, "[%d]", s.dims[k] );
    }
    if ( s.hasElem ) TypeFromAttr( &s.elem, elem, ecap );
}

static void TypeName( const Entry *t, char *out, size_t cap )
{
    const char *n = Name( t );
    switch ( t->tag )
    {
    case TAG_class_type:
    case TAG_structure_type:
    case TAG_union_type:
    case TAG_enumeration_type:
    case TAG_typedef:
        if ( n ) { snprintf( out, cap, "%s", n ); return; }
        snprintf( out, cap, "%s /*anon@%x*/",
                  t->tag == TAG_union_type ? "union" : t->tag == TAG_enumeration_type ? "enum" : "struct", t->off );
        return;
    case TAG_array_type:
    {
        char dims[128], elem[384];
        char *inner;
        ArrayDims( t, dims, sizeof dims, elem, sizeof elem );
        /* an array of arrays: this (outer) dimension comes first, "U [inner]" -> "U [outer][inner]" */
        if ( ( inner = strstr( elem, " [" ) ) && !strchr( elem, '@' ) )
            snprintf( out, cap, "%.*s %s%s", (int)( inner - elem ), elem, dims, inner + 1 );
        else
            snprintf( out, cap, "%s %s", elem, dims ); /* "T [n]": caller splices the name before [ */
        return;
    }
    case TAG_pointer_type:
    {
        uint8_t ptr = 1;
        TypeOfAttr( t, out, cap );
        if ( strchr( out, '@' ) ) ApplyMods( &ptr, 1, out, cap );
        else strncat( out, " *", cap - strlen( out ) - 1 );
        return;
    }
    case TAG_subroutine_type:
    {
        /* "R (@)(P)": @ marks where a declarator goes; Decl puts the name there */
        char ret[256], params[512] = "";
        Entry *c;
        int first = 1;
        TypeOfAttr( t, ret, sizeof ret );
        for ( c = FirstChild( t ); c; c = NextChild( t, c ) )
        {
            char pt[256];
            if ( c->tag == TAG_formal_parameter ) TypeOfAttr( c, pt, sizeof pt );
            else if ( c->tag == TAG_unspecified_params ) snprintf( pt, sizeof pt, "..." );
            else continue;
            if ( !first ) strncat( params, ", ", sizeof params - strlen( params ) - 1 );
            strncat( params, pt, sizeof params - strlen( params ) - 1 );
            first = 0;
        }
        snprintf( out, cap, "%s (@)(%s)", ret, params );
        return;
    }
    case TAG_ptr_to_member_type:
        snprintf( out, cap, "/*ptr-to-member*/ int" );
        return;
    }
    snprintf( out, cap, "<tag %x>", t->tag );
}

/* "T [n]" + name -> "T name[n]" */
static void Decl( const char *type, const char *name, char *out, size_t cap )
{
    const char *br = strstr( type, " [" );
    size_t tl = strlen( type );
    const char *at = strchr( type, '@' );
    if ( at ) /* function type or pointer to one: the name replaces the @ */
    {
        const char *dims = strstr( at, " [" );
        if ( dims ) /* array of function pointers: "R (*@)(P) [n]" -> "R (*name[n])(P)" */
            snprintf( out, cap, "%.*s%s%s%.*s", (int)( at - type ), type, name, dims + 1, (int)( dims - at - 1 ), at + 1 );
        else
            snprintf( out, cap, "%.*s%s%s", (int)( at - type ), type, name, at + 1 );
        return;
    }
    /* pointer or reference to an array: "T [n] *" -> "T (*name)[n]" */
    if ( br && tl > 2 && ( type[tl - 1] == '*' || type[tl - 1] == '&' ) )
    {
        const char *close = strrchr( type, ']' );
        snprintf( out, cap, "%.*s (%s%s)%.*s", (int)( br - type ), type, type[tl - 1] == '*' ? "*" : "&", name,
                  (int)( close - br ), br + 1 );
        return;
    }
    if ( br )
        snprintf( out, cap, "%.*s %s%s", (int)( br - type ), type, name, br + 1 );
    else if ( type[strlen( type ) - 1] == '*' || type[strlen( type ) - 1] == '&' )
        snprintf( out, cap, "%s%s", type, name );
    else
        snprintf( out, cap, "%s %s", type, name );
}

/* ---------------------------------------------------------------- locations */

static const char *g_regName[32] = {
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra" };

static void Location( const Entry *e, char *out, size_t cap )
{
    Attr a;
    const uint8_t *p, *end;
    char stack[4][48];
    int sp = 0;
    out[0] = 0;
    if ( !GetAttr( e, AT_location, &a ) ) return;
    p = a.val; end = a.val + a.len;
    while ( p < end && sp < 4 )
    {
        uint8_t op = *p++;
        uint32_t v = 0;
        if ( op == 1 || op == 2 || op == 3 || op == 4 || op == 0x80 ) { v = rd32( p ); p += 4; }
        switch ( op )
        {
        case 1:
            snprintf( stack[sp++], 48, "%s", v < 32 ? g_regName[v] : v < 64 ? "f?" : "r?" );
            if ( v >= 32 && v < 64 ) snprintf( stack[sp - 1], 48, "$f%u", v - 32 );
            break;
        case 2: snprintf( stack[sp++], 48, "%s", v < 32 ? g_regName[v] : "r?" ); break;
        case 3: snprintf( stack[sp++], 48, "0x%08x", v ); break;
        case 4: snprintf( stack[sp++], 48, "%d", (int32_t)v ); break;
        case 0x80: snprintf( stack[sp++], 48, "$f%u", v ); break; /* MW: FP register */
        case 7:
            if ( sp >= 2 )
            {
                char t[48];
                snprintf( t, sizeof t, "%s+%s", stack[sp - 2], stack[sp - 1] );
                sp -= 2;
                snprintf( stack[sp++], 48, "%s", t );
            }
            break;
        default:
            snprintf( stack[sp++], 48, "op%02x", op );
            break;
        }
    }
    if ( sp ) snprintf( out, cap, "%s", stack[sp - 1] );
}

static uint32_t MemberOffset( const Entry *e )
{
    Attr a;
    if ( GetAttr( e, AT_location, &a ) && a.len >= 5 && a.val[0] == 4 ) return rd32( a.val + 1 );
    return 0;
}

/* ---------------------------------------------------------------- modes */

static const Entry *CuOf( const Entry *e )
{
    while ( e > g_ent && e->tag != TAG_compile_unit ) e--;
    return e;
}

static int IsFunc( const Entry *e ) { return e->tag == TAG_global_subroutine || e->tag == TAG_subroutine; }

static const char *BaseName( const char *path )
{
    const char *s = strrchr( path, '\\' );
    return s ? s + 1 : path;
}

MODE void ModeUnits( void )
{
    int i;
    const char *unit = "?";
    printf( "#overlay\taddr\tsize\tunit\tname\tmangled\tkind\n" );
    for ( i = 0; i < g_numEnt; i++ )
    {
        Entry *e = &g_ent[i];
        Attr a;
        if ( e->tag == TAG_compile_unit )
        {
            const char *n = Name( e );
            unit = n ? n : "?";
            /* a unit with a range but no function entries (assembly): print its range */
            if ( GetAttr( e, AT_low_pc, &a ) && !( i + 1 < g_numEnt && IsFunc( &g_ent[i + 1] ) ) )
                printf( "%s\t%08x\t%u\t%s\t-\t\tunit\n", g_ovlName[e->overlay], U32( e, AT_low_pc, 0 ),
                        U32( e, AT_high_pc, 0 ) - U32( e, AT_low_pc, 0 ), unit );
            /* a unit with no code at all (data tables): listed so its name can be resolved */
            else if ( !GetAttr( e, AT_low_pc, &a ) )
                printf( "-\t00000000\t0\t%s\t-\t\tunit\n", unit );
            continue;
        }
        if ( !IsFunc( e ) || !GetAttr( e, AT_low_pc, &a ) ) continue;
        {
            uint32_t lo = U32( e, AT_low_pc, 0 ), hi = U32( e, AT_high_pc, lo );
            const char *n = Name( e );
            const char *m = GetAttr( e, AT_MW_mangled, &a ) ? (const char *)a.val : "";
            printf( "%s\t%08x\t%u\t%s\t%s\t%s\t%s\n", g_ovlName[e->overlay], lo, hi - lo, unit, n ? n : "?", m,
                    e->tag == TAG_subroutine ? "static" : "global" );
        }
    }
}

static void PrintVars( const Entry *parent, int depth )
{
    Entry *c;
    for ( c = FirstChild( parent ); c; c = NextChild( parent, c ) )
    {
        char type[512], decl[640], loc[96];
        const char *n = Name( c );
        if ( c->tag == TAG_local_variable )
        {
            TypeOfAttr( c, type, sizeof type );
            Decl( type, n ? n : "?", decl, sizeof decl );
            Location( c, loc, sizeof loc );
            printf( "%*s%s;%*s// %s\n", depth * 4, "", decl, (int)( 48 - strlen( decl ) - depth * 4 > 0 ? 48 - strlen( decl ) - depth * 4 : 1 ), "", loc );
        }
        else if ( c->tag == TAG_lexical_block )
        {
            printf( "%*s{   // %08x-%08x\n", depth * 4, "", U32( c, AT_low_pc, 0 ), U32( c, AT_high_pc, 0 ) );
            PrintVars( c, depth + 1 );
            printf( "%*s}\n", depth * 4, "" );
        }
    }
}

static void PrintFunc( const Entry *f )
{
    char ret[512], buf[640];
    const Entry *cls = NULL;
    Entry *c;
    Attr a;
    const char *n = Name( f );
    int first = 1;

    if ( GetAttr( f, AT_member, &a ) ) cls = At( rd32( a.val ) );
    /* MW records no AT_member on methods: the class is the pointee of 'this' */
    for ( c = FirstChild( f ); c && !cls; c = NextChild( f, c ) )
    {
        if ( c->tag == TAG_formal_parameter && Name( c ) && !strcmp( Name( c ), "this" ) )
        {
            if ( GetAttr( c, AT_mod_u_d_type, &a ) ) cls = At( rd32( a.val + a.len - 4 ) );
            else if ( GetAttr( c, AT_user_def_type, &a ) ) cls = At( rd32( a.val ) );
            if ( cls && cls->tag == TAG_pointer_type && GetAttr( cls, AT_user_def_type, &a ) ) cls = At( rd32( a.val ) );
        }
    }
    TypeOfAttr( f, ret, sizeof ret );
    /* no overlay here: the debug info's overlay markers don't bracket the units (see functable) */
    printf( "// %s  %08x-%08x  %s\n", BaseName( Name( CuOf( f ) ) ? Name( CuOf( f ) ) : "?" ),
            U32( f, AT_low_pc, 0 ), U32( f, AT_high_pc, 0 ),
            GetAttr( f, AT_MW_mangled, &a ) ? (const char *)a.val : "" );
    {
        /* constructors and destructors: MW records them as returning this; operators by their MW names */
        static const struct { const char *mw, *op; } ops[] = {
            { "__as", "operator=" }, { "__eq", "operator==" }, { "__ne", "operator!=" }, { "__pl", "operator+" },
            { "__mi", "operator-" }, { "__ml", "operator*" }, { "__dv", "operator/" }, { "__apl", "operator+=" },
            { "__ami", "operator-=" }, { "__amu", "operator*=" }, { "__adv", "operator/=" }, { "__vc", "operator[]" },
            { "__cl", "operator()" }, { "__lt", "operator<" }, { "__gt", "operator>" }, { "__nw", "operator new" },
            { "__dl", "operator delete" }, { "__nwa", "operator new[]" }, { "__dla", "operator delete[]" }, { NULL, NULL } };
        const char *cn = cls && Name( cls ) ? Name( cls ) : "";
        char shown[300];
        int k, special = 0;
        snprintf( shown, sizeof shown, "%s", n ? n : "?" );
        if ( n && !strcmp( n, "__ct" ) ) { snprintf( shown, sizeof shown, "%s", cn ); special = 1; }
        else if ( n && !strcmp( n, "__dt" ) ) { snprintf( shown, sizeof shown, "~%s", cn ); special = 1; }
        else for ( k = 0; n && ops[k].mw; k++ ) if ( !strcmp( n, ops[k].mw ) ) snprintf( shown, sizeof shown, "%s", ops[k].op );
        printf( "%s%s%s%s%s%s(", f->tag == TAG_subroutine ? "static " : "", special ? "" : ret,
                special || strchr( "*&", ret[strlen( ret ) - 1] ) ? "" : " ", cn, cls ? "::" : "", shown );
    }
    for ( c = FirstChild( f ); c; c = NextChild( f, c ) )
    {
        if ( c->tag == TAG_formal_parameter )
        {
            char type[512];
            const char *pn = Name( c );
            TypeOfAttr( c, type, sizeof type );
            if ( cls && pn && !strcmp( pn, "this" ) ) continue;
            Decl( type, pn ? pn : "", buf, sizeof buf );
            /* MW writes the same register for every parameter: not evidence, so not printed */
            printf( "%s%s", first ? " " : ", ", buf );
            first = 0;
        }
        else if ( c->tag == TAG_unspecified_params )
        {
            printf( "%s...", first ? " " : ", " );
            first = 0;
        }
    }
    printf( "%s)\n{\n", first ? "" : " " );
    PrintVars( f, 1 );
    printf( "}\n" );
}

/* locals: every function's locals, all scopes, one line each: unit, mangled name, declaration (no location;
   a function with none gets one line with an empty declaration). For tools/scripts/census */
static void PrintLocals( const char *unit, const char *fn, const Entry *parent, int *n )
{
    Entry *c;
    for ( c = FirstChild( parent ); c; c = NextChild( parent, c ) )
    {
        char type[512], decl[640];
        if ( c->tag == TAG_local_variable )
        {
            TypeOfAttr( c, type, sizeof type );
            Decl( type, Name( c ) ? Name( c ) : "?", decl, sizeof decl );
            printf( "%s\t%s\t%s\n", unit, fn, decl ); ( *n )++;
        }
        else if ( c->tag == TAG_lexical_block ) PrintLocals( unit, fn, c, n );
    }
}

MODE void ModeLocals( void )
{
    int i;
    for ( i = 0; i < g_numEnt; i++ )
    {
        Entry *e = &g_ent[i];
        Attr a;
        const char *fn, *unit;
        int n = 0;
        if ( !IsFunc( e ) || !GetAttr( e, AT_low_pc, &a ) ) continue;
        fn = GetAttr( e, AT_MW_mangled, &a ) ? (const char *)a.val : Name( e );
        if ( !fn ) continue;
        unit = Name( CuOf( e ) ) ? BaseName( Name( CuOf( e ) ) ) : "?";
        PrintLocals( unit, fn, e, &n );
        if ( !n ) printf( "%s\t%s\t\n", unit, fn );
    }
}

/* KEY: an address, a mangled name, or a plain name. A mangled name that exists wins: the plain name `main`
   would also find every class's main() */
MODE void ModeFunc( const char *key )
{
    int i, pass, found = 0;
    char *endp;
    unsigned long addr = strtoul( key, &endp, 16 );
    int byAddr = *endp == 0 && ( !strncmp( key, "0x", 2 ) || strlen( key ) == 8 );
    for ( pass = byAddr ? 1 : 0; pass < 2 && !found; pass++ )
        for ( i = 0; i < g_numEnt; i++ )
        {
            Entry *e = &g_ent[i];
            Attr a;
            int hit;
            if ( !IsFunc( e ) || !GetAttr( e, AT_low_pc, &a ) ) continue;
            if ( byAddr ) hit = U32( e, AT_low_pc, 0 ) == addr;
            else if ( pass == 0 ) hit = GetAttr( e, AT_MW_mangled, &a ) ? !strcmp( (const char *)a.val, key )
                                                            : Name( e ) && !strcmp( Name( e ), key );
            else hit = Name( e ) && !strcmp( Name( e ), key );
            if ( hit )
            {
                PrintFunc( e );
                found++;
            }
        }
    if ( !found ) die( "function not found" );
}

/* a global or file-static variable: its declaration, address, and every unit whose debug info records it, with
   the unit's own declaration where it differs from the first (an array one unit declares with no size) */
MODE void ModeVar( const char *name )
{
    int i, found = 0;
    char first[640] = "";
    for ( i = 0; i < g_numEnt; i++ )
    {
        Entry *cu = &g_ent[i], *e;
        if ( cu->tag != TAG_compile_unit ) continue;
        /* unit-level entries only: a local variable there is a file static, not a function's local */
        for ( e = FirstChild( cu ); e; e = NextChild( cu, e ) )
        {
            char type[512], decl[640], loc[96], *z;
            int isStatic = e->tag == TAG_local_variable;
            if ( e->tag != TAG_global_variable && !isStatic ) continue;
            if ( !Name( e ) || strcmp( Name( e ), name ) ) continue;
            TypeOfAttr( e, type, sizeof type );
            Decl( type, name, decl, sizeof decl );
            if ( ( z = strstr( decl, "[0]" ) ) ) memmove( z + 1, z + 2, strlen( z + 2 ) + 1 );   /* no size recorded */
            Location( e, loc, sizeof loc );
            if ( !found ) snprintf( first, sizeof first, "%s", decl );
            if ( !found++ ) printf( "%s%s;    // %s\n", isStatic ? "static " : "", decl, loc );
            if ( isStatic ) printf( "//   in %s (its own copy, %s)\n", BaseName( Name( cu ) ), loc );
            else printf( "//   in %s (entry %x)%s%s\n", BaseName( Name( cu ) ), e->off,
                         strcmp( decl, first ) ? ", declared there as: " : "", strcmp( decl, first ) ? decl : "" );
        }
    }
    if ( !found ) die( "variable not found" );
}

static void PrintAggregate( const Entry *t )
{
    Entry *c;
    const char *n = Name( t );
    const char *kw = t->tag == TAG_union_type ? "union" : t->tag == TAG_class_type ? "class" : "struct";
    int nbase = 0;

    if ( t->tag == TAG_typedef )
    {
        char type[512], decl[640];
        TypeOfAttr( t, type, sizeof type );
        Decl( type, n ? n : "?", decl, sizeof decl );
        printf( "typedef %s;\n", decl );
        return;
    }
    if ( t->tag == TAG_enumeration_type )
    {
        Attr a;
        const uint8_t *p, *end;
        printf( "enum %s\n{\n", n ? n : "" );
        if ( GetAttr( t, AT_element_list, &a ) )
        {
            /* stored last-to-first: collect then print reversed */
            const uint8_t *items[1024];
            int k = 0;
            p = a.val; end = a.val + a.len;
            while ( p < end && k < 1024 ) { items[k++] = p; p += 4 + strlen( (const char *)p + 4 ) + 1; }
            /* the value is written in the enum's own size; the rest of its four bytes is whatever was there */
            uint32_t size = U32( t, AT_byte_size, 4 );
            while ( k-- )
            {
                int32_t v = (int32_t)rd32( items[k] );
                v = size == 1 ? (int8_t)v : size == 2 ? (int16_t)v : v;
                printf( "    %s = %d,\n", (const char *)items[k] + 4, v );
            }
        }
        printf( "}; // size 0x%x\n", U32( t, AT_byte_size, 0 ) );
        return;
    }

    printf( "%s %s", kw, n ? n : "" );
    for ( c = FirstChild( t ); c; c = NextChild( t, c ) )
    {
        if ( c->tag == TAG_inheritance )
        {
            char type[512];
            TypeOfAttr( c, type, sizeof type );
            printf( "%s %s /*+0x%x*/", nbase++ ? "," : " :", type, MemberOffset( c ) );
        }
    }
    printf( "\n{   // size 0x%x\n", U32( t, AT_byte_size, 0 ) );
    for ( c = FirstChild( t ); c; c = NextChild( t, c ) )
    {
        char type[512], decl[640];
        const char *mn = Name( c );
        if ( c->tag != TAG_member ) continue;
        TypeOfAttr( c, type, sizeof type );
        Decl( type, mn ? mn : "?", decl, sizeof decl );
        if ( U32( c, AT_bit_size, 0 ) )
            printf( "    %s : %u;%*s// 0x%02x bit %u\n", decl, U32( c, AT_bit_size, 0 ),
                    (int)( 40 - strlen( decl ) > 0 ? 40 - strlen( decl ) : 1 ), "", MemberOffset( c ),
                    U32( c, AT_bit_offset, 0 ) );
        else
            printf( "    %s;%*s// 0x%02x\n", decl, (int)( 44 - strlen( decl ) > 0 ? 44 - strlen( decl ) : 1 ), "",
                    MemberOffset( c ) );
    }
    printf( "};\n" );
}

static int IsTypeTag( uint16_t tag )
{
    return tag == TAG_class_type || tag == TAG_structure_type || tag == TAG_union_type ||
           tag == TAG_enumeration_type || tag == TAG_typedef;
}

/* print the type NAME: its first complete definition (each unit repeats its types), or with `all` every
   complete definition, unit by unit (a unit-private type such as S has one layout per unit); returns how many */
static int PrintType( const char *name, int all )
{
    int i, found = 0;
    for ( i = 0; i < g_numEnt; i++ )
    {
        const char *n = Name( &g_ent[i] );
        if ( IsTypeTag( g_ent[i].tag ) && n && !strcmp( n, name ) &&
             ( g_ent[i].tag == TAG_typedef || g_ent[i].tag == TAG_enumeration_type || U32( &g_ent[i], AT_byte_size, 0 ) ) )
        {
            if ( found++ ) printf( "\n" );
            printf( "// %s %s (entry %x)\n", all ? "defined in" : "first defined in",
                    BaseName( Name( CuOf( &g_ent[i] ) ) ), g_ent[i].off );
            PrintAggregate( &g_ent[i] );
            if ( !all ) break;
        }
    }
    return found;
}

MODE void ModeType( const char *name, int all )
{
    if ( !PrintType( name, all ) ) die( "type not found" );
}

/* type names on stdin, one per line: each layout after a "== NAME" line, in one pass over the debug info */
MODE void ModeLayouts( void )
{
    char name[512];
    while ( fgets( name, sizeof name, stdin ) )
    {
        name[strcspn( name, "\r\n" )] = 0;
        if ( !name[0] ) continue;
        printf( "== %s\n", name );
        if ( !PrintType( name, 0 ) ) printf( "// not found\n" );
    }
}

MODE void ModeTypes( const char *unit )
{
    int i;
    char seen[4096][64];
    int nseen = 0;
    for ( i = 0; i < g_numEnt; i++ )
    {
        const Entry *cu = &g_ent[i];
        int j;
        const char *cn;
        if ( cu->tag != TAG_compile_unit || !( cn = Name( cu ) ) || strcmp( BaseName( cn ), unit ) ) continue;
        for ( j = i + 1; j < g_numEnt && g_ent[j].off < cu->sibling; j++ )
        {
            const char *n = Name( &g_ent[j] );
            int k, dup = 0;
            if ( !IsTypeTag( g_ent[j].tag ) || !n ) continue;
            if ( g_ent[j].tag != TAG_typedef && g_ent[j].tag != TAG_enumeration_type && !U32( &g_ent[j], AT_byte_size, 0 ) )
                continue;
            for ( k = 0; k < nseen; k++ ) if ( !strcmp( seen[k], n ) ) { dup = 1; break; }
            if ( dup || nseen == 4096 ) continue;
            snprintf( seen[nseen++], 64, "%s", n );
            PrintAggregate( &g_ent[j] );
            printf( "\n" );
        }
    }
    if ( !nseen ) die( "unit not found or has no types" );
}

MODE void ModeRaw( uint32_t off, int depth, int maxDepth )
{
    Entry *e = At( off ), *c;
    const uint8_t *cur;
    Attr a;
    if ( !e ) die( "no entry at offset" );
    cur = g_dbg + e->off + 6;
    printf( "%*s<%x> tag 0x%x len %u\n", depth * 2, "", e->off, e->tag, e->len );
    while ( NextAttr( e, &cur, &a ) )
    {
        uint32_t k;
        printf( "%*s  0x%04x: ", depth * 2, "", a.at );
        if ( ( a.at & 0xf ) == 8 ) printf( "\"%s\"", (const char *)a.val );
        else for ( k = 0; k < a.len && k < 48; k++ ) printf( "%02x", a.val[k] );
        printf( "\n" );
    }
    if ( depth < maxDepth )
        for ( c = FirstChild( e ); c; c = NextChild( e, c ) ) ModeRaw( c->off, depth + 1, maxDepth );
}

#ifndef DWARF1_NO_MAIN
int main( int argc, char **argv )
{
    if ( argc < 3 )
    {
        fprintf( stderr, "usage: dwarf1 units ELF | func ELF SYMBOL|ADDR | var ELF NAME | type ELF NAME [--all] |\n"
                         "              types ELF UNIT.cpp | layouts ELF < NAMES | locals ELF | raw ELF OFFSET [DEPTH]\n"
                         "       ELF may be an object: its per-section .debug parts are joined\n" );
        return 2;
    }
    LoadElf( argv[2] );
    ParseAll();
    if ( !strcmp( argv[1], "units" ) ) ModeUnits();
    else if ( !strcmp( argv[1], "func" ) && argc > 3 ) ModeFunc( argv[3] );
    else if ( !strcmp( argv[1], "var" ) && argc > 3 ) ModeVar( argv[3] );
    else if ( !strcmp( argv[1], "type" ) && argc > 3 ) ModeType( argv[3], argc > 4 && !strcmp( argv[4], "--all" ) );
    else if ( !strcmp( argv[1], "types" ) && argc > 3 ) ModeTypes( argv[3] );
    else if ( !strcmp( argv[1], "layouts" ) ) ModeLayouts();
    else if ( !strcmp( argv[1], "locals" ) ) ModeLocals();
    else if ( !strcmp( argv[1], "raw" ) && argc > 3 ) ModeRaw( (uint32_t)strtoul( argv[3], NULL, 16 ), 0, argc > 4 ? atoi( argv[4] ) : 1 );
    else { fprintf( stderr, "dwarf1: unknown mode or missing argument (run with no arguments for usage)\n" ); return 2; }
    return 0;
}
#endif /* DWARF1_NO_MAIN */

/*
 * vptr.c -- check that each polymorphic class's header puts its vtable pointer where retail does.
 *
 *   vptr [-v] ELF HEADER...        (overlay images are read from DATA/ beside the ELF)
 *
 * MW places the vptr where the first virtual is declared among the data members. A wrong place can leave every
 * member at its retail offset (padding or an alignment attribute hides it), so headertest cannot see it. Retail
 * can: every store of a class's vtable address (`sw rX, off(obj)`, rX relocated against __vt__<Class>) gives
 * the offset. For a class that introduces its vptr (no polymorphic base), that offset must lie after the last
 * data member the header declares before its first virtual and before the first member declared after it,
 * with the members' offsets taken from retail's debug info.
 *
 * Prints one line per class that fails (-v: every class checked); exit 1 if any fails.
 */
#define DWARF1_NO_MAIN
#include "dwarf1.c"

#define NOVL 5
static const char *g_sec[NOVL] = { "main", "gcmn.prg", "demo.prg", "desktop.prg", "toppage.prg" };
static const char *g_prg[NOVL] = { NULL, "GCMN.PRG", "DEMO.PRG", "DESKTOP.PRG", "TOPPAGE.PRG" };

typedef struct { const uint8_t *img; uint32_t base, size; const uint8_t *rel; uint32_t nrel; } Img;
typedef struct { uint32_t off, count; } Site;
typedef struct
{
    char name[96];
    Site site[16];                  /* distinct offsets seen */
    int  nsite;
    int  own;                       /* offset seen in the class's own constructor or destructor, or -1 */
} Vt;
typedef struct
{
    char name[96], file[160];
    char before[64], after[64];     /* data members around the first virtual; "" if none */
    int  hasVirtual;
} Cls;

static Img      g_img[NOVL];
static Vt      *g_vt;
static int      g_nvt;
static Cls     *g_cls;
static int      g_ncls;
static const uint8_t *g_sym, *g_str;
static uint32_t g_nsym;

static void *Grow( void *p, int n, size_t size )
{
    if ( n & ( n - 1 ) ) return p;
    p = realloc( p, ( n ? n * 2 : 1 ) * size );
    if ( !p ) die( "out of memory" );
    return p;
}

static uint8_t *ReadFile( const char *path, long *size )
{
    FILE *f = fopen( path, "rb" );
    uint8_t *b;
    if ( !f ) die( "cannot open a file" );
    fseek( f, 0, SEEK_END ); *size = ftell( f ); fseek( f, 0, SEEK_SET );
    b = malloc( *size + 1 );
    if ( !b || fread( b, 1, *size, f ) != (size_t)*size ) die( "cannot read a file" );
    b[*size] = 0;
    fclose( f );
    return b;
}

static void LoadImages( const char *elfPath )
{
    uint32_t shoff = rd32( g_elf + 0x20 ), shnum = rd16( g_elf + 0x30 ), i;
    const uint8_t *shstr = g_elf + rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    char dir[1024], path[1200];
    char *slash;
    int o;

    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = (const char *)shstr + rd32( sh );
        if ( !strcmp( n, ".symtab" ) ) { g_sym = g_elf + rd32( sh + 16 ); g_nsym = rd32( sh + 20 ) / 16; }
        if ( !strcmp( n, ".strtab" ) ) g_str = g_elf + rd32( sh + 16 );
        if ( !strcmp( n, "main" ) ) { g_img[0].img = g_elf + rd32( sh + 16 ); g_img[0].base = rd32( sh + 12 ); g_img[0].size = rd32( sh + 20 ); }
        for ( o = 0; o < NOVL; o++ )
            if ( !strncmp( n, ".rel", 4 ) && !strcmp( n + 4, g_sec[o] ) )
            { g_img[o].rel = g_elf + rd32( sh + 16 ); g_img[o].nrel = rd32( sh + 20 ) / 8; }
    }
    snprintf( dir, sizeof dir, "%s", elfPath );
    slash = strrchr( dir, '/' );
    if ( slash ) *slash = 0; else snprintf( dir, sizeof dir, "." );
    for ( o = 1; o < NOVL; o++ )
    {
        long size;
        uint8_t *b;
        snprintf( path, sizeof path, "%s/DATA/%s", dir, g_prg[o] );
        b = ReadFile( path, &size );
        if ( size < 16 || memcmp( b, "MWo3", 4 ) ) die( "bad overlay" );
        g_img[o].img = b; g_img[o].base = rd32( b + 8 ); g_img[o].size = (uint32_t)size;
    }
}

/* "__vt__6ccBoss" -> "ccBoss"; nested and template names are left out */
static int VtClass( const char *sym, char *out, size_t cap )
{
    const char *p;
    char *end;
    unsigned long n;
    if ( strncmp( sym, "__vt__", 6 ) ) return 0;
    p = sym + 6;
    if ( !isdigit( (unsigned char)*p ) ) return 0;
    n = strtoul( p, &end, 10 );
    if ( strlen( end ) != n || n >= cap ) return 0;
    memcpy( out, end, n ); out[n] = 0;
    return !strchr( out, '<' );
}

static Vt *FindVt( const char *name )
{
    int i;
    for ( i = 0; i < g_nvt; i++ ) if ( !strcmp( g_vt[i].name, name ) ) return &g_vt[i];
    return NULL;
}

/* is the function holding addr (overlay o) a constructor or destructor of class `name`? */
typedef struct { uint32_t addr, size; int ovl; const char *name; } Fn;
static Fn *g_fn;
static int g_nfn;

static void LoadFunctions( void )
{
    uint32_t shoff = rd32( g_elf + 0x20 ), i;
    const uint8_t *shstr = g_elf + rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    for ( i = 0; i < g_nsym; i++ )
    {
        const uint8_t *s = g_sym + i * 16;
        uint32_t shndx = rd16( s + 14 );
        const char *sn;
        int o;
        if ( ( s[12] & 0xf ) != 2 || shndx == 0 || shndx >= 0xff00 ) continue; /* STT_FUNC */
        sn = (const char *)shstr + rd32( g_elf + shoff + shndx * 40 );
        for ( o = 0; o < NOVL && strcmp( sn, g_sec[o] ); o++ ) ;
        if ( o == NOVL ) continue;
        g_fn = Grow( g_fn, g_nfn, sizeof *g_fn );
        g_fn[g_nfn].addr = rd32( s + 4 ); g_fn[g_nfn].size = rd32( s + 8 ); g_fn[g_nfn].ovl = o;
        g_fn[g_nfn].name = (const char *)g_str + rd32( s );
        g_nfn++;
    }
}

static int OwnCtorDtor( int o, uint32_t addr, const char *cls )
{
    char ct[128], dt[128];
    int i;
    snprintf( ct, sizeof ct, "__ct__%u%s", (unsigned)strlen( cls ), cls );
    snprintf( dt, sizeof dt, "__dt__%u%s", (unsigned)strlen( cls ), cls );
    for ( i = 0; i < g_nfn; i++ )
        if ( g_fn[i].ovl == o && addr >= g_fn[i].addr && addr < g_fn[i].addr + g_fn[i].size )
            return !strncmp( g_fn[i].name, ct, strlen( ct ) ) || !strncmp( g_fn[i].name, dt, strlen( dt ) );
    return 0;
}

static void AddSite( Vt *v, uint32_t off, int own )
{
    int i;
    if ( own && ( v->own < 0 || off < (uint32_t)v->own ) ) v->own = (int)off;
    for ( i = 0; i < v->nsite; i++ ) if ( v->site[i].off == off ) { v->site[i].count++; return; }
    if ( v->nsite < 16 ) { v->site[v->nsite].off = off; v->site[v->nsite].count = 1; v->nsite++; }
}

/* every LO16 relocation against a vtable: the addiu's result register, followed to the sw that stores it */
static void ScanStores( void )
{
    int o;
    for ( o = 0; o < NOVL; o++ )
    {
        uint32_t k;
        const Img *m = &g_img[o];
        for ( k = 0; k < m->nrel; k++ )
        {
            uint32_t addr = rd32( m->rel + k * 8 ), info = rd32( m->rel + k * 8 + 4 ), w, a, rd;
            const uint8_t *s;
            char cls[96];
            Vt *v;
            if ( ( info & 0xff ) != 6 || ( info >> 8 ) >= g_nsym ) continue; /* R_MIPS_LO16 */
            s = g_sym + ( info >> 8 ) * 16;
            if ( !VtClass( (const char *)g_str + rd32( s ), cls, sizeof cls ) ) continue;
            if ( addr < m->base || addr + 4 > m->base + m->size ) continue;
            w = rd32( m->img + ( addr - m->base ) );
            if ( w >> 26 != 0x09 ) continue; /* addiu */
            rd = ( w >> 16 ) & 31;
            v = FindVt( cls );
            if ( !v )
            {
                g_vt = Grow( g_vt, g_nvt, sizeof *g_vt );
                v = &g_vt[g_nvt++];
                memset( v, 0, sizeof *v );
                snprintf( v->name, sizeof v->name, "%s", cls );
                v->own = -1;
            }
            for ( a = addr + 4; a < addr + 64 && a + 4 <= m->base + m->size; a += 4 )
            {
                uint32_t i = rd32( m->img + ( a - m->base ) ), op = i >> 26, base, b;
                int32_t off;
                if ( op == 0x2b && ( ( i >> 16 ) & 31 ) == rd ) /* sw rd, imm(base) */
                {
                    base = ( i >> 21 ) & 31;
                    if ( base == 29 ) break; /* a spill, not the object */
                    off = (int16_t)( i & 0xffff );
                    if ( base == 1 ) /* large offset: lui at,hi; addu at,obj,at */
                        for ( b = a - 4; b > addr - 32 && b >= m->base; b -= 4 )
                        {
                            uint32_t j = rd32( m->img + ( b - m->base ) );
                            if ( j >> 26 == 0x0f && ( ( j >> 16 ) & 31 ) == 1 ) { off += (int32_t)( ( j & 0xffff ) << 16 ); break; }
                        }
                    if ( off >= 0 ) AddSite( v, (uint32_t)off, OwnCtorDtor( o, a, cls ) );
                    break;
                }
                /* rd overwritten (an I-type load/arithmetic writing rt, or an R-type writing rd) */
                if ( ( ( op >= 0x08 && op <= 0x0f ) || ( op >= 0x20 && op <= 0x27 ) || op == 0x37 ) && ( ( i >> 16 ) & 31 ) == rd ) break;
                if ( op == 0 && i != 0 && ( ( i >> 11 ) & 31 ) == rd ) break;
                if ( op == 0x03 ) { if ( rd < 16 || rd > 23 ) { /* jal: caller-saved registers die after its slot */ if ( a + 4 < addr + 64 ) { uint32_t d = rd32( m->img + ( a + 4 - m->base ) ); if ( !( d >> 26 == 0x2b && ( ( d >> 16 ) & 31 ) == rd ) ) break; } } }
            }
        }
    }
}

/* ---------------------------------------------------------------- headers */

/* the declared name of a data member line (comments and attributes already cut), 0 if the line isn't one */
static int MemberName( char *line, char *out, size_t cap )
{
    char *p, *end, *fp;
    size_t n;
    if ( !( end = strrchr( line, ';' ) ) ) return 0;
    *end = 0;
    if ( ( p = strstr( line, "__attribute__" ) ) ) *p = 0;
    fp = strstr( line, "(*" ); /* function pointer, or pointer to array: float (*m)[4] */
    if ( !fp ) fp = strstr( line, "( *" );
    if ( fp )
    {
        p = strchr( fp, '*' );
        while ( *p == '*' || *p == ' ' ) p++;
        end = p;
        while ( isalnum( (unsigned char)*end ) || *end == '_' ) end++;
    }
    else
    {
        if ( strchr( line, '(' ) ) return 0;        /* a method */
        if ( !strncmp( line, "static ", 7 ) || !strncmp( line, "typedef ", 8 ) || !strncmp( line, "friend ", 7 ) ) return 0;
        if ( ( p = strchr( line, ':' ) ) && p[1] != ':' ) *p = 0; /* bitfield */
        if ( ( p = strchr( line, '[' ) ) ) *p = 0;
        end = line + strlen( line );
        while ( end > line && isspace( (unsigned char)end[-1] ) ) end--;
        p = end;
        while ( p > line && ( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' ) ) p--;
        if ( p == line ) return 0; /* a lone word (public:, a label) isn't a member */
    }
    n = (size_t)( end - p );
    if ( !n || n >= cap ) return 0;
    memcpy( out, p, n ); out[n] = 0;
    return 1;
}

/* find each class or struct definition in a header and note the data members around its first virtual */
static void ScanHeader( const char *path )
{
    long size;
    char *text = (char *)ReadFile( path, &size ), *p, *q;
    int depth = 0, inComment = 0, open = -1, openDepth = 0;
    char pending[96] = "";

    /* blank comments */
    for ( p = text; *p; p++ )
    {
        if ( inComment ) { if ( p[0] == '*' && p[1] == '/' ) { p[0] = p[1] = ' '; p++; inComment = 0; } else if ( *p != '\n' ) *p = ' '; }
        else if ( p[0] == '/' && p[1] == '*' ) { p[0] = p[1] = ' '; p++; inComment = 1; }
        else if ( p[0] == '/' && p[1] == '/' ) { while ( *p && *p != '\n' ) *p++ = ' '; if ( !*p ) break; }
    }
    for ( p = text; *p; p = q )
    {
        char line[1024], *s;
        size_t n;
        int d;
        q = strchr( p, '\n' );
        n = q ? (size_t)( q - p ) : strlen( p );
        q = q ? q + 1 : p + n;
        if ( n >= sizeof line ) n = sizeof line - 1;
        memcpy( line, p, n ); line[n] = 0;
        for ( s = line; isspace( (unsigned char)*s ); s++ ) ;
        if ( *s == '#' ) continue;

        if ( open < 0 && ( !strncmp( s, "class ", 6 ) || !strncmp( s, "struct ", 7 ) ) )
        {
            char name[96];
            if ( sscanf( strchr( s, ' ' ), " %95[A-Za-z0-9_]", name ) == 1 && !strchr( s, ';' ) )
                snprintf( pending, sizeof pending, "%s", name );
        }
        d = depth;
        { char *c; for ( c = s; *c; c++ ) { if ( *c == '{' ) { if ( pending[0] && open < 0 )
            {
                g_cls = Grow( g_cls, g_ncls, sizeof *g_cls );
                open = g_ncls++;
                memset( &g_cls[open], 0, sizeof *g_cls );
                snprintf( g_cls[open].name, sizeof g_cls[open].name, "%s", pending );
                snprintf( g_cls[open].file, sizeof g_cls[open].file, "%s", path );
                openDepth = depth + 1; pending[0] = 0;
            }
            depth++; }
          else if ( *c == '}' ) { depth--; if ( open >= 0 && depth < openDepth ) open = -1; } } }
        if ( open < 0 || d != openDepth ) continue;
        if ( !strncmp( s, "virtual ", 8 ) ) { g_cls[open].hasVirtual = 1; continue; }
        {
            char name[64];
            Cls *c = &g_cls[open];
            if ( strchr( s, '{' ) || !MemberName( s, name, sizeof name ) ) continue;
            if ( !c->hasVirtual ) snprintf( c->before, sizeof c->before, "%s", name );
            else if ( !c->after[0] ) snprintf( c->after, sizeof c->after, "%s", name );
        }
    }
    free( text );
}

static const Cls *FindCls( const char *name )
{
    int i;
    for ( i = 0; i < g_ncls; i++ ) if ( !strcmp( g_cls[i].name, name ) ) return &g_cls[i];
    return NULL;
}

/* ---------------------------------------------------------------- check */

static const Entry *FindType( const char *name )
{
    int i;
    for ( i = 0; i < g_numEnt; i++ )
    {
        const char *n;
        if ( g_ent[i].tag != TAG_class_type && g_ent[i].tag != TAG_structure_type ) continue;
        n = Name( &g_ent[i] );
        if ( n && !strcmp( n, name ) && U32( &g_ent[i], AT_byte_size, 0 ) ) return &g_ent[i];
    }
    return NULL;
}

static int MemberAt( const Entry *t, const char *name )
{
    const Entry *c;
    for ( c = FirstChild( t ); c; c = NextChild( t, c ) )
        if ( c->tag == TAG_member && Name( c ) && !strcmp( Name( c ), name ) ) return (int)MemberOffset( c );
    return -1;
}

static int PolymorphicBase( const Entry *t )
{
    const Entry *c;
    for ( c = FirstChild( t ); c; c = NextChild( t, c ) )
    {
        char type[512], *n;
        const Entry *b;
        const Cls *hc;
        if ( c->tag != TAG_inheritance ) continue;
        TypeOfAttr( c, type, sizeof type );
        n = strrchr( type, ' ' ); n = n ? n + 1 : type;
        hc = FindCls( n );
        if ( FindVt( n ) || ( hc && hc->hasVirtual ) ) return 1;
        b = FindType( n );
        if ( b && PolymorphicBase( b ) ) return 1;
    }
    return 0;
}

int main( int argc, char **argv )
{
    int verbose = argc > 1 && !strcmp( argv[1], "-v" ), a = 1 + verbose, i, checked = 0, bad = 0, nodef = 0;

    if ( argc - a < 2 ) { fprintf( stderr, "usage: vptr [-v] ELF HEADER...\n" ); return 2; }
    LoadElf( argv[a] );
    ParseAll();
    LoadImages( argv[a] );
    LoadFunctions();
    ScanStores();
    for ( i = a + 1; i < argc; i++ ) ScanHeader( argv[i] );

    for ( i = 0; i < g_nvt; i++ )
    {
        const Vt *v = &g_vt[i];
        const Cls *c = FindCls( v->name );
        const Entry *t = FindType( v->name );
        int off = v->own, k, lo = -1, hi = -1, ok;
        char sites[200] = "";
        if ( !c || !t ) { nodef++; if ( verbose ) printf( "none  %s: no %s\n", v->name, c ? "debug info" : "definition" ); continue; }
        if ( PolymorphicBase( t ) ) continue;      /* inherits its vptr */
        if ( off < 0 ) /* no store in its own constructor or destructor: the lowest seen (inlined elsewhere) */
            for ( k = 0; k < v->nsite; k++ ) if ( off < 0 || v->site[k].off < (uint32_t)off ) off = (int)v->site[k].off;
        if ( off < 0 ) continue;
        for ( k = 0; k < v->nsite; k++ )
            snprintf( sites + strlen( sites ), sizeof sites - strlen( sites ), " 0x%x x%u", v->site[k].off, v->site[k].count );
        checked++;
        if ( c->before[0] ) lo = MemberAt( t, c->before );
        if ( c->after[0] ) hi = MemberAt( t, c->after );
        ok = c->hasVirtual && ( lo < 0 || off > lo ) && ( hi < 0 || off < hi );
        if ( !ok ) bad++;
        if ( !ok || verbose )
        {
            printf( "%s  %s (%s): retail vptr at 0x%x%s; header ", ok ? "ok  " : "BAD ", v->name, c->file, off, v->own >= 0 ? "" : " (inlined stores only)" );
            if ( !c->hasVirtual ) printf( "declares no virtual" );
            else
            {
                printf( "puts it " );
                if ( c->before[0] ) printf( "after %s (0x%x)", c->before, lo ); else printf( "first" );
                if ( c->after[0] ) printf( " before %s (0x%x)", c->after, hi ); else printf( ", last" );
            }
            printf( "; stores:%s\n", sites );
        }
    }
    printf( "vptr: %d classes with their own vptr checked, %d misplaced, %d vtables without a definition\n", checked, bad, nodef );
    return bad ? 1 : 0;
}

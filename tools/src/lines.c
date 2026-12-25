/*
 * lines.c -- the original source line of each instruction, from the .line section of Metrowerks' debug info
 *
 *   lines retail ELF FUNCTIONS.tsv SYMBOL|OVERLAY:ADDR   "offset<TAB>line" rows of one retail function
 *   lines obj    OBJECT SYMBOL                           the same for one function of an object we compiled
 *   lines unit   ELF FUNCTIONS.tsv UNIT                  a unit's functions in source order: first and last line,
 *                                                        lines that hold code, address, symbol
 *
 * One table per function: its length and the function's address (32 bits each), then 10-byte rows of line (32), column
 * (16, always 0xffff) and offset in the function (32), offsets rising. The last row has line 0 and the function's end.
 * A row says where the code of a line begins; an instruction without a row belongs to the row before it.
 * Retail holds all the tables in one section, in link order: main, then each overlay, starting again at its load
 * address. An object has a section per function, whose address field is relocated against the function's symbol.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OVERLAY_BASE 0x400800u
#define MAX_TABLES 8192

typedef struct
{
    int overlay;
    uint32_t addr;
    const uint8_t *rows;
    int num; /* the end row left out */
} table_t;

typedef struct
{
    int overlay;
    uint32_t addr, size;
    char unit[200], symbol[512];
} func_t;

static const char *overlayName[] = { "main", "gcmn", "demo", "desktop", "toppage" };

static uint8_t *elf;
static long elfSize;
static table_t tables[MAX_TABLES];
static int numTables;
static func_t *funcs;
static int numFuncs;

static void Die( const char *msg, const char *arg )
{
    fprintf( stderr, "lines: %s%s\n", msg, arg ? arg : "" );
    exit( 2 );
}

static uint32_t U16( const uint8_t *p )
{
    return p[0] | p[1] << 8;
}

static uint32_t U32( const uint8_t *p )
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint32_t RowLine( const table_t *t, int i )
{
    return U32( t->rows + i * 10 );
}

static uint32_t RowOffset( const table_t *t, int i )
{
    return U32( t->rows + i * 10 + 6 );
}

static void Load( const char *path )
{
    FILE *f = fopen( path, "rb" );

    if ( !f )
    {
        Die( "can't read ", path );
    }
    fseek( f, 0, SEEK_END );
    elfSize = ftell( f );
    rewind( f );
    elf = malloc( elfSize );
    if ( !elf || fread( elf, 1, elfSize, f ) != (size_t)elfSize || elfSize < 52 || memcmp( elf, "\177ELF", 4 ) )
    {
        Die( "not an ELF file: ", path );
    }
    fclose( f );
}

static const uint8_t *Section( int i )
{
    return elf + U32( elf + 32 ) + i * 40;
}

static const char *SectionName( int i )
{
    return (const char *)elf + U32( Section( U16( elf + 50 ) ) + 16 ) + U32( Section( i ) );
}

/* the table at p, of at most size bytes; returns its length */
static uint32_t ReadTable( const uint8_t *p, uint32_t size, table_t *t )
{
    uint32_t len = size >= 8 ? U32( p ) : 0;

    if ( len < 18 || len > size || ( len - 8 ) % 10 )
    {
        Die( "a .line table of a form this tool doesn't know", NULL );
    }
    t->addr = U32( p + 4 );
    t->rows = p + 8;
    t->num = ( len - 8 ) / 10 - 1;
    if ( RowLine( t, t->num ) != 0 )
    {
        Die( "a .line table without its end row", NULL );
    }
    return len;
}

static void ReadRetail( const char *path )
{
    int i, overlay = 0;
    uint32_t prev = 0;

    Load( path );
    for ( i = 0; i < (int)U16( elf + 48 ); i++ )
    {
        const uint8_t *p = elf + U32( Section( i ) + 16 );
        uint32_t size = U32( Section( i ) + 20 );
        uint32_t len;

        if ( strcmp( SectionName( i ), ".line" ) )
        {
            continue;
        }
        for ( ; size; p += len, size -= len )
        {
            table_t *t = &tables[numTables++];

            if ( numTables > MAX_TABLES )
            {
                Die( "too many tables", NULL );
            }
            len = ReadTable( p, size, t );
            if ( t->addr >= OVERLAY_BASE && ( overlay == 0 || t->addr < prev ) )
            {
                overlay++;
            }
            prev = t->addr;
            t->overlay = overlay;
        }
    }
    if ( overlay != 4 )
    {
        Die( "the overlays' tables weren't told apart", NULL );
    }
}

static void ReadFunctions( const char *path )
{
    FILE *f = fopen( path, "r" );
    char line[2048], overlay[16], kind[16];

    if ( !f )
    {
        Die( "can't read ", path );
    }
    funcs = calloc( MAX_TABLES, sizeof( *funcs ) );
    while ( fgets( line, sizeof( line ), f ) && numFuncs < MAX_TABLES )
    {
        func_t *fn = &funcs[numFuncs];

        if ( sscanf( line, "%15[^\t]\t%x\t%u\t%199[^\t]\t%15[^\t]\t%*[^\t]\t%511[^\t\n]", overlay, &fn->addr, &fn->size,
                     fn->unit, kind, fn->symbol ) != 6 || line[0] == '#' )
        {
            continue;
        }
        for ( fn->overlay = 0; fn->overlay < 5 && strcmp( overlay, overlayName[fn->overlay] ); fn->overlay++ )
        {
        }
        numFuncs++;
    }
    fclose( f );
}

static const table_t *TableAt( int overlay, uint32_t addr )
{
    int i;

    for ( i = 0; i < numTables; i++ )
    {
        if ( tables[i].overlay == overlay && tables[i].addr == addr )
        {
            return &tables[i];
        }
    }
    return NULL;
}

static int PrintTable( const table_t *t )
{
    int i;

    if ( !t )
    {
        Die( "no line table for this function", NULL );
    }
    for ( i = 0; i < t->num; i++ )
    {
        printf( "%x\t%u\n", RowOffset( t, i ), RowLine( t, i ) );
    }
    return 0;
}

static int Retail( const char *name )
{
    const char *colon = strchr( name, ':' );
    int i;

    if ( colon )
    {
        for ( i = 0; i < 5; i++ )
        {
            if ( !strncmp( name, overlayName[i], colon - name ) && !overlayName[i][colon - name] )
            {
                return PrintTable( TableAt( i, strtoul( colon + 1, NULL, 16 ) ) );
            }
        }
        Die( "no overlay ", name );
    }
    for ( i = 0; i < numFuncs; i++ )
    {
        if ( !strcmp( funcs[i].symbol, name ) )
        {
            return PrintTable( TableAt( funcs[i].overlay, funcs[i].addr ) );
        }
    }
    Die( "not in the function table: ", name );
    return 2;
}

static int Object( const char *path, const char *name )
{
    int i;

    Load( path );
    for ( i = 0; i < (int)U16( elf + 48 ); i++ )
    {
        const uint8_t *rel = Section( i );
        const uint8_t *symtab, *entry, *line;
        table_t t;

        if ( strcmp( SectionName( i ), ".rel.line" ) || U32( rel + 20 ) < 8 )
        {
            continue;
        }
        symtab = Section( U32( rel + 24 ) );
        entry = elf + U32( symtab + 16 ) + ( U32( elf + U32( rel + 16 ) + 4 ) >> 8 ) * 16;
        if ( strcmp( (const char *)elf + U32( Section( U32( symtab + 24 ) ) + 16 ) + U32( entry ), name ) )
        {
            continue;
        }
        line = Section( U32( rel + 28 ) );
        ReadTable( elf + U32( line + 16 ), U32( line + 20 ), &t );
        return PrintTable( &t );
    }
    Die( "no line table in the object for ", name );
    return 2;
}

/* first and last line, and how many different lines hold code */
static int Span( const table_t *t, uint32_t *first, uint32_t *last )
{
    int i, j, different = 0;

    *first = ~0u;
    *last = 0;
    for ( i = 0; i < t->num; i++ )
    {
        uint32_t l = RowLine( t, i );

        *first = l < *first ? l : *first;
        *last = l > *last ? l : *last;
        for ( j = 0; j < i && RowLine( t, j ) != l; j++ )
        {
        }
        different += j == i;
    }
    return different;
}

typedef struct
{
    uint32_t first, last;
    int different;
    const func_t *fn;
} span_t;

static int BySource( const void *a, const void *b )
{
    const span_t *x = a, *y = b;

    if ( x->first != y->first )
    {
        return x->first < y->first ? -1 : 1;
    }
    return x->fn->addr < y->fn->addr ? -1 : x->fn->addr > y->fn->addr;
}

static int UnitSpans( const char *unit )
{
    span_t *s = calloc( numFuncs + 1, sizeof( *s ) );
    int i, n = 0;

    for ( i = 0; i < numFuncs; i++ )
    {
        const table_t *t = strcmp( funcs[i].unit, unit ) ? NULL : TableAt( funcs[i].overlay, funcs[i].addr );

        if ( t )
        {
            s[n].different = Span( t, &s[n].first, &s[n].last );
            s[n++].fn = &funcs[i];
        }
    }
    if ( !n )
    {
        Die( "no line tables for unit ", unit );
    }
    qsort( s, n, sizeof( *s ), BySource );
    printf( "first  last   lines  address   symbol\n" );
    for ( i = 0; i < n; i++ )
    {
        printf( "%-6u %-6u %-6d %08x  %s\n", s[i].first, s[i].last, s[i].different, s[i].fn->addr, s[i].fn->symbol );
    }
    free( s );
    return 0;
}

int main( int argc, char **argv )
{
    if ( argc == 4 && !strcmp( argv[1], "obj" ) )
    {
        return Object( argv[2], argv[3] );
    }
    if ( argc != 5 )
    {
        Die( "usage: lines retail|unit ELF FUNCTIONS.tsv NAME | obj OBJECT SYMBOL", NULL );
    }
    ReadRetail( argv[2] );
    ReadFunctions( argv[3] );
    if ( !strcmp( argv[1], "retail" ) )
    {
        return Retail( argv[4] );
    }
    if ( !strcmp( argv[1], "unit" ) )
    {
        return UnitSpans( argv[4] );
    }
    Die( "no mode ", argv[1] );
    return 2;
}

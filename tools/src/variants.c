/*
 * variants SOURCE SYMBOL SPEC OUTDIR -- write one copy of a unit per variant (tools/scripts/variants compiles them)
 *
 * SPEC holds the variants. Each starts with a line `@@ NAME` and holds one or more replacements:
 *
 *      @@ minutes-first
 *      <<<<
 *      the text to replace, whole lines or part of one
 *      ====
 *      its replacement
 *      >>>>
 *
 * The old text must occur exactly once in SYMBOL's parked block (#ifdef NON_MATCHING // ADDR SYMBOL ... #endif) or,
 * if it isn't there, exactly once in the unit. `<<<< include/source/x.h` replaces in that header instead (up to 8
 * of them in one variant): its copy goes to OUTDIR/NAME/include/, which the script puts before include/ on the search path. A replacement sees the
 * ones before it. Text matches exactly, indentation included.
 *
 * Writes OUTDIR/NAME.cpp and prints each NAME. Exit 2 with a message naming the variant when a text isn't found.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_VARIANTS 24
#define MAX_HEADERS 8     /* changed by one variant */

static void Die( const char *name, const char *msg, const char *arg )
{
    fprintf( stderr, "variants: %s%s%s%s\n", name ? name : "", name ? ": " : "", msg, arg ? arg : "" );
    exit( 2 );
}

static char *Slurp( const char *path )
{
    FILE *f = fopen( path, "rb" );
    char *b;
    long n;

    if ( !f )
    {
        Die( NULL, "can't read ", path );
    }
    fseek( f, 0, SEEK_END );
    n = ftell( f );
    rewind( f );
    b = malloc( n + 1 );
    if ( fread( b, 1, n, f ) != (size_t)n )
    {
        Die( NULL, "short read: ", path );
    }
    b[n] = 0;
    fclose( f );
    return b;
}

static void Spill( const char *path, const char *text )
{
    char dir[1024];
    FILE *f;
    char *p;

    snprintf( dir, sizeof dir, "%s", path );
    for ( p = dir + 1; ( p = strchr( p, '/' ) ); p++ )
    {
        *p = 0;
        mkdir( dir, 0777 );
        *p = '/';
    }
    if ( !( f = fopen( path, "wb" ) ) || fputs( text, f ) < 0 || fclose( f ) )
    {
        Die( NULL, "can't write ", path );
    }
}

/* the parked block of SYMBOL: its first character and the one past its #endif */
static int Block( const char *text, const char *sym, const char **lo, const char **hi )
{
    const char *p = text;
    size_t n = strlen( sym );

    while ( ( p = strstr( p, "#ifdef NON_MATCHING // " ) ) )
    {
        const char *s = strchr( p + 23, ' ' );
        if ( s && !strncmp( s + 1, sym, n ) && !isalnum( (unsigned char)s[1 + n] ) && s[1 + n] != '_' )
        {
            *lo = p;
            *hi = strstr( p, "\n#endif" );
            return *hi != NULL;
        }
        p++;
    }
    return 0;
}

/* the only occurrence of OLD in [lo, hi); *n counts them */
static const char *Only( const char *lo, const char *hi, const char *old, int *n )
{
    const char *p = lo, *at = NULL;

    *n = 0;
    while ( ( p = strstr( p, old ) ) && p + strlen( old ) <= hi )
    {
        at = at ? at : p;
        ++*n;
        p++;
    }
    return at;
}

/* the text between the line after *p and the line that is exactly MARK (or starts with it); *p moves past it */
static char *Part( char **p, const char *mark, const char *name )
{
    char *b = *p, *e = b;

    while ( *e )
    {
        char *nl = strchr( e, '\n' );
        if ( !strncmp( e, mark, 4 ) && ( e[4] == '\n' || e[4] == '\r' || !e[4] ) )
        {
            char *t = strndup( b, e - b );
            size_t n = strlen( t );
            if ( n && t[n - 1] == '\n' )
            {
                t[n - 1] = 0;
            }
            *p = nl ? nl + 1 : e + strlen( e );
            return t;
        }
        if ( !nl )
        {
            break;
        }
        e = nl + 1;
    }
    Die( name, "no line ", mark );
    return NULL;
}

int main( int argc, char **argv )
{
    char *spec, *unit, *p, *text = NULL, *header[MAX_HEADERS];
    char name[64] = "", hpath[MAX_HEADERS][512], path[1024];
    int count = 0, headers = 0, h;

    if ( argc != 5 )
    {
        Die( NULL, "usage: variants SOURCE SYMBOL SPEC OUTDIR", NULL );
    }
    unit = Slurp( argv[1] );
    spec = Slurp( argv[3] );
    for ( p = spec;; )
    {
        char *nl = strchr( p, '\n' );
        int end = !*p;

        if ( end || !strncmp( p, "@@ ", 3 ) )
        {
            if ( text )
            {
                snprintf( path, sizeof path, "%s/%s.cpp", argv[4], name );
                Spill( path, text );
                for ( h = 0; h < headers; h++ )
                {
                    snprintf( path, sizeof path, "%s/%s/%s", argv[4], name, hpath[h] );
                    Spill( path, header[h] );
                }
                printf( "%s\n", name );
            }
            if ( end )
            {
                break;
            }
            if ( ++count > MAX_VARIANTS )
            {
                Die( NULL, "more than 24 variants in one batch", NULL );
            }
            if ( sscanf( p + 3, "%60[A-Za-z0-9_.-]", name ) != 1 )
            {
                Die( NULL, "a variant's name is letters, digits, _ . or -", NULL );
            }
            text = strdup( unit );
            headers = 0;
        }
        else if ( !strncmp( p, "<<<<", 4 ) )
        {
            char file[512] = "", **buf = &text, *old, *new, *out;
            const char *at = NULL, *lo, *hi;
            int n = 0;

            if ( !text )
            {
                Die( NULL, "a replacement before the first `@@ NAME`", NULL );
            }
            sscanf( p + 4, "%*[ ]%511[^\r\n]", file );
            p = nl ? nl + 1 : p + strlen( p );
            old = Part( &p, "====", name );
            new = Part( &p, ">>>>", name );
            if ( !*old )
            {
                Die( name, "empty text to replace", NULL );
            }
            if ( file[0] )
            {
                if ( strncmp( file, "include/", 8 ) || strstr( file, ".." ) )
                {
                    Die( name, "a header is a path under include/, not ", file );
                }
                for ( h = 0; h < headers && strcmp( hpath[h], file ); h++ )
                {
                }
                if ( h == MAX_HEADERS )
                {
                    Die( name, "more than 8 headers in one variant", NULL );
                }
                if ( h == headers )
                {
                    strcpy( hpath[h], file );
                    header[headers++] = Slurp( file );
                }
                buf = &header[h];
            }
            else if ( Block( text, argv[2], &lo, &hi ) )
            {
                at = Only( lo, hi, old, &n );
            }
            if ( !n )
            {
                at = Only( *buf, *buf + strlen( *buf ), old, &n );
            }
            if ( n != 1 )
            {
                Die( name, n ? "text occurs more than once: " : "text not found: ", old );
            }
            out = malloc( strlen( *buf ) + strlen( new ) + 1 );
            memcpy( out, *buf, at - *buf );
            strcpy( out + ( at - *buf ), new );
            strcat( out, at + strlen( old ) );
            *buf = out;
            continue;
        }
        p = nl ? nl + 1 : p + strlen( p );
    }
    if ( !count )
    {
        Die( NULL, "no `@@ NAME` line in ", argv[3] );
    }
    return 0;
}

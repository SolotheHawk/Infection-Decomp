/*
 * put SOURCE [FILE] -- write parked functions' bodies and park notes into a unit (FILE, or standard input)
 *
 *      @@ SYMBOL [NOTE]
 *      the function, whole, as it goes between its #ifdef and #endif
 *
 * One section per function. With a NOTE (OPEN: ..., MATCH-PENDING: ...) the #ifdef line's reason becomes that;
 * without one it stays. A section with no body changes the note alone. Only blocks parked under #ifdef NON_MATCHING
 * are written; when a section names a function that isn't, or holds a preprocessor line that would break the
 * block, nothing is.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void Die( const char *what, const char *arg )
{
    fprintf( stderr, "put: %s%s (nothing written)\n", what, arg );
    exit( 2 );
}

static char *Slurp( FILE *f, const char *name )
{
    size_t n = 0, cap = 1 << 16, got;
    char *b = malloc( cap );

    if ( !f )
    {
        Die( "can't read ", name );
    }
    while ( ( got = fread( b + n, 1, cap - n - 1, f ) ) > 0 )
    {
        n += got;
        if ( cap - n < 2 )
        {
            b = realloc( b, cap *= 2 );
        }
    }
    b[n] = 0;
    return b;
}

/* SYMBOL's #ifdef line, or NULL; *end is the start of the line of its #endif */
static char *Block( char *text, const char *sym, char **end )
{
    size_t n = strlen( sym );
    char *p = text;

    while ( ( p = strstr( p, "#ifdef NON_MATCHING // " ) ) )
    {
        char *s = strchr( p + 23, ' ' );

        if ( ( p == text || p[-1] == '\n' ) && s && !strncmp( s + 1, sym, n ) &&
             !isalnum( (unsigned char)s[1 + n] ) && s[1 + n] != '_' )
        {
            *end = strstr( p, "\n#endif" );
            if ( *end )
            {
                ++*end;
                return p;
            }
        }
        p++;
    }
    return NULL;
}

int main( int argc, char **argv )
{
    char *text, *spec, *p, *next;
    FILE *f;
    int count = 0;

    if ( argc != 2 && argc != 3 )
    {
        fprintf( stderr, "usage: put SOURCE [FILE]\n" );
        return 2;
    }
    text = Slurp( fopen( argv[1], "rb" ), argv[1] );
    spec = Slurp( argc == 3 ? fopen( argv[2], "rb" ) : stdin, argc == 3 ? argv[2] : "standard input" );
    for ( p = spec; isspace( (unsigned char)*p ); p++ )
    {
    }
    if ( strncmp( p, "@@ ", 3 ) )
    {
        Die( "the input must start with `@@ SYMBOL`", "" );
    }
    for ( ; p && *p; p = next )
    {
        char sym[512], *note, *body, *e, *lo, *hi, *head, *out;
        size_t n;

        next = strstr( p + 3, "\n@@ " );
        if ( next )
        {
            *next++ = 0;
        }
        body = strchr( p, '\n' );
        if ( body )
        {
            *body++ = 0;
        }
        else
        {
            body = p + strlen( p );
        }
        if ( sscanf( p + 3, "%511s", sym ) != 1 )
        {
            Die( "a section without a symbol", "" );
        }
        note = strstr( p + 3, sym ) + strlen( sym );
        note += strspn( note, " \t" );
        for ( e = note + strlen( note ); e > note && isspace( (unsigned char)e[-1] ); )
        {
            *--e = 0;
        }
        while ( *body == '\n' || *body == '\r' )
        {
            body++;
        }
        for ( e = body + strlen( body ); e > body && isspace( (unsigned char)e[-1] ); )
        {
            *--e = 0;
        }
        if ( !strncmp( body, "#endif", 6 ) || strstr( body, "\n#endif" ) || strstr( body, "#ifdef NON_MATCHING" ) )
        {
            Die( "the body closes or nests the parked block: ", sym );
        }
        if ( !*body && !*note )
        {
            Die( "neither a body nor a note: ", sym );
        }
        lo = Block( text, sym, &hi );
        if ( !lo )
        {
            Die( "not a parked function of this unit: ", sym );
        }
        /* "#ifdef NON_MATCHING // ADDR SYMBOL[ NOTE]" */
        head = strchr( lo + 23, ' ' ) + 1 + strlen( sym );
        e = strchr( head, '\n' );
        out = malloc( strlen( text ) + strlen( body ) + strlen( note ) + 8 );
        if ( *note )
        {
            n = sprintf( out, "%.*s %s\n", (int)( head - text ), text, note );
        }
        else
        {
            n = sprintf( out, "%.*s", (int)( e + 1 - text ), text );
        }
        if ( *body )
        {
            n += sprintf( out + n, "%s\n", body );
        }
        else
        {
            n += sprintf( out + n, "%.*s", (int)( hi - ( e + 1 ) ), e + 1 );
        }
        strcpy( out + n, hi );
        text = out;
        printf( "%s:%s%s\n", sym, *body ? " body" : "", *note ? " note" : "" );
        count++;
    }
    f = fopen( argv[1], "wb" );
    if ( !f || fputs( text, f ) < 0 || fclose( f ) )
    {
        fprintf( stderr, "put: can't write %s\n", argv[1] );
        return 2;
    }
    return count ? 0 : 2;
}

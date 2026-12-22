/*
 * stall -- the stall limit on a function's diff rounds
 *
 *   stall record SYMBOL WORDS HASH [BODY]   one compile of SYMBOL: WORDS differing words, HASH of its compiled
 *                                    code, BODY a hash of its source
 *   stall check SYMBOL               exit 3 when SYMBOL is stalled
 *   stall batch SYMBOL WORDS HASH    one batch of variants, the best one's WORDS and HASH: a round unless it
 *                                    improved, even when the best is the code the function already had
 *   stall best SYMBOL                the fewest words it reached (nothing if it isn't tracked)
 *   stall lead SYMBOL REASON...      a new lead: reopen a stalled SYMBOL, the reason logged; once per function
 *   stall reopen SYMBOL REASON...    the orchestrator's: reopen it again, logged as such
 *   stall clear SYMBOL               SYMBOL matches: forget it
 *   stall list                       every tracked function
 *
 * A round counts only when the compiled code changed (HASH differs from the last round), so re-running a diff
 * on the same body costs nothing. With BODY given (a `match` of the whole unit) the function's own source must
 * have changed too: another function's or a header's edit that moves its code is not its round. A round that lowers the word count resets the count; any other changed round
 * adds one. After the limit's number of such rounds in a row (STALL_LIMIT in the environment, else
 * build/stall.limit, which `lane start --stall N` writes, else 6) the function is stalled: `diff` stops showing it
 * and `match` marks it, until a new lead is logged with `stall lead`. The worker then parks the function with
 * its measured note and moves on.
 *
 * State: build/stall.tsv (symbol, best, rounds since best, last hash, leads used, last body), per checkout; leads are
 * appended to build/stall-leads.tsv (symbol, words, reason) for the lane's report.
 * Exit: 0 normal, 3 stalled (or a lead refused), 2 usage.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STATE "build/stall.tsv"
#define LEADS "build/stall-leads.tsv"
#define LIMIT "build/stall.limit"

typedef struct
{
    char sym[512];
    int best, rounds, leads;
    char hash[80], body[80];
} Row;

static Row *g_rows;
static int g_n, g_cap;

static void Load( void )
{
    FILE *f = fopen( STATE, "r" );
    char line[1024];

    if ( !f )
    {
        return;
    }
    while ( fgets( line, sizeof line, f ) )
    {
        Row r;
        memset( &r, 0, sizeof r );
        if ( sscanf( line, "%511s\t%d\t%d\t%79s\t%d\t%79s", r.sym, &r.best, &r.rounds, r.hash, &r.leads, r.body ) < 4 )
        {
            continue;
        }
        if ( g_n == g_cap )
        {
            g_cap = g_cap ? g_cap * 2 : 64;
            g_rows = realloc( g_rows, g_cap * sizeof *g_rows );
        }
        g_rows[g_n++] = r;
    }
    fclose( f );
}

static void Save( void )
{
    FILE *f = fopen( STATE ".tmp", "w" );
    int i;

    if ( !f )
    {
        perror( STATE );
        exit( 2 );
    }
    for ( i = 0; i < g_n; i++ )
    {
        if ( g_rows[i].sym[0] )
        {
            fprintf( f, "%s\t%d\t%d\t%s\t%d\t%s\n", g_rows[i].sym, g_rows[i].best, g_rows[i].rounds, g_rows[i].hash,
                     g_rows[i].leads, g_rows[i].body[0] ? g_rows[i].body : "-" );
        }
    }
    fclose( f );
    rename( STATE ".tmp", STATE );
}

static Row *Find( const char *sym, int add )
{
    int i;

    for ( i = 0; i < g_n; i++ )
    {
        if ( !strcmp( g_rows[i].sym, sym ) )
        {
            return &g_rows[i];
        }
    }
    if ( !add )
    {
        return NULL;
    }
    if ( g_n == g_cap )
    {
        g_cap = g_cap ? g_cap * 2 : 64;
        g_rows = realloc( g_rows, g_cap * sizeof *g_rows );
    }
    memset( &g_rows[g_n], 0, sizeof *g_rows );
    snprintf( g_rows[g_n].sym, sizeof g_rows[g_n].sym, "%s", sym );
    g_rows[g_n].best = -1;
    strcpy( g_rows[g_n].hash, "-" );
    return &g_rows[g_n++];
}

/* STALL_LIMIT in the environment, else the lane's build/stall.limit (lane start --stall N), else 6 */
static int Limit( void )
{
    static int n;
    const char *e;
    FILE *f;

    if ( n )
    {
        return n;
    }
    if ( ( e = getenv( "STALL_LIMIT" ) ) && atoi( e ) > 0 )
    {
        return n = atoi( e );
    }
    if ( ( f = fopen( LIMIT, "r" ) ) )
    {
        if ( fscanf( f, "%d", &n ) != 1 || n <= 0 )
        {
            n = 0;
        }
        fclose( f );
    }
    return n ? n : ( n = 6 );
}

static void Stalled( const Row *r )
{
    printf( "STALL: %s has had %d changed rounds without going below %d words (limit %d).\n"
            "Park it with its measured note and move on.\n", r->sym, r->rounds, r->best, Limit() );
    if ( r->leads )
    {
        printf( "It was already reopened once: a further lead goes into the lane's report, for the orchestrator.\n" );
        return;
    }
    printf( "Only a NEW lead (a helper, type, header or debug-info fact found outside its own trial and error; never\n"
            "another spelling) reopens it, once: tools/build/stall lead %s \"<the lead>\"\n", r->sym );
}

int main( int argc, char **argv )
{
    const char *cmd = argc > 1 ? argv[1] : "";
    Row *r;

    Load();
    if ( !strcmp( cmd, "list" ) )
    {
        int i;
        for ( i = 0; i < g_n; i++ )
        {
            printf( "%-60s best %5d  rounds %2d%s  leads %d\n", g_rows[i].sym, g_rows[i].best, g_rows[i].rounds,
                    g_rows[i].rounds >= Limit() ? " STALLED" : "        ", g_rows[i].leads );
        }
        return 0;
    }
    if ( argc < 3 )
    {
        fprintf( stderr, "usage: stall record SYMBOL WORDS HASH [BODY] | batch SYMBOL WORDS HASH | check SYMBOL | best SYMBOL | lead SYMBOL REASON | "
                         "reopen SYMBOL REASON | clear SYMBOL | list\n" );
        return 2;
    }
    if ( ( !strcmp( cmd, "record" ) && ( argc == 5 || argc == 6 ) ) || ( !strcmp( cmd, "batch" ) && argc == 5 ) )
    {
        int words = atoi( argv[3] );
        if ( words == 0 )
        {
            if ( ( r = Find( argv[2], 0 ) ) )
            {
                r->sym[0] = 0;
                Save();
            }
            return 0;
        }
        r = Find( argv[2], 1 );
        if ( !strcmp( cmd, "batch" ) || strcmp( r->hash, argv[4] ) )
        {
            if ( r->best < 0 || words < r->best )
            {
                r->best = words;
                r->rounds = 0;
            }
            else if ( r->rounds < Limit() && ( argc == 5 || strcmp( r->body, argv[5] ) ) )
            {
                r->rounds++;
            }
            snprintf( r->hash, sizeof r->hash, "%s", argv[4] );
            if ( argc == 6 )
            {
                snprintf( r->body, sizeof r->body, "%s", argv[5] );
            }
            Save();
        }
        return r->rounds >= Limit() ? 3 : 0;
    }
    if ( !strcmp( cmd, "check" ) )
    {
        r = Find( argv[2], 0 );
        if ( r && r->rounds >= Limit() )
        {
            Stalled( r );
            return 3;
        }
        return 0;
    }
    if ( !strcmp( cmd, "best" ) )
    {
        if ( ( r = Find( argv[2], 0 ) ) )
        {
            printf( "%d\n", r->best );
        }
        return 0;
    }
    if ( !strcmp( cmd, "clear" ) )
    {
        if ( ( r = Find( argv[2], 0 ) ) )
        {
            r->sym[0] = 0;
            Save();
        }
        return 0;
    }
    if ( ( !strcmp( cmd, "lead" ) || !strcmp( cmd, "reopen" ) ) && argc >= 4 )
    {
        int again = !strcmp( cmd, "reopen" );
        FILE *f;
        int i;
        r = Find( argv[2], 0 );
        if ( !r || r->rounds < Limit() )
        {
            printf( "%s is not stalled: no lead needed\n", argv[2] );
            return 0;
        }
        if ( r->leads && !again )
        {
            printf( "%s was already reopened once: park it, and put the lead in the lane's report.\n", r->sym );
            return 3;
        }
        r->rounds = 0;
        r->leads++;
        Save();
        if ( ( f = fopen( LEADS, "a" ) ) )
        {
            fprintf( f, "%s\t%d\t%s", r->sym, r->best, again ? "(orchestrator) " : "" );
            for ( i = 3; i < argc; i++ )
            {
                fprintf( f, "%s%s", i > 3 ? " " : "", argv[i] );
            }
            fputc( '\n', f );
            fclose( f );
        }
        printf( "%s reopened for %d more rounds (lead logged in " LEADS ")\n", r->sym, Limit() );
        return 0;
    }
    fprintf( stderr, "usage: stall record SYMBOL WORDS HASH [BODY] | batch SYMBOL WORDS HASH | check SYMBOL | best SYMBOL | lead SYMBOL REASON | "
                         "reopen SYMBOL REASON | clear SYMBOL | list\n" );
    return 2;
}

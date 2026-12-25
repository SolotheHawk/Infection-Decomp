/*
 * align [-r] [-c N] [-l RL CL SOURCE | -L RL CL] RETAIL COMPILED -- two disassemblies of one function side by side, lined up by content
 *
 * A row-by-row comparison is useless past the first inserted or missing instruction. This one finds the longest
 * common run of instructions first (tools/scripts/diff uses it when the sizes differ, and for -r).
 *
 * Input: one instruction per line, four bytes each, in order: "op<tab>operands", branch targets as +0xOFFSET from the
 * function's start, and "  <- TYPE SYMBOL" after a relocated one. Two instructions are the same when their text is,
 * except that a relocated field compares by its symbol (@N literals and $N static counters without their number)
 * and a branch by where its target was lined up, not by the offset.
 *   -r    ignore which register an operand is (sp, gp, ra and zero stay): what is left is structure
 *   -c N  rows of context (default 3; negative: every row)
 *   -l RL CL SOURCE   instead of the rows, the original's statements (tools/scripts/lines): RL and CL are the two sides'
 *         line tables ("offset<TAB>line" rows, tools/build/lines), SOURCE the file our lines are in. One row per retail
 *         source line, in source order: the lines of ours whose code lines up with its code
 *   -L RL CL          the rows, each with its two source lines
 * Marks: * the pair differs, < only in retail, > only in the compiled code, ~ a branch that lands elsewhere.
 * A reading aid: fcheck decides what matches.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char *text;
    char *key;
    int target; /* branch target, as an instruction index; -1 for none */
} insn_t;

typedef struct
{
    int l, r; /* instruction index per side, -1 for none */
    char mark;
} row_t;

static int maskRegs;

static int IsRegister( const char *s, size_t n )
{
    if ( n == 2 && ( ( strchr( "vast", s[0] ) && isdigit( (unsigned char)s[1] ) ) ) )
    {
        return 1;
    }
    if ( ( n == 2 && !strncmp( s, "s8", 2 ) ) || ( n == 2 && !strncmp( s, "fp", 2 ) ) )
    {
        return 1;
    }
    return s[0] == '$' && n >= 3 && s[1] == 'f' && isdigit( (unsigned char)s[2] );
}

/* the symbol without the parts a compile numbers by itself: @123 -> @, name$123 -> name$; no addend */
static void AddSymbol( char *out, const char *sym )
{
    size_t n = strcspn( sym, "+ \t\n" );
    size_t i;

    out += strlen( out );
    for ( i = 0; i < n; i++ )
    {
        *out++ = sym[i];
        if ( sym[i] == '@' || sym[i] == '$' )
        {
            while ( i + 1 < n && isdigit( (unsigned char)sym[i + 1] ) )
            {
                i++;
            }
        }
    }
    *out = 0;
}

static void MakeKey( insn_t *in, char *line )
{
    char *ref = strstr( line, "  <- " ), *sym = "", *p, *plus;
    char key[1024], text[1400], *k = key;
    int call = ref && ( !strncmp( line, "jal\t", 4 ) || !strncmp( line, "j\t", 2 ) );

    /* "op<tab>operands  <- TYPE SYMBOL" -> the instruction, and the symbol alone */
    if ( ref )
    {
        *ref = 0;
        sym = strchr( ref + 5, ' ' );
        sym = sym && strlen( sym ) < 300 ? sym + 1 : "";
    }
    plus = strstr( line, "+0x" );
    in->target = !ref && ( line[0] == 'b' || line[0] == 'j' ) && plus ? (int)( strtol( plus + 1, NULL, 16 ) / 4 ) : -1;
    if ( call )
    {
        k += sprintf( k, "%.*s", (int)strcspn( line, "\t" ), line );
    }
    for ( p = line; !call && *p && *p != ' ' && k < key + 700; )
    {
        size_t n = strcspn( p, "\t,() " );

        if ( in->target >= 0 && p == plus )
        {
            break;
        }
        /* a relocated instruction's number is the field the relocation fills in */
        if ( ref && ( isdigit( (unsigned char)*p ) || ( *p == '-' && isdigit( (unsigned char)p[1] ) ) ) )
        {
            *k++ = '#';
        }
        else if ( maskRegs && p != line && IsRegister( p, n ) )
        {
            *k++ = 'R';
        }
        else
        {
            memcpy( k, p, n );
            k += n;
        }
        p += n;
        if ( *p && *p != ' ' )
        {
            *k++ = *p++;
        }
    }
    *k = 0;
    if ( ref )
    {
        strcat( key, " " );
        AddSymbol( key, sym );
    }
    in->key = strdup( key );
    snprintf( text, sizeof text, "%.*s%s%s", (int)( call ? strcspn( line, "\t" ) : strlen( line ) ), line, !ref ? "" : call ? " " : "  ", sym );
    for ( p = text; *p; p++ )
    {
        *p = *p == '\t' ? ' ' : *p;
    }
    in->text = strdup( text );
}

static insn_t *Load( const char *path, int *n )
{
    FILE *f = fopen( path, "r" );
    insn_t *v = NULL;
    char line[1024];
    int cap = 0;

    if ( !f )
    {
        fprintf( stderr, "align: can't read %s\n", path );
        exit( 2 );
    }
    *n = 0;
    while ( fgets( line, sizeof line, f ) )
    {
        if ( *n == cap )
        {
            cap = cap ? cap * 2 : 1024;
            v = realloc( v, cap * sizeof *v );
        }
        line[strcspn( line, "\r\n" )] = 0;
        MakeKey( &v[( *n )++], line );
    }
    fclose( f );
    return v;
}

/* the source line of each of n instructions, from the rows of a line table */
static int *LoadLines( const char *path, int n )
{
    FILE *f = fopen( path, "r" );
    int *line = calloc( n + 1, sizeof *line );
    unsigned int off, l;
    int i = 0, cur = 0;

    if ( !f || !line )
    {
        fprintf( stderr, "align: can't read %s\n", path );
        exit( 2 );
    }
    while ( fscanf( f, "%x %u", &off, &l ) == 2 )
    {
        for ( ; i < n && i < (int)( off / 4 ); i++ )
        {
            line[i] = cur;
        }
        cur = l;
    }
    for ( ; i < n; i++ )
    {
        line[i] = cur;
    }
    fclose( f );
    return line;
}

/* the text of line n of a file, without its indentation */
static const char *SourceText( const char *path, int n )
{
    static char text[1024];
    FILE *f = fopen( path, "r" );
    char *p = text;

    text[0] = 0;
    while ( f && n-- > 0 && fgets( text, sizeof text, f ) )
    {
    }
    if ( f )
    {
        fclose( f );
    }
    text[strcspn( text, "\r\n" )] = 0;
    while ( *p == ' ' || *p == '\t' )
    {
        p++;
    }
    return p;
}

static int CompareInts( const void *a, const void *b )
{
    return *(const int *)a - *(const int *)b;
}

/* the different lines of a side, sorted */
static int *Different( const int *line, int n, int *count )
{
    int *v = malloc( ( n + 1 ) * sizeof *v );
    int i, k = 0;

    memcpy( v, line, n * sizeof *v );
    qsort( v, n, sizeof *v, CompareInts );
    for ( i = 0; i < n; i++ )
    {
        if ( i == 0 || v[i] != v[i - 1] )
        {
            v[k++] = v[i];
        }
    }
    *count = k;
    return v;
}

/* one row per retail source line, in source order, beside the lines of ours whose instructions line up with its own */
static void PrintStatements( const row_t *row, int n, int exact, const int *lineL, int nl, const int *lineR, int nr, const char *source )
{
    int numL, numR, i, j, r, joined = 0, split = 0, order = 0, alone = 0, extra = 0, prev = -1;
    int *left = Different( lineL, nl, &numL ), *right = Different( lineR, nr, &numR );
    int *votes = calloc( (size_t)numL * numR + 1, sizeof *votes );
    int *owners = calloc( numR + 1, sizeof *owners );

    for ( r = 0; r < n; r++ )
    {
        if ( row[r].l >= 0 && row[r].r >= 0 && row[r].mark != '*' )
        {
            i = (int *)bsearch( &lineL[row[r].l], left, numL, sizeof *left, CompareInts ) - left;
            j = (int *)bsearch( &lineR[row[r].r], right, numR, sizeof *right, CompareInts ) - right;
            votes[i * numR + j]++;
        }
    }
    for ( i = 0; i < numL; i++ )
    {
        int best = 0;

        for ( j = 0; j < numR; j++ )
        {
            best = votes[i * numR + j] > best ? votes[i * numR + j] : best;
        }
        for ( j = 0; j < numR; j++ )
        {
            /* where the code differs, a few instructions line up by chance */
            if ( !exact && votes[i * numR + j] * 5 < best )
            {
                votes[i * numR + j] = 0;
            }
            owners[j] += votes[i * numR + j] > 0;
        }
    }
    printf( "retail   from  words  ours\n" );
    for ( i = 0; i < numL; i++ )
    {
        int words = 0, first = 0, rows = 0, shared = 0, top = -1;
        char mark[4] = "   ";

        for ( r = nl - 1; r >= 0; r-- )
        {
            if ( lineL[r] == left[i] )
            {
                first = r;
                words++;
            }
        }
        for ( j = 0; j < numR; j++ )
        {
            if ( votes[i * numR + j] )
            {
                rows++;
                shared |= owners[j] > 1;
                top = top < 0 || votes[i * numR + j] > votes[i * numR + top] ? j : top;
            }
        }
        if ( rows > 1 )
        {
            mark[0] = 'J';
            joined++;
        }
        if ( shared )
        {
            mark[1] = 'S';
            split++;
        }
        if ( top >= 0 && top < prev )
        {
            mark[2] = 'O';
            order++;
        }
        prev = top > prev ? top : prev;
        printf( "%-6d  +%-5x %4d  %s", left[i], first * 4, words, mark );
        if ( !rows )
        {
            printf( " -\n" );
            alone++;
        }
        for ( j = 0, r = 0; j < numR; j++ )
        {
            if ( votes[i * numR + j] )
            {
                printf( "%*s %5d  %s\n", r++ ? 24 : 0, "", right[j], SourceText( source, right[j] ) );
            }
        }
    }
    for ( j = 0; j < numR; j++ )
    {
        if ( !owners[j] )
        {
            printf( "-                        %5d  %s\n", right[j], SourceText( source, right[j] ) );
            extra++;
        }
    }
    printf( "statements: retail %d lines, ours %d; J %d retail lines hold several of ours, S %d share one of ours, O %d out of order, "
            "%d only in retail, %d only in ours\n", numL, numR, joined, split, order, alone, extra );
}

int main( int argc, char **argv )
{
    insn_t *L, *R;
    int nl, nr, w, i, j, n = 0, ctx = 3, a = 1, hunks = 0, onlyL = 0, onlyR = 0, pairs = 0, moved = 0, skip = 0;
    unsigned short *t;
    row_t *row;
    int *lineL, *lineR, *srcL = NULL, *srcR = NULL;
    const char *tableL = NULL, *tableR = NULL, *source = NULL;
    char *show;

    for ( ; a < argc && argv[a][0] == '-'; a++ )
    {
        if ( !strcmp( argv[a], "-r" ) )
        {
            maskRegs = 1;
        }
        else if ( !strcmp( argv[a], "-c" ) && a + 1 < argc )
        {
            ctx = atoi( argv[++a] );
        }
        else if ( ( !strcmp( argv[a], "-L" ) && a + 2 < argc ) || ( !strcmp( argv[a], "-l" ) && a + 3 < argc ) )
        {
            int statements = argv[a][1] == 'l';

            tableL = argv[++a];
            tableR = argv[++a];
            source = statements ? argv[++a] : NULL;
        }
        else
        {
            break;
        }
    }
    if ( argc - a != 2 )
    {
        fprintf( stderr, "usage: align [-r] [-c N] [-l RL CL SOURCE | -L RL CL] RETAIL COMPILED\n" );
        return 2;
    }
    L = Load( argv[a], &nl );
    R = Load( argv[a + 1], &nr );
    if ( nl > 65000 || nr > 65000 )
    {
        fprintf( stderr, "align: function too large\n" );
        return 2;
    }
    w = nr + 1;
    t = calloc( (size_t)( nl + 1 ) * w, sizeof *t );
    row = malloc( ( nl + nr + 1 ) * sizeof *row );
    if ( !t || !row )
    {
        fprintf( stderr, "align: out of memory\n" );
        return 2;
    }
    for ( i = nl - 1; i >= 0; i-- )
    {
        for ( j = nr - 1; j >= 0; j-- )
        {
            unsigned short down = t[( i + 1 ) * (size_t)w + j], right = t[i * (size_t)w + j + 1];

            t[i * (size_t)w + j] = !strcmp( L[i].key, R[j].key ) ? t[( i + 1 ) * (size_t)w + j + 1] + 1
                                                                  : down > right ? down : right;
        }
    }
    for ( i = j = 0; i < nl || j < nr; )
    {
        int i0 = i, j0 = j;

        if ( i < nl && j < nr && !strcmp( L[i].key, R[j].key ) )
        {
            row[n].l = i++;
            row[n].r = j++;
            row[n++].mark = ' ';
            continue;
        }
        while ( ( i < nl || j < nr ) && !( i < nl && j < nr && !strcmp( L[i].key, R[j].key ) ) )
        {
            if ( j >= nr || ( i < nl && t[( i + 1 ) * (size_t)w + j] >= t[i * (size_t)w + j + 1] ) )
            {
                i++;
            }
            else
            {
                j++;
            }
        }
        hunks++;
        while ( i0 < i || j0 < j )
        {
            row[n].l = i0 < i ? i0++ : -1;
            row[n].r = j0 < j ? j0++ : -1;
            row[n].mark = row[n].l < 0 ? '>' : row[n].r < 0 ? '<' : '*';
            onlyL += row[n].mark == '<';
            onlyR += row[n].mark == '>';
            pairs += row[n].mark == '*';
            n++;
        }
    }
    /* where each side's instruction ended up: a branch is the same when both targets start at one row, or in one hunk */
    lineL = malloc( ( nl + 1 ) * sizeof *lineL );
    lineR = malloc( ( nr + 1 ) * sizeof *lineR );
    {
        int nextL = n, nextR = n, group = n;

        lineL[nl] = lineR[nr] = n;
        for ( i = n - 1; i >= 0; i-- )
        {
            group = row[i].mark == ' ' || group == n || row[i + 1].mark == ' ' ? i : group;
            nextL = nextR = group;
            if ( row[i].l >= 0 )
            {
                lineL[row[i].l] = nextL;
            }
            if ( row[i].r >= 0 )
            {
                lineR[row[i].r] = nextR;
            }
        }
    }
    for ( i = 0; i < n; i++ )
    {
        int tl, tr;

        if ( row[i].mark != ' ' || ( tl = L[row[i].l].target ) < 0 || ( tr = R[row[i].r].target ) < 0 )
        {
            continue;
        }
        if ( tl > nl || tr > nr || lineL[tl] != lineR[tr] )
        {
            int k, lo, hi;

            /* one target opens a hunk and the other follows it: only unmatched rows lie between them */
            if ( tl <= nl && tr <= nr )
            {
                lo = lineL[tl] < lineR[tr] ? lineL[tl] : lineR[tr];
                hi = lineL[tl] < lineR[tr] ? lineR[tr] : lineL[tl];
                for ( k = lo; k < hi && row[k].mark != ' '; k++ )
                {
                }
                if ( k == hi )
                {
                    continue;
                }
            }
            row[i].mark = '~';
            moved++;
        }
    }
    if ( tableL )
    {
        srcL = LoadLines( tableL, nl );
        srcR = LoadLines( tableR, nr );
    }
    if ( source )
    {
        PrintStatements( row, n, hunks == 0, srcL, nl, srcR, nr, source );
        return 0;
    }
    show = calloc( n + 1, 1 );
    for ( i = 0; i < n; i++ )
    {
        if ( ctx < 0 || row[i].mark != ' ' )
        {
            for ( j = i - ( ctx < 0 ? 0 : ctx ); j <= i + ( ctx < 0 ? 0 : ctx ); j++ )
            {
                if ( j >= 0 && j < n )
                {
                    show[j] = 1;
                }
            }
        }
    }
    for ( i = 0; i < n; i++ )
    {
        char off[8] = "";

        if ( !show[i] )
        {
            skip++;
            continue;
        }
        if ( skip )
        {
            printf( "     ... %d matching rows\n", skip );
            skip = 0;
        }
        if ( row[i].l >= 0 )
        {
            snprintf( off, sizeof off, "%x", row[i].l * 4 );
        }
        if ( srcL )
        {
            /* the line where its code begins or goes on after another's */
            char a0[12] = "", b0[12] = "";

            if ( row[i].l >= 0 && ( row[i].l == 0 || srcL[row[i].l] != srcL[row[i].l - 1] ) )
            {
                snprintf( a0, sizeof a0, "%d", srcL[row[i].l] );
            }
            if ( row[i].r >= 0 && ( row[i].r == 0 || srcR[row[i].r] != srcR[row[i].r - 1] ) )
            {
                snprintf( b0, sizeof b0, "%d", srcR[row[i].r] );
            }
            printf( "%5s %5s ", a0, b0 );
        }
        printf( "%4s %c %-46.46s | %s\n", off, row[i].mark, row[i].l < 0 ? "" : L[row[i].l].text,
                row[i].r < 0 ? "" : R[row[i].r].text );
    }
    if ( skip )
    {
        printf( "     ... %d matching rows\n", skip );
    }
    printf( "aligned%s: %d places differ: %d words changed, %d only in retail, %d only compiled, %d branches land elsewhere\n",
            maskRegs ? " (registers ignored)" : "", hunks, pairs, onlyL, onlyR, moved );
    return 0;
}

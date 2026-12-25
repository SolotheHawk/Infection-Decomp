/*
 * progressmap.c -- the README's progress image: a map of the game's code, as an SVG on stdout.
 *
 *   progressmap config/functions.tsv build/report.tsv SRCDIR
 *
 * Every function is a rectangle whose area is its size in bytes. The functions of a code unit sit together in a
 * unit's rectangle, the units of the game (source/), the engine (system/) and the header-only inline copies in
 * their own regions: a treemap, laid out with the squarified algorithm. A function is green when it matches
 * under the rules, amber when it is byte-exact but held back (MATCH-PENDING), blue when its unit has source but
 * the function is still open, grey when its unit has no source yet. The totals go to stderr in the line
 * `report` prints, so that `progress` can check the two agree.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define W        1100.0
#define MAPY     150.0
#define MAPH     590.0
#define PAGEH    (MAPY + MAPH + 16.0)

typedef struct { double x, y, w, h; } Rect;
typedef struct { double v; int id; } Item;
typedef struct { char *unit, *sym; char st; } Row;
typedef struct { char *unit, *sym, *ovl; int size; char st; } Fn;
typedef struct { char *name; int region, first, n, hasSrc; double bytes, matched; } Unit;

static const char *regionName[3] = { "game", "engine", "inline" };

static void *Xalloc( size_t n )
{
    void *p = calloc( 1, n );
    if ( !p )
    {
        fprintf( stderr, "progressmap: out of memory\n" );
        exit( 1 );
    }
    return p;
}

static char *Dup( const char *s )
{
    return strcpy( Xalloc( strlen( s ) + 1 ), s );
}

static int ByUnitSym( const void *a, const void *b )
{
    const Row *x = a, *y = b;
    int c = strcmp( x->unit, y->unit );
    return c ? c : strcmp( x->sym, y->sym );
}

static int BySym( const void *a, const void *b )
{
    return strcmp( ( (const Row *)a )->sym, ( (const Row *)b )->sym );
}

static int FnByUnit( const void *a, const void *b )
{
    return strcmp( ( (const Fn *)a )->unit, ( (const Fn *)b )->unit );
}

static int ItemDesc( const void *a, const void *b )
{
    double d = ( (const Item *)b )->v - ( (const Item *)a )->v;
    return d > 0 ? 1 : d < 0 ? -1 : 0;
}

// squarified treemap: items sorted by size, descending; out[item id] is its rectangle inside r
static void Squarify( const Item *it, int n, Rect r, Rect *out )
{
    double total = 0, scale;
    int i = 0, j, k;

    for ( k = 0; k < n; k++ )
    {
        total += it[k].v;
    }
    scale = total > 0 ? r.w * r.h / total : 0;
    while ( i < n )
    {
        double s = r.w < r.h ? r.w : r.h, sum = 0, worst = 1e300;

        if ( r.w < 1e-6 || r.h < 1e-6 )
        {
            for ( ; i < n; i++ )
            {
                out[it[i].id] = ( Rect ){ r.x, r.y, 0, 0 };
            }
            break;
        }
        for ( j = i; j < n; j++ )
        {
            double a = it[j].v * scale, ns = sum + a, mx = it[i].v * scale;
            double r1 = s * s * mx / ( ns * ns ), r2 = ns * ns / ( s * s * a );
            double nw = r1 > r2 ? r1 : r2;
            if ( j > i && nw > worst )
            {
                break;
            }
            sum = ns;
            worst = nw;
        }
        if ( r.w >= r.h )
        {
            double sw = sum / r.h, y = r.y;
            for ( k = i; k < j; k++ )
            {
                double hh = it[k].v * scale / sw;
                out[it[k].id] = ( Rect ){ r.x, y, sw, hh };
                y += hh;
            }
            r.x += sw;
            r.w -= sw;
        }
        else
        {
            double sh = sum / r.w, x = r.x;
            for ( k = i; k < j; k++ )
            {
                double ww = it[k].v * scale / sh;
                out[it[k].id] = ( Rect ){ x, r.y, ww, sh };
                x += ww;
            }
            r.y += sh;
            r.h -= sh;
        }
        i = j;
    }
}

static int Region( const char *unit )
{
    size_t n = strlen( unit );
    if ( n > 2 && unit[n - 2] == '.' && unit[n - 1] == 'h' )
    {
        return 2;
    }
    return !strncmp( unit, "source/", 7 ) ? 0 : !strncmp( unit, "system/", 7 ) ? 1 : 2;
}

static const char *Commas( double v )
{
    static char buf[4][32];
    static int n;
    char raw[32], *o = buf[n = ( n + 1 ) & 3];
    int len = snprintf( raw, sizeof raw, "%.0f", v ), i;

    for ( i = 0; i < len; i++ )
    {
        *o++ = raw[i];
        if ( ( len - i ) % 3 == 1 && i < len - 1 )
        {
            *o++ = ',';
        }
    }
    *o = 0;
    return buf[n];
}

static void Bar( double x, double y, const char *label, double pct, double m, double t, const char *unit )
{
    double w = 520.0 * pct / 100.0;
    printf( "<text x=\"%.0f\" y=\"%.0f\" class=\"l\">%s</text>", x, y, label );
    printf( "<text x=\"%.0f\" y=\"%.0f\" class=\"r\">%.2f%%</text>", x + 520, y, pct );
    printf( "<rect x=\"%.0f\" y=\"%.0f\" width=\"520\" height=\"12\" rx=\"6\" class=\"n\"/>", x, y + 7 );
    printf( "<rect x=\"%.0f\" y=\"%.0f\" width=\"%.1f\" height=\"12\" rx=\"6\" class=\"m\"/>", x, y + 7, w < 12 ? 12 : w );
    printf( "<text x=\"%.0f\" y=\"%.0f\" class=\"d\">%s of %s %s</text>\n", x, y + 33, Commas( m ), Commas( t ), unit );
}

int main( int argc, char **argv )
{
    FILE *f;
    char line[1024], path[1200];
    Row *rows = 0, *bysym = 0;
    Fn *fn = 0;
    Unit *un = 0;
    int nrows = 0, nfn = 0, nun = 0, i, k;
    double fm = 0, ft = 0, bm = 0, bt = 0;

    if ( argc != 4 )
    {
        fprintf( stderr, "usage: progressmap functions.tsv report.tsv SRCDIR\n" );
        return 2;
    }
    if ( !( f = fopen( argv[2], "r" ) ) )
    {
        perror( argv[2] );
        return 1;
    }
    rows = Xalloc( 20000 * sizeof( Row ) );
    while ( fgets( line, sizeof line, f ) && nrows < 20000 )
    {
        char *u = strtok( line, "\t\n" ), *s = strtok( 0, "\t\n" ), *t = strtok( 0, "\t\n" );
        if ( u && s && t )
        {
            rows[nrows++] = ( Row ){ Dup( u ), Dup( s ), !strcmp( t, "MATCH" ) ? 'm' : !strcmp( t, "MATCH-PENDING" ) ? 'p' : 0 };
        }
    }
    fclose( f );
    qsort( rows, nrows, sizeof( Row ), ByUnitSym );
    bysym = Xalloc( nrows * sizeof( Row ) );
    memcpy( bysym, rows, nrows * sizeof( Row ) );
    qsort( bysym, nrows, sizeof( Row ), BySym );

    if ( !( f = fopen( argv[1], "r" ) ) )
    {
        perror( argv[1] );
        return 1;
    }
    fn = Xalloc( 8000 * sizeof( Fn ) );
    while ( fgets( line, sizeof line, f ) && nfn < 8000 )
    {
        char *c[7] = { 0 };
        char *p = line, *e;
        for ( k = 0; k < 7 && p; k++ )
        {
            c[k] = p;
            e = strpbrk( p, "\t\n" );
            if ( e )
            {
                *e = 0;
                p = e + 1;
            }
            else
            {
                p = 0;
            }
        }
        if ( k < 7 || !c[6] || ( strcmp( c[4], "game" ) && strcmp( c[4], "inline" ) ) )
        {
            continue;
        }
        fn[nfn++] = ( Fn ){ Dup( c[3] ), Dup( c[6] ), Dup( c[0] ), atoi( c[2] ), 0 };
    }
    fclose( f );
    qsort( fn, nfn, sizeof( Fn ), FnByUnit );

    // each function's status; the units
    un = Xalloc( nfn * sizeof( Unit ) );
    for ( i = 0; i < nfn; i++ )
    {
        Row key = { fn[i].unit, fn[i].sym, 0 }, *r = bsearch( &key, rows, nrows, sizeof( Row ), ByUnitSym );
        if ( !r && Region( fn[i].unit ) == 2 )
        {
            /* filed under a header, or a merged inline copy, which exists once per overlay that expands it: this
               overlay's copy is matched when a unit of the same overlay has a row for it */
            int j, row;
            for ( row = 0; row < nrows && !r; row++ )
            {
                if ( strcmp( bysym[row].sym, fn[i].sym ) )
                {
                    continue;
                }
                for ( j = 0; j < nfn && strcmp( fn[j].unit, bysym[row].unit ); j++ )
                {
                }
                if ( j < nfn && !strcmp( fn[j].ovl, fn[i].ovl ) )
                {
                    r = &bysym[row];
                }
            }
        }
        fn[i].st = r && r->st ? r->st : 0;
        if ( !nun || strcmp( un[nun - 1].name, fn[i].unit ) )
        {
            snprintf( path, sizeof path, "%s/%s", argv[3], fn[i].unit );
            un[nun].name = fn[i].unit;
            un[nun].region = Region( fn[i].unit );
            un[nun].first = i;
            un[nun].hasSrc = un[nun].region != 2 && access( path, R_OK ) == 0;
            nun++;
        }
        un[nun - 1].n++;
        un[nun - 1].bytes += fn[i].size;
        if ( fn[i].st == 'm' )
        {
            un[nun - 1].matched += fn[i].size;
            fm++;
            bm += fn[i].size;
        }
        bt += fn[i].size;
    }
    ft = nfn;
    for ( i = 0; i < nfn; i++ )
    {
        if ( !fn[i].st )
        {
            // an open function in a unit that has source is blue, otherwise grey
            Unit *u = &un[0];
            for ( k = 0; k < nun; k++ )
            {
                if ( un[k].first <= i && i < un[k].first + un[k].n )
                {
                    u = &un[k];
                }
            }
            fn[i].st = u->hasSrc ? 's' : 'n';
        }
    }
    fprintf( stderr, "matched under the rules: %.0f of %.0f functions (%.2f%%), %.0f bytes (%.2f%%)\n", fm, ft,
             100 * fm / ft, bm, 100 * bm / bt );

    printf( "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%.0f\" height=\"%.0f\" viewBox=\"0 0 %.0f %.0f\" "
            "role=\"img\" aria-label=\"Map of the decompilation's progress\">\n", W, PAGEH, W, PAGEH );
    printf( "<style>text{font-family:-apple-system,Segoe UI,Helvetica,Arial,sans-serif}"
            ".t{font-size:17px;font-weight:600;fill:#e6e8ee}.l{font-size:13px;fill:#e6e8ee}"
            ".r{font-size:13px;font-weight:600;fill:#e6e8ee;text-anchor:end}.d{font-size:11px;fill:#9aa1b2}"
            ".rg{font-size:11px;font-weight:600;fill:#9aa1b2;letter-spacing:.5px}"
            ".k,.kb{font-size:9.5px;fill:#e6e8ee}.kb{stroke:#14161b;stroke-width:2.5px;stroke-linejoin:round}"
            ".m{fill:#4cc38a}.p{fill:#e5b567}.s{fill:#5d6f99}.n{fill:#3a3e49}.u{fill:#14161b}.g{fill:#1b1e25}"
            ".f{stroke:#14161b;stroke-width:.35}</style>\n" );
    printf( "<rect width=\"%.0f\" height=\"%.0f\" rx=\"10\" fill=\"#22252d\"/>\n", W, PAGEH );
    printf( "<text x=\"24\" y=\"32\" class=\"t\">.hack//Infection: map of the code</text>\n" );
    Bar( 24, 62, "Functions", 100 * fm / ft, fm, ft, "functions" );
    Bar( 556, 62, "Code bytes", 100 * bm / bt, bm, bt, "bytes" );
    // legend
    {
        static const struct { const char *c, *t; } key[3] = { { "m", "matches" }, { "s", "open or parked" },
                                                                { "n", "no source yet" } };
        double x = 24;
        for ( k = 0; k < 3; k++ )
        {
            printf( "<rect x=\"%.0f\" y=\"122\" width=\"10\" height=\"10\" rx=\"2\" class=\"%s\"/>"
                    "<text x=\"%.0f\" y=\"131\" class=\"d\">%s</text>\n", x, key[k].c, x + 15, key[k].t );
            x += 15 + 6.2 * strlen( key[k].t ) + 22;
        }
        printf( "<text x=\"%.0f\" y=\"131\" class=\"d\" text-anchor=\"end\">each box is a function, sized by its bytes</text>\n",
                W - 24 );
    }

    // regions, units, functions
    {
        Item ri[3], *ui, *fi;
        Rect rr[3], *ur, *fr;
        double rb[3] = { 0, 0, 0 };
        int nr = 0, r;

        ui = Xalloc( nun * sizeof( Item ) );
        ur = Xalloc( nun * sizeof( Rect ) );
        fi = Xalloc( nfn * sizeof( Item ) );
        fr = Xalloc( nfn * sizeof( Rect ) );
        for ( k = 0; k < nun; k++ )
        {
            rb[un[k].region] += un[k].bytes;
        }
        for ( r = 0; r < 3; r++ )
        {
            ri[r] = ( Item ){ rb[r], r };
        }
        qsort( ri, 3, sizeof( Item ), ItemDesc );
        nr = rb[2] > 0 ? 3 : 2;
        Squarify( ri, nr, ( Rect ){ 12, MAPY, W - 24, MAPH }, rr );
        for ( r = 0; r < 3; r++ )
        {
            Rect q = rr[r], in;
            int nu = 0, u;
            double rm = 0;

            if ( rb[r] <= 0 )
            {
                continue;
            }
            printf( "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" class=\"g\"/>\n", q.x + .5, q.y + .5,
                    q.w - 1, q.h - 1 );
            in = ( Rect ){ q.x + 3, q.y + 16, q.w - 6, q.h - 19 };
            for ( u = 0; u < nun; u++ )
            {
                if ( un[u].region == r )
                {
                    ui[nu++] = ( Item ){ un[u].bytes, u };
                    rm += un[u].matched;
                }
            }
            if ( q.w > 40 )
            {
                printf( "<text x=\"%.1f\" y=\"%.1f\" class=\"rg\">%s %.0f%%</text>\n", q.x + 6, q.y + 12,
                        regionName[r], 100 * rm / rb[r] );
            }
            qsort( ui, nu, sizeof( Item ), ItemDesc );
            Squarify( ui, nu, in, ur );
            for ( k = 0; k < nu; k++ )
            {
                Unit *un1 = &un[ui[k].id];
                Rect c = ur[ui[k].id], fin;
                int nf = 0, j;
                char label[80], *b;

                printf( "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" class=\"u\"/>\n", c.x + .4, c.y + .4,
                        c.w - .8, c.h - .8 );
                fin = ( Rect ){ c.x + 1, c.y + 1, c.w - 2, c.h - 2 };
                if ( fin.w > 0.5 && fin.h > 0.5 )
                {
                    for ( j = 0; j < un1->n; j++ )
                    {
                        fi[nf++] = ( Item ){ fn[un1->first + j].size, j };
                    }
                    qsort( fi, nf, sizeof( Item ), ItemDesc );
                    Squarify( fi, nf, fin, fr );
                    for ( j = 0; j < nf; j++ )
                    {
                        Rect q2 = fr[fi[j].id];
                        // full-size boxes with a thin outline in the unit's colour: they keep their shape when the
                        // image is scaled down (a 0.15 gap and crisp edges vanish below a pixel)
                        if ( q2.w > 0.1 && q2.h > 0.1 )
                        {
                            printf( "<rect x=\"%.2f\" y=\"%.2f\" width=\"%.2f\" height=\"%.2f\" class=\"f %c\"/>\n",
                                    q2.x, q2.y, q2.w, q2.h, fn[un1->first + fi[j].id].st );
                        }
                    }
                }
                // a label on the big units: the name and how much of it matches
                b = strrchr( un1->name, '/' );
                snprintf( label, sizeof label, "%s", b ? b + 1 : un1->name );
                if ( ( b = strrchr( label, '.' ) ) )
                {
                    *b = 0;
                }
                if ( c.w > 22 + 5.3 * strlen( label ) && c.h > 26 )
                {
                    // drawn twice: a dark outline, then the text over it (no reliance on paint-order)
                    const char *cls[2] = { "kb", "k" };
                    int pass;
                    for ( pass = 0; pass < 2; pass++ )
                    {
                        printf( "<text x=\"%.1f\" y=\"%.1f\" class=\"%s\">%s</text>"
                                "<text x=\"%.1f\" y=\"%.1f\" class=\"%s\">%.0f%%</text>\n", c.x + 4, c.y + 12,
                                cls[pass], label, c.x + 4, c.y + 23, cls[pass], 100 * un1->matched / un1->bytes );
                    }
                }
            }
        }
    }
    printf( "</svg>\n" );
    return 0;
}

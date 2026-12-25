/*
 * rules.c -- the decomp-code-rules checker (the mechanical rows of rules.md, "Making [match] mechanical").
 *
 *   rules FILE...          one finding per line:  file:line<TAB>function<TAB>tier<TAB>rule<TAB>text
 *
 * tier "match"    blocks a match: the function is MATCH-PENDING (R1, R2, R4, R17, R18; R18 also where a
 *                  function uses a macro whose body holds inline assembly that isn't an original helper).
 * tier "advisory" open work that doesn't block: R7 placeholders, R33 banners, R35 braces, R37 #if 0.
 * R13 (declared virtual without a retail vtable slot) needs vtable data: `vptr` checks where each vtable pointer sits,
 * nothing here lists the slots.
 *
 * Deliberately narrow: hardware volatile with a `// volatile: <evidence>` note, offsetof tables,
 * the project's NON_MATCHING parking blocks and macro bodies are not flagged.
 * Exit status 1 if any [match] finding was printed.
 */
#define _XOPEN_SOURCE 700
#include <ctype.h>
#include <ftw.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINE 4096

static int g_matchFindings;

/* AGENTS.md, "PROVISIONAL-PRAGMA ruling": 1 counts a marked `#pragma schedule off` over an inline copy (listed
   as advisory); set to 0 to revoke the ruling, which makes every such function MATCH-PENDING */
#define PROVISIONAL_PRAGMA 1

/* AGENTS.md, "PROVISIONAL-VOLATILE ruling": 1 counts the functions a PROVISIONAL-VOLATILE marker names, over a function
   of a .cpp with a local `volatile short` (one advisory for each name); set to 0 to revoke the ruling, which makes
   every one of them MATCH-PENDING */
#define PROVISIONAL_VOLATILE 1


/* a top-level type definition; hash: of its body's text (spaces dropped), to tell a copied type (the same
   body) from a unit-private one (S: one name, a different layout in each unit) */
typedef struct { char name[128]; char file[512]; int line; unsigned long hash; } TypeDef;
static TypeDef *g_types;
static int      g_ntypes, g_captypes;

static void Finding( const char *file, int line, const char *fn, const char *tier, const char *rule, const char *text )
{
    printf( "%s:%d\t%s\t%s\t%s\t%s\n", file, line, fn[0] ? fn : "-", tier, rule, text );
    if ( !strcmp( tier, "match" ) ) g_matchFindings++;
}

/* one finding for each function a PROVISIONAL-VOLATILE marker names: `<marker>: A, B::c (AGENTS.md; ...)` */
static void VolatileFindings( const char *path, int ln, const char *names )
{
    char list[1024], *n, *save;
    snprintf( list, sizeof list, "%s", names );
    list[strcspn( list, "(" )] = 0;
    for ( n = strtok_r( list, ", \t", &save ); n; n = strtok_r( NULL, ", \t", &save ) )
        Finding( path, ln, n, PROVISIONAL_VOLATILE ? "advisory" : "match", "R17",
                 PROVISIONAL_VOLATILE ? "provisional: counted under the PROVISIONAL-VOLATILE ruling"
                                      : "volatile short (the PROVISIONAL-VOLATILE ruling is revoked)" );
}

/* the text after a control statement's parenthesized head (`for ( a; b; c )`), or s if it has none */
static const char *AfterHead( const char *s )
{
    const char *p = strchr( s, '(' );
    int depth = 0;
    if ( !p ) return s;
    for ( ; *p; p++ )
    {
        if ( *p == '(' ) depth++;
        if ( *p == ')' && --depth == 0 ) return p + 1;
    }
    return p;
}

/* is `word` present as a whole token in s */
static const char *Token( const char *s, const char *word )
{
    size_t n = strlen( word );
    const char *p = s;
    while ( ( p = strstr( p, word ) ) )
    {
        int before = p == s || !( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' );
        int after = !( isalnum( (unsigned char)p[n] ) || p[n] == '_' );
        if ( before && after ) return p;
        p += n;
    }
    return NULL;
}

/* R17: a #pragma that steers code generation. `schedule` has its own test (the ruling); one that only lays out data or
   guards a header is no steering */
static int SteeringPragma( const char *s, char *text, size_t cap )
{
    static const char *plain[] = { "once", "enumsalwaysint", "schedule", NULL };
    char word[64];
    int i;
    if ( sscanf( s, "# pragma %63[A-Za-z0-9_]", word ) != 1 ) return 0;
    for ( i = 0; plain[i]; i++ ) if ( !strcmp( word, plain[i] ) ) return 0;
    snprintf( text, cap, "#pragma %s steers the compiler", word );
    return 1;
}

/* s without its blanks, but for the ones that keep two words apart */
static void Pack( const char *s, char *out, size_t cap )
{
    size_t n = 0;
    for ( ; *s && n + 2 < cap; s++ )
    {
        if ( isspace( (unsigned char)*s ) ) continue;
        if ( n && isspace( (unsigned char)s[-1] ) && ( isalnum( (unsigned char)*s ) || *s == '_' ) &&
             ( isalnum( (unsigned char)out[n - 1] ) || out[n - 1] == '_' ) ) out[n++] = ' ';
        out[n++] = *s;
    }
    out[n] = 0;
}

/* is text in s, not as the end of a longer name */
static int AtWord( const char *s, const char *text )
{
    const char *p;
    for ( p = s; ( p = strstr( p, text ) ); p++ )
        if ( p == s || !( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' ) ) return 1;
    return 0;
}

static int Placeholder( const char *s, char *hit, size_t cap )
{
    static const char *pre[] = { "FUN_", "DAT_", "sub_", "unk_", "local_", "param_", "field_0x", "uStack", "iVar", "uVar", "pvVar", "fVar", NULL };
    const char *p = s;
    int i;
    for ( i = 0; pre[i]; i++ )
    {
        const char *q = s;
        while ( ( q = strstr( q, pre[i] ) ) )
        {
            /* local_ and param_ are placeholders only as the decompiler writes them, with a number or an
               offset after them (local_3c, param_1): retail's own names like local_world are original */
            int numbered = ( strcmp( pre[i], "local_" ) && strcmp( pre[i], "param_" ) ) || isxdigit( (unsigned char)q[strlen( pre[i] )] );
            if ( numbered && ( q == s || !( isalnum( (unsigned char)q[-1] ) || q[-1] == '_' ) ) )
            {
                size_t n = 0;
                while ( isalnum( (unsigned char)q[n] ) || q[n] == '_' ) n++;
                snprintf( hit, cap, "%.*s", (int)n, q );
                return 1;
            }
            q++;
        }
    }
    /* address-like identifier: 6-8 hex digits containing a digit, optionally after a prefix */
    for ( p = s; *p; p++ )
    {
        if ( ( isalpha( (unsigned char)*p ) || *p == '_' ) && ( p == s || !( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' ) ) )
        {
            const char *e = p;
            while ( isalnum( (unsigned char)*e ) || *e == '_' ) e++;
            /* trailing hex run */
            {
                const char *h = e;
                int digit = 0, n = 0;
                while ( h > p && isxdigit( (unsigned char)h[-1] ) ) { h--; n++; if ( isdigit( (unsigned char)*h ) ) digit = 1; }
                if ( n >= 6 && n <= 8 && digit && ( h == p || h[-1] == '_' || !isxdigit( (unsigned char)h[-1] ) ) &&
                     !( h - p >= 2 && h[-1] == 'x' && h[-2] == '0' ) )
                {
                    snprintf( hit, cap, "%.*s", (int)( e - p ), p );
                    return 1;
                }
            }
            p = e - 1;
        }
    }
    return 0;
}

/* strip // and block comments and string/char literals; keeps a copy of the trailing // comment */
static void Strip( char *line, int *inBlock, char *comment, size_t ccap )
{
    char *r = line, *w = line;
    comment[0] = 0;
    while ( *r )
    {
        if ( *inBlock )
        {
            if ( r[0] == '*' && r[1] == '/' ) { *inBlock = 0; r += 2; }
            else r++;
            continue;
        }
        if ( r[0] == '/' && r[1] == '*' ) { *inBlock = 1; r += 2; *w++ = ' '; continue; }
        if ( r[0] == '/' && r[1] == '/' ) { snprintf( comment, ccap, "%s", r + 2 ); break; }
        if ( *r == '"' || *r == '\'' )
        {
            char q = *r++;
            *w++ = q;
            while ( *r && *r != q ) { if ( *r == '\\' && r[1] ) r++; r++; }
            if ( *r ) r++;
            *w++ = q;
            continue;
        }
        *w++ = *r++;
    }
    *w = 0;
}

/* R18 through a macro: macros whose body holds inline assembly, collected before the checks from the files
   given and every header under include/, so a use in a function counts as that function's assembly */
static char g_asmMacro[64][128];
static int  g_asmAllowed[64]; /* an original asm helper: passes every test of AGENTS.md's R18 ruling */
static int  g_nasmMacro;

/* is the mnemonic acceptable in an original asm helper. R18 (the user's ruling) allows a helper the evidence
   shows the original had; the evidence is the RULE-EXCEPTION comment above the macro (instruction, retail sites,
   why no C spelling reproduces it), which the reviewer reads. The tool only requires a real instruction */
static int IsInstruction( const char *m )
{
    return isalpha( (unsigned char)m[0] );
}

/* do the asm templates in a macro body hold real instructions? An asm without a string template
   (a `asm { }` block) can't be checked, so it doesn't pass */
static int HoldsInstructions( const char *body )
{
    const char *p = body;
    int found = 0;
    while ( ( p = strstr( p, "asm" ) ) )
    {
        int before = p == body || !( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' ) || ( p - body >= 2 && p[-1] == '_' && p[-2] == '_' );
        const char *q = p + 3;
        int ninsn = 0;
        p = q;
        if ( q[0] == '_' && q[1] == '_' ) q += 2;
        if ( !before || isalnum( (unsigned char)*q ) || *q == '_' ) continue;
        while ( isspace( (unsigned char)*q ) ) q++;
        if ( !strncmp( q, "__volatile__", 12 ) ) q += 12;
        else if ( !strncmp( q, "volatile", 8 ) ) q += 8;
        while ( isspace( (unsigned char)*q ) ) q++;
        if ( *q++ != '(' ) return 0;
        /* the template: the adjacent string literals before the first constraint colon */
        for ( ;; )
        {
            char insn[MAXLINE];
            size_t n = 0;
            while ( isspace( (unsigned char)*q ) ) q++;
            if ( *q != '"' ) break;
            for ( q++; ; q++ )
            {
                int end = !*q || *q == '"', sep = end || *q == ';' || ( q[0] == '\\' && q[1] == 'n' );
                if ( sep )
                {
                    insn[n] = 0;
                    if ( n ) { if ( !IsInstruction( insn ) ) return 0; ninsn++; n = 0; }
                    if ( end ) break;
                    if ( *q == '\\' ) q++;
                    continue;
                }
                if ( q[0] == '\\' && q[1] == 't' ) { q++; if ( n ) insn[n++] = ' '; continue; }
                if ( ( n || !isspace( (unsigned char)*q ) ) && n < sizeof insn - 1 ) insn[n++] = *q;
            }
            if ( *q == '"' ) q++;
        }
        if ( !ninsn ) return 0;
        found = 1;
    }
    return found;
}

/* a macro holding assembly is complete: it is an original helper when it is marked, sits in a header under
   include/, and its templates hold real instructions (ccASSERT's nop: the one named exception) */
static void AddAsmMacro( const char *path, const char *name, const char *body, int marked )
{
    int i;
    if ( g_nasmMacro >= 64 ) return;
    for ( i = 0; i < g_nasmMacro; i++ )
        if ( !strcmp( g_asmMacro[i], name ) ) return;
    g_asmAllowed[g_nasmMacro] = marked && !strncmp( path, "include/", 8 ) &&
                                ( !strcmp( name, "ccASSERT" ) || HoldsInstructions( body ) );
    snprintf( g_asmMacro[g_nasmMacro++], sizeof g_asmMacro[0], "%s", name );
}

static void CollectAsmMacros( const char *path )
{
    FILE *f = fopen( path, "r" );
    char raw[MAXLINE], name[128] = "", body[4 * MAXLINE];
    size_t len = 0;
    int cont = 0, marked = 0, prevMarked = 0, hasAsm = 0;
    if ( !f ) return;
    while ( fgets( raw, sizeof raw, f ) )
    {
        const char *s = raw;
        size_t n;
        raw[strcspn( raw, "\r\n" )] = 0;
        while ( isspace( (unsigned char)*s ) ) s++;
        if ( !cont )
        {
            const char *p;
            if ( strncmp( s, "#define", 7 ) )
            {
                /* the marker may be on any line of the comment block right above the #define */
                int mk = strstr( s, "RULE-EXCEPTION: R18" ) != NULL;
                prevMarked = !strncmp( s, "//", 2 ) ? ( prevMarked || mk ) : mk;
                continue;
            }
            marked = prevMarked; prevMarked = 0;
            p = s + 7;
            while ( isspace( (unsigned char)*p ) ) p++;
            n = strspn( p, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_" );
            snprintf( name, sizeof name, "%.*s", (int)n, p );
            len = 0;
            hasAsm = 0;
        }
        hasAsm |= Token( s, "asm" ) || Token( s, "__asm" ) || Token( s, "__asm__" );
        n = strlen( raw );
        cont = n && raw[n - 1] == '\\';
        /* the body so far, continuation backslashes dropped */
        if ( len + strlen( s ) + 2 < sizeof body )
            len += snprintf( body + len, sizeof body - len, "%.*s ", (int)( strlen( s ) - ( cont ? 1 : 0 ) ), s );
        if ( !cont )
        {
            if ( name[0] && hasAsm ) AddAsmMacro( path, name, body, marked );
            name[0] = 0;
        }
    }
    fclose( f );
}

static int CollectHeader( const char *path, const struct stat *st, int type, struct FTW *ftw )
{
    size_t n = strlen( path );
    (void)st; (void)ftw;
    if ( type == FTW_F && n > 2 && !strcmp( path + n - 2, ".h" ) ) CollectAsmMacros( path );
    return 0;
}

static const char *AsmMacroUse( const char *s, int *allowed )
{
    int i;
    for ( i = 0; i < g_nasmMacro; i++ )
        if ( Token( s, g_asmMacro[i] ) ) { *allowed = g_asmAllowed[i]; return g_asmMacro[i]; }
    return NULL;
}

static void CheckFile( const char *path )
{
    FILE *f = fopen( path, "r" );
    char raw[MAXLINE], line[MAXLINE], comment[MAXLINE], fn[256] = "";
    int ln = 0, depth = 0, inBlock = 0, inMacro = 0, parked = 0, ifdepth = 0, parkDepth = -1, if0 = 0;
    int isSource = strstr( path, ".cpp" ) || strstr( path, ".CPP" ) || strstr( path, ".c" );
    int bannerSeen = 0, allowed = 0;
    int bodyOf = -1, bodyDepth = 0;   /* the type definition whose body is being hashed, and its depth */
    char pendingName[256] = "";
    int recentBanner = 0;
    int volLine = -100;                                   /* the last PROVISIONAL-VOLATILE marker, and its names */
    char volNames[1024] = "";
    int markLine = -100, schedOff = 0, schedMarked = 0;   /* the last PROVISIONAL-PRAGMA marker, and the region */
    int r18Line = -100;
    /* an empty block over several lines: the starts of the two code lines before this one, the nearer first, and the
       line of an empty `if` that waits for its else */
    char before[2][16] = { "", "" }, endsStmt = 0;
    int emptyIf = 0;
    int unitDeclLine = -100;                              /* the last UNIT-DECLARATION marker, and its global */
    char unitDecl[128] = "";

    if ( !f ) { fprintf( stderr, "rules: cannot open %s\n", path ); return; }
    while ( fgets( raw, sizeof raw, f ) )
    {
        char *s;
        int opens = 0, closes = 0;
        char hit[128];
        ln++;
        raw[strcspn( raw, "\r\n" )] = 0;
        {
            /* a banner: a line made of '=' (inside a block comment, id style) or one with both slash-star and === */
            const char *b = raw;
            while ( *b == ' ' || *b == '\t' ) b++;
            if ( ( !strncmp( b, "====", 4 ) && strspn( b, "=" ) == strlen( b ) ) || ( strstr( raw, "/*" ) && strstr( raw, "===" ) ) )
                bannerSeen = 1;
            /* or the comment above an inline helper, which covers the helpers it introduces */
            if ( b == raw && !strncmp( b, "// invented name", 16 ) ) bannerSeen = 1;
        }
        if ( strstr( raw, "RULE-EXCEPTION: R17, PROVISIONAL-PRAGMA" ) ) markLine = ln;
        {
            const char *mark = "RULE-EXCEPTION: R17, PROVISIONAL-VOLATILE:", *m = strstr( raw, mark );
            if ( m ) { volLine = ln; snprintf( volNames, sizeof volNames, "%s", m + strlen( mark ) ); }
        }
        if ( strstr( raw, "RULE-EXCEPTION: R18" ) ) r18Line = ln;
        {
            const char *mark = "RULE-EXCEPTION: R2, UNIT-DECLARATION:", *m = strstr( raw, mark );
            if ( m && sscanf( m + strlen( mark ), " %127[A-Za-z0-9_]", unitDecl ) == 1 ) unitDeclLine = ln;
        }
        snprintf( line, sizeof line, "%s", raw );
        Strip( line, &inBlock, comment, sizeof comment );
        s = line;
        while ( isspace( (unsigned char)*s ) ) s++;
        {
            size_t n = strlen( s );
            while ( n && isspace( (unsigned char)s[n - 1] ) ) s[--n] = 0;
        }

        /* preprocessor */
        if ( *s == '#' )
        {
            if ( strstr( s, "NON_MATCHING" ) && ( strstr( s, "ifdef" ) || strstr( s, "#if" ) ) ) { parked = 1; parkDepth = ifdepth; }
            if ( !strncmp( s, "#if", 3 ) ) { ifdepth++; if ( strstr( s, "#if 0" ) ) { if0 = ifdepth; Finding( path, ln, fn, "advisory", "R37", "#if 0 block" ); } }
            if ( !strncmp( s, "#endif", 6 ) ) { if ( parked && ifdepth - 1 == parkDepth ) parked = 0; if ( if0 == ifdepth ) if0 = 0; ifdepth--; }
            if ( !strncmp( s, "#else", 5 ) && parked && ifdepth - 1 == parkDepth ) parked = 0; /* the #else of a parking block is live */
            inMacro = s[strlen( s ) - 1] == '\\';
            if ( !strncmp( s, "#define", 7 ) ) continue;
            /* R17: scheduling switched off steers the compiler; only the marked, ruled use may count */
            if ( strstr( s, "pragma" ) && strstr( s, "schedule" ) && !parked && !if0 )
            {
                schedOff = strstr( s, "off" ) != NULL;
                if ( schedOff ) schedMarked = ln - markLine <= 6;
                if ( schedOff && !isSource ) Finding( path, ln, fn, "match", "R17", "#pragma schedule off in a header" );
            }
            if ( !parked && !if0 && SteeringPragma( s, hit, sizeof hit ) ) Finding( path, ln, fn, "match", "R17", hit );
            if ( Token( s, "INCLUDE_ASM" ) ) Finding( path, ln, fn, "match", "R18", "INCLUDE_ASM" );
            continue;
        }
        if ( inMacro ) { inMacro = line[strlen( line ) ? strlen( line ) - 1 : 0] == '\\'; continue; }
        if ( parked || if0 ) goto count;

        /* function start: an identifier followed by ( at depth 0, the body opening on this or a later line */
        if ( depth == 0 && isSource && strchr( s, '(' ) && !strchr( s, ';' ) && !Token( s, "typedef" ) )
        {
            char *p = strchr( s, '(' ), *e = p;
            while ( e > s && isspace( (unsigned char)e[-1] ) ) e--;
            p = e;
            while ( p > s && ( isalnum( (unsigned char)p[-1] ) || p[-1] == '_' || p[-1] == ':' || p[-1] == '~' ) ) p--;
            if ( e > p ) snprintf( pendingName, sizeof pendingName, "%.*s", (int)( e - p ), p );
        }

        /* R2: extern outside a header; a unit's own declaration the debug info proves is marked right above it */
        if ( isSource && Token( s, "extern" ) && !strstr( s, "\"C\"" ) )
        {
            if ( ln - unitDeclLine <= 4 && Token( s, unitDecl ) )
                Finding( path, ln, fn, "advisory", "R2", "the unit's own declaration (AGENTS.md, UNIT-DECLARATION ruling)" );
            else
                Finding( path, ln, fn, "match", "R2", "extern declaration outside a header" );
        }

        /* R18: inline assembly */
        if ( Token( s, "asm" ) || Token( s, "__asm" ) || Token( s, "__asm__" ) )
        {
            /* an original helper written as an inline function in a header, marked right above it */
            if ( !isSource && !strncmp( path, "include/", 8 ) && ln - r18Line <= 12 )
                Finding( path, ln, fn, "advisory", "R18", "original asm helper function (AGENTS.md, R18 ruling)" );
            else
                Finding( path, ln, fn, "match", "R18", "inline assembly" );
        }
        else if ( depth > 0 && AsmMacroUse( s, &allowed ) )
        {
            char t[200];
            if ( allowed )
            {
                /* an original asm helper by ruling: listed, counted (decomp-code-rules R18's first exception) */
                snprintf( t, sizeof t, "original asm helper %s (AGENTS.md, R18 ruling)", AsmMacroUse( s, &allowed ) );
                Finding( path, ln, fn, "advisory", "R18", t );
            }
            else
            {
                snprintf( t, sizeof t, "inline assembly through macro %s", AsmMacroUse( s, &allowed ) );
                Finding( path, ln, fn, "match", "R18", t );
            }
        }

        /* R4: dereference of a byte-pointer offset cast:  *(T *)((char *)p + N)  */
        {
            const char *c = s;
            while ( ( c = strstr( c, "*)" ) ) )
            {
                const char *q = c + 2;
                while ( *q == ' ' ) q++;
                if ( *q == '(' )
                {
                    q++;
                    while ( *q == ' ' || *q == '(' ) q++;
                    if ( !strncmp( q, "char", 4 ) || !strncmp( q, "unsigned char", 13 ) || !strncmp( q, "u8", 2 ) ||
                         !strncmp( q, "BYTE", 4 ) || !strncmp( q, "signed char", 11 ) )
                    {
                        /* a byte-pointer cast with a constant offset added, under a dereference cast;
                           a computed byte count (`(char *)buf + size`, a buffer's end) is not a member offset */
                        const char *plus = strchr( q, '+' );
                        while ( plus && plus[1] == ' ' ) plus++;
                        if ( plus && isdigit( (unsigned char)plus[1] ) )
                        {
                            Finding( path, ln, fn, "match", "R4", "fixed-offset cast" );
                            break;
                        }
                    }
                }
                c += 2;
            }
        }

        /* R17: fake code */
        if ( depth > 0 && isSource && !strncmp( s, "volatile short ", 15 ) && ln - volLine <= 10 )
        {
            VolatileFindings( path, ln, volNames );
            volLine = -100;                               /* one marker, one local */
        }
        else if ( depth > 0 && Token( s, "volatile" ) && !strstr( comment, "volatile:" ) )
            Finding( path, ln, fn, "match", "R17", "volatile without a // volatile: <evidence> note" );
        if ( depth > 0 && !strcmp( s, ";" ) )
            Finding( path, ln, fn, "match", "R17", "bare ; statement" );
        {
            const char *b = s;
            while ( ( b = strchr( b, '{' ) ) )
            {
                const char *q = b + 1;
                while ( *q == ' ' || *q == '\t' ) q++;
                if ( *q == '}' && depth > 0 )
                {
                    /* allowed: empty loop bodies, and an empty function body (`ccClump() {}`: `)` or
                       `) const` before the brace on a line that isn't an if/else/switch); flagged: empty
                       if/else/plain blocks */
                    const char *head = s, *p = b;
                    int fnBody;
                    while ( p > s && isspace( (unsigned char)p[-1] ) ) p--;
                    if ( p - s >= 5 && !strncmp( p - 5, "const", 5 ) ) { p -= 5; while ( p > s && isspace( (unsigned char)p[-1] ) ) p--; }
                    fnBody = p > s && p[-1] == ')' && strncmp( head, "if", 2 ) && strncmp( head, "else", 4 ) &&
                             strncmp( head, "switch", 6 ) && !strstr( head, " if (" );
                    if ( !Token( head, "for" ) && !Token( head, "while" ) && !fnBody )
                        Finding( path, ln, fn, "match", "R17", "empty block" );
                }
                b++;
            }
        }
        /* the same spread over several lines, as Allman braces put it. An empty loop body is an idiom, and an empty `if`
           with an else says "nothing to do in this case" */
        if ( *s )
        {
            if ( emptyIf && strncmp( s, "else", 4 ) ) Finding( path, emptyIf, fn, "match", "R17", "empty block" );
            emptyIf = 0;
            if ( depth > 1 && !strcmp( s, "}" ) && !strcmp( before[0], "{" ) )
            {
                if ( !strncmp( before[1], "if ", 3 ) || !strncmp( before[1], "if(", 3 ) || !strncmp( before[1], "else if", 7 ) ) emptyIf = ln;
                else if ( !strcmp( before[1], "else" ) || endsStmt ) Finding( path, ln, fn, "match", "R17", "empty block" );
            }
            /* does the line before a lone `{` end a statement: then the block has no head */
            if ( strcmp( s, "{" ) ) endsStmt = strchr( ";{}", s[strlen( s ) - 1] ) != NULL;
            strcpy( before[1], before[0] );
            snprintf( before[0], sizeof before[0], "%s", s );
        }
        if ( depth > 0 )
        {
            char packed[MAXLINE];
            Pack( s, packed, sizeof packed );
            if ( AtWord( packed, "if(0)" ) || AtWord( packed, "if(1)" ) || AtWord( packed, "while(0)" ) )
                Finding( path, ln, fn, "match", "R17", "a condition that is a constant (outside a macro)" );
            if ( AtWord( packed, "(0," ) || AtWord( packed, "return(0," ) )
                Finding( path, ln, fn, "match", "R17", "a comma expression that starts with a constant" );
            if ( !strncmp( packed, "(void)", 6 ) && strspn( packed + 6, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.->[]" ) == strlen( packed + 6 ) - 1 )
                Finding( path, ln, fn, "match", "R17", "a value cast to void: a dead read" );
        }
        {
            /* self-assignment x = x; */
            char a[128], b[128];
            int end = -1;
            /* the whole statement must be `a = b;` (sscanf counts a and b even when the `;` doesn't follow) */
            if ( sscanf( s, "%127[A-Za-z0-9_.>-] = %127[A-Za-z0-9_.>-];%n", a, b, &end ) == 2 && end > 0 &&
                 s[end] == 0 && !strcmp( a, b ) )
                Finding( path, ln, fn, "match", "R17", "self-assignment" );
        }
        if ( strstr( s, "+ 0)" ) || strstr( s, "+ 0;" ) || strstr( s, "+ 0 " ) || strstr( s, "* 1)" ) || strstr( s, "* 1;" ) || strstr( s, "* 1 " ) )
            Finding( path, ln, fn, "match", "R17", "+ 0 / * 1" );
        {
            /* padding member names: pad, pad1, _pad, padN[...] in a struct body */
            const char *p = s;
            while ( ( p = strstr( p, "pad" ) ) )
            {
                /* a member access (`ccSys->pad[0]`, `x.pad;`) is a use, whatever function body it sits in */
                int start = ( p == s || !( isalnum( (unsigned char)p[-1] ) ) || p[-1] == '_' ) && !( p > s && ( p[-1] == '.' || p[-1] == '>' ) );
                const char *e = p + 3;
                while ( isdigit( (unsigned char)*e ) ) e++;
                /* a name the SDK, a file format or the retail debug info records is the original's member */
                /* only a declaration in a type's body: a use (`ccSys->pad[0]`) or a local in a function is not one */
                if ( start && ( *e == '[' || *e == ';' ) && depth > 0 && !fn[0] && !strstr( comment, "SDK" ) && !strstr( comment, "format" ) &&
                     !strstr( comment, "retail debug info" ) )
                {
                    Finding( path, ln, fn, "match", "R17", "padding member" );
                    break;
                }
                p++;
            }
        }

        /* the body of the type definition being read */
        if ( bodyOf >= 0 )
        {
            const char *c;
            for ( c = s; *c; c++ ) if ( !isspace( (unsigned char)*c ) ) g_types[bodyOf].hash = g_types[bodyOf].hash * 33 + (unsigned char)*c;
        }

        /* R1: record type definitions to compare across files */
        {
            const char *k = NULL;
            if ( ( k = Token( s, "struct" ) ) || ( k = Token( s, "class" ) ) || ( k = Token( s, "union" ) ) )
            {
                char name[128];
                const char *after = k + ( k[0] == 's' ? 6 : 5 );
                /* only top-level definitions: nested types of different classes may share a name */
                if ( depth == 0 && sscanf( after, " %127[A-Za-z0-9_]", name ) == 1 && !strchr( s, ';' ) )
                {
                    if ( g_ntypes == g_captypes ) { g_captypes = g_captypes ? g_captypes * 2 : 256; g_types = realloc( g_types, g_captypes * sizeof( TypeDef ) ); }
                    snprintf( g_types[g_ntypes].name, 128, "%s", name );
                    snprintf( g_types[g_ntypes].file, 512, "%s", path );
                    g_types[g_ntypes].line = ln;
                    g_types[g_ntypes].hash = 5381;
                    g_ntypes++;
                    bodyOf = g_ntypes - 1;
                    bodyDepth = depth;
                }
            }
        }

        /* advisory */
        if ( Placeholder( s, hit, sizeof hit ) )
        {
            char t[200];
            snprintf( t, sizeof t, "placeholder name %s", hit );
            Finding( path, ln, fn, "advisory", "R7", t );
        }
        if ( depth > 0 && isSource && ( !strncmp( s, "if", 2 ) || !strncmp( s, "else", 4 ) || !strncmp( s, "for", 3 ) || !strncmp( s, "while", 5 ) ) &&
             !strchr( s, '{' ) && strchr( AfterHead( s ), ';' ) &&
             /* an empty-bodied loop, `while ( *s++ ) ;`, is an era idiom (R35), not a missing brace */
             !( ( !strncmp( s, "while", 5 ) || !strncmp( s, "for", 3 ) ) && strlen( s ) > 2 &&
                ( !strcmp( s + strlen( s ) - 2, " ;" ) || !strcmp( s + strlen( s ) - 2, ");" ) ) ) )
            Finding( path, ln, fn, "advisory", "R35", "body without braces" );

    count:
        for ( s = line; *s; s++ ) { if ( *s == '{' ) opens++; if ( *s == '}' ) closes++; }
        if ( depth == 0 && opens && pendingName[0] && isSource && !parked && !if0 )
        {
            snprintf( fn, sizeof fn, "%s", pendingName );
            if ( !recentBanner ) Finding( path, ln, fn, "advisory", "R33", "no header comment" );
            if ( schedOff && schedMarked && PROVISIONAL_PRAGMA )
                Finding( path, ln, fn, "advisory", "R17", "provisional: counted under the PROVISIONAL-PRAGMA ruling" );
            else if ( schedOff )
                Finding( path, ln, fn, "match", "R17",
                         schedMarked ? "#pragma schedule off (the PROVISIONAL-PRAGMA ruling is revoked)"
                                     : "#pragma schedule off without the PROVISIONAL-PRAGMA marker" );
        }
        depth += opens - closes;
        if ( bodyOf >= 0 && closes && depth <= bodyDepth ) bodyOf = -1;
        if ( depth <= 0 ) { depth = 0; if ( closes ) { fn[0] = 0; pendingName[0] = 0; } }
        /* a banner counts for the function that follows within a few lines of code (comment lines don't count) */
        if ( bannerSeen ) { recentBanner = 6; bannerSeen = 0; }
        else if ( recentBanner && depth == 0 && *s ) recentBanner--;
        if ( strchr( line, ';' ) && depth == 0 ) pendingName[0] = 0;
    }
    fclose( f );
}

int main( int argc, char **argv )
{
    int i, j;
    if ( argc < 2 ) { fprintf( stderr, "usage: rules FILE...\n" ); return 2; }
    nftw( "include", CollectHeader, 16, FTW_PHYS );
    for ( i = 1; i < argc; i++ ) CollectAsmMacros( argv[i] );
    for ( i = 1; i < argc; i++ ) CheckFile( argv[i] );
    /* R1: one type defined in two files */
    for ( i = 0; i < g_ntypes; i++ )
        for ( j = i + 1; j < g_ntypes; j++ )
            /* two definitions in two files: a copy when either is in a header or both have the same body;
               two different bodies in two source files are unit-private types (AGENTS.md), which R1 allows */
            if ( !strcmp( g_types[i].name, g_types[j].name ) && strcmp( g_types[i].file, g_types[j].file ) &&
                 ( strstr( g_types[i].file, ".h" ) || strstr( g_types[j].file, ".h" ) || g_types[i].hash == g_types[j].hash ) )
            {
                char t[700];
                snprintf( t, sizeof t, "%s also defined at %s:%d", g_types[i].name, g_types[i].file, g_types[i].line );
                printf( "%s:%d\t-\tmatch\tR1\t%s\n", g_types[j].file, g_types[j].line, t );
                g_matchFindings++;
            }
    return g_matchFindings ? 1 : 0;
}

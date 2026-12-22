/* mwpatch [-m MASK] IN.exe OUT.exe TABLE.tsv...
 *
 * Writes a copy of mwccps2.exe (CodeWarrior PS2 3.0.1-020123) whose uninitialized "contains a call" byte is set
 * from a table instead of left to the heap.
 *
 * The compiler's cost pass (FUN_004b94b0) sets byte 5 of every expression node; code generation evaluates a
 * flagged argument or operand first. For a float constant built with lui/ori + mtc1 (every ,p unit) it returns
 * early, at 0x4b94f8, without writing that byte, so the node keeps whatever the heap held: leftovers from the
 * functions compiled before it. Retail was built that way, so its float-load order records a set of flagged
 * constants per function that no source spelling determines (see `uninit`).
 *
 * The patch jumps from that return into a new section. There the byte is cleared, unless the function being
 * compiled is listed in a TABLE: then its constants, numbered from 0 in the order the cost pass visits them (as
 * `uninit` numbers them), take the listed flags. The function is the compiler's current function object
 * (0x57b6bc), its mangled name the cached link name at object+0x30 (a hash node; text at +0xa).
 *
 * TABLE: one file per unit (config/uninit/<unit>.tsv), one line per function, `SYMBOL<TAB>N,N,...`; `#` starts
 * a comment. A symbol listed twice is an error.
 *
 * -m MASK: the starting value of the compiler's record of the integer registers its runtime helpers take
 * arguments in (0x53ca50, one bit per register: 0x10 is a0, 0x30 a0 and a1). Every call to such a helper adds
 * its argument registers (0x4a545d, 0x4a5536) and is taken to read all of the recorded ones (0x4a5397); nothing
 * ever clears it, not even the next file of the same run. After one double-precision helper (dpadd, dpmul,
 * _dpfgt: a0 and a1), every later fptosi or fptoui call keeps temporaries out of a0 and a1. The units of
 * config/helper-regs.tsv were compiled with a0 and a1 recorded from the start: the Makefile builds those with a
 * compiler patched with -m 0x30, all others with mask 0, as a fresh run of the compiler has it.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_BASE  0x400000u
#define SITE        0x4b94f8u       /* add esp,0x28; pop ebp; pop edi; pop esi; pop ebx; ret */
#define SECT_RVA    0x195000u       /* the new section: right after .reloc */
#define SECT_VA     (IMAGE_BASE + SECT_RVA)
#define HELPER_REGS 0x53ca50u      /* in .data, 0 in the original */
#define CAVE        (SECT_VA + 0x10)
#define TABLE       (SECT_VA + 0x100)

static const uint8_t site_bytes[] = { 0x83, 0xc4, 0x28, 0x5d, 0x5f, 0x5e, 0x5b, 0xc3 };

/* Assembled from (GNU as, --32; LAST = SECT_VA, COUNT = SECT_VA+4, TABLE = SECT_VA+0x100):
 *      push eax; push ecx; push edx; push esi; push edi
 *      mov eax, [0x57b6bc]           ; current function object
 *      test eax, eax; jz none
 *      cmp [LAST], eax; je same      ; a new function: its constants count from 0
 *      mov [LAST], eax; mov dword [COUNT], 0
 * same: mov ecx, [COUNT]; inc dword [COUNT]
 *      mov eax, [eax+0x30]; test eax, eax; jz none
 *      lea esi, [eax+0xa]            ; mangled name
 *      mov edi, TABLE                ; entries { char *name; uint32 count; uint8 *flags }, name 0 ends
 * next: mov edx, [edi]; test edx, edx; jz none
 *      push esi; push edx
 * cmp: mov al, [esi]; cmp al, [edx]; jne differ; test al, al; je equal; inc esi; inc edx; jmp cmp
 * differ: pop edx; pop esi; add edi, 12; jmp next
 * equal: pop edx; pop esi
 *      cmp ecx, [edi+4]; jae none
 *      mov edx, [edi+8]; mov al, [edx+ecx]; jmp store
 * none: xor eax, eax
 * store: mov [ebx+5], al
 *      pop edi; pop esi; pop edx; pop ecx; pop eax
 *      add esp, 0x28; pop ebp; pop edi; pop esi; pop ebx; ret   ; the instructions the jump replaced
 */
static const uint8_t cave[] = {
    0x50, 0x51, 0x52, 0x56, 0x57, 0xa1, 0xbc, 0xb6, 0x57, 0x00, 0x85, 0xc0, 0x74, 0x5e, 0x3b, 0x05,
    0x00, 0x50, 0x59, 0x00, 0x74, 0x0f, 0xa3, 0x00, 0x50, 0x59, 0x00, 0xc7, 0x05, 0x04, 0x50, 0x59,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x0d, 0x04, 0x50, 0x59, 0x00, 0xff, 0x05, 0x04, 0x50, 0x59,
    0x00, 0x8b, 0x40, 0x30, 0x85, 0xc0, 0x74, 0x34, 0x8d, 0x70, 0x0a, 0xbf, 0x00, 0x51, 0x59, 0x00,
    0x8b, 0x17, 0x85, 0xd2, 0x74, 0x26, 0x56, 0x52, 0x8a, 0x06, 0x3a, 0x02, 0x75, 0x08, 0x84, 0xc0,
    0x74, 0x0b, 0x46, 0x42, 0xeb, 0xf2, 0x5a, 0x5e, 0x83, 0xc7, 0x0c, 0xeb, 0xe3, 0x5a, 0x5e, 0x3b,
    0x4f, 0x04, 0x73, 0x08, 0x8b, 0x57, 0x08, 0x8a, 0x04, 0x0a, 0xeb, 0x02, 0x31, 0xc0, 0x88, 0x43,
    0x05, 0x5f, 0x5e, 0x5a, 0x59, 0x58, 0x83, 0xc4, 0x28, 0x5d, 0x5f, 0x5e, 0x5b, 0xc3,
};

static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16( const uint8_t *p ) { return p[0] | p[1] << 8; }
static void wr32( uint8_t *p, uint32_t v ) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static void wr16( uint8_t *p, uint16_t v ) { p[0] = v; p[1] = v >> 8; }
static uint32_t align( uint32_t v, uint32_t a ) { return ( v + a - 1 ) & ~( a - 1 ); }

static void die( const char *msg, const char *arg )
{
    fprintf( stderr, "mwpatch: %s%s\n", msg, arg ? arg : "" );
    exit( 1 );
}

static uint8_t *slurp( const char *path, size_t *len )
{
    FILE *f = fopen( path, "rb" );
    if ( !f )
        die( "can't read ", path );
    fseek( f, 0, SEEK_END );
    *len = ftell( f );
    fseek( f, 0, SEEK_SET );
    uint8_t *buf = malloc( *len + 1 );
    if ( fread( buf, 1, *len, f ) != *len )
        die( "short read: ", path );
    fclose( f );
    buf[*len] = 0;
    return buf;
}

int main( int argc, char **argv )
{
    uint32_t mask = 0;
    if ( argc > 2 && !strcmp( argv[1], "-m" ) )
    {
        char *end;
        mask = strtoul( argv[2], &end, 0 );
        if ( !*argv[2] || *end )
            die( "bad register mask: ", argv[2] );
        argv += 2;
        argc -= 2;
    }
    if ( argc < 3 )
        die( "usage: mwpatch [-m MASK] IN.exe OUT.exe TABLE.tsv...", NULL );

    size_t len, tlen;
    uint8_t *exe = slurp( argv[1], &len );

    uint32_t pe = rd32( exe + 0x3c );
    uint8_t *coff = exe + pe + 4, *opt = coff + 20;
    uint16_t nsect = rd16( coff + 2 ), optsize = rd16( coff + 16 );
    uint8_t *sects = opt + optsize;
    if ( memcmp( exe + pe, "PE\0\0", 4 ) || rd32( opt + 28 ) != IMAGE_BASE || rd32( opt + 56 ) != SECT_RVA )
        die( "not the expected mwccps2.exe: ", argv[1] );

    /* the patch site, through .text's section header */
    uint8_t *text = sects;
    uint32_t site = SITE - IMAGE_BASE - rd32( text + 12 ) + rd32( text + 20 );
    if ( memcmp( exe + site, site_bytes, sizeof site_bytes ) )
        die( "patch site doesn't hold the expected return (already patched?): ", argv[1] );

    /* the helpers' register record, through the header of the section that holds it */
    uint32_t regs = 0;
    for ( int i = 0; i < nsect; i++ )
    {
        uint8_t *h = sects + 40 * i;
        uint32_t rva = HELPER_REGS - IMAGE_BASE;
        if ( rva >= rd32( h + 12 ) && rva + 4 <= rd32( h + 12 ) + rd32( h + 16 ) )
            regs = rva - rd32( h + 12 ) + rd32( h + 20 );
    }
    if ( !regs || rd32( exe + regs ) )
        die( "the helpers' register record isn't where it should be: ", argv[1] );
    wr32( exe + regs, mask );

    /* the section's contents: LAST, COUNT, cave, then the table, its names and flag arrays */
    uint8_t sect[0x10000] = { 0 };
    memcpy( sect + 0x10, cave, sizeof cave );
    uint32_t entry = 0x100, heap = 0x1000, entries = 0;
    for ( int t = 3; t < argc; t++ )
    {
        char *line = (char *)slurp( argv[t], &tlen );
        while ( *line )
        {
            char *end = strchr( line, '\n' );
            if ( end )
                *end = 0;
            char *sym = line, *set = NULL;
            line = end ? end + 1 : line + strlen( line );
            if ( *sym == '#' || !*sym )
                continue;
            if ( !( set = strchr( sym, '\t' ) ) || strchr( set + 1, '\t' ) )
                die( "bad table line (SYMBOL<TAB>SET): ", sym );
            *set++ = 0;
            for ( uint32_t e = 0x100; e < entry; e += 12 )
                if ( !strcmp( (char *)sect + rd32( sect + e ) - SECT_VA, sym ) )
                    die( "listed twice: ", sym );

            uint8_t flags[256] = { 0 };
            uint32_t count = 0;
            for ( char *p = set; *p; )
            {
                char *q;
                long n = strtol( p, &q, 10 );
                if ( q == p || n < 0 || n > 255 || ( *q && *q != ',' && *q != '\r' ) )
                    die( "bad constant set: ", set );
                flags[n] = 1;
                if ( (uint32_t)n + 1 > count )
                    count = n + 1;
                p = *q == ',' ? q + 1 : q + strlen( q );
            }

            size_t slen = strlen( sym ) + 1;
            if ( entry + 24 > 0x1000 || heap + slen + count > sizeof sect )
                die( "table too large", NULL );
            wr32( sect + entry, SECT_VA + heap );
            memcpy( sect + heap, sym, slen );
            heap += slen;
            wr32( sect + entry + 4, count );
            wr32( sect + entry + 8, SECT_VA + heap );
            memcpy( sect + heap, flags, count );
            heap += count;
            entry += 12;
            entries++;
        }
    }

    /* the new section header, after the last one */
    uint32_t hdrs = rd32( opt + 60 ), falign = rd32( opt + 36 ), salign = rd32( opt + 32 );
    uint8_t *hdr = sects + 40 * nsect;
    if ( hdr + 40 > exe + hdrs )
        die( "no room for another section header", NULL );
    uint32_t raw = 0;
    for ( int i = 0; i < nsect; i++ )
    {
        uint32_t e = rd32( sects + 40 * i + 20 ) + rd32( sects + 40 * i + 16 );
        if ( e > raw )
            raw = e;
    }
    raw = align( raw > len ? raw : len, falign );
    uint32_t rawsize = align( heap, falign );
    memset( hdr, 0, 40 );
    memcpy( hdr, ".uninit", 7 );
    wr32( hdr + 8, heap );
    wr32( hdr + 12, SECT_RVA );
    wr32( hdr + 16, rawsize );
    wr32( hdr + 20, raw );
    wr32( hdr + 36, 0xe0000060 );     /* code, initialized data, execute, read, write */
    wr16( coff + 2, nsect + 1 );
    wr32( opt + 56, SECT_RVA + align( heap, salign ) );

    /* jmp CAVE at the site */
    exe[site] = 0xe9;
    wr32( exe + site + 1, CAVE - ( SITE + 5 ) );

    FILE *out = fopen( argv[2], "wb" );
    if ( !out )
        die( "can't write ", argv[2] );
    fwrite( exe, 1, len, out );
    for ( size_t pad = len; pad < raw; pad++ )
        fputc( 0, out );
    fwrite( sect, 1, rawsize, out );
    if ( fclose( out ) )
        die( "write failed: ", argv[2] );
    printf( "mwpatch: %s: %u function%s in the tables\n", argv[2], entries, entries == 1 ? "" : "s" );
    return 0;
}

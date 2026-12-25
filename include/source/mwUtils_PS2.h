// mwUtils_PS2.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MWUTILS_PS2_H
#define MWUTILS_PS2_H


struct mwOverlayHeader
{   // size 0x40
    unsigned char identifier[3];                 // 0x00
    unsigned char version;                       // 0x03
    unsigned int id;                             // 0x04
    unsigned int address;                        // 0x08
    unsigned int sz_text;                        // 0x0c
    unsigned int sz_data;                        // 0x10
    unsigned int sz_bss;                         // 0x14
    unsigned int _static_init;                   // 0x18
    unsigned int _static_init_end;               // 0x1c
    unsigned char name[32];                      // 0x20
};

struct ExceptionTableIndex
{   // size 0xc
    char *function_address;                      // 0x00
    unsigned int function_size;                  // 0x04
    char *exception_table;                       // 0x08
};

struct tVIF_MARK
{   // size 0x4
    unsigned int MARK : 16;                       // 0x00
    unsigned int p0 : 16;                         // 0x00
};
#ifdef __cplusplus
extern "C" {
#endif

// the linker's tables: the static initialisers to run and the exception-table index
extern void *__static_init[];
extern void *__static_init_end[];
extern struct ExceptionTableIndex __exception_table_start__[];
extern struct ExceptionTableIndex __exception_table_end__[];
// where each overlay group loads: entry 0 is main
extern void *_overlay_group_addresses[];

// the Metrowerks C++ runtime (MSL): run static initialisers, register exception tables
void __initialize_cpp_rts( void **si, void **sic, struct ExceptionTableIndex *eti,
    struct ExceptionTableIndex *etic );

void mwInit( void );
int mwLoadOverlay( char *pFilePath, void *pAddress );
int mwBload( char *pFilePath, void *pAddress );

#ifdef __cplusplus
}
#endif

#endif // MWUTILS_PS2_H

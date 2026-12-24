// eeregs.h -- EE hardware registers the game touches directly (timer 0, DMAC channels 1, 3 and 4, GS, IPU)
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef EEREGS_H
#define EEREGS_H

#define T0_COUNT    ( (volatile unsigned int *)0x10000000 )
#define T0_MODE     ( (volatile unsigned int *)0x10000010 )
#define GS_DISPFB1  ( (volatile unsigned long *)0x12000070 )
#define GS_DISPLAY1 ( (volatile unsigned long *)0x12000080 )
#define GS_CSR      ( (volatile unsigned long *)0x12001000 )
#define IPU_CMD     ( (volatile unsigned int *)0x10002000 )
#define IPU_CTRL    ( (volatile unsigned int *)0x10002010 )
#define IPU_BP      ( (volatile unsigned int *)0x10002020 )

#define D1_CHCR     ( (volatile unsigned int *)0x10009000 )
#define D1_MADR     ( (volatile unsigned int *)0x10009010 )
#define D1_QWC      ( (volatile unsigned int *)0x10009020 )
#define D1_TADR     ( (volatile unsigned int *)0x10009030 )
#define D3_CHCR     ( (volatile unsigned int *)0x1000b000 )
#define D3_MADR     ( (volatile unsigned int *)0x1000b010 )
#define D3_QWC      ( (volatile unsigned int *)0x1000b020 )
#define D4_CHCR     ( (volatile unsigned int *)0x1000b400 )
#define D4_MADR     ( (volatile unsigned int *)0x1000b410 )
#define D4_QWC      ( (volatile unsigned int *)0x1000b420 )
#define D4_TADR     ( (volatile unsigned int *)0x1000b430 )
#define D_CTRL      ( (volatile unsigned int *)0x1000e000 )
#define D_STAT      ( (volatile unsigned int *)0x1000e010 )
#define D_ENABLER   ( (volatile unsigned int *)0x1000f520 )
#define D_ENABLEW   ( (volatile unsigned int *)0x1000f590 )

#define DGET_D_ENABLER()    ( *D_ENABLER )
#define DPUT_D_ENABLEW( x ) ( *D_ENABLEW = ( x ) )

#endif // EEREGS_H

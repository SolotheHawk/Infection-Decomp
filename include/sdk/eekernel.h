// eekernel.h -- the EE kernel calls the game uses
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available);
// valid C, so the C unit mwUtils_PS2.c can include it

#ifndef EEKERNEL_H
#define EEKERNEL_H

#ifdef __cplusplus
extern "C" {
#endif

struct SemaParam;   // system/system.h (its layout is in the retail debug info)
struct ThreadParam; // system/thread.h (its layout is in the retail debug info)

int FlushCache( int operation );
int GetThreadId( void );
int WakeupThread( int threadId );
int SleepThread( void );
int CreateSema( struct SemaParam *sema );
int DeleteSema( int semaId );
int SignalSema( int semaId );
int WaitSema( int semaId );
int DIntr( void );
int EIntr( void );
int iSuspendThread( int threadId );

// the linker-defined small-data base: retail addresses it as gp+0 with no relocation
extern char _SDA_BASE_[];
int DisableDmac( int dmac_ch );
int EnableDmac( int dmac_ch );
int AddDmacHandler( int dmac_ch, int ( *handler )( int ), int next );
int RemoveDmacHandler( int dmac_ch, int handler_id );
int CreateThread( struct ThreadParam *param );
int StartThread( int threadId, void *arg );
int ReferThreadStatus( int threadId, struct ThreadParam *status );
int TerminateThread( int threadId );
int DeleteThread( int threadId );
int ResumeThread( int threadId );
int RotateThreadReadyQueue( int priority );

void iFlushCache( int operation );
int AddIntcHandler( int cause, int ( *handler )( int ), int next );
int EnableIntc( int cause );
int iDisableDmac( int dmac_ch );
int iEnableDmac( int dmac_ch );

#ifdef __cplusplus
}
#endif

#endif // EEKERNEL_H

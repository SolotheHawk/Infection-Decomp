// eekernel.h -- the EE kernel calls the game uses
// SCE SDK declarations, written from the SDK's documented interface (no SDK headers are available);
// valid C, so the C unit mwUtils_PS2.c can include it

#ifndef EEKERNEL_H
#define EEKERNEL_H

#ifdef __cplusplus
extern "C" {
#endif

struct SemaParam;   // system/system.h (its layout is in the retail debug info)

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

#ifdef __cplusplus
}
#endif

#endif // EEKERNEL_H

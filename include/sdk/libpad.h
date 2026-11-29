// libpad.h -- controller library
// SCE SDK declarations, written from the SDK's documented interface and the retail call sites
// (no SDK headers are available)

#ifndef LIBPAD_H
#define LIBPAD_H

// scePadGetState / scePadGetReqState results
#define scePadStateDiscon       0
#define scePadStateFindPad      1
#define scePadStateFindCTP1     2
#define scePadStateExecCmd      5
#define scePadStateStable       6
#define scePadReqStateComplete  0
#define scePadReqStateFailed    1
#define scePadReqStateBusy      2

// scePadInfoMode term argument
#define InfoModeCurID           1
#define InfoModeCurExID         2
#define InfoModeCurExOffs       3
#define InfoModeIdTable         4

// scePadInfoAct term argument
#define InfoActFunc             1
#define InfoActSub1             2
#define InfoActSub2             3

#ifdef __cplusplus
extern "C" {
#endif

int scePadInit( int mode );
int scePadEnd( void );
int scePadPortOpen( int port, int slot, void *addr );
int scePadPortClose( int port, int slot );
int scePadSetWarningLevel( int level );
int scePadGetState( int port, int slot );
int scePadGetReqState( int port, int slot );
int scePadRead( int port, int slot, unsigned char *rdata );
int scePadInfoMode( int port, int slot, int term, int offs );
int scePadSetMainMode( int port, int slot, int offs, int lock );
int scePadInfoPressMode( int port, int slot );
int scePadEnterPressMode( int port, int slot );
int scePadInfoAct( int port, int slot, int actno, int term );
int scePadSetActAlign( int port, int slot, const unsigned char *data );
int scePadSetActDirect( int port, int slot, const unsigned char *data );

#ifdef __cplusplus
}
#endif

#endif // LIBPAD_H

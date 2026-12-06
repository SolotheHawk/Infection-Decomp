// libcdvd.h -- the CD/DVD drive library
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available)

#ifndef LIBCDVD_H
#define LIBCDVD_H

#define SCECdINIT           0x00
#define SCECdDVD            2
#define SCECdComplete       0x02
#define SCECdSpinNom        0x01
#define SCECdSecS2048       0
#define SCECdStatShellOpen  0x01
#define STMBLK              1
#define SCECdErFAIL         -1
#define SCECdErNO           0x00
#define SCECdErABRT         0x01
#define SCECdErNORDY        0x13
#define SCECdErCUD          0x14
#define SCECdErREAD         0x30
#define SCECdErEOM          0x32

#ifdef __cplusplus
extern "C" {
#endif

struct sceCdlFILE;  // sdk/sce.h (layouts from the retail debug info)
struct sceCdRMode;

int sceCdInit( int init_mode );
int sceCdMmode( int media );
int sceCdSearchFile( struct sceCdlFILE *fp, const char *name );
int sceCdDiskReady( int mode );
int sceCdRead( unsigned int lbn, unsigned int sectors, void *buf, struct sceCdRMode *mode );
int sceCdSync( int mode );
int sceCdGetError( void );
int sceCdStatus( void );
int sceCdStRead( unsigned int sectors, unsigned int *buf, unsigned int mode, unsigned int *err );
int sceCdStStop( void );
int sceCdStStart( unsigned int lbn, struct sceCdRMode *mode );
int sceCdStInit( unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr );

#ifdef __cplusplus
}
#endif

#endif // LIBCDVD_H

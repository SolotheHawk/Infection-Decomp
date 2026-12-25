// mcard.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MCARD_H
#define MCARD_H

#include "sdk/sce.h"

// libmc, as far as this module calls it (no SDK headers survive)
extern "C"
{
int sceMcInit( void );
int sceMcGetInfo( int port, int slot, int *type, int *free, int *format );
int sceMcOpen( int port, int slot, const char *name, int mode );
int sceMcClose( int fd );
int sceMcRead( int fd, void *buf, int size );
int sceMcWrite( int fd, const void *buf, int size );
int sceMcFlush( int fd );
int sceMcMkdir( int port, int slot, const char *name );
int sceMcChdir( int port, int slot, const char *name, char *pwd );
int sceMcGetDir( int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table );
int sceMcSync( int mode, int *cmd, int *result );
int sceMcFormat( int port, int slot );
}

// sceMcOpen's modes (the SDK's names; no header survives)
#define SCE_RDWR 0x0003
#define SCE_CREAT 0x0200

// the result of a card operation that did not fail (invented name)
#define MCERR_OK ( -777 )
// CheckPort's result for a card that can be saved to (invented name); the
// other results are the MCPORT_ values of sdmng.h
#define MCPORT_READY ( -1 )
// the free clusters a card needs for the game's save (invented name)
#define MC_SAVE_CLUSTERS 685


struct MC_INFO
{   // size 0x14
    int slot;                                    // 0x00
    int type;                                    // 0x04
    int free;                                    // 0x08
    int format;                                  // 0x0c
    int result;                                  // 0x10
};

class ccMcard
{   // size 0x42c
public:
    int CheckPort( int portNum, int slot );
    int getInfo( int portNum, int slot );
    int MakeDir( int portNum, int slot );
    int DataWrite( int portNum, int slot, int fileNum, void *buf, int size );
    int DataRead( int portNum, int slot, int fileNum, void *buf, int size, int vol );
    void errorCheck( int , int  );
    int Format( int portNum, int slot );
    int ReadSys( int portNum, int slot, void *buf, int size, int vol );
    ccMcard();
    int SaveSys( int portNum, int slot, void *buf, int size );

    char dirName[64];                            // 0x00
    sceMcIconSys icon;                           // 0x40
    MC_INFO port[2];                             // 0x404
};

struct ccSaveDataInfo
{   // size 0x1c
    char status;                                 // 0x00
    char level;                                  // 0x01
    char clearFlag;                              // 0x02
    char parodyFlag;                             // 0x03
    char name[18];                               // 0x04
    unsigned short sum;                          // 0x16
    int playtime;                                // 0x18
};
void ccMcardInit();

// every retail access to volumeNum, mcard.cpp's own included, is absolute (lui/lw), never
// gp-relative: it lives in .data, not small data
extern int volumeNum __attribute__( ( section( ".data" ) ) );

extern ccMcard *ccMc;     // mcard.cpp

#endif // MCARD_H

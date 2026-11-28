// cdvd.cpp -- TODO: one-line purpose

#include "system/cdvd.h"

/*
================
ccCdInit
================
*/
#ifdef NON_MATCHING // 00159620 ccCdInit__Fv
void ccCdInit()
{
    // TODO
}
#endif

/*
================
ccCdvd::ccCdvd
================
*/
#ifdef NON_MATCHING // 00159890 __ct__6ccCdvdFv
ccCdvd::ccCdvd()
{
    // TODO
}
#endif

/*
================
ccCdvd::Read2
================
*/
#ifdef NON_MATCHING // 001598a0 Read2__6ccCdvdFUiUiPv
int ccCdvd::Read2( unsigned int lsn, unsigned int sectSize, void *buf )
{
    int err;                                 // v0
    // TODO
}
#endif

/*
================
ccLoadModule
================
*/
#ifdef NON_MATCHING // 00159980 ccLoadModule__FPciPc
void ccLoadModule( char *name, int args, char *argp )
{
    char tmp[64];                            // sp+128
    char module[64];                         // sp+64
    // TODO
}
#endif

/*
================
ccCdStRead
================
*/
#ifdef NON_MATCHING // 00159a40 ccCdStRead__FUiPvUiRUiR10sceCdRMode
int ccCdStRead( unsigned int sectSize, void *buf, unsigned int breath, unsigned int &readlsn, sceCdRMode &cdMode )
{
    int status;                              // v0
    int ret;                                 // v0
    unsigned int err;                        // sp+108
    // TODO
}
#endif

/*
================
ccCdvd::ReadSt
================
*/
#ifdef NON_MATCHING // 00159bc0 ReadSt__6ccCdvdFUiPv
int ccCdvd::ReadSt( unsigned int sectSize, void *buf )
{
    // TODO
}
#endif

/*
================
ccCdvd::StStart
================
*/
#ifdef NON_MATCHING // 00159c00 StStart__6ccCdvdFUi
void ccCdvd::StStart( unsigned int lsn )
{
    int errCnt;                              // s0
    int ret;                                 // v0
    // TODO
}
#endif

/*
================
ccCdvd::StInit
================
*/
#ifdef NON_MATCHING // 00159c80 StInit__6ccCdvdFv
void ccCdvd::StInit()
{
    // TODO
}
#endif


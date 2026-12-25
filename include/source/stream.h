// stream.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef STREAM_H
#define STREAM_H

#include "system/libccs.h"
#include "source/mother.h"
#include "system/ungzip.h"
#include "system/sysmem.h"
#include "system/thread.h"

class ccTscb;
class ccStream;
struct STREAMDATA;
struct ccStreamLoadOnmTbl;
class ccStreamLoadPlay;

class ccStreamLoadPlay
{   // size 0x334
public:
    void DecodeThread( ccTscb *tsm );
    void RequestStrPlay( int param );
    void PrtBlock( int , int  );
    void ReadThread( ccTscb *tsm );
    ccStream *CheckPause();
    void ExitScene();
    void RequestStrPlayGH( int nowArea, int afterArea );
    void ccLoadStreamOnMem( STREAMDATA *sd, int *param );
    void ResetPause();
    void GzipDecodeThread( ccTscb *tsm );
    void WaitEnd();
    ccStreamLoadPlay();
    // invented name: appends a stream to the load table and keeps an empty entry after it
    void AddTbl( STREAMDATA *data )
    {
        ccsTbl[ccsNum].adrs = 0;
        ccsTbl[ccsNum].name = data->name;
        ccsTbl[ccsNum].type = data->type;
        ccsTbl[ccsNum].flag = data->flag;
        ccsTbl[ccsNum].gzip = data->gzip;
        ccsTbl[ccsNum].ofs = data->ofs;
        ccsTbl[ccsNum].size = data->size;
        ccsNum++;
        ccsTbl[ccsNum].name = 0;
        ccsTbl[ccsNum].type = 0;
        ccsTbl[ccsNum].flag = 0;
        ccsTbl[ccsNum].gzip = 0;
        ccsTbl[ccsNum].ofs = 0;
        ccsTbl[ccsNum].size = 0;
    }
    // invented name: every entry of the table has been read and decoded
    int IsEnd() { return ( readNum == ccsNum && decodeNum == ccsNum ) ? 1 : 0; }
    // inline: retail has no copy of it
    ~ccStreamLoadPlay()
    {
        if ( tsm0 )
        {
            ccDeleteThread( tsm0 );
        }
        if ( tsm1 )
        {
            ccDeleteThread( tsm1 );
        }
        if ( flag )
        {
            ccFree( adrs );
            ccFree( adrs2 );
        }
    }
    void searchPreLoad();

    ccStreamReader reader;                       // 0x00
    ccStreamLoadTbl ccsTbl[16];                  // 0x40
    short ccsNum;                                // 0x1c0
    short readNum;                               // 0x1c2
    short sceneNum;                              // 0x1c4
    short decodeNum;                             // 0x1c6
    void *adrs;                                  // 0x1c8
    int blocksize;                               // 0x1cc
    short blocknum;                              // 0x1d0
    short hsync;                                 // 0x1d2
    short pri;                                   // 0x1d4
    unsigned char exitScene;                     // 0x1d6
    unsigned char flag;                          // 0x1d7
    ccTscb *tsm0;                                // 0x1d8
    ccTscb *tsm1;                                // 0x1dc
    ccStream *ccs0;                              // 0x1e0
    ccStreamLoadOnmTbl * onmTbl[4];              // 0x1e4
    int onmNum;                                  // 0x1f4
    STREAMDATA *sd;                              // 0x1f8
    STREAMDATA ccsPreRead[4];                    // 0x1fc
    int fd;                                      // 0x24c
    unsigned int binOfs;                         // 0x250
    int skip;                                    // 0x254
    unsigned int frameStart;                     // 0x258
    int strcode;                                 // 0x25c
    unsigned char pauseFlag;                     // 0x260
    unsigned char canselFlag;                    // 0x261
    unsigned char readFlag;                      // 0x262
    unsigned char readStop;                      // 0x263
    unsigned char testFlag;                      // 0x264
    unsigned char stPause;                       // 0x265
    signed char gateHackTown;                    // 0x266
    unsigned int fileSize[16];                   // 0x268
    ccTscb *tsm2;                                // 0x2a8
    ccStreamReader reader2;                      // 0x2ac
    void *adrs2;                                 // 0x2ec
    ccUngzip ungzip;                             // 0x2f0
};

struct ccGateHackOut
{   // size 0x4
    short areaNum;                               // 0x00
    short tblNum;                                // 0x02
};
ccStreamLoadPlay *ccStreamInit( int code );
unsigned int ccGetStreamFrame();
void ccRequestLoadStreamGateHack( int code, int nowArea, int afterArea );
void ccRequestLoadStream( int code );
int ccGetStreamCode();
short ccGetStreamNum();
ccStream *ccGetStreamAdrs();

extern unsigned char DESKTOP_FLG;  // stream.cpp
extern int eventMsg;               // strdemo.cpp

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccLayer *strEffLayer;

#endif // STREAM_H

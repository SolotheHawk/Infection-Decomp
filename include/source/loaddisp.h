// loaddisp.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LOADDISP_H
#define LOADDISP_H

class ccLayer;
class ccKanji;
class ccAnm;
class ccStream;
class ccMask;
class ccTscb;

class ccLoadDisp
{   // size 0x1a0
public:
    void serverSetup();
    void fieldSetup();
    void townDisp();
    void allDisp( int sw );
    void DrawBack();                             // invented name: inline, see loaddisp.cpp
    void setupInit();
    ~ccLoadDisp();
    ccLoadDisp();                                // invented: inline, see loaddisp.cpp
    void serverDisp();
    void fieldDisp();
    void townSetup();

    ccLayer *loadLayer;                          // 0x00
    ccLayer *backLayer;                          // 0x04
    ccKanji * kanji[5];                          // 0x08
    ccAnm *backAnm;                              // 0x1c
    ccStream *back;                              // 0x20
    ccStream *waku;                              // 0x24
    ccMask *wakuMask;                            // 0x28
    char dest1[64];                              // 0x2c
    char dest2[64];                              // 0x6c
    char dest3[64];                              // 0xac
    char svname1[64];                            // 0xec
    char svname2[64];                            // 0x12c
    int strcode;                                 // 0x16c
    int loadType;                                // 0x170
    int dispFlag;                                // 0x174
    int alpha;                                   // 0x178
    float sx;                                    // 0x17c
    float sy;                                    // 0x180
    float x1;                                    // 0x184
    float y1;                                    // 0x188
    float x2;                                    // 0x18c
    float y2;                                    // 0x190
    float x3;                                    // 0x194
    float y3;                                    // 0x198
    int loadDispFlag;                            // 0x19c
};
void ccLoadDispThDel( void * );
void ccLoadDispTh( void *data );
int ccLoadDispCheck();
ccTscb *ccLoadDispInit();

#endif // LOADDISP_H

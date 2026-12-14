// acces.h -- Acces_control, the access-wall list of the desktop
//
// Bootstrapped from the retail debug info; maintained by hand from here.
// The debug info records wallList as an MSL std::vector; its element type is not recovered
// yet, so the 12 bytes of the vector are kept as one placeholder member.

#ifndef ACCES_H
#define ACCES_H

#include "source/desktop.h"

class ccLayer;
class ccAnm;
class ccMask;
class ccKanji;
class ccTscb;

class Acces_control
{   // size 0xe0
public:
    Acces_control();
    ~Acces_control();
    int MainAcces_control();
    void ResetData();
    void SetData();
    void ControlDataSet( ccLayer *TempLayer, ccAnm *Back, WallData *wall );
    void DelData();
    void AddWallList();
    void WallList();
    void TimeAlphaCurDraw( int x, int y, int Modeflg );
    void CheckPhantomWall( WallData *Data );
    int ChangeWall();
    void DrawBack();
    void PhantomDrawBack();
    void SetLength();
    void WriteList();
    void ListMove();
    static void ccThWallLoad( void *tscbtemp );

    char wallList[12];                           // 0x00: MSL vector, element type not recovered
    int pushflg;                                 // 0x0c
    int pushcnt;                                 // 0x10
    int listNO;                                  // 0x14
    int Numremit;                                // 0x18
    int WallNumber;                              // 0x1c
    int Accesmode;                               // 0x20
    int wallProccess;                            // 0x24
    int ChangeFlg;                               // 0x28
    int MinMax;                                  // 0x2c
    char KillFlg;                                // 0x30
    ccAnm *ScrBack;                              // 0x34
    ccAnm *Temp;                                 // 0x38
    RECT scrsize;                                // 0x3c
    RECT laysize;                                // 0x4c
    short RepeatCount;                           // 0x5c
    int shiftRemit;                              // 0x60
    int UpRemit;                                 // 0x64
    unsigned char PhantomFlg;                    // 0x68
    char PhantomCharFlg[9];                      // 0x69
    ccAnm *PhantomAnm;                           // 0x74
    char *HideCharStr[9];                        // 0x78
    char *ViewCharStr[9];                        // 0x9c
    ccKanji *kanji;                              // 0xc0
    ccLayer *layer;                              // 0xc4
    ccLayer *ScrLayer;                           // 0xc8
    ccMask *mask;                                // 0xcc
    ccMask *scrmask;                             // 0xd0
    WallData *TempWall;                          // 0xd4
    WallData *OldWall;                           // 0xd8
    ccTscb *tscb;                                // 0xdc
};

#endif // ACCES_H

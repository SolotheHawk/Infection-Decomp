// savedata.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SAVEDATA_H
#define SAVEDATA_H

#include "source/desktop.h"
#include "source/evmng.h"
#include "source/mcard.h"
#include "system/system.h"

struct ccSaveDataInfo;
class ccStream;
class ccLayer;
class ccKanji;
class ccMask;
class ccAnm;
class ccMenuWindow;

class SaveData_control
{   // size 0x108
public:
    void DelData();
    void InfoWindow( char *str, int pn );
    void ResetData();
    void SlotStateData();
    void SlotSelect();
    void ListMove();
    void SetSavePar( ccSaveDataInfo *infoState, int no );
    void SetData( ccStream *ccsc, ccLayer *TempLay );
    void Slot_control();
    int MainSaveData_control();
    SaveData_control();
    ~SaveData_control();
    void ResWindow();
    void DispButton( int dx, int dy );
    void TimeAlphaCurDraw( int x, int y, int Modeflg );
    void DrawBack();
    void DrawCur();
    void ReCheckData();
    void SaveData();
    void DiaWindow();
    // invented name: the pad's key with repeat, 1 on the frames it fires (retail expands it at its seven uses)
    unsigned char CurRepeat( unsigned int key );

    int alpha;                                   // 0x00
    unsigned char RecheckFlg;                    // 0x04
    unsigned char PacketFlg;                     // 0x05
    int NowSaveNo;                               // 0x08
    int listNO;                                  // 0x0c
    int TempListNo;                              // 0x10
    int SaveMode;                                // 0x14
    int SubMode;                                 // 0x18
    int pushflg;                                 // 0x1c
    int pushcnt;                                 // 0x20
    int Slot;                                    // 0x24
    int Slot1Max;                                // 0x28
    int Slot2Max;                                // 0x2c
    int HI;                                      // 0x30
    int WID;                                     // 0x34
    int fn;                                      // 0x38
    int delcount;                                // 0x3c
    char *ProcChar;                              // 0x40
    char *SubCh;                                 // 0x44
    int dialog;                                  // 0x48
    int tempPN;                                  // 0x4c
    float MoveY;                                 // 0x50
    unsigned char ParFlg;                        // 0x54
    short RepeatCount;                           // 0x56
    int shiftRemit;                              // 0x58
    ccLayer *CurLayer;                           // 0x5c
    ccLayer *Layer;                              // 0x60
    ccLayer *infoLayer;                          // 0x64
    ccKanji *kanji;                              // 0x68
    ccKanji *Oldkanji;                           // 0x6c
    ccKanji *infokanji;                          // 0x70
    ccKanji *diakanji;                           // 0x74
    ccMask *mask;                                // 0x78
    ccMask *info;                                // 0x7c
    ccMask *icon;                                // 0x80
    ccAnm *Back;                                 // 0x84
    ccAnm *tempback;                             // 0x88
    RECT laysize;                                // 0x8c
    RECT Windowsize;                             // 0x9c
    RECT Mojipos;                                // 0xac
    RECT InfoMojipos;                            // 0xbc
    RECT YNpos;                                  // 0xcc
    CUR_XY WinPos;                               // 0xdc
    ccMenuWindow *menuWindow;                    // 0xe4
    ccSaveDataInfo *infoState;                   // 0xe8
    ccSaveDataInfo m_DammyInfoState;             // 0xec
};

inline unsigned char SaveData_control::CurRepeat( unsigned int key )
{
    if ( ccSys->pad[0].push & key )
    {
        pushflg = 1;
        return 1;
    }
    if ( ccSys->pad[0].unpush & key )
    {
        RepeatCount = 30;
        pushflg = 0;
        return 0;
    }
    if ( ccSys->pad[0].repeat & key )
    {
        pushcnt++;
        if ( pushcnt == RepeatCount )
        {
            RepeatCount = 9;
            pushcnt = 2;
            return 1;
        }
    }
    return 0;
}

#endif // SAVEDATA_H

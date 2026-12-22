// DataControl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef DATACONTROL_H
#define DATACONTROL_H

#include "source/evmng.h"

struct ccSaveDataInfo;
class ccLayer;
class ccKanji;
class ccMask;

class Data_Control
{   // size 0x8c
public:
    Data_Control()
    {
        m_pri = 0;
        m_MEMORYCARD = 0;
    }
    ~Data_Control() {}
    void DispButton( int dx, int dy );
    int Data_Select();
    void TimeAlphaCurDraw( int x, int y, int Modeflg );
    int SlotStateData();
    void YesNoDialogue( int dialog, bool  );
    void WriteDataList();
    void InfoMessage( int pn, bool  );
    unsigned char CurRepeat( unsigned int key );
    void SetLoadPar( ccSaveDataInfo *infoState, int no );
    void LoadData();
    int Slot_Select();

    int m_tempPN;                                // 0x00
    short m_PrevFlg;                             // 0x04
    short m_pri;                                 // 0x06
    unsigned char m_LoadFlg;                     // 0x08
    int m_Mask;                                  // 0x0c
    unsigned char m_StratProc;                   // 0x10
    int m_SlotProc;                              // 0x14
    short m_Max;                                 // 0x18
    short m_Min;                                 // 0x1a
    int m_SW;                                    // 0x1c
    int m_SlotNO;                                // 0x20
    int m_DataNO;                                // 0x24
    short m_CurNo;                               // 0x28
    short m_dialog;                              // 0x2a
    short m_Pushflg;                             // 0x2c
    short m_Pushcnt;                             // 0x2e
    short m_RepeatCount;                         // 0x30
    int m_hi;                                    // 0x34
    ccLayer *m_KanjiLayer;                       // 0x38
    ccKanji *m_KanjiSlot;                        // 0x3c
    ccKanji *m_KanjiData;                        // 0x40
    ccKanji *m_KanjiInfo;                        // 0x44
    ccKanji *m_KanjiDia;                         // 0x48
    ccKanji *m_MEMORYCARD;                       // 0x4c
    ccKanji *m_KanjiPar;                         // 0x50
    ccMask *m_Cur;                               // 0x54
    int Slot_X;                                  // 0x58
    int Slot_Y;                                  // 0x5c
    int Data_X;                                  // 0x60
    int Data_Y;                                  // 0x64
    int Info_X;                                  // 0x68
    int Info_Y;                                  // 0x6c
    int Par_X;                                   // 0x70
    int Par_Y;                                   // 0x74
    CUR_XY m_CurXY;                              // 0x78
    unsigned char m_SelInitFlg;                  // 0x80
    unsigned char m_ExFlg;                       // 0x81
    ccSaveDataInfo *m_infoState;                 // 0x84

    virtual void Main();
    virtual void Init();
    virtual void Delete();
};

class DataLoad_Control : public Data_Control
{   // size 0x90
public:
    int Main_Control();
    DataLoad_Control();
    ~DataLoad_Control();

    int m_DataAct;                               // 0x8c
};

class BootMem_Control : public Data_Control
{   // size 0x94
public:
    virtual void Init();
    virtual void Delete();
    int Main_Control();
    BootMem_Control();
    ~BootMem_Control();
    void BootCheck();

    int m_DataAct;                               // 0x8c
    int m_DrawFlg;                               // 0x90
};

class NextDataLoad_Control : public Data_Control
{   // size 0x90
public:
    NextDataLoad_Control();
    ~NextDataLoad_Control();
    int Main_Control();

    int m_DataAct;                               // 0x8c
};

#endif // DATACONTROL_H

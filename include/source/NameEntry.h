// NameEntry.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef NAMEENTRY_H
#define NAMEENTRY_H

#include "source/evmng.h"

#include <string.h>

// MSL functions include/string.h doesn't declare yet (they belong there)
extern "C"
{
char *strstr( const char *str, const char *key );
char *strncpy( char *dst, const char *src, unsigned int n );
}

struct CUR_XY;
class ccLayer;
class ccKanji;
struct ExtCutInData;
class ccMenuWindow;
class ccFacePanel;

// invented name: the underscores the name fields are reset with, from the n-th place up to max, then the
// terminator
static inline void ccFillBlank( char *name, int n, int max )
{
    for ( ; n < max; n++ )
    {
        name[n] = '_';
    }
    name[n] = 0;
}

class NameEntry_Control
{   // size 0x268
public:
    void Init();
    void PlayKigou();
    void PlayEigo();
    void CutInBlock( char *cblk, int point );
    void SetSaveData();
    NameEntry_Control();
    void SetBufBlock();
    ~NameEntry_Control();
    void ChangeACT();
    void NameSelSet();
    void MenuMoveCUr();
    void SubSetKanji( int mode );
    void JudgmentProcess();
    void SetKigou();
    void InfoMoveCur();
    void KanjiDraw();
    void Delete();
    unsigned char CurRepeat( unsigned int key );
    void MoveCur();
    void PlayStartInfoMsg();
    void SetEigo();
    void DiaMoveCur();
    void InitCurXY( CUR_XY &xypos );
    void SetStartInfoMsg();
    void SearchPoint();
    void SetNameThree();
    void SetNameTwo();
    void DrawCur();
    int CheckSpace();
    void PlayInfoMsg();
    void PlayNameThree();
    void SetHira();
    void SetNameOne();
    void PlayKanji();
    int Main();
    void SetALLPos();
    void EXMoveCur( int key, int Cur_SW );
    void SetKana();
    void NormalMoveCur();
    void PlayKana();
    void DrawWindow();
    void PlayHira();
    void PlayNameTwo();
    void SetInfoMsg();
    void AllTlans();
    void PlayNameOne();
    void SetKanji();
    int CheckName( char (*TmpName)[20], int NameAct );
    void SelName();

    // invented name: the characters of a name field before its underscores
    int NameLen( char *name )
    {
        int len = 0;
        char *p = strstr( name, "_" );

        if ( p )
        {
            len = strlen( p );
        }
        len = m_StrMaxNum - len;
        return len;
    }

    // invented name: asks for the character list of the mode the cursor stands on
    void ReserveMode()
    {
        switch ( m_NowMode )
        {
        case 0:
            ReserveACT = 2;
            break;
        case 1:
            ReserveACT = 4;
            break;
        case 2:
            ReserveACT = 6;
            break;
        case 3:
            ReserveACT = 8;
            break;
        case 4:
            ReserveACT = 10;
            break;
        case 5:
            break;
        }
        m_ALL_Lock = 1;
    }

    short m_NowMode;                             // 0x00
    short m_TmpNowMode;                          // 0x02
    int m_NO;                                    // 0x04
    char (*m_Blockbuf)[14];                      // 0x08
    char (*m_Blockbuf_L)[38];                    // 0x0c
    char m_MyName[20];                           // 0x10
    char m_SurName[20];                          // 0x24
    char m_GameName[20];                         // 0x38
    char m_TempName[20];                         // 0x4c
    char m_TrueName[20];                         // 0x60
    char m_TrueSurName[20];                      // 0x74
    char m_TrueGameName[20];                     // 0x88
    char m_EntryName[38];                        // 0x9c
    char m_EntrySurName[38];                     // 0xc2
    char m_EntryGameName[38];                    // 0xe8
    short m_NameNum;                             // 0x10e
    short m_Pushflg;                             // 0x110
    short m_Pushcnt;                             // 0x112
    short m_RepeatCount;                         // 0x114
    ccLayer *m_KanjiLayer;                       // 0x118
    ccKanji *m_menu;                             // 0x11c
    ccKanji *m_List;                             // 0x120
    ccKanji *m_EnterEnd;                         // 0x124
    ccKanji *m_KanjiList;                        // 0x128
    ccKanji *m_kanjiName;                        // 0x12c
    ccKanji *m_Info;                             // 0x130
    ccKanji *m_NameInfo;                         // 0x134
    ccKanji *m_RealName;                         // 0x138
    ccKanji *m_NamePrev;                         // 0x13c
    ccKanji *m_KanjiInfo;                        // 0x140
    ccKanji *m_DamyList;                         // 0x144
    short m_SW;                                  // 0x148
    CUR_XY m_CurPos;                             // 0x14c
    CUR_XY m_Max;                                // 0x154
    CUR_XY m_Min;                                // 0x15c
    CUR_XY m_tempCur;                            // 0x164
    CUR_XY m_DispCurPos;                         // 0x16c
    CUR_XY m_DispMax;                            // 0x174
    CUR_XY m_ListPos;                            // 0x17c
    CUR_XY m_EnterEndPos;                        // 0x184
    CUR_XY m_NamePos;                            // 0x18c
    CUR_XY m_ModePos;                            // 0x194
    CUR_XY m_InfoPos;                            // 0x19c
    CUR_XY m_MsgInfoPos;                         // 0x1a4
    CUR_XY m_AffPos;                             // 0x1ac
    CUR_XY m_F_AffPos;                           // 0x1b4
    CUR_XY m_NameInfoPos;                        // 0x1bc
    CUR_XY m_NamePrevPos;                        // 0x1c4
    CUR_XY m_KanjiInfoPos;                       // 0x1cc
    CUR_XY m_FacePos;                            // 0x1d4
    int m_hi;                                    // 0x1dc
    short ReserveACT;                            // 0x1e0
    char m_cbuf[3];                              // 0x1e2
    int m_XY;                                    // 0x1e8
    unsigned char Cur_SW;                        // 0x1ec
    int m_TmpX;                                  // 0x1f0
    short m_dialog;                              // 0x1f4
    int m_Transparency;                          // 0x1f8
    int m_SubTrans;                              // 0x1fc
    int m_winTrans;                              // 0x200
    int m_KanjiFlg;                              // 0x204
    int m_ChangeFLg;                             // 0x208
    int m_InfoCount;                             // 0x20c
    int m_Play_Lock;                             // 0x210
    int m_Move_Lock;                             // 0x214
    short m_ALL_Lock;                            // 0x218
    short m_NameFlg;                             // 0x21a
    int m_Err;                                   // 0x21c
    int m_winFlg;                                // 0x220
    int m_TimeCount;                             // 0x224
    int m_switch;                                // 0x228
    short m_StrMaxNum;                           // 0x22c
    unsigned char m_ExKanjiLock;                 // 0x22e
    short m_MainAct;                             // 0x230
    short m_TempMainAct;                         // 0x232
    short m_KanjiAct;                            // 0x234
    short m_CurAct;                              // 0x236
    short m_TmpCurAct;                           // 0x238
    short m_NameAct;                             // 0x23a
    short m_WinAct;                              // 0x23c
    short m_TmpWinAct;                           // 0x23e
    short m_Q_Act;                               // 0x240
    short m_Tlans_Act;                           // 0x242
    int *m_ListNum;                              // 0x244
    int *m_KanjiCordNum;                         // 0x248
    int m_BreakNum;                              // 0x24c
    int m_MaxLine;                               // 0x250
    int m_RemitLine;                             // 0x254
    ExtCutInData *m_dat;                         // 0x258
    ccMenuWindow *m_Windows;                     // 0x25c
    ccMenuWindow *m_WinWaku;                     // 0x260
    ccFacePanel *m_Face;                         // 0x264
};

#endif // NAMEENTRY_H

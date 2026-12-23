// opening.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef OPENING_H
#define OPENING_H

#include "sdk/sce.h"
#include "system/system.h"    // ccSys, the pad

class ccStream;
class ccCoord;
class ccLayer;
class ccOmniLight;
class ccDistantLight;
class ccDirectLight;
class ccSpotLight;
class ccAnm;
class ccMask;
class DataLoad_Control;
class BootMem_Control;
class NextDataLoad_Control;

class ccOpening_Control
{   // size 0x250
public:
    void Init();
    void PlayOption();
    void AllTransparency();
    ccOpening_Control();
    ~ccOpening_Control();
    void PlayOpeningStream();
    void AllDraw();
    void PlayNextData();
    void Delete();
    void ChangeMainAct( int mode );
    void SwitchCur( int cur );
    void AllAnimate();
    void MOVEcount();
    int PlayBootMemCard();
    void SetDataLoad();
    void MoveCurNut();
    void PlayParodyGame();
    void SetNextData( int mode );
    void SetStream( ccStream *ccs );
    int LogoMain();
    void SetBootMemCard();
    int Main();
    void PlayNeutral();
    void SetParodyGame();
    void PlayDataLoad();
    void SetNewGame();
    void SetOption( int mode );
    void SetVolCcs();
    void EndDataLoad();
    void SetNeutral();
    void PlayNewGame();
    // invented name: true on a press of the button, and again as it repeats while
    // held (retail expands it for both directions)
    bool PadRepeat( int btn );

    ccStream *m_ccsc;                            // 0x00
    int m_Mask;                                  // 0x04
    short m_NowVol;                              // 0x08
    short m_Pushflg;                             // 0x0a
    short m_Pushcnt;                             // 0x0c
    short m_RepeatCount;                         // 0x0e
    int m_NewGameSW;                             // 0x10
    int m_DemoCount;                             // 0x14
    int m_FlashCount;                            // 0x18
    float m_Alpha;                               // 0x1c
    float m_Transparency;                        // 0x20
    float m_Transparency_ico;                    // 0x24
    float m_Transparency_win;                    // 0x28
    char * m_ico_D[5];                           // 0x2c
    char * m_ico[5];                             // 0x40
    char * m_menu_D[5];                          // 0x54
    char * m_menu[5];                            // 0x68
    char * m_menu_Sel[5];                        // 0x7c
    char * m_back[5];                            // 0x90
    char * m_window[5];                          // 0xa4
    ccCoord * m_coord[5];                        // 0xb8
    ccCoord * m_APP_coord[5];                    // 0xcc
    float m_ico_Dvec[5][4];                      // 0xe0
    float m_app_Dvec[5][4];                      // 0x130
    ccLayer *m_Layer;                            // 0x180
    sceVu0FVECTOR m_Rot_ICO;                     // 0x190
    float testPOS[4];                            // 0x1a0
    ccOmniLight *m_O_light;                      // 0x1b0
    ccDistantLight *m_D_light;                   // 0x1b4
    ccDirectLight *m_Drec_light;                 // 0x1b8
    ccSpotLight *m_Spot_light;                   // 0x1bc
    ccAnm *m_Camera;                             // 0x1c0
    ccAnm *m_A_ICO;                              // 0x1c4
    ccAnm *m_A_ICO_D;                            // 0x1c8
    ccAnm *m_A_APP;                              // 0x1cc
    ccAnm *m_A_APP_D;                            // 0x1d0
    ccAnm *m_A_WIN;                              // 0x1d4
    ccAnm *m_A_BACK;                             // 0x1d8
    ccAnm *m_A_BOOT;                             // 0x1dc
    ccMask *m_Cur;                               // 0x1e0
    int m_LogoAct;                               // 0x1e4
    int m_MainAct;                               // 0x1e8
    int m_OpenAct;                               // 0x1ec
    int m_NutAct;                                // 0x1f0
    int m_DatAct;                                // 0x1f4
    int m_OptAct;                                // 0x1f8
    int m_NextAct;                               // 0x1fc
    int m_BootAct;                               // 0x200
    int m_ErrFlg;                                // 0x204
    int m_ClFlg;                                 // 0x208
    unsigned char m_ParoFLG;                     // 0x20c
    unsigned char m_NutLock;                     // 0x20d
    int m_Nut_CurNo;                             // 0x210
    int m_Ne_SW;                                 // 0x214
    int m_Dat_SW;                                // 0x218
    int m_NextSW;                                // 0x21c
    unsigned char m_LoadSW;                      // 0x220
    int m_OptSW;                                 // 0x224
    int m_Trans_Wait;                            // 0x228
    int m_Max_CurNO;                             // 0x22c
    unsigned char m_FlashFlg;                    // 0x230
    int m_StartMode;                             // 0x234
    DataLoad_Control *m_APP_DataLoad;            // 0x238
    BootMem_Control *m_APP_BootMem;              // 0x23c
    NextDataLoad_Control *m_APP_NextDataLoad;    // 0x240
};

inline bool ccOpening_Control::PadRepeat( int btn )
{
    if ( ccSys->pad[0].push & btn )
    {
        m_Pushflg = 1;
        return true;
    }
    if ( ccSys->pad[0].unpush & btn )
    {
        m_RepeatCount = 30;
        m_Pushflg = 0;
        return false;
    }
    if ( ccSys->pad[0].repeat & btn )
    {
        m_Pushcnt++;
        if ( m_Pushcnt == m_RepeatCount )
        {
            m_RepeatCount = 9;
            m_Pushcnt = 2;
            return true;
        }
    }
    return false;
}

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
class ccSaveSys;
extern ccSaveSys *saveSys;

#endif // OPENING_H

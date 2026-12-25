// stfroll.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef STFROLL_H
#define STFROLL_H

#include "system/font.h"

struct ccSRData;
struct LINKELEMENT_T;
class ccMask;
class ccKanji;
class ccLayer;
class ccThStaffRollCtrl;
class ccBufferSampling;

struct LINKELEMENT_T
{   // size 0x210
    ccSRData *data;                              // 0x00
    LINKELEMENT_T *next;                         // 0x04
    ccKanji kanji;                               // 0x08
    ccKanji kanjiBack;                           // 0xf0
    int x;                                       // 0x1d8
    int y;                                       // 0x1dc
    char convertBuffer[45];                      // 0x1e0
};

class ccThStaffRollLine
{   // size 0x104
public:
    void Except();
    void Draw( char const *str );
    void SetLink( ccSRData *data );
    void Init();
    void StopChar( int n );
    void Build();
    ~ccThStaffRollLine();
    // invented name: the layer the line and its kanji draw on, the system layer for none (stfroll.cpp)
    void SetLayer( ccLayer *layer );
    ccThStaffRollLine();
    void DrawBackShadow( ccMask * );
    void ClearLink();
    void DrawFix();
    // invented name: whether every character of the line has stopped (retail inlines it in _Random)
    bool IsAllStopped()
    {
        char *p = m_stopFlgTbl;
        int n = 44;

        while ( n-- )
        {
            if ( *p == 0 )
            {
                return false;
            }
            p++;
        }
        return true;
    }

    ccKanji *m_kanji;                            // 0x00
    ccLayer *m_setLayer;                         // 0x04
    ccThStaffRollCtrl *m_setCtrl;                // 0x08
    char m_viewBuffer[45];                       // 0x0c
    char m_strBuild[45];                         // 0x39
    char m_strStop[45];                          // 0x66
    char m_stopFlgTbl[44];                       // 0x93
    char m_strFix[45];                           // 0xbf
    int m_lineIndex;                             // 0xec
    float m_transparency;                        // 0xf0
    float m_backShadowAlpha;                     // 0xf4
    int m_x;                                     // 0xf8
    int m_y;                                     // 0xfc
    LINKELEMENT_T *m_linkRoot;                   // 0x100
};

struct ccSRData
{   // size 0xc
    int x;                                       // 0x00
    int y;                                       // 0x04
    char *str;                                   // 0x08
};

class ccThStaffRollCtrl
{   // size 0x13e4
public:
    void Main();
    void _BGOnly();
    void _Fix();
    void ChangeStatus( int s );
    ccThStaffRollCtrl();
    ~ccThStaffRollCtrl();
    void _End();
    void BuildPage( int page );
    void _Random();
    void ChangePage( int n );
    // invented name: retail loads the page count before the page index it is compared with (Main, _BGOnly)
    int GetPageNum() { return m_pageNum; }

    ccThStaffRollLine m_lineTbl[19];             // 0x00
    ccKanji *m_kDataTbl;                         // 0x134c
    ccLayer *m_layer;                            // 0x1350
    ccMask *m_maskBG;                            // 0x1354
    ccMask *m_maskBackShadow;                    // 0x1358
    char m_lineBuffer[45];                       // 0x135c
    ccBufferSampling *m_bs;                      // 0x138c
    int m_status;                                // 0x1390
    int m_count;                                 // 0x1394
    int m_prevCount;                             // 0x1398
    int m_proccess;                              // 0x139c
    int m_pageIndex;                             // 0x13a0
    int m_pageNum;                               // 0x13a4
    int m_exit;                                  // 0x13a8
    float m_scale;                               // 0x13ac
    float m_rot;                                 // 0x13b0
    float m_rad;                                 // 0x13b4
    unsigned int m_abgr;                         // 0x13b8
    float m_w;                                   // 0x13bc
    float m_h;                                   // 0x13c0
    float m_cx;                                  // 0x13c4
    float m_cy;                                  // 0x13c8
    float m_ax;                                  // 0x13cc
    float m_ay;                                  // 0x13d0
    float m_transparency;                        // 0x13d4
    float m_bgTransparency;                      // 0x13d8
    int m_stopTimeRate;                          // 0x13dc
    int m_stopNumRate;                           // 0x13e0
};

struct ccSRDataGrp
{   // size 0xc
    ccSRData *data;                              // 0x00
    int dataNum;                                 // 0x04
    char *bgName;                                // 0x08
};
extern ccSRDataGrp g_srDataGrp[];
void ccThStaffRollDelete( void *data );
void ccThStaffRoll( void *data );

#endif // STFROLL_H

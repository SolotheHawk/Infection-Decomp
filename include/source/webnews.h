// webnews.h -- Web_control, the news window of the desktop
//
// Bootstrapped from the retail debug info; maintained by hand from here.
// htmllist is an MSL std::vector of HtmlData pointers (the code stores &HtmlTbl[i] into it).

#ifndef WEBNEWS_H
#define WEBNEWS_H

#include "source/desktop.h"
#include "system/mslvector.h"
#include "system/system.h"

class ccStream;
class ccLayer;
class ccKanji;
class ccMask;
class ccAnm;
class ccTscb;

class Web_control
{   // size 0xb8
public:
    Web_control();
    ~Web_control();
    int MainWebNews();
    void AddHtmlList();
    void ResetWebNews();
    void SetData( ccStream *ccsc, ccLayer *layer );
    void WebDataSet();
    HtmlData *WebList();
    void HtmlDataSet();
    void DrawBack();
    void MoveCur();
    void WebMove();
    void WriteList();
    void TimeAlphaCurDraw( int x, int y, int Modeflg, ccMask *MaskData );
    void SetLength();
    void DrawPage();
    void SetWebLength();
    void SetWeb();
    int setPage();
    void DeleteWeb();
    void PreviwWeb();
    static void LoadHtml( ccTscb *tscb );
    // invented name: a pad direction with key repeat (a press, then every few frames while held), expanded
    // wherever the cursor is moved
    bool PadRepeat( int btn );

    std::vector<HtmlData> htmllist;              // 0x00
    int Webmode;                                 // 0x0c
    int htmlnumber;                              // 0x10
    int Numremit;                                // 0x14
    int pushflg;                                 // 0x18
    int pushcnt;                                 // 0x1c
    int listNO;                                  // 0x20
    int Hi;                                      // 0x24
    int PreMode;                                 // 0x28
    int delflg;                                  // 0x2c
    int HtmlProccess;                            // 0x30
    int ChangeFlg;                               // 0x34
    int MinMax;                                  // 0x38
    unsigned char WebFlg;                        // 0x3c
    int MovePoint;                               // 0x40
    char KillFlg;                                // 0x44
    char subkill;                                // 0x45
    int NewWebNum;                               // 0x48
    ccLayer *Layer;                              // 0x4c
    ccKanji *kanji;                              // 0x50
    ccMask *mask;                                // 0x54
    ccMask *WebMask;                             // 0x58
    ccMask *WebScrmask;                          // 0x5c
    HtmlData *Html;                              // 0x60
    RECT scrsize;                                // 0x64
    RECT laysize;                                // 0x74
    RECT scrweb;                                 // 0x84
    RECT websize;                                // 0x94
    ccAnm *PageBack;                             // 0xa4
    ccTscb *tscb;                                // 0xa8
    short RepeatCount;                           // 0xac
    int shiftRemit;                              // 0xb0
    int UpRemit;                                 // 0xb4
};

inline bool Web_control::PadRepeat( int btn )
{
    if ( ccSys->pad[0].push & btn )
    {
        pushflg = 1;
        return true;
    }
    if ( ccSys->pad[0].unpush & btn )
    {
        RepeatCount = 30;
        pushflg = 0;
        return false;
    }
    if ( ccSys->pad[0].repeat & btn )
    {
        pushcnt++;
        if ( pushcnt == RepeatCount )
        {
            RepeatCount = 9;
            pushcnt = 2;
            return true;
        }
    }
    return false;
}

#endif // WEBNEWS_H

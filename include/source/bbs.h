// bbs.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BBS_H
#define BBS_H

#include "system/libccs2.h"
#include "system/font.h"
#include "source/toppage.h"

class ccKanji;
struct ccBBSThreadList;
class ccBBSMsgObj;
class ccBBSThreadObj;
struct ccBBSMsgList;
class ccThToppageCtrl;
class ccLayer;
class ccMask;

class ccScrollBar
{   // size 0x20
public:
    void Init( int sPos, int sLength, int nPage );
    ccScrollBar();
    ~ccScrollBar();
    void SetRange( int lmin, int lmax );
    void SetPos( int lpos );

    int m_sPos;                                  // 0x00
    int m_sLength;                               // 0x04
    int m_bPos;                                  // 0x08
    int m_bLength;                               // 0x0c
    int m_lPos;                                  // 0x10
    int m_lmin;                                  // 0x14
    int m_lmax;                                  // 0x18
    int m_nPage;                                 // 0x1c
};

struct ccThreadPage
{   // size 0x180
    // invented inline constructors: retail expands them inside ccThBBSCtrl::ccThBBSCtrl
    ccThreadPage()
    {
        index = 0;
        startLine = 0;
        for ( int i = 0; i < 18; i++ )
        {
            m_kanjiTbl[i] = 0;
        }
    }
    ccAnm m_Anm;                                 // 0x00
    ccScrollBar m_sb;                            // 0x110
    ccKanji * m_kanjiTbl[18];                    // 0x130
    int index;                                   // 0x178
    int startLine;                               // 0x17c
};

class ccBBSThreadObj
{   // size 0x210
public:
    int BbsCheck();
    int GetIndex() { return m_logicalindex; }    // invented name: ccThBBSCtrl reads it through this
    // invented name: the message of this logical index, or 0 (retail expands the search in the writer pages)
    ccBBSMsgObj *GetMsgObj( int logic );
    ~ccBBSThreadObj();
    void CreateViewTbl();
    void Init( ccBBSThreadList *th, int logic );
    ccBBSThreadObj();

    int m_logicalindex;                          // 0x00
    ccBBSThreadList *m_thList;                   // 0x04
    ccBBSMsgObj * m_msgTbl[128];                 // 0x08
    int m_maxVisibles;                           // 0x208
    int m_read;                                  // 0x20c
};

class ccBBSMsgObj
{   // size 0x480
public:
    char *GetLineText( int line );
    int GetIndex() { return m_logicalindex; }    // invented name: ccThBBSCtrl reads it through this
    int GetLineLengthNoColor( int line );
    void SetSaveState( int state );
    void _SetupTimeIdolMessage();
    ~ccBBSMsgObj();
    ccBBSMsgObj();
    void Init( ccBBSThreadObj *parent, int logic, ccBBSMsgList *list, int state );

    char m_timeRankName[5][61];                  // 0x00
    char m_timeRankTime[5][61];                  // 0x131
    ccBBSThreadObj *m_lpParent;                  // 0x264
    ccBBSMsgList *m_msgList;                     // 0x268
    int m_MaxMsgTbl;                             // 0x26c
    int m_read;                                  // 0x270
    char * m_sentenceTbl[128];                   // 0x274
    char *m_lpTransName;                         // 0x474
    int m_logicalindex;                          // 0x478
    int m_selectColorF;                          // 0x47c
};

struct ccMsgPage
{   // size 0x380
    ccMsgPage()
    {
        for ( int i = 0; i < 7; i++ )
        {
            m_kTitleTbl[i] = 0;
        }
        for ( int i = 0; i < 10; i++ )
        {
            m_kMsgTbl[i] = 0;
        }
        thStart = 0;
        thExtra = 0;
        index = 0;
        iDrawState = 0;
        msgStart = 0;
        msgLast = 0;
    }
    ccScrollBar m_sbLow;                         // 0x00
    ccScrollBar m_sbHigh;                        // 0x20
    ccAnm m_Anm;                                 // 0x40
    ccKanji m_kNoMsg;                            // 0x150
    ccKanji m_kThread;                           // 0x238
    ccKanji * m_kTitleTbl[7];                    // 0x320
    ccKanji * m_kMsgTbl[10];                     // 0x33c
    int index;                                   // 0x364
    int thStart;                                 // 0x368
    int thExtra;                                 // 0x36c
    int iDrawState;                              // 0x370
    int msgStart;                                // 0x374
    int msgLast;                                 // 0x378
};

class ccThBBSCtrl
{   // size 0x850
public:
    void DrawWritingMsgPage();
    void DrawMessagePage();
    void _CreateReadTable();
    void InitMessagePage();
    void ShowMessage();
    void ExitWritingMsgPage();
    void Init( ccThToppageCtrl *tc );
    void DrawThreadPage();
    void DrawBBS();
    void InitWritingMsgPage();
    void Release();
    int CheckNewMessage();
    ~ccThBBSCtrl();
    ccThBBSCtrl();
    void InitThreadPage();
    ccBBSThreadList *CheckThreadData();
    void SelectMessage();
    // invented name: the thread of this logical index, or 0 (retail expands the search wherever a page opens one)
    ccBBSThreadObj *GetThreadObj( int logic );
    // invented name: leaves the message page for the thread page (retail expands it where a page is cancelled)
    void ReturnToThreadPage();

    ccThreadPage m_ThreadPage;                   // 0x00
    ccMsgPage m_MsgPage;                         // 0x180
    ccWriteMsgPage m_WriteMsgPage;               // 0x500
    int m_iDrawState;                            // 0x618
    ccBBSThreadObj * m_ThreadTbl[128];           // 0x61c
    ccThToppageCtrl *m_lpToppage;                // 0x81c
    ccLayer *m_lpLayer;                          // 0x820
    ccMask *m_maskBbs;                           // 0x824
    ccScrollMark m_scrollMark;                   // 0x828
    int m_thNum;                                 // 0x838
    int m_initialized;                           // 0x83c
    int m_exit;                                  // 0x840
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

// invented name: the scroll mark's blinking arrow (retail expands it in both page drawers)
static inline void DrawScrollMarkMask( ccMask *mask, float y )
{
    SetSpriteUV( mask, 0, 64 );
    SetSpriteSrcSize( mask, 16, 16 );
    SetSpriteDrawSize( mask, 16.0f, 16.0f );
    SetSpritePos( mask, 240.0f, y );
    mask->MakePacket( 0, 1 );
}

inline ccBBSMsgObj *ccBBSThreadObj::GetMsgObj( int logic )
{
    for ( int i = 0; i < m_maxVisibles; i++ )
    {
        if ( logic == m_msgTbl[i]->m_logicalindex )
        {
            return m_msgTbl[i];
        }
    }
    return 0;
}

inline ccBBSThreadObj *ccThBBSCtrl::GetThreadObj( int logic )
{
    for ( int i = 0; i < m_thNum; i++ )
    {
        if ( logic == m_ThreadTbl[i]->GetIndex() )
        {
            return m_ThreadTbl[i];
        }
    }
    return 0;
}

inline void ccThBBSCtrl::ReturnToThreadPage()
{
    m_MsgPage.thStart = 0;
    m_MsgPage.thExtra = 0;
    m_MsgPage.index = 0;
    m_MsgPage.iDrawState = 0;
    m_MsgPage.msgStart = 0;
    m_MsgPage.msgLast = 0;
    if ( m_WriteMsgPage.bWrite )
    {
        InitWritingMsgPage();
        m_WriteMsgPage.bWrite = 0;
    }
    else
    {
        m_iDrawState = 0;
        for ( int i = 0; i < m_thNum; i++ )
        {
            m_ThreadTbl[i]->m_read = m_ThreadTbl[i]->BbsCheck();
        }
    }
}

#endif // BBS_H

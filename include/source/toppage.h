// toppage.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef TOPPAGE_H
#define TOPPAGE_H

#include "system/font.h"
#include "system/syslayer.h"
#include "system/sysview.h"

class ccThBBSCtrl;
class ccAnm;
class ccBBSThreadObj;
class ccBBSMsgObj;
class ccMask;
struct ccBBSMsgList;

class ccThToppageCtrl
{   // size 0x44
public:
    void _ChangeMode( int mode );
    void _BBS();
    void _Normal();
    void Init();
    void _Exit();
    ccThToppageCtrl();
    ~ccThToppageCtrl();
    void _Enter();
    void _SetCommand( int cmd );
    void Main();
    // invented name: sets the active layer's view from a camera (retail evaluates the camera before reading
    // ccLayer::active, as a call through a helper does)
    static void SetActiveView( ccCam const &cam ) { ccLayer::active->view->SetView( cam, 0 ); }

    ccThBBSCtrl *m_bc;                           // 0x00
    ccAnm *m_anmEnter;                           // 0x04
    ccAnm *m_anmNeutral;                         // 0x08
    ccAnm *m_anmLogin;                           // 0x0c
    ccAnm *m_anmBBS;                             // 0x10
    ccAnm *m_anmQuit;                            // 0x14
    ccAnm *m_anmCamera;                          // 0x18
    ccAnm *m_anmCommand;                         // 0x1c
    ccAnm *m_anmBBSNew;                          // 0x20
    ccAnm *m_anmNew;                             // 0x24
    int m_mode;                                  // 0x28
    int m_exit;                                  // 0x2c
    int m_start;                                 // 0x30
    int m_cmd;                                   // 0x34
    int m_actProccess;                           // 0x38
    int m_actCount;                              // 0x3c
    int m_bBBSNew;                               // 0x40
};

struct ccWriteMsgPage
{   // size 0x118
    // invented inline constructor and its Reset (a name of mine): retail expands the same stores in
    // ccThBBSCtrl::ccThBBSCtrl and ccThBBSCtrl::InitWritingMsgPage
    ccWriteMsgPage()
    {
        thObj = 0;
        msgObj = 0;
        thIndex = -1;
        msgIndex = -1;
        frameCnt = 0;
        lineIndex = 3;
        strCnt = 0;
        noColLength = -1;
        bDrawEnd = 0;
        startLine = 0;
        bWrite = 0;
    }
    void Reset()
    {
        thObj = 0;
        msgObj = 0;
        thIndex = -1;
        msgIndex = -1;
        frameCnt = 0;
        lineIndex = 3;
        strCnt = 0;
        noColLength = -1;
        bDrawEnd = 0;
        startLine = 0;
        bWrite = 0;
    }

    ccBBSThreadObj *thObj;                       // 0x00
    ccBBSMsgObj *msgObj;                         // 0x04
    ccKanji kNewMsg;                             // 0x08
    int thIndex;                                 // 0xf0
    int msgIndex;                                // 0xf4
    int frameCnt;                                // 0xf8
    int lineIndex;                               // 0xfc
    int strCnt;                                  // 0x100
    int noColLength;                             // 0x104
    int bDrawEnd;                                // 0x108
    int startLine;                               // 0x10c
    int bWrite;                                  // 0x110
};

struct ccScrollMark
{   // size 0x10
    int m_blinkFlag;                             // 0x00
    int m_blinkInterval;                         // 0x04
    int m_count;                                 // 0x08
    ccMask *m_setMask;                           // 0x0c
};

struct ccBBSMsgList
{   // size 0x14
    int dateindex;                               // 0x00
    char *title;                                 // 0x04
    char *transname;                             // 0x08
    int maxLines;                                // 0x0c
    char *message;                               // 0x10
};

struct ccBBSThreadList
{   // size 0xc
    char *title;                                 // 0x00
    ccBBSMsgList *msgList;                       // 0x04
    int msgNum;                                  // 0x08
};
void ccThToppage( void *data );
void ccThToppageDelete( void *data );
void ccAddRequestFileListToppage();
unsigned char ccIsKeyRepeat( unsigned int key, unsigned int interval );

#endif // TOPPAGE_H

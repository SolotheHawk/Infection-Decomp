// message.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MESSAGE_H
#define MESSAGE_H

#include "sdk/sce.h"
#include <string.h>

class ccChar;
class ccSprite;
class ccKanji;
class ccLayer;
struct ccEvMsgData;
struct ccMsgData;
class ccMenuWindow;

class ccChatMsg
{   // size 0x1a0
public:
    void Disp( int t );
    void CheckScope();
    ccChatMsg();
    void DrawWindow( int h, int v, int n, int col, int a );
    void CloseChat();
    int OpenChat( ccChar *c, char *m );
    ~ccChatMsg();

    ccSprite *window;                            // 0x00
    ccKanji * chat[4];                           // 0x04
    char data[4][71];                            // 0x14
    short cf[4];                                 // 0x130
    short cn[4];                                 // 0x138
    ccChar * chatChar[4];                        // 0x140
    ccLayer *layer;                              // 0x150
    sceVu0IMATRIX scope;                         // 0x160
};

struct ccMsgData
{   // size 0x18
    int emode;                                   // 0x00
    ccMsgData *chain;                            // 0x04
    char * str[4];                               // 0x08
};

class ccMessage
{   // size 0x198
public:
    ~ccMessage();
    void SetInfo( char * *mc );
    void Close();
    // invented name: takes a line into the message's own buffer
    void CopyStr( int i, char *str )
    {
        strcpy( msgStr[i], str );
        msg.str[i] = msgStr[i];
    }
    void Change( ccEvMsgData *m, char *n, int grp, int msgnum );
    int Check( int chk );
    void DispMsg( ccMsgData *m, char *n );
    ccMessage();
    void OpenInfo( char *m0, char *m1, char *m2, char *m3, int grp, int msgnum );
    void CloseInstant();
    void DispMsg( ccEvMsgData *m, char *n );
    void Open( ccMsgData *m, char *n, int grp, int msgnum );
    void Open( ccEvMsgData *m, char *n, int grp, int msgnum );
    void SetMsg( ccMsgData *m, char *n );
    void Disp();
    void Change( ccMsgData *m, char *n, int grp, int msgnum );
    void ChangeInfo( char *m0, char *m1, char *m2, char *m3, int grp, int msgnum );
    // invented name: opens the information window without showing it yet
    void ChangeInfoHidden( char *m0, char *m1, char *m2, char *m3, int grp, int msgnum )
    {
        ChangeInfo( m0, m1, m2, m3, grp, msgnum );
        windowStatus = 0;
        windowAlpha = 0;
    }
    void DispInfo( char *m0, char *m1, char *m2, char *m3 );
    void SetMsg( ccEvMsgData *m, char *n );

    ccMenuWindow *window;                        // 0x00
    ccKanji * kanji[4];                          // 0x04
    short sf[4];                                 // 0x14
    short kanjiStatus;                           // 0x1c
    short windowStatus;                          // 0x1e
    short mode;                                  // 0x20
    short type;                                  // 0x22
    short cursol;                                // 0x24
    short strCnt;                                // 0x26
    short strLine;                               // 0x28
    short strClm[4];                             // 0x2a
    short kanjiAlpha;                            // 0x32
    short windowAlpha;                           // 0x34
    short select;                                // 0x36
    short waitCnt;                               // 0x38
    short waitCloseCnt;                          // 0x3a
    char *name;                                  // 0x3c
    ccLayer *layer;                              // 0x40
    void *data;                                  // 0x44
    ccMsgData msg;                               // 0x48
    char msgStr[4][73];                          // 0x60
    float dx;                                    // 0x184
    float dy;                                    // 0x188
    int ln;                                      // 0x18c
    int grpNum;                                  // 0x190
    int msgNum;                                  // 0x194
};

extern ccMessage *ccMsg;          // message.cpp

extern ccChatMsg *ccChat;

// invented name: retail evaluates the message before it loads ccChat (pgbreed.cpp, rtownnpc.cpp)
static inline void ccOpenChat( ccChar *c, char *m )
{
    ccChat->OpenChat( c, m );
}

#endif // MESSAGE_H

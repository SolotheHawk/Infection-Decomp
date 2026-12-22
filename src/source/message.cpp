// message.cpp -- TODO: one-line purpose

#include "source/message.h"
#include "source/menuwin.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/system.h"
#include <string.h>

// stands in for an event's missing message
static ccEvMsgData errorData;

/*
================
ccMessage::ccMessage
================
*/
ccMessage::ccMessage()
{
    int i;

    window = new ccMenuWindow;
    window->SetPrim( 64, 0 );
    for ( i = 0; i < 4; i++ )
    {
        kanji[i] = ccInitKanji( 16, 2 );
        sf[i] = 0;
    }
    mode = 7;
    kanjiStatus = 0;
    windowStatus = 0;
    kanjiAlpha = 0;
    windowAlpha = 0;
    cursol = 0;
    data = 0;
    layer = 0;
    strCnt = 0;
    strLine = 0;
    select = 0;
    waitCnt = 0;
    waitCloseCnt = 0;
}

/*
================
ccMessage::~ccMessage
================
*/
ccMessage::~ccMessage()
{
    int i;

    for ( i = 0; i < 4; i++ )
    {
        delete kanji[i];
    }
    delete window;
}

/*
================
ccMessage::Disp
================
*/
#ifdef NON_MATCHING // 001a4730 Disp__9ccMessageFv
void ccMessage::Disp()
{
    int iy;                                  // s2
    int ofs;                                 // a3
    float y;                                 // $f21
    float x;                                 // $f20
    int i;                                   // s1
    int line;                                // v0
    int kf;                                  // s2
    int wf;                                  // s1
    // TODO
}
#endif

/*
================
ccMessage::Close
================
*/
void ccMessage::Close()
{
    if ( windowStatus == 1 || windowStatus == 2 )
    {
        mode = 7;
        windowStatus = 4;
    }
    kanjiStatus = 4;
}

/*
================
ccMessage::CloseInstant
================
*/
void ccMessage::CloseInstant()
{
    mode = 7;
    kanjiStatus = 0;
    windowStatus = 0;
}

/*
================
ccMessage::SetMsg
================
*/
void ccMessage::SetMsg( ccMsgData *m, char *n )
{
    short clm;
    int i;

    strCnt = 0;
    if ( m->emode & 0x100 )
    {
        clm = -1;
        strLine = 4;
    }
    else
    {
        clm = 0;
        if ( n || m->str[0] )
        {
            strLine = 1;
        }
        else
        {
            strLine = 0;
        }
    }
    data = m;
    msg.emode = m->emode;
    msg.chain = m->chain;
    name = n;
    for ( i = 0; i < 4; i++ )
    {
        if ( m->str[i] )
        {
            sf[i] = ccKanjiStrlen( m->str[i] );
            strClm[i] = clm;
            if ( sf[i] < 73 )
            {
                CopyStr( i, m->str[i] );
            }
            else
            {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        }
        else if ( i == 0 && name )
        {
            sf[i] = ccKanjiStrlen( name );
            strClm[i] = -1;
            if ( sf[i] < 73 )
            {
                CopyStr( i, name );
            }
            else
            {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        }
        else
        {
            sf[i] = 0;
            strClm[i] = 0;
            msg.str[i] = 0;
        }
    }
    cursol = 0;
}

/*
================
ccMessage::Open
================
*/
void ccMessage::Open( ccMsgData *m, char *n, int grp, int msgnum )
{
    if ( m )
    {
        grpNum = grp;
        msgNum = msgnum;
        if ( grp != -1 )
        {
            ccEvVoiceRequest( grp, msgnum );
        }
        mode = 7;
        type = 5;
        windowStatus = 1;
        windowAlpha = 0;
        kanjiStatus = 1;
        kanjiAlpha = 0;
        waitCnt = 10;
        waitCloseCnt = 0;
        SetMsg( m, n );
        dx = 39.0f;
        dy = 328.0f;
    }
}

/*
================
ccMessage::Change
================
*/
void ccMessage::Change( ccMsgData *m, char *n, int grp, int msgnum )
{
    if ( m )
    {
        grpNum = grp;
        msgNum = msgnum;
        if ( grp != -1 )
        {
            ccEvVoiceRequest( grp, msgnum );
        }
        if ( type != 5 || windowStatus != 2 )
        {
            type = 5;
            windowStatus = 1;
            windowAlpha = -24;
        }
        kanjiStatus = 1;
        kanjiAlpha = -24;
        waitCnt = 10;
        waitCloseCnt = 0;
        SetMsg( m, n );
        dx = 39.0f;
        dy = 328.0f;
    }
}

/*
================
ccMessage::SetMsg
================
*/
void ccMessage::SetMsg( ccEvMsgData *m, char *n )
{
    short clm;
    char *str;
    int i;

    strCnt = 0;
    if ( m->emode & 0x100 )
    {
        clm = -1;
        strLine = 4;
    }
    else
    {
        clm = 0;
        if ( n || m->str[0] )
        {
            strLine = 1;
        }
        else
        {
            strLine = 0;
        }
    }
    data = m;
    msg.emode = m->emode;
    msg.chain = 0;
    name = n;
    if ( n )
    {
        sf[0] = ccKanjiStrlen( name );
        strClm[0] = -1;
        if ( sf[0] < 73 )
        {
            CopyStr( 0, name );
        }
        else
        {
            sf[0] = 0;
            msg.str[0] = 0;
        }
    }
    else
    {
        sf[0] = 0;
        strClm[0] = 0;
        msg.str[0] = 0;
    }
    for ( i = 1; i < 4; i++ )
    {
        str = ccKanjiStrSeparate( m->str, i - 1 );
        if ( *str )
        {
            sf[i] = ccKanjiStrlen( str );
            strClm[i] = clm;
            if ( sf[i] < 73 )
            {
                CopyStr( i, str );
            }
            else
            {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        }
        else
        {
            sf[i] = 0;
            strClm[i] = 0;
            msg.str[i] = 0;
        }
    }
    cursol = 0;
}

/*
================
ccMessage::Open
================
*/
void ccMessage::Open( ccEvMsgData *m, char *n, int grp, int msgnum )
{
    if ( m == 0 || m->str == 0 )
    {
        m = &errorData;
    }
    grpNum = grp;
    msgNum = msgnum;
    if ( grp != -1 )
    {
        ccEvVoiceRequest( grp, msgnum );
    }
    mode = 7;
    type = 5;
    windowStatus = 1;
    windowAlpha = 0;
    kanjiStatus = 1;
    kanjiAlpha = 0;
    waitCnt = 10;
    waitCloseCnt = 0;
    SetMsg( m, n );
    dx = 39.0f;
    dy = 328.0f;
}

/*
================
ccMessage::Change
================
*/
void ccMessage::Change( ccEvMsgData *m, char *n, int grp, int msgnum )
{
    if ( m == 0 || m->str == 0 )
    {
        m = &errorData;
    }
    grpNum = grp;
    msgNum = msgnum;
    if ( grp != -1 )
    {
        ccEvVoiceRequest( grp, msgnum );
    }
    if ( type != 5 || windowStatus != 2 )
    {
        type = 5;
        windowStatus = 1;
        windowAlpha = -24;
    }
    kanjiStatus = 1;
    kanjiAlpha = -24;
    waitCnt = 10;
    waitCloseCnt = 0;
    SetMsg( m, n );
    dx = 39.0f;
    dy = 328.0f;
}

/*
================
ccMessage::Check
================
*/
int ccMessage::Check( int chk )
{
    int ret;

    ret = 0;
    if ( waitCnt )
    {
        waitCnt--;
        if ( waitCnt > 10 )
        {
            waitCnt = 10;
        }
        if ( waitCnt <= 0 )
        {
            waitCnt = 0;
        }
    }
    if ( waitCloseCnt )
    {
        waitCloseCnt--;
        if ( waitCloseCnt > 2 )
        {
            waitCloseCnt = 2;
        }
        if ( waitCloseCnt <= 0 )
        {
            waitCloseCnt = -1;
            cursol = 0;
            switch ( (unsigned char)msg.emode )
            {
            case 0:
                ccSeOn( 18 );
                Close();
                ret = 1;
                break;

            case 1:
                ccSeOn( 18 );
                if ( grpNum != -1 )
                {
                    msgNum++;
                }
                if ( !chk )
                {
                    Change( (ccMsgData *)data + 1, name, grpNum, msgNum );
                }
                else
                {
                    Change( (ccEvMsgData *)data + 1, name, grpNum, msgNum );
                }
                break;

            case 2:
                ccSeOn( 18 );
                ret = 1;
                break;

            case 3:
                ccSeOn( 18 );
                Close();
                ret = select + 1;
                select = 0;
                break;
            }
        }
    }
    if ( waitCnt == 0 && waitCloseCnt == 0 )
    {
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( cursol == 0 )
            {
                ccEvVoiceStop();
                strClm[0] = -1;
                strClm[1] = -1;
                strClm[2] = -1;
                strClm[3] = -1;
                switch ( (unsigned char)msg.emode )
                {
                case 0:
                    cursol = 2;
                    break;

                case 1:
                    cursol = 1;
                    break;

                case 2:
                    cursol = 1;
                    break;

                case 3:
                    cursol = 4;
                    break;
                }
            }
            else
            {
                ccEvVoiceStop();
                waitCloseCnt = 2;
            }
        }
        else if ( strLine >= 4 )
        {
            switch ( (unsigned char)msg.emode )
            {
            case 0:
                cursol = 2;
                break;

            case 1:
                cursol = 1;
                break;

            case 2:
                cursol = 1;
                break;

            case 3:
                cursol = 4;
                if ( ccSys->pad[0].repeat & 0x1000 )
                {
                    ccSeOn( 17 );
                    select--;
                    if ( select < 0 )
                    {
                        select = 1;
                    }
                }
                if ( ccSys->pad[0].repeat & 0x4000 )
                {
                    ccSeOn( 17 );
                    select++;
                    if ( select > 1 )
                    {
                        select = 0;
                    }
                }
                break;
            }
        }
    }
    return ret;
}

/*
================
ccMessage::DispMsg
================
*/
void ccMessage::DispMsg( ccMsgData *m, char *n )
{
    if ( mode != 9 )
    {
        Open( m, n, -1, -1 );
    }
    else
    {
        SetMsg( m, n );
    }
    mode = 8;
    dx = 39.0f;
    dy = 328.0f;
}

/*
================
ccMessage::DispMsg
================
*/
void ccMessage::DispMsg( ccEvMsgData *m, char *n )
{
    if ( mode != 9 )
    {
        Open( m, n, -1, -1 );
    }
    else
    {
        SetMsg( m, n );
    }
    mode = 8;
    dx = 39.0f;
    dy = 328.0f;
}

/*
================
ccMessage::SetInfo
================
*/
void ccMessage::SetInfo( char **mc )
{
    int i;

    data = 0;
    msg.emode = 0;
    strLine = 4;
    ln = 0;
    for ( i = 0; i < 4; i++ )
    {
        if ( mc[i] )
        {
            sf[i] = ccKanjiStrlen( mc[i] );
            CopyStr( i, mc[i] );
            ln = i + 1;
        }
        else
        {
            sf[i] = 0;
            msg.str[i] = 0;
        }
    }
}

/*
================
ccMessage::OpenInfo
================
*/
void ccMessage::OpenInfo( char *m0, char *m1, char *m2, char *m3, int grp, int msgnum )
{
    char *mc[4];

    mc[0] = m0;
    mc[1] = m1;
    mc[2] = m2;
    mc[3] = m3;
    mode = 7;
    type = 6;
    windowStatus = 1;
    windowAlpha = 0;
    kanjiStatus = 1;
    kanjiAlpha = 0;
    grpNum = grp;
    msgNum = msgnum;
    if ( grp != -1 )
    {
        ccEvVoiceRequest( grp, msgnum );
    }
    waitCnt = 10;
    waitCloseCnt = 0;
    SetInfo( mc );
    dx = 39.0f;
    dy = 240.0f;
}

/*
================
ccMessage::ChangeInfo
================
*/
void ccMessage::ChangeInfo( char *m0, char *m1, char *m2, char *m3, int grp, int msgnum )
{
    char *mc[4];

    mc[0] = m0;
    mc[1] = m1;
    mc[2] = m2;
    mc[3] = m3;
    if ( type != 6 || ( windowStatus != 1 && windowStatus != 2 ) )
    {
        type = 6;
        windowStatus = 1;
        windowAlpha = -24;
    }
    kanjiStatus = 1;
    kanjiAlpha = -24;
    grpNum = grp;
    msgNum = msgnum;
    if ( grp != -1 )
    {
        ccEvVoiceRequest( grp, msgnum );
    }
    waitCnt = 10;
    waitCloseCnt = 0;
    SetInfo( mc );
    dx = 39.0f;
    dy = 240.0f;
}

/*
================
ccMessage::DispInfo
================
*/
void ccMessage::DispInfo( char *m0, char *m1, char *m2, char *m3 )
{
    if ( mode != 9 )
    {
        OpenInfo( m0, m1, m2, m3, -1, -1 );
    }
    else
    {
        char *mc[4];

    mc[0] = m0;
    mc[1] = m1;
    mc[2] = m2;
    mc[3] = m3;
        SetInfo( mc );
    }
    mode = 8;
    dx = 39.0f;
    dy = 240.0f;
}

/*
================
ccChatMsg::ccChatMsg
================
*/
#ifdef NON_MATCHING // 001a6160 __ct__9ccChatMsgFv
ccChatMsg::ccChatMsg()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccChatMsg::~ccChatMsg
================
*/
#ifdef NON_MATCHING // 001a6270 __dt__9ccChatMsgFv
ccChatMsg::~ccChatMsg()
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccChatMsg::Disp
================
*/
#ifdef NON_MATCHING // 001a6320 Disp__9ccChatMsgFi
void ccChatMsg::Disp( int t )
{
    int a;                                   // s4
    int col;                                 // v0
    int i;                                   // s3
    // int i;                                   // s1 (listed again: an inner block's local of the same name)
    unsigned int df;                         // s0
    float pos[4];                            // sp+144
    int hv[4];                               // sp+128
    // TODO
}
#endif

/*
================
ccChatMsg::CheckScope
================
*/
#ifdef NON_MATCHING // 001a6690 CheckScope__9ccChatMsgFv
void ccChatMsg::CheckScope()
{
    int j;                                   // t4
    int flg;                                 // t3
    int y1;                                  // t2
    int y2;                                  // t1
    int y0;                                  // t0
    int i;                                   // a3
    int ymax;                                // a2
    int ymin;                                // a1
    // TODO
}
#endif

/*
================
ccChatMsg::OpenChat
================
*/
#ifdef NON_MATCHING // 001a67c0 OpenChat__9ccChatMsgFP6ccCharPc
int ccChatMsg::OpenChat( ccChar *c, char *m )
{
    int i;                                   // s0
    // int i;                                   // v1 (listed again: an inner block's local of the same name)
    int ret;                                 // v0
    // TODO
}
#endif

/*
================
ccChatMsg::CloseChat
================
*/
#ifdef NON_MATCHING // 001a6900 CloseChat__9ccChatMsgFv
void ccChatMsg::CloseChat()
{
    int i;                                   // a1
    // TODO
}
#endif

/*
================
ccChatMsg::DrawWindow
================
*/
#ifdef NON_MATCHING // 001a6940 DrawWindow__9ccChatMsgFiiiii
void ccChatMsg::DrawWindow( int h, int v, int n, int col, int a )
{
    // TODO
}
#endif


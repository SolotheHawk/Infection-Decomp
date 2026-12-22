// message.cpp -- TODO: one-line purpose

#include "source/message.h"
#include "source/menuwin.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/sprite.h"
#include "source/gamectrl.h"
#include "source/party.h"
#include "source/common.h"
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
ccChatMsg::ccChatMsg()
{
    int i;

    window = new ccSprite;
    window->SetPrim( 48, 0 );
    window->SetSrcSize( 14, 16 );
    window->SetSource( 0, 336, 4 );
    window->SetAlpha( 96 );
    for ( i = 0; i < 4; i++ )
    {
        chat[i] = ccInitKanji( 16, 0 );
        cf[i] = 0;
        chatChar[i] = 0;
        scope[i][3] = 30;
    }
    layer = 0;
}

/*
================
ccChatMsg::~ccChatMsg
================
*/
ccChatMsg::~ccChatMsg()
{
    int i;

    for ( i = 0; i < 4; i++ )
    {
        delete chat[i];
    }
    delete window;
}

/*
================
ccChatMsg::Disp
================
*/
#ifdef NON_MATCHING // 001a6320 Disp__9ccChatMsgFi OPEN: 1 of 217 words, register/schedule: the player compare has its operands swapped in the bne
void ccChatMsg::Disp( int t )
{
    unsigned int df;
    int hv[4];
    float pos[4];

    sceVu0CopyVector( pos, FZeroVector );
    window->SetLayer( layer );
    df = 0;
    for ( int i = 0; i < 4; i++ )
    {
        if ( cf[i] > 0 && !t )
        {
            cf[i]--;
        }
        if ( cf[i] > 0 )
        {
            if ( ccCheckTarget( chatChar[i] ) )
            {
                pos[2] = 0.9f * chatChar[i]->base->height;
                if ( ccCalcTagPosChar( chatChar[i], hv, pos, 0 ) )
                {
                    scope[i][0] = hv[0] - cn[i] / 3;
                    scope[i][1] = hv[1] - 16;
                    scope[i][2] = cn[i];
                    df |= 1 << i;
                }
            }
            else
            {
                cf[i] = 0;
            }
        }
    }
    CheckScope();
    for ( int i = 0; i < 4; i++ )
    {
        if ( df & ( 1 << i ) )
        {
            int a;
            int col;

            col = 1;
            if ( ccPartyManager.memberChar[0] == chatChar[i] )
            {
                col = 18;
            }
            a = 72;
            if ( cf[i] < 10 )
            {
                a = cf[i] * 72 / 10;
            }
            DrawWindow( scope[i][0], scope[i][1], cn[i], col, a );
            chat[i]->SetLayer( layer );
            chat[i]->SetPosInt( scope[i][0], scope[i][1] );
            SetSpriteColor( chat[i], 7 );
            SetSpriteAlpha( chat[i], a * 128 / 72 );
            chat[i]->Disp( data[i], -1, 1.0f, 1.0f );
        }
    }
    window->SendPacket();
}
#endif

/*
================
ccChatMsg::CheckScope
================
*/
void ccChatMsg::CheckScope()
{
    int ymin;
    int ymax;
    int i;
    int y0;
    int y2;
    int y1;
    int flg;
    int j;

    ymin = 9999;
    ymax = -9999;
    for ( i = 0; i < 4; i++ )
    {
        if ( cf[i] > 0 )
        {
            y0 = scope[i][1];
            y2 = scope[i][3];
            y1 = y0 + y2;
            if ( y0 < ymax && ymin < y1 )
            {
                do
                {
                    flg = 0;
                    for ( j = 0; j < i; j++ )
                    {
                        if ( cf[j] > 0 && i != j )
                        {
                            if ( scope[j][1] < y1 && y0 < scope[j][1] + scope[j][3] )
                            {
                                y1 = scope[j][1];
                                y0 = y1 - y2;
                                flg = 1;
                                break;
                            }
                        }
                    }
                } while ( flg );
                scope[i][1] = y0;
            }
            if ( y0 < ymin )
            {
                ymin = y0;
            }
            if ( ymax < y1 )
            {
                ymax = y1;
            }
        }
    }
}

/*
================
ccChatMsg::OpenChat
================
*/
int ccChatMsg::OpenChat( ccChar *c, char *m )
{
    int ret;

    for ( int i = 0; i < 4; i++ )
    {
        if ( c == chatChar[i] )
        {
            cf[i] = 0;
            break;
        }
    }
    for ( int i = 0; i < 4; i++ )
    {
        if ( cf[i] == 0 )
        {
            strcpy( data[i], m );
            cf[i] = 120;
            cn[i] = ccKanjiStrWidth( m, 0 );
            chatChar[i] = c;
            break;
        }
    }
    ret = -1;
    return ret;
}

/*
================
ccChatMsg::CloseChat
================
*/
void ccChatMsg::CloseChat()
{
    int i;

    for ( i = 0; i < 4; i++ )
    {
        cf[i] = 0;
    }
}

/*
================
ccChatMsg::DrawWindow
================
*/
void ccChatMsg::DrawWindow( int h, int v, int n, int col, int a )
{
    SetSpriteColor( window, col );
    SetSpriteAlpha( window, a );
    window->SetDrawSize( 14.0f, 16.0f );
    window->SetPos( h - 14, v - 8 );
    window->MakePacket( 0, 1 );
    window->SetDrawSize( n, 16.0f );
    window->SetPos( h, v - 8 );
    window->MakePacket( 1, 1 );
    window->SetDrawSize( 14.0f, 16.0f );
    window->SetPos( h + n, v - 8 );
    window->MakePacket( 2, 1 );
    window->SetDrawSize( 14.0f, 16.0f );
    window->SetPos( h - 14, v + 8 );
    window->MakePacket( 8, 1 );
    window->SetDrawSize( n, 16.0f );
    window->SetPos( h, v + 8 );
    window->MakePacket( 9, 1 );
    window->SetDrawSize( 14.0f, 16.0f );
    window->SetPos( h + n, v + 8 );
    window->MakePacket( 10, 1 );
    window->SetDrawSize( 14.0f, 16.0f );
    window->SetPos( h + n / 3, v + 24 );
    window->MakePacket( 7, 1 );
}


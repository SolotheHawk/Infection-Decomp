// NameEntry.cpp -- the name-entry screen of the registration: the character grids, the kanji lists and the
// confirmation of the last, user and character names

#include "source/NameEntry.h"
#include "source/NameCodeTbl.h"
#include "source/entrymsg.h"
#include "source/menuwin.h"
#include "source/namemsg.h"
#include "source/opening.h"
#include "source/sdmng.h"
#include "source/sndSYS.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syspad.h"
#include "system/system.h"

#include <stdio.h>
#include <string.h>

// invented name: stores the player's real name (a ccSaveData member; retail loads the argument before it adds
// the field's offset)
static inline void ccSetPlRealName( ccSaveData *s, char *name )
{
    strcpy( s->plRealName, name );
}

// invented name: a port's volume (retail loads the value before the port)
static inline void ccSetPortVol( int port, unsigned short vol )
{
    ccPortVolSet( port, vol );
}

/*
================
NameEntry_Control::Main
================
*/
int NameEntry_Control::Main()
{
    if ( saveData->newGameFlag )
    {
        return 1;
    }
    ChangeACT();
    switch ( m_MainAct )
    {
    case 0:
        SetStartInfoMsg();
        break;
    case 1:
        PlayStartInfoMsg();
        break;
    case 2:
        SetHira();
        break;
    case 3:
        PlayHira();
        break;
    case 4:
        SetKana();
        break;
    case 5:
        PlayKana();
        break;
    case 6:
        SetEigo();
        break;
    case 7:
        PlayEigo();
        break;
    case 8:
        SetKigou();
        break;
    case 9:
        PlayKigou();
        break;
    case 10:
        SetKanji();
        break;
    case 11:
        PlayKanji();
        break;
    case 12:
        SetNameOne();
        break;
    case 13:
        PlayNameOne();
        break;
    case 14:
        SetNameTwo();
        break;
    case 15:
        PlayNameTwo();
        break;
    case 16:
        SetNameThree();
        break;
    case 17:
        PlayNameThree();
        break;
    case 18:
        SetInfoMsg();
        break;
    case 19:
        PlayInfoMsg();
        break;
    case 20:
        SetSaveData();
        return 1;
    }
    MoveCur();
    NameSelSet();
    if ( !m_ALL_Lock )
    {
        JudgmentProcess();
        SetBufBlock();
        SelName();
    }
    AllTlans();
    DrawCur();
    KanjiDraw();
    DrawWindow();
    if ( m_ChangeFLg )
    {
        m_ChangeFLg = 0;
    }
    if ( m_ExKanjiLock )
    {
        m_ExKanjiLock = 0;
    }
    return 0;
}

/*
================
NameEntry_Control::MoveCur
================
*/
void NameEntry_Control::MoveCur()
{
    m_SW = 0;
    Cur_SW = 0;
    m_XY = 0;
    if ( m_Play_Lock != 1 && m_Move_Lock != 1 && !m_Tlans_Act )
    {
        switch ( m_CurAct )
        {
        case 0:
            NormalMoveCur();
            break;
        case 1:
        case 2:
        case 3:
            MenuMoveCUr();
            break;
        case 4:
            DiaMoveCur();
            break;
        case 5:
            InfoMoveCur();
            break;
        }
        if ( m_KanjiFlg == 1 )
        {
            EXMoveCur( m_XY, Cur_SW );
        }
    }
}

/*
================
NameEntry_Control::NormalMoveCur
================
*/
void NameEntry_Control::NormalMoveCur()
{
    unsigned char PushFlg;
    unsigned char MenuFlg = 0;    // the debug info records it; nothing reads it

    PushFlg = 0;
    if ( CurRepeat( 0x1000 ) )
    {
        m_CurPos.Y--;
        m_XY = -1;
        Cur_SW = 1;
        PushFlg = 1;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x4000 ) )
    {
        m_CurPos.Y++;
        m_XY = 1;
        Cur_SW = 1;
        PushFlg = 1;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x8000 ) )
    {
        m_CurPos.X--;
        Cur_SW = 1;
        m_XY = 2;
        PushFlg = 1;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x2000 ) )
    {
        m_CurPos.X++;
        Cur_SW = 1;
        m_XY = 3;
        PushFlg = 1;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( saveData->assignPADok ) )
    {
        m_SW = 1;
        PushFlg = 1;
        ccSeOn( 4 );
    }
    else if ( CurRepeat( saveData->assignPADcancel ) )
    {
        m_SW = -1;
        PushFlg = 1;
        ccSeOn( 7 );
    }
    if ( PushFlg == 0 && !m_KanjiFlg )
    {
        if ( CurRepeat( 0x800 ) )
        {
            m_CurPos.Y = m_Max.Y;
            m_CurAct = 3;
            ccSeOn( 6 );
        }
    }
    if ( m_CurPos.Y > m_Max.Y && !m_KanjiFlg )
    {
        if ( ( m_Max.X + 1 ) / 3 > m_CurPos.X )
        {
            m_CurAct = 1;
        }
        else if ( ( m_Max.X + 1 ) / 3 * 2 > m_CurPos.X )
        {
            m_CurAct = 2;
        }
        else
        {
            m_CurAct = 3;
        }
        m_TmpCurAct = m_CurAct;
        m_TmpX = m_CurPos.X;
    }
    if ( m_CurPos.Y < m_Min.Y && !m_KanjiFlg )
    {
        if ( ( m_Max.X + 1 ) / 3 > m_CurPos.X )
        {
            m_CurAct = 1;
        }
        else if ( ( m_Max.X + 1 ) / 3 * 2 > m_CurPos.X )
        {
            m_CurAct = 2;
        }
        else
        {
            m_CurAct = 3;
        }
        m_TmpCurAct = m_CurAct;
        m_TmpX = m_CurPos.X;
    }
    if ( m_CurPos.X > m_Max.X )
    {
        m_CurPos.X = m_Min.X;
    }
    if ( m_CurPos.X < m_Min.X )
    {
        m_CurPos.X = m_Max.X;
    }
    if ( m_NowMode < 0 )
    {
        m_NowMode = 4;
    }
    if ( m_NowMode > 4 )
    {
        m_NowMode = 0;
    }
}

/*
================
NameEntry_Control::MenuMoveCUr
================
*/
void NameEntry_Control::MenuMoveCUr()
{
    int n;

    if ( CurRepeat( 0x1000 ) )
    {
        n = m_Max.X / 3 / 2;
        if ( m_TmpCurAct == m_CurAct )
        {
            m_CurPos.X = m_TmpX;
        }
        else
        {
            if ( m_CurAct == 1 )
            {
                m_CurPos.X = n;
            }
            if ( m_CurAct == 2 )
            {
                m_CurPos.X = m_Max.X / 3 + n;
            }
            if ( m_CurAct == 3 )
            {
                m_CurPos.X = n + m_Max.X / 3 * 2;
            }
        }
        m_CurAct = 0;
        m_CurPos.Y = m_Max.Y;
        m_Err = 0;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x4000 ) )
    {
        n = m_Max.X / 3 / 2;
        if ( m_TmpCurAct == m_CurAct )
        {
            m_CurPos.X = m_TmpX;
        }
        else
        {
            if ( m_CurAct == 1 )
            {
                m_CurPos.X = n;
            }
            if ( m_CurAct == 2 )
            {
                m_CurPos.X = m_Max.X / 3 + n;
            }
            if ( m_CurAct == 3 )
            {
                m_CurPos.X = n + m_Max.X / 3 * 2;
            }
        }
        m_CurAct = 0;
        m_CurPos.Y = m_Min.Y;
        m_Err = 0;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x8000 ) )
    {
        m_CurAct--;
        m_Err = 0;
        if ( m_CurAct < 1 )
        {
            m_CurAct = 3;
        }
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x2000 ) )
    {
        m_CurAct++;
        m_Err = 0;
        if ( m_CurAct > 3 )
        {
            m_CurAct = 1;
        }
        ccSeOn( 6 );
    }
    else if ( CurRepeat( 0x800 ) )
    {
        m_Err = 0;
        m_CurAct = 3;
        ccSeOn( 6 );
    }
    else if ( CurRepeat( saveData->assignPADok ) )
    {
        m_SW = 1;
        ccSeOn( 4 );
    }
    else if ( CurRepeat( saveData->assignPADcancel ) )
    {
        m_SW = -1;
        ccSeOn( 7 );
    }
    if ( m_NowMode < 0 )
    {
        m_NowMode = 4;
    }
    if ( m_NowMode > 4 )
    {
        m_NowMode = 0;
    }
}

/*
================
NameEntry_Control::EXMoveCur
================
*/
void NameEntry_Control::EXMoveCur( int key, int Cur_SW )
{
    int Listremit;
    int FLG;
    unsigned char ReFlg;

    ReFlg = 0;
    // a goto, not a loop: retail has none of the nops the compiler puts at a loop's labels
again:
    FLG = CheckSpace();
    if ( FLG )
    {
        switch ( key )
        {
        case -1:
            m_CurPos.Y--;
            ReFlg = 1;
            break;
        case 1:
            m_CurPos.Y++;
            ReFlg = 1;
            break;
        case 2:
            m_CurPos.X--;
            ReFlg = 1;
            if ( m_CurPos.X < m_Min.X )
            {
                m_CurPos.X = m_Max.X;
            }
            break;
        case 3:
            m_CurPos.X++;
            ReFlg = 1;
            if ( m_CurPos.X > m_Max.X )
            {
                m_CurPos.X = m_Min.X;
            }
            break;
        }
    }
    if ( m_CurPos.Y > m_Max.Y )
    {
        m_CurPos.Y = m_Min.Y;
        m_BreakNum = 0;
    }
    if ( m_CurPos.Y < m_Min.Y )
    {
        if ( m_BreakNum > 0 )
        {
            m_BreakNum = 0;
            m_CurPos.Y = 1;
        }
        else
        {
            m_CurPos.Y = m_Max.Y;
            m_BreakNum = m_CurPos.Y - 6;
        }
    }
    Listremit = m_MaxLine - m_BreakNum;
    if ( m_CurPos.Y - m_BreakNum > 5 && Cur_SW == 1 && Listremit > 0 )
    {
        m_BreakNum++;
    }
    if ( m_BreakNum > m_CurPos.Y )
    {
        m_BreakNum--;
    }
    if ( ReFlg )
    {
        ReFlg = 0;
        goto again;
    }
}

/*
================
NameEntry_Control::DiaMoveCur
================
*/
void NameEntry_Control::DiaMoveCur()
{
    if ( CurRepeat( 0x1000 ) )
    {
        m_dialog = 1;
        ccSeOn( 17 );
    }
    else if ( CurRepeat( 0x4000 ) )
    {
        m_dialog = 0;
        ccSeOn( 17 );
    }
    else if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        m_SW = 1;
        ccSeOn( 18 );
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        m_SW = -1;
        ccSeOn( 19 );
    }
}

/*
================
NameEntry_Control::InfoMoveCur
================
*/
void NameEntry_Control::InfoMoveCur()
{
    if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        m_SW = 1;
        ccSeOn( 18 );
    }
}

/*
================
NameEntry_Control::CheckSpace
================
*/
int NameEntry_Control::CheckSpace()
{
    char L_buf[38];
    char cbuf[3];
    int res;

    L_buf = KanjiCodeBlock[m_CurPos.Y];
    cbuf[0] = L_buf[m_CurPos.X * 2];
    cbuf[1] = L_buf[m_CurPos.X * 2 + 1];
    cbuf[2] = 0;
    res = strcmp( cbuf, "" );
    if ( res )
    {
        res = strcmp( cbuf, "@A" );
    }
    if ( res )
    {
        res = strcmp( cbuf, "ct" );
    }
    if ( res )
    {
        res = strcmp( cbuf, "Sp" );
    }
    if ( !res )
    {
        return 1;
    }
    return 0;
}

/*
================
NameEntry_Control::SetSaveData
================
*/
void NameEntry_Control::SetSaveData()
{
    strcpy( saveData->plName, m_EntryGameName );
    ccSetPlRealName( saveData, m_EntryName );
}

/*
================
NameEntry_Control::NameSelSet
================
*/
void NameEntry_Control::NameSelSet()
{
    char *cbuf;

    if ( m_Play_Lock || m_CurAct == 4 )
    {
        return;
    }
    if ( m_TimeCount++ == 30 )
    {
        m_TimeCount = 0;
        m_switch = -m_switch;
    }
    switch ( m_switch )
    {
    case 1:
        cbuf = "_";
        break;
    case -1:
        cbuf = " ";
        break;
    }
    switch ( m_NameAct )
    {
    case 0:
        strcpy( m_TempName, m_MyName );
        break;
    case 1:
        strcpy( m_TempName, m_SurName );
        break;
    case 2:
        strcpy( m_TempName, m_GameName );
        break;
    }
    if ( m_NameNum < m_StrMaxNum )
    {
        m_TempName[m_NameNum] = *cbuf;
    }
}

/*
================
NameEntry_Control::SelName
================
*/
void NameEntry_Control::SelName()
{
    char *cbuf;
    char *mname;

    if ( m_SW == 1 && m_CurAct == 0 )
    {
        if ( m_NowMode != 4 )
        {
            if ( m_MainAct == 11 )
            {
                return;
            }
            if ( m_NameNum < m_StrMaxNum )
            {
                switch ( m_NameAct )
                {
                case 0:
                    mname = m_MyName;
                    break;
                case 1:
                    mname = m_SurName;
                    break;
                case 2:
                    mname = m_GameName;
                    break;
                }
                mname[m_NameNum] = m_cbuf[0];
                m_NameNum++;
            }
        }
        else if ( m_KanjiFlg == 1 )
        {
            switch ( m_NameAct )
            {
            case 0:
                if ( m_NameNum < m_StrMaxNum )
                {
                    m_MyName[m_NameNum * 2] = m_cbuf[0];
                    m_MyName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;
            case 1:
                if ( m_NameNum < m_StrMaxNum )
                {
                    m_SurName[m_NameNum * 2] = m_cbuf[0];
                    m_SurName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;
            case 2:
                if ( m_NameNum < m_StrMaxNum )
                {
                    m_GameName[m_NameNum * 2] = m_cbuf[0];
                    m_GameName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;
            }
        }
        if ( m_NameNum == m_StrMaxNum )
        {
            m_CurPos.Y = m_Max.Y;
            m_CurAct = 3;
        }
    }
    else if ( m_SW == -1 && !m_KanjiFlg && m_CurAct != 4 )
    {
        cbuf = "_";
        switch ( m_NameAct )
        {
        case 0:
            if ( m_NameNum > 0 )
            {
                m_MyName[m_NameNum - 1] = *cbuf;
            }
            break;
        case 1:
            if ( m_NameNum > 0 )
            {
                m_SurName[m_NameNum - 1] = *cbuf;
            }
            break;
        case 2:
            if ( m_NameNum > 0 )
            {
                m_GameName[m_NameNum - 1] = *cbuf;
            }
            break;
        }
        m_NameNum--;
        if ( m_NameNum < 0 )
        {
            m_NameNum = 0;
        }
    }
    if ( m_SW == 1 && m_CurAct == 1 )
    {
        switch ( m_NameAct )
        {
        case 0:
            m_NameNum = 0;
            ccFillBlank( m_MyName, 0, 7 );
            break;
        case 1:
            m_NameNum = 0;
            ccFillBlank( m_SurName, 0, 18 );
            break;
        case 2:
            m_NameNum = 4;
            strcpy( m_GameName, "Kite" );
            ccFillBlank( m_GameName, strlen( "Kite" ), 14 );
            break;
        }
    }
}

/*
================
NameEntry_Control::AllTlans
================
*/
void NameEntry_Control::AllTlans()
{
    int n;

    switch ( m_Tlans_Act )
    {
    case 2:
        m_Transparency = 0;
        m_Tlans_Act = 6;
        m_Move_Lock = 1;
        break;
    case 1:
        m_Tlans_Act = 5;
        m_Move_Lock = 1;
        break;
    case 5:
        if ( m_WinAct == 0 )
        {
            m_Transparency = 128;
            m_Tlans_Act = 3;
        }
        else
        {
            m_Transparency -= m_SubTrans;
        }
        if ( m_Transparency < 0 )
        {
            m_Transparency = 0;
            m_Tlans_Act = 3;
        }
        break;
    case 3:
        m_Tlans_Act = 6;
        break;
    case 6:
        m_Transparency += m_SubTrans;
        if ( m_Transparency > 128 )
        {
            m_Transparency = 128;
            m_Tlans_Act = 4;
        }
        break;
    case 4:
        m_Tlans_Act = 9;
        break;
    case 9:
        m_Move_Lock = 0;
        m_Tlans_Act = 0;
        break;
    }
    switch ( m_WinAct )
    {
    case 0:
        for ( n = 0; n < 4; n++ )
        {
            m_Info[n].SetAlpha( m_Transparency );
        }
        m_Windows->SetAlpha( m_Transparency );
        break;
    case 1:
        for ( n = 0; n < 4; n++ )
        {
            m_Info[n].SetAlpha( m_Transparency );
        }
        m_menu->SetAlpha( m_Transparency );
        m_kanjiName->SetAlpha( m_Transparency );
        m_EnterEnd->SetAlpha( m_Transparency );
        m_KanjiInfo->SetAlpha( m_Transparency );
        for ( n = 0; n < 6; n++ )
        {
            m_NamePrev[n].SetAlpha( m_Transparency );
        }
        if ( m_List )
        {
            for ( n = 0; n < 18; n++ )
            {
                m_List[n].SetAlpha( m_Transparency );
            }
        }
        if ( m_winFlg )
        {
            m_winTrans += m_SubTrans >> 1;
            if ( m_winTrans > 128 )
            {
                m_winTrans = 128;
                m_winFlg = 0;
            }
        }
        else
        {
            m_winTrans -= m_SubTrans >> 1;
            if ( m_winTrans < 0.0f )
            {
                m_winTrans = 0;
                m_winFlg = 1;
            }
        }
        if ( m_Transparency < 128 )
        {
            m_WinWaku->SetAlpha( m_Transparency );
            m_winTrans = 128;
        }
        else
        {
            m_WinWaku->SetAlpha( m_winTrans );
        }
        m_Windows->SetAlpha( m_Transparency );
        break;
    case 2:
        m_menu->SetAlpha( m_Transparency );
        m_kanjiName->SetAlpha( m_Transparency );
        m_EnterEnd->SetAlpha( m_Transparency );
        for ( n = 0; n < 4; n++ )
        {
            m_Info[n].SetAlpha( m_Transparency );
        }
        if ( m_List )
        {
            for ( n = 0; n < 18; n++ )
            {
                m_List[n].SetAlpha( m_Transparency );
            }
        }
        m_Windows->SetAlpha( m_Transparency );
        break;
    case 3:
        m_menu->SetAlpha( m_Transparency );
        m_kanjiName->SetAlpha( m_Transparency );
        m_EnterEnd->SetAlpha( m_Transparency );
        for ( n = 0; n < 4; n++ )
        {
            m_Info[n].SetAlpha( m_Transparency );
            m_NameInfo[n].SetAlpha( m_Transparency );
        }
        for ( n = 0; n < 2; n++ )
        {
            m_RealName[n].SetAlpha( m_Transparency );
        }
        if ( m_List )
        {
            for ( n = 0; n < 18; n++ )
            {
                m_List[n].SetAlpha( m_Transparency );
            }
        }
        m_Windows->SetAlpha( m_Transparency );
        break;
    }
}

/*
================
NameEntry_Control::DrawWindow
================
*/
void NameEntry_Control::DrawWindow()
{
    float hi;
    float wid;
    int x;
    int y;

    m_Windows->SetType( 1 );
    m_WinWaku->SetType( 1 );
    x = 240;
    y = 10;
    wid = 70.0f;
    hi = 16.0f;
    switch ( m_NameAct )
    {
    case 1:
        x = m_NamePrevPos.X - 6;
        y = m_NamePrevPos.Y - 4;
        wid = 200.0f;
        hi = 16.0f;
        break;
    case 2:
        x = m_NamePrevPos.X - 6;
        y = m_NamePrevPos.Y + 41;
        wid = 160.0f;
        hi = 16.0f;
        break;
    }
    switch ( m_WinAct )
    {
    case 0:
        m_Windows->SetPosInt( m_InfoPos.X - 49, m_InfoPos.Y - 14 );
        m_Windows->DispSquare( 25, 2, 0 );
        m_Windows->SetPosInt( m_InfoPos.X + 140, m_InfoPos.Y + 40 );
        m_Windows->DispPageCursol( 0 );
        break;
    case 1:
        m_Windows->SetPosInt( m_NamePrevPos.X - 10, m_NamePrevPos.Y - 14 );
        m_Windows->DispSquare( 15, 4, 0 );
        m_Windows->SetPosInt( m_ListPos.X - 14, m_ListPos.Y - 14 );
        m_Windows->DispSquare( 27, 7, 0 );
        m_Windows->SetPosInt( m_MsgInfoPos.X - 14, m_MsgInfoPos.Y - 14 );
        m_Windows->DispSquare( 27, 2, 0 );
        m_WinWaku->SetSource( 0, 216, 4 );
        m_WinWaku->SetSrcSize( 16, 16 );
        m_WinWaku->SetPosInt( x, y );
        m_WinWaku->SetDrawSize( 16.0f, 16.0f );
        m_WinWaku->MakePacket( 0, 1 );
        m_WinWaku->SetDrawSize( wid, hi );
        m_WinWaku->MakePacket( 4, 1 );
        m_WinWaku->SetDrawSize( 16.0f, 16.0f );
        m_WinWaku->MakePacket( 1, 1 );
        m_WinWaku->SetPosInt( x, y + 16 );
        m_WinWaku->SetDrawSize( 16.0f, 16.0f );
        m_WinWaku->MakePacket( 2, 1 );
        m_WinWaku->SetPosInt( x + 16 + wid, y + 16 );
        m_WinWaku->SetDrawSize( 16.0f, 16.0f );
        m_WinWaku->MakePacket( 3, 1 );
        m_WinWaku->SetPosInt( x, y + 32 );
        m_WinWaku->SetDrawSize( 16.0f, 16.0f );
        m_WinWaku->MakePacket( 6, 1 );
        m_WinWaku->SetDrawSize( wid, hi );
        m_WinWaku->MakePacket( 5, 1 );
        m_WinWaku->SetDrawSize( 16.0f, 16.0f );
        m_WinWaku->MakePacket( 7, 1 );
        m_Face->Draw( m_FacePos.X, m_FacePos.Y, m_Transparency );
        break;
    case 2:
        m_Windows->SetPosInt( m_NamePos.X - 40, m_NamePos.Y - 14 );
        m_Windows->DispSquare( 10, 1, 0 );
        m_Windows->SetPosInt( m_AffPos.X - 14, m_AffPos.Y - 14 );
        m_Windows->DispSquare( 15, 2, 0 );
        m_Windows->SetPosInt( m_AffPos.X + 45, m_AffPos.Y + 60 );
        m_Windows->DispSquare( 6, 2, 0 );
        if ( m_dialog == 0 )
        {
            m_Windows->DispSelectCursol( m_AffPos.X + 45, m_AffPos.Y + 92, 6, 0, m_Transparency, 3 );
        }
        else
        {
            m_Windows->DispSelectCursol( m_AffPos.X + 45, m_AffPos.Y + 72, 6, 1, m_Transparency, 3 );
        }
        break;
    case 3:
        m_Windows->SetPosInt( m_F_AffPos.X - 14, m_F_AffPos.Y - 14 );
        m_Windows->DispSquare( 17, 2, 0 );
        m_Windows->SetPosInt( m_NameInfoPos.X - 14, m_NameInfoPos.Y - 14 );
        m_Windows->DispSquare( 17, 5, 0 );
        m_Windows->SetPosInt( m_F_AffPos.X + 55, m_F_AffPos.Y + 60 );
        m_Windows->DispSquare( 6, 2, 0 );
        if ( m_dialog == 0 )
        {
            m_Windows->DispSelectCursol( m_F_AffPos.X + 55, m_F_AffPos.Y + 92, 6, 0, m_Transparency, 3 );
        }
        else
        {
            m_Windows->DispSelectCursol( m_F_AffPos.X + 55, m_F_AffPos.Y + 72, 6, 1, m_Transparency, 3 );
        }
        break;
    }
    m_WinWaku->SendPacket();
    m_Windows->SendPacket();
    menuWin->Trans();
}

/*
================
NameEntry_Control::KanjiDraw
================
*/
void NameEntry_Control::KanjiDraw()
{
    int n;
    int pointX = 0;
    int pointY = 0;
    char TempList[80];
    char EntEndList[38];
    unsigned char NameFlg = 0;
    unsigned char MenuFlg = 0;    // the debug info records it; nothing reads it
    unsigned char EntEndFlg = 0;
    unsigned char MsgFlg = 0;
    unsigned char AffName = 0;
    int DmyMain;
    ccKanji *mlist;
    static char *MenuBlockE[4] =
    {
        "Default        One Back        Enter\0",
        "#GDefault#W        One Back        Enter\0",
        "Default        #GOne Back#W        Enter\0",
        "Default        One Back        #GEnter#W\0",
    };

    DmyMain = m_MainAct;
    switch ( DmyMain )
    {
    case 12:
    case 14:
    case 16:
        DmyMain = m_TempMainAct;
        break;
    }

    switch ( DmyMain )
    {
    case 3:
        MsgFlg = EntEndFlg = NameFlg = 1;
        if ( ReserveACT == -1 )
        {
            for ( n = 0; n < 18; n++ )
            {
                pointX = n / 6;
                m_List[n].SetPosInt( m_ListPos.X + 20 + pointX * 120,
                                  m_ListPos.Y + m_hi * pointY );
                if ( n == m_NO )
                {
                    strcpy( TempList, *m_Blockbuf );
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + ( m_CurPos.X % 5 ) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else
                {
                    strcpy( TempList, HiraBlock[n] );
                }
                m_List[n].Disp( TempList, -1, 1.0f, 1.0f );
                if ( ++pointY > 5 )
                {
                    pointY = 0;
                }
            }
        }
        else
        {
            for ( n = 0; n < 18; n++ )
            {
                pointX = n / 6;
                m_DamyList[n].SetPosInt( m_ListPos.X + 20 + pointX * 120,
                                      m_ListPos.Y + m_hi * pointY );
                if ( n == m_NO )
                {
                    strcpy( TempList, *m_Blockbuf );
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + ( m_CurPos.X % 5 ) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else
                {
                    strcpy( TempList, HiraBlock[n] );
                }
                m_DamyList[n].Disp( TempList, -1, 1.0f, 1.0f );
                if ( ++pointY > 5 )
                {
                    pointY = 0;
                }
            }
        }
        break;

    case 5:
        MsgFlg = EntEndFlg = NameFlg = 1;
        if ( ReserveACT == -1 )
        {
            for ( n = 0; n < 18; n++ )
            {
                pointX = n / 6;
                m_List[n].SetPosInt( m_ListPos.X + 20 + pointX * 120,
                                  m_ListPos.Y + m_hi * pointY );
                if ( n == m_NO )
                {
                    strcpy( TempList, *m_Blockbuf );
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + ( m_CurPos.X % 5 ) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else
                {
                    strcpy( TempList, KanaBlock[n] );
                }
                m_List[n].Disp( TempList, -1, 1.0f, 1.0f );
                if ( ++pointY > 5 )
                {
                    pointY = 0;
                }
            }
        }
        else
        {
            for ( n = 0; n < 18; n++ )
            {
                pointX = n / 6;
                m_DamyList[n].SetPosInt( m_ListPos.X + 20 + pointX * 120,
                                      m_ListPos.Y + m_hi * pointY );
                if ( n == m_NO )
                {
                    strcpy( TempList, *m_Blockbuf );
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + ( m_CurPos.X % 5 ) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else
                {
                    strcpy( TempList, KanaBlock[n] );
                }
                m_DamyList[n].Disp( TempList, -1, 1.0f, 1.0f );
                if ( ++pointY > 5 )
                {
                    pointY = 0;
                }
            }
        }
        break;

    case 7:
        MsgFlg = EntEndFlg = NameFlg = 1;
        if ( ReserveACT == -1 )
        {
            mlist = m_List;
        }
        else
        {
            mlist = m_DamyList;
        }
        for ( n = 0; n < 18; n++ )
        {
            pointY = n / 3;
            mlist[n].SetPosInt( m_ListPos.X + 18 + pointX * 120,
                             m_ListPos.Y - 4 + m_hi * pointY );
            if ( n == m_NO )
            {
                strcpy( TempList, *m_Blockbuf );
                m_DispCurPos.X = ( m_CurPos.X % 5 ) * 24
                                 + ( m_ListPos.X - 6 + pointX * 120 );
                m_DispCurPos.Y = m_ListPos.Y - 14 + m_hi * pointY;
            }
            else
            {
                strcpy( TempList, EigoBlock[n] );
            }
            mlist[n].Disp( TempList, -1, 1.0f, 1.0f );
            if ( ++pointX > 2 )
            {
                pointX = 0;
            }
        }
        break;

    case 9:
        MsgFlg = EntEndFlg = NameFlg = 1;
        if ( ReserveACT == -1 )
        {
            for ( n = 0; n < 15; n++ )
            {
                pointY = n / 3;
                m_List[n].SetPosInt( m_ListPos.X + 50 + pointX * 100,
                                  m_ListPos.Y + m_hi * pointY );
                if ( n == m_NO )
                {
                    strcpy( TempList, *m_Blockbuf );
                    m_DispCurPos.X = m_ListPos.X + 30 + pointX * 100 + ( m_CurPos.X % 5 ) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else
                {
                    strcpy( TempList, KigouBlock[n] );
                }
                m_List[n].Disp( TempList, -1, 1.0f, 1.0f );
                if ( ++pointX > 2 )
                {
                    pointX = 0;
                }
            }
        }
        else
        {
            for ( n = 0; n < 15; n++ )
            {
                pointY = n / 3;
                m_DamyList[n].SetPosInt( m_ListPos.X + 50 + pointX * 100,
                                      m_ListPos.Y + m_hi * pointY );
                if ( n == m_NO )
                {
                    strcpy( TempList, *m_Blockbuf );
                    m_DispCurPos.X = m_ListPos.X + 30 + pointX * 100 + ( m_CurPos.X % 5 ) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else
                {
                    strcpy( TempList, KigouBlock[n] );
                }
                m_DamyList[n].Disp( TempList, -1, 1.0f, 1.0f );
                if ( ++pointX > 2 )
                {
                    pointX = 0;
                }
            }
        }
        break;

    case 11:
        if ( !m_KanjiFlg )
        {
            MsgFlg = EntEndFlg = NameFlg = 1;
            if ( ReserveACT == -1 )
            {
                for ( n = 0; n < 10; n++ )
                {
                    pointX = n / 5;
                    m_List[n].SetPosInt( m_ListPos.X + 80 + pointX * 120,
                                      m_ListPos.Y + m_hi * pointY );
                    if ( n == m_NO )
                    {
                        strcpy( TempList, *m_Blockbuf );
                        m_DispCurPos.X = m_ListPos.X + 60 + pointX * 120 + ( m_CurPos.X % 5 ) * 20;
                        m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                    }
                    else
                    {
                        strcpy( TempList, KanjiBlock[n] );
                    }
                    m_List[n].Disp( TempList, -1, 1.0f, 1.0f );
                    if ( ++pointY > 4 )
                    {
                        pointY = 0;
                    }
                }
            }
            else
            {
                for ( n = 0; n < 10; n++ )
                {
                    pointX = n / 5;
                    m_DamyList[n].SetPosInt( m_ListPos.X + 80 + pointX * 120,
                                          m_ListPos.Y + m_hi * pointY );
                    if ( n == m_NO )
                    {
                        strcpy( TempList, *m_Blockbuf );
                        m_DispCurPos.X = m_ListPos.X + 60 + pointX * 120 + ( m_CurPos.X % 5 ) * 20;
                        m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                    }
                    else
                    {
                        strcpy( TempList, KanjiBlock[n] );
                    }
                    m_DamyList[n].Disp( TempList, -1, 1.0f, 1.0f );
                    if ( ++pointY > 4 )
                    {
                        pointY = 0;
                    }
                }
            }
            m_KanjiInfo->SetPosInt( m_KanjiInfoPos.X, m_KanjiInfoPos.Y );
            m_KanjiInfo->Disp( STR_WARNING, -1, 1.0f, 1.0f );
        }
        else
        {
            NameFlg = 1;
            EntEndFlg = 0;
            MsgFlg = NameFlg;
            for ( n = 0; n < 6; n++ )
            {
                if ( m_MaxLine <= n + m_BreakNum )
                {
                    break;
                }
                if ( m_ListNum[n + m_BreakNum] == -1 )
                {
                    m_KanjiList[n].SetPosInt( m_ListPos.X,
                                           m_ListPos.Y + m_hi * n );
                    if ( m_NO == n + m_BreakNum )
                    {
                        strcpy( TempList, *m_Blockbuf_L );
                        m_DispCurPos.X = m_ListPos.X + m_CurPos.X * 20;
                        m_DispCurPos.Y = m_ListPos.Y + m_hi * n - 10;
                    }
                    else
                    {
                        strcpy( TempList, KanjiCodeBlock[n + m_BreakNum] );
                    }
                    m_KanjiList[n].Disp( TempList, -1, 1.0f, 1.0f );
                }
                else
                {
                    m_KanjiList[n].SetPosInt( m_ListPos.X,
                                           m_ListPos.Y + m_hi * n );
                    strcpy( TempList, KanjiList[m_ListNum[n + m_BreakNum]] );
                    m_KanjiList[n].Disp( TempList, -1, 1.0f, 1.0f );
                }
            }
        }
        break;

    case 13:
        m_Info->SetPosInt( m_InfoPos.X - 35, m_InfoPos.Y + 7 );
        m_Info->Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                      -1, 1.0f, 1.0f );
        break;

    case 15:
        m_Info[0].SetPosInt( m_InfoPos.X - 21, m_InfoPos.Y );
        m_Info[0].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                        -1, 1.0f, 1.0f );
        m_Info[1].SetPosInt( m_InfoPos.X - 21, m_InfoPos.Y + 20 );
        m_Info[1].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 1 ),
                        -1, 1.0f, 1.0f );
        break;

    case 17:
        AffName = 1;
        m_NameInfo[0].SetPosInt( m_NameInfoPos.X, m_NameInfoPos.Y );
        m_NameInfo[0].Disp( STR_ENTRY_NAME, -1, 1.0f, 1.0f );
        m_NameInfo[1].SetPosInt( m_NameInfoPos.X, m_NameInfoPos.Y + 50 );
        m_NameInfo[1].Disp( STR_ENTRY_GAME_NAME, -1, 1.0f, 1.0f );
        m_Info[0].SetPosInt( m_F_AffPos.X, m_F_AffPos.Y );
        m_Info[0].Disp( ccKanjiStrSeparate( STR_AFFIRMATION2, 0 ), -1,
                        1.0f, 1.0f );
        m_Info[1].SetPosInt( m_F_AffPos.X, m_F_AffPos.Y + 20 );
        m_Info[1].Disp( ccKanjiStrSeparate( STR_AFFIRMATION2, 1 ), -1,
                        1.0f, 1.0f );
        m_Info[2].SetPosInt( m_F_AffPos.X + 80, m_F_AffPos.Y + 70 );
        m_Info[2].Disp( STR_YES_J, -1, 1.0f, 1.0f );
        m_Info[3].SetPosInt( m_F_AffPos.X + 80, m_F_AffPos.Y + 90 );
        m_Info[3].Disp( STR_NO_J, -1, 1.0f, 1.0f );
        break;

    case 1:
    case 19:
        switch ( m_InfoCount )
        {
        case 0:
            m_Info[0].SetPosInt( m_InfoPos.X + 18, m_InfoPos.Y );
            m_Info[0].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                            -1, 1.0f, 1.0f );
            m_Info[1].SetPosInt( m_InfoPos.X + 26, m_InfoPos.Y + 20 );
            m_Info[1].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 1 ),
                            -1, 1.0f, 1.0f );
            break;
        case 1:
            m_Info[0].SetPosInt( m_InfoPos.X + 4, m_InfoPos.Y );
            m_Info[0].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                            -1, 1.0f, 1.0f );
            m_Info[1].SetPosInt( m_InfoPos.X + 56, m_InfoPos.Y + 20 );
            m_Info[1].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 1 ),
                            -1, 1.0f, 1.0f );
            break;
        case 2:
            m_Info->SetPosInt( m_InfoPos.X - 10, m_InfoPos.Y + 10 );
            m_Info->Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                          -1, 1.0f, 1.0f );
            break;
        case 3:
            m_Info[0].SetPosInt( m_InfoPos.X + 12, m_InfoPos.Y );
            m_Info[0].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                            -1, 1.0f, 1.0f );
            m_Info[1].SetPosInt( m_InfoPos.X - 18, m_InfoPos.Y + 20 );
            m_Info[1].Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 1 ),
                            -1, 1.0f, 1.0f );
            break;
        case 4:
            m_Info->SetPosInt( m_InfoPos.X + 10, m_InfoPos.Y + 10 );
            m_Info->Disp( ccKanjiStrSeparate( InfoMsg[m_InfoCount], 0 ),
                          -1, 1.0f, 1.0f );
            break;
        }
        break;
    }

    if ( EntEndFlg )
    {
        strcpy( EntEndList, MenuBlockE[m_CurAct] );
        m_EnterEnd->SetPosInt( m_EnterEndPos.X, m_EnterEndPos.Y );
        m_EnterEnd->Disp( EntEndList, -1, 1.0f, 1.0f );
        switch ( m_CurAct )
        {
        case 1:
            m_DispCurPos.X = m_EnterEndPos.X - 26;
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
            break;
        case 2:
            m_DispCurPos.X = m_EnterEndPos.X + 82;
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
            break;
        case 3:
            m_DispCurPos.X = m_EnterEndPos.X + 200;
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
            break;
        }
    }

    if ( MsgFlg )
    {
        if ( m_Err )
        {
            m_Info[0].SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y );
            m_Info[1].SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y + 20 );
            switch ( m_Err )
            {
            case 1:
                m_Info[0].Disp( ccKanjiStrSeparate( StrMsg[3], 0 ), -1,
                                1.0f, 1.0f );
                break;
            case 2:
                m_Info[0].Disp( ccKanjiStrSeparate( StrMsg[3], 1 ), -1,
                                1.0f, 1.0f );
                break;
            case 3:
                m_Info[0].Disp( ccKanjiStrSeparate( StrMsg[3], 2 ), -1,
                                1.0f, 1.0f );
                m_Info[1].Disp( ccKanjiStrSeparate( StrMsg[3], 3 ), -1,
                                1.0f, 1.0f );
                break;
            }
        }
        else
        {
            switch ( m_CurAct )
            {
            case 1:
                m_Info->SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y );
                m_Info->Disp( ResetMsg[m_NameAct], -1, 1.0f, 1.0f );
                break;
            case 2:
                m_Info->SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y );
                m_Info->Disp( STR_ALLNAME_RESET, -1, 1.0f, 1.0f );
                break;
            case 3:
                m_Info->SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y );
                m_Info->Disp( STR_ENTER2, -1, 1.0f, 1.0f );
                break;
            default:
                m_Info[0].SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y );
                m_Info[0].Disp( ccKanjiStrSeparate( StrMsg[m_NameAct], 0 ),
                                -1, 1.0f, 1.0f );
                m_Info[1].SetPosInt( m_MsgInfoPos.X + 7, m_MsgInfoPos.Y + 20 );
                m_Info[1].Disp( ccKanjiStrSeparate( StrMsg[m_NameAct], 1 ),
                                -1, 1.0f, 1.0f );
                break;
            }
        }
    }

    if ( AffName )
    {
        switch ( m_NameAct )
        {
        case 0:
            break;
        case 1:
            break;
        case 2:
            m_RealName[0].SetPosInt( m_NameInfoPos.X, m_NameInfoPos.Y + 20 );
            m_RealName[0].Disp( m_EntryName, -1, 1.0f, 1.0f );
            m_RealName[1].SetPosInt( m_NameInfoPos.X, m_NameInfoPos.Y + 70 );
            m_RealName[1].Disp( m_EntryGameName, -1, 1.0f, 1.0f );
            break;
        }
    }

    if ( NameFlg )
    {
        m_NamePrev[1].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y );
        m_NamePrev[1].Disp(
            ccKanjiStrSeparate( NameInfoBlock[m_NameAct], 1 ), -1, 1.0f,
            1.0f );
        m_NamePrev[2].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 45 );
        m_NamePrev[2].Disp(
            ccKanjiStrSeparate( NameInfoBlock[m_NameAct], 2 ), -1, 1.0f,
            1.0f );
        switch ( m_NameAct )
        {
        case 0:
            m_NamePrev[4].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 20 );
            m_NamePrev[4].Disp( m_SurName, -1, 1.0f, 1.0f );
            m_NamePrev[5].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 60 );
            m_NamePrev[5].Disp( m_GameName, -1, 1.0f, 1.0f );
            break;
        case 1:
            m_NamePrev[4].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 20 );
            m_NamePrev[4].Disp( m_TempName, -1, 1.0f, 1.0f );
            m_NamePrev[5].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 60 );
            m_NamePrev[5].Disp( m_GameName, -1, 1.0f, 1.0f );
            break;
        case 2:
            m_NamePrev[4].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 20 );
            m_NamePrev[4].Disp( m_SurName, -1, 1.0f, 1.0f );
            m_NamePrev[5].SetPosInt( m_NamePrevPos.X, m_NamePrevPos.Y + 60 );
            m_NamePrev[5].Disp( m_TempName, -1, 1.0f, 1.0f );
            break;
        }
    }
}

/*
================
NameEntry_Control::DrawCur
================
*/
#ifdef NON_MATCHING // 00418860 DrawCur__17NameEntry_ControlFv OPEN: 2 of 61 words, register: a0 for a2 before fptosi (exact with a config/helper-regs.tsv row)
void NameEntry_Control::DrawCur()
{
    if ( m_WinAct == 1 )
    {
        if ( !m_KanjiFlg )
        {
            m_DispCurPos.X += 20.0f;
            m_DispCurPos.Y += 20.0f;
        }
        else
        {
            m_DispCurPos.Y += 20.0f;
        }
        if ( m_Transparency )
        {
            m_Windows->DispSelectCursol( m_DispCurPos.X, m_DispCurPos.Y, 1, 1, m_Transparency, 1 );
            m_Windows->SendPacket();
        }
    }
}
#endif

/*
================
NameEntry_Control::JudgmentProcess
================
*/
void NameEntry_Control::JudgmentProcess()
{
    int num;
    char TempName[20];
    int ErrFlg;

    ErrFlg = 0;
    switch ( m_CurAct )
    {
    case 2:
        if ( m_SW == 1 )
        {
            switch ( m_NameAct )
            {
            case 0:
                m_Err = 2;
                break;
            case 1:
                m_Err = 2;
                break;
            case 2:
                m_TempMainAct = m_MainAct;
                m_TmpWinAct = m_WinAct;
                m_TmpNowMode = m_NowMode;
                m_SW = 0;
                strcpy( m_TempName, m_SurName );
                if ( !m_Play_Lock )
                {
                    m_Tlans_Act = 3;
                    m_Play_Lock = 2;
                }
                break;
            }
        }
        break;
    case 3:
        if ( m_SW == 1 )
        {
            if ( m_NameNum > 0 )
            {
                switch ( m_NameAct )
                {
                case 1:
                    num = NameLen( m_SurName );
                    strncpy( TempName, m_SurName, num );
                    break;
                case 2:
                    num = NameLen( m_GameName );
                    strncpy( TempName, m_GameName, num );
                    break;
                }
                TempName[num] = 0;
                ErrFlg = CheckName( &TempName, m_NameAct );
                if ( ErrFlg == 2 )
                {
                    ErrFlg = 0;
                    m_Err = 1;
                }
                else if ( ErrFlg != 1 )
                {
                    m_TempMainAct = m_MainAct;
                    m_TmpWinAct = m_WinAct;
                    m_TmpNowMode = m_NowMode;
                    m_SW = 0;
                    if ( !m_Play_Lock )
                    {
                        if ( m_NameAct == 2 )
                        {
                            m_Tlans_Act = 1;
                        }
                        else
                        {
                            m_Tlans_Act = 3;
                        }
                        m_Play_Lock = 1;
                    }
                }
            }
            else
            {
                m_Err = 1;
            }
        }
        break;
    }
    if ( ErrFlg )
    {
        m_Err = 3;
    }
    if ( m_Play_Lock == 1 && m_Tlans_Act == 3 )
    {
        if ( m_Q_Act == 0 )
        {
            m_MainAct = 12;
        }
        if ( m_Q_Act == 1 )
        {
            m_MainAct = 14;
        }
        if ( m_Q_Act == 2 )
        {
            m_MainAct = 16;
        }
        m_Play_Lock = 0;
    }
    if ( m_Play_Lock == 2 && m_Tlans_Act == 3 )
    {
        if ( m_Q_Act == 2 )
        {
            m_NameAct = 1;
            m_Q_Act = 1;
            m_StrMaxNum = 18;
            m_Windows->InitCursol( 0 );
            m_CurAct = 0;
            InitCurXY( m_CurPos );
            m_NameNum = NameLen( m_SurName );
            m_MainAct = m_TempMainAct;
            m_WinAct = m_TmpWinAct;
            m_NowMode = m_TmpNowMode;
        }
        switch ( m_NowMode )
        {
        case 0:
            SetHira();
            break;
        case 1:
            SetKana();
            break;
        case 2:
            SetEigo();
            break;
        case 3:
            SetKigou();
            break;
        case 4:
            SetKanji();
            break;
        }
        m_Play_Lock = 0;
    }
}

/*
================
NameEntry_Control::CheckName
================
*/
int NameEntry_Control::CheckName( char (*TmpName)[20], int NameAct )
{
    char *List[21] = {
        "mia", "orca", "marlo", "sanjuro", "nukeusagimaru", "balmung", "moonstone",
        "piros", "wiseman", "elk", "natsume", "rachel", "gardenia", "terajimaryoko",
        "blackrose", "mistral", "helba", "lios", "bandai@uchiyamada", "linda", "tartarga",
    };
    int n;
    int i;
    char name[20];
    char J_buf[20];

    strcpy( J_buf, *TmpName );
    strlwr( J_buf );
    name[0] = '\0';
    i = 0;
    for ( n = 0; n < sizeof( J_buf ) - 1; n++ )
    {
        if ( J_buf[n] == '\0' )
        {
            break;
        }
        if ( J_buf[n] != ' ' )
        {
            name[i++] = J_buf[n];
        }
    }
    name[i] = '\0';
    if ( name[0] == '\0' )
    {
        return 2;
    }
    if ( NameAct == 2 )
    {
        for ( n = 0; n < 21; n++ )
        {
            if ( strcmp( name, List[n] ) == 0 )
            {
                return 1;
            }
        }
    }
    return 0;
}

/*
================
NameEntry_Control::SetBufBlock
================
*/
void NameEntry_Control::SetBufBlock()
{
    switch ( m_MainAct )
    {
    case 3:
        m_NO = m_CurPos.X / 5 + ( m_CurPos.Y + m_CurPos.X / 5 * 5 );
        *m_Blockbuf = HiraBlock[m_NO];
        if ( m_CurAct == 0 )
        {
            CutInBlock( *m_Blockbuf, m_CurPos.X % 5 );
        }
        break;
    case 5:
        m_NO = m_CurPos.X / 5 + ( m_CurPos.Y + m_CurPos.X / 5 * 5 );
        *m_Blockbuf = KanaBlock[m_NO];
        if ( m_CurAct == 0 )
        {
            CutInBlock( *m_Blockbuf, m_CurPos.X % 5 );
        }
        break;
    case 7:
        m_NO = m_CurPos.X / 5 + m_CurPos.Y * 3;
        *m_Blockbuf = EigoBlock[m_NO];
        if ( m_CurAct == 0 )
        {
            CutInBlock( *m_Blockbuf, m_CurPos.X % 5 );
        }
        break;
    case 9:
        m_NO = m_CurPos.X / 5 + m_CurPos.Y * 3;
        *m_Blockbuf = KigouBlock[m_NO];
        if ( m_CurAct == 0 )
        {
            CutInBlock( *m_Blockbuf, m_CurPos.X % 5 );
        }
        break;
    case 11:
        if ( !m_KanjiFlg )
        {
            m_NO = m_CurPos.Y + m_CurPos.X / 5 * 5;
            *m_Blockbuf = KanjiBlock[m_NO];
            if ( m_CurAct == 0 )
            {
                CutInBlock( *m_Blockbuf, m_CurPos.X % 5 );
            }
        }
        else
        {
            m_NO = m_CurPos.Y;
            *m_Blockbuf_L = KanjiCodeBlock[m_NO];
            if ( m_CurAct == 0 )
            {
                CutInBlock( *m_Blockbuf_L, m_CurPos.X );
            }
        }
        break;
    }
}

/*
================
NameEntry_Control::CutInBlock
================
*/
void NameEntry_Control::CutInBlock( char *cblk, int point )
{
    int n;
    int res;
    char cbuf[3];
    char set[3] = "";
    char *torken;
    char dummy[38];
    char bufBlock[38];

    strcpy( set, "#G" );
    strcpy( dummy, cblk );
    for ( n = point * 2; n < m_dat->Wid; n += 2 )
    {
        dummy[n] = 0;
        dummy[n + 1] = 0;
    }
    torken = &cblk[point * 2];
    cbuf[0] = torken[0];
    cbuf[1] = torken[1];
    cbuf[2] = 0;
    strcpy( m_cbuf, cbuf );
    res = strcmp( cbuf, "\x81\x40" );
    if ( m_dat->NullFlg )
    {
        if ( !res )
        {
            strcpy( cbuf, "\x81\xa1" );
        }
        if ( !res && m_dat->ResetFlg && m_SW == 1 )
        {
            m_SW = 0;
        }
    }
    else if ( !res )
    {
        m_SW = 0;
    }
    torken += 2;
    strcpy( bufBlock, torken );
    sprintf( cblk, "%s%s%s#W%s", dummy, set, cbuf, bufBlock );
}

/*
================
NameEntry_Control::NameEntry_Control
================
*/
NameEntry_Control::NameEntry_Control()
{
    Init();
}

/*
================
NameEntry_Control::~NameEntry_Control
================
*/
NameEntry_Control::~NameEntry_Control()
{
    Delete();
}

/*
================
NameEntry_Control::Init
================
*/
#ifdef NON_MATCHING // 004195b0 Init__17NameEntry_ControlFv OPEN: 12 of 761 words, referent: hdSynPortVol is declared [4] in sndSYS.h, so it is read gp-relative where retail reads it absolutely
void NameEntry_Control::Init()
{
    int n;

    m_hi = 20;
    m_NO = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
    m_RepeatCount = 30;
    m_NowMode = 2;
    m_NameAct = 1;
    m_Q_Act = 1;
    m_StrMaxNum = 18;
    m_WinAct = 0;
    m_CurAct = 5;
    m_ChangeFLg = 1;
    m_winFlg = 1;
    m_List = 0;
    m_NameNum = 0;
    m_dialog = 0;
    m_InfoCount = 0;
    m_Play_Lock = 0;
    m_ALL_Lock = 1;
    m_Move_Lock = 0;
    m_Err = 0;
    m_TimeCount = 0;
    m_switch = 1;
    SetALLPos();
    strcpy( m_MyName, "\0" );
    strcpy( m_SurName, "\0" );
    strcpy( m_GameName, "\0" );
    strcpy( m_TempName, "\0" );
    strcpy( m_TrueName, "\0" );
    strcpy( m_TrueGameName, "\0" );
    ccFillBlank( m_MyName, 0, 7 );
    ccFillBlank( m_SurName, 0, 18 );
    strcpy( m_GameName, "Kite" );
    ccFillBlank( m_GameName, strlen( "Kite" ), 14 );
    m_NowMode = 2;
    m_NameNum = NameLen( m_SurName );
    m_KanjiLayer = new ccLayer( 131, 0 );
    m_MainAct = 0;
    ReserveACT = -1;
    m_menu = new ccKanji;
    m_menu->SetLayer( m_KanjiLayer );
    SetSpriteColor( m_menu, 7 );
    m_kanjiName = new ccKanji;
    m_kanjiName->SetLayer( m_KanjiLayer );
    SetSpriteColor( m_kanjiName, 7 );
    m_kanjiName->SetKt( 3 );
    m_EnterEnd = new ccKanji;
    m_EnterEnd->SetLayer( m_KanjiLayer );
    SetSpriteColor( m_EnterEnd, 7 );
    m_KanjiInfo = new ccKanji;
    m_KanjiInfo->SetLayer( m_KanjiLayer );
    SetSpriteColor( m_KanjiInfo, 18 );
    m_KanjiInfo->ctrl &= ~0x10;
    m_Blockbuf = new char[1][14];
    *m_Blockbuf = HiraBlock[m_NO];
    m_Blockbuf_L = new char[1][38];
    m_KanjiAct = 0;
    m_KanjiFlg = 0;
    SearchPoint();
    m_RealName = new ccKanji[2];
    for ( n = 0; n < 2; n++ )
    {
        m_RealName[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_RealName[n], 7 );
        m_RealName[n].SetKt( 3 );
    }
    m_KanjiList = new ccKanji[6];
    m_BreakNum = 0;
    for ( n = 0; n < 6; n++ )
    {
        m_KanjiList[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_KanjiList[n], 7 );
        m_KanjiList[n].SetKt( 3 );
    }
    m_RemitLine = 6;
    m_dat = new ExtCutInData;
    m_dat->Wid = 14;
    m_dat->NullFlg = 1;
    m_dat->ResetFlg = 0;
    ccInitMenuWindow( m_KanjiLayer );
    m_Windows = new ccMenuWindow;
    m_Windows->SetPrim( 300, 0 );
    m_Windows->SetLayer( m_KanjiLayer );
    m_Windows->SetType( 1 );
    m_Windows->InitCursol( 0 );
    m_WinWaku = new ccMenuWindow;
    m_WinWaku->SetPrim( 300, 0 );
    m_WinWaku->SetLayer( m_KanjiLayer );
    m_WinWaku->SetType( 1 );
    m_Face = new ccFacePanel( m_KanjiLayer );
    m_Info = new ccKanji[4];
    m_NameInfo = new ccKanji[4];
    for ( n = 0; n < 4; n++ )
    {
        m_Info[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_Info[n], 7 );
        m_Info[n].SetKt( 2 );
        m_NameInfo[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_NameInfo[n], 7 );
        m_NameInfo[n].SetKt( 2 );
    }
    m_List = new ccKanji[18];
    m_DamyList = new ccKanji[18];
    for ( n = 0; n < 18; n++ )
    {
        m_List[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_List[n], 7 );
        m_List[n].SetKt( 3 );
        m_DamyList[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_DamyList[n], 7 );
        m_DamyList[n].SetKt( 3 );
    }
    m_NamePrev = new ccKanji[6];
    for ( n = 0; n < 6; n++ )
    {
        m_NamePrev[n].SetLayer( m_KanjiLayer );
        SetSpriteColor( &m_NamePrev[n], 7 );
        if ( n > 2 )
        {
            m_NamePrev[n].SetKt( 3 );
        }
    }
    m_Tlans_Act = 2;
    m_Transparency = 128;
    m_SubTrans = 10;
    m_winTrans = 128;
    ccSetPortVol( 0, hdSynPortVol[0] );
}
#endif

/*
================
NameEntry_Control::Delete
================
*/
void NameEntry_Control::Delete()
{
    ccDelMenuWindow();
    delete[] m_KanjiList;
    delete m_KanjiLayer;
    delete m_menu;
    delete[] m_Blockbuf;
    delete[] m_Blockbuf_L;
    delete[] m_KanjiCordNum;
    delete[] m_List;
    delete[] m_DamyList;
    delete m_dat;
    delete m_EnterEnd;
    delete[] m_NameInfo;
    delete[] m_Info;
    delete m_kanjiName;
    delete m_Windows;
    delete m_WinWaku;
    delete m_Face;
    delete[] m_ListNum;
    delete[] m_RealName;
    delete[] m_NamePrev;
    delete m_KanjiInfo;
}

/*
================
NameEntry_Control::SetALLPos
================
*/
void NameEntry_Control::SetALLPos()
{
    InitCurXY( m_NamePos );
    InitCurXY( m_ModePos );
    InitCurXY( m_CurPos );
    InitCurXY( m_ListPos );
    InitCurXY( m_EnterEndPos );
    m_InfoPos.X = 120;
    m_InfoPos.Y = 170;
    m_ListPos.X = 70;
    m_ListPos.Y = 145;
    m_MsgInfoPos.X = 70;
    m_MsgInfoPos.Y = 315;
    m_NamePos.X = 212;
    m_NamePos.Y = 90;
    m_ModePos.X = 77;
    m_ModePos.Y = 117;
    m_EnterEndPos.X = 124;
    m_EnterEndPos.Y = 270;
    m_DispCurPos.X = 0;
    m_DispCurPos.Y = 0;
    m_AffPos.X = 150;
    m_AffPos.Y = 150;
    m_F_AffPos.X = 150;
    m_F_AffPos.Y = 200;
    m_NameInfoPos.X = 150;
    m_NameInfoPos.Y = 50;
    m_NamePrevPos.X = 234;
    m_NamePrevPos.Y = 24;
    m_KanjiInfoPos.X = 185;
    m_KanjiInfoPos.Y = 250;
    m_FacePos.X = 50;
    m_FacePos.Y = 14;
}

/*
================
NameEntry_Control::SearchPoint
================
*/
void NameEntry_Control::SearchPoint()
{
    m_ListNum = 0;
    m_KanjiCordNum = 0;
}

/*
================
NameEntry_Control::InitCurXY
================
*/
void NameEntry_Control::InitCurXY( CUR_XY &xypos )
{
    xypos.X = 0;
    xypos.Y = 0;
}

/*
================
NameEntry_Control::ChangeACT
================
*/
void NameEntry_Control::ChangeACT()
{
    if ( ReserveACT != -1 )
    {
        m_MainAct = ReserveACT;
        ReserveACT = -1;
        m_ChangeFLg = 1;
        m_dat->ResetFlg = 0;
        m_CurPos.Y = 0;
        m_CurPos.X = 0;
        m_CurAct = 0;
        m_ALL_Lock = 0;
    }
}

/*
================
NameEntry_Control::CurRepeat
================
*/
unsigned char NameEntry_Control::CurRepeat( unsigned int key )
{
    if ( ccSys->pad[0].push & key )
    {
        m_Pushflg = 1;
        return 1;
    }
    if ( ccSys->pad[0].unpush & key )
    {
        m_RepeatCount = 30;
        m_Pushflg = 0;
        return 0;
    }
    if ( ccSys->pad[0].repeat & key )
    {
        m_Pushcnt++;
        if ( m_Pushcnt == m_RepeatCount )
        {
            m_RepeatCount = 9;
            m_Pushcnt = 2;
            return 1;
        }
    }
    return 0;
}

/*
================
NameEntry_Control::SetNameOne
================
*/
void NameEntry_Control::SetNameOne()
{
    int num;

    m_dialog = 0;
    strcpy( m_MyName, "\0" );
    strncpy( m_MyName, m_TempName, m_NameNum );
    num = NameLen( m_MyName );
    strcpy( m_TrueName, m_MyName );
    m_InfoCount++;
    m_Windows->InitCursol( 0 );
    m_CurAct = 0;
    m_CurPos.X = 0;
    m_CurPos.Y = 0;
    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_NameNum = NameLen( m_SurName );
    m_NameAct = 1;
    m_Q_Act = 1;
    m_NowMode = m_TmpNowMode;
    m_InfoCount = 2;
    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    switch ( m_NowMode )
    {
    case 0:
        SetHira();
        break;
    case 1:
        SetKana();
        break;
    case 2:
        SetEigo();
        break;
    case 3:
        SetKigou();
        break;
    case 4:
        SetKanji();
        break;
    }
}

/*
================
NameEntry_Control::PlayNameOne
================
*/
void NameEntry_Control::PlayNameOne()
{
    int num;

    strcpy( m_MyName, "\0" );
    strncpy( m_MyName, m_TempName, m_NameNum );
    num = NameLen( m_MyName );
    strcpy( m_TrueName, m_MyName );
    m_InfoCount++;
    m_Windows->InitCursol( 0 );
    m_CurAct = 0;
    m_CurPos.X = 0;
    m_CurPos.Y = 0;
    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_NameNum = NameLen( m_SurName );
    m_NameAct = 1;
    m_Q_Act = 1;
    m_NowMode = 0;
    m_InfoCount = 2;
}

/*
================
NameEntry_Control::SetNameTwo
================
*/
void NameEntry_Control::SetNameTwo()
{
    int num;

    m_dialog = 0;
    strcpy( m_SurName, "\0" );
    strncpy( m_SurName, m_TempName, m_NameNum );
    num = NameLen( m_SurName );
    strcpy( m_TrueSurName, m_SurName );
    m_InfoCount++;
    m_Windows->InitCursol( 0 );
    m_CurAct = 0;
    m_CurPos.X = 0;
    m_CurPos.Y = 0;
    m_InfoCount = 2;
    m_StrMaxNum = 14;
    m_NameNum = NameLen( m_GameName );
    m_NameAct = 2;
    m_Q_Act = 2;
    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_NowMode = m_TmpNowMode;
    switch ( m_NowMode )
    {
    case 0:
        SetHira();
        break;
    case 1:
        SetKana();
        break;
    case 2:
        SetEigo();
        break;
    case 3:
        SetKigou();
        break;
    case 4:
        SetKanji();
        break;
    }
}

/*
================
NameEntry_Control::PlayNameTwo
================
*/
void NameEntry_Control::PlayNameTwo()
{
    int num;

    strcpy( m_SurName, "\0" );
    strncpy( m_SurName, m_TempName, m_NameNum );
    num = NameLen( m_SurName );
    strcpy( m_TrueSurName, m_SurName );
    m_InfoCount++;
    m_Windows->InitCursol( 0 );
    m_CurAct = 0;
    m_CurPos.X = 0;
    m_CurPos.Y = 0;
    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_InfoCount = 2;
    m_StrMaxNum = 14;
    m_NameNum = NameLen( m_GameName );
    m_NameAct = 2;
    m_Q_Act = 2;
    m_NowMode = 0;
}

/*
================
NameEntry_Control::SetNameThree
================
*/
void NameEntry_Control::SetNameThree()
{
    int num;

    m_TmpWinAct = m_WinAct;
    m_MainAct = 17;
    m_WinAct = 3;
    m_CurAct = 4;
    m_dialog = 0;
    m_StrMaxNum = 18;
    strcpy( m_EntryName, m_TrueSurName );
    num = NameLen( m_TrueSurName );
    m_EntryName[num] = 0;
    m_StrMaxNum = 18;
    strcpy( m_EntrySurName, m_TrueSurName );
    num = NameLen( m_TrueSurName );
    m_EntrySurName[num] = 0;
    m_StrMaxNum = 14;
    strcpy( m_EntryGameName, m_GameName );
    num = NameLen( m_GameName );
    m_EntryGameName[num] = 0;
}

/*
================
NameEntry_Control::PlayNameThree
================
*/
void NameEntry_Control::PlayNameThree()
{
    switch ( m_SW )
    {
    case 1:
        if ( m_dialog )
        {
            m_NameFlg = 1;
        }
        else
        {
            m_NameFlg = -1;
        }
        m_Tlans_Act = 1;
        break;
    case -1:
        m_NameFlg = -1;
        m_Tlans_Act = 1;
        m_SW = 0;
        break;
    }
    if ( m_NameFlg && m_Tlans_Act == 3 )
    {
        m_Windows->InitCursol( 0 );
        m_CurAct = 0;
        m_CurPos.X = 0;
        m_CurPos.Y = 0;
        switch ( m_NameFlg )
        {
        case 1:
            m_NameNum = 0;
            m_MainAct = 18;
            strcat( m_TrueGameName, m_TempName );
            break;
        case -1:
            m_MainAct = m_TempMainAct;
            m_WinAct = m_TmpWinAct;
            m_CurAct = 3;
            break;
        }
    }
}

/*
================
NameEntry_Control::SetStartInfoMsg
================
*/
void NameEntry_Control::SetStartInfoMsg()
{
    m_MainAct = 1;
}

/*
================
NameEntry_Control::PlayStartInfoMsg
================
*/
void NameEntry_Control::PlayStartInfoMsg()
{
    switch ( m_SW )
    {
    case 1:
        m_Tlans_Act = 1;
        break;
    case -1:
        m_SW = 0;
        break;
    }
    if ( m_Tlans_Act == 3 )
    {
        m_InfoCount++;
    }
    if ( m_InfoCount > 1 )
    {
        m_Tlans_Act = 2;
        m_MainAct = 2;
        m_WinAct = 1;
        m_CurAct = 0;
        m_Max.X = 14;
        m_Max.Y = 5;
        m_Min.X = 0;
        m_Min.Y = 0;
    }
}

/*
================
NameEntry_Control::SetInfoMsg
================
*/
void NameEntry_Control::SetInfoMsg()
{
    m_CurAct = 5;
    m_MainAct = 19;
    m_WinAct = 0;
}

/*
================
NameEntry_Control::PlayInfoMsg
================
*/
void NameEntry_Control::PlayInfoMsg()
{
    switch ( m_SW )
    {
    case 1:
        m_Tlans_Act = 1;
        break;
    case -1:
        m_SW = 0;
        break;
    }
    if ( m_Tlans_Act == 3 )
    {
        m_InfoCount++;
    }
    if ( m_InfoCount > 4 )
    {
        m_MainAct = 20;
    }
}

/*
================
NameEntry_Control::SetKana
================
*/
void NameEntry_Control::SetKana()
{
    if ( m_ALL_Lock )
    {
        m_ALL_Lock = 0;
    }
    m_MainAct = 5;
    m_Max.X = 14;
    m_Max.Y = 5;
    m_Min.X = 0;
    m_Min.Y = 0;
}

/*
================
NameEntry_Control::PlayKana
================
*/
void NameEntry_Control::PlayKana()
{
    if ( m_NowMode != 1 )
    {
        ReserveMode();
    }
}

/*
================
NameEntry_Control::SetHira
================
*/
void NameEntry_Control::SetHira()
{
    m_MainAct = 3;
    if ( m_ALL_Lock )
    {
        m_ALL_Lock = 0;
    }
    m_Max.X = 14;
    m_Max.Y = 5;
    m_Min.X = 0;
    m_Min.Y = 0;
}

/*
================
NameEntry_Control::PlayHira
================
*/
void NameEntry_Control::PlayHira()
{
    if ( m_NowMode != 0 )
    {
        ReserveMode();
    }
}

/*
================
NameEntry_Control::SetEigo
================
*/
void NameEntry_Control::SetEigo()
{
    if ( m_ALL_Lock )
    {
        m_ALL_Lock = 0;
    }
    m_MainAct = 7;
    m_Max.X = 14;
    m_Max.Y = 5;
    m_Min.X = 0;
    m_Min.Y = 0;
}

/*
================
NameEntry_Control::PlayEigo
================
*/
void NameEntry_Control::PlayEigo()
{
    if ( m_NowMode != 2 )
    {
        ReserveMode();
    }
}

/*
================
NameEntry_Control::SetKanji
================
*/
void NameEntry_Control::SetKanji()
{
    if ( m_ALL_Lock )
    {
        m_ALL_Lock = 0;
    }
    m_MainAct = 11;
    m_Max.X = 9;
    m_Max.Y = 4;
    m_Min.X = 0;
    m_Min.Y = 0;
    m_dat->ResetFlg = 1;
    m_ExKanjiLock = 1;
}

/*
================
NameEntry_Control::PlayKanji
================
*/
void NameEntry_Control::PlayKanji()
{
    switch ( m_KanjiAct )
    {
    case 0:
        if ( m_SW == 1 && m_NameNum < m_StrMaxNum && m_CurAct == 0 )
        {
            SubSetKanji( 0 );
        }
        break;
    case 1:
        if ( m_SW != 0 )
        {
            SubSetKanji( 1 );
        }
        break;
    }
    if ( m_NowMode != 4 )
    {
        if ( m_KanjiAct )
        {
            SubSetKanji( 1 );
        }
        ReserveMode();
    }
}

/*
================
NameEntry_Control::SubSetKanji
================
*/
void NameEntry_Control::SubSetKanji( int mode )
{
    int num;

    switch ( mode )
    {
    case 0:
        m_ExKanjiLock = 0;
        m_KanjiFlg = 1;
        m_KanjiAct = 1;
        m_Max.X = 16;
        m_Max.Y = m_MaxLine - 1;
        m_Min.X = 0;
        m_Min.Y = 1;
        m_tempCur.X = m_CurPos.X;
        m_tempCur.Y = m_CurPos.Y;
        num = m_CurPos.X % 5 + m_CurPos.Y * 5 + m_CurPos.X / 5 * 5 * 5;
        m_CurPos.Y = m_KanjiCordNum[num];
        m_CurPos.X = 0;
        if ( m_CurPos.Y == 0 )
        {
            m_dat->Wid = 38;
        }
        m_dat->Wid = 38;
        m_dat->NullFlg = 0;
        m_RemitLine = 0;
        m_DispMax.Y = 5;
        m_DispMax.X = 17;
        m_BreakNum = m_CurPos.Y;
        if ( m_BreakNum < 0 )
        {
            m_BreakNum = 0;
        }
        m_CurPos.Y++;
        while ( m_MaxLine < m_BreakNum + 6 )
        {
            m_BreakNum--;
        }
        break;
    case 1:
        m_KanjiFlg = 0;
        m_CurPos.X = m_tempCur.X;
        m_CurPos.Y = m_tempCur.Y;
        m_KanjiAct = 0;
        m_Max.X = 9;
        m_Max.Y = 4;
        m_Min.X = 0;
        m_Min.Y = 0;
        m_dat->Wid = 14;
        m_dat->NullFlg = 1;
        m_RemitLine = 6;
        m_ExKanjiLock = 1;
        break;
    }
}

/*
================
NameEntry_Control::SetKigou
================
*/
void NameEntry_Control::SetKigou()
{
    if ( m_ALL_Lock )
    {
        m_ALL_Lock = 0;
    }
    m_MainAct = 9;
    m_Max.X = 12;
    m_Max.Y = 4;
    m_Min.X = 0;
    m_Min.Y = 0;
}

/*
================
NameEntry_Control::PlayKigou
================
*/
void NameEntry_Control::PlayKigou()
{
    if ( m_NowMode != 3 )
    {
        ReserveMode();
    }
}

// __sinit_NameEntry.cpp: the compiler's static initializer for this unit's globals


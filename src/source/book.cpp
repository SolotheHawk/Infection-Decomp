// book.cpp -- the book screens (class BOOK): the lists of characters, enemies,
// items and records, and their rewards

#include <stdio.h>
#include "source/book.h"
#include "source/message.h"
#include "source/tradelst.h"
#include "source/spc.h"
#include "source/common.h"
#include <string.h>
#include "source/evmng.h"
#include "system/libccs2.h"
#include "system/thread.h"
#include "system/sysview.h"
#include "system/syslayer.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/fade.h"
#include "source/stream.h"
#include "source/entctrl.h"
#include "source/menuwin.h"
#include "source/menu.h"
#include "source/sndlib.h"
#include "source/sdmng.h"
#include "system/system.h"
#include "system/syspad.h"
#include "source/mother.h"
#include "system/libcc3d.h"
#include "source/mcard.h"
#include "source/menumsg.h"
#include "source/world_man.h"

// pad bits (invented names, after the SCE pad's)
#define PAD_UP      0x1000
#define PAD_DOWN    0x4000

/*
================
BOOK::ScrollTo

Scrolls the list until entry idx is the current one (invented name).
================
*/
inline void BOOK::ScrollTo( int idx )
{
    if ( scrollInfo.allIndex != idx )
    {
        if ( scrollInfo.allIndex > idx )
        {
            for ( ;; )
            {
                if ( scrollInfo.pageIndex != 0 )
                {
                    scrollInfo.pageIndex--;
                    scrollInfo.allIndex--;
                }
                else if ( scrollInfo.allIndex != 0 )
                {
                    scrollInfo.allIndex--;
                    scrollInfo.pageTop--;
                }
                if ( scrollInfo.allIndex == idx )
                {
                    return;
                }
            }
        }
        else if ( scrollInfo.allIndex < idx )
        {
            for ( ;; )
            {
                if ( scrollInfo.pageIndex != scrollInfo.pageIndexNum - 1 )
                {
                    scrollInfo.pageIndex++;
                    scrollInfo.allIndex++;
                }
                else if ( scrollInfo.allIndexNum - 1 != scrollInfo.allIndex )
                {
                    scrollInfo.allIndex++;
                    scrollInfo.pageTop++;
                }
                if ( scrollInfo.allIndex == idx )
                {
                    return;
                }
            }
        }
    }
}

/*
================
BOOK::NextFriend

The next entry from idx that the list shows, or -1 (invented name).
================
*/
inline int BOOK::NextFriend( int idx )
{
    int i;

    if ( idx >= 67 )
    {
        return -1;
    }
    for ( i = idx; i < 67; i++ )
    {
        if ( charData[i].isFriend > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::PrevFriend

The previous entry from idx that the list shows, or -1 (invented name).
================
*/
inline int BOOK::PrevFriend( int idx )
{
    if ( idx < 0 )
    {
        return -1;
    }
    for ( int i = idx; i >= 0; i-- )
    {
        if ( charData[i].isFriend > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::NextEnemy

The next entry from idx that the list shows, or -1 (invented name).
================
*/
inline int BOOK::NextEnemy( int idx )
{
    if ( idx >= 304 )
    {
        return -1;
    }
    for ( int i = idx; i < 304; i++ )
    {
        if ( enemyData[i].killCnt > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::PrevEnemy

The previous entry from idx that the list shows, or -1 (invented name).
================
*/
inline int BOOK::PrevEnemy( int idx )
{
    if ( idx < 0 )
    {
        return -1;
    }
    for ( int i = idx; i >= 0; i-- )
    {
        if ( enemyData[i].killCnt > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::NextMember

The next entry from idx that the list shows, or -1 (invented name).
================
*/
inline int BOOK::NextMember( int idx )
{
    if ( idx >= 18 )
    {
        return -1;
    }
    for ( int i = idx; i < 17; i++ )
    {
        if ( charData[i].isFriend > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::NextFood

As NextFriend, over the grandpa's food (invented name).
================
*/
inline int BOOK::NextFood( int idx )
{
    if ( idx >= 16 )
    {
        return -1;
    }
    for ( int i = idx; i < 16; i++ )
    {
        if ( saveData->pucciFoodCount[i] > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::PrevFood

(invented name)
================
*/
inline int BOOK::PrevFood( int idx )
{
    if ( idx < 0 )
    {
        return -1;
    }
    for ( int i = idx; i >= 0; i-- )
    {
        if ( saveData->pucciFoodCount[i] > 0 )
        {
            return i;
        }
    }
    return -1;
}

/*
================
BOOK::~BOOK
================
*/
inline BOOK::~BOOK()
{
    delete win;
    delete button;
    delete buttonLayer;
    delete bg;
    for ( int i = 0; i < 140; i++ )
    {
        delete msg[i];
    }
    delete title;
}

/*
================
BOOK::Ctrl

One frame of the book (invented name).
================
*/
inline void BOOK::Ctrl()
{
    Draw();
    CheckItemGet();
    if ( cancelFlag == 0 )
    {
        PadControl();
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        cancelFlag = 1;
    }
    else
    {
        cancelFlag = 0;
    }
}

/*
================
SetEnemyInfo

The name and kill count of each enemy the list shows (invented name).
================
*/
static inline void SetEnemyInfo( ENEMYINFO *enemyinfo )
{
    int i;

    for ( i = 0; i < 303; enemyinfo++, i++ )
    {
        strcpy( enemyinfo->name, enemyTbl[i].param.base.name );
        enemyinfo->killCnt = saveData->enemyKillCount[i];
        if ( enemyinfo->killCnt == 0 )
        {
            strcpy( enemyinfo->name, hiddenName );
        }
    }
}

/*
================
ccCheckNpcEntry

Whether the npc id is in the area (invented name).
================
*/
static inline int ccCheckNpcEntry( int id )
{
    int i;
    ccEntryObj *npc = g_entCtrl->npcHead;

    for ( i = 0; i < g_entCtrl->npcNum; i++ )
    {
        if ( npc->entParam.id == id )
        {
            return 1;
        }
        npc = npc->next;
    }
    return 0;
}

/*
================
ccGetSpcTradeList, ccGetNpcTradeList

The items a character has given in trade (invented names; retail loads the
save data before the index).
================
*/
static inline ccItemList *ccGetSpcTradeList( ccSaveData *save, int n )
{
    return save->spcTradeList[n];
}

static inline ccItemList *ccGetNpcTradeList( ccSaveData *save, int n )
{
    return save->npcTradeList[n];
}

/*
================
BOOK::ItemEffect

The screen flashes twice for a new item (invented name).
================
*/
inline void BOOK::ItemEffect()
{
    ccScFade *fd = ccMenu->menuFade;

    ccSeOn( 94 );
    for ( int i = 0; i < 2; i++ )
    {
        fd->EntryFlash( 5, 0x80ffffff, 0.0f, 0.0f, 512.0f, 448.0f );
        for ( int j = 0; j < 5; j++ )
        {
            Draw();
            ccBreathThread( 1 );
        }
    }
}

/*
================
ccSetMsgPos

Places the message window (invented name; retail loads ccMsg once).
================
*/
static inline void ccSetMsgPos( ccMessage *msg, float x, float y )
{
    msg->dx = x;
    msg->dy = y;
}

/*
================
ccOpenInfo

A message with no name (invented name; retail loads the lines before ccMsg).
================
*/
static inline void ccOpenInfo( char *m0, char *m1, char *m2 = 0 )
{
    ccMsg->OpenInfo( m0, m1, m2, 0, -1, -1 );
}

/*
================
BOOK::HoldMsg

Places the message window and keeps the book drawn until it is closed
(invented name).
================
*/
inline void BOOK::HoldMsg()
{
    ccSetMsgPos( ccMsg, 39.0f, 430.0f );
    msgDispFlag = 1;
    while ( !ccMsg->Check( 0 ) )
    {
        Draw();
        ccBreathThread( 1 );
    }
    ccMsg->Close();
    msgDispFlag = 0;
}

/*
================
BOOK::GetBook05Item

The fifth book's items (invented name; retail expands it in GetBookItem).
================
*/
inline void BOOK::GetBook05Item( BOOKITEM *itemtbl, int type, int sel, int num )
{
    char s1[128];
    char s0[128];

    memset( s1, 0, sizeof( s1 ) );
    memset( s0, 0, sizeof( s0 ) );
    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        sprintf( s1, "%s%d%s", BookItemMsg50.str[1], itemtbl->cnt, BookItemMsg50.str[2] );
        ccOpenInfo( s1, "" );
        HoldMsg();
        ccOpenInfo( BookItemMsg5.str[1], BookItemMsg5.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
SetCharInfo
================
*/
static void SetCharInfo( CHARINFO *charinfo )
{
    ccSpcParam *spc;
    ccNpcParam *npc;
    ccItemList *list;
    int i;
    int j;

    for ( i = 1; i < 18; charinfo++, i++ )
    {
        spc = ccGetCharParam( i );
        strcpy( charinfo->name, spc->base.name );
        charinfo->tradeNum = saveData->CheckTradeCount( 4, i );
        if ( charinfo->tradeNum == -1 )
        {
            charinfo->tradeNum = 0;
        }
        if ( charinfo->tradeNum > 9999 )
        {
            charinfo->tradeNum = 9999;
        }
        charinfo->isOnline = ccSpcManager.CheckSpc( i );
        charinfo->isFriend = saveData->partyMemberFlag & ( 1 << i );
        if ( charinfo->isFriend == 0 || charinfo->isFriend == -1 )
        {
            charinfo->tradeNum = 0;
            charinfo->isFriend = -1;
            strcpy( charinfo->name, hiddenName );
        }
        list = ccGetSpcTradeList( saveData, i - 1 );
        int iln = 0;
        for ( j = 0; j < 16; j++ )
        {
            charinfo->item[j].id = -1;
            charinfo->item[j].category = -1;
            charinfo->item[j].num = -1;
            if ( list[j].category >= 0 && list[j].id >= 0 )
            {
                memcpy( &charinfo->item[iln], &list[j], sizeof( ccItemList ) );
                iln++;
            }
        }
        charinfo->partyTime = saveData->partyTime[i - 1] / 60;
        charinfo->present = saveData->spcPresent[i - 1];
        charinfo->friendship = spc->friendship;
    }
    for ( i = 0; i < 36; charinfo++, i++ )
    {
        npc = ccGetNpcParam( i + 30 );
        strcpy( charinfo->name, npc->base.name );
        charinfo->tradeNum = saveData->CheckTradeCount( 8, i + 30 );
        charinfo->isOnline = ccCheckNpcEntry( i + 30 );
        charinfo->isFriend = charinfo->tradeNum;
        if ( charinfo->isFriend == 0 )
        {
            charinfo->isFriend = 1;
        }
        else if ( charinfo->isFriend == -1 )
        {
            charinfo->tradeNum = 0;
            charinfo->isFriend = -1;
            strcpy( charinfo->name, hiddenName );
        }
        if ( charinfo->tradeNum > 9999 )
        {
            charinfo->tradeNum = 9999;
        }
        list = ccGetNpcTradeList( saveData, i );
        int iln = 0;
        for ( j = 0; j < 16; j++ )
        {
            charinfo->item[j].id = -1;
            charinfo->item[j].category = -1;
            charinfo->item[j].num = -1;
            if ( list[j].category >= 0 && list[j].id >= 0 )
            {
                memcpy( &charinfo->item[iln], &list[j], sizeof( ccItemList ) );
                iln++;
            }
        }
        charinfo->partyTime = 0;
        charinfo->present = 0;
        charinfo->friendship = 0;
    }
    for ( i = 0; i < 14; charinfo++, i++ )
    {
        npc = ccGetNpcParam( i + 66 );
        strcpy( charinfo->name, npc->base.name );
        charinfo->tradeNum = saveData->CheckTradeCount( 8, i + 66 );
        charinfo->isOnline = ccCheckNpcEntry( i + 66 );
        charinfo->isFriend = charinfo->tradeNum;
        list = tpcTradeList[i][0];
        if ( charinfo->isFriend == 0 )
        {
            charinfo->isFriend = 1;
        }
        else if ( charinfo->isFriend == -1 )
        {
            charinfo->tradeNum = 0;
            charinfo->isFriend = -1;
            strcpy( charinfo->name, hiddenName );
        }
        if ( charinfo->tradeNum > 9999 )
        {
            charinfo->tradeNum = 9999;
        }
        for ( j = 0; j < 16; j++ )
        {
            charinfo->item[j].id = -1;
            charinfo->item[j].category = -1;
            charinfo->item[j].num = -1;
        }
        int iln = 0;
        for ( j = 0; j < 3; j++ )
        {
            if ( saveData->tpcTradeListSW[i][j] )
            {
                memcpy( &charinfo->item[iln], &list[j * 4], sizeof( ccItemList ) );
                iln++;
            }
        }
        charinfo->partyTime = 0;
        charinfo->present = 0;
        charinfo->friendship = 0;
    }
}

/*
================
itoa
================
*/
static void itoa( char *s0, int num )
{
    int flag;
    int i;

    flag = 0;
    i = 0;
    s0[i] = num / 1000 + '0';
    if ( s0[i] != '0' )
    {
        flag = 1;
        i++;
    }
    else
    {
        s0[i] = ' ';
        i++;
    }
    s0[i] = num % 1000 / 100 + '0';
    if ( flag == 1 )
    {
        i++;
    }
    else if ( s0[i] != '0' )
    {
        flag = 1;
        i++;
    }
    else
    {
        s0[i] = ' ';
        i++;
    }
    s0[i] = num % 1000 % 100 / 10 + '0';
    if ( flag == 1 )
    {
        i++;
    }
    else if ( s0[i] != '0' )
    {
        i++;
    }
    else
    {
        s0[i] = ' ';
        i++;
    }
    s0[i] = num % 1000 % 100 % 10 + '0';
    i++;
    s0[i] = '\0';
}

/*
================
itoa_ns
================
*/
static void itoa_ns( char *s0, int num )
{
    int flag;
    int i;

    flag = 0;
    i = 0;
    s0[i] = num / 1000 + '0';
    if ( s0[i] != '0' )
    {
        flag = 1;
        i++;
    }
    s0[i] = num % 1000 / 100 + '0';
    if ( flag == 1 )
    {
        i++;
    }
    else if ( s0[i] != '0' )
    {
        flag = 1;
        i++;
    }
    s0[i] = num % 1000 % 100 / 10 + '0';
    if ( flag == 1 )
    {
        i++;
    }
    else if ( s0[i] != '0' )
    {
        i++;
    }
    s0[i] = num % 1000 % 100 % 10 + '0';
    i++;
    s0[i] = '\0';
}

/*
================
BOOK::CheckBookLimit
================
*/
int BOOK::CheckBookLimit( int idx, int val )
{
    int vol;

    countOver = 0;
    vol = volumeNum;
    if ( vol == 0 )
    {
        vol = 1;
    }
    if ( vol - 1 != 4 )
    {
        switch ( type )
        {
        case 0:
            if ( book01CountLimit[idx + ( vol - 1 ) * 2] < val )
            {
                countOver = 1;
                return book01CountLimit[idx + ( vol - 1 ) * 2];
            }
            break;
        case 1:
            if ( book02CountLimit[idx + ( vol - 1 ) * 3] < val )
            {
                countOver = 1;
                return book02CountLimit[idx + ( vol - 1 ) * 3];
            }
            break;
        case 2:
            if ( book03CountLimit[idx + ( vol - 1 ) * 2] < val )
            {
                countOver = 1;
                return book03CountLimit[idx + ( vol - 1 ) * 2];
            }
            break;
        case 3:
            if ( book04CountLimit[( vol - 1 ) + idx] < val )
            {
                countOver = 1;
                return book04CountLimit[( vol - 1 ) + idx];
            }
            break;
        case 4:
            if ( book05CountLimit[( vol - 1 ) + idx] < val )
            {
                countOver = 1;
                return book05CountLimit[( vol - 1 ) + idx];
            }
            break;
        case 5:
            if ( book06CountLimit[idx + ( vol - 1 ) * 3] < val )
            {
                countOver = 1;
                return book06CountLimit[idx + ( vol - 1 ) * 3];
            }
            break;
        case 6:
            if ( book07CountLimit[idx + ( vol - 1 ) * 3] < val )
            {
                countOver = 1;
                return book07CountLimit[idx + ( vol - 1 ) * 3];
            }
            break;
        case 7:
            if ( book08CountLimit[( vol - 1 ) + idx] < val )
            {
                countOver = 1;
                return book08CountLimit[( vol - 1 ) + idx];
            }
            break;
        }
    }
    return val;
}

/*
================
BOOK::BOOK
================
*/
#ifdef NON_MATCHING // 0040c7b0 __ct__4BOOKFi OPEN: 34 of 241 words, register/schedule: the enemy loop swaps two saved registers and the message loop base sits in another register; SetViewFrameDesktop with uninit 3,5,8 changes the size
BOOK::BOOK( int t )
{
    int i;

    type = t;
    exit = 0;
    msgDispFlag = 0;
    sel = 0;
    scrollTop = 0;
    isSubWinOpen = 0;
    wait = 15;
    helpDisp = 1;
    keyWait = 0;
    cancelFlag = 0;
    bg = new ccMask( 10, 10 );
    bg->SetLayer( ccMenu->menuLayer );
    bg->SetTex( "str8800e", "TEX_x800bac1", 1 );
    win = new ccMenuWindow;
    win->SetPrim( 256, 0 );
    win->SetLayer( ccMenu->menuLayer );
    win->SetType( 1 );
    buttonLayer = new ccLayer( 243, 0 );
    buttonLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f,
                                 6.0f / 7.0f );
    button = new ccMenuWindow;
    button->SetPrim( 256, 0 );
    button->SetLayer( buttonLayer );
    button->SetType( 1 );
    title = ccInitKanji( 32, 2 );
    title->ctrl |= 0x10;
    title->SetLayer( ccMenu->menuLayer );
    for ( i = 0; i < 140; i++ )
    {
        msg[i] = ccInitKanji( 16, 0 );
        msg[i]->ctrl |= 0x10;
        msg[i]->SetLayer( ccMenu->menuLayer );
    }
    SetCharInfo( charData );
    SetEnemyInfo( enemyData );
    switch ( type )
    {
    case 2:
        selMax = 2;
        scrollInfo.pageIndexNum = 7;
        scrollInfo.allIndexNum = 67;
        scrollInfo.pageIndex = 0;
        scrollInfo.allIndex = 0;
        scrollInfo.pageTop = 0;
        break;
    case 3:
        selMax = 1;
        scrollInfo.pageIndexNum = 9;
        scrollInfo.allIndexNum = 303;
        scrollInfo.pageIndex = 0;
        scrollInfo.allIndex = 0;
        scrollInfo.pageTop = 0;
        break;
    case 4:
        selMax = 1;
        scrollInfo.pageIndexNum = 9;
        scrollInfo.allIndexNum = 17;
        scrollInfo.pageIndex = 0;
        scrollInfo.allIndex = 0;
        scrollInfo.pageTop = 0;
        break;
    }
}
#endif

/*
================
BOOK::Draw
================
*/
void BOOK::Draw()
{
    int i;

    for ( i = 0; i < 4; i++ )
    {
        checkValue[i] = 0;
    }
    switch ( type )
    {
    case 0:
        Disp01();
        break;
    case 1:
        Disp02();
        break;
    case 2:
        Disp03();
        break;
    case 3:
        Disp04();
        break;
    case 4:
        Disp05();
        break;
    case 5:
        Disp06();
        break;
    case 6:
        Disp07();
        break;
    case 7:
        Disp08();
        break;
    }
    win->SetAlpha( 128 );
    win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
    win->DispSquare( BookOfs[type][1], BookOfs[type][2], 0 );
    switch ( type )
    {
    case 0:
        win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
        win->DispSelectCursol( curX - 14, curY, 16, sel, 128, 3 );
        break;
    case 1:
        win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
        win->DispSelectCursol( curX - 14, curY, 19, sel, 128, 3 );
        break;
    case 2:
        if ( isSubWinOpen == 0 )
        {
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
            win->DispSelectCursol( curX - 14, curY, 16, sel + scrollInfo.allIndex, 128, 3 );
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 252, BookOfs[type][0] + 96 );
            win->DispScrollBar( 0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum );
        }
        break;
    case 3:
        if ( isSubWinOpen == 0 )
        {
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
            win->DispSelectCursol( curX - 14, curY, 16, sel + scrollInfo.allIndex, 128, 3 );
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 252, BookOfs[type][0] + 76 );
            win->DispScrollBar( 0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum );
        }
        break;
    case 4:
        win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
        win->DispSelectCursol( curX - 14, curY, 16, sel + scrollInfo.allIndex, 128, 3 );
        win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 252, BookOfs[type][0] + 76 );
        win->DispScrollBar( 0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum );
        break;
    case 5:
        win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
        win->DispSelectCursol( curX - 14, curY, 21, sel, 128, 3 );
        break;
    case 6:
        win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
        win->DispSelectCursol( curX - 14, curY, 16, sel, 128, 3 );
        break;
    case 7:
        if ( isSubWinOpen == 0 )
        {
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
            win->DispSelectCursol( curX - 14, curY, 10, sel, 128, 3 );
        }
        if ( isSubWinOpen == 2 )
        {
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2, BookOfs[type][0] );
            win->DispSelectCursol( curX - 14, curY, 14, sel + scrollInfo.allIndex, 128, 3 );
            win->SetPosInt( ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 224, BookOfs[type][0] + 76 );
            win->DispScrollBar( 0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum );
        }
        break;
    }
    win->SendPacket();
    button->SendPacket();
    menuWin->Trans();
    bg->SetUV( 0, 0 );
    bg->SetSrcSize( 256, 256 );
    bg->SetDrawSize( 512.0f, 512.0f );
    bg->SetPos( 0.0f, -16.0f );
    bg->SetAlpha( 128 );
    bg->MakePacket( 0, 1 );
    bg->SendPacket();
}

/*
================
BOOK::CheckItemGet
================
*/
void BOOK::CheckItemGet()
{
    switch ( type )
    {
    case 0:
        CheckItemGet01();
        break;
    case 1:
        CheckItemGet02();
        break;
    case 2:
        CheckItemGet03();
        break;
    case 3:
        CheckItemGet04();
        break;
    case 4:
        CheckItemGet05();
        break;
    case 5:
        CheckItemGet06();
        break;
    case 6:
        CheckItemGet07();
        break;
    case 7:
        CheckItemGet08();
        break;
    }
}

/*
================
BOOK::PadControl
================
*/
void BOOK::PadControl()
{
    switch ( type )
    {
    case 0:
        PadControl01();
        break;
    case 1:
        PadControl02();
        break;
    case 2:
        PadControl03();
        break;
    case 3:
        PadControl04();
        break;
    case 4:
        PadControl05();
        break;
    case 5:
        PadControl06();
        break;
    case 6:
        PadControl07();
        break;
    case 7:
        PadControl08();
        break;
    }
    if ( isSubWinOpen == 0 && cancelFlag == 0 && wait == 0 )
    {
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            exit = 1;
        }
    }
}

/*
================
BOOK::BookAddItem
================
*/
int BOOK::BookAddItem( BOOKITEM * )
{
    char tmp[128];
    char str[128];
    int flag;
    int num;

    ccSeOn( 74 );
    memset( str, 0, sizeof( str ) );
    memset( tmp, 0, sizeof( tmp ) );
    switch ( bookItemList[saveData->hyItem].category )
    {
    case 2:
        sprintf( tmp, "%s%.2d", bookWallPaperAdd, bookItemList[saveData->hyItem].item );
        strcpy( str, (char *)tmp );
        ccOpenInfo( str, bookItemAddMsg );
        HoldMsg();
        num = bookItemList[saveData->hyItem].item - 1;
        flag = 1 << num % 32;
        saveData->dtWallpaperList[num / 32] |= flag;
        break;
    case 1:
        sprintf( tmp, "%s%.2d", bookBgmAdd, bookItemList[saveData->hyItem].item );
        strcpy( str, (char *)tmp );
        ccOpenInfo( str, bookItemAddMsg );
        HoldMsg();
        num = bookItemList[saveData->hyItem].item - 1;
        flag = 1 << num % 32;
        saveData->dtBgmList[num / 32] |= flag;
        break;
    case 4:
        sprintf( tmp, "%s%.2d", bookMovieAdd, bookItemList[saveData->hyItem].item );
        strcpy( str, (char *)tmp );
        ccOpenInfo( str, bookItemAddMsg, bookMovieNotice );
        HoldMsg();
        num = bookItemList[saveData->hyItem].item - 1;
        flag = 1 << num % 32;
        saveData->dtStrList[num / 32] |= flag;
        break;
    }
    saveData->hyItem++;
    return 1;
}

/*
================
BOOK::GetBook01Item
================
*/
void BOOK::GetBook01Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    char s0[128];
    char s1[128];
    int sec;
    int min;
    int hour;

    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        switch ( sel )
        {
        case 0:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg10.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg10.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        case 1:
            hour = itemtbl->cnt / 10000;
            min = itemtbl->cnt % 10000 / 100;
            sec = itemtbl->cnt % 10000 % 100;
            sprintf( s0, "%d:%.2d:%.2d", hour, min, sec );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg11.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg11.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        }
        ccOpenInfo( BookItemMsg1.str[1], BookItemMsg1.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBook02Item
================
*/
void BOOK::GetBook02Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    if ( saveData->hyProccess[type][sel] < num )
    {
        char s0[128];
        char s1[128];

        ItemEffect();
        switch ( sel )
        {
        case 0:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg20.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg20.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        case 1:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg21.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg21.str[2] );
            ccOpenInfo( s0, BookItemMsg21.str[3] );
            HoldMsg();
            break;
        case 2:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg22.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg22.str[2] );
            ccOpenInfo( s0, BookItemMsg22.str[3] );
            HoldMsg();
            break;
        }
        ccOpenInfo( BookItemMsg2.str[1], BookItemMsg2.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBook03Item
================
*/
void BOOK::GetBook03Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    char s0[128];
    char s1[128];

    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        switch ( sel )
        {
        case 0:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            if ( itemtbl->cnt == 999999999 )
            {
                ccOpenInfo( BookItemMsg31_comp.str[1], "" );
            }
            else
            {
                strcpy( s0, BookItemMsg31.str[1] );
                strcat( s0, s1 );
                strcat( s0, BookItemMsg31.str[2] );
                ccOpenInfo( s0, "" );
            }
            HoldMsg();
            break;
        case 3:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            ccOpenInfo( BookItemMsg31_comp.str[1], "" );
            HoldMsg();
            break;
        case 1:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg30.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg30.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        case 2:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            ccOpenInfo( BookItemMsg30_comp.str[1], "" );
            HoldMsg();
            break;
        }
        ccOpenInfo( BookItemMsg3.str[1], BookItemMsg3.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBook04Item
================
*/
void BOOK::GetBook04Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    char s0[128];
    char s1[128];

    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        switch ( sel )
        {
        case 0:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            if ( itemtbl->cnt == 999999999 )
            {
                ccOpenInfo( BookItemMsg40_comp.str[1], "" );
            }
            else
            {
                strcpy( s0, BookItemMsg40.str[1] );
                strcat( s0, s1 );
                strcat( s0, BookItemMsg40.str[2] );
                ccOpenInfo( s0, "" );
            }
            HoldMsg();
            ccOpenInfo( BookItemMsg4.str[1], BookItemMsg4.str[2] );
            HoldMsg();
            break;
        case 1:
            ccOpenInfo( BookItemMsg40_comp.str[1], "" );
            HoldMsg();
            ccOpenInfo( BookItemMsg4.str[1], BookItemMsg4.str[2] );
            HoldMsg();
            break;
        }
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBook06Item
================
*/
void BOOK::GetBook06Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    char s0[128];
    char s1[128];

    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        switch ( sel )
        {
        case 0:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg60.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg60.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        case 1:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg61.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg61.str[2] );
            ccOpenInfo( s0, BookItemMsg61.str[3] );
            HoldMsg();
            break;
        case 2:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg62.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg62.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        }
        ccOpenInfo( BookItemMsg6.str[1], BookItemMsg6.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBook07Item
================
*/
void BOOK::GetBook07Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    char s0[128];
    char s1[128];

    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        switch ( sel )
        {
        case 0:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg70.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg70.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        case 1:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg71.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg71.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        case 2:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            strcpy( s0, BookItemMsg72.str[1] );
            strcat( s0, s1 );
            strcat( s0, BookItemMsg72.str[2] );
            ccOpenInfo( s0, "" );
            HoldMsg();
            break;
        }
        ccOpenInfo( BookItemMsg7.str[1], BookItemMsg7.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBook08Item
================
*/
void BOOK::GetBook08Item( BOOKITEM *itemtbl, int , int type, int sel, int num )
{
    char s0[128];
    char s1[128];

    if ( saveData->hyProccess[type][sel] < num )
    {
        ItemEffect();
        switch ( sel )
        {
        case 0:
            ccOpenInfo( BookItemMsg80.str[1], BookItemMsg80.str[2], BookItemMsg80.str[3] );
            HoldMsg();
            break;
        case 1:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            if ( itemtbl->cnt == 999999999 )
            {
                ccOpenInfo( BookItemMsg81_comp.str[1], BookItemMsg81_comp.str[2] );
            }
            else
            {
                strcpy( s0, BookItemMsg81.str[1] );
                strcat( s0, s1 );
                strcat( s0, BookItemMsg81.str[2] );
                ccOpenInfo( s0, "" );
            }
            HoldMsg();
            break;
        case 2:
            itoa_ns( s0, itemtbl->cnt );
            strcpy( s1, (char *)s0 );
            if ( itemtbl->cnt == 999999999 )
            {
                ccOpenInfo( BookItemMsg81_comp.str[1], BookItemMsg81_comp.str[2] );
            }
            else
            {
                strcpy( s0, BookItemMsg81.str[1] );
                strcat( s0, s1 );
                strcat( s0, BookItemMsg81.str[2] );
                ccOpenInfo( s0, "" );
            }
            HoldMsg();
            break;
        }
        ccOpenInfo( BookItemMsg8.str[1], BookItemMsg8.str[2] );
        HoldMsg();
        if ( BookAddItem( itemtbl ) == 1 )
        {
            saveData->hyProccess[type][sel] = num;
        }
    }
}

/*
================
BOOK::GetBookItem
================
*/
void BOOK::GetBookItem( BOOKITEM *itemtbl, int value, int type, int sel )
{
    int n;

    for ( n = 1; itemtbl->cnt != -1; n++, itemtbl++ )
    {
        if ( value >= itemtbl->cnt )
        {
            helpDisp = 0;
            switch ( type )
            {
            case 0:
                GetBook01Item( itemtbl, value, type, sel, n );
                break;
            case 1:
                GetBook02Item( itemtbl, value, type, sel, n );
                break;
            case 2:
                GetBook03Item( itemtbl, value, type, sel, n );
                break;
            case 3:
                GetBook04Item( itemtbl, value, type, sel, n );
                break;
            case 4:
                GetBook05Item( itemtbl, type, sel, n );
                break;
            case 5:
                GetBook06Item( itemtbl, value, type, sel, n );
                break;
            case 6:
                GetBook07Item( itemtbl, value, type, sel, n );
                break;
            case 7:
                GetBook08Item( itemtbl, value, type, sel, n );
                break;
            }
        }
        helpDisp = 1;
    }
}

/*
================
BOOK::Disp01
================
*/
#ifdef NON_MATCHING // 00410410 Disp01__4BOOKFv OPEN: 72 of 647 words, register/schedule: retail takes the title y after the strlen call and type*12 from before it, ours takes y first
void BOOK::Disp01()
{
    char s0[128];
    char s1[128];
    char s2[128];
    char s3[128];
    char time[128];
    char help[128];
    char str[128];
    int sec;
    int min;
    int hour;
    int num;
    int y;
    int x;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( s2, 0, sizeof( s2 ) );
    memset( s3, 0, sizeof( s3 ) );
    memset( time, 0, sizeof( time ) );
    memset( help, 0, sizeof( help ) );
    memset( str, 0, sizeof( str ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle1 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle1, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    num = saveData->areaCount;
    checkValue[0] = CheckBookLimit( 0, num );
    msg[1]->SetPosInt( x, y );
    if ( sel == 0 )
    {
        curX = x;
        curY = y;
    }
    if ( !countOver )
    {
        SetSpriteColor( msg[1], 7 );
    }
    else
    {
        SetSpriteColor( msg[1], 18 );
    }
    msg[1]->Disp( bookAreaMsg, -1, 1.0f, 1.0f );
    msg[2]->SetPosInt( x + ccKanjiStrWidth( bookAreaMsg, 0 ) + 14, y );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[2]->SetKt( 1 );
    if ( !countOver )
    {
        SetSpriteColor( msg[2], 7 );
    }
    else
    {
        SetSpriteColor( msg[2], 18 );
    }
    msg[2]->Disp( s1, -1, 1.0f, 1.0f );
    msg[2]->SetKt( 0 );
    if ( helpDisp && sel == 0 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp10.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp10, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 1 )
    {
        curX = x;
        curY = y + 20;
    }
    num = saveData->playTime / 60;
    hour = num / 3600;
    min = num % 3600 / 60;
    sec = num % 3600 % 60;
    if ( sec == 60 )
    {
        min++;
        sec = 0;
    }
    if ( min == 60 )
    {
        hour++;
        min = 0;
    }
    num = hour * 10000 + min * 100 + sec;
    checkValue[1] = CheckBookLimit( 1, num );
    msg[3]->SetPosInt( x, y + 20 );
    if ( !countOver )
    {
        SetSpriteColor( msg[3], 7 );
    }
    else
    {
        SetSpriteColor( msg[3], 18 );
    }
    msg[3]->Disp( bookTimeMsg, -1, 1.0f, 1.0f );
    sprintf( s0, "%3d:%.2d:%.2d", hour, min, sec );
    strcpy( time, (char *)s0 );
    sprintf( s0, "%d:%.2d:%.2d", hour, min, sec );
    strcpy( s1, (char *)s0 );
    msg[4]->SetPosInt( x + ccKanjiStrWidth( bookAreaMsg, 0 ) - 18, y + 20 );
    msg[4]->SetKt( 1 );
    if ( !countOver )
    {
        SetSpriteColor( msg[4], 7 );
    }
    else
    {
        SetSpriteColor( msg[4], 18 );
    }
    msg[4]->Disp( time, -1, 1.0f, 1.0f );
    msg[4]->SetKt( 0 );
    if ( helpDisp && sel == 1 )
    {
        if ( !countOver )
        {
            strcpy( help, bookCnt3 );
            strcat( help, s1 );
            strcat( help, "." );
            BookHelp11.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp11, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
}
#endif

/*
================
BOOK::CheckItemGet01
================
*/
void BOOK::CheckItemGet01()
{
    if ( wait == 1 || wait == 0 )
    {
        GetBookItem( Book10Item, checkValue[0], type, 0 );
        GetBookItem( Book11Item, checkValue[1], type, 1 );
    }
}

/*
================
BOOK::PadControl01
================
*/
void BOOK::PadControl01()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel == 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel == 1 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet02
================
*/
void BOOK::CheckItemGet02()
{
    if ( wait == 1 )
    {
        GetBookItem( Book20Item, checkValue[0], type, 0 );
        GetBookItem( Book21Item, checkValue[1], type, 1 );
        GetBookItem( Book22Item, checkValue[2], type, 2 );
    }
}

/*
================
BOOK::PadControl02
================
*/
void BOOK::PadControl02()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 2 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet03
================
*/
void BOOK::CheckItemGet03()
{
    if ( isSubWinOpen == 0 && wait == 1 )
    {
        GetBookItem( Book30Item, checkValue[0], type, 1 );
        GetBookItem( Book32Item, checkValue[2], type, 2 );
        GetBookItem( Book31Item, checkValue[1], type, 0 );
        GetBookItem( Book33Item, checkValue[3], type, 3 );
    }
}

/*
================
BOOK::PadControl03
================
*/
void BOOK::PadControl03()
{
    int i;

    if ( isSubWinOpen == 0 )
    {
        if ( wait == 0 )
        {
            if ( msgDispFlag == 0 )
            {
                if ( sel != selMax )
                {
                    if ( ccSys->pad[0].push & PAD_DOWN )
                    {
                        if ( sel != selMax )
                        {
                            keyWait = 2;
                            ccSeOn( 17 );
                            sel++;
                            if ( sel == 2 )
                            {
                                i = NextFriend( scrollInfo.allIndex );
                                ScrollTo( i );
                            }
                        }
                    }
                    else if ( ccSys->pad[0].push & PAD_UP )
                    {
                        if ( sel != 0 )
                        {
                            keyWait = 2;
                            ccSeOn( 17 );
                            sel--;
                        }
                    }
                }
                else
                {
                    if ( ccSys->pad[0].push & saveData->assignPADok )
                    {
                        BookOfs[type][1] = 19;
                        ccSeOn( 16 );
                        isSubWinOpen = 1;
                        keyWait = 0;
                    }
                    if ( ccSys->pad[0].repeat & PAD_DOWN )
                    {
                        i = NextFriend( scrollInfo.allIndex + 1 );
                        keyWait = 2;
                        ccSeOn( 17 );
                        if ( i != -1 )
                        {
                            ScrollTo( i );
                        }
                    }
                    else if ( ccSys->pad[0].repeat & PAD_UP )
                    {
                        i = PrevFriend( scrollInfo.allIndex - 1 );
                        ccSeOn( 17 );
                        if ( i != -1 )
                        {
                            ScrollTo( i );
                            keyWait = 2;
                        }
                        else
                        {
                            ScrollTo( 0 );
                            sel--;
                        }
                    }
                }
            }
        }
        else
        {
            wait--;
        }
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        BookOfs[type][1] = 19;
        ccSeOn( 19 );
        cancelFlag = 1;
        isSubWinOpen = 0;
        keyWait = 0;
    }
}

/*
================
BOOK::CheckItemGet04
================
*/
void BOOK::CheckItemGet04()
{
    if ( isSubWinOpen == 0 && wait == 1 )
    {
        GetBookItem( Book40Item, checkValue[0], type, 0 );
        GetBookItem( Book41Item, checkValue[1], type, 1 );
    }
}

/*
================
BOOK::PadControl04
================
*/
void BOOK::PadControl04()
{
    int i;

    if ( isSubWinOpen == 0 )
    {
        if ( wait == 0 )
        {
            if ( msgDispFlag == 0 )
            {
                if ( sel != selMax )
                {
                    if ( keyWait != 0 )
                    {
                        keyWait--;
                    }
                    else if ( ccSys->pad[0].direct & PAD_DOWN )
                    {
                        if ( sel != selMax )
                        {
                            keyWait = 2;
                            ccSeOn( 17 );
                            sel++;
                            if ( sel == 1 )
                            {
                                i = NextEnemy( scrollInfo.allIndex );
                                if ( i == -1 )
                                {
                                    sel--;
                                }
                                else
                                {
                                    ScrollTo( i );
                                }
                            }
                        }
                    }
                    else if ( ccSys->pad[0].direct & PAD_UP )
                    {
                        if ( sel != 0 )
                        {
                            keyWait = 2;
                            ccSeOn( 17 );
                            sel--;
                        }
                    }
                }
                else
                {
                    if ( ccSys->pad[0].push & saveData->assignPADok )
                    {
                        ccSeOn( 16 );
                        isSubWinOpen = 1;
                        keyWait = 0;
                    }
                    if ( ccSys->pad[0].repeat & PAD_DOWN )
                    {
                        i = NextEnemy( scrollInfo.allIndex + 1 );
                        keyWait = 2;
                        ccSeOn( 17 );
                        if ( i != -1 )
                        {
                            ScrollTo( i );
                        }
                    }
                    else if ( ccSys->pad[0].repeat & PAD_UP )
                    {
                        i = PrevEnemy( scrollInfo.allIndex - 1 );
                        ccSeOn( 17 );
                        if ( i != -1 )
                        {
                            ScrollTo( i );
                            keyWait = 2;
                        }
                        else
                        {
                            ScrollTo( 0 );
                            sel--;
                        }
                    }
                }
            }
        }
        else
        {
            wait--;
        }
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        ccSeOn( 19 );
        cancelFlag = 1;
        isSubWinOpen = 0;
        keyWait = 0;
    }
}

/*
================
BOOK::PadControl05
================
*/
void BOOK::PadControl05()
{
    int i;

    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( sel != selMax )
            {
                if ( keyWait != 0 )
                {
                    keyWait--;
                }
                else if ( ccSys->pad[0].direct & PAD_DOWN )
                {
                    if ( sel != selMax )
                    {
                        keyWait = 2;
                        ccSeOn( 17 );
                        sel++;
                        if ( sel == 1 )
                        {
                            i = NextMember( scrollInfo.allIndex );
                            if ( i == -1 )
                            {
                                sel--;
                            }
                            else
                            {
                                ScrollTo( i );
                            }
                        }
                    }
                }
                else if ( ccSys->pad[0].direct & PAD_UP )
                {
                    if ( sel != 0 )
                    {
                        keyWait = 2;
                        ccSeOn( 17 );
                        sel--;
                    }
                }
            }
            else
            {
                if ( ccSys->pad[0].repeat & PAD_DOWN )
                {
                    i = NextMember( scrollInfo.allIndex + 1 );
                    keyWait = 2;
                    ccSeOn( 17 );
                    if ( i != -1 )
                    {
                        ScrollTo( i );
                    }
                }
                else if ( ccSys->pad[0].repeat & PAD_UP )
                {
                    i = PrevFriend( scrollInfo.allIndex - 1 );
                    ccSeOn( 17 );
                    if ( i != -1 )
                    {
                        ScrollTo( i );
                        keyWait = 2;
                    }
                    else
                    {
                        ScrollTo( 0 );
                        sel--;
                    }
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet05
================
*/
void BOOK::CheckItemGet05()
{
    if ( wait == 1 )
    {
        GetBookItem( Book50Item, checkValue[0], type, 0 );
    }
}

/*
================
BOOK::CheckItemGet06
================
*/
void BOOK::CheckItemGet06()
{
    if ( wait == 1 )
    {
        GetBookItem( Book60Item, checkValue[0], type, 0 );
        GetBookItem( Book61Item, checkValue[1], type, 1 );
        GetBookItem( Book62Item, checkValue[2], type, 2 );
    }
}

/*
================
BOOK::PadControl06
================
*/
void BOOK::PadControl06()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 2 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet07
================
*/
void BOOK::CheckItemGet07()
{
    if ( wait == 1 )
    {
        GetBookItem( Book70Item, checkValue[0], type, 0 );
        GetBookItem( Book71Item, checkValue[1], type, 1 );
        GetBookItem( Book72Item, checkValue[2], type, 2 );
    }
}

/*
================
BOOK::CheckItemGet08
================
*/
void BOOK::CheckItemGet08()
{
    if ( wait == 1 )
    {
        if ( isSubWinOpen != 0 )
        {
            if ( isSubWinOpen == 1 )
            {
                GetBookItem( Book80Item, checkValue[0], type, 0 );
            }
            else
            {
                GetBookItem( Book81Item, checkValue[0], type, 1 );
                GetBookItem( Book82Item, checkValue[1], type, 2 );
            }
        }
    }
}

/*
================
BOOK::PadControl07
================
*/
void BOOK::PadControl07()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 2 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::PadControl08
================
*/
void BOOK::PadControl08()
{
    int i;

    switch ( isSubWinOpen )
    {
    case 0:
        if ( wait == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 1 )
                {
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    ccSeOn( 17 );
                    sel--;
                }
            }
            if ( ccSys->pad[0].push & saveData->assignPADok )
            {
                if ( sel == 0 )
                {
                    ccSeOn( 16 );
                    BookOfs[type][0] = 40;
                    BookOfs[type][1] = 17;
                    BookOfs[type][2] = 13;
                    isSubWinOpen = 1;
                    wait = 15;
                }
                else
                {
                    sel = 0;
                    win->InitCursol( 0 );
                    scrollInfo.pageIndexNum = 8;
                    scrollInfo.allIndexNum = 16;
                    scrollInfo.pageIndex = 0;
                    scrollInfo.allIndex = 0;
                    scrollInfo.pageTop = 0;
                    ccSeOn( 16 );
                    BookOfs[type][0] = 40;
                    BookOfs[type][1] = 17;
                    BookOfs[type][2] = 12;
                    isSubWinOpen = 2;
                    wait = 15;
                }
            }
        }
        else
        {
            wait--;
        }
        break;
    case 1:
        if ( wait == 0 )
        {
            if ( ccSys->pad[0].push & saveData->assignPADcancel )
            {
                sel = 0;
                win->InitCursol( 0 );
                ccSeOn( 19 );
                BookOfs[type][0] = 80;
                BookOfs[type][1] = 12;
                BookOfs[type][2] = 4;
                isSubWinOpen = 0;
                cancelFlag = 1;
                keyWait = 0;
            }
        }
        else
        {
            wait--;
        }
        break;
    case 2:
        if ( wait == 0 )
        {
            if ( sel == 0 )
            {
                if ( ccSys->pad[0].push & saveData->assignPADcancel )
                {
                    sel = 0;
                    win->InitCursol( 0 );
                    ccSeOn( 19 );
                    BookOfs[type][0] = 80;
                    BookOfs[type][1] = 12;
                    BookOfs[type][2] = 4;
                    isSubWinOpen = 0;
                    cancelFlag = 1;
                    keyWait = 0;
                }
                else if ( ccSys->pad[0].repeat & PAD_DOWN )
                {
                    if ( sel != 1 )
                    {
                        keyWait = 2;
                        ccSeOn( 17 );
                        sel++;
                        if ( sel == 1 )
                        {
                            i = NextFood( scrollInfo.allIndex );
                            if ( i == -1 )
                            {
                                sel--;
                            }
                            else
                            {
                                ScrollTo( i );
                            }
                        }
                    }
                }
                else if ( ccSys->pad[0].direct & PAD_UP )
                {
                    if ( sel != 0 )
                    {
                        keyWait = 2;
                        ccSeOn( 17 );
                        sel--;
                    }
                }
            }
            else
            {
                if ( ccSys->pad[0].push & saveData->assignPADcancel )
                {
                    sel = 1;
                    ccSeOn( 19 );
                    BookOfs[type][0] = 80;
                    BookOfs[type][1] = 12;
                    BookOfs[type][2] = 4;
                    isSubWinOpen = 0;
                    win->InitCursol( 0 );
                    cancelFlag = 1;
                    keyWait = 0;
                }
                else if ( ccSys->pad[0].repeat & PAD_DOWN )
                {
                    i = NextFood( scrollInfo.allIndex + 1 );
                    keyWait = 2;
                    ccSeOn( 17 );
                    if ( i != -1 )
                    {
                        ScrollTo( i );
                    }
                }
                else if ( ccSys->pad[0].repeat & PAD_UP )
                {
                    i = PrevFood( scrollInfo.allIndex - 1 );
                    ccSeOn( 17 );
                    if ( i != -1 )
                    {
                        ScrollTo( i );
                        keyWait = 2;
                    }
                    else
                    {
                        keyWait = 2;
                        ScrollTo( 0 );
                        sel--;
                    }
                }
            }
        }
        else
        {
            wait--;
        }
        break;
    }
}

/*
================
ccGetFoodCount

The grandpa's food of an item number, the foods starting at item 26 (invented
name).
================
*/
static inline int ccGetFoodNum( int n )
{
    return saveData->pucciFoodCount[n];
}

static inline int ccFoodIndex( int id )
{
    return id - 26;
}

static inline int ccGetFoodCount( int id )
{
    return ccGetFoodNum( ccFoodIndex( id ) );
}

/*
================
ccGetInuTotal

The most the book can show once every dog has been found (invented name).
================
*/
static inline int ccGetInuTotal()
{
    for ( int i = 0; i < 9; i++ )
    {
        if ( !saveData->inuCount[i] )
        {
            return 0;
        }
    }
    return 999999999;
}

/*
================
ccGetFoodTotal

As ccGetInuTotal, over the grandpa's food (invented name).
================
*/
static inline int ccGetFoodTotal()
{
    for ( int i = 0; i < 16; i++ )
    {
        if ( !saveData->pucciFoodCount[i] )
        {
            return 0;
        }
    }
    return 999999999;
}

/*
================
ccCountFriend

The characters that have a page (invented name).
================
*/
static inline int ccCountFriend( CHARINFO *c )
{
    int num = 0;

    for ( int i = 0; i < 67; c++, i++ )
    {
        if ( c->isFriend != -1 )
        {
            num++;
        }
    }
    return num;
}

/*
================
ccGetFriendTotal

As ccGetInuTotal, over the friends list (invented name).
================
*/
static inline int ccGetFriendTotal( CHARINFO *c )
{
    for ( int i = 0; i < 67; c++, i++ )
    {
        if ( c->isFriend == -1 )
        {
            return 0;
        }
    }
    return 999999999;
}

/*
================
ccGetTradeTotal

As ccGetInuTotal, over the trades with every friend (invented name).
================
*/
static inline int ccGetTradeTotal( CHARINFO *c )
{
    if ( ccGetFriendTotal( c ) != 999999999 )
    {
        return 0;
    }
    for ( int i = 0; i < 67; c++, i++ )
    {
        if ( c->tradeNum <= 0 )
        {
            return 0;
        }
    }
    return 999999999;
}

/*
================
ccCountEnemy

The enemies that have been slain at least once (invented name).
================
*/
static inline int ccCountEnemy( ENEMYINFO *e )
{
    int num = 0;

    for ( int i = 0; i < 303; e++, i++ )
    {
        if ( e->killCnt )
        {
            num++;
        }
    }
    return num;
}

/*
================
ccGetEnemyTotal

As ccGetInuTotal, over the enemy list (invented name).
================
*/
static inline int ccGetEnemyTotal( ENEMYINFO *e )
{
    for ( int i = 0; i < 303; e++, i++ )
    {
        if ( !e->killCnt )
        {
            return 0;
        }
    }
    return 999999999;
}

/*
================
BOOK::Disp02
================
*/
#ifdef NON_MATCHING // 00413590 Disp02__4BOOKFv OPEN: 113 of 813 words, register/schedule: retail takes the title y after the strlen call and type*12 from before it, ours takes y first; this and num sit in each other's saved registers
void BOOK::Disp02()
{
    char s0[128];
    char s1[128];
    char help[128];
    char str[128];
    int num;
    int y;
    int x;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( help, 0, sizeof( help ) );
    memset( str, 0, sizeof( str ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle2 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle2, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    if ( sel == 0 )
    {
        curX = x;
        curY = y;
    }
    num = saveData->circleCount;
    checkValue[0] = CheckBookLimit( 0, num );
    msg[1]->SetPosInt( x, y );
    if ( countOver )
    {
        SetSpriteColor( msg[1], 18 );
    }
    else
    {
        SetSpriteColor( msg[1], 7 );
    }
    msg[1]->Disp( bookMagicCircleMsg, -1, 1.0f, 1.0f );
    msg[2]->SetPosInt( x + ccKanjiStrWidth( bookMagicCircleAllOpenMsg2, 0 ) + 28, y );
    if ( countOver )
    {
        SetSpriteColor( msg[1], 18 );
    }
    else
    {
        SetSpriteColor( msg[1], 7 );
    }
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[2]->SetKt( 1 );
    if ( countOver )
    {
        SetSpriteColor( msg[2], 18 );
    }
    msg[2]->Disp( s1, -1, 1.0f, 1.0f );
    msg[2]->SetKt( 0 );
    if ( helpDisp && sel == 0 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp20.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp20, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 1 )
    {
        curX = x;
        curY = y + 20;
    }
    num = saveData->circleCompleteFieldCount;
    checkValue[1] = CheckBookLimit( 1, num );
    msg[3]->SetPosInt( x, y + 20 );
    if ( countOver )
    {
        SetSpriteColor( msg[3], 18 );
    }
    else
    {
        SetSpriteColor( msg[3], 7 );
    }
    msg[3]->Disp( bookMagicCircleAllOpenMsg, -1, 1.0f, 1.0f );
    msg[4]->SetPosInt( x + ccKanjiStrWidth( bookMagicCircleAllOpenMsg2, 0 ) + 28, y + 20 );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[4]->SetKt( 1 );
    if ( countOver )
    {
        SetSpriteColor( msg[4], 18 );
    }
    else
    {
        SetSpriteColor( msg[4], 7 );
    }
    msg[4]->Disp( s1, -1, 1.0f, 1.0f );
    msg[4]->SetKt( 0 );
    if ( helpDisp && sel == 1 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp21.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp21, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 2 )
    {
        curX = x;
        curY = y + 40;
    }
    num = saveData->circleCompleteDungeonCount;
    checkValue[2] = CheckBookLimit( 2, num );
    msg[5]->SetPosInt( x, y + 40 );
    if ( countOver )
    {
        SetSpriteColor( msg[5], 18 );
    }
    else
    {
        SetSpriteColor( msg[5], 7 );
    }
    msg[5]->Disp( bookMagicCircleAllOpenMsg2, -1, 1.0f, 1.0f );
    msg[6]->SetPosInt( x + ccKanjiStrWidth( bookMagicCircleAllOpenMsg2, 0 ) + 28, y + 40 );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[6]->SetKt( 1 );
    if ( countOver )
    {
        SetSpriteColor( msg[6], 18 );
    }
    else
    {
        SetSpriteColor( msg[6], 7 );
    }
    msg[6]->Disp( s1, -1, 1.0f, 1.0f );
    msg[6]->SetKt( 0 );
    if ( helpDisp && sel == 2 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp22.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp22, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
}
#endif

/*
================
BOOK::Disp03
================
*/
#ifdef NON_MATCHING // 00414250 Disp03__4BOOKFv OPEN: 939 of 1359 words, size: retail moves the trade-count x through a second register, keeps num in a saved register for itoa_ns and has one nop more at the friend-total loop end; also the title y as in Disp01
void BOOK::Disp03()
{
    char s0[128];
    char s1[128];
    char help[128];
    int charNum;
    int tradeNum;
    int num;
    int y;
    int x;
    int i;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( help, 0, sizeof( help ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle3 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle3, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    if ( isSubWinOpen == 0 )
    {
        y += 60;
        tradeNum = 0;
        for ( i = 0; i < 67; i++ )
        {
            tradeNum += charData[i].tradeNum;
        }
        for ( i = 0; i < scrollInfo.pageIndexNum; y += 20, i++ )
        {
            msg[i]->SetPosInt( x, y );
            SetSpriteColor( msg[i], 7 );
            if ( charData[i + scrollInfo.pageTop].isFriend == -1 )
            {
                SetSpriteColor( msg[i], 16 );
            }
            if ( sel == 2 && scrollInfo.allIndex == i + scrollInfo.pageTop )
            {
                curX = x;
                curY = y;
            }
            sprintf( s0, "     %s", charData[i + scrollInfo.pageTop].name );
            strcpy( s1, (char *)s0 );
            msg[i]->Disp( s1, -1, 1.0f, 1.0f );
            msg[i + scrollInfo.pageIndexNum]->SetPosInt( x, y );
            SetSpriteColor( msg[i + scrollInfo.pageIndexNum], 7 );
            if ( charData[i + scrollInfo.pageTop].isFriend == -1 )
            {
                SetSpriteColor( msg[i + scrollInfo.pageIndexNum], 16 );
            }
            sprintf( s0, "%.2d:                       %2d", i + scrollInfo.pageTop + 1, charData[i + scrollInfo.pageTop].tradeNum );
            strcpy( s1, (char *)s0 );
            msg[i + scrollInfo.pageIndexNum]->SetKt( 1 );
            msg[i + scrollInfo.pageIndexNum]->Disp( s1, -1, 1.0f, 1.0f );
            msg[i + scrollInfo.pageIndexNum]->SetKt( 0 );
        }
        now = scrollInfo.allIndex;
        charNum = ccCountFriend( charData );
        checkValue[0] = CheckBookLimit( 0, charNum );
        y = BookOfs[type][0] + 50;
        if ( sel == 0 )
        {
            curX = x;
            curY = y;
        }
        msg[scrollInfo.pageIndexNum * 2]->SetPosInt( x, y );
        if ( countOver )
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2], 18 );
        }
        else
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2], 7 );
        }
        msg[scrollInfo.pageIndexNum * 2]->Disp( bookCharList, -1, 1.0f, 1.0f );
        msg[scrollInfo.pageIndexNum * 2 + 1]->SetPosInt( x + ccKanjiStrWidth( bookTradeTotal, 0 ), y );
        if ( countOver )
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2 + 1], 18 );
        }
        else
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2 + 1], 7 );
        }
        itoa( s0, charNum );
        strcat( s0, "/67" );
        msg[scrollInfo.pageIndexNum * 2 + 1]->SetKt( 1 );
        strcpy( s1, (char *)s0 );
        msg[scrollInfo.pageIndexNum * 2 + 1]->Disp( s1, -1, 1.0f, 1.0f );
        msg[scrollInfo.pageIndexNum * 2 + 1]->SetKt( 0 );
        if ( helpDisp && sel == 0 )
        {
            if ( !countOver )
            {
                sprintf( s0, "%s%d%s", bookCharMsg0, charNum, bookCharMsg1 );
                strcpy( help, (char *)s0 );
                BookHelp30.str[1] = help;
                BookHelp30.str[2] = 0;
                BookHelp30.str[3] = 0;
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookHelp30, 0 );
                }
            }
            else if ( !wait )
            {
                BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
                }
            }
        }
        if ( !countOver && volumeNum == 4 )
        {
            if ( ccGetFriendTotal( charData ) == 999999999 )
            {
                checkValue[2] = 999999999;
            }
        }
        if ( sel == 1 )
        {
            curX = x;
            curY = y + 20;
        }
        checkValue[1] = CheckBookLimit( 1, tradeNum );
        if ( !countOver && volumeNum == 4 )
        {
            if ( ccGetTradeTotal( charData ) == 999999999 )
            {
                checkValue[3] = 999999999;
            }
        }
        msg[scrollInfo.pageIndexNum * 2 + 2]->SetPosInt( x, y + 20 );
        if ( countOver )
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2 + 2], 18 );
        }
        else
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2 + 2], 7 );
        }
        msg[scrollInfo.pageIndexNum * 2 + 2]->Disp( bookTradeTotal, -1, 1.0f, 1.0f );
        msg[scrollInfo.pageIndexNum * 2 + 3]->SetPosInt( x + ccKanjiStrWidth( bookTradeTotal, 0 ) + 24, y + 20 );
        if ( countOver )
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2 + 3], 18 );
        }
        else
        {
            SetSpriteColor( msg[scrollInfo.pageIndexNum * 2 + 3], 7 );
        }
        sprintf( s0, "%4d", tradeNum );
        msg[scrollInfo.pageIndexNum * 2 + 3]->SetKt( 1 );
        strcpy( s1, (char *)s0 );
        msg[scrollInfo.pageIndexNum * 2 + 3]->Disp( s1, -1, 1.0f, 1.0f );
        msg[scrollInfo.pageIndexNum * 2 + 3]->SetKt( 0 );
        if ( helpDisp && sel == 1 )
        {
            if ( !countOver )
            {
                sprintf( s0, "%s%d%s", bookTradeMsg0, tradeNum, bookTradeMsg1 );
                strcpy( help, (char *)s0 );
                BookHelp30.str[1] = help;
                BookHelp30.str[2] = 0;
                BookHelp30.str[3] = 0;
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookHelp30, 0 );
                }
            }
            else if ( !wait )
            {
                BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
                }
            }
        }
        num = charData[now].tradeNum;
        if ( helpDisp && sel == 2 )
        {
            itoa_ns( s0, num );
            strcpy( s1, (char *)s0 );
            strcpy( help, bookTradeMsg2 );
            strcat( help, s1 );
            strcat( help, bookTradeMsg3 );
            strcat( help, charData[now].name );
            strcat( help, "." );
            BookHelp30.str[1] = help;
            BookHelp30.str[2] = bookCharMsg2;
            BookHelp30.str[3] = 0;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp30, 0 );
                button->SetPos( 61.0f, 396.0f );
                button->DispButton( 3 );
            }
        }
        y = BookOfs[type][0] + 90;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 34;
        win->SetPosInt( x, y );
        win->DispLineH( 13 );
    }
    else
    {
        msg[1]->SetPosInt( x, y );
        SetSpriteColor( msg[1], 7 );
        msg[1]->Disp( charData[now].name, -1, 1.0f, 1.0f );
        if ( charData[now].isOnline > 0 )
        {
            msg[2]->SetPosInt( x + 196, y );
            SetSpriteColor( msg[2], 2 );
            msg[2]->Disp( bookOnLine, -1, 1.0f, 1.0f );
        }
        x = ( BookOfs[type][1] + 2 ) * 14;
        msg[3]->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTradeItem ) / 2 * 14 ) / 2, y + 20 );
        SetSpriteColor( msg[3], 17 );
        msg[3]->Disp( bookTradeItem, -1, 1.0f, 1.0f );
        y += 40;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
        for ( i = 0; i < 8; y += 20, i++ )
        {
            msg[4 + i]->SetPosInt( x, y );
            SetSpriteColor( msg[4 + i], 7 );
            if ( charData[now].item[i].id != -1 )
            {
                msg[4 + i]->Disp( ccGetItemName( &charData[now].item[i] ), -1, 1.0f, 1.0f );
            }
            msg[12 + i]->SetPosInt( x + 140, y );
            SetSpriteColor( msg[12 + i], 7 );
            if ( charData[now].item[i + 8].id == -1 )
            {
                continue;
            }
            msg[12 + i]->Disp( ccGetItemName( &charData[now].item[i + 8] ), -1, 1.0f, 1.0f );
        }
        BookHelp30.str[1] = bookBackMsg;
        BookHelp30.str[2] = 0;
        BookHelp30.str[3] = 0;
        ccMsg->DispMsg( &BookHelp30, 0 );
        button->SetPos( 61.0f, 372.0f );
        button->DispButton( 0 );
    }
}
#endif

/*
================
BOOK::Disp04
================
*/
#ifdef NON_MATCHING // 00415790 Disp04__4BOOKFv OPEN: 691 of 1656 words, size: retail compares SP with 10000 and does nothing with the result (this compiler drops an empty if), has one nop more in the item loop and loads saveData before scaling the index; also the title y as in Disp01
void BOOK::Disp04()
{
    WORDPARAM *wordparam;
    char s0[128];
    char s1[128];
    char help[128];
    int sp;
    int hp;
    int killNum;
    int enemyNum;
    int category;
    int id;
    int num;
    int y;
    int x;
    int i;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( help, 0, sizeof( help ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle4 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle4, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    y += 40;
    if ( isSubWinOpen == 0 )
    {
        for ( i = 1; i < scrollInfo.pageIndexNum + 1; y += 20, i++ )
        {
            msg[i]->SetPosInt( x, y );
            SetSpriteColor( msg[i], 7 );
            if ( !enemyData[i + scrollInfo.pageTop - 1].killCnt )
            {
                SetSpriteColor( msg[i], 16 );
            }
            if ( sel == 1 && scrollInfo.allIndex == i - 1 + scrollInfo.pageTop )
            {
                curX = x;
                curY = y;
            }
            sprintf( s0, "      %s", enemyData[i + scrollInfo.pageTop - 1].name );
            msg[i]->Disp( s0, -1, 1.0f, 1.0f );
            msg[i + scrollInfo.pageIndexNum]->SetPosInt( x, y );
            SetSpriteColor( msg[i + scrollInfo.pageIndexNum], 7 );
            if ( !enemyData[i + scrollInfo.pageTop - 1].killCnt )
            {
                SetSpriteColor( msg[i + scrollInfo.pageIndexNum], 16 );
            }
            sprintf( s0, "%.3d:                      %2d", i + scrollInfo.pageTop, enemyData[i + scrollInfo.pageTop - 1].killCnt );
            strcpy( s1, (char *)s0 );
            msg[i + scrollInfo.pageIndexNum]->SetKt( 1 );
            msg[i + scrollInfo.pageIndexNum]->Disp( s1, -1, 1.0f, 1.0f );
            msg[i + scrollInfo.pageIndexNum]->SetKt( 0 );
        }
        now = scrollInfo.allIndex;
        killNum = ccCountEnemy( enemyData );
        checkValue[0] = CheckBookLimit( 0, killNum );
        y = BookOfs[type][0] + 50;
        // retail asks for the total twice and uses only the second answer
        enemyNum = ccGetEnemyTotal( enemyData );
        checkValue[1] = ccGetEnemyTotal( enemyData );
        msg[0]->SetPosInt( x, y );
        if ( !countOver )
        {
            SetSpriteColor( msg[0], 7 );
        }
        else
        {
            SetSpriteColor( msg[0], 18 );
        }
        sprintf( s0, "%s       %4d/%d", bookEnemyList, killNum, 303 );
        strcpy( s1, (char *)s0 );
        msg[0]->SetKt( 1 );
        msg[0]->Disp( s1, -1, 1.0f, 1.0f );
        msg[0]->SetKt( 0 );
        if ( sel == 0 )
        {
            curX = x;
            curY = y;
        }
        if ( helpDisp && sel == 0 )
        {
            if ( !countOver )
            {
                sprintf( s0, "%s%d%s", bookEnemyListMsg0, killNum, bookEnemyListMsg1 );
                strcpy( help, (char *)s0 );
                BookHelp40.str[1] = help;
                BookHelp40.str[2] = bookEnemyListMsg2;
                BookHelp40.str[3] = 0;
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookHelp40, 0 );
                }
            }
            else if ( !wait )
            {
                BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
                }
            }
        }
        if ( helpDisp && sel )
        {
            itoa_ns( s0, enemyData[now].killCnt );
            strcpy( s1, (char *)s0 );
            strcpy( help, bookEnemySlainMsg0 );
            strcat( help, enemyData[now].name );
            strcat( help, " " );
            strcat( help, s1 );
            strcat( help, bookEnemySlainMsg1 );
            BookHelp40.str[1] = help;
            BookHelp40.str[2] = bookCharMsg2;
            BookHelp40.str[3] = 0;
            ccMsg->DispMsg( &BookHelp40, 0 );
            button->SetPos( 61.0f, 396.0f );
            button->DispButton( 3 );
        }
        y = BookOfs[type][0] + 70;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 34;
        win->SetPosInt( x, y );
        win->DispLineH( 13 );
    }
    else
    {
        msg[1]->SetPosInt( x + 42, y );
        SetSpriteColor( msg[1], 7 );
        strcpy( s0, bookEnemyName );
        strcat( s0, enemyData[now].name );
        msg[1]->Disp( s0, -1, 1.0f, 1.0f );
        msg[2]->SetPosInt( x, y + 40 );
        SetSpriteColor( msg[2], 7 );
        msg[2]->Disp( bookEnemyData, -1, 1.0f, 1.0f );
        msg[3]->SetPosInt( x, y + 60 );
        SetSpriteColor( msg[3], 7 );
        msg[3]->Disp( bookEnemyLevel, -1, 1.0f, 1.0f );
        msg[4]->SetPosInt( x + 56, y + 60 );
        SetSpriteColor( msg[4], 7 );
        itoa( s0, enemyTbl[now].param.base.level );
        strcpy( s1, (char *)s0 );
        msg[4]->Disp( s1, -1, 1.0f, 1.0f );
        msg[5]->SetPosInt( x, y + 80 );
        SetSpriteColor( msg[5], 7 );
        msg[5]->Disp( bookEnemyHP, -1, 1.0f, 1.0f );
        msg[6]->SetPosInt( x + 56, y + 80 );
        SetSpriteColor( msg[6], 7 );
        hp = enemyTbl[now].param.maxHP;
        if ( hp >= 10000 )
        {
            memset( s0, 0, sizeof( s0 ) );
            hp %= 10000;
            s0[0] = cheatHpStr[hp / 1000];
            hp %= 1000;
            s0[1] = cheatHpStr[hp / 100];
            hp %= 100;
            s0[2] = cheatHpStr[hp / 10];
            hp %= 10;
            s0[3] = cheatHpStr[hp];
            s0[4] = 0;
            strcpy( s1, (char *)s0 );
        }
        else
        {
            itoa( s0, hp );
            strcpy( s1, (char *)s0 );
        }
        msg[6]->Disp( s1, -1, 1.0f, 1.0f );
        msg[7]->SetPosInt( x, y + 100 );
        SetSpriteColor( msg[7], 7 );
        msg[7]->Disp( bookEnemySP, -1, 1.0f, 1.0f );
        msg[8]->SetPosInt( x + 56, y + 100 );
        SetSpriteColor( msg[8], 7 );
        sp = enemyTbl[now].param.maxSP;
        // retail compares SP against the cheat limit and does nothing with it
        if ( sp < 10000 )
        {
        }
        itoa( s0, sp );
        itoa( s0, sp );
        strcpy( s1, (char *)s0 );
        msg[8]->Disp( s1, -1, 1.0f, 1.0f );
        msg[9]->SetPosInt( x, y + 140 );
        SetSpriteColor( msg[9], 7 );
        msg[9]->Disp( bookEnemySKILL, -1, 1.0f, 1.0f );
        msg[10]->SetPosInt( x, y + 160 );
        SetSpriteColor( msg[10], 7 );
        id = enemyTbl[now].skill.mag0;
        if ( id )
        {
            msg[10]->Disp( skillTbl[id].name, -1, 1.0f, 1.0f );
        }
        else
        {
            msg[10]->Disp( bookNothing, -1, 1.0f, 1.0f );
        }
        msg[11]->SetPosInt( x, y + 180 );
        SetSpriteColor( msg[11], 7 );
        id = enemyTbl[now].skill.mag1;
        if ( id )
        {
            msg[11]->Disp( skillTbl[id].name, -1, 1.0f, 1.0f );
        }
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
        y = BookOfs[type][0] + 50;
        msg[12]->SetPosInt( x + 126, y + 40 );
        SetSpriteColor( msg[12], 7 );
        msg[12]->Disp( bookEnemyItem, -1, 1.0f, 1.0f );
        y += 60;
        for ( i = 0; i < 3; y += 20, i++ )
        {
            msg[13 + i]->SetPosInt( x + 126, y );
            SetSpriteColor( msg[13 + i], 7 );
            num = enemyTbl[now].param.item[i];
            if ( num )
            {
                category = ( num & 0xffff0000 ) >> 16;
                msg[13 + i]->Disp( ccGetItemName( category, num & 0xffff ), -1, 1.0f, 1.0f );
            }
            else if ( !i )
            {
                msg[13 + i]->Disp( bookNothing, -1, 1.0f, 1.0f );
            }
        }
        y = BookOfs[type][0] + 70;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 34;
        win->SetPosInt( x, y );
        win->DispLineH( 14 );
        y = BookOfs[type][0] + 170;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 34;
        win->SetPosInt( x, y );
        win->DispLineH( 6 );
        y = BookOfs[type][0] + 77;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 140;
        win->SetPosInt( x, y );
        win->DispLineV( 7 );
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 35;
        y = BookOfs[type][0] + 250;
        msg[16]->SetPosInt( x, y );
        SetSpriteColor( msg[16], 18 );
        if ( enemyTbl[now].param.maxPP == -1 )
        {
            msg[16]->Disp( bookEnemyWeak0, -1, 1.0f, 1.0f );
        }
        else if ( enemyTbl[now].param.pDefPP < enemyTbl[now].param.mDefPP )
        {
            msg[16]->Disp( bookEnemyWeak1, -1, 1.0f, 1.0f );
        }
        else
        {
            msg[16]->Disp( bookEnemyWeak2, -1, 1.0f, 1.0f );
        }
        BookHelp40.str[1] = bookEnemyEncountMsg0;
        {
            short *id = saveData->enemyKillArea[now];

            strcpy( s0, "#B" );
            strcat( s0, bookServer[id[0]] );
            strcat( s0, " " );
            wordparam = worldman->GetWordParamPtr( id[1] );
            strcat( s0, wordparam->word );
            strcat( s0, " " );
            wordparam = worldman->GetWordParamPtr( id[2] );
            strcat( s0, wordparam->word );
            strcat( s0, " " );
            wordparam = worldman->GetWordParamPtr( id[3] );
            strcat( s0, wordparam->word );
            strcat( s0, "#W" );
        }
        BookHelp40.str[1] = bookEnemyEncountMsg0;
        BookHelp40.str[2] = s0;
        BookHelp40.str[3] = bookBackMsg;
        ccMsg->DispMsg( &BookHelp40, 0 );
        button->SetPos( 71.0f, 416.0f );
        button->DispButton( 0 );
    }
}
#endif

/*
================
BOOK::Disp05
================
*/
#ifdef NON_MATCHING // 00417170 Disp05__4BOOKFv OPEN: 87 of 770 words, register/schedule: retail takes the title y after the strlen call and type*12 from before it, ours takes y first; num is recorded and nothing uses it here
void BOOK::Disp05()
{
    char s0[128];
    char s1[128];
    char s2[128];
    char s3[128];
    char s4[128];
    char time[128];
    int money = 0;
    int sec;
    int min;
    int hour;
    int num;
    int y;
    int x;
    int i;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( s2, 0, sizeof( s2 ) );
    memset( s3, 0, sizeof( s3 ) );
    memset( s4, 0, sizeof( s4 ) );
    memset( time, 0, sizeof( time ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle5 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle5, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    y += 40;
    for ( i = 1; i < scrollInfo.pageIndexNum + 1; y += 20, i++ )
    {
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
        if ( sel == 1 && scrollInfo.allIndex == i - 1 + scrollInfo.pageTop )
        {
            now = scrollInfo.allIndex;
            curX = x;
            curY = y;
        }
        msg[i + 1]->SetPosInt( x, y );
        SetSpriteColor( msg[i + 1], 7 );
        if ( charData[scrollInfo.pageTop + i - 1].isFriend == -1 )
        {
            SetSpriteColor( msg[i + 1], 0 );
        }
        msg[i + 1]->Disp( charData[scrollInfo.pageTop + i - 1].name, -1, 1.0f, 1.0f );
        msg[i + scrollInfo.pageIndexNum + 1]->SetPosInt( x + 154, y );
        sprintf( s0, "%7d", charData[scrollInfo.pageTop + i - 1].present );
        strcpy( s1, (char *)s0 );
        strcat( s1, bookGP );
        SetSpriteColor( msg[i + scrollInfo.pageIndexNum + 1], 7 );
        if ( charData[scrollInfo.pageTop + i - 1].isFriend == -1 )
        {
            SetSpriteColor( msg[i + scrollInfo.pageIndexNum + 1], 0 );
        }
        msg[i + scrollInfo.pageIndexNum + 1]->SetKt( 1 );
        msg[i + scrollInfo.pageIndexNum + 1]->Disp( s1, -1, 1.0f, 1.0f );
        msg[i + scrollInfo.pageIndexNum + 1]->SetKt( 0 );
    }
    for ( i = 0; i < 17; i++ )
    {
        money += charData[i].present;
    }
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    if ( sel == 0 )
    {
        curX = x;
        curY = y;
    }
    checkValue[0] = CheckBookLimit( 0, money );
    msg[0]->SetPosInt( x, y );
    if ( !countOver )
    {
        SetSpriteColor( msg[0], 7 );
        SetSpriteColor( msg[1], 7 );
    }
    else
    {
        SetSpriteColor( msg[0], 18 );
        SetSpriteColor( msg[1], 18 );
    }
    msg[0]->Disp( bookPresentTotal, -1, 1.0f, 1.0f );
    sprintf( s0, "%9d%s", money, bookGP );
    msg[1]->SetPosInt( x + 138, y );
    msg[1]->SetKt( 1 );
    msg[1]->Disp( s0, -1, 1.0f, 1.0f );
    msg[1]->SetKt( 0 );
    if ( helpDisp && sel == 0 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%s%d%s%s", bookPresentTotal2, money, bookGP, "." );
            strcpy( s1, (char *)s0 );
            BookHelp50.str[1] = s1;
            BookHelp50.str[2] = 0;
            BookHelp50.str[3] = 0;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp50, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( helpDisp && sel != 0 )
    {
        sec = charData[now].partyTime;
        hour = sec / 3600;
        min = sec % 3600 / 60;
        sec %= 60;
        if ( sec == 60 )
        {
            min++;
            sec = 0;
        }
        if ( min == 60 )
        {
            hour++;
            min = 0;
        }
        memset( s0, 0, sizeof( s0 ) );
        memset( s1, 0, sizeof( s1 ) );
        memset( s2, 0, sizeof( s2 ) );
        memset( s3, 0, sizeof( s3 ) );
        memset( time, 0, sizeof( time ) );
        sprintf( s0, "%s%d%s%s", bookPresent2, charData[now].present, bookGP, "." );
        strcpy( s1, (char *)s0 );
        sprintf( time, "%d:%.2d:%.2d", hour, min, sec );
        sprintf( s0, "%s%s%s", bookPlayTime, time, bookTime );
        strcpy( s2, (char *)s0 );
        sprintf( s0, "%s%d%s", bookFriendly, charData[now].friendship, bookFriendly1 );
        strcpy( s3, (char *)s0 );
        BookHelp50.str[1] = s1;
        BookHelp50.str[2] = s2;
        BookHelp50.str[3] = s3;
        if ( !msgDispFlag )
        {
            ccMsg->DispMsg( &BookHelp50, 0 );
        }
    }
    y = BookOfs[type][0] + 70;
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 34;
    win->SetPosInt( x, y );
    win->DispLineH( 13 );
}
#endif

/*
================
BOOK::Disp06
================
*/
#ifdef NON_MATCHING // 00417d80 Disp06__4BOOKFv OPEN: 115 of 823 words, register/schedule: retail takes the title y after the strlen call and type*12 from before it, ours takes y first; this and num sit in each other's saved registers (a short num gives 24 words, but the debug info says int)
void BOOK::Disp06()
{
    char s0[128];
    char s1[128];
    char help[128];
    int num;
    int y;
    int x;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( help, 0, sizeof( help ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle6 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle6, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    msg[1]->SetPosInt( x, y );
    if ( sel == 0 )
    {
        curX = x;
        curY = y;
    }
    num = saveData->itemBoxCount;
    checkValue[0] = CheckBookLimit( 0, num );
    if ( countOver )
    {
        SetSpriteColor( msg[1], 18 );
    }
    else
    {
        SetSpriteColor( msg[1], 7 );
    }
    msg[1]->Disp( bookBoxOpen, -1, 1.0f, 1.0f );
    msg[2]->SetPosInt( x + 250, y );
    if ( sel == 0 )
    {
        SetSpriteColor( msg[2], 6 );
    }
    else
    {
        SetSpriteColor( msg[2], 7 );
    }
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[2]->SetKt( 1 );
    if ( countOver )
    {
        SetSpriteColor( msg[2], 18 );
    }
    else
    {
        SetSpriteColor( msg[2], 7 );
    }
    msg[2]->Disp( s1, -1, 1.0f, 1.0f );
    msg[2]->SetKt( 0 );
    if ( helpDisp && sel == 0 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp60.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp60, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 1 )
    {
        curX = x;
        curY = y + 20;
    }
    num = saveData->itemObjCount;
    checkValue[1] = CheckBookLimit( 1, num );
    msg[3]->SetPosInt( x, y + 20 );
    if ( countOver )
    {
        SetSpriteColor( msg[3], 18 );
    }
    else
    {
        SetSpriteColor( msg[3], 7 );
    }
    msg[3]->Disp( bookBreakCnt, -1, 1.0f, 1.0f );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[4]->SetKt( 1 );
    msg[4]->SetPosInt( x + 250, y + 20 );
    SetSpriteColor( msg[4], 7 );
    if ( countOver )
    {
        SetSpriteColor( msg[4], 18 );
    }
    else
    {
        SetSpriteColor( msg[4], 7 );
    }
    msg[4]->Disp( s1, -1, 1.0f, 1.0f );
    msg[4]->SetKt( 0 );
    if ( helpDisp && sel == 1 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp61.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp61, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 2 )
    {
        curX = x;
        curY = y + 40;
    }
    num = saveData->itemIdolCount;
    checkValue[2] = CheckBookLimit( 2, num );
    msg[5]->SetPosInt( x, y + 40 );
    if ( countOver )
    {
        SetSpriteColor( msg[5], 18 );
    }
    else
    {
        SetSpriteColor( msg[5], 7 );
    }
    msg[5]->Disp( bookIdolCnt, -1, 1.0f, 1.0f );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[6]->SetKt( 1 );
    msg[6]->SetPosInt( x + 250, y + 40 );
    if ( countOver )
    {
        SetSpriteColor( msg[6], 18 );
    }
    else
    {
        SetSpriteColor( msg[6], 7 );
    }
    msg[6]->Disp( s1, -1, 1.0f, 1.0f );
    msg[6]->SetKt( 0 );
    if ( helpDisp && sel == 2 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookCnt1 );
            strcat( help, s1 );
            strcat( help, bookCnt2 );
            BookHelp62.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp62, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
}
#endif

/*
================
BOOK::Disp07
================
*/
#ifdef NON_MATCHING // 00418a60 Disp07__4BOOKFv OPEN: 117 of 821 words, register/schedule: retail takes the title y after the strlen call and type*12 from before it, ours takes y first; this and num sit in each other's saved registers
void BOOK::Disp07()
{
    char s0[128];
    char s1[128];
    char help[128];
    int num;
    int y;
    int x;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( help, 0, sizeof( help ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle7 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle7, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    msg[7]->SetPosInt( x, y );
    SetSpriteColor( msg[7], 7 );
    msg[7]->Disp( bookFountain, -1, 1.0f, 1.0f );
    if ( sel == 0 )
    {
        curX = x;
        curY = y + 20;
    }
    num = saveData->fountainCount[0];
    checkValue[0] = CheckBookLimit( 0, num );
    msg[1]->SetPosInt( x, y + 20 );
    if ( countOver )
    {
        SetSpriteColor( msg[1], 18 );
    }
    else
    {
        SetSpriteColor( msg[1], 7 );
    }
    msg[1]->Disp( bookMush, -1, 1.0f, 1.0f );
    msg[2]->SetPosInt( x + 168, y + 20 );
    if ( countOver )
    {
        SetSpriteColor( msg[2], 18 );
    }
    else
    {
        SetSpriteColor( msg[2], 7 );
    }
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[2]->SetPosInt( x + 182, y + 20 );
    msg[2]->SetKt( 1 );
    msg[2]->Disp( s1, -1, 1.0f, 1.0f );
    msg[2]->SetKt( 0 );
    if ( helpDisp && sel == 0 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookEncountMsg );
            strcat( help, s1 );
            strcat( help, bookEncountMsg2 );
            BookHelp70.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp70, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 1 )
    {
        curX = x;
        curY = y + 40;
    }
    num = saveData->fountainCount[1];
    checkValue[1] = CheckBookLimit( 1, num );
    msg[3]->SetPosInt( x, y + 40 );
    if ( countOver )
    {
        SetSpriteColor( msg[3], 18 );
    }
    else
    {
        SetSpriteColor( msg[3], 7 );
    }
    msg[3]->Disp( bookGranpa, -1, 1.0f, 1.0f );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[4]->SetPosInt( x + 182, y + 40 );
    msg[4]->SetKt( 1 );
    if ( countOver )
    {
        SetSpriteColor( msg[4], 18 );
    }
    else
    {
        SetSpriteColor( msg[4], 7 );
    }
    msg[4]->Disp( s1, -1, 1.0f, 1.0f );
    msg[4]->SetKt( 0 );
    if ( helpDisp && sel == 1 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookEncountMsg );
            strcat( help, s1 );
            strcat( help, bookEncountMsg2 );
            BookHelp71.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp71, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
    if ( sel == 2 )
    {
        curX = x;
        curY = y + 80;
    }
    num = saveData->symbolCount;
    checkValue[2] = CheckBookLimit( 2, num );
    msg[5]->SetPosInt( x, y + 80 );
    if ( countOver )
    {
        SetSpriteColor( msg[5], 18 );
    }
    else
    {
        SetSpriteColor( msg[5], 7 );
    }
    msg[5]->Disp( bookSymbl, -1, 1.0f, 1.0f );
    sprintf( s0, "%5d", num );
    strcpy( s1, (char *)s0 );
    msg[6]->SetPosInt( x + 182, y + 80 );
    msg[6]->SetKt( 1 );
    if ( countOver )
    {
        SetSpriteColor( msg[6], 18 );
    }
    else
    {
        SetSpriteColor( msg[6], 7 );
    }
    msg[6]->Disp( s1, -1, 1.0f, 1.0f );
    msg[6]->SetKt( 0 );
    if ( helpDisp && sel == 2 )
    {
        if ( !countOver )
        {
            sprintf( s0, "%d", num );
            strcpy( s1, (char *)s0 );
            strcat( s1, bookCnt0 );
            strcpy( help, bookEncountMsg );
            strcat( help, s1 );
            strcat( help, bookEncountMsg2 );
            BookHelp72.str[3] = help;
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookHelp72, 0 );
            }
        }
        else if ( !wait )
        {
            BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
            if ( !msgDispFlag )
            {
                ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
            }
        }
    }
}
#endif

/*
================
BOOK::Disp08
================
*/
#ifdef NON_MATCHING // 00419740 Disp08__4BOOKFv OPEN: 43 of 1108 words, register/schedule: the inu total loop swaps i and saveData, and retail loads saveData before subtracting the first food item number; also the title y as in Disp01
void BOOK::Disp08()
{
    char s0[128];
    char s1[128];
    char s2[128];
    ccNpcParam *inu;
    int foodTotal;
    int num;
    int y;
    int x;
    int i;

    memset( s0, 0, sizeof( s0 ) );
    memset( s1, 0, sizeof( s1 ) );
    memset( s2, 0, sizeof( s2 ) );
    x = ( BookOfs[type][1] + 2 ) * 14;
    title->SetPosInt( x = ( 512 - x ) / 2 + ( x - strlen( bookTitle8 ) / 2 * 20 ) / 2, y = BookOfs[type][0] + 10 );
    SetSpriteColor( title, 7 );
    title->Disp( bookTitle8, -1, 1.0f, 1.0f );
    x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 28;
    y = BookOfs[type][0] + 50;
    switch ( isSubWinOpen )
    {
    case 0:
        msg[0]->SetPosInt( x, y );
        SetSpriteColor( msg[0], 7 );
        msg[0]->Disp( bookPuchiList, -1, 1.0f, 1.0f );
        if ( sel == 0 )
        {
            curX = x;
            curY = y;
            BookHelp80.str[2] = bookCharMsg2;
            button->SetPos( 61.0f, 394.0f );
            button->DispButton( 3 );
            ccMsg->DispMsg( &BookHelp80, 0 );
        }
        msg[1]->SetPosInt( x, y + 20 );
        SetSpriteColor( msg[1], 7 );
        msg[1]->Disp( bookPuchiFoodList, -1, 1.0f, 1.0f );
        if ( sel == 1 )
        {
            curX = x;
            curY = y + 20;
            BookHelp81.str[2] = bookCharMsg2;
            button->SetPos( 61.0f, 394.0f );
            button->DispButton( 3 );
            ccMsg->DispMsg( &BookHelp81, 0 );
        }
        break;
    case 1:
        msg[20]->SetPosInt( x, y );
        SetSpriteColor( msg[20], 7 );
        msg[20]->Disp( bookPuchiList, -1, 1.0f, 1.0f );
        msg[21]->SetPosInt( x, y + 20 );
        SetSpriteColor( msg[21], 7 );
        msg[21]->Disp( bookPuchiName, -1, 1.0f, 1.0f );
        msg[22]->SetPosInt( x + 126, y + 20 );
        SetSpriteColor( msg[22], 7 );
        msg[22]->Disp( bookPuchiCnt, -1, 1.0f, 1.0f );
        y += 40;
        for ( i = 0; i < 9; y += 20, i++ )
        {
            inu = ccGetNpcParam( i + 145 );
            num = saveData->inuCount[i];
            msg[i]->SetPosInt( x, y );
            SetSpriteColor( msg[i], 7 );
            if ( num )
            {
                msg[i]->Disp( inu->base.name, -1, 1.0f, 1.0f );
            }
            else
            {
                SetSpriteColor( msg[i], 16 );
                msg[i]->Disp( hiddenName, -1, 1.0f, 1.0f );
            }
            sprintf( s0, "%5d", num );
            strcpy( s1, (char *)s0 );
            SetSpriteColor( msg[i + 10], 7 );
            if ( !num )
            {
                SetSpriteColor( msg[i + 10], 16 );
            }
            msg[i + 10]->SetPosInt( x + 182, y );
            msg[i + 10]->SetKt( 1 );
            msg[i + 10]->Disp( s1, -1, 1.0f, 1.0f );
            msg[i + 10]->SetKt( 0 );
        }
        checkValue[0] = num = ccGetInuTotal();
        BookHelp82.str[1] = bookBackMsg;
        BookHelp82.str[2] = 0;
        BookHelp82.str[3] = 0;
        ccMsg->DispMsg( &BookHelp82, 0 );
        button->SetPos( 61.0f, 372.0f );
        button->DispButton( 0 );
        break;
    case 2:
        foodTotal = 0;
        for ( i = 0; i < 16; i++ )
        {
            foodTotal += saveData->pucciFoodCount[i];
        }
        y += 40;
        for ( i = 0; i < scrollInfo.pageIndexNum; y += 20, i++ )
        {
            if ( sel != 0 && scrollInfo.allIndex == i + scrollInfo.pageTop )
            {
                curX = x;
                curY = y;
                now = scrollInfo.allIndex;
            }
            num = ccGetFoodCount( i + 26 + scrollInfo.pageTop );
            msg[i]->SetPosInt( x, y );
            SetSpriteColor( msg[i], 7 );
            if ( !num )
            {
                SetSpriteColor( msg[i], 16 );
            }
            if ( !num )
            {
                msg[i]->Disp( hiddenName, -1, 1.0f, 1.0f );
            }
            else
            {
                msg[i]->Disp( gimmickTbl[i + 22 + scrollInfo.pageTop].param.base.name, -1, 1.0f, 1.0f );
            }
            sprintf( s0, "%5d", num );
            strcpy( s1, (char *)s0 );
            SetSpriteColor( msg[i + scrollInfo.pageIndexNum], 7 );
            if ( !num )
            {
                SetSpriteColor( msg[i + scrollInfo.pageIndexNum], 16 );
            }
            strcat( s1, bookPuchiNum );
            msg[i + scrollInfo.pageIndexNum]->SetPosInt( x + 154, y );
            msg[i + scrollInfo.pageIndexNum]->SetKt( 1 );
            msg[i + scrollInfo.pageIndexNum]->Disp( s1, -1, 1.0f, 1.0f );
            msg[i + scrollInfo.pageIndexNum]->SetKt( 0 );
        }
        y = BookOfs[type][0] + 50;
        checkValue[0] = CheckBookLimit( 0, foodTotal );
        msg[33]->SetPosInt( x, y );
        if ( !countOver )
        {
            SetSpriteColor( msg[33], 7 );
        }
        else
        {
            SetSpriteColor( msg[33], 18 );
        }
        msg[33]->Disp( puchiFoodTotal, -1, 1.0f, 1.0f );
        sprintf( s0, "%6d", foodTotal );
        strcpy( s1, (char *)s0 );
        msg[34]->SetPosInt( x + 146, y );
        if ( !countOver )
        {
            SetSpriteColor( msg[34], 7 );
        }
        else
        {
            SetSpriteColor( msg[34], 18 );
        }
        msg[34]->Disp( s1, -1, 1.0f, 1.0f );
        if ( sel == 0 )
        {
            curX = x;
            curY = y;
        }
        if ( helpDisp )
        {
            if ( sel == 0 )
            {
                if ( !countOver )
                {
                    sprintf( s0, "%d%s%s", foodTotal, bookPuchiNum, bookCnt2 );
                    strcpy( s1, (char *)s0 );
                    strcpy( s0, s1 );
                    strcat( s0, puchiFoodTotal2 );
                    BookHelp82.str[1] = s0;
                    BookHelp82.str[2] = bookBackMsg;
                    BookHelp82.str[3] = 0;
                    button->SetPos( 61.0f, 396.0f );
                    button->DispButton( 0 );
                    if ( !msgDispFlag )
                    {
                        ccMsg->DispMsg( &BookHelp82, 0 );
                    }
                }
                else if ( !wait )
                {
                    BookCounterStopHelpMsg.str[3] = countStopMsg[volumeNum - 1];
                    if ( !msgDispFlag )
                    {
                        ccMsg->DispMsg( &BookCounterStopHelpMsg, 0 );
                    }
                }
            }
            else
            {
                num = ccGetFoodNum( now );
                sprintf( s0, "%d%s", num, bookPuchiFoodNum );
                strcpy( s0, gimmickTbl[now + 22].param.base.name );
                strcat( s0, bookPuchiFood );
                BookHelp82.str[1] = s0;
                BookHelp82.str[2] = bookBackMsg;
                BookHelp82.str[3] = 0;
                button->SetPos( 61.0f, 396.0f );
                button->DispButton( 0 );
                if ( !msgDispFlag )
                {
                    ccMsg->DispMsg( &BookHelp82, 0 );
                }
            }
        }
        checkValue[1] = ccGetFoodTotal();
        y = BookOfs[type][0] + 70;
        x = ( 512 - ( BookOfs[type][1] + 2 ) * 14 ) / 2 + 34;
        win->SetPosInt( x, y );
        win->DispLineH( 11 );
        break;
    }
}
#endif

/*
================
ccThBookDelete
================
*/
void ccThBookDelete( void * )
{
    delete book;
    book = 0;
}

/*
================
ccThBook
================
*/
void ccThBook( void *data )
{
    int bgcol;
    ccScFade *fd;
    int fn;
    ccTscb *tsm = (ccTscb *)data;
    int streamNum;
    ccTscb *tsmStrm;
    ccStream *ccs;
    ccStream *ccsc;
    ccClutChunk *clut;
    ccMaterial *mat;

    tsm->name = (char *)"BOOK";
    tsm->SetDelete( ccThBookDelete, 0 );
    tsm->Breath( 1 );
    streamNum = tsm->param[0] + 112;
    fd = ccMenu->menuFade;
    fn = fd->EntryFade( 12, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 448.0f );
    while ( fd->CheckFade( fn ) )
    {
        ccBreathThread( 1 );
    }
    ccMenu->StillOff();
    tsm->param[1] = 2;
    bgcol = ccSys->bgColor;
    ccSetBGColor( ccSys, 0 );
    ccBreathThread( 2 );
    fd->DeleteFade( fn );
    tsmStrm = ccStartThread( (void (*)( void * ))ccThExecuteStream, 65, 2048 );
    tsmStrm->param[0] = streamNum;
    ccBreathThread( 2 );
    while ( !( ccs = ccGetStreamAdrs() ) )
    {
        ccBreathThread( 1 );
    }
    while ( !( ccs->state & 8 ) )
    {
        ccBreathThread( 1 );
    }
    if ( tsm->param[0] > 0 )
    {
        char *clutname[8] = {
            "CLT_x800bac1",   "CLT_x800bac1c1", "CLT_x800bac1c2", "CLT_x800bac1c3",
            "CLT_x800bac1c4", "CLT_x800bac1c8", "CLT_x800bac1c6", "CLT_x800bac1c7",
        };

        ccsc = ccStream::GetCCSAdrs( "str8800e" );
        clut = (ccClutChunk *)ccsc->GetChunkAdrsF( clutname[tsm->param[0]], 0 );
        mat = (ccMaterial *)ccsc->GetSubstAdrsF( "MAT_clut", 0 );
        mat->tex.clutChunk = clut;
    }
    for ( ;; )
    {
        if ( tsmStrm->GetParam( 0 ) == -1 )
        {
            break;
        }
        ccBreathThread( 1 );
    }
    fd->EntryFlash( 12, 0x80608080, 0.0f, 0.0f, 512.0f, 448.0f );
    ccDeleteThread( tsmStrm );
    ccSetBGColor( ccSys, bgcol & 0xffffff );
    tsm->param[1] = 1;
    ccMenu->StillOn();
    book = new BOOK( tsm->GetParam( 0 ) );
    ccSeOn( 98 );
    while ( book->exit == 0 )
    {
        tsm->Breath( 1 );
        book->Ctrl();
    }
    ccSeOn( 19 );
    tsm->param[1] = 0;
    for ( ;; )
    {
        tsm->Breath( 1 );
    }
}


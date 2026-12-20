// webnews.cpp -- the news window of the desktop: the page list, the page view and its scroll bars

#include "source/webnews.h"
#include "source/camera.h"
#include "source/sdmng.h"
#include "system/system.h"
#include "source/mother.h"
#include "source/namemsg.h"
#include "string.h"
#include "source/filelib.h"
#include "source/htmltbl.h"
#include "source/evmng.h"
#include "source/sndlib.h"
#include "system/sysview.h"
#include "system/sprite.h"
#include "system/thread.h"
#include "system/libccs2.h"

/*
================
Web_control::MainWebNews
================
*/
int Web_control::MainWebNews()
{
    switch ( Webmode )
    {
    case 0:
        if ( htmllist.size() == 0 )
        {
            if ( ccSys->pad[0].push & saveData->assignPADcancel )
            {
                Webmode = 4;
            }
            return 0;
        }
        WebDataSet();
        break;
    case 1:
        Html = WebList();
        break;
    case 2:
        HtmlDataSet();
    case 3:
        if ( Webmode == 3 )
        {
            DrawPage();
        }
        break;
    case 4:
        if ( KillFlg == 0 )
        {
            if ( htmllist.size() )
            {
                SetLength();
            }
            KillFlg++;
        }
        else
        {
            ResetWebNews();
            return -1;
        }
        break;
    }
    return Webmode;
}

/*
================
Web_control::Web_control
================
*/
Web_control::Web_control()
{
    ChangeFlg = 0;
    HtmlProccess = 0;
    htmlnumber = 0;
    kanji = 0;
    WebMask = 0;
    mask = 0;
    WebScrmask = 0;
    PageBack = 0;
    pushflg = 0;
    pushcnt = 0;
    delflg = 0;
    MinMax = 0;
    MovePoint = 6;
    shiftRemit = 8;
    UpRemit = 3;
    laysize.x = 116.0f;
    laysize.y = 140.0f;
    laysize.hi = 180.0f;
    laysize.wid = 364.0f;
    scrsize.x = 0.0f;
    scrsize.y = 12.0f;
    scrsize.hi = 181.0f;
    scrsize.wid = 7.0f;
    websize.x = 118.0f;
    websize.y = 140.0f;
    websize.hi = 206.0f;
    websize.wid = 376.0f;
    WebFlg = 0;
    NewWebNum = 0;
    scrweb.x = 358.0f;
    scrweb.y = 12.0f;
    scrweb.hi = laysize.hi;
    scrweb.wid = 5.0f;
    RepeatCount = 30;
    ResetWebNews();
}

/*
================
Web_control::~Web_control
================
*/
Web_control::~Web_control()
{
    if ( kanji )
    {
        delete [] kanji;
        kanji = 0;
    }
    if ( mask )
    {
        delete mask;
    }
    if ( PageBack )
    {
        delete PageBack;
    }
    if ( WebMask )
    {
        delete WebMask;
    }
    if ( WebScrmask )
    {
        delete WebScrmask;
    }
}

/*
================
Web_control::AddHtmlList
================
*/
void Web_control::AddHtmlList()
{
    int checkListNo;
    int Flg;

    checkListNo = 0;
    for ( ;; )
    {
        if ( strncmp( HtmlTbl[checkListNo].title, "NULL", 5 ) == 0 )
        {
            break;
        }
        Flg = saveData->webnewsList[checkListNo];
        if ( Flg )
        {
            switch ( Flg )
            {
            case 3:
                HtmlTbl[checkListNo].flg = 3;
                break;
            default:
                WebFlg = 1;
                NewWebNum++;
                break;
            }
            htmllist.push_back( &HtmlTbl[checkListNo] );
            htmlnumber = htmllist.size();
        }
        checkListNo++;
    }
}

/*
================
Web_control::ResetWebNews
================
*/
void Web_control::ResetWebNews()
{
    if ( kanji )
    {
        delete [] kanji;
        kanji = 0;
    }
    if ( PageBack )
    {
        delete PageBack;
        PageBack = 0;
    }
    if ( mask )
    {
        delete mask;
        mask = 0;
    }
    Webmode = 0;
    PreMode = 0;
    Numremit = 12;
    listNO = 0;
    Hi = 0;
    MinMax = 0;
    KillFlg = 0;
}

/*
================
Web_control::SetData
================
*/
void Web_control::SetData( ccStream *ccsc, ccLayer *layer )
{
    Layer = layer;
    Layer->SetViewFrameDesktop( laysize.x, laysize.y, laysize.wid, laysize.hi );
    PageBack = new ccAnm;
    PageBack->SetAnm( ccsc, "ANM_xddwebn0", 0 );
    PageBack->Animate();
}

/*
================
Web_control::WebDataSet
================
*/
void Web_control::WebDataSet()
{
    int m;

    Webmode = 1;
    subkill = 0;
    if ( htmlnumber != 0 )
    {
        kanji = new ccKanji[htmlnumber];
    }
    mask = new ccMask( 20, 0 );
    SetSpriteLayer( mask, Layer );
    mask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
    SetSpriteUV( mask, 0, 55 );
    SetSpriteSize( mask, 9, 25 );
    for ( m = 0; m < htmlnumber; m++ )
    {
        SetSpriteLayer( &kanji[m], Layer );
        SetSpriteColor( &kanji[m], 7 );
        ClearSpriteCtrl( &kanji[m], 0x10 );
    }
}

/*
================
Web_control::WebList
================
*/
HtmlData *Web_control::WebList()
{
    HtmlData *tempHtml;

    tempHtml = 0;
    MoveCur();
    SetLength();
    WriteList();
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        Webmode = 4;
    }
    else if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1
        && dtMenu->openReqNum < 0 )
    {
        ccSeOn( 4 );
        tempHtml = htmllist.at( listNO );
        Webmode = 2;
        game->enableReset = 0;
    }
    return tempHtml;
}

/*
================
Web_control::HtmlDataSet
================
*/
void Web_control::HtmlDataSet()
{
    int Flg;

    SetLength();
    WriteList();
    Flg = setPage();
    if ( Flg == 1 )
    {
        Webmode = 3;
        pushflg = 0;
        pushcnt = 0;
        game->enableReset = 1;
    }
}

/*
================
Web_control::DrawBack
================
*/
void Web_control::DrawBack()
{
    if ( Webmode == 3 && WebMask )
    {
        WebMask->SendPacket();
        WebScrmask->SendPacket();
    }
    if ( mask )
    {
        mask->SendPacket();
    }
}

/*
================
Web_control::MoveCur
================
*/
void Web_control::MoveCur()
{
    int SW;
    int Listremit;

    SW = 0;
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        pushflg = 0;
        pushcnt = 0;
        RepeatCount = 30;
    }
    if ( PadRepeat( 0x1000 ) )
    {
        ccSeOn( 6 );
        listNO--;
        SW = 2;
        if ( listNO < 0 )
        {
            listNO = htmlnumber - 1;
            MinMax = listNO - Numremit + 1;
            if ( MinMax < 0 )
            {
                MinMax = 0;
            }
        }
    }
    else if ( PadRepeat( 0x4000 ) )
    {
        listNO++;
        ccSeOn( 6 );
        SW = 1;
        if ( listNO > htmlnumber - 1 )
        {
            listNO = 0;
            MinMax = 0;
        }
    }
    Listremit = htmlnumber - ( MinMax + Numremit );
    if ( shiftRemit < listNO - MinMax && SW == 1 && Listremit > 0 )
    {
        MinMax++;
    }
    if ( SW == 2 && MinMax > 0 && listNO - UpRemit < MinMax )
    {
        MinMax--;
    }
}

/*
================
Web_control::WebMove
================
*/
void Web_control::WebMove()
{
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    if ( ccSys->pad[0].direct & 0x1000 )
    {
        pushflg = -1;
    }
    else if ( ccSys->pad[0].direct & 0x4000 )
    {
        pushflg = 1;
    }
    if ( pushflg == -1 && ( ccSys->pad[0].direct & 0x1000 ) == 0 )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    else if ( pushflg == 1 && ( ccSys->pad[0].direct & 0x4000 ) == 0 )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    if ( pushflg == -1 )
    {
        pushcnt++;
        if ( pushcnt >= 4 )
        {
            pushcnt = 2;
            Hi -= MovePoint;
        }
        else if ( pushcnt == 1 )
        {
            Hi -= MovePoint;
        }
        if ( 0 > Hi )
        {
            Hi = 0;
        }
    }
    if ( pushflg == 1 )
    {
        pushcnt++;
        if ( pushcnt >= 4 )
        {
            pushcnt = 2;
            Hi += MovePoint;
        }
        else if ( pushcnt == 1 )
        {
            Hi += MovePoint;
        }
        if ( (float)Hi >= (float)Html->hight - websize.hi )
        {
            Hi = (int)( (float)Html->hight - websize.hi );
        }
    }
    if ( (float)Html->hight <= websize.hi )
    {
        Hi = 0;
    }
}

/*
================
Web_control::WriteList
================
*/
void Web_control::WriteList()
{
    int counter = 0;                         // the debug info records it; nothing reads it
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    HtmlData *Temphtml;
    int csr;
    HtmlData **theIterator;
    float kh;

    strcpy( colortitle, "#G" );
    strcpy( colorfrom, "#G" );
    for ( theIterator = htmllist.begin() + MinMax; theIterator != htmllist.end(); theIterator++ )
    {
        Temphtml = *theIterator;
        kh = 16.5f * n;
        if ( listNO == n + MinMax )
        {
            strcat( colortitle, Temphtml->title );
            ClearSpriteCtrl( &kanji[n], 0x10 );
            SetSpritePos( &kanji[n], 44.0f, 5.0f + kh );
            kanji[n].Disp( colortitle, -1, 1.0f, 1.0f );
            csr = (int)( 5.0f + kh );
        }
        else
        {
            SetSpritePos( &kanji[n], 44.0f, 5.0f + kh );
            kanji[n].Disp( Temphtml->title, -1, 1.0f, 1.0f );
        }
        if ( Temphtml->flg == 0 )
        {
            SetSpriteUV( mask, 0, 55 );
            SetSpriteSize( mask, 25, 9 );
            SetSpritePos( mask, 12.0f, 7.0f + kh );
            mask->MakePacket( 0, 1 );
        }
        n++;
        if ( n == Numremit )
        {
            break;
        }
    }
    TimeAlphaCurDraw( 0, csr + 3, 0, 0 );
}


/*
================
Web_control::TimeAlphaCurDraw
================
*/
void Web_control::TimeAlphaCurDraw( int x, int y, int Modeflg, ccMask *MaskData )
{
    ccMask *TempMask;
    int Sw;
    int TmpAlpha;
    int tp1;
    int tp0;

    if ( MaskData != 0 )
    {
        TempMask = MaskData;
    }
    else
    {
        TempMask = mask;
    }
    Sw = ccSys->GetFrameRate();
    if ( Sw == 2 )
    {
        TmpAlpha = ccSys->count & 0x7f;
        tp0 = 64;
        tp1 = 128;
    }
    else
    {
        TmpAlpha = ( ccSys->count * 5 ) % 160;
        tp0 = 80;
        tp1 = 160;
    }
    if ( TmpAlpha >= tp0 )
    {
        TmpAlpha = tp1 - TmpAlpha;
    }
    if ( Modeflg != 0 )
    {
        TempMask->color[0][1] = ( TempMask->color[0][1] & 0xff ) | ( (unsigned long)(int)( 48.0f + TmpAlpha ) << 32 ); // the alpha word
        SetSpriteUV( TempMask, 0, 0 );
        SetSpriteSize( TempMask, 13, 10 );
    }
    else
    {
        TempMask->color[0][1] = ( TempMask->color[0][1] & 0xff ) | ( (unsigned long)(int)( 48.0f + TmpAlpha ) << 32 ); // the alpha word
        SetSpriteUV( TempMask, 208, 0 );
        SetSpriteSize( TempMask, 14, 11 );
    }
    TempMask->dx = x;
    TempMask->dy = y;
    TempMask->MakePacket( 0, 1 );
    TempMask->SendPacket();
    SetSpriteAlpha( TempMask, 128 );
}


/*
================
Web_control::SetLength
================
*/
#ifdef NON_MATCHING // 0040e5d0 SetLength__11Web_controlFv OPEN: 13 of 76 words, register/schedule: retail converts htmlnumber - Numremit before reloading scrsize.hi for the Len subtraction, ours subtracts first
void Web_control::SetLength()
{
    float moveY;
    float Len;
    float y;
    float x;
    float Temp;

    Temp = scrsize.hi * ( (float)( Numremit << 4 ) / (float)( htmlnumber << 4 ) );
    if ( scrsize.hi < Temp )
    {
        Temp = scrsize.hi;
    }
    SetSpriteUV( mask, 0, 23 );
    SetSpriteSrcSize( mask, 7, 7 );
    SetSpriteDrawSize( mask, scrsize.wid, Temp );
    x = laysize.wid - scrsize.wid - 1.0f;
    moveY = ( scrsize.hi - Temp ) / (float)( htmlnumber - Numremit );
    Len = scrsize.hi - Temp;
    if ( listNO == htmlnumber - 1 )
    {
        y = scrsize.y + Len;
    }
    else
    {
        y = scrsize.y + moveY * (float)MinMax;
    }
    SetSpritePos( mask, x, y );
    mask->MakePacket( 0, 1 );
}
#endif


/*
================
Web_control::DrawPage
================
*/
void Web_control::DrawPage()
{
    switch ( PreMode )
    {
    case 0:
        SetWeb();
    case 1:
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            PreMode = 3;
            ccSeOn( 7 );
        }
        WebMove();
        PreviwWeb();
        SetWebLength();
        break;
    case 3:
        if ( subkill == 0 )
        {
            subkill++;
        }
        else
        {
            DeleteWeb();
        }
        break;
    }
}

/*
================
Web_control::SetWebLength
================
*/
#ifdef NON_MATCHING // 0040e7e0 SetWebLength__11Web_controlFv OPEN: 110 of 126 words, register/schedule: retail evaluates the Temp divisor (MovePoint * ( Html->hight / MovePoint )) first and loads zero through f2 before the move to breakRemit; the debug info records locals T and h that the code never uses
void Web_control::SetWebLength()
{
    float Temp;
    float x;
    float y;
    float Len;
    float breakRemit;
    int moveY;

    breakRemit = 0.0f;
    Temp = scrweb.hi * ( ( (float)MovePoint * ( websize.hi / (float)MovePoint ) )
                         / (float)( MovePoint * ( Html->hight / MovePoint ) ) );
    if ( (float)Html->hight <= websize.hi )
    {
        Temp = scrweb.hi;
    }
    SetSpriteUV( WebScrmask, 0, 23 );
    SetSpriteSrcSize( WebScrmask, 7, 7 );
    SetSpriteDrawSize( WebScrmask, scrweb.wid, Temp );
    x = scrweb.x - 1.0f;
    moveY = (int)( ( (float)Html->hight - websize.hi ) / (float)MovePoint );
    Len = ( scrweb.hi - Temp ) / (float)moveY;
    if ( Hi != 0 )
    {
        breakRemit = (float)( Hi / MovePoint );
    }
    if ( Hi != 0 && (float)Hi >= (float)Html->hight - websize.hi )
    {
        y = scrweb.y + ( scrweb.hi - Temp );
    }
    else
    {
        y = scrweb.y + Len * breakRemit;
    }
    SetSpritePos( WebScrmask, x, y );
    WebScrmask->MakePacket( 0, 1 );
}
#endif


/*
================
Web_control::SetWeb
================
*/
void Web_control::SetWeb()
{
    if ( delflg != 0 )
    {
        delete WebMask;
        delete WebScrmask;
        WebMask = 0;
        WebScrmask = 0;
        delflg = 0;
    }
    PreMode = 1;
}

/*
================
Web_control::setPage
================
*/
#ifdef NON_MATCHING // 0040ea50 setPage__11Web_controlFv OPEN: 3 of 89 words, register/schedule: the Html->html value that tscb->param[1] stores sits in v1 and tscb in v0, retail has them the other way round
int Web_control::setPage()
{
    switch ( HtmlProccess )
    {
    case 0:
        WebMask = new ccMask( 1, 0 );
        WebScrmask = new ccMask( 1, 0 );
        tscb = ccStartThread( (void (*)(void *))LoadHtml, 2, 0x800 );
        tscb->param[0] = 0;
        tscb->param[1] = (int)Html->html;
        SetSpriteLayer( WebScrmask, Layer );
        WebScrmask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
        HtmlProccess++;
        break;
    case 1:
        if ( tscb->param[0] != 0 )
        {
            ccDeleteThread( tscb );
            SetSpriteLayer( WebMask, Layer );
            WebMask->SetTex( Html->ccsName, Html->chunk, 1 );
            HtmlProccess = 0;
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/*
================
LoadHtml
================
*/
void Web_control::LoadHtml( ccTscb *tscb )
{
    ccTscb *tsm;

    tsm = tscb;
    tsm->name = "PAGE LOAD";
    ccLoadFLAddOne( (ccFileList *)tsm->param[1] );
    tsm->param[0] = 1;
    for ( ;; )
    {
        tsm->Breath( 1 );
    }
}

/*
================
Web_control::DeleteWeb
================
*/
void Web_control::DeleteWeb()
{
    if ( Html->flg == 0 )
    {
        NewWebNum--;
    }
    Html->flg = 1;
    saveData->SetWebnewsList( Html->No, 3 );
    Webmode = 1;
    PreMode = 0;
    Layer->SetViewFrameDesktop( laysize.x, laysize.y, laysize.wid, laysize.hi );
    ccFileListDeleteOne( Html->html );
    delete WebMask;
    delete WebScrmask;
    WebMask = 0;
    WebScrmask = 0;
    subkill = 0;
    Hi = 0;
}

/*
================
Web_control::PreviwWeb
================
*/
void Web_control::PreviwWeb()
{
    SetSpriteUV( WebMask, 0, Hi );
    SetSpriteDrawSize( WebMask, websize.wid - 23.0f, websize.hi );
    SetSpriteSrcSize( WebMask, (int)( websize.wid - 23.0f ), (int)websize.hi );
    SetSpritePos( WebMask, 0.0f, 0.0f );
    WebMask->MakePacket( 0, 1 );
}

// __sinit_webnews.cpp: the compiler's static initializer for this unit's globals


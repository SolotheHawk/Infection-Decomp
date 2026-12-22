// audio.cpp -- the sound and movie player of the desktop: the music list, the movie list and their previews

#include "source/audio.h"
#include "source/camera.h"
#include "source/sdmng.h"
#include "source/evmng.h"
#include "source/sndlib.h"
#include "source/sndSYS.h"
#include "source/stream.h"
#include "system/sprite.h"
#include "system/font.h"
#include "system/fade.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/thread.h"
#include "system/libccs2.h"
#include "string.h"

static void BgmRead( void *data );

/*
================
Audio_control::MainAudio_control
================
*/
#ifdef NON_MATCHING // 00405700 MainAudio_control__13Audio_controlFv OPEN: 87 of 284 words, control flow: retail's table sends case 3 to the break that ends case 1, the compiler threads it to the end of the switch; 2 of 283 with float constant 3 flagged (uninit)
int Audio_control::MainAudio_control()
{
    int m;
    ccTscb *tsmWake;
    int TempAccesmode;

    switch ( Accesmode )
    {
    case 0:
        SetData();
        Accesmode = 2;
        break;
    case 2:
        TempAccesmode = SelectMode();
        if ( TempAccesmode )
        {
            Accesmode = TempAccesmode;
        }
        break;
    case 4:
        if ( StrNumList.size() == 0 )
        {
            if ( ccSys->pad[0].push & saveData->assignPADcancel )
            {
                Accesmode = 2;
                ccSeOn( 7 );
            }
            return 0;
        }
        Strlist();
        break;
    case 5:
        if ( PreviewCount == 30 )
        {
            DrawBack();
            if ( Strkanji != 0 )
            {
                delete [] Strkanji;
                Strkanji = 0;
            }
            if ( kanji != 0 )
            {
                delete [] kanji;
                kanji = 0;
            }
            ccSndMoviePlayer( 0, NowNum );
            ccSys->SetFrameRate( 2 );
            tsmWake = ccCheckThreadMovingName( "DESKTOP" );
            tsmWake->mask |= 2;
            ccSleepAllThread();
            SimplePlayStream( TempStr->StrNum );
            ccWakeAllThread();
            kanji = new ccKanji[Numremit];
            Strkanji = new ccKanji[Numremit];
            for ( m = 0; m < Numremit; m++ )
            {
                kanji[m].SetLayer( layer );
                SetSpriteColor( &kanji[m], 7 );
                Strkanji[m].SetLayer( layer );
                SetSpriteColor( &Strkanji[m], 7 );
            }
            ccSndMoviePlayer( 1, NowNum );
            ccSys->SetFrameRate( 1 );
            tsmWake->mask &= ~2;
            ccEntryScreenFlash( 30, 0x80000000, SCREEN_WIDTH, SCREEN_HEIGHT );
        }
        Strlist();
        if ( --PreviewCount == -1 )
        {
            Accesmode = 4;
            pushflg = 0;
            pushcnt = 0;
            game->SetEnableReset( 1 );
        }
        break;
    case 1:
        if ( WaveList.size() == 0 )
        {
            if ( ccSys->pad[0].push & saveData->assignPADcancel )
            {
                Accesmode = 2;
                ccSeOn( 7 );
            }
            return 0;
        }
        Wavelist();
    case 3:
        break;
    case 6:
        if ( KillFlg == 0 )
        {
            KillFlg++;
        }
        else
        {
            DelData();
            ResetData();
            return -1;
        }
        break;
    }
    return Accesmode;
}
#endif

/*
================
Audio_control::Audio_control
================
*/
Audio_control::Audio_control()
{
    char *Null = 0;                          // the debug info records these three; nothing reads them
    int flg = 0;
    int checkListNo = 0;

    NowNum = saveData->dtBgm;
    Strkanji = 0;
    kanji = 0;
    Infokanji = 0;
    mask = 0;
    scrmask = 0;
    ScrLayer = 0;
    PreviewCount = -1;
    AccsMode = 1;
    StrNumber = 0;
    WaveNumber = 0;
    Tmpsize.x = 130.0f;
    Tmpsize.y = 131.0f;
    Tmpsize.wid = 155.0f;
    Tmpsize.hi = 153.0f;
    laysize.x = 130.0f;
    laysize.y = 131.0f;
    laysize.wid = 305.0f;
    laysize.hi = 153.0f;
    scrsize.x = 246.0f;
    scrsize.y = 8.0f;
    scrsize.hi = 138.0f;
    scrsize.wid = 5.0f;
    loadFlag = 0;
    Numremit = 10;
    shiftRemit = 7;
    UpRemit = 2;
    RepeatCount = 30;
    ResetData();
}

/*
================
Audio_control::~Audio_control
================
*/
Audio_control::~Audio_control()
{
    if ( kanji != 0 )
    {
        delete [] kanji;
        kanji = 0;
    }
    if ( Strkanji != 0 )
    {
        delete [] Strkanji;
        Strkanji = 0;
    }
    if ( Infokanji != 0 )
    {
        delete [] Infokanji;
        Infokanji = 0;
    }
    if ( mask != 0 )
    {
        delete mask;
        mask = 0;
    }
    if ( scrmask != 0 )
    {
        delete scrmask;
        scrmask = 0;
    }
    if ( ScrLayer != 0 )
    {
        delete ScrLayer;
        ScrLayer = 0;
    }
}

/*
================
Audio_control::ResetData
================
*/
void Audio_control::ResetData()
{
    pushflg = 0;
    MinMax = 0;
    pushcnt = 0;
    listNO = 0;
    Accesmode = 0;
    KillFlg = 0;
    // retail stores the value it has just tested for
    if ( NowNum == -1 )
    {
        NowNum = -1;
    }
}

/*
================
Audio_control::SetData
================
*/
void Audio_control::SetData()
{
    int m;

    if ( WaveNumber )
    {
        kanji = new ccKanji[Numremit];
    }
    if ( StrNumber )
    {
        Strkanji = new ccKanji[Numremit];
    }
    Infokanji = new ccKanji[7];
    mask = new ccMask( 2, 0 );
    scrmask = new ccMask( 2, 0 );
    if ( WaveNumber )
    {
        for ( m = 0; m < Numremit; m++ )
        {
            kanji[m].SetLayer( layer );
            SetSpriteColor( &kanji[m], 7 );
        }
    }
    if ( StrNumber )
    {
        for ( m = 0; m < Numremit; m++ )
        {
            Strkanji[m].SetLayer( layer );
            SetSpriteColor( &Strkanji[m], 7 );
        }
    }
    for ( m = 0; m < 7; m++ )
    {
        Infokanji[m].SetLayer( layer );
        SetSpriteColor( &Infokanji[m], 7 );
    }
    ScrLayer = new ccLayer( 129, 0 );
    ScrLayer->SetViewFrame( Tmpsize.x, Tmpsize.y, Tmpsize.wid, Tmpsize.hi );
    mask->SetLayer( layer );
    mask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
    scrmask->SetLayer( ScrLayer );
    scrmask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
}

/*
================
Audio_control::ControlDataSet
================
*/
void Audio_control::ControlDataSet( ccLayer *TempLayer )
{
    layer = TempLayer;
    layer->SetViewFrameDesktop( laysize.x, laysize.y, laysize.wid, laysize.hi );
    ClearFlg = saveData->clearFlag;
}

/*
================
Audio_control::DelData
================
*/
void Audio_control::DelData()
{
    if ( Infokanji != 0 )
    {
        delete [] Infokanji;
        Infokanji = 0;
    }
    if ( Strkanji != 0 )
    {
        delete [] Strkanji;
        Strkanji = 0;
    }
    if ( kanji != 0 )
    {
        delete [] kanji;
        kanji = 0;
    }
    if ( mask != 0 )
    {
        delete mask;
        mask = 0;
    }
    if ( scrmask != 0 )
    {
        delete scrmask;
        scrmask = 0;
    }
    if ( ScrLayer != 0 )
    {
        delete ScrLayer;
        ScrLayer = 0;
    }
}

/*
================
Audio_control::AddWaveList
================
*/
void Audio_control::AddWaveList()
{
    int checkListNo;
    int Flg;

    checkListNo = 0;
    for ( ;; )
    {
        if ( strncmp( Wave[checkListNo].title, "NULL", 5 ) == 0 )
        {
            break;
        }
        Flg = ccCheckBgmList( saveData, checkListNo );
        if ( checkListNo < MAX_WAVE_NUM && Flg )
        {
            WaveList.push_back( &Wave[checkListNo] );
            WaveNumber = WaveList.size();
        }
        checkListNo++;
    }
    WaveList.push_back( &Wave[MAX_WAVE_NUM] );
    WaveNumber = WaveList.size();
}

/*
================
Audio_control::AddStrList
================
*/
void Audio_control::AddStrList()
{
    int checkListNo = 0;
    int StrNum = 0;
    int StreamListNum[3] = { 18, 42, 63 };
    int Flg;

    for ( ;; )
    {
        if ( strncmp( Stream[checkListNo].name, "NULL", 5 ) == 0 )
        {
            break;
        }
        Flg = ccCheckStreamList( saveData, checkListNo );
        if ( Flg )
        {
            StrList.push_back( &Stream[checkListNo] );
            StrNumber = StrList.size();
            if ( checkListNo < StreamListNum[0] )
            {
                StrNum = 1;
            }
            else if ( checkListNo < StreamListNum[1] )
            {
                StrNum = 2;
            }
            else if ( checkListNo < StreamListNum[2] )
            {
                StrNum = 3;
            }
            else if ( StreamListNum[2] <= checkListNo )
            {
                StrNum = 4;
            }
            StrNumList.push_back( StrNum );
        }
        checkListNo++;
    }
}

/*
================
Audio_control::SelectMode
================
*/
int Audio_control::SelectMode()
{
    char colortitle[30] = "";
    char NO[10] = "";
    char STR[20] = "";
    int Mode = 0;

    strcpy( colortitle, "#G" );
    if ( PadRepeat( 0x1000 ) )
    {
        AccsMode--;
        ccSeOn( 6 );
    }
    else if ( PadRepeat( 0x4000 ) )
    {
        AccsMode++;
        ccSeOn( 6 );
    }
    if ( AccsMode <= 0 )
    {
        AccsMode = 2;
    }
    if ( AccsMode > 2 )
    {
        AccsMode = 1;
    }
    if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        if ( AccsMode == 2 && saveData->parodyFlag )
        {
            ccSeOn( 20 );
        }
        else
        {
            switch ( AccsMode )
            {
            case 1:
                Mode = 1;
                break;
            case 2:
                Mode = 4;
                break;
            }
            listNO = 0;
            MinMax = 0;
            ccSeOn( 4 );
        }
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        Mode = 6;
    }
    switch ( AccsMode )
    {
    case 1:
        strcat( colortitle, STR_SND_MODE );
        Infokanji[0].SetPos( 34.0f, 60.0f );
        Infokanji[0].Disp( colortitle, -1, 1.0f, 1.0f );
        Infokanji[1].SetPos( 34.0f, 95.0f );
        Infokanji[1].Disp( STR_STR_MODE, -1, 1.0f, 1.0f );
        TimeAlphaCurDraw( 21, 65, 0 );
        Infokanji[2].SetPos( 165.0f, 140.0f );
        Infokanji[2].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 5 ), -1, 1.0f, 1.0f );
        Infokanji[3].SetPos( 165.0f, 157.0f );
        Infokanji[3].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 6 ), -1, 1.0f, 1.0f );
        break;
    case 2:
        strcat( colortitle, STR_STR_MODE );
        Infokanji[0].SetPos( 34.0f, 60.0f );
        Infokanji[0].Disp( STR_SND_MODE, -1, 1.0f, 1.0f );
        Infokanji[1].SetPos( 34.0f, 95.0f );
        Infokanji[1].Disp( colortitle, -1, 1.0f, 1.0f );
        TimeAlphaCurDraw( 21, 100, 0 );
        if ( saveData->clearFlag >= volumeNum )
        {
            Infokanji[2].SetPos( 165.0f, 140.0f );
            Infokanji[2].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 3 ), -1, 1.0f, 1.0f );
            Infokanji[3].SetPos( 165.0f, 157.0f );
            Infokanji[3].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 4 ), -1, 1.0f, 1.0f );
        }
        else if ( saveData->parodyFlag )
        {
            Infokanji[2].SetPos( 165.0f, 140.0f );
            Infokanji[2].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 9 ), -1, 1.0f, 1.0f );
            Infokanji[3].SetPos( 165.0f, 157.0f );
            Infokanji[3].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 10 ), -1, 1.0f, 1.0f );
        }
        else
        {
            dec2sjis( volumeNum, NO, 2, 0 );
            Infokanji[2].SetPos( 165.0f, 140.0f );
            Infokanji[2].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 0 ), -1, 1.0f, 1.0f );
            strcpy( STR, ccKanjiStrSeparate( STR_STR_LOCK, 1 ) );
            strcat( STR, NO );
            strcat( STR, ccKanjiStrSeparate( STR_STR_LOCK, 2 ) );
            Infokanji[3].SetPos( 165.0f, 157.0f );
            Infokanji[3].Disp( STR, -1, 1.0f, 1.0f );
        }
        break;
    }
    return Mode;
}

/*
================
Audio_control::Strlist
================
*/
void Audio_control::Strlist()
{
    switch ( Accesmode )
    {
    case 4:
        StartStream();
        if ( PreviewCount == -1 )
        {
            ListMove( listNO, MinMax, StrNumber );
        }
    case 5:
        SetLength( MinMax, StrNumber );
        WriteStrList( listNO, MinMax );
        break;
    }
}

/*
================
Audio_control::StartStream
================
*/
void Audio_control::StartStream()
{
    if ( PreviewCount == -1 && ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1
        && dtMenu->openReqNum < 0 )
    {
        if ( StrNumList[listNO] <= ClearFlg )
        {
            PreviewCount = 0;
            ccEntryScreenFlash3( 30, 1, 1, 0x80000000 );
            game->enableReset = 0;
        }
    }
    else if ( PreviewCount == -1 && ( ccSys->pad[0].push & saveData->assignPADcancel ) )
    {
        Accesmode = 2;
        ccSeOn( 7 );
    }
    if ( PreviewCount >= 0 )
    {
        PreviewCount++;
    }
    if ( PreviewCount == 30 )
    {
        Accesmode = 5;
    }
}

/*
================
Audio_control::SimplePlayStream
================
*/
#ifdef NON_MATCHING // 00407100 SimplePlayStream__13Audio_controlFi OPEN: 7 of 82 words, register: num and ccs take s2 and tsmStrm s1, retail the reverse
void Audio_control::SimplePlayStream( int num )
{
    unsigned int bgcol;
    ccStream *ccs;
    ccTscb *tsmStrm;

    bgcol = ccSys->bgColor;
    ccSetBGColor( ccSys, 0 );
    tsmStrm = ccStartThread( (void (*)(void *))ccThExecuteStream, 33, 0x1000 );
    tsmStrm->param[0] = num;
    while ( ( ccs = ccGetStreamAdrs() ) == 0 )
    {
        ccBreathThread( 1 );
    }
    while ( ( ccs->state & 8 ) == 0 )
    {
        ccBreathThread( 1 );
    }
    for ( ;; )
    {
        if ( tsmStrm->param[0] == -1 )
        {
            break;
        }
        ccBreathThread( 1 );
    }
    ccDeleteThread( tsmStrm );
    ccSetBGColor( ccSys, bgcol & 0xffffff );
}
#endif

/*
================
Audio_control::Wavelist
================
*/
void Audio_control::Wavelist()
{
    ListMove( listNO, MinMax, WaveNumber );
    SetLength( MinMax, WaveNumber );
    WriteList();
    ChangeWeve();
}

/*
================
Audio_control::ChangeWeve
================
*/
#ifdef NON_MATCHING // 004072c0 ChangeWeve__13Audio_controlFv OPEN: 4 of 108 words, register: exact with WaveList[listNO] (a vector operator[] returning a reference, not in mslvector.h)
void Audio_control::ChangeWeve()
{
    int NO;

    if ( loadFlag == 1 )
    {
        if ( bgmLoad->GetParam( 1 ) == 1 )
        {
            ccDeleteThread( bgmLoad );
            loadFlag = 0;
            game->SetEnableReset( 1 );
        }
        else
        {
            return;
        }
    }
    else if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1
        && dtMenu->openReqNum < 0 )
    {
        ccSeOn( 4 );
        NO = ( *( WaveList.begin() + listNO ) )->NO;
        if ( NO != NowNum && loadFlag != 1 )
        {
            bgmLoad = ccStartThread( BgmRead, 16, 0x800 );
            bgmLoad->SetParam( 0, (int)&Wave[NO] );
            bgmLoad->param[1] = 0;
            bgmLoad->SetParam( 2, NowNum );
            loadFlag = 1;
            NowNum = NO;
            ccSetSaveBgm( saveData, NowNum );
            game->enableReset = 0;
        }
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        Accesmode = 2;
        ccSeOn( 7 );
    }
}
#endif

/*
================
Audio_control::TimeAlphaCurDraw
================
*/
#ifdef NON_MATCHING // 00407470 TimeAlphaCurDraw__13Audio_controlFiii OPEN: 4 of 133 words, register: a0 for a2 before fptosi, the helpers' register record (exact with a config/helper-regs.tsv row)
void Audio_control::TimeAlphaCurDraw( int x, int y, int Modeflg )
{
    int Sw;
    int TmpAlpha;
    int tp1;
    int tp0;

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
        mask->SetAlpha( (int)( 48.0f + TmpAlpha ) );
        mask->SetUV( 0, 0 );
        mask->SetSize( 13, 10 );
    }
    else
    {
        mask->SetAlpha( (int)( 48.0f + TmpAlpha ) );
        mask->SetUV( 208, 0 );
        mask->SetSize( 14, 11 );
    }
    mask->SetPosInt( x, y );
    mask->MakePacket( 0, 1 );
    mask->SendPacket();
    mask->SetAlpha( 128 );
}
#endif

/*
================
BgmRead
================
*/
static void BgmRead( void *data )
{
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    tsm->name = "LOAD_BGM";
    ccSndChangeData( (WaveData *)tsm->param[0], tsm->GetParam( 2 ) );
    tsm->param[1] = 1;
    for ( ;; )
    {
        tsm->Breath( 1 );
    }
}

/*
================
Audio_control::DrawBack
================
*/
void Audio_control::DrawBack()
{
    if ( mask != 0 )
    {
        mask->SendPacket();
    }
    if ( scrmask != 0 )
    {
        scrmask->SendPacket();
    }
}

/*
================
Audio_control::SetLength
================
*/
void Audio_control::SetLength( int MinMax, int Number )
{
    float Len;
    float moveY;
    float y;
    float x;
    float Temp;
    float T;
    float h;

    T = (float)( Number << 4 );
    Temp = scrsize.hi * ( (float)( Numremit << 4 ) / T );
    if ( Temp > scrsize.hi )
    {
        Temp = scrsize.hi;
    }
    scrmask->SetUV( 0, 23 );
    scrmask->SetSrcSize( 7, 7 );
    scrmask->SetDrawSize( scrsize.wid, Temp );
    x = Tmpsize.wid - scrsize.wid - 3.0f;
    h = (float)( Number - Numremit );
    moveY = ( scrsize.hi - Temp ) / h;
    Len = scrsize.hi - Temp;
    if ( listNO == Number - 1 )
    {
        y = scrsize.y + Len;
    }
    else
    {
        y = scrsize.y + moveY * (float)MinMax;
    }
    scrmask->SetPos( x, y );
    scrmask->MakePacket( 0, 1 );
}

/*
================
Audio_control::WriteStrList
================
*/
#ifdef NON_MATCHING // 00407860 WriteStrList__13Audio_controlFii OPEN: 332 of 337 words, size/frame: exact with vector begin() and end() reading data_ through a reference accessor (mslvector.h)
void Audio_control::WriteStrList( int listNO, int MinMax )
{
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    int counter = 0;                         // the debug info records it; nothing reads it
    int BookLockFlg;
    StrData *strList;
    StrData **theIterator;

    strcpy( colortitle, "#G" );
    strcpy( colorfrom, "#G" );
    for ( theIterator = StrList.begin() + MinMax; theIterator != StrList.end(); theIterator++ )
    {
        strList = *theIterator;
        BookLockFlg = StrNumList[n + MinMax];
        if ( BookLockFlg <= ClearFlg )
        {
            if ( listNO == n + MinMax )
            {
                strcat( colortitle, strList->name );
                Strkanji[n].SetPosInt( 32, n * 17 + 5 );
                Strkanji[n].Disp( colortitle, -1, 1.0f, 1.0f );
                csr = n * 17 + 10;
                TempStr = strList;
                Infokanji[2].SetPos( 165.0f, 140.0f );
                Infokanji[2].Disp( strList->comment, -1, 1.0f, 1.0f );
                Infokanji[3].SetPos( 165.0f, 157.0f );
                Infokanji[3].Disp( ccKanjiStrSeparate( strList->comment, 1 ), -1, 1.0f, 1.0f );
            }
            else
            {
                SetSpriteColor( &Strkanji[n], 7 );
                Strkanji[n].SetPosInt( 32, n * 17 + 5 );
                Strkanji[n].Disp( strList->name, -1, 1.0f, 1.0f );
            }
        }
        else
        {
            if ( listNO == n + MinMax )
            {
                strcat( colortitle, strList->name );
                Strkanji[n].SetPosInt( 32, n * 17 + 5 );
                Strkanji[n].Disp( colortitle, -1, 1.0f, 1.0f );
                csr = n * 17 + 10;
                TempStr = strList;
                Infokanji[2].SetPos( 165.0f, 140.0f );
                Infokanji[2].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 7 ), -1, 1.0f, 1.0f );
                Infokanji[3].SetPos( 165.0f, 157.0f );
                Infokanji[3].Disp( ccKanjiStrSeparate( STR_STR_LOCK, 8 ), -1, 1.0f, 1.0f );
            }
            else
            {
                SetSpriteColor( &Strkanji[n], 0 );
                Strkanji[n].SetPosInt( 32, n * 17 + 5 );
                Strkanji[n].Disp( strList->name, -1, 1.0f, 1.0f );
                SetSpriteColor( &Strkanji[n], 7 );
            }
        }
        n++;
        if ( n == Numremit )
        {
            break;
        }
    }
    TimeAlphaCurDraw( 20, csr + 1, 0 );
}
#endif

/*
================
Audio_control::WriteList
================
*/
void Audio_control::WriteList()
{
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    int counter = 0;                         // the debug info records it; nothing reads it
    WaveData **theIterator;

    strcpy( colortitle, "#G" );
    strcpy( colorfrom, "#G" );
    for ( theIterator = WaveList.begin() + MinMax; theIterator != WaveList.end(); theIterator++ )
    {
        TempWave = *theIterator;
        if ( listNO == n + MinMax )
        {
            strcat( colortitle, TempWave->title );
            kanji[n].SetPosInt( 32, n * 17 + 5 );
            kanji[n].Disp( colortitle, -1, 1.0f, 1.0f );
            csr = n * 17 + 10;
            Infokanji[2].SetPos( 165.0f, 140.0f );
            Infokanji[2].Disp( TempWave->comment, -1, 1.0f, 1.0f );
            Infokanji[3].SetPos( 165.0f, 157.0f );
            Infokanji[3].Disp( ccKanjiStrSeparate( TempWave->comment, 1 ), -1, 1.0f, 1.0f );
        }
        else
        {
            kanji[n].SetPosInt( 32, n * 17 + 5 );
            kanji[n].Disp( TempWave->title, -1, 1.0f, 1.0f );
        }
        n++;
        if ( n == Numremit )
        {
            break;
        }
    }
    TimeAlphaCurDraw( 20, csr + 1, 0 );
}

/*
================
Audio_control::ListMove
================
*/
void Audio_control::ListMove( int &listNO, int &MinMax, int &Number )
{
    int SW;
    int Listremit;

    SW = 0;
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    if ( loadFlag == 0 )
    {
        if ( PadRepeat( 0x1000 ) )
        {
            listNO--;
            SW = 2;
            if ( listNO < 0 )
            {
                listNO = Number - 1;
                MinMax = listNO - Numremit + 1;
                if ( MinMax < 0 )
                {
                    MinMax = 0;
                }
            }
            ccSeOn( 6 );
        }
        else if ( PadRepeat( 0x4000 ) )
        {
            listNO++;
            ccSeOn( 6 );
            SW = 1;
            if ( listNO > Number - 1 )
            {
                listNO = 0;
                MinMax = 0;
            }
        }
    }
    else
    {
        return;
    }
    Listremit = Number - ( MinMax + Numremit );
    if ( shiftRemit < listNO - MinMax && SW == 1 && Listremit > 0 )
    {
        MinMax++;
    }
    if ( SW == 2 && MinMax > 0 && listNO - UpRemit < MinMax )
    {
        MinMax--;
    }
}

// __sinit_audio.cpp: the compiler's static initializer for this unit's globals


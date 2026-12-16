// acces.cpp -- the access-wall list of the desktop: the wall list, the wall view and its scroll bar

#include "source/acces.h"
#include "source/filelib.h"
#include "source/stream.h"
#include "source/sdmng.h"
#include "source/mother.h"
#include "source/namemsg.h"
#include "source/sndlib.h"
#include "source/evmng.h"
#include "system/sprite.h"
#include "string.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/thread.h"

#ifdef NON_MATCHING
// stand-ins for inline members retail expands (invented names): ccSaveData::SetWallpaper, ::CheckWallpaper,
// ::GetEventStatus (sdmng.h) and ccTscb::SetParam (thread.h); a free function orders its arguments like the
// member would
static inline void SetWallpaper( ccSaveData *sd, int n ) { sd->dtWallpaper = n; }
static inline int CheckWallpaper( ccSaveData *sd, int n ) { return sd->dtWallpaperList[n / 32] & ( 1 << ( n % 32 ) ); }
static inline char GetEventStatus( ccSaveData *sd, int n ) { return sd->eventStatus[n]; }
static inline void SetParam( ccTscb *t, int n, int v ) { t->param[n] = v; }
#endif

/*
================
Acces_control::MainAcces_control
================
*/
#ifdef NON_MATCHING // 00403c40 MainAcces_control__13Acces_controlFv OPEN: 1 of 66 words, control flow: retail branches case 2 to the break that ends case 1 (+0xa8), the compiler threads it to the end (+0xec) whatever the case 1 and case 2 bodies are
int Acces_control::MainAcces_control()
{
    switch ( Accesmode )
    {
    case 0:
        if ( wallList.size() == 0 )
        {
            if ( ccSys->pad[0].push & saveData->assignPADcancel )
            {
                Accesmode = 3;
            }
            return 0;
        }
        SetData();
        Accesmode = 1;
        break;
    case 1:
        WallList();
        break;
    case 2:
        break;
    case 3:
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
Acces_control::Acces_control
================
*/
Acces_control::Acces_control()
{
    int i;

    ResetData();
    listNO = 0;
    kanji = 0;
    mask = 0;
    scrmask = 0;
    ScrLayer = 0;
    ChangeFlg = 0;
    laysize.x = 180.0f;
    laysize.y = 130.0f;
    laysize.wid = 192.0f;
    laysize.hi = 178.0f;
    scrsize.x = 240.0f;
    scrsize.y = 12.0f;
    scrsize.hi = 156.0f;
    scrsize.wid = 5.0f;
    RepeatCount = 30;
    Numremit = 9;
    UpRemit = 2;
    shiftRemit = 6;
    PhantomFlg = 0;
    PhantomAnm = 0;
    for ( i = 0; i < 9; i++ )
    {
        PhantomCharFlg[i] = 0;
    }
    HideCharStr[0] = "ANM_xddw_tk0_a";
    HideCharStr[1] = "ANM_xddw_mm0_a";
    HideCharStr[2] = "ANM_xddw_ba0_a";
    HideCharStr[3] = "ANM_xddw_sb0_a";
    HideCharStr[4] = "ANM_xddw_cr0_a";
    HideCharStr[5] = "ANM_xddw_gk0_a";
    HideCharStr[6] = "ANM_xddw_bt0_a";
    HideCharStr[7] = "ANM_xddw_sr0_a";
    HideCharStr[8] = "ANM_xddw_an0_a";
    ViewCharStr[0] = "ANM_xddw_tk1_a";
    ViewCharStr[1] = "ANM_xddw_mm1_a";
    ViewCharStr[2] = "ANM_xddw_ba1_a";
    ViewCharStr[3] = "ANM_xddw_sb1_a";
    ViewCharStr[4] = "ANM_xddw_cr1_a";
    ViewCharStr[5] = "ANM_xddw_gk1_a";
    ViewCharStr[6] = "ANM_xddw_bt1_a";
    ViewCharStr[7] = "ANM_xddw_sr1_a";
    ViewCharStr[8] = "ANM_xddw_an1_a";
    wallProccess = 0;
}

/*
================
Acces_control::~Acces_control
================
*/
Acces_control::~Acces_control()
{
    if ( PhantomAnm != 0 )
    {
        delete [] PhantomAnm;
        PhantomAnm = 0;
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
Acces_control::ResetData
================
*/
void Acces_control::ResetData()
{
    pushflg = 0;
    pushcnt = 0;
    listNO = 0;
    MinMax = 0;
    Accesmode = 0;
    KillFlg = 0;
}

/*
================
Acces_control::SetData
================
*/
void Acces_control::SetData()
{
    int m;

    kanji = new ccKanji[WallNumber + 2];
    mask = new ccMask( 2, 0 );
    scrmask = new ccMask( 3, 0 );
    for ( m = 0; m < WallNumber + 2; m++ )
    {
        SetSpriteLayer( &kanji[m], layer );
        SetSpriteColor( &kanji[m], 7 );
    }
    ScrLayer = new ccLayer( 129, 0 );
    ScrLayer->SetViewFrame( laysize.x, laysize.y, laysize.wid, laysize.hi );
    SetSpriteLayer( mask, layer );
    mask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
    SetSpriteUV( mask, 208, 0 );
    SetSpriteSize( mask, 14, 11 );
    SetSpriteLayer( scrmask, ScrLayer );
    scrmask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
}

/*
================
Acces_control::ControlDataSet
================
*/
void Acces_control::ControlDataSet( ccLayer *TempLayer, ccAnm *Back, WallData *wall )
{
    layer = TempLayer;
    layer->SetViewFrameDesktop( laysize.x, laysize.y, laysize.wid, laysize.hi );
    OldWall = wall;
    ScrBack = Back;
}

/*
================
Acces_control::DelData
================
*/
void Acces_control::DelData()
{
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
Acces_control::AddWallList
================
*/
#ifdef NON_MATCHING // 004044f0 AddWallList__13Acces_controlFv MATCH-PENDING: R17, stand-in helper CheckWallpaper for the inline ccSaveData member that tests a wallpaper bit (retail loads saveData before the index)
void Acces_control::AddWallList()
{
    int checkListNo;
    int ListNo;
    int Flg;

    checkListNo = 0;
    ListNo = 0;
    for ( ;; )
    {
        if ( strncmp( WallTbl[checkListNo].title, "NULL", 5 ) == 0 )
        {
            break;
        }
        if ( checkListNo != ORIGINAL_WALL_1 && checkListNo != ORIGINAL_WALL_2 && checkListNo != ORIGINAL_WALL_3 )
        {
            Flg = CheckWallpaper( saveData, ListNo );
            if ( Flg )
            {
                wallList.push_back( &WallTbl[checkListNo] );
                WallNumber = wallList.size();
            }
            ListNo++;
        }
        checkListNo++;
    }
    wallList.push_back( &WallTbl[ORIGINAL_WALL_1] );
    WallNumber = wallList.size();
    wallList.push_back( &WallTbl[ORIGINAL_WALL_2] );
    WallNumber = wallList.size();
    wallList.push_back( &WallTbl[ORIGINAL_WALL_3] );
    WallNumber = wallList.size();
}
#endif

/*
================
Acces_control::WallList
================
*/
void Acces_control::WallList()
{
    if ( ChangeFlg == 0 )
    {
        ListMove();
    }
    SetLength();
    WriteList();
    if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1
        && dtMenu->openReqNum < 0 )
    {
        ccSeOn( 4 );
        if ( ChangeFlg == 0 )
        {
            ChangeFlg = 1;
        }
        game->SetEnableReset( 0 );
    }
    else if ( ChangeFlg == 0 && ( ccSys->pad[0].push & saveData->assignPADcancel ) )
    {
        Accesmode = 3;
        ChangeFlg = 0;
    }
    if ( ChangeFlg == 1 )
    {
        ChangeFlg = ChangeWall();
        if ( ChangeFlg == 0 )
        {
            pushflg = 0;
            pushcnt = 0;
            game->SetEnableReset( 1 );
        }
    }
}

/*
================
Acces_control::TimeAlphaCurDraw
================
*/
#ifdef NON_MATCHING // 00404860 TimeAlphaCurDraw__13Acces_controlFiii OPEN: 4 of 133 words, register/schedule: retail holds tp1 in a2, ours in a0 (no declaration order changes it)
void Acces_control::TimeAlphaCurDraw( int x, int y, int Modeflg )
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
        SetSpriteAlpha( mask, (int)( 48.0f + TmpAlpha ) );
        SetSpriteUV( mask, 0, 0 );
        SetSpriteSize( mask, 13, 10 );
    }
    else
    {
        SetSpriteAlpha( mask, (int)( 48.0f + TmpAlpha ) );
        SetSpriteUV( mask, 208, 0 );
        SetSpriteSize( mask, 14, 11 );
    }
    SetSpritePosInt( mask, x, y );
    mask->MakePacket( 0, 1 );
    mask->SendPacket();
    SetSpriteAlpha( mask, 128 );
}
#endif

/*
================
Acces_control::CheckPhantomWall
================
*/
#ifdef NON_MATCHING // 00404a80 CheckPhantomWall__13Acces_controlFP8WallData MATCH-PENDING: R17, stand-in helper GetEventStatus for the inline ccSaveData member that reads an event flag (retail evaluates the index before loading saveData)
void Acces_control::CheckPhantomWall( WallData *Data )
{
    int i;
    ccStream *Phantccsc;
    int CharID[9] = { 42, 43, 44, 45, 46, 47, 48, 49, 50 };

    if ( strncmp( "ANM_xddwal49_a", Data->AnmName, strlen( "ANM_xddwal49_a" ) ) == 0 )
    {
        PhantomFlg = 1;
        if ( PhantomAnm == 0 )
        {
            PhantomAnm = new ccAnm[9];
            for ( i = 0; i < 9; i++ )
            {
                PhantomCharFlg[i] = GetEventStatus( saveData, CharID[i] );
            }
            Phantccsc = ccStream::GetCCSAdrs( Data->name );
            for ( i = 0; i < 9; i++ )
            {
                if ( PhantomCharFlg[i] == 6 )
                {
                    PhantomAnm[i].SetAnm( Phantccsc, ViewCharStr[i], 0 );
                }
                else
                {
                    PhantomAnm[i].SetAnm( Phantccsc, HideCharStr[i], 0 );
                }
            }
        }
    }
    else
    {
        PhantomFlg = 0;
        if ( PhantomAnm != 0 )
        {
            delete [] PhantomAnm;
            PhantomAnm = 0;
        }
    }
}
#endif

/*
================
Acces_control::ChangeWall
================
*/
#ifdef NON_MATCHING // 00404c70 ChangeWall__13Acces_controlFv MATCH-PENDING: R17, stand-in helpers SetWallpaper and SetParam for inline members of ccSaveData and ccTscb (retail loads the value before the object)
int Acces_control::ChangeWall()
{
    ccStream *Backccsc;
    WallData *NewWall;

    NewWall = wallList.at( listNO );
    switch ( wallProccess )
    {
    case 0:
        if ( NewWall->No != OldWall->No )
        {
            pushflg = 0;
            pushcnt = 0;
            tscb = ccStartThread( (void (*)(void *))ccThWallLoad, 2, 0x800 );
            tscb->param[0] = 0;
            SetParam( tscb, 1, (int)NewWall->Wall );
            wallProccess++;
        }
        else
        {
            return 0;
        }
        break;
    case 1:
        if ( tscb->param[0] != 0 )
        {
            ccDeleteThread( tscb );
            Backccsc = ccStream::GetCCSAdrs( NewWall->name );
            ScrBack->SetAnm( Backccsc, NewWall->AnmName, 0 );
            ScrBack->Animate();
            SetWallpaper( saveData, NewWall->No );
            CheckPhantomWall( NewWall );
            wallProccess++;
        }
        break;
    case 2:
        ccFileListDeleteOne( OldWall->Wall );
        OldWall = NewWall;
        wallProccess = 0;
        return 0;
    }
    return 1;
}
#endif

/*
================
ccThWallLoad
================
*/
void Acces_control::ccThWallLoad( void *tscbtemp )
{
    ((ccTscb *)tscbtemp)->name = "WALL LOAD";
    ccLoadFLAddOne( (ccFileList *)((ccTscb *)tscbtemp)->param[1] );
    ((ccTscb *)tscbtemp)->param[0] = 1;
    for ( ;; )
    {
        ((ccTscb *)tscbtemp)->Breath( 1 );
    }
}

/*
================
Acces_control::DrawBack
================
*/
void Acces_control::DrawBack()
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
Acces_control::PhantomDrawBack
================
*/
#ifdef NON_MATCHING // 00404e90 PhantomDrawBack__13Acces_controlFv OPEN: 9 of 36 words, register/schedule: retail computes the 272-byte slot offset before loading the PhantomAnm pointer and tests the loop with slti at
void Acces_control::PhantomDrawBack()
{
    int PhantomNum;

    for ( PhantomNum = 0; PhantomNum < 9; PhantomNum++ )
    {
        PhantomAnm[PhantomNum].Animate();
        PhantomAnm[PhantomNum].Draw();
    }
}
#endif

/*
================
Acces_control::SetLength
================
*/
#ifdef NON_MATCHING // 00404f20 SetLength__13Acces_controlFv OPEN: 3 of 104 words, register/schedule: retail loads WallNumber before Numremit for the (Numremit << 4) / (WallNumber << 4) ratio, ours loads Numremit first; the debug info records locals T and h that the code never uses
void Acces_control::SetLength()
{
    float Len;
    float moveY;
    float y;
    float x;
    float Temp;

    Temp = scrsize.hi * ( (float)( Numremit << 4 ) / (float)( WallNumber << 4 ) );
    if ( Temp > scrsize.hi )
    {
        Temp = scrsize.hi;
    }
    SetSpriteUV( scrmask, 0, 23 );
    SetSpriteSrcSize( scrmask, 7, 7 );
    SetSpriteDrawSize( scrmask, scrsize.wid, Temp );
    x = laysize.wid - scrsize.wid;
    moveY = ( scrsize.hi - Temp ) / (float)( WallNumber - Numremit );
    Len = scrsize.hi - Temp;
    if ( MinMax == WallNumber - Numremit )
    {
        y = scrsize.y + Len;
    }
    else
    {
        y = scrsize.y + moveY * (float)MinMax;
    }
    SetSpritePos( scrmask, x, y );
    scrmask->MakePacket( 0, 1 );
    SetSpriteUV( scrmask, 0, 23 );
    SetSpriteSrcSize( scrmask, 7, 7 );
    SetSpriteDrawSize( scrmask, laysize.wid - 21.0f, 2.0f );
    SetSpritePos( scrmask, 12.0f, 135.0f );
    scrmask->MakePacket( 0, 1 );
}
#endif

/*
================
Acces_control::WriteList
================
*/
void Acces_control::WriteList()
{
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr = 0;
    int counter = 0;                         // the debug info records it; nothing reads it
    WallData **theIterator;

    strcpy( colortitle, "#G" );
    strcpy( colorfrom, "#G" );
    for ( theIterator = wallList.begin() + MinMax; theIterator != wallList.end(); theIterator++ )
    {
        TempWall = *theIterator;
        if ( listNO == n + MinMax )
        {
            strcat( colortitle, TempWall->title );
            SetSpritePosInt( &kanji[n], 32, n * 17 + 3 );
            kanji[n].Disp( colortitle, -1, 1.0f, 1.0f );
            csr = n * 17 + 7;
            SetSpritePos( &kanji[WallNumber], 18.0f, 165.0f );
            kanji[WallNumber].Disp( TempWall->comment, -1, 1.0f, 1.0f );
            SetSpritePos( &kanji[WallNumber] + 1, 18.0f, 186.0f );
            ( &kanji[WallNumber] + 1 )->Disp( ccKanjiStrSeparate( TempWall->comment, 1 ), -1, 1.0f, 1.0f );
        }
        else
        {
            SetSpritePosInt( &kanji[n], 32, n * 17 + 3 );
            kanji[n].Disp( TempWall->title, -1, 1.0f, 1.0f );
        }
        n++;
        if ( n == Numremit )
        {
            break;
        }
    }
    TimeAlphaCurDraw( 20, csr + 3, 0 );
}

/*
================
Acces_control::ListMove
================
*/
void Acces_control::ListMove()
{
    int SW;
    int Listremit;

    SW = 0;
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    if ( PadRepeat( 0x1000 ) )
    {
        ccSeOn( 6 );
        listNO--;
        SW = 2;
        if ( listNO < 0 )
        {
            listNO = WallNumber - 1;
            MinMax = listNO - Numremit + 1;
            if ( MinMax < 0 )
            {
                MinMax = 0;
            }
        }
    }
    else if ( PadRepeat( 0x4000 ) )
    {
        ccSeOn( 6 );
        listNO++;
        SW = 1;
        if ( listNO > WallNumber - 1 )
        {
            listNO = 0;
            MinMax = 0;
        }
    }
    Listremit = WallNumber - ( MinMax + Numremit );
    if ( shiftRemit < listNO - MinMax && SW == 1 && Listremit > 0 )
    {
        MinMax++;
    }
    if ( SW == 2 && MinMax > 0 && listNO - UpRemit < MinMax )
    {
        MinMax--;
    }
}

// __sinit_acces.cpp: the compiler's static initializer for this unit's globals


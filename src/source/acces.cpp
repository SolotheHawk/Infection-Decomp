// acces.cpp -- the access-wall list of the desktop: the wall list, the wall view and its scroll bar

#include "source/acces.h"
#include "source/filelib.h"
#include "source/stream.h"
#include "source/camera.h"
#include "source/sdmng.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/evmng.h"
#include "system/sprite.h"
#include "string.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/thread.h"

/*
================
Acces_control::MainAcces_control
================
*/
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
#ifdef NON_MATCHING // 00403fb0 __dt__13Acces_controlFv OPEN: 26 of 70 words, size/frame: the MSL vector wallList is released in retail (its storage freed after the arrays); the vector element type is not recovered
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
#endif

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
#ifdef NON_MATCHING // 004043c0 ControlDataSet__13Acces_controlFP7ccLayerP5ccAnmP8WallData OPEN: 27 of 36 words, register/schedule, size or frame: the SetFrame argument order and the RECT loads are scheduled differently, not closed
void Acces_control::ControlDataSet( ccLayer *TempLayer, ccAnm *Back, WallData *wall )
{
    layer = TempLayer;
    layer->view->SetFrame( laysize.x, laysize.y, laysize.wid, laysize.hi, laysize.wid / 2.0f, laysize.hi / 2.0f, 1.0f, 6.0f / 7.0f );
    OldWall = wall;
    Temp = Back;
}
#endif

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
#ifdef NON_MATCHING // 004044f0 AddWallList__13Acces_controlFv OPEN: unwritten (empty body): appends to wallList, an MSL vector whose element type is not recovered
void Acces_control::AddWallList() /* from the debug info: check the parameter types */
{
    int ListNo;                              // s1
    int checkListNo;                         // s0
    int Flg;                                 // v0
    // TODO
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
#ifdef NON_MATCHING // 00404860 TimeAlphaCurDraw__13Acces_controlFiii OPEN: unwritten (empty body): not attempted in this pass
void Acces_control::TimeAlphaCurDraw( int x, int y, int Modeflg ) /* from the debug info: check the parameter types */
{
    int Sw;                                  // v0
    int tp1;                                 // a2
    int tp0;                                 // v0
    int TmpAlpha;                            // v1
    // TODO
}
#endif

/*
================
Acces_control::CheckPhantomWall
================
*/
#ifdef NON_MATCHING // 00404a80 CheckPhantomWall__13Acces_controlFP8WallData OPEN: unwritten (empty body): not attempted in this pass
void Acces_control::CheckPhantomWall( WallData *Data ) /* from the debug info: check the parameter types */
{
    ccStream *Phantccsc;                     // s1
    int CharID[9];                           // sp+64
    int i;                                   // s0
    // TODO
}
#endif

/*
================
Acces_control::ChangeWall
================
*/
#ifdef NON_MATCHING // 00404c70 ChangeWall__13Acces_controlFv OPEN: unwritten (empty body): indexes wallList (the vector accessor), whose element type is not recovered
int Acces_control::ChangeWall() /* from the debug info: check the parameter types */
{
    ccStream *Backccsc;                      // v0
    WallData *NewWall;                       // s0
    // TODO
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
#ifdef NON_MATCHING // 00404e90 PhantomDrawBack__13Acces_controlFv OPEN: 7 of 36 words, register/schedule: retail computes the PhantomAnm slot before loading the array pointer; not closed
void Acces_control::PhantomDrawBack()
{
    int i;
    for ( i = 0; i < 9; i++ )
    {
        if ( PhantomAnm[i].anmIndex != 0 )
        {
            PhantomAnm[i]._AnimateForward( PhantomAnm[i].frameSpd );
        }
        PhantomAnm[i].Draw();
    }
}
#endif

/*
================
Acces_control::SetLength
================
*/
#ifdef NON_MATCHING // 00404f20 SetLength__13Acces_controlFv OPEN: unwritten (empty body): not attempted in this pass
void Acces_control::SetLength() /* from the debug info: check the parameter types */
{
    float Len;                               // $f2
    float moveY;                             // $f1
    float y;                                 // sp+32
    float x;                                 // $f3
    float Temp;                              // $f2
    float T;                                 // sp+32
    float h;                                 // sp+32
    // TODO
}
#endif

/*
================
Acces_control::WriteList
================
*/
#ifdef NON_MATCHING // 004050c0 WriteList__13Acces_controlFv OPEN: unwritten (empty body): writes wallList, an MSL vector whose element type is not recovered
void Acces_control::WriteList() /* from the debug info: check the parameter types */
{
    WallData * *theIterator;                 // s2
    int csr;                                 // s1
    char colorfrom[20];                      // sp+128
    char colortitle[34];                     // sp+80
    int n;                                   // s0
    int counter;                             // v0
    // TODO
}
#endif

/*
================
Acces_control::ListMove
================
*/
#ifdef NON_MATCHING // 004053d0 ListMove__13Acces_controlFv OPEN: unwritten (empty body): moves entries of wallList, an MSL vector whose element type is not recovered
void Acces_control::ListMove() /* from the debug info: check the parameter types */
{
    int Listremit;                           // a2
    int SW;                                  // v1
    // TODO
}
#endif

// __sinit_acces.cpp: the compiler's static initializer for this unit's globals


// menuwin.cpp -- TODO: one-line purpose

#include "source/menuwin.h"
#include "source/camera.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/sysmem.h"

#include <stdlib.h>

/*
================
ccMenuWindow::ccMenuWindow
================
*/
ccMenuWindow::ccMenuWindow()
{
    CopyTex( menuWin );
    InitCursol( 0 );
}

/*
================
ccMenuWindow::InitCursol
================
*/
void ccMenuWindow::InitCursol( int f )
{
    int i;

    if ( f )
    {
        cursolSelNum = -1;
    }
    else
    {
        cursolSelNum = -2;
    }
    cursolIndex = 0;
    for ( i = 0; i < 12; i++ )
    {
        cursolAlpha[i] = 0;
    }
    pageCursolAlpha = 0;
    pageCursolAlphaCnt = 0;
}

/*
================
ccMenuWindow::DispSelectCursol
================
*/
#ifdef NON_MATCHING // 001b7910 DispSelectCursol__12ccMenuWindowFffiiii
void ccMenuWindow::DispSelectCursol( float x, float y, int w, int sn, int a, int df )
{
    float spd;                               // $f20
    int aw;                                  // v0
    int c;                                   // a1
    float r;                                 // $f2
    int i;                                   // s0
    float ofs;                               // $f20
    int ca;                                  // s2
    // int ca;                                  // s2 (listed again: an inner block's local of the same name)
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    // int i;                                   // a3 (listed again: an inner block's local of the same name)
    short sa;                                // a2
    // int i;                                   // a3 (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
ccMenuWindow::SetType
================
*/
#ifdef NON_MATCHING // 001b8150 SetType__12ccMenuWindowFi
void ccMenuWindow::SetType( int t )
{
    // TODO
}
#endif

/*
================
ccMenuWindow::DispLine
================
*/
#ifdef NON_MATCHING // 001b8260 DispLine__12ccMenuWindowFiiPc
void ccMenuWindow::DispLine( int cn, int len, char *str )
{
    int cnt;                                 // s1
    float y;                                 // $f21
    float x;                                 // $f20
    int w;                                   // v0
    char code;                               // v0
    // TODO
}
#endif

/*
================
ccMenuWindow::DispSquare
================
*/
#ifdef NON_MATCHING // 001b8b70 DispSquare__12ccMenuWindowFiiPc
void ccMenuWindow::DispSquare( int w, int h, char *str )
{
    char bc[5];                              // sp+120
    char mc[5];                              // sp+112
    char uc[5];                              // sp+104
    float y;                                 // $f21
    float x;                                 // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispSquareName
================
*/
#ifdef NON_MATCHING // 001b8c90 DispSquareName__12ccMenuWindowFii
void ccMenuWindow::DispSquareName( int w, int h )
{
    char bc[5];                              // sp+88
    char mc[5];                              // sp+80
    float y;                                 // $f21
    float x;                                 // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispSquareTag
================
*/
#ifdef NON_MATCHING // 001b8d90 DispSquareTag__12ccMenuWindowFiiiii
void ccMenuWindow::DispSquareTag( int w, int h, int n, int m, int sn )
{
    char bc[5];                              // sp+184
    char mc[5];                              // sp+176
    int i;                                   // a1
    int id3;                                 // a0
    int id2;                                 // v1
    int id1;                                 // v0
    char uc2[32];                            // sp+144
    char uc1[32];                            // sp+112
    float y;                                 // sp+192
    float x;                                 // sp+192
    // TODO
}
#endif

/*
================
ccMenuWindow::DispSquareW2
================
*/
#ifdef NON_MATCHING // 001b9160 DispSquareW2__12ccMenuWindowFiiiPc
void ccMenuWindow::DispSquareW2( int w0, int w1, int h, char *str )
{
    char bc[6];                              // sp+144
    char mc[6];                              // sp+136
    char uc[6];                              // sp+128
    float y;                                 // sp+176
    float x;                                 // sp+176
    // TODO
}
#endif

/*
================
ccMenuWindow::DispSquareSB
================
*/
#ifdef NON_MATCHING // 001b9360 DispSquareSB__12ccMenuWindowFiiiiiPc
void ccMenuWindow::DispSquareSB( int w, int h, int n0, int n1, int , char *str )
{
    float y;                                 // sp+160
    float x;                                 // sp+160
    // TODO
}
#endif

/*
================
ccMenuWindow::DispScrollBar
================
*/
#ifdef NON_MATCHING // 001b94d0 DispScrollBar__12ccMenuWindowFiiii
void ccMenuWindow::DispScrollBar( int w, int h, int n, int m )
{
    float len;                               // $f22
    float y;                                 // $f21
    float x;                                 // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispSlideBar
================
*/
#ifdef NON_MATCHING // 001b97f0 DispSlideBar__12ccMenuWindowFiii
void ccMenuWindow::DispSlideBar( int w, int now, int m )
{
    float y;                                 // $f21
    float x;                                 // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispLineH
================
*/
#ifdef NON_MATCHING // 001b9a80 DispLineH__12ccMenuWindowFi
void ccMenuWindow::DispLineH( int h )
{
    float len;                               // $f22
    float y;                                 // $f21
    float x;                                 // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispLineV
================
*/
#ifdef NON_MATCHING // 001b9b90 DispLineV__12ccMenuWindowFi
void ccMenuWindow::DispLineV( int v )
{
    float len;                               // $f22
    float y;                                 // $f21
    float x;                                 // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispButton
================
*/
#ifdef NON_MATCHING // 001b9ca0 DispButton__12ccMenuWindowFi
void ccMenuWindow::DispButton( int bn )
{
    float y;                                 // $f22
    float x;                                 // $f21
    int cc;                                  // v0
    float sp1;                               // sp+64
    float sp0;                               // $f1
    float spd;                               // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispTarget
================
*/
#ifdef NON_MATCHING // 001ba660 DispTarget__12ccMenuWindowFii
void ccMenuWindow::DispTarget( int sn, int df )
{
    float ssx;                               // $f21
    float y;                                 // $f21
    float x;                                 // $f20
    // float ssx;                               // $f21 (listed again: an inner block's local of the same name)
    float mx;                                // $f20
    // TODO
}
#endif

/*
================
ccMenuWindow::DispPageCursol
================
*/
#ifdef NON_MATCHING // 001baa10 DispPageCursol__12ccMenuWindowFi
void ccMenuWindow::DispPageCursol( int f )
{
    float y;                                 // $f23
    float x;                                 // $f22
    float yspd;                              // $f21
    float xspd;                              // $f20
    float cuy;                               // $f21
    float cux;                               // $f20
    // TODO
}
#endif

/*
================
ccInitMenuWindow
================
*/
void ccInitMenuWindow( ccLayer *layer )
{
    menuWin = new ccSprite;
    if ( game->status != 1 )
    {
        menuWin->SetTex( "xwindow", "TEX_xwindo00", 1 );
    }
    else
    {
        menuWin->SetTex( "xwindo10", "TEX_xwindo10", 1 );
    }
    SetSpriteLayer( menuWin, layer );
}

/*
================
ccDelMenuWindow
================
*/
void ccDelMenuWindow()
{
    delete menuWin;
}

/*
================
ccMenuList::ccMenuList
================
*/
ccMenuList::ccMenuList()
{
    element = 0;
    data = 0;
    prev = -1;
    select = 0;
    page = 0;
    disp = 5;
    x = 0;
    y = 0;
    sx = 0;
    sy = 0;
    dy = 0;
    my = 0;
    index = 0;
}

/*
================
ccNoiz::ccNoiz
================
*/
#ifdef NON_MATCHING // 001bb080 __ct__6ccNoizFv OPEN: 76 of 113 words, inline: retail runs the array constructor loop of new ccRasterNoizeMenuSDM, so ccRasterNoize needs an inline ccRasterNoize() {} in syslayer.h (74 words with it)
ccNoiz::ccNoiz()
{
    cntRn = 0;
    cntBs = 0;
    cntBsRem = 0;
    cntBr = 0;
    noizLayer = new ccLayer( 241, sysLayer.view );
    raster = new ccRasterNoizeMenuSDM;
    ccInitRasterNoizeMenu( raster, noizLayer );
    ccSetTexRasterNoizeMenu( raster );
    bsample = new ccBufferSampling;
    breverse = new ccBufferReverce;
}
#endif

/*
================
ccNoiz::~ccNoiz
================
*/
ccNoiz::~ccNoiz()
{
    delete bsample;
    delete breverse;
    delete raster;
    delete noizLayer;
}

/*
================
ccNoiz::SetNoizRn
================
*/
#ifdef NON_MATCHING // 001bb2e0 SetNoizRn__6ccNoizFi OPEN: 4 of 73 words, register/schedule: the raster set and the band height take s3 and s1 swapped
void ccNoiz::SetNoizRn( int rn )
{
    if ( rn > 0 )
    {
        cntRn = rn;
        ccSetRandomRasterNoizeMenu( raster );
    }
    else if ( rn == 0 )
    {
        cntRn = 0;
    }
}
#endif

/*
================
ccNoiz::SetNoizBs
================
*/
void ccNoiz::SetNoizBs( int bs )
{
    if ( bs > 0 )
    {
        cntBs = bs;
        cntBsRem = 6;
        bsample->SetReflex( 1.028f, 0.0f, 0x50808080 );
    }
    else if ( bs == 0 )
    {
        cntBs = 0;
    }
}

/*
================
ccNoiz::SetNoizBr
================
*/
void ccNoiz::SetNoizBr( int br )
{
    if ( br >= 0 )
    {
        cntBr = br;
    }
    else if ( br == 0 )
    {
        cntBr = 0;
    }
}

/*
================
ccNoiz::SetNoiz
================
*/
#ifdef NON_MATCHING // 001bb4b0 SetNoiz__6ccNoizFiii OPEN: 15 of 119 words, register/schedule: as SetNoizRn, which it inlines
void ccNoiz::SetNoiz( int rn, int bs, int br )
{
    if ( rn || bs || br )
    {
        ccSeOn( 94 );
    }
    SetNoizRn( rn );
    SetNoizBs( bs );
    SetNoizBr( br );
}
#endif

/*
================
ccNoiz::Draw
================
*/
#ifdef NON_MATCHING // 001bb690 Draw__6ccNoizFv
void ccNoiz::Draw()
{
    int col;
    ccLayer *saveLayer;

    saveLayer = ccLayer::active;
    ccLayer::active = noizLayer;
    if ( cntRn )
    {
        cntRn--;
        if ( cntRn < 0 )
        {
            cntRn = 0;
        }
        ccMakePacketRasterNoizeMenu( raster );
    }
    if ( cntBs )
    {
        cntBs--;
        if ( cntBs < 0 )
        {
            cntBs = 0;
        }
        bsample->MakePacket( noizLayer );
    }
    else if ( cntBsRem )
    {
        col = cntBsRem * 80 / 6;
        bsample->SetReflex( 1.028f, 0.0f, col << 24 | 0x808080 );
        bsample->MakePacket( noizLayer );
        cntBsRem--;
    }
    if ( cntBr )
    {
        cntBr--;
        if ( cntBr < 0 )
        {
            cntBr = 0;
        }
        breverse->MakePacket();
    }
    ccLayer::active = saveLayer;
}
#endif

/*
================
ccFacePanel::ccFacePanel
================
*/
ccFacePanel::ccFacePanel( ccLayer *layer )
{
    face = new ccSprite;
    face->SetPrim( 2, 0 );
    SetSpriteLayer( face, layer );
    face->SetTex( "xwin_f00", "TEX_xwin_f18", 1 );
    SetSpriteUV( face, 0, 0 );
    win = new ccMenuWindow;
    win->SetPrim( 32, 0 );
    SetSpriteLayer( win, layer );
}

/*
================
ccFacePanel::~ccFacePanel
================
*/
ccFacePanel::~ccFacePanel()
{
    delete win;
    delete face;
}

/*
================
ccFacePanel::Draw
================
*/
#ifdef NON_MATCHING // 001bba30 Draw__11ccFacePanelFffi
void ccFacePanel::Draw( float x, float y, int a )
{
    int msp;                                 // v0
    int sp;                                  // v0
    int mhp;                                 // v0
    int hp;                                  // v0
    float hsx;                               // $f20
    int n0;                                  // s0
    char *name;                              // v0
    // TODO
}
#endif


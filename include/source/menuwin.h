// menuwin.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MENUWIN_H
#define MENUWIN_H

#include "system/sprite.h"
#include "source/camera.h"

#include <stdlib.h>

class ccLayer;
class ccBufferSampling;
class ccBufferReverce;
struct ccMenuElement;
class ccSprite;
class ccMenuWindow;
class ccKanji;

// invented names: what ccNoiz's constructor and SetNoizRn do to all eight raster bands (retail expands them
// there and in Draw, holding the set's address and the layer once)
static inline void ccInitRasterNoizeMenu( ccRasterNoizeMenuSDM *m, ccLayer *layer )
{
    for ( int i = 0; i < 8; i++ )
    {
        ccRasterNoizeMenuSD *n = &m->noize[i];

        n->Init( layer );
        n->moveY = 0;
        n->offsY = 0;
        n->posY = 0;
    }
}

static inline void ccSetTexRasterNoizeMenu( ccRasterNoizeMenuSDM *m )
{
    for ( int i = 0; i < 8; i++ )
    {
        m->noize[i].SetTex( 896, 0 );
    }
}

// invented name: places one band of the menu's raster noise with a random drift; ccNoiz::SetNoizRn's registers
// show the raster set and the band height pass through a second inline level
static inline void ccSetRandomNoize( ccRasterNoizeMenuSD *n, int y, int h )
{
    n->offsY = 0;
    n->posY = y;
    n->moveY = rand() % 32 - 16;
    n->SetYH( y, h );
}

static inline void ccSetRandomRasterNoizeMenu( ccRasterNoizeMenuSDM *m )
{
    int y;
    int h;
    int i;

    for ( i = 0; i < 8; i++ )
    {
        y = rand() % 50;
        y += i * 48;
        h = rand() % 11 + 2;
        ccSetRandomNoize( &m->noize[i], y, h );
    }
}

static inline void ccMakePacketRasterNoizeMenu( ccRasterNoizeMenuSDM *m )
{
    for ( int i = 0; i < 8; i++ )
    {
        m->noize[i].MakePacket();
    }
}

class ccNoiz
{   // size 0x20
public:
    void SetNoiz( int rn, int bs, int br );
    ccNoiz();
    ~ccNoiz();
    void Draw();
    void SetNoizBr( int br );
    void SetNoizBs( int bs );
    void SetNoizRn( int rn );

    int cntRn;                                   // 0x00
    int cntBs;                                   // 0x04
    int cntBsRem;                                // 0x08
    int cntBr;                                   // 0x0c
    ccLayer *noizLayer;                          // 0x10
    ccRasterNoizeMenuSDM *raster;                // 0x14
    ccBufferSampling *bsample;                   // 0x18
    ccBufferReverce *breverse;                   // 0x1c
};

class ccMenuWindow : public ccSprite
{   // size 0x1b0
public:
    void DispPageCursol( int f );
    void DispSelectCursol( float x, float y, int w, int sn, int a, int df );
    void DispSquareTag( int w, int h, int n, int m, int sn );
    void DispSquareW2( int w0, int w1, int h, char *str );
    ccMenuWindow();
    void DispButton( int bn );
    void DispSquare( int w, int h, char *str );
    void SetType( int t );
    void DispLineH( int h );
    void DispScrollBar( int w, int h, int n, int m );
    void DispSquareName( int w, int h );
    void InitCursol( int f );
    void DispSquareSB( int w, int h, int n0, int n1, int , char *str );
    void DispSlideBar( int w, int now, int m );
    void DispTarget( int sn, int df );
    void DispLineV( int v );
    void DispLine( int cn, int len, char *str );

    short cursolSelNum;                          // 0xd0
    short cursolIndex;                           // 0xd2
    short cursolAlpha[12];                       // 0xd4
    float cursolW[12];                           // 0xec
    float cursolX[12];                           // 0x11c
    float cursolY[12];                           // 0x14c
    float wingX[6];                              // 0x17c
    float wingY[6];                              // 0x194
    short pageCursolAlpha;                       // 0x1ac
    short pageCursolAlphaCnt;                    // 0x1ae
};

class ccMenuList
{   // size 0x20
public:
    ccMenuList();

    ccMenuElement *element;                      // 0x00
    short *data;                                 // 0x04
    short prev;                                  // 0x08
    short select;                                // 0x0a
    short page;                                  // 0x0c
    short pageNum;                               // 0x0e
    short index;                                 // 0x10
    short disp;                                  // 0x12
    short x;                                     // 0x14
    short y;                                     // 0x16
    short sx;                                    // 0x18
    short sy;                                    // 0x1a
    short dy;                                    // 0x1c
    short my;                                    // 0x1e
};

class ccFacePanel
{   // size 0xc
public:
    ccFacePanel( ccLayer *layer );
    ~ccFacePanel();
    void Draw( float x, float y, int a );

    ccSprite *face;                              // 0x00
    ccMenuWindow *win;                           // 0x04
    ccKanji *kanji;                              // 0x08
};
void ccInitMenuWindow( ccLayer *layer );
void ccDelMenuWindow();

#endif // MENUWIN_H

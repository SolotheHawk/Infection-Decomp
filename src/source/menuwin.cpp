// menuwin.cpp -- TODO: one-line purpose

#include "source/menuwin.h"
#include "source/sdmng.h"
#include "system/font.h"
#include "source/camera.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "system/syslayer.h"
#include "system/sysview.h"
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
void ccMenuWindow::DispSelectCursol( float x, float y, int w, int sn, int a, int df )
{
    if ( cursolSelNum == -2 )
    {
        for ( int i = 0; i < 6; i++ )
        {
            wingX[i] = x - 16.0f;
            wingY[i] = y - 18.0f;
        }
    }
    if ( sn != cursolSelNum )
    {
        cursolSelNum = sn;
        short sa = 255;
        for ( int i = 0; i < 12; i++ )
        {
            if ( sa > cursolAlpha[i] )
            {
                sa = cursolAlpha[i];
                cursolIndex = i;
            }
        }
        cursolAlpha[cursolIndex] = 128;
        cursolW[cursolIndex] = ( w - 1 ) * 14;
        cursolX[cursolIndex] = x + 6.0f;
        cursolY[cursolIndex] = y - 2.0f;
    }
    SetSource( 96, 96, 3 );
    SetSrcSize( 16, 20 );
    for ( int i = 0; i < 12; i++ )
    {
        if ( cursolAlpha[i] )
        {
            if ( i == cursolIndex )
            {
                if ( cursolAlpha[i] < 48 )
                {
                    cursolAlpha[i] = 96;
                }
                else
                {
                    int ca = ( 32 - cursolAlpha[i] ) / 16;
                    ca /= 3 - ccSys->GetFrameRate();
                    if ( ca >= 0 )
                    {
                        ca = -1;
                    }
                    cursolAlpha[i] += ca;
                }
            }
            else
            {
                int ca = cursolAlpha[i] / 8;
                ca /= 3 - ccSys->GetFrameRate();
                if ( ca < 4 )
                {
                    ca = 4;
                }
                cursolAlpha[i] -= ca;
                if ( cursolAlpha[i] < 8 )
                {
                    cursolAlpha[i] = 0;
                    continue;
                }
            }
            if ( cursolAlpha[i] > a )
            {
                cursolAlpha[i] = a;
            }
            if ( df & 2 )
            {
                SetAlpha( cursolAlpha[i] );
                SetDrawSize( 16.0f, 20.0f );
                SetPos( cursolX[i], cursolY[i] );
                MakePacket( 0, 1 );
                SetDrawSize( cursolW[i], 20.0f );
                SetPos( 16.0f + cursolX[i], cursolY[i] );
                MakePacket( 1, 1 );
                SetDrawSize( 16.0f, 20.0f );
                SetPos( 16.0f + cursolX[i] + cursolW[i], cursolY[i] );
                MakePacket( 2, 1 );
            }
        }
    }
    if ( df & 1 )
    {
        SetAlpha( a );
        SetType( 2 );
        SetDrawSize( 20.0f, 20.0f );
        float spd = cursolAlpha[cursolIndex];
        if ( spd > 96.0 )
        {
            spd /= 10.0f;
        }
        else
        {
            spd /= 12.0f;
            spd -= 4.0f;
        }
        x += spd - 16.0f;
        y += spd - 18.0f;
        for ( int i = 5; i >= 0; i-- )
        {
            if ( i )
            {
                float r = 3.0f - ccSys->GetFrameRate();
                wingX[i] = wingX[i - 1] + ( x - wingX[i - 1] ) / ( ( 10.0f - i ) * r );
                wingY[i] = wingY[i - 1] + ( y - wingY[i - 1] ) / ( ( 10.0f - i ) * r );
                int c = 128 - i * 8;
                c |= c << 16 | c << 8;
                SetSpriteRGB( this, c );
                int aw = 48 - i * 8;
                if ( aw > a )
                {
                    aw = a;
                }
                SetAlpha( aw );
            }
            else
            {
                wingX[0] += ( x - wingX[0] ) / ( 4.5f / ccSys->GetFrameRate() );
                wingY[0] += ( y - wingY[0] ) / ( 4.5f / ccSys->GetFrameRate() );
                SetSpriteColor( this, 7 );
                SetAlpha( a );
            }
            SetPos( wingX[i], wingY[i] );
            MakePacket( 10, 1 );
        }
    }
    if ( df & 4 )
    {
        SetAlpha( a );
        float ofs = cursolAlpha[cursolIndex];
        ofs /= 96.0f;
        ofs += 1.0f;
        dx = x - 10.0f;
        dy = 8.0f + y;
        SetType( 1 );
        cx = -7.0f;
        cy = -8.0f;
        Scale( ofs, ofs );
        MakePacket( 26, 1 );
        cx = 0.0f;
        cy = 0.0f;
    }
}

/*
================
ccMenuWindow::SetType
================
*/
void ccMenuWindow::SetType( int t )
{
    switch ( t )
    {
    case 0:
        SetSpriteSrcSize( this, 9, 16 );
        SetSpriteDrawSize( this, 9.0f, 16.0f );
        SetSpriteSource( this, 0, 32, 28 );
        break;
    case 2:
        SetSpriteSrcSize( this, 16, 16 );
        SetSpriteDrawSize( this, 16.0f, 16.0f );
        SetSpriteSource( this, 0, 48, 16 );
        break;
    case 3:
        SetSpriteSrcSize( this, 24, 24 );
        SetSpriteDrawSize( this, 24.0f, 24.0f );
        SetSpriteSource( this, 128, 64, 2 );
        break;
    case 1:
    default:
        SetSpriteSrcSize( this, 14, 16 );
        SetSpriteDrawSize( this, 14.0f, 16.0f );
        SetSpriteSource( this, 0, 0, 18 );
        break;
    }
}

/*
================
ccMenuWindow::DispLine
================
*/
void ccMenuWindow::DispLine( int cn, int len, char *str )
{
    float x;
    float y;
    int cnt;
    int w;
    char code;

    x = dx;
    y = dy;
    switch ( cn )
    {
    case 0:
        SetType( 0 );
        dx -= 6.0f;
        dy -= 8.0f;
        MakePacket( 26, 1 );
        MakePacket( 38, 1 );
        cnt = 0;
        if ( str )
        {
            for ( ;; )
            {
                if ( ( code = *str++ ) == 0 )
                {
                    break;
                }
                if ( code >= '0' && code <= '9' )
                {
                    MakePacket( code - 20, 1 );
                }
                else if ( code >= 'A' && code <= 'Z' )
                {
                    MakePacket( code - 'A', 1 );
                }
                else
                {
                    MakePacket( 38, 1 );
                }
                cnt++;
            }
        }
        MakePacket( 38, 1 );
        MakePacket( 27, 1 );
        SetPos( x, y );
        SetType( 1 );
        break;
    case 5:
        SetSpriteSrcSize( this, 14, 16 );
        SetSpriteSource( this, 176, 84, 4 );
        SetDrawSizeInt( su, sv );
        MakePacket( 1, 1 );
        SetDrawSizeInt( su * (int)str, sv );
        MakePacket( 2, 1 );
        SetDrawSizeInt( su, sv );
        MakePacket( 3, 1 );
        SetPos( x, dy + sv );
        SetDrawSizeInt( su, sv );
        MakePacket( 4, 1 );
        SetDrawSizeInt( su * (int)str, sv );
        MakePacket( 5, 1 );
        SetDrawSizeInt( su, sv );
        MakePacket( 6, 1 );
        SetPos( x, dy + sv );
        SetType( 1 );
        break;
    case 6:
        for ( ;; )
        {
            code = *str++;
            if ( code == -1 )
            {
                break;
            }
            if ( code == 0 )
            {
                w = *str++;
                dx += su * w;
                continue;
            }
            if ( code >= 110 )
            {
                SetSpriteSource( this, 176, 68, 5 );
                SetSpriteSrcSize( this, 14, 16 );
            }
            else if ( code >= 100 )
            {
                SetSpriteSource( this, 176, 48, 5 );
                SetSpriteSrcSize( this, 14, 20 );
            }
            else
            {
                SetSpriteSource( this, 0, 0, 18 );
                SetSpriteSrcSize( this, 14, 16 );
            }
            if ( code == 102 || code == 112 )
            {
                w = *str++;
                SetDrawSizeInt( su * w, sv );
            }
            else if ( code == 6 )
            {
                w = *str++;
                SetDrawSizeInt( su * w, sv );
            }
            else
            {
                SetDrawSizeInt( su, sv );
            }
            if ( code >= 110 )
            {
                code -= 110;
            }
            else if ( code >= 100 )
            {
                code -= 100;
            }
            MakePacket( code, 1 );
        }
        SetPos( x, y + sv );
        SetType( 1 );
        break;
    case 1:
        for ( ;; )
        {
            code = *str++;
            if ( code == -1 )
            {
                break;
            }
            if ( code == 0 )
            {
                w = *str++;
                dx += su * w;
                continue;
            }
            if ( code == 6 )
            {
                w = *str++;
                SetDrawSizeInt( su * w, sv );
            }
            else
            {
                SetDrawSizeInt( su, sv );
            }
            MakePacket( code, 1 );
        }
        SetPos( x, y + sv );
        break;
    case 2:
        for ( ;; )
        {
            code = *str++;
            if ( code == -1 )
            {
                break;
            }
            if ( code == 0 )
            {
                w = *str++;
                dx += su * w;
                continue;
            }
            if ( code == 7 )
            {
                w = *str++;
                SetDrawSizeInt( su * w, sv );
            }
            else
            {
                SetDrawSizeInt( su, sv );
            }
            MakePacket( code, 1 );
        }
        SetPos( x, y + sv );
        break;
    case 3:
        len = sv + ( len - 1 ) * 20;    // the column's height from here on
        for ( ;; )
        {
            code = *str++;
            if ( code == -1 )
            {
                break;
            }
            if ( code == 0 )
            {
                w = *str++;
                dx += su * w;
                continue;
            }
            if ( code == 1 )
            {
                w = *str++;
                SetDrawSizeInt( su * w, len );
            }
            else
            {
                SetDrawSizeInt( su, len );
            }
            MakePacket( code, 1 );
        }
        dx = x;
        dy = y + len;
        break;
    case 4:
        for ( ;; )
        {
            code = *str++;
            if ( code == -1 )
            {
                break;
            }
            if ( code == 0 )
            {
                w = *str++;
                dx += su * w;
                continue;
            }
            if ( code == 21 )
            {
                w = *str++;
                SetDrawSizeInt( su * w, sv );
            }
            else
            {
                SetDrawSizeInt( su, sv );
            }
            MakePacket( code, 1 );
        }
        SetPos( x, y + sv );
        break;
    }
}

/*
================
ccMenuWindow::DispSquare
================
*/
void ccMenuWindow::DispSquare( int w, int h, char *str )
{
    float x;
    float y;

    x = dx;
    y = dy;
    SetType( 1 );
    char uc[5] = { 2, 6, 0, 3, -1 };
    uc[2] = w;
    DispLine( 1, 0, uc );
    if ( h > 0 )
    {
        char mc[5] = { 8, 1, 0, 9, -1 };
        mc[2] = w;
        DispLine( 3, h, mc );
    }
    char bc[5] = { 4, 7, 0, 5, -1 };
    bc[2] = w;
    DispLine( 2, 0, bc );
    if ( str )
    {
        SetPos( x, y );
        DispLine( 0, w, str );
    }
}

/*
================
ccMenuWindow::DispSquareName
================
*/
void ccMenuWindow::DispSquareName( int w, int h )
{
    float x;
    float y;

    x = dx;
    y = dy;
    SetType( 1 );
    dy += 20.0f;
    if ( h > 0 )
    {
        char mc[5] = { 8, 1, 0, 9, -1 };
        mc[2] = w;
        DispLine( 3, h + 1, mc );
    }
    char bc[5] = { 4, 7, 0, 5, -1 };
    bc[2] = w;
    DispLine( 2, 0, bc );
    SetPos( x, y );
    // line type 5 takes the width where the others take the string
    DispLine( 5, 0, (char *)w );
}

/*
================
ccMenuWindow::DispSquareTag
================
*/
void ccMenuWindow::DispSquareTag( int w, int h, int n, int m, int sn )
{
    float x;                 // the debug info records x and y; nothing reads them
    float y;
    char uc1[32];
    char uc2[32];
    int id1;
    int id2;
    int id3;
    int i;

    SetType( 1 );
    uc1[0] = 0;
    uc1[1] = 1;
    uc2[0] = 2;
    id1 = 2;
    id2 = 1;
    id3 = 1;
    for ( i = 0; i < m; i++ )
    {
        if ( i < n )
        {
            if ( i )
            {
                uc1[id1++] = 101;
                uc2[id2++] = 6;
                uc2[id2++] = 1;
                id3++;
            }
            else
            {
                uc1[id1++] = 100;
                uc2[id2++] = 6;
                uc2[id2++] = 1;
                id3++;
            }
        }
        else if ( i == n )
        {
            if ( i )
            {
                uc1[id1++] = 101;
                uc2[id2++] = 111;
                id3++;
            }
            else
            {
                uc1[id1++] = 100;
                uc2[id2++] = 111;
                id3++;
            }
            uc1[id1++] = 102;
            uc1[id1++] = sn;
            uc2[id2++] = 112;
            uc2[id2++] = sn;
            id3 += sn;
            if ( i != m - 1 )
            {
                uc1[id1++] = 103;
                uc2[id2++] = 113;
                id3++;
            }
            else
            {
                uc1[id1++] = 104;
                uc2[id2++] = 113;
                id3++;
            }
        }
        else if ( i == m - 1 )
        {
            uc1[id1++] = 104;
            uc2[id2++] = 6;
            uc2[id2++] = 1;
            id3++;
        }
        else if ( i < m - 1 )
        {
            uc1[id1++] = 103;
            uc2[id2++] = 6;
            uc2[id2++] = 1;
            id3++;
        }
    }
    uc1[id1] = -1;
    uc2[id2++] = 6;
    uc2[id2++] = w + 1 - id3;
    uc2[id2++] = 3;
    uc2[id2] = -1;
    dy -= 20.0f;
    DispLine( 6, 0, uc1 );
    DispLine( 6, 0, uc2 );
    SetDrawSize( 14.0f, 16.0f );
    if ( h > 0 )
    {
        char mc[5] = { 8, 1, 0, 9, -1 };
        mc[2] = w;
        DispLine( 3, h, mc );
    }
    char bc[5] = { 4, 7, 0, 5, -1 };
    bc[2] = w;
    DispLine( 2, 0, bc );
}

/*
================
ccMenuWindow::DispSquareW2
================
*/
#ifdef NON_MATCHING // 001b9160 DispSquareW2__12ccMenuWindowFiiiPc OPEN: 125 of 125 words, inline: retail expands DispSquare here; -inline auto does not take the body as written
void ccMenuWindow::DispSquareW2( int w0, int w1, int h, char *str )
{
    float x;
    float y;

    x = dx;
    y = dy;
    DispSquare( w0 + w1 + 1, h, str );
    SetPos( x, y );
    char uc[6] = { 0, 0, 10, 0, 0, -1 };
    uc[1] = w0 + 1;
    uc[4] = w1 + 1;
    DispLine( 1, 0, uc );
    if ( h > 0 )
    {
        char mc[6] = { 0, 0, 22, 0, 0, -1 };
        mc[1] = w0 + 1;
        mc[4] = w1 + 1;
        DispLine( 3, h, mc );
    }
    char bc[6] = { 0, 0, 18, 0, 0, -1 };
    bc[1] = w0 + 1;
    bc[4] = w1 + 1;
    DispLine( 2, 0, bc );
}
#endif

/*
================
ccMenuWindow::DispSquareSB
================
*/
#ifdef NON_MATCHING // 001b9360 DispSquareSB__12ccMenuWindowFiiiiiPc OPEN: 91 of 90 words, inline: retail expands DispSquare here; -inline auto does not take the body as written
void ccMenuWindow::DispSquareSB( int w, int h, int n0, int n1, int, char *str )
{
    float x;
    float y;

    x = dx;
    y = dy;
    DispSquare( w + 1, h, str );
    SetPos( x, y );
    DispScrollBar( w + 1, h, n0, n1 );
}
#endif

/*
================
ccMenuWindow::DispScrollBar
================
*/
void ccMenuWindow::DispScrollBar( int w, int h, int n, int m )
{
    float x;
    float y;
    float len;

    x = dx + ( w + 1 ) * su;
    y = dy;
    SetSpriteSrcSize( this, 8, 16 );
    SetSpriteSource( this, 210, 0, 3 );
    len = ( h - 1 ) * 20;
    if ( len < 0.0f )
    {
        len = 0.0f;
    }
    SetDrawSize( 8.0f, 12.0f );
    SetPos( x, y + 8.0f );
    MakePacket( 3, 1 );
    SetDrawSize( 8.0f, len );
    SetPos( x, y + 20.0f );
    MakePacket( 4, 1 );
    SetDrawSize( 8.0f, 12.0f );
    SetPos( x, y + 20.0f + len );
    MakePacket( 5, 1 );
    if ( h >= m )
    {
        SetDrawSize( 8.0f, 12.0f );
        SetPos( x, y + 8.0f );
        MakePacket( 0, 1 );
        SetDrawSize( 8.0f, len + 0.5f );
        SetPos( x, y + 20.0f );
        MakePacket( 1, 1 );
        SetDrawSize( 8.0f, 12.0f );
        SetPos( x, y + 20.0f + len );
        MakePacket( 2, 1 );
    }
    else
    {
        y += n * len / m;
        len = h * len / m;
        SetDrawSize( 8.0f, 12.0f );
        SetPos( x, y + 8.0f );
        MakePacket( 0, 1 );
        SetDrawSize( 8.0f, len + 0.5f );
        dx = x;
        y = 20.0f + y;
        dy = y;
        MakePacket( 1, 1 );
        SetDrawSize( 8.0f, 12.0f );
        SetPos( x, y + len );
        MakePacket( 2, 1 );
    }
}

/*
================
ccMenuWindow::DispSlideBar
================
*/
void ccMenuWindow::DispSlideBar( int w, int now, int m )
{
    float x;
    float y;

    x = dx;
    y = dy;
    SetType( 1 );
    SetDrawSizeInt( su, sv );
    MakePacket( 11, 1 );
    SetDrawSizeInt( su * w, sv );
    MakePacket( 12, 1 );
    SetDrawSizeInt( su, sv );
    MakePacket( 13, 1 );
    SetPos( ( x = 6.0f + x ) - 5.0f + ( now * ( su * w + 18 ) ) / m, y + 6.0f );
    MakePacket( 29, 1 );
    SetColor( 22 );
    SetSource( 84, 128, 1 );
    SetDrawSize( ( now * ( su * w + 18 ) ) / m, 8.0f );
    SetSrcSize( 8, 8 );
    SetPos( x, y + 4.0f );
    MakePacket( 0, 1 );
    SetColor( 7 );
    SetType( 1 );
}

/*
================
ccMenuWindow::DispLineH
================
*/
void ccMenuWindow::DispLineH( int h )
{
    float x;
    float y;
    float len;

    x = dx;
    y = dy;
    SetType( 1 );
    len = 14.0f * h;
    SetDrawSize( 14.0f, 16.0f );
    SetPos( x, y );
    MakePacket( 19, 1 );
    SetDrawSize( len, 16.0f );
    x = 14.0f + x;
    SetPos( x, y );
    MakePacket( 21, 1 );
    SetDrawSize( 14.0f, 16.0f );
    SetPos( x + len, y );
    MakePacket( 20, 1 );
}

/*
================
ccMenuWindow::DispLineV
================
*/
void ccMenuWindow::DispLineV( int v )
{
    float x;
    float y;
    float len;

    x = dx;
    y = dy;
    SetType( 1 );
    len = v * 20;
    SetDrawSize( 14.0f, 16.0f );
    SetPos( x, y );
    MakePacket( 10, 1 );
    SetDrawSize( 14.0f, len );
    dx = x;
    y = 16.0f + y;
    dy = y;
    MakePacket( 22, 1 );
    SetDrawSize( 14.0f, 16.0f );
    SetPos( x, y + len );
    MakePacket( 18, 1 );
}

/*
================
ccMenuWindow::DispButton
================
*/
void ccMenuWindow::DispButton( int bn )
{
    float spd;
    float sp0;
    float sp1;
    int cc;
    float x;
    float y;

    if ( ccSys->GetFrameRate() == 2 )
    {
        spd = ccSys->count % 24;
        sp0 = 12.0f;
        sp1 = 24.0f;
    }
    else
    {
        spd = ccSys->count % 48;
        sp0 = 24.0f;
        sp1 = 48.0f;
    }
    if ( spd >= sp0 )
    {
        spd = sp1 - spd;
    }
    spd = 16.0f + ( 112.0f * spd ) / sp0;
    cc = spd;
    spd = 128.0f - cc;
    spd /= 300.0f;
    spd += 1.0f;
    x = dx;
    y = dy;
    switch ( bn )
    {
    case 4:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -16.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 32, 1 );
        dx = x;
        dy = y;
        SetType( 2 );
        cx = 0.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 33, 1 );
        break;
    case 5:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -16.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 34, 1 );
        dx = x;
        dy = y;
        SetType( 2 );
        cx = 0.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 35, 1 );
        break;
    case 6:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -16.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 36, 1 );
        dx = x;
        dy = y;
        SetType( 2 );
        cx = 0.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 37, 1 );
        break;
    case 7:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -16.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 38, 1 );
        dx = x;
        dy = y;
        SetType( 2 );
        cx = 0.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 39, 1 );
        break;
    case 0:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -8.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 16, 1 );
        break;
    case 1:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -8.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 17, 1 );
        break;
    case 2:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -8.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 18, 1 );
        break;
    case 3:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -8.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 19, 1 );
        break;
    case 8:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -8.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 8, 1 );
        break;
    case 9:
        dx = x;
        dy = y;
        SetType( 2 );
        cx = -8.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 9, 1 );
        break;
    case 10:
        dx = x;
        dy = y;
        SetType( 1 );
        cx = -7.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 24, 1 );
        break;
    case 11:
        dx = x;
        dy = y;
        SetType( 1 );
        cx = -7.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 25, 1 );
        break;
    case 12:
        dx = x;
        dy = y;
        SetType( 1 );
        cx = -7.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 26, 1 );
        break;
    case 13:
        dx = x;
        dy = y;
        SetType( 1 );
        cx = -7.0f;
        cy = -8.0f;
        Scale( spd, spd );
        MakePacket( 27, 1 );
        break;
    }
    cx = 0.0f;
    cy = 0.0f;
}

/*
================
ccMenuWindow::DispTarget
================
*/
void ccMenuWindow::DispTarget( int sn, int df )
{
    float x;
    float y;
    float ssx;
    float mx;

    if ( df == 0 )
    {
        SetSource( 0, 96, 6 );
        SetSrcSize( 16, 24 );
        SetDrawSize( 16.0f, 24.0f );
        MakePacket( 0, 1 );
        mx = 130.0f;
        if ( sn )
        {
            SetDrawSize( 16.0f, 24.0f );
            MakePacket( 3, 1 );
            ssx = 8.0f * ( sn - 1 ) - 10.0f;
            if ( ssx > 0.0f )
            {
                SetDrawSize( ssx, 24.0f );
                MakePacket( 4, 1 );
            }
            SetDrawSize( 16.0f, 24.0f );
            MakePacket( 5, 1 );
            mx -= ssx + 32.0f;
        }
        if ( mx > 0.0f )
        {
            SetDrawSize( mx, 24.0f );
            MakePacket( 1, 1 );
        }
        SetDrawSize( 16.0f, 24.0f );
        MakePacket( 2, 1 );
    }
    else
    {
        x = dx;
        y = dy;
        SetSource( 64, 192, 2 );
        SetSrcSize( 90, 44 );
        SetDrawSize( 90.0f, 44.0f );
        SetPos( x, y + 44.0f );
        MakePacket( 1, 1 );
        SetPos( x, y );
        MakePacket( 0, 1 );
        SetSource( 0, 96, 6 );
        SetSrcSize( 16, 24 );
        SetPos( x + 90.0f - 40.0f, y );
        mx = 100.0f;
        if ( sn )
        {
            ssx = 8.0f * ( sn - 1 ) - 4.0f;
            if ( ssx > 0.0f )
            {
                SetDrawSize( ssx, 24.0f );
                MakePacket( 4, 1 );
                mx -= ssx;
            }
        }
        SetDrawSize( 16.0f, 24.0f );
        MakePacket( 5, 1 );
        if ( mx > 0.0f )
        {
            SetDrawSize( mx, 24.0f );
            MakePacket( 1, 1 );
        }
        SetSource( 40, 96, 1 );
        SetSrcSize( 8, 24 );
        SetDrawSize( 8.0f, 24.0f );
        MakePacket( 0, 1 );
    }
}

/*
================
ccMenuWindow::DispPageCursol
================
*/
void ccMenuWindow::DispPageCursol( int f )
{
    float cux;
    float cuy;
    float xspd;
    float yspd;
    float x;
    float y;

    SetType( 1 );
    pageCursolAlpha += pageCursolAlphaCnt;
    if ( pageCursolAlpha <= 0 )
    {
        if ( ccSys->GetFrameRate() == 2 )
        {
            pageCursolAlphaCnt = 16;
        }
        else
        {
            pageCursolAlphaCnt = 8;
        }
        pageCursolAlpha = 0;
    }
    else if ( pageCursolAlpha >= 128 )
    {
        if ( ccSys->GetFrameRate() == 2 )
        {
            pageCursolAlphaCnt = -8;
        }
        else
        {
            pageCursolAlphaCnt = -4;
        }
        pageCursolAlpha = 128;
    }
    if ( f == 0 )
    {
        xspd = 20.0f * pageCursolAlpha / 128.0f;
        yspd = 6.0f * pageCursolAlpha / 128.0f;
        SetType( 1 );
        SetSpriteAlpha( this, pageCursolAlpha );
        SetDrawSize( xspd, 20.0f );
        SetPos( dx - xspd / 2.0f, dy + yspd );
        MakePacket( 24, 1 );
    }
    else
    {
        SetType( 0 );
        SetSpriteAlpha( this, pageCursolAlpha );
        cux = 0.2f * pageCursolAlpha / 128.0f + 1.0;
        cuy = 0.1f * pageCursolAlpha / 128.0f + 1.0;
        x = dx;
        y = dy;
        SetPos( x, y );
        SetCenter( -27.0f, -8.0f );
        SetDrawSize( 9.0f, 16.0f );
        Scale( cux, cuy );
        MakePacket( 26, 1 );
        SetPos( x, y );
        SetCenter( -18.0f, -8.0f );
        SetDrawSize( 9.0f, 16.0f );
        Scale( cux, cuy );
        MakePacket( 22, 1 );
        SetPos( x, y );
        SetCenter( -9.0f, -8.0f );
        SetDrawSize( 9.0f, 16.0f );
        Scale( cux, cuy );
        MakePacket( 0, 1 );
        SetPos( x, y );
        SetCenter( 0.0f, -8.0f );
        SetDrawSize( 9.0f, 16.0f );
        Scale( cux, cuy );
        MakePacket( 8, 1 );
        SetPos( x, y );
        SetCenter( 9.0f, -8.0f );
        SetDrawSize( 9.0f, 16.0f );
        Scale( cux, cuy );
        MakePacket( 19, 1 );
        SetPos( x, y );
        SetCenter( 18.0f, -8.0f );
        SetDrawSize( 9.0f, 16.0f );
        Scale( cux, cuy );
        MakePacket( 27, 1 );
        SetCenter( 0.0f, 0.0f );
    }
}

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
void ccFacePanel::Draw( float x, float y, int a )
{
    // the health and magic bars: the values are both the maximum here
    int msp;
    int sp;
    int mhp;
    int hp;
    float hsx;
    int n0;
    char *name;

    name = saveData->spcParam[0].base.name;
    ccKanjiStrlen( name );
    SetSpriteColor( win, 7 );
    SetSpriteAlpha( win, a );
    win->SetPos( x, y );
    win->DispTarget( 8, 1 );
    hsx = 74.0f + x;
    win->SetSource( 68, 128, 2 );
    win->SetSrcSize( 8, 16 );
    win->SetDrawSize( 8.0f, 25.0f );
    win->ctrl |= 0x20;
    win->SetPos( hsx, 24.0f + y + 6.0f );
    win->MakePacket( 1, 1 );
    win->SetPos( hsx + 10.0f, 52.0f + y + 6.0f );
    win->MakePacket( 1, 1 );
    win->ctrl &= ~0x20;
    win->SetDrawSize( 80.0f, 25.0f );
    win->SetPos( hsx + 8.0f, 24.0f + y + 6.0f );
    win->MakePacket( 0, 1 );
    win->SetDrawSize( 60.0f, 25.0f );
    win->SetPos( hsx + 10.0f + 8.0f, 52.0f + y + 6.0f );
    win->MakePacket( 0, 1 );
    win->SetDrawSize( 8.0f, 25.0f );
    win->SetPos( hsx + 8.0f + 80.0f, 24.0f + y + 6.0f );
    win->MakePacket( 1, 1 );
    win->SetPos( hsx + 10.0f + 8.0f + 60.0f, 52.0f + y + 6.0f );
    win->MakePacket( 1, 1 );
    win->SetSource( 0, 128, 1 );
    win->SetDrawSize( 84.0f, 16.0f );
    win->SetSrcSize( 84, 16 );
    win->SetPos( 6.0f + hsx, 24.0f + y );
    win->MakePacket( 0, 1 );
    win->SetPos( 6.0f + hsx, 52.0f + y );
    win->MakePacket( 1, 1 );
    win->SetSource( 84, 128, 1 );
    win->SetSrcSize( 8, 8 );
    hp = saveData->spcParam[0].maxHP;
    mhp = saveData->spcParam[0].maxHP;
    n0 = hp * 56 / mhp;
    win->SetDrawSize( n0, 8.0f );
    win->SetPos( 6.0f + hsx + 84.0f - 56.0f - 2.0f, 24.0f + y + 4.0f );
    SetSpriteRGB( win, 0x508030 );
    SetSpriteAlpha( win, a );
    win->MakePacket( 0, 1 );
    if ( n0 < 56 )
    {
        win->SetDrawSize( 56 - n0, 8.0f );
        SetSpriteColor( win, 18 );
        SetSpriteAlpha( win, a );
        win->MakePacket( 0, 1 );
    }
    sp = saveData->spcParam[0].maxSP;
    msp = saveData->spcParam[0].maxSP;
    n0 = sp * 56 / msp;
    win->SetDrawSize( n0, 8.0f );
    win->SetPos( 6.0f + hsx + 84.0f - 56.0f - 2.0f, 52.0f + y + 4.0f );
    SetSpriteRGB( win, 0x805030 );
    SetSpriteAlpha( win, a );
    win->MakePacket( 0, 1 );
    if ( n0 < 56 )
    {
        win->SetDrawSize( 56 - n0, 8.0f );
        SetSpriteColor( win, 18 );
        SetSpriteAlpha( win, a );
        win->MakePacket( 0, 1 );
    }
    SetSpriteColor( win, 7 );
    font->SetType( 2 );
    font->SetColor( 22 );
    SetSpriteAlpha( font, a );
    SetSpritePos( font, 16.0f + ( 6.0f + hsx ) - 10.0f, 38.0f + y );
    font->MakePacketStr( (char *)"---/---", 0 );
    font->SetColor( 22 );
    SetSpriteAlpha( font, a );
    SetSpritePos( font, 16.0f + ( 6.0f + hsx ) - 10.0f, 66.0f + y );
    font->MakePacketStr( (char *)"---/---", 0 );
    SetSpriteColor( face, 7 );
    SetSpriteAlpha( face, a );
    face->SetPos( x, y );
    face->SetSrcSize( 96, 96 );
    face->SetDrawSize( 96.0f, 96.0f );
    face->MakePacket( 0, 1 );
    win->SendPacket();
    face->SendPacket();
}


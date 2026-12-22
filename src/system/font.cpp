// font.cpp -- TODO: one-line purpose

#include "system/font.h"
#include "system/fade.h"
#include "system/oakdebug.h"
#include "system/syslayer.h"
#include "system/sysblt.h"
#include "system/sysmem.h"
#include "system/system.h"
#include "source/sdmng.h"

#include <string.h>

// the width each character of the proportional fonts is short of its cell: the 96 ASCII characters,
// then the digits and letters of the % codes
static short englishFontOfsL[128] = {
    3, 6, 2, 1, 1, 1, 0, 5, 4, 4, 0, 0, 5, 0, 5, 0,
    0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 6, 6, 1, 0, 1, 0,
    0, 0, 0, 0, 0, 1, 1, 0, 0, 7, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 5, 0, 4, 4, 0,
    0, 1, 0, 1, 1, 0, 2, 1, 1, 7, 1, 1, 6, 1, 1, 0,
    0, 1, 2, 1, 2, 1, 0, 0, 1, 2, 3, 5, 7, 5, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static short englishFontOfsS[128] = {
    1, 3, 3, 0, 1, 0, 0, 3, 3, 3, 0, 1, 3, 0, 3, 1,
    0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 3, 0, 3, 1, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 5, 0, 0, 4, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 2, 1, 5, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static short maskTbl[5] = { 0, 1, 3, 7, 15 };
static char hexTbl[17] = "0123456789ABCDEF";
static char fontTempStr[128];

ccLayer *fontLayer;
ccFont *font;
ccFont *fontDef;
ccFont *fontSys;
ccSprite *fontTex;
ccScFade *scFadeSys;
ccScFade *scFadeDef;
ccSaveData *saveData;

static void bits2str( int bit, int clm, unsigned long num, char *str );
static void dec2str( int clm, unsigned long num, char *str, int f );
static void sdec2str( int clm, long num, char *str, int f );
static unsigned short ccGetExtendedCode( unsigned short code );

// invented names: a flip counter stepped down to 0 and up to 126 (the font's and the screen fader's)
static inline void ccFlipOn( int &flipFlag )
{
    if ( --flipFlag < 0 )
    {
        flipFlag = 0;
    }
}

static inline void ccFlipOff( int &flipFlag )
{
    if ( ++flipFlag > 126 )
    {
        flipFlag = 126;
    }
}

/*
================
fontInit
================
*/
void fontInit()
{
    fontTex = 0;
    fontSys = new ccFont;
    fontSys->SetPrim( 512, 0 );
    fontDef = new ccFont;
    fontDef->SetPrim( 1024, 0 );
    fontSys->SetType( 0 );
    fontDef->SetType( 0 );
    font = fontDef;
    fontLayer = new ccLayer( 240, 0 );
    scFadeSys = new ccScFade;
    scFadeDef = new ccScFade;
    vLineSysInit( 64 );
}

/*
================
fontSetup
================
*/
void fontSetup()
{
    fontTex = new ccSprite;
    fontTex->SetPrim( 0, 0 );
    fontTex->SetTex( "xasc00", "TEX_xasc00", 1 );
    fontSys->CopyTex( fontTex );
    fontDef->CopyTex( fontTex );
}

/*
================
fontSend
================
*/
void fontSend( ccLayer *sl )
{
    if ( fontTex )
    {
        fontSys->layer = sl;
        fontSys->SendPacket();
        SetSpriteLayer( fontDef, fontLayer );
        fontDef->SendPacket();
        scFadeSys->SetLayer( sl );
        scFadeSys->SendPacket();
        scFadeDef->SetLayer( fontLayer );
        scFadeDef->SendPacket();
        vLineSend();
    }
}

/*
================
fontOnFlip
================
*/
void fontOnFlip()
{
    ccFlipOn( fontDef->flipFlag );
    ccFlipOn( scFadeDef->flipFlag );
}

/*
================
fontOffFlip
================
*/
void fontOffFlip()
{
    ccFlipOff( fontDef->flipFlag );
    ccFlipOff( scFadeDef->flipFlag );
}

/*
================
ccFont::SetType
================
*/
void ccFont::SetType( int t )
{
    switch ( t )
    {
    case 1:
        SetSpriteSize( this, 12, 16 );
        SetSpriteSource( this, 0, 0, 16 );
        break;
    case 0:
        SetSpriteSize( this, 8, 12 );
        SetSpriteSource( this, 128, 168, 16 );
        break;
    case 2:
        SetSpriteSize( this, 10, 12 );
        SetSpriteSource( this, 128, 96, 12 );
        break;
    case 3:
        SetSpriteSize( this, 14, 16 );
        SetSpriteSource( this, 192, 0, 4 );
        break;
    }
}

/*
================
ccFont::MakeNum
================
*/
void ccFont::MakeNum( int t, int clm, unsigned long num )
{
    if ( clm > 127 )
    {
        clm = 127;
    }
    if ( t )
    {
        bits2str( t, clm, num, fontTempStr );
    }
    else
    {
        dec2str( clm, num, fontTempStr, 0 );
    }
    MakePacketStr( fontTempStr, 0 );
}

/*
================
ccFont::MakeSignedNum
================
*/
void ccFont::MakeSignedNum( int clm, long num )
{
    if ( clm > 126 )
    {
        clm = 126;
    }
    sdec2str( clm, num, fontTempStr, 0 );
    MakePacketStr( fontTempStr, 0 );
}

/*
================
bits2str
================
*/
static void bits2str( int bit, int clm, unsigned long num, char *str )
{
    unsigned long mask;
    int i;

    mask = maskTbl[bit];
    str[clm] = 0;
    for ( i = clm - 1; i >= 0; i-- )
    {
        str[i] = hexTbl[(int)( num & mask )];
        num >>= bit;
    }
}

/*
================
dec2str
================
*/
static void dec2str( int clm, unsigned long num, char *str, int f )
{
    int i;

    str[clm] = 0;
    for ( i = clm - 1; i >= 0; i-- )
    {
        str[i] = (char)( num % 10 ) + '0';
        num /= 10;
    }
    if ( num == 0 && f == 0 )
    {
        for ( i = 0; i < clm - 1; i++ )
        {
            if ( str[i] != '0' )
            {
                break;
            }
            str[i] = ' ';
        }
    }
}

/*
================
sdec2str
================
*/
static void sdec2str( int clm, long num, char *str, int f )
{
    int i;
    char s;

    if ( num < 0 || f < 0 )
    {
        s = '-';
        num = -num;
    }
    else
    {
        s = ' ';
    }
    str[0] = '0';
    str[clm + 1] = 0;
    for ( i = clm; i > 0; i-- )
    {
        str[i] = (char)( num % 10 ) + '0';
        num /= 10;
    }
    if ( num == 0 )
    {
        for ( i = 0; i < clm; i++ )
        {
            if ( str[i] != '0' )
            {
                break;
            }
            str[i] = ' ';
        }
        str[i - 1] = s;
    }
    else
    {
        str[0] = s;
    }
}

/*
================
ccKanji::Init
================
*/
#ifdef NON_MATCHING // 0015d0f0 Init__7ccKanjiFii OPEN: 124 of 129 words, inline: needs the ccBltData( type, psm, w, h ) inline ctor in sysblt.h (matches with it)
void ccKanji::Init( int l, int m )
{
    int sch;
    int scw;
    int sth;
    int stw;

    SetPrim( m, 0 );
    kt = 0;
    CopyTex( fontTex );
    if ( l > 3 )
    {
        l = 3;
    }
    tex0.TW = 7;
    tex0.TH = l + 4;
    tex0.TBW = tex0.TBW >> 1;
    stw = 1 << tex0.TW;
    sth = 1 << tex0.TH;
    bltGrp = new ccBltGrp;
    biT = new ccBltData;
    biT->Init( 0, tex0.PSM, stw, sth );
    bltGrp->AddBltInfo( biT );
    bltGrp->SetBuffAdrs( tex0.TBP0 );
    texAdrsIndex = 0;
    texAdrs[0] = (u_long128 *)ccMalloc( biT->dataSize << 4 );
    texAdrs[1] = (u_long128 *)ccMalloc( biT->dataSize << 4 );
    biT->SetDataAdrs( texAdrs[texAdrsIndex] );
    ctrl |= 0x10;
}
#endif

/*
================
ccKanji::~ccKanji
================
*/
ccKanji::~ccKanji()
{
    ccFree( texAdrs[1] );
    ccFree( texAdrs[0] );
    delete bltGrp;
}

/*
================
ccGetExtendedCode
================
*/
static unsigned short ccGetExtendedCode( unsigned short code )
{
    switch ( code )
    {
    case 0x83a2:
        code = '%' << 8 | '0';
        break;
    case 0x83a9:
        code = '%' << 8 | '1';
        break;
    case 0x83b0:
        code = '%' << 8 | '2';
        break;
    case 0x83b6:
        code = '%' << 8 | '3';
        break;
    case 0x83a6:
        code = '%' << 8 | '4';
        break;
    case 0x819b:
        code = '%' << 8 | '5';
        break;
    case 0x81a2:
        code = '%' << 8 | '6';
        break;
    case 0x81a0:
        code = '%' << 8 | '7';
        break;
    case 0x817e:
        code = '%' << 8 | '8';
        break;
    case 0x8165:
        code = '%' << 8 | 'D';
        break;
    }
    return code;
}

/*
================
ccKanji::Extract
================
*/
#ifdef NON_MATCHING // 0015d490 Extract__7ccKanjiFPc
void ccKanji::Extract( char *str )
{
    int j;                                   // a3
    int i;                                   // a2
    // int j;                                   // a3 (listed again: an inner block's local of the same name)
    // int i;                                   // a2 (listed again: an inner block's local of the same name)
    // int j;                                   // a3 (listed again: an inner block's local of the same name)
    // int i;                                   // a2 (listed again: an inner block's local of the same name)
    // int j;                                   // a3 (listed again: an inner block's local of the same name)
    // int i;                                   // a2 (listed again: an inner block's local of the same name)
    // int j;                                   // v0 (listed again: an inner block's local of the same name)
    // int j;                                   // a2 (listed again: an inner block's local of the same name)
    // int i;                                   // v1 (listed again: an inner block's local of the same name)
    // int j;                                   // a0 (listed again: an inner block's local of the same name)
    // int i;                                   // v1 (listed again: an inner block's local of the same name)
    // int j;                                   // a3 (listed again: an inner block's local of the same name)
    // int i;                                   // a2 (listed again: an inner block's local of the same name)
    // int j;                                   // v0 (listed again: an inner block's local of the same name)
    // int j;                                   // a2 (listed again: an inner block's local of the same name)
    // int i;                                   // v1 (listed again: an inner block's local of the same name)
    // int j;                                   // a0 (listed again: an inner block's local of the same name)
    // int i;                                   // v1 (listed again: an inner block's local of the same name)
    // int j;                                   // a3 (listed again: an inner block's local of the same name)
    // int i;                                   // a2 (listed again: an inner block's local of the same name)
    unsigned char *img;                      // s2
    // S *s;                                 // v0 (a unit-private type)
    // TODO
}
#endif

/*
================
ccKanji::Disp
================
*/
void ccKanji::Disp( char *str, int c, float, float )
{
    unsigned long col[2];    // the first vertex colour, restored at the end
    char strn[82];
    int ix;
    int ixn;
    unsigned int code;
    int u;
    int cs;
    char ch;
    int v;
    int x;
    float dxo;               // the debug info records it; nothing reads it
    int cn;
    int cm;
    int f;
    int aflp;
    int afi;
    int alpha;

    if ( c == 0 )
    {
        return;
    }
    ix = 0;
    ixn = 0;
    while ( str[ix] )
    {
        if ( str[ix] == '#' && str[ix + 1] == '0' )
        {
            char *name = saveData->plName;

            while ( *name )
            {
                strn[ixn++] = *name++;
            }
            ix += 2;
        }
        else if ( str[ix] == '#' && str[ix + 1] == '1' )
        {
            char *name = saveData->plRealName;

            while ( *name )
            {
                strn[ixn++] = *name++;
            }
            ix += 2;
        }
        else if ( str[ix] == '#' || str[ix] == '%' )
        {
            strn[ixn] = str[ix];
            strn[ixn + 1] = str[ix + 1];
            ix += 2;
            ixn += 2;
        }
        else if ( str[ix] >= 32 && str[ix] < 128 )
        {
            strn[ixn] = str[ix];
            ix++;
            ixn++;
        }
        else
        {
            code = ccGetExtendedCode( (unsigned char)str[ix] << 8 | (unsigned char)str[ix + 1] );
            if ( (unsigned char)( code >> 8 ) == '%' )
            {
                strn[ixn] = code >> 8;
                strn[ixn + 1] = code;
                ix += 2;
                ixn += 2;
            }
            else
            {
                strn[ixn] = '_';
                ix++;
                ixn++;
            }
        }
    }
    strn[ixn] = 0;
    str = strn;
    Extract( str );
    if ( c < 0 || clm < c )
    {
        c = clm;
    }
    if ( kt == 0 || kt == 1 )
    {
        u = 8;
        v = 16;
        x = v;
    }
    else
    {
        u = 12;
        v = 20;
        x = 10;
    }
    cn = 0;
    cm = 0;
    cs = 0;
    f = 0;
    aflp = 0;
    afi = 0;
    col[0] = color[0][0];
    col[1] = color[0][1];
    ch = 0;
    while ( 1 )
    {
        if ( *str == 0 || cn >= c )
        {
            f |= 2;
            if ( cm )
            {
                f |= 1;
            }
        }
        else if ( *str == '#' )
        {
            ch = str[1];
            if ( cm )
            {
                f |= 1;
            }
            str += 2;
        }
        else if ( *str == '%' )
        {
            if ( str[1] >= '0' && str[1] <= '9' )
            {
                afi += u;
                if ( kt == 2 )
                {
                    afi -= englishFontOfsL[str[1] - '0' + 95];
                }
                else if ( kt == 0 )
                {
                    afi -= englishFontOfsS[str[1] - '0' + 95];
                }
            }
            else if ( str[1] >= 'A' && str[1] <= 'Z' )
            {
                afi += u;
                if ( kt == 2 )
                {
                    afi -= englishFontOfsL[str[1] - 'A' + 105];
                }
                else if ( kt == 0 )
                {
                    afi -= englishFontOfsS[str[1] - 'A' + 105];
                }
            }
            else if ( str[1] == '%' )
            {
                afi += u;
                if ( kt == 2 )
                {
                    afi -= englishFontOfsL[str[1] - ' '];
                }
                else if ( kt == 0 )
                {
                    afi -= englishFontOfsS[str[1] - ' '];
                }
            }
            else if ( str[1] == '#' )
            {
                afi += u;
                if ( kt == 2 )
                {
                    afi -= englishFontOfsL[str[1] - ' '];
                }
                else if ( kt == 0 )
                {
                    afi -= englishFontOfsS[str[1] - ' '];
                }
            }
            else
            {
                str += 2;
                continue;
            }
            str += 2;
            cn++;
            cm++;
            if ( cs + cm >= x )
            {
                f |= 1;
            }
        }
        else if ( *str >= 32 && *str < 128 )
        {
            cn++;
            cm++;
            if ( cs + cm >= x )
            {
                f |= 1;
            }
            afi += u;
            if ( kt == 2 )
            {
                afi -= englishFontOfsL[*str - ' '];
            }
            else if ( kt == 0 )
            {
                afi -= englishFontOfsS[*str - ' '];
            }
            str++;
        }
        else
        {
            cn++;
            cm++;
            if ( cs + cm >= x )
            {
                f |= 1;
            }
            afi += u;
            if ( kt == 2 )
            {
                afi -= englishFontOfsL['_' - ' '];
            }
            else if ( kt == 0 )
            {
                afi -= englishFontOfsS['_' - ' '];
            }
            str++;
        }
        if ( f & 1 )
        {
            if ( kt == 2 )
            {
                SetSpriteDrawSize( this, afi, v );
                SetSpriteSrcSize( this, afi - 1, v );
                SetSpriteUV( this, aflp << 4, v * ( ( cn - 1 ) / x ) );
                aflp += afi;
                afi = 0;
            }
            else if ( kt == 0 )
            {
                SetSpriteDrawSize( this, afi - 1, v );
                SetSpriteSrcSize( this, afi, v );
                SetSpriteUV( this, aflp << 4, v * ( ( cn - 1 ) / x ) );
                aflp += afi;
                afi = 0;
            }
            else
            {
                sx = afi;
                su = afi;
                sy = v;
                sv = v;
                SetSpriteUV( this, aflp << 4, v * ( ( cn - 1 ) / x ) );
                aflp += afi;
                afi = 0;
            }
            MakePacket( 0, 1 );
            if ( kt == 0 )
            {
                SetSpritePos( this, dx + 1.0f, dy );
            }
            f &= ~1;
            cs += cm;
            if ( cs >= x )
            {
                cs = 0;
                aflp = 0;
            }
            cm = 0;
        }
        if ( f & 2 )
        {
            break;
        }
        if ( ch )
        {
            alpha = ( color[0][1] >> 32 ) & 0xff;
            switch ( ch )
            {
            case 'W':
                color[0][0] = col[0];
                color[0][1] = col[1];
                break;
            case 'R':
                SetSpriteColor( this, 18 );
                break;
            case 'G':
                SetSpriteColor( this, 20 );
                break;
            case 'B':
                SetSpriteColor( this, 17 );
                break;
            case 'Y':
                SetSpriteColor( this, 6 );
                break;
            }
            color[0][1] = ( color[0][1] & 0xff ) | ( (unsigned long)alpha << 32 );
            ch = 0;
        }
    }
    color[0][0] = col[0];
    color[0][1] = col[1];
    SendPacket();
}

/*
================
ccKanji::SetClm
================
*/
void ccKanji::SetClm( int c, int u, int v, int wi )
{
    int su;
    int sv;

    if ( c < 0 )
    {
        c = clm;
    }
    if ( kt == 0 || kt == 1 )
    {
        su = 8;
        sv = 16;
    }
    else
    {
        su = 12;
        sv = 20;
    }
    SetSpriteSize( this, c * su, sv );
    SetSpriteSource( this, u * su, v * sv, wi );
}

/*
================
ccInitKanji
================
*/
ccKanji *ccInitKanji( int m, int t )
{
    ccKanji *k;
    int ln;

    ln = t == 0 ? 2 : 3;
    k = new ccKanji( ln, m );
    k->kt = t;
    return k;
}

/*
================
ccKanjiStrcat
================
*/
void ccKanjiStrcat( char *s0, char *s1, int m )
{
    char str[51];
    char *s2;
    int i;
    unsigned int code;

    s2 = str;
    i = 0;
    while ( 1 )
    {
        if ( i >= m )
        {
            break;
        }
        if ( s1 == 0 )
        {
            *s2++ = ' ';
            i++;
            continue;
        }
        if ( *s1 == '#' && s1[1] == '0' )
        {
            char *name = saveData->plName;

            while ( i < m && *name )
            {
                *s2++ = *name++;
                i++;
            }
            s1 += 2;
            continue;
        }
        if ( *s1 == '#' && s1[1] == '1' )
        {
            char *name = saveData->plRealName;

            while ( i < m && *name )
            {
                *s2++ = *name++;
                i++;
            }
            s1 += 2;
            continue;
        }
        if ( *s1 == 0 )
        {
            *s2++ = ' ';
            i++;
        }
        else if ( *s1 == '#' )
        {
            s2[0] = *s1;
            s2[1] = s1[1];
            s2 += 2;
            s1 += 2;
        }
        else if ( *s1 == '%' )
        {
            s2[0] = *s1;
            s2[1] = s1[1];
            s2 += 2;
            s1 += 2;
            i++;
        }
        else if ( *s1 >= 32 && *s1 < 128 )
        {
            *s2 = *s1;
            s2++;
            s1++;
            i++;
        }
        else
        {
            code = ccGetExtendedCode( (unsigned char)*s1 << 8 | (unsigned char)s1[1] );
            if ( (unsigned char)( code >> 8 ) == '%' )
            {
                s2[0] = code >> 8;
                s2[1] = code;
                s2 += 2;
                s1 += 2;
                i++;
            }
            else
            {
                *s2++ = '_';
                s1++;
                i++;
            }
        }
    }
    *s2 = 0;
    strcat( s0, str );
}

/*
================
ccKanjiStrlen
================
*/
int ccKanjiStrlen( char *m )
{
    unsigned int code;
    int i;

    i = 0;
    while ( 1 )
    {
        if ( *m == 0 )
        {
            break;
        }
        if ( *m == '#' )
        {
            if ( m[1] == '0' )
            {
                char *name = saveData->plName;

                i += ccKanjiStrlen( name );
            }
            else if ( m[1] == '1' )
            {
                char *name = saveData->plRealName;

                i += ccKanjiStrlen( name );
            }
            m += 2;
        }
        else if ( *m == '%' )
        {
            if ( m[1] == '%' )
            {
                m += 2;
                i++;
            }
            else if ( m[1] == '#' )
            {
                m += 2;
                i++;
            }
            else
            {
                m += 2;
            }
        }
        else
        {
            if ( (unsigned char)*m >= 32 && (unsigned char)*m < 128 )
            {
                m++;
                i++;
            }
            else
            {
                code = ccGetExtendedCode( (unsigned char)*m << 8 | (unsigned char)m[1] );
                if ( (unsigned char)( code >> 8 ) == '%' )
                {
                    m += 2;
                    i++;
                }
                else
                {
                    m++;
                    i++;
                }
            }
        }
    }
    return i;
}

/*
================
ccKanjiStrWidth
================
*/
#ifdef NON_MATCHING // 0015f2a0 ccKanjiStrWidth__FPci OPEN: 36 of 368 words, register/schedule: the extended code digit tests are unsigned in retail (sltiu on code & 0xff, the index in the same register), signed here
int ccKanjiStrWidth( char *m, int kt )
{
    unsigned int code;
    int i;

    i = 0;
    while ( 1 )
    {
        if ( *m == 0 )
        {
            break;
        }
        if ( *m == '#' )
        {
            if ( m[1] == '0' )
            {
                char *name = saveData->plName;

                i += ccKanjiStrWidth( name, kt );
            }
            else if ( m[1] == '1' )
            {
                char *name = saveData->plRealName;

                i += ccKanjiStrWidth( name, kt );
            }
            m += 2;
        }
        else if ( *m == '%' )
        {
            if ( kt == 1 )
            {
                i += 8;
            }
            else if ( kt == 0 )
            {
                if ( m[1] >= '0' && m[1] <= '9' )
                {
                    i += 8 - englishFontOfsS[m[1] - '0' + 95];
                }
                else if ( m[1] >= 'A' && m[1] <= 'Z' )
                {
                    i += 8 - englishFontOfsS[m[1] - 'A' + 105];
                }
                else if ( m[1] == '%' )
                {
                    i += 8 - englishFontOfsS[m[1] - ' '];
                }
                else if ( m[1] == '#' )
                {
                    i += 8 - englishFontOfsS[m[1] - ' '];
                }
            }
            else if ( kt == 3 )
            {
                i += 12;
            }
            else
            {
                if ( m[1] >= '0' && m[1] <= '9' )
                {
                    i += 12 - englishFontOfsL[m[1] - '0' + 95];
                }
                else if ( m[1] >= 'A' && m[1] <= 'Z' )
                {
                    i += 12 - englishFontOfsL[m[1] - 'A' + 105];
                }
                else if ( m[1] == '%' )
                {
                    i += 12 - englishFontOfsL[m[1] - ' '];
                }
                else if ( m[1] == '#' )
                {
                    i += 12 - englishFontOfsL[m[1] - ' '];
                }
            }
            m += 2;
        }
        else if ( (unsigned char)*m >= 32 && (unsigned char)*m < 128 )
        {
            if ( kt == 1 )
            {
                i += 8;
            }
            else if ( kt == 0 )
            {
                i += 8 - englishFontOfsS[*m - ' '];
            }
            else if ( kt == 3 )
            {
                i += 12;
            }
            else
            {
                i += 12 - englishFontOfsL[*m - ' '];
            }
            m++;
        }
        else
        {
            code = ccGetExtendedCode( (unsigned char)*m << 8 | (unsigned char)m[1] );
            if ( (unsigned char)( code >> 8 ) == '%' )
            {
                if ( kt == 1 )
                {
                    i += 8;
                }
                else if ( kt == 0 )
                {
                    if ( ( code & 0xff ) >= '0' && ( code & 0xff ) <= '9' )
                    {
                        i += 8 - englishFontOfsS[( code & 0xff ) - '0' + 95];
                    }
                    else if ( m[1] >= 'A' && m[1] <= 'Z' )
                    {
                        i += 8 - englishFontOfsS[( code & 0xff ) - 'A' + 105];
                    }
                }
                else if ( kt == 3 )
                {
                    i += 12;
                }
                else
                {
                    if ( ( code & 0xff ) >= '0' && ( code & 0xff ) <= '9' )
                    {
                        i += 12 - englishFontOfsL[( code & 0xff ) - '0' + 95];
                    }
                    else if ( m[1] >= 'A' && m[1] <= 'Z' )
                    {
                        i += 12 - englishFontOfsL[( code & 0xff ) - 'A' + 105];
                    }
                }
                m += 2;
            }
            else
            {
                if ( kt == 1 )
                {
                    i += 8;
                }
                else if ( kt == 0 )
                {
                    i += 8 - englishFontOfsS['_' - ' '];
                }
                else if ( kt == 3 )
                {
                    i += 12;
                }
                else
                {
                    i += 12 - englishFontOfsL['_' - ' '];
                }
                m++;
            }
        }
    }
    return i;
}
#endif

/*
================
ccKanjiStrSeparate
================
*/
char *ccKanjiStrSeparate( char *m, int n )
{
    int i;

    for ( i = 0; i < n; i++ )
    {
        for ( ;; )
        {
            if ( *m == 0 )
            {
                m++;
                break;
            }
            if ( *m >= 32 && *m < 128 )
            {
                m++;
            }
            else
            {
                m += 2;
            }
        }
    }
    return m;
}

/*
================
dec2sjis
================
*/
char *dec2sjis( int num, char *sj, int clm, int ctrl )
{
    char n[16];
    char *ret;
    int i;

    ret = sj;
    if ( clm > 0 )
    {
        for ( i = 15; i >= 0; i-- )
        {
            n[i] = 0;
            if ( num )
            {
                n[i] = num % 10;
                num /= 10;
            }
        }
        int i;

        clm = 16 - clm;
        for ( i = clm; i < 16; i++ )
        {
            if ( n[i] || ctrl == 2 )
            {
                *sj++ = n[i] + '0';
                ctrl = 2;
            }
            else if ( ( ctrl == 0 && i == 15 ) || ( !n[i] && i == 15 ) )
            {
                *sj++ = '0';
            }
            else if ( ctrl == 1 )
            {
                *sj++ = ' ';
            }
        }
    }
    *sj = 0;
    return ret;
}

/*
================
sjis2dec
================
*/
int sjis2dec( char *sj )
{
    int num;

    if ( sj[0] < '0' || sj[0] > '9' )
    {
        return -1;
    }
    if ( sj[1] < '0' || sj[1] > '9' )
    {
        return -1;
    }
    num = ( sj[0] - '0' ) * 10;
    num += sj[1] - '0';
    return num;
}


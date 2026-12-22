// font.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FONT_H
#define FONT_H

#include "system/sprite.h"

class ccBltData;
class ccLayer;
class ccKanji;

class ccFont : public ccSprite
{   // size 0xd0
public:
    void MakeSignedNum( int clm, long num );
    void MakeNum( int t, int clm, unsigned long num );
    void SetType( int t );

};

// invented names: ccSprite inlines retail expands wherever a font is placed or coloured (they belong to ccSprite)
// SetFontPos places the font; SetFontRGB sets its first vertex colour from a packed colour
static inline void SetFontPos( ccFont *f, int x, int y )
{
    f->dx = x;
    f->dy = y;
}

static inline void SetFontRGB( ccFont *f, unsigned long col )
{
    f->color[0][0] = ( col & 0xff ) | ( ( col & 0xff00 ) << 24 );
    f->color[0][1] = ( f->color[0][1] & 0xffffffff00000000 ) | ( ( col & 0xff0000 ) >> 16 );
}

// SetFontColor takes a ccSpriteColorTable index
static inline void SetFontColor( ccFont *f, int idx )
{
    SetFontRGB( f, ccSpriteColorTable[idx] );
}

struct ccBattleAbility
{   // size 0x10
    short pAtk;                                  // 0x00
    short pDef;                                  // 0x02
    short pHit;                                  // 0x04
    short pEva;                                  // 0x06
    short mAtk;                                  // 0x08
    short mDef;                                  // 0x0a
    short mHit;                                  // 0x0c
    short mEva;                                  // 0x0e
};

struct ccAttribute
{   // size 0xc
    short soil;                                  // 0x00
    short water;                                 // 0x02
    short fire;                                  // 0x04
    short wind;                                  // 0x06
    short thunder;                               // 0x08
    short dark;                                  // 0x0a
};

struct ccTolerance
{   // size 0x4
    short spirit;                                // 0x00
    short body;                                  // 0x02
};

struct ccCharParamElement
{   // size 0x20
    ccBattleAbility battleAbility;               // 0x00
    ccAttribute attribute;                       // 0x10
    ccTolerance tolerance;                       // 0x1c
};

struct ccCharBaseParam
{   // size 0x24
    char *name;                                  // 0x00
    char *ccsname;                               // 0x04
    int type;                                    // 0x08
    short id;                                    // 0x0c
    short level;                                 // 0x0e
    short exp;                                   // 0x10
    int gold;                                    // 0x14
    float height;                                // 0x18
    float width;                                 // 0x1c
    void *msg;                                   // 0x20
};

struct GROWTH_PARAM
{   // size 0x18
    short level;                                 // 0x00
    short size;                                  // 0x02
    short smell;                                 // 0x04
    short crooked;                               // 0x06
    short cruel;                                 // 0x08
    short iq;                                    // 0x0a
    short pure;                                  // 0x0c
    short type[3];                               // 0x0e
    int foodNum;                                 // 0x14
};

class ccKanji : public ccSprite
{   // size 0xe8
public:
    // invented inlines: retail expands one after every ccSprite constructor of a ccKanji (Init( 3, 16 ) for a
    // member or an array element, whose constructor retail names __ct__7ccKanjiFv; ccInitKanji passes its own
    // values)
    ccKanji() { Init( 3, 16 ); }
    ccKanji( int l, int m ) { Init( l, m ); }
    void Init( int l, int m );
    void SetClm( int c, int u, int v, int wi );
    ~ccKanji();
    void Disp( char *str, int c, float , float  );
    void Extract( char *str );

    // invented name: retail loads the kanji before the value (ccMessage::Disp)
    void SetKt( int t )
    {
        kt = t;
    }
    ccBltData *biT;                              // 0xd0
    short kt;                                    // 0xd4
    short clm;                                   // 0xd6
    int texAdrsIndex;                            // 0xd8
    u_long128 * texAdrs[2];                      // 0xdc
};

struct ccItemList
{   // size 0x4
    short id;                                    // 0x00
    char category;                               // 0x02
    char num;                                    // 0x03
};

struct ccEquipment
{   // size 0xc
    short head;                                  // 0x00
    short body;                                  // 0x02
    short arm;                                   // 0x04
    short leg;                                   // 0x06
    short weapon;                                // 0x08
    short shield;                                // 0x0a
};

struct ccSpcParam
{   // size 0xdc
    ccCharBaseParam base;                        // 0x00
    short maxHP;                                 // 0x24
    short maxSP;                                 // 0x26
    ccCharParamElement elm;                      // 0x28
    ccCharParamElement real;                     // 0x48
    ccCharParamElement tune;                     // 0x68
    ccCharParamElement temp;                     // 0x88
    ccCharParamElement time;                     // 0xa8
    ccEquipment equipment;                       // 0xc8
    float velocity;                              // 0xd4
    short job;                                   // 0xd8
    short friendship;                            // 0xda
};

struct ccScFadeElement
{   // size 0x24
    short status;                                // 0x00
    short cnt;                                   // 0x02
    short tcnt;                                  // 0x04
    short tcnt1;                                 // 0x06
    short tcnt2;                                 // 0x08
    float dx;                                    // 0x0c
    float dy;                                    // 0x10
    float sx;                                    // 0x14
    float sy;                                    // 0x18
    int col0;                                    // 0x1c
    int col1;                                    // 0x20
};
int ccKanjiStrlen( char *m );
int sjis2dec( char *sj );
void fontOffFlip();
void fontOnFlip();
void fontSend( ccLayer *sl );
int ccKanjiStrWidth( char *m, int kt );
void fontSetup();
char *ccKanjiStrSeparate( char *m, int n );
void ccKanjiStrcat( char *s0, char *s1, int m );
ccKanji *ccInitKanji( int m, int t );
void fontInit();
char *dec2sjis( int num, char *sj, int clm, int ctrl );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccLayer *fontLayer;
extern ccFont *font;
extern ccFont *fontDef;
extern ccFont *fontSys;
extern ccSprite *fontTex;
class ccScFade;
extern ccScFade *scFadeSys;
extern ccScFade *scFadeDef;

// the two font images (font.cpp's data)
extern char ef8x16[];
extern char ef12x20[];

// invented name: the alpha word of a font's colour (ccSprite::SetAlpha's twin)
static inline void SetFontAlpha( ccFont *f, int a )
{
    f->color[0][1] = ( f->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
}

// invented name: the step to the next character and line, from the cell's size at the font's scale
static inline void SetFontCell( ccFont *f, float w, float h )
{
    f->dx = w * f->sx;
    f->dy = h * f->sy;
}

#endif // FONT_H

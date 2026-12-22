// font.cpp -- TODO: one-line purpose

#include "system/font.h"

/*
================
fontInit
================
*/
#ifdef NON_MATCHING // 0015c900 fontInit__Fv
void fontInit()
{
    // TODO
}
#endif

/*
================
fontSetup
================
*/
#ifdef NON_MATCHING // 0015ca70 fontSetup__Fv
void fontSetup()
{
    // TODO
}
#endif

/*
================
fontSend
================
*/
#ifdef NON_MATCHING // 0015cb00 fontSend__FP7ccLayer
void fontSend( ccLayer *sl )
{
    // TODO
}
#endif

/*
================
fontOnFlip
================
*/
#ifdef NON_MATCHING // 0015cb90 fontOnFlip__Fv
void fontOnFlip()
{
    // TODO
}
#endif

/*
================
fontOffFlip
================
*/
#ifdef NON_MATCHING // 0015cbd0 fontOffFlip__Fv
void fontOffFlip()
{
    // TODO
}
#endif

/*
================
ccFont::SetType
================
*/
#ifdef NON_MATCHING // 0015cc20 SetType__6ccFontFi
void ccFont::SetType( int t )
{
    // TODO
}
#endif

/*
================
ccFont::MakeNum
================
*/
#ifdef NON_MATCHING // 0015cd40 MakeNum__6ccFontFiiUl
void ccFont::MakeNum( int t, int clm, unsigned long num )
{
    // TODO
}
#endif

/*
================
ccFont::MakeSignedNum
================
*/
#ifdef NON_MATCHING // 0015cde0 MakeSignedNum__6ccFontFil
void ccFont::MakeSignedNum( int clm, long num )
{
    // TODO
}
#endif

/*
================
bits2str
================
*/
#ifdef NON_MATCHING // 0015ce50 bits2str__FiiUlPc
static void bits2str( int bit, int clm, unsigned long num, char *str )
{
    int i;                                   // t1
    unsigned long mask;                      // t0
    // TODO
}
#endif

/*
================
dec2str
================
*/
#ifdef NON_MATCHING // 0015cec0 dec2str__FiUlPci
static void dec2str( int clm, unsigned long num, char *str, int f )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
sdec2str
================
*/
#ifdef NON_MATCHING // 0015cfc0 sdec2str__FilPci
static void sdec2str( int clm, long num, char *str, int f )
{
    char s;                                  // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccKanji::Init
================
*/
#ifdef NON_MATCHING // 0015d0f0 Init__7ccKanjiFii
void ccKanji::Init( int l, int m )
{
    int sch;                                 // v0
    int scw;                                 // v0
    int sth;                                 // s2
    int stw;                                 // s0
    // TODO
}
#endif

/*
================
ccKanji::~ccKanji
================
*/
#ifdef NON_MATCHING // 0015d300 __dt__7ccKanjiFv
ccKanji::~ccKanji()
{
    // TODO
}
#endif

/*
================
ccGetExtendedCode
================
*/
#ifdef NON_MATCHING // 0015d390 ccGetExtendedCode__FUs
static unsigned short ccGetExtendedCode( unsigned short code )
{
    // TODO
}
#endif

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
    S *s;                                    // v0
    // TODO
}
#endif

/*
================
ccKanji::Disp
================
*/
#ifdef NON_MATCHING // 0015e380 Disp__7ccKanjiFPciff
void ccKanji::Disp( char *str, int c, float , float  )
{
    int alpha;                               // v0
    char ch;                                 // sp+192
    int afi;                                 // s5
    int aflp;                                // s7
    int f;                                   // s4
    int cs;                                  // sp+176
    int cm;                                  // s3
    int cn;                                  // s6
    float dxo;                               // sp+352
    int x;                                   // fp
    int v;                                   // s2
    int u;                                   // sp+160
    unsigned int code;                       // a0
    char *name;                              // v0
    // char *name;                              // v0 (listed again: an inner block's local of the same name)
    int ixn;                                 // a2
    int ix;                                  // a1
    char strn[82];                           // sp+256
    // TODO
}
#endif

/*
================
ccKanji::SetClm
================
*/
#ifdef NON_MATCHING // 0015edb0 SetClm__7ccKanjiFiiii
void ccKanji::SetClm( int c, int u, int v, int wi )
{
    int sv;                                  // t1
    int su;                                  // v1
    // TODO
}
#endif

/*
================
ccInitKanji
================
*/
#ifdef NON_MATCHING // 0015ee40 ccInitKanji__Fii
ccKanji *ccInitKanji( int m, int t )
{
    ccKanji *k;                              // v0
    int ln;                                  // s0
    // TODO
}
#endif

/*
================
ccKanjiStrcat
================
*/
#ifdef NON_MATCHING // 0015eed0 ccKanjiStrcat__FPcPci
void ccKanjiStrcat( char *s0, char *s1, int m )
{
    unsigned int code;                       // a0
    char *name;                              // v0
    // char *name;                              // v0 (listed again: an inner block's local of the same name)
    int i;                                   // t0
    char *s2;                                // a3
    char str[51];                            // sp+16
    // TODO
}
#endif

/*
================
ccKanjiStrlen
================
*/
#ifdef NON_MATCHING // 0015f120 ccKanjiStrlen__FPc
int ccKanjiStrlen( char *m )
{
    unsigned int code;                       // v0
    char *name;                              // v0
    // char *name;                              // v0 (listed again: an inner block's local of the same name)
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccKanjiStrWidth
================
*/
#ifdef NON_MATCHING // 0015f2a0 ccKanjiStrWidth__FPci
int ccKanjiStrWidth( char *m, int kt )
{
    unsigned int code;                       // a0
    char *name;                              // v0
    // char *name;                              // v0 (listed again: an inner block's local of the same name)
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccKanjiStrSeparate
================
*/
#ifdef NON_MATCHING // 0015f860 ccKanjiStrSeparate__FPci
char *ccKanjiStrSeparate( char *m, int n )
{
    int i;                                   // a2
    // TODO
}
#endif

/*
================
dec2sjis
================
*/
#ifdef NON_MATCHING // 0015f8e0 dec2sjis__FiPcii
char *dec2sjis( int num, char *sj, int clm, int ctrl )
{
    int i;                                   // v0
    // int i;                                   // t0 (listed again: an inner block's local of the same name)
    char n[16];                              // sp
    char *ret;                               // v0
    // TODO
}
#endif

/*
================
sjis2dec
================
*/
#ifdef NON_MATCHING // 0015fa30 sjis2dec__FPc
int sjis2dec( char *sj )
{
    int num;                                 // v0
    // TODO
}
#endif


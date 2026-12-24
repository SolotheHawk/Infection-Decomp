// book.cpp -- TODO: one-line purpose

#include "source/book.h"
#include "source/sndlib.h"
#include "source/sdmng.h"
#include "system/system.h"
#include "system/syspad.h"
#include "source/mother.h"
#include "system/libcc3d.h"

// pad bits (invented names, after the SCE pad's)
#define PAD_UP      0x1000
#define PAD_DOWN    0x4000

/*
================
SetCharInfo
================
*/
#ifdef NON_MATCHING // 0040bcd0 SetCharInfo__FP8CHARINFO
static void SetCharInfo( CHARINFO *charinfo )
{
    int iln;                                 // s2
    // int iln;                                 // s2 (listed again: an inner block's local of the same name)
    // int iln;                                 // s5 (listed again: an inner block's local of the same name)
    int j;                                   // s4
    int i;                                   // s3
    ccItemList *list;                        // v0
    ccNpcParam *npc;                         // v0
    ccSpcParam *spc;                         // s2
    // TODO
}
#endif

/*
================
itoa
================
*/
#ifdef NON_MATCHING // 0040c270 itoa__FPci
static void itoa( char *s0, int num )
{
    int i;                                   // a2
    int flag;                                // v1
    // TODO
}
#endif

/*
================
itoa_ns
================
*/
#ifdef NON_MATCHING // 0040c410 itoa_ns__FPci
static void itoa_ns( char *s0, int num )
{
    int i;                                   // a2
    int flag;                                // v1
    // TODO
}
#endif

/*
================
BOOK::CheckBookLimit
================
*/
#ifdef NON_MATCHING // 0040c570 CheckBookLimit__4BOOKFii
int BOOK::CheckBookLimit( int idx, int val )
{
    int vol;                                 // v0
    // TODO
}
#endif

/*
================
BOOK::BOOK
================
*/
#ifdef NON_MATCHING // 0040c7b0 __ct__4BOOKFi
BOOK::BOOK( int t )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
BOOK::Draw
================
*/
#ifdef NON_MATCHING // 0040cb80 Draw__4BOOKFv
void BOOK::Draw()
{
    int i;                                   // v1
    // TODO
}
#endif

/*
================
BOOK::CheckItemGet
================
*/
void BOOK::CheckItemGet()
{
    switch ( type )
    {
    case 0:
        CheckItemGet01();
        break;
    case 1:
        CheckItemGet02();
        break;
    case 2:
        CheckItemGet03();
        break;
    case 3:
        CheckItemGet04();
        break;
    case 4:
        CheckItemGet05();
        break;
    case 5:
        CheckItemGet06();
        break;
    case 6:
        CheckItemGet07();
        break;
    case 7:
        CheckItemGet08();
        break;
    }
}

/*
================
BOOK::PadControl
================
*/
void BOOK::PadControl()
{
    switch ( type )
    {
    case 0:
        PadControl01();
        break;
    case 1:
        PadControl02();
        break;
    case 2:
        PadControl03();
        break;
    case 3:
        PadControl04();
        break;
    case 4:
        PadControl05();
        break;
    case 5:
        PadControl06();
        break;
    case 6:
        PadControl07();
        break;
    case 7:
        PadControl08();
        break;
    }
    if ( isSubWinOpen == 0 && cancelFlag == 0 && wait == 0 )
    {
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            exit = 1;
        }
    }
}

/*
================
BOOK::BookAddItem
================
*/
#ifdef NON_MATCHING // 0040d990 BookAddItem__4BOOKFP8BOOKITEM
int BOOK::BookAddItem( BOOKITEM * )
{
    char str[128];                           // sp+160
    char tmp[128];                           // sp+32
    int flag;                                // v0
    int num;                                 // v0
    // TODO
}
#endif

/*
================
BOOK::GetBook01Item
================
*/
#ifdef NON_MATCHING // 0040ddd0 GetBook01Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook01Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    int sec;                                 // v0
    int min;                                 // v0
    int hour;                                // v0
    // TODO
}
#endif

/*
================
BOOK::GetBook02Item
================
*/
#ifdef NON_MATCHING // 0040e220 GetBook02Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook02Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    // TODO
}
#endif

/*
================
BOOK::GetBook03Item
================
*/
#ifdef NON_MATCHING // 0040e6f0 GetBook03Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook03Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    // TODO
}
#endif

/*
================
BOOK::GetBook04Item
================
*/
#ifdef NON_MATCHING // 0040eca0 GetBook04Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook04Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    // TODO
}
#endif

/*
================
BOOK::GetBook06Item
================
*/
#ifdef NON_MATCHING // 0040f100 GetBook06Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook06Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    // TODO
}
#endif

/*
================
BOOK::GetBook07Item
================
*/
#ifdef NON_MATCHING // 0040f5d0 GetBook07Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook07Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    // TODO
}
#endif

/*
================
BOOK::GetBook08Item
================
*/
#ifdef NON_MATCHING // 0040faa0 GetBook08Item__4BOOKFP8BOOKITEMiiii
void BOOK::GetBook08Item( BOOKITEM *itemtbl, int type, int sel, int num, int  )
{
    char s1[128];                            // sp+272
    char s0[128];                            // sp+144
    // TODO
}
#endif

/*
================
BOOK::GetBookItem
================
*/
#ifdef NON_MATCHING // 0040ffb0 GetBookItem__4BOOKFP8BOOKITEMiii
void BOOK::GetBookItem( BOOKITEM *itemtbl, int value, int type, int sel )
{
    int n;                                   // s0
    // TODO
}
#endif

/*
================
BOOK::Disp01
================
*/
#ifdef NON_MATCHING // 00410410 Disp01__4BOOKFv
void BOOK::Disp01()
{
    char str[128];                           // sp+896
    char help[128];                          // sp+768
    char time[128];                          // sp+640
    char s3[128];                            // sp+512
    char s2[128];                            // sp+384
    char s1[128];                            // sp+256
    char s0[128];                            // sp+128
    int sec;                                 // s5
    int min;                                 // s2
    int hour;                                // s6
    int num;                                 // v0
    int y;                                   // s1
    int x;                                   // s0
    // TODO
}
#endif

/*
================
BOOK::CheckItemGet01
================
*/
void BOOK::CheckItemGet01()
{
    if ( wait == 1 || wait == 0 )
    {
        GetBookItem( Book10Item, checkValue[0], type, 0 );
        GetBookItem( Book11Item, checkValue[1], type, 1 );
    }
}

/*
================
BOOK::PadControl01
================
*/
void BOOK::PadControl01()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel == 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel == 1 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet02
================
*/
void BOOK::CheckItemGet02()
{
    if ( wait == 1 )
    {
        GetBookItem( Book20Item, checkValue[0], type, 0 );
        GetBookItem( Book21Item, checkValue[1], type, 1 );
        GetBookItem( Book22Item, checkValue[2], type, 2 );
    }
}

/*
================
BOOK::PadControl02
================
*/
void BOOK::PadControl02()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 2 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet03
================
*/
void BOOK::CheckItemGet03()
{
    if ( isSubWinOpen == 0 && wait == 1 )
    {
        GetBookItem( Book30Item, checkValue[0], type, 1 );
        GetBookItem( Book32Item, checkValue[2], type, 2 );
        GetBookItem( Book31Item, checkValue[1], type, 0 );
        GetBookItem( Book33Item, checkValue[3], type, 3 );
    }
}

/*
================
BOOK::PadControl03
================
*/
#ifdef NON_MATCHING // 004111a0 PadControl03__4BOOKFv
void BOOK::PadControl03()
{
    int i;                                   // v0
    // TODO
}
#endif

/*
================
BOOK::CheckItemGet04
================
*/
void BOOK::CheckItemGet04()
{
    if ( isSubWinOpen == 0 && wait == 1 )
    {
        GetBookItem( Book40Item, checkValue[0], type, 0 );
        GetBookItem( Book41Item, checkValue[1], type, 1 );
    }
}

/*
================
BOOK::PadControl04
================
*/
#ifdef NON_MATCHING // 00411940 PadControl04__4BOOKFv
void BOOK::PadControl04()
{
    int i;                                   // v0
    // TODO
}
#endif

/*
================
BOOK::PadControl05
================
*/
#ifdef NON_MATCHING // 00412050 PadControl05__4BOOKFv
void BOOK::PadControl05()
{
    int i;                                   // v0
    // TODO
}
#endif

/*
================
BOOK::CheckItemGet05
================
*/
void BOOK::CheckItemGet05()
{
    if ( wait == 1 )
    {
        GetBookItem( Book50Item, checkValue[0], type, 0 );
    }
}

/*
================
BOOK::CheckItemGet06
================
*/
void BOOK::CheckItemGet06()
{
    if ( wait == 1 )
    {
        GetBookItem( Book60Item, checkValue[0], type, 0 );
        GetBookItem( Book61Item, checkValue[1], type, 1 );
        GetBookItem( Book62Item, checkValue[2], type, 2 );
    }
}

/*
================
BOOK::PadControl06
================
*/
void BOOK::PadControl06()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 2 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::CheckItemGet07
================
*/
void BOOK::CheckItemGet07()
{
    if ( wait == 1 )
    {
        GetBookItem( Book70Item, checkValue[0], type, 0 );
        GetBookItem( Book71Item, checkValue[1], type, 1 );
        GetBookItem( Book72Item, checkValue[2], type, 2 );
    }
}

/*
================
BOOK::CheckItemGet08
================
*/
void BOOK::CheckItemGet08()
{
    if ( wait == 1 )
    {
        if ( isSubWinOpen != 0 )
        {
            if ( isSubWinOpen == 1 )
            {
                GetBookItem( Book80Item, checkValue[0], type, 0 );
            }
            else
            {
                GetBookItem( Book81Item, checkValue[0], type, 1 );
                GetBookItem( Book82Item, checkValue[1], type, 2 );
            }
        }
    }
}

/*
================
BOOK::PadControl07
================
*/
void BOOK::PadControl07()
{
    if ( wait == 0 )
    {
        if ( msgDispFlag == 0 )
        {
            if ( ccSys->pad[0].push & PAD_DOWN )
            {
                if ( sel != 2 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel++;
                }
            }
            else if ( ccSys->pad[0].push & PAD_UP )
            {
                if ( sel != 0 )
                {
                    keyWait = 2;
                    ccSeOn( 17 );
                    sel--;
                }
            }
        }
    }
    else
    {
        wait--;
    }
}

/*
================
BOOK::PadControl08
================
*/
#ifdef NON_MATCHING // 00412aa0 PadControl08__4BOOKFv
void BOOK::PadControl08()
{
    int i;                                   // v0
    // TODO
}
#endif

/*
================
BOOK::Disp02
================
*/
#ifdef NON_MATCHING // 00413590 Disp02__4BOOKFv
void BOOK::Disp02()
{
    char str[128];                           // sp+464
    char help[128];                          // sp+336
    char s1[128];                            // sp+208
    char s0[128];                            // sp+80
    int num;                                 // v0
    int y;                                   // s2
    int x;                                   // s1
    // TODO
}
#endif

/*
================
BOOK::Disp03
================
*/
#ifdef NON_MATCHING // 00414250 Disp03__4BOOKFv
void BOOK::Disp03()
{
    char help[128];                          // sp+368
    char s1[128];                            // sp+240
    char s0[128];                            // sp+112
    int charNum;                             // v0
    int tradeNum;                            // s5
    int num;                                 // v0
    int y;                                   // v0
    int x;                                   // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
BOOK::Disp04
================
*/
#ifdef NON_MATCHING // 00415790 Disp04__4BOOKFv
void BOOK::Disp04()
{
    short *id;                               // v0
    WORDPARAM *wordparam;                    // v0
    char help[128];                          // sp+352
    char s1[128];                            // sp+224
    char s0[128];                            // sp+96
    int sp;                                  // v0
    int hp;                                  // s0
    int killNum;                             // v0
    int enemyNum;                            // v0
    int category;                            // v0
    // int id;                                  // v0 (listed again: an inner block's local of the same name)
    int num;                                 // v0
    int y;                                   // v0
    int x;                                   // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
BOOK::Disp05
================
*/
#ifdef NON_MATCHING // 00417170 Disp05__4BOOKFv
void BOOK::Disp05()
{
    char time[128];                          // sp+736
    char s4[128];                            // sp+608
    char s3[128];                            // sp+480
    char s2[128];                            // sp+352
    char s1[128];                            // sp+224
    char s0[128];                            // sp+96
    int money;                               // s3
    int sec;                                 // s2
    int min;                                 // s1
    int hour;                                // s0
    int num;                                 // a1
    int y;                                   // s2
    int x;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
BOOK::Disp06
================
*/
#ifdef NON_MATCHING // 00417d80 Disp06__4BOOKFv
void BOOK::Disp06()
{
    char help[128];                          // sp+336
    char s1[128];                            // sp+208
    char s0[128];                            // sp+80
    int num;                                 // v0
    int y;                                   // s2
    int x;                                   // s1
    // TODO
}
#endif

/*
================
BOOK::Disp07
================
*/
#ifdef NON_MATCHING // 00418a60 Disp07__4BOOKFv
void BOOK::Disp07()
{
    char help[128];                          // sp+336
    char s1[128];                            // sp+208
    char s0[128];                            // sp+80
    int num;                                 // v0
    int y;                                   // s2
    int x;                                   // s1
    // TODO
}
#endif

/*
================
BOOK::Disp08
================
*/
#ifdef NON_MATCHING // 00419740 Disp08__4BOOKFv
void BOOK::Disp08()
{
    ccNpcParam *inu;                         // v0
    char s2[128];                            // sp+368
    char s1[128];                            // sp+240
    char s0[128];                            // sp+112
    int foodTotal;                           // s5
    int num;                                 // v0
    int y;                                   // s2
    int x;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccThBookDelete
================
*/
#ifdef NON_MATCHING // 0041a890 ccThBookDelete__FPv
void ccThBookDelete( void * )
{
    // TODO
}
#endif

/*
================
ccThBook
================
*/
#ifdef NON_MATCHING // 0041a990 ccThBook__FPv
void ccThBook( void *data )
{
    ccMaterial *mat;                         // v0
    ccStream *ccsc;                          // s4
    ccClutChunk *clut;                       // v0
    char * clutname[8];                      // sp+112
    ccStream *ccs;                           // s4
    ccTscb *tsmStrm;                         // v0
    int bgcol;                               // s0
    int fn;                                  // s2
    ccScFade *fd;                            // v0
    int streamNum;                           // s4
    ccTscb *tsm;                             // s3
    // TODO
}
#endif


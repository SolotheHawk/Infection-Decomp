// book.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef BOOK_H
#define BOOK_H

#include "system/font.h"
#include "source/filelib.h"
#include "source/sdmng.h"
#include "source/evmng.h"

struct BOOKITEM;
class ccMask;
class ccMenuWindow;
class ccLayer;
class ccKanji;
struct ccEntryParam;
class ccStream;

struct CHARINFO
{   // size 0x78
    char name[32];                               // 0x00
    int tradeNum;                                // 0x20
    int isFriend;                                // 0x24
    int isOnline;                                // 0x28
    ccItemList item[16];                         // 0x2c
    int friendship;                              // 0x6c
    int partyTime;                               // 0x70
    int present;                                 // 0x74
};

struct ENEMYINFO
{   // size 0x24
    char name[32];                               // 0x00
    int killCnt;                                 // 0x20
};

struct SCROLL_INFO
{   // size 0x14
    int pageIndexNum;                            // 0x00
    int pageIndex;                               // 0x04
    int allIndexNum;                             // 0x08
    int allIndex;                                // 0x0c
    int pageTop;                                 // 0x10
};

class BOOK
{   // size 0x4d24
public:
    void PadControl();
    void Draw();
    void GetBookItem( BOOKITEM *itemtbl, int value, int type, int sel );
    int BookAddItem( BOOKITEM * );
    void PadControl08();
    void PadControl03();
    void PadControl02();
    void PadControl01();
    void PadControl07();
    void PadControl06();
    void PadControl05();
    void PadControl04();
    BOOK( int t );
    // invented inline: retail expands it in ccThBookDelete
    ~BOOK();
    // invented name: one frame of the book (retail expands it in ccThBook)
    void Ctrl();
    // invented names: the flash for a new item, the message held until it
    // is closed, and the fifth book's items (defined in book.cpp)
    void ItemEffect();
    void HoldMsg();
    void GetBook05Item( BOOKITEM *itemtbl, int type, int sel, int num );
    int CheckBookLimit( int idx, int val );
    void CheckItemGet08();
    void CheckItemGet04();
    void CheckItemGet05();
    void CheckItemGet06();
    void CheckItemGet07();
    void CheckItemGet01();
    void CheckItemGet02();
    void CheckItemGet03();
    void Disp06();
    void Disp07();
    void Disp04();
    void Disp05();
    void Disp02();
    void Disp03();
    void Disp01();
    void GetBook08Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void GetBook04Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void GetBook07Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void GetBook06Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void GetBook01Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void Disp08();
    void GetBook03Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void GetBook02Item( BOOKITEM *itemtbl, int , int type, int sel, int num );
    void CheckItemGet();
    // invented name: places the page's title (defined in book.cpp)
    int SetTitlePos( int t, char *&s );
    // invented names: inline helpers of the list pages, defined in book.cpp
    void ScrollTo( int idx );
    int NextFriend( int idx );
    int PrevFriend( int idx );
    int NextEnemy( int idx );
    int PrevEnemy( int idx );
    int NextMember( int idx );
    int NextFood( int idx );
    int PrevFood( int idx );

    int type;                                    // 0x00
    ccMask *bg;                                  // 0x04
    ccMenuWindow *win;                           // 0x08
    ccMenuWindow *button;                        // 0x0c
    ccLayer *buttonLayer;                        // 0x10
    ccKanji *title;                              // 0x14
    ccKanji * msg[140];                          // 0x18
    int sel;                                     // 0x248
    CHARINFO charData[68];                       // 0x24c
    ENEMYINFO enemyData[303];                    // 0x222c
    int scrollTop;                               // 0x4cc8
    int isSubWinOpen;                            // 0x4ccc
    int now;                                     // 0x4cd0
    int wait;                                    // 0x4cd4
    int msgDispFlag;                             // 0x4cd8
    int countOver;                               // 0x4cdc
    int checkValue[5];                           // 0x4ce0
    int helpDisp;                                // 0x4cf4
    SCROLL_INFO scrollInfo;                      // 0x4cf8
    int keyWait;                                 // 0x4d0c
    int curX;                                    // 0x4d10
    int curY;                                    // 0x4d14
    int selMax;                                  // 0x4d18
    int cancelFlag;                              // 0x4d1c
    int exit;                                    // 0x4d20
};

struct BOOKITEM
{   // size 0xc
    int cnt;                                     // 0x00
    int category;                                // 0x04
    int item;                                    // 0x08
};

struct ccEntry
{   // size 0x48
    int exist;                                   // 0x00
    ccChar * (*func)(ccEntry *);                 // 0x04
    int esize;                                   // 0x08
    ccEntryParam *ep;                            // 0x0c
    ccStream *ccsc;                              // 0x10
    ccStream *ccsc2;                             // 0x14
    char (*anm)[30];                             // 0x18
    char clut[30] __attribute__( ( aligned( 8 ) ) ); // 0x20
    ccFileList fileList;                         // 0x40
};

struct ccNpcParam
{   // size 0x24
    ccCharBaseParam base;                        // 0x00
};

struct ccEnemyParamData
{   // size 0x68
    ccCharBaseParam base;                        // 0x00
    short maxHP;                                 // 0x24
    short maxSP;                                 // 0x26
    ccCharParamElement elm;                      // 0x28
    ccBattleEffect beff;                         // 0x48
    short maxPP;                                 // 0x52
    short pDefPP;                                // 0x54
    short mDefPP;                                // 0x56
    int item[3];                                 // 0x58
    short Exdefense;                             // 0x64
};

struct ccEnemyTable
{   // size 0x1c0
    ccEnemyParamData param;                      // 0x00
    ccEntry entry;                               // 0x68
    ccEnemyThinkParam think;                     // 0xb0
    ccEnemySkillParam skill;                     // 0xd8
};

struct ccGimmickParam
{   // size 0x24
    ccCharBaseParam base;                        // 0x00
};

struct ccGimmickTable
{   // size 0x70
    ccGimmickParam param;                        // 0x00
    ccEntry entry;                               // 0x28
};

struct BOOKITEMDATA
{   // size 0x8
    int category;                                // 0x00
    int item;                                    // 0x04
};
void ccThBookDelete( void * );
void ccThBook( void *data );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char *bookTitle1;
extern char *bookAreaMsg;
extern char *bookTimeMsg;
extern char *bookCnt3;
extern char *bookTitle2;
extern char *bookMagicCircleMsg;
extern char *bookMagicCircleAllOpenMsg;
extern char *bookMagicCircleAllOpenMsg2;
extern char *bookTitle3;
extern char *bookCharList;
extern char *bookTradeTotal;
extern char *bookCharMsg0;
extern char *bookCharMsg1;
extern char *bookTradeMsg0;
extern char *bookTradeMsg1;
extern char *bookTradeMsg2;
extern char *bookTradeMsg3;
extern char *bookOnLine;
extern char *bookTradeItem;
extern char *bookCharMsg2;
extern char *bookBackMsg;
extern char *bookTitle4;
extern char *bookEnemyList;
extern char *bookEnemyListMsg0;
extern char *bookEnemyListMsg1;
extern char *bookEnemyListMsg2;
extern char *bookEnemySlainMsg0;
extern char *bookEnemySlainMsg1;
extern char *bookEnemyName;
extern char *bookEnemyData;
extern char *bookEnemyLevel;
extern char *bookEnemyHP;
extern char *bookEnemySP;
extern char *bookEnemySKILL;
extern char *bookEnemyItem;
extern char *bookNothing;
extern char *bookEnemyWeak0;
extern char *bookEnemyWeak1;
extern char *bookEnemyWeak2;
extern char *bookEnemyEncountMsg0;
extern char *bookTitle5;
extern char *bookPresentTotal;
extern char *bookPresentTotal2;
extern char *bookPresent2;
extern char *bookPlayTime;
extern char *bookTime;
extern char *bookFriendly;
extern char *bookFriendly1;
extern char *bookGP;
extern char *bookTitle6;
extern char *bookBoxOpen;
extern char *bookBreakCnt;
extern char *bookIdolCnt;
extern char *bookTitle7;
extern char *bookFountain;
extern char *bookMush;
extern char *bookGranpa;
extern char *bookSymbl;
extern char *bookEncountMsg;
extern char *bookEncountMsg2;
extern char *bookTitle8;
extern char *bookPuchiList;
extern char *bookPuchiFoodList;
extern char *bookPuchiName;
extern char *bookPuchiCnt;
extern char *puchiFoodTotal;
extern char *bookPuchiNum;
extern char *puchiFoodTotal2;
extern char *bookPuchiFood;
extern char *bookPuchiFoodNum;
extern char *bookCnt0;
extern char *bookCnt1;
extern char *bookCnt2;
extern char *hiddenName;
extern char *bookItemAddMsg;
extern char *bookWallPaperAdd;
extern char *bookBgmAdd;
extern char *bookMovieAdd;
extern char *bookMovieNotice;
extern BOOK *book;
extern int book01CountLimit[6];
extern int book02CountLimit[9];
extern int book03CountLimit[6];
extern int book04CountLimit[3];
extern int book05CountLimit[3];
extern int book06CountLimit[9];
extern int book07CountLimit[9];
extern int book08CountLimit[3];
extern char *bookServer[5];
extern char *countStopMsg[3];
extern BOOKITEMDATA bookItemList[189];
// the window of each book: top, width and height in characters
extern int BookOfs[8][3];
extern BOOKITEM Book10Item[22];
extern BOOKITEM Book11Item[12];
extern BOOKITEM Book20Item[21];
extern BOOKITEM Book21Item[9];
extern BOOKITEM Book22Item[9];
extern BOOKITEM Book30Item[7];
extern BOOKITEM Book32Item[2];
extern BOOKITEM Book31Item[12];
extern BOOKITEM Book33Item[2];
extern BOOKITEM Book40Item[8];
extern BOOKITEM Book41Item[2];
extern BOOKITEM Book50Item[10];
extern BOOKITEM Book60Item[16];
extern BOOKITEM Book61Item[16];
extern BOOKITEM Book62Item[10];
extern BOOKITEM Book70Item[11];
extern BOOKITEM Book71Item[11];
extern BOOKITEM Book72Item[16];
extern BOOKITEM Book80Item[2];
extern BOOKITEM Book81Item[11];
extern BOOKITEM Book82Item[2];
struct ccMsgData;
extern ccMsgData BookHelp40;
extern ccMsgData BookCounterStopHelpMsg;
extern ccMsgData BookHelp10;
extern ccMsgData BookHelp11;
extern ccMsgData BookHelp20;
extern ccMsgData BookHelp21;
extern ccMsgData BookHelp22;
extern ccMsgData BookHelp30;
extern ccMsgData BookHelp50;
extern ccMsgData BookHelp60;
extern ccMsgData BookHelp61;
extern ccMsgData BookHelp62;
extern ccMsgData BookHelp70;
extern ccMsgData BookHelp71;
extern ccMsgData BookHelp72;
extern ccMsgData BookHelp80;
extern ccMsgData BookHelp81;
extern ccMsgData BookHelp82;
extern ccMsgData BookItemMsg1;
extern ccMsgData BookItemMsg10;
extern ccMsgData BookItemMsg11;
extern ccMsgData BookItemMsg2;
extern ccMsgData BookItemMsg20;
extern ccMsgData BookItemMsg21;
extern ccMsgData BookItemMsg22;
extern ccMsgData BookItemMsg3;
extern ccMsgData BookItemMsg30;
extern ccMsgData BookItemMsg30_comp;
extern ccMsgData BookItemMsg31;
extern ccMsgData BookItemMsg31_comp;
extern ccMsgData BookItemMsg4;
extern ccMsgData BookItemMsg40;
extern ccMsgData BookItemMsg40_comp;
extern ccMsgData BookItemMsg5;
extern ccMsgData BookItemMsg50;
extern ccMsgData BookItemMsg6;
extern ccMsgData BookItemMsg60;
extern ccMsgData BookItemMsg61;
extern ccMsgData BookItemMsg62;
extern ccMsgData BookItemMsg7;
extern ccMsgData BookItemMsg70;
extern ccMsgData BookItemMsg71;
extern ccMsgData BookItemMsg72;
extern ccMsgData BookItemMsg8;
extern ccMsgData BookItemMsg80;
extern ccMsgData BookItemMsg81;
extern ccMsgData BookItemMsg81_comp;

#endif // BOOK_H

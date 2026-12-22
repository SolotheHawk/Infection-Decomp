// mailer.h -- MailList_control, the mail window of the desktop
//
// Bootstrapped from the retail debug info; maintained by hand from here.
// maillist and NEWmaillist are MSL std::vectors of mail pointers.

#ifndef MAILER_H
#define MAILER_H

#include "source/desktop.h"
#include "system/mslvector.h"
#include "system/system.h"

class ccStream;
class ccLayer;
class ccKanji;
class ccMask;
class ccAnm;
class ccClump;

class MailList_control
{   // size 0x18c
public:
    MailList_control();
    ~MailList_control();
    int MainMailer();
    void SetBack( ccStream *ccsc, ccLayer *layer, ccMask *mask1 );
    void DrawBack();
    void TimeAlphaCurDraw( int x, int y, int Modeflg, ccMask *MaskData );
    unsigned char CurRepeat( unsigned int key );
    void SetPhot();
    void SetResPhot();
    void Resetmail();
    int AddMailList();
    ccMailData *MailList();
    void SetMailData( ccMailData *mail );
    void SetMailData( ccReMailData *mail );
    unsigned char TempResDataDel();
    void WriteMail( int pos, ccMailData *mail );
    void WriteTitle( int breakRemit );
    void PreviewMail( ccMailData *mail );
    void ReplyMail( ccMailData *mail );
    void ReplyMailDel( ccMailData *mail );
    void SubReplyMail( ccMailData *Mail );
    int ResWindow_Control( ccMailData *mail );
    void PreviewRes( ccReMailData *mail, int flg );
    void SetA( ccKanji *kanji, int alpha );
    void ResWindow( RECT *SetSize, int Sety );
    void SetLength( int breakRemit );
    void SetLength( int pos, int breakRemit, ccMailData *mail );
    void SetLength( int pos, int breakRemit, ccReMailData *mail );
    void MoveLine();
    void MoveLine( int &pos, int line );
    int ReplyList( ccMailData *mail, int ResNo );
    void CheckList( int CheckNo );
    int InfoWindow();
    void InfoWindowEnd();
    int FlgCheck( ccMailData *flgmail );
    // invented name (mailer.cpp): a reply's text, title and sender
    void WriteReMail( ccReMailData *mail );

    ccAnm *Mailview;                             // 0x00
    char *MailviewList;                          // 0x04
    ccClump *NowPhot;                            // 0x08
    ccClump *OldPhot;                            // 0x0c
    char *PhotName[27];                          // 0x10
    ccStream *Tempstream;                        // 0x7c
    int PrePos;                                  // 0x80
    int Predel;                                  // 0x84
    int MinMax;                                  // 0x88
    int RePos;                                   // 0x8c
    int Redel;                                   // 0x90
    int shiftRemit;                              // 0x94
    int UpRemit;                                 // 0x98
    float IconScale;                             // 0x9c
    unsigned char IconSFlg;                      // 0xa0
    short NewMailNum;                            // 0xa2
    int ResNo;                                   // 0xa4
    int checkNo;                                 // 0xa8
    int lock;                                    // 0xac
    int ResMode;                                 // 0xb0
    int PreResMode;                              // 0xb4
    int PreResPos;                               // 0xb8
    unsigned char ChangePhotFlg;                 // 0xbc
    unsigned char ResW_RDEL_Flg;                 // 0xbd
    unsigned char ResW_DEL_Flg;                  // 0xbe
    short RepeatCount;                           // 0xc0
    ccMask *mask;                                // 0xc4
    std::vector<ccMailData> NEWmaillist;         // 0xc8
    std::vector<ccMailData> maillist;            // 0xd4
    ccLayer *kanjiLayer;                         // 0xe0
    ccLayer *resLayer;                           // 0xe4
    ccLayer *reskLayer;                          // 0xe8
    int counter;                                 // 0xec
    int mailnumber;                              // 0xf0
    int Numremit;                                // 0xf4
    ccKanji *kMail;                              // 0xf8
    ccKanji *kanji;                              // 0xfc
    ccKanji *reskanji;                           // 0x100
    ccKanji *ResSen;                             // 0x104
    ccMask *resmask;                             // 0x108
    char **sentence;                             // 0x10c
    char **ResSentence;                          // 0x110
    int ResubMode;                               // 0x114
    int preMode;                                 // 0x118
    int MailMode;                                // 0x11c
    int reflg;                                   // 0x120
    int alpha;                                   // 0x124
    int mailNO;                                  // 0x128
    int pushflg;                                 // 0x12c
    int pushcnt;                                 // 0x130
    int damyflg;                                 // 0x134
    ccMailData *mail;                            // 0x138
    RECT scrsize;                                // 0x13c
    RECT laysize;                                // 0x14c
    RECT ressize;                                // 0x15c
    RECT reLaysize;                              // 0x16c
    ccKanji *tmp_ResSen;                         // 0x17c
    char **tmp_ResSentence;                      // 0x180
    ccKanji *InfoKanji;                          // 0x184
    ccKanji *MailnumKanji;                       // 0x188
};

// invented name: MSL's vector::insert( pos, x ), which mslvector.h doesn't declare
static inline ccMailData **ccInsertMail( std::vector<ccMailData> &list, ccMailData **pos, ccMailData *const &x )
{
    int ofs = pos - list.begin();

    list.insert( (unsigned int *)pos, 1, (const unsigned int &)x );
    return list.begin() + ofs;
}

#endif // MAILER_H

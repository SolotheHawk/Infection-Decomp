// desktopMode.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef DESKTOPMODE_H
#define DESKTOPMODE_H

class ccStream;
class ccAnm;
class ccMask;
struct WallData;
class ccLayer;
class MailList_control;
class Web_control;
class Acces_control;
class Audio_control;
class SaveData_control;

class Desktop_control
{   // size 0x1d0
public:
    void DrawMailer();
    void SelectMode();
    void DrawWebnews( int  );
    void ChooseMode();
    void DrawAudio();
    void DrawAccess();
    ~Desktop_control();
    Desktop_control();
    void SetStream( ccStream *ccsc1 );
    void DrawData();
    int DrawLogo();
    void NewIconDraw();
    void PlayOpening();
    void SetWall();
    void DrawBack();
    void AddAllList();

    ccStream *ccsc;                              // 0x00
    ccStream *Backccsc;                          // 0x04
    char * BackAnm[5];                           // 0x08
    char * IconAnm[6];                           // 0x1c
    char * IconAnm_ON[6];                        // 0x34
    char * PageTitleAnm_R_O[6];                  // 0x4c
    char * PageTitleAnm_L_O[6];                  // 0x64
    char * PageTitleAnm_R_I[6];                  // 0x7c
    char * PageTitleAnm_L_I[6];                  // 0x94
    char * TitleLogo[6];                         // 0xac
    char * LogoAnm[6];                           // 0xc4
    char * OpenAnm[2];                           // 0xdc
    char * MailviewAnm[2];                       // 0xe4
    char *WebnewsAnm;                            // 0xec
    char *AccesAnm;                              // 0xf0
    char *AudioAnm;                              // 0xf4
    char * DataAnm[4];                           // 0xf8
    ccAnm *BackBar;                              // 0x108
    ccAnm *Title;                                // 0x10c
    ccAnm *ScrBack;                              // 0x110
    ccAnm *Back;                                 // 0x114
    ccAnm *Icon;                                 // 0x118
    ccAnm *PageTitle;                            // 0x11c
    ccAnm *PageTitle_IN;                         // 0x120
    ccAnm *PageTitle_OUT;                        // 0x124
    ccAnm *Logo;                                 // 0x128
    ccAnm *Opening;                              // 0x12c
    ccAnm *Mailview;                             // 0x130
    ccAnm *Webnews;                              // 0x134
    ccAnm *Acces;                                // 0x138
    ccAnm *Audio;                                // 0x13c
    ccAnm *Data;                                 // 0x140
    ccAnm *NewIcon;                              // 0x144
    ccMask *mask;                                // 0x148
    WallData *tempWall;                          // 0x14c
    int TmpCou;                                  // 0x150
    int fl;                                      // 0x154
    float IconPos[2][4] __attribute__( ( aligned( 16 ) ) ); // 0x160
    float IconY;                                 // 0x180
    float tmpIrot;                               // 0x184
    ccLayer *backlayer;                          // 0x188
    ccLayer *kanjilayer;                         // 0x18c
    int dsel;                                    // 0x190
    int LRflg;                                   // 0x194
    int App;                                     // 0x198
    int check;                                   // 0x19c
    int flg;                                     // 0x1a0
    int NewMail;                                 // 0x1a4
    int infoFlg;                                 // 0x1a8
    int DrawFlg;                                 // 0x1ac
    int alpha;                                   // 0x1b0
    unsigned char StartFlg;                      // 0x1b4
    unsigned char OpenFlg;                       // 0x1b5
    unsigned char Lock;                          // 0x1b6
    MailList_control *Mailer;                    // 0x1b8
    Web_control *weber;                          // 0x1bc
    Acces_control *acces;                        // 0x1c0
    Audio_control *audio;                        // 0x1c4
    SaveData_control *save;                      // 0x1c8
};

#endif // DESKTOPMODE_H

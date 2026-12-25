// menu.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MENU_H
#define MENU_H

#include "system/font.h"
#include "sdk/sce.h"

class ccChar;
struct ccBattleEffect;
struct ccItemList;
struct ccBattleAbility;
struct ccAttribute;
struct ccTolerance;
struct ccCondition;
class ccTscb;
class ccLayer;
class ccMenuWindow;
class ccSprite;
class ccKanji;
class ccFont;
class ccScFade;
class ccNoiz;
class ccStream;
class ccAnm;
class ccClump;
struct ccMenuElement;

class ccMenuCtrl
{   // size 0x240
public:
    void ItemBoxMenuT();
    void VenderMenu();
    void SpcMenu();
    void CloseMenuDisp();
    void GtRecordMenuDisp();
    void PartyMenu();
    void ConditionIconDisp( ccChar *cmnd, float x, float y, int a );
    void ItemDepositMenuDisp();
    void SystemMenu();
    void TradeMenuDisp();
    // invented names: the menu shown, 88 while another one is being changed
    // to, and the step that finishes a change
    int GetMenu()
    {
        int n = menu;

        if ( n != menuNext )
        {
            n = 88;
        }
        return n;
    }
    void ChangeStatus( int n );
    void ChangeMenu();
    void ChangeMenu( int m );
    void ImportantItemMenu();
    void TradeSubMenu();
    void NpcMenu();
    void VoiceMenuDisp();
    int SelectScr( int pn, int lim, int ofs );
    void GtNewMenuDisp();
    int AreaItem( int in, int ltype );
    void ItemMenuDisp();
    void VirusMenu();
    int SelectXY( int x0, int x1, int y0, int y1, int lim, int xs, int ys );
    void SetPanelBure( int id, short bure );
    void GateMenuT();
    void BreedingMenuDisp();
    void GtTownMenu();
    void ItemStatusMenu();
    void SellMenu();
    void RecordMenuDisp();
    void TargetMenuT();
    void VibrationMenuDisp();
    void BreederMenu();
    void VoiceMenu();
    void GtHackMenu();
    ~ccMenuCtrl();
    void DataDrainMenu();
    void ChatMenuT();
    void BeffDisp( float x, float y, ccBattleEffect *cono, ccBattleEffect *con );
    void SetProtect( int pn, ccChar *c );
    void ScreenMenu();
    void VibrationMenu();
    void ItemObjMenu();
    void ScreenMenuDisp();
    void SkillMenu();
    void StatusMenu();
    void SetSkillList( int sid, int ca, short *sklist, int flag );
    int AddSpcItem( ccChar *spc, int ca, int id, int num, int tf );
    void GateoutMenu();
    void GetItemMenu();
    void PersonalMenuT();
    void ItemMenu();
    void BreedingMenu();
    void TrapObjMenu();
    void CloseMenu();
    void LogoutMenu();
    void AddSpcItemSub( ccChar *spc, int ca, int id, int num );
    void TimeIdolMenu();
    void GtNewMenuT();
    void ExceptionDisp();
    void ThrowItemMenuDisp();
    void TradeMenu();
    void FountainMenuDisp2();
    void EquipStatusMenu();
    void SetImportantItemList( int ca, ccItemList *itlist, int flag );
    void FountainMenuDisp3();
    void DataDrainDemoMenu();
    void EquipStatusMenuDisp();
    void SkillMenuT();
    void DataDrainSubMenu();
    void NorainuMenu();
    void ThrowItemMenu();
    void ParameterDisp( float x, float y, ccBattleAbility *btr, ccBattleAbility *bto, ccAttribute *atr, ccAttribute *ato, ccTolerance *tor, ccTolerance *too );
    void ItemIdolMenu();
    void ItemBoxMenu();
    void SymbolMenu();
    void FountainMenu2();
    void PartyInMenuDisp();
    void LevelDisp( float x, float y, int cnum, int wf );
    void FountainMenu3();
    void ItemDrawMenuDisp();
    void PresentMenu();
    void BuyMenuDisp();
    void InitMenuList();
    void OpenMenu( int t );
    void ChatMenu();
    void SoundMenu();
    void GtTownMenuDisp();
    void FountainMenu();
    void EquipmentMenu();
    void FairyshopMenu();
    void PersonalMenuTS();
    void RecorderMenu();
    void PcMenu();
    void ResetMenu();
    void FacePanelDisp( float x, float y, int a, int cnum, int id, int hp, int mhp, int sp, int msp, int fcol, int fcol2 );
    void ChatMenu1();
    void GtNewMenu();
    void GateMenu();
    void ChatMenu2();
    void StreamMenu();
    ccMenuCtrl();
    void ChatMenu3();
    void BuyMenu();
    void ControllerMenu();
    void PartyInMenuT();
    void GtListMenu();
    void SoundMenuDisp();
    void StrwinMenu();
    int CheckMenuType();
    // invented name: locks the menu (retail loads the menu before the
    // constant)
    void Forbid() { forbid = 1; }
    // invented names: the menu's lock, targeting lock, party panel and map (retail loads the menu before the
    // constants in ccEvent::MenuBan, MenuClr and the panel and map helpers)
    void SetForbid( int f ) { forbid = f; }
    void SetTargetForbid( int f ) { targetForbid = f; }
    void SetPanelStatus( int s ) { panelStatus = s; }
    void SetMapStatus( int s ) { mapStatus = s; }
    void SetBgStatus( int s ) { bgStatus = s; }
    // invented names: retail loads the menu before the constants
    void SetInterNoiz( int n ) { interNoiz = n; }
    void SetPlAttack( int a ) { plAttack = a; }
    void OpenRequest( int req, int md )
    {
        openReqNum = req;
        mode = md;
        firstTime = 1;
    }
    // invented name: draws a string into the menu's text sprite (retail loads
    // the string before the sprite)
    void ExtractKanji( char *str ) { menuKanji->Extract( str ); }
    // invented name: draws the current list's entries as the choices (defined
    // in menu.cpp)
    void ExtractChoices();
    // invented name: draws what a number of an item costs (defined in menu.cpp)
    void DispTotalPrice( int gold, int x, int y );
    // invented name: draws a row of the shop's list (defined in menu.cpp)
    void DispShopLine( int *item, int line );
    void SetFountainCamera();
    // invented name: goes back to the menu that opened this one (defined in
    // menu.cpp)
    void ReturnMenu();
    void StrwinMenuDisp();
    void EquipmentMenuDisp();
    void PartyMenuT();
    void StillOn();
    void TargetMenu();
    void TalkMenu();
    void StatusMenuDisp();
    void ImportantItemMenuDisp();
    void PartyOutMenu();
    void OtonainuMenu();
    void InuMenu();
    void ControllerMenuDisp();
    void GtListMenuDisp();
    void PartyDisbandMenu();
    void BeffDisp( float x, float y, ccCondition *cono, ccCondition *con );
    void ChatMenuDisp();
    void PresentMenuDisp();
    void SkillMenuDisp();
    void OpenMenuNWD( int t );
    void SetMerchantCamera();
    void RecordMenu();
    void TrapBoxMenu();
    void DataDrainDemoMenuDisp();
    void Disp();
    void FoodMenu();
    void AreaInfoMenu();
    void ItemStatusMenuDisp();
    void SetItemList( int sid, int ca, ccItemList *itlist, int flag );
    void SetPlItemList( int ca, ccItemList *itlist, int flag );
    int Select( int pn, int lim, int af );
    void ReplaceItemMenu();
    void ItemDepositMenu();
    void SkillDisp( float x, float y, short *sklist );
    void SellMenuDisp();
    void ItemDrawMenu();
    void SetMenuFace( int code );
    void GtHackMenuDisp();
    void StillOff();
    void TransFieldMenu();
    void GtRecordMenu();
    void GtRandomMenu();
    void InuMenuDisp();
    void PartyInMenu();

    unsigned char panelBure[3];                  // 0x00
    unsigned char panelFlash[3];                 // 0x03
    short menu;                                  // 0x06
    short menuNext;                              // 0x08
    short menuStatus;                            // 0x0a
    short panelStatus;                           // 0x0c
    short bgStatus;                              // 0x0e
    short mapStatus;                             // 0x10
    short drainStatus;                           // 0x12
    short openReqNum;                            // 0x14
    short mode;                                  // 0x16
    short still;                                 // 0x18
    short proccess;                              // 0x1a
    short waitCount;                             // 0x1c
    short exceptionDisp;                         // 0x1e
    short battleCnt;                             // 0x20
    short teachCnt;                              // 0x22
    short cursolInit;                            // 0x24
    short cursolOff;                             // 0x26
    short fade;                                  // 0x28
    short bgCol;                                 // 0x2a
    short faceNum;                               // 0x2c
    ccTscb *tscb;                                // 0x30
    int alpha;                                   // 0x34
    int kanjiAlpha;                              // 0x38
    int targetAlpha;                             // 0x3c
    int panelAlpha;                              // 0x40
    int bgAlpha;                                 // 0x44
    int mapAlpha;                                // 0x48
    int cursolAlpha;                             // 0x4c
    int drainAlpha;                              // 0x50
    ccChar *cursolTarget;                        // 0x54
    ccLayer *menuLayer;                          // 0x58
    ccMenuWindow *menuWindow;                    // 0x5c
    ccMenuWindow *menuWindowPr;                  // 0x60
    ccSprite *menuWindowA;                       // 0x64
    ccSprite *eneLife;                           // 0x68
    ccSprite *targetCursol;                      // 0x6c
    ccKanji *menuKanji;                          // 0x70
    ccKanji *menuKanjiPr;                        // 0x74
    ccKanji *nameKanji;                          // 0x78
    ccKanji *nameKanjiPr;                        // 0x7c
    ccKanji * settingKanji[8];                   // 0x80
    short settingKanjiSend[8];                   // 0xa0
    ccFont *menuFont;                            // 0xb0
    ccFont *flyFont;                             // 0xb4
    ccScFade *menuFade;                          // 0xb8
    ccSprite * menuFace[4];                      // 0xbc
    ccSprite *menuIcon;                          // 0xcc
    ccSprite *itemIcon;                          // 0xd0
    ccSprite *conIcon;                           // 0xd4
    ccSprite *menuBg;                            // 0xd8
    ccSprite *menuDrain;                         // 0xdc
    ccSprite *menuProtect;                       // 0xe0
    ccSprite *menuMask;                          // 0xe4
    ccNoiz *menuNoiz;                            // 0xe8
    int reverseHead;                             // 0xec
    short streamFlag;                            // 0xf0
    short streamNum;                             // 0xf2
    short plAttack;                              // 0xf4
    short talkNum;                               // 0xf6
    short firstTime;                             // 0xf8
    short talkTradeFlag;                         // 0xfa
    short talkLoopCnt;                           // 0xfc
    short forbid;                                // 0xfe
    short forbidChatExcept;                      // 0x100
    short targetForbid;                          // 0x102
    short interNoiz;                             // 0x104
    short chatMember;                            // 0x106
    short chatAction;                            // 0x108
    short chatSkill;                             // 0x10a
    short equipSpcNum;                           // 0x10c
    short chatEquipStatus[2];                    // 0x10e
    ccEquipment chatEquip[2];                    // 0x112
    short mailCnt;                               // 0x12a
    short protect[12];                           // 0x12c
    short protectCnt[12];                        // 0x144
    ccChar * protectChar[12];                    // 0x15c
    int temp[8];                                 // 0x18c
    int drainItem[17];                           // 0x1ac
    int drainItemCnt;                            // 0x1f0
    ccChar * subTarget[16];                      // 0x1f4
    ccChar *dummyTarget;                         // 0x234
    int itemNum;                                 // 0x238
    int trapNum;                                 // 0x23c
};

// invented name: asks the menu to run an in-battle event stream (retail loads ccMenu once for the five stores)
static inline void ccRequestBossStream( ccMenuCtrl *menu, int num, int flag )
{
    menu->streamNum = num;
    menu->streamFlag = flag;
    menu->openReqNum = 0x104a;
    menu->mode = 0;
    menu->firstTime = 1;
}

// the crystals each server's row hides, and the party pictures the event streams draw (menu.cpp)
extern char *spcAnmTbl[];
extern char *spcDmyTbl[];

class ccHackMenu
{   // size 0xa0
public:
    int Select();
    ccHackMenu( ccStream *c );
    ~ccHackMenu();
    void Draw();

    int crystal;                                 // 0x00
    int frame;                                   // 0x04
    int complete;                                // 0x08
    int fontStatus;                              // 0x0c
    int fontAlpha;                               // 0x10
    int select;                                  // 0x14
    int selectCnt;                               // 0x18
    int selectOld;                               // 0x1c
    sceVu0IVECTOR setNum;                        // 0x20
    sceVu0FMATRIX mat;                           // 0x30
    ccStream *ccs;                               // 0x70
    ccLayer *layer;                              // 0x74
    ccLayer *maskLayer;                          // 0x78
    ccAnm *camAnm;                               // 0x7c
    ccAnm *backAnm;                              // 0x80
    ccAnm *crystalAnm;                           // 0x84
    ccAnm *frameAnm;                             // 0x88
    ccAnm *compAnm;                              // 0x8c
    ccSprite *hackMask;                          // 0x90
};

struct ccStrParty
{   // size 0x18
    ccClump * cmp[3];                            // 0x00
    ccAnm * anm[3];                              // 0x0c
};
int ccGetNowMaxColor( int n, int m );
void ccOpenGameOverMenu();
int ccGetParamColor( int n0, int n1 );
void ccThMenu( void *data );

extern ccMenuCtrl *ccMenu;         // camera.cpp

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int *itemShopItemList[5];
extern int *equipShopItemList[5];
extern int *magicShopItemList[5];
extern int *ItemBoxList[30];
extern int *idolItemList[30];
extern int *idolSubItemList[5];
extern int *areaItemList[];
extern int *DangerItemBoxList[];
extern int *SukaItemBoxList[];
// file static of menu.cpp: declared here until its data is written
extern ccMenuElement menuElementData[];

#endif // MENU_H

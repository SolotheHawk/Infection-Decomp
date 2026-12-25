// menu.cpp -- the in-game menu (ccMenuCtrl): its lists, windows and help lines, the gate and hacking menus

#include "source/menu.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "source/mother.h"
#include "system/syshelper.h"
#include "system/sysdrawenv.h"
#include "source/msgtbl.h"
#include "source/useitem.h"
#include "source/uprollstr.h"
#include "source/stream.h"
#include "system/libccs2.h"
#include "source/personal.h"
#include "source/skill.h"
#include "source/merchan.h"
#include "source/camera.h"
#include "system/fade.h"
#include "source/spc.h"
#include "source/evmsg.h"
#include "source/entctrl.h"
#include "system/font.h"
#include "source/calc.h"
#include "source/pgbreed.h"
#include "source/mcard.h"
#include "source/player.h"
#include "system/libcc3d.h"
#include "source/message.h"
#include "source/menuwin.h"
#include "source/sdmng.h"
#include "source/evmng.h"
#include "source/boss02.h"
#include "source/boss.h"
#include "source/filelib.h"
#include "system/thread.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "source/party.h"
#include "source/world_man.h"
#include "source/gimmick.h"
#include "source/fetbl.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/tradelst.h"
#include "source/gamectrl.h"
#include "source/menumsg.h"
#include "source/opening.h"

// pad bits (invented names, after the SCE pad's)
#define PAD_L1      0x0004
#define PAD_R1      0x0008
#define PAD_TRIANGLE 0x0010
#define PAD_SQUARE  0x0080
#define PAD_UP      0x1000
#define PAD_RIGHT   0x2000
#define PAD_DOWN    0x4000
#define PAD_LEFT    0x8000

static ccFileList flGtHackMenu = { 5, "XDHHACK.CCS" };
static ccFileList flContMenu = { 5, "XCONTROL.CCS" };
// the items the time idol gives, by rank (category << 16 | id)
static int timeIdolItem[5] = { 64, 0x90042, 0x80041, 0x70042, 0x60043 };

// the crystals of the hack menu: lit, flashing and dark objects
static char *hackCrystalOn[16] = {
    "OBJ_xdhon05", "OBJ_xdhon06", "OBJ_xdhon07", "OBJ_xdhon08",
    "OBJ_xdhon09", "OBJ_xdhon10", "OBJ_xdhon11", "OBJ_xdhon12",
    "OBJ_xdhon13", "OBJ_xdhon14", "OBJ_xdhon15", "OBJ_xdhon16",
    "OBJ_xdhon01", "OBJ_xdhon02", "OBJ_xdhon03", "OBJ_xdhon04",
};
static char *hackCrystalOnF[16] = {
    "OBJ_xdhon05f", "OBJ_xdhon06f", "OBJ_xdhon07f", "OBJ_xdhon08f",
    "OBJ_xdhon09f", "OBJ_xdhon10f", "OBJ_xdhon11f", "OBJ_xdhon12f",
    "OBJ_xdhon13f", "OBJ_xdhon14f", "OBJ_xdhon15f", "OBJ_xdhon16f",
    "OBJ_xdhon01f", "OBJ_xdhon02f", "OBJ_xdhon03f", "OBJ_xdhon04f",
};
static char *hackCrystalOff[16] = {
    "OBJ_xdhoff05", "OBJ_xdhoff06", "OBJ_xdhoff07", "OBJ_xdhoff08",
    "OBJ_xdhoff09", "OBJ_xdhoff10", "OBJ_xdhoff11", "OBJ_xdhoff12",
    "OBJ_xdhoff13", "OBJ_xdhoff14", "OBJ_xdhoff15", "OBJ_xdhoff16",
    "OBJ_xdhoff01", "OBJ_xdhoff02", "OBJ_xdhoff03", "OBJ_xdhoff04",
};
// a face sprite's ccs file and texture chunk, per character
static char *menuFaceCcsList[38] =
{
    "xwin_f00", "TEX_xwin_f00",
    "xwin_f00", "TEX_xwin_f01",
    "xwin_f00", "TEX_xwin_f02",
    "xwin_f00", "TEX_xwin_f03",
    "xwin_f00", "TEX_xwin_f04",
    "xwin_f00", "TEX_xwin_f05",
    "xwin_f00", "TEX_xwin_f06",
    "xwin_f00", "TEX_xwin_f07",
    "xwin_f00", "TEX_xwin_f08",
    "xwin_f00", "TEX_xwin_f09",
    "xwin_f00", "TEX_xwin_f10",
    "xwin_f00", "TEX_xwin_f11",
    "xwin_f00", "TEX_xwin_f12",
    "xwin_f00", "TEX_xwin_f13",
    "xwin_f00", "TEX_xwin_f14",
    "xwin_f00", "TEX_xwin_f15",
    "xwin_f00", "TEX_xwin_f16",
    "xwin_f00", "TEX_xwin_f17",
    "xwin_f00", "TEX_xwin_f18"
};
static ccMenuList menuList[89];

static char **ccCheckMenuFaceName( int num );
static char **ccCheckMenuFaceNameParty( int num );
static void ccThStrParty( ccTscb *tscb );
static void ccThEquipMenu( ccTscb *tscb );
static void ccThControllerMenu( ccTscb *tscb );

// invented names: open a voiced talk, or change to another (the arguments are
// read before ccMsg)
static inline void ccOpenTalk( ccEvMsgData *msg, char *name, int voice,
                               int mode )
{
    ccMsg->Open( msg, name, voice, mode );
}

// invented name: the same, for a line with no event number
static inline void ccOpenTalk( ccMsgData *msg, char *name, int voice,
                               int mode )
{
    ccMsg->Open( msg, name, voice, mode );
}

static inline void ccChangeTalk( ccEvMsgData *msg, char *name, int voice,
                                 int mode )
{
    ccMsg->Change( msg, name, voice, mode );
}

// invented name: the next line of a talk table, numbered by its entry
static inline void ccChangeLine( ccEvMsgData *em, int n )
{
    em += n;
    ccChangeTalk( em, em->name, 2, n );
}

// invented name: places a sprite at a column computed in ints
static inline void SetSpritePosXF( ccSprite *s, int x, float y )
{
    s->dx = x;
    s->dy = y;
}

// invented name: an item as one number, the category above the id
static inline int ccGetItemCode( ccItemList *il )
{
    return ( il->category << 16 ) | (unsigned short)il->id;
}

// invented name: sets a character's money, up to the most it shows
static inline void ccSetGold( ccChar *c, int gold )
{
    if ( gold > 9999999 )
    {
        gold = 9999999;
    }
    c->base->gold = gold;
}

// invented name: a character's money, ccSetGold's counterpart
static inline int ccGetGold( ccChar *c )
{
    return c->base->gold;
}

// invented name: sets a character's money, under ten million
static inline void ccSetGoldLimit( ccChar *c, int gold )
{
    if ( gold >= 10000000 )
    {
        gold = 9999999;
    }
    c->base->gold = gold;
}

// invented name: the list's menu to go back to
static inline int ccGetPrevMenu( ccMenuList *ml )
{
    return ml->prev;
}

// invented name: fills one entry of an item list
static inline void ccSetItemData( ccItemList *il, int id, int category, int num )
{
    il->category = category;
    il->id = id;
    il->num = num;
}

// invented name: counts one more, up to max
static inline void ccCountUp( short *count, int max )
{
    ( *count )++;
    if ( *count > max )
    {
        *count = max;
    }
}

// invented name: the trade talk's line in a round of the talk
static inline int ccGetTalkTop( int n, int round )
{
    return n + ( round + 1 ) * 3;
}

// invented names: the data hack viewer's thread and the game's setup mode
static inline void ccStartHackView( ccTscb *t )
{
    t->param[0] = 1;
}

static inline void ccSetGtHackSetup( ccGame *g )
{
    g->setupMode = 1;
}

// invented name: one more of a Puchiguso food has been used
static inline void ccCountFood( ccSaveData *save, int id )
{
    id -= 26;
    ccCountUp( &save->pucciFoodCount[id], 10000 );
}

// invented name: one of evmsg's tables, the parody mode's or the usual one
static inline ccEvMsgData *ccGetEvTable( int n )
{
    if ( saveData->parodyFlag )
    {
        return evMsgTblM1p[n];
    }
    return evMsgTblM1[n];
}

// invented name: a party character's saved parameters
static inline ccSpcParam *ccGetSpcData( ccSaveData *save, int id )
{
    return &save->spcParam[id];
}

// invented name: the confirm or cancel button, with its sound, if one was
// pushed (cancel first)
static inline int ccPushButton()
{
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        ccSeOn( 19 );
        return saveData->assignPADcancel;
    }
    if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        ccSeOn( 18 );
        return saveData->assignPADok;
    }
    return 0;
}

// invented name: the cancel button, with its sound, if it was pushed
static inline int ccPushCancel()
{
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        ccSeOn( 19 );
        return saveData->assignPADcancel;
    }
    return 0;
}

// invented name: the OK button, with its sound, if it was pushed
static inline int ccPushOK()
{
    if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        ccSeOn( 18 );
        return saveData->assignPADok;
    }
    return 0;
}

// invented name: the cancel or OK button, if one is repeating (OK wins)
static inline int ccGetRepeat()
{
    int b = 0;

    if ( ccSys->pad[0].repeat & saveData->assignPADcancel )
    {
        b = saveData->assignPADcancel;
    }
    if ( ccSys->pad[0].repeat & saveData->assignPADok )
    {
        b = saveData->assignPADok;
    }
    return b;
}

// invented name: one more area visited, up to 10000
static inline void ccCountArea( ccSaveData *save )
{
    save->areaCount++;
    if ( save->areaCount > 10000 )
    {
        save->areaCount = 10000;
    }
}

// invented name: whether a gate word has been learned
static inline int ccCheckWord( ccSaveData *save, int n )
{
    return save->wordList[n / 32] & ( 1 << ( n % 32 ) );
}

// invented name: whether an area's virus protection is broken
static inline int ccCheckProtectArea( ccSaveData *save, int n )
{
    return save->protectArea[n / 32] & ( 1 << ( n % 32 ) );
}

// invented name: marks an area's virus protection as broken
static inline void ccSetProtectArea( ccSaveData *save, int n )
{
    save->protectArea[n / 32] |= 1 << ( n % 32 );
}

// invented name: one more item box, up to 10000
static inline void ccCountItemBox( ccSaveData *save )
{
    save->itemBoxCount++;
    if ( save->itemBoxCount > 10000 )
    {
        save->itemBoxCount = 10000;
    }
}

// invented name: one more item object, up to 10000
static inline void ccCountItemObj( ccSaveData *save )
{
    save->itemObjCount++;
    if ( save->itemObjCount > 10000 )
    {
        save->itemObjCount = 10000;
    }
}

// invented name: one more item idol, up to 10000
static inline void ccCountItemIdol( ccSaveData *save )
{
    save->itemIdolCount++;
    if ( save->itemIdolCount > 10000 )
    {
        save->itemIdolCount = 10000;
    }
}

// invented name: the current field's list in a table of six per server
static inline int *ccGetFieldList( int **tbl, int server )
{
    int attr = worldman->GetFieldAttrb();

    return tbl[server * 6 + attr];
}

// invented name: stores the screen position (the arguments are computed
// before saveData is read)
static inline void ccSetScreenPos( ccSaveData *save, int x, int y )
{
    save->screenX = x;
    save->screenY = y;
}

// invented name: one more symbol, up to 10000
static inline void ccCountSymbol( ccSaveData *save )
{
    save->symbolCount++;
    if ( save->symbolCount > 10000 )
    {
        save->symbolCount = 10000;
    }
}

// invented name: a party member who can be invited and isn't in the party
static inline int ccCheckPartyInvite( int id )
{
    int r = 0;

    if ( saveData->partyMemberFlag & ( 1 << id ) )
    {
        if ( ccPartyManager.CheckMemberID( id ) == -1 )
        {
            r = 1;
        }
    }
    return r;
}

// invented name: a help window of three lines
static inline void ccOpenList( char *m0, char *m1, char *m2 )
{
    ccMsg->OpenInfo( m0, m1, m2, 0, -20, 0 );
}

// invented name: a bit of a town's marked gate words
static inline int ccCheckGateMark( ccSaveData *save, int town, int n )
{
    return save->gateListMark[town][n / 32] & ( 1 << ( n % 32 ) );
}

// invented name: a town's breeding record
static inline GROWTH_PARAM *ccGetGrowth( ccSaveData *save, int town )
{
    return &save->growth[town];
}

// invented name: a list's window title
static inline char *ccListTitle( ccMenuList *ml )
{
    return ml->element->strT;
}

// invented name: a list's entry name
static inline char *ccListName( ccMenuList *ml )
{
    return ml->element->str;
}

// invented name: a party member's name by slot
static inline char *ccGetPartyName( int n )
{
    return ccGetPartyChar( n )->base->name;
}

// invented name: a server's recorded gate
static inline int ccGetGateRecord( ccSaveData *save, int server, int n )
{
    return save->gateRecord[server][n];
}

// invented name: a server's name
static inline char *ccGetServerName( int server )
{
    return ccKanjiStrSeparate( serverStr, server );
}

// invented name: a server's gates in order
static inline short *ccGetGateOrder( ccSaveData *save, int server )
{
    short ( *list )[64] = save->gateOrderList;
    return list[server];
}

// invented name: moves the message window
static inline void ccSetMessagePos( ccMessage *m, float x, float y )
{
    m->dx = x;
    m->dy = y;
}

// invented name: a gate in a server's order
static inline short ccGetGateOrderId( ccSaveData *save, int server, int n )
{
    return save->gateOrderList[server][n];
}

// invented names: a server's gate order, and a character's skills
static inline short *ccGetGateOrder( short ( *tbl )[64], int server )
{
    return tbl[server];
}

// invented name: a skill's list of the saved skill tables
static inline short *ccGetSkillTable( ccSaveData *save, int sid )
{
    return save->skillList[sid];
}

// invented name: an item's name and comment in a message
static inline void ccSetItemHelp( ccMsgData *m, int ca, int id )
{
    if ( ca >= 0 && id >= 0 )
    {
        char *str = ccGetItemComment( ca, id );

        m->str[0] = ccGetItemName( ca, id );
        m->str[1] = ccKanjiStrSeparate( str, 0 );
        m->str[2] = ccKanjiStrSeparate( str, 1 );
        m->str[3] = ccKanjiStrSeparate( str, 2 );
    }
    else
    {
        m->str[0] = 0;
        m->str[1] = 0;
        m->str[2] = 0;
        m->str[3] = 0;
    }
}

// invented names: the help window's position, and the saved camera type
static inline void ccSetMsgPos( ccMessage *msg, float x, float y )
{
    msg->dx = x;
    msg->dy = y;
}

// invented name: sets the saved camera type
static inline void ccSetCamType( ccSaveData *save, int type )
{
    save->camType = type;
}

// invented name: the source corner of an icon sheet whose cells the icon number
// counts four to a row
static inline void ccSetIconUV( ccSprite *s, int u, int v )
{
    s->wu = u;
    s->wv = v;
    s->wi = 4;
}

// invented name: the message's text fades in again (retail loads ccMsg before
// the value)
static inline void ccRestartMsgFade( ccMessage *m )
{
    m->kanjiAlpha = -32;
}

// invented names: the one- or two-line help of the option menus (retail evaluates the
// second line first, as the arguments of an inline function)
static inline void ccOpenHelp( char *m0, char *m1 )
{
    ccMsg->OpenInfo( m0, m1, 0, 0, -1, -1 );
}

// invented names: the help with a third line, shown at once and changed
static inline void ccOpenHelp( char *m0, char *m1, char *m2 )
{
    ccMsg->OpenInfo( m0, m1, m2, 0, -1, -1 );
}

static inline void ccDispHelp( char *m0, char *m1 )
{
    ccMsg->DispInfo( m0, m1, 0, 0 );
}

static inline void ccChangeHelp( char *m0, char *m1, char *m2 )
{
    ccMsg->ChangeInfo( m0, m1, m2, 0, -1, -1 );
}

static inline void ccChangeHelp( char *m0, char *m1 )
{
    ccMsg->ChangeInfo( m0, m1, 0, 0, -1, -1 );
}

// invented name: where the event message's window goes
static inline void ccSetHelpPos( ccMessage *m, float x, float y )
{
    m->dx = x;
    m->dy = y;
}

// invented name: the value under a list's cursor (retail forms the list's
// address once)
static inline short ccGetMenuData( ccMenuList *l )
{
    return l->data[l->select];
}

// invented name: a character's type (retail reads the word; a direct store
// into a short would read the half)
static inline int ccGetCharType( ccChar *c )
{
    return c->base->type;
}

inline void ccMenuCtrl::ExtractChoices()
{
    short *data;
    char *str;
    short num;
    int i;
    ccMenuList *ml;

    str = (char *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( str + 192 );
    ml = &menuList[menu];
    data = ml->data;
    num = ml->y;

    str[0] = 0;
    for ( i = 0; i < num; i++ )
    {
        ccMenuList *item = &menuList[*data++];
        char *name = item->element->str;
        ccKanjiStrcat( str, name, 16 );
    }
    menuKanji->Extract( str );
    ccSys->spadAdrs = (unsigned int)str;
}

inline void ccMenuCtrl::ReturnMenu()
{
    menuNext = menuList[menu].prev;
    menuStatus = 3;
    proccess = 0;
    waitCount = 0;
    menuWindow->InitCursol( 1 );
    menuWindowPr->InitCursol( 1 );
}

/*
================
ccThMenuDelete
================
*/
static void ccThMenuDelete( void *m )
{
    delete (ccMenuCtrl *)m;
    ccMenu = 0;
}

/*
================
ccThMenuDeleteInstant
================
*/
static void ccThMenuDeleteInstant( void *m )
{
    ccMenuCtrl *mc;

    mc = (ccMenuCtrl *)m;
    if ( mc->still )
    {
        mc->StillOff();
    }
}

// invented name: the chat window takes a sprite's texture (retail loads the
// sprite before the chat window)
static inline void ccSetChatWindowTex( ccSprite *m )
{
    ccChat->window->CopyTex( m );
}

/*
================
ccMenuCtrl::ccMenuCtrl
================
*/
ccMenuCtrl::ccMenuCtrl()
{
    int i;
    char **str;
    for ( int i = 0; i < 3; i++ )
    {
        panelBure[i] = 0;
        panelFlash[i] = 0;
    }
    menu = -1;
    menuNext = -1;
    menuStatus = 0;
    panelStatus = 1;
    bgStatus = 0;
    mapStatus = 1;
    drainStatus = 0;
    openReqNum = -1;
    still = 0;
    proccess = 0;
    waitCount = 0;
    exceptionDisp = 0;
    fade = 0;
    bgCol = 8;
    faceNum = 0;
    tscb = 0;
    alpha = 0;
    kanjiAlpha = 0;
    targetAlpha = 0;
    panelAlpha = -48;
    bgAlpha = 0;
    mapAlpha = 0;
    cursolAlpha = 0;
    drainAlpha = 0;
    cursolInit = 0;
    cursolOff = 0;
    cursolTarget = 0;
    reverseHead = 0;
    plAttack = 0;
    forbid = 0;
    forbidChatExcept = 0;
    targetForbid = 0;
    interNoiz = 0;
    teachCnt = 0;
    battleCnt = 0;
    firstTime = 0;
    talkNum = 0;
    mailCnt = 240;
    for ( int i = 0; i < 16; i++ )
    {
        subTarget[i] = 0;
    }
    for ( int i = 0; i < 12; i++ )
    {
        protect[i] = 0;
        protectCnt[i] = 0;
        protectChar[i] = 0;
    }
    if ( game->area == 0 )
    {
        game->areaLevel = 0;
    }
    dummyTarget = 0;
    talkTradeFlag = 0;
    talkLoopCnt = 0;
    menuLayer = new ccLayer( 242, 0 );
    ccLayer::active = menuLayer;
    menuLayer->SetViewFrameDesktop( 0.0f, 0.0f, 512.0f, 384.0f );
    ccInitMenuWindow( menuLayer );
    menuWindow = new ccMenuWindow;
    menuWindow->SetPrim( 192, 0 );
    menuWindow->SetLayer( menuLayer );
    menuWindowPr = new ccMenuWindow;
    menuWindowPr->SetPrim( 64, 0 );
    menuWindowPr->SetLayer( menuLayer );
    menuWindowA = new ccSprite;
    menuWindowA->SetPrim( 48, 0 );
    menuWindowA->CopyTex( menuWin );
    menuWindowA->SetLayer( menuLayer );
    menuWindowA->SetBlend( 1 );
    eneLife = new ccSprite;
    eneLife->SetPrim( 32, 0 );
    eneLife->CopyTex( menuWin );
    eneLife->SetLayer( menuLayer );
    targetCursol = new ccSprite;
    targetCursol->SetPrim( 32, 1 );
    targetCursol->CopyTex( menuWin );
    targetCursol->SetLayer( menuLayer );
    menuKanji = new ccKanji( 3, 24 );
    menuKanji->SetLayer( menuLayer );
    menuKanjiPr = new ccKanji( 3, 24 );
    menuKanjiPr->SetLayer( menuLayer );
    nameKanji = new ccKanji( 3, 12 );
    nameKanji->SetLayer( menuLayer );
    nameKanjiPr = new ccKanji( 3, 12 );
    nameKanjiPr->SetLayer( menuLayer );
    for ( i = 0; i < 8; i++ )
    {
        settingKanji[i] = new ccKanji( 3, 32 );
        settingKanji[i]->SetLayer( menuLayer );
        settingKanjiSend[i] = 1;
    }
    menuFont = new ccFont;
    menuFont->SetPrim( 256, 0 );
    menuFont->CopyTex( fontTex );
    menuFont->SetLayer( menuLayer );
    flyFont = new ccFont;
    flyFont->SetPrim( 160, 0 );
    flyFont->CopyTex( fontTex );
    flyFont->SetLayer( menuLayer );
    menuFade = new ccScFade;
    menuFade->SetLayer( menuLayer );
    for ( int i = 0; i < 3; i++ )
    {
        menuFace[i] = new ccSprite;
        menuFace[i]->SetPrim( 2, 0 );
        menuFace[i]->SetLayer( menuLayer );
        str = ccCheckMenuFaceNameParty( i );
        if ( str )
        {
            menuFace[i]->SetTex( str[0], str[1], 1 );
        }
        menuFace[i]->SetSource( 0, 0, 1 );
    }
    menuFace[3] = new ccSprite;
    menuFace[3]->SetPrim( 2, 0 );
    menuFace[3]->SetLayer( menuLayer );
    menuFace[3]->SetSource( 0, 0, 1 );
    menuIcon = new ccSprite;
    menuIcon->SetTex( "xwindow", "TEX_xicon00", 1 );
    menuIcon->SetLayer( menuLayer );
    conIcon = new ccSprite;
    conIcon->SetPrim( 84, 0 );
    conIcon->CopyTex( menuIcon );
    conIcon->SetLayer( menuLayer );
    itemIcon = new ccSprite;
    itemIcon->SetPrim( 40, 0 );
    itemIcon->CopyTex( menuIcon );
    itemIcon->SetLayer( menuLayer );
    menuBg = new ccSprite;
    menuBg->SetPrim( 8, 0 );
    menuBg->SetTex( "xwin_bg", "TEX_xwin_bg0", 1 );
    menuBg->SetLayer( menuLayer );
    menuBg->SetSource( 0, 0, 1 );
    menuBg->SetSrcSize( 64, 64 );
    menuBg->SetDrawSize( 128.0f, 224.0f );
    menuProtect = new ccSprite;
    menuProtect->SetPrim( 16, 0 );
    menuProtect->SetTex( "xwin_vir", "TEX_xwin_vir", 1 );
    menuProtect->SetLayer( menuLayer );
    menuDrain = new ccSprite;
    menuDrain->SetPrim( 8, 2 );
    menuDrain->SetTex( "xwin_vir", "TEX_xwin_vir", 1 );
    menuDrain->SetLayer( menuLayer );
    menuMask = new ccSprite;
    menuMask->SetPrim( 64, 0 );
    menuMask->SetLayer( menuLayer );
    menuNoiz = new ccNoiz;
    ccChat = new ccChatMsg;
    ccChat->layer = menuLayer;
    ccSetChatWindowTex( menuIcon );
    ccMsg = new ccMessage;
    ccMsg->layer = menuLayer;
    InitMenuList();
}

/*
================
ccMenuCtrl::~ccMenuCtrl
================
*/
ccMenuCtrl::~ccMenuCtrl()
{
    ccDamUprStr::ResetAll();
    delete ccMsg;
    delete ccChat;
    delete menuNoiz;
    delete menuMask;
    delete menuDrain;
    delete menuProtect;
    delete menuBg;
    delete itemIcon;
    delete conIcon;
    delete menuIcon;
    for ( int i = 0; i < 3; i++ )
    {
        delete menuFace[i];
    }
    delete menuFace[3];
    delete menuFade;
    delete flyFont;
    delete menuFont;
    for ( int i = 0; i < 8; i++ )
    {
        delete settingKanji[i];
    }
    delete nameKanjiPr;
    delete nameKanji;
    delete menuKanjiPr;
    delete menuKanji;
    delete targetCursol;
    delete eneLife;
    delete menuWindowA;
    delete menuWindowPr;
    delete menuWindow;
    delete menuWin;
    delete menuLayer;
}

/*
================
ccMenuCtrl::InitMenuList
================
*/
void ccMenuCtrl::InitMenuList()
{
    int i;

    for ( i = 0; i < 89; i++ )
    {
        menuList[i].element = &menuElementData[i];
        menuList[i].data = menuElementData[i].data;
        menuList[i].disp = *menuList[i].data++;
        menuList[i].x = *menuList[i].data++;
        menuList[i].y = *menuList[i].data++;
    }
}

// invented name: the length of a gauge w wide at val of max
static inline int ccGetBarWidth( int w, int max, int val )
{
    return val * w / max;
}

// invented name: a sprite drawn at the size it takes from its texture
static inline void ccSetSpriteSize( ccSprite *s, int w, int h )
{
    s->sx = w;
    s->su = w;
    s->sy = h;
    s->sv = h;
}

// invented name: the menu's noise at one strength in all three bands
static inline void ccSetNoizAll( ccNoiz *noiz, int n )
{
    noiz->SetNoiz( n, n, n );
}

static int virusCol[6][4][3] = {
    { { 0, 192, 255 }, { 0, 128, 255 }, { 0, 160, 255 }, { 0, 160, 255 } },
    { { 0, 255, 32 }, { 0, 255, 128 }, { 0, 255, 64 }, { 0, 255, 96 } },
    { { 96, 255, 0 }, { 0, 255, 64 }, { 32, 255, 32 }, { 32, 255, 32 } },
    { { 255, 64, 0 }, { 96, 255, 0 }, { 160, 128, 0 }, { 128, 160, 0 } },
    { { 255, 32, 0 }, { 255, 192, 0 }, { 255, 128, 0 }, { 255, 160, 0 } },
    { { 255, 0, 0 }, { 255, 64, 0 }, { 255, 0, 0 }, { 255, 32, 0 } },
};
static unsigned int panelFlashTbl[5] = { 0x2a2a2a, 0x3f3f3f, 0x545454,
                                         0x696969, 0x7f7f7f };

// invented names: the colour of each of a sprite's four vertices (the blue
// word of every vertex keeps the first vertex's alpha), and their alpha
static inline void ccSetSpriteRGB4( ccSprite *s, unsigned long c0,
                                    unsigned long c1, unsigned long c2,
                                    unsigned long c3 )
{
    s->color[0][0] = ( c0 & 0xff ) | ( ( c0 & 0xff00 ) << 24 );
    s->color[0][1] = ( s->color[0][1] & 0xffffffff00000000 )
                     | ( ( c0 & 0xff0000 ) >> 16 );
    s->color[1][0] = ( c1 & 0xff ) | ( ( c1 & 0xff00 ) << 24 );
    s->color[1][1] = ( s->color[0][1] & 0xffffffff00000000 )
                     | ( ( c1 & 0xff0000 ) >> 16 );
    s->color[2][0] = ( c2 & 0xff ) | ( ( c2 & 0xff00 ) << 24 );
    s->color[2][1] = ( s->color[0][1] & 0xffffffff00000000 )
                     | ( ( c2 & 0xff0000 ) >> 16 );
    s->color[3][0] = ( c3 & 0xff ) | ( ( c3 & 0xff00 ) << 24 );
    s->color[3][1] = ( s->color[0][1] & 0xffffffff00000000 )
                     | ( ( c3 & 0xff0000 ) >> 16 );
}

static inline void ccSetSpriteColor4( ccSprite *s, int idx )
{
    unsigned long col = ccSpriteColorTable[idx];

    ccSetSpriteRGB4( s, col, col, col, col );
}

static inline void ccSetSpriteAlpha4( ccSprite *s, int a )
{
    s->color[0][1] = ( s->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
    s->color[1][1] = ( s->color[1][1] & 0xff ) | ( (unsigned long)a << 32 );
    s->color[2][1] = ( s->color[2][1] & 0xff ) | ( (unsigned long)a << 32 );
    s->color[3][1] = ( s->color[3][1] & 0xff ) | ( (unsigned long)a << 32 );
}

/*
================
ccMenuCtrl::Disp
================
*/
#ifdef NON_MATCHING // 0051cfb0 Disp__10ccMenuCtrlFv OPEN: 3382 of 5408 words, register/schedule: the saved registers are permuted (this in s4, retail s0) and a flag retail spills stays in a register; lines: statements split as retail's lines; the S rows left are conditions over two lines
void ccMenuCtrl::Disp()
{
    int bc;
    ccBattleAbility *tbtElm;
    ccAttribute *tatElm;
    unsigned long col0;
    ccMenuList *ml;
    int n0;
    int n1;
    int n2;
    int exDefX;
    ccChar *cmnd;
    ccChar *cmndt;
    char nameStr[177];
    int sel;
    int cnt;
    int ero;
    int r;
    int g;
    int b;
    unsigned long col1;
    char *strDef;
    ccBattleAbility *tbt;
    ccAttribute *tat;
    float spd;
    int i;
    char str[8];
    int mhp;
    int an;
    int alertSE;
    int fcol;
    int bure;
    int ofsy;
    int flash;
    int ela;
    int tpc;
    int pcnt;
    float rot;
    float d;
    float xs;
    float xo;
    int a;

    ml = &menuList[menu];
    exDefX = 0;
    font = menuFont;
    bc = 0;
    if ( game->inBattle == 1 && !game->inBattleCnt && !menuStatus
         && ( CheckMenuType() == -1 || CheckMenuType() == 88 ) )
    {
        battleCnt++;
        if ( battleCnt > 48 )
        {
            battleCnt = 0;
        }
        bc = battleCnt;
        if ( bc > 24 )
        {
            bc -= 24;
        }
        if ( bc >= 12 )
        {
            bc = ( 24 - bc ) * 96 / 12;
        }
        else
        {
            bc = bc * 96 / 12;
        }
    }
    cmndt = 0;
    if ( ccCheckTarget( cmndTarget ) == 0 )
    {
        if ( ccCheckTarget( cmndTargetPrev ) == 1 )
        {
            cmndt = cmndTargetPrev;
        }
        else if ( dummyTarget )
        {
            cmndt = dummyTarget;
        }
    }
    else
    {
        cmndt = cmndTarget;
    }
    switch ( menuStatus )
    {
    case 0:
        alpha = 0;
        kanjiAlpha = 0;
        break;
    case 1:
        alpha += 24;
        if ( alpha >= 128 )
        {
            alpha = 128;
            menuStatus = 2;
        }
        kanjiAlpha += 24;
        if ( kanjiAlpha >= 128 )
        {
            kanjiAlpha = 128;
        }
        break;
    case 2:
        alpha = 128;
        kanjiAlpha += 24;
        if ( kanjiAlpha >= 128 )
        {
            kanjiAlpha = 128;
        }
        break;
    case 3:
        alpha -= 28;
        if ( alpha <= 0 )
        {
            alpha = 0;
            exceptionDisp = 0;
            menuStatus = 0;
        }
        kanjiAlpha -= 28;
        if ( kanjiAlpha <= 0 )
        {
            kanjiAlpha = 0;
        }
        break;
    }
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    if ( exceptionDisp )
    {
        ExceptionDisp();
    }
    if ( alpha )
    {
        switch ( ml->disp )
        {
        case 4:
        case 5:
            break;
        case 7:
        case 8:
            n0 = 53;
            n1 = 112;
            n2 = ml->x;
            menuWindow->SetPos( 39.0f, 96.0f );
            if ( ml->my > ml->y )
            {
                menuWindow->DispSquareSB( ml->x, ml->y, ml->dy, ml->my, 0,
                                          ccListTitle( ml ) );
            }
            else
            {
                menuWindow->DispSquare( ml->x, ml->y, ccListTitle( ml ) );
            }
            break;
        case 6:
            if ( cmndt )
            {
                if ( cmndt->GetType() & 7 )
                {
                    menuWindow->SetPos( 39.0f, 129.0f );
                    n0 = ml->y + 1;
                    n1 = 169;
                }
                else if ( cmndt->GetType() & 0xe0 )
                {
                    menuWindow->SetPos( 39.0f, 129.0f );
                    n0 = ml->y;
                    n1 = 149;
                }
                else
                {
                    menuWindow->SetPos( 39.0f, 114.0f );
                    n0 = ml->y;
                    n1 = 130;
                }
            }
            if ( ml->my > ml->y )
            {
                menuWindow->DispSquareSB( ml->x, n0, ml->dy, ml->my, 0, 0 );
            }
            else
            {
                menuWindow->DispSquare( ml->x, n0, 0 );
            }
            n0 = 53;
            n2 = ml->x;
            break;
        case 9:
            n0 = 39;
            n1 = 112;
            n2 = ml->x;
            menuWindow->SetPos( 39.0f, 96.0f );
            menuWindow->DispSquareTag( ml->x, ml->y, ml->page, ml->pageNum,
                                       8 );
            if ( ml->y < ml->my )
            {
                menuWindow->SetPos( 39.0f, 96.0f );
                menuWindow->DispScrollBar( ml->x, ml->y, ml->dy, ml->my );
            }
            menuWindow->SetPos( 55.0f, 64.0f );
            menuWindow->DispButton( 4 );
            SetSpritePosXF( menuWindow, ( ml->x + 2 ) * 14 + 23, 64.0f );
            menuWindow->DispButton( 6 );
            SetSpriteColor( menuWindow, 7 );
            menuWindow->SetAlpha( alpha );
            menuWindow->SetCenter( 0.0f, 0.0f );
            menuKanji->SetClm( 16, 0, 0, 1 );
            SetSpriteColor( menuKanji, 7 );
            menuKanji->SetAlpha( kanjiAlpha );
            SetSpritePosXF( menuKanji, ( ml->page + 2 ) * 14 + 39, 84.0f );
            menuKanji->MakePacket( 0, 1 );
            menuWindow->DispSelectCursol(
                39.0f, ( ml->select * 20 + 112 ), n2,
                ml->select + ( ml->page << 8 ), alpha, 3 );
            break;
        case 11:
            n0 = 256 - ( ml->x + 2 ) * 14;
            n1 = 248;
            SetSpritePosXF( menuWindow, n0, 248.0f );
            menuWindow->DispSquare( ml->x, ml->y, 0 );
            n0 += 14;
            n1 += 16;
            n2 = ml->x;
            break;
        }
        if ( ml->disp != 4 && ml->disp != 9 )
        {
            menuKanji->SetClm( 16, 0, 0, 1 );
            sel = ml->select;
            if ( ml->disp != 11 && ml->my > ml->y )
            {
                sel -= ml->dy;
            }
            for ( i = 0; i < ml->y; i++ )
            {
                if ( sel == i )
                {
                    menuWindow->DispSelectCursol( ( n0 - 14 ),
                                                  ( n1 + i * 20 ), n2,
                                                  ml->select, alpha, 3 );
                }
                if ( reverseHead & ( 1 << i ) )
                {
                    SetSpriteColor( menuKanji, 0 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
                menuKanji->SetAlpha( kanjiAlpha );
                if ( ml->disp == 8 || ml->disp == 10 )
                {
                    menuKanji->SetPosInt( ( n0 + 14 ),
                                       ( n1 + i * 20 ) );
                }
                else
                {
                    menuKanji->SetPosInt( n0, ( n1 + i * 20 ) );
                }
                menuKanji->MakePacket( i, 1 );
            }
        }
    }
    switch ( bgStatus )
    {
    case 0:
        bgAlpha = 0;
        break;
    case 1:
        bgAlpha += 15;
        if ( bgAlpha >= 104 )
        {
            bgAlpha = 104;
            bgStatus = 2;
        }
        break;
    case 2:
        bgAlpha = 104;
        break;
    case 3:
        bgAlpha -= 28;
        if ( bgAlpha <= 0 )
        {
            bgAlpha = 0;
            bgStatus = 0;
        }
        break;
    }
    if ( bgAlpha )
    {
        SetSpriteColor( menuBg, bgCol );
        menuBg->SetAlpha( bgAlpha );
        for ( i = 0; i < 8; i++ )
        {
            menuBg->SetPosInt( ( ( i % 4 ) * 128 ),
                            ( ( i / 4 ) * 224 ) );
            menuBg->MakePacket( 0, 1 );
        }
    }
    switch ( mapStatus )
    {
    case 0:
        mapAlpha = 0;
        break;
    case 1:
        mapAlpha += 15;
        if ( mapAlpha >= 128 )
        {
            mapAlpha = 128;
            mapStatus = 2;
        }
        break;
    case 2:
        mapAlpha = 128;
        break;
    case 3:
        mapAlpha -= 28;
        if ( mapAlpha <= 0 )
        {
            mapAlpha = 0;
            mapStatus = 0;
        }
        break;
    }
    worldman->SetMapAlpha( (float)mapAlpha / 128.0f );
    switch ( drainStatus )
    {
    case 0:
        drainAlpha = 0;
        break;
    case 1:
        drainAlpha += 15;
        if ( drainAlpha >= 128 )
        {
            drainAlpha = 128;
            drainStatus = 2;
        }
        break;
    case 2:
        drainAlpha = 128;
        break;
    case 3:
        drainAlpha -= 28;
        if ( drainAlpha <= 0 )
        {
            drainAlpha = 0;
            drainStatus = 0;
        }
        break;
    }
    if ( saveData->eventStatus[40] )
    {
        drainAlpha = 0;
    }
    if ( drainAlpha )
    {
        menuDrain->SetSource( 80, 0, 1 );
        menuDrain->SetDrawSize( 144.0f, 208.0f );
        menuDrain->SetSrcSize( 48, 144 );
        ccSetSpriteColor4( menuDrain, 0 );
        ccSetSpriteAlpha4( menuDrain, drainAlpha );
        menuDrain->SetPos( 344.0f, 56.0f );
        menuDrain->MakePacket( 0, 1 );
        menuDrain->SetSource( 0, 144, 1 );
        menuDrain->SetDrawSize( 128.0f, 32.0f );
        menuDrain->SetSrcSize( 128, 32 );
        ccSetSpriteColor4( menuDrain, 2 );
        ccSetSpriteAlpha4( menuDrain, drainAlpha );
        menuDrain->SetPos( 352.0f, 64.0f );
        menuDrain->MakePacket( 0, 1 );
        if ( saveData->erosion >= 60 )
        {
            int cnt;
            float spd;
            int a;

            cnt = ccSys->count % 25;
            if ( cnt > 12 )
            {
                cnt = 24 - cnt;
            }
            menuDrain->SetDrawSize( 112.0f, 32.0f );
            menuDrain->SetSrcSize( 112, 32 );
            menuDrain->SetCenter( -56.0f, -16.0f );
            spd = 1.0f + (float)cnt / 40.0f;
            menuDrain->Scale( spd, spd );
            menuDrain->SetPos( 416.0f, 280.0f );
            ccSetSpriteColor4( menuDrain, 7 );
            a = drainAlpha / 3;
            a += drainAlpha * cnt * 2 / 36;
            ccSetSpriteAlpha4( menuDrain, a );
            if ( saveData->erosion < 80 )
            {
                menuDrain->SetSource( 128, 80, 1 );
            }
            else
            {
                menuDrain->SetSource( 128, 112, 1 );
            }
            menuDrain->MakePacket( 0, 1 );
            menuDrain->SetCenter( 0.0f, 0.0f );
        }
        menuDrain->SetSource( 0, 0, 2 );
        menuDrain->SetDrawSize( 40.0f, 72.0f );
        menuDrain->SetSrcSize( 40, 72 );
        int cnt;

        cnt = ccSys->count % 49;
        if ( cnt > 24 )
        {
            cnt = 48 - cnt;
        }
        ero = saveData->erosion / 17;
        r = virusCol[ero][2][0]
            + cnt * ( virusCol[ero][0][0] - virusCol[ero][2][0] ) / 24;
        g = virusCol[ero][2][1]
            + cnt * ( virusCol[ero][0][1] - virusCol[ero][2][1] ) / 24;
        b = virusCol[ero][2][2]
            + cnt * ( virusCol[ero][0][2] - virusCol[ero][2][2] ) / 24;
        col0 = (unsigned long)r | ( (unsigned long)g << 8 )
               | ( (unsigned long)b << 16 )
               | ( (unsigned long)drainAlpha << 24 );
        r = virusCol[ero][3][0]
            + cnt * ( virusCol[ero][1][0] - virusCol[ero][3][0] ) / 24;
        g = virusCol[ero][3][1]
            + cnt * ( virusCol[ero][1][1] - virusCol[ero][3][1] ) / 24;
        b = virusCol[ero][3][2]
            + cnt * ( virusCol[ero][1][2] - virusCol[ero][3][2] ) / 24;
        col1 = (unsigned long)r | ( (unsigned long)g << 8 )
               | ( (unsigned long)b << 16 )
               | ( (unsigned long)drainAlpha << 24 );
        ccSetSpriteRGB4( menuDrain, col0, col0, col0, col1 );
        ccSetSpriteAlpha4( menuDrain, drainAlpha );
        menuDrain->SetPos( 376.0f, 112.0f );
        menuDrain->MakePacket( 0, 1 );
        ccSetSpriteRGB4( menuDrain, col0, col1, col0, col0 );
        ccSetSpriteAlpha4( menuDrain, drainAlpha );
        menuDrain->SetPos( 416.0f, 112.0f );
        menuDrain->MakePacket( 1, 1 );
        ccSetSpriteRGB4( menuDrain, col0, col0, col1, col0 );
        ccSetSpriteAlpha4( menuDrain, drainAlpha );
        menuDrain->SetPos( 376.0f, 184.0f );
        menuDrain->MakePacket( 2, 1 );
        ccSetSpriteRGB4( menuDrain, col1, col0, col0, col0 );
        ccSetSpriteAlpha4( menuDrain, drainAlpha );
        menuDrain->SetPos( 416.0f, 184.0f );
        menuDrain->MakePacket( 3, 1 );
    }
    nameStr[0] = 0;
    if ( cmndt )
    {
        ccKanjiStrcat( nameStr, cmndt->GetName(), 16 );
    }
    else
    {
        ccKanjiStrcat( nameStr, 0, 16 );
    }
    if ( cmndt )
    {
        n0 = cmndt->GetType();
        if ( n0 & 0x0f001f1f )
        {
            ccKanjiStrcat( nameStr, helpStr[0], 16 );
        }
        else if ( n0 & 0xe0 )
        {
            ccKanjiStrcat( nameStr, helpStr[1], 16 );
        }
        else if ( n0 & 0x30000 )
        {
            ccKanjiStrcat( nameStr, helpStr[3], 16 );
        }
        else
        {
            ccKanjiStrcat( nameStr, helpStr[2], 16 );
        }
    }
    else
    {
        ccKanjiStrcat( nameStr, 0, 16 );
    }
    for ( i = 0; i < 3; i++ )
    {
        cmnd = ccGetPartyChar( i );
        if ( cmnd )
        {
            ccKanjiStrcat( nameStr, cmnd->GetName(), 16 );
        }
        else
        {
            ccKanjiStrcat( nameStr, 0, 16 );
        }
    }
    if ( !game->area )
    {
        ccKanjiStrcat( nameStr, ccGetSpcData( saveData, faceNum )->base.name, 16 );
    }
    else
    {
        strDef = 0;
        if ( cmndt )
        {
            n0 = 0;
            tbt = 0;
            tbtElm = 0;
            tat = 0;
            tatElm = 0;
            if ( cmndt->GetType() & 0x60 )
            {
                n0 = ccGetEnemyParam( cmndt->base->id )->Exdefense;
                tbt = (ccBattleAbility *)cmndt->personality;
                tbtElm = &ccGetEnemyParam( cmndt->base->id )->elm.battleAbility;
                tat = &( (ccEnemyParam *)cmndt->personality )->real.attribute;
                tatElm = &ccGetEnemyParam( cmndt->base->id )->elm.attribute;
            }
            else if ( cmndt->GetType() & 0x80 )
            {
                n0 = ccGetBossParam( cmndt->base->id )->Exdefense;
                tbt = (ccBattleAbility *)cmndt->personality;
                tbtElm = &ccGetBossParam( cmndt->base->id )->elm.battleAbility;
                tat = &( (ccEnemyParam *)cmndt->personality )->real.attribute;
                tatElm = &ccGetBossParam( cmndt->base->id )->elm.attribute;
            }
            if ( n0 )
            {
                if ( n0 & 0x1 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 0 );
                    if ( tbt->pDef < tbtElm->pDef )
                    {
                        exDefX = 1;
                    }
                }
                else if ( n0 & 0x2 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 1 );
                    if ( tbt->mDef < tbtElm->mDef )
                    {
                        exDefX = 2;
                    }
                }
                else if ( n0 & 0x4 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 2 );
                    if ( tat->soil < tatElm->soil )
                    {
                        exDefX = 4;
                    }
                }
                else if ( n0 & 0x8 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 3 );
                    if ( tat->water < tatElm->water )
                    {
                        exDefX = 8;
                    }
                }
                else if ( n0 & 0x10 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 4 );
                    if ( tat->fire < tatElm->fire )
                    {
                        exDefX = 16;
                    }
                }
                else if ( n0 & 0x20 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 5 );
                    if ( tat->wind < tatElm->wind )
                    {
                        exDefX = 32;
                    }
                }
                else if ( n0 & 0x40 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 6 );
                    if ( tat->thunder < tatElm->thunder )
                    {
                        exDefX = 64;
                    }
                }
                else if ( n0 & 0x80 )
                {
                    strDef = ccKanjiStrSeparate( kyviaStatusStr, 7 );
                    if ( tat->dark < tatElm->dark )
                    {
                        exDefX = 128;
                    }
                }
            }
        }
        ccKanjiStrcat( nameStr, strDef, 16 );
    }
    strcat( nameStr, newMailStr );
    nameKanji->Extract( nameStr );
    nameKanji->SetClm( 16, 0, 0, 1 );
    nameKanjiPr->Extract( nameStr );
    nameKanjiPr->SetClm( 16, 0, 0, 1 );
    if ( cmndt && !targetForbid )
    {
        if ( cmndt == cmndTarget || cmndt == dummyTarget )
        {
            n0 = cmndt->GetType();
            if ( ( n0 & 0x0fbfdfff ) && !cursolOff )
            {
                tpc = n0 & 0xe0;
                if ( tpc )
                {
                    SetSpriteColor( targetCursol, 2 );
                }
                else if ( n0 & 0x0f001f1f )
                {
                    SetSpriteColor( targetCursol, 17 );
                }
                else
                {
                    SetSpriteColor( targetCursol, 6 );
                }
                if ( plAttack && tpc && CheckMenuType() == -1 )
                {
                    cursolAlpha = ( cursolAlpha + 2 ) & 0x1f;
                }
                else
                {
                    cursolAlpha = ( cursolAlpha + 1 ) & 0x1f;
                }
                if ( cursolTarget != cmndTarget )
                {
                    cursolTarget = cmndTarget;
                    cursolAlpha = 0;
                    cursolInit = 1;
                }
                else if ( cursolInit && !cursolAlpha )
                {
                    cursolInit = 0;
                }
                a = 31 - cursolAlpha;
                if ( cursolAlpha < 8 )
                {
                    an = cursolAlpha << 4;
                }
                else if ( cursolAlpha > 11 )
                {
                    an = a * 6;
                }
                else
                {
                    an = 128;
                }
                targetCursol->SetAlpha( an );
                spd = (float)cursolAlpha;
                if ( cursolInit && cursolAlpha < 8 )
                {
                    spd = 9.0f - spd;
                    spd *= 10.0f;
                }
                else
                {
                    spd = 32.0f - spd;
                    spd /= 3.0f;
                    spd += 8.0f;
                }
                spd /= 16.0f;
                float pos[4];
                int hv[4];
                sceVu0CopyVector( pos, FZeroVector );
                pos[2] = 0.45f * cmndt->base->height;
                if ( ccCalcTagPosChar( cmndt, hv, pos, 0 ) )
                {
                    if ( hv[0] < 16 )
                    {
                        hv[0] = 16;
                    }
                    else if ( hv[0] > 496 )
                    {
                        hv[0] = 496;
                    }
                    if ( hv[1] < 16 )
                    {
                        hv[1] = 16;
                    }
                    else if ( hv[1] > 440 )
                    {
                        hv[1] = 440;
                    }
                    targetCursol->SetSource( 99, 128, 4 );
                    targetCursol->SetSrcSize( 14, 16 );
                    targetCursol->SetDrawSize( 14.0f, 16.0f );
                    targetCursol->SetCenter( 0.0f, 0.0f );
                    targetCursol->rot = 0.0f;
                    targetCursol->SetPosInt( ( hv[0] - 14 - a ),
                                          ( hv[1] - 16 - a ) );
                    targetCursol->MakePacket( 3, 1 );
                    targetCursol->SetPosInt( ( hv[0] + a ),
                                          ( hv[1] - 16 - a ) );
                    targetCursol->MakePacket( 0, 1 );
                    targetCursol->SetPosInt( ( hv[0] - 14 - a ),
                                          ( hv[1] + a ) );
                    targetCursol->MakePacket( 2, 1 );
                    targetCursol->SetPosInt( ( hv[0] + a ),
                                          ( hv[1] + a ) );
                    targetCursol->MakePacket( 1, 1 );
                    if ( plAttack && tpc && CheckMenuType() == -1 )
                    {
                        spd = 32.0f - spd;
                        spd /= 3.5f;
                        spd += 8.0f;
                        spd /= 16.0f;
                        targetCursol->SetSource( 182, 128, 1 );
                        ccSetSpriteSize( targetCursol, 72, 32 );
                        targetCursol->SetCenter( -36.0f, -16.0f );
                        targetCursol->rot = 0.0f;
                        targetCursol->Scale( spd, spd );
                        targetCursol->SetPosInt( hv[0], hv[1] );
                        targetCursol->MakePacket( 0, 1 );
                    }
                    else
                    {
                        targetCursol->SetSource( 154, 128, 1 );
                        targetCursol->SetSrcSize( 24, 24 );
                        targetCursol->SetDrawSize( 32.0f, 32.0f );
                        targetCursol->SetCenter( -16.0f, -16.0f );
                        targetCursol->rot = 0.7853982f;
                        targetCursol->Scale( spd, spd );
                        targetCursol->SetPosInt( hv[0], hv[1] );
                        targetCursol->MakePacket( 0, 1 );
                    }
                }
                targetCursol->SetSource( 154, 128, 1 );
                targetCursol->SetSrcSize( 24, 24 );
                targetCursol->SetDrawSize( 20.0f, 20.0f );
                targetCursol->SetCenter( -10.0f, -10.0f );
                targetCursol->rot = 0.0f;
                targetCursol->Scale( spd, spd );
                for ( i = 0; i < 16; i++ )
                {
                    if ( subTarget[i] )
                    {
                        sceVu0CopyVector( pos, FZeroVector );
                        pos[2] = 0.45f * subTarget[i]->base->height;
                        if ( ccCalcTagPosChar( subTarget[i], hv, pos, 0 ) )
                        {
                            if ( hv[0] < 0 )
                            {
                                hv[0] = 0;
                            }
                            else if ( hv[0] > 512 )
                            {
                                hv[0] = 512;
                            }
                            if ( hv[1] < 16 )
                            {
                                hv[1] = 16;
                            }
                            else if ( hv[1] > 448 )
                            {
                                hv[1] = 448;
                            }
                            targetCursol->SetPosInt( hv[0], hv[1] );
                            targetCursol->MakePacket( 0, 1 );
                        }
                    }
                }
            }
            targetAlpha += 24;
            if ( targetAlpha > 128 )
            {
                targetAlpha = 128;
            }
        }
        else
        {
            targetAlpha -= 28;
            if ( targetAlpha < 0 )
            {
                targetAlpha = 0;
            }
            cursolTarget = 0;
        }
    }
    else
    {
        targetAlpha = 0;
        cursolTarget = 0;
    }
    for ( i = 0; i < 16; i++ )
    {
        subTarget[i] = 0;
    }
    if ( targetAlpha )
    {
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( targetAlpha );
        menuWindow->SetPos( 35.0f, 96.0f );
        menuWindow->DispTarget( ccKanjiStrlen( cmndt->GetName() ), 0 );
        SetSpriteColor( nameKanji, 7 );
        nameKanji->SetAlpha( targetAlpha );
        nameKanji->SetPos( 60.0f, 102.0f );
        nameKanji->MakePacket( 0, 1 );
        if ( CheckMenuType() == -1 && !plAttack && !ccSkillCheck( plw.pw )
             && !plw.pw->restraintSW )
        {
            n0 = cmndt->GetType();
            if ( n0 & 0x6 )
            {
                menuWindow->SetPos( 47.0f, 176.0f );
                nameKanji->SetPos( 59.0f, 170.0f );
            }
            else if ( n0 & 0xe0 )
            {
                menuWindow->SetPos( 47.0f, 156.0f );
                nameKanji->SetPos( 59.0f, 150.0f );
            }
            else
            {
                menuWindow->SetPos( 47.0f, 132.0f );
                nameKanji->SetPos( 59.0f, 126.0f );
            }
            if ( saveData->assignPADaction & 0x10 )
            {
                menuWindow->DispButton( 1 );
            }
            else if ( saveData->assignPADaction & 0x80 )
            {
                menuWindow->DispButton( 2 );
            }
            else if ( saveData->assignPADaction & 0x40 )
            {
                menuWindow->DispButton( 3 );
            }
            else
            {
                menuWindow->DispButton( 0 );
            }
            nameKanji->MakePacket( 1, 1 );
        }
        if ( cmndt->GetType() & 0xe7 )
        {
            SetSpriteColor( menuWindow, 7 );
            menuWindow->SetAlpha( targetAlpha );
            menuWindow->SetSource( 0, 128, 1 );
            ccSetSpriteSize( menuWindow, 84, 16 );
            menuWindow->SetPos( 59.0f, 120.0f );
            menuWindow->MakePacket( 0, 1 );
            menuWindow->SetSource( 84, 128, 1 );
            menuWindow->SetSrcSize( 8, 8 );
            a = ccGetBarWidth( 56, cmndt->maxHP, cmndt->HP );
            menuWindow->SetDrawSize( (float)a, 8.0f );
            menuWindow->SetPos( 85.0f, 124.0f );
            SetSpriteRGB( menuWindow, 0x508030 );
            menuWindow->SetAlpha( targetAlpha );
            menuWindow->MakePacket( 0, 1 );
            if ( a != 56 )
            {
                menuWindow->SetDrawSize( (float)( 56 - a ), 8.0f );
                SetSpriteColor( menuWindow, 18 );
                menuWindow->SetAlpha( targetAlpha );
                menuWindow->MakePacket( 0, 1 );
            }
            font->SetType( 2 );
            SetFontColor( font, 22 );
            font->SetAlpha( targetAlpha );
            if ( cmndt->maxHP > 9999 )
            {
                mhp = cmndt->HP;
                mhp %= 10000;
                str[0] = cheatHpStr[mhp / 1000];
                mhp %= 1000;
                str[1] = cheatHpStr[mhp / 100];
                mhp %= 100;
                str[2] = cheatHpStr[mhp / 10];
                mhp %= 10;
                str[3] = cheatHpStr[mhp];
                str[4] = 0;
                font->SetPos( 55.0f, 132.0f );
                font->MakePacketStr( str, 0 );
                font->MakePacketStr( (char *)"/", 0 );
                mhp = cmndt->maxHP;
                mhp %= 10000;
                str[0] = cheatHpStr[mhp / 1000];
                mhp %= 1000;
                str[1] = cheatHpStr[mhp / 100];
                mhp %= 100;
                str[2] = cheatHpStr[mhp / 10];
                mhp %= 10;
                str[3] = cheatHpStr[mhp];
                str[4] = 0;
                font->MakePacketStr( str, 0 );
            }
            else
            {
                if ( cmndt->maxHP > 999 )
                {
                    i = 4;
                }
                else if ( cmndt->maxHP > 99 )
                {
                    i = 3;
                }
                else
                {
                    i = 2;
                }
                font->SetPos( ( 75 - ( i - 2 ) * 10 ), 132.0f );
                font->MakeNum( 0, i, cmndt->HP );
                font->MakePacketStr( (char *)"/", 0 );
                font->MakeNum( 0, i, cmndt->maxHP );
            }
        }
        if ( cmndt->GetType() & 0x7 )
        {
            SetSpriteColor( menuWindow, 7 );
            menuWindow->SetAlpha( targetAlpha );
            menuWindow->SetSource( 0, 128, 1 );
            ccSetSpriteSize( menuWindow, 84, 16 );
            menuWindow->SetPos( 59.0f, 142.0f );
            menuWindow->MakePacket( 1, 1 );
            menuWindow->SetSource( 84, 128, 1 );
            menuWindow->SetSrcSize( 8, 8 );
            a = ccGetBarWidth( 56, cmndt->maxSP, cmndt->SP );
            menuWindow->SetDrawSize( (float)a, 8.0f );
            menuWindow->SetPos( 85.0f, 146.0f );
            SetSpriteRGB( menuWindow, 0x805030 );
            menuWindow->SetAlpha( targetAlpha );
            menuWindow->MakePacket( 0, 1 );
            if ( a != 56 )
            {
                menuWindow->SetDrawSize( (float)( 56 - a ), 8.0f );
                SetSpriteColor( menuWindow, 18 );
                menuWindow->SetAlpha( targetAlpha );
                menuWindow->MakePacket( 0, 1 );
            }
            if ( cmndt->maxSP > 999 )
            {
                i = 4;
            }
            else if ( cmndt->maxSP > 99 )
            {
                i = 3;
            }
            else
            {
                i = 2;
            }
            font->SetPos( ( 75 - ( i - 2 ) * 10 ), 154.0f );
            font->MakeNum( 0, i, cmndt->SP );
            font->MakePacketStr( (char *)"/", 0 );
            font->MakeNum( 0, i, cmndt->maxSP );
        }
        else if ( cmndt->GetType() & 0xe0 )
        {
            an = cmndt->CheckCharAttribute( 0 );
            if ( an >= 0 )
            {
                itemIcon->SetSource( 56, 336, 4 );
                itemIcon->SetSrcSize( 18, 20 );
                itemIcon->SetDrawSize( 18.0f, 20.0f );
                SetSpriteColor( itemIcon, 7 );
                itemIcon->SetAlpha( targetAlpha );
                itemIcon->SetPos( 37.0f, 122.0f );
                itemIcon->MakePacket( an - 2, 1 );
            }
        }
        SetSpriteColor( menuWindow, 7 );
        ConditionIconDisp( cmndt, 39.0f, 63.0f, targetAlpha );
    }
    if ( game->area && cmndt )
    {
        n0 = cmndt->base->id;
        if ( ( ( cmndt->GetType() & 0x80 ) && ccGetBossParam( n0 )->Exdefense )
             || ( ( cmndt->GetType() & 0x60 )
                  && ccGetEnemyParam( n0 )->Exdefense ) )
        {
            SetSpriteColor( nameKanji, 23 );
            if ( cursolAlpha < 4 )
            {
                a = cursolAlpha << 5;
            }
            else if ( cursolAlpha > 23 )
            {
                a = ( 31 - cursolAlpha ) << 4;
            }
            else
            {
                a = 128;
            }
            if ( a > targetAlpha )
            {
                a = targetAlpha;
            }
            nameKanji->SetAlpha( a );
            nameKanji->SetPos( 145.0f, 122.0f );
            nameKanji->MakePacket( 5, 1 );
            if ( exDefX )
            {
                itemIcon->SetSource( 0, 384, 1 );
                itemIcon->SetSrcSize( 72, 16 );
                if ( exDefX & 0x1 )
                {
                    itemIcon->SetDrawSize( 88.0f, 16.0f );
                }
                else if ( exDefX & 0x2 )
                {
                    itemIcon->SetDrawSize( 68.0f, 16.0f );
                }
                else if ( exDefX & 0x4 )
                {
                    itemIcon->SetDrawSize( 72.0f, 16.0f );
                }
                else if ( exDefX & 0x8 )
                {
                    itemIcon->SetDrawSize( 72.0f, 16.0f );
                }
                else if ( exDefX & 0x10 )
                {
                    itemIcon->SetDrawSize( 60.0f, 16.0f );
                }
                else if ( exDefX & 0x20 )
                {
                    itemIcon->SetDrawSize( 64.0f, 16.0f );
                }
                else if ( exDefX & 0x40 )
                {
                    itemIcon->SetDrawSize( 86.0f, 16.0f );
                }
                else if ( exDefX & 0x80 )
                {
                    itemIcon->SetDrawSize( 94.0f, 16.0f );
                }
                else
                {
                    itemIcon->SetDrawSize( 72.0f, 16.0f );
                }
                SetSpriteColor( itemIcon, 7 );
                itemIcon->SetAlpha( targetAlpha );
                itemIcon->SetPos( 145.0f, 122.0f );
                itemIcon->MakePacket( 0, 1 );
            }
        }
    }
    switch ( panelStatus )
    {
    case 0:
        panelAlpha = 0;
        break;
    case 1:
        panelAlpha += 24;
        if ( panelAlpha >= 128 )
        {
            panelAlpha = 128;
            panelStatus = 2;
        }
        break;
    case 2:
        panelAlpha = 128;
        break;
    case 3:
        panelAlpha -= 28;
        if ( panelAlpha <= 0 )
        {
            panelAlpha = 0;
            panelStatus = 0;
        }
        break;
    }
    for ( i = 0; i < 3; i++ )
    {
        if ( ccGetPartyChar( i ) )
        {
            if ( panelBure[i] > 0 )
            {
                panelBure[i]--;
            }
            else
            {
                panelBure[i] = 0;
            }
            if ( panelFlash[i] > 0 )
            {
                panelFlash[i]--;
            }
            else
            {
                panelFlash[i] = 0;
            }
        }
    }
    if ( panelAlpha > 0 )
    {
        SetSpriteColor( nameKanji, 7 );
        nameKanji->SetAlpha( panelAlpha );
        SetSpriteColor( nameKanjiPr, 7 );
        nameKanjiPr->SetAlpha( panelAlpha );
        font->SetType( 2 );
        alertSE = 0;
        for ( i = 0; i < 3; i++ )
        {
            cmnd = ccGetPartyChar( i );
            if ( cmnd )
            {
                fcol = 0x80808080;
                if ( cmnd->condition.dead )
                {
                    a = GetSpriteRGBA( menuFace[i] ) >> 8;
                    a &= 0xff;
                    a -= 16;
                    if ( a < 16 )
                    {
                        a = 16;
                    }
                    fcol = ( ( a << 8 ) | 0x80 ) | ( a << 16 );
                }
                else if ( ccGetNowMaxColor( cmnd->HP, cmnd->maxHP ) == 2 )
                {
                    a = ccSys->count % 28;
                    if ( !a && !alertSE )
                    {
                        alertSE = 1;
                        ccSeOn( 95 );
                    }
                    if ( a >= 14 )
                    {
                        a = 28 - a;
                    }
                    a = a * 112 / 14 + 16;
                    fcol = ( ( a << 8 ) | 0x80 ) | ( a << 16 );
                }
                bure = panelBure[i];
                ofsy = 0;
                if ( bure )
                {
                    if ( bure < 16 )
                    {
                        ofsy = bure;
                    }
                    else
                    {
                        ofsy = 16;
                    }
                    if ( bure & 1 )
                    {
                        ofsy = -ofsy;
                    }
                }
                flash = panelFlash[i];
                if ( flash )
                {
                    flash = panelFlashTbl[flash];
                }
                a = i * 170;
                FacePanelDisp( a, ( ofsy + 352 ), panelAlpha, i,
                               cmnd->base->id, cmnd->HP, cmnd->maxHP, cmnd->SP,
                               cmnd->maxSP, fcol, flash );
                ConditionIconDisp( cmnd, ( a + 12 ),
                                   ( ofsy + 320 ), panelAlpha );
            }
        }
    }
    if ( !compulsionGameOver )
    {
        font = flyFont;
        font->SetType( 2 );
        SetFontColor( font, 2 );
        cnt = ccSys->count;
        cnt %= 30;
        if ( cnt > 15 )
        {
            cnt = 30 - cnt;
        }
        font->SetAlpha( cnt * 80 / 15 + 80 );
        ccChar *cslist[12];
        for ( i = 0; i < 12; i++ )
        {
            cslist[i] = 0;
        }
        if ( !targetForbid )
        {
            i = 0;
            for ( cmnd = cmndSortRoot; cmnd; cmnd = cmnd->cmndSort )
            {
                if ( ( cmnd->GetType() & 0xe0 ) && !cmnd->condition.dead )
                {
                    cslist[i] = cmnd;
                    i++;
                    if ( i >= 12 )
                    {
                        break;
                    }
                }
            }
            for ( i = 11; i >= 0; i-- )
            {
                cmnd = cslist[i];
                if ( cmnd )
                {
                    int hvE[4];
                    float posE[4];
                    sceVu0CopyVector( posE, FZeroVector );
                    posE[2] = 160.0f;
                    r = ccCalcTagPosChar( cmnd, hvE, posE, 1 );
                    if ( r == 1 )
                    {
                        float pos[4];
                        sceVu0CopyVector( pos, cmnd->pos );
                        posE[2] = 0.9f * cmnd->base->height;
                        ccCalcTagPos( pos, hvE, posE );
                        if ( hvE[0] < 26 )
                        {
                            hvE[0] = 26;
                        }
                        else if ( hvE[0] > 486 )
                        {
                            hvE[0] = 486;
                        }
                        if ( hvE[1] < 90 )
                        {
                            hvE[1] = 90;
                        }
                        else if ( hvE[1] > 436 )
                        {
                            hvE[1] = 436;
                        }
                        a = 128;
                        d = cmnd->cmndDist;
                        if ( d >= 400.0f )
                        {
                            if ( d >= 2200.0f )
                            {
                                a = 16;
                            }
                            else
                            {
                                a = (int)( 112.0f
                                           * ( ( 2200.0f - d ) / 1800.0f ) );
                                a += 16;
                            }
                        }
                        n0 = ccGetBarWidth( 50, cmnd->maxHP, cmnd->HP );
                        eneLife->SetSource( 84, 128, 1 );
                        eneLife->SetSrcSize( 8, 8 );
                        eneLife->SetDrawSize( (float)n0, 6.0f );
                        eneLife->SetPosInt( ( hvE[0] - 20 ),
                                         hvE[1] );
                        SetSpriteRGB( eneLife, 0x408020 );
                        eneLife->SetAlpha( a * 4 / 5 );
                        eneLife->MakePacket( 0, 1 );
                        if ( n0 != 50 )
                        {
                            eneLife->SetDrawSize( (float)( 50 - n0 ), 6.0f );
                            SetSpriteColor( eneLife, 18 );
                            eneLife->SetAlpha( a * 4 / 5 );
                            eneLife->MakePacket( 0, 1 );
                        }
                        if ( cmnd->GetType() & 0x60 )
                        {
                            ccEnemyParam *ep = (ccEnemyParam *)cmnd->personality;

                            pcnt = ep->PPcount;
                        }
                        else if ( cmnd->GetType() & 0x80 )
                        {
                            ccBossParam *ep = (ccBossParam *)cmnd->personality;

                            pcnt = ep->PPcount;
                        }
                        if ( pcnt && pcnt < 240 )
                        {
                            sceVu0CopyVector( posE, FZeroVector );
                            posE[2] = 0.9f * cmnd->base->height;
                            sceVu0CopyVector( pos, cmnd->pos );
                            ccCalcTagPos( pos, hvE, posE );
                            if ( hvE[1] < 94 )
                            {
                                hvE[1] = 94;
                            }
                            else if ( hvE[1] > 436 )
                            {
                                hvE[1] = 436;
                            }
                            menuProtect->SetSource( 0, 192, 1 );
                            menuProtect->SetDrawSize( 96.0f, 32.0f );
                            menuProtect->SetSrcSize( 128, 40 );
                            ccSetSpriteColor4( menuProtect, 7 );
                            ccSetSpriteAlpha4( menuProtect, a );
                            menuProtect->SetPosInt( ( hvE[0] - 48 ),
                                                 ( hvE[1] + 8 ) );
                            menuProtect->MakePacket( 0, 1 );
                        }
                    }
                    else
                    {
                        if ( r == 0 )
                        {
                            float posP[4];
                            sceVu0CopyVector( posP, plw.pw->posP );
                            sceVu0CopyVector( posE, cmnd->posP );
                            rot = ccGetDirc( posP, posE );
                            rot -= activeCamPtr->rot[2];
                            hvE[0] = (int)( 256.0f + -384.0f * sinf( rot ) );
                            hvE[1] = (int)( 256.0f + -384.0f * cosf( rot ) );
                        }
                        if ( hvE[0] < 36 )
                        {
                            hvE[0] = 36;
                        }
                        else if ( hvE[0] > 476 )
                        {
                            hvE[0] = 476;
                        }
                        if ( hvE[1] < 4 )
                        {
                            hvE[1] = 4;
                        }
                        else if ( hvE[1] > 336 )
                        {
                            hvE[1] = 336;
                        }
                        font->SetPosInt( ( hvE[0] - 25 ), hvE[1] );
                        font->MakePacketStr( (char *)"ENEMY", 0 );
                        eneLife->SetSource( 154, 128, 1 );
                        eneLife->SetSrcSize( 24, 24 );
                        eneLife->SetDrawSize( 68.0f, 24.0f );
                        eneLife->SetPosInt( ( hvE[0] - 33 ),
                                         ( hvE[1] - 6 ) );
                        SetSpriteColor( eneLife, 2 );
                        eneLife->SetAlpha( 80 );
                        eneLife->MakePacket( 0, 1 );
                    }
                }
            }
        }
    }
    for ( i = 0; i < 12; i++ )
    {
        if ( protectCnt[i] )
        {
            protectCnt[i]--;
            if ( !forbid )
            {
                if ( ccCheckTarget( protectChar[i] )
                     && !protectChar[i]->condition.dead )
                {
                    int hv[4];
                    float pos[4];
                    float pos2[4];
                    sceVu0CopyVector( pos, FZeroVector );
                    pos[2] = 160.0f;
                    if ( ccCalcTagPosChar( protectChar[i], hv, pos, 1 ) == 1 )
                    {
                        sceVu0CopyVector( pos2, protectChar[i]->pos );
                        pos[2] = 0.9f * protectChar[i]->base->height;
                        ccCalcTagPos( pos2, hv, pos );
                        a = 128;
                        d = protectChar[i]->cmndDist;
                        if ( d >= 400.0f )
                        {
                            if ( d >= 2200.0f )
                            {
                                a = 16;
                            }
                            else
                            {
                                a = (int)( 112.0f
                                           * ( ( 2200.0f - d ) / 1800.0f ) );
                                a += 16;
                            }
                        }
                        if ( hv[1] < 94 )
                        {
                            hv[1] = 94;
                        }
                        else if ( hv[1] > 436 )
                        {
                            hv[1] = 436;
                        }
                        menuProtect->SetSource( 128, 0, 1 );
                        menuProtect->SetDrawSize( 128.0f, 40.0f );
                        menuProtect->SetSrcSize( 128, 40 );
                        SetSpriteColor( menuProtect, 7 );
                        menuProtect->SetAlpha( a );
                        menuProtect->SetPosInt( ( hv[0] - 64 ),
                                             ( hv[1] + 8 ) );
                        menuProtect->MakePacket( protect[i], 1 );
                    }
                }
                else
                {
                    protectCnt[i] = 0;
                }
            }
        }
    }
    font = flyFont;
    i = still ? 1 : 0;
    ccCtrlFlyFont( i );
    if ( !still )
    {
        // retail passes no object: static, once uprollstr.h declares it so
        ccDamUprStr::CtrlAll();
        if ( !compulsionGameOver )
        {
            ccDamUprStr::DrawAll();
        }
    }
    if ( game->inBattle && !forbid && !eventMng->status
         && eventMng->bossEntry < 0 )
    {
        ela = game->inBattleCnt;
        if ( ela )
        {
            if ( ela > 15 )
            {
                if ( ela > 45 )
                {
                    a = ( 60 - ela ) * 96 / 15;
                }
                else if ( ela > 25 )
                {
                    a = 96;
                }
                else
                {
                    a = ( ela - 15 ) * 96 / 10;
                }
                if ( ela == 1 )
                {
                    battleCnt = 0;
                }
                xs = 0.0f;
                xo = 0.0f;
                if ( ela > 45 )
                {
                    xs = 0.5f;
                    for ( i = 0; i < ela - 45; i++ )
                    {
                        xs += xs / 2.75f;
                        xo += xs;
                    }
                }
                if ( game->inBattle == 1 )
                {
                    SetSpriteColor( eneLife, 2 );
                    i = 0;
                }
                else if ( game->inBattle == 2 )
                {
                    SetSpriteColor( eneLife, 17 );
                    i = 1;
                }
                eneLife->SetAlpha( a );
                eneLife->SetSource( 0, 160, 1 );
                ccSetSpriteSize( eneLife, 144, 32 );
                eneLife->SetCenter( -92.0f, -8.0f );
                eneLife->Scale( 1.8f, 2.0f );
                eneLife->SetPos( 256.0f - xo, 176.0f );
                eneLife->MakePacket( 0, 1 );
                eneLife->SetSource( 144, 160, 2 );
                ccSetSpriteSize( eneLife, 48, 32 );
                eneLife->SetCenter( 52.0f, -8.0f );
                eneLife->Scale( 1.8f, 2.0f );
                eneLife->SetPos( 256.0f - xo, 176.0f );
                eneLife->MakePacket( i, 1 );
                SetSpriteColor( eneLife, 7 );
                eneLife->SetCenter( 0.0f, 0.0f );
            }
        }
        else if ( game->inBattle == 1 )
        {
            SetSpriteColor( eneLife, 2 );
            eneLife->SetAlpha( bc );
            eneLife->SetSource( 0, 160, 1 );
            ccSetSpriteSize( eneLife, 192, 32 );
            eneLife->SetCenter( -92.0f, -16.0f );
            eneLife->Scale( 1.0f, 1.0f );
            eneLife->SetPos( 128.0f - 256.0f * (float)battleCnt / 48.0f,
                             16.0f );
            eneLife->MakePacket( 0, 1 );
            eneLife->SetPos( 384.0f - 256.0f * (float)battleCnt / 48.0f,
                             16.0f );
            eneLife->MakePacket( 0, 1 );
            eneLife->SetPos( 640.0f - 256.0f * (float)battleCnt / 48.0f,
                             16.0f );
            eneLife->MakePacket( 0, 1 );
            SetSpriteColor( eneLife, 7 );
            eneLife->SetCenter( 0.0f, 0.0f );
        }
    }
    if ( CheckMenuType() == -1 && !game->area && !forbid )
    {
        n0 = 0;
        for ( i = 0; i < 512; i++ )
        {
            if ( saveData->GetMailState( i ) == 1 || saveData->GetMailState( i ) == 2 )
            {
                n0++;
                break;
            }
        }
        if ( n0 )
        {
            if ( mailCnt )
            {
                mailCnt--;
                if ( !mailCnt )
                {
                    ccSeOn( 3 );
                }
            }
            if ( !mailCnt )
            {
                menuWindow->SetType( 1 );
                SetSpriteColor( menuWindow, 5 );
                a = ccSys->count % 30;
                if ( a >= 15 )
                {
                    a = 30 - a;
                }
                a = a * 96 / 15 + 32;
                menuWindow->SetAlpha( a );
                menuWindow->SetDrawSize( 14.0f, 16.0f );
                menuWindow->SetPos( 16.0f, 16.0f );
                menuWindow->MakePacket( 30, 1 );
                menuWindow->MakePacket( 31, 1 );
                SetSpriteColor( nameKanji, 5 );
                nameKanji->SetAlpha( a );
                nameKanji->SetPos( 44.0f, 16.0f );
                nameKanji->MakePacket( 6, 1 );
                nameKanji->SetPos( 164.0f, 16.0f );
                nameKanji->MakePacket( 7, 1 );
            }
        }
    }
    ccMsg->Disp();
    menuFade->SendPacket();
    menuKanjiPr->SendPacket();
    nameKanjiPr->SendPacket();
    menuFont->SendPacket();
    menuWindowPr->SendPacket();
    menuKanji->SendPacket();
    nameKanji->SendPacket();
    for ( i = 0; i < 8; i++ )
    {
        if ( settingKanjiSend[i] )
        {
            settingKanji[i]->SendPacket();
        }
        settingKanjiSend[i] = 1;
    }
    itemIcon->SendPacket();
    menuWindowA->SendPacket();
    for ( i = 0; i < 3; i++ )
    {
        if ( ccGetPartyChar( i ) )
        {
            menuFace[i]->SendPacket();
        }
    }
    menuFace[3]->SendPacket();
    menuWindow->SendPacket();
    targetCursol->SendPacket();
    conIcon->SendPacket();
    menuMask->SendPacket();
    menuDrain->SendPacket();
    menuBg->SendPacket();
    i = still ? 1 : 0;
    ccChat->Disp( i );
    flyFont->SendPacket();
    menuProtect->SendPacket();
    eneLife->SendPacket();
    menuIcon->Trans();
    menuWin->Trans();
    if ( interNoiz )
    {
        if ( interNoiz == 2 )
        {
            menuNoiz->SetNoiz( 12, 12, 12 );
            interNoiz = 0;
        }
        else if ( interNoiz == 3 && !game->area && game->town == 4 )
        {
            if ( !( ccSys->count & 0xf ) )
            {
                i = rand() % 10 + 4;
                menuNoiz->SetNoiz( i, 255, rand() % 10 + 4 );
            }
        }
        else if ( pgRideFlag
                  || ( !menuStatus && CheckMenuType() == -1 && !forbid
                       && !eventMng->status ) )
        {
            if ( !( ccSys->count & 0x3f ) && !( rand() & 3 ) )
            {
                ccSetNoizAll( menuNoiz, rand() % 9 + 4 );
            }
        }
        else if ( menu != 66 && menu != 62 )
        {
            menuNoiz->SetNoiz( 0, 0, 0 );
        }
    }
    menuNoiz->Draw();
    font = fontDef;
}
#endif

/*
================
ccMenuCtrl::SetPanelBure
================
*/
void ccMenuCtrl::SetPanelBure( int id, short bure )
{
    if ( id >= 0 && id < 3 )
    {
        panelBure[id] = bure;
    }
    panelFlash[id] = 4;
}

/*
================
ccMenuCtrl::ExceptionDisp
================
*/
void ccMenuCtrl::ExceptionDisp()
{
    switch ( menu )
    {
    case 3:
        ChatMenuDisp();
        break;
    case 72:
        SkillMenuDisp();
        break;
    case 4:
        SkillMenuDisp();
        break;
    case 5:
        ItemMenuDisp();
        break;
    case 6:
        ImportantItemMenuDisp();
        break;
    case 7:
        ThrowItemMenuDisp();
        break;
    case 30:
        ItemMenuDisp();
        break;
    case 31:
        ItemStatusMenuDisp();
        break;
    case 8:
        StatusMenuDisp();
        break;
    case 63:
        EquipmentMenuDisp();
        break;
    case 64:
        EquipStatusMenuDisp();
        break;
    case 15:
        ScreenMenuDisp();
        break;
    case 13:
        ControllerMenuDisp();
        break;
    case 14:
        VibrationMenuDisp();
        break;
    case 18:
        DataDrainDemoMenuDisp();
        break;
    case 19:
        VoiceMenuDisp();
        break;
    case 20:
        StrwinMenuDisp();
        break;
    case 16:
        SoundMenuDisp();
        break;
    case 48:
    case 49:
        TradeMenuDisp();
        break;
    case 50:
        PresentMenuDisp();
        break;
    case 51:
        SellMenuDisp();
        break;
    case 52:
        BuyMenuDisp();
        break;
    case 53:
        RecordMenuDisp();
        break;
    case 54:
        ItemDepositMenuDisp();
        break;
    case 55:
        ItemDrawMenuDisp();
        break;
    case 41:
        FountainMenuDisp2();
        break;
    case 42:
        FountainMenuDisp3();
        break;
    case 56:
        BreedingMenuDisp();
        break;
    case 46:
        InuMenuDisp();
        break;
    case 57:
        GtNewMenuDisp();
        break;
    case 58:
        GtNewMenuDisp();
        break;
    case 59:
        GtListMenuDisp();
        break;
    case 60:
        GtRecordMenuDisp();
        break;
    case 61:
        GtTownMenuDisp();
        break;
    case 62:
        GtHackMenuDisp();
        break;
    case 68:
        PartyInMenuDisp();
        break;
    case 77:
        PartyInMenuDisp();
        break;
    case 79:
        GtNewMenuDisp();
        break;
    case 81:
        SkillMenuDisp();
        break;
    case 83:
        ChatMenuDisp();
        break;
    case 87:
        GtNewMenuDisp();
        break;
    }
}

/*
================
ccMenuCtrl::ConditionIconDisp
================
*/
#ifdef NON_MATCHING // 00522910 ConditionIconDisp__10ccMenuCtrlFP6ccCharffi OPEN: 121 of 357 words, register/schedule: this and the condition pointer swap (s0, s5); lines: one S row, the `& 7` test, a load retail gives the line before; no statement of ours to split
void ccMenuCtrl::ConditionIconDisp( ccChar *cmnd, float x, float y, int a )
{
    ccCondition *con;
    int n0;
    int n1;
    ccBattleAbility *bta;
    ccAttribute *atr;
    ccSpcParam *sprm;
    ccEnemyParam *eprm;
    ccBossParam *bprm;
    int i;

    ccSetIconUV( conIcon, 0, 0 );
    conIcon->SetDrawSize( 32.0f, 32.0f );
    conIcon->SetSrcSize( 32, 32 );
    SetSpriteColor( conIcon, 7 );
    conIcon->SetAlpha( a );
    n1 = 0;
    con = &cmnd->condition;
    bta = 0;
    atr = 0;
    if ( cmnd->base->type & 7 )
    {
        sprm = (ccSpcParam *)cmnd->personality;
        bta = &sprm->temp.battleAbility;
        atr = &sprm->temp.attribute;
    }
    else if ( cmnd->base->type & 0x60 )
    {
        eprm = (ccEnemyParam *)cmnd->personality;
        bta = &eprm->temp.battleAbility;
        atr = &eprm->temp.attribute;
    }
    else if ( cmnd->base->type & 0x80 )
    {
        bprm = (ccBossParam *)cmnd->personality;
        bta = &bprm->temp.battleAbility;
        atr = &bprm->temp.attribute;
    }
    for ( i = 0; i < 21; i++ )
    {
        n0 = -1;
        switch ( i )
        {
        case 0:
            if ( con->poison )
            {
                n0 = 0;
            }
            break;
        case 1:
            if ( con->curse )
            {
                n0 = 6;
            }
            break;
        case 2:
            if ( con->paralysis )
            {
                n0 = 1;
            }
            break;
        case 3:
            if ( con->sleep )
            {
                n0 = 5;
            }
            break;
        case 4:
            if ( con->confusion )
            {
                n0 = 4;
            }
            break;
        case 5:
            if ( con->charm )
            {
                n0 = 3;
            }
            break;
        case 6:
            if ( con->speed )
            {
                if ( con->speedValue < 1.0f )
                {
                    n0 = 2;
                }
                else if ( con->speedValue > 1.0f )
                {
                    n0 = 22;
                }
            }
            break;
        case 7:
            if ( bta->pAtk < 0 )
            {
                n0 = 7;
            }
            else if ( bta->pAtk > 0 )
            {
                n0 = 23;
            }
            break;
        case 8:
            if ( bta->pDef < 0 )
            {
                n0 = 8;
            }
            else if ( bta->pDef > 0 )
            {
                n0 = 24;
            }
            break;
        case 9:
            if ( bta->pHit < 0 )
            {
                n0 = 9;
            }
            else if ( bta->pHit > 0 )
            {
                n0 = 25;
            }
            break;
        case 10:
            if ( bta->mAtk < 0 )
            {
                n0 = 10;
            }
            else if ( bta->mAtk > 0 )
            {
                n0 = 26;
            }
            break;
        case 11:
            if ( bta->mDef < 0 )
            {
                n0 = 11;
            }
            else if ( bta->mDef > 0 )
            {
                n0 = 27;
            }
            break;
        case 12:
            if ( bta->mHit < 0 )
            {
                n0 = 12;
            }
            else if ( bta->mHit > 0 )
            {
                n0 = 28;
            }
            break;
        case 13:
            if ( atr->soil < 0 )
            {
                n0 = 13;
            }
            else if ( atr->soil > 0 )
            {
                n0 = 29;
            }
            break;
        case 14:
            if ( atr->water < 0 )
            {
                n0 = 14;
            }
            else if ( atr->water > 0 )
            {
                n0 = 30;
            }
            break;
        case 15:
            if ( atr->fire < 0 )
            {
                n0 = 15;
            }
            else if ( atr->fire > 0 )
            {
                n0 = 31;
            }
            break;
        case 16:
            if ( atr->wind < 0 )
            {
                n0 = 16;
            }
            else if ( atr->wind > 0 )
            {
                n0 = 32;
            }
            break;
        case 17:
            if ( atr->thunder < 0 )
            {
                n0 = 17;
            }
            else if ( atr->thunder > 0 )
            {
                n0 = 33;
            }
            break;
        case 18:
            if ( atr->dark < 0 )
            {
                n0 = 18;
            }
            else if ( atr->dark > 0 )
            {
                n0 = 34;
            }
            break;
        case 19:
            if ( con->regeneHP )
            {
                n0 = 20;
            }
            break;
        case 20:
            if ( con->regeneSP )
            {
                n0 = 21;
            }
            break;
        }
        if ( n0 != -1 )
        {
            conIcon->SetPos( x + ( n1 % 5 ) * 32, y + -( n1 / 5 ) * 32 );
            conIcon->MakePacket( n0, 1 );
            n1++;
        }
    }
}
#endif

/*
================
ccMenuCtrl::FacePanelDisp
================
*/
#ifdef NON_MATCHING // 00522eb0 FacePanelDisp__10ccMenuCtrlFffiiiiiiiii OPEN: 47 of 736 words, register/schedule: the alpha word and the width registers, and two loads in another order; lines: same statements
void ccMenuCtrl::FacePanelDisp( float x, float y, int a, int cnum, int id, int hp, int mhp, int sp, int msp, int fcol, int fcol2 )
{
    float hsx;                               // $f20
    int n0;                                  // v0

    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( a );
    SetSpriteRGB( menuWindowPr, fcol2 + 0x80808080 );
    menuWindowPr->SetAlpha( a );
    n0 = ccKanjiStrlen( ccGetSpcData( saveData, id )->base.name );
    SetSpriteColor( nameKanjiPr, 7 );
    nameKanjiPr->SetAlpha( a );
    nameKanjiPr->SetPos( x + 50.0f, y + 6.0f );
    nameKanjiPr->MakePacket( cnum + 2, 1 );
    menuWindowPr->SetPos( x, y );
    menuWindowPr->DispTarget( n0, 1 );
    hsx = x + 74.0f;
    menuWindowPr->SetSource( 68, 128, 2 );
    menuWindowPr->SetSrcSize( 8, 16 );
    menuWindowPr->SetDrawSize( 8.0f, 25.0f );
    menuWindowPr->ctrl |= 0x20;
    menuWindowPr->SetPos( hsx, y + 24.0f + 6.0f );
    menuWindowPr->MakePacket( 1, 1 );
    menuWindowPr->SetPos( hsx + 10.0f, y + 52.0f + 6.0f );
    menuWindowPr->MakePacket( 1, 1 );
    menuWindowPr->ctrl &= ~0x20;
    menuWindowPr->SetDrawSize( 80.0f, 25.0f );
    menuWindowPr->SetPos( hsx + 8.0f, y + 24.0f + 6.0f );
    menuWindowPr->MakePacket( 0, 1 );
    menuWindowPr->SetDrawSize( 60.0f, 25.0f );
    menuWindowPr->SetPos( hsx + 10.0f + 8.0f, y + 52.0f + 6.0f );
    menuWindowPr->MakePacket( 0, 1 );
    menuWindowPr->SetDrawSize( 8.0f, 25.0f );
    menuWindowPr->SetPos( hsx + 8.0f + 80.0f, y + 24.0f + 6.0f );
    menuWindowPr->MakePacket( 1, 1 );
    menuWindowPr->SetPos( hsx + 10.0f + 8.0f + 60.0f, y + 52.0f + 6.0f );
    menuWindowPr->MakePacket( 1, 1 );
    menuWindowPr->SetSource( 0, 128, 1 );
    menuWindowPr->SetDrawSize( 84.0f, 16.0f );
    menuWindowPr->SetSrcSize( 84, 16 );
    menuWindowPr->SetPos( hsx + 6.0f, y + 24.0f );
    menuWindowPr->MakePacket( 0, 1 );
    menuWindowPr->SetPos( hsx + 6.0f, y + 52.0f );
    menuWindowPr->MakePacket( 1, 1 );
    menuWindowPr->SetSource( 84, 128, 1 );
    menuWindowPr->SetSrcSize( 8, 8 );
    n0 = hp * 56 / mhp;
    menuWindowPr->SetDrawSize( n0, 8.0f );
    menuWindowPr->SetPos( hsx + 6.0f + 84.0f - 56.0f - 2.0f, y + 24.0f + 4.0f );
    SetSpriteRGB( menuWindowPr, fcol2 + 0x80508030 );
    menuWindowPr->SetAlpha( a );
    menuWindowPr->MakePacket( 0, 1 );
    if ( n0 < 56 )
    {
        menuWindowPr->SetDrawSize( 56 - n0, 8.0f );
        SetSpriteColor( menuWindowPr, 18 );
        menuWindowPr->SetAlpha( a );
        menuWindowPr->MakePacket( 0, 1 );
    }
    n0 = sp * 56 / msp;
    menuWindowPr->SetDrawSize( n0, 8.0f );
    menuWindowPr->SetPos( hsx + 6.0f + 84.0f - 56.0f - 2.0f, y + 52.0f + 4.0f );
    SetSpriteRGB( menuWindowPr, fcol2 + 0x80805030 );
    menuWindowPr->SetAlpha( a );
    menuWindowPr->MakePacket( 0, 1 );
    if ( n0 < 56 )
    {
        menuWindowPr->SetDrawSize( 56 - n0, 8.0f );
        SetSpriteColor( menuWindowPr, 18 );
        menuWindowPr->SetAlpha( a );
        menuWindowPr->MakePacket( 0, 1 );
    }
    SetSpriteColor( menuWindowPr, 7 );
    font->SetType( 2 );
    n0 = ccGetNowMaxColor( hp, mhp );
    SetSpriteColor( font, n0 );
    font->SetAlpha( a );
    if ( mhp > 999 )
    {
        n0 = 4;
    }
    else if ( mhp > 99 )
    {
        n0 = 3;
    }
    else
    {
        n0 = 2;
    }
    font->SetPos( hsx + 16.0f - 10.0f * ( n0 - 2 ), y + 38.0f );
    font->MakeNum( 0, n0, hp );
    font->MakePacketStr( (char *)"/", 0 );
    font->MakeNum( 0, n0, mhp );
    n0 = ccGetNowMaxColor( sp, msp );
    SetSpriteColor( font, n0 );
    font->SetAlpha( a );
    if ( msp > 999 )
    {
        n0 = 4;
    }
    else if ( msp > 99 )
    {
        n0 = 3;
    }
    else
    {
        n0 = 2;
    }
    font->SetPos( hsx + 16.0f - 10.0f * ( n0 - 2 ), y + 66.0f );
    font->MakeNum( 0, n0, sp );
    font->MakePacketStr( (char *)"/", 0 );
    font->MakeNum( 0, n0, msp );
    SetSpriteRGB( menuFace[cnum], fcol + fcol2 );
    menuFace[cnum]->SetAlpha( a );
    menuFace[cnum]->SetPos( x, y );
    menuFace[cnum]->SetSrcSize( 96, 96 );
    menuFace[cnum]->SetDrawSize( 96.0f, 96.0f );
    menuFace[cnum]->MakePacket( 0, 1 );
}
#endif

/*
================
ccMenuCtrl::LevelDisp
================
*/
void ccMenuCtrl::LevelDisp( float x, float y, int cnum, int wf )
{
    int n;
    int clm;
    char str[177];
    ccCharBaseParam *b;
    ccSpcParam *p;

    p = ccGetCharParam( cnum );
    b = &p->base;
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->ctrl |= 0x10;
    strcpy( str, statusMenuStr[0] );
    ccKanjiStrcat( str, ccKanjiStrSeparate( statusClassStr, p->job ), 16 );
    settingKanji[0]->Extract( str );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[0], 7 );
    settingKanji[0]->SetAlpha( kanjiAlpha );
    if ( wf )
    {
        menuWindow->SetPos( x, y );
        menuWindow->DispSquare( 11, 3, 0 );
    }
    x += 10.0f;
    y += 8.0f;
    settingKanji[0]->SetPos( x, y );
    settingKanji[0]->MakePacket( 0, 1 );
    font->SetPos( x + 52.0f, y );
    if ( b->level >= 10 )
    {
        clm = 2;
    }
    else
    {
        clm = 1;
    }
    font->MakeNum( 0, clm, b->level );
    y += 17.0f;
    settingKanji[0]->SetPos( x, y );
    settingKanji[0]->MakePacket( 1, 1 );
    font->SetPos( x + 52.0f, y );
    if ( b->exp >= 100 )
    {
        clm = 3;
    }
    else if ( b->exp >= 10 )
    {
        clm = 2;
    }
    else
    {
        clm = 1;
    }
    font->MakeNum( 0, clm, b->exp );
    // retail loads a literal with this cast before the font
    font->MakePacketStr( (char *)"/1000", 0 );
    y += 17.0f;
    settingKanji[0]->SetPos( x, y );
    settingKanji[0]->MakePacket( 2, 1 );
    font->SetPos( x + 52.0f, y );
    n = b->gold;
    clm = 1;
    while ( n )
    {
        n /= 10;
        if ( n )
        {
            clm++;
        }
    }
    font->MakeNum( 0, clm, b->gold );
    font->MakePacketStr( (char *)"GP", 0 );
    y += 17.0f;
    settingKanji[0]->SetPos( x, y );
    settingKanji[0]->MakePacket( 3, 1 );
    settingKanji[0]->SetPos( x + 56.0f, y );
    settingKanji[0]->MakePacket( 4, 1 );
}

/*
================
ccMenuCtrl::ParameterDisp
================
*/
void ccMenuCtrl::ParameterDisp( float x, float y, ccBattleAbility *btr, ccBattleAbility *bto, ccAttribute *atr, ccAttribute *ato, ccTolerance *tor, ccTolerance *too )
{
    char str[177];
    float yb;
    float xb;
    int i;
    if ( bto == 0 )
    {
        bto = btr;
    }
    if ( ato == 0 )
    {
        ato = atr;
    }
    if ( too == 0 )
    {
        too = tor;
    }
    x = 10.0f + x;
    yb = y + 18.0f;
    strcpy( str, statusMenuStr[1] );
    settingKanji[1]->Extract( str );
    SetSpriteColor( settingKanji[1], 17 );
    settingKanji[1]->SetAlpha( kanjiAlpha );
    settingKanji[1]->SetClm( 16, 0, 0, 1 );
    settingKanji[1]->SetPos( x, y );
    settingKanji[1]->MakePacket( 0, 1 );
    settingKanji[1]->SetPos( x + 46.0f + 80.0f, y );
    settingKanji[1]->MakePacket( 1, 1 );
    settingKanji[1]->SetPos( x + 46.0f + 80.0f + 46.0f + 84.0f, y );
    settingKanji[1]->MakePacket( 6, 1 );
    SetSpriteColor( settingKanji[1], 7 );
    settingKanji[1]->SetAlpha( kanjiAlpha );
    for ( i = 0; i < 4; i++ )
    {
        settingKanji[1]->SetPos( x - 1.0f, yb + 17.0f * i );
        settingKanji[1]->MakePacket( i + 2, 1 );
    }
    x += 48.0f;
    font->SetAlpha( alpha );
    SetFontColor( font, ccGetParamColor( btr->pAtk, bto->pAtk ) );
    font->SetPos( x, yb );
    font->MakeSignedNum( 3, btr->pAtk / 10 );
    SetFontColor( font, ccGetParamColor( btr->pDef, bto->pDef ) );
    font->SetPos( x, yb + 17.0f );
    font->MakeSignedNum( 3, btr->pDef / 10 );
    SetFontColor( font, ccGetParamColor( btr->pHit, bto->pHit ) );
    font->SetPos( x, yb + 34.0f );
    font->MakeSignedNum( 3, btr->pHit / 10 );
    SetFontColor( font, ccGetParamColor( btr->pEva, bto->pEva ) );
    font->SetPos( x, yb + 51.0f );
    font->MakeSignedNum( 3, btr->pEva / 10 );
    x += 78.0f;
    for ( i = 0; i < 4; i++ )
    {
        settingKanji[1]->SetPos( x - 1.0f, yb + 17.0f * i );
        settingKanji[1]->MakePacket( i + 2, 1 );
    }
    x += 48.0f;
    SetFontColor( font, ccGetParamColor( btr->mAtk, bto->mAtk ) );
    font->SetPos( x, yb );
    font->MakeSignedNum( 3, btr->mAtk / 10 );
    SetFontColor( font, ccGetParamColor( btr->mDef, bto->mDef ) );
    font->SetPos( x, yb + 17.0f );
    font->MakeSignedNum( 3, btr->mDef / 10 );
    SetFontColor( font, ccGetParamColor( btr->mHit, bto->mHit ) );
    font->SetPos( x, yb + 34.0f );
    font->MakeSignedNum( 3, btr->mHit / 10 );
    SetFontColor( font, ccGetParamColor( btr->mEva, bto->mEva ) );
    font->SetPos( x, yb + 51.0f );
    font->MakeSignedNum( 3, btr->mEva / 10 );
    x += 82.0f;
    itemIcon->SetSource( 0, 320, 9 );
    itemIcon->SetSize( 14, 16 );
    itemIcon->SetPos( x, yb );
    itemIcon->MakePacket( 0, 1 );
    itemIcon->SetPos( x, yb + 17.0f );
    itemIcon->MakePacket( 1, 1 );
    itemIcon->SetPos( x, yb + 34.0f );
    itemIcon->MakePacket( 2, 1 );
    itemIcon->SetPos( x, yb + 51.0f );
    itemIcon->MakePacket( 3, 1 );
    x += 8.0f;
    SetFontColor( font, ccGetParamColor( atr->soil, ato->soil ) );
    font->SetPos( x, yb );
    font->MakeSignedNum( 3, atr->soil / 10 );
    SetFontColor( font, ccGetParamColor( atr->water, ato->water ) );
    font->SetPos( x, yb + 17.0f );
    font->MakeSignedNum( 3, atr->water / 10 );
    SetFontColor( font, ccGetParamColor( atr->fire, ato->fire ) );
    font->SetPos( x, yb + 34.0f );
    font->MakeSignedNum( 3, atr->fire / 10 );
    SetFontColor( font, ccGetParamColor( atr->wind, ato->wind ) );
    font->SetPos( x, yb + 51.0f );
    font->MakeSignedNum( 3, atr->wind / 10 );
    x += 84.0f;
    itemIcon->SetPos( x, yb );
    itemIcon->MakePacket( 4, 1 );
    itemIcon->SetPos( x, yb + 17.0f );
    itemIcon->MakePacket( 5, 1 );
    itemIcon->SetPos( x, yb + 34.0f );
    itemIcon->MakePacket( 6, 1 );
    itemIcon->SetPos( x, yb + 51.0f );
    itemIcon->MakePacket( 7, 1 );
    x += 8.0f;
    SetFontColor( font, ccGetParamColor( atr->thunder, ato->thunder ) );
    font->SetPos( x, yb );
    font->MakeSignedNum( 3, atr->thunder / 10 );
    SetFontColor( font, ccGetParamColor( atr->dark, ato->dark ) );
    font->SetPos( x, yb + 17.0f );
    font->MakeSignedNum( 3, atr->dark / 10 );
    SetFontColor( font, ccGetParamColor( tor->spirit, too->spirit ) );
    font->SetPos( x, yb + 34.0f );
    font->MakeSignedNum( 3, tor->spirit / 10 );
    SetFontColor( font, ccGetParamColor( tor->body, too->body ) );
    font->SetPos( x, yb + 51.0f );
    font->MakeSignedNum( 3, tor->body / 10 );
}

/*
================
ccMenuCtrl::SkillDisp
================
*/
void ccMenuCtrl::SkillDisp( float x, float y, short *sklist )
{
    char str[177];
    int kn;
    int ski;
    int i;

    x += 10.0f;
    strcpy( str, statusMenuStr[2] );
    settingKanji[2]->Extract( str );
    SetSpriteColor( settingKanji[2], 17 );
    settingKanji[2]->SetAlpha( kanjiAlpha );
    settingKanji[2]->SetClm( 16, 0, 0, 1 );
    settingKanji[2]->SetPos( x, y );
    settingKanji[2]->MakePacket( 0, 1 );
    y += 18.0f;
    kn = 0;
    ski = 3;
    settingKanji[3]->SetClm( 16, 0, 0, 1 );
    settingKanji[4]->SetClm( 16, 0, 0, 1 );
    str[0] = 0;
    for ( i = 0; i < 20; i++ )
    {
        if ( sklist[i * 2] >= 0 )
        {
            ccKanjiStrcat( str, ccGetSkillParam( sklist[i * 2] )->name, 16 );
            SetSpriteColor( settingKanji[ski], sklist[i * 2 + 1] );
            settingKanji[ski]->SetAlpha( kanjiAlpha );
            settingKanji[ski]->SetPos( x + ( ski - 3 ) * 126, y + ( kn % 8 ) * 17 );
            settingKanji[ski]->MakePacket( kn, 1 );
            kn++;
            if ( kn >= 8 )
            {
                settingKanji[ski]->Extract( str );
                str[0] = 0;
                kn = 0;
                ski++;
            }
            if ( ski >= 5 )
            {
                break;
            }
        }
    }
    if ( kn )
    {
        settingKanji[ski]->Extract( str );
    }
}

/*
================
ccMenuCtrl::BeffDisp
================
*/
void ccMenuCtrl::BeffDisp( float x, float y, ccCondition *cono, ccCondition *con )
{
    ccBattleEffect bef;
    ccBattleEffect *befp;
    ccBattleEffect befo;
    ccBattleEffect *befop;

    befp = 0;
    befop = 0;
    if ( cono )
    {
        befop = &befo;
        befo.drainHP = cono->drainHP;
        befo.drainSP = cono->drainSP;
        befo.critical = cono->critical;
        befo.dying = cono->dying;
        befo.invincible = cono->invincible;
    }
    if ( con )
    {
        befp = &bef;
        bef.drainHP = con->drainHP;
        bef.drainSP = con->drainSP;
        bef.critical = con->critical;
        bef.dying = con->dying;
        bef.invincible = con->invincible;
    }
    BeffDisp( x, y, befop, befp );
}

/*
================
ccMenuCtrl::BeffDisp
================
*/
void ccMenuCtrl::BeffDisp( float x, float y, ccBattleEffect *cono,
                           ccBattleEffect *con )
{
    int col;
    int kn;
    char str[177];
    x += 10.0f;
    strcpy( str, statusMenuStr[3] );
    SetSpriteColor( settingKanji[5], 17 );
    settingKanji[5]->SetAlpha( kanjiAlpha );
    settingKanji[5]->SetClm( 16, 0, 0, 1 );
    settingKanji[5]->SetPos( x, y );
    settingKanji[5]->MakePacket( 0, 1 );
    y += 18.0f;
    settingKanji[5]->SetClm( 16, 0, 0, 1 );
    kn = 0;
    if ( ( con && con->drainHP ) || cono->drainHP )
    {
        ccKanjiStrcat( str, ccKanjiStrSeparate( statusBeffStr[0], 3 ), 16 );
        if ( cono->drainHP )
        {
            if ( !con || con->drainHP )
            {
                col = 7;
            }
            else
            {
                col = 23;
            }
        }
        else
        {
            col = 20;
        }
        SetSpriteColor( settingKanji[5], col );
        settingKanji[5]->SetAlpha( kanjiAlpha );
        settingKanji[5]->SetPos( x + kn / 3 * 126, y + kn % 3 * 17 );
        settingKanji[5]->MakePacket( kn + 1, 1 );
        kn++;
    }
    if ( ( con && con->drainSP ) || cono->drainSP )
    {
        ccKanjiStrcat( str, ccKanjiStrSeparate( statusBeffStr[1], 3 ), 16 );
        if ( cono->drainSP )
        {
            if ( !con || con->drainSP )
            {
                col = 7;
            }
            else
            {
                col = 23;
            }
        }
        else
        {
            col = 20;
        }
        SetSpriteColor( settingKanji[5], col );
        settingKanji[5]->SetAlpha( kanjiAlpha );
        settingKanji[5]->SetPos( x + kn / 3 * 126, y + kn % 3 * 17 );
        settingKanji[5]->MakePacket( kn + 1, 1 );
        kn++;
    }
    if ( ( con && con->critical ) || cono->critical )
    {
        ccKanjiStrcat( str, ccKanjiStrSeparate( statusBeffStr[2], 3 ), 16 );
        if ( cono->critical )
        {
            if ( !con || con->critical )
            {
                col = 7;
            }
            else
            {
                col = 23;
            }
        }
        else
        {
            col = 20;
        }
        SetSpriteColor( settingKanji[5], col );
        settingKanji[5]->SetAlpha( kanjiAlpha );
        settingKanji[5]->SetPos( x + kn / 3 * 126, y + kn % 3 * 17 );
        settingKanji[5]->MakePacket( kn + 1, 1 );
        kn++;
    }
    if ( ( con && con->dying ) || cono->dying )
    {
        ccKanjiStrcat( str, ccKanjiStrSeparate( statusBeffStr[3], 3 ), 16 );
        if ( cono->dying )
        {
            if ( !con || con->dying )
            {
                col = 7;
            }
            else
            {
                col = 23;
            }
        }
        else
        {
            col = 20;
        }
        SetSpriteColor( settingKanji[5], col );
        settingKanji[5]->SetAlpha( kanjiAlpha );
        settingKanji[5]->SetPos( x + kn / 3 * 126, y + kn % 3 * 17 );
        settingKanji[5]->MakePacket( kn + 1, 1 );
        kn++;
    }
    if ( ( con && con->invincible ) || cono->invincible )
    {
        ccKanjiStrcat( str, ccKanjiStrSeparate( statusBeffStr[4], 3 ), 16 );
        if ( cono->invincible )
        {
            if ( !con || con->invincible )
            {
                col = 7;
            }
            else
            {
                col = 23;
            }
        }
        else
        {
            col = 20;
        }
        SetSpriteColor( settingKanji[5], col );
        settingKanji[5]->SetAlpha( kanjiAlpha );
        settingKanji[5]->SetPos( x + kn / 3 * 126, y + kn % 3 * 17 );
        settingKanji[5]->MakePacket( kn + 1, 1 );
        kn++;
    }
    settingKanji[5]->Extract( str );
}

/*
================
ccMenuCtrl::StillOff
================
*/
void ccMenuCtrl::StillOff()
{
    still = 0;
    fontOnFlip();
    menuLayer->OnFlipExcept();
}

/*
================
ccMenuCtrl::StillOn
================
*/
void ccMenuCtrl::StillOn()
{
    still = 1;
    fontOffFlip();
    menuLayer->OffFlipExcept();
    DecFlipFlag( menuNoiz->noizLayer );
    DecFlipFlag( &ccSys->stillLayer );
    DecFlipFlag( game->layer );
}

/*
================
ccMenuCtrl::OpenMenu
================
*/
void ccMenuCtrl::OpenMenu( int t )
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuList[menu].prev = -1;
    menuStatus = 1;
    panelStatus = 3;
    proccess = 0;
    waitCount = 0;
    reverseHead = 0;
    exceptionDisp = 0;
    if ( mode == 0 && still == 0 )
    {
        ccSleepAllThread();
        StillOn();
    }
    if ( t != 75 && t != 78 && t != 80 && t != 83 && t != 84 && t != 85 )
    {
        ccSeOn( 16 );
    }
    menuWindow->InitCursol( 0 );
    menuWindowPr->InitCursol( 0 );
}

/*
================
ccMenuCtrl::OpenMenuNWD
================
*/
void ccMenuCtrl::OpenMenuNWD( int t )
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuList[menu].prev = -1;
    panelStatus = 3;
    proccess = 0;
    waitCount = 0;
    reverseHead = 0;
    exceptionDisp = 0;
    if ( mode == 0 && still == 0 )
    {
        ccSleepAllThread();
        StillOn();
    }
    menuWindow->InitCursol( 0 );
    menuWindowPr->InitCursol( 0 );
}

/*
================
ccMenuCtrl::CloseMenu
================
*/
void ccMenuCtrl::CloseMenu()
{
    menuNext = -1;
    menuStatus = 3;
    bgStatus = 3;
    if ( still == 1 )
    {
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        StillOff();
    }
    else
    {
        Disp();
        ccBreathThread( 1 );
    }
    firstTime = 0;
}

/*
================
ccMenuCtrl::CloseMenuDisp
================
*/
void ccMenuCtrl::CloseMenuDisp()
{
    menuStatus = 3;
    bgStatus = 3;
    panelStatus = 1;
    panelAlpha = -24;
    if ( still == 1 )
    {
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        StillOff();
    }
    else
    {
        Disp();
        ccBreathThread( 1 );
    }
}

/*
================
ccMenuCtrl::ChangeMenu
================
*/
void ccMenuCtrl::ChangeMenu()
{
    int ev;

    menuNext = ccGetMenuData( &menuList[menu] );
    ev = -1;
    switch ( menuNext )
    {
    case 10:
        ev = 14;
        break;
    }
    if ( eventMng->CheckOperate( ev, 0 ) )
    {
        if ( menuNext != -1 )
        {
            menuList[menuNext].prev = menu;
            proccess = 0;
            waitCount = 0;
        }
        menuStatus = 3;
        firstTime = 0;
    }
    else
    {
        CloseMenu();
    }
    menuWindow->InitCursol( 1 );
    menuWindowPr->InitCursol( 1 );
}

/*
================
ccMenuCtrl::ChangeMenu
================
*/
void ccMenuCtrl::ChangeMenu( int m )
{
    menuNext = m;
    menuList[menuNext].prev = menu;
    proccess = 0;
    waitCount = 0;
    menuStatus = 3;
    firstTime = 0;
    menuWindow->InitCursol( 1 );
    menuWindowPr->InitCursol( 1 );
}

/*
================
ccMenuCtrl::CheckMenuType
================
*/
int ccMenuCtrl::CheckMenuType()
{
    if ( menu != menuNext )
    {
        return 'X';
    }
    return menu;
}

/*
================
ccMenuCtrl::Select
================
*/
int ccMenuCtrl::Select( int pn, int lim, int af )
{
    ccMenuList *ml;
    int ret;
    int msn;
    int mpn;

    ml = &menuList[menu];
    ret = 0;
    msn = ml->select;
    mpn = ml->page;
    if ( ml->y > 0 )
    {
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            ml->select = msn - 1;
            if ( ml->select < 0 )
            {
                if ( lim & 2 )
                {
                    ml->select = 0;
                }
                else
                {
                    ml->select = ml->y - 1;
                    ret = 1;
                    ccSeOn( 17 );
                }
            }
            else
            {
                ret = 1;
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            ml->select = msn + 1;
            if ( ml->select >= ml->y )
            {
                if ( lim & 2 )
                {
                    ml->select = ml->y - 1;
                }
                else
                {
                    ml->select = 0;
                    ret = 1;
                    ccSeOn( 17 );
                }
            }
            else
            {
                ret = 1;
                ccSeOn( 17 );
            }
        }
    }
    if ( ml->select >= ml->y )
    {
        ml->select = ml->y - 1;
    }
    if ( ml->select < 0 )
    {
        ml->select = 0;
    }
    if ( af && msn != ml->select )
    {
        ccRestartMsgFade( ccMsg );
    }
    if ( pn < 2 )
    {
        return ret;
    }
    if ( ccSys->pad[0].repeat & ( PAD_LEFT | PAD_L1 ) )
    {
        ml->page--;
        if ( ml->page < 0 )
        {
            if ( lim & 1 )
            {
                ml->page = 0;
            }
            else
            {
                ml->page = pn - 1;
                kanjiAlpha = -24;
                ret |= 2;
                ccSeOn( 17 );
            }
        }
        else
        {
            kanjiAlpha = -24;
            ret |= 2;
            ccSeOn( 17 );
        }
    }
    else if ( ccSys->pad[0].repeat & ( PAD_RIGHT | PAD_R1 ) )
    {
        ml->page++;
        if ( ml->page >= pn )
        {
            if ( lim & 1 )
            {
                ml->page = pn - 1;
            }
            else
            {
                ml->page = 0;
                kanjiAlpha = -24;
                ret |= 2;
                ccSeOn( 17 );
            }
        }
        else
        {
            kanjiAlpha = -24;
            ret |= 2;
            ccSeOn( 17 );
        }
    }
    if ( af && mpn != ml->page )
    {
        ccRestartMsgFade( ccMsg );
    }
    return ret;
}

/*
================
ccMenuCtrl::SelectScr
================
*/
int ccMenuCtrl::SelectScr( int pn, int lim, int ofs )
{
    int sel;
    ccMenuList *ml;
    int ret;
    int msn;
    int mpn;

    ml = &menuList[menu];
    ret = 0;
    msn = ml->select;
    mpn = ml->page;
    if ( ccSys->pad[0].repeat & PAD_UP )
    {
        ret = 1;
        ml->select = msn - 1;
        ccSeOn( 17 );
    }
    else if ( ccSys->pad[0].repeat & PAD_DOWN )
    {
        ret = 1;
        ml->select = msn + 1;
        ccSeOn( 17 );
    }
    if ( ml->select < 0 )
    {
        if ( lim & 2 )
        {
            ml->select = 0;
        }
        else
        {
            ml->select = ml->my - 1;
        }
    }
    else if ( ml->select >= ml->my )
    {
        if ( lim & 2 )
        {
            ml->select = ml->my - 1;
        }
        else
        {
            ml->select = 0;
        }
    }
    sel = ml->select - ofs;
    if ( sel < 0 )
    {
        sel = 0;
    }
    if ( sel < ml->dy )
    {
        ml->dy = sel;
    }
    else if ( sel >= ml->dy + ml->y )
    {
        ml->dy = sel - ( ml->y - 1 );
    }
    if ( msn != ml->select )
    {
        ccRestartMsgFade( ccMsg );
    }
    if ( pn < 2 )
    {
        return ret;
    }
    if ( ccSys->pad[0].repeat & ( PAD_LEFT | PAD_L1 ) )
    {
        ret |= 2;
        ml->page--;
        ccSeOn( 17 );
    }
    else if ( ccSys->pad[0].repeat & ( PAD_RIGHT | PAD_R1 ) )
    {
        ret |= 2;
        ml->page++;
        ccSeOn( 17 );
    }
    if ( ml->page < 0 )
    {
        if ( lim & 1 )
        {
            ml->page = 0;
        }
        else
        {
            ml->page = pn - 1;
        }
    }
    else if ( ml->page >= pn )
    {
        if ( lim & 1 )
        {
            ml->page = pn - 1;
        }
        else
        {
            ml->page = 0;
        }
    }
    if ( mpn != ml->page )
    {
        ccRestartMsgFade( ccMsg );
    }
    return ret;
}

/*
================
ccMenuCtrl::SelectXY
================
*/
int ccMenuCtrl::SelectXY( int x0, int x1, int y0, int y1, int lim, int xs, int ys )
{
    ccMenuList *ml;
    int ret;

    ml = &menuList[menu];
    ret = 0;
    if ( ccSys->pad[0].repeat & PAD_DOWN )
    {
        ret = 1;
        ccSeOn( 17 );
        ml->sy += ys;
        if ( y1 < ml->sy )
        {
            if ( lim & 2 )
            {
                ml->sy = y1;
            }
            else
            {
                ml->sy = y0;
            }
        }
    }
    else if ( ccSys->pad[0].repeat & PAD_UP )
    {
        ret = 1;
        ccSeOn( 17 );
        ml->sy -= ys;
        if ( ml->sy < y0 )
        {
            if ( lim & 2 )
            {
                ml->sy = y0;
            }
            else
            {
                ml->sy = y1;
            }
        }
    }
    if ( ccSys->pad[0].repeat & PAD_RIGHT )
    {
        ret |= 2;
        ccSeOn( 17 );
        ml->sx += xs;
        if ( x1 < ml->sx )
        {
            if ( lim & 1 )
            {
                ml->sx = x1;
            }
            else
            {
                ml->sx = x0;
            }
        }
    }
    else if ( ccSys->pad[0].repeat & PAD_LEFT )
    {
        ret |= 2;
        ccSeOn( 17 );
        ml->sx -= xs;
        if ( ml->sx < x0 )
        {
            if ( lim & 1 )
            {
                ml->sx = x0;
            }
            else
            {
                ml->sx = x1;
            }
        }
    }
    return ret;
}

/*
================
ccMenuCtrl::SetMenuFace
================
*/
void ccMenuCtrl::SetMenuFace( int code )
{
    char **strC;
    int num;

    num = ccPartyManager.CheckMemberID( code );
    if ( num != -1 )
    {
        strC = ccCheckMenuFaceName( code );
        if ( strC )
        {
            menuFace[num]->SetTex( strC[0], strC[1], 1 );
        }
    }
}

/*
================
ccMenuCtrl::SetMerchantCamera
================
*/
void ccMenuCtrl::SetMerchantCamera()
{
    struct S
    {
        float pos[4];
        float view[4];
        float dirc[4];
        float m[4][4];
    };
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    changeCamera( 3 );
    if ( cmndTarget->base->type & 0x8000000 )
    {
        cameraSetView( breederCamView[game->server - 1], camID );
        cameraSetPos( breederCamPos[game->server - 1], camID );
        cameraGetRot( s->dirc, camID );
        cameraSetRot( s->dirc, camID );
    }
    else
    {
        sceVu0CopyVector( s->view, cmndTarget->pos );
        s->view[2] += 100.0f;
        cameraSetView( s->view, camID );
        sceVu0CopyVector( s->dirc, cmndTarget->dirc );
        s->dirc[1] -= 0.1308997f;
        s->dirc[2] -= 1.3707963f;
        if ( s->dirc[2] < -PI )
        {
            s->dirc[2] += 2 * PI;
        }
        else if ( s->dirc[2] > PI )
        {
            s->dirc[2] -= 2 * PI;
        }
        s->pos[0] = 500.0f;
        s->pos[1] = 0.0f;
        s->pos[2] = 0.0f;
        s->pos[3] = 1.0f;
        sceVu0UnitMatrix( s->m );
        sceVu0RotMatrixX( s->m, s->m, s->dirc[0] );
        sceVu0RotMatrixY( s->m, s->m, s->dirc[1] );
        sceVu0RotMatrixZ( s->m, s->m, s->dirc[2] );
        sceVu0ApplyMatrix( s->pos, s->m, s->pos );
        sceVu0AddVector( s->pos, s->pos, s->view );
        cameraSetPos( s->pos, camID );
        cameraGetRot( s->dirc, camID );
        cameraSetRot( s->dirc, camID );
    }
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccMenuCtrl::SetFountainCamera
================
*/
void ccMenuCtrl::SetFountainCamera()
{
    struct S
    {
        float pos[4];
        float view[4];
        float dirc[4];
        float m[4][4];
    };
    float dirc;
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    changeCamera( 3 );
    sceVu0CopyVector( s->view, cmndTargetPrev->pos );
    s->view[2] += 100.0f;
    if ( s->view[2] < 0.0f )
    {
        s->view[2] = 0.0f;
    }
    else if ( s->view[2] > 800.0f )
    {
        s->view[2] = 800.0f;
    }
    sceVu0CopyVector( s->pos, plw.pw->pos );
    s->pos[2] += 100.0f;
    ccVu0ClearVector( s->dirc );
    s->dirc[0] = 240.0f;
    dirc = atan2f( s->pos[1] - s->view[1], s->pos[0] - s->view[0] ) -
           0.20943952f;
    if ( dirc < -PI )
    {
        dirc += 2 * PI;
    }
    sceVu0UnitMatrix( s->m );
    sceVu0RotMatrixZ( s->m, s->m, dirc );
    sceVu0ApplyMatrix( s->dirc, s->m, s->dirc );
    sceVu0AddVector( s->pos, s->pos, s->dirc );
    cameraSetView( s->view, camID );
    cameraSetPos( s->pos, camID );
    cameraGetRot( s->dirc, camID );
    cameraSetRot( s->dirc, camID );
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccMenuCtrl::SetProtect
================
*/
void ccMenuCtrl::SetProtect( int pn, ccChar *c )
{
    int i;

    if ( c->condition.dead == 0 )
    {
        for ( i = 0; i < 12; i++ )
        {
            if ( protectCnt[i] == 0 )
            {
                protectCnt[i] = 60;
                protect[i] = pn;
                protectChar[i] = c;
                break;
            }
        }
    }
}

/*
================
ccMenuCtrl::SetSkillList
================
*/
void ccMenuCtrl::SetSkillList( int sid, int ca, short *sklist, int flag )
{
    ccMenuList *ml;
    int sel;
    int de;
    int sn;
    ccSkillParam *skp;
    short *sl;

    sl = ccGetSkillTable( saveData, sid );
    sn = 0;
    if ( ca == 5 )
    {
        for ( int i = 0; i < 20; i++ )
        {
            sklist[i] = -1;
            if ( sl[i] >= 2 && sl[i] < 6 )
            {
                sn++;
            }
        }
        if ( sn )
        {
            de = saveData->drainEvolution;
            sn = 0;
            sklist[sn++] = 2;
            if ( de >= 9 )
            {
                sklist[sn++] = 3;
            }
            if ( de >= 10 )
            {
                sklist[2] = 4;
                sn++;
            }
            if ( de >= 11 )
            {
                sklist[3] = 5;
                sn++;
            }
        }
    }
    else
    {
        for ( int i = 0; i < 20; i++ )
        {
            sklist[i] = -1;
            if ( sl[i] >= 0 )
            {
                skp = ccGetSkillParam( sl[i] );
                switch ( ca )
                {
                case 0:
                    if ( skp->type & 1 )
                    {
                        sklist[sn++] = sl[i];
                    }
                    break;
                case 1:
                    if ( ( skp->type & 2 ) && !( skp->type & 0x10000 )
                         && !( skp->type & 0x20000 )
                         && !( skp->type & 0x40000 )
                         && ( sl[i] < 2 || sl[i] > 5 ) )
                    {
                        sklist[sn++] = sl[i];
                    }
                    break;
                case 2:
                    if ( ( skp->type & 0x40000 )
                         || ( sl[i] >= 178 && sl[i] < 181 ) )
                    {
                        sklist[sn++] = sl[i];
                    }
                    break;
                case 3:
                    if ( ( skp->type & 0x10000 )
                         && ( sl[i] < 178 || sl[i] > 180 ) )
                    {
                        sklist[sn++] = sl[i];
                    }
                    break;
                case 4:
                    if ( skp->type & 0x20000 )
                    {
                        sklist[sn++] = sl[i];
                    }
                    break;
                }
            }
        }
    }
    if ( flag )
    {
        ml = &menuList[menu];
        ml->my = sn;
        if ( ml->my <= 0 )
        {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if ( ml->my - ml->y < ml->dy )
        {
            ml->dy = ml->my - ml->y;
            if ( ml->dy < 0 )
            {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if ( ml->select > ml->my - 1 )
        {
            ml->select = ml->my - 1;
        }
        else if ( ml->select < 0 )
        {
            ml->select = 0;
        }
    }
}

/*
================
ccMenuCtrl::SetItemList
================
*/
void ccMenuCtrl::SetItemList( int sid, int ca, ccItemList *itlist, int flag )
{
    ccMenuList *ml;
    int sel;
    int in;
    int i;
    ccItemList *il;
    int caTbl[5] = { -1, 11, 12, 14, -2 };

    il = saveData->GetItemList( sid );
    in = 0;
    ca = caTbl[ca];
    for ( i = 0; i < 40; i++ )
    {
        ccSetItemData( &itlist[i], -1, -1, 0 );
        if ( ca == -1 )
        {
            if ( il[i].category == 10 || il[i].category == 13 )
            {
                itlist[in] = il[i];
                in++;
            }
        }
        else if ( ca == -2 )
        {
            if ( il[i].category >= 0 && il[i].category < 10 )
            {
                itlist[in] = il[i];
                in++;
            }
        }
        else if ( ca == il[i].category )
        {
                itlist[in] = il[i];
                in++;
        }
    }
    if ( flag )
    {
        ml = &menuList[menu];
        ml->my = in;
        if ( ml->my <= 0 )
        {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if ( ml->my - ml->y < ml->dy )
        {
            ml->dy = ml->my - ml->y;
            if ( ml->dy < 0 )
            {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if ( ml->select > ml->my - 1 )
        {
            ml->select = ml->my - 1;
        }
        else if ( ml->select < 0 )
        {
            ml->select = 0;
        }
    }
}

/*
================
ccMenuCtrl::SetImportantItemList
================
*/
void ccMenuCtrl::SetImportantItemList( int ca, ccItemList *itlist, int flag )
{
    ccMenuList *ml;
    int sel;
    int in;
    int i;
    char *il;

    il = saveData->impItemList;
    in = 0;
    for ( i = 0; i < 291; i++ )
    {
        ccSetItemData( &itlist[i], -1, -1, 0 );
        if ( il[i] > 0 )
        {
            switch ( ca )
            {
            case 0:
                if ( ( i >= 42 && i <= 73 ) || i >= 281 )
                {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            case 1:
                if ( i >= 26 && i < 42 )
                {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            case 2:
                if ( i >= 0 && i < 26 )
                {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            case 3:
                if ( i >= 273 && i < 281 )
                {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            }
        }
    }
    if ( flag )
    {
        ml = &menuList[menu];
        ml->my = in;
        if ( ml->my <= 0 )
        {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if ( ml->my - ml->y < ml->dy )
        {
            ml->dy = ml->my - ml->y;
            if ( ml->dy < 0 )
            {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if ( ml->select > ml->my - 1 )
        {
            ml->select = ml->my - 1;
        }
        else if ( ml->select < 0 )
        {
            ml->select = 0;
        }
    }
}

/*
================
ccMenuCtrl::SetPlItemList
================
*/
void ccMenuCtrl::SetPlItemList( int ca, ccItemList *itlist, int flag )
{
    ccMenuList *ml;
    int sel;
    int in;
    int i;
    ccItemList *il;
    int caTbl[5] = { -1, 11, 12, 14, -2 };

    il = saveData->plItemList;
    in = 0;
    ca = caTbl[ca];
    for ( i = 0; i < 99; i++ )
    {
        ccSetItemData( &itlist[i], -1, -1, 0 );
        if ( ca == -1 )
        {
            if ( il[i].category == 10 || il[i].category == 13 )
            {
                itlist[in] = il[i];
                in++;
            }
        }
        else if ( ca == -2 )
        {
            if ( il[i].category >= 0 && il[i].category < 10 )
            {
                itlist[in] = il[i];
                in++;
            }
        }
        else if ( ca == il[i].category )
        {
                itlist[in] = il[i];
                in++;
        }
    }
    if ( flag )
    {
        ml = &menuList[menu];
        ml->my = in;
        if ( ml->my <= 0 )
        {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if ( ml->my - ml->y < ml->dy )
        {
            ml->dy = ml->my - ml->y;
            if ( ml->dy < 0 )
            {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if ( ml->select > ml->my - 1 )
        {
            ml->select = ml->my - 1;
        }
        else if ( ml->select < 0 )
        {
            ml->select = 0;
        }
    }
}

/*
================
ccMenuCtrl::AddSpcItem
================
*/
int ccMenuCtrl::AddSpcItem( ccChar *spc, int ca, int id, int num, int tf )
{
    ccEquipment *eq;
    int elv;
    int numo;
    int cao;
    int ido;
    int i;
    int sid;
    int ret;

    ret = 0;
    sid = spc->base->id;
    if ( ca == 12 )
    {
        for ( i = 0; i < num; i++ )
        {
            ccUseItemRequest( spc, spc, ( ca << 16 ) | ( id & 0xffff ), 0 );
        }
        return 2;
    }
    ido = cao = -1;
    numo = 1;
    if ( ca < 10 )
    {
        elv = -1;
        if ( ca < 6 )
        {
            switch ( ( (ccSpcParam *)spc->personality )->job )
            {
            case 0:
                if ( ca == 0 )
                {
                    elv = 0;
                }
                break;
            case 1:
                if ( ca == 1 )
                {
                    elv = 0;
                }
                break;
            case 2:
                if ( ca == 2 )
                {
                    elv = 0;
                }
                break;
            case 3:
                if ( ca == 3 )
                {
                    elv = 0;
                }
                break;
            case 4:
                if ( ca == 4 )
                {
                    elv = 0;
                }
                break;
            case 5:
                if ( ca == 5 )
                {
                    elv = 0;
                }
                break;
            }
        }
        else
        {
            switch ( ( (ccSpcParam *)spc->personality )->job )
            {
            case 0:
                elv = 2;
                break;
            case 1:
            case 2:
            case 3:
                elv = 3;
                break;
            case 4:
                elv = 2;
                break;
            case 5:
                elv = numo;
                break;
            }
        }
        if ( elv >= ccGetEquipParam( ca, id )->level )
        {
            eq = &( (ccSpcParam *)spc->personality )->equipment;
            switch ( ca )
            {
            case 6:
                ido = eq->head;
                break;
            case 7:
                ido = eq->body;
                break;
            case 8:
                ido = eq->arm;
                break;
            case 9:
                ido = eq->leg;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                ido = eq->weapon;
                break;
            }
            cao = ca;
            elv = ccGetItemPrice( ca, id );
            if ( ccGetItemPrice( ca, ido ) < elv )
            {
                ret = 1;
                saveData->ChangeEquipment( sid, ca, id );
                spc->CalcReal( 1 );
                if ( tf )
                {
                    tscb = ccStartThread( (void (*)( void * ))ccThEquipMenu,
                                          34, 2048 );
                    tscb->SetParam( 0, 1 );
                    tscb->SetParam( 1, ca );
                    tscb->SetParam( 2, ccSpcManager.CheckSpc( sid ) );
                    tscb->SetParam( 3, id );
                    if ( tscb )
                    {
                        while ( tscb->GetParam( 0 ) )
                        {
                            Disp();
                            ccBreathThread( 1 );
                        }
                        ccDeleteThread( tscb );
                    }
                }
                num--;
                if ( num <= 0 )
                {
                    ca = -1;
                    id = -1;
                }
            }
            else
            {
                ido = cao = -1;
            }
        }
    }
    if ( ca >= 0 && id >= 0 )
    {
        AddSpcItemSub( spc, ca, id, num );
    }
    if ( cao >= 0 && ido >= 0 )
    {
        AddSpcItemSub( spc, cao, ido, numo );
    }
    return ret;
}

/*
================
ccMenuCtrl::AddSpcItemSub
================
*/
#ifdef NON_MATCHING // 00527d80 AddSpcItemSub__10ccMenuCtrlFP6ccChariii OPEN: 123 of 210 words, size/frame: pr and vpr sit in each other's saved register, and the second clamp builds its constants in other registers; lines: retail writes each clamp and its store on the lines of a setter call
void ccMenuCtrl::AddSpcItemSub( ccChar *spc, int ca, int id, int num )
{
    int i;
    int vpr;
    int vpn;
    int vp;
    ccItemList *il;
    int in;
    int pr;
    int sid;

    sid = spc->base->id;
    pr = ccGetItemPrice( ca, id );
    in = saveData->GetItemNum( sid, ca, id );
    if ( in && in + num >= 100 )
    {
        if ( !game->area )
        {
            vpn = in + num - 99;
            pr = ccGetGold( spc ) + pr * vpn / 2;
            if ( pr > 9999999 )
            {
                pr = 9999999;
            }
            ccSetGoldLimit( spc, pr );
        }
    }
    else if ( saveData->GetItemSlot( sid ) < 0
              && saveData->GetItemNum( sid, ca, id ) <= 0 )
    {
        il = saveData->GetItemList( sid );
        vpr = pr;
        if ( spc->base->id == 1 && ca == 14 && id == 10 )
        {
            vpr = 9999999;
        }
        vpn = -1;
        for ( i = 0; i < 40; i++, il++ )
        {
            if ( il->category == 10 && il->id >= 0 && il->id < 6 )
            {
                continue;
            }
            if ( spc->base->id == 1 && il->category == 14 && il->id == 10 )
            {
                continue;
            }
            vp = ccGetItemPrice( il->category, il->id );
            if ( vp <= vpr )
            {
                vpr = vp;
                vpn = i;
            }
        }
        if ( vpn < 0 )
        {
            vpr = pr;
            vpn = num;
            num = 0;
        }
        else
        {
            il = &saveData->GetItemList( sid )[vpn];
            vpn = il->num;
            saveData->DelItem( sid, il->category, il->id, vpn );
        }
        if ( !game->area )
        {
            pr = ccGetGold( spc ) + vpr * vpn / 2;
            if ( pr >= 10000000 )
            {
                pr = 9999999;
            }
            ccSetGoldLimit( spc, pr );
        }
    }
    saveData->AddItem( sid, ca, id, num );
}
#endif

inline void ccMenuCtrl::ChangeStatus( int n )
{
    if ( n == 88 )
    {
        if ( menuStatus == 0 )
        {
            menu = menuNext;
            if ( menu != -1 )
            {
                menuStatus = 1;
                reverseHead = 0;
            }
            else
            {
                if ( !forbid || forbidChatExcept )
                {
                    panelStatus = 1;
                }
                cmndTargetFix = 0;
            }
        }
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
    }
}

/*
================
ccThMenu
================
*/
void ccThMenu( void *data )
{
    int n;
    ccPlayer *pl;
    ccTscb *tsmMenu;

    tsmMenu = (ccTscb *)data;
    tsmMenu->SetName( "MENU" );
    tsmMenu->mask |= 2;
    ccMenu = new ccMenuCtrl;
    tsmMenu->SetDelete( ccThMenuDelete, ccMenu );
    tsmMenu->SetDeleteI( ccThMenuDeleteInstant, ccMenu );
    do
    {
        tsmMenu->Breath( 1 );
        pl = (ccPlayer *)ccPartyManager.memberChar[0];
    } while ( !pl );
    while ( 1 )
    {
        tsmMenu->Breath( 1 );
        n = ccMenu->openReqNum;
        if ( n >= 0 )
        {
            if ( n & 0x1000 )
            {
                ccMenu->OpenMenuNWD( n & 0xfff );
            }
            else
            {
                ccMenu->OpenMenu( n );
            }
        }
        n = ccMenu->GetMenu();
        ccMenu->ChangeStatus( n );
        switch ( ccMenu->GetMenu() )
        {
        case -1:
        case 88:
            break;
        case 0:
        case 1:
        case 2:
            ccMenu->SystemMenu();
            break;
        case 3:
            ccMenu->ChatMenu();
            break;
        case 4:
            ccMenu->SkillMenu();
            break;
        case 5:
            ccMenu->ItemMenu();
            break;
        case 6:
            ccMenu->ImportantItemMenu();
            break;
        case 7:
            ccMenu->ThrowItemMenu();
            break;
        case 31:
            ccMenu->ItemStatusMenu();
            break;
        case 8:
            ccMenu->StatusMenu();
            break;
        case 9:
            ccMenu->PartyMenu();
            break;
        case 10:
            ccMenu->GateoutMenu();
            break;
        case 11:
            ccMenu->LogoutMenu();
            break;
        case 12:
            ccMenu->SystemMenu();
            break;
        case 13:
            ccMenu->ControllerMenu();
            break;
        case 14:
            ccMenu->VibrationMenu();
            break;
        case 15:
            ccMenu->ScreenMenu();
            break;
        case 16:
            ccMenu->SoundMenu();
            break;
        case 17:
            ccMenu->ResetMenu();
            break;
        case 18:
            ccMenu->DataDrainDemoMenu();
            break;
        case 19:
            ccMenu->VoiceMenu();
            break;
        case 20:
            ccMenu->StrwinMenu();
            break;
        case 21:
            ccMenu->SpcMenu();
            break;
        case 22:
            ccMenu->PcMenu();
            break;
        case 23:
            ccMenu->NpcMenu();
            break;
        case 24:
            ccMenu->VenderMenu();
            break;
        case 25:
            ccMenu->RecorderMenu();
            break;
        case 26:
            ccMenu->FairyshopMenu();
            break;
        case 27:
            ccMenu->BreederMenu();
            break;
        case 28:
            ccMenu->GateMenu();
            break;
        case 29:
            ccMenu->GetItemMenu();
            break;
        case 30:
            ccMenu->ReplaceItemMenu();
            break;
        case 32:
            ccMenu->ItemBoxMenu();
            break;
        case 33:
            ccMenu->TrapBoxMenu();
            break;
        case 34:
            ccMenu->ItemObjMenu();
            break;
        case 35:
            ccMenu->TrapObjMenu();
            break;
        case 36:
            ccMenu->SymbolMenu();
            break;
        case 37:
            ccMenu->VirusMenu();
            break;
        case 38:
            ccMenu->ItemIdolMenu();
            break;
        case 39:
            ccMenu->TimeIdolMenu();
            break;
        case 40:
            ccMenu->FountainMenu();
            break;
        case 41:
            ccMenu->FountainMenu2();
            break;
        case 42:
            ccMenu->FountainMenu3();
            break;
        case 43:
            ccMenu->FoodMenu();
            break;
        case 44:
            ccMenu->NorainuMenu();
            break;
        case 45:
            ccMenu->OtonainuMenu();
            break;
        case 46:
            ccMenu->InuMenu();
            break;
        case 47:
            ccMenu->TalkMenu();
            break;
        case 48:
            ccMenu->TradeMenu();
            break;
        case 49:
            ccMenu->TradeSubMenu();
            break;
        case 50:
            ccMenu->PresentMenu();
            break;
        case 51:
            ccMenu->SellMenu();
            break;
        case 52:
            ccMenu->BuyMenu();
            break;
        case 53:
            ccMenu->RecordMenu();
            break;
        case 54:
            ccMenu->ItemDepositMenu();
            break;
        case 55:
            ccMenu->ItemDrawMenu();
            break;
        case 56:
            ccMenu->BreedingMenu();
            break;
        case 57:
            ccMenu->GtRandomMenu();
            break;
        case 58:
            ccMenu->GtNewMenu();
            break;
        case 59:
            ccMenu->GtListMenu();
            break;
        case 60:
            ccMenu->GtRecordMenu();
            break;
        case 61:
            ccMenu->GtTownMenu();
            break;
        case 62:
            ccMenu->GtHackMenu();
            break;
        case 63:
            ccMenu->EquipmentMenu();
            break;
        case 64:
            ccMenu->EquipStatusMenu();
            break;
        case 65:
            ccMenu->TargetMenu();
            break;
        case 66:
            ccMenu->DataDrainMenu();
            break;
        case 67:
            ccMenu->DataDrainSubMenu();
            break;
        case 74:
            ccMenu->StreamMenu();
            break;
        case 68:
            ccMenu->PartyInMenu();
            break;
        case 69:
            ccMenu->PartyOutMenu();
            break;
        case 70:
            ccMenu->PartyDisbandMenu();
            break;
        case 71:
            ccMenu->ChatMenu1();
            break;
        case 72:
            ccMenu->ChatMenu2();
            break;
        case 73:
            ccMenu->ChatMenu3();
            break;
        case 75:
            ccMenu->PersonalMenuT();
            break;
        case 76:
            ccMenu->PartyMenuT();
            break;
        case 77:
            ccMenu->PartyInMenuT();
            break;
        case 78:
            ccMenu->GateMenuT();
            break;
        case 79:
            ccMenu->GtNewMenuT();
            break;
        case 80:
            ccMenu->PersonalMenuTS();
            break;
        case 81:
            ccMenu->SkillMenuT();
            break;
        case 82:
            ccMenu->TargetMenuT();
            break;
        case 83:
            ccMenu->ChatMenuT();
            break;
        case 84:
            ccMenu->ItemBoxMenuT();
        case 85:
            ccMenu->ItemBoxMenuT();
            break;
        case 86:
            ccMenu->TransFieldMenu();
            break;
        case 87:
            ccMenu->AreaInfoMenu();
            break;
        }
        ccMenu->Disp();
    }
}

/*
================
ccMenuCtrl::SystemMenu
================
*/
void ccMenuCtrl::SystemMenu()
{
    ccMsgData m;
    char *str;
    int sel;
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ExtractChoices();
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        bgStatus = 1;
        switch ( menu )
        {
        case 2:
            if ( worldman->GetDungeonType() == 8
                 || worldman->GetDungeonType() == 9 )
            {
                if ( game->inBattle || !eventMng->CheckOperate( 14, 1 ) )
                {
                    reverseHead |= 0x80;
                }
            }
            break;
        case 1:
            if ( game->inBattle || !eventMng->CheckOperate( 14, 1 ) )
            {
                reverseHead |= 0x80;
            }
            break;
        }
        if ( menu != 12 && plw.pw->condition.dead )
        {
            reverseHead |= 7;
        }
        if ( ml->select >= ml->y )
        {
            ml->select = ml->y - 1;
        }
        if ( ml->select < 0 )
        {
            ml->select = 0;
        }
        proccess++;
        break;
    case 1:
        Select( 0, 0, 1 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            if ( menuList[menu].prev == -1 )
            {
                CloseMenu();
            }
            else
            {
                ReturnMenu();
            }
        }
        else if ( i == saveData->assignPADok )
        {
            if ( menu != 12 )
            {
                if ( ( ml->select == 0 || ml->select == 1
                       || ml->select == 2 )
                     && plw.pw->condition.dead )
                {
                    menuStatus = 3;
                    proccess++;
                }
                else
                {
                    ChangeMenu();
                    if ( ml->select == 5 )
                    {
                        firstTime = 1;
                        equipSpcNum = 0;
                    }
                }
            }
            else
            {
                ChangeMenu();
            }
        }
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            ccOpenHelp( deadInfo, 0 );
            proccess++;
        }
        break;
    case 3:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if ( waitCount++ > 10 )
        {
            menuStatus = 1;
            proccess = 1;
        }
        break;
    }
    if ( proccess < 2 )
    {
        sel = ml->select;
        str = 0;
        switch ( menu )
        {
        case 0:
            if ( sel >= 7 )
            {
                sel = 8;
            }
            str = personalMenuHelp[sel];
            break;
        case 1:
            if ( sel == 6 )
            {
                sel = 9;
            }
            else if ( sel >= 7 )
            {
                sel = 7;
            }
            str = personalMenuHelp[sel];
            break;
        case 2:
            if ( sel >= 6 )
            {
                sel = 9;
            }
            str = personalMenuHelp[sel];
            break;
        case 12:
            if ( sel < 0 )
            {
                sel = 0;
            }
            else if ( sel > 7 )
            {
                sel = 7;
            }
            str = optionMenuHelp[sel];
            break;
        }
        if ( str )
        {
            m.emode = 256;
            m.str[0] = 0;
            m.str[1] = ccKanjiStrSeparate( str, 0 );
            m.str[2] = ccKanjiStrSeparate( str, 1 );
            m.str[3] = ccKanjiStrSeparate( str, 2 );
            ccMsg->DispMsg( &m, 0 );
        }
    }
}

// the order each row of the town chat's list gives
static int townChatAct[2] = { 9, 12 };
// the tactic each row of the battle chat's order list sets
static int btInChatAct[12] = { 0, 16, 17, 18, 15, 13, 14, 19, 7, 8, 9, 10 };

// invented name: sets the party's battle tactic (retail loads the whole word
// of the row's)
static inline void ccSetTactics( ccSaveData *save, int n )
{
    save->tactics = n;
}

// invented name: the party's size (retail keeps the whole word)
static inline int ccGetPartyNum()
{
    return ccPartyManager.num;
}

// invented name: a party character's saved parameters, from its personality
static inline ccSpcParam *ccGetPersonalParam( ccSpcChar *c )
{
    return (ccSpcParam *)c->personality;
}

/*
================
ccMenuCtrl::ChatMenu
================
*/
void ccMenuCtrl::ChatMenu()
{
    ccMenuList *ml;
    char str[64];
    ccMsgData m;
    char *strH;
    ccSpcChar *cmnd;
    int i;

    ml = &menuList[menu];
    cmnd = 0;
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        bgStatus = 1;
        if ( ( ml->y = ccGetPartyNum() ) < 2 )
        {
            menuStatus = 3;
            ml->disp = 4;
            ccOpenHelp( ccKanjiStrSeparate( partyMenuWarn[1], 0 ),
                        ccKanjiStrSeparate( partyMenuWarn[1], 1 ) );
            proccess = 50;
            break;
        }
        if ( game->area == 0 )
        {
            menuStatus = 1;
            ml->disp = 9;
            ml->pageNum = 2;
            ml->x = 12;
            ml->y = 2;
            ml->my = 2;
            if ( ml->select > ml->my - 1 )
            {
                ml->select = ml->my - 1;
            }
            if ( ml->page > ml->pageNum - 1 )
            {
                ml->page = ml->pageNum - 1;
            }
            ml->dy = 0;
            exceptionDisp = 1;
            proccess = 10;
        }
        else
        {
            menuStatus = 1;
            ml->disp = 9;
            ml->pageNum = 3;
            ml->x = 12;
            if ( game->GetArea() != 2 ||
                 ( game->GetArea() == 2 &&
                   ( worldman->GetDungeonType() == 8 ||
                     worldman->GetDungeonType() == 9 ) ) ||
                 game->GetInBattle() || !eventMng->CheckOperate( 14, 1 ) )
            {
                ml->my = ml->y = 7;
            }
            else
            {
                ml->my = ml->y = 8;
            }
            if ( ml->select > ml->my - 1 )
            {
                ml->select = ml->my - 1;
            }
            if ( ml->page > ml->pageNum - 1 )
            {
                ml->page = ml->pageNum - 1;
            }
            exceptionDisp = 2;
            proccess = 20;
        }
        if ( firstTime )
        {
            for ( i = 1; i < 3; i++ )
            {
                chatEquipStatus[i - 1] = -1;
                cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( cmnd )
                {
                    chatEquip[i - 1] = ccGetPersonalParam( cmnd )->equipment;
                }
            }
        }
        break;
    case 10:
    {
        i = ml->page;

        Select( 2, 0, 1 );
        if ( i != ml->page )
        {
            kanjiAlpha = -24;
        }
        switch ( ml->page )
        {
        case 0:
            ml->my = ml->y;
            break;
        case 1:
            if ( ccGetPartyNum() < 3 )
            {
                ml->my = 1;
            }
            else
            {
                ml->my = 2;
            }
            if ( ml->select >= ml->my )
            {
                ml->select = ml->my - 1;
            }
            break;
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            for ( i = 1; i < 3; i++ )
            {
                if ( chatEquipStatus[i - 1] >= 0 )
                {
                    cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                    if ( cmnd )
                    {
                        if ( chatEquipStatus[i - 1] == 0 )
                        {
                            ccEquipment *eq = &ccGetPersonalParam( cmnd )->equipment;

                            if ( chatEquip[i - 1].weapon != eq->weapon ||
                                 chatEquip[i - 1].head != eq->head ||
                                 chatEquip[i - 1].body != eq->body ||
                                 chatEquip[i - 1].arm != eq->arm ||
                                 chatEquip[i - 1].leg != eq->leg )
                            {
                                cmnd->ChangeEquipReport( chatEquipStatus[i - 1] );
                            }
                        }
                        else
                        {
                            cmnd->ChangeEquipReport( chatEquipStatus[i - 1] );
                        }
                    }
                }
            }
            CloseMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            switch ( ml->page )
            {
            case 0:
                for ( i = 1; i < 3; i++ )
                {
                    cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                    if ( cmnd )
                    {
                        cmnd->RequestChatCmd( townChatAct[ml->select], 0, 0 );
                    }
                }
                ccChat->OpenChat(
                    plw.pw,
                    ccKanjiStrSeparate( chatMenuStr, ml->select + 16 ) );
                CloseMenu();
                break;
            case 1:
            {
                int y = 0;

                for ( i = 1; i < 3; i++ )
                {
                    cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                    if ( cmnd )
                    {
                        if ( y == ml->select )
                        {
                            chatMember = ml->select;
                            menuList[71].select = 0;
                            ChangeMenu( 71 );
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
            }
        }
        break;
    }
    case 20:
    {
        i = ml->page;

        SelectScr( 3, 0, 0 );
        if ( i != ml->page )
        {
            kanjiAlpha = -24;
        }
        switch ( ml->page )
        {
        case 0:
            ml->my = ml->y;
            break;
        case 1:
            ml->my = 4;
            if ( ml->select >= ml->my )
            {
                ml->select = ml->my - 1;
            }
            break;
        case 2:
            if ( ccGetPartyNum() < 3 )
            {
                ml->my = 1;
            }
            else
            {
                ml->my = 2;
            }
            if ( ml->select >= ml->my )
            {
                ml->select = ml->my - 1;
            }
            break;
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            for ( i = 1; i < 3; i++ )
            {
                if ( chatEquipStatus[i - 1] >= 0 )
                {
                    cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                    if ( cmnd )
                    {
                        if ( chatEquipStatus[i - 1] == 0 )
                        {
                            ccEquipment *eq = &ccGetPersonalParam( cmnd )->equipment;

                            if ( chatEquip[i - 1].weapon != eq->weapon ||
                                 chatEquip[i - 1].head != eq->head ||
                                 chatEquip[i - 1].body != eq->body ||
                                 chatEquip[i - 1].arm != eq->arm ||
                                 chatEquip[i - 1].leg != eq->leg )
                            {
                                cmnd->ChangeEquipReport( chatEquipStatus[i - 1] );
                            }
                        }
                        else
                        {
                            cmnd->ChangeEquipReport( chatEquipStatus[i - 1] );
                        }
                    }
                }
            }
            CloseMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            switch ( ml->page )
            {
            case 0:
                for ( i = 1; i < 3; i++ )
                {
                    cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                    if ( cmnd )
                    {
                        cmnd->RequestChatCmd( btInChatAct[ml->select], 0, 0 );
                    }
                }
                strcpy( str, ccKanjiStrSeparate( chatActionStr[0], 5 ) );
                strcat( str,
                        ccKanjiStrSeparate( chatMenuStr, ml->select ) );
                ccChat->OpenChat( plw.pw, str );
                CloseMenu();
                break;
            case 1:
                if ( ml->select < 4 )
                {
                    for ( i = 1; i < 3; i++ )
                    {
                        cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                        if ( cmnd )
                        {
                            cmnd->RequestChatCmd( btInChatAct[8 + ml->select], 0, 0 );
                        }
                    }
                    strcpy( str,
                            ccKanjiStrSeparate( chatActionStr[0], 5 ) );
                    strcat( str, ccKanjiStrSeparate( chatMenuStr,
                                                     ml->select + 8 ) );
                    strcat( str,
                            ccKanjiStrSeparate( chatActionStr[0], 6 ) );
                    ccChat->OpenChat( plw.pw, str );
                    ccSetTactics( saveData, btInChatAct[8 + ml->select] );
                    CloseMenu();
                }
                break;
            case 2:
            {
                int y = 0;

                for ( i = 1; i < 3; i++ )
                {
                    cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
                    if ( cmnd )
                    {
                        if ( y == ml->select )
                        {
                            chatMember = ml->select;
                            menuList[71].select = 0;
                            ChangeMenu( 71 );
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
            }
        }
        break;
    }
    case 50:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            CloseMenu();
        }
        break;
    }
    if ( proccess < 50 )
    {
        i = 0;
        switch ( exceptionDisp )
        {
        case 1:
            switch ( ml->page )
            {
            case 0:
                i = ml->select + 14;
                break;
            case 1:
                i = 16;
                break;
            }
            break;
        case 2:
            switch ( ml->page )
            {
            case 0:
                i = ml->select;
                break;
            case 1:
                i = ml->select + 8;
                break;
            case 2:
                i = 16;
                break;
            }
            break;
        }
        strH = chatMenuHelp[i];
        m.emode = 256;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( strH, 0 );
        m.str[2] = ccKanjiStrSeparate( strH, 1 );
        m.str[3] = ccKanjiStrSeparate( strH, 2 );
        ccMsg->DispMsg( &m, 0 );
    }
}

// invented name: the party's battle tactic (retail loads it before the row's)
static inline int ccGetTactics()
{
    return saveData->tactics;
}

/*
================
ccMenuCtrl::ChatMenuDisp
================
*/
void ccMenuCtrl::ChatMenuDisp()
{
    ccChar *cmnd;
    int mn;
    int y;
    char str[177];
    ccMenuList *ml;
    int i;
    ml = &menuList[menu];
    y = 0;
    i = 0;
    if ( kanjiAlpha <= 0 )
    {
        return;
    }
    switch ( exceptionDisp )
    {
    case 1:
        menuKanji->Extract(
            ccKanjiStrSeparate( chatMenuTag, ml->page + 1 ) );
        switch ( ml->page )
        {
        case 0:
            for ( i = 0; i < 2; i++ )
            {
                if ( reverseHead & ( 1 << i ) )
                {
                    SetSpriteColor( settingKanji[i], 0 );
                }
                else
                {
                    SetSpriteColor( settingKanji[i], 7 );
                }
                settingKanji[i]->SetAlpha( kanjiAlpha );
                settingKanji[i]->SetPos( 53.0f, i * 20 + 112 );
                settingKanji[i]->Disp(
                    ccKanjiStrSeparate( chatMenuStr, i + 16 ), -1, 1.0f,
                    1.0f );
                settingKanjiSend[i] = 0;
            }
            break;
        case 1:
            for ( i = 1; i < 3; i++ )
            {
                cmnd = ccPartyManager.memberChar[i];
                if ( cmnd )
                {
                    str[0] = 0;
                    ccKanjiStrcat( str, cmnd->base->name, 16 );
                    settingKanji[y]->Extract( str );
                    if ( reverseHead & ( 1 << y ) )
                    {
                        SetSpriteColor( settingKanji[y], 0 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[y], 7 );
                    }
                    settingKanji[y]->SetAlpha( kanjiAlpha );
                    settingKanji[y]->SetClm( 16, 0, 0, 1 );
                    settingKanji[y]->SetPos( 53.0f, y * 20 + 112 );
                    settingKanji[y]->MakePacket( 0, 1 );
                    y++;
                }
            }
            break;
        }
        break;
    case 2:
        menuKanji->Extract( ccKanjiStrSeparate( chatMenuTag, ml->page ) );
        switch ( ml->page )
        {
        case 0:
            mn = 8;
            if ( game->GetArea() != 2 ||
                 ( game->GetArea() == 2 &&
                   ( worldman->GetDungeonType() == 8 ||
                     worldman->GetDungeonType() == 9 ) ) ||
                 game->GetInBattle() ||
                 !eventMng->CheckOperate( 14, 1 ) )
            {
                mn = 7;
            }
            for ( i = 0; i < mn; i++ )
            {
                if ( reverseHead & ( 1 << i ) )
                {
                    SetSpriteColor( settingKanji[y], 0 );
                }
                else
                {
                    SetSpriteColor( settingKanji[y], 7 );
                }
                settingKanji[y]->SetAlpha( kanjiAlpha );
                settingKanji[y]->SetPos( 53.0f, y * 20 + 112 );
                settingKanji[y]->Disp(
                    ccKanjiStrSeparate( chatMenuStr, i ), -1, 1.0f, 1.0f );
                settingKanjiSend[y] = 0;
                y++;
            }
            break;
        case 1:
            for ( i = 8; i < 12; i++ )
            {
                if ( reverseHead & ( 1 << i ) )
                {
                    SetSpriteColor( settingKanji[y], 0 );
                }
                else if ( btInChatAct[i] == ccGetTactics() )
                {
                    SetSpriteColor( settingKanji[y], 6 );
                }
                else
                {
                    SetSpriteColor( settingKanji[y], 7 );
                }
                settingKanji[y]->SetAlpha( kanjiAlpha );
                settingKanji[y]->SetPos( 53.0f, y * 20 + 112 );
                settingKanji[y]->Disp(
                    ccKanjiStrSeparate( chatMenuStr, i ), -1, 1.0f, 1.0f );
                settingKanjiSend[y] = 0;
                y++;
            }
            break;
        case 2:
            for ( i = 1; i < 3; i++ )
            {
                cmnd = ccPartyManager.memberChar[i];
                if ( cmnd )
                {
                    str[0] = 0;
                    ccKanjiStrcat( str, cmnd->base->name, 16 );
                    settingKanji[y]->Extract( str );
                    if ( reverseHead & ( 1 << y ) )
                    {
                        SetSpriteColor( settingKanji[y], 0 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[y], 7 );
                    }
                    settingKanji[y]->SetAlpha( kanjiAlpha );
                    settingKanji[y]->SetClm( 16, 0, 0, 1 );
                    settingKanji[y]->SetPos( 53.0f, y * 20 + 112 );
                    settingKanji[y]->MakePacket( 0, 1 );
                    y++;
                }
            }
            break;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ChatMenu1
================
*/
void ccMenuCtrl::ChatMenu1()
{
    ccMenuList *ml;
    char str[64];
    ccMsgData m;
    char *strc;
    int y;
    int pn;
    int i;
    ccSpcChar *cmnd;

    ml = &menuList[menu];
    cmnd = 0;
    y = 0;
    pn = -1;
    for ( i = 1; i < 3; i++ )
    {
        cmnd = (ccSpcChar *)ccPartyManager.memberChar[i];
        if ( cmnd )
        {
            if ( y == chatMember )
            {
                pn = i - 1;
                break;
            }
            y++;
        }
    }
    switch ( proccess )
    {
    case 0:
        if ( !cmnd )
        {
            ReturnMenu();
            break;
        }
        ml->disp = 7;
        menuStatus = 1;
        str[0] = 0;
        if ( game->area == 0 )
        {
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 18 ), 16 );
            ml->y = 1;
            if ( cmnd->CheckChangeEquip() )
            {
                reverseHead |= 1;
            }
        }
        else if ( game->GetInBattle() )
        {
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 13 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 18 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 1 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 12 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 14 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 15 ), 16 );
            ml->y = 6;
            if ( cmnd->condition.dead )
            {
                reverseHead |= 13;
            }
            if ( cmnd->CheckChangeEquip() )
            {
                reverseHead |= 2;
            }
        }
        else
        {
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 13 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 18 ), 16 );
            ccKanjiStrcat( str, ccKanjiStrSeparate( chatMenuStr, 1 ), 16 );
            ml->y = 3;
            if ( cmnd->condition.dead )
            {
                reverseHead |= 5;
            }
            if ( cmnd->CheckChangeEquip() )
            {
                reverseHead |= 2;
            }
        }
        menuKanji->Extract( str );
        if ( ml->select >= ml->y )
        {
            ml->select = ml->y - 1;
        }
        if ( ml->select < 0 )
        {
            ml->select = 0;
        }
        proccess++;
        break;
    case 1:
    {
        Select( 0, 0, 1 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( game->area == 0 )
            {
                if ( ml->select == 0 )
                {
                    int chk = cmnd->CheckChangeEquip();

                    if ( pn >= 0 )
                    {
                        chatEquipStatus[pn] = chk;
                    }
                    if ( chk == 7 )
                    {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess = 10;
                        break;
                    }
                    if ( chk )
                    {
                        menuStatus = 3;
                        waitCount = 2;
                        proccess = 10;
                        break;
                    }
                }
            }
            else if ( game->GetInBattle() )
            {
                if ( ml->select == 0 || ml->select == 2 || ml->select == 3 )
                {
                    if ( cmnd->condition.dead )
                    {
                        menuStatus = 3;
                        waitCount = 0;
                        proccess = 10;
                        break;
                    }
                }
                else if ( ml->select == 1 )
                {
                    int chk = cmnd->CheckChangeEquip();

                    if ( pn >= 0 )
                    {
                        chatEquipStatus[pn] = chk;
                    }
                    if ( chk == 7 )
                    {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess = 10;
                        break;
                    }
                    if ( chk )
                    {
                        menuStatus = 3;
                        waitCount = 2;
                        proccess = 10;
                        break;
                    }
                }
            }
            else
            {
                if ( ml->select == 0 || ml->select == 2 )
                {
                    if ( cmnd->condition.dead )
                    {
                        menuStatus = 3;
                        waitCount = 0;
                        proccess = 10;
                        break;
                    }
                }
                else if ( ml->select == 1 )
                {
                    int chk = cmnd->CheckChangeEquip();

                    if ( pn >= 0 )
                    {
                        chatEquipStatus[pn] = chk;
                    }
                    if ( chk == 7 )
                    {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess = 10;
                        break;
                    }
                    if ( chk )
                    {
                        menuStatus = 3;
                        waitCount = 2;
                        proccess = 10;
                        break;
                    }
                }
            }
            if ( game->area == 0 )
            {
                chatAction = 20;
            }
            else if ( game->GetInBattle() )
            {
                switch ( ml->select )
                {
                case 0:
                    chatAction = 5;
                    break;
                case 1:
                    chatAction = 20;
                    break;
                case 2:
                    chatAction = 16;
                    break;
                case 3:
                    chatAction = 11;
                    break;
                case 4:
                    chatAction = 3;
                    break;
                case 5:
                    chatAction = 4;
                    break;
                }
            }
            else
            {
                switch ( ml->select )
                {
                case 0:
                    chatAction = 5;
                    break;
                case 1:
                    chatAction = 20;
                    break;
                case 2:
                    chatAction = 16;
                    break;
                }
            }
            chatSkill = -1;
            int y = 0;
            switch ( chatAction )
            {
            case 11:
                menuList[73].select = 0;
                menuList[73].dy = 0;
                ChangeMenu( 73 );
                break;
            case 16:
            {
                str[0] = 0;
                for ( i = 1; i < 3; i++ )
                {
                    ccChar *cmnd = ccGetPartyChar( i );
                    if ( cmnd )
                    {
                        if ( chatMember == y )
                        {
                            ((ccSpcChar *)cmnd)->RequestChatCmd( chatAction, 0, 0 );
                            strcat( str, cmnd->base->name );
                            break;
                        }
                        y++;
                    }
                }
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 0 ) );
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 9 ) );
                ccChat->OpenChat( plw.pw, str );
                CloseMenu();
                break;
            }
            case 3:
            {
                str[0] = 0;
                for ( i = 1; i < 3; i++ )
                {
                    ccChar *cmnd = ccGetPartyChar( i );
                    if ( cmnd )
                    {
                        if ( chatMember == y )
                        {
                            ((ccSpcChar *)cmnd)->RequestChatCmd( chatAction, 0, 0 );
                            strcat( str, cmnd->base->name );
                            break;
                        }
                        y++;
                    }
                }
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 0 ) );
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 7 ) );
                ccChat->OpenChat( plw.pw, str );
                CloseMenu();
                break;
            }
            case 4:
            {
                str[0] = 0;
                for ( i = 1; i < 3; i++ )
                {
                    ccChar *cmnd = ccGetPartyChar( i );
                    if ( cmnd )
                    {
                        if ( chatMember == y )
                        {
                            ((ccSpcChar *)cmnd)->RequestChatCmd( chatAction, 0, 0 );
                            strcat( str, cmnd->base->name );
                            break;
                        }
                        y++;
                    }
                }
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 0 ) );
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 8 ) );
                ccChat->OpenChat( plw.pw, str );
                CloseMenu();
                break;
            }
            case 5:
                menuList[72].select = 0;
                menuList[72].dy = 0;
                ChangeMenu( 72 );
                break;
            case 20:
            {
                for ( i = 1; i < 3; i++ )
                {
                    ccChar *cmnd = ccGetPartyChar( i );
                    if ( cmnd )
                    {
                        if ( chatMember == y )
                        {
                            equipSpcNum = cmnd->base->id;
                            ChangeMenu( 63 );
                            firstTime = 1;
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
            }
        }
        i = 0;
        if ( game->area == 0 )
        {
            i = 17;
        }
        else if ( game->GetInBattle() )
        {
            i += ml->select + 10;
            switch ( ml->select )
            {
            case 0:
                i = 13;
                break;
            case 1:
                i = 17;
                break;
            case 2:
                i = 18;
                break;
            case 3:
                i = 12;
                break;
            case 4:
                i = 10;
                break;
            case 5:
                i = 11;
                break;
            }
        }
        else
        {
            switch ( ml->select )
            {
            case 0:
                i = 13;
                break;
            case 1:
                i = 17;
                break;
            case 2:
                i = 18;
                break;
            }
        }
        strc = chatMenuHelp[i];
        m.emode = 256;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( strc, 0 );
        m.str[2] = ccKanjiStrSeparate( strc, 1 );
        m.str[3] = ccKanjiStrSeparate( strc, 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    }
    case 10:
        if ( menuStatus == 0 )
        {
            if ( waitCount == 0 )
            {
                ccOpenHelp( ccKanjiStrSeparate( deadInfo, 0 ), 0 );
            }
            else
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( chatMenuWarn[waitCount], 0 ),
                    ccKanjiStrSeparate( chatMenuWarn[waitCount], 1 ) );
            }
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 6 )
        {
            proccess = 0;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ChatMenu2
================
*/
void ccMenuCtrl::ChatMenu2()
{
    ccMenuList *ml;
    short sl[20];
    ccSkillParam *skp;
    ccMsgData m;
    int i;
    int x;
    short *sl0;
    ccChar *cmnd;
    int y;

    ml = &menuList[menu];
    y = 0;
    cmnd = 0;
    for ( i = 1; i < 3; i++ )
    {
        cmnd = ccPartyManager.memberChar[i];
        if ( cmnd )
        {
            if ( chatMember == y )
            {
                break;
            }
            y++;
        }
    }
    switch ( proccess )
    {
    case 0:
        if ( !cmnd )
        {
            ReturnMenu();
        }
        else
        {
            sl0 = ccGetSkillTable( saveData, cmnd->base->id );
            y = 0;
            for ( i = 0; i < 20; i++ )
            {
                if ( sl0[i] >= 0 )
                {
                    y++;
                }
            }
            if ( y <= 0 )
            {
                ccOpenHelp( chatMenuWarn[0], 0 );
                proccess = 11;
            }
            else
            {
                exceptionDisp = 1;
                ml->pageNum = 5;
                menuStatus = 1;
                bgStatus = 1;
                if ( ml->page >= ml->pageNum )
                {
                    ml->page = ml->pageNum - 1;
                }
                if ( ml->page < 0 )
                {
                    ml->page = 0;
                }
                SetSkillList( cmnd->base->id, ml->page, sl, 1 );
                proccess++;
            }
        }
        break;
    case 1:
    {
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = 0;
        }
        SetSkillList( cmnd->base->id, ml->page, sl, 1 );
        int i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ReturnMenu();
            break;
        }
        if ( i == saveData->assignPADok )
        {
            if ( sl[ml->select] >= 0 )
            {
                if ( ccGetSkillParam( sl[ml->select] )->cost > cmnd->GetSP() )
                {
                    menuStatus = 3;
                    waitCount = 1;
                    proccess = 10;
                }
                else
                {
                    chatSkill = sl[ml->select];
                    ChangeMenu( 73 );
                    break;
                }
            }
        }
        m.emode = 256;
        if ( sl[ml->select] >= 0 )
        {
            skp = ccGetSkillParam( sl[ml->select] );
            m.str[0] = skp->name;
            m.str[1] = ccKanjiStrSeparate( skp->str, 0 );
            m.str[2] = ccKanjiStrSeparate( skp->str, 1 );
            m.str[3] = ccKanjiStrSeparate( skp->str, 2 );
        }
        else
        {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }
        ccMsg->DispMsg( &m, 0 );
        break;
    }
    case 10:
        if ( menuStatus == 0 )
        {
            ccOpenHelp( ccKanjiStrSeparate( skillMenuHelp[waitCount], 0 ),
                        0 );
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 6 )
        {
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::ChatMenu3
================
*/
void ccMenuCtrl::ChatMenu3()
{
    ccMenuList *ml;
    char str[177];
    ccChar * clist[16];
    float pos[4];
    float pos0[4];
    float pos1[4];
    ccMsgData m;
    float dist;
    char *strc;
    // the debug info records it and nothing reads it
    ccChar *cmndt = 0;
    ccSkillParam *spm;
    ccCondition *con;
    ccChar *cmndc;
    ccChar *cmnd;
    int y;
    int i;
    ml = &menuList[menu];
    y = 0;
    cmnd = 0;
    for ( i = 1; i < 3; i++ )
    {
        cmnd = ccGetPartyChar( i );
        if ( cmnd )
        {
            if ( chatMember == y )
            {
                break;
            }
            y++;
        }
    }
    y = 0;
    for ( i = 0; i < 16; i++ )
    {
        clist[i] = 0;
    }
    if ( chatSkill >= 0 && ( ccGetSkillParam( chatSkill )->targetType & 3 ) )
    {
        for ( i = 0; i < 3; i++ )
        {
            if ( ( cmndc = ccGetPartyChar( i ) ) != 0 )
            {
                con = &cmndc->condition;
                if ( chatSkill == 180 )
                {
                    if ( con->dead == 0 || con->dead == 5 )
                    {
                        continue;
                    }
                }
                else if ( con->dead )
                {
                    continue;
                }
                clist[y] = cmndc;
                y++;
            }
        }
    }
    else
    {
        for ( cmndc = cmndSortRoot; cmndc; cmndc = cmndc->cmndSort )
        {
            if ( cmndc->cmndDist <= 2200.0f )
            {
                con = &cmndc->condition;
                if ( ( cmndc->base->type & 0xe0 ) && !con->dead )
                {
                    sceVu0CopyVector( pos, cmndc->pos );
                    if ( ccCheckCameraDeg( pos, 0x1400 ) )
                    {
                        clist[y] = cmndc;
                        y++;
                        if ( y >= 16 )
                        {
                            break;
                        }
                    }
                }
            }
        }
    }
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        ml->select = 0;
        ml->dy = 0;
        ml->my = y;
        ml->y = 0;
        if ( ml->my <= 0 )
        {
            ccOpenHelp( targetMenuWarn, 0 );
            proccess = 10;
            break;
        }
        if ( ml->my > 8 )
        {
            ml->y = 8;
        }
        else
        {
            ml->y = ml->my;
        }
        ml->disp = 6;
        menuStatus = 1;
        bgStatus = 3;
        proccess++;
    case 1:
        str[0] = 0;
        for ( i = 0; i < 16; i++ )
        {
            if ( ml->dy <= i )
            {
                ccKanjiStrcat( str, clist[i]->base->name, 16 );
            }
            if ( i - ml->dy >= ml->y - 1 )
            {
                break;
            }
        }
        menuKanji->Extract( str );
        SelectScr( 0, 0, 0 );
        ccChangeCmndTarget( clist[ml->select] );
        spm = ccGetSkillParam( chatSkill );
        if ( spm->type & 0x6000 )
        {
            sceVu0CopyVector( pos0, cmndTarget->posP );
            if ( cmndTarget->base->type & 6 )
            {
                cmndc = cmndPcRoot;
            }
            else if ( cmndTarget->base->type & 0xe0 )
            {
                cmndc = cmndEneRoot;
            }
            else
            {
                cmndc = cmndObjRoot;
            }
            i = 0;
            for ( ; cmndc; cmndc = ccNextCmnd( cmndc ) )
            {
                if ( cmndc != cmndTarget && !cmndc->condition.dead )
                {
                    sceVu0CopyVector( pos1, cmndc->posP );
                    sceVu0SubVector( pos1, pos1, pos0 );
                    pos1[2] = 0.0f;
                    pos1[3] = 1.0f;
                    dist = sqrtf( sceVu0InnerProduct( pos1, pos1 ) );
                    if ( dist <= spm->targetRange + cmndc->GetBaseParam()->width )
                    {
                        subTarget[i] = cmndc;
                        i++;
                        if ( i >= 16 )
                        {
                            break;
                        }
                    }
                }
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccChangeCmndTarget( 0 );
            bgStatus = 1;
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            str[0] = 0;
            if ( cmnd )
            {
                ( (ccSpcChar *)cmnd )->RequestChatCmd( chatAction,
                                                      clist[ml->select],
                                                      chatSkill );
                strcat( str, cmnd->base->name );
            }
            strcat( str, ccKanjiStrSeparate( chatActionStr[0], 0 ) );
            switch ( chatAction )
            {
            case 11:
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 1 ) );
                strcat( str, clist[ml->select]->base->name );
                strcat( str, ccKanjiStrSeparate( chatActionStr[0], 10 ) );
                ccChat->OpenChat( plw.pw, str );
                break;
            case 5:
                if ( clist[ml->select] != plw.pw )
                {
                    strcat( str, ccKanjiStrSeparate( chatActionStr[0], 4 ) );
                    strcat( str, ccGetSkillParam( chatSkill )->name );
                    strcat( str, ccKanjiStrSeparate( chatActionStr[0], 3 ) );
                    if ( clist[ml->select] == cmnd )
                    {
                        strcat( str,
                                ccKanjiStrSeparate( chatActionStr[0], 2 ) );
                    }
                    else
                    {
                        strcat( str, clist[ml->select]->base->name );
                    }
                    strcat( str, ccKanjiStrSeparate( chatActionStr[0], 10 ) );
                }
                else
                {
                    strcat( str, ccKanjiStrSeparate( chatActionStr[0], 4 ) );
                    strcat( str, ccGetSkillParam( chatSkill )->name );
                    strcat( str, ccKanjiStrSeparate( chatActionStr[0], 10 ) );
                }
                ccChat->OpenChat( plw.pw, str );
                break;
            }
            ccChangeCmndTarget( 0 );
            CloseMenu();
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    }
    if ( proccess == 1 )
    {
        y = 12;
        if ( chatSkill >= 0 )
        {
            y = 13;
        }
        strc = chatMenuHelp[y];
        m.emode = 256;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( strc, 0 );
        m.str[2] = ccKanjiStrSeparate( strc, 1 );
        m.str[3] = ccKanjiStrSeparate( strc, 2 );
        ccMsg->DispMsg( &m, 0 );
    }
}

/*
================
ccMenuCtrl::SkillMenu
================
*/
void ccMenuCtrl::SkillMenu()
{
    short sl[20];
    ccSkillParam *skp;
    ccMsgData m;
    int i;
    int x;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        exceptionDisp = 1;
        if ( !saveData->plcol )
        {
            ml->pageNum = 5;
        }
        else
        {
            ml->pageNum = 6;
            if ( ml->page == 5 )
            {
                drainStatus = 1;
            }
            else
            {
                drainStatus = 3;
            }
        }
        bgStatus = 1;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetSkillList( 0, ml->page, sl, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
            if ( ml->page == 5 )
            {
                drainStatus = 1;
            }
            else
            {
                drainStatus = 3;
            }
        }
        SetSkillList( 0, ml->page, sl, 1 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            drainStatus = 3;
            ReturnMenu();
            break;
        }
        if ( i == saveData->assignPADok )
        {
            if ( sl[ml->select] >= 0 )
            {
                if ( !game->area )
                {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 0;
                    proccess++;
                    break;
                }
                if ( ccGetSkillParam( sl[ml->select] )->cost
                     > plw.pw->GetSP() )
                {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 1;
                    proccess++;
                    break;
                }
                if ( ( sl[ml->select] == 2 || sl[ml->select] == 3
                       || sl[ml->select] == 4 || sl[ml->select] == 5 )
                     && ( !eventMng->CheckOperate( 17, 0 )
                          || saveData->eventStatus[40] ) )
                {
                    menuStatus = 3;
                    drainStatus = 3;
                    if ( volumeNum >= 4 )
                    {
                        waitCount = 3;
                    }
                    else
                    {
                        waitCount = 2;
                    }
                    proccess++;
                    break;
                }
                ChangeMenu( 65 );
                break;
            }
        }
        m.emode = 256;
        if ( sl[ml->select] >= 0 )
        {
            skp = ccGetSkillParam( sl[ml->select] );
            m.str[0] = skp->name;
            m.str[1] = ccKanjiStrSeparate( skp->str, 0 );
            m.str[2] = ccKanjiStrSeparate( skp->str, 1 );
            m.str[3] = ccKanjiStrSeparate( skp->str, 2 );
        }
        else
        {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }
        ccMsg->DispMsg( &m, 0 );
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            if ( waitCount == 2 )
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( skillMenuHelp[waitCount], 0 ),
                    ccKanjiStrSeparate( skillMenuHelp[waitCount], 1 ) );
            }
            else
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( skillMenuHelp[waitCount], 0 ), 0 );
            }
            proccess++;
        }
        break;
    case 3:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if ( waitCount++ > 6 )
        {
            if ( ml->page == 5 )
            {
                drainStatus = 1;
            }
            else
            {
                drainStatus = 3;
            }
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
    }
}

/*
================
ccMenuCtrl::SkillMenuDisp
================
*/
void ccMenuCtrl::SkillMenuDisp()
{
    int kn;
    int y;
    int x;
    short sl[20];
    char str[177];
    int ski;
    int df;
    ccChar *cmnd;
    ccMenuList *ml;
    ml = &menuList[menu];
    cmnd = 0;
    if ( menu == 72 )
    {
        int y = 0;

        for ( int i = 1; i < 3; i++ )
        {
            cmnd = ccPartyManager.memberChar[i];
            if ( cmnd )
            {
                if ( chatMember == y )
                {
                    break;
                }
                y++;
            }
        }
    }
    else
    {
        cmnd = plw.pw;
    }
    menuWindow->SetType( 1 );
    if ( exceptionDisp == 1 )
    {
        SetSpriteColor( menuWindow, 7 );
        SetSpriteColor( menuKanji, 7 );
        SetSpriteColor( settingKanji[0], 7 );
        SetFontColor( font, 7 );
    }
    else
    {
        SetSpriteColor( menuWindow, 0 );
        SetSpriteColor( menuKanji, 0 );
        SetSpriteColor( settingKanji[0], 0 );
        SetFontColor( font, 0 );
    }
    menuWindow->SetAlpha( alpha );
    menuKanji->SetAlpha( kanjiAlpha );
    settingKanji[0]->SetAlpha( kanjiAlpha );
    font->SetAlpha( kanjiAlpha );
    menuWindow->SetPos( 39.0f, 96.0f );
    menuWindow->DispSquareTag( ml->x, ml->y, ml->page, ml->pageNum, 8 );
    if ( ml->y < ml->my )
    {
        menuWindow->SetPos( 39.0f, 96.0f );
        menuWindow->DispScrollBar( ml->x, ml->y, ml->dy, ml->my );
    }
    menuWindow->SetPos( 55.0f, 64.0f );
    menuWindow->DispButton( 4 );
    SetSpritePosXF( menuWindow, ( ml->x + 2 ) * 14 + 23, 64.0f );
    menuWindow->DispButton( 6 );
    menuWindow->SetCenter( 0.0f, 0.0f );
    if ( kanjiAlpha > 0 )
    {
        menuKanji->SetClm( 16, 0, 0, 1 );
        SetSpritePosXF( menuKanji, ( ml->page + 2 ) * 14 + 39, 84.0f );
        menuKanji->MakePacket( 0, 1 );
        menuKanji->Extract( ccKanjiStrSeparate( skillMenuTag, ml->page ) );
    }
    x = ml->x;
    if ( ml->y < ml->my )
    {
        x--;
    }
    df = 3;
    if ( exceptionDisp == 2 )
    {
        df = 2;
    }
    menuWindow->DispSelectCursol( 39.0f, ( ml->select - ml->dy ) * 20 + 112,
                                  x, ml->select + ml->page * 20, alpha, df );
    SetSkillList( cmnd->base->id, ml->page, sl, 0 );
    if ( kanjiAlpha > 0 )
    {
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm( 16, 0, 0, 1 );
        settingKanji[1]->SetClm( 16, 0, 0, 1 );
        font->SetType( 1 );
        str[0] = 0;
        for ( int i = 0; i < 20; i++ )
        {
            if ( sl[i] >= 0 && ml->dy <= i )
            {
                ccKanjiStrcat( str, ccGetSkillParam( sl[i] )->name, 16 );
                if ( game->GetArea() == 0 ||
                     ccGetSkillParam( sl[i] )->cost > cmnd->GetSP() )
                {
                    reverseHead |= 1 << i;
                }
                else if ( ccCheckSkillUseful( sl[i] ) )
                {
                    reverseHead &= ~( 1 << i );
                }
                else
                {
                    reverseHead |= 1 << i;
                    if ( menu == 72 && sl[i] != 180 )
                    {
                        if ( game->GetInBattle() )
                        {
                            reverseHead &= ~( 1 << i );
                        }
                        else if ( ml->page != 0 && ml->page != 1 &&
                                  ml->page != 4 )
                        {
                            reverseHead &= ~( 1 << i );
                        }
                    }
                }
                if ( reverseHead & ( 1 << i ) )
                {
                    SetSpriteColor( settingKanji[ski], 0 );
                    SetFontColor( font, 0 );
                }
                else
                {
                    SetSpriteColor( settingKanji[ski], 7 );
                    SetFontColor( font, 7 );
                }
                settingKanji[ski]->SetAlpha( kanjiAlpha );
                font->SetAlpha( kanjiAlpha );
                y = ( ski * 8 + kn ) * 20 + 112;
                settingKanji[ski]->SetPos( 53.0f, y );
                settingKanji[ski]->MakePacket( kn, 1 );
                font->SetPos( 221.0f, y );
                font->MakeNum( 0, 3, ccGetSkillParam( sl[i] )->cost );
                kn++;
                if ( kn >= 8 )
                {
                    settingKanji[ski]->Extract( str );
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }
                if ( ski > 0 )
                {
                    break;
                }
            }
        }
        if ( kn )
        {
            settingKanji[ski]->Extract( str );
        }
    }
}

/*
================
ccMenuCtrl::ItemMenu
================
*/
void ccMenuCtrl::ItemMenu()
{
    char *strT;
    int in;
    int useful;
    int i;
    ccItemList *il;
    int x;
    ccItemList itlist[40];
    ccMsgData m;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                ReturnMenu();
                break;
            }
            if ( i == saveData->assignPADok )
            {
                useful = ccCheckItemUseful( il->category, il->id );
                if ( il->category >= 0 )
                {
                    if ( !useful )
                    {
                        menuStatus = 3;
                        waitCount = 0;
                        proccess++;
                        break;
                    }
                    if ( game->area == 0 && il->category != 12 &&
                         ( il->category != 15 || !useful ) )
                    {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess++;
                    }
                    else if ( useful == 2 )
                    {
                        menuStatus = 3;
                        if ( il->category == 13 && il->id == 1 )
                        {
                            if ( game->area != 2 )
                            {
                                waitCount = 3;
                                proccess++;
                            }
                            else if ( worldman->GetDungeonType() == 8 ||
                                      worldman->GetDungeonType() == 9 )
                            {
                                waitCount = 3;
                                proccess++;
                            }
                            else if ( game->inBattle )
                            {
                                waitCount = 5;
                                proccess++;
                            }
                            else if ( !eventMng->CheckOperate( 14, 1 ) )
                            {
                                waitCount = 4;
                                proccess++;
                            }
                            else
                            {
                                menuWindow->InitCursol( 1 );
                                menuWindowPr->InitCursol( 1 );
                                proccess = 10;
                            }
                        }
                        else
                        {
                            if ( il->category != 15 )
                            {
                                saveData->DelItem( 0, il->category, il->id,
                                                   1 );
                            }
                            ccUseItemRequest( plw.pw, plw.pw,
                                              ccGetItemCode( il ), 0 );
                            if ( !( il->category == 13 && il->id == 1 ) )
                            {
                                CloseMenu();
                            }
                        }
                        break;
                    }
                    else if ( useful == 1 )
                    {
                        ChangeMenu( 65 );
                        break;
                    }
                }
            }
            m.emode = 0x100;
            ccSetItemHelp( &m, il->category, il->id );
            ccMsg->DispMsg( &m, 0 );
        }
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            strT = ccKanjiStrSeparate( itemMenuHelp[waitCount], 1 );
            if ( *strT == 0 )
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( itemMenuHelp[waitCount], 0 ), 0 );
            }
            else
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( itemMenuHelp[waitCount], 0 ),
                    strT );
            }
            proccess++;
        }
        break;
    case 3:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if ( waitCount++ > 6 )
        {
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            ccOpenHelp( ccKanjiStrSeparate( itemMenuHelp[9], 0 ), 0 );
            exceptionDisp = 0;
            reverseHead = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 1;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 11:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess += 2;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess += 2;
            }
            else
            {
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 12:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            saveData->DelItem( 0, 13, 1, 1 );
            ccUseItemRequest( plw.pw, plw.pw, 0xd0001, 0 );
        }
        break;
    case 13:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    }
}

// invented name: ITEM_CODE of a list row's two parts
static inline int ccMakeItemCode( int category, int id )
{
    return ITEM_CODE( category, id );
}

/*
================
ccMenuCtrl::ItemMenuDisp
================
*/
void ccMenuCtrl::ItemMenuDisp()
{
    int ski;
    int y;
    int sid;
    ccChar *cmnd;
    int useful;
    ccItemList *il;
    int i;
    int my;
    ccItemList itlist[40];
    char str[177];
    float pos[4];
    int kn;
    int df;
    int n1;
    int n0;
    ccMenuList *ml;
    int rh;

    ml = &menuList[menu];
    cmnd = 0;
    if ( menu == 31 )
    {
        int y = 0;

        for ( int i = 0; i < 3; i++ )
        {
            cmnd = ccPartyManager.memberChar[i];
            if ( cmnd )
            {
                if ( y == temp[0] )
                {
                    break;
                }
                y++;
            }
        }
    }
    else
    {
        cmnd = plw.pw;
    }
    SetItemList( cmnd->base->id, ml->page, itlist, 0 );
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    {
        ccItemList *il;
        {
            int ins = 0;
            il = saveData->GetItemList( cmnd->base->id );

            for ( int i = 0; i < 40; i++ )
            {
                if ( il->category >= 0 && il->id >= 0 && il->num > 0 )
                {
                    ins++;
                }
                il++;
            }
            font->SetPos( 87.0f, 56.0f );
            font->MakeNum( 0, 2, ins );
            font->MakePacketStr( (char *)"/", 0 );
            font->MakeNum( 0, 2, 40 );
        }
        if ( cmnd == plw.pw )
        {
            {
                int in = 0;
                il = saveData->plItemList;

                for ( int i = 0; i < 99; i++ )
                {
                    if ( il->category >= 0 && il->id >= 0 && il->num > 0 )
                    {
                        in++;
                    }
                    il++;
                }
                font->SetPos( 159.0f, 56.0f );
                font->MakeNum( 0, 2, in );
                font->MakePacketStr( (char *)"/", 0 );
                font->MakeNum( 0, 2, 99 );
            }
        }
    }
    if ( exceptionDisp == 1 )
    {
        SetSpriteColor( menuWindow, 7 );
        SetSpriteColor( menuKanji, 7 );
        SetSpriteColor( settingKanji[0], 7 );
        SetSpriteColor( itemIcon, 7 );
        SetFontColor( font, 7 );
    }
    else
    {
        SetSpriteColor( menuWindow, 0 );
        SetSpriteColor( menuKanji, 0 );
        SetSpriteColor( settingKanji[0], 0 );
        SetSpriteColor( itemIcon, 0 );
        SetFontColor( font, 0 );
    }
    menuWindow->SetAlpha( alpha );
    menuKanji->SetAlpha( kanjiAlpha );
    settingKanji[0]->SetAlpha( kanjiAlpha );
    itemIcon->SetAlpha( kanjiAlpha );
    font->SetAlpha( kanjiAlpha );
    menuWindow->SetType( 1 );
    itemIcon->SetSource( 0, 288, 9 );
    itemIcon->SetSize( 14, 16 );
    menuWindow->SetPos( 39.0f, 96.0f );
    menuWindow->DispSquareTag( ml->x, ml->y, ml->page, ml->pageNum, 8 );
    if ( ml->y < ml->my )
    {
        menuWindow->SetPos( 39.0f, 96.0f );
        menuWindow->DispScrollBar( ml->x, ml->y, ml->dy, ml->my );
    }
    menuWindow->SetPos( 55.0f, 64.0f );
    menuWindow->DispButton( 4 );
    SetSpritePosXF( menuWindow, ( ml->x + 2 ) * 14 + 23, 64.0f );
    menuWindow->DispButton( 6 );
    menuWindow->SetCenter( 0.0f, 0.0f );
    if ( kanjiAlpha > 0 )
    {
        menuKanji->SetClm( 16, 0, 0, 1 );
        SetSpritePosXF( menuKanji, ( ml->page + 2 ) * 14 + 39, 84.0f );
        menuKanji->MakePacket( 0, 1 );
        menuKanji->Extract( ccKanjiStrSeparate( itemMenuTag, ml->page ) );
    }
    int x = ml->x;
    if ( ml->y < ml->my )
    {
        x--;
    }
    df = 3;
    if ( exceptionDisp == 2 )
    {
        df = 2;
    }
    menuWindow->DispSelectCursol( 39.0f, ( ml->select - ml->dy ) * 20 + 112,
                                  x, ml->select + ml->page * 256, alpha, df );
    if ( kanjiAlpha > 0 )
    {
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm( 16, 0, 0, 1 );
        settingKanji[1]->SetClm( 16, 0, 0, 1 );
        font->SetType( 1 );
        str[0] = 0;
        for ( i = 0; i < 40; i++ )
        {
            il = &itlist[i];
            if ( il->category < 0 )
            {
                continue;
            }
            if ( ml->dy > i )
            {
                continue;
            }
            {
                ccKanjiStrcat( str, ccGetItemName( il ), 16 );
                if ( menu == 5 )
                {
                    rh = 0;
                    useful = ccCheckItemUseful( il->category, il->id );
                    if ( !useful )
                    {
                        rh |= 1;
                    }
                    else if ( game->area == 0 && il->category != 12 &&
                              ( il->category != 15 || !useful ) )
                    {
                        rh |= 1;
                    }
                    else if ( useful == 2 )
                    {
                        rh &= ~1;
                        if ( il->category == 13 && il->id == 1 )
                        {
                            if ( game->area != 2 )
                            {
                                rh |= 1;
                            }
                            else if ( worldman->GetDungeonType() == 8 ||
                                      worldman->GetDungeonType() == 9 )
                            {
                                rh |= 1;
                            }
                            else if ( game->inBattle )
                            {
                                rh |= 1;
                            }
                            if ( !eventMng->CheckOperate( 14, 1 ) )
                            {
                                rh |= 1;
                            }
                        }
                    }
                    else if ( useful == 1 )
                    {
                        rh |= 1;
                        if ( il->category == 13 && il->id == 0 )
                        {
                            for ( ccChar *cmnd = cmndSortRoot; cmnd;
                                  cmnd = cmnd->cmndSort )
                            {
                                if ( cmnd->cmndDist <= 7000.0f &&
                                     ( cmnd->base->type & 0x28000 ) )
                                {
                                    sceVu0CopyVector( pos, cmnd->pos );
                                    if ( ccCheckCameraDeg( pos, 0x1400 ) )
                                    {
                                        rh &= ~1;
                                        break;
                                    }
                                }
                            }
                        }
                        else if ( il->category == 10 && il->id >= 18 )
                        {
                            rh &= ~1;
                        }
                        else
                        {
                            if ( ccCheckSkillUseful(
                                     ccGetItemParam(
                                         ccMakeItemCode( il->category, il->id ) )
                                         ->skillID ) )
                            {
                                rh &= ~1;
                            }
                        }
                    }
                    if ( rh & 1 )
                    {
                        SetSpriteColor( settingKanji[ski], 0 );
                        SetSpriteColor( itemIcon, 0 );
                        SetFontColor( font, 0 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[ski], 7 );
                        SetSpriteColor( itemIcon, 7 );
                        SetFontColor( font, 7 );
                    }
                    settingKanji[ski]->SetAlpha( kanjiAlpha );
                    itemIcon->SetAlpha( kanjiAlpha );
                    font->SetAlpha( kanjiAlpha );
                }
                else if ( menu == 55 || menu == 54 )
                {
                    if ( reverseHead & ( 1 << ( i - ml->dy ) ) )
                    {
                        if ( exceptionDisp == 1 )
                        {
                            SetSpriteColor( settingKanji[ski], 0 );
                            SetSpriteColor( itemIcon, 0 );
                            SetFontColor( font, 0 );
                        }
                        else
                        {
                            SetSpriteColor( settingKanji[ski], 8 );
                            SetSpriteColor( itemIcon, 8 );
                            SetFontColor( font, 8 );
                        }
                    }
                    else
                    {
                        if ( exceptionDisp == 1 )
                        {
                            SetSpriteColor( settingKanji[ski], 7 );
                            SetSpriteColor( itemIcon, 7 );
                            SetFontColor( font, 7 );
                        }
                        else
                        {
                            SetSpriteColor( settingKanji[ski], 0 );
                            SetSpriteColor( itemIcon, 0 );
                            SetFontColor( font, 0 );
                        }
                    }
                    settingKanji[ski]->SetAlpha( kanjiAlpha );
                    itemIcon->SetAlpha( kanjiAlpha );
                    font->SetAlpha( kanjiAlpha );
                }
                y = ( ski * 8 + kn ) * 20 + 112;
                itemIcon->SetPos( 51.0f, y - 2 );
                itemIcon->MakePacket( ccGetItemIcon( il->category, il->id ),
                                      1 );
                settingKanji[ski]->SetPos( 67.0f, y );
                settingKanji[ski]->MakePacket( kn, 1 );
                if ( menu == 51 )
                {
                    font->SetPos( 187.0f, y );
                    font->MakeNum(
                        0, 7, ccGetItemPrice( il->category, il->id ) / 2 );
                    font->MakePacketStr( (char *)"GP", 0 );
                }
                else
                {
                    font->SetPos( 235.0f, y );
                    font->MakeNum( 0, 2, il->num );
                }
                kn++;
                if ( kn >= 8 )
                {
                    settingKanji[ski]->Extract( str );
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }
                if ( ski > 0 )
                {
                    break;
                }
            }
        }
        if ( kn )
        {
            settingKanji[ski]->Extract( str );
        }
    }
}

/*
================
ccMenuCtrl::ImportantItemMenu
================
*/
void ccMenuCtrl::ImportantItemMenu()
{
    char *strT;
    int pn;
    int rn;
    int fn;
    int in;
    ccItemList *il;
    int useful;
    int x;
    int i;
    ccItemList itlist[291];
    ccMsgData m;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        exceptionDisp = 1;
        bgStatus = 1;
        if ( !saveData->plcol )
        {
            ml->pageNum = 2;
        }
        else if ( saveData->parodyFlag )
        {
            ml->pageNum = 3;
        }
        else
        {
            ml->pageNum = 4;
        }
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetImportantItemList( ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetImportantItemList( ml->page, itlist, 1 );
        il = &itlist[ml->select];
        x = ccPushButton();
        if ( x == saveData->assignPADcancel )
        {
            ReturnMenu();
            break;
        }
        if ( x == saveData->assignPADok )
        {
            useful = ccCheckItemUseful( il->category, il->id );
            if ( il->category >= 0 )
            {
                if ( !useful )
                {
                    menuStatus = 3;
                    waitCount = 0;
                    proccess = 10;
                    break;
                }
                if ( game->area == 0 && il->category != 12 &&
                     ( il->category != 15 || !useful ) )
                {
                    menuStatus = 3;
                    waitCount = 1;
                    proccess = 10;
                }
                else if ( useful == 2 )
                {
                    menuStatus = 3;
                    if ( il->category == 15 && il->id == 49 )
                    {
                        if ( game->area == 1 &&
                             ( game->field == 13 || game->field == 67 ) )
                        {
                            waitCount = 4;
                            proccess = 10;
                        }
                        else if ( game->inBattle )
                        {
                            waitCount = 5;
                            proccess = 10;
                        }
                        else if ( game->area != 1 )
                        {
                            if ( game->area == 2 &&
                                 ( worldman->GetDungeonType() == 8 ||
                                   worldman->GetDungeonType() == 9 ) )
                            {
                                waitCount = 4;
                                proccess = 10;
                            }
                            else
                            {
                                waitCount = 2;
                                proccess = 10;
                            }
                        }
                        else
                        {
                            proccess = 20;
                        }
                    }
                    else if ( il->category == 15 && il->id >= 273 &&
                              il->id < 281 && game->area )
                    {
                        waitCount = 8;
                        proccess = 10;
                    }
                    else
                    {
                        proccess++;
                    }
                    break;
                }
                else if ( useful == 1 )
                {
                    ChangeMenu( 65 );
                    break;
                }
            }
        }
        m.emode = 0x100;
        ccSetItemHelp( &m, il->category, il->id );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            SetImportantItemList( ml->page, itlist, 1 );
            il = &itlist[ml->select];
            ccUseItemRequest( plw.pw, plw.pw, ccGetItemCode( il ), 0 );
            if ( il->category == 15 && il->id == 49 )
            {
                CloseMenu();
            }
            else if ( il->category == 15 && il->id >= 273 && il->id < 281 )
            {
                fn = menuFade->EntryFade( 1, 0x80000000, 0x80000000, 0.0f,
                                          0.0f, 512.0f, 448.0f );
                ccMsg->CloseInstant();
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                Disp();
                ccBreathThread( 1 );
                ccSleepAllThread();
                StillOn();
                menuFade->ContinueFade( fn, 10, 0 );
                while ( menuFade->CheckFade( fn ) )
                {
                    Disp();
                    ccBreathThread( 1 );
                }
                menuFade->DeleteFade( fn );
                bgStatus = 1;
                waitCount = 5;
                proccess = 12;
            }
            else
            {
                waitCount = 0;
                proccess = 12;
            }
        }
        break;
    case 20:
        if ( menuStatus == 0 )
        {
            rn = rand() % 3;
            in = -1;
            for ( i = 0; i < 3; i++ )
            {
                in = ccPgAdultCheck( game->server, rn );
                if ( in >= 0 )
                {
                    break;
                }
                rn++;
                if ( rn > 2 )
                {
                    rn = 0;
                }
            }
            if ( in < 0 )
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( puccigusoCallWarnStr, 0 ),
                    ccKanjiStrSeparate( puccigusoCallWarnStr, 1 ) );
                waitCount = 0;
                proccess++;
            }
            else
            {
                ccUseItemRequest( plw.pw, plw.pw, 0xf0031, in );
                CloseMenu();
            }
        }
        break;
    case 21:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 22:
        if ( waitCount++ > 6 )
        {
            menuStatus = 1;
            proccess = 0;
        }
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            strT = ccKanjiStrSeparate( itemMenuHelp[waitCount], 1 );
            if ( *strT == 0 )
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( itemMenuHelp[waitCount], 0 ), 0 );
            }
            else
            {
                ccOpenHelp(
                    ccKanjiStrSeparate( itemMenuHelp[waitCount], 0 ),
                    strT );
            }
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 6 )
        {
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ImportantItemMenuDisp
================
*/
void ccMenuCtrl::ImportantItemMenuDisp()
{
    ccMenuList *ml;
    int n0;
    int n1;
    ccItemList itlist[291];
    char str[177];
    int kn;
    int ski;
    int my;
    int i;
    ccItemList *il;
    int rh;
    int useful;
    int x;
    int y;

    ml = &menuList[menu];
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( 39.0f, 96.0f );
    menuWindow->DispSquareTag( ml->x, ml->y, ml->page, ml->pageNum, 8 );
    if ( ml->y < ml->my )
    {
        menuWindow->SetPos( 39.0f, 96.0f );
        menuWindow->DispScrollBar( ml->x, ml->y, ml->dy, ml->my );
    }
    menuWindow->SetPos( 55.0f, 64.0f );
    menuWindow->DispButton( 4 );
    SetSpritePosXF( menuWindow, ( ml->x + 2 ) * 14 + 23, 64.0f );
    menuWindow->DispButton( 6 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetCenter( 0.0f, 0.0f );
    if ( kanjiAlpha > 0 )
    {
        menuKanji->SetClm( 16, 0, 0, 1 );
        SetSpriteColor( menuKanji, 7 );
        menuKanji->SetAlpha( kanjiAlpha );
        SetSpritePosXF( menuKanji, ( ml->page + 2 ) * 14 + 39, 84.0f );
        menuKanji->MakePacket( 0, 1 );
        menuKanji->Extract( ccKanjiStrSeparate( impItemMenuTag, ml->page ) );
    }
    x = ml->x;
    if ( ml->y < ml->my )
    {
        x--;
    }
    menuWindow->DispSelectCursol( 39.0f, ( ml->select - ml->dy ) * 20 + 112,
                                  x, ml->select + ml->page * 256, alpha, 3 );
    SetImportantItemList( ml->page, itlist, 0 );
    if ( kanjiAlpha > 0 )
    {
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm( 16, 0, 0, 1 );
        settingKanji[1]->SetClm( 16, 0, 0, 1 );
        font->SetType( 1 );
        str[0] = 0;
        for ( i = 0; i < 291; i++ )
        {
            il = &itlist[i];
            if ( il->category < 0 )
            {
                continue;
            }
            if ( ml->dy > i )
            {
                continue;
            }
            {
                ccKanjiStrcat( str, ccGetItemName( il ), 16 );
                rh = 0;
                useful = ccCheckItemUseful( il->category, il->id );
                if ( !useful )
                {
                    rh |= 1;
                }
                else if ( game->area == 0 && il->category != 12 &&
                          ( il->category != 15 || !useful ) )
                {
                    rh |= 1;
                }
                else if ( useful == 2 )
                {
                    rh &= ~1;
                    if ( il->category == 15 && il->id == 49 )
                    {
                        if ( game->inBattle )
                        {
                            rh |= 1;
                        }
                        else if ( game->area != 1 )
                        {
                            rh |= 1;
                        }
                        else if ( game->area == 1 &&
                                  ( game->field == 13 || game->field == 67 ) )
                        {
                            rh |= 1;
                        }
                    }
                    if ( il->category == 15 && il->id >= 273 && il->id < 281 &&
                         game->area )
                    {
                        rh |= 1;
                    }
                }
                if ( rh & 1 )
                {
                    SetSpriteColor( settingKanji[ski], 0 );
                    SetFontColor( font, 0 );
                }
                else
                {
                    SetSpriteColor( settingKanji[ski], 7 );
                    SetFontColor( font, 7 );
                }
                settingKanji[ski]->SetAlpha( kanjiAlpha );
                font->SetAlpha( kanjiAlpha );
                y = ( ski * 8 + kn ) * 20 + 112;
                settingKanji[ski]->SetPos( 67.0f, y );
                settingKanji[ski]->MakePacket( kn, 1 );
                font->SetPos( 235.0f, y );
                font->MakeNum( 0, 2, il->num );
                kn++;
                if ( kn >= 8 )
                {
                    settingKanji[ski]->Extract( str );
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }
                if ( ski > 0 )
                {
                    break;
                }
            }
        }
        if ( kn )
        {
            settingKanji[ski]->Extract( str );
        }
    }
}

/*
================
ccMenuCtrl::ThrowItemMenu
================
*/
void ccMenuCtrl::ThrowItemMenu()
{
    ccMenuList *ml;
    int mn;
    int i;
    int x;
    ccItemList *il;
    ccItemList itlist[40];
    ccMsgData m;
    char str[41];
    char strN[33];

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                ReturnMenu();
            }
            else
            {
                if ( i == saveData->assignPADok )
                {
                    menuWindow->InitCursol( 1 );
                    menuWindowPr->InitCursol( 1 );
                    if ( il->category >= 0 )
                    {
                        exceptionDisp = 2;
                        waitCount = 1;
                        proccess++;
                    }
                }
                m.emode = 0x100;
                ccSetItemHelp( &m, il->category, il->id );
                ccMsg->DispMsg( &m, 0 );
            }
        }
        break;
    case 2:
        SetItemList( 0, ml->page, itlist, 0 );
        il = &itlist[ml->select];
        mn = il->num;
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            waitCount++;
            if ( waitCount > mn )
            {
                waitCount = mn;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            waitCount--;
            if ( waitCount <= 0 )
            {
                waitCount = 1;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            if ( waitCount < mn )
            {
                waitCount += 10;
                ccSeOn( 17 );
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            if ( waitCount > 1 )
            {
                waitCount -= 10;
                ccSeOn( 17 );
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
            }
            else
            {
                waitCount = 1;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            exceptionDisp = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( itemMenuHelp[6], 0 );
        m.str[2] = ccKanjiStrSeparate( itemMenuHelp[6], 1 );
        m.str[3] = ccKanjiStrSeparate( itemMenuHelp[6], 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            str[0] = 0;
            strcat( str, ccKanjiStrSeparate( itemMenuHelp[7], 0 ) );
            dec2sjis( waitCount, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( il->category, il->id ) );
            strcat( str, "#W." );
            ccOpenHelp( str, 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                SetItemList( 0, ml->page, itlist, 0 );
                il = &itlist[ml->index];
                saveData->DelItem( 0, il->category, il->id, waitCount );
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ThrowItemMenuDisp
================
*/
void ccMenuCtrl::ThrowItemMenuDisp()
{
    int y;
    int x;
    ccMenuList *ml;

    ml = &menuList[menu];
    ItemMenuDisp();
    if ( exceptionDisp == 2 )
    {
        x = ml->x * 14 + 87;
        y = ( ml->select - ml->dy ) * 20 + 112;
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        menuWindowPr->SetPosInt( x, y - 16 );
        menuWindowPr->DispSquareW2( 5, 2, 1, 0 );
        menuWindowPr->DispSelectCursol( x, y, 8, 0, alpha, 6 );
        menuKanjiPr->Extract( shopStr );
        menuKanjiPr->SetClm( 16, 0, 0, 1 );
        SetSpriteColor( menuKanjiPr, 7 );
        menuKanjiPr->SetAlpha( alpha );
        menuKanjiPr->SetPosInt( x + 14, y );
        menuKanjiPr->MakePacket( 6, 1 );
        SetFontColor( font, 22 );
        font->SetAlpha( alpha );
        font->SetPosInt( x + 106, y );
        font->MakeNum( 0, 2, waitCount );
    }
}

/*
================
ccMenuCtrl::TargetMenu
================
*/
void ccMenuCtrl::TargetMenu()
{
    ccMenuList *ml;
    ccItemParam *ipm;
    char str[177];
    ccChar *cmnd;
    ccChar *cmndList[8];
    ccItemList itlist[40];
    short sl[20];
    int tt;
    float tr;
    ccSkillParam *spm;
    int sid;
    int cnum;
    ccItemList *il;
    ccMenuList *mlPrev;

    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
    switch ( proccess )
    {
    case 0:
        ml->select = 0;
        for ( int i = 0; i < 16; i++ )
        {
            subTarget[i] = 0;
        }
        proccess++;
    case 1:
        str[0] = 0;
        tt = 0;
        spm = 0;
        ipm = 0;
        sid = -1;
        cnum = 0;
        switch ( ml->prev )
        {
        case 4:
            SetSkillList( 0, mlPrev->page, sl, 0 );
            sid = sl[mlPrev->select];
            spm = ccGetSkillParam( sid );
            break;
        case 5:
            SetItemList( 0, mlPrev->page, itlist, 0 );
            il = &itlist[mlPrev->select];
            ipm = ccGetItemParam( ITEM_CODE( il->category, il->id ) );
            if ( il->category == 13 && il->id == 0 )
            {
                cmnd = cmndSortRoot;
                while ( cmnd )
                {
                    if ( cnum >= 8 )
                    {
                        break;
                    }
                    if ( cmnd->cmndDist <= 7000.0f )
                    {
                        if ( cmnd->base->type & 0x28000 )
                        {
                            float pos[4];

                            sceVu0CopyVector( pos, cmnd->pos );
                            if ( ccCheckCameraDeg( pos, 5120 ) )
                            {
                                ccKanjiStrcat( str, cmnd->GetName(), 16 );
                                cmndList[cnum] = cmnd;
                                cnum++;
                            }
                        }
                    }
                    cmnd = cmnd->cmndSort;
                }
                goto list;
            }
            else if ( il->category == 10 && il->id >= 18 )
            {
                for ( int i = 0; i < 3; i++ )
                {
                    cmnd = ccGetPartyChar( i );

                    if ( cmnd && cmnd->condition.dead == 0 )
                    {
                        ccKanjiStrcat( str, cmnd->GetName(), 16 );
                        cmndList[cnum] = cmnd;
                        cnum++;
                    }
                }
                goto list;
            }
            else
            {
                sid = ipm->skillID;
                if ( sid >= 0 )
                {
                    spm = ccGetSkillParam( sid );
                }
            }
            break;
        }
        if ( spm )
        {
            tt = spm->targetType;
            tr = spm->triggerRange;
            if ( tt & 3 )
            {
                for ( int i = 0; i < 3; i++ )
                {
                    cmnd = ccGetPartyChar( i );

                    if ( cmnd )
                    {
                        if ( sid == 180 )
                        {
                            if ( cmnd->condition.dead == 0 ||
                                 cmnd->condition.dead == 5 )
                            {
                                continue;
                            }
                        }
                        else if ( cmnd->condition.dead != 0 )
                        {
                            continue;
                        }
                        ccKanjiStrcat( str, cmnd->GetName(), 16 );
                        cmndList[cnum] = cmnd;
                        cnum++;
                    }
                }
            }
            cmnd = cmndSortRoot;
            while ( cmnd )
            {
                if ( cnum >= 8 )
                {
                    break;
                }
                if ( cmnd->GetCmndDist() <= tr + cmnd->GetBaseParam()->width )
                {
                    if ( tt & cmnd->base->type )
                    {
                        if ( !( cmnd->base->type & 3 ) &&
                             cmnd->condition.dead == 0 )
                        {
                            float pos[4];

                            sceVu0CopyVector( pos, cmnd->pos );
                            if ( ccCheckCameraDeg( pos, 5120 ) )
                            {
                                if ( sid == 2 || sid == 3 || sid == 4 ||
                                     sid == 5 )
                                {
                                    if ( cmnd->base->type & 0x60 )
                                    {
                                        ccEnemyParam *ep =
                                            (ccEnemyParam *)
                                                cmnd->personality;

                                        if ( ep->PPcount == 0 )
                                        {
                                            cmnd = cmnd->cmndSort;
                                            continue;
                                        }
                                    }
                                    else if ( cmnd->base->type & 0x80 )
                                    {
                                        ccBossParam *ep =
                                            (ccBossParam *)
                                                cmnd->personality;

                                        if ( ep->PPcount == 0 )
                                        {
                                            cmnd = cmnd->cmndSort;
                                            continue;
                                        }
                                    }
                                }
                                ccKanjiStrcat( str, cmnd->GetName(), 16 );
                                cmndList[cnum] = cmnd;
                                cnum++;
                            }
                        }
                    }
                }
                cmnd = cmnd->cmndSort;
            }
        }
    list:
        ml->my = cnum;
        if ( ml->my < 8 )
        {
            ml->y = ml->my;
        }
        else
        {
            ml->y = 8;
        }
        if ( tt != -1 && cnum == 0 )
        {
            ml->disp = 4;
            if ( sid == 2 || sid == 3 || sid == 4 || sid == 5 )
            {
                ccOpenHelp( ccKanjiStrSeparate( targetMenuDrainWarn, 0 ),
                            ccKanjiStrSeparate( targetMenuDrainWarn, 1 ) );
            }
            else
            {
                ccOpenHelp( targetMenuWarn, 0 );
            }
            proccess++;
            break;
        }
        if ( sid == 2 || sid == 3 || sid == 4 || sid == 5 )
        {
            if ( drainStatus == 0 )
            {
                drainStatus = 1;
            }
        }
        bgStatus = 3;
        if ( tt != -1 )
        {
            ml->disp = 6;
            menuKanji->Extract( str );
            Select( 0, 0, 0 );
            cmndTargetFix = 1;
            ccChangeCmndTarget( cmndList[ml->select] );
            if ( ( spm && ( spm->type & 0x6000 ) ) || sid == 3 || sid == 5 )
            {
                float pos0[4];
                ccChar *cmndt;

                if ( spm->type & 0x2000 )
                {
                    cmndt = plw.pw;
                }
                else
                {
                    cmndt = cmndTarget;
                }
                sceVu0CopyVector( pos0, cmndt->posP );
                if ( cmndTarget->base->type & 6 )
                {
                    cmnd = cmndPcRoot;
                }
                else if ( cmndTarget->base->type & 0xe0 )
                {
                    cmnd = cmndEneRoot;
                }
                else
                {
                    cmnd = cmndObjRoot;
                }
                cnum = 0;
                while ( cmnd )
                {
                    if ( cmnd != cmndTarget && cmnd->condition.dead == 0 )
                    {
                        float pos1[4];
                        float dist;

                        if ( sid == 3 || sid == 5 )
                        {
                            if ( cmnd->base->type & 0x60 )
                            {
                                ccEnemyParam *ep =
                                    (ccEnemyParam *)cmnd->personality;

                                if ( ep->PPcount == 0 )
                                {
                                    cmnd = ccNextCmnd( cmnd );
                                    continue;
                                }
                            }
                            else if ( cmnd->base->type & 0x80 )
                            {
                                ccBossParam *ep =
                                    (ccBossParam *)cmnd->personality;

                                if ( ep->PPcount == 0 )
                                {
                                    cmnd = ccNextCmnd( cmnd );
                                    continue;
                                }
                            }
                        }
                        sceVu0CopyVector( pos1, cmnd->posP );
                        sceVu0SubVector( pos1, pos1, pos0 );
                        pos1[2] = 0.0f;
                        pos1[3] = 1.0f;
                        dist = sqrtf( sceVu0InnerProduct( pos1, pos1 ) );
                        if ( dist <= spm->targetRange + cmnd->GetBaseParam()->width )
                        {
                            subTarget[cnum] = cmnd;
                            cnum++;
                            if ( cnum >= 16 )
                            {
                                break;
                            }
                        }
                    }
                    cmnd = ccNextCmnd( cmnd );
                }
            }
            ccMsgData m;

            m.emode = 256;
            switch ( ml->prev )
            {
            case 4:
                strcpy( str, spm->name );
                strcat( str, ccKanjiStrSeparate( targetMenuInfo, 1 ) );
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate( targetMenuInfo, 0 );
                m.str[2] = str;
                m.str[3] = 0;
                ccMsg->DispMsg( &m, 0 );
                break;
            case 5:
                strcpy( str, ipm->name );
                strcat( str, ccKanjiStrSeparate( targetMenuInfo, 1 ) );
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate( targetMenuInfo, 0 );
                m.str[2] = str;
                m.str[3] = 0;
                ccMsg->DispMsg( &m, 0 );
                break;
            }
            int i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                cmndTargetFix = 1;
                ccChangeCmndTarget( 0 );
                drainStatus = 3;
                ReturnMenu();
            }
            else if ( i == saveData->assignPADok )
            {
                drainStatus = 3;
                goto execute; // past the return that ends the chain
            }
            return;
        }
    execute:
        switch ( ml->prev )
        {
        case 4:
            if ( sid == 2 || sid == 3 || sid == 4 || sid == 5 )
            {
                cmndTarget->EntryAffect( plw.pw, 13, 0, 0, 0 );
                for ( int i = 0; i < 16; i++ )
                {
                    if ( subTarget[i] )
                    {
                        subTarget[i]->EntryAffect( plw.pw, 13, 0, 0, 0 );
                    }
                }
                ccMenu->plAttack = 0;
                int sp = plw.pw->SP;
                sp -= spm->cost;
                if ( sp < 0 )
                {
                    sp = 0;
                }
                plw.pw->SP = sp;
                itemNum = sid;
                ChangeMenu( 66 );
            }
            else
            {
                menuStatus = 3;
                panelStatus = 1;
                ccSkillRequest( plw.pw, cmndTarget, sid );
                if ( still )
                {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread( 1 );
                    StillOff();
                }
                Disp();
                ccBreathThread( 1 );
                while ( ccSkillCheck( plw.pw ) >= 2 )
                {
                    Disp();
                    ccBreathThread( 1 );
                }
                ccChangeCmndTarget( 0 );
                for ( int i = 0; i < 6; i++ )
                {
                    Disp();
                    ccBreathThread( 1 );
                }
                CloseMenu();
            }
            break;
        case 5:
        {
            ccItemList *il = &itlist[mlPrev->select];

            saveData->DelItem( 0, il->category, il->id, 1 );
            menuStatus = 3;
            ccUseItemRequest( plw.pw, cmndTarget,
                              ( il->category << 16 ) | (unsigned short)il->id,
                              0 );
            panelStatus = 1;
            if ( still )
            {
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
            }
            Disp();
            ccBreathThread( 1 );
            while ( ccSkillCheck( plw.pw ) >= 2 )
            {
                Disp();
                ccBreathThread( 1 );
            }
            ccChangeCmndTarget( 0 );
            for ( int i = 0; i < 6; i++ )
            {
                Disp();
                ccBreathThread( 1 );
            }
            CloseMenu();
            break;
        }
        }
        break;
    case 2:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    }
}

// the item a data drain yields, by the erosion level and a roll of 16
static int dataDrainErosionTbl[5][16] = {
    { 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 23 },
    { 0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 21, 22, 24 },
    { 0, 7, 8, 9, 10, 11, 12, 14, 15, 16, 15, 20, 19, 21, 22, 25 },
    { 0, 8, 12, 15, 19, 14, 15, 16, 17, 18, 19, 20, 21, 22, 26, 28 },
    { 0, 14, 15, 16, 17, 18, 19, 20, 21, 22, 27, 27, 28, 28, 29, 30 },
};

// invented names: stores a condition's number or value in a character
static inline void ccSetNum( int &n, int v )
{
    n = v;
}

static inline void ccSetValue( float &n, float v )
{
    n = v;
}

// invented name: one more data drain, up to 10000
static inline void ccCountDrain( ccSaveData *save )
{
    save->drainCount++;
    if ( save->drainCount > 10000 )
    {
        save->drainCount = 10000;
    }
}

/*
================
ccMenuCtrl::DataDrainMenu
================
*/
#ifdef NON_MATCHING // 00532ae0 DataDrainMenu__10ccMenuCtrlFv OPEN: 646 of 2507 words, register/schedule: the fade id, stream number and thread pointers sit in other saved registers; two float loads order differently; lines: same statements; the S row is a two-line condition, the only-ours rows are `else if` lines retail files under the brace
void ccMenuCtrl::DataDrainMenu()
{
    ccTscb *tsmEne;
    ccMenuList *ml;
    int fn;
    int r;
    int bgcol;
    int sn;
    ccTscb *tsmStrm;
    ccStream *ccs;
    float fl;
    char *str;
    int i;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        fn = menuFade->EntryFade( 25, 0, 0x80000000, 0.0f, 0.0f, 512.0f,
                                  448.0f );
        waitCount = 0;
        do
        {
            if ( waitCount % 6 == 0 )
            {
                r = rand() % 3 + 3;

                menuNoiz->SetNoizRn( r );
                menuNoiz->SetNoizBs( r );
            }
            menuNoiz->SetNoizBr( 10 );
            waitCount++;
            Disp();
            ccBreathThread( 1 );
        } while ( menuFade->CheckFade( fn ) );
        if ( still == 1 )
        {
            StillOff();
        }
        bgcol = ccSys->bgColor;
        ccSetBGColor( ccSys, 0 );
        ccBreathThread( 2 );
        menuFade->DeleteFade( fn );
        if ( cmndTarget->GetBaseParam()->type & 0x80 )
        {
            cmndTarget->EntryAffect( plw.pw, 21, 0, 0, 0 );
        }
        tsmEne = 0;
        if ( ccCheckTarget( cmndTarget ) )
        {
            if ( cmndTarget->GetBaseParam()->type & 0x60 )
            {
                if ( !saveData->drainDemo )
                {
                    goto skip;
                }
                switch ( ccCheckObjectSize( cmndTarget ) )
                {
                case 4:
                    sn = 109;
                    break;
                case 3:
                    sn = 110;
                    break;
                case 1:
                    sn = 111;
                    break;
                }
            }
            else
            {
                if ( cmndTarget->GetBaseParam()->id == 0 )
                {
                    sn = 18;
                }
                else if ( cmndTarget->GetBaseParam()->id == 1 )
                {
                    sn = 37;
                }
                else if ( cmndTarget->GetBaseParam()->id == 2 )
                {
                    sn = 44;
                }
                else if ( cmndTarget->GetBaseParam()->id == 3 )
                {
                    sn = 67;
                }
                else if ( cmndTarget->GetBaseParam()->id == 4 )
                {
                    sn = 69;
                }
                else if ( cmndTarget->GetBaseParam()->id == 5 )
                {
                    sn = 111;
                }
                else if ( cmndTarget->GetBaseParam()->id == 6 )
                {
                    sn = 111;
                }
                else if ( cmndTarget->GetBaseParam()->id == 7 )
                {
                    sn = 100;
                }
                else
                {
                    sn = 111;
                }
            }
        }
        else
        {
            sn = 109;
        }
        tsmStrm = ccStartThread( (void (*)( void * ))ccThExecuteStream,
                                 65, 4096 );
        tsmStrm->SetParam( 0, sn );
        ccBreathThread( 2 );
        if ( ccCheckTarget( cmndTarget ) )
        {
            while ( !( ccs = ccGetStreamAdrs() ) )
            {
                ccBreathThread( 1 );
            }
            while ( !( ccs->state & 8 ) )
            {
                ccBreathThread( 1 );
            }
            if ( cmndTarget->GetBaseParam()->type & 0x60 )
            {
                tsmEne = ccStartThread(
                    (void (*)( void * ))ccThDrainEnemy, 65, 2048 );
                tsmEne->SetParam( 0, (int)cmndTarget );
                tsmEne->SetParam( 1, 0 );
                tsmEne->SetParam( 2, (int)ccs );
            }
        }
        for ( ;; )
        {
            if ( tsmEne )
            {
                r = ccGetStreamFrame();
                sn = ccGetStreamNum();
                if ( sn == 0 )
                {
                    if ( r == 229 )
                    {
                        tsmEne->SetParam( 1, 3 );
                    }
                    else if ( r == 30 )
                    {
                        tsmEne->SetParam( 1, 1 );
                    }
                }
            }
            if ( tsmStrm->GetParam( 0 ) == -1 )
            {
                break;
            }
            ccBreathThread( 1 );
        }
        if ( tsmEne )
        {
            tsmEne->SetParam( 1, 3 );
            ccDeleteThread( tsmEne );
        }
        ccDeleteThread( tsmStrm );
    skip:
        fl = 0.0f;
        switch ( itemNum )
        {
        case 2:
            fl = 1.0f;
            break;
        case 3:
            fl = 1.5f;
            break;
        case 4:
            fl = 1.5f;
            break;
        case 5:
            fl = 3.0f;
            break;
        }
        saveData->AddLvErosion(
            cmndTarget->GetBaseParam()->level - plw.pw->GetBaseParam()->level, fl );
        drainItemCnt = 0;
        for ( int i = 0; i < 17; i++ )
        {
            drainItem[i] = -1;
        }
        if ( cmndTarget->GetBaseParam()->type & 0x60 )
        {
            ccEnemyParamData *ed =
                ccGetEnemyParam( cmndTarget->GetBaseParam()->id );
            int r;

            if ( itemNum >= 4 )
            {
                r = rand() % 100 + 60;
            }
            else
            {
                r = saveData->erosion;
                r = rand() % 100 + r / 2;
            }
            drainItemCnt++;
            if ( r >= 96 )
            {
                drainItem[0] = ed->item[2];
            }
            else if ( r >= 50 )
            {
                drainItem[0] = ed->item[1];
            }
            else
            {
                drainItem[0] = ed->item[0];
            }
        }
        else if ( cmndTarget->GetBaseParam()->type & 0x80 )
        {
            ccBossParamData *ed = ccGetBossParam( cmndTarget->GetBaseParam()->id );

            drainItemCnt++;
            drainItem[0] = ed->item[0];
        }
        if ( itemNum == 3 || itemNum == 5 )
        {
            ccChar *cmnd = cmndEneRoot;
            float pos0[4];
            int i;

            sceVu0CopyVector( pos0, cmndTarget->posP );
            i = 0;
            while ( cmnd )
            {
                if ( cmnd != cmndTarget && !cmnd->condition.dead )
                {
                    if ( cmnd->GetBaseParam()->type & 0x60 )
                    {
                        ccEnemyParam *ep = (ccEnemyParam *)cmnd->personality;

                        if ( !ep->PPcount )
                        {
                            cmnd = ccNextCmnd( cmnd );
                            continue;
                        }
                    }
                    else if ( cmnd->GetBaseParam()->type & 0x80 )
                    {
                        ccBossParam *ep = (ccBossParam *)cmnd->personality;

                        if ( !ep->PPcount )
                        {
                            cmnd = ccNextCmnd( cmnd );
                            continue;
                        }
                    }

                    ccSkillParam *spm = ccGetSkillParam( itemNum );
                    float pos[4];
                    float dist;

                    sceVu0CopyVector( pos, cmnd->posP );
                    sceVu0SubVector( pos, pos, pos0 );
                    pos[2] = 0.0f;
                    pos[3] = 1.0f;
                    dist = sqrtf( sceVu0InnerProduct( pos, pos ) );
                    if ( dist <= spm->targetRange + cmnd->GetBaseParam()->width )
                    {
                        if ( cmnd->GetBaseParam()->type & 0x60 )
                        {
                            ccEnemyParamData *ed =
                                ccGetEnemyParam( cmnd->GetBaseParam()->id );
                            int r = saveData->erosion;

                            r = rand() % 100 + r / 2;

                            drainItemCnt++;
                            if ( r >= 96 )
                            {
                                drainItem[i + 1] = ed->item[0];
                            }
                            else if ( r >= 50 )
                            {
                                drainItem[i + 1] = ed->item[1];
                            }
                            else
                            {
                                drainItem[i + 1] = ed->item[2];
                            }
                        }
                        else if ( cmnd->GetBaseParam()->type & 0x80 )
                        {
                            ccBossParamData *ed =
                                ccGetBossParam( cmnd->GetBaseParam()->id );

                            drainItemCnt++;
                            drainItem[i + 1] = ed->item[0];
                        }
                        i++;
                        if ( i >= 16 )
                        {
                            break;
                        }
                    }
                }
                cmnd = ccNextCmnd( cmnd );
            }
        }
        if ( !( cmndTarget->GetBaseParam()->type & 0x80 ) )
        {
            ccDeleteCmnd( cmndTarget );
        }
        cmndTarget = 0;
        cmndTargetPrev = 0;
        ccSetBGColor( ccSys, bgcol & 0xffffff );
        menuFade->EntryFlash( 20, 0x70c0a020, 0.0f, 0.0f, 512.0f, 448.0f );
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        Disp();
        ccBreathThread( 1 );
        Disp();
        ccBreathThread( 1 );
    case 1:
    {
        int ero = saveData->erosion / 2;

        if ( rand() % 100 > ero )
        {
            proccess++;
        }
        else
        {
            proccess = 10;
        }
        break;
    }
    case 2:
        waitCount++;
        if ( waitCount > 45 )
        {
            menuNoiz->SetNoiz( 0, 0, 0 );
            Disp();
            ccBreathThread( 1 );
            Disp();
            ccBreathThread( 1 );
            ccOpenHelp( ccKanjiStrSeparate( dataDrainWarn, 0 ), 0 );
            bgStatus = 1;
            ccSleepAllThread();
            StillOn();
            proccess++;
        }
        else if ( waitCount % 8 == 0 )
        {
            int r = rand() % 4 + 3;

            menuNoiz->SetNoizRn( r );
            menuNoiz->SetNoizBs( r );
        }
        else
        {
            menuNoiz->SetNoizBr( 10 );
        }
        break;
    case 3:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 20;
        }
        break;
    case 10:
    {
        int i = saveData->erosion;

        ml->index = dataDrainErosionTbl[i / 25][rand() % 16];
        ml->page = 0;

        int rnd;
        int exp;
        float pos[4];
        ccBattleAbility *baTime;
        ccBattleAbility *baTemp;
        ccSpcParam *param;
        ccChar *c;

        param = (ccSpcParam *)plw.pw->personality;
        baTemp = &param->temp.battleAbility;
        baTime = &param->time.battleAbility;

        sceVu0CopyVector( pos, plw.pw->pos );
        rnd = rand() % 1001;
        switch ( ml->index )
        {
        case 0:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    effHeal( c, 1 );
                    c->HP = c->maxHP;
                    c->SP = c->maxSP;
                }
            }
            break;
        case 1:
            if ( !plw.pw->condition.dead )
            {
                baTemp->pAtk = -20;
                baTime->pAtk = 900;
                ccSetNum( plw.pw->conditionNum, 7 );
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        case 2:
            if ( !plw.pw->condition.dead )
            {
                baTemp->pDef = -20;
                baTime->pDef = 900;
                ccSetNum( plw.pw->conditionNum, 8 );
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        case 3:
            if ( !plw.pw->condition.dead )
            {
                baTemp->pHit = -20;
                baTime->pHit = 900;
                ccSetNum( plw.pw->conditionNum, 9 );
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        case 4:
            if ( !plw.pw->condition.dead )
            {
                baTemp->mAtk = -20;
                baTime->mAtk = 900;
                ccSetNum( plw.pw->conditionNum, 10 );
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        case 5:
            if ( !plw.pw->condition.dead )
            {
                baTemp->mDef = -20;
                baTime->mDef = 900;
                ccSetNum( plw.pw->conditionNum, 11 );
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        case 6:
            if ( !plw.pw->condition.dead )
            {
                baTemp->mHit = -20;
                baTime->mHit = 900;
                ccSetNum( plw.pw->conditionNum, 12 );
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        case 7:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.body )
                {
                    ccGetCondition( plw.pw )->poison = 5400;
                    ccSetNum( plw.pw->conditionNum, 0 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 8:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.body )
                {
                    ccGetCondition( plw.pw )->paralysis = 450;
                    ccSetNum( plw.pw->conditionNum, 1 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 9:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.body )
                {
                    ccGetCondition( plw.pw )->speed = 900;
                    ccSetValue( plw.pw->condition.speedValue, 0.5f );
                    ccSetNum( plw.pw->conditionNum, 2 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 10:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.spirit )
                {
                    ccGetCondition( plw.pw )->charm = 300;
                    ccSetNum( plw.pw->conditionNum, 3 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 11:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.spirit )
                {
                    ccGetCondition( plw.pw )->confusion = 300;
                    ccSetNum( plw.pw->conditionNum, 4 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 12:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.spirit )
                {
                    ccGetCondition( plw.pw )->sleep = 450;
                    ccSetNum( plw.pw->conditionNum, 5 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 13:
        {
            if ( !ccGetCondition( plw.pw )->dead )
            {
                if ( rnd >= param->real.tolerance.spirit )
                {
                    ccGetCondition( plw.pw )->curse = 5400;
                    ccSetNum( plw.pw->conditionNum, 6 );
                }
                else
                {
                    ccEntryFlyFontNewMiss( pos, plw.pw );
                }
                effSkillStartEffect( plw.pw, 0, 1 );
            }
            break;
        }
        case 14:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.body )
                    {
                        c->condition.poison = 5400;
                        c->conditionNum = 0;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 15:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.body )
                    {
                        c->condition.paralysis = 450;
                        c->conditionNum = 1;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 16:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.body )
                    {
                        c->condition.speed = 900;
                        c->condition.speedValue = 0.5f;
                        c->conditionNum = 2;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 17:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.spirit )
                    {
                        c->condition.charm = 300;
                        c->conditionNum = 3;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 18:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.spirit )
                    {
                        c->condition.confusion = 300;
                        c->conditionNum = 4;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 19:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.spirit )
                    {
                        c->condition.sleep = 450;
                        c->conditionNum = 5;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 20:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    param = (ccSpcParam *)c->personality;
                    if ( rnd >= param->real.tolerance.spirit )
                    {
                        c->condition.curse = 5400;
                        c->conditionNum = 6;
                    }
                    else
                    {
                        sceVu0CopyVector( pos, c->pos );
                        ccEntryFlyFontNewMiss( pos, c );
                    }
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 21:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    c->HP = ( c->HP + 1 ) / 2;
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 22:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    c->SP = ( c->SP + 1 ) / 2;
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 23:
        {
            exp = plw.pw->GetBaseParam()->exp;
            exp -= 200;

            if ( exp < 0 )
            {
                if ( plw.pw->GetBaseParam()->level >= 2 )
                {
                    exp += 1000;
                    ml->page = 1;
                }
                else
                {
                    exp = 0;
                }
            }
            plw.pw->GetBaseParam()->exp = exp;
            ccEntryFlyFontNewExp( 23, -200, pos, plw.pw );
            effAfterDrain( plw.pw, 0 );
            break;
        }
        case 24:
        {
            exp = plw.pw->GetBaseParam()->exp;
            exp -= 400;

            if ( exp < 0 )
            {
                if ( plw.pw->GetBaseParam()->level >= 2 )
                {
                    exp += 1000;
                    ml->page = 1;
                }
                else
                {
                    exp = 0;
                }
            }
            plw.pw->GetBaseParam()->exp = exp;
            ccEntryFlyFontNewExp( 23, -400, pos, plw.pw );
            effAfterDrain( plw.pw, 0 );
            break;
        }
        case 25:
        {
            exp = plw.pw->GetBaseParam()->exp;
            exp -= 600;

            if ( exp < 0 )
            {
                if ( plw.pw->GetBaseParam()->level >= 2 )
                {
                    exp += 1000;
                    ml->page = 1;
                }
                else
                {
                    exp = 0;
                }
            }
            plw.pw->GetBaseParam()->exp = exp;
            ccEntryFlyFontNewExp( 23, -600, pos, plw.pw );
            effAfterDrain( plw.pw, 0 );
            break;
        }
        case 26:
        {
            exp = plw.pw->GetBaseParam()->exp;
            exp -= 800;

            if ( exp < 0 )
            {
                if ( plw.pw->GetBaseParam()->level >= 2 )
                {
                    exp += 1000;
                    ml->page = 1;
                }
                else
                {
                    exp = 0;
                }
            }
            plw.pw->GetBaseParam()->exp = exp;
            ccEntryFlyFontNewExp( 23, -800, pos, plw.pw );
            effAfterDrain( plw.pw, 0 );
            break;
        }
        case 27:
        {
            exp = plw.pw->GetBaseParam()->exp;
            exp -= 1000;

            if ( exp < 0 )
            {
                if ( plw.pw->GetBaseParam()->level >= 2 )
                {
                    exp += 1000;
                    ml->page = 1;
                }
                else
                {
                    exp = 0;
                }
            }
            plw.pw->GetBaseParam()->exp = exp;
            ccEntryFlyFontNewExp( 23, -1000, pos, plw.pw );
            effAfterDrain( plw.pw, 0 );
            break;
        }
        case 28:
            for ( int i = 0; i < 3; i++ )
            {
                c = ccGetPartyChar( i );

                if ( c && !c->condition.dead )
                {
                    c->HP = 1;
                    c->SP = 1;
                    effSkillStartEffect( c, 0, 1 );
                }
            }
            break;
        case 29:
        {
            ccItemList *il = saveData->GetItemList( 0 );
            int rnd;

            trapNum = -1;
            for ( int i = rand() % 20; i < 40; i++ )
            {
                if ( il[i].category >= 0 && il[i].id >= 0 )
                {
                    if ( il[i].category == 15 )
                    {
                        break;
                    }
                    trapNum = ccGetItemCode( &il[i] );
                    il[i].id = -1;
                    il[i].category = -1;
                    il[i].num = 0;
                    break;
                }
            }
            if ( trapNum == -1 )
            {
                for ( int i = 0; i < 40; i++ )
                {
                    if ( il[i].category >= 0 && il[i].id >= 0 )
                    {
                        if ( il[i].category != 15 )
                        {
                            trapNum = ccGetItemCode( &il[i] );
                            il[i].id = -1;
                            il[i].category = -1;
                            il[i].num = 0;
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 30:
            break;
        }
        menuNoiz->SetNoiz( 8, 8, 8 );
        proccess++;
        break;
    }
    case 11:
        if ( waitCount++ > 60 )
        {
            menuNoiz->SetNoiz( 0, 0, 0 );
            Disp();
            ccBreathThread( 1 );
            Disp();
            ccBreathThread( 1 );
            if ( ml->index != 29 )
            {
                ccOpenHelp( ccKanjiStrSeparate( dataDrainWarn, 1 ),
                            ccKanjiStrSeparate( dataDrainWarn,
                                                ml->index + 2 ) );
            }
            else if ( trapNum >= 0 )
            {
                char str[145];

                strcpy( str, ccGetItemName( trapNum >> 16,
                                            trapNum & 0xffff ) );
                strcat( str, ccKanjiStrSeparate( dataDrainWarn,
                                                 ml->index + 2 ) );
                ccOpenHelp( ccKanjiStrSeparate( dataDrainWarn, 1 ), str );
                ccSeOn( 79 );
                menuFade->EntryFlash( 6, 0x8000ffff, 0.0f, 0.0f, 512.0f,
                                      384.0f );
            }
            else
            {
                ccOpenHelp( ccKanjiStrSeparate( dataDrainWarn, 1 ),
                            ccKanjiStrSeparate( dataDrainWarn, 33 ) );
            }
            bgStatus = 1;
            ccSleepAllThread();
            StillOn();
            proccess++;
        }
        else if ( waitCount == 30 )
        {
            menuNoiz->SetNoiz( 3, 3, 3 );
            if ( ml->page )
            {
                float pos[4];

                plw.pw->LevelDown();
                sceVu0CopyVector( pos, plw.pw->pos );
                ccEntryFlyFontNewLevelDown( 23, pos, plw.pw );
            }
        }
        else if ( waitCount == 10 || waitCount == 18 || waitCount == 45 )
        {
            int r = rand() % 5 + 5;

            menuNoiz->SetNoiz( r, r, r );
        }
        break;
    case 12:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            if ( ml->index == 30 )
            {
                compulsionGameOver = 1;
            }
            proccess = 20;
        }
        break;
    case 20:
    {
        int dc;

        ccCountDrain( saveData );

        int dn = saveData->drainCount;
        int de = saveData->drainEvolution;

        dc = 0;
        if ( dn >= 10 && de == 0 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 273, 1 );
                saveData->drainEvolution++;
                dc = 1;
            }
        }
        else if ( dn >= 20 && de == 1 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 274, 1 );
                saveData->drainEvolution++;
                dc = 2;
            }
        }
        else if ( dn >= 30 && de == 2 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 275, 1 );
                saveData->drainEvolution++;
                dc = 3;
            }
        }
        else if ( dn >= 40 && de == 3 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 276, 1 );
                saveData->drainEvolution++;
                dc = 4;
            }
        }
        else if ( dn >= 50 && de == 4 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 277, 1 );
                saveData->drainEvolution++;
                dc = 5;
            }
        }
        else if ( dn >= 60 && de == 5 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 278, 1 );
                saveData->drainEvolution++;
                dc = 6;
            }
        }
        else if ( dn >= 70 && de == 6 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 279, 1 );
                saveData->drainEvolution++;
                dc = 7;
            }
        }
        else if ( dn >= 80 && de == 7 )
        {
            if ( !saveData->parodyFlag )
            {
                saveData->AddItem( 0, 15, 280, 1 );
                saveData->drainEvolution++;
                dc = 8;
            }
        }
        else if ( dn >= 80 && de == 8
                  && volumeNum >= 2 )
        {
            saveData->drainEvolution++;
            dc = 9;
        }
        else if ( dn >= 160 && de == 9
                  && volumeNum >= 3 )
        {
            saveData->drainEvolution++;
            dc = 10;
        }
        else if ( dn >= 240 && de == 10
                  && volumeNum >= 4 )
        {
            saveData->drainEvolution++;
            dc = 11;
        }
        if ( dc )
        {
            str = dataDrainEvolutionStr[dc][0];
            ccChangeHelp( ccKanjiStrSeparate( str, 0 ),
                          ccKanjiStrSeparate( str, 1 ) );
            ccSeOn( 74 );
            for ( i = 1; i <= 4; i++ )
            {
                while ( !ccMsg->Check( 0 ) )
                {
                    Disp();
                    ccBreathThread( 1 );
                }
                str = dataDrainEvolutionStr[dc][i];
                ccChangeHelp( ccKanjiStrSeparate( str, 0 ),
                              ccKanjiStrSeparate( str, 1 ) );
            }
            ccMsg->Close();
        }
        cmndTargetFix = 0;
        ChangeMenu( 67 );
        break;
    }
    }
}
#endif

/*
================
ccMenuCtrl::DataDrainSubMenu
================
*/
void ccMenuCtrl::DataDrainSubMenu()
{
    if ( drainItemCnt )
    {
        drainItemCnt--;
        itemNum = drainItem[drainItemCnt];
        ChangeMenu( 29 );
    }
    else
    {
        CloseMenu();
    }
}

/*
================
ccMenuCtrl::StreamMenu
================
*/
void ccMenuCtrl::StreamMenu()
{
    ccTscb *tsmTarget;
    int bgcol;
    ccStream *ccs;
    ccTscb *tsmStrm;
    int sfcnt;
    int sfcol;
    int fn;

    fn = -1;
    if ( !( streamFlag & 0x100 ) )
    {
        sfcol = 0x80000000;
        sfcnt = 12;
        if ( streamFlag & 0x200 )
        {
            sfcol = 0x80ffffff;
            sfcnt = 1;
        }
        fn = menuFade->EntryFade( sfcnt, 0, sfcol, 0.0f, 0.0f, 512.0f,
                                  448.0f );
        do
        {
            Disp();
            ccBreathThread( 1 );
        } while ( menuFade->CheckFade( fn ) );
    }
    if ( still == 1 )
    {
        StillOff();
    }
    bgcol = ccSys->bgColor;
    ccSetBGColor( ccSys, 0 );
    ccBreathThread( 2 );
    tsmStrm = ccStartThread( (void (*)( void * ))ccThExecuteStream, 65, 2048 );
    tsmStrm->SetParam( 0, streamNum );
    ccBreathThread( 2 );
    while ( !( ccs = ccGetStreamAdrs() ) )
    {
        ccBreathThread( 1 );
    }
    while ( !( ccs->state & 8 ) )
    {
        ccBreathThread( 1 );
    }
    if ( fn >= 0 )
    {
        menuFade->DeleteFade( fn );
    }
    ccBreathThread( 2 );
    tsmTarget = 0;
    if ( streamFlag & 7 )
    {
        tsmTarget = ccStartThread( (void (*)( void * ))ccThStrParty, 65, 2048 );
        tsmTarget->SetParam( 0, 1 );
        tsmTarget->SetParam( 1, streamFlag );
        tsmTarget->SetParam( 2, (int)ccs );
    }
    for ( ;; )
    {
        if ( tsmStrm->GetParam( 0 ) == -1 )
        {
            break;
        }
        ccBreathThread( 1 );
    }
    if ( tsmTarget )
    {
        ccDeleteThread( tsmTarget );
    }
    ccDeleteThread( tsmStrm );
    ccSetBGColor( ccSys, bgcol & 0xffffff );
    ccWakeAllThread();
    menuNext = -1;
    menu = -1;
    menuStatus = 3;
    bgStatus = 3;
    panelStatus = 1;
    panelAlpha = -24;
    cmndTargetFix = 0;
    firstTime = 0;
}

/*
================
ccMenuCtrl::StatusMenu
================
*/
void ccMenuCtrl::StatusMenu()
{
    ccMenuList *ml;
    int cf;
    int y;
    int pn;
    char *str;
    short *sl;
    int cfn;
    ccSkillParam *spm;
    int i;
    ccCondition *con;
    ccMsgData m;
    ccChar *cmnd;
    ml = &menuList[menu];
    cf = 0;
    cmnd = 0;
    y = 0;
    for ( int i = 0; i < 3; i++ )
    {
        cmnd = ccPartyManager.memberChar[i];
        if ( cmnd )
        {
            if ( y == ml->page )
            {
                break;
            }
            y++;
        }
    }
    if ( !cmnd || y != ml->page )
    {
        ml->page = 0;
        cmnd = plw.pw;
    }
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        cf = 1;
        proccess++;
    case 1:
        pn = ccPartyManager.num;
        if ( pn > 1 )
        {
            if ( ccSys->pad[0].repeat & PAD_L1 )
            {
                ml->page--;
                cf++;
                ccSeOn( 17 );
            }
            else if ( ccSys->pad[0].repeat & PAD_R1 )
            {
                ml->page++;
                cf++;
                ccSeOn( 17 );
            }
            if ( ml->page < 0 )
            {
                ml->page = pn - 1;
            }
            else if ( ml->page >= pn )
            {
                ml->page = 0;
            }
            y = 0;
            for ( int i = 0; i < 3; i++ )
            {
                cmnd = ccPartyManager.memberChar[i];
                if ( cmnd )
                {
                    if ( y == ml->page )
                    {
                        break;
                    }
                    y++;
                }
            }
        }
        if ( ml->sx == 0 && ml->sy < 5 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ccSeOn( 17 );
                ml->sx++;
                if ( ml->sy < 3 )
                {
                    ml->sy = 8;
                }
                else
                {
                    ml->sy += 6;
                }
                cf++;
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ml->sy--;
                if ( ml->sy < 0 )
                {
                    ml->sy = 0;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ccSeOn( 17 );
                ml->sy++;
                if ( ml->sy > 4 )
                {
                    ml->sy = 11;
                }
                cf++;
            }
        }
        else if ( ml->sx > 0 && ml->sy < 8 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                if ( ml->sx > 2 )
                {
                    ml->sx = 2;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                ml->sx--;
                ccSeOn( 17 );
                if ( ml->sx <= 0 )
                {
                    ml->sx = 0;
                    ml->sy = 0;
                }
                cf++;
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ml->sy--;
                if ( ml->sy < 0 )
                {
                    ml->sy = 0;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ccSeOn( 17 );
                ml->sy++;
                cf++;
            }
        }
        else if ( ml->sx > 0 && ml->sy < 11 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                if ( ml->sx > 2 )
                {
                    ml->sx = 2;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                ccSeOn( 17 );
                ml->sx--;
                if ( ml->sx <= 0 )
                {
                    ml->sx = 0;
                    ml->sy -= 6;
                }
                cf++;
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ccSeOn( 17 );
                ml->sy--;
                cf++;
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ccSeOn( 17 );
                ml->sy++;
                if ( ml->sy > 10 )
                {
                    ml->sx++;
                    ml->sy = 11;
                }
                cf++;
            }
        }
        else if ( ml->sy >= 11 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                if ( ml->sx > 3 )
                {
                    ml->sx = 3;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                ml->sx--;
                if ( ml->sx < 0 )
                {
                    ml->sx = 0;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ccSeOn( 17 );
                ml->sy--;
                if ( ml->sy < 11 )
                {
                    if ( ml->sx < 2 )
                    {
                        ml->sx = 0;
                        ml->sy = 4;
                    }
                    else
                    {
                        ml->sx--;
                        ml->sy = 10;
                    }
                }
                cf++;
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ml->sy++;
                if ( ml->sy > 14 )
                {
                    ml->sy = 14;
                }
                else
                {
                    ccSeOn( 17 );
                    cf++;
                }
            }
        }
        if ( ccPushCancel() )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        if ( ccSys->pad[0].push & PAD_TRIANGLE )
        {
            if ( ml->sx == 0 && ml->sy < 5 )
            {
                ccSeOn( 18 );
                switch ( ml->sy )
                {
                case 0:
                    switch ( ( (ccSpcParam *)cmnd->personality )->job )
                    {
                    case 0:
                        itemNum = 0;
                        break;
                    case 1:
                        itemNum = 0x10000;
                        break;
                    case 2:
                        itemNum = 0x20000;
                        break;
                    case 3:
                        itemNum = 0x30000;
                        break;
                    case 4:
                        itemNum = 0x40000;
                        break;
                    case 5:
                        itemNum = 0x50000;
                        break;
                    }
                    itemNum |= ( (ccSpcParam *)cmnd->personality )->equipment.weapon;
                    break;
                case 1:
                    itemNum = ( (ccSpcParam *)cmnd->personality )->equipment.head |
                              0x60000;
                    break;
                case 2:
                    itemNum = ( (ccSpcParam *)cmnd->personality )->equipment.body |
                              0x70000;
                    break;
                case 3:
                    itemNum = ( (ccSpcParam *)cmnd->personality )->equipment.arm |
                              0x80000;
                    break;
                case 4:
                    itemNum = ( (ccSpcParam *)cmnd->personality )->equipment.leg |
                              0x90000;
                    break;
                }
                ccMsg->Close();
                ChangeMenu( 64 );
                break;
            }
        }
        else if ( ccSys->pad[0].push & PAD_SQUARE )
        {
            ccSeOn( 18 );
            temp[0] = ml->page;
            ccMsg->Close();
            ChangeMenu( 31 );
            break;
        }
        if ( cf )
        {
            str = statusMenuHelp[ml->sx][ml->sy];
            if ( ml->sx > 0 && ml->sy < 11 )
            {
                if ( ml->sy < 8 )
                {
                    sl = ccGetSkillTable( saveData, cmnd->base->id );
                    cf = -1;
                    cfn = 0;
                    for ( int i = 0; i < 20; i++ )
                    {
                        if ( sl[i] >= 0 )
                        {
                            if ( cfn == ( ml->sx - 1 ) * 8 + ml->sy )
                            {
                                cf = sl[i];
                                break;
                            }
                            cfn++;
                        }
                    }
                    if ( cf >= 0 )
                    {
                        spm = ccGetSkillParam( cf );
                        str = spm->str;
                    }
                }
                else if ( ml->sy < 11 )
                {
                    y = ml->sy - 8 + ( ml->sx - 1 ) * 3;
                    i = 0;
                    con = &cmnd->condition;
                    if ( con->drainHP )
                    {
                        if ( y == i )
                        {
                            str = statusBeffStr[0];
                        }
                        i++;
                    }
                    if ( con->drainSP )
                    {
                        if ( y == i )
                        {
                            str = statusBeffStr[1];
                        }
                        i++;
                    }
                    if ( con->critical )
                    {
                        if ( y == i )
                        {
                            str = statusBeffStr[2];
                        }
                        i++;
                    }
                    if ( con->dying )
                    {
                        if ( y == i )
                        {
                            str = statusBeffStr[3];
                        }
                        i++;
                    }
                    if ( con->invincible )
                    {
                        if ( y == i )
                        {
                            str = statusBeffStr[4];
                        }
                    }
                }
            }
            m.emode = 0x100;
            m.str[0] = 0;
            if ( ml->sx > 0 && ml->sy < 11 )
            {
                m.str[1] = ccKanjiStrSeparate( str, 0 );
                m.str[2] = ccKanjiStrSeparate( str, 1 );
                m.str[3] = ccKanjiStrSeparate( str, 2 );
            }
            else
            {
                m.str[1] = ccKanjiStrSeparate( str, 0 );
                m.str[2] = ccKanjiStrSeparate( str, 1 );
                m.str[3] = 0;
            }
            ccMsg->Change( &m, 0, -1, -1 );
            ccSetMessagePos( ccMsg, 39.0f, 334.0f );
        }
        break;
    }
}

// invented name: the most skill points a character has
static inline short ccGetMaxSP( ccChar *c )
{
    return c->maxSP;
}

/*
================
ccMenuCtrl::StatusMenuDisp
================
*/
void ccMenuCtrl::StatusMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    int i;
    int cnum;
    int x;
    int y;
    int n0;
    int n1;
    ccChar *cmnd;
    ccSpcParam *b;
    ccEquipment *equip;
    ccEquipmentParam *eqp;
    int w;
    short sklist[40];
    short *sl;
    ml = &menuList[menu];
    for ( i = 0, y = 0; i < 3; i++ )
    {
        cmnd = ccGetPartyChar( i );
        if ( cmnd )
        {
            if ( y == ml->page )
            {
                cnum = i;
                break;
            }
            y++;
        }
    }
    if ( !cmnd || y != ml->page )
    {
        ml->page = 0;
        cmnd = plw.pw;
        cnum = 0;
    }
    b = (ccSpcParam *)cmnd->personality;
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, 16.0f );
    menuWindow->DispSquare( 29, 16, 0 );
    menuWindow->SetPos( 214.0f, 32.0f );
    menuWindow->DispLineV( 10 );
    menuWindow->SetPos( 46.0f, 260.0f );
    menuWindow->DispLineH( 28 );
    menuWindow->SetPos( 46.0f, 150.0f );
    menuWindow->DispLineH( 10 );
    menuWindow->SetPos( 228.0f, 182.0f );
    menuWindow->DispLineH( 15 );
    SetSpriteColor( itemIcon, 7 );
    itemIcon->SetAlpha( alpha );
    FacePanelDisp( 39.0f, 0.0f, alpha, cnum, cmnd->GetID(), cmnd->GetHP(),
                   cmnd->GetMaxHP(), cmnd->GetSP(), ccGetMaxSP( cmnd ),
                   0x80808080, 0 );
    n0 = 40;
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->ctrl |= 0x10;
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    LevelDisp( 40.0f, 80.0f, b->base.id, 0 );
    equip = &b->equipment;
    str[0] = 0;
    ccKanjiStrcat( str, statusMenuStr[4], 16 );
    if ( equip->weapon != -1 )
    {
        switch ( b->job )
        {
        case 0:
            eqp = ccGetEquipWeapon1Param( equip->weapon );
            break;
        case 1:
            eqp = ccGetEquipWeapon2Param( equip->weapon );
            break;
        case 2:
            eqp = ccGetEquipWeapon3Param( equip->weapon );
            break;
        case 3:
            eqp = ccGetEquipWeapon4Param( equip->weapon );
            break;
        case 4:
            eqp = ccGetEquipWeapon5Param( equip->weapon );
            break;
        case 5:
            eqp = ccGetEquipWeapon6Param( equip->weapon );
            break;
        }
        ccKanjiStrcat( str, eqp->name, 16 );
    }
    else
    {
        ccKanjiStrcat( str, 0, 16 );
    }
    if ( equip->head != -1 )
    {
        ccKanjiStrcat( str, ccGetEquipHeadParam( equip->head )->name, 16 );
    }
    else
    {
        ccKanjiStrcat( str, 0, 16 );
    }
    if ( equip->body != -1 )
    {
        ccKanjiStrcat( str, ccGetEquipBodyParam( equip->body )->name, 16 );
    }
    else
    {
        ccKanjiStrcat( str, 0, 16 );
    }
    if ( equip->arm != -1 )
    {
        ccKanjiStrcat( str, ccGetEquipArmParam( equip->arm )->name, 16 );
    }
    else
    {
        ccKanjiStrcat( str, 0, 16 );
    }
    if ( equip->leg != -1 )
    {
        ccKanjiStrcat( str, ccGetEquipLegParam( equip->leg )->name, 16 );
    }
    else
    {
        ccKanjiStrcat( str, 0, 16 );
    }
    settingKanji[6]->Extract( str );
    settingKanji[6]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[6], 17 );
    settingKanji[6]->SetAlpha( alpha );
    settingKanji[6]->SetPos( 50.0f, 162.0f );
    settingKanji[6]->MakePacket( 0, 1 );
    SetSpriteColor( settingKanji[6], 7 );
    settingKanji[6]->SetAlpha( alpha );
    for ( i = 0; i < 5; i++ )
    {
        settingKanji[6]->SetPos( 66.0f, i * 17 + 180 );
        settingKanji[6]->MakePacket( i + 1, 1 );
    }
    itemIcon->SetSource( 0, 288, 9 );
    itemIcon->SetSize( 14, 16 );
    w = 0;
    switch ( b->job )
    {
    case 0:
        w = 0;
        break;
    case 1:
        w = 3;
        break;
    case 2:
        w = 5;
        break;
    case 3:
        w = 6;
        break;
    case 4:
        w = 7;
        break;
    case 5:
        w = 1;
        break;
    }
    itemIcon->SetPos( 50.0f, 178.0f );
    itemIcon->MakePacket( w, 1 );
    itemIcon->SetPos( 50.0f, 195.0f );
    itemIcon->MakePacket( 9, 1 );
    itemIcon->SetPos( 50.0f, 212.0f );
    itemIcon->MakePacket( 12, 1 );
    itemIcon->SetPos( 50.0f, 229.0f );
    itemIcon->MakePacket( 11, 1 );
    itemIcon->SetPos( 50.0f, 246.0f );
    itemIcon->MakePacket( 13, 1 );
    sl = ccGetSkillTable( saveData, cmnd->base->id );
    for ( i = 0; i < 20; i++ )
    {
        sklist[i * 2] = sl[i];
        sklist[i * 2 + 1] = 7;
    }
    SkillDisp( 220.0f, 30.0f, sklist );
    BeffDisp( 220.0f, 196.0f, ccGetCondition( cmnd ), 0 );
    ParameterDisp( 40.0f, 270.0f, &b->real.battleAbility, 0,
                   &b->real.attribute, 0, &b->real.tolerance, 0 );
    x = 256;
    y = 8;
    menuWindow->SetPos( 256.0f, 16.0f );
    menuWindow->DispButton( 2 );
    settingKanji[7]->Extract( statusMenuStr[5] );
    SetSpriteColor( settingKanji[7], 7 );
    settingKanji[7]->SetAlpha( kanjiAlpha );
    settingKanji[7]->SetClm( 16, 0, 0, 1 );
    settingKanji[7]->SetPos( 270.0f, 8.0f );
    settingKanji[7]->MakePacket( 0, 1 );
    if ( ccPartyManager.num > 1 )
    {
        y = 200;
        menuWindow->SetPos( 24.0f, 200.0f );
        menuWindow->DispButton( 4 );
        menuWindow->SetPos( 24.0f, 224.0f );
        menuWindow->DispButton( 13 );
        x = 488;
        menuWindow->SetPos( 488.0f, 200.0f );
        menuWindow->DispButton( 6 );
        menuWindow->SetPos( 488.0f, 224.0f );
        menuWindow->DispButton( 12 );
    }
    n1 = ml->sx;
    if ( n1 == 0 && ml->sy < 5 )
    {
        x = 40;
        y = ml->sy * 17 + 179;
        n0 = 10;
    }
    else if ( n1 > 0 && ml->sy < 8 )
    {
        x = ( n1 - 1 ) * 126 + 221;
        y = ml->sy * 17 + 47;
        n0 = 7;
    }
    else if ( n1 > 0 && ml->sy < 11 )
    {
        x = ( n1 - 1 ) * 126 + 221;
        y = ( ml->sy - 8 ) * 17 + 213;
        n0 = 7;
    }
    else if ( ml->sy >= 11 )
    {
        if ( n1 >= 2 )
        {
            x = ( n1 - 2 ) * 90 + 292;
            y = ( ml->sy - 11 ) * 17 + 287;
            n0 = 4;
        }
        else
        {
            x = n1 * 126 + 40;
            y = ( ml->sy - 11 ) * 17 + 287;
            n0 = 6;
        }
    }
    menuWindow->DispSelectCursol( x, y, n0, ml->sy + n1 * 10, alpha, 3 );
}

static void ccEquipChangeMenuSub( int spcNum, ccCondition *con,
                                  ccCharParamElement *real, short *sklist,
                                  int ca, int sid );

/*
================
ccMenuCtrl::EquipmentMenu
================
*/
void ccMenuCtrl::EquipmentMenu()
{
    ccMenuList *ml;
    int eid[40];
    int i;
    ccItemList *il;
    int ca;
    int caw;
    int elv;
    int ln;
    ccSpcChar *spc;
    ccSpcParam *b;
    int cf;
    char *strw;
    ccCondition con;
    ccCharParamElement real;
    short sklist[20][2];
    int sid;
    char *str;
    ccSkillParam *spm;
    int y;
    ccCondition *cono;
    ccMsgData m;


    ml = &menuList[menu];
    il = saveData->GetItemList( equipSpcNum );
    elv = 0;
    ln = ccSpcManager.CheckSpc( equipSpcNum );
    spc = ccSpcManager.registry[ln].charPtr;
    b = ccGetSpcData( saveData, equipSpcNum );
    switch ( b->job )
    {
    case 0:
        caw = 0;
        elv = 2;
        break;
    case 1:
        caw = 1;
        elv = 3;
        break;
    case 2:
        caw = 2;
        elv = 3;
        break;
    case 3:
        caw = 3;
        elv = 3;
        break;
    case 4:
        caw = 4;
        elv = 2;
        break;
    case 5:
        caw = 5;
        elv = 1;
        break;
    }
    ca = ml->page == 0 ? caw : ml->page + 5;
    sid = saveData->GetEquipmentNum( equipSpcNum, ca );
    ml->my = 0;
    for ( i = 0; i < 40; i++ )
    {
        eid[i] = -1;
        if ( il->category == ca && il->id != sid &&
             ccGetEquipParam( ca, il->id )->level <= elv )
        {
            eid[ml->my] = il->id;
            ml->my++;
        }
        il++;
    }
    cf = 0;
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        if ( ml->my > 8 )
        {
            ml->y = 8;
        }
        else
        {
            ml->y = ml->my;
        }
        if ( firstTime )
        {
            ml->select = -1;
            ml->index = 0;
            ml->sx = 0;
            ml->sy = 0;
            ml->dy = 0;
            firstTime = 0;
        }
        proccess++;
        cf = 1;
    case 1:
        i = ml->page;
        if ( ccSys->pad[0].push & 8 )
        {
            ccSeOn( 17 );
            ml->page++;
            if ( ml->page > 4 )
            {
                ml->page = 0;
            }
            cf++;
        }
        else if ( ccSys->pad[0].push & 4 )
        {
            ccSeOn( 17 );
            ml->page--;
            if ( ml->page < 0 )
            {
                ml->page = 4;
            }
            cf++;
        }
        if ( ml->page == 0 )
        {
            ca = caw;
        }
        else
        {
            ca = ml->page + 5;
        }
        if ( i != ml->page )
        {
            ml->select = -1;
            ml->index = 0;
            ml->sx = 0;
            ml->sy = 0;
            ml->dy = 0;
            sid = saveData->GetEquipmentNum( equipSpcNum, ca );
            ml->my = 0;
            il = saveData->GetItemList( equipSpcNum );
            for ( i = 0; i < 40; i++ )
            {
                eid[i] = -1;
                if ( il->category == ca && il->id != sid &&
                     ccGetEquipParam( ca, il->id )->level <= elv )
                {
                    eid[ml->my] = il->id;
                    ml->my++;
                }
                il++;
            }
            if ( ml->my > 8 )
            {
                ml->y = 8;
            }
            else
            {
                ml->y = ml->my;
            }
        }
        switch ( ml->index )
        {
        case 0:
            if ( ccSys->pad[0].repeat & 0x2000 )
            {
                ml->index = 2;
                ml->sx = 1;
                ml->sy = 0;
                ccSeOn( 17 );
                cf++;
            }
            else if ( ccSys->pad[0].repeat & 0x4000 )
            {
                if ( ml->my > 0 )
                {
                    ml->index = 1;
                    ml->select = 0;
                    ccSeOn( 17 );
                }
                else
                {
                    ml->index = 2;
                    ml->sx = 0;
                    ml->sy = 11;
                    ccSeOn( 17 );
                }
                cf++;
            }
            break;
        case 1:
            if ( ccSys->pad[0].repeat & 0x2000 )
            {
                ml->index = 2;
                ml->sx = 1;
                ml->sy = 0;
                ccSeOn( 17 );
                cf++;
            }
            else if ( ml->select == 0 && ( ccSys->pad[0].repeat & 0x1000 ) )
            {
                ml->index = 0;
                ml->select = -1;
                ccSeOn( 17 );
                cf++;
            }
            else if ( ml->select >= ml->my - 1 &&
                      ( ccSys->pad[0].repeat & 0x4000 ) )
            {
                ml->index = 2;
                ml->sx = 0;
                ml->sy = 11;
                ccSeOn( 17 );
                cf++;
            }
            else
            {
                SelectScr( 0, 2, 0 );
            }
            break;
        case 2:
            if ( ml->sx > 0 && ml->sy < 8 )
            {
                if ( ccSys->pad[0].repeat & 0x2000 )
                {
                    ml->sx++;
                    if ( ml->sx > 2 )
                    {
                        ml->sx = 2;
                    }
                    else
                    {
                        ccSeOn( 17 );
                        cf++;
                    }
                }
                else if ( ccSys->pad[0].repeat & 0x8000 )
                {
                    ml->sx--;
                    ccSeOn( 17 );
                    if ( ml->sx <= 0 )
                    {
                        if ( ml->my <= 0 || ml->select < 0 )
                        {
                            ml->index = 0;
                            ml->select = -1;
                        }
                        else
                        {
                            ml->index = 1;
                        }
                    }
                    cf++;
                }
                else if ( ccSys->pad[0].repeat & 0x1000 )
                {
                    ml->sy--;
                    if ( ml->sy < 0 )
                    {
                        ml->sy = 0;
                    }
                    else
                    {
                        ccSeOn( 17 );
                        cf++;
                    }
                }
                else if ( ccSys->pad[0].repeat & 0x4000 )
                {
                    ccSeOn( 17 );
                    ml->sy++;
                    cf++;
                }
            }
            else if ( ml->sx > 0 && ml->sy < 11 )
            {
                if ( ccSys->pad[0].repeat & 0x2000 )
                {
                    ml->sx++;
                    if ( ml->sx > 2 )
                    {
                        ml->sx = 2;
                    }
                    else
                    {
                        ccSeOn( 17 );
                        cf++;
                    }
                }
                else if ( ccSys->pad[0].repeat & 0x8000 )
                {
                    ml->sx--;
                    ccSeOn( 17 );
                    if ( ml->sx <= 0 )
                    {
                        if ( ml->my <= 0 || ml->select < 0 )
                        {
                            ml->index = 0;
                            ml->select = -1;
                        }
                        else
                        {
                            ml->index = 1;
                        }
                    }
                    cf++;
                }
                else if ( ccSys->pad[0].repeat & 0x1000 )
                {
                    ccSeOn( 17 );
                    ml->sy--;
                    cf++;
                }
                else if ( ccSys->pad[0].repeat & 0x4000 )
                {
                    ccSeOn( 17 );
                    ml->sy++;
                    if ( ml->sy > 10 )
                    {
                        ml->sx++;
                        ml->sy = 11;
                    }
                    cf++;
                }
            }
            else if ( ml->sy >= 11 )
            {
                if ( ccSys->pad[0].repeat & 0x2000 )
                {
                    ml->sx++;
                    if ( ml->sx > 3 )
                    {
                        ml->sx = 3;
                    }
                    else
                    {
                        ccSeOn( 17 );
                        cf++;
                    }
                }
                else if ( ccSys->pad[0].repeat & 0x8000 )
                {
                    ml->sx--;
                    if ( ml->sx < 0 )
                    {
                        ml->sx = 0;
                    }
                    else
                    {
                        ccSeOn( 17 );
                        cf++;
                    }
                }
                else if ( ccSys->pad[0].repeat & 0x1000 )
                {
                    ccSeOn( 17 );
                    ml->sy--;
                    if ( ml->sy < 11 )
                    {
                        if ( ml->sx < 2 )
                        {
                            if ( ml->my > 0 )
                            {
                                ml->index = 1;
                                ml->select = ml->my - 1;
                            }
                            else
                            {
                                ml->index = 0;
                                ml->select = -1;
                            }
                        }
                        else
                        {
                            ml->sx--;
                            ml->sy = 10;
                        }
                    }
                    cf++;
                }
                else if ( ccSys->pad[0].repeat & 0x4000 )
                {
                    ml->sy++;
                    if ( ml->sy > 14 )
                    {
                        ml->sy = 14;
                    }
                    else
                    {
                        ccSeOn( 17 );
                        cf++;
                    }
                }
            }
            break;
        }
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->index == 1 )
            {
                if ( eid[ml->select] >= 0 )
                {
                    ccSeOn( 18 );
                    if ( saveData->GetItemNum( equipSpcNum, ca, sid ) >= 99 )
                    {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess = 10;
                        break;
                    }
                    if ( saveData->GetItemSlot( equipSpcNum ) < 0 &&
                         saveData->GetItemNum( equipSpcNum, ca, sid ) <= 0 &&
                         saveData->GetItemNum( equipSpcNum, ca,
                                               eid[ml->select] ) >= 2 )
                    {
                        menuStatus = 3;
                        waitCount = 0;
                        proccess = 10;
                        break;
                    }
                    saveData->DelItem( equipSpcNum, ca, eid[ml->select], 1 );
                    saveData->AddItem( equipSpcNum, ca, sid, 1 );
                    saveData->ChangeEquipment( equipSpcNum, ca,
                                               eid[ml->select] );
                    spc->CalcReal( 1 );
                    tscb = ccStartThread( (void (*)( void * ))ccThEquipMenu,
                                          34, 2048 );
                    tscb->SetParam( 0, 1 );
                    tscb->SetParam( 1, ca );
                    tscb->SetParam( 2, ln );
                    tscb->SetParam( 3, eid[ml->select] );
                    ml->index = 0;
                    ml->select = -1;
                    ml->dy = 0;
                    sid = saveData->GetEquipmentNum( equipSpcNum, ca );
                    cf++;
                    proccess++;
                }
            }
        }
        else if ( ccSys->pad[0].push & 0x10 )
        {
            if ( ml->index == 0 )
            {
                itemNum = ( ca << 16 ) | sid;
            }
            else if ( ml->index == 1 )
            {
                itemNum = ( ca << 16 ) | eid[ml->select];
            }
            else
            {
                break;
            }
            ccMsg->Close();
            ccSeOn( 18 );
            ChangeMenu( 64 );
        }
        break;
    case 2:
        if ( tscb )
        {
            if ( !tscb->param[0] )
            {
                ccDeleteThread( tscb );
                proccess--;
            }
        }
        else
        {
            proccess--;
        }
    case 10:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            strw = equipMenuWarn[waitCount];
            ccOpenHelp( ccKanjiStrSeparate( strw, 0 ),
                        ccKanjiStrSeparate( strw, 1 ),
                        ccKanjiStrSeparate( strw, 2 ) );
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 0;
        }
        break;
    }
    if ( cf )
    {
        sid = ml->select < 0 ? sid : eid[ml->select];
        ccEquipChangeMenuSub( equipSpcNum, &con, &real, (short *)sklist, ca,
                              sid );
        str = statusMenuHelp[ml->sx][ml->sy];
        if ( ml->sx > 0 && ml->sy < 11 )
        {
            if ( ml->sy < 8 )
            {
                int id = sklist[( ml->sx - 1 ) * 8 + ml->sy][0];

                if ( id >= 0 )
                {
                    spm = ccGetSkillParam( id );
                    str = spm->str;
                }
            }
            else if ( ml->sy < 11 )
            {
                y = ( ml->sx - 1 ) * 3 + ( ml->sy - 8 );
                i = 0;
                cono = ccGetCondition( spc );
                if ( con.drainHP || cono->drainHP )
                {
                    if ( y == i )
                    {
                        str = statusBeffStr[0];
                    }
                    i++;
                }
                if ( con.drainSP || cono->drainSP )
                {
                    if ( y == i )
                    {
                        str = statusBeffStr[1];
                    }
                    i++;
                }
                if ( con.critical || cono->critical )
                {
                    if ( y == i )
                    {
                        str = statusBeffStr[2];
                    }
                    i++;
                }
                if ( con.dying || cono->dying )
                {
                    if ( y == i )
                    {
                        str = statusBeffStr[3];
                    }
                    i++;
                }
                if ( con.invincible || cono->invincible )
                {
                    if ( y == i )
                    {
                        str = statusBeffStr[4];
                    }
                }
            }
        }
        else
        {
            if ( ml->index < 2 )
            {
                str = statusMenuHelp[4][ml->index];
            }
        }
        m.emode = 256;
        m.str[0] = 0;
        if ( ml->sx > 0 && ml->sy < 11 )
        {
            m.str[1] = ccKanjiStrSeparate( str, 0 );
            m.str[2] = ccKanjiStrSeparate( str, 1 );
            m.str[3] = ccKanjiStrSeparate( str, 2 );
        }
        else
        {
            m.str[1] = ccKanjiStrSeparate( str, 0 );
            m.str[2] = ccKanjiStrSeparate( str, 1 );
            m.str[3] = 0;
        }
        ccMsg->Change( &m, 0, -1, -1 );
        ccSetHelpPos( ccMsg, 39.0f, 334.0f );
    }
}


/*
================
ccMenuCtrl::EquipmentMenuDisp
================
*/
void ccMenuCtrl::EquipmentMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    int eid[40];
    ccCondition con;
    ccCharParamElement real;
    short sklist[20][2];
    int n1;
    int n0;
    int x;
    int y;
    int my;
    int id;
    ccSpcChar *spc;
    ccSpcParam *b;
    int elv;
    int caw;
    int ca;
    ccItemList *il;
    ml = &menuList[menu];
    il = saveData->GetItemList( equipSpcNum );
    elv = 0;
    spc = ccSpcManager.registry[ccSpcManager.CheckSpc( equipSpcNum )].charPtr;
    b = ccGetSpcData( saveData, equipSpcNum );
    switch ( b->job )
    {
    case 0:
        caw = 0;
        elv = 2;
        break;
    case 1:
        caw = 1;
        elv = 3;
        break;
    case 2:
        caw = 2;
        elv = 3;
        break;
    case 3:
        caw = 3;
        elv = 3;
        break;
    case 4:
        caw = 4;
        elv = 2;
        break;
    case 5:
        caw = 5;
        elv = 1;
        break;
    }
    // EquipmentMenu's choice of the category, its value in ca not read here:
    // the empty branch of the first arm is in retail
    if ( ml->page == 0 )
    {
        ca = caw;
    }
    else
    {
        caw = ml->page + 5;
    }
    id = saveData->GetEquipmentNum( equipSpcNum, caw );
    my = 0;
    for ( int i = 0; i < 40; i++ )
    {
        eid[i] = -1;
        if ( il->category == caw && il->id != id &&
             ccGetEquipParam( caw, il->id )->level <= elv )
        {
            eid[my] = il->id;
            my++;
        }
        il++;
    }
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, 16.0f );
    menuWindow->DispSquare( 29, 16, 0 );
    menuWindow->SetPos( 214.0f, 32.0f );
    menuWindow->DispLineV( 10 );
    menuWindow->SetPos( 46.0f, 260.0f );
    menuWindow->DispLineH( 28 );
    menuWindow->SetPos( 46.0f, 68.0f );
    menuWindow->DispLineH( 10 );
    menuWindow->SetPos( 228.0f, 182.0f );
    menuWindow->DispLineH( 15 );
    SetSpriteColor( itemIcon, 7 );
    itemIcon->SetAlpha( alpha );
    n0 = 40;
    strcpy( str, equipChangeStr[ml->page] );
    SetSpriteColor( settingKanji[6], 17 );
    settingKanji[6]->SetAlpha( alpha );
    settingKanji[6]->SetClm( 16, 0, 0, 1 );
    settingKanji[6]->SetPos( 50.0f, 30.0f );
    settingKanji[6]->MakePacket( 0, 1 );
    settingKanji[6]->SetPos( 116.0f, 30.0f );
    settingKanji[6]->MakePacket( 1, 1 );
    settingKanji[6]->SetPos( 50.0f, 86.0f );
    settingKanji[6]->MakePacket( 2, 1 );
    settingKanji[6]->SetPos( 116.0f, 86.0f );
    settingKanji[6]->MakePacket( 3, 1 );
    SetSpriteColor( settingKanji[6], 7 );
    settingKanji[6]->SetAlpha( alpha );
    ccKanjiStrcat( str, ccGetEquipParam( caw, id )->name, 16 );
    if ( ml->index == 0 )
    {
        menuWindow->DispSelectCursol( 40.0f, 50.0f, 10, ml->index * 100, alpha,
                                      3 );
    }
    settingKanji[6]->SetPos( 66.0f, 50.0f );
    settingKanji[6]->MakePacket( 4, 1 );
    itemIcon->SetSource( 0, 288, 9 );
    itemIcon->SetSize( 14, 16 );
    itemIcon->SetPos( 50.0f, 48.0f );
    itemIcon->MakePacket( ccGetItemIcon( caw, id ), 1 );
    settingKanji[6]->Extract( str );
    if ( ml->y < ml->my )
    {
        menuWindow->SetType( 1 );
        menuWindow->SetPos( 50.0f, 90.0f );
        menuWindow->DispScrollBar( 10, ml->y, ml->dy, ml->my );
    }
    SetSpriteColor( menuKanji, 7 );
    menuKanji->SetAlpha( alpha );
    menuKanji->SetClm( 16, 0, 0, 1 );
    menuKanji->SetAlpha( alpha );
    str[0] = 0;
    int num = 0;
    for ( int i = 0; i < my; i++ )
    {
        if ( i >= ml->dy )
        {
            ccKanjiStrcat( str, ccGetEquipParam( caw, eid[i] )->name, 16 );
            if ( ml->index == 1 && num == ml->select - ml->dy )
            {
                menuWindow->DispSelectCursol( 40.0f, num * 19 + 106, 10,
                                              ml->select + ml->index * 100,
                                              alpha, 3 );
            }
            menuKanji->SetPos( 66.0f, num * 19 + 106 );
            menuKanji->MakePacket( num, 1 );
            itemIcon->SetAlpha( alpha );
            itemIcon->SetPos( 50.0f, num * 19 + 104 );
            itemIcon->MakePacket( ccGetItemIcon( caw, eid[i] ), 1 );
            num++;
        }
        if ( num >= ml->y )
        {
            break;
        }
    }
    menuKanji->Extract( str );
    int sid = eid[ml->select];
    if ( ml->select < 0 )
    {
        sid = id;
    }
    ccEquipChangeMenuSub( equipSpcNum, &con, &real, (short *)sklist, caw, sid );
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->ctrl |= 0x10;
    menuWindow->SetType( 1 );
    SkillDisp( 220.0f, 30.0f, (short *)sklist );
    x = 220;
    y = 196;
    BeffDisp( 220.0f, 196.0f, ccGetCondition( spc ), &con );
    ParameterDisp( 40.0f, 270.0f, &real.battleAbility, &b->real.battleAbility,
                   &real.attribute, &b->real.attribute, &real.tolerance,
                   &b->real.tolerance );
    if ( ml->index == 2 )
    {
        n1 = ml->sx;
        if ( n1 > 0 && ml->sy < 8 )
        {
            x = ( n1 - 1 ) * 126 + 221;
            y = ml->sy * 17 + 47;
            n0 = 7;
        }
        else if ( n1 > 0 && ml->sy < 11 )
        {
            x = ( n1 - 1 ) * 126 + 221;
            y = ( ml->sy - 8 ) * 17 + 213;
            n0 = 7;
        }
        else if ( ml->sy >= 11 )
        {
            if ( n1 >= 2 )
            {
                x = ( n1 - 2 ) * 90 + 292;
                y = ( ml->sy - 11 ) * 17 + 287;
                n0 = 4;
            }
            else
            {
                x = n1 * 126 + 40;
                y = ( ml->sy - 11 ) * 17 + 287;
                n0 = 6;
            }
        }
        menuWindow->DispSelectCursol( x, y, n0,
                                      ml->index * 100 + n1 * 10 + ml->sy, alpha,
                                      3 );
    }
    menuWindow->SetPos( 24.0f, 200.0f );
    menuWindow->DispButton( 4 );
    menuWindow->SetPos( 24.0f, 224.0f );
    menuWindow->DispButton( 13 );
    menuWindow->SetPos( 488.0f, 200.0f );
    menuWindow->DispButton( 6 );
    menuWindow->SetPos( 488.0f, 224.0f );
    menuWindow->DispButton( 12 );
}

/*
================
ccThEquipMenu
================
*/
static void ccThEquipMenu( ccTscb *tscb )
{
    tscb->mask |= 2;
    tscb->SetName( "EQUIP CHANGE" );
    ccSpcManager.ChangeEquip( tscb->GetParam( 1 ), tscb->GetParam( 2 ),
                              tscb->GetParam( 3 ) );
    tscb->param[0] = 0;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccEquipChangeMenuSub
================
*/
static void ccEquipChangeMenuSub( int spcNum, ccCondition *con, ccCharParamElement *real, short *sklist, int ca, int sid )
{
    ccEquipmentParam *eqp;
    int df;
    int i;
    int sn = spcNum;
    int ix;
    short sln[20];
    ccCharParamElement tune;
    short *sl;
    ccSpcParam *b;

    b = ccGetSpcData( saveData, sn );
    ccEquipment eq = b->equipment;
    sl = ccGetSkillTable( saveData, sn );
    for ( int i = 0; i < 20; i++ )
    {
        sln[i] = sl[i];
        sklist[i * 2] = -1;
    }
    ccChangeEquipment( &eq, sln, ca, sid, b );
    ix = 0;
    for ( int i = 0; i < 20; i++ )
    {
        if ( sl[i] > 0 )
        {
            sklist[ix * 2] = sl[i];
            sklist[ix * 2 + 1] = 23;
            for ( int j = 0; j < 20; j++ )
            {
                if ( sl[i] == sln[j] )
                {
                    sklist[ix * 2 + 1] = 7;
                    break;
                }
            }
            if ( ++ix >= 20 )
            {
                break;
            }
        }
    }
    for ( int i = 0; i < 20; i++ )
    {
        if ( sln[i] > 0 )
        {
            df = 0;
            for ( int j = 0; j < 20; j++ )
            {
                if ( sln[i] == sl[j] )
                {
                    df = 1;
                    break;
                }
            }
            if ( !df )
            {
                sklist[ix * 2] = sln[i];
                sklist[ix * 2 + 1] = 20;
                if ( ++ix >= 20 )
                {
                    break;
                }
            }
        }
    }
    con->drainHP = 0;
    con->drainSP = 0;
    con->critical = 0;
    con->dying = 0;
    con->invincible = 0;
    eqp = ccGetEquipHeadParam( eq.head );
    ccSetBeffToCondition( con, &eqp->beff );
    eqp = ccGetEquipBodyParam( eq.body );
    ccSetBeffToCondition( con, &eqp->beff );
    eqp = ccGetEquipArmParam( eq.arm );
    ccSetBeffToCondition( con, &eqp->beff );
    eqp = ccGetEquipLegParam( eq.leg );
    ccSetBeffToCondition( con, &eqp->beff );
    switch ( b->job )
    {
    case 0:
        eqp = ccGetEquipWeapon1Param( eq.weapon );
        break;
    case 1:
        eqp = ccGetEquipWeapon2Param( eq.weapon );
        break;
    case 2:
        eqp = ccGetEquipWeapon3Param( eq.weapon );
        break;
    case 3:
        eqp = ccGetEquipWeapon4Param( eq.weapon );
        break;
    case 4:
        eqp = ccGetEquipWeapon5Param( eq.weapon );
        break;
    case 5:
        eqp = ccGetEquipWeapon6Param( eq.weapon );
        break;
    }
    ccSetBeffToCondition( con, &eqp->beff );
    *real = b->elm;
    eqp = ccGetEquipHeadParam( eq.head );
    tune = eqp->elm;
    eqp = ccGetEquipBodyParam( eq.body );
    ccAddParamElement( &tune, &eqp->elm, 999, -999 );
    eqp = ccGetEquipLegParam( eq.leg );
    ccAddParamElement( &tune, &eqp->elm, 999, -999 );
    eqp = ccGetEquipArmParam( eq.arm );
    ccAddParamElement( &tune, &eqp->elm, 999, -999 );
    switch ( b->job )
    {
    case 0:
        eqp = ccGetEquipWeapon1Param( eq.weapon );
        break;
    case 1:
        eqp = ccGetEquipWeapon2Param( eq.weapon );
        break;
    case 2:
        eqp = ccGetEquipWeapon3Param( eq.weapon );
        break;
    case 3:
        eqp = ccGetEquipWeapon4Param( eq.weapon );
        break;
    case 4:
        eqp = ccGetEquipWeapon5Param( eq.weapon );
        break;
    case 5:
        eqp = ccGetEquipWeapon6Param( eq.weapon );
        break;
    }
    ccAddParamElement( &tune, &eqp->elm, 999, -999 );
    ccAddParamElement( real, &tune, 999, -999 );
    ccAddParamElement( real, &b->temp, 999, -999 );
}

/*
================
ccMenuCtrl::EquipStatusMenu
================
*/
void ccMenuCtrl::EquipStatusMenu()
{
    ccMenuList *ml;
    int i;
    ccMsgData m;
    char *str;
    ccSkillParam *spm;
    int y;
    ccBattleEffect *con;

    ml = &menuList[menu];
    i = 0;
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        ml->sx = 0;
        ml->sy = 0;
        i = 1;
        proccess++;
    case 1:
        if ( ml->sx == 0 && ml->sy == 0 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                ml->sy = 0;
                ccSeOn( 17 );
                i++;
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ccSeOn( 17 );
                ml->sy = 6;
                i++;
            }
        }
        else if ( ml->sx > 0 && ml->sy < 3 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                if ( ml->sx > 2 )
                {
                    ml->sx = 2;
                }
                else
                {
                    ccSeOn( 17 );
                    i++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                ml->sx--;
                if ( ml->sx <= 0 )
                {
                    ml->sx = 0;
                    ml->sy = 0;
                }
                ccSeOn( 17 );
                i++;
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ml->sy--;
                if ( ml->sy < 0 )
                {
                    ml->sy = 0;
                }
                else
                {
                    ccSeOn( 17 );
                    i++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ccSeOn( 17 );
                ml->sy++;
                i++;
            }
        }
        else if ( ml->sx > 0 && ml->sy < 6 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                if ( ml->sx > 2 )
                {
                    ml->sx = 2;
                }
                else
                {
                    ccSeOn( 17 );
                    i++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                ml->sx--;
                if ( ml->sx <= 0 )
                {
                    ml->sx = 0;
                    ml->sy = 0;
                }
                ccSeOn( 17 );
                i++;
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ccSeOn( 17 );
                ml->sy--;
                i++;
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ccSeOn( 17 );
                ml->sy++;
                if ( ml->sy > 5 )
                {
                    ml->sx++;
                    ml->sy = 6;
                }
                i++;
            }
        }
        else if ( ml->sy >= 6 )
        {
            if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                ml->sx++;
                if ( ml->sx > 3 )
                {
                    ml->sx = 3;
                }
                else
                {
                    ccSeOn( 17 );
                    i++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                ml->sx--;
                if ( ml->sx < 0 )
                {
                    ml->sx = 0;
                }
                else
                {
                    ccSeOn( 17 );
                    i++;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_UP )
            {
                ccSeOn( 17 );
                ml->sy--;
                if ( ml->sy < 6 )
                {
                    if ( ml->sx < 2 )
                    {
                        ml->sx = 0;
                        ml->sy = 0;
                    }
                    else
                    {
                        ml->sx--;
                        ml->sy = 5;
                    }
                }
                i++;
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                ml->sy++;
                if ( ml->sy > 9 )
                {
                    ml->sy = 9;
                }
                else
                {
                    ccSeOn( 17 );
                    i++;
                }
            }
        }
        if ( ccPushCancel() )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        if ( i )
        {
            m.emode = 0x100;
            if ( ml->sx == 0 && ml->sy == 0 )
            {
                ccSetItemHelp( &m, itemNum >> 16, itemNum & 0xffff );
                m.str[3] = 0;
                ccMsg->Change( &m, 0, -1, -1 );
            }
            else
            {
                str = statusMenuHelp[ml->sx][ml->sy + 5];
                if ( ml->sx > 0 && ml->sy < 6 )
                {
                    if ( ml->sy < 3 )
                    {
                        ccEquipmentParam *e = ccGetEquipParam( itemNum );

                        if ( ml->sx == 1 && e->skillID[ml->sy] >= 0 )
                        {
                            spm = ccGetSkillParam( e->skillID[ml->sy] );
                            str = spm->str;
                        }
                    }
                    else if ( ml->sy < 6 )
                    {
                        y = ml->sy - 3 + ( ml->sx - 1 ) * 3;
                        i = 0;
                        ccEquipmentParam *e = ccGetEquipParam( itemNum );

                        con = &e->beff;
                        if ( con->drainHP )
                        {
                            if ( y == i )
                            {
                                str = statusBeffStr[0];
                            }
                            i++;
                        }
                        if ( con->drainSP )
                        {
                            if ( y == i )
                            {
                                str = statusBeffStr[1];
                            }
                            i++;
                        }
                        if ( con->critical )
                        {
                            if ( y == i )
                            {
                                str = statusBeffStr[2];
                            }
                            i++;
                        }
                        if ( con->dying )
                        {
                            if ( y == i )
                            {
                                str = statusBeffStr[3];
                            }
                            i++;
                        }
                        if ( con->invincible )
                        {
                            if ( y == i )
                            {
                                str = statusBeffStr[4];
                            }
                        }
                    }
                }
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate( str, 0 );
                m.str[2] = ccKanjiStrSeparate( str, 1 );
                if ( ml->sx > 0 && ml->sy < 6 )
                {
                    m.str[3] = ccKanjiStrSeparate( str, 2 );
                }
                else
                {
                    m.str[3] = 0;
                }
                ccMsg->Change( &m, 0, -1, -1 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::EquipStatusMenuDisp
================
*/
void ccMenuCtrl::EquipStatusMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    short sklist[40];
    int i;
    int x;
    int y;
    int n0;
    int n1;
    ccEquipmentParam *eqp;
    short *sl;

    ml = &menuList[menu];
    i = 0;
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, 58.0f );
    menuWindow->DispSquare( 29, 12, 0 );
    menuWindow->SetPos( 214.0f, 70.0f );
    menuWindow->DispLineV( 6 );
    menuWindow->SetPos( 46.0f, 217.0f );
    menuWindow->DispLineH( 28 );
    menuWindow->SetPos( 228.0f, 139.0f );
    menuWindow->DispLineH( 15 );
    SetSpriteColor( itemIcon, 7 );
    itemIcon->SetAlpha( alpha );
    n0 = 40;
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->ctrl |= 0x10;
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    eqp = ccGetEquipParam( itemNum );
    str[0] = 0;
    ccKanjiStrcat( str, statusMenuStr[4], 16 );
    ccKanjiStrcat( str, eqp->name, 16 );
    settingKanji[6]->Extract( str );
    settingKanji[6]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[6], 17 );
    settingKanji[6]->SetAlpha( alpha );
    settingKanji[6]->SetPos( 50.0f, 72.0f );
    settingKanji[6]->MakePacket( 0, 1 );
    SetSpriteColor( settingKanji[6], 7 );
    settingKanji[6]->SetAlpha( alpha );
    settingKanji[6]->SetPos( 66.0f, 90.0f );
    settingKanji[6]->MakePacket( 1, 1 );
    itemIcon->SetSource( 0, 288, 9 );
    itemIcon->SetSize( 14, 16 );
    itemIcon->SetPos( 50.0f, 88.0f );
    itemIcon->MakePacket( ccGetItemIcon( itemNum >> 16, itemNum & 0xffff ),
                          1 );
    sl = eqp->skillID;
    for ( i = 0; i < 20; i++ )
    {
        sklist[i * 2] = -1;
        sklist[i * 2 + 1] = 7;
    }
    sklist[0] = sl[0];
    sklist[2] = sl[1];
    sklist[4] = sl[2];
    SkillDisp( 220.0f, 72.0f, sklist );
    x = 220;
    y = 153;
    BeffDisp( x, y, &eqp->beff, 0 );
    ParameterDisp( 40.0f, 227.0f, &eqp->elm.battleAbility, 0,
                   &eqp->elm.attribute, 0, &eqp->elm.tolerance, 0 );
    n1 = ml->sx;
    if ( n1 == 0 && ml->sy == 0 )
    {
        x = 40;
        y = 89;
        n0 = 10;
    }
    else if ( n1 > 0 && ml->sy < 3 )
    {
        x = ( n1 - 1 ) * 126 + 221;
        y = ml->sy * 17 + 89;
        n0 = 7;
    }
    else if ( n1 > 0 && ml->sy < 6 )
    {
        x = ( n1 - 1 ) * 126 + 221;
        y = ( ml->sy - 3 ) * 17 + 170;
        n0 = 7;
    }
    else if ( ml->sy >= 6 )
    {
        if ( n1 >= 2 )
        {
            x = ( n1 - 2 ) * 90 + 292;
            y = ( ml->sy - 6 ) * 17 + 244;
            n0 = 4;
        }
        else
        {
            x = n1 * 126 + 40;
            y = ( ml->sy - 6 ) * 17 + 244;
            n0 = 6;
        }
    }
    menuWindow->DispSelectCursol( x, y, n0, ml->sy + n1 * 10, alpha, 3 );
}

/*
================
ccMenuCtrl::PartyMenu
================
*/
void ccMenuCtrl::PartyMenu()
{
    ccMsgData m;
    char *strh;
    int i;
    int pn;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        if ( game->area )
        {
            ml->disp = 4;
            ccOpenHelp( partyMenuWarn[0], 0 );
            proccess = 10;
            break;
        }
        if ( ccPartyManager.num < 2 )
        {
            reverseHead &= ~1;
            reverseHead |= 6;
        }
        else if ( ccPartyManager.num == 3 )
        {
            reverseHead |= 1;
            reverseHead &= ~6;
        }
        ml->disp = 7;
        ExtractChoices();
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        proccess++;
        break;
    case 1:
        Select( 0, 0, 1 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            ChangeMenu();
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    }
    if ( proccess < 2 )
    {
        strh = partyMenuHelp[ml->select];
        m.emode = 256;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( strh, 0 );
        m.str[2] = ccKanjiStrSeparate( strh, 1 );
        m.str[3] = ccKanjiStrSeparate( strh, 2 );
        ccMsg->DispMsg( &m, 0 );
    }
}

static void ccThPartyAdd( ccTscb *tscb );

// invented name: whether the character has been called to the party
static inline int ccCheckPartyCall( ccSaveData *save, int id )
{
    return save->partyMemberCall & ( 1 << id );
}

// invented name: whether the character can be added: met, and not in the party
static inline int ccCheckAddMember( int id )
{
    int flag = 0;

    if ( saveData->partyMemberFlag & ( 1 << id ) )
    {
        if ( ccPartyManager.CheckMemberID( id ) == -1 )
        {
            flag = 1;
        }
    }
    return flag;
}

/*
================
ccMenuCtrl::PartyInMenu
================
*/
void ccMenuCtrl::PartyInMenu()
{
    ccMenuList *ml;
    int y;
    int i;
    char str[145];
    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        if ( ccPartyManager.num >= 3 )
        {
            ccOpenHelp( ccKanjiStrSeparate( partyMenuWarn[2], 0 ),
                        ccKanjiStrSeparate( partyMenuWarn[2], 1 ),
                        ccKanjiStrSeparate( partyMenuWarn[2], 2 ) );
            proccess = 10;
        }
        else
        {
            ml->my = 0;
            for ( i = 0; i < 18; i++ )
            {
                if ( ccCheckAddMember( i ) )
                {
                    ml->my++;
                }
            }
            if ( ml->my == 0 )
            {
                ccOpenHelp( ccKanjiStrSeparate( partyMenuWarn[3], 0 ),
                            ccKanjiStrSeparate( partyMenuWarn[3], 1 ) );
                proccess = 10;
            }
            else
            {
                ml->index = 0;
                ml->dy = 0;
                proccess++;
            }
        }
        break;
    case 1:
        ml->select = ml->index;
        if ( ml->my > 8 )
        {
            ml->y = 8;
        }
        else
        {
            ml->y = ml->my;
        }
        ml->disp = 7;
        exceptionDisp = menuStatus = panelStatus = 1;
        proccess++;
    case 2:
        SelectScr( 0, 0, 0 );
        y = 0;
        for ( i = 0; i < 18; i++ )
        {
            if ( ccCheckAddMember( i ) )
            {
                if ( y >= ml->dy )
                {
                    if ( y - ml->dy > ml->y )
                    {
                        break;
                    }
                    if ( ml->select == y )
                    {
                        faceNum = i;
                        break;
                    }
                }
                y++;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            panelStatus = 3;
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            panelStatus = 3;
            ml->index = ml->select;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        ExtractKanji( dialogDefault );
        strcpy( str, ccKanjiStrSeparate( partyInMenuInfo[0], 0 ) );
        strcat( str, ccGetSpcData( saveData, faceNum )->base.name );
        strcat( str, ccKanjiStrSeparate( partyInMenuInfo[0], 1 ) );
        ccOpenHelp( str, 0 );
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        proccess++;
        break;
    case 5:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccMsg->Close();
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                proccess++;
            }
            else
            {
                panelStatus = 3;
                if ( !ccCheckPartyCall( saveData, faceNum ) )
                {
                    proccess = 20;
                }
                else if ( ccSpcManager.registryNum < 5 )
                {
                    proccess = 30;
                }
                else if ( ccSpcManager.CheckSpc( faceNum ) < 0 )
                {
                    proccess = 20;
                }
                else
                {
                    proccess = 30;
                }
            }
        }
        break;
    case 6:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 20:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            waitCount = 0;
            ccOpenHelp( ccKanjiStrSeparate( partyInMenuInfo[1], 0 ),
                        ccKanjiStrSeparate( partyInMenuInfo[1], 1 ) );
            proccess++;
        }
        break;
    case 21:
        if ( waitCount++ > 40 )
        {
            if ( ccSpcManager.registryNum < 5 )
            {
                ccChangeHelp( ccKanjiStrSeparate( partyMenuWarn[4], 0 ),
                              ccKanjiStrSeparate( partyMenuWarn[4], 1 ),
                              ccKanjiStrSeparate( partyMenuWarn[4], 2 ) );
            }
            else
            {
                ccChangeHelp( ccKanjiStrSeparate( partyMenuWarn[4], 0 ),
                              ccKanjiStrSeparate( partyMenuWarn[4], 1 ),
                              ccKanjiStrSeparate( partyMenuWarn[4], 2 ) );
            }
            proccess++;
        }
        break;
    case 22:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 30:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            temp[0] = 0;
            if ( ( i = ccSpcManager.CheckSpc( faceNum ) ) >= 0 &&
                 ccSpcManager.registry[i].bootParam == 0 )
            {
                temp[0] = -1;
            }
            ccOpenHelp( ccKanjiStrSeparate( partyInMenuInfo[1], 0 ),
                        ccKanjiStrSeparate( partyInMenuInfo[1], 1 ) );
            waitCount = 0;
            tscb = ccStartThread( (void (*)( void * ))ccThPartyAdd, 34, 4096 );
            if ( tscb )
            {
                tscb->param[0] = 1;
                tscb->SetParam( 1, faceNum );
            }
            proccess++;
        }
        break;
    case 31:
        if ( tscb )
        {
            if ( tscb->param[0] == 0 )
            {
                ccDeleteThread( tscb );
                SetMenuFace( faceNum );
                proccess++;
            }
            if ( waitCount < 40 )
            {
                waitCount++;
            }
        }
        else
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 32:
        if ( waitCount == 40 )
        {
            ccMsg->Close();
        }
        else if ( waitCount > 50 )
        {
            if ( temp[0] == 0 )
            {
                if ( !saveData->talkNum[faceNum] )
                {
                    ccOpenTalk( spcMsgPartyIn10[faceNum],
                                ccGetCharParam( faceNum )->base.name, -30,
                                faceNum * 3 );
                }
                else
                {
                    ccOpenTalk( spcMsgPartyIn11[faceNum],
                                ccGetCharParam( faceNum )->base.name, -30,
                                faceNum * 3 );
                }
            }
            else
            {
                if ( !saveData->talkNum[faceNum] )
                {
                    ccOpenTalk( spcMsgPartyIn20[faceNum],
                                ccGetCharParam( faceNum )->base.name, -30,
                                faceNum * 3 + 1 );
                }
                else
                {
                    ccOpenTalk( spcMsgPartyIn21[faceNum],
                                ccGetCharParam( faceNum )->base.name, -30,
                                faceNum * 3 + 1 );
                }
            }
            proccess++;
        }
        waitCount++;
        break;
    case 33:
        if ( ccMsg->Check( 1 ) )
        {
            CloseMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::PartyInMenuDisp
================
*/
void ccMenuCtrl::PartyInMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    int i;
    int cnum;
    int x;
    int y;
    char **strT;
    ccSpcParam *spc;

    ml = &menuList[menu];
    str[0] = 0;
    y = 0;
    for ( i = 0; i < 18; i++ )
    {
        if ( ccCheckPartyInvite( i ) )
        {
            if ( y >= ml->dy )
            {
                x = y - ml->dy;
                if ( x > ml->y )
                {
                    break;
                }
                ccKanjiStrcat( str, ccGetSpcData( saveData, i )->base.name, 16 );
            }
            y++;
        }
    }
    menuKanji->Extract( str );
    strT = ccCheckMenuFaceName( faceNum );
    if ( strT )
    {
        menuFace[3]->SetTex( strT[0], strT[1], 1 );
    }
    font->SetType( 2 );
    SetFontColor( font, 22 );
    font->SetAlpha( alpha );
    spc = ccGetCharParam( faceNum );
    FacePanelDisp( 220.0f, 96.0f, alpha, 3, faceNum, spc->maxHP, spc->maxHP,
                   spc->maxSP, spc->maxSP, 0x80808080, 0 );
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->ctrl |= 0x10;
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    LevelDisp( 220.0f, 192.0f, faceNum, 1 );
}

/*
================
ccThPartyAdd
================
*/
static void ccThPartyAdd( ccTscb *tscb )
{
    int id;

    tscb->mask |= 0x12;
    tscb->SetName( "PARTY ADD" );
    id = ccPartyManager.AddMember( tscb->GetParam( 1 ) );
    ccSleepNoSleepThread( 3, 0 );
    tscb->param[0] = 0;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccMenuCtrl::PartyOutMenu
================
*/
void ccMenuCtrl::PartyOutMenu()
{
    int id;
    int y;
    int i;
    char str[177];
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        if ( ccPartyManager.num < 2 )
        {
            ccOpenHelp( ccKanjiStrSeparate( partyMenuWarn[1], 0 ),
                        ccKanjiStrSeparate( partyMenuWarn[1], 1 ) );
            proccess = 10;
        }
        else
        {
            ml->index = 0;
            proccess++;
        }
        break;
    case 1:
        panelStatus = 1;
        menuStatus = 1;
        ml->disp = 7;
        ml->select = ml->index;
        ml->y = 0;
        str[0] = 0;
        for ( i = 1; i < 3; i++ )
        {
            if ( ccPartyManager.memberID[i] != -1 )
            {
                ccKanjiStrcat( str, ccGetPartyName( i ), 16 );
                ml->y++;
            }
        }
        ExtractKanji( str );
        proccess++;
        break;
    case 2:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            panelStatus = 3;
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            y = 0;
            for ( i = 1; i < 3; i++ )
            {
                if ( ccPartyManager.memberID[i] != -1 )
                {
                    if ( y == ml->select )
                    {
                        ml->page = i;
                    }
                    y++;
                }
            }
            ml->index = ml->select;
            panelStatus = 3;
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        ExtractKanji( dialogDefault );
        strcpy( str, ccKanjiStrSeparate( partyOutMenuInfo[0], 0 ) );
        strcat( str, ccPartyManager.memberChar[ml->page]->base->name );
        strcat( str, ccKanjiStrSeparate( partyOutMenuInfo[0], 1 ) );
        ccOpenHelp( str, 0 );
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        proccess++;
        break;
    case 5:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccMsg->Close();
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                proccess++;
            }
            else
            {
                panelStatus = 3;
                proccess = 20;
            }
        }
        break;
    case 6:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 20:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            id = ccPartyManager.memberID[ml->page];
            if ( !saveData->talkNum[id] )
            {
                ccOpenTalk( spcMsgPartyOut10[id],
                            ccGetCharParam( id )->base.name, -30, id * 3 + 2 );
            }
            else
            {
                ccOpenTalk( spcMsgPartyOut11[id],
                            ccGetCharParam( id )->base.name, -30, id * 3 + 2 );
            }
            proccess++;
        }
        break;
    case 21:
        if ( ccMsg->Check( 1 ) )
        {
            ccPartyManager.DelMember( ml->page );
            CloseMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::PartyDisbandMenu
================
*/
void ccMenuCtrl::PartyDisbandMenu()
{
    ccCharBaseParam *b;
    ccChar *cmnd;
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        if ( ccPartyManager.num < 2 )
        {
            ccOpenHelp( ccKanjiStrSeparate( partyMenuWarn[1], 0 ),
                        ccKanjiStrSeparate( partyMenuWarn[1], 1 ) );
            proccess = 10;
        }
        else
        {
            panelStatus = 1;
            ml->disp = 11;
            ccOpenHelp( ccKanjiStrSeparate( partyOutMenuInfo[1], 0 ), 0 );
            ExtractKanji( dialogDefault );
            ml->select = 0;
            waitCount = 0;
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                panelStatus = 3;
                ReturnMenu();
            }
            else
            {
                menuStatus = 3;
                panelStatus = 3;
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                proccess = 20;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            panelStatus = 3;
            ReturnMenu();
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 20:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            ml->index = 1;
            proccess++;
        }
        break;
    case 21:
        if ( ml->index > 2 )
        {
            CloseMenu();
        }
        else
        {
            cmnd = ccPartyManager.memberChar[ml->index];
            if ( cmnd )
            {
                b = cmnd->base;
                if ( saveData->talkNum[b->id] == 0 )
                {
                    ccOpenTalk( spcMsgPartyOut10[b->id], b->name, -30,
                                 b->id * 3 + 2 );
                }
                else
                {
                    ccOpenTalk( spcMsgPartyOut11[b->id], b->name, -30,
                                 b->id * 3 + 2 );
                }
                proccess++;
            }
            else
            {
                ml->index++;
            }
        }
        break;
    case 22:
        if ( ccMsg->Check( 1 ) )
        {
            ccPartyManager.DelMember( ml->index );
            ml->index++;
            proccess--;
        }
        break;
    }
}

/*
================
ccMenuCtrl::GateoutMenu
================
*/
void ccMenuCtrl::GateoutMenu()
{
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        if ( game->inBattle )
        {
            ml->disp = 4;
            ccOpenHelp( inBattleMenuWarn, 0 );
            proccess = 10;
        }
        else
        {
            ml->disp = 11;
            ccOpenHelp( gateoutMenuInfo, 0 );
            ExtractKanji( dialogDefault );
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                ReturnMenu();
            }
            else
            {
                menuStatus = 3;
                fade = menuFade->EntryFade( 20, 0, 0x80000000, 0.0f, 0.0f,
                                            512.0f, 448.0f );
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 2:
        if ( !menuFade->CheckFade( fade ) )
        {
            CloseMenu();
            i = game->town;
            if ( i < 0 )
            {
                i = 0;
            }
            ccSpcManager.DeleteNoPartyMember();
            game->ChangeArea( 0, i );
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::LogoutMenu
================
*/
void ccMenuCtrl::LogoutMenu()
{
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ml->disp = 11;
        ccOpenHelp( logoutMenuInfo, 0 );
        ExtractKanji( dialogDefault );
        ml->select = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                ReturnMenu();
            }
            else
            {
                menuStatus = 3;
                fade = menuFade->EntryFade( 20, 0, 0x80000000, 0.0f, 0.0f,
                                            512.0f, 448.0f );
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 2:
        if ( !menuFade->CheckFade( fade ) )
        {
            CloseMenu();
            game->ChangeRequest( 4, 7 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::ControllerMenu
================
*/
void ccMenuCtrl::ControllerMenu()
{
    char *str;
    int i;
    ccStream *ccs;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 0;
        menuStatus = 3;
        ExtractKanji( ctrlMenuStr );
        ml->select = saveData->camType;
        ml->index = ml->select;
        proccess++;
        break;
    case 1:
        tscb = ccStartThread( (void (*)( void * ))ccThControllerMenu, 34,
                              2048 );
        tscb->SetParam( 0, 1 );
        while ( 1 )
        {
            if ( !tscb->GetParam( 0 ) )
            {
                ccDeleteThread( tscb );
                break;
            }
            Disp();
            ccBreathThread( 1 );
        }
        ccs = ccStream::GetCCSAdrs( "xcontrol" );
        menuMask->SetTex( "xcontrol", "TEX_xcontrol", 1 );
        menuStatus = 1;
        exceptionDisp = 1;
        str = ctrlMenuHelp[ml->index];
        ccChangeHelp( ccKanjiStrSeparate( str, 0 ),
                      ccKanjiStrSeparate( str, 1 ) );
        ccSetMsgPos( ccMsg, 39.0f, 444.0f );
        proccess++;
        break;
    case 2:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuStatus = 3;
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ml->index = ml->select;
            ccSetCamType( saveData, ml->select );
            setCameraCtrlType( ml->select );
            char *str = ctrlMenuHelp[ml->index];
            ccChangeHelp( ccKanjiStrSeparate( str, 0 ),
                          ccKanjiStrSeparate( str, 1 ) );
            ccSetMsgPos( ccMsg, 39.0f, 444.0f );
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            Disp();
            ccBreathThread( 1 );
            Disp();
            ccBreathThread( 1 );
            ccFileListDeleteOne( &flContMenu );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccThControllerMenu
================
*/
static void ccThControllerMenu( ccTscb *tscb )
{
    tscb->mask |= 2;
    tscb->SetName( "CONTROLLER LOAD" );
    ccLoadFLAddOne( &flContMenu );
    tscb->param[0] = 0;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccMenuCtrl::ControllerMenuDisp
================
*/
#ifdef NON_MATCHING // 0053d550 ControllerMenuDisp__10ccMenuCtrlFv OPEN: 45 of 1356 words, register/schedule: retail loads the float constants of several SetPos pairs before the window pointer; no uninit set makes it exact; lines: same statements
void ccMenuCtrl::ControllerMenuDisp()
{
    ccMenuList *ml;
    int i;
    float y;
    float x;
    int sn;

    ml = &menuList[menu];
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    x = 39.0f;
    y = 56.0f;
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( ml->x, ml->y, ccListTitle( ml ) );
    menuKanji->SetClm( 16, 0, 0, 1 );
    y += 16.0f;
    for ( i = 0; i < ml->y; i++ )
    {
        if ( ml->select == i )
        {
            menuWindow->DispSelectCursol( x, y + i * 20, ml->x,
                                          ml->select, alpha, 3 );
        }
        if ( ml->index == i )
        {
            SetSpriteColor( menuKanji, 6 );
        }
        else
        {
            SetSpriteColor( menuKanji, 7 );
        }
        menuKanji->SetAlpha( kanjiAlpha );
        menuKanji->SetPos( 53.0f, y + i * 20 );
        menuKanji->MakePacket( i, 1 );
    }
    x = 88.0f;
    y = 168.0f;
    SetSpriteColor( menuMask, 7 );
    menuMask->SetAlpha( alpha );
    menuMask->SetSource( 0, 0, 1 );
    menuMask->SetSrcSize( 256, 128 );
    menuMask->SetDrawSize( 256.0f, 128.0f );
    menuMask->SetPos( x, y );
    menuMask->MakePacket( 0, 1 );
    x = 320.0f;
    y = 128.0f;
    SetSpriteColor( menuWindow, 0 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 9, 4, 0 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    settingKanji[0]->Extract( ctrlMenuStrBtn );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[0], 7 );
    settingKanji[0]->SetAlpha( alpha );
    menuWindow->SetType( 2 );
    x += 6.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 17, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 0, 1 );
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 18, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 1, 1 );
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 16, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 3, 1 );
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 19, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 2, 1 );
    x = 179.0f;
    y = 300.0f;
    SetSpriteColor( menuWindow, 0 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 10, 2, 0 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 2 );
    x += 8.0f;
    y += 13.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 8, 1 );
    settingKanji[0]->SetPos( x + 22.0f, y - 6.0f );
    settingKanji[0]->MakePacket( 4, 1 );
    menuWindow->SetSource( 112, 236, 1 );
    menuWindow->SetSrcSize( 39, 12 );
    menuWindow->SetDrawSize( 39.0f, 12.0f );
    menuWindow->SetPos( x + 6.0f, y + 10.0f );
    menuWindow->MakePacket( 0, 1 );
    menuWindow->SetType( 2 );
    y += 27.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 9, 1 );
    settingKanji[0]->SetPos( x + 22.0f, y - 6.0f );
    settingKanji[0]->MakePacket( 5, 1 );
    menuWindow->SetSource( 64, 236, 1 );
    menuWindow->SetSrcSize( 48, 12 );
    menuWindow->SetDrawSize( 48.0f, 12.0f );
    menuWindow->SetPos( x + 6.0f, y + 10.0f );
    menuWindow->MakePacket( 0, 1 );
    x = 39.0f;
    y = 300.0f;
    SetSpriteColor( menuWindow, 0 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 8, 2, 0 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    settingKanji[1]->Extract( ctrlMenuStrMov );
    settingKanji[1]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[1], 7 );
    settingKanji[1]->SetAlpha( alpha );
    menuWindow->SetType( 3 );
    x += 8.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 0, 1 );
    x += 24.0f;
    settingKanji[1]->SetPos( x, y );
    settingKanji[1]->MakePacket( 0, 1 );
    y += 20.0f;
    settingKanji[1]->SetPos( x, y );
    settingKanji[1]->MakePacket( 1, 1 );
    settingKanji[2]->Extract( ctrlMenuStrCam );
    settingKanji[2]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[2], 7 );
    settingKanji[2]->SetAlpha( alpha );
    x = 347.0f;
    y = 300.0f;
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 7, 2, 0 );
    menuWindow->SetType( 3 );
    x += 12.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 1, 1 );
    x += 24.0f;
    switch ( saveData->camType )
    {
    case 0:
    case 1:
        settingKanji[2]->SetPos( x, y );
        settingKanji[2]->MakePacket( 0, 1 );
        y += 20.0f;
        settingKanji[2]->SetPos( x, y );
        settingKanji[2]->MakePacket( 1, 1 );
        break;
    case 2:
    case 3:
        y += 10.0f;
        settingKanji[2]->SetPos( x, y );
        settingKanji[2]->MakePacket( 2, 1 );
        break;
    }
    x = 165.0f;
    y = 56.0f;
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 20, 2, 0 );
    menuWindow->SetType( 2 );
    x += 14.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 32, 1 );
    menuWindow->MakePacket( 33, 1 );
    settingKanji[2]->SetPos( x + 32.0f, y );
    switch ( saveData->camType )
    {
    case 0:
    case 1:
        settingKanji[2]->MakePacket( 2, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket( 4, 1 );
        break;
    }
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 34, 1 );
    menuWindow->MakePacket( 35, 1 );
    settingKanji[2]->SetPos( x + 32.0f, y );
    switch ( saveData->camType )
    {
    case 0:
    case 1:
        settingKanji[2]->MakePacket( 3, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket( 3, 1 );
        break;
    }
    x = 323.0f;
    y = 56.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 36, 1 );
    menuWindow->MakePacket( 37, 1 );
    switch ( saveData->camType )
    {
    case 0:
    case 1:
        settingKanji[2]->SetPos( 369.0f, y );
        settingKanji[2]->MakePacket( 2, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->SetPos( 355.0f, y );
        settingKanji[2]->MakePacket( 0, 1 );
        break;
    }
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 38, 1 );
    menuWindow->MakePacket( 39, 1 );
    settingKanji[2]->SetPos( 355.0f, y );
    switch ( saveData->camType )
    {
    case 0:
    case 1:
        settingKanji[2]->MakePacket( 4, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket( 1, 1 );
        break;
    }
    menuWindow->SetType( 1 );
    switch ( saveData->camType )
    {
    case 0:
        x = 165.0f;
        y = 60.0f;
        menuWindow->ctrl |= 0x20;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 165.0f, 76.0f );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->ctrl &= ~0x20;
        x = 355.0f;
        y = 60.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 355.0f, 76.0f );
        menuWindow->MakePacket( 32, 1 );
        break;
    case 1:
        x = 165.0f;
        y = 56.0f;
        menuWindow->ctrl |= 0x40;
        menuWindow->ctrl |= 0x20;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 165.0f, 72.0f );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->ctrl &= ~0x20;
        x = 355.0f;
        y = 56.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 355.0f, 72.0f );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->ctrl &= ~0x40;
        break;
    case 2:
        x = 345.0f;
        y = 290.0f;
        menuWindow->ctrl |= 0x20;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 345.0f, 306.0f );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->ctrl &= ~0x20;
        x = 375.0f;
        y = 290.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 375.0f, 306.0f );
        menuWindow->MakePacket( 32, 1 );
        break;
    case 3:
        x = 345.0f;
        y = 286.0f;
        menuWindow->ctrl |= 0x40;
        menuWindow->ctrl |= 0x20;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 345.0f, 302.0f );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->ctrl &= ~0x20;
        x = 375.0f;
        y = 286.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 375.0f, 302.0f );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->ctrl &= ~0x40;
        break;
    }
}
#endif

/*
================
ccMenuCtrl::VibrationMenu
================
*/
void ccMenuCtrl::VibrationMenu()
{
    int i;
    char *str;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogOnOff );
        ml->select = saveData->vibration ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if ( saveData->vibration )
        {
            str = ccKanjiStrSeparate( vibrationMenuInfo[0], 0 );
        }
        else
        {
            str = ccKanjiStrSeparate( vibrationMenuInfo[1], 0 );
        }
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                saveData->vibration = 1;
                ccPad::actuaterSw = 1;
                ccSys->pad[0].SetActuater( 1, 160, 200 );
                str = ccKanjiStrSeparate( vibrationMenuInfo[0], 0 );
            }
            else
            {
                saveData->vibration = 0;
                ccPad::actuaterSw = 0;
                str = ccKanjiStrSeparate( vibrationMenuInfo[1], 0 );
            }
            ccMsg->ChangeInfo( str, 0, 0, 0, -1, -1 );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::VibrationMenuDisp
================
*/
void ccMenuCtrl::VibrationMenuDisp()
{
    ccMenuList *ml;
    int n0 = 0;                 // recorded by the debug info; nothing reads it
    int n1 = 0;                 // recorded by the debug info; nothing reads it
    int n2;
    int i;

    ml = &menuList[menu];
    n2 = ml->x;
    menuWindow->SetPos( 200.0f, 248.0f );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( ml->select == i )
        {
            menuWindow->DispSelectCursol( 200.0f, i * 20 + 264, n2, ml->select,
                                          alpha, 3 );
        }
        if ( i == 0 )
        {
            if ( saveData->vibration )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( !saveData->vibration )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        menuKanji->SetAlpha( kanjiAlpha );
        menuKanji->SetPos( 214.0f, i * 20 + 264 );
        menuKanji->MakePacket( i, 1 );
    }
}

/*
================
ccMenuCtrl::ScreenMenu
================
*/
void ccMenuCtrl::ScreenMenu()
{
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        bgStatus = 1;
        ml->sx = saveData->screenX + 48;
        ml->sy = saveData->screenY + 16;
        exceptionDisp = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        waitCount++;
        waitCount %= 30;
        SelectXY( 0, 96, 0, 32, 3, 3, 1 );
        ccSys->SetDisplayOffset( ml->sx - 48, ml->sy - 16 );
        ccSetScreenPos( saveData, ml->sx - 48, ml->sy - 16 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::ScreenMenuDisp
================
*/
void ccMenuCtrl::ScreenMenuDisp()
{
    float y;
    float x;
    int a;
    ccMenuList *ml;

    ml = &menuList[menu];
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 200.0f, 188.0f );
    menuWindow->DispSquare( 6, 2, 0 );
    SetFontColor( font, 7 );
    font->SetType( 1 );
    font->ctrl |= 0x10;
    font->SetAlpha( alpha );
    font->SetPos( 216.0f, 204.0f );
    // retail loads a literal with this cast before the font
    font->MakePacketStr( (char *)"X :", 0 );
    font->MakeSignedNum( 3, ml->sx / 3 - 16 );
    font->SetPos( 216.0f, 224.0f );
    font->MakePacketStr( (char *)"Y :", 0 );
    font->MakeSignedNum( 3, ml->sy - 16 );
    SetSpriteColor( menuWindowA, 10 );
    a = waitCount;
    if ( a > 15 )
    {
        a = 30 - a;
    }
    a = ( a << 7 ) / 15;
    a += 16;
    if ( a > alpha )
    {
        a = alpha;
    }
    menuWindowA->SetAlpha( a );
    menuWindowA->SetTexel( 84, 129 );
    menuWindowA->SetSrcSize( 1, 1 );
    menuWindowA->SetCenter( 0.0f, 0.0f );
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( 0.0f, 0.0f );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 10.0f, 0.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 0.0f;
    y = 368.0f;
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 10.0f, 438.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 502.0f;
    y = 0.0f;
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 432.0f, 0.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 502.0f;
    y = 368.0f;
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 432.0f, 438.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 251.0f;
    y = 112.0f;
    menuWindowA->SetDrawSize( 10.0f, 48.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    x = 251.0f;
    y = 288.0f;
    menuWindowA->SetDrawSize( 10.0f, 48.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    x = 128.0f;
    y = 219.0f;
    menuWindowA->SetDrawSize( 48.0f, 10.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    x = 336.0f;
    y = 219.0f;
    menuWindowA->SetDrawSize( 48.0f, 10.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
}

/*
================
ccMenuCtrl::SoundMenu
================
*/
void ccMenuCtrl::SoundMenu()
{
    ccMenuList *ml;
    int sel;
    int i;
    int m;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        ml->y = 4;
        temp[0] = saveData->mainVol * 32 / 256;
        temp[1] = saveData->bgmVol * 32 / 256;
        temp[2] = saveData->seVol * 32 / 256;
        temp[3] = saveData->output;
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        sel = 0;
        m = ccSys->pad[0].repeat;
        if ( m & PAD_LEFT )
        {
            i = ml->select;
            if ( temp[i] > 0 )
            {
                temp[i]--;
                if ( temp[ml->select] < 0 )
                {
                    temp[ml->select] = 0;
                }
                ccSeOn( 17 );
                sel++;
            }
            else
            {
                temp[i] = 0;
            }
        }
        else if ( m & PAD_RIGHT )
        {
            m = 0;
            switch ( ml->select )
            {
            case 0:
                m = 32;
                break;
            case 1:
                m = 32;
                break;
            case 2:
                m = 32;
                break;
            case 3:
                m = 1;
                break;
            }
            if ( temp[ml->select] < m )
            {
                temp[ml->select]++;
                ccSeOn( 17 );
                sel++;
            }
            else
            {
                temp[ml->select] = m;
            }
        }
        i = ccPushCancel();
        if ( i == saveData->assignPADcancel )
        {
            ReturnMenu();
        }
        if ( sel )
        {
            saveData->mainVol = temp[0] * 256 / 32;
            saveData->bgmVol = temp[1] * 256 / 32;
            saveData->seVol = temp[2] * 256 / 32;
            saveData->output = temp[3];
            saveData->SetSoundEnv();
        }
        break;
    }
}

/*
================
ccMenuCtrl::SoundMenuDisp
================
*/
void ccMenuCtrl::SoundMenuDisp()
{
    float n1;
    float n0;
    ccMenuList *ml;

    ml = &menuList[menu];
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    n0 = 152.0f;
    n1 = 96.0f;
    menuWindow->SetPos( n0, n1 );
    menuWindow->DispSquare( 12, 10, ccListTitle( ml ) );
    n0 += 14.0f;
    menuKanji->Extract( soundMenuStr );
    menuKanji->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( menuKanji, 7 );
    menuKanji->SetAlpha( alpha );
    n1 += 20.0f;
    menuWindow->SetPos( 12.0f + n0, 16.0f + n1 );
    menuWindow->DispSlideBar( 8, temp[0], 32 );
    menuKanji->SetPos( n0, n1 );
    if ( ml->select == 0 )
    {
        menuWindow->DispSelectCursol( n0 - 14.0f, n1, 12, ml->select, alpha,
                                      3 );
    }
    menuKanji->MakePacket( 0, 1 );
    n1 += 50.0f;
    menuWindow->SetPos( 12.0f + n0, 16.0f + n1 );
    menuWindow->DispSlideBar( 8, temp[1], 32 );
    menuKanji->SetPos( n0, n1 );
    if ( ml->select == 1 )
    {
        menuWindow->DispSelectCursol( n0 - 14.0f, n1, 12, ml->select, alpha,
                                      3 );
    }
    menuKanji->MakePacket( 1, 1 );
    n1 += 50.0f;
    menuWindow->SetPos( 12.0f + n0, 16.0f + n1 );
    menuWindow->DispSlideBar( 8, temp[2], 32 );
    menuKanji->SetPos( n0, n1 );
    if ( ml->select == 2 )
    {
        menuWindow->DispSelectCursol( n0 - 14.0f, n1, 12, ml->select, alpha,
                                      3 );
    }
    menuKanji->MakePacket( 2, 1 );
    n1 += 48.0f;
    menuKanji->SetPos( n0, n1 );
    SetSpriteColor( menuKanji, 7 );
    menuKanji->SetAlpha( alpha );
    menuKanji->MakePacket( 3, 1 );
    if ( saveData->output == 0 )
    {
        SetSpriteColor( menuKanji, 6 );
        if ( ml->select == 3 )
        {
            menuWindow->DispSelectCursol( 12.0f + n0 - 14.0f, 16.0f + n1, 4,
                                          ml->select + saveData->output,
                                          alpha, 3 );
        }
    }
    else
    {
        SetSpriteColor( menuKanji, 7 );
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->SetPos( 12.0f + n0, 16.0f + n1 );
    menuKanji->MakePacket( 4, 1 );
    if ( saveData->output == 1 )
    {
        SetSpriteColor( menuKanji, 6 );
        if ( ml->select == 3 )
        {
            menuWindow->DispSelectCursol( 72.0f + ( 12.0f + n0 ) - 14.0f,
                                          16.0f + n1, 4,
                                          ml->select + saveData->output,
                                          alpha, 3 );
        }
    }
    else
    {
        SetSpriteColor( menuKanji, 7 );
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->SetPos( 72.0f + ( 12.0f + n0 ), 16.0f + n1 );
    menuKanji->MakePacket( 5, 1 );
}

/*
================
ccMenuCtrl::ResetMenu
================
*/
void ccMenuCtrl::ResetMenu()
{
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        bgStatus = 1;
        ExtractKanji( dialogDefault );
        ml->select = 1;
        waitCount = 0;
        ccOpenHelp( resetMenuInfo[0], 0 );
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                ReturnMenu();
            }
            else
            {
                menuStatus = 3;
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            menuStatus = 1;
            ccOpenHelp( ccKanjiStrSeparate( resetMenuInfo[1], 0 ),
                        ccKanjiStrSeparate( resetMenuInfo[1], 1 ) );
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 3:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                ReturnMenu();
            }
            else
            {
                game->ChangeRequest( 1, 7 );
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::DataDrainDemoMenu
================
*/
void ccMenuCtrl::DataDrainDemoMenu()
{
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
    {
        int r;

        ExtractKanji( dialogOnOff );
        ml->select = saveData->drainDemo ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        r = 0;
        if ( !saveData->drainDemo )
        {
            r = 1;
        }
        ccOpenHelp( ccKanjiStrSeparate( datadrainDemoMenuInfo[r], 0 ),
                    ccKanjiStrSeparate( datadrainDemoMenuInfo[r], 1 ) );
        exceptionDisp = 1;
        proccess++;
    }
    case 1:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            int r;

            r = 0;
            if ( ml->select == 0 )
            {
                saveData->drainDemo = 1;
            }
            else
            {
                saveData->drainDemo = 0;
                r = 1;
            }
            ccChangeHelp( ccKanjiStrSeparate( datadrainDemoMenuInfo[r], 0 ),
                          ccKanjiStrSeparate( datadrainDemoMenuInfo[r], 1 ) );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::DataDrainDemoMenuDisp
================
*/
void ccMenuCtrl::DataDrainDemoMenuDisp()
{
    ccMenuList *ml;
    int n0 = 0;                 // recorded by the debug info; nothing reads it
    int n1 = 0;                 // recorded by the debug info; nothing reads it
    int n2;
    int i;

    ml = &menuList[menu];
    n2 = ml->x;
    menuWindow->SetPos( 200.0f, 248.0f );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( ml->select == i )
        {
            menuWindow->DispSelectCursol( 200.0f, i * 20 + 264, n2, ml->select,
                                          alpha, 3 );
        }
        if ( i == 0 )
        {
            if ( saveData->drainDemo )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( !saveData->drainDemo )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        menuKanji->SetAlpha( kanjiAlpha );
        menuKanji->SetPos( 214.0f, i * 20 + 264 );
        menuKanji->MakePacket( i, 1 );
    }
}

/*
================
ccMenuCtrl::VoiceMenu
================
*/
void ccMenuCtrl::VoiceMenu()
{
    int i;
    char *str;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogVoice );
        ml->select = saveData->voice == 1 ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if ( saveData->voice == 1 )
        {
            str = ccKanjiStrSeparate( voiceMenuInfo[0], 0 );
        }
        else
        {
            str = ccKanjiStrSeparate( voiceMenuInfo[1], 0 );
        }
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                saveData->voice = 1;
                str = ccKanjiStrSeparate( voiceMenuInfo[0], 0 );
            }
            else
            {
                saveData->voice = 0;
                str = ccKanjiStrSeparate( voiceMenuInfo[1], 0 );
            }
            ccMsg->ChangeInfo( str, 0, 0, 0, -1, -1 );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::VoiceMenuDisp
================
*/
void ccMenuCtrl::VoiceMenuDisp()
{
    ccMenuList *ml;
    int n0 = 0;                 // recorded by the debug info; nothing reads it
    int n1 = 0;                 // recorded by the debug info; nothing reads it
    int n2;
    int i;

    ml = &menuList[menu];
    n2 = ml->x;
    menuWindow->SetPos( 200.0f, 248.0f );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( ml->select == i )
        {
            menuWindow->DispSelectCursol( 200.0f, i * 20 + 264, n2, ml->select,
                                          alpha, 3 );
        }
        if ( i == 0 )
        {
            if ( saveData->voice == 1 )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( !saveData->voice )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        menuKanji->SetAlpha( kanjiAlpha );
        menuKanji->SetPos( 214.0f, i * 20 + 264 );
        menuKanji->MakePacket( i, 1 );
    }
}

/*
================
ccMenuCtrl::StrwinMenu
================
*/
void ccMenuCtrl::StrwinMenu()
{
    int i;
    char *str;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogOnOff );
        ml->select = saveData->strWinMode ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if ( saveData->strWinMode )
        {
            str = ccKanjiStrSeparate( strwinMenuInfo[0], 0 );
        }
        else
        {
            str = ccKanjiStrSeparate( strwinMenuInfo[1], 0 );
        }
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                saveData->strWinMode = 1;
                str = ccKanjiStrSeparate( strwinMenuInfo[0], 0 );
            }
            else
            {
                saveData->strWinMode = 0;
                str = ccKanjiStrSeparate( strwinMenuInfo[1], 0 );
            }
            ccMsg->ChangeInfo( str, 0, 0, 0, -1, -1 );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::StrwinMenuDisp
================
*/
void ccMenuCtrl::StrwinMenuDisp()
{
    ccMenuList *ml;
    int n0 = 0;                 // recorded by the debug info; nothing reads it
    int n1 = 0;                 // recorded by the debug info; nothing reads it
    int n2;
    int i;

    ml = &menuList[menu];
    n2 = ml->x;
    menuWindow->SetPos( 200.0f, 248.0f );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( ml->select == i )
        {
            menuWindow->DispSelectCursol( 200.0f, i * 20 + 264, n2, ml->select,
                                          alpha, 3 );
        }
        if ( i == 0 )
        {
            if ( saveData->strWinMode )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( !saveData->strWinMode )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        menuKanji->SetAlpha( kanjiAlpha );
        menuKanji->SetPos( 214.0f, i * 20 + 264 );
        menuKanji->MakePacket( i, 1 );
    }
}

// invented name: a traded-for entry's list of items
static inline ccItemList *ccGetTpcItem( ccItemList *il, int n )
{
    return &il[n * 4];
}

// invented name: a saved trade-list switch of a party character
static inline char ccGetTradeSW( ccSaveData *save, int n, int i )
{
    return save->tpcTradeListSW[n][i];
}

// invented name: sets a saved trade-list switch
static inline void ccSetTradeSW( ccSaveData *save, int n, int i, char sw )
{
    save->tpcTradeListSW[n][i] = sw;
}

// invented names: the saved trade count of a character
static inline int ccCheckTrade( int type, int id )
{
    return saveData->CheckTradeCount( type, id );
}

// invented name: counts one more trade of an item
static inline void ccAddTrade( int type, int id )
{
    saveData->AddTradeCount( type, id );
}

/*
================
ccMenuCtrl::SpcMenu
================
*/
void ccMenuCtrl::SpcMenu()
{
    int i;
    ccEvMsgData *msg;
    ccEvMsgData **msgp;
    ccCharBaseParam *base;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
            break;
        }
        ExtractChoices();
        if ( firstTime )
        {
            base = cmndTarget->base;
            if ( base->msg )
            {
                cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                msgp = (ccEvMsgData **)base->msg;
                msg = msgp[saveData->talkNum[base->id]];
                ccOpenTalk( msg, cmndTarget->base->name, -31, base->id * 2 );
            }
            ml->select = 0;
            if ( ccCheckTrade( cmndTarget->base->type,
                              cmndTarget->base->id ) < 0 )
            {
                ccAddTrade( cmndTarget->base->type,
                            cmndTarget->base->id );
            }
        }
        talkNum = 1;
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !ccCheckTarget( cmndTarget ) )
        {
            CloseMenu();
            ccMsg->Close();
        }
        else if ( game->inBattle )
        {
            cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            CloseMenu();
            ccMsg->Close();
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                ccEvVoiceStop();
                if ( ccCheckTarget( cmndTarget ) )
                {
                    cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
                }
                CloseMenu();
                ccMsg->Close();
            }
            else if ( i == saveData->assignPADok )
            {
                ccEvVoiceStop();
                if ( ml->select )
                {
                    ccChangeCmndTarget( 0 );
                }
                ChangeMenu();
                ccMsg->Close();
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::PcMenu
================
*/
void ccMenuCtrl::PcMenu()
{
    ccMenuList *ml;
    int tf;
    ccEvMsgData **msgp;
    ccEvMsgData *msg;
    ccCharBaseParam *base;
    int i;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
            break;
        }
        ExtractChoices();
        tf = 0;
        base = cmndTarget->base;
        if ( firstTime )
        {
            if ( base->msg )
            {
                cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                msg = (ccEvMsgData *)base->msg;
                if ( base->id >= 66 && base->id < 80 )
                {
                    msg = *(ccEvMsgData **)msg;
                    tf = 1;
                    talkTradeFlag = 0;
                }
                else if ( base->id >= 30 && base->id < 66 )
                {
                    talkNum = rand() % 3;
                    talkLoopCnt = 0;
                    msg = *(ccEvMsgData **)msg;
                    ml->y = 2;
                }
                else
                {
                    talkNum = 1;
                    ml->y = 1;
                }
                ccOpenTalk( msg, cmndTarget->base->name, -1, -1 );
            }
            ml->select = 0;
            if ( ccCheckTrade( cmndTarget->base->type,
                               cmndTarget->base->id ) < 0 )
            {
                ccAddTrade( cmndTarget->base->type, cmndTarget->base->id );
            }
        }
        if ( base->id >= 66 && base->id < 80 )
        {
            if ( tf )
            {
                tf = rand() % 3;
            }
            else
            {
                tf = talkNum;
                if ( tf < 0 )
                {
                    tf = 0;
                }
                if ( tf > 2 )
                {
                    tf = 2;
                }
            }
            talkNum = -1;
            for ( int i = 0; i < 3; i++ )
            {
                if ( ccGetTradeSW( saveData, base->id - 66, tf ) )
                {
                    talkNum = tf;
                    break;
                }
                tf++;
                if ( tf > 2 )
                {
                    tf = 0;
                }
            }
            ml->y = 2;
        }
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !ccCheckTarget( cmndTarget ) || game->inBattle )
        {
            CloseMenu();
            ccMsg->Close();
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                if ( ccCheckTarget( cmndTarget ) )
                {
                    cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
                }
                CloseMenu();
                ccMsg->Close();
            }
            else if ( i == saveData->assignPADok )
            {
                if ( ml->select )
                {
                    ccChangeCmndTarget( 0 );
                }
                ChangeMenu();
                ccMsg->Close();
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::NpcMenu
================
*/
void ccMenuCtrl::NpcMenu()
{
    ccEvMsgData *msg;
    ccCharBaseParam *base;

    switch ( proccess )
    {
    case 0:
        if ( ccCheckTarget( cmndTarget ) )
        {
            base = cmndTarget->base;
            if ( base->msg )
            {
                cmndTarget->EntryAffect( plw.pw, 15, 0, 0, 0 );
                msg = (ccEvMsgData *)base->msg;
                ccMsg->Open( msg, cmndTarget->GetName(), -1, -1 );
            }
            else
            {
                CloseMenu();
            }
        }
        else
        {
            CloseMenu();
        }
        proccess++;
        break;
    case 1:
        if ( !ccCheckTarget( cmndTarget ) || game->inBattle )
        {
            CloseMenu();
            ccMsg->Close();
        }
        else if ( ccMsg->Check( 1 ) )
        {
            CloseMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::VenderMenu
================
*/
void ccMenuCtrl::VenderMenu()
{
    int i;
    ccEvMsgData *msg;
    ccEvMsgData **msgp;
    ccCharBaseParam *base;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else
        {
            ExtractChoices();
            if ( firstTime )
            {
                base = cmndTarget->base;
                if ( base->msg )
                {
                    cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                    msgp = (ccEvMsgData **)base->msg;
                    msg = msgp[game->server];
                    ccMsg->Open( msg, cmndTarget->GetName(), -1, -1 );
                }
                ml->select = 0;
            }
            talkNum = 1;
            mapStatus = 3;
            SetMerchantCamera();
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !cmndTarget )
        {
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select )
            {
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                ml->index = ccGetCharType( cmndTarget );
                ccChangeCmndTarget( 0 );
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

/*
================
ccMenuCtrl::RecorderMenu
================
*/
void ccMenuCtrl::RecorderMenu()
{
    int i;
    ccEvMsgData *msg;
    ccEvMsgData **msgp;
    ccCharBaseParam *base;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else
        {
            ExtractChoices();
            if ( firstTime )
            {
                base = cmndTarget->base;
                if ( base->msg )
                {
                    cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                    msgp = (ccEvMsgData **)base->msg;
                    msg = msgp[game->server];
                    ccMsg->Open( msg, cmndTarget->GetName(), -1, -1 );
                }
                ml->select = 0;
            }
            talkNum = 1;
            mapStatus = 3;
            SetMerchantCamera();
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !cmndTarget )
        {
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select )
            {
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget( 0 );
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

/*
================
ccMenuCtrl::FairyshopMenu
================
*/
void ccMenuCtrl::FairyshopMenu()
{
    int i;
    ccEvMsgData *msg;
    ccEvMsgData **msgp;
    ccCharBaseParam *base;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else
        {
            ExtractChoices();
            if ( firstTime )
            {
                base = cmndTarget->base;
                if ( base->msg )
                {
                    cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                    msgp = (ccEvMsgData **)base->msg;
                    msg = msgp[game->server];
                    ccMsg->Open( msg, cmndTarget->GetName(), -1, -1 );
                }
                ml->select = 0;
            }
            talkNum = 1;
            mapStatus = 3;
            SetMerchantCamera();
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !cmndTarget )
        {
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select )
            {
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget( 0 );
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

/*
================
ccMenuCtrl::BreederMenu
================
*/
void ccMenuCtrl::BreederMenu()
{
    int i;
    ccEvMsgData **msg;
    ccCharBaseParam *base;
    short *dt;
    char str[177];
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
            break;
        }
        str[0] = 0;
        dt = ml->data;
        ccKanjiStrcat( str, ccListName( &menuList[dt[0]] ), 16 );
        ccKanjiStrcat( str, ccKanjiStrSeparate( breederMenuStr, 0 ), 16 );
        ccKanjiStrcat( str, ccKanjiStrSeparate( breederMenuStr, 1 ), 16 );
        ccKanjiStrcat( str, ccKanjiStrSeparate( breederMenuStr, 2 ), 16 );
        menuKanji->Extract( str );
        if ( firstTime )
        {
            base = cmndTarget->base;
            if ( base->msg )
            {
                cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                msg = (ccEvMsgData **)base->msg;
                ccOpenTalk( msg[game->server], cmndTarget->base->name, -1,
                            -1 );
            }
            ml->select = 0;
        }
        if ( saveData->GetItemNum( 0, 15, 49 ) <= 0 )
        {
            talkNum = 1;
        }
        else
        {
            talkNum = 3;
        }
        mapStatus = 3;
        SetMerchantCamera();
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !cmndTarget )
        {
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                ChangeMenu();
                ccMsg->Close();
            }
        }
        break;
    case 2:
        if ( ccCheckTarget( cmndTarget ) )
        {
            cmndTarget->EntryAffect( plw.pw, 15, 0, 0, 0 );
            if ( game->town == 1 )
            {
                ccOpenTalk( breedTeachMsgTbl[ml->select - 1],
                            cmndTarget->base->name, -1, -1 );
            }
            else
            {
                ccOpenTalk( breedTeachMsgTbl2[ml->select - 1],
                            cmndTarget->base->name, -1, -1 );
            }
        }
        else
        {
            changeCamera( 1 );
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        proccess++;
        break;
    case 3:
        if ( ccMsg->Check( 1 ) )
        {
            menuStatus = 1;
            proccess = 0;
            firstTime = 0;
        }
        break;
    }
}

/*
================
ccMenuCtrl::GetItemMenu
================
*/
#ifdef NON_MATCHING // 00544020 GetItemMenu__10ccMenuCtrlFv OPEN: 2 of 759 words, register/schedule: the important item's address lands in v1; lines: same statements
void ccMenuCtrl::GetItemMenu()
{
    int num;
    char *imp;
    char str[2][51];
    ccItemList *il;
    ccMenuList *mlPrev;
    ccMenuList *ml;

    ml = &menuList[menu];
    int prev = ccGetPrevMenu( ml );
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        menuStatus = 0;
        strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 0 ) );
        strcat( str[0], "#G" );
        strcat( str[0], ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
        strcat( str[0], "#W!" );
        if ( ( itemNum >> 16 ) != 15 )
        {
            ccOpenHelp( str[0], 0 );
        }
        else
        {
            ccOpenHelp( str[0], ccKanjiStrSeparate( getItemMenuStr, 8 ) );
        }
        ccSeOn( 74 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 5 )
        {
            proccess++;
        }
        break;
    case 2:
        if ( ccMsg->Check( 0 ) )
        {
            waitCount = 0;
            proccess++;
        }
        break;
    case 3:
        if ( ( itemNum >> 16 ) == 15 )
        {
            imp = saveData->impItemList;
            imp += itemNum & 0xffff;
            if ( *imp >= 99 )
            {
                proccess = 10;
                break;
            }
        }
        else
        {
            num = saveData->GetItemNum( 0, itemNum >> 16, itemNum & 0xffff );
            if ( num >= 99 )
            {
                proccess = 10;
                break;
            }
            if ( num <= 0 && saveData->GetItemSlot( 0 ) < 0 )
            {
                proccess = 20;
                break;
            }
        }
        saveData->AddItem( 0, itemNum >> 16, itemNum & 0xffff, 1 );
        ccMsg->Close();
        waitCount = 0;
        proccess++;
        break;
    case 4:
        if ( prev == 67 )
        {
            if ( waitCount++ > 6 )
            {
                ReturnMenu();
            }
        }
        else
        {
            CloseMenu();
            if ( ml->prev == 84 )
            {
                panelStatus = 3;
            }
            if ( ml->prev == -1 )
            {
                panelStatus = 3;
            }
            if ( forbid )
            {
                panelStatus = 3;
            }
        }
        break;
    case 10:
        strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 1 ) );
        strcat( str[0], "#G" );
        strcat( str[0], ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
        strcat( str[0], "#W." );
        ccChangeHelp( str[0], 0 );
        waitCount = 0;
        menuWindow->InitCursol( 0 );
        menuWindowPr->InitCursol( 0 );
        proccess++;
        break;
    case 11:
        if ( waitCount++ > 5 )
        {
            proccess++;
        }
        break;
    case 12:
        if ( ccMsg->Check( 0 ) )
        {
            strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 4 ) );
            strcat( str[0], "#G" );
            strcat( str[0], ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
            strcat( str[0], "#W." );
            ccChangeHelp( str[0], 0 );
            waitCount = 0;
            proccess++;
        }
        break;
    case 13:
        if ( waitCount++ > 5 )
        {
            proccess++;
        }
        break;
    case 14:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 15:
        if ( prev == 67 )
        {
            if ( waitCount++ > 6 )
            {
                ReturnMenu();
            }
        }
        else
        {
            CloseMenu();
            if ( ml->prev == -1 )
            {
                panelStatus = 3;
            }
            if ( forbid )
            {
                panelStatus = 3;
            }
        }
        break;
    case 20:
        menuStatus = 1;
        ml->disp = 11;
        ml->select = 0;
        ExtractKanji( dialogDefault );
        ccChangeHelp( ccKanjiStrSeparate( getItemMenuStr, 2 ),
                      ccKanjiStrSeparate( getItemMenuStr, 3 ) );
        menuWindow->InitCursol( 0 );
        menuWindowPr->InitCursol( 0 );
        proccess++;
        break;
    case 21:
        Select( 0, 0, 0 );
        if ( ccPushOK() )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            if ( ml->select == 1 )
            {
                proccess++;
            }
            else
            {
                ccMsg->Close();
                trapNum = itemNum;
                ChangeMenu( 30 );
            }
        }
        break;
    case 22:
        strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 4 ) );
        strcat( str[0], "#G" );
        strcat( str[0], ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
        strcat( str[0], "#W." );
        ccChangeHelp( str[0], 0 );
        waitCount = 0;
        proccess++;
        break;
    case 23:
        if ( waitCount++ > 5 )
        {
            proccess++;
        }
        break;
    case 24:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 25:
        if ( prev == 67 )
        {
            if ( waitCount++ > 6 )
            {
                ReturnMenu();
            }
        }
        else
        {
            CloseMenu();
            if ( ml->prev == -1 )
            {
                panelStatus = 3;
            }
            if ( forbid )
            {
                panelStatus = 3;
            }
        }
        break;
    }
}
#endif

/*
================
ccMenuCtrl::AreaItem
================
*/
int ccMenuCtrl::AreaItem( int in, int ltype )
{
    WORDPARAM *wp;
    EVENTAREA_INFO *info;
    int *il;
    int ofs;

    ofs = 0;
    if ( in < 0 )
    {
        switch ( ltype )
        {
        case 0:
            il = ccGetFieldList( ItemBoxList, game->server );
            break;
        case 1:
            il = ccGetFieldList( DangerItemBoxList, game->server );
            break;
        case 2:
            il = SukaItemBoxList[game->server];
            break;
        case 3:
        default:
            il = ccGetFieldList( areaItemList, game->server );
            break;
        case 4:
            il = ccGetFieldList( idolItemList, game->server );
            break;
        case 5:
            il = idolSubItemList[game->server];
            break;
        }
        if ( game->field )
        {
            info = worldman->GetEventAreaInfo();
            ofs += info->item;
        }
        else
        {
            wp = worldman->wordparam;
            ofs += ( wp->areaLevel - 1 ) * 25 + 10;
            ofs += wp->itemOfs;
        }
        ofs += game->floor + 1;
        ofs += rand() % 5;
        if ( ofs > 129 )
        {
            ofs = 129;
        }
        il += ofs;
        in = *il;
    }
    return in;
}

/*
================
ccMenuCtrl::ReplaceItemMenu
================
*/
void ccMenuCtrl::ReplaceItemMenu()
{
    ccMenuList *ml;
    ccItemList itlist[40];
    char str[2][51];
    ccMsgData m;
    int x;
    int i;
    ccItemList *il;
    ccMenuList *mlPrev;

    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        if ( ( ccSys->pad[0].push & PAD_TRIANGLE ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                menuStatus = 3;
                proccess = 10;
                break;
            }
            if ( i == saveData->assignPADok )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                if ( il->category >= 0 )
                {
                    menuStatus = 3;
                    proccess++;
                    break;
                }
            }
            m.emode = 0x100;
            ccSetItemHelp( &m, il->category, il->id );
            ccMsg->DispMsg( &m, 0 );
        }
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 11 ) );
            strcat( str[0], "#G" );
            strcat( str[0], ccGetItemName( il->category, il->id ) );
            strcpy( str[1], ccKanjiStrSeparate( getItemMenuStr, 12 ) );
            strcat( str[1], "#G" );
            strcat( str[1], ccGetItemName( trapNum >> 16, trapNum & 0xffff ) );
            strcat( str[1], "#W?" );
            ccOpenHelp( str[0], str[1] );
            menuWindow->InitCursol( 0 );
            menuWindowPr->InitCursol( 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            waitCount = ml->select;
            ml->select = 0;
            ml->x = 6;
            ml->y = 2;
            ExtractKanji( dialogDefault );
            proccess++;
        }
        break;
    case 3:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok && ml->select == 0 )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ccMsg->Close();
            proccess++;
        }
        else if ( ( i == saveData->assignPADok && ml->select == 1 ) ||
                  i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 4:
        if ( menuStatus == 0 )
        {
            ml->disp = 4;
            ml->select = waitCount;
            ml->x = ml->sx;
            ml->y = ml->sy;
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 5 ) );
            strcat( str[0], "#G" );
            strcat( str[0], ccGetItemName( il->category, il->id ) );
            strcpy( str[1], ccKanjiStrSeparate( getItemMenuStr, 9 ) );
            strcat( str[1], "#G" );
            strcat( str[1], ccGetItemName( trapNum >> 16, trapNum & 0xffff ) );
            strcat( str[1], "#W!" );
            ccOpenHelp( str[0], str[1] );
            waitCount = 0;
            proccess++;
        }
        break;
    case 5:
        if ( waitCount++ > 8 )
        {
            proccess++;
        }
        break;
    case 6:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 7:
        if ( waitCount++ > 8 )
        {
            if ( mlPrev->prev == 67 )
            {
                ChangeMenu( 67 );
            }
            else
            {
                CloseMenu();
                if ( mlPrev->prev == -1 )
                {
                    panelStatus = 3;
                }
            }
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            saveData->DelItem( 0, il->category, il->id, 99 );
            saveData->AddItem( 0, trapNum >> 16, trapNum & 0xffff, 1 );
        }
        break;
    case 100:
        if ( menuStatus == 0 )
        {
            menuStatus = 1;
            ml->disp = 4;
            ml->select = waitCount;
            ml->x = ml->sx;
            ml->y = ml->sy;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 0;
        }
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            SetItemList( 0, ml->page, itlist, 0 );
            strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 10 ) );
            strcat( str[0], "#G" );
            strcat( str[0], ccGetItemName( trapNum >> 16, trapNum & 0xffff ) );
            strcat( str[0], "#W?" );
            ccOpenHelp( str[0], 0 );
            menuWindow->InitCursol( 0 );
            menuWindowPr->InitCursol( 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            waitCount = ml->select;
            ml->select = 0;
            ml->x = 6;
            ml->y = 2;
            ExtractKanji( dialogDefault );
            proccess++;
        }
        break;
    case 11:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok && ml->select == 0 )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ccMsg->Close();
            proccess++;
        }
        else if ( ( i == saveData->assignPADok && ml->select == 1 ) ||
                  i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 12:
        if ( menuStatus == 0 )
        {
            ml->disp = 4;
            ml->select = waitCount;
            ml->x = ml->sx;
            ml->y = ml->sy;
            strcpy( str[0], ccKanjiStrSeparate( getItemMenuStr, 4 ) );
            strcat( str[0], "#G" );
            strcat( str[0], ccGetItemName( trapNum >> 16, trapNum & 0xffff ) );
            strcat( str[0], "#W." );
            ccChangeHelp( str[0], 0 );
            waitCount = 0;
            proccess++;
        }
        break;
    case 13:
        if ( waitCount++ > 8 )
        {
            proccess++;
        }
        break;
    case 14:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 15:
        if ( waitCount++ > 8 )
        {
            if ( mlPrev->prev == 67 )
            {
                ChangeMenu( 67 );
            }
            else
            {
                CloseMenu();
                if ( mlPrev->prev == -1 )
                {
                    panelStatus = 3;
                }
            }
            proccess++;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ItemStatusMenu
================
*/
void ccMenuCtrl::ItemStatusMenu()
{
    int i;
    ccItemList *il;
    int x;
    ccChar *cmnd;
    int y;
    ccItemList itlist[40];
    ccMsgData m;
    ccMenuList *ml;

    ml = &menuList[menu];
    y = 0;
    cmnd = 0;
    for ( int i = 0; i < 3; i++ )
    {
        cmnd = ccGetPartyChar( i );
        if ( cmnd )
        {
            if ( y == temp[0] )
            {
                break;
            }
            y++;
        }
    }
    switch ( proccess )
    {
    case 0:
        if ( !cmnd )
        {
            ReturnMenu();
        }
        else
        {
            exceptionDisp = 1;
            bgStatus = 1;
            ml->pageNum = 5;
            if ( ml->page >= ml->pageNum )
            {
                ml->page = ml->pageNum - 1;
            }
            if ( ml->page < 0 )
            {
                ml->page = 0;
            }
            SetItemList( cmnd->base->id, ml->page, itlist, 1 );
            proccess++;
        }
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( cmnd->base->id, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0
             && il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                ReturnMenu();
            }
            else
            {
                m.emode = 256;
                ccSetItemHelp( &m, il->category, il->id );
                ccMsg->DispMsg( &m, 0 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::ItemStatusMenuDisp
================
*/
void ccMenuCtrl::ItemStatusMenuDisp()
{
    ccChar *cmnd;
    int fn;
    int y;

    ItemMenuDisp();
    y = 0;
    cmnd = 0;
    for ( fn = 0; fn < 3; fn++ )
    {
        cmnd = ccGetPartyChar( fn );
        if ( cmnd )
        {
            if ( y == temp[0] )
            {
                break;
            }
            y++;
        }
    }
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 87.0f, 28.0f );
    menuWindow->DispTarget( ccKanjiStrlen( cmnd->base->name ), 0 );
    SetSpriteColor( nameKanji, 7 );
    nameKanji->SetAlpha( alpha );
    nameKanji->SetPos( 112.0f, 33.0f );
    nameKanji->MakePacket( fn + 2, 1 );
}

/*
================
ccMenuCtrl::ItemBoxMenu
================
*/
void ccMenuCtrl::ItemBoxMenu()
{
    ccEntryParam *ent;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        trapNum = -1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            ent = &( (ccEntryObj *)cmndTarget )->entParam;
            itemNum = ent->param[1];
            trapNum = ent->param[2];
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        if ( trapNum >= 0 || ( rand() & 7 ) == 0 )
        {
            itemNum = AreaItem( itemNum, 1 );
        }
        else
        {
            itemNum = AreaItem( itemNum, 0 );
        }
        ccCountItemBox( saveData );
        ccSpcMessageOpenTreasureBox();
        ChangeMenu( 29 );
        break;
    }
}

/*
================
ccMenuCtrl::TrapBoxMenu
================
*/
void ccMenuCtrl::TrapBoxMenu()
{
    int tn;
    ccEntryParam *ent;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        trapNum = -1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            ent = &( (ccEntryObj *)cmndTarget )->entParam;
            itemNum = ent->param[1];
            trapNum = cmndTarget->skillID;
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            if ( trapNum == -1 )
            {
                proccess = 6;
            }
            else
            {
                proccess++;
            }
        }
        break;
    case 2:
        tn = -1;
        switch ( trapNum )
        {
        case 1:
            tn = 1;
            break;
        case 156:
            tn = 2;
            break;
        case 162:
            tn = 3;
            break;
        }
        if ( tn == -1 )
        {
            proccess = 6;
            break;
        }
        ccOpenHelp( ccKanjiStrSeparate( getTrapMenuStr, 0 ),
                    ccKanjiStrSeparate( getTrapMenuStr, tn ) );
        waitCount = 0;
        proccess++;
        break;
    case 3:
        if ( waitCount++ > 8 )
        {
            proccess++;
        }
        break;
    case 4:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 5:
        if ( waitCount++ > 6 )
        {
            proccess++;
        }
        break;
    case 6:
        itemNum = AreaItem( itemNum, 2 );
        ccCountItemBox( saveData );
        ChangeMenu( 29 );
        break;
    }
}

/*
================
ccMenuCtrl::SymbolMenu
================
*/
void ccMenuCtrl::SymbolMenu()
{
    ccSkillParam *sk;
    char str[39];

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        trapNum = -1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            trapNum = cmndTarget->skillID;
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                mode = 0;
                bgStatus = 1;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        sk = ccGetSkillParam( trapNum );
        strcpy( str, getSkillMenuStr );
        strcat( str, sk->name );
        strcat( str, "#W!" );
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        waitCount = 0;
        proccess++;
        break;
    case 3:
        if ( waitCount++ > 10 )
        {
            proccess++;
        }
        break;
    case 4:
        if ( ccMsg->Check( 0 ) )
        {
            ccCountSymbol( saveData );
            ccMsg->Close();
            CloseMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::VirusMenu
================
*/
void ccMenuCtrl::VirusMenu()
{
    ccEntryParam *ent;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            ent = &( (ccEntryObj *)cmndTarget )->entParam;
            itemNum = ent->param[1];
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        if ( itemNum < 0 )
        {
            itemNum = 0xf0000;
        }
        ChangeMenu( 29 );
        break;
    }
}

/*
================
ccMenuCtrl::ItemObjMenu
================
*/
void ccMenuCtrl::ItemObjMenu()
{
    ccEntryParam *ent;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        proccess++;
        waitCount = 0;
        break;
    case 1:
        if ( waitCount++ > 2 )
        {
            itemNum = -1;
            trapNum = -1;
            if ( cmndTarget )
            {
                ent = &( (ccEntryObj *)cmndTarget )->entParam;
                itemNum = ent->param[1];
                plw.pw->BreakSomething( 0 );
            }
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        waitCount++;
        if ( waitCount >= 12 )
        {
            plw.pw->AttackCancel();
            proccess++;
        }
        break;
    case 3:
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
        }
        ccChangeCmndTarget( 0 );
        ccCountItemObj( saveData );
        if ( rand() % 3 == 0 )
        {
            waitCount = 0;
            proccess++;
        }
        else
        {
            cmndTargetFix = 0;
            CloseMenu();
        }
        break;
    case 4:
        if ( waitCount++ > 15 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            itemNum = AreaItem( itemNum, 3 );
            ChangeMenu( 29 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::TrapObjMenu
================
*/
void ccMenuCtrl::TrapObjMenu()
{
    int tn;
    ccEntryParam *ent;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 2 )
        {
            itemNum = -1;
            trapNum = -1;
            if ( cmndTarget )
            {
                ent = &( (ccEntryObj *)cmndTarget )->entParam;
                itemNum = ent->param[1];
                trapNum = cmndTarget->skillID;
                plw.pw->BreakSomething( 0 );
            }
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        waitCount++;
        if ( waitCount >= 12 )
        {
            plw.pw->AttackCancel();
            proccess++;
        }
        break;
    case 3:
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 4:
        if ( waitCount++ > 25 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            if ( trapNum == -1 )
            {
                proccess = 4;
            }
            else
            {
                proccess++;
            }
        }
        break;
    case 5:
        tn = -1;
        switch ( trapNum )
        {
        case 1:
            tn = 1;
            break;
        case 156:
            tn = 2;
            break;
        case 162:
            tn = 3;
            break;
        }
        if ( tn == -1 )
        {
            proccess = 4;
            break;
        }
        ccOpenHelp( ccKanjiStrSeparate( getTrapMenuStr, 0 ),
                    ccKanjiStrSeparate( getTrapMenuStr, tn ) );
        waitCount = 0;
        proccess++;
        break;
    case 6:
        if ( waitCount++ > 10 )
        {
            proccess++;
        }
        break;
    case 7:
        if ( ccPushOK() )
        {
            ccMsg->Close();
            proccess++;
        }
        break;
    case 8:
        itemNum = AreaItem( itemNum, 3 );
        ccCountItemObj( saveData );
        ChangeMenu( 29 );
        break;
    }
}

/*
================
ccMenuCtrl::ItemIdolMenu
================
*/
void ccMenuCtrl::ItemIdolMenu()
{
    ccEntryParam *ent;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            ent = &( (ccEntryObj *)cmndTarget )->entParam;
            itemNum = ent->param[1];
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        ccCountItemIdol( saveData );
        ccSpcMessageOpenTreasureBox();
        drainItemCnt = 3;
        drainItem[2] = AreaItem( itemNum, 4 );
        drainItem[1] = AreaItem( -1, 5 );
        drainItem[0] = AreaItem( -1, 5 );
        ChangeMenu( 67 );
        break;
    }
}

/*
================
ccMenuCtrl::TimeIdolMenu
================
*/
void ccMenuCtrl::TimeIdolMenu()
{
    char strT[20];
    char strTemp[33];
    int i;
    int r;
    int ts;
    int tm;
    int th;
    int t;
    int ro;
    char str[3][64];
    ccMsgData m;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            bgStatus = 1;
            proccess++;
        }
        break;
    case 2:
        t = game->gameCnt[2];
        th = t / 216000;
        if ( th > 99 )
        {
            th = 99;
        }
        tm = ( t % 216000 ) / 3600;
        ts = ( t % 3600 ) / 60;
        dec2sjis( th, strTemp, 2, 2 );
        strcpy( strT, strTemp );
        strcat( strT, ":" );
        dec2sjis( tm, strTemp, 2, 2 );
        strcat( strT, strTemp );
        strcat( strT, ":" );
        dec2sjis( ts, strTemp, 2, 2 );
        strcat( strT, strTemp );
        ro = saveData->timeIdolRank;
        if ( ro < 0 )
        {
            ro = 5;
        }
        r = saveData->CheckTimeIdolRankIn( t );
        if ( r >= 0 )
        {
            if ( r < ro )
            {
                t = 2;
                drainItemCnt = ro - r;
                for ( i = 0; i < drainItemCnt; i++ )
                {
                    drainItem[i] = timeIdolItem[r + i];
                }
                saveData->SetTimeIdolRank( r, saveData->plName, strT );
                proccess++;
            }
            else
            {
                t = 1;
                drainItemCnt = 1;
                drainItem[0] = 0xb0036;
                if ( r == ro )
                {
                    saveData->SetTimeIdolRank( r, saveData->plName, strT );
                }
                proccess++;
            }
        }
        else
        {
            t = 0;
            drainItemCnt = 1;
            drainItem[0] = 0xb0038;
            proccess++;
        }
        strcpy( str[0], ccKanjiStrSeparate( timeIdolMenuHelp[3], 0 ) );
        strcat( str[0], strT );
        if ( t == 2 )
        {
            strcpy( str[1], ccKanjiStrSeparate( timeIdolMenuHelp[t], 0 ) );
            strcat( str[1], ccKanjiStrSeparate( timeIdolMenuStr, r ) );
            strcat( str[1], ccKanjiStrSeparate( timeIdolMenuHelp[t], 1 ) );
            strcpy( str[2], ccKanjiStrSeparate( timeIdolMenuHelp[t], 1 ) );
            strcpy( str[2], ccKanjiStrSeparate( timeIdolMenuStr, r + 5 ) );
        }
        else
        {
            strcpy( str[1], ccKanjiStrSeparate( timeIdolMenuHelp[t], 0 ) );
            strcpy( str[2], ccKanjiStrSeparate( timeIdolMenuHelp[t], 1 ) );
        }
        m.emode = 256;
        m.str[0] = 0;
        m.str[1] = str[0];
        m.str[2] = str[1];
        m.str[3] = str[2];
        ccMsg->Open( &m, 0, -1, -1 );
        break;
    case 3:
        if ( ccMsg->Check( 0 ) )
        {
            ChangeMenu( 67 );
        }
        break;
    }
}

/*
================
ccMenuCtrl::FountainMenu
================
*/
void ccMenuCtrl::FountainMenu()
{
    int i;
    char *strH;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        bgStatus = 1;
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        strH = fountainMenuHelp[0];
        ccOpenList( ccKanjiStrSeparate( strH, 0 ),
                    ccKanjiStrSeparate( strH, 1 ),
                    ccKanjiStrSeparate( strH, 2 ) );
        ExtractKanji( dialogDefault );
        ml->select = 0;
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            ccEvVoiceStop();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                cmndTargetFix = 0;
                CloseMenu();
            }
            else
            {
                ChangeMenu( 41 );
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            cmndTargetFix = 0;
            ccEvVoiceStop();
            CloseMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::FountainMenu2
================
*/
void ccMenuCtrl::FountainMenu2()
{
    int i;
    ccItemList *ilist[40];
    ccMenuList *ml;
    ccItemList *il;

    ml = &menuList[menu];
    il = saveData->itemList[0];
    ml->my = 0;
    for ( i = 0; i < 40; i++ )
    {
        ilist[i] = 0;
        if ( il->category == 6 || il->category == 7 || il->category == 8 ||
             il->category == 9 || il->category == 0 || il->category == 1 ||
             il->category == 2 || il->category == 3 || il->category == 4 ||
             il->category == 5 )
        {
            ilist[ml->my] = il;
            ml->my++;
        }
        il++;
    }
    switch ( proccess )
    {
    case 0:
        if ( ml->my > 0 )
        {
            ml->y = ml->my;
            if ( ml->y > 8 )
            {
                ml->y = 8;
            }
            ml->dy = 0;
            exceptionDisp = 1;
            menuStatus = 1;
            proccess += 2;
        }
        else
        {
            ccOpenHelp( ccKanjiStrSeparate( fountainMenuHelp[1], 0 ), 0 );
            proccess++;
        }
        break;
    case 1:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            cmndTargetFix = 0;
            CloseMenu();
        }
        break;
    case 2:
    {
        ccMsgData m;

        SelectScr( 0, 0, 0 );
        il = ilist[ml->select];
        if ( ccSys->pad[0].push & 0x10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
            break;
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            cmndTargetFix = 0;
            CloseMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            itemNum = ( il->category << 16 ) | il->id;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ChangeMenu( 42 );
        }
        m.emode = 256;
        ccSetItemHelp( &m, il->category, il->id );
        ccMsg->DispMsg( &m, 0 );
        break;
    }
    }
}

// invented name: the spring's voiced help, two lines numbered by their entry
static inline void ccFountainTalk( char *m0, char *m1, int num )
{
    ccMsg->OpenInfo( m0, m1, 0, 0, -20, num );
}

// invented name: the same, replacing the lines on show
static inline void ccFountainChange( char *m0, char *m1, int num )
{
    ccMsg->ChangeInfo( m0, m1, 0, 0, -20, num );
}

// invented name: one more spring used, up to 10000 (0 an easy town, 1 a
// hard one)
static inline void ccCountFountain( ccSaveData *save, int hard )
{
    save->fountainCount[hard]++;
    if ( save->fountainCount[hard] > 10000 )
    {
        save->fountainCount[hard] = 10000;
    }
}

// invented name: the one item the spring takes out of the pack
static inline void ccSetDrainItem( ccMenuCtrl *mc, int ca, int id )
{
    mc->drainItemCnt = 1;
    mc->drainItem[0] = ( ca << 16 ) | id;
}

/*
================
ccMenuCtrl::FountainMenu3
================
*/
void ccMenuCtrl::FountainMenu3()
{
    ccMenuList *ml;
    char str[145];
    ccSpcChar *ch;
    int ca;
    int in;
    int elv;
    int inx;
    short *fet;
    int inp;
    ccMsgData m;
    int i;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ml->select = 0;
        exceptionDisp = 0;
        ExtractKanji( dialogDefault );
        strcpy( str, ccKanjiStrSeparate( fountainMenuHelp[2], 0 ) );
        strcat( str, ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
        strcat( str, "#W?" );
        ccOpenHelp( str, 0 );
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        inp = ccPushButton();
        if ( inp == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ReturnMenu();
        }
        else if ( inp == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 0 )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
                proccess++;
            }
            else
            {
                ReturnMenu();
            }
        }
        break;
    case 2:
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        mapStatus = 3;
        if ( still )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
        }
        ccStoreSpcCondition();
        for ( i = 0; i < 3; i++ )
        {
            ch = (ccSpcChar *)ccPartyManager.memberChar[i];
            if ( ch )
            {
                ch->ManualModeAI( 1 );
                ch->ai->SetRemoteCmd( 0 );
                ccDeleteCmnd( ch );
                ch->ClearCondition( (ccSpcParam *)ch->personality );
                if ( ch != plw.pw )
                {
                    ch->cloak = 0.0f;
                }
            }
        }
        ccSpcConditionEffectOFF();
        ccClearConditionAllEnemy();
        strcpy( str, "#G" );
        strcat( str, ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
        strcat( str, ccKanjiStrSeparate( fountainMenuHelp[3], 0 ) );
        ccOpenHelp( str, 0 );
        proccess++;
        break;
    case 3:
        if ( waitCount == 60 )
        {
            ccMsg->Close();
        }
        else
        {
            waitCount++;
        }
        if ( ((ccGimmick *)cmndTargetPrev)->actNum == 3 )
        {
            saveData->DelItem( 0, itemNum >> 16, itemNum & 0xffff, 1 );
            if ( worldman->wordparam->areaLevel < 4 )
            {
                ccCountFountain( saveData, 0 );
                talkNum = 4;
            }
            else
            {
                ccCountFountain( saveData, 1 );
                talkNum = 15;
            }
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            waitCount = 0;
            ml->select = 0;
            ml->x = 6;
            ml->y = 3;
            ml->disp = 11;
            menuStatus = 1;
            exceptionDisp = 1;
            ExtractKanji( fountainMenuStr );
            ccFountainTalk( ccKanjiStrSeparate( fountainMenuHelp[talkNum], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum], 1 ),
                              talkNum );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        if ( ccPushOK() )
        {
            menuStatus = 3;
            ccEvVoiceStop();
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
            waitCount = 0;
            proccess++;
        }
        break;
    case 5:
        if ( waitCount++ > 10 )
        {
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            if ( ((ccGimmick *)cmndTargetPrev)->actNum == 5 )
            {
                switch ( ml->select )
                {
                case 1:
                    ccFountainTalk( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 1], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 1], 1 ),
                              talkNum + 1 );
                    proccess = 10;
                    break;
                case 2:
                    ccFountainTalk( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 2], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 2], 1 ),
                              talkNum + 2 );
                    proccess = 10;
                    break;
                case 0:
                    ccFountainTalk( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 3], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 3], 1 ),
                              talkNum + 3 );
                    waitCount = 0;
                    proccess++;
                    break;
                }
            }
        }
        break;
    case 6:
        if ( ccMsg->Check( 0 ) )
        {
            if ( waitCount++ > 1 )
            {
                proccess++;
            }
            else
            {
                ccFountainChange( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 3 + waitCount], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 3 + waitCount], 1 ),
                              talkNum + 3 + waitCount );
            }
        }
        break;
    case 7:
    {
        short *fet;
        int in;
        int elv;

        elv = game->server;
        if ( worldman->wordparam->areaLevel > 3 )
        {
            elv += 10;
        }
        if ( ( itemNum >> 16 ) == 2 )
        {
            elv += 5;
        }
        fet = feTbl[itemNum >> 16];
        in = -1;
        for ( i = 0; i < f_limitTbl[elv]; i++ )
        {
            if ( ( itemNum & 0xffff ) == fet[i] )
            {
                in = i;
                break;
            }
        }
        if ( in >= 0 )
        {
            menuStatus = 3;
            ccEvVoiceStop();
            ccMsg->Close();
            cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
            waitCount = 0;
            proccess = 11;
        }
        else
        {
            menuStatus = 3;
            ccEvVoiceStop();
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    }
    case 8:
        if ( waitCount++ > 10 )
        {
            menuStatus = 1;
            exceptionDisp = 1;
            ccFountainChange( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 6], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 6], 1 ),
                              talkNum + 6 );
            proccess++;
            waitCount = 0;
        }
        break;
    case 9:
        if ( ccMsg->Check( 0 ) )
        {
            ccFountainChange( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 7 + waitCount], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 7 + waitCount], 1 ),
                              talkNum + 7 + waitCount );
            if ( waitCount++ > 1 )
            {
                proccess++;
            }
        }
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            menuStatus = 3;
            ccMsg->Close();
            cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
            waitCount = 0;
            proccess++;
        }
        break;
    case 11:
        if ( waitCount > 10 )
        {
            if ( ((ccGimmick *)cmndTargetPrev)->actNum == 7 )
            {
                proccess++;
            }
        }
        else
        {
            waitCount++;
        }
        break;
    case 12:
        cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
        ccFountainTalk( ccKanjiStrSeparate( fountainMenuHelp[talkNum + 10], 0 ),
                              ccKanjiStrSeparate( fountainMenuHelp[talkNum + 10], 1 ),
                              talkNum + 10 );
        menuStatus = 1;
        exceptionDisp = 1;
        proccess++;
        break;
    case 13:
        if ( ccMsg->Check( 0 ) )
        {
            menuStatus = 3;
            cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
            proccess++;
        }
        break;
    case 14:
        if ( ccCheckTarget( cmndTargetPrev ) == 0 )
        {
            cmndTargetFix = 0;
            changeCamera( 1 );
            waitCount = 0;
            for ( int i = 0; i < 3; i++ )
            {
                ccSpcChar *ch = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( ch )
                {
                    ccEntryCmnd( ch );
                    ccRestoreSpcCondition( ch );
                    ch->ConditionAdjustment();
                    ch->skillID = 0;
                    ch->skillStatus = 0;
                    ch->ai->manualSW = 0;
                    if ( ch != plw.pw && ch->condition.dead == 0 )
                    {
                        ch->cloak = 1.0f;
                    }
                }
            }
            ccSpcConditionEffectON();
            proccess++;
        }
        break;
    case 15:
        if ( waitCount++ > 10 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            mapStatus = 1;
            switch ( ml->select )
            {
            case 1:
                drainItemCnt = 1;
                drainItem[0] = 0x3003c;
                waitCount = 10;
                proccess = 17;
                break;
            case 2:
                drainItemCnt = 1;
                drainItem[0] = 0x3003d;
                waitCount = 10;
                proccess = 17;
                break;
            case 0:
                ca = itemNum >> 16;
                in = itemNum & 0xffff;
                elv = game->server;
                if ( worldman->wordparam->areaLevel > 3 )
                {
                    elv += 10;
                }
                if ( ca == 2 )
                {
                    elv += 5;
                }
                inx = -1;
                fet = feTbl[ca];
                for ( i = 0; i < f_limitTbl[elv]; i++ )
                {
                    if ( in == fet[i] )
                    {
                        inx = i;
                        break;
                    }
                }
                if ( inx >= 0 )
                {
                    if ( ca < 6 )
                    {
                        if ( !worldman->GetBG() || worldman->GetBG() == 3 )
                        {
                            inp = 2;
                        }
                        else if ( worldman->GetBG() == 1 ||
                                  worldman->GetBG() == 2 )
                        {
                            inp = 1;
                        }
                        else
                        {
                            inp = -1;
                        }
                    }
                    else
                    {
                        if ( !worldman->GetBG() || worldman->GetBG() == 3 )
                        {
                            inp = -1;
                        }
                        else if ( worldman->GetBG() == 1 ||
                                  worldman->GetBG() == 2 )
                        {
                            inp = 1;
                        }
                        else
                        {
                            inp = 2;
                        }
                    }
                    inx += inp;
                    if ( inx < 0 )
                    {
                        inx = 0;
                    }
                    else if ( inx > f_limitTbl[elv] )
                    {
                        inx = f_limitTbl[elv];
                    }
                    ccSetDrainItem( this, ca, fet[inx] );
                    if ( inp >= 2 )
                    {
                        inp = 26;
                        ccSeOn( 92 );
                    }
                    else if ( inp == 1 )
                    {
                        inp = 27;
                        ccSeOn( 91 );
                    }
                    else
                    {
                        inp = 28;
                        ccSeOn( 93 );
                    }
                    m.emode = 256;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate( fountainMenuHelp[inp], 0 );
                    m.str[2] = ccKanjiStrSeparate( fountainMenuHelp[inp], 1 );
                    m.str[3] = ccKanjiStrSeparate( fountainMenuHelp[inp], 2 );
                    ccOpenTalk( &m, (char *)saveData, -20, inp );
                    proccess++;
                }
                else
                {
                    drainItemCnt = 3;
                    drainItem[0] = itemNum;
                    drainItem[1] = 0x3003c;
                    drainItem[2] = 0x3003d;
                    waitCount = 10;
                    proccess = 17;
                }
                break;
            }
        }
        break;
    case 16:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 17:
        if ( waitCount++ > 6 )
        {
            ChangeMenu( 67 );
        }
        break;
    }
    if ( proccess >= 2 && proccess < 15 )
    {
        SetFountainCamera();
    }
}

/*
================
ccMenuCtrl::FountainMenuDisp2
================
*/
void ccMenuCtrl::FountainMenuDisp2()
{
    ccMenuList *ml;
    char str[177];
    int i;
    ccItemList *il;
    int my;
    ccItemList *il0;
    int dy;
    int x;
    int y;

    ml = &menuList[menu];
    menuWindow->SetPos( 39.0f, 96.0f );
    if ( ml->my > ml->y )
    {
        menuWindow->DispSquareSB( 11, ml->y, ml->dy, ml->my, 0,
                                  ccListTitle( ml ) );
    }
    else
    {
        menuWindow->DispSquare( 11, ml->y, ccListTitle( ml ) );
    }
    str[0] = 0;
    il0 = saveData->itemList[0];
    my = 0;
    dy = 0;
    il = il0;
    menuKanji->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( menuKanji, 7 );
    font->SetType( 1 );
    SetFontColor( font, 7 );
    for ( i = 0; i < 40; il++, i++ )
    {
        if ( il->category == 6 || il->category == 7 || il->category == 8
             || il->category == 9 || il->category == 0 || il->category == 1
             || il->category == 2 || il->category == 3 || il->category == 4
             || il->category == 5 )
        {
            if ( ml->dy <= my )
            {
                ccKanjiStrcat( str, ccGetItemName( il->category, il->id ), 16 );
                if ( dy == ml->select - ml->dy )
                {
                    menuWindow->DispSelectCursol( 39.0f, dy * 20 + 112, 11,
                                                  ml->select, alpha, 3 );
                }
                font->SetAlpha( alpha );
                font->SetPos( 161.0f, dy * 20 + 114 );
                font->MakeNum( 0, 3, il->num );
                menuKanji->SetAlpha( alpha );
                menuKanji->SetPos( 53.0f, dy * 20 + 112 );
                menuKanji->MakePacket( dy, 1 );
                dy++;
                if ( dy >= 8 )
                {
                    break;
                }
            }
            my++;
        }
    }
    menuKanji->Extract( str );
}

/*
================
ccMenuCtrl::FountainMenuDisp3
================
*/
void ccMenuCtrl::FountainMenuDisp3()
{
    char str[32];
    char *strN;
    int elv;

    elv = game->server;
    if ( worldman->wordparam->areaLevel > 3 )
    {
        elv += 5;
    }
    strN = ccKanjiStrSeparate( fountainNameStr, elv );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 35.0f, 96.0f );
    menuWindow->DispTarget( ccKanjiStrlen( strN ), 0 );
    str[0] = 0;
    ccKanjiStrcat( str, strN, 16 );
    settingKanji[0]->Extract( str );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[0], 7 );
    settingKanji[0]->SetAlpha( alpha );
    settingKanji[0]->SetPos( 60.0f, 101.0f );
    settingKanji[0]->MakePacket( 0, 1 );
}

/*
================
ccMenuCtrl::FoodMenu
================
*/
void ccMenuCtrl::FoodMenu()
{
    int gid;

    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        if ( cmndTarget )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            gid = cmndTarget->base->id + 4;
            itemNum = 0xf0000 | (unsigned short)gid;
        }
        ccChangeCmndTarget( 0 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        if ( itemNum < 0 )
        {
            itemNum = 0xf001a;
        }
        ccCountFood( saveData, (unsigned short)itemNum );
        ChangeMenu( 29 );
        break;
    }
}

/*
================
ccMenuCtrl::NorainuMenu
================
*/
void ccMenuCtrl::NorainuMenu()
{
    int i;
    ccEvMsgData *msg;
    ccCharBaseParam *base;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else
        {
            ExtractChoices();
            if ( firstTime )
            {
                base = cmndTarget->base;
                if ( base->msg )
                {
                    cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                    msg = (ccEvMsgData *)base->msg;
                    ccOpenTalk( msg, cmndTarget->base->name,
                                ccCheckVoiceGrp( cmndTarget->GetID() ), 0 );
                }
                ml->select = 0;
            }
            talkNum = ccRand() & 3;
            if ( talkNum > 2 )
            {
                talkNum = 0;
            }
            talkNum++;
            talkNum = talkNum * 2 - 1;
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !cmndTarget )
        {
            CloseMenu();
            ccMsg->Close();
            ccEvVoiceStop();
        }
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            CloseMenu();
            ccMsg->Close();
            ccEvVoiceStop();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select )
            {
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget( 0 );
            }
            ChangeMenu();
            ccMsg->Close();
            ccEvVoiceStop();
        }
        break;
    }
}

/*
================
ccMenuCtrl::OtonainuMenu
================
*/
void ccMenuCtrl::OtonainuMenu()
{
    int i;
    ccEvMsgData *msg;
    ccCharBaseParam *base;
    ccPGuso *pg;
    ccMenuList *ml;

    ml = &menuList[menu];
    pg = (ccPGuso *)cmndTarget;
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else
        {
            ExtractChoices();
            if ( firstTime )
            {
                base = cmndTarget->base;
                if ( base->msg )
                {
                    cmndTarget->EntryAffect( plw.pw, 14, 0, 0, 0 );
                    msg = (ccEvMsgData *)base->msg;
                    ccOpenTalk( msg, cmndTarget->base->name,
                                ccCheckVoiceGrp( base->id ), 0 );
                }
                ml->select = 0;
            }
            ml->select = 0;
            talkNum = pg->msgNum;
            proccess++;
        }
        break;
    case 1:
        Select( 0, 0, 0 );
        if ( !cmndTarget )
        {
            ccEvVoiceStop();
            CloseMenu();
            ccMsg->Close();
        }
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            i = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccSeOn( 18 );
            i = saveData->assignPADok;
        }
        else
        {
            i = 0;
        }
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            ccEvVoiceStop();
            CloseMenu();
            ccMsg->Close();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select )
            {
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget( 0 );
            }
            ccEvVoiceStop();
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

/*
================
ccMenuCtrl::InuMenu
================
*/
#ifdef NON_MATCHING // 0054b1d0 InuMenu__10ccMenuCtrlFv OPEN: 139 of 590 words, register/schedule: EntryFade float order (uninit set 9 leaves 5 words: the food loop's index and pointer in a0/a1); lines: same statements; the S row is ccOpenTalk's call written over two lines
void ccMenuCtrl::InuMenu()
{
    ccEvMsgData *msg;
    ccCharBaseParam *base;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else
        {
            cmndTargetFix = 1;
            ExtractChoices();
            if ( firstTime )
            {
                ml->select = 0;
                fade = menuFade->EntryFade( 10, 0, 0x80000000, 0.0f, 0.0f,
                                            512.0f, 448.0f );
                mapStatus = 3;
                menuStatus = 3;
                cursolOff = 1;
                ccChangeCmndTarget( 0 );
                proccess++;
            }
            else
            {
                proccess = 4;
            }
        }
        break;
    case 1:
        if ( menuFade->CheckFade( fade ) == 0 )
        {
            cmndTargetPrev->EntryAffect( plw.pw, 11, 0, 0, 0 );
            proccess++;
        }
        break;
    case 2:
        menuFade->ContinueFade( fade, 10, 0 );
        proccess++;
        break;
    case 3:
        if ( menuFade->CheckFade( fade ) == 0 )
        {
            menuFade->DeleteFade( fade );
            ccChangeCmndTarget( cmndTargetPrev );
            ccPGuso *pg = (ccPGuso *)cmndTarget;

            base = pg->GetBaseParam();
            if ( base->msg )
            {
                pg->EntryAffect( plw.pw, 14, 0, 0, 0 );
                msg = (ccEvMsgData *)base->msg;
                ccOpenTalk( msg, cmndTarget->GetBaseParam()->name,
                            ccCheckVoiceGrp( base->id ),
                            ((ccPGuso *)cmndTarget)->msgNum );
            }
            proccess++;
        }
        break;
    case 4:
        exceptionDisp = 1;
        menuStatus = 1;
        proccess++;
        {
            ccPGuso *pg = (ccPGuso *)cmndTarget;

            pg->foodMode = 0;
        }
        break;
    case 5:
        Select( 0, 0, 0 );
        {
        int i = ccPushButton();

        if ( i == saveData->assignPADcancel )
        {
            ccEvVoiceStop();
            ccMsg->Close();
            menuStatus = 3;
            proccess = 20;
        }
        else if ( i == saveData->assignPADok )
        {
            ccEvVoiceStop();
            ccMsg->Close();
            if ( ml->select == 0 )
            {
                cmndTarget->EntryAffect( plw.pw, 15, 0, 0, 0 );
                ccPGuso *pg = (ccPGuso *)cmndTarget;

                talkNum = pg->msgNum;
            }
            else
            {
                int n;
                char *imp;

                imp = saveData->impItemList;
                n = 0;

                for ( int i = 26; i < 42; i++ )
                {
                    if ( imp[i] > 0 )
                    {
                        n++;
                        break;
                    }
                }
                if ( n == 0 )
                {
                    menuStatus = 3;
                    bgStatus = 1;
                    if ( still == 0 )
                    {
                        ccSleepAllThread();
                        StillOn();
                    }
                    ccChangeCmndTarget( 0 );
                    proccess = 10;
                    break;
                }
                ccPGuso *pg = (ccPGuso *)cmndTarget;

                pg->foodMode = 1;
                pg->chatFlag = 1;
                ccChangeCmndTarget( 0 );
            }
            ChangeMenu();
        }
        }
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            ccOpenHelp( ccKanjiStrSeparate( breedingMenuHelp[0], 0 ), 0 );
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            ccChangeCmndTarget( cmndTargetPrev );
            bgStatus = 3;
            proccess = 4;
        }
        break;
    case 20:
        fade = menuFade->EntryFade( 10, 0, 0x80000000, 0.0f, 0.0f, 512.0f,
                                    448.0f );
        proccess++;
        break;
    case 21:
        if ( menuFade->CheckFade( fade ) == 0 )
        {
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            proccess++;
        }
        break;
    case 22:
        menuFade->ContinueFade( fade, 10, 0 );
        proccess++;
        break;
    case 23:
        if ( menuFade->CheckFade( fade ) == 0 )
        {
            menuFade->DeleteFade( fade );
            cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
            mapStatus = 1;
            cursolOff = 0;
            CloseMenu();
        }
        break;
    }
}
#endif

/*
================
ccMenuCtrl::InuMenuDisp
================
*/
void ccMenuCtrl::InuMenuDisp()
{
    GROWTH_PARAM *g;
    int y;
    int x;
    int i;
    ccMenuList *ml;

    menuWindow->SetPos( 336.0f, 36.0f );
    menuWindow->DispSquare( 9, 6, "STATUS" );
    SetSpriteColor( settingKanji[0], 7 );
    settingKanji[0]->SetAlpha( alpha );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    settingKanji[0]->Extract( breedingMenuStr );
    for ( i = 0; i < 6; i++ )
    {
        settingKanji[0]->SetPos( 350.0f, i * 20 + 52 );
        settingKanji[0]->MakePacket( i, 1 );
    }
    g = ccGetGrowth( saveData, game->town );
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->SetPos( 434.0f, 52.0f );
    font->MakeSignedNum( 3, g->size );
    font->SetPos( 434.0f, 72.0f );
    font->MakeSignedNum( 3, g->smell );
    font->SetPos( 434.0f, 92.0f );
    font->MakeSignedNum( 3, g->crooked );
    font->SetPos( 434.0f, 112.0f );
    font->MakeSignedNum( 3, g->cruel );
    font->SetPos( 434.0f, 132.0f );
    font->MakeSignedNum( 3, g->iq );
    font->SetPos( 434.0f, 152.0f );
    font->MakeSignedNum( 3, g->pure );
}

/*
================
ccMenuCtrl::BreedingMenu
================
*/
#ifdef NON_MATCHING // 0054bdd0 BreedingMenu__10ccMenuCtrlFv OPEN: 54 of 999 words, register/schedule: the loop counter, `my` and the button result registers (a block-local button variable gets 36 words but moves it out of retail's a2); lines: same statements
void ccMenuCtrl::BreedingMenu()
{
    ccMenuList *ml;                          // s1
    char str[145];                           // sp+80
    int i;                                   // v0
    int my;                                  // a1
    ccPGuso *pg;                             // s2
    char *imp;                               // v0
    int mn;                                  // s2
    char strn[33];                           // sp+240
    ccCharBaseParam *base;                   // v0
    ccEvMsgData *msg;                        // s1

    ml = &menuList[menu];
    pg = (ccPGuso *)cmndTargetPrev;
    switch ( proccess )
    {
    case 0:
        ml->index = 0;
        ml->select = 0;
        ml->dy = 0;
        ml->my = 0;
        imp = saveData->impItemList;
        for ( i = 26; i < 42; i++ )
        {
            if ( imp[i] > 0 )
            {
                ml->my++;
            }
        }
        if ( ml->my > 0 )
        {
            ml->y = ml->my;
            if ( ml->y > 8 )
            {
                ml->y = 8;
            }
            exceptionDisp = 1;
            proccess++;
        }
        else
        {
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        break;
    case 1:
        SelectScr( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            exceptionDisp = 2;
            waitCount = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 2:
        imp = saveData->impItemList;
        my = 0;
        mn = 0;
        for ( i = 26; i < 42; i++ )
        {
            if ( imp[i] > 0 )
            {
                if ( my == ml->select )
                {
                    mn = imp[i];
                    itemNum = i | 0xf0000;
                    break;
                }
                my++;
            }
        }
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            waitCount++;
            if ( waitCount > mn )
            {
                waitCount = mn;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            waitCount--;
            if ( waitCount <= 0 )
            {
                waitCount = 1;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            if ( waitCount < mn )
            {
                waitCount += 10;
                ccSeOn( 17 );
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            if ( waitCount > 1 )
            {
                waitCount -= 10;
                ccSeOn( 17 );
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
            }
            else
            {
                waitCount = 1;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            exceptionDisp = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            strcpy( str, ccKanjiStrSeparate( breedingMenuHelp[1], 0 ) );
            dec2sjis( waitCount, strn, 16, 0 );
            strcat( str, strn );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
            strcat( str, "#W." );
            ccOpenHelp( str, 0 );
            ExtractKanji( dialogDefault );
            ml->x = 6;
            ml->y = 2;
            ml->sx = ml->select;
            ml->select = 0;
            ml->disp = 11;
            exceptionDisp = 0;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 0 )
            {
                pg->EntryAffect( plw.pw, 19, ( itemNum & 0xffff ) - 26,
                                 waitCount, 0 );
                saveData->DelItem( 0, itemNum >> 16, itemNum & 0xffff,
                                   waitCount );
            }
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 5:
        menuStatus = 3;
        proccess++;
        break;
    case 6:
        if ( menuStatus == 0 )
        {
            if ( pg->growthNum )
            {
                waitCount = 0;
                proccess = 10;
            }
            else
            {
                ml->disp = 4;
                menuStatus = 1;
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                proccess = 0;
            }
        }
        break;
    case 10:
        switch ( pg->growthNum )
        {
        case 0:
            proccess++;
            break;
        case 1:
            break;
        case 2:
            if ( waitCount == 0 )
            {
                ccMsg->Open( &pgEvoMsg[0], 0, -1, -1 );
            }
            else if ( waitCount == 60 )
            {
                ccMsg->Change( &pgEvoMsg[1], 0, -1, -1 );
            }
            else if ( waitCount == 120 )
            {
                ccMsg->Close();
            }
            waitCount++;
            break;
        case 3:
            base = pg->base;
            msg = (ccEvMsgData *)base->msg;
            msg += pg->msgNum;
            ccOpenTalk( msg, pg->base->name, ccCheckVoiceGrp( base->id ),
                        pg->msgNum );
            proccess += 2;
            break;
        case 5:
            ml->index = 1;
            proccess = 20;
            break;
        }
        break;
    case 11:
        ml->disp = 4;
        menuStatus = 1;
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        proccess = 0;
        break;
    case 12:
        if ( ccMsg->Check( 1 ) )
        {
            ml->index = 1;
            if ( pg->exist )
            {
                proccess++;
            }
            else if ( saveData->GetItemNum( 0, 15, 49 ) > 0 )
            {
                proccess = 20;
            }
            else
            {
                bgStatus = 1;
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                waitCount = 0;
                proccess += 2;
            }
            pg->growthNum = 4;
        }
        break;
    case 13:
        if ( pg->growthNum == 5 )
        {
            proccess = 20;
        }
        break;
    case 14:
        if ( waitCount++ > 8 )
        {
            strcpy( str, ccKanjiStrSeparate( getItemMenuStr, 0 ) );
            strcat( str, "#G" );
            strcat( str, ccGetItemName( 15, 49 ) );
            strcat( str, "#W!" );
            ccOpenHelp( str, ccKanjiStrSeparate( getItemMenuStr, 8 ) );
            saveData->AddItem( 0, 15, 49, 1 );
            ccSeOn( 74 );
            proccess++;
        }
        break;
    case 15:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            proccess = 20;
        }
        break;
    case 20:
        fade = menuFade->EntryFade( 10, 0, 0x80000000, 0.0f, 0.0f, 512.0f,
                                    448.0f );
        proccess++;
        break;
    case 21:
        if ( !menuFade->CheckFade( fade ) )
        {
            pg->EntryAffect( plw.pw, 11, 0, 0, 0 );
            proccess++;
        }
        break;
    case 22:
        menuFade->ContinueFade( fade, 10, 0 );
        proccess++;
        break;
    case 23:
        if ( !menuFade->CheckFade( fade ) )
        {
            menuFade->DeleteFade( fade );
            if ( ml->index == 0 )
            {
                ccChangeCmndTarget( cmndTargetPrev );
                ReturnMenu();
            }
            else
            {
                pg->EntryAffect( plw.pw, 0, 0, 0, 0 );
                mapStatus = 1;
                cursolOff = 0;
                CloseMenu();
            }
        }
        break;
    }
}
#endif

/*
================
ccMenuCtrl::BreedingMenuDisp
================
*/
void ccMenuCtrl::BreedingMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    int i;
    char *imp;
    int impi;
    int my;
    int dy;
    int x;
    int y;
    int df;
    GROWTH_PARAM *g;
    FOOD_PARAM *f;

    ml = &menuList[menu];
    if ( exceptionDisp == 1 )
    {
        SetSpriteColor( menuWindow, 7 );
        SetSpriteColor( menuKanji, 7 );
        SetFontColor( font, 7 );
    }
    else
    {
        SetSpriteColor( menuWindow, 0 );
        SetSpriteColor( menuKanji, 0 );
        SetFontColor( font, 0 );
    }
    menuWindow->SetAlpha( alpha );
    menuKanji->SetAlpha( alpha );
    menuKanji->SetClm( 16, 0, 0, 1 );
    font->SetAlpha( alpha );
    font->SetType( 1 );
    menuWindow->SetPos( 39.0f, 36.0f );
    if ( ml->my > ml->y )
    {
        menuWindow->DispSquareSB( 11, ml->y, ml->dy, ml->my, 0,
                                  ccListTitle( ml ) );
    }
    else
    {
        menuWindow->DispSquare( 11, ml->y, ccListTitle( ml ) );
    }
    str[0] = 0;
    imp = saveData->impItemList;
    my = 0;
    dy = 0;
    for ( i = 26; i < 42; i++ )
    {
        if ( imp[i] > 0 )
        {
            if ( my >= ml->dy )
            {
                ccKanjiStrcat( str, ccGetItemName( 15, i ), 16 );
                if ( dy == ml->select - ml->dy )
                {
                    df = 3;
                    if ( exceptionDisp == 2 )
                    {
                        df = 2;
                    }
                    menuWindow->DispSelectCursol( 39.0f, dy * 20 + 52, 11,
                                                  dy, alpha, df );
                    impi = i;
                }
                font->SetPos( 175.0f, dy * 20 + 52 );
                font->MakeNum( 0, 3, imp[i] );
                menuKanji->SetPos( 53.0f, dy * 20 + 52 );
                menuKanji->MakePacket( dy, 1 );
                dy++;
                if ( dy >= 8 )
                {
                    break;
                }
            }
            my++;
        }
    }
    menuKanji->Extract( str );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 336.0f, 36.0f );
    menuWindow->DispSquare( 9, 6, "STATUS" );
    SetSpriteColor( settingKanji[0], 7 );
    settingKanji[0]->SetAlpha( alpha );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    settingKanji[0]->Extract( breedingMenuStr );
    for ( i = 0; i < 6; i++ )
    {
        settingKanji[0]->SetPos( 350.0f, i * 20 + 52 );
        settingKanji[0]->MakePacket( i, 1 );
    }
    g = ccGetGrowth( saveData, game->server );
    if ( exceptionDisp == 2 )
    {
        f = &foodTbl[impi - 26];
        if ( f->size < 0 )
        {
            SetFontColor( font, 23 );
        }
        else if ( f->size > 0 )
        {
            SetFontColor( font, 20 );
        }
        else
        {
            SetFontColor( font, 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 52.0f );
        font->MakeSignedNum( 3, f->size * waitCount + g->size );
        if ( f->smell < 0 )
        {
            SetFontColor( font, 23 );
        }
        else if ( f->smell > 0 )
        {
            SetFontColor( font, 20 );
        }
        else
        {
            SetFontColor( font, 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 72.0f );
        font->MakeSignedNum( 3, f->smell * waitCount + g->smell );
        if ( f->crooked < 0 )
        {
            SetFontColor( font, 23 );
        }
        else if ( f->crooked > 0 )
        {
            SetFontColor( font, 20 );
        }
        else
        {
            SetFontColor( font, 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 92.0f );
        font->MakeSignedNum( 3, f->crooked * waitCount + g->crooked );
        if ( f->cruel < 0 )
        {
            SetFontColor( font, 23 );
        }
        else if ( f->cruel > 0 )
        {
            SetFontColor( font, 20 );
        }
        else
        {
            SetFontColor( font, 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 112.0f );
        font->MakeSignedNum( 3, f->cruel * waitCount + g->cruel );
        if ( f->iq < 0 )
        {
            SetFontColor( font, 23 );
        }
        else if ( f->iq > 0 )
        {
            SetFontColor( font, 20 );
        }
        else
        {
            SetFontColor( font, 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 132.0f );
        font->MakeSignedNum( 3, f->iq * waitCount + g->iq );
        if ( f->pure < 0 )
        {
            SetFontColor( font, 23 );
        }
        else if ( f->pure > 0 )
        {
            SetFontColor( font, 20 );
        }
        else
        {
            SetFontColor( font, 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 152.0f );
        font->MakeSignedNum( 3, f->pure * waitCount + g->pure );
    }
    else
    {
        SetFontColor( font, 7 );
        font->SetAlpha( alpha );
        font->SetPos( 434.0f, 52.0f );
        font->MakeSignedNum( 3, g->size );
        font->SetPos( 434.0f, 72.0f );
        font->MakeSignedNum( 3, g->smell );
        font->SetPos( 434.0f, 92.0f );
        font->MakeSignedNum( 3, g->crooked );
        font->SetPos( 434.0f, 112.0f );
        font->MakeSignedNum( 3, g->cruel );
        font->SetPos( 434.0f, 132.0f );
        font->MakeSignedNum( 3, g->iq );
        font->SetPos( 434.0f, 152.0f );
        font->MakeSignedNum( 3, g->pure );
    }
    if ( exceptionDisp == 2 )
    {
        y = ( ml->select - ml->dy ) * 20 + 54;
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        menuWindowPr->SetPos( 257.0f, y - 16 );
        menuWindowPr->DispSquare( 2, 1, 0 );
        menuWindowPr->DispSelectCursol( 257.0f, y, 2, ml->select - ml->dy,
                                        alpha, 6 );
        SetFontColor( font, 22 );
        font->SetAlpha( alpha );
        font->SetPos( 277.0f, y );
        font->MakeNum( 0, 2, waitCount );
    }
}

/*
================
ccMenuCtrl::TalkMenu
================
*/
void ccMenuCtrl::TalkMenu()
{
    ccItemList *il;
    int tn;
    int i;
    int ln;
    int mn;
    char str[3][62];
    char strN[33];
    int tf;
    ccEvMsgData *msg;
    ccEvMsgData **msgp;
    ccCharBaseParam *base;

    switch ( proccess )
    {
    case 0:
        if ( ccCheckTarget( cmndTarget ) )
        {
            base = cmndTarget->base;
            if ( base->msg )
            {
                cmndTarget->EntryAffect( plw.pw, 15, 0, 0, 0 );
                msgp = (ccEvMsgData **)base->msg;
                if ( base->type & 4 )
                {
                    msg = msgp[saveData->talkNum[base->id]] + talkNum;
                    ccOpenTalk( msg, cmndTarget->base->name, -31,
                                base->id * 2 + 1 );
                }
                else if ( base->type & 8 )
                {
                    if ( base->id >= 66 && base->id < 80 )
                    {
                        if ( !talkTradeFlag )
                        {
                            tf = talkNum;
                            talkNum = -1;
                            for ( int i = 0; i < 3; i++ )
                            {
                                tf++;
                                if ( tf > 2 )
                                {
                                    tf = 0;
                                }
                                if ( ccGetTradeSW( saveData, base->id - 66,
                                                   tf ) )
                                {
                                    talkNum = tf;
                                    break;
                                }
                            }
                        }
                        if ( talkNum >= 0 )
                        {
                            talkTradeFlag = 0;
                            il = tpcTradeList[base->id - 66][talkNum];
                            ln = 0;
                            str[0][0] = 0;
                            str[1][0] = 0;
                            str[2][0] = 0;
                            mn = 0;
                            for ( i = 1; i < 3; i++ )
                            {
                                if ( il[i].category >= 0 )
                                {
                                    mn++;
                                }
                            }
                            strcpy( str[ln],
                                    ccKanjiStrSeparate( tpcTalkStr, 0 ) );
                            dec2sjis( il[0].num, strN, 16, 0 );
                            strcat( str[ln], strN );
                            strcat( str[ln], " #G" );
                            strcat( str[ln], ccGetItemName( il[0].category,
                                                            il[0].id ) );
                            strcat( str[ln],
                                    ccKanjiStrSeparate( tpcTalkStr, 1 ) );
                            ln++;
                            dec2sjis( il[1].num, strN, 16, 0 );
                            strcpy( str[ln], strN );
                            strcat( str[ln], " #G" );
                            strcat( str[ln], ccGetItemName( il[1].category,
                                                            il[1].id ) );
                            if ( mn == 1 )
                            {
                                strcat( str[ln], "#W." );
                            }
                            else
                            {
                                strcat( str[ln], "#W, " );
                            }
                            if ( mn >= 2 )
                            {
                                dec2sjis( il[2].num, strN, 16, 0 );
                                strcat( str[ln], strN );
                                strcat( str[ln], " #G" );
                                strcat( str[ln],
                                        ccGetItemName( il[2].category,
                                                       il[2].id ) );
                                if ( mn == 2 )
                                {
                                    strcat( str[ln], "#W." );
                                }
                                else
                                {
                                    strcat( str[ln], "#W," );
                                }
                                ln++;
                            }
                            if ( mn == 3 )
                            {
                                dec2sjis( il[3].num, strN, 16, 0 );
                                strcpy( str[ln], strN );
                                strcat( str[ln], " #G" );
                                strcat( str[ln],
                                        ccGetItemName( il[3].category,
                                                       il[3].id ) );
                                strcat( str[ln], "#W." );
                            }
                            ccMsgData m;

                            m.emode = 0;
                            m.str[0] = 0;
                            m.str[1] = str[0];
                            m.str[2] = str[1];
                            m.str[3] = str[2];
                            ccOpenTalk( &m, cmndTarget->base->name, -1, -1 );
                        }
                        else
                        {
                            ccMsgData m;

                            m.emode = 0;
                            m.str[0] = 0;
                            m.str[1] =
                                ccKanjiStrSeparate( tradeMenuHelp[6], 0 );
                            m.str[2] =
                                ccKanjiStrSeparate( tradeMenuHelp[6], 1 );
                            m.str[3] =
                                ccKanjiStrSeparate( tradeMenuHelp[6], 2 );
                            ccOpenTalk( &m, cmndTarget->base->name, -1, -1 );
                        }
                    }
                    else
                    {
                        tn = 1;
                        if ( talkLoopCnt < 3 )
                        {
                            tn = ccGetTalkTop( talkNum, saveData->talkNum[0] );
                            talkLoopCnt++;
                            talkNum++;
                            if ( talkNum > 2 )
                            {
                                talkNum = 0;
                            }
                        }
                        msg = msgp[tn];
                        ccOpenTalk( msg, cmndTarget->base->name, -1, -1 );
                    }
                }
                else if ( base->type & 0x08001f00 )
                {
                    msg = msgp[game->server] + talkNum;
                    ccOpenTalk( msg, cmndTarget->base->name, -1, -1 );
                }
                else
                {
                    msg = (ccEvMsgData *)msgp + talkNum;
                    ccOpenTalk( msg, cmndTarget->base->name,
                                ccCheckVoiceGrp( base->id ), talkNum );
                }
            }
            else
            {
                ReturnMenu();
            }
        }
        else
        {
            CloseMenu();
        }
        proccess++;
        break;
    case 1:
        if ( ccCheckTarget( cmndTarget ) == 0 )
        {
            CloseMenu();
        }
        else if ( ccMsg->Check( 1 ) )
        {
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::TradeMenu
================
*/
#ifdef NON_MATCHING // 0054e720 TradeMenu__10ccMenuCtrlFv OPEN: 57 of 867 words, register/schedule: the item loops' count and index registers; lines: same statements
void ccMenuCtrl::TradeMenu()
{
    ccMenuList *ml;                          // s4
    int id;                                  // a1
    ccCharBaseParam *base;                   // v0
    int tf;                                  // s0
    ccItemList *il;                          // v0
    ccItemList *tsil;                        // v0
    int tsn;                                 // a0
    int isn;                                 // v1
    short is[40];                            // sp+96
    short ts[16];                            // sp+176
    ccMsgData m;                             // sp+208
    int i;                                   // v0

    ml = &menuList[menu];
    isn = 0;
    tsn = 0;
    tf = 0;
    il = saveData->itemList[0];
    for ( i = 0; i < 40; i++ )
    {
        is[i] = -1;
        if ( il->category >= 0 && il->category != 15 && il->id >= 0 )
        {
            is[isn] = i;
            isn++;
        }
        il++;
    }
    if ( !cmndTargetPrev )
    {
        proccess = 100;
    }
    else
    {
        base = cmndTargetPrev->base;
        if ( base->type & 4 )
        {
            tsil = saveData->spcTradeList[base->id - 1];
        }
        else if ( base->type & 0x02000018 )
        {
            if ( base->id >= 66 && base->id < 80 )
            {
                tsil = &tpcTradeList[base->id - 66][0][0];
                tf = 1;
            }
            else
            {
                if ( base->id >= 145 && base->id < 154 )
                {
                    id = base->id - 109;
                }
                else
                {
                    id = base->id - 30;
                }
                tsil = saveData->npcTradeList[id];
            }
        }
        if ( !tf )
        {
            il = tsil;
            for ( i = 0; i < 16; i++ )
            {
                ts[i] = -1;
                if ( il->category >= 0 && il->category != 15 && il->id >= 0 )
                {
                    ts[tsn] = i;
                    tsn++;
                }
                il++;
            }
        }
        else
        {
            for ( i = 0; i < 16; i++ )
            {
                ts[i] = -1;
                if ( i < 3 )
                {
                    il = &tsil[i * 4];
                    if ( il->category >= 0 )
                    {
                        if ( il->category != 15 )
                        {
                            if ( il->id >= 0 )
                            {
                                if ( ccGetTradeSW( saveData, base->id - 66, i ) )
                                {
                                    ts[tsn] = i;
                                    tsn++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    switch ( proccess )
    {
    case 0:
        talkTradeFlag = 1;
        ml->disp = 4;
        if ( isn == 0 )
        {
            proccess = 20;
        }
        else if ( tsn == 0 )
        {
            proccess = 30;
        }
        else
        {
            if ( !ml->index )
            {
                temp[0] = 0;
                temp[1] = 0;
                temp[2] = 0;
                temp[3] = 0;
                temp[4] = 0;
                temp[5] = 0;
                temp[6] = 0;
                temp[7] = 0;
                drainItem[0] = -1;
                drainItem[1] = -1;
                drainItem[2] = -1;
                drainItem[3] = -1;
                ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[0], 0 ),
                            ccKanjiStrSeparate( tradeMenuHelp[0], 1 ) );
            }
            bgStatus = 1;
            if ( !still )
            {
                ccSleepAllThread();
                StillOn();
            }
            ml->my = 0;
            ml->y = 0;
            exceptionDisp = 0;
            proccess++;
        }
        break;
    case 1:
        if ( ml->index == 0 )
        {
            if ( ccMsg->Check( 0 ) )
            {
                ccMsg->Close();
                waitCount = 0;
                ml->index = 1;
                proccess++;
            }
        }
        else
        {
            waitCount = 6;
            proccess++;
        }
        break;
    case 2:
        if ( waitCount++ > 6 )
        {
            ml->my = tsn;
            if ( tsn < 8 )
            {
                ml->y = tsn;
            }
            else
            {
                ml->y = 8;
            }
            menuStatus = 1;
            exceptionDisp = 1;
            menuWindow->InitCursol( 0 );
            menuWindowPr->InitCursol( 0 );
            proccess++;
        }
        break;
    case 3:
        ml->select = temp[4];
        ml->dy = temp[5];
        SelectScr( 0, 0, 0 );
        temp[4] = ml->select;
        temp[5] = ml->dy;
        if ( tf )
        {
            il = &tsil[ts[temp[4]] * 4];
        }
        else
        {
            il = &tsil[ts[temp[4]]];
        }
        if ( ( ccSys->pad[0].push & 0x10 ) )
        {
            if ( il->category >= 0 )
            {
                if ( il->category < 10 )
                {
                    ccSeOn( 18 );
                    itemNum = ( il->category << 16 ) | il->id;
                    ChangeMenu( 64 );
                    break;
                }
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 100;
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            drainItem[0] = ccGetItemCode( il );
            temp[0] = il->num;
            menuStatus = 3;
            ml->index = 0;
            ChangeMenu( 49 );
            break;
        }
        m.emode = 256;
        ccSetItemHelp( &m, il->category, il->id );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 20:
        bgStatus = 1;
        if ( !still )
        {
            ccSleepAllThread();
            StillOn();
        }
        ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[3], 0 ), 0 );
        proccess++;
        break;
    case 21:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 30:
        bgStatus = 1;
        if ( !still )
        {
            ccSleepAllThread();
            StillOn();
        }
        ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[3], 0 ), 0 );
        proccess++;
        break;
    case 31:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 40:
        bgStatus = 1;
        if ( !still )
        {
            ccSleepAllThread();
            StillOn();
        }
        ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[4], 0 ),
                    ccKanjiStrSeparate( tradeMenuHelp[4], 1 ) );
        proccess++;
        break;
    case 41:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 100:
        menuStatus = 3;
        bgStatus = 3;
        ml->index = 0;
        exceptionDisp = 0;
        ccChangeCmndTarget( cmndTargetPrev );
        if ( mode == 1 && still == 1 )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
        }
        ReturnMenu();
        break;
    }
}
#endif

// invented name: whether an item is worth more than a price
static inline int ccCheckPrice( int ca, int id, int price )
{
    return ccGetItemPrice( ca, id ) > price;
}

/*
================
ccMenuCtrl::TradeSubMenu
================
*/
#ifdef NON_MATCHING // 0054f4b0 TradeSubMenu__10ccMenuCtrlFv OPEN: 65 of 2096 words, register/schedule: the list pointers, the trade flag and the loop counter sit in other registers (a1/a2, s1/s3); lines: same statements; the S row is the AddSpcItem condition over two lines
void ccMenuCtrl::TradeSubMenu()
{
    ccItemList *tsil;
    ccMenuList *ml;
    int i;
    short is[40];
    short ts[16];
    int isn;
    int tsn;
    ccItemList *isil;
    ccItemList *il;
    int tf;

    ml = &menuList[menu];
    isn = 0;
    tsn = 0;
    tf = 0;
    isil = saveData->GetItemList( 0 );
    il = isil;
    for ( i = 0; i < 40; i++ )
    {
        is[i] = -1;
        if ( il->category >= 0 && il->category != 15 && il->id >= 0 )
        {
            is[isn] = i;
            isn++;
        }
        il++;
    }
    if ( !cmndTargetPrev )
    {
        proccess = 100;
    }
    else
    {
        ccCharBaseParam *base = cmndTargetPrev->GetBaseParam();

        if ( base->type & 4 )
        {
            tsil = saveData->spcTradeList[base->id - 1];
        }
        else if ( base->type & 0x02000018 )
        {
            if ( base->id >= 66 && base->id < 80 )
            {
                tsil = &tpcTradeList[base->id - 66][0][0];
                tf = 1;
            }
            else
            {
                int id;

                if ( base->id >= 145 && base->id < 154 )
                {
                    id = base->id - 109;
                }
                else
                {
                    id = base->id - 30;
                }
                tsil = saveData->npcTradeList[id];
            }
        }
        if ( !tf )
        {
            il = tsil;
            for ( i = 0; i < 16; i++ )
            {
                ts[i] = -1;
                if ( il->category >= 0 && il->category != 15 && il->id >= 0 )
                {
                    ts[tsn] = i;
                    tsn++;
                }
                il++;
            }
        }
        else
        {
            for ( i = 0; i < 16; i++ )
            {
                ts[i] = -1;
                if ( i < 3 )
                {
                    il = &tsil[i * 4];
                    if ( il->category >= 0 )
                    {
                        if ( il->category != 15 )
                        {
                            if ( il->id >= 0 )
                            {
                                if ( ccGetTradeSW( saveData, base->id - 66, i ) )
                                {
                                    ts[tsn] = i;
                                    tsn++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        if ( !ml->index )
        {
            ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[1], 0 ),
                        ccKanjiStrSeparate( tradeMenuHelp[1], 1 ),
                        ccKanjiStrSeparate( tradeMenuHelp[1], 2 ) );
        }
        ml->my = 0;
        ml->y = 0;
        exceptionDisp = 0;
        proccess++;
        break;
    case 1:
        if ( ml->index == 0 )
        {
            if ( ccMsg->Check( 0 ) )
            {
                ccMsg->Close();
                waitCount = 0;
                ml->index = 1;
                proccess++;
            }
        }
        else
        {
            waitCount = 6;
            proccess++;
        }
        break;
    case 2:
        if ( waitCount++ > 6 )
        {
            ml->my = isn;
            if ( isn < 8 )
            {
                ml->y = isn;
            }
            else
            {
                ml->y = 8;
            }
            menuStatus = 1;
            exceptionDisp = 2;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 3:
    {
        ml->select = temp[6];
        ml->dy = temp[7];
        SelectScr( 0, 0, 0 );
        temp[6] = ml->select;
        temp[7] = ml->dy;
        il = &isil[is[temp[6]]];
        if ( ( ccSys->pad[0].push & 0x10 ) )
        {
            if ( il->category >= 0 )
            {
                if ( il->category < 10 )
                {
                    ccSeOn( 18 );
                    itemNum = ( il->category << 16 ) | il->id;
                    ChangeMenu( 64 );
                    break;
                }
            }
        }

        int in = 0;

        if ( ccSys->pad[0].repeat & saveData->assignPADcancel )
        {
            in = saveData->assignPADcancel;
        }
        if ( ccSys->pad[0].repeat & saveData->assignPADok )
        {
            in = saveData->assignPADok;
        }

        if ( in == saveData->assignPADcancel )
        {
            int code = ccGetItemCode( il );
            int cf = 0;

            if ( drainItem[1] == code )
            {
                cf = 1;
                temp[1]--;
                if ( temp[1] <= 0 )
                {
                    drainItem[1] = -1;
                    temp[1] = 0;
                }
            }
            else if ( drainItem[2] == code )
            {
                cf = 1;
                temp[2]--;
                if ( temp[2] <= 0 )
                {
                    drainItem[2] = -1;
                    temp[2] = 0;
                }
            }
            else if ( drainItem[3] == code )
            {
                cf = 1;
                temp[3]--;
                if ( temp[3] <= 0 )
                {
                    drainItem[3] = -1;
                    temp[3] = 0;
                }
            }
            else if ( ccSys->pad[0].push & saveData->assignPADcancel )
            {
                cf = 1;
                proccess = 100;
            }
            if ( cf )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                ccSeOn( 19 );
            }
        }
        else if ( in == saveData->assignPADok )
        {
            int cf = 0;

            if ( tf )
            {
                int n;
                int j;
                int id;
                int ca;

                il = ccGetTpcItem( tsil, ts[temp[4]] ) + 1;
                n = 0;
                for ( int k = 0; k < 3; k++ )
                {
                    if ( il[k].category < 0 || il[k].id < 0 || il[k].num <= 0 )
                    {
                        n++;
                        continue;
                    }
                    for ( j = 0; j < 3; j++ )
                    {
                        id = drainItem[j + 1];
                        ca = id >> 16;
                        id &= 0xffff;
                        if ( ca == il[k].category && id == il[k].id
                             && temp[j + 1] >= il[k].num )
                        {
                            n++;
                            break;
                        }
                    }
                }
                if ( n >= 3 )
                {
                    if ( ccSys->pad[0].push & saveData->assignPADok )
                    {
                        menuWindow->InitCursol( 1 );
                        menuWindowPr->InitCursol( 1 );
                        ccSeOn( 18 );
                        menuStatus = 3;
                        proccess++;
                        break;
                    }
                    cf = -1;
                }
                else
                {
                    cf++;
                }
            }
            else
            {
                int rate0;
                int rate1;
                int rate2;
                int rate3;
                int pr0;
                int pr1;
                int pr2;
                int pr3;

                rate0 = 10;
                rate1 = 10;
                rate2 = 10;
                rate3 = 10;
                pr0 = ccGetItemPrice( drainItem[0] >> 16,
                                      drainItem[0] & 0xffff ) * temp[0];
                pr1 = 0;
                pr2 = 0;
                pr3 = 0;
                if ( drainItem[1] != drainItem[0] )
                {
                    pr1 = ccGetItemPrice( drainItem[1] >> 16,
                                          drainItem[1] & 0xffff ) * temp[1];
                }
                if ( drainItem[2] != drainItem[0] )
                {
                    pr2 = ccGetItemPrice( drainItem[2] >> 16,
                                          drainItem[2] & 0xffff ) * temp[2];
                }
                if ( drainItem[3] != drainItem[0] )
                {
                    pr3 = ccGetItemPrice( drainItem[3] >> 16,
                                          drainItem[3] & 0xffff ) * temp[3];
                }

                ccCharBaseParam *base = cmndTargetPrev->GetBaseParam();

                if ( ( base->type & 4 ) && base->id == 1 )
                {
                    if ( ( drainItem[1] >> 16 ) == 14
                         && ( drainItem[1] & 0xffff ) == 10 )
                    {
                        pr1 = temp[1] * 50000;
                    }
                    if ( ( drainItem[2] >> 16 ) == 14
                         && ( drainItem[2] & 0xffff ) == 10 )
                    {
                        pr2 = temp[2] * 50000;
                    }
                    if ( ( drainItem[3] >> 16 ) == 14
                         && ( drainItem[3] & 0xffff ) == 10 )
                    {
                        pr3 = temp[3] * 50000;
                    }
                }
                if ( cmndTargetPrev )
                {
                    if ( cmndTargetPrev->GetBaseParam()->type & 4 )
                    {
                        int fs;

                        rate0 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[0] >> 16,
                            drainItem[0] & 0xffff );
                        rate1 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[1] >> 16,
                            drainItem[1] & 0xffff );
                        rate2 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[2] >> 16,
                            drainItem[2] & 0xffff );
                        rate3 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[3] >> 16,
                            drainItem[3] & 0xffff );
                        fs = ( (ccSpcParam *)cmndTargetPrev->personality )
                                 ->friendship
                             / 200;
                        if ( fs > 5 )
                        {
                            fs = 5;
                        }
                        rate1 += fs;
                        rate2 += fs;
                        rate3 += fs;
                    }
                    else if ( base->type & 0x02000018 )
                    {
                        int id;

                        if ( base->id >= 145 && base->id < 154 )
                        {
                            id = base->id - 109;
                        }
                        else
                        {
                            id = base->id - 30;
                        }
                        rate0 = ccGetItemTradeRate( npcTradeRateTbl[id], drainItem[0] >> 16,
                                                    drainItem[0] & 0xffff );
                        rate1 = ccGetItemTradeRate( npcTradeRateTbl[id], drainItem[1] >> 16,
                                                    drainItem[1] & 0xffff );
                        rate2 = ccGetItemTradeRate( npcTradeRateTbl[id], drainItem[2] >> 16,
                                                    drainItem[2] & 0xffff );
                        rate3 = ccGetItemTradeRate( npcTradeRateTbl[id], drainItem[3] >> 16,
                                                    drainItem[3] & 0xffff );
                    }
                }
                pr0 *= rate0;
                pr1 *= rate1;
                pr2 *= rate2;
                pr3 *= rate3;
                if ( pr0 <= pr1 + pr2 + pr3 )
                {
                    if ( ccSys->pad[0].push & saveData->assignPADok )
                    {
                        menuWindow->InitCursol( 1 );
                        menuWindowPr->InitCursol( 1 );
                        ccSeOn( 18 );
                        menuStatus = 3;
                        proccess++;
                        break;
                    }
                    cf = -1;
                }
                else
                {
                    cf++;
                }
            }
            if ( cf >= 0 )
            {
                int id;

                il = &isil[is[temp[6]]];
                id = ccGetItemCode( il );
                if ( drainItem[1] == id )
                {
                    if ( temp[1] < il->num )
                    {
                        temp[1]++;
                        cf++;
                    }
                }
                else if ( drainItem[2] == id )
                {
                    if ( temp[2] < il->num )
                    {
                        temp[2]++;
                        cf++;
                    }
                }
                else if ( drainItem[3] == id )
                {
                    if ( temp[3] < il->num )
                    {
                        temp[3]++;
                        cf++;
                    }
                }
                else if ( drainItem[1] == -1 )
                {
                    drainItem[1] = id;
                    temp[1] = 1;
                    cf++;
                }
                else if ( drainItem[2] == -1 )
                {
                    drainItem[2] = id;
                    temp[2] = 1;
                    cf++;
                }
                else if ( drainItem[3] == -1 )
                {
                    drainItem[3] = id;
                    temp[3] = 1;
                    cf++;
                }
                if ( cf >= 2 )
                {
                    menuWindow->InitCursol( 1 );
                    menuWindowPr->InitCursol( 1 );
                    ccSeOn( 18 );
                }
            }
        }

        ccMsgData m;

        il = &isil[is[temp[6]]];
        m.emode = 256;
        ccSetItemHelp( &m, il->category, il->id );
        ccMsg->DispMsg( &m, 0 );
        break;
    }
    case 4:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 3;
            menuStatus = 1;
            ml->disp = 11;
            ml->x = 6;
            ml->y = 2;
            ml->select = 0;
            waitCount = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[2], 0 ), 0 );
            proccess++;
        }
        break;
    case 5:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 100;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess = 100;
            }
            else
            {
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 6:
        if ( menuStatus == 0 )
        {
            int in0;
            int in1;
            int in2;
            int in3;

            in0 = saveData->GetItemNum( 0, drainItem[0] >> 16,
                                        drainItem[0] & 0xffff );
            in1 = saveData->GetItemNum( 0, drainItem[1] >> 16,
                                        drainItem[1] & 0xffff );
            in2 = saveData->GetItemNum( 0, drainItem[2] >> 16,
                                        drainItem[2] & 0xffff );
            in3 = saveData->GetItemNum( 0, drainItem[3] >> 16,
                                        drainItem[3] & 0xffff );
            if ( in0 + temp[0] > 99 )
            {
                ml->index = 0;
                waitCount = 5;
                proccess = 40;
                break;
            }
            if ( saveData->GetItemSlot( 0 ) < 0 )
            {
                if ( in0 <= 0 )
                {
                    if ( ( in1 == 0 || in1 - temp[1] > 0 ) )
                    {
                        if ( ( in2 == 0 || in2 - temp[2] > 0 ) )
                        {
                            if ( ( in3 == 0 || in3 - temp[3] > 0 ) )
                            {
                                ml->index = 0;
                                waitCount = 4;
                                proccess = 40;
                                break;
                            }
                        }
                    }
                }
            }
            if ( drainItem[1] >= 0 )
            {
                saveData->DelItem( 0, drainItem[1] >> 16,
                                   drainItem[1] & 0xffff, temp[1] );
            }
            if ( drainItem[2] >= 0 )
            {
                saveData->DelItem( 0, drainItem[2] >> 16,
                                   drainItem[2] & 0xffff, temp[2] );
            }
            if ( drainItem[3] >= 0 )
            {
                saveData->DelItem( 0, drainItem[3] >> 16,
                                   drainItem[3] & 0xffff, temp[3] );
            }
            saveData->AddItem( 0, drainItem[0] >> 16, drainItem[0] & 0xffff,
                               temp[0] );
            ccSeOn( 74 );
            ccAddTrade( cmndTargetPrev->GetBaseParam()->type, cmndTargetPrev->GetBaseParam()->id );
            cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );

            ccCharBaseParam *base = cmndTargetPrev->GetBaseParam();

            if ( base->type & 4 )
            {
                saveData->DelSpcTradeList( base->id - 1, ts[temp[4]] );
            }
            else if ( base->type & 0x02000018 )
            {
                if ( !tf )
                {
                    int id;

                    if ( base->id >= 145 && base->id < 154 )
                    {
                        id = base->id - 109;
                    }
                    else
                    {
                        id = base->id - 30;
                    }
                    saveData->DelNpcTradeList( id, ts[temp[4]] );
                }
                else
                {
                    ccSetTradeSW( saveData, base->id - 66, ts[temp[4]], 0 );
                }
            }

            char str[39];

            strcpy( str, ccKanjiStrSeparate( getItemMenuStr, 0 ) );
            strcat( str, "#G" );
            strcat( str, ccGetItemName( drainItem[0] >> 16,
                                        drainItem[0] & 0xffff ) );
            strcat( str, "#W!" );
            ccOpenHelp( str, 0 );
            proccess++;
        }
        break;
    case 7:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            ml->index = 0;
            if ( cmndTargetPrev->GetBaseParam()->type & 4 )
            {
                bgStatus = 1;
                waitCount = 0;
                proccess++;
            }
            else
            {
                CloseMenu();
            }
        }
        break;
    case 8:
        if ( waitCount++ > 8 )
        {
            proccess = 10;
        }
        break;
    case 10:
        for ( int i = 1; i <= 3; i++ )
        {
            if ( drainItem[i] >= 0 )
            {
                int ca = drainItem[i] >> 16;
                int in = drainItem[i] & 0xffff;

                if ( ca == 12 )
                {
                    char str[64];

                    AddSpcItem( cmndTargetPrev, ca, in, temp[i], 1 );
                    strcpy( str, cmndTargetPrev->GetBaseParam()->name );
                    strcat( str,
                            ccKanjiStrSeparate( presentMenuHelp[5], 0 ) );
                    strcat( str, "#G" );
                    strcat( str, ccGetItemName( drainItem[i] >> 16,
                                                drainItem[i] & 0xffff ) );
                    strcat( str, "#W." );
                    ccOpenHelp( str, 0 );
                    ccSeOn( 92 );
                    drainItem[i] = -1;
                    proccess++;
                    break;
                }
            }
        }
        if ( proccess == 10 )
        {
            proccess = 15;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 8 )
        {
            proccess = 10;
        }
        break;
    case 15:
    {
        int pr;
        int ix = 0;

        for ( int i = 1; i <= 3; i++ )
        {
            if ( drainItem[i] >= 0 )
            {
                int ca = drainItem[i] >> 16;
                int in = drainItem[i] & 0xffff;

                if ( ca >= 0 )
                {
                    if ( ca < 10 )
                    {
                        if ( ccCheckPrice( ca, in, 0 ) )
                        {
                            pr = ccGetItemPrice( ca, in );
                            ix = i;
                            break;
                        }
                    }
                }
            }
        }
        if ( ix )
        {
            if ( AddSpcItem( cmndTargetPrev, drainItem[ix] >> 16,
                             drainItem[ix] & 0xffff, temp[ix], 1 )
                 == 1 )
            {
                char str[64];

                strcpy( str, cmndTargetPrev->GetBaseParam()->name );
                strcat( str, ccKanjiStrSeparate( presentMenuHelp[4], 0 ) );
                strcat( str, "#G" );
                strcat( str, ccGetItemName( drainItem[ix] >> 16,
                                            drainItem[ix] & 0xffff ) );
                strcat( str, "#W." );
                ccOpenHelp( str, 0 );
                drainItem[ix] = -1;
                proccess++;
            }
            else
            {
                drainItem[ix] = -1;
            }
        }
        else
        {
            proccess = 19;
        }
        break;
    }
    case 16:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 17:
        if ( waitCount++ > 8 )
        {
            proccess = 15;
        }
        break;
    case 19:
        for ( int i = 1; i <= 3; i++ )
        {
            if ( drainItem[i] >= 0 )
            {
                AddSpcItem( cmndTargetPrev, drainItem[i] >> 16,
                            drainItem[i] & 0xffff, temp[i], 1 );
            }
        }
        cmndTargetFix = 0;
        if ( cmndTargetPrev )
        {
            cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
        }
        CloseMenu();
        break;
    case 20:
        bgStatus = 1;
        if ( !still )
        {
            ccSleepAllThread();
            StillOn();
        }
        ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[3], 0 ), 0 );
        proccess++;
        break;
    case 21:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 30:
        bgStatus = 1;
        if ( !still )
        {
            ccSleepAllThread();
            StillOn();
        }
        ccOpenHelp( ccKanjiStrSeparate( tradeMenuHelp[3], 0 ), 0 );
        proccess++;
        break;
    case 31:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 40:
    {
        char *strw;

        bgStatus = 1;
        if ( !still )
        {
            ccSleepAllThread();
            StillOn();
        }
        strw = tradeMenuHelp[waitCount];
        if ( *ccKanjiStrSeparate( strw, 2 ) == 0 )
        {
            ccOpenHelp( ccKanjiStrSeparate( strw, 0 ),
                        ccKanjiStrSeparate( strw, 1 ) );
        }
        else
        {
            ccOpenHelp( ccKanjiStrSeparate( strw, 0 ),
                        ccKanjiStrSeparate( strw, 1 ),
                        ccKanjiStrSeparate( strw, 2 ) );
        }
        waitCount = 0;
        proccess++;
        break;
    }
    case 41:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 100:
        menuStatus = 3;
        bgStatus = 3;
        ml->index = 0;
        exceptionDisp = 0;
        ccChangeCmndTarget( cmndTargetPrev );
        if ( mode == 1 && still == 1 )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
        }
        ml->prev = menuList[ml->prev].prev;
        ReturnMenu();
        break;
    }
}
#endif

/*
================
ccMenuCtrl::TradeMenuDisp
================
*/
#ifdef NON_MATCHING // 00551570 TradeMenuDisp__10ccMenuCtrlFv OPEN: 364 of 2520 words, register/schedule: the menu and the item pointer sit in each other's saved register; the two character names load after the string address in retail order; lines: same statements; only-ours rows are `else if` and `}` lines retail files together
void ccMenuCtrl::TradeMenuDisp()
{
    ccMenuList *ml;
    ccItemList *il;
    char str[177];
    int i;
    float x;
    float y;
    int isn;
    short is[40];
    ccItemList *isil;
    int tf;
    int tsn;
    short ts[16];
    ccItemList *tsil;
    int pr0;
    int rate0;
    int rate1;
    int rate2;
    int rate3;
    int pr1;
    int pr2;
    int pr3;
    int my;

    ml = &menuList[menu];
    font->SetType( 1 );
    font->ctrl |= 0x10;
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    isn = 0;
    isil = saveData->GetItemList( 0 );
    il = isil;
    for ( i = 0; i < 40; i++ )
    {
        is[i] = -1;
        if ( il->category >= 0 && il->category != 15 && il->id >= 0 )
        {
            is[isn] = i;
            isn++;
        }
        il++;
    }
    tf = 0;
    tsn = 0;
    if ( cmndTargetPrev )
    {
        ccCharBaseParam *base = cmndTargetPrev->base;

        if ( base->type & 4 )
        {
            tsil = saveData->spcTradeList[base->id - 1];
        }
        else if ( base->type & 0x02000018 )
        {
            if ( base->id >= 66 && base->id < 80 )
            {
                tsil = &tpcTradeList[base->id - 66][0][0];
                tf = 1;
            }
            else
            {
                int id;

                if ( base->id >= 145 && base->id < 154 )
                {
                    id = base->id - 109;
                }
                else
                {
                    id = base->id - 30;
                }
                tsil = saveData->npcTradeList[id];
            }
        }
        if ( !tf )
        {
            il = tsil;
            for ( i = 0; i < 16; i++ )
            {
                ts[i] = -1;
                if ( il->category >= 0 && il->category != 15 && il->id >= 0 )
                {
                    ts[tsn] = i;
                    tsn++;
                }
                il++;
            }
        }
        else
        {
            for ( i = 0; i < 16; i++ )
            {
                ts[i] = -1;
                if ( i < 3 )
                {
                    il = &tsil[i * 4];
                    if ( il->category >= 0 )
                    {
                        if ( il->category != 15 )
                        {
                            if ( il->id >= 0 )
                            {
                                if ( ccGetTradeSW( saveData, base->id - 66, i ) )
                                {
                                    ts[tsn] = i;
                                    tsn++;
                                }
                            }
                        }
                    }
                }
            }
        }

        strcpy( str, tradeMenuStr );
        ccKanjiStrcat( str, cmndTargetPrev->GetName(), 16 );
        ccKanjiStrcat( str, plw.pw->GetName(), 16 );
        if ( drainItem[0] < 0 )
        {
            ccKanjiStrcat( str, 0, 16 );
        }
        else
        {
            ccKanjiStrcat( str, ccGetItemName( drainItem[0] >> 16,
                                              drainItem[0] & 0xffff ), 16 );
        }
        if ( drainItem[1] < 0 )
        {
            ccKanjiStrcat( str, 0, 16 );
        }
        else
        {
            ccKanjiStrcat( str, ccGetItemName( drainItem[1] >> 16,
                                              drainItem[1] & 0xffff ), 16 );
        }
        if ( drainItem[2] < 0 )
        {
            ccKanjiStrcat( str, 0, 16 );
        }
        else
        {
            ccKanjiStrcat( str, ccGetItemName( drainItem[2] >> 16,
                                              drainItem[2] & 0xffff ), 16 );
        }
        if ( drainItem[3] < 0 )
        {
            ccKanjiStrcat( str, 0, 16 );
        }
        else
        {
            ccKanjiStrcat( str, ccGetItemName( drainItem[3] >> 16,
                                              drainItem[3] & 0xffff ), 16 );
        }
        settingKanji[0]->Extract( str );
        settingKanji[0]->SetClm( 16, 0, 0, 1 );
        SetSpriteColor( settingKanji[0], 7 );
        settingKanji[0]->SetAlpha( alpha );
        y = 24.0f;
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( alpha );
        menuWindow->SetPos( 40.0f, y );
        menuWindow->DispTarget( ccKanjiStrlen( cmndTargetPrev->GetName() ), 0 );
        settingKanji[0]->SetPos( 65.0f, 30.0f );
        settingKanji[0]->MakePacket( 2, 1 );
        menuWindow->SetType( 1 );
        menuWindow->SetPos( 24.0f, 56.0f );
        menuWindow->DispSquare( 11, 2, 0 );
        if ( drainItem[0] >= 0 )
        {
            settingKanji[0]->SetPos( 38.0f, 64.0f );
            settingKanji[0]->MakePacket( 4, 1 );
            x = 24.0f;
            y = 24.0f;
            SetFontPos( font, (int)x + 140, (int)y + 40 );
            font->MakeNum( 0, 2, temp[0] );
        }
        if ( exceptionDisp < 3 )
        {
            if ( exceptionDisp == 1 )
            {
                SetSpriteColor( menuWindow, 7 );
            }
            else
            {
                SetSpriteColor( menuWindow, 0 );
            }
            menuWindow->SetAlpha( alpha );
            menuWindow->SetPos( 24.0f, 128.0f );
            menuWindow->DispSquareSB( 12, 8, temp[5], tsn, 0, 0 );
        }
        y = 24.0f;
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( alpha );
        menuWindow->SetPos( 322.0f, y );
        menuWindow->DispTarget( ccKanjiStrlen( plw.pw->GetName() ), 0 );
        settingKanji[0]->SetPos( 347.0f, 30.0f );
        settingKanji[0]->MakePacket( 3, 1 );
        menuWindow->SetType( 1 );
        menuWindow->SetPos( 306.0f, 56.0f );
        menuWindow->DispSquare( 11, 2, 0 );
        if ( drainItem[1] >= 0 )
        {
            il = &isil[is[temp[6]]];
            if ( il->category == drainItem[1] >> 16
                 && il->id == ( drainItem[1] & 0xffff ) && exceptionDisp < 3 )
            {
                SetSpriteColor( settingKanji[0], 22 );
                settingKanji[0]->SetAlpha( alpha );
                SetFontColor( font, 22 );
                font->SetAlpha( alpha );
            }
            else
            {
                SetSpriteColor( settingKanji[0], 7 );
                settingKanji[0]->SetAlpha( alpha );
                SetFontColor( font, 7 );
                font->SetAlpha( alpha );
            }
            settingKanji[0]->SetPos( 320.0f, 64.0f );
            x = 306.0f;
            settingKanji[0]->MakePacket( 5, 1 );
            y = 24.0f;
            SetFontPos( font, (int)x + 140, (int)y + 40 );
            font->MakeNum( 0, 2, temp[1] );
        }
        if ( drainItem[2] >= 0 )
        {
            il = &isil[is[temp[6]]];
            if ( il->category == drainItem[2] >> 16
                 && il->id == ( drainItem[2] & 0xffff ) && exceptionDisp < 3 )
            {
                SetSpriteColor( settingKanji[0], 22 );
                settingKanji[0]->SetAlpha( alpha );
                SetFontColor( font, 22 );
                font->SetAlpha( alpha );
            }
            else
            {
                SetSpriteColor( settingKanji[0], 7 );
                settingKanji[0]->SetAlpha( alpha );
                SetFontColor( font, 7 );
                font->SetAlpha( alpha );
            }
            settingKanji[0]->SetPos( 320.0f, 82.0f );
            x = 306.0f;
            settingKanji[0]->MakePacket( 6, 1 );
            y = 24.0f;
            SetFontPos( font, (int)x + 140, (int)y + 58 );
            font->MakeNum( 0, 2, temp[2] );
        }
        if ( drainItem[3] >= 0 )
        {
            il = &isil[is[temp[6]]];
            if ( il->category == drainItem[3] >> 16
                 && il->id == ( drainItem[3] & 0xffff ) && exceptionDisp < 3 )
            {
                SetSpriteColor( settingKanji[0], 22 );
                settingKanji[0]->SetAlpha( alpha );
                SetFontColor( font, 22 );
                font->SetAlpha( alpha );
            }
            else
            {
                SetSpriteColor( settingKanji[0], 7 );
                settingKanji[0]->SetAlpha( alpha );
                SetFontColor( font, 7 );
                font->SetAlpha( alpha );
            }
            settingKanji[0]->SetPos( 320.0f, 100.0f );
            x = 306.0f;
            settingKanji[0]->MakePacket( 7, 1 );
            y = 24.0f;
            SetFontPos( font, (int)x + 140, (int)y + 76 );
            font->MakeNum( 0, 2, temp[3] );
        }
        SetSpriteColor( settingKanji[0], 7 );
        settingKanji[0]->SetAlpha( alpha );
        SetFontColor( font, 7 );
        font->SetAlpha( alpha );
        if ( exceptionDisp < 3 )
        {
            if ( exceptionDisp == 2 )
            {
                SetSpriteColor( menuWindow, 7 );
            }
            else
            {
                SetSpriteColor( menuWindow, 0 );
            }
            menuWindow->SetAlpha( alpha );
            menuWindow->SetPos( 278.0f, 128.0f );
            menuWindow->DispSquareSB( 12, 8, temp[7], isn, 0, 0 );
        }

        pr0 = 0;
        if ( tf )
        {
            int n;

            il = ccGetTpcItem( tsil, ts[temp[4]] ) + 1;
            n = 0;
            for ( i = 0; i < 3; i++ )
            {
                if ( il[i].category < 0 || il[i].id < 0 || il[i].num <= 0 )
                {
                    n++;
                    continue;
                }
                for ( int j = 0; j < 3; j++ )
                {
                    int ca = drainItem[j + 1] >> 16;
                    int id = drainItem[j + 1] & 0xffff;

                    if ( ca == il[i].category && id == il[i].id
                         && temp[j + 1] >= il[i].num )
                    {
                        n++;
                        pr0++;
                        break;
                    }
                }
            }
            if ( n >= 3 )
            {
                pr0 = 4;
            }
        }
        else
        {
            rate0 = 10;
            rate1 = 10;
            rate2 = 10;
            rate3 = 10;
            pr0 = temp[0]
                  * ccGetItemPrice( drainItem[0] >> 16, drainItem[0] & 0xffff );
            pr1 = 0;
            pr2 = 0;
            pr3 = 0;
            if ( drainItem[1] != drainItem[0] )
            {
                pr1 = temp[1]
                      * ccGetItemPrice( drainItem[1] >> 16,
                                        drainItem[1] & 0xffff );
            }
            if ( drainItem[2] != drainItem[0] )
            {
                pr2 = temp[2]
                      * ccGetItemPrice( drainItem[2] >> 16,
                                        drainItem[2] & 0xffff );
            }
            if ( drainItem[3] != drainItem[0] )
            {
                pr3 = temp[3]
                      * ccGetItemPrice( drainItem[3] >> 16,
                                        drainItem[3] & 0xffff );
            }
            {
                ccCharBaseParam *base = cmndTargetPrev->base;

                if ( ( base->type & 4 ) && base->id == 1 )
                {
                    if ( drainItem[1] >> 16 == 14
                         && ( drainItem[1] & 0xffff ) == 10 )
                    {
                        pr1 = temp[1] * 50000;
                    }
                    if ( drainItem[2] >> 16 == 14
                         && ( drainItem[2] & 0xffff ) == 10 )
                    {
                        pr2 = temp[2] * 50000;
                    }
                    if ( drainItem[3] >> 16 == 14
                         && ( drainItem[3] & 0xffff ) == 10 )
                    {
                        pr3 = temp[3] * 50000;
                    }
                }
                if ( cmndTargetPrev )
                {
                    base = cmndTargetPrev->base;
                    if ( base->type & 4 )
                    {
                        int fs;

                        rate0 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[0] >> 16,
                            drainItem[0] & 0xffff );
                        rate1 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[1] >> 16,
                            drainItem[1] & 0xffff );
                        rate2 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[2] >> 16,
                            drainItem[2] & 0xffff );
                        rate3 = ccGetItemTradeRate(
                            spcTradeRateTbl[base->id - 1], drainItem[3] >> 16,
                            drainItem[3] & 0xffff );
                        fs = ( (ccSpcParam *)cmndTargetPrev->personality )
                                 ->friendship
                             / 200;
                        if ( fs > 5 )
                        {
                            fs = 5;
                        }
                        rate1 += fs;
                        rate2 += fs;
                        rate3 += fs;
                    }
                    else if ( base->type & 0x02000018 )
                    {
                        int id;

                        if ( base->id >= 145 && base->id < 154 )
                        {
                            id = base->id - 109;
                        }
                        else
                        {
                            id = base->id - 30;
                        }
                        rate0 = ccGetItemTradeRate(
                            npcTradeRateTbl[id], drainItem[0] >> 16,
                            drainItem[0] & 0xffff );
                        rate1 = ccGetItemTradeRate(
                            npcTradeRateTbl[id], drainItem[1] >> 16,
                            drainItem[1] & 0xffff );
                        rate2 = ccGetItemTradeRate(
                            npcTradeRateTbl[id], drainItem[2] >> 16,
                            drainItem[2] & 0xffff );
                        rate3 = ccGetItemTradeRate(
                            npcTradeRateTbl[id], drainItem[3] >> 16,
                            drainItem[3] & 0xffff );
                    }
                }
            }
            pr0 *= rate0;
            pr1 *= rate1;
            pr2 *= rate2;
            pr3 *= rate3;
            if ( pr0 )
            {
                pr0 = ( pr1 + pr2 + pr3 ) * 4 / pr0;
                if ( pr0 > 4 )
                {
                    pr0 = 4;
                }
            }
        }

        if ( exceptionDisp == 3 || pr0 == 4 )
        {
            SetSpriteColor( menuWindow, 7 );
            SetSpriteColor( settingKanji[0], 7 );
        }
        else
        {
            SetSpriteColor( menuWindow, 0 );
            SetSpriteColor( settingKanji[0], 0 );
        }
        menuWindow->SetAlpha( alpha );
        settingKanji[0]->SetAlpha( alpha );
        menuWindow->SetPos( 214.0f, 56.0f );
        menuWindow->DispSquare( 4, 2, 0 );
        settingKanji[0]->SetPos( 228.0f, 72.0f );
        settingKanji[0]->MakePacket( 1, 1 );
        switch ( pr0 )
        {
        case 0:
            SetSpriteColor( settingKanji[0], 0 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 225.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            break;
        case 1:
            settingKanji[0]->SetClm( 2, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 6 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 225.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            settingKanji[0]->SetClm( 6, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 0 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 241.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            settingKanji[0]->SetClm( 16, 0, 0, 1 );
            break;
        case 2:
            settingKanji[0]->SetClm( 4, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 6 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 225.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            settingKanji[0]->SetClm( 4, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 0 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 257.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            settingKanji[0]->SetClm( 16, 0, 0, 1 );
            break;
        case 3:
            settingKanji[0]->SetClm( 6, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 6 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 225.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            settingKanji[0]->SetClm( 2, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 0 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 273.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            settingKanji[0]->SetClm( 16, 0, 0, 1 );
            break;
        case 4:
            settingKanji[0]->SetClm( 8, 0, 0, 1 );
            SetSpriteColor( settingKanji[0], 6 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->SetPos( 225.0f, 92.0f );
            settingKanji[0]->MakePacket( 0, 1 );
            break;
        }
        if ( exceptionDisp < 3 )
        {
            font->SetType( 1 );
            font->ctrl |= 0x10;
            SetSpriteColor( menuWindow, 7 );
            menuWindow->SetAlpha( alpha );
            settingKanji[1]->kt = 0;
            settingKanji[1]->SetClm( 16, 0, 0, 1 );
            itemIcon->SetSource( 0, 288, 9 );
            itemIcon->SetSize( 14, 16 );
            my = 0;
            str[0] = 0;
            for ( i = 0; i < tsn; i++ )
            {
                if ( i < temp[5] )
                {
                    continue;
                }
                if ( tf )
                {
                    il = ccGetTpcItem( tsil, ts[i] );
                }
                else
                {
                    il = &tsil[ts[i]];
                }
                if ( il->category >= 0 && il->id >= 0 )
                {
                    int in;

                    ccKanjiStrcat( str, ccGetItemName( il->category, il->id ),
                                   16 );
                    if ( exceptionDisp != 1 )
                    {
                        SetSpriteColor( settingKanji[1], 0 );
                        SetSpriteColor( itemIcon, 0 );
                        SetFontColor( font, 0 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[1], 7 );
                        SetSpriteColor( itemIcon, 7 );
                        SetFontColor( font, 7 );
                    }
                    settingKanji[1]->SetAlpha( alpha );
                    y = 144.0f + my * 20;
                    settingKanji[1]->SetPos( 52.0f, y );
                    settingKanji[1]->MakePacket( my, 1 );
                    itemIcon->SetAlpha( alpha );
                    itemIcon->SetPos( 36.0f, y - 2.0f );
                    itemIcon->MakePacket( ccGetItemIcon( il ), 1 );
                    font->SetAlpha( alpha );
                    x = 24.0f;
                    y = 144.0f;
                    SetFontPos( font, (int)x + 150, (int)y + my * 20 );
                    if ( drainItem[0] == ccGetItemCode( il ) )
                    {
                        in = il->num - temp[0];
                    }
                    else
                    {
                        in = il->num;
                    }
                    font->MakeNum( 0, 2, in );
                }
                else
                {
                    ccKanjiStrcat( str, 0, 16 );
                }
                if ( my == temp[4] - temp[5] )
                {
                    if ( exceptionDisp == 1 )
                    {
                        menuWindow->DispSelectCursol( 24.0f, 144.0f + my * 20, 12,
                                                      my, alpha, 3 );
                    }
                }
                my++;
                if ( my > 7 )
                {
                    break;
                }
            }
            settingKanji[1]->Extract( str );

            settingKanji[2]->kt = 0;
            settingKanji[2]->SetClm( 16, 0, 0, 1 );
            my = 0;
            str[0] = 0;
            for ( i = 0; i < isn; i++ )
            {
                if ( i < temp[7] )
                {
                    continue;
                }
                il = &isil[is[i]];
                if ( il->category >= 0 && il->id >= 0 )
                {
                    int in;

                    ccKanjiStrcat( str, ccGetItemName( il->category, il->id ),
                                   16 );
                    if ( exceptionDisp != 2 )
                    {
                        SetSpriteColor( settingKanji[2], 0 );
                        SetSpriteColor( itemIcon, 0 );
                        SetFontColor( font, 0 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[2], 7 );
                        SetSpriteColor( itemIcon, 7 );
                        SetFontColor( font, 7 );
                    }
                    settingKanji[2]->SetAlpha( alpha );
                    y = 144.0f + my * 20;
                    settingKanji[2]->SetPos( 306.0f, y );
                    settingKanji[2]->MakePacket( my, 1 );
                    itemIcon->SetAlpha( alpha );
                    itemIcon->SetPos( 290.0f, y - 2.0f );
                    itemIcon->MakePacket( ccGetItemIcon( il ), 1 );
                    font->SetAlpha( alpha );
                    x = 278.0f;
                    y = 144.0f;
                    SetFontPos( font, (int)x + 150, (int)y + my * 20 );
                    if ( drainItem[1] == ccGetItemCode( il ) )
                    {
                        in = il->num - temp[1];
                    }
                    else if ( drainItem[2] == ccGetItemCode( il ) )
                    {
                        in = il->num - temp[2];
                    }
                    else if ( drainItem[3] == ccGetItemCode( il ) )
                    {
                        in = il->num - temp[3];
                    }
                    else
                    {
                        in = il->num;
                    }
                    font->MakeNum( 0, 2, in );
                }
                else
                {
                    ccKanjiStrcat( str, 0, 16 );
                }
                if ( my == temp[6] - temp[7] )
                {
                    if ( exceptionDisp == 2 )
                    {
                        menuWindow->DispSelectCursol( 278.0f, 144.0f + my * 20,
                                                      12, my, alpha, 3 );
                    }
                }
                my++;
                if ( my > 7 )
                {
                    break;
                }
            }
            settingKanji[2]->Extract( str );
        }
    }
}
#endif

// invented name: adds to what a character has been given, up to the most
// counted
static inline void ccAddPresent( ccSaveData *save, int sid, int n )
{
    save->spcPresent[sid - 1] += n;
    if ( save->spcPresent[sid - 1] > 9999999 )
    {
        save->spcPresent[sid - 1] = 9999999;
    }
}

/*
================
ccMenuCtrl::PresentMenu
================
*/
void ccMenuCtrl::PresentMenu()
{
    ccMenuList *ml;
    ccItemList itlist[40];
    ccMsgData m;
    ccItemList *il;
    int x;
    int i;
    int mn;
    char str[41];
    char strN[33];
    int price;
    int fs;
    int voiceOfs;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        if ( still == 0 )
        {
            ccSleepAllThread();
            StillOn();
        }
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                proccess = 10;
            }
            else if ( i == saveData->assignPADok )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                if ( il->category >= 0 )
                {
                    exceptionDisp = 2;
                    waitCount = 1;
                    proccess++;
                }
            }
            m.emode = 0x100;
            ccSetItemHelp( &m, il->category, il->id );
            ccMsg->DispMsg( &m, 0 );
        }
        break;
    case 2:
        SetItemList( 0, ml->page, itlist, 0 );
        il = &itlist[ml->select];
        mn = il->num;
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            waitCount++;
            if ( waitCount > mn )
            {
                waitCount = mn;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            waitCount--;
            if ( waitCount <= 0 )
            {
                waitCount = 1;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            if ( waitCount < mn )
            {
                waitCount += 10;
                ccSeOn( 17 );
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            if ( waitCount > 1 )
            {
                waitCount -= 10;
                ccSeOn( 17 );
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
            }
            else
            {
                waitCount = 1;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            exceptionDisp = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( presentMenuHelp[0], 0 );
        m.str[2] = ccKanjiStrSeparate( presentMenuHelp[0], 1 );
        m.str[3] = ccKanjiStrSeparate( presentMenuHelp[0], 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            strcpy( str, ccKanjiStrSeparate( presentMenuHelp[1], 0 ) );
            dec2sjis( waitCount, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( il->category, il->id ) );
            strcat( str, "#W." );
            ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            if ( ml->select == 1 )
            {
                proccess++;
            }
            else
            {
                SetItemList( 0, ml->page, itlist, 0 );
                il = &itlist[ml->index];
                ccAddPresent( saveData, cmndTargetPrev->base->id,
                              ccGetItemPrice( il->category, il->id ) * waitCount );
                trapNum = AddSpcItem( cmndTargetPrev, il->category, il->id,
                                      waitCount, 1 );
                itemNum = ccGetItemCode( il );
                saveData->DelItem( 0, il->category, il->id, waitCount );
                bgStatus = 3;
                if ( game->area == 0 )
                {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread( 1 );
                    StillOff();
                }
                proccess += 2;
            }
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 6:
        if ( menuStatus == 0 )
        {
            ccEvMsgData *m;

            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            price = ccGetItemPrice( itemNum >> 16, itemNum & 0xffff );
            if ( cmndTargetPrev->base->id == 1 && ( itemNum >> 16 ) == 14 &&
                 ( itemNum & 0xffff ) == 10 )
            {
                price = 50000;
            }
            else
            {
                price *= ccGetItemTradeRate(
                    spcTradeRateTbl[cmndTargetPrev->GetID() - 1],
                    itemNum >> 16, itemNum & 0xffff );
                price /= 10;
            }
            fs = 0;
            voiceOfs = 0;
            if ( saveData->talkNum[cmndTargetPrev->base->id] == 0 )
            {
                m = spcMsgPresent10[cmndTargetPrev->base->id];
            }
            else
            {
                m = spcMsgPresent11[cmndTargetPrev->base->id];
            }
            if ( price < 100 )
            {
                fs = 1;
            }
            else if ( price < 5000 )
            {
                m++;
                fs = 10;
                voiceOfs = 1;
            }
            else if ( price < 10000 )
            {
                m += 2;
                fs = 20;
                voiceOfs = 2;
            }
            else if ( price < 20000 )
            {
                m += 3;
                fs = 50;
                voiceOfs = 3;
            }
            else if ( price >= 20000 )
            {
                m += 4;
                fs = 100;
                voiceOfs = 4;
            }
            saveData->AddFriendship( cmndTargetPrev->GetID(), fs );
            ccOpenTalk( m, cmndTargetPrev->base->name, -32,
                        voiceOfs + cmndTargetPrev->base->id * 5 );
            proccess++;
        }
        break;
    case 7:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            if ( still == 0 )
            {
                ccSleepAllThread();
                StillOn();
            }
            bgStatus = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 8:
        if ( waitCount++ > 8 )
        {
            char str[64];

            strcpy( str, cmndTargetPrev->base->name );
            strcat( str, ccKanjiStrSeparate( presentMenuHelp[trapNum + 3], 0 ) );
            strcat( str, "#G" );
            strcat( str, ccGetItemName( itemNum >> 16, itemNum & 0xffff ) );
            strcat( str, "#W." );
            ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
            if ( trapNum == 2 )
            {
                ccSeOn( 92 );
            }
            proccess++;
        }
        break;
    case 9:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            bgStatus = 3;
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            cmndTargetFix = 0;
            if ( cmndTargetPrev )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
                ccSpcMessagePresentOtherFellow( cmndTargetPrev );
            }
            CloseMenu();
        }
        break;
    case 10:
        ccChangeCmndTarget( cmndTargetPrev );
        if ( mode == 1 && still == 1 )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
        }
        bgStatus = 3;
        ReturnMenu();
        break;
    case 20:
        ccMsg->OpenInfo( ccKanjiStrSeparate( presentMenuHelp[2], 0 ), 0, 0, 0,
                         -1, -1 );
        waitCount = 0;
        proccess++;
        break;
    case 21:
        if ( waitCount++ > 15 )
        {
            proccess++;
        }
        break;
    case 22:
        if ( ccPushCancel() )
        {
            ccMsg->Close();
            proccess = 10;
        }
        break;
    }
}

/*
================
ccMenuCtrl::PresentMenuDisp
================
*/
void ccMenuCtrl::PresentMenuDisp()
{
    int y;
    int x;
    ccMenuList *ml;

    ml = &menuList[menu];
    ItemMenuDisp();
    if ( exceptionDisp == 2 )
    {
        x = ml->x * 14 + 87;
        y = ( ml->select - ml->dy ) * 20 + 112;
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        menuWindowPr->SetPosInt( x, y - 16 );
        menuWindowPr->DispSquareW2( 5, 2, 1, 0 );
        menuWindowPr->DispSelectCursol( x, y, 8, 0, alpha, 6 );
        menuKanjiPr->Extract( shopStr );
        menuKanjiPr->SetClm( 16, 0, 0, 1 );
        SetSpriteColor( menuKanjiPr, 7 );
        menuKanjiPr->SetAlpha( alpha );
        menuKanjiPr->SetPosInt( x + 14, y );
        menuKanjiPr->MakePacket( 5, 1 );
        SetFontColor( font, 22 );
        font->SetAlpha( alpha );
        font->SetPosInt( x + 106, y );
        font->MakeNum( 0, 2, waitCount );
    }
}

/*
================
ccMenuCtrl::SellMenu
================
*/
void ccMenuCtrl::SellMenu()
{
    ccMenuList *ml;
    int mn;
    int i;
    int x;
    ccItemList *il;
    ccItemList itlist[40];
    ccMsgData m;
    char str[65];
    char strN[33];

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                ccChangeCmndTarget( cmndTargetPrev );
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                bgStatus = 3;
                ReturnMenu();
            }
            else
            {
                if ( i == saveData->assignPADok )
                {
                    menuWindow->InitCursol( 1 );
                    menuWindowPr->InitCursol( 1 );
                    if ( il->category >= 0 )
                    {
                        exceptionDisp = 2;
                        waitCount = 1;
                        proccess++;
                    }
                }
                m.emode = 0x100;
                ccSetItemHelp( &m, il->category, il->id );
                ccMsg->DispMsg( &m, 0 );
            }
        }
        break;
    case 2:
        SetItemList( 0, ml->page, itlist, 0 );
        il = &itlist[ml->select];
        mn = il->num;
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            waitCount++;
            if ( waitCount > mn )
            {
                waitCount = mn;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            waitCount--;
            if ( waitCount <= 0 )
            {
                waitCount = 1;
            }
            else
            {
                ccSeOn( 17 );
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            if ( waitCount < mn )
            {
                waitCount += 10;
                ccSeOn( 17 );
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            if ( waitCount > 1 )
            {
                waitCount -= 10;
                ccSeOn( 17 );
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
            }
            else
            {
                waitCount = 1;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            exceptionDisp = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( sellMenuHelp[0], 0 );
        m.str[2] = ccKanjiStrSeparate( sellMenuHelp[0], 1 );
        m.str[3] = ccKanjiStrSeparate( sellMenuHelp[0], 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            strcpy( str, ccKanjiStrSeparate( sellMenuHelp[1], 0 ) );
            dec2sjis( waitCount, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( il->category, il->id ) );
            strcat( str, ccKanjiStrSeparate( sellMenuHelp[1], 1 ) );
            i = waitCount * ( ccGetItemPrice( il->category, il->id ) / 2 );
            if ( i > 9999999 )
            {
                i = 9999999;
            }
            dec2sjis( i, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, ccKanjiStrSeparate( sellMenuHelp[1], 2 ) );
            ccOpenHelp( str, 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                SetItemList( 0, ml->page, itlist, 0 );
                il = &itlist[ml->index];
                mn = plw.pw->base->gold;
                ccSetGold( plw.pw,
                           mn + waitCount * ( ccGetItemPrice( il ) / 2 ) );
                saveData->DelItem( 0, il->category, il->id, waitCount );
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    }
}

/*
================
ccMenuCtrl::SellMenuDisp
================
*/
void ccMenuCtrl::SellMenuDisp()
{
    ccMenuList *ml;
    ccItemList itlist[40];
    ccItemList *il;
    int n0;
    int n1;
    int pr;

    ItemMenuDisp();
    ml = &menuList[menu];
    SetItemList( 0, ml->page, itlist, 0 );
    il = &itlist[ml->select];
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, 282.0f );
    menuWindow->DispSquareW2( 3, 7, 1, 0 );
    menuKanjiPr->Extract( shopStr );
    menuKanjiPr->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( menuKanjiPr, 7 );
    menuKanjiPr->SetAlpha( alpha );
    menuKanjiPr->SetPos( 51.0f, 298.0f );
    menuKanjiPr->MakePacket( 0, 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->SetPos( 107.0f, 298.0f );
    font->MakeNum( 0, 7, plw.pw->base->gold );
    // retail loads a literal with this cast before the font
    font->MakePacketStr( (char *)"GP", 0 );
    if ( exceptionDisp == 2 )
    {
        n0 = ml->x * 14 + 87;
        n1 = ( ml->select - ml->dy ) * 20 + 112;
        menuWindowPr->SetPosInt( n0, n1 - 16 );
        menuWindowPr->DispSquareW2( 7, 2, 1, 0 );
        menuWindowPr->DispSelectCursol( n0, n1, 10, ml->select - ml->dy,
                                        alpha, 6 );
        SetFontColor( font, 22 );
        font->SetAlpha( alpha );
        font->SetPosInt( n0 + 8, n1 );
        pr = ccGetItemPrice( il->category, il->id ) / 2;
        pr = waitCount * pr;
        if ( pr > 9999999 )
        {
            pr = 9999999;
        }
        font->MakeNum( 0, 7, pr );
        font->MakePacketStr( (char *)"GP", 0 );
        font->SetPosInt( n0 + 134, n1 );
        font->MakeNum( 0, 2, waitCount );
        menuWindow->SetPosInt( n0, n1 + 32 );
        menuWindow->DispSquareW2( 7, 2, 0, 0 );
        menuKanjiPr->SetPosInt( n0 + 28, n1 + 40 );
        menuKanjiPr->MakePacket( 1, 1 );
        SetFontColor( font, 7 );
        font->SetAlpha( alpha );
        font->SetPosInt( n0 + 134, n1 + 40 );
        font->MakeNum( 0, 2, il->num );
    }
}

// invented name: a price written out, up to the most money a character shows
static inline void ccMakeGoldStr( int gold, char *str )
{
    if ( gold > 9999999 )
    {
        gold = 9999999;
    }
    dec2sjis( gold, str, 16, 0 );
}

/*
================
ccMenuCtrl::BuyMenu
================
*/
void ccMenuCtrl::BuyMenu()
{
    char *strw;
    int gold;
    int mn;
    int i;
    int *il;
    ccMsgData m;
    char str[65];
    char strN[33];
    ccMenuList *mlPrev;
    ccMenuList *ml;
    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
    if ( mlPrev->index & 0x100 )
    {
        il = equipShopItemList[game->GetServer()];
    }
    else if ( mlPrev->index & 0x800 )
    {
        il = magicShopItemList[game->GetServer()];
    }
    else
    {
        il = itemShopItemList[game->GetServer()];
    }
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        ml->disp = 4;
        menuStatus = 1;
        bgStatus = 1;
        ml->x = 18;
        ml->my = 0;
        for ( int i = 0; i < 24; i++ )
        {
            if ( il[i] <= 0 )
            {
                break;
            }
            ml->my++;
        }
        ml->y = 8;
        if ( ml->my > 8 )
        {
            if ( ml->dy > ml->my - 8 )
            {
                ml->dy = ml->my - 8;
            }
        }
        else
        {
            ml->dy = 0;
        }
        if ( ml->select > ml->my - 1 )
        {
            ml->select = ml->my - 1;
        }
        proccess++;
    case 1:
        SelectScr( 0, 0, 0 );
        il += ml->select;
        if ( ( ccSys->pad[0].push & 0x10 ) && ( *il >> 16 ) >= 0 &&
             ( *il >> 16 ) < 10 )
        {
            ccSeOn( 18 );
            itemNum = *il;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                ccChangeCmndTarget( cmndTargetPrev );
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                bgStatus = 3;
                ReturnMenu();
            }
            else
            {
                if ( i == saveData->assignPADok && *il >= 0 )
                {
                    exceptionDisp = 2;
                    if ( saveData->GetItemNum( 0, *il >> 16, *il & 0xffff ) >=
                         99 )
                    {
                        waitCount = 0;
                    }
                    else
                    {
                        waitCount = 1;
                    }
                    menuWindow->InitCursol( 1 );
                    menuWindowPr->InitCursol( 1 );
                    proccess++;
                }
            }
            m.emode = 0x100;
            if ( *il >= 0 )
            {
                char *str = ccGetItemComment( *il >> 16, *il & 0xffff );

                m.str[0] = ccGetItemName( *il >> 16, *il & 0xffff );
                m.str[1] = ccKanjiStrSeparate( str, 0 );
                m.str[2] = ccKanjiStrSeparate( str, 1 );
                m.str[3] = ccKanjiStrSeparate( str, 2 );
            }
            else
            {
                m.str[0] = 0;
                m.str[1] = 0;
                m.str[2] = 0;
                m.str[3] = 0;
            }
            ccMsg->DispMsg( &m, 0 );
        }
        break;
    case 2:
        il += ml->select;
        mn = 99 - saveData->GetItemNum( 0, *il >> 16, *il & 0xffff );
        if ( mn > 0 )
        {
            if ( ccSys->pad[0].repeat & PAD_UP )
            {
                waitCount++;
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
                else
                {
                    ccSeOn( 17 );
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_DOWN )
            {
                waitCount--;
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
                else
                {
                    ccSeOn( 17 );
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_LEFT )
            {
                if ( waitCount < mn )
                {
                    waitCount += 10;
                    ccSeOn( 17 );
                    if ( waitCount > mn )
                    {
                        waitCount = mn;
                    }
                }
                else
                {
                    waitCount = mn;
                }
            }
            else if ( ccSys->pad[0].repeat & PAD_RIGHT )
            {
                if ( waitCount > 1 )
                {
                    waitCount -= 10;
                    ccSeOn( 17 );
                    if ( waitCount <= 0 )
                    {
                        waitCount = 1;
                    }
                }
                else
                {
                    waitCount = 1;
                }
            }
        }
        else
        {
            waitCount = 0;
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 0;
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            gold = plw.pw->base->gold;
            if ( gold <
                 waitCount * ccGetItemPrice( *il >> 16, *il & 0xffff ) )
            {
                temp[0] = 2;
                proccess = 10;
            }
            else if ( saveData->GetItemSlot( 0 ) < 0 &&
                      saveData->GetItemNum( 0, *il >> 16, *il & 0xffff ) <=
                          0 )
            {
                temp[0] = 3;
                proccess = 10;
            }
            else if ( mn <= 0 )
            {
                temp[0] = 4;
                proccess = 10;
            }
            else
            {
                proccess++;
            }
        }
        else
        {
            m.emode = 0x100;
            m.str[0] = 0;
            m.str[1] = ccKanjiStrSeparate( buyMenuHelp[0], 0 );
            m.str[2] = ccKanjiStrSeparate( buyMenuHelp[0], 1 );
            m.str[3] = ccKanjiStrSeparate( buyMenuHelp[0], 2 );
            ccMsg->DispMsg( &m, 0 );
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            il += ml->select;
            strcpy( str, ccKanjiStrSeparate( buyMenuHelp[1], 0 ) );
            dec2sjis( waitCount, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( *il >> 16, *il & 0xffff ) );
            strcat( str, ccKanjiStrSeparate( buyMenuHelp[1], 1 ) );
            ccMakeGoldStr( waitCount * ccGetItemPrice( *il >> 16,
                                                       *il & 0xffff ),
                           strN );
            strcat( str, strN );
            strcat( str, ccKanjiStrSeparate( buyMenuHelp[1], 2 ) );
            ccOpenHelp( str, 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        break;
    case 4:
        il += ml->index;
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                mn = plw.pw->base->gold;
                ccSetGold( plw.pw,
                           mn - waitCount * ccGetItemPrice( *il >> 16,
                                                            *il & 0xffff ) );
                saveData->AddItem( 0, *il >> 16, *il & 0xffff, waitCount );
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 0;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            if ( temp[0] == 2 )
            {
                ccOpenHelp( ccKanjiStrSeparate( buyMenuHelp[temp[0]], 0 ), 0 );
            }
            else
            {
                strw = buyMenuHelp[temp[0]];
                ccOpenHelp( ccKanjiStrSeparate( strw, 0 ),
                            ccKanjiStrSeparate( strw, 1 ),
                            ccKanjiStrSeparate( strw, 2 ) );
            }
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 7 )
        {
            proccess = 0;
        }
        break;
    }
}

/*
================
ccMenuCtrl::BuyMenuDisp
================
*/
void ccMenuCtrl::BuyMenuDisp()
{
    ccMenuList *ml;
    ccMenuList *mlPrev;
    int in;
    ccItemList *il1;
    int ins;
    int *il;
    char str[177];
    int y;
    char *strI;
    int n0;
    int n1;
    int x;
    int df;
    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    ins = 0;
    il1 = saveData->GetItemList( 0 );
    for ( int i = 0; i < 40; i++ )
    {
        if ( il1->category >= 0 && il1->id >= 0 && il1->num > 0 )
        {
            ins++;
        }
        il1++;
    }
    font->SetPos( 87.0f, 56.0f );
    font->MakeNum( 0, 2, ins );
    font->MakePacketStr( (char *)"/", 0 );
    font->MakeNum( 0, 2, 40 );
    in = 0;
    il1 = saveData->plItemList;
    for ( int i = 0; i < 99; i++ )
    {
        if ( il1->category >= 0 && il1->id >= 0 && il1->num > 0 )
        {
            in++;
        }
        il1++;
    }
    font->SetPos( 159.0f, 56.0f );
    font->MakeNum( 0, 2, in );
    font->MakePacketStr( (char *)"/", 0 );
    font->MakeNum( 0, 2, 99 );
    if ( mlPrev->index & 0x100 )
    {
        il = equipShopItemList[game->GetServer()];
    }
    else if ( mlPrev->index & 0x800 )
    {
        il = magicShopItemList[game->GetServer()];
    }
    else
    {
        il = itemShopItemList[game->GetServer()];
    }
    str[0] = 0;
    int i;
    y = 0;
    for ( i = ml->dy; i < ml->my; i++ )
    {
        if ( il[i] < 0 )
        {
            ccKanjiStrcat( str, 0, 16 );
        }
        else
        {
            ccKanjiStrcat( str, ccGetItemName( il[i] >> 16, il[i] & 0xffff ),
                           16 );
        }
        y++;
        if ( y >= ml->y )
        {
            break;
        }
    }
    settingKanji[0]->Extract( str );
    menuWindow->SetType( 1 );
    if ( exceptionDisp == 1 )
    {
        SetSpriteColor( menuWindow, 7 );
        SetSpriteColor( menuKanji, 7 );
    }
    else
    {
        SetSpriteColor( menuWindow, 0 );
        SetSpriteColor( menuKanji, 0 );
    }
    menuWindow->SetAlpha( alpha );
    menuKanji->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, 96.0f );
    menuWindow->DispSquareTag( ml->x, ml->y, 0, 1, 8 );
    if ( ml->y < ml->my )
    {
        menuWindow->SetPos( 39.0f, 96.0f );
        menuWindow->DispScrollBar( ml->x, ml->y, ml->dy, ml->my );
    }
    menuKanji->SetClm( 16, 0, 0, 1 );
    menuKanji->SetPos( 71.0f, 84.0f );
    menuKanji->MakePacket( 0, 1 );
    x = ml->x;
    if ( ml->y < ml->my )
    {
        x--;
    }
    df = 3;
    if ( exceptionDisp == 2 )
    {
        df = 2;
    }
    menuWindow->DispSelectCursol( 39.0f, ( ml->select - ml->dy ) * 20 + 112,
                                  x, ml->select + ml->page * 256, alpha, df );
    if ( mlPrev->index & 0x100 )
    {
        i = 4;
    }
    else if ( mlPrev->index & 0x800 )
    {
        i = 1;
    }
    else
    {
        i = 0;
    }
    strI = ccKanjiStrSeparate( itemMenuTag, i );
    menuKanji->Extract( strI );
    font->SetType( 1 );
    font->ctrl |= 0x10;
    itemIcon->SetSource( 0, 288, 9 );
    itemIcon->SetSize( 14, 16 );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        y = i + ml->dy;
        if ( il[y] < 0 )
        {
            continue;
        }
        if ( exceptionDisp == 2 )
        {
            SetFontColor( font, 0 );
            SetSpriteColor( itemIcon, 0 );
            SetSpriteColor( settingKanji[0], 0 );
        }
        else
        {
            SetFontColor( font, 7 );
            SetSpriteColor( itemIcon, 7 );
            SetSpriteColor( settingKanji[0], 7 );
        }
        font->SetAlpha( alpha );
        font->SetPos( 187.0f, i * 20 + 112 );
        font->MakeNum( 0, 7, ccGetItemPrice( il[y] >> 16, il[y] & 0xffff ) );
        font->MakePacketStr( (char *)"GP", 0 );
        itemIcon->SetAlpha( alpha );
        itemIcon->SetPos( 51.0f, i * 20 + 110 );
        itemIcon->MakePacket( ccGetItemIcon( il[y] >> 16, il[y] & 0xffff ), 1 );
        settingKanji[0]->SetAlpha( alpha );
        settingKanji[0]->SetPos( 67.0f, i * 20 + 112 );
        settingKanji[0]->MakePacket( i, 1 );
    }
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, 282.0f );
    menuWindow->DispSquareW2( 3, 7, 1, 0 );
    str[0] = 0;
    strcat( str, shopStr );
    menuKanjiPr->Extract( str );
    menuKanjiPr->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( menuKanjiPr, 7 );
    menuKanjiPr->SetAlpha( alpha );
    menuKanjiPr->SetPos( 51.0f, 298.0f );
    menuKanjiPr->MakePacket( 0, 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    font->SetPos( 107.0f, 298.0f );
    font->MakeNum( 0, 7, plw.pw->base->gold );
    // retail loads a literal with this cast before the font
    font->MakePacketStr( (char *)"GP", 0 );
    if ( exceptionDisp == 2 )
    {
        n0 = ml->x * 14 + 87;
        n1 = ( ml->select - ml->dy ) * 20 + 112;
        menuWindowPr->SetPosInt( n0, n1 - 16 );
        menuWindowPr->DispSquareW2( 7, 2, 1, 0 );
        menuWindowPr->DispSelectCursol( n0, n1, 10, ml->select, alpha, 6 );
        i = waitCount * ccGetItemPrice( il[ml->select] >> 16,
                                        il[ml->select] & 0xffff );
        if ( i > plw.pw->base->gold || waitCount == 0 )
        {
            SetFontColor( font, 23 );
        }
        else
        {
            SetFontColor( font, 22 );
        }
        if ( i > 9999999 )
        {
            i = 9999999;
        }
        font->SetAlpha( alpha );
        font->SetPosInt( n0 + 8, n1 );
        font->MakeNum( 0, 7, i );
        font->MakePacketStr( (char *)"GP", 0 );
        font->SetPosInt( n0 + 134, n1 );
        font->MakeNum( 0, 2, waitCount );
        menuWindow->SetPosInt( n0, n1 + 32 );
        menuWindow->DispSquareW2( 7, 2, 0, 0 );
        menuKanjiPr->SetPosInt( n0 + 28, n1 + 40 );
        menuKanjiPr->MakePacket( 1, 1 );
        SetFontColor( font, 7 );
        font->SetAlpha( alpha );
        font->SetPosInt( n0 + 134, n1 + 40 );
        font->MakeNum( 0, 2,
                       saveData->GetItemNum( 0, il[ml->select] >> 16,
                                             il[ml->select] & 0xffff ) );
    }
}

// invented name: the memory card slot last saved to
static inline int ccGetSavePort()
{
    return saveSys->port;
}

// invented name: the save file last saved to
static inline int ccGetSaveFile()
{
    return saveSys->fileNum;
}

/*
================
ccMenuCtrl::RecordMenu
================
*/
#ifdef NON_MATCHING // 00558260 RecordMenu__10ccMenuCtrlFv OPEN: 72 of 724 words, register/schedule: the result word, ml and the message strings' registers, the cursol store's load order; lines: same statements; an inline ccMessage::SetCursol (message.h) would leave 66
void ccMenuCtrl::RecordMenu()
{
    ccMsgData m;                             // sp+112
    char *str3;                              // v0
    char *str1;                              // s3
    char *str0;                              // s0
    char *str;                               // s4
    int pns;                                 // v0
    int pn;                                  // v0
    int i;                                   // v0
    ccMenuList *ml;                          // s4
    char *str2;                              // s5

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        saveSys->StartReq( 3 );
        menuStatus = 0;
        bgStatus = 1;
        ml->disp = 4;
        ml->index = ccGetSavePort();
        ml->page = ccGetSaveFile();
        ml->select = ml->index;
        ml->sx = 4;
        waitCount = 0;
        proccess++;
    case 1:
        if ( menuStatus == 0 && waitCount == 0 )
        {
            exceptionDisp = 1;
            menuStatus = 1;
            ml->disp = 4;
            ml->x = 11;
            ml->y = 2;
            saveSys->SlotSelectReq();
            menuWindow->InitCursol( 1 );
            proccess++;
        }
        break;
    case 2:
        ml->select = ml->index;
        Select( 0, 0, 0 );
        ml->index = ml->select;
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            saveSys->LoadInfoReq( ml->index );
            menuStatus = 3;
            ml->select = 0;
            waitCount = 10;
            proccess++;
        }
        else if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            proccess = 100;
        }
        break;
    case 3:
        if ( saveSys->result == 1 )
        {
            proccess++;
        }
        break;
    case 4:
        if ( menuStatus == 0 && waitCount == 0 )
        {
            exceptionDisp = 0;
            ml->disp = 4;
            ml->x = 27;
            ml->y = 12;
            ml->select = ml->page;
            menuWindow->InitCursol( 1 );
            saveSys->SaveSelectReq();
            proccess++;
        }
        break;
    case 5:
        if ( saveSys->result == 25 )
        {
            exceptionDisp = 2;
            menuStatus = 1;
            ml->select = ml->page;
            Select( 0, 0, 0 );
            ml->page = ml->select;
            i = ccPushButton();
            if ( i == saveData->assignPADok )
            {
                menuWindow->InitCursol( 1 );
                saveSys->SaveDataReq( ml->page );
                menuStatus = 3;
                ml->select = 0;
                waitCount = 10;
                proccess++;
            }
            else if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }
        break;
    case 6:
        if ( saveSys->result == 1 )
        {
            proccess++;
        }
        break;
    case 7:
        if ( waitCount == 0 )
        {
            if ( saveSys->result == 1 )
            {
                proccess = 4;
            }
        }
        break;
    case 100:
        saveSys->EndReq();
        menuStatus = 3;
        bgStatus = 3;
        proccess++;
        break;
    case 101:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            ccChangeCmndTarget( cmndTargetPrev );
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            ReturnMenu();
        }
        break;
    }
    if ( waitCount > 0 )
    {
        waitCount--;
    }
    else
    {
        waitCount = 0;
    }
    if ( proccess != 0 && (short)proccess < 100 )
    {
        pn = saveSys->result;
        pns = pn & 0xfff;
        if ( pns == 0 )
        {
            if ( proccess != 1 )
            {
                saveSys->NextProccess( 0 );
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }
        if ( pns == 2 )
        {
            saveSys->LoadInfoReq( ml->index );
        }
        if ( pns == 28 )
        {
            if ( pn != ml->sx )
            {
                ccSeOn( 74 );
                waitCount = 10;
            }
        }
        else if ( pns == 38 )
        {
            if ( pn != ml->sx )
            {
                ccSeOn( 74 );
                waitCount = 10;
            }
        }
        else if ( pns == 34 )
        {
            if ( pn != ml->sx )
            {
                ccSeOn( 74 );
                waitCount = 10;
            }
        }
        else if ( pns == 0 || pns == 29 || pns == 24 || pns == 39
                  || pns == 35 )
        {
            if ( pn != ml->sx )
            {
                waitCount = 10;
            }
        }
        pns = pn & 0x3000;
        if ( pns )
        {
            if ( menuStatus != 0 && menuStatus != 3 )
            {
                menuStatus = 3;
                waitCount = 10;
            }
            if ( waitCount == 0 )
            {
                if ( ccPushOK() )
                {
                    saveSys->NextProccess( 0 );
                    waitCount = 10;
                    ccMsg->cursol = 0;
                }
            }
        }
        if ( pn & 0x8000 )
        {
            if ( menuStatus == 0 && waitCount == 0 )
            {
                exceptionDisp = 0;
                menuStatus = 1;
                ml->disp = 11;
                ml->x = 6;
                ml->y = 2;
                ml->select = 1;
                menuWindow->InitCursol( 1 );
                ExtractKanji( dialogDefault );
            }
            if ( waitCount == 0 )
            {
                Select( 0, 0, 0 );
                i = ccPushButton();
                if ( i == saveData->assignPADok )
                {
                    saveSys->NextProccess( 1 - ml->select );
                    menuStatus = 3;
                    waitCount = 10;
                }
                else if ( i == saveData->assignPADcancel )
                {
                    saveSys->NextProccess( 0 );
                    menuStatus = 3;
                    waitCount = 10;
                }
            }
        }
        ml->sx = pn;
        if ( waitCount == 0 )
        {
            str = saveSys->GetMessage( pn );
            if ( str )
            {
                if ( pn & 0x1b000 )
                {
                    str0 = ccKanjiStrSeparate( str, 0 );
                    str1 = ccKanjiStrSeparate( str, 1 );
                    str2 = ccKanjiStrSeparate( str, 2 );
                    str3 = ccKanjiStrSeparate( str, 3 );
                    if ( !*str0 )
                    {
                        str0 = 0;
                    }
                    if ( !*str1 )
                    {
                        str1 = 0;
                    }
                    if ( !*str2 )
                    {
                        str2 = 0;
                    }
                    if ( !*str3 )
                    {
                        str3 = 0;
                    }
                    ccMsg->DispInfo( str0, str1, str2, str3 );
                    if ( pns )
                    {
                        ccMsg->cursol = 1;
                    }
                    else if ( !( pn & 0x8000 ) )
                    {
                        ccMsg->cursol = 3;
                    }
                }
                else if ( menuStatus )
                {
                    m.emode = 256;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate( str, 0 );
                    m.str[2] = ccKanjiStrSeparate( str, 1 );
                    m.str[3] = ccKanjiStrSeparate( str, 2 );
                    ccMsg->DispMsg( &m, 0 );
                }
            }
        }
    }
}
#endif

/*
================
ccMenuCtrl::RecordMenuDisp
================
*/
void ccMenuCtrl::RecordMenuDisp()
{
    int sec;
    int minute;
    int hour;
    int pt;
    ccSaveDataInfo *info;
    int sk;
    int n1;
    char str[177];
    int i;
    ccMenuList *ml;
    int n0;
    ml = &menuList[menu];
    menuKanji->Extract( recordMenuStr );
    menuKanji->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( menuKanji, 7 );
    menuKanji->SetAlpha( alpha );
    switch ( exceptionDisp )
    {
    case 1:
        menuWindow->SetType( 1 );
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( alpha );
        menuWindow->SetPos( 39.0f, 96.0f );
        menuWindow->DispSquare( ml->x, ml->y, 0 );
        for ( i = 0; i < ml->y; i++ )
        {
            if ( ml->index == i )
            {
                menuWindow->DispSelectCursol( 39.0f, i * 20 + 112, 11,
                                              ml->index, alpha, 3 );
            }
            menuKanji->SetPos( 53.0f, i * 20 + 112 );
            menuKanji->MakePacket( 4, 1 );
            menuKanji->SetPos( 149.0f, i * 20 + 112 );
            menuKanji->MakePacket( i, 1 );
        }
        break;
    case 2:
        n0 = 256 - ( ml->x + 2 ) * 14 / 2;
        menuWindow->SetType( 1 );
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( alpha );
        menuWindow->SetPos( n0, 64.0f );
        menuWindow->DispSquare( ml->x, ml->y, 0 );
        font->SetType( 1 );
        font->ctrl &= ~0x10;
        sk = 0;
        for ( i = 0; i < 12; i++ )
        {
            n1 = i % 8;
            if ( !n1 )
            {
                str[0] = 0;
                settingKanji[sk]->SetClm( 16, 0, 0, 1 );
            }
            if ( ml->page == i )
            {
                menuWindow->DispSelectCursol( n0, i * 20 + 80, ml->x,
                                              ml->page, alpha, 3 );
            }
            info = saveSys->GetInfo( i );
            if ( info->clearFlag >= volumeNum )
            {
                SetSpriteColor( menuKanji, 6 );
                SetSpriteColor( settingKanji[sk], 6 );
                SetFontColor( font, 6 );
            }
            else if ( info->parodyFlag )
            {
                SetSpriteColor( menuKanji, 18 );
                SetSpriteColor( settingKanji[sk], 18 );
                SetFontColor( font, 18 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
                SetSpriteColor( settingKanji[sk], 7 );
                SetFontColor( font, 7 );
            }
            menuKanji->SetAlpha( alpha );
            settingKanji[sk]->SetAlpha( alpha );
            font->SetAlpha( alpha );
            menuKanji->SetPos( n0 + 14, i * 20 + 80 );
            menuKanji->MakePacket( 3, 1 );
            font->SetPos( n0 + 56, i * 20 + 80 );
            if ( i < 9 )
            {
                font->MakeNum( 0, 1, 0 );
                font->MakeNum( 0, 1, i + 1 );
            }
            else
            {
                font->MakeNum( 0, 2, i + 1 );
            }
            font->MakePacketStr( (char *)":", 0 );
            if ( info->status )
            {
                ccKanjiStrcat( str, info->name, 16 );
                settingKanji[sk]->SetPos( n0 + 95, i * 20 + 80 );
                settingKanji[sk]->MakePacket( n1, 1 );
                font->SetPos( n0 + 220, i * 20 + 80 );
                font->MakePacketStr( (char *)"Lv.", 0 );
                font->SetPos( n0 + 250, i * 20 + 80 );
                if ( info->level < 10 )
                {
                    font->MakeNum( 0, 1, 0 );
                    font->MakeNum( 0, 1, info->level );
                }
                else
                {
                    font->MakeNum( 0, 2, info->level );
                }
                font->SetPos( n0 + 282, i * 20 + 80 );
                pt = info->playtime;
                if ( pt < 215999940 )
                {
                    hour = pt / 216000;
                    pt -= hour * 216000;
                    minute = pt / 3600;
                    pt -= minute * 3600;
                    sec = pt / 60;
                    if ( minute < 10 )
                    {
                        minute += 100;
                    }
                    if ( sec < 10 )
                    {
                        sec += 100;
                    }
                    font->MakeNum( 0, 3, hour );
                    font->MakePacketStr( (char *)":", 0 );
                    font->MakeNum( 0, 2, minute );
                    font->MakePacketStr( (char *)":", 0 );
                    font->MakeNum( 0, 2, sec );
                }
                else
                {
                    font->MakePacketStr( (char *)"999:59:59", 0 );
                }
            }
            else
            {
                ccKanjiStrcat( str, recordMenuStr + 32, 16 );
                settingKanji[sk]->SetPos( n0 + 95, i * 20 + 80 );
                settingKanji[sk]->MakePacket( n1, 1 );
            }
            if ( n1 == 7 )
            {
                settingKanji[sk]->Extract( str );
                sk++;
            }
        }
        if ( i % 8 )
        {
            settingKanji[sk]->Extract( str );
        }
        break;
    }
}

/*
================
ccMenuCtrl::ItemDepositMenu
================
*/
void ccMenuCtrl::ItemDepositMenu()
{
    char *strw;
    int sn;
    int mn;
    int i;
    int in;
    int x;
    ccItemList *il;
    ccItemList itlist[40];
    ccMsgData m;
    char str[41];
    char strN[33];
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        menuStatus = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetItemList( 0, ml->page, itlist, 1 );
        il = &itlist[ml->select];
        reverseHead = 0;
        for ( int i = ml->dy; i < ml->y + ml->dy; i++ )
        {
            if ( itlist[i].category >= 0 && itlist[i].id >= 0 &&
                 itlist[i].num > 0 )
            {
                sn = saveData->GetPlItemNum( itlist[i].category,
                                             itlist[i].id );
                if ( sn > 0 )
                {
                    if ( sn >= 99 )
                    {
                        reverseHead |= 1 << ( i - ml->dy );
                    }
                }
                else if ( saveData->GetPlItemSlot() < 0 )
                {
                    reverseHead |= 1 << ( i - ml->dy );
                }
            }
        }
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                ccChangeCmndTarget( cmndTargetPrev );
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                bgStatus = 3;
                ReturnMenu();
            }
            else
            {
                if ( i == saveData->assignPADok )
                {
                    menuWindow->InitCursol( 1 );
                    menuWindowPr->InitCursol( 1 );
                    if ( il->id >= 0 && il->num > 0 )
                    {
                        if ( saveData->GetPlItemSlot() < 0 &&
                             saveData->GetPlItemNum( il->category, il->id ) <=
                                 0 )
                        {
                            menuStatus = 3;
                            waitCount = 2;
                            proccess = 10;
                            break;
                        }
                        if ( saveData->GetPlItemNum( il->category,
                                                     il->id ) >= 99 )
                        {
                            menuStatus = 3;
                            waitCount = 3;
                            proccess = 10;
                            break;
                        }
                        exceptionDisp = 2;
                        waitCount = 1;
                        proccess++;
                    }
                }
                m.emode = 0x100;
                ccSetItemHelp( &m, il->category, il->id );
                ccMsg->DispMsg( &m, 0 );
            }
        }
        break;
    case 2:
        SetItemList( 0, ml->page, itlist, 0 );
        il = &itlist[ml->select];
        mn = il->num;
        in = 99 - saveData->GetPlItemNum( il->category, il->id );
        if ( in < mn )
        {
            mn = in;
        }
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            if ( waitCount < mn )
            {
                ccSeOn( 17 );
                waitCount++;
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            if ( waitCount > 1 )
            {
                ccSeOn( 17 );
                waitCount--;
            }
            else
            {
                waitCount = 1;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            if ( waitCount < mn )
            {
                waitCount += 10;
                ccSeOn( 17 );
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            if ( waitCount > 1 )
            {
                waitCount -= 10;
                ccSeOn( 17 );
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
            }
            else
            {
                waitCount = 1;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            exceptionDisp = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( itemDepositMenuHelp[0], 0 );
        m.str[2] = ccKanjiStrSeparate( itemDepositMenuHelp[0], 1 );
        m.str[3] = ccKanjiStrSeparate( itemDepositMenuHelp[0], 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            SetItemList( 0, ml->page, itlist, 0 );
            il = &itlist[ml->select];
            strcpy( str, ccKanjiStrSeparate( itemDepositMenuHelp[1], 0 ) );
            dec2sjis( waitCount, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( il->category, il->id ) );
            strcat( str, "#W." );
            ccOpenHelp( str, 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            reverseHead = 0;
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                SetItemList( 0, ml->page, itlist, 0 );
                il = &itlist[ml->index];
                saveData->AddPlItem( il->category, il->id, waitCount );
                saveData->DelItem( 0, il->category, il->id, waitCount );
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            strw = itemDepositMenuHelp[waitCount];
            ccOpenHelp( ccKanjiStrSeparate( strw, 0 ),
                        ccKanjiStrSeparate( strw, 1 ) );
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 7 )
        {
            proccess = 0;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ItemDepositMenuDisp
================
*/
void ccMenuCtrl::ItemDepositMenuDisp()
{
    int y;
    ccItemList *il;
    int x;
    ccItemList itlist[40];
    ccMenuList *ml;

    ItemMenuDisp();
    ml = &menuList[menu];
    SetItemList( 0, ml->page, itlist, 0 );
    il = &itlist[ml->select];
    if ( exceptionDisp == 2 )
    {
        x = ml->x * 14 + 87;
        y = ( ml->select - ml->dy ) * 20 + 112;
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        menuKanjiPr->Extract( shopStr );
        menuKanjiPr->SetClm( 16, 0, 0, 1 );
        SetSpriteColor( menuKanjiPr, 7 );
        menuKanjiPr->SetAlpha( alpha );
        menuWindowPr->SetPosInt( x, y - 16 );
        menuWindowPr->DispSquareW2( 7, 2, 1, 0 );
        menuWindowPr->DispSelectCursol( x, y, 10, 0, alpha, 6 );
        menuKanjiPr->SetPosInt( x + 12, y );
        menuKanjiPr->MakePacket( 2, 1 );
        SetFontColor( font, 22 );
        font->SetAlpha( alpha );
        font->SetPosInt( x + 136, y );
        font->MakeNum( 0, 2, waitCount );
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        SetFontColor( font, 7 );
        font->SetAlpha( alpha );
        menuWindowPr->SetPosInt( x, y + 32 );
        menuWindowPr->DispSquareW2( 7, 2, 0, 0 );
        menuKanjiPr->SetPosInt( x + 12, y + 40 );
        menuKanjiPr->MakePacket( 4, 1 );
        font->SetPosInt( x + 136, y + 40 );
        font->MakeNum( 0, 2,
                       saveData->GetPlItemNum( il->category, il->id ) );
        menuWindowPr->SetPosInt( x, y + 64 );
        menuWindowPr->DispSquareW2( 7, 2, 0, 0 );
        menuKanjiPr->SetPosInt( x + 12, y + 72 );
        menuKanjiPr->MakePacket( 1, 1 );
        font->SetPosInt( x + 136, y + 72 );
        font->MakeNum( 0, 2, il->num );
    }
}

/*
================
ccMenuCtrl::ItemDrawMenu
================
*/
void ccMenuCtrl::ItemDrawMenu()
{
    char *strw;
    ccItemList itlist[99];
    ccMsgData m;
    char str[41];
    char strN[33];
    int sn;
    int mn;
    int i;
    int in;
    int x;
    ccItemList *il;
    ccMenuList *ml;
    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        menuStatus = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if ( ml->page >= ml->pageNum )
        {
            ml->page = ml->pageNum - 1;
        }
        if ( ml->page < 0 )
        {
            ml->page = 0;
        }
        SetPlItemList( ml->page, itlist, 1 );
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetPlItemList( ml->page, itlist, 1 );
        il = &itlist[ml->select];
        reverseHead = 0;
        for ( int i = ml->dy; i < ml->y + ml->dy; i++ )
        {
            if ( itlist[i].category >= 0 && itlist[i].id >= 0 &&
                 itlist[i].num > 0 )
            {
                sn = saveData->GetItemNum( 0, itlist[i].category,
                                             itlist[i].id );
                if ( sn > 0 )
                {
                    if ( sn >= 99 )
                    {
                        reverseHead |= 1 << ( i - ml->dy );
                    }
                }
                else if ( saveData->GetItemSlot( 0 ) < 0 )
                {
                    reverseHead |= 1 << ( i - ml->dy );
                }
            }
        }
        if ( ( ccSys->pad[0].push & 0x10 ) && il->category >= 0 &&
             il->category < 10 )
        {
            ccSeOn( 18 );
            itemNum = ( il->category << 16 ) | il->id;
            ChangeMenu( 64 );
        }
        else
        {
            i = ccPushButton();
            if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuWindowPr->InitCursol( 1 );
                ccChangeCmndTarget( cmndTargetPrev );
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                bgStatus = 3;
                ReturnMenu();
            }
            else
            {
                if ( i == saveData->assignPADok )
                {
                    menuWindow->InitCursol( 1 );
                    menuWindowPr->InitCursol( 1 );
                    if ( il->id >= 0 && il->num > 0 )
                    {
                        if ( saveData->GetItemSlot( 0 ) < 0 &&
                             saveData->GetItemNum( 0, il->category, il->id ) <=
                                 0 )
                        {
                            menuStatus = 3;
                            waitCount = 2;
                            proccess = 10;
                            break;
                        }
                        if ( saveData->GetItemNum( 0, il->category,
                                                     il->id ) >= 99 )
                        {
                            menuStatus = 3;
                            waitCount = 3;
                            proccess = 10;
                            break;
                        }
                        exceptionDisp = 2;
                        waitCount = 1;
                        proccess++;
                    }
                }
                m.emode = 0x100;
                ccSetItemHelp( &m, il->category, il->id );
                ccMsg->DispMsg( &m, 0 );
            }
        }
        break;
    case 2:
        SetPlItemList( ml->page, itlist, 0 );
        il = &itlist[ml->select];
        mn = il->num;
        in = 99 - saveData->GetItemNum( 0, il->category, il->id );
        if ( in < mn )
        {
            mn = in;
        }
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            if ( waitCount < mn )
            {
                ccSeOn( 17 );
                waitCount++;
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            if ( waitCount > 1 )
            {
                ccSeOn( 17 );
                waitCount--;
            }
            else
            {
                waitCount = 1;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            if ( waitCount < mn )
            {
                waitCount += 10;
                ccSeOn( 17 );
                if ( waitCount > mn )
                {
                    waitCount = mn;
                }
            }
            else
            {
                waitCount = mn;
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            if ( waitCount > 1 )
            {
                ccSeOn( 17 );
                waitCount -= 10;
                if ( waitCount <= 0 )
                {
                    waitCount = 1;
                }
            }
            else
            {
                waitCount = 1;
            }
        }
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            exceptionDisp = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        else if ( i == saveData->assignPADok )
        {
            menuStatus = 3;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( itemDrawMenuHelp[0], 0 );
        m.str[2] = ccKanjiStrSeparate( itemDrawMenuHelp[0], 1 );
        m.str[3] = ccKanjiStrSeparate( itemDrawMenuHelp[0], 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            SetPlItemList( ml->page, itlist, 0 );
            il = &itlist[ml->select];
            strcpy( str, ccKanjiStrSeparate( itemDrawMenuHelp[1], 0 ) );
            dec2sjis( waitCount, strN, 16, 0 );
            strcat( str, strN );
            strcat( str, " #G" );
            strcat( str, ccGetItemName( il->category, il->id ) );
            strcat( str, "#W." );
            ccOpenHelp( str, 0 );
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            ExtractKanji( dialogDefault );
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            reverseHead = 0;
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                SetPlItemList( ml->page, itlist, 0 );
                il = &itlist[ml->index];
                saveData->AddItem( 0, il->category, il->id, waitCount );
                saveData->DelPlItem( il->category, il->id, waitCount );
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            strw = itemDrawMenuHelp[waitCount];
            ccOpenHelp( ccKanjiStrSeparate( strw, 0 ),
                        ccKanjiStrSeparate( strw, 1 ),
                        ccKanjiStrSeparate( strw, 2 ) );
            proccess++;
        }
        break;
    case 11:
        if ( ccMsg->Check( 0 ) )
        {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if ( waitCount++ > 7 )
        {
            proccess = 0;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ItemDrawMenuDisp
================
*/
void ccMenuCtrl::ItemDrawMenuDisp()
{
    int my;
    ccItemList itlist[99];
    char str[177];
    int kn;
    int ski;
    int i;
    int df;
    int n1;
    int n0;
    ccMenuList *ml;

    ml = &menuList[menu];
    font->SetType( 1 );
    SetFontColor( font, 7 );
    font->SetAlpha( alpha );
    ccItemList *il;
    {
        int ins = 0;
        il = saveData->GetItemList( 0 );

        for ( int i = 0; i < 40; i++ )
        {
            if ( il->category >= 0 && il->id >= 0 && il->num > 0 )
            {
                ins++;
            }
            il++;
        }
        font->SetPos( 87.0f, 56.0f );
        font->MakeNum( 0, 2, ins );
        font->MakePacketStr( (char *)"/", 0 );
        font->MakeNum( 0, 2, 40 );
    }
    {
        int in = 0;
        il = saveData->plItemList;

        for ( int i = 0; i < 99; i++ )
        {
            if ( il->category >= 0 && il->id >= 0 && il->num > 0 )
            {
                in++;
            }
            il++;
        }
        font->SetPos( 159.0f, 56.0f );
        font->MakeNum( 0, 2, in );
        font->MakePacketStr( (char *)"/", 0 );
        font->MakeNum( 0, 2, 99 );
    }
    if ( exceptionDisp == 1 )
    {
        SetSpriteColor( menuWindow, 7 );
        SetSpriteColor( menuKanji, 7 );
        SetSpriteColor( settingKanji[0], 7 );
        SetSpriteColor( itemIcon, 7 );
        SetFontColor( font, 7 );
    }
    else
    {
        SetSpriteColor( menuWindow, 0 );
        SetSpriteColor( menuKanji, 0 );
        SetSpriteColor( settingKanji[0], 0 );
        SetSpriteColor( itemIcon, 0 );
        SetFontColor( font, 0 );
    }
    menuWindow->SetAlpha( alpha );
    menuKanji->SetAlpha( kanjiAlpha );
    settingKanji[0]->SetAlpha( kanjiAlpha );
    itemIcon->SetAlpha( kanjiAlpha );
    font->SetAlpha( kanjiAlpha );
    menuWindow->SetType( 1 );
    itemIcon->SetSource( 0, 288, 9 );
    itemIcon->SetSize( 14, 16 );
    menuWindow->SetPos( 39.0f, 96.0f );
    menuWindow->DispSquareTag( ml->x, ml->y, ml->page, ml->pageNum, 8 );
    if ( ml->y < ml->my )
    {
        menuWindow->SetPos( 39.0f, 96.0f );
        menuWindow->DispScrollBar( ml->x, ml->y, ml->dy, ml->my );
    }
    menuWindow->SetPos( 55.0f, 64.0f );
    menuWindow->DispButton( 4 );
    SetSpritePosXF( menuWindow, ( ml->x + 2 ) * 14 + 23, 64.0f );
    menuWindow->DispButton( 6 );
    menuWindow->SetCenter( 0.0f, 0.0f );
    if ( kanjiAlpha > 0 )
    {
        menuKanji->SetClm( 16, 0, 0, 1 );
        SetSpritePosXF( menuKanji, ( ml->page + 2 ) * 14 + 39, 84.0f );
        menuKanji->MakePacket( 0, 1 );
        menuKanji->Extract( ccKanjiStrSeparate( itemMenuTag, ml->page ) );
    }
    int x = ml->x;
    if ( ml->y < ml->my )
    {
        x--;
    }
    df = 3;
    if ( exceptionDisp == 2 )
    {
        df = 2;
    }
    menuWindow->DispSelectCursol( 39.0f, ( ml->select - ml->dy ) * 20 + 112,
                                  x, ml->select + ml->page * 256, alpha, df );
    SetPlItemList( ml->page, itlist, 0 );
    if ( kanjiAlpha > 0 )
    {
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm( 16, 0, 0, 1 );
        settingKanji[1]->SetClm( 16, 0, 0, 1 );
        font->SetType( 1 );
        str[0] = 0;
        for ( i = 0; i < 99; i++ )
        {
            ccItemList *il = &itlist[i];
            if ( il->category < 0 )
            {
                continue;
            }
            if ( ml->dy > i )
            {
                continue;
            }
            {
                ccKanjiStrcat( str, ccGetItemName( il ), 16 );
                int y = ( ski * 8 + kn ) * 20 + 112;
                if ( exceptionDisp == 1 )
                {
                    if ( reverseHead & ( 1 << ( i - ml->dy ) ) )
                    {
                        SetSpriteColor( settingKanji[ski], 0 );
                        SetSpriteColor( itemIcon, 0 );
                        SetFontColor( font, 0 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[ski], 7 );
                        SetSpriteColor( itemIcon, 7 );
                        SetFontColor( font, 7 );
                    }
                }
                else
                {
                    if ( reverseHead & ( 1 << ( i - ml->dy ) ) )
                    {
                        SetSpriteColor( settingKanji[ski], 8 );
                        SetSpriteColor( itemIcon, 8 );
                        SetFontColor( font, 8 );
                    }
                    else
                    {
                        SetSpriteColor( settingKanji[ski], 0 );
                        SetSpriteColor( itemIcon, 0 );
                        SetFontColor( font, 0 );
                    }
                }
                settingKanji[ski]->SetAlpha( kanjiAlpha );
                itemIcon->SetAlpha( kanjiAlpha );
                font->SetAlpha( kanjiAlpha );
                itemIcon->SetPos( 51.0f, y - 2 );
                itemIcon->MakePacket( ccGetItemIcon( il->category, il->id ),
                                      1 );
                settingKanji[ski]->SetPos( 67.0f, y );
                settingKanji[ski]->MakePacket( kn, 1 );
                font->SetPos( 235.0f, y );
                font->MakeNum( 0, 2, il->num );
                kn++;
                if ( kn >= 8 )
                {
                    settingKanji[ski]->Extract( str );
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }
                if ( ski > 0 )
                {
                    break;
                }
            }
        }
        if ( kn )
        {
            settingKanji[ski]->Extract( str );
        }
    }
    if ( exceptionDisp == 2 )
    {
        ccItemList *il = &itlist[ml->select];
        int x = ml->x * 14 + 87;
        int y = ( ml->select - ml->dy ) * 20 + 112;
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        menuKanjiPr->Extract( shopStr );
        menuKanjiPr->SetClm( 16, 0, 0, 1 );
        SetSpriteColor( menuKanjiPr, 7 );
        menuKanjiPr->SetAlpha( alpha );
        menuWindowPr->SetPosInt( x, y - 16 );
        menuWindowPr->DispSquareW2( 7, 2, 1, 0 );
        menuWindowPr->DispSelectCursol( x, y, 10, 0, alpha, 6 );
        menuKanjiPr->SetPosInt( x + 12, y );
        menuKanjiPr->MakePacket( 3, 1 );
        SetFontColor( font, 22 );
        font->SetAlpha( alpha );
        font->SetPosInt( x + 136, y );
        font->MakeNum( 0, 2, waitCount );
        SetSpriteColor( menuWindowPr, 7 );
        menuWindowPr->SetAlpha( alpha );
        SetFontColor( font, 7 );
        font->SetAlpha( alpha );
        menuWindowPr->SetPosInt( x, y + 32 );
        menuWindowPr->DispSquareW2( 7, 2, 0, 0 );
        menuKanjiPr->SetPosInt( x + 12, y + 40 );
        menuKanjiPr->MakePacket( 4, 1 );
        font->SetPosInt( x + 136, y + 40 );
        font->MakeNum( 0, 2, il->num );
        menuWindowPr->SetPosInt( x, y + 64 );
        menuWindowPr->DispSquareW2( 7, 2, 0, 0 );
        menuKanjiPr->SetPosInt( x + 12, y + 72 );
        menuKanjiPr->MakePacket( 1, 1 );
        font->SetPosInt( x + 136, y + 72 );
        font->MakeNum( 0, 2,
                       saveData->GetItemNum( 0, il->category, il->id ) );
    }
}

/*
================
ccMenuCtrl::GateMenu
================
*/
#ifdef NON_MATCHING // 0055cbe0 GateMenu__10ccMenuCtrlFv OPEN: 334 of 387 words, register/schedule: EntryFlash's float order (uninit set 3,4,8 leaves 56 words, where the loop counter and the count swap registers; a counter per loop gives 32 but retail records one); lines: same statements
void ccMenuCtrl::GateMenu()
{
    char *str;
    ccMsgData m;
    int y;
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        if ( firstTime )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
                menuFade->EntryFlash( 8, 0x3040c0c0, 0.0f, 0.0f, 512.0f, 448.0f );
            }
        }
        ExtractChoices();
        y = 0;
        for ( i = 0; i < 64; i++ )
        {
            if ( ccGetGateOrderId( saveData, game->server, i ) >= 0 )
            {
                y++;
            }
        }
        if ( y == 0 )
        {
            reverseHead |= 4;
        }
        y = 0;
        for ( i = 0; i < 20; i++ )
        {
            if ( ccGetGateRecord( saveData, game->server, i ) >= 0 )
            {
                y++;
            }
        }
        if ( y == 0 )
        {
            reverseHead |= 8;
        }
        y = 0;
        for ( i = 0; i < 5; i++ )
        {
            if ( ( saveData->townMoveFlag & ( 1 << i ) ) )
            {
                if ( i != game->town )
                {
                    y++;
                }
            }
        }
        if ( y == 0 )
        {
            reverseHead |= 16;
        }
        proccess++;
        break;
    case 1:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            if ( ccCheckTarget( cmndTarget ) )
            {
                cmndTarget->EntryAffect( plw.pw, 0, 0, 0, 0 );
                menuFade->EntryFlash( 8, 0x3040c0c0, 0.0f, 0.0f, 512.0f,
                                      448.0f );
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            ccChangeCmndTarget( 0 );
            if ( ml->select != 4 || eventMng->CheckOperate( 16, 0 ) )
            {
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
            }
            ChangeMenu();
        }
        break;
    }
    m.emode = 256;
    str = gateMenuHelp[ml->select];
    m.str[0] = 0;
    m.str[1] = ccKanjiStrSeparate( str, 0 );
    m.str[2] = ccKanjiStrSeparate( str, 1 );
    m.str[3] = ccKanjiStrSeparate( str, 2 );
    ccMsg->DispMsg( &m, 0 );
}
#endif

/*
================
ccMenuCtrl::GtRandomMenu
================
*/
void ccMenuCtrl::GtRandomMenu()
{
    ccSpcChar *spc;
    EVENTAREA_INFO *info;
    WORDPARAM *wp;
    char str[177];
    int my;
    int ry;
    int i;
    ccMenuList *ml;
    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        menuStatus = 0;
        bgStatus = 1;
        exceptionDisp = 0;
        proccess++;
    case 1:
        my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) && !worldman->GetWordParamPart( i )
                 && worldman->GetWordParamPtr( i ) )
            {
                my++;
            }
        }
        ry = rand() % my;
        my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) && !worldman->GetWordParamPart( i )
                 && worldman->GetWordParamPtr( i ) )
            {
                if ( my == ry )
                {
                    temp[0] = i;
                    break;
                }
                my++;
            }
        }
        my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) && worldman->GetWordParamPart( i ) == 1
                 && worldman->GetWordParamPtr( i ) )
            {
                my++;
            }
        }
        ry = rand() % my;
        my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) && worldman->GetWordParamPart( i ) == 1
                 && worldman->GetWordParamPtr( i ) )
            {
                if ( my == ry )
                {
                    temp[1] = i;
                    break;
                }
                my++;
            }
        }
        my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) && worldman->GetWordParamPart( i ) == 2
                 && worldman->GetWordParamPtr( i ) )
            {
                my++;
            }
        }
        ry = rand() % my;
        my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) && worldman->GetWordParamPart( i ) == 2
                 && worldman->GetWordParamPtr( i ) )
            {
                if ( my == ry )
                {
                    temp[2] = i;
                    break;
                }
                my++;
            }
        }
        worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
        if ( !worldman->GetEventAreaNumber() )
        {
            proccess++;
        }
        break;
    case 2:
        menuStatus = 1;
        exceptionDisp = 4;
        ml->y = 2;
        ml->select = 0;
        strcpy( str, "#B" );
        strcat( str, ccGetServerName( game->server ) );
        strcat( str, " " );
        wp = worldman->GetWordParamPtr( temp[0] );
        ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
        strcat( str, " " );
        wp = worldman->GetWordParamPtr( temp[1] );
        ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
        strcat( str, " " );
        wp = worldman->GetWordParamPtr( temp[2] );
        ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
        ccOpenHelp( gtMenuInfo, str );
        ccSetMessagePos( ccMsg, 39.0f, 444.0f );
        worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
        proccess++;
        break;
    case 3:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 0 )
            {
                proccess++;
            }
            else
            {
                proccess = 20;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 20;
        }
        break;
    case 4:
        if ( !eventMng->CheckAreaCode( temp[0], temp[1], temp[2] ) )
        {
            if ( ccCheckTarget( cmndTargetPrev ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else
        {
            EVENTAREA_INFO *info;

            if ( worldman->GetEventAreaNumber()
                 && !ccCheckProtectArea(
                        saveData,
                        ( info = worldman->GetEventAreaInfo() )->code )
                 && info->server == game->GetServer()
                 && ( info->protect[1] || info->protect[3]
                      || info->protect[5] || info->protect[7] ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
                ChangeMenu( 62 );
            }
            else
            {
                menuStatus = 3;
                bgStatus = 3;
                waitCount = 0;
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                proccess++;
            }
        }
        break;
    case 5:
        waitCount++;
        for ( i = 0; i < 3; i++ )
        {
            if ( waitCount == i * 30 + 5 )
            {
                spc = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( spc )
                {
                    spc->TransferOut();
                }
            }
        }
        if ( waitCount++ > 210 )
        {
            ccSpcManager.DeleteNoPartyMember();
            if ( !worldman->GetEventAreaNumber() )
            {
                saveData->SetGateRecord( game->GetServer(),
                                         temp[0] * 1000000 + temp[1] * 1000
                                             + temp[2] );
            }
            ccCountArea( saveData );
            worldman->SetGenerateCode( temp[0], temp[1], temp[2] );
        }
        break;
    case 20:
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        StillOff();
        proccess++;
        break;
    case 21:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::GtNewMenu
================
*/
void ccMenuCtrl::GtNewMenu()
{
    int fn;
    ccSpcChar *spc;
    EVENTAREA_INFO *info;
    WORDPARAM *wp;
    char str[177];
    char *strI;
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        exceptionDisp = 0;
        menuStatus = 0;
        bgStatus = 1;
        temp[0] = 0;
        temp[1] = 0;
        temp[2] = 0;
        temp[3] = 0;
        temp[4] = 0;
        temp[5] = 0;
        reverseHead = 0;
        proccess++;
    case 1:
        strI = gtNewInfo[0];
        ccChangeHelp( ccKanjiStrSeparate( strI, 0 ),
                      ccKanjiStrSeparate( strI, 1 ) );
        ccSetMsgPos( ccMsg, 39.0f, 444.0f );
        menuStatus = 1;
        exceptionDisp = 1;
        kanjiAlpha = -24;
        ml->index = 0;
        ml->y = 8;
        ml->dy = temp[3];
        ml->my = 0;
        ml->select = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) &&
                 ml->index == worldman->GetWordParamPart( i ) &&
                 worldman->GetWordParamPtr( i ) )
            {
                if ( temp[ml->index] == i )
                {
                    ml->select = ml->my;
                }
                ml->my++;
            }
        }
        proccess++;
        break;
    case 2:
        SelectScr( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            int my;

            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            my = 0;
            for ( i = 0; i < 480; i++ )
            {
                if ( ccCheckWord( saveData, i ) &&
                     ml->index == worldman->GetWordParamPart( i ) &&
                     worldman->GetWordParamPtr( i ) )
                {
                    if ( my == ml->select )
                    {
                        temp[ml->index] = i;
                        temp[ml->index + 3] = ml->dy;
                        break;
                    }
                    my++;
                }
            }
            proccess++;
        }
        else if ( i == saveData->assignPADcancel )
        {
            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            ccMsg->Close();
            proccess = 20;
        }
        break;
    case 3:
        strI = gtNewInfo[1];
        ccChangeHelp( ccKanjiStrSeparate( strI, 0 ),
                      ccKanjiStrSeparate( strI, 1 ) );
        ccSetMsgPos( ccMsg, 39.0f, 444.0f );
        menuStatus = 1;
        exceptionDisp = 2;
        kanjiAlpha = -24;
        ml->index = 1;
        ml->y = 8;
        ml->dy = temp[4];
        ml->my = 0;
        ml->select = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) &&
                 ml->index == worldman->GetWordParamPart( i ) &&
                 worldman->GetWordParamPtr( i ) )
            {
                if ( temp[ml->index] == i )
                {
                    ml->select = ml->my;
                }
                ml->my++;
            }
        }
        proccess++;
        break;
    case 4:
        SelectScr( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            int my;

            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            my = 0;
            for ( i = 0; i < 480; i++ )
            {
                if ( ccCheckWord( saveData, i ) &&
                     ml->index == worldman->GetWordParamPart( i ) &&
                     worldman->GetWordParamPtr( i ) )
                {
                    if ( my == ml->select )
                    {
                        temp[ml->index] = i;
                        temp[ml->index + 3] = ml->dy;
                        break;
                    }
                    my++;
                }
            }
            proccess++;
        }
        else if ( i == saveData->assignPADcancel )
        {
            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 5:
        strI = gtNewInfo[2];
        ccChangeHelp( ccKanjiStrSeparate( strI, 0 ),
                      ccKanjiStrSeparate( strI, 1 ) );
        ccSetMsgPos( ccMsg, 39.0f, 444.0f );
        menuStatus = 1;
        exceptionDisp = 3;
        kanjiAlpha = -24;
        ml->index = 2;
        ml->y = 8;
        ml->dy = temp[5];
        ml->my = 0;
        ml->select = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) &&
                 ml->index == worldman->GetWordParamPart( i ) &&
                 worldman->GetWordParamPtr( i ) )
            {
                if ( temp[ml->index] == i )
                {
                    ml->select = ml->my;
                }
                ml->my++;
            }
        }
        proccess++;
        break;
    case 6:
        SelectScr( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            int my;

            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            my = 0;
            for ( i = 0; i < 480; i++ )
            {
                if ( ccCheckWord( saveData, i ) &&
                     ml->index == worldman->GetWordParamPart( i ) &&
                     worldman->GetWordParamPtr( i ) )
                {
                    if ( my == ml->select )
                    {
                        temp[ml->index] = i;
                        temp[ml->index + 3] = ml->dy;
                        break;
                    }
                    my++;
                }
            }
            proccess++;
        }
        else if ( i == saveData->assignPADcancel )
        {
            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 3;
        }
        break;
    case 7:
        strcpy( str, "#B" );
        strcat( str, ccGetServerName( game->server ) );
        strcat( str, " " );
        wp = worldman->GetWordParamPtr( temp[0] );
        ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
        strcat( str, " " );
        wp = worldman->GetWordParamPtr( temp[1] );
        ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
        strcat( str, " " );
        wp = worldman->GetWordParamPtr( temp[2] );
        ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
        ccChangeHelp( gtMenuInfo, str );
        ccSetMsgPos( ccMsg, 39.0f, 444.0f );
        menuStatus = 1;
        exceptionDisp = 4;
        ml->y = 2;
        ml->select = 0;
        worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
        proccess++;
        break;
    case 8:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 0 )
            {
                proccess++;
            }
            else
            {
                proccess = 5;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            kanjiAlpha = -24;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 5;
        }
        break;
    case 9:
        ccMsg->Close();
        if ( !eventMng->CheckAreaCode( temp[0], temp[1], temp[2] ) )
        {
            if ( ccCheckTarget( cmndTargetPrev ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else
        {
            EVENTAREA_INFO *info;

            if ( worldman->GetEventAreaNumber()
                 && !ccCheckProtectArea(
                        saveData,
                        ( info = worldman->GetEventAreaInfo() )->code )
                 && info->server == game->GetServer()
                 && ( info->protect[1] || info->protect[3]
                      || info->protect[5] || info->protect[7] ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
                ChangeMenu( 62 );
            }
            else
            {
                waitCount = 0;
                menuStatus = 3;
                bgStatus = 3;
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                proccess++;
            }
        }
        break;
    case 10:
        waitCount++;
        for ( i = 0; i < 3; i++ )
        {
            if ( waitCount == i * 30 + 5 )
            {
                spc = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( spc )
                {
                    spc->TransferOut();
                }
            }
        }
        if ( waitCount++ > 210 )
        {
            ccSpcManager.DeleteNoPartyMember();
            fn = worldman->GetEventAreaNumber();
            if ( !fn || fn == 36 || fn == 37 || fn == 38 || fn == 68 ||
                 fn == 69 || fn == 70 || fn == 92 || fn == 93 || fn == 94 ||
                 fn == 95 || fn == 96 || fn == 97 || fn == 98 || fn == 99 ||
                 fn == 118 || fn == 119 )
            {
                saveData->SetGateRecord( game->GetServer(),
                                         temp[0] * 1000000 + temp[1] * 1000
                                             + temp[2] );
            }
            ccCountArea( saveData );
            worldman->SetGenerateCode( temp[0], temp[1], temp[2] );
        }
        break;
    case 20:
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        StillOff();
        proccess++;
        break;
    case 21:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccGetGtNewColor
================
*/
static int ccGetGtNewColor( int w0, int w1, int w2, int x0, int x1, int x2, int n )
{
    int i;
    int col[3] = { 2, 4, 17 };

    i = 0;
    switch ( n )
    {
    case 0:
        if ( x1 != 255 && w0 < w1 )
        {
            i++;
        }
        if ( x2 != 255 && w0 < w2 )
        {
            i++;
        }
        break;
    case 1:
        if ( x0 != 255 && w1 < w0 )
        {
            i++;
        }
        if ( x2 != 255 && w1 < w2 )
        {
            i++;
        }
        break;
    case 2:
        if ( x0 != 255 && w2 < w0 )
        {
            i++;
        }
        if ( x1 != 255 && w2 < w1 )
        {
            i++;
        }
        break;
    }
    return col[i];
}

/*
================
ccMenuCtrl::GtNewMenuDisp
================
*/
void ccMenuCtrl::GtNewMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    int i;
    int a;
    int wi;
    int wn;
    WORDPARAM *wp;
    int yb;
    int x;
    int y;
    int my;
    int dy;
    int lv;
    int ltp;
    WORDPARAM *wpm;
    EVENTAREA_INFO *info;
    WORDPARAM *twp[3];
    WORDPARAM dwp;
    int aa;
    int aa1;
    float spd;

    ml = &menuList[menu];
    yb = 32;
    if ( menu == 79 )
    {
        yb = 16;
    }
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 39.0f, yb );
    menuWindow->DispSquare( 29, 3, 0 );
    menuWindow->SetType( 1 );
    if ( exceptionDisp != 4 )
    {
        y = yb + 112;
        menuWindow->SetPos( 39.0f, y );
        if ( ml->my > ml->y )
        {
            menuWindow->DispSquareSB( 8, 8, ml->dy, ml->my, 0, "WORD" );
        }
        else
        {
            menuWindow->DispSquare( 8, 8, "WORD" );
        }
        menuKanji->SetClm( 16, 0, 0, 1 );
        str[0] = 0;
        my = 0;
        dy = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i )
                 && ml->index == worldman->GetWordParamPart( i ) )
            {
                wp = worldman->GetWordParamPtr( i );
                if ( wp )
                {
                    if ( ml->dy <= my )
                    {
                        ccKanjiStrcat( str, wp->word, 16 );
                        if ( ml->select == my )
                        {
                            wn = i;
                            menuWindow->DispSelectCursol(
                                39.0f, y + 16 + dy * 20, 8,
                                ml->select - ml->dy, alpha, 3 );
                        }
                        if ( reverseHead & ( 1 << dy ) )
                        {
                            SetSpriteColor( menuKanji, 0 );
                        }
                        else
                        {
                            SetSpriteColor( menuKanji, 7 );
                        }
                        menuKanji->SetAlpha( kanjiAlpha );
                        menuKanji->SetPos( 53.0f, y + 16 + dy * 20 );
                        menuKanji->MakePacket( dy, 1 );
                        dy++;
                    }
                    my++;
                    if ( dy > 7 )
                    {
                        break;
                    }
                }
            }
        }
        menuKanji->Extract( str );
    }
    else
    {
        strcpy( str, ccKanjiStrSeparate( gtNewStr0, 0 ) );
        strcat( str, ccKanjiStrSeparate( gtNewStr0, 1 ) );
        strcat( str, ccKanjiStrSeparate( gtNewStr0, 2 ) );
        strcat( str, ccKanjiStrSeparate( gtNewStr0, 3 ) );
        strcat( str, ccKanjiStrSeparate( gtNewStr0,
                                         worldman->GetFieldAttrb() + 4 ) );
        ccKanjiStrcat( str, "Area Information", 16 );
        menuKanji->SetClm( 16, 0, 0, 1 );
        menuKanji->Extract( str );
        y = yb + 112;
        menuWindow->SetPos( 39.0f, y );
        menuWindow->DispSquare( 8, 2, 0 );
        if ( ml->y )
        {
            for ( i = 0; i < ml->y; i++ )
            {
                if ( ml->select == i )
                {
                    menuWindow->DispSelectCursol( 39.0f, y + 16 + i * 20, 8,
                                                  ml->select, alpha, 3 );
                }
                if ( reverseHead & ( 1 << i ) )
                {
                    SetSpriteColor( menuKanji, 0 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
                menuKanji->SetAlpha( kanjiAlpha );
                menuKanji->SetPos( 53.0f, y + 16 + i * 20 );
                menuKanji->MakePacket( i, 1 );
            }
        }
        else
        {
            SetSpriteColor( menuKanji, 7 );
            menuKanji->SetAlpha( kanjiAlpha );
            menuKanji->SetPos( 53.0f, y + 16 );
            menuKanji->MakePacket( 5, 1 );
        }
        y = yb + 192;
        menuWindow->SetPos( 39.0f, y );
        menuWindow->DispSquare( 8, 5, 0 );
        SetSpriteColor( menuKanji, 7 );
        menuKanji->SetAlpha( kanjiAlpha );
        menuKanji->SetPos( 53.0f, y + 16 );
        menuKanji->MakePacket( 2, 1 );
        menuKanji->SetPos( 53.0f, y + 76 );
        menuKanji->MakePacket( 3, 1 );
        menuKanji->SetPos( 109.0f, y + 96 );
        menuKanji->MakePacket( 4, 1 );
        font->SetType( 1 );
        font->ctrl |= 0x10;
        SetFontColor( font, 7 );
        font->SetAlpha( kanjiAlpha );
        font->SetPos( 95.0f, y + 36 );
        font->MakePacketStr( (char *)"Lv.", 0 );
        lv = game->areaLevel;
        if ( lv <= 0 || !game->area )
        {
            wpm = worldman->wordparam;
            if ( !worldman->eventAreaNumber )
            {
                lv = ( wpm->areaLevel - 1 ) * 25 + 10 + wpm->enemyOfs;
                ltp = worldman->GetFieldAttrb();
            }
            else
            {
                info = worldman->GetEventAreaInfo();
                lv = info->enemy;
                switch ( lv )
                {
                case 255:
                    lv = ( wpm->areaLevel - 1 ) * 25 + 10 + wpm->enemyOfs;
                    break;
                }
                if ( lv < 0 )
                {
                    lv = 0;
                }
                ltp = 6;
            }
            lv = ccAnalyzeEnemyList( game->server, ltp, lv );
            game->areaLevel = lv;
        }
        font->MakeNum( 0, 2, lv );
        itemIcon->SetSource( 0, 320, 9 );
        itemIcon->SetSrcSize( 14, 16 );
        itemIcon->SetDrawSize( 14.0f, 16.0f );
        SetSpriteColor( itemIcon, 7 );
        itemIcon->SetAlpha( kanjiAlpha );
        itemIcon->SetPos( 92.0f, y + 94 );
        itemIcon->MakePacket( worldman->GetFieldAttrb(), 1 );
    }
    y = yb + 112;
    menuWindow->SetPos( 206.0f, y );
    menuWindow->DispSquare( 17, 9, "STATUS" );
    str[0] = 0;
    for ( i = 0; i < 8; i++ )
    {
        ccKanjiStrcat( str, gtNewStr1[i], 16 );
    }
    settingKanji[4]->Extract( str );
    settingKanji[4]->SetClm( 16, 0, 0, 1 );
    str[0] = 0;
    for ( i = 0; i < 4; i++ )
    {
        ccKanjiStrcat( str, gtNewStr1[8 + i], 16 );
    }
    settingKanji[5]->Extract( str );
    settingKanji[5]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[4], 7 );
    settingKanji[4]->SetAlpha( alpha );
    for ( i = 0; i < 8; i++ )
    {
        settingKanji[4]->SetPos( 220.0f, y + 16 + i * 20 );
        settingKanji[4]->MakePacket( i, 1 );
    }
    SetSpriteColor( settingKanji[5], 7 );
    settingKanji[5]->SetAlpha( alpha );
    settingKanji[5]->SetPos( 220.0f, y + 176 );
    settingKanji[5]->MakePacket( 0, 1 );
    y = yb + 8;
    SetSpriteColor( settingKanji[5], 17 );
    settingKanji[5]->SetAlpha( alpha );
    settingKanji[5]->SetPos( 104.0f, y );
    settingKanji[5]->MakePacket( 1, 1 );
    settingKanji[5]->SetPos( 216.0f, y );
    settingKanji[5]->MakePacket( 2, 1 );
    settingKanji[5]->SetPos( 328.0f, y );
    settingKanji[5]->MakePacket( 3, 1 );
    if ( exceptionDisp != 4 )
    {
        x = ( exceptionDisp - 1 ) * 112 + 92;
        y = yb + 27;
        menuWindow->SetSource( 0, 216, 4 );
        menuWindow->SetSrcSize( 16, 16 );
        a = ccSys->count % 24;
        if ( a < 12 )
        {
            a = ( a << 7 ) / 12;
        }
        else
        {
            a = ( ( 24 - a ) << 7 ) / 12;
        }
        if ( alpha < a )
        {
            a = alpha;
        }
        menuWindow->SetAlpha( a );
        menuWindow->SetPos( x, y );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 0, 1 );
        menuWindow->SetDrawSize( 96.0f, 16.0f );
        menuWindow->MakePacket( 4, 1 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 1, 1 );
        menuWindow->SetPos( x, y + 16 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 2, 1 );
        menuWindow->SetPos( x + 112, y + 16 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 3, 1 );
        menuWindow->SetPos( x, y + 32 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 6, 1 );
        menuWindow->SetDrawSize( 96.0f, 16.0f );
        menuWindow->MakePacket( 5, 1 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 7, 1 );
    }
    x = 64;
    y = yb + 44;
    settingKanji[3]->SetKt( 2 );
    SetSpriteColor( settingKanji[3], 7 );
    settingKanji[3]->SetAlpha( alpha );
    settingKanji[3]->SetPos( x, y );
    settingKanji[3]->Disp( ccGetServerName( game->server ), 1,
                           1.0f, 1.0f );
    settingKanjiSend[3] = 0;
    settingKanji[3]->kt = 0;
    if ( exceptionDisp > 0 )
    {
        if ( exceptionDisp == 1 )
        {
            wi = wn;
        }
        else
        {
            wi = temp[0];
        }
        wp = worldman->GetWordParamPtr( wi );
        if ( wp )
        {
            x = 104;
            settingKanji[0]->SetPos( x, y + 2 );
            SetSpriteColor( settingKanji[0], 7 );
            settingKanji[0]->SetAlpha( alpha );
            settingKanji[0]->Disp( wp->word, -1, 1.0f, 1.0f );
            settingKanjiSend[0] = 0;
            settingKanji[0]->kt = 0;
        }
    }
    if ( exceptionDisp >= 2 )
    {
        if ( exceptionDisp == 2 )
        {
            wi = wn;
        }
        else
        {
            wi = temp[1];
        }
        wp = worldman->GetWordParamPtr( wi );
        if ( wp )
        {
            x += 112;
            settingKanji[1]->SetPos( x, y + 2 );
            SetSpriteColor( settingKanji[1], 7 );
            settingKanji[1]->SetAlpha( alpha );
            settingKanji[1]->Disp( wp->word, -1, 1.0f, 1.0f );
            settingKanjiSend[1] = 0;
            settingKanji[1]->kt = 0;
        }
    }
    if ( exceptionDisp >= 3 )
    {
        if ( exceptionDisp == 3 )
        {
            wi = wn;
        }
        else
        {
            wi = temp[2];
        }
        wp = worldman->GetWordParamPtr( wi );
        if ( wp )
        {
            x += 112;
            settingKanji[2]->SetPos( x, y + 2 );
            SetSpriteColor( settingKanji[2], 7 );
            settingKanji[2]->SetAlpha( alpha );
            settingKanji[2]->Disp( wp->word, -1, 1.0f, 1.0f );
            settingKanjiSend[2] = 0;
            settingKanji[2]->kt = 0;
        }
    }
    y = yb + 116;
    for ( i = 0; i < 3; i++ )
    {
        x = i * 44 + 336;
        menuWindow->SetSource( 0, 216, 4 );
        menuWindow->SetSrcSize( 16, 16 );
        if ( i == exceptionDisp - 1 )
        {
            menuWindow->SetAlpha( a );
        }
        else
        {
            menuWindow->SetAlpha( alpha );
        }
        menuWindow->SetPos( x, y );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 0, 1 );
        menuWindow->SetDrawSize( 10.0f, 16.0f );
        menuWindow->MakePacket( 4, 1 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 1, 1 );
        menuWindow->SetPos( x, y + 16 );
        menuWindow->SetDrawSize( 16.0f, 168.0f );
        menuWindow->MakePacket( 2, 1 );
        menuWindow->SetPos( 26.0f + x, 16.0f + y );
        menuWindow->SetDrawSize( 16.0f, 168.0f );
        menuWindow->MakePacket( 3, 1 );
        menuWindow->SetPos( x, y + 184 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 6, 1 );
        menuWindow->SetDrawSize( 10.0f, 16.0f );
        menuWindow->MakePacket( 5, 1 );
        menuWindow->SetDrawSize( 16.0f, 16.0f );
        menuWindow->MakePacket( 7, 1 );
    }
    dwp.pri = 0;
    dwp.fieldType = 255;
    dwp.dungeonSize = 255;
    dwp.weather = 255;
    dwp.ground = 255;
    dwp.object = 255;
    dwp.areaLevel = 255;
    dwp.enemyOfs = 255;
    dwp.itemOfs = 255;
    dwp.circleOfs = 255;
    switch ( exceptionDisp )
    {
    case 1:
        twp[0] = worldman->GetWordParamPtr( wn );
        twp[1] = &dwp;
        twp[2] = &dwp;
        break;
    case 2:
        twp[0] = worldman->GetWordParamPtr( temp[0] );
        twp[1] = worldman->GetWordParamPtr( wn );
        twp[2] = &dwp;
        break;
    case 3:
        twp[0] = worldman->GetWordParamPtr( temp[0] );
        twp[1] = worldman->GetWordParamPtr( temp[1] );
        twp[2] = worldman->GetWordParamPtr( wn );
        break;
    case 4:
        twp[0] = worldman->GetWordParamPtr( temp[0] );
        twp[1] = worldman->GetWordParamPtr( temp[1] );
        twp[2] = worldman->GetWordParamPtr( temp[2] );
        break;
    }
    y = yb + 136;
    menuWindowA->SetSource( 0, 192, 2 );
    menuWindowA->SetSrcSize( 32, 24 );
    aa = alpha - ( alpha >> 3 );
    aa1 = alpha - ( alpha >> 1 );
    for ( i = 0; i < 3; i++ )
    {
        x = i * 44 + 357;
        if ( twp[i]->fieldType != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->fieldType, twp[1]->fieldType, twp[2]->fieldType,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->dungeonSize != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 20 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->dungeonSize, twp[1]->dungeonSize, twp[2]->dungeonSize,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 20 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->weather != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 40 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->weather, twp[1]->weather, twp[2]->weather,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 40 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->ground != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 60 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->ground, twp[1]->ground, twp[2]->ground,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 60 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->object != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 80 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->object, twp[1]->object, twp[2]->object,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 80 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->areaLevel != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 100 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->areaLevel, twp[1]->areaLevel, twp[2]->areaLevel,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 100 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->enemyOfs != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 120 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->enemyOfs, twp[1]->enemyOfs, twp[2]->enemyOfs,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 120 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->itemOfs != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 140 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->itemOfs, twp[1]->itemOfs, twp[2]->itemOfs,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 140 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
        if ( twp[i]->circleOfs != 255 )
        {
            SetSpriteColor( menuWindowA, 7 );
            menuWindowA->SetAlpha( aa );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 160 );
            menuWindowA->Scale( 0.5f, 0.5f );
            menuWindowA->MakePacket( 0, 1 );
            SetSpriteColor( menuWindowA, ccGetGtNewColor( twp[0]->pri, twp[1]->pri, twp[2]->pri,
                                    twp[0]->circleOfs, twp[1]->circleOfs, twp[2]->circleOfs,
                                    i ) );
            menuWindowA->SetAlpha( aa1 );
            menuWindowA->SetDrawSize( 32.0f, 24.0f );
            menuWindowA->SetCenter( -16.0f, -12.0f );
            menuWindowA->SetPos( x, y + 160 );
            spd = 1.2f + ( rand() % 600 ) / 1000.0f;
            menuWindowA->Scale( spd, spd );
            menuWindowA->MakePacket( 1, 1 );
        }
    }
}

/*
================
ccMenuCtrl::GtListMenu
================
*/
void ccMenuCtrl::GtListMenu()
{
    ccSpcChar *spc;
    short gateList[64];
    int i;
    ccMenuList *ml;
    ml = &menuList[menu];
    ml->my = 0;
    for ( i = 0; i < 64; i++ )
    {
        if ( ccGetGateOrder( saveData, game->server )[i] >= 0 )
        {
            gateList[ml->my] = ccGetGateOrder( saveData, game->server )[i];
            ml->my++;
        }
    }
    switch ( proccess )
    {
    case 0:
        bgStatus = 1;
        ml->disp = 4;
        if ( ml->my == 0 )
        {
            ccOpenHelp( gtListMenuWarn, 0 );
            proccess = 10;
        }
        else
        {
            ml->index = 0;
            ml->dy = 0;
            proccess++;
        }
        break;
    case 1:
        ml->x = 23;
        ml->select = ml->index;
        if ( ml->my > 8 )
        {
            ml->y = 8;
        }
        else
        {
            ml->y = ml->my;
        }
        ml->disp = 4;
        menuStatus = 1;
        exceptionDisp = 1;
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        proccess++;
        break;
    case 2:
        SelectScr( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ml->index = ml->select;
            proccess++;
        }
        {
            ccEvMsgData m;
            m.emode = 256;
            m.name = 0;
            m.str = gateWordListMsg[gateList[ml->select]];
            ccMsg->DispMsg( &m, 0 );
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            EVENTAREA_INFO *info;
            WORDPARAM *wp;
            char str[177];

            info = ccGetEventAreaInfo( gateList[ml->index] );
            temp[0] = worldman->GetWordParamID( info->wordA );
            temp[1] = worldman->GetWordParamID( info->wordB );
            temp[2] = worldman->GetWordParamID( info->wordC );
            menuStatus = 1;
            exceptionDisp = 4;
            ml->y = 2;
            ml->select = 0;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            strcpy( str, "#B" );
            strcat( str, ccGetServerName( game->server ) );
            strcat( str, " " );
            wp = worldman->GetWordParamPtr( temp[0] );
            ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
            strcat( str, " " );
            wp = worldman->GetWordParamPtr( temp[1] );
            ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
            strcat( str, " " );
            wp = worldman->GetWordParamPtr( temp[2] );
            ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
            ccOpenHelp( gtMenuInfo, str );
            ccSetMessagePos( ccMsg, 39.0f, 444.0f );
            worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 0 )
            {
                proccess += 2;
            }
            else
            {
                menuStatus = 3;
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            proccess++;
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            proccess = 1;
        }
        break;
    case 6:
        if ( !eventMng->CheckAreaCode( temp[0], temp[1], temp[2] ) )
        {
            if ( ccCheckTarget( cmndTargetPrev ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else
        {
            EVENTAREA_INFO *info;

            if ( worldman->GetEventAreaNumber()
                 && !ccCheckProtectArea(
                        saveData,
                        ( info = worldman->GetEventAreaInfo() )->code )
                 && info->server == game->GetServer()
                 && ( info->protect[1] || info->protect[3]
                      || info->protect[5] || info->protect[7] ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
                ChangeMenu( 62 );
            }
            else
            {
                menuStatus = 3;
                bgStatus = 3;
                waitCount = 0;
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                proccess++;
            }
        }
        break;
    case 7:
        waitCount++;
        for ( i = 0; i < 3; i++ )
        {
            if ( waitCount == i * 30 + 5 )
            {
                spc = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( spc )
                {
                    spc->TransferOut();
                }
            }
        }
        if ( waitCount++ > 210 )
        {
            ccSpcManager.DeleteNoPartyMember();
            ccCountArea( saveData );
            worldman->SetGenerateCode( temp[0], temp[1], temp[2] );
        }
        break;
    case 8:
    case 9:
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::GtListMenuDisp
================
*/
void ccMenuCtrl::GtListMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    short gateList[64];
    int my;
    int i;
    int dy;
    int y;
    EVENTAREA_INFO *info;

    if ( exceptionDisp == 4 )
    {
        GtNewMenuDisp();
        return;
    }
    ml = &menuList[menu];
    my = 0;
    for ( i = 0; i < 64; i++ )
    {
        if ( ccGetGateOrder( saveData->gateOrderList, game->server )[i] >= 0 )
        {
            gateList[my] = ccGetGateOrder( saveData->gateOrderList, game->server )[i];
            my++;
        }
    }
    font->SetType( 1 );
    font->ctrl |= 0x10;
    menuWindow->SetPos( 39.0f, 96.0f );
    if ( ml->my > ml->y )
    {
        menuWindow->DispSquareSB( ml->x, ml->y, ml->dy, ml->my, 0, "WORD" );
    }
    else
    {
        menuWindow->DispSquare( ml->x, ml->y, "WORD" );
    }
    for ( i = 0; i < my; i++ )
    {
        if ( i >= ml->dy )
        {
            dy = i - ml->dy;
            if ( dy >= ml->y )
            {
                break;
            }
            y = dy * 20 + 112;
            if ( ml->select == i )
            {
                menuWindow->DispSelectCursol( 39.0f, y, ml->x, ml->select,
                                              alpha, 3 );
            }
            SetSpriteColor( settingKanji[dy], 7 );
            settingKanji[dy]->SetAlpha( alpha );
            strcpy( str, " " );
            strcat( str, ccGetServerName( game->server ) );
            info = worldman->GetEventAreaInfo( gateList[i] );
            strcat( str, " " );
            strcat( str, info->wordA );
            strcat( str, " " );
            strcat( str, info->wordB );
            strcat( str, " " );
            strcat( str, info->wordC );
            strcat( str, "                " );
            settingKanji[dy]->SetAlpha( alpha );
            settingKanji[dy]->SetPos( 67.0f, y );
            settingKanji[dy]->Disp( str, -1, 1.0f, 1.0f );
            settingKanjiSend[dy] = 0;
            if ( ccCheckGateMark( saveData, game->server, gateList[i] ) )
            {
                menuWindow->SetType( 1 );
                SetSpriteColor( menuWindow, 7 );
                menuWindow->SetAlpha( alpha );
                menuWindow->SetPos( 53.0f, y );
                menuWindow->MakePacket( 28, 1 );
            }
        }
    }
}

/*
================
ccMenuCtrl::GtRecordMenu
================
*/
void ccMenuCtrl::GtRecordMenu()
{
    ccSpcChar *spc;
    int wi;
    int y;
    int i;
    ccMenuList *ml;
    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        bgStatus = 1;
        ml->disp = 4;
        ml->my = 0;
        for ( i = 0; i < 20; i++ )
        {
            if ( ccGetGateRecord( saveData, game->server, i ) >= 0 )
            {
                ml->my++;
            }
        }
        if ( ml->my == 0 )
        {
            ccOpenHelp( gtListMenuWarn, 0 );
            proccess = 10;
        }
        else
        {
            ml->index = 0;
            ml->dy = 0;
            proccess++;
        }
        break;
    case 1:
        ml->x = 23;
        ml->select = ml->index;
        if ( ml->my > 8 )
        {
            ml->y = 8;
        }
        else
        {
            ml->y = ml->my;
        }
        ml->disp = 4;
        menuStatus = 1;
        exceptionDisp = 1;
        proccess++;
        break;
    case 2:
        SelectScr( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ml->index = ml->select;
            proccess++;
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            WORDPARAM *wp;
            char str[177];

            y = 0;
            for ( i = 0; i < 20; i++ )
            {
                wi = ccGetGateRecord( saveData, game->server, i );
                if ( wi >= 0 )
                {
                    if ( y >= ml->dy && ml->index == y )
                    {
                        break;
                    }
                    y++;
                }
            }
            temp[0] = wi / 1000000;
            temp[1] = wi % 1000000 / 1000;
            temp[2] = wi % 1000;
            menuStatus = 1;
            exceptionDisp = 4;
            ml->y = 2;
            ml->select = 0;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            strcpy( str, "#B" );
            strcat( str, ccGetServerName( game->server ) );
            strcat( str, " " );
            wp = worldman->GetWordParamPtr( temp[0] );
            ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
            strcat( str, " " );
            wp = worldman->GetWordParamPtr( temp[1] );
            ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
            strcat( str, " " );
            wp = worldman->GetWordParamPtr( temp[2] );
            ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
            ccOpenHelp( gtMenuInfo, str );
            ccSetMessagePos( ccMsg, 39.0f, 444.0f );
            worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 0 )
            {
                proccess += 2;
            }
            else
            {
                menuStatus = 3;
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            proccess++;
        }
        break;
    case 5:
        if ( menuStatus == 0 )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 1;
        }
        break;
    case 6:
        if ( !eventMng->CheckAreaCode( temp[0], temp[1], temp[2] ) )
        {
            if ( ccCheckTarget( cmndTargetPrev ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else
        {
            EVENTAREA_INFO *info;

            if ( worldman->GetEventAreaNumber()
                 && !ccCheckProtectArea(
                        saveData,
                        ( info = worldman->GetEventAreaInfo() )->code )
                 && info->server == game->GetServer()
                 && ( info->protect[1] || info->protect[3]
                      || info->protect[5] || info->protect[7] ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
                ChangeMenu( 62 );
            }
            else
            {
                menuStatus = 3;
                bgStatus = 3;
                waitCount = 0;
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                proccess++;
            }
        }
        break;
    case 7:
        waitCount++;
        for ( i = 0; i < 3; i++ )
        {
            if ( waitCount == i * 30 + 5 )
            {
                spc = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( spc )
                {
                    spc->TransferOut();
                }
            }
        }
        if ( waitCount++ > 210 )
        {
            ccSpcManager.DeleteNoPartyMember();
            ccCountArea( saveData );
            worldman->SetGenerateCode( temp[0], temp[1], temp[2] );
        }
        break;
    case 8:
    case 9:
        break;
    case 10:
        if ( ccMsg->Check( 0 ) )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::GtRecordMenuDisp
================
*/
void ccMenuCtrl::GtRecordMenuDisp()
{
    ccMenuList *ml;
    char str[177];
    int y;
    int i;
    int wi;
    int dy;
    WORDPARAM *wp;

    if ( exceptionDisp == 4 )
    {
        GtNewMenuDisp();
        return;
    }
    ml = &menuList[menu];
    font->SetType( 1 );
    font->ctrl |= 0x10;
    menuWindow->SetPos( 39.0f, 96.0f );
    if ( ml->my > ml->y )
    {
        menuWindow->DispSquareSB( ml->x, ml->y, ml->dy, ml->my, 0, "WORD" );
    }
    else
    {
        menuWindow->DispSquare( ml->x, ml->y, "WORD" );
    }
    y = 0;
    for ( i = 0; i < 20; i++ )
    {
        wi = ccGetGateRecord( saveData, game->server, i );
        if ( wi >= 0 )
        {
            if ( y >= ml->dy )
            {
                dy = y - ml->dy;
                if ( dy >= ml->y )
                {
                    break;
                }
                if ( ml->select == y )
                {
                    menuWindow->DispSelectCursol( 39.0f, dy * 20 + 112, ml->x,
                                                  ml->select, alpha, 3 );
                }
                SetSpriteColor( settingKanji[dy], 7 );
                strcpy( str, ccGetServerName( game->server ) );
                strcat( str, " " );
                wp = worldman->GetWordParamPtr( wi / 1000000 );
                ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
                strcat( str, " " );
                wp = worldman->GetWordParamPtr( wi % 1000000 / 1000 );
                ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
                strcat( str, " " );
                wp = worldman->GetWordParamPtr( wi % 1000 );
                ccKanjiStrcat( str, wp->word, ccKanjiStrlen( wp->word ) );
                settingKanji[dy]->SetAlpha( alpha );
                settingKanji[dy]->SetPos( 53.0f, dy * 20 + 112 );
                settingKanji[dy]->Disp( str, -1, 1.0f, 1.0f );
                settingKanjiSend[dy] = 0;
            }
            y++;
        }
    }
}

/*
================
ccMenuCtrl::GtTownMenu
================
*/
void ccMenuCtrl::GtTownMenu()
{
    ccSpcChar *spc;
    char *strh;
    int y;
    int i;
    char str[177];
    ccMsgData m;
    short townList[5];
    ccMenuList *ml;
    ml = &menuList[menu];
    switch ( proccess )
    {
    case 0:
        if ( !eventMng->CheckOperate( 16, 0 ) )
        {
            if ( ccCheckTarget( cmndTargetPrev ) )
            {
                cmndTargetPrev->EntryAffect( plw.pw, 0, 0, 0, 0 );
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else
        {
            bgStatus = 1;
            ml->y = 0;
            str[0] = 0;
            for ( i = 0; i < 5; i++ )
            {
                if ( ( saveData->townMoveFlag & ( 1 << i ) ) && i != game->town )
                {
                    townList[ml->y] = i;
                    ml->y++;
                    ccKanjiStrcat( str, ccKanjiStrSeparate( gtTownMenuStr, i ),
                                   16 );
                }
            }
            if ( ml->y == 0 )
            {
                ccOpenHelp( gtTownMenuWarn, 0 );
                proccess = 1;
            }
            else
            {
                ml->disp = 8;
                menuStatus = 1;
                exceptionDisp = 1;
                ExtractKanji( str );
                proccess = 2;
            }
        }
        break;
    case 1:
        if ( ccMsg->Check( 0 ) )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            ccMsg->Close();
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        break;
    case 2:
        y = 0;
        for ( i = 0; i < 5; i++ )
        {
            if ( ( saveData->townMoveFlag & ( 1 << i ) ) && i != game->town )
            {
                townList[y++] = i;
            }
        }
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget( cmndTargetPrev );
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            ml->index = townList[ml->select];
            proccess++;
        }
        m.emode = 256;
        strh = gtTownMenuHelp[townList[ml->select]];
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate( strh, 0 );
        m.str[2] = ccKanjiStrSeparate( strh, 1 );
        m.str[3] = ccKanjiStrSeparate( strh, 2 );
        ccMsg->DispMsg( &m, 0 );
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->page = ml->select;
        ml->select = 0;
        ExtractKanji( dialogDefault );
        strcpy( str, gtMenuInfo );
        strcat( str, ccKanjiStrSeparate( gtTownMenuStr, ml->index ) );
        strcat( str, "." );
        ccOpenHelp( str, 0 );
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        proccess++;
        break;
    case 5:
        Select( 0, 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            menuStatus = 3;
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            if ( ml->select == 1 )
            {
                menuStatus = 3;
                proccess++;
            }
            else
            {
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
                bgStatus = 3;
                menuStatus = 3;
                waitCount = 0;
                proccess = 10;
            }
        }
        break;
    case 6:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            ml->select = ml->page;
            menuWindow->InitCursol( 1 );
            menuWindowPr->InitCursol( 1 );
            proccess = 0;
        }
        break;
    case 7:
    case 8:
    case 9:
        break;
    case 10:
        waitCount++;
        for ( i = 0; i < 3; i++ )
        {
            if ( waitCount == i * 30 + 5 )
            {
                spc = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( spc )
                {
                    spc->TransferOut();
                }
            }
        }
        if ( waitCount++ > 210 )
        {
            ccSpcManager.DeleteNoPartyMember();
            game->ChangeArea( 0, ml->index );
        }
        break;
    }
}

/*
================
ccMenuCtrl::GtTownMenuDisp
================
*/
void ccMenuCtrl::GtTownMenuDisp()
{
    int i;
    int j;
    int ty;
    short townList[5];

    ty = 0;
    for ( i = 0; i < 5; i++ )
    {
        if ( ( saveData->townMoveFlag & ( 1 << i ) ) && i != game->town )
        {
            townList[ty++] = i;
        }
    }
    for ( i = 0; i < ty; i++ )
    {
        for ( j = 0; j < 160; j++ )
        {
            if ( ccCheckGateMark( saveData, townList[i], j ) != 0 )
            {
                menuWindowPr->SetType( 1 );
                SetSpriteColor( menuWindowPr, 7 );
                menuWindowPr->SetAlpha( alpha );
                menuWindowPr->SetPos( 53.0f, i * 20 + 112 );
                menuWindowPr->MakePacket( 28, 1 );
                break;
            }
        }
    }
}

/*
================
ccHackMenu::ccHackMenu
================
*/
ccHackMenu::ccHackMenu( ccStream *c )
{
    int i;
    ccObj *obj;
    EVENTAREA_INFO *info;
    int s;

    crystal = 0;
    frame = 0;
    complete = 0;
    fontStatus = 0;
    fontAlpha = 0;
    select = 0;
    selectOld = 0;
    selectCnt = 0;
    info = worldman->GetEventAreaInfo();
    for ( i = 0; i < 4; i++ )
    {
        setNum[i] = 0;
    }
    ccs = c;
    layer = new ccLayer( 127, 0 );
    maskLayer = new ccLayer( 128, 0 );
    camAnm = new ccAnm;
    camAnm->SetAnm( ccs, "ANM_xdhcamer", 0 );
    camAnm->Animate();
    backAnm = new ccAnm;
    backAnm->SetAnm( ccs, "ANM_xdhback0", 0 );
    backAnm->Animate();
    backAnm->SetFogSw( 0 );
    crystalAnm = new ccAnm;
    crystalAnm->SetAnm( ccs, "ANM_xdhcrys0", 0 );
    crystalAnm->Animate();
    crystalAnm->SetFogSw( 0 );
    ccSubstSearchResult resultOn( 64 );
    crystalAnm->GetSubstAdrs( "OBJ_xdhon*", &resultOn );
    for ( i = 0; i < 32; i++ )
    {
        ( (ccObj *)resultOn.tbl[i].adrs )->dispSW = 0;
    }
    for ( s = 0; s < 4; s++ )
    {
        for ( i = 0; i < 4; i++ )
        {
            if ( i >= info->protect[s * 2 + 1] )
            {
                obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOff[s * 4 + i] );
                obj->dispSW = 0;
            }
        }
    }
    obj = (ccObj *)crystalAnm->GetSubst( "OBJ_xdhroll" );
    sceVu0CopyMatrix( mat, obj->matrix );
    frameAnm = new ccAnm;
    frameAnm->SetAnm( ccs, "ANM_xdhfram0", 0 );
    frameAnm->Animate();
    frameAnm->SetFogSw( 0 );
    compAnm = new ccAnm;
    compAnm->SetAnm( ccs, "ANM_xdhcomp0", 0 );
    compAnm->Animate();
    compAnm->SetFogSw( 0 );
    hackMask = new ccSprite;
    hackMask->SetPrim( 4, 0 );
    hackMask->SetBlend( 1 );
    hackMask->SetTex( "xdhhack", "TEX_xdhroma1", 1 );
    hackMask->SetLayer( maskLayer );
    ccSetIconUV( hackMask, 0, 0 );
    hackMask->SetSrcSize( 56, 48 );
    hackMask->SetDrawSize( 56.0f, 50.0f );
}

/*
================
ccHackMenu::Draw
================
*/
#ifdef NON_MATCHING // 00565510 Draw__10ccHackMenuFv OPEN: 41 of 624 words, register/schedule: the crystal count, item count and button registers, and two argument loads in another order; lines: same statements
void ccHackMenu::Draw()
{
    EVENTAREA_INFO *info;                    // s0
    int anm;                                 // v0
    float p2;                                // sp+224
    ccObj *obj;                              // s1
    float m[4][4];                           // sp+144
    int s;                                   // s1
    int ix;                                  // v1
    int c;                                   // s5
    int l;                                   // s1
    int i;                                   // s2
    int num0;                                // v0
    int num1;                                // s3
    int req;                                 // a0
    char str[4];                             // sp+220
    int sn;                                  // v0
    int alpha;                               // a1
    int sc;                                  // v0
    int n;                                   // s1

    info = worldman->GetEventAreaInfo();
    ( ccLayer::active = layer )->view->SetView( *camAnm->cam, 0 );
    anm = backAnm->AnimateForward();
    backAnm->Draw();
    if ( anm )
    {
        backAnm->SetAnm( ccs, "ANM_xdhback1", 0 );
        backAnm->SetFogSw( 0 );
    }
    if ( crystal )
    {
        crystalAnm->Animate();
        p2 = -PI / 2;
        p2 = p2 * select + selectCnt * p2 / 10.0f;
        if ( p2 > PI )
        {
            p2 = p2 - PI - PI;
        }
        else if ( p2 < -PI )
        {
            p2 = PI + ( PI + p2 );
        }
        obj = (ccObj *)crystalAnm->GetSubst( "OBJ_xdhroll" );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrixZ( m, m, p2 );
        sceVu0MulMatrix( obj->matrix, mat, m );
        obj->matCalcSW = 1;
        for ( s = 0; s < 4; s++ )
        {
            for ( int i = 0; i < 4; i++ )
            {
                ix = i + s * 4;
                if ( i >= info->protect[s * 2 + 1] )
                {
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOff[ix] );
                    obj->dispSW = 0;
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOn[ix] );
                    obj->dispSW = 0;
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOnF[ix] );
                    obj->dispSW = 0;
                }
                else if ( i < setNum[s] )
                {
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOff[ix] );
                    obj->dispSW = 0;
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOn[ix] );
                    obj->dispSW = 3;
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOnF[ix] );
                    obj->dispSW = 3;
                }
                else
                {
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOff[ix] );
                    obj->dispSW = 3;
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOn[ix] );
                    obj->dispSW = 0;
                    obj = (ccObj *)crystalAnm->GetSubst( hackCrystalOnF[ix] );
                    obj->dispSW = 0;
                }
            }
        }
        crystalAnm->Draw();
    }
    if ( frame )
    {
        frameAnm->Animate();
        frameAnm->Draw();
    }
    if ( complete )
    {
        compAnm->Animate();
        compAnm->Draw();
    }
    switch ( fontStatus )
    {
    case 0:
        fontAlpha = 0;
        break;
    case 1:
        fontAlpha += 16;
        if ( fontAlpha >= 128 )
        {
            fontAlpha = 128;
            fontStatus = 2;
        }
        break;
    case 2:
        fontAlpha = 128;
        break;
    case 3:
        fontAlpha -= 6;
        if ( fontAlpha <= 0 )
        {
            fontAlpha = 0;
            fontStatus = 0;
        }
        break;
    }
    if ( fontAlpha )
    {
        font->SetType( 2 );
        for ( c = 0; c < 2; c++ )
        {
            for ( l = 0; l < 13; l++ )
            {
                i = c * 13 + l;
                num0 = saveData->GetItemNum( 0, 15, i );
                num1 = num0;
                req = 0;
                if ( info->protect[1] && info->protect[0] == i )
                {
                    req = info->protect[1];
                    num1 = num0 - setNum[0];
                }
                else if ( info->protect[3] && info->protect[2] == i )
                {
                    req = info->protect[3];
                    num1 = num0 - setNum[1];
                }
                else if ( info->protect[5] && info->protect[4] == i )
                {
                    req = info->protect[5];
                    num1 = num0 - setNum[2];
                }
                else if ( info->protect[7] && info->protect[6] == i )
                {
                    req = info->protect[7];
                    num1 = num0 - setNum[3];
                }
                if ( req )
                {
                    if ( req <= num0 )
                    {
                        SetFontColor( font, 22 );
                    }
                    else
                    {
                        SetFontColor( font, 18 );
                    }
                }
                else
                {
                    SetFontColor( font, 17 );
                }
                font->SetAlpha( fontAlpha );
                font->SetPos( 365.0f + 61.0f * c, 58.0f + 21.4f * l );
                str[0] = c * 13 + 'A' + l;
                str[1] = ' ';
                str[2] = 0;
                font->MakePacketStr( str, 0 );
                font->MakeNum( 0, 2, num1 );
            }
        }
        sn = select;
        alpha = fontAlpha - ( fontAlpha >> 3 );
        if ( selectCnt )
        {
            req = selectCnt;
            if ( req < 0 )
            {
                req = -req;
            }
            if ( req < 5 )
            {
                alpha = alpha * ( 5 - req ) / 5;
            }
            else
            {
                alpha = alpha * ( req - 5 ) / 5;
                sn = selectOld;
            }
        }
        SetSpriteColor( hackMask, 7 );
        hackMask->SetAlpha( alpha );
        sc = info->protect[sn * 2 + 1];
        if ( sc > 0 )
        {
            n = sc - setNum[sn];
            hackMask->SetPos( 180.0f, 272.0f );
            hackMask->MakePacket( n / 10 + 26, 1 );
            hackMask->MakePacket( n % 10 + 26, 1 );
            hackMask->SetPos( 116.0f, 272.0f );
            hackMask->MakePacket( info->protect[sn * 2], 1 );
        }
        hackMask->SendPacket();
    }
}
#endif

/*
================
ccHackMenu::Select
================
*/
int ccHackMenu::Select()
{
    int ret;
    EVENTAREA_INFO *info;
    int num0;
    int num1;

    ret = 0;
    if ( !eventMng->CheckOperate( 15, 0 ) )
    {
        return 0;
    }
    info = worldman->GetEventAreaInfo();
    if ( selectCnt == 0 )
    {
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( info->protect[1] == setNum[0] && info->protect[3] == setNum[1]
                 && info->protect[5] == setNum[2]
                 && info->protect[7] == setNum[3] )
            {
                ret = saveData->assignPADok;
                ccSeOn( 222 );
            }
            else
            {
                ccSeOn( 220 );
            }
        }
        else if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ret = saveData->assignPADcancel;
        }
        else if ( ccSys->pad[0].repeat & PAD_LEFT )
        {
            ccSeOn( 221 );
            selectOld = select;
            select++;
            if ( select > 3 )
            {
                select = 0;
            }
            selectCnt = -10;
        }
        else if ( ccSys->pad[0].repeat & PAD_RIGHT )
        {
            ccSeOn( 221 );
            selectOld = select;
            select--;
            if ( select < 0 )
            {
                select = 3;
            }
            selectCnt = 10;
        }
        else if ( ccSys->pad[0].repeat & PAD_UP )
        {
            num0 = saveData->GetItemNum( 0, 15, info->protect[select * 2] );
            if ( num0 - setNum[select] > 0 )
            {
                setNum[select]++;
                if ( setNum[select] > info->protect[select * 2 + 1] )
                {
                    setNum[select] = info->protect[select * 2 + 1];
                    ccSeOn( 220 );
                }
                else
                {
                    ccSeOn( 219 );
                }
            }
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            setNum[select]--;
            if ( setNum[select] < 0 )
            {
                setNum[select] = 0;
                ccSeOn( 220 );
            }
            else
            {
                ccSeOn( 219 );
            }
        }
    }
    else if ( selectCnt > 0 )
    {
        selectCnt--;
    }
    else
    {
        selectCnt++;
    }
    return ret;
}

/*
================
ccThGtHackMenu
================
*/
static void ccThGtHackMenu( ccTscb *tscb )
{
    tscb->mask |= 2;
    tscb->SetName( "GATE HACK" );
    ccLoadFLAddOne( &flGtHackMenu );
    tscb->param[0] = 0;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

// invented name: the hack screen's sprites, animations and layers
inline ccHackMenu::~ccHackMenu()
{
    delete hackMask;
    delete compAnm;
    delete frameAnm;
    delete crystalAnm;
    delete backAnm;
    delete camAnm;
    delete maskLayer;
    delete layer;
}

/*
================
ccMenuCtrl::GtHackMenu
================
*/
void ccMenuCtrl::GtHackMenu()
{
    int i;
    EVENTAREA_INFO *info;
    int bgcol;
    ccStream *ccs;
    ccHackMenu *hm;
    int d;
    int r;
    switch ( proccess )
    {
    case 0:
        menuStatus = 3;
        exceptionDisp = 0;
        waitCount = 30;
        temp[4] = 0;
        proccess++;
        ccSndGateHack( 0 );
        break;
    case 1:
        waitCount++;
        if ( waitCount < 25 )
        {
            ccDispHelp( ccKanjiStrSeparate( gtHackInfo, 0 ),
                        ccKanjiStrSeparate( gtHackInfo, 1 ) );
        }
        else if ( waitCount > 30 )
        {
            waitCount = 0;
            menuFade->EntryFlash2( 2, 8, 0x1c4040ff, 0.0f, 0.0f, 512.0f,
                                   448.0f );
            ccSeOn( 20 );
            temp[4]++;
        }
        if ( temp[4] > 3 )
        {
            bgStatus = 3;
            proccess++;
        }
        break;
    case 2:
        info = worldman->GetEventAreaInfo();
        tscb = ccStartThread( (void (*)( void * ))ccThGtHackMenu, 34, 2048 );
        ccStartHackView( tscb );
        fade = -1;
        waitCount = 0;
        while ( 1 )
        {
            if ( waitCount > 25 && waitCount < 60 && waitCount % 6 == 0 )
            {
                r = rand() % 4 + 3;
                menuNoiz->SetNoiz( r, r, r );
            }
            if ( waitCount == 45 )
            {
                fade = menuFade->EntryFade( 20, 0, 0x80000000, 0.0f, 0.0f,
                                            512.0f, 448.0f );
            }
            if ( fade >= 0 && !menuFade->CheckFade( fade ) )
            {
                break;
            }
            waitCount++;
            Disp();
            ccBreathThread( 1 );
        }
        ccChat->CloseChat();
        menuNoiz->SetNoiz( 0, 0, 0 );
        StillOff();
        bgcol = ccSys->bgColor;
        ccSetBGColor( ccSys, 0 );
        ccBreathThread( 2 );
        menuFade->DeleteFade( fade );
        while ( 1 )
        {
            if ( !tscb->param[0] )
            {
                ccDeleteThread( tscb );
                break;
            }
            ccBreathThread( 1 );
        }
        menuFade->EntryFlash( 10, 0x50e0c000, 0.0f, 0.0f, 512.0f, 448.0f );
        ccs = ccStream::GetCCSAdrs( "xdhhack" );
        hm = new ccHackMenu( ccs );
        for ( i = 0; i < 55; i++ )
        {
            hm->Draw();
            Disp();
            ccBreathThread( 1 );
        }
        menuFade->EntryFlash( 10, 0x50e0c000, 0.0f, 0.0f, 512.0f, 448.0f );
        hm->crystal = 1;
        for ( i = 0; i < 60; i++ )
        {
            hm->Draw();
            Disp();
            ccBreathThread( 1 );
        }
        menuFade->EntryFlash( 10, 0x50e0c000, 0.0f, 0.0f, 512.0f, 448.0f );
        hm->frame = 1;
        hm->fontStatus = 1;
        menuStatus = 1;
        exceptionDisp = 1;
        while ( 1 )
        {
            d = hm->Select();
            if ( d )
            {
                break;
            }
            hm->Draw();
            Disp();
            ccBreathThread( 1 );
        }
        if ( d != saveData->assignPADcancel )
        {
            hm->complete = 1;
            for ( i = 0; i < 90; i++ )
            {
                hm->Draw();
                Disp();
                ccBreathThread( 1 );
            }
        }
        fade = menuFade->EntryFade( 20, 0, 0x80000000, 0.0f, 0.0f, 512.0f,
                                    448.0f );
        menuStatus = 3;
        hm->frame = 1;
        hm->frameAnm->SetAnm( hm->ccs, "ANM_xdhfram1", 0 );
        hm->frameAnm->SetFogSw( 0 );
        hm->fontStatus = 3;
        while ( 1 )
        {
            if ( !menuFade->CheckFade( fade ) )
            {
                break;
            }
            hm->Draw();
            Disp();
            ccBreathThread( 1 );
        }
        ccBreathThread( 2 );
        menuFade->DeleteFade( fade );
        delete hm;
        ccBreathThread( 2 );
        ccFileListDeleteOne( &flGtHackMenu );
        if ( d == saveData->assignPADcancel )
        {
            ccSndGateHack( 1 );
            ccSetBGColor( ccSys, bgcol & 0xffffff );
            fade = menuFade->EntryFade( 20, 0x80000000, 0, 0.0f, 0.0f, 512.0f,
                                        448.0f );
            ccWakeAllThread();
            waitCount = 0;
            while ( 1 )
            {
                if ( waitCount % 6 == 0 )
                {
                    r = rand() % 4 + 3;
                    menuNoiz->SetNoiz( r, r, r );
                }
                if ( waitCount >= 40 )
                {
                    break;
                }
                waitCount++;
                Disp();
                ccBreathThread( 1 );
            }
            menuNoiz->SetNoiz( 0, 0, 0 );
            menuFade->DeleteFade( fade );
            ccSndGateHack( 2 );
            Disp();
            ccBreathThread( 1 );
            Disp();
            ccBreathThread( 1 );
            CloseMenu();
        }
        else
        {
            if ( info->protect[1] )
            {
                saveData->DelItem( 0, 15, info->protect[0], info->protect[1] );
            }
            if ( info->protect[3] )
            {
                saveData->DelItem( 0, 15, info->protect[2], info->protect[3] );
            }
            if ( info->protect[5] )
            {
                saveData->DelItem( 0, 15, info->protect[4], info->protect[5] );
            }
            if ( info->protect[7] )
            {
                saveData->DelItem( 0, 15, info->protect[6], info->protect[7] );
            }
            ccSetProtectArea( saveData, info->code );
            ccSpcManager.DeleteNoPartyMember();
            ccSetGtHackSetup( game );
            ccSetGtHack();
            ccSndGateHack( 2 );
            ccCountArea( saveData );
            worldman->SetGenerateCode( temp[0], temp[1], temp[2] );
        }
        break;
    }
}

/*
================
ccMenuCtrl::GtHackMenuDisp
================
*/
void ccMenuCtrl::GtHackMenuDisp()
{
    float y;
    float x;

    menuKanji->kt = 0;
    menuKanji->Extract( gtHackStr );
    menuKanji->SetClm( 12, 0, 0, 1 );
    SetSpriteColor( menuKanji, 7 );
    menuKanji->SetAlpha( alpha );
    menuKanji->SetPos( 68.0f, 402.0f );
    menuKanji->MakePacket( 0, 1 );
    menuKanji->SetPos( 180.0f, 402.0f );
    menuKanji->MakePacket( 1, 1 );
    menuKanji->SetPos( 314.0f, 402.0f );
    menuKanji->MakePacket( 2, 1 );
    menuKanji->SetPos( 418.0f, 402.0f );
    menuKanji->MakePacket( 3, 1 );
    menuWindow->SetType( 2 );
    SetSpriteColor( menuWindow, 18 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 32.0f, 404.0f );
    menuWindow->MakePacket( 20, 1 );
    menuWindow->SetPos( 50.0f, 404.0f );
    menuWindow->MakePacket( 22, 1 );
    menuWindow->SetPos( 153.0f, 395.0f );
    menuWindow->MakePacket( 21, 1 );
    menuWindow->SetPos( 153.0f, 413.0f );
    menuWindow->MakePacket( 23, 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 144.0f, 404.0f );
    menuWindow->MakePacket( 20, 1 );
    menuWindow->SetPos( 162.0f, 404.0f );
    menuWindow->MakePacket( 22, 1 );
    menuWindow->SetPos( 41.0f, 395.0f );
    menuWindow->MakePacket( 21, 1 );
    menuWindow->SetPos( 41.0f, 413.0f );
    menuWindow->MakePacket( 23, 1 );
    menuWindow->SetPos( 296.0f, 402.0f );
    menuWindow->MakePacket( 19, 1 );
    menuWindow->SetPos( 400.0f, 402.0f );
    menuWindow->MakePacket( 16, 1 );
}

/*
================
ccMenuCtrl::PersonalMenuT
================
*/
void ccMenuCtrl::PersonalMenuT()
{
    ccEvMsgData *em;
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 2 );
    switch ( proccess )
    {
    case 0:
        ExtractChoices();
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        menuStatus = 0;
        ccOpenTalk( &em[12], em[12].name, 2, 12 );
        proccess++;
        break;
    case 1:
        if ( ccSys->pad[0].push & saveData->assignPADpersonal )
        {
            ccSeOn( 16 );
            bgStatus = 1;
            menuStatus = 1;
            if ( still == 0 )
            {
                ccSleepAllThread();
                StillOn();
            }
            reverseHead = 191;
            ccEvVoiceStop();
            ccChangeTalk( &em[13], em[13].name, 2, 13 );
            proccess++;
        }
        break;
    case 2:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 6 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                ccMsg->Close();
                ChangeMenu();
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::PartyMenuT
================
*/
void ccMenuCtrl::PartyMenuT()
{
    ccEvMsgData *em;
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 2 );
    switch ( proccess )
    {
    case 0:
        ExtractChoices();
        reverseHead = 6;
        ccOpenTalk( &em[14], em[14].name, 2, 14 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 10 )
        {
            proccess++;
        }
        break;
    case 2:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                ccMsg->Close();
                ChangeMenu();
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::PartyInMenuT
================
*/
void ccMenuCtrl::PartyInMenuT()
{
    char str[145];
    ccEvMsgData *em;
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 2 );
    switch ( proccess )
    {
    case 0:
        ml->x = 9;
        ml->my = 1;
        ml->y = ml->my;
        ml->dy = 0;
        ml->index = 0;
        ml->select = ml->index;
        ml->disp = 7;
        menuStatus = 1;
        exceptionDisp = 1;
        waitCount = 0;
        faceNum = 2;
        ccOpenTalk( &em[15], em[15].name, 2, 15 );
        proccess++;
        break;
    case 1:
        if ( ccMsg->Check( 1 ) )
        {
            if ( waitCount++ > 1 )
            {
                ccChangeLine( em, waitCount + 15 );
                proccess++;
            }
            else
            {
                ccChangeLine( em, waitCount + 15 );
            }
        }
        break;
    case 2:
        SelectScr( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccEvVoiceStop();
            ccMsg->Close();
            ccSeOn( 18 );
            menuStatus = 3;
            panelStatus = 3;
            ml->index = ml->select;
            proccess++;
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        reverseHead = 2;
        ExtractKanji( dialogDefault );
        strcpy( str, ccKanjiStrSeparate( partyInMenuInfo[0], 0 ) );
        strcat( str, ccGetSpcData( saveData, faceNum )->base.name );
        strcat( str, ccKanjiStrSeparate( partyInMenuInfo[0], 1 ) );
        ccOpenHelp( str, 0 );
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        proccess++;
        break;
    case 5:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 1 )
            {
                ccSeOn( 20 );
            }
            else
            {
                ccMsg->Close();
                ccSeOn( 18 );
                menuStatus = 3;
                proccess = 10;
            }
        }
        break;
    case 10:
        if ( menuStatus == 0 )
        {
            ml->x = 9;
            ccOpenHelp( ccKanjiStrSeparate( partyInMenuInfo[1], 0 ),
                        ccKanjiStrSeparate( partyInMenuInfo[1], 1 ) );
            waitCount = 0;
            tscb = ccStartThread( (void (*)( void * ))ccThPartyAdd, 34, 4096 );
            if ( tscb )
            {
                tscb->param[0] = 1;
                tscb->SetParam( 1, faceNum );
            }
            proccess++;
        }
        break;
    case 11:
        if ( tscb )
        {
            if ( tscb->param[0] == 0 )
            {
                ccDeleteThread( tscb );
                SetMenuFace( faceNum );
                proccess++;
            }
            if ( waitCount < 30 )
            {
                waitCount++;
            }
        }
        else
        {
            ccMsg->Close();
            CloseMenu();
        }
        break;
    case 12:
        if ( waitCount == 30 )
        {
            ccMsg->Close();
        }
        else if ( waitCount > 40 )
        {
            ccOpenTalk( &em[19], em[19].name, 2, 19 );
            proccess++;
        }
        waitCount++;
        break;
    case 13:
        if ( ccMsg->Check( 1 ) )
        {
            bgStatus = 3;
            if ( still == 1 )
            {
                ccWakeAllThread();
                Disp();
                ccBreathThread( 1 );
                StillOff();
            }
            waitCount = 0;
            proccess++;
        }
        break;
    case 14:
        if ( waitCount++ > 6 )
        {
            waitCount = 0;
            panelStatus = 1;
            proccess++;
        }
        break;
    case 15:
        if ( waitCount++ > 60 )
        {
            waitCount = 0;
            panelStatus = 3;
            proccess++;
        }
        break;
    case 16:
        if ( waitCount++ > 6 )
        {
            CloseMenu();
        }
        break;
    }
}

/*
================
ccMenuCtrl::GateMenuT
================
*/
void ccMenuCtrl::GateMenuT()
{
    ccChar *cmnd;
    ccEvMsgData *em;
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 2 );
    switch ( proccess )
    {
    case 0:
        cmnd = ccCheckTargetTypeId( 0x2000, 16 );
        if ( !cmnd )
        {
            CloseMenu();
        }
        else
        {
            cmndTargetFix = 1;
            ccChangeCmndTarget( cmnd );
            menuStatus = 0;
            ccOpenTalk( &em[30], em[30].name, 2, 30 );
            proccess++;
        }
        break;
    case 1:
        if ( ccMsg->Check( 1 ) )
        {
            ccChangeTalk( &em[31], em[31].name, 2, 31 );
            proccess++;
        }
        break;
    case 2:
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccEvVoiceStop();
            ccSeOn( 16 );
            cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
            menuFade->EntryFlash( 8, 0x3040c0c0, 0.0f, 0.0f, 512.0f,
                                  448.0f );
            menuStatus = 1;
            ExtractChoices();
            reverseHead |= 0x1d;
            targetForbid = 0;
            ccChangeTalk( &em[32], em[32].name, 2, 32 );
            proccess++;
        }
        break;
    case 3:
        if ( ccMsg->Check( 1 ) )
        {
            ccChangeTalk( &em[33], em[33].name, 2, 33 );
            proccess++;
        }
        break;
    case 4:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 1 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                ccChangeCmndTarget( 0 );
                if ( still == 0 )
                {
                    ccSleepAllThread();
                    StillOn();
                }
                ccMsg->Close();
                ChangeMenu();
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::GtNewMenuT
================
*/
void ccMenuCtrl::GtNewMenuT()
{
    ccMenuList *ml;
    ccEvMsgData *em;
    int i;
    ccSpcChar *spc;

    ml = &menuList[menu];
    if ( saveData->parodyFlag )
    {
        em = evMsgTblM1p[2];
    }
    else
    {
        em = evMsgTblM1[2];
    }
    switch ( proccess )
    {
    case 0:
        ml->disp = 4;
        exceptionDisp = 0;
        menuStatus = 0;
        bgStatus = 1;
        temp[0] = 0;
        temp[1] = 0;
        temp[2] = 0;
        temp[3] = 0;
        temp[4] = 0;
        temp[5] = 0;
        menuStatus = 1;
        exceptionDisp = 1;
        ml->select = 0;
        ml->index = 0;
        ml->y = 8;
        ml->dy = temp[3];
        ml->my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) )
            {
                if ( !worldman->GetWordParamPart( i ) )
                {
                    if ( worldman->GetWordParamPtr( i ) )
                    {
                        ml->my++;
                    }
                }
            }
        }
        reverseHead = 254;
        waitCount = 0;
        ccOpenHelp( ccKanjiStrSeparate( em[35].str, 0 ),
                    ccKanjiStrSeparate( em[35].str, 1 ),
                    ccKanjiStrSeparate( em[35].str, 2 ) );
        ccSetHelpPos( ccMsg, 39.0f, 444.0f );
        ccEvVoiceRequest( 2, 35 );
        proccess++;
        break;
    case 1:
        if ( ccMsg->Check( 0 ) )
        {
            if ( waitCount++ > 3 )
            {
                proccess++;
            }
            else
            {
                em += waitCount + 35;
                ccChangeHelp( ccKanjiStrSeparate( em->str, 0 ),
                              ccKanjiStrSeparate( em->str, 1 ),
                              ccKanjiStrSeparate( em->str, 2 ) );
                ccSetHelpPos( ccMsg, 39.0f, 444.0f );
                ccEvVoiceRequest( 2, waitCount + 35 );
            }
        }
        break;
    case 2:
        ccChangeHelp( ccKanjiStrSeparate( em[40].str, 0 ),
                      ccKanjiStrSeparate( em[40].str, 1 ),
                      ccKanjiStrSeparate( em[40].str, 2 ) );
        ccSetHelpPos( ccMsg, 39.0f, 444.0f );
        ccEvVoiceRequest( 2, 40 );
        ml->my = 0;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) )
            {
                if ( ml->index == worldman->GetWordParamPart( i ) )
                {
                    if ( worldman->GetWordParamPtr( i ) )
                    {
                        if ( temp[ml->index] == i )
                        {
                            ml->select = ml->my;
                        }
                        ml->my++;
                    }
                }
            }
        }
        proccess++;
        break;
    case 3:
        SelectScr( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                int my = 0;

                for ( i = 0; i < 480; i++ )
                {
                    if ( ccCheckWord( saveData, i ) )
                    {
                        if ( ml->index == worldman->GetWordParamPart( i ) )
                        {
                            if ( worldman->GetWordParamPtr( i ) )
                            {
                                if ( my == ml->select )
                                {
                                    temp[ml->index] = i;
                                    temp[ml->index + 3] = ml->dy;
                                    break;
                                }
                                my++;
                            }
                        }
                    }
                }
                proccess++;
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        if ( ml->dy == 0 )
        {
            reverseHead = 254;
        }
        else
        {
            reverseHead = 255;
        }
        break;
    case 4:
        ccChangeHelp( ccKanjiStrSeparate( em[41].str, 0 ),
                      ccKanjiStrSeparate( em[41].str, 1 ),
                      ccKanjiStrSeparate( em[41].str, 2 ) );
        ccSetHelpPos( ccMsg, 39.0f, 444.0f );
        ccEvVoiceRequest( 2, 41 );
        exceptionDisp = 2;
        ml->index = 1;
        ml->y = 8;
        ml->dy = temp[4];
        ml->my = 0;
        ml->select = 0;
        reverseHead = 254;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) )
            {
                if ( ml->index == worldman->GetWordParamPart( i ) )
                {
                    if ( worldman->GetWordParamPtr( i ) )
                    {
                        if ( temp[ml->index] == i )
                        {
                            ml->select = ml->my;
                        }
                        ml->my++;
                    }
                }
            }
        }
        proccess++;
        break;
    case 5:
        SelectScr( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                int my = 0;

                for ( i = 0; i < 480; i++ )
                {
                    if ( ccCheckWord( saveData, i ) )
                    {
                        if ( ml->index == worldman->GetWordParamPart( i ) )
                        {
                            if ( worldman->GetWordParamPtr( i ) )
                            {
                                if ( my == ml->select )
                                {
                                    temp[ml->index] = i;
                                    temp[ml->index + 3] = ml->dy;
                                    break;
                                }
                                my++;
                            }
                        }
                    }
                }
                proccess++;
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        if ( ml->dy == 0 )
        {
            reverseHead = 254;
        }
        else
        {
            reverseHead = 255;
        }
        break;
    case 6:
        ccChangeHelp( ccKanjiStrSeparate( em[42].str, 0 ),
                      ccKanjiStrSeparate( em[42].str, 1 ),
                      ccKanjiStrSeparate( em[42].str, 2 ) );
        ccSetHelpPos( ccMsg, 39.0f, 444.0f );
        ccEvVoiceRequest( 2, 42 );
        exceptionDisp = 3;
        ml->index = 2;
        ml->y = 8;
        ml->dy = temp[5];
        ml->my = 0;
        ml->select = 0;
        reverseHead = 254;
        for ( i = 0; i < 480; i++ )
        {
            if ( ccCheckWord( saveData, i ) )
            {
                if ( ml->index == worldman->GetWordParamPart( i ) )
                {
                    if ( worldman->GetWordParamPtr( i ) )
                    {
                        if ( temp[ml->index] == i )
                        {
                            ml->select = ml->my;
                        }
                        ml->my++;
                    }
                }
            }
        }
        proccess++;
        break;
    case 7:
        SelectScr( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                int my = 0;

                for ( i = 0; i < 480; i++ )
                {
                    if ( ccCheckWord( saveData, i ) )
                    {
                        if ( ml->index == worldman->GetWordParamPart( i ) )
                        {
                            if ( worldman->GetWordParamPtr( i ) )
                            {
                                if ( my == ml->select )
                                {
                                    temp[ml->index] = i;
                                    temp[ml->index + 3] = ml->dy;
                                    break;
                                }
                                my++;
                            }
                        }
                    }
                }
                proccess++;
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        if ( ml->dy == 0 )
        {
            reverseHead = 254;
        }
        else
        {
            reverseHead = 255;
        }
        break;
    case 8:
        exceptionDisp = 4;
        ml->y = 2;
        ml->select = 0;
        reverseHead = 2;
        worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
        waitCount = 0;
        ccChangeHelp( ccKanjiStrSeparate( em[43].str, 0 ),
                      ccKanjiStrSeparate( em[43].str, 1 ),
                      ccKanjiStrSeparate( em[43].str, 2 ) );
        ccSetHelpPos( ccMsg, 39.0f, 444.0f );
        ccEvVoiceRequest( 2, 43 );
        proccess++;
        break;
    case 9:
        if ( ccMsg->Check( 0 ) )
        {
            if ( waitCount++ > 11 )
            {
                proccess++;
            }
            else
            {
                em += waitCount + 43;
                ccChangeHelp( ccKanjiStrSeparate( em->str, 0 ),
                              ccKanjiStrSeparate( em->str, 1 ),
                              ccKanjiStrSeparate( em->str, 2 ) );
                ccSetHelpPos( ccMsg, 39.0f, 444.0f );
                ccEvVoiceRequest( 2, waitCount + 43 );
            }
        }
        break;
    case 10:
        ccChangeHelp( ccKanjiStrSeparate( em[56].str, 0 ),
                      ccKanjiStrSeparate( em[56].str, 1 ),
                      ccKanjiStrSeparate( em[56].str, 2 ) );
        ccSetHelpPos( ccMsg, 39.0f, 444.0f );
        ccEvVoiceRequest( 2, 56 );
        waitCount = 0;
        proccess++;
        break;
    case 11:
        if ( waitCount++ > 10 )
        {
            proccess++;
        }
        break;
    case 12:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                proccess++;
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    case 13:
        ccMsg->Close();
        worldman->SimGenerateCode( temp[0], temp[1], temp[2] );
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        StillOff();
        proccess++;
        break;
    case 14:
        waitCount++;
        for ( i = 0; i < 3; i++ )
        {
            if ( waitCount == i * 30 + 5 )
            {
                spc = (ccSpcChar *)ccPartyManager.memberChar[i];
                if ( spc )
                {
                    spc->TransferOut();
                }
            }
        }
        if ( waitCount++ > 210 )
        {
            CloseMenu();
            panelStatus = 3;
        }
        break;
    }
}

/*
================
ccMenuCtrl::PersonalMenuTS
================
*/
void ccMenuCtrl::PersonalMenuTS()
{
    ccEvMsgData *em;
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 3 );
    switch ( proccess )
    {
    case 0:
        ExtractChoices();
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        menuStatus = 0;
        reverseHead = 254;
        ccOpenTalk( &em[34], em[34].name, 3, 34 );
        proccess++;
        break;
    case 1:
        if ( ccSys->pad[0].push & saveData->assignPADpersonal )
        {
            ccSeOn( 16 );
            bgStatus = 1;
            menuStatus = 1;
            if ( still == 0 )
            {
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        Select( 0, 0, 0 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                ccMsg->Close();
                ChangeMenu();
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::SkillMenuT
================
*/
void ccMenuCtrl::SkillMenuT()
{
    int x;
    ccEvMsgData *em;
    short sl[20];
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 3 );
    switch ( proccess )
    {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget( 0 );
        exceptionDisp = 1;
        ml->pageNum = 5;
        ml->select = 0;
        ml->page = 0;
        bgStatus = 1;
        ccOpenTalk( &em[35], em[35].name, 3, 35 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 10 )
        {
            proccess++;
        }
        break;
    case 2:
        x = ml->page;
        SelectScr( ml->pageNum, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        SetSkillList( 0, ml->page, sl, 1 );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->page == 2 && ml->select == 0 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                ccMsg->Close();
                ChangeMenu( 82 );
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    }
}

/*
================
ccMenuCtrl::TargetMenuT
================
*/
void ccMenuCtrl::TargetMenuT()
{
    ccMenuList *ml;
    ccEvMsgData *em;
    int i;
    char str[177];
    ccChar *cmndList[8];
    ccChar *cmnd;
    ccMenuList *mlPrev;

    ml = &menuList[menu];
    str[0] = 0;
    if ( saveData->parodyFlag )
    {
        em = evMsgTblM1p[3];
    }
    else
    {
        em = evMsgTblM1[3];
    }
    ml->y = 0;
    for ( i = 0; i < 3; i++ )
    {
        cmnd = ccGetPartyChar( i );
        if ( cmnd )
        {
            ccKanjiStrcat( str, cmnd->GetName(), 16 );
            cmndList[ml->y] = cmnd;
            ml->y++;
        }
    }
    menuKanji->Extract( str );
    switch ( proccess )
    {
    case 0:
        bgStatus = 3;
        ml->disp = 6;
        ml->select = 0;
        cmndTargetFix = 1;
        ccChangeCmndTarget( cmndList[ml->select] );
        targetForbid = 0;
        ccOpenTalk( &em[36], em[36].name, 3, 36 );
        menuWindow->InitCursol( 1 );
        menuWindowPr->InitCursol( 1 );
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 10 )
        {
            proccess++;
        }
        break;
    case 2:
        Select( 0, 0, 0 );
        cmndTargetFix = 1;
        ccChangeCmndTarget( cmndList[ml->select] );
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            ccEvVoiceStop();
            ccMsg->Close();
            proccess++;
        }
        break;
    case 3:
        ccSkillRequest( plw.pw, cmndTarget, 150 );
        CloseMenu();
        panelStatus = 3;
        break;
    }
}

/*
================
ccMenuCtrl::ChatMenuT
================
*/
void ccMenuCtrl::ChatMenuT()
{
    int x;
    ccChar *cmnd;
    ccEvMsgData *em;
    int i;
    ccMenuList *ml;

    ml = &menuList[menu];
    em = ccGetEvTable( 3 );
    switch ( proccess )
    {
    case 0:
        ccOpenTalk( &em[45], em[45].name, 3, 45 );
        proccess++;
        break;
    case 1:
        if ( ccSys->pad[0].push & saveData->assignPADchat )
        {
            ccEvVoiceStop();
            ccSeOn( 16 );
            if ( still == 0 )
            {
                ccSleepAllThread();
                StillOn();
            }
            cmndTargetFix = 1;
            targetForbid = 0;
            ccChangeCmndTarget( 0 );
            menuStatus = bgStatus = 1;
            ml->disp = 9;
            ml->select = 0;
            ml->page = 0;
            ml->pageNum = 3;
            ml->x = 12;
            ml->my = ml->y = 7;
            exceptionDisp = 2;
            reverseHead = 4093;
            ccChangeTalk( &em[46], em[46].name, 3, 46 );
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        if ( waitCount++ > 10 )
        {
            proccess = 20;
        }
        break;
    case 20:
        x = ml->page;
        SelectScr( 3, 0, 0 );
        if ( x != ml->page )
        {
            kanjiAlpha = -24;
        }
        switch ( ml->page )
        {
        case 0:
            reverseHead = 4093;
            ml->my = 7;
            break;
        case 1:
            reverseHead = 4095;
            ml->my = 4;
            if ( ml->select >= ml->my )
            {
                ml->select = ml->my - 1;
            }
            break;
        case 2:
            reverseHead = 4095;
            if ( ccPartyManager.num < 3 )
            {
                ml->my = 1;
            }
            else
            {
                ml->my = 2;
            }
            if ( ml->select >= ml->my )
            {
                ml->select = ml->my - 1;
            }
            break;
        }
        if ( ccSys->pad[0].push & saveData->assignPADok )
        {
            if ( ml->page == 0 && ml->select == 1 )
            {
                ccEvVoiceStop();
                ccSeOn( 18 );
                cmnd = ccGetPartyChar( 1 );
                ( (ccSpcChar *)cmnd )->ai->manualSW = 0;
                ccChat->OpenChat( plw.pw, ccKanjiStrSeparate( chatMenuStr,
                                                          ml->select ) );
                ccChangeCmndTarget( 0 );
                ccMsg->Close();
                menuStatus = 3;
                bgStatus = 3;
                panelStatus = 3;
                if ( still == 1 )
                {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread( 1 );
                    StillOff();
                }
                for ( i = 0; i < 4; i++ )
                {
                    Disp();
                    ccBreathThread( 1 );
                }
                ( (ccSpcChar *)cmnd )->RequestChatCmd( 5, plw.pw, 155 );
                waitCount = 0;
                proccess++;
            }
            else
            {
                ccSeOn( 20 );
            }
        }
        break;
    case 21:
        if ( waitCount++ > 10 )
        {
            cmnd = ccGetPartyChar( 1 );
            ( (ccSpcChar *)cmnd )->ManualModeAI( 1 );
            ( (ccSpcChar *)cmnd )->ai->SetRemoteCmd( 0 );
            CloseMenu();
            panelStatus = 3;
        }
        break;
    }
}

/*
================
ccMenuCtrl::ItemBoxMenuT
================
*/
void ccMenuCtrl::ItemBoxMenuT()
{
    ccEntryParam *ent;
    ccEvMsgData *em;

    switch ( proccess )
    {
    case 0:
        em = ccGetEvTable( 4 );
        if ( menu == 84 )
        {
            ccOpenTalk( &em[16], em[16].name, 4, 16 );
        }
        else
        {
            ccOpenTalk( &em[20], em[20].name, 4, 20 );
        }
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 8 )
        {
            if ( ccSys->pad[0].push & saveData->assignPADaction )
            {
                ccSeOn( 16 );
                ccEvVoiceStop();
                ccMsg->Close();
                cmndTargetFix = 1;
                itemNum = -1;
                trapNum = -1;
                if ( cmndTarget )
                {
                    cmndTarget->EntryAffect( plw.pw, 11, 0, 0, 0 );
                    ent = &( (ccEntryObj *)cmndTarget )->entParam;
                    itemNum = ent->param[1];
                }
                ccChangeCmndTarget( 0 );
                waitCount = 0;
                proccess++;
            }
        }
        break;
    case 2:
        if ( waitCount++ > 20 )
        {
            if ( still == 0 )
            {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 3:
        itemNum = AreaItem( itemNum, 0 );
        ccCountItemBox( saveData );
        ChangeMenu( 29 );
        break;
    }
}

/*
================
ccMenuCtrl::TransFieldMenu
================
*/
void ccMenuCtrl::TransFieldMenu()
{
    switch ( proccess )
    {
    case 0:
        menuStatus = 3;
        bgStatus = 3;
        if ( still == 1 )
        {
            ccWakeAllThread();
            Disp();
            ccBreathThread( 1 );
            StillOff();
        }
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if ( waitCount++ > 120 )
        {
            waitCount = 120;
            if ( !checkPartyAnnihilation() && !compulsionGameOver )
            {
                CloseMenu();
                worldman->GoField();
            }
        }
        break;
    }
}

/*
================
ccOpenGameOverMenu
================
*/
void ccOpenGameOverMenu()
{
    game->ChangeRequest( 1, 7 );
}

/*
================
ccMenuCtrl::AreaInfoMenu
================
*/
void ccMenuCtrl::AreaInfoMenu()
{
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 4;
        temp[0] = worldman->A;
        temp[1] = worldman->B;
        temp[2] = worldman->C;
        proccess++;
        break;
    case 1:
        if ( ccSys->pad[0].push & saveData->assignPADcancel )
        {
            ccSeOn( 19 );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccCheckMenuFaceName
================
*/
static char **ccCheckMenuFaceName( int num )
{
    if ( num == 0 && saveData->plcol == 0 )
    {
        num = 18;
    }
    return &menuFaceCcsList[num * 2];
}

/*
================
ccCheckMenuFaceNameParty
================
*/
static char **ccCheckMenuFaceNameParty( int num )
{
    int id;

    id = ccPartyManager.memberID[num];
    if ( id == -1 )
    {
        return 0;
    }
    return ccCheckMenuFaceName( id );
}

/*
================
ccGetParamColor
================
*/
int ccGetParamColor( int n0, int n1 )
{
    int col;

    if ( n0 > 990 )
    {
        n0 = 990;
    }
    if ( n1 > 990 )
    {
        n1 = 990;
    }
    if ( n0 > n1 )
    {
        col = 20;
    }
    else if ( n0 < n1 )
    {
        col = 23;
    }
    else
    {
        col = 7;
    }
    return col;
}

/*
================
ccGetNowMaxColor
================
*/
int ccGetNowMaxColor( int n, int m )
{
    int col;

    n = n * 100 / m;
    if ( n < 20 )
    {
        col = 2;
    }
    else if ( n < 40 )
    {
        col = 23;
    }
    else if ( n < 60 )
    {
        col = 6;
    }
    else
    {
        col = 22;
    }
    return col;
}

/*
================
ccThStrPartyDelete
================
*/
static void ccThStrPartyDelete( void *t )
{
    ccStrParty *wk;
    int i;

    wk = (ccStrParty *)t;
    for ( i = 0; i < 3; i++ )
    {
        delete wk->anm[i];
        delete wk->cmp[i];
    }
    delete wk;
}

// invented name: whether a layer is not waiting for its flip
static inline int ccLayerShown( ccLayer *l )
{
    if ( l->flipFlag > 0 )
    {
        return 0;
    }
    return 1;
}

/*
================
ccThStrParty
================
*/
static void ccThStrParty( ccTscb *tscb )
{
    int pn;
    ccObj *obj;
    int i;
    ccStream *ccs;
    ccChar *ch;
    int dn;
    ccStream *strmccs;
    int strFlag;
    ccStrParty *wk;

    wk = new ccStrParty;
    for ( int i = 0; i < 3; i++ )
    {
        wk->cmp[i] = 0;
        wk->anm[i] = 0;
    }
    tscb->mask |= 2;
    tscb->SetName( "STR PARTY" );
    tscb->func = ccThStrPartyDelete;
    tscb->tmng = wk;
    strFlag = tscb->GetParam( 1 );
    strmccs = (ccStream *)tscb->GetParam( 2 );
    while ( !( strmccs->state & 0x8 ) )
    {
        tscb->Breath( 1 );
    }
    dn = 0;
    for ( int i = 0; i < 3; i++ )
    {
        if ( strFlag & ( 1 << i ) )
        {
            ch = ccGetPartyChar( i );
            if ( ch )
            {
                ccs = ch->ccsc;
                wk->cmp[i] = new ccClump(
                    (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_trall", 0 ) );
                wk->anm[i] = new ccAnm;
                wk->anm[i]->ApplyClump( wk->cmp[i], ccs );
                wk->anm[i]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF(
                                        spcAnmTbl[ch->base->id], 0 ),
                                    0 );
                wk->anm[i]->Animate();
                wk->anm[i]->SetShadowSw( 0 );
                dn++;
            }
        }
    }
    while ( 1 )
    {
        tscb->Breath( 1 );
        if ( !strmccs->GetCCSAdrs( strmccs ) )
        {
            break;
        }
        if ( !( strmccs->state & 0x40 ) )
        {
            break;
        }
        if ( strmccs->defaultLayer )
        {
            if ( !ccLayerShown( strmccs->defaultLayer ) )
            {
                continue;
            }
            ccLayer::active = strmccs->defaultLayer;
        }
        switch ( tscb->GetParam( 0 ) )
        {
        case 0:
            break;
        case 1:
            ccDrawEnv::active = strmccs->drawEnv;
            pn = 0;
            for ( i = 0; i < 3; i++ )
            {
                if ( wk->anm[i] )
                {
                    obj = (ccObj *)strmccs->GetSubstAdrsF( spcDmyTbl[pn], 0 );
                    if ( obj )
                    {
                        sceVu0CopyMatrix( wk->anm[i]->matrix, obj->matrix );
                        wk->anm[i]->Animate();
                        wk->anm[i]->SetLWMatrix();
                        wk->anm[i]->Draw();
                    }
                    pn++;
                }
            }
            break;
        }
    }
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

// __sinit_menu.cpp: the compiler's static initializer for this unit's globals


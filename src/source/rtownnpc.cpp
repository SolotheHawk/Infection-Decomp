// rtownnpc.cpp -- the other characters who walk a root town, shop and chat

#include "source/rtownnpc.h"
#include "source/gamectrl.h"
#include "source/mother.h"
#include "source/book.h"
#include "source/entctrl.h"
#include "source/world_man.h"
#include "source/roottown.h"
#include "source/player.h"
#include "source/ccnavi.h"
#include "source/evmng.h"
#include "source/message.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/calc.h"
#include "source/filelib.h"
#include "source/common.h"
#include "source/menu.h"
#include "source/hit.h"
#include "system/system.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"
#include "system/libhit.h"
#include <math.h>
#include <string.h>

// invented name, as in pgbreed.cpp: retail evaluates the message before ccChat
static inline void ccOpenChat( ccChar *c, char *m )
{
    ccChat->OpenChat( c, m );
}

// invented names: a weapon's row in the two name tables, by its item id
static inline int ccRtpcWeaponNo( int id )
{
    return id - 30;
}

static inline int ccTvpcWeaponNo( int id )
{
    return id - 159;
}

static void changeTEX( ccEntry *ent, ccClump *clump );
static void ccDestRtpc( ccEntryObj *obj );
static void rtpcCheckNote( ccAnmNote *note );
static void rTownNPCInfluence( ccChar *p );

static int rtpcChatNum;
static char **chatMesRandTbl;
static unsigned char talkFlagChatPC;
static ccRtownPC *rtpcPtr;
static int rtpcChatCnt[3];


static char *rtpcCcsName[49] =
{
    "ctwit",
    "ctval",
    "cth_k",
    "ctbu2",
    "ctbu4",
    "ctbu5",
    "cthb2",
    "ctla1",
    "ctla2",
    "cttu2",
    "cttu3",
    "ctwm1",
    "ctwm3",
    "ctwm4",
    "ctw1",
    "ctw2",
    "ctw3",
    "cts1",
    "cts2",
    "cts3",
    "cts4",
    "cts5",
    "cbu2body",
    "chb2body",
    "cla1body",
    "cbu1body",
    "ctu3body",
    "cwm3body",
    "cwm1body",
    "cwm4body",
    "aur1body",
    "aur2body",
    "csig_wm1",
    "csig_hb1",
    "csig_bu4",
    "csig_ha2",
    "csig_la1",
    "csig_bu2",
    "csig_wm3",
    "csig_tu3",
    "csig_tu2",
    "cha1body",
    "ctu2body",
    "cbu5body",
    "cla2body",
    "cha2body",
    "chb1body",
    "cwm2body",
    "cbuz"
};

static char *rtpcWeaponName[98] =
{
    "cw1hsw04",
    "cw1hst01_1",
    "cw2hsw00_5",
    "cw1hst02",
    "cwdhkn00_6",
    "cw1hst04",
    "cw2hax00_4",
    "cwdhsw02_4",
    "cw2hpw01",
    "cw1hsw01",
    "cw1hst00",
    "cw2hpw02_1",
    "cw2hpw03",
    "cw1hst02",
    "cw2hax01_2",
    "cw1hst00",
    "cw1hsw04",
    "cw2hpw00_5",
    "cw1hsw04",
    "cw1hsw00_1",
    "cw1hst02",
    "cw2hkt03",
    "cw1hsw03_3",
    "cw1hst00",
    "cw1hsw01_3",
    "cw1hsw02",
    "cw2hpw02",
    "cw1hst04",
    "cw2hax04_1",
    "cw2hkt03_3",
    "cw1hsw04",
    "cwdhkn02_1",
    "cwdhsw01_2",
    "cw1hst00_5",
    "cw1hst00_6",
    "cw2hpw02",
    "cw1hsw03",
    "cw1hst03_2",
    "cwdhsw01",
    "cw1hst01_6",
    "cw2hpw01",
    "cwdhkn02_1",
    "cw2hsw02_5",
    "cw1hst00",
    "cwdhkn03_3",
    "cw1hst04",
    "cwdhkn02_5",
    "cw1hsw04",
    "cw1hsw01",
    "cw1hst00",
    "cw2hax00",
    "cw1hsw03",
    "cw2hax03_6",
    "cw2hpw04",
    "cwdhkn01",
    "cw2hpw00",
    "cw1hsw00_1",
    "cw2hpw00",
    "cwdhsw03_6",
    "cw1hst03",
    "cw1hst03_6",
    "cw1hsw00_2",
    "cw1hst00",
    "cw1hst01_1",
    "cw1hsw01",
    "cw1hst02",
    "cw1hsw01_6",
    "cw2hax04",
    "cwdhkn02_1",
    "cw2hax01",
    "cw1hst01_6",
    "cw1hst02",
    "",
    "",
    "",
    "",
    "",
    "",
    "cwdhkn00",
    "cw1hst02",
    "cw1hst00_5",
    "cw2hpw01_1",
    "cw2hax01",
    "cw1hsw02_1",
    "cw1hsw02",
    "cw1hst00_6",
    "cw2hkt02_2",
    "cw1hsw03",
    "cwdhsw03_5",
    "cw2hpw03",
    "cw1hsw00",
    "cw1hst04",
    "cw1hsw01",
    "cw2hax00_2",
    "cwdhkn00",
    "cw1hst00_6",
    "cw2hkt03_3",
    "cw2hpw04_1"
};

static char *tvpcWeaponName[9] =
{
    "cw1hst10",
    "cw2hsw07",
    "cw1hsw09",
    "cw2hax09",
    "cw2hpw09",
    "cw1hsw10",
    "cw1hst11",
    "cwdhkn08",
    "cwdhsw00"
};

static char *ctwitAnmTbl[3] =
{
    "ANM_cwitnut4",
    "ANM_cwitwal0",
    "ANM_cwitrun0"
};

static char *ctvalAnmTbl[3] =
{
    "ANM_cvalnut4",
    "ANM_cvalwal0",
    "ANM_cvalrun0"
};

static char *cth_kAnmTbl[3] =
{
    "ANM_ch_knut4",
    "ANM_ch_kwal0",
    "ANM_ch_krun0"
};

static char *ctbu2AnmTbl[3] =
{
    "ANM_cbu2nut4",
    "ANM_cbu2wal0",
    "ANM_cbu2run0"
};

static char *ctbu4AnmTbl[3] =
{
    "ANM_cbu4nut4",
    "ANM_cbu4wal0",
    "ANM_cbu4run0"
};

static char *ctbu5AnmTbl[3] =
{
    "ANM_cbu5nut4",
    "ANM_cbu5wal0",
    "ANM_cbu5run0"
};

static char *cthb2AnmTbl[3] =
{
    "ANM_chb2nut4",
    "ANM_chb2wal0",
    "ANM_chb2run0"
};

static char *ctla1AnmTbl[3] =
{
    "ANM_cla1nut4",
    "ANM_cla1wal0",
    "ANM_cla1run0"
};

static char *ctla2AnmTbl[3] =
{
    "ANM_cla2nut4",
    "ANM_cla2wal0",
    "ANM_cla2run0"
};

static char *cttu2AnmTbl[3] =
{
    "ANM_ctu2nut4",
    "ANM_ctu2wal0",
    "ANM_ctu2run0"
};

static char *cttu3AnmTbl[3] =
{
    "ANM_ctu3nut4",
    "ANM_ctu3wal0",
    "ANM_ctu3run0"
};

static char *ctwm1AnmTbl[3] =
{
    "ANM_cwm1nut4",
    "ANM_cwm1wal0",
    "ANM_cwm1run0"
};

static char *ctwm3AnmTbl[3] =
{
    "ANM_cwm3nut4",
    "ANM_cwm3wal0",
    "ANM_cwm3run0"
};

static char *ctwm4AnmTbl[3] =
{
    "ANM_cwm4nut4",
    "ANM_cwm4wal0",
    "ANM_cwm4run0"
};

static char *ctw1AnmTbl[3] =
{
    "ANM_chb2nut4",
    "ANM_chb2wal0",
    "ANM_chb2run0"
};

static char *ctw2AnmTbl[7] =
{
    "ANM_cwm3nut4",
    "ANM_cwm3wal0",
    "ANM_cwm3run0",
    "ANM_cwm3nut0",
    "ANM_cwm3nut1",
    "ANM_cwm3nut2",
    "ANM_cwm3nut3"
};

static char *ctw3AnmTbl[3] =
{
    "ANM_cwm1nut4",
    "ANM_cwm1wal0",
    "ANM_cwm1run0"
};

static char *cts1AnmTbl[3] =
{
    "ANM_cts1nut0",
    "ANM_cts1nut0",
    "ANM_cts1nut0"
};

static char *cts2AnmTbl[3] =
{
    "ANM_cts2nut0",
    "ANM_cts2nut0",
    "ANM_cts2nut0"
};

static char *cts3AnmTbl[3] =
{
    "ANM_cts3nut0",
    "ANM_cts3nut0",
    "ANM_cts3nut0"
};

static char *cts4AnmTbl[3] =
{
    "ANM_cts4nut0",
    "ANM_cts4nut0",
    "ANM_cts4nut0"
};

static char *cts5AnmTbl[3] =
{
    "ANM_cts5nut0",
    "ANM_cts5nut0",
    "ANM_cts5nut0"
};

static char *cbu2AnmTbl[3] =
{
    "ANM_cbu2nut2",
    "ANM_cbu2nut2",
    "ANM_cbu2nut2"
};

static char *chb2AnmTbl[3] =
{
    "ANM_chb2nut4",
    "ANM_chb2nut4",
    "ANM_chb2nut4"
};

static char *cla1AnmTbl[3] =
{
    "ANM_cla1nut4",
    "ANM_cla1nut4",
    "ANM_cla1nut4"
};

static char *cbu1AnmTbl[3] =
{
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2"
};

static char *ctu3AnmTbl[3] =
{
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2"
};

static char *cwm3AnmTbl[3] =
{
    "ANM_cwm3nut2",
    "ANM_cwm3nut2",
    "ANM_cwm3nut2"
};

static char *cwm1AnmTbl[3] =
{
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2"
};

static char *cwm4AnmTbl[3] =
{
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2"
};

static char *aur1AnmTbl[3] =
{
    "ANM_caurnut1",
    "ANM_caurnut1",
    "ANM_caurnut1"
};

static char *aur2AnmTbl[3] =
{
    "ANM_caurnut2",
    "ANM_caurnut2",
    "ANM_caurnut2"
};

static char *sign0AnmTbl[3] =
{
    "ANM_cwm1nut0",
    "ANM_cwm1wal0",
    "ANM_cwm1wal0"
};

static char *sign1AnmTbl[3] =
{
    "ANM_chb1nut4",
    "ANM_chb1wal0",
    "ANM_chb1run0"
};

static char *sign2AnmTbl[3] =
{
    "ANM_cbu4nut4",
    "ANM_cbu4wal0",
    "ANM_cbu4wal0"
};

static char *sign3AnmTbl[3] =
{
    "ANM_cha2nut0",
    "ANM_cha2wal0",
    "ANM_cha2wal0"
};

static char *sign4AnmTbl[3] =
{
    "ANM_cla1nut4",
    "ANM_cla1wal0",
    "ANM_cla1run0"
};

static char *sign5AnmTbl[3] =
{
    "ANM_cbu2nut0",
    "ANM_cbu2wal0",
    "ANM_cbu2wal0"
};

static char *sign6AnmTbl[3] =
{
    "ANM_cwm3nut0",
    "ANM_cwm3wal0",
    "ANM_cwm3wal0"
};

static char *sign7AnmTbl[3] =
{
    "ANM_ctu3nut0",
    "ANM_ctu3wal0",
    "ANM_ctu3wal0"
};

static char *sign8AnmTbl[3] =
{
    "ANM_ctu2nut4",
    "ANM_ctu2wal0",
    "ANM_ctu2run0"
};

static char *cha1AnmTbl[3] =
{
    "ANM_cha1nut2",
    "ANM_cha1nut2",
    "ANM_cha1nut2"
};

static char *ctu2AnmTbl[3] =
{
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2"
};

static char *cbu5AnmTbl[3] =
{
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2"
};

static char *cla2AnmTbl[3] =
{
    "ANM_cla2nut4",
    "ANM_cla2nut4",
    "ANM_cla2nut4"
};

static char *cha2AnmTbl[3] =
{
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2nut2"
};

static char *chb1AnmTbl[3] =
{
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1nut2"
};

static char *cwm2AnmTbl[3] =
{
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2"
};

static char *cbuzAnmTbl[3] =
{
    "ANM_ctbznut4",
    "ANM_ctbzwal0",
    "ANM_ctbzrun0"
};

static char **rtpcAnmTbl[49] =
{
    ctwitAnmTbl,
    ctvalAnmTbl,
    cth_kAnmTbl,
    ctbu2AnmTbl,
    ctbu4AnmTbl,
    ctbu5AnmTbl,
    cthb2AnmTbl,
    ctla1AnmTbl,
    ctla2AnmTbl,
    cttu2AnmTbl,
    cttu3AnmTbl,
    ctwm1AnmTbl,
    ctwm3AnmTbl,
    ctwm4AnmTbl,
    ctw1AnmTbl,
    ctw2AnmTbl,
    ctw3AnmTbl,
    cts1AnmTbl,
    cts2AnmTbl,
    cts3AnmTbl,
    cts4AnmTbl,
    cts5AnmTbl,
    cbu2AnmTbl,
    chb2AnmTbl,
    cla1AnmTbl,
    cbu1AnmTbl,
    ctu3AnmTbl,
    cwm3AnmTbl,
    cwm1AnmTbl,
    cwm4AnmTbl,
    aur1AnmTbl,
    aur2AnmTbl,
    sign0AnmTbl,
    sign1AnmTbl,
    sign2AnmTbl,
    sign3AnmTbl,
    sign4AnmTbl,
    sign5AnmTbl,
    sign6AnmTbl,
    sign7AnmTbl,
    sign8AnmTbl,
    cha1AnmTbl,
    ctu2AnmTbl,
    cbu5AnmTbl,
    cla2AnmTbl,
    cha2AnmTbl,
    chb1AnmTbl,
    cwm2AnmTbl,
    cbuzAnmTbl
};

static char *rtpcChatTbl[4] =
{
    "Hello!",
    "Oh, sorry!",
    "Thanks.",
    "What's up!"
};

static char *rtpcChatTblWeapon[4] =
{
    "Hmm, not the greatest...",
    "If I only had more money...",
    "I bought way too much...",
    "Let's go! :-)"
};

static char *rtpcChatTblMagic[4] =
{
    "I need to buy this...",
    "Am I gonna use it?",
    "I bought too much stuff...",
    "It is waaaaay too expensive!"
};

static char *rtpcChatTblItem[4] =
{
    "That should be enough!",
    "I'm broke!!!",
    "It's all a dream...",
    "A bit expensive..."
};

static char *rtpcChatTblElf[4] =
{
    "That's good!",
    "What did I store?",
    "I withdrew everything...damn...",
    "Hmmm... :/"
};

static char *rtpcChatTblRecord[4] =
{
    "Game over is no problem now!",
    "This is sooooo tedious...",
    "Feel a bit better!",
    "OK, let's get started again!"
};

static char *rtpcChatTblGate[4] =
{
    "Hmm, where to go?",
    "Sorry, I'm late!",
    "Hey! I'm here!",
    "Where is he?"
};

static char *rtpc1ChatTbl[13] =
{
    "Hi hi hi hi hi!",
    "How's it going?",
    "he-llo!",
    "Anyone want to trade?",
    "What do you have?",
    "Hmmmmmm...",
    "Weapons and...",
    "Show me what you got.",
    "You got any armors?",
    "Leg armor...",
    "Trade?",
    "I'm fine!",
    "Thank you!"
};

static char *rtpc2ChatTbl[13] =
{
    "That enemy was strong...",
    "Yeah, it was...",
    "Can we defeat something like that?",
    "It was waaaay too strong!",
    "Yeah, it was all done in an instance!",
    "May be we should attack differently?",
    "I guess we'll have to recover more frequently...",
    "Yeah...",
    "What about levels?",
    "We gotta increase that too?",
    "Those are the basics of RPG!",
    "I guess so...",
    "Well, let's get going!"
};

static char *rtpc3ChatTbl[13] =
{
    "Hello!",
    "Oh, hi.",
    "Yo!",
    "How's it going?",
    "So so I guess.",
    "I've finally gotten used to the game.",
    "That's good!",
    "You wanna trade addy?",
    "Yeah, let's.",
    "Let's trade.",
    "So how about it?",
    "Fine with me!",
    "OK, let's go!"
};

static char *rtpc4ChatTbl[13] =
{
    "Long time, no see!",
    "I was busy w/ work.",
    "I feel your pain...",
    "Well, count me in again!",
    "Me too!",
    "So where to today?",
    "Any suggestions?",
    "Have you heard that rumor?",
    "Oh, that dungeon.",
    "Is it true?",
    "Hmmmmm...?",
    "Wanna go check it out?",
    "I second that!"
};

static char **rtpcChatMesShop[6] =
{
    rtpcChatTblWeapon,
    rtpcChatTblMagic,
    rtpcChatTblItem,
    rtpcChatTblElf,
    rtpcChatTblRecord,
    rtpcChatTblGate
};

static char **rtpcChatMes[4] =
{
    rtpc1ChatTbl,
    rtpc2ChatTbl,
    rtpc3ChatTbl,
    rtpc4ChatTbl
};

// a shop route's landmarks, four for each town
static char *markPosTbl[16] =
{
    "\x26\xff\x00\x00" "\x41\x45\x46\x47" "\x2c\xff\x00\x00" "\x5a\x0a\x62\x64" "\x18\x1a\x1d\x1c",
    "\x26\xff\x00\x01" "\x01\x44\x45\x48" "\x2c\xff\x00\x01" "\x46\x24\x1c\x14" "\x18\x1a\x1d\x1c",
    "\x26\xff\x00\x02" "\x1a\x47\x25\x45" "\x2c\xff\x00\x02" "\x07\x02\x0a\x71" "\x18\x1a\x1d\x1c",
    "\x2b\x30\x2b\x31" "\x12\x46\x44\x45" "\x34\x33\x10\x0b" "\x3c\x72\x1c\x24" "\x18\x1a\x1d\x1c",
    "\x0d\x31\x32\x2f" "\x26\x39\x44\x48" "\x39\x10\x01\x06" "\x28\x24\x1c\x24" "\x18\x1a\x1d\x1c",
    "\x0f\x2e\x30\x2e" "\x1f\x46\x47\x48" "\x0c\x0b\x06\x10" "\x38\x4f\x4b\x63" "\x18\x1a\x1d\x1c",
    "\x25\x31\x30\x31" "\x0f\x19\x28\x0d" "\x3d\x06\x0b\x33" "\x19\x77\x0a\x72" "\x18\x1a\x1d\x1c",
    "\x11\x32\x30\x31" "\x24\x44\x48\x45" "\x14\x1a\x33\x0b" "\x02\x07\x72\x0a" "\x18\x1a\x1d\x1c",
    "\x10\x2f\x30\x31" "\x42\x25\x31\x45" "\x18\x0b\x10\x01" "\x55\x01\x24\x72" "\x18\x1a\x1d\x1c",
    "\x0b\x31\x30\x31" "\x16\x45\x48\x47" "\x38\x01\x33\x35" "\x0e\x01\x0a\x01" "\x18\x1a\x1d\x1c",
    "\x2a\x30\x2e\x31" "\x14\x46\x45\x44" "\x20\x27\x19\x2d" "\x12\x0a\x1a\x67" "\x18\x1a\x1d\x1c",
    "\x01\x32\x30\x2e" "\x03\x48\x46\x45" "\x27\x19\x25\x20" "\x6e\x60\x3b\x65" "\x18\x1a\x1d\x1c",
    "\x02\x2f\x30\x32" "\x2f\x45\x46\x44" "\x24\x06\x33\x0b" "\x75\x58\x0d\x74" "\x18\x1a\x1d\x1c",
    "\x1b\x2e\x30\x31" "\x35\x47\x48\x45" "\x11\x10\x06\x01" "\x29\x24\x1d\x6c" "\x18\x1a\x1d\x1c",
    "\x1d\x2d\x24\x32" "\x2a\x48\x47\x46" "\x04\x10\x0b\x06" "\x08\x03\x08\x03" "\x18\x1a\x1d\x1c",
    "\x2d\x26\x2e\x31" "\x10\x45\x48\x47" "\x15\x01\x33\x10" "\x37\x49\x61\x6e" "\x18\x1a\x1d\x1c"
};

static char merchanNum[5][5] =
{
    { 48, 49, 46, 47, 50 },
    { 70, 68, 72, 71, 69 },
    { 11, 1, 6, 16, 51 },
    { 27, 36, 1, 10, 114 },
    { 48, 49, 46, 47, 50 }
};

/*
================
ccSetRtownPC
================
*/
ccChar *ccSetRtownPC( int npcId, int marker )
{
    ccEntryParam ep;
    char markPos2[4];
    char *posptr;
    int i;
    char markNum;
    ccChar *ret;
    ccEntryParamClear( &ep );
    ep.type = 2;
    ep.id = npcId;
    ep.area = game->GetArea();
    switch ( game->area )
    {
    case 0:
        ep.areaNum = game->town;
        break;
    case 1:
        ep.areaNum = game->field;
        break;
    case 2:
        ep.areaNum = game->dungeon;
        break;
    }
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;
    ep.param[0] = marker;
    if ( ep.param[0] >= 0 )
    {
        posptr = markPosTbl[marker];
        posptr = posptr + game->town * 4;
        for ( i = 0; i < 4; i++, posptr++ )
        {
            markPos2[i] = *posptr;
        }
        markNum = markPos2[0];
        ccNaviGetLandmarkPos( ep.pos, markNum );
    }
    ret = g_entCtrl->entryObject( &ep );
    if ( ret )
    {
        ccDeleteCmnd( ret );
    }
    return ret;
}

/*
================
ccEntryRtownPC
================
*/
ccChar *ccEntryRtownPC( ccEntry *ent )
{
    ccRtownPC *rtpc;
    rtpc = new ccRtownPC( ent );
    return rtpc;
}

/*
================
ccRtownPC::ccRtownPC
================
*/
#ifdef NON_MATCHING // 005067f0 __ct__9ccRtownPCFP7ccEntry OPEN: 9 of 945 words, register/schedule: retail stores thinkType = 0 after loading targetNum for the test (in the branch delay slot); ours stores it first. Statement orders, chained and accessor spellings do not move it
ccRtownPC::ccRtownPC( ccEntry *ent )
{
    int i;                                   // s0
    char weaponName[64];                     // sp+96
    ccEntryParam *lep;                       // s1
    char *posptr;                            // a0
    unsigned short deg;                      // v0

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    sceVu0CopyVector( dirc, lep->dirc );
    sceVu0CopyVector( oldPos, pos );
    npcNum = lep->param[0];
    SetBaseParam( ccGetNpcParam( lep->id ) );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 35.0f;
    bodyHit.height = 120.0f;
    bodyHit.type = 2;
    bodyHit.mask2 = 0x40000001;
    ccsc = ent->ccsc;
    for ( i = 0; i < 49; i++ )
    {
        if ( !strcmp( ccsc->ccsName, rtpcCcsName[i] ) )
        {
            ccsType = i;
            break;
        }
    }
    anmTbl = rtpcAnmTbl[ccsType];
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_trall" ) );
    changeTEX( ent, clump );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[2] ), 0 );
    anm->SetNoteProcess( rtpcCheckNote );
    weaponR = 0;
    weaponL = 0;
    if ( ccsType < 32 )
    {
        switch ( ccsType )
        {
        case 2:
            objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
            objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
            ccsWeapon = ccStream::GetCCSAdrs( rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
            strcpy( weaponName, "MDL_" );
            strcat( weaponName, rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
            weaponL = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
            objHandL->SetModel( weaponL );
            break;
        case 9:
        case 10:
            objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
            objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
            ccsWeapon = ccStream::GetCCSAdrs( rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
            strcpy( weaponName, "MDL_" );
            strcat( weaponName, rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
            strcat( weaponName, "l" );
            weaponL = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
            objHandL->SetModel( weaponL );
            strcpy( weaponName, "MDL_" );
            strcat( weaponName, rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
            strcat( weaponName, "r" );
            weaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
            objHandR->SetModel( weaponR );
            break;
        default:
            if ( lep->id >= 128 )
            {
                weaponR = 0;
            }
            else
            {
                if ( !strcmp( rtpcWeaponName[ccRtpcWeaponNo( lep->id )], "" ) )
                {
                    weaponR = 0;
                }
                else
                {
                    objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
                    objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
                    ccsWeapon = ccStream::GetCCSAdrs( rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
                    strcpy( weaponName, "MDL_" );
                    strcat( weaponName, rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
                    weaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
                    objHandR->SetModel( weaponR );
                }
            }
            break;
        }
    }
    else if ( ccsType < 41 )
    {
        switch ( ccsType )
        {
        case 39:
        case 40:
            objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
            objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
            ccsWeapon = ccStream::GetCCSAdrs( tvpcWeaponName[ccTvpcWeaponNo( lep->id )] );
            strcpy( weaponName, "MDL_" );
            strcat( weaponName, tvpcWeaponName[ccTvpcWeaponNo( lep->id )] );
            strcat( weaponName, "l" );
            weaponL = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
            objHandL->SetModel( weaponL );
            strcpy( weaponName, "MDL_" );
            strcat( weaponName, tvpcWeaponName[ccTvpcWeaponNo( lep->id )] );
            strcat( weaponName, "r" );
            weaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
            objHandR->SetModel( weaponR );
            break;
        default:
            objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
            objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
            ccsWeapon = ccStream::GetCCSAdrs( tvpcWeaponName[ccTvpcWeaponNo( lep->id )] );
            strcpy( weaponName, "MDL_" );
            strcat( weaponName, tvpcWeaponName[ccTvpcWeaponNo( lep->id )] );
            weaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
            objHandR->SetModel( weaponR );
            break;
        }
    }
    else if ( ccsType == 48 )
    {
        objHandL = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 l hand", 0, 0 );
        objHandR = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 r hand", 0, 0 );
        ccsWeapon = ccStream::GetCCSAdrs( rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
        strcpy( weaponName, "MDL_" );
        strcat( weaponName, rtpcWeaponName[ccRtpcWeaponNo( lep->id )] );
        weaponR = new ccModel( (ccModelChunk *)ccsWeapon->GetChunk( weaponName ) );
        objHandR->SetModel( weaponR );
    }
    else
    {
        weaponR = 0;
        weaponL = 0;
    }
    affectFunc = rTownNPCInfluence;
    actNum = 3;
    actProcess = 0;
    bodyHitFlag = 0;
    bodyHitCnt = 0;
    posCnt = 0;
    changeRouteCnt = 0;
    changeRouteFlag = 0;
    walkSpd = 10.5f;
    chatCnt = 0;
    shopNum = -1;
    transrate = 1.0f;
    evActProcess = 0;
    if ( npcNum >= 0 )
    {
        posptr = markPosTbl[npcNum];
        posptr = posptr + game->town * 4;
        for ( i = 0; i < 4; i++, posptr++ )
        {
            markPos[i] = *posptr;
        }
        targetNum = markPos[1];
        targetNumOld = targetNum;
        targetNumStart = markPos[0];
        thinkType = 0;
        if ( targetNum != -1 )
        {
            actNum = 6;
        }
        else
        {
            actNum = 5;
            deg = npcNum << 14;
            pos[0] += 200.0f * sinf( DEG2RAD( deg ) );
            pos[1] -= 200.0f * cosf( DEG2RAD( deg ) );
            ccNaviGetLandmarkPos( nextPos, markPos[0] );
            thinkType = 1;
            chatGp.gpID = markPos[2];
            chatGp.gpNum = markPos[3];
            rtpcChatCnt[chatGp.gpID] = 0;
            if ( chatGp.gpNum == 0 )
            {
                chatMesRandTbl = rtpcChatMes[ccRand() & 3];
                talkFlagChatPC = 0;
            }
        }
        thinkMode = 0;
        dirc[2] = ccGetDirc( pos, nextPos );
    }
    else
    {
        thinkMode = 1;
        evActNum = 2;
    }
    rtpcPtr = this;
    deleteCmnd( 1 );
    destFunc = ccDestRtpc;
    sceVu0CopyVector( entParam.pos, pos );
}
#endif

/*
================
changeTEX
================
*/
static void changeTEX( ccEntry *ent, ccClump *clump )
{
    ccStream *ccsc;
    char *cp;
    ccTexChunk *clut;
    ccMaterialChunk *mater;
    ccsc = ent->ccsc;
    cp = ent->clut;
    if ( *cp )
    {
        mater = (ccMaterialChunk *)ccsc->GetChunkAdrsF( "MAT_tex", 0 );
        clut = (ccTexChunk *)ccsc->GetChunkAdrsF( cp, 0 );
        clump->Duplicate( 0x2000 );
        clump->ChangeTex( clut, mater );
    }
}

/*
================
ccDestRtpc
================
*/
static void ccDestRtpc( ccEntryObj *obj )
{
    ccRtownPC *rtpc;
    rtpc = (ccRtownPC *)obj;
    delete rtpc->anm;
    delete rtpc->clump;
    rtpc->anm = 0;
    rtpc->clump = 0;
    if ( rtpc->weaponR )
    {
        delete rtpc->weaponR;
    }
    if ( rtpc->weaponL )
    {
        delete rtpc->weaponL;
    }
}

/*
================
ccRtownPC::move
================
*/
void ccRtownPC::move()
{
    float ds;
    float deg;
    float pcdist = 0.0f;                     // recorded, nothing reads it
    unsigned short deg0;
    unsigned short deg1;
    char *words;
    float tp[4];
    ds = ccGetDist3D( pos, nextPos );
    deg = ccGetDirc( pos, nextPos );
    deg0 = RAD2DEG( dirc[2] );
    deg1 = RAD2DEG( deg );
    deg0 += (unsigned short)ccGetDircChg( deg0, deg1, 64 );
    dirc[2] = DEG2RAD( (short)deg0 );
    if ( (unsigned short)( deg1 - deg0 + 4096 ) < 8192 )
    {
        if ( ds > 100.0f && posCnt < 61 )
        {
            if ( bodyHitFlag && !changeRouteFlag )
            {
                if ( bodyHitCnt < 40 )
                {
                    deg -= 0.5f;
                }
                else if ( bodyHitCnt < 100 && bodyHitCnt >= 60 )
                {
                    deg += 0.5f;
                }
                else if ( bodyHitCnt >= 120 )
                {
                    bodyHitCnt = 0;
                }
            }
            pos[0] += walkSpd * sinf( deg );
            pos[1] -= walkSpd * cosf( deg );
            if ( !chatCnt )
            {
                if ( plDist < 100.0f )
                {
                    words = rtpcChatTbl[ccRand() & 3];
                    if ( !eventMng->puppetShow )
                    {
                        ccOpenChat( this, words );
                    }
                    chatCnt = 1;
                }
            }
            else
            {
                chatCnt++;
                if ( chatCnt > 60 )
                {
                    chatCnt = 0;
                }
            }
        }
        else if ( posCnt > 60 )
        {
            changeRoute( 0 );
            posCnt = 0;
        }
        else
        {
            navi.landmark++;
            if ( navi.step <= navi.landmark )
            {
                actNum = 4;
                actProcess = 0;
                posCnt = 0;
                if ( targetNum == 44 && game->town == 0 )
                {
                    actNum = 7;
                }
            }
            else
            {
                navi.GetDestination( nextPos );
                posCnt = 0;
                pos[0] += walkSpd * sinf( deg );
                pos[1] -= walkSpd * cosf( deg );
            }
        }
    }
    ccTransPosW2M( tp, pos );
    pos[2] = ccLandHitCheck( tp, 0x20000002 );
    hitAttribute = checkHitResultAttlibute();
    if ( posCnt == 60 )
    {
        if ( ccGetDist3D( pos, oldPos ) > 100.0f )
        {
            posCnt = 0;
            changeRouteCnt = 0;
            changeRouteFlag = 0;
        }
        else
        {
            returnRoute();
            posCnt = 0;
            changeRouteFlag = 1;
        }
    }
    if ( !posCnt )
    {
        sceVu0CopyVector( oldPos, pos );
    }
    posCnt++;
    navi.DispNaviRoute( 1 );
}

/*
================
ccRtownPC::main
================
*/
unsigned char ccRtownPC::main()
{
    ccTransPosW2P( posP, pos );
    if ( !thinkMode )
    {
        if ( normalMode() )
        {
            return 0;
        }
    }
    else
    {
        if ( eventMode() )
        {
            return 0;
        }
    }
    if ( plDist < 300.0f )
    {
        bodyHit.mask2 = 0x40000001;
    }
    else
    {
        bodyHit.mask2 = 1;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    if ( bodyHit.CollisionDetection() )
    {
        if ( !thinkMode )
        {
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
        }
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else
    {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }
    if ( ccCheckCameraDeg( pos, 0x3000 ) )
    {
        anm->Animate();
        anm->SetMatrix_PosRotZYX( pos, dirc );
        rtpcPtr = this;
        anm->NoteProcess();
        setTransparency = transparency = transrate;
        Draw();
    }
    return 0;
}

/*
================
ccRtownPC::normalMode
================
*/
int ccRtownPC::normalMode()
{
    float farDist;
    float pos2[4];
    char **chatTbl;
    float ds;
    farDist = 4400.0f;
    switch ( actNum )
    {
    case 0:
        if ( eventMng->entryNpcNum < 10 )
        {
            ds = sqrtf( sceVu0InnerProduct( posP, posP ) );
            dist = ds;
            if ( ds < farDist )
            {
                actNum = 1;
                ccNaviGetLandmarkPos( pos, markPos[0] );
                changeRoute( 0 );
            }
        }
        return 1;
    case 1:
        if ( eventMng->entryNpcNum < 10 )
        {
            ds = sqrtf( sceVu0InnerProduct( posP, posP ) );
            if ( ds < farDist && ds > 4200.0f )
            {
                if ( dist >= ds )
                {
                    actNum = 3;
                    actProcess = 0;
                    bodyHit.HitEnable();
                    eventMng->entryNpcNum++;
                    ccEntryCmnd( this );
                    transrate = 1.0f;
                }
                else
                {
                    dist = ds;
                    return 1;
                }
                break;
            }
        }
        actNum = 0;
        return 1;
    case 6:
        ccNaviGetLandmarkPos( pos2, targetNum );
        navi.RouteSearchByMap( pos, pos2 );
        navi.landmark++;
        navi.GetDestination( nextPos );
        actNum = 3;
        ccEntryCmnd( this );
        bodyHit.HitEnable();
        eventMng->entryNpcNum++;
        break;
    case 3:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[2] ), 0 );
            actProcess++;
            break;
        case 1:
            dist = sqrtf( sceVu0InnerProduct( posP, posP ) );
            if ( dist > farDist )
            {
                actNum = 0;
                actProcess = 0;
                bodyHit.HitDisable();
                eventMng->entryNpcNum--;
                ccDeleteCmnd( this );
                return 1;
            }
            break;
        }
        move();
        break;
    case 2:
        if ( !actProcess )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
            actProcess++;
        }
        ccSetDirc( &dirc[2], plDirc, 64 );
        break;
    case 4:
        switch ( actProcess )
        {
        case 0:
            if ( !whatShop() )
            {
                actProcess = 1;
                actNum = 3;
                actCnt = 0;
                changeRoute( 1 );
            }
            else
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
                actProcess++;
                actCnt = 0;
            }
            break;
        case 1:
            ccSetDirc( &dirc[2], merchanDeg, 64 );
            if ( actCnt++ > 60 )
            {
                actCnt = 0;
                changeRoute( 1 );
                actProcess++;
            }
            break;
        case 2:
            if ( actCnt++ > 30 )
            {
                actProcess = 0;
                actNum = 3;
                chatTbl = rtpcChatMesShop[shopNum];
                ccOpenChat( this, chatTbl[ccRand() & 3] );
            }
            break;
        }
        break;
    case 5:
        if ( !talkFlagChatPC )
        {
            switch ( actProcess )
            {
            case 0:
                bodyHit.HitEnable();
                eventMng->entryNpcNum++;
                ccEntryCmnd( this );
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
                actProcess++;
                actCnt = 0;
                rtpcChatNum = 0;
                break;
            case 1:
                if ( plDist < farDist )
                {
                    ccSetDirc( &dirc[2], ccGetDirc0( pos, nextPos ), 64 );
                    if ( !chatGp.gpNum )
                    {
                        rtpcChatCnt[chatGp.gpID]++;
                        if ( rtpcChatCnt[chatGp.gpID] > 240 )
                        {
                            rtpcChatCnt[chatGp.gpID] = 0;
                            actCnt = 0;
                        }
                        else if ( rtpcChatCnt[chatGp.gpID] == 120 )
                        {
                            rtpcChatNum++;
                            if ( rtpcChatNum > 12 )
                            {
                                rtpcChatNum = 0;
                            }
                            else
                            {
                                rtpcChatCnt[chatGp.gpID] = 0;
                            }
                        }
                    }
                    if ( rtpcChatNum % 3 == chatGp.gpNum )
                    {
                        if ( !actCnt )
                        {
                            ccOpenChat( this, chatMesRandTbl[rtpcChatNum] );
                            actCnt = 1;
                        }
                    }
                    else
                    {
                        actCnt = 0;
                    }
                }
                break;
            case 2:
                if ( eventMng->entryNpcNum < 10 )
                {
                    float ds;

                    ds = sqrtf( sceVu0InnerProduct( posP, posP ) );
                    if ( ds < farDist && ds > 4200.0f )
                    {
                        if ( dist >= ds )
                        {
                            actProcess = 0;
                        }
                        else
                        {
                            dist = ds;
                            return 1;
                        }
                    }
                }
                break;
            }
        }
        break;
    case 7:
        switch ( actProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
            actProcess++;
            break;
        case 1:
            bodyHit.HitDisable();
            eventMng->entryNpcNum--;
            ccDeleteCmnd( this );
            effTransfer( this );
            actProcess++;
            break;
        case 2:
            transrate -= 0.02f;
            if ( transrate < 0.0f )
            {
                transrate = 0.0f;
                actProcess++;
                actCnt = 0;
                changeRoute( 1 );
            }
            break;
        case 3:
            if ( actCnt++ > 90 )
            {
                actProcess++;
                effTransfer( this );
            }
            ccSetDirc( &dirc[2], ccGetDirc0( pos, nextPos ), 64 );
            break;
        case 4:
            transrate += 0.02f;
            if ( transrate > 1.0f )
            {
                transrate = 1.0f;
                actProcess++;
                actCnt = 0;
            }
            break;
        case 5:
            actNum = 3;
            actProcess = 0;
            ccEntryCmnd( this );
            bodyHit.HitEnable();
            eventMng->entryNpcNum++;
            break;
        }
        break;
    }
    return 0;
}

/*
================
ccRtownPC::eventMode
================
*/
int ccRtownPC::eventMode()
{
    float farDist;
    float ds;
    float deg;
    unsigned short deg0;
    unsigned short deg1;
    float lpos[4];
    float tp[4];
    deg0 = RAD2DEG( dirc[2] );
    switch ( evActNum )
    {
    default:
        switch ( evActProcess )
        {
        case 0:
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
            evActProcess = 1;
            bodyHit.HitEnable();
            eventMng->entryNpcNum++;
            ccEntryCmnd( this );
            break;
        case 1:
            break;
        }
        break;
    case -2:
    case -1:
        switch ( evActProcess )
        {
        case 0:
            if ( evActNum == -2 )
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[1] ), 0 );
                evActProcess = 1;
                walkSpd = 3.5f;
            }
            else
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[2] ), 0 );
                walkSpd = 10.5f;
                evActProcess = 1;
            }
            break;
        case 1:
            ds = ccGetDist3D( pos, evNextPos );
            deg = ccGetDirc( pos, evNextPos );
            deg1 = RAD2DEG( deg );
            deg0 += (unsigned short)ccGetDircChg( deg0, deg1, 64 );
            dirc[2] = DEG2RAD( (short)deg0 );
            pos[0] += walkSpd * sinf( deg );
            pos[1] -= walkSpd * cosf( deg );
            farDist = 80.0f;
            if ( ds <= farDist )
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
                evActProcess = 2;
            }
            break;
        case 2:
            break;
        }
        break;
    case 4:
    case 5:
        switch ( evActProcess )
        {
        case 0:
            transrate = 1.0f;
            bodyHit.HitDisable();
            eventMng->entryNpcNum--;
            ccDeleteCmnd( this );
            effTransfer( this );
            evActProcess++;
            actCnt = 0;
            break;
        case 1:
            transrate -= 0.02f;
            if ( transrate < 0.0f )
            {
                transrate = 0.0f;
            }
            if ( actCnt++ > 140 )
            {
                if ( evActNum == 5 )
                {
                    return 1;
                }
                evActProcess++;
            }
            break;
        }
        break;
    case 3:
        switch ( evActProcess )
        {
        case 0:
            transrate = 0.0f;
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
            evActProcess++;
            break;
        case 1:
            transrate += 0.02f;
            if ( transrate > 1.0f )
            {
                transrate = 1.0f;
                evActProcess++;
                actCnt = 0;
            }
            break;
        case 2:
            ccEntryCmnd( this );
            bodyHit.HitEnable();
            eventMng->entryNpcNum++;
            break;
        }
        break;
    case 6:
        if ( !evActProcess )
        {
            bodyHit.HitDisable();
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[0] ), 0 );
            transrate = 0.0f;
        }
        break;
    case 7:
        transrate = 1.0f;
        evActNum = 2;
        bodyHit.HitEnable();
        break;
    case -3:
        switch ( entParam.id )
        {
        case 139:
            switch ( evActProcess )
            {
            case 0:
                transrate = 1.0f;
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[5] ), 0 );
                evActProcess++;
                break;
            case 1:
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( anmTbl[6] ), 0 );
                evActProcess++;
            case 2:
                ccSeOn( 79 );
                effAfterDrain( this, 0 );
                ccSeOn( 60 );
                sceVu0CopyVector( lpos, pos );
                effVirusCrystal( lpos );
                effRemoveTrap( lpos, 103, 121 );
                evActProcess++;
                break;
            case 3:
                transrate -= 0.02f;
                if ( transrate < 0.0f )
                {
                    transrate = 0.0f;
                    evActProcess++;
                    actCnt = 0;
                }
                break;
            }
            break;
        }
        break;
    }
    ccTransPosW2M( tp, pos );
    pos[2] = ccLandHitCheck( tp, 0x20000002 );
    hitAttribute = checkHitResultAttlibute();
    return 0;
}

/*
================
ccRtownPC::whatShop
================
*/
int ccRtownPC::whatShop()
{
    char posnum[64];
    ccDummyPosChunk *dmy;
    float p[4];
    int i;
    for ( i = 0; i < 5; i++ )
    {
        if ( targetNum == merchanNum[game->GetTown()][i] )
        {
            break;
        }
    }
    shopNum = -1;
    switch ( i )
    {
    case 0:
        strcpy( posnum, "DMY_merchant1" );
        break;
    case 1:
        strcpy( posnum, "DMY_merchant2" );
        break;
    case 2:
        strcpy( posnum, "DMY_merchant3" );
        break;
    case 3:
        strcpy( posnum, "DMY_merchant4" );
        break;
    case 4:
        strcpy( posnum, "DMY_merchant5" );
        break;
    default:
        return 0;
    }
    dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunkAdrsF( posnum, 0 );
    sceVu0CopyVector( p, dmy->pos );
    merchanDeg = ccGetDirc0( pos, p );
    shopNum = i;
    return 1;
}

/*
================
ccRtownPC::changeRoute
================
*/
void ccRtownPC::changeRoute( int changetype )
{
    unsigned int randomize;
    float pos2[4];
    navi.finishFlag = 1;
    do
    {
        randomize = ccRand() & 3;
        targetNum = markPos[randomize];
    } while ( targetNum == targetNumOld );
    targetNumStart = targetNumOld;
    targetNumOld = targetNum;
    ccNaviGetLandmarkPos( pos2, targetNum );
    navi.RouteSearchByMap( pos, pos2 );
    if ( changetype )
    {
        navi.landmark++;
    }
    navi.GetDestination( nextPos );
}

/*
================
ccRtownPC::returnRoute
================
*/
void ccRtownPC::returnRoute()
{
    int markNum;
    int step;
    float pos2[4];
    navi.finishFlag = 1;
    ccNaviGetLandmarkPos( pos2, targetNumStart );
    if ( navi.landmark < 2 )
    {
        step = 1;                            // recorded, nothing reads it
    }
    markNum = targetNumStart;
    targetNum = markNum;
    targetNumStart = targetNumOld;
    targetNumOld = targetNum;
    pos[3] = 1.0f;
    navi.RouteSearchByMap( pos, pos2 );
    navi.landmark++;
    navi.GetDestination( nextPos );
}

/*
================
rtpcCheckNote
================
*/
static void rtpcCheckNote( ccAnmNote *note )
{
    ccCharBaseParam *bp = 0;                 // recorded, nothing reads it

    switch ( note->event )
    {
    case 1:
    case 2:
        ccSeSetParamPC( note->param, rtpcPtr, rtpcPtr->ccsType );
        ccEffPawSmoke( rtpcPtr, rtpcPtr->walkSpd );
        break;
    }
}

/*
================
rTownNPCInfluence
================
*/
static void rTownNPCInfluence( ccChar *p )
{
    ccRtownPC *rt;
    rt = (ccRtownPC *)p;
    switch ( rt->affectType )
    {
    case 15:
        rt->actNum = 2;
        rt->actProcess = 0;
        break;
    case 14:
        rt->actNum = 2;
        rt->actProcess = 0;
        if ( rt->thinkType )
        {
            talkFlagChatPC = 1;
        }
        break;
    case 0:
        if ( !rt->thinkType )
        {
            rt->actNum = 3;
            rt->actProcess = 0;
        }
        else
        {
            rt->actNum = 5;
            rt->actProcess = 1;
            talkFlagChatPC = 0;
        }
        break;
    }
}

/*
================
ccAddRtpcWeapon
================
*/
void ccAddRtpcWeapon( int id )
{
    char *ccs;
    if ( id < 30 )
    {
        return;
    }
    if ( id > 137 && id < 159 )
    {
        return;
    }
    if ( id < 128 )
    {
        ccs = rtpcWeaponName[ccRtpcWeaponNo( id )];
    }
    else if ( id <= 137 )
    {
        return;
    }
    else if ( id >= 159 && id < 168 )
    {
        ccs = tvpcWeaponName[ccTvpcWeaponNo( id )];
    }
    else
    {
        return;
    }
    if ( *ccs )
    {
        ccAddFileListName( 7, ccs );
    }
}


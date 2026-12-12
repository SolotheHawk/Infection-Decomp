// loaddisp.cpp -- the loading screen (ccLoadDisp): setup, per-frame display, and the loading thread.

#include "source/loaddisp.h"
#include "source/mother.h"
#include "system/libccs2.h"
#include "system/font.h"
#include "source/camera.h"
#include "source/sndSYS.h"
#include "system/syslayer.h"
#include "source/stream.h"
#include "system/thread.h"
#include "source/world_man.h"
#include <string.h>

static ccLoadDisp *ld;

// The loading screen's name tables (initialised in retail). The 2-byte entries are Shift-JIS tags, kept as raw bytes.
// townNameTbl holds three entries per town (name, sub-name, tag): townSetup indexes it with towntype * 3.
static char *serverNameTbl[5] =
{
    "\x83\xa2", "\x83\xa6", "\x83\xa9", "\x83\xb0", "\x83\xb6"
};
static char *townNameTbl[15] =
{
    "Aqua Capital", "Mac Anu", "\x83\xa2",
    "Highland City", "Dun Loireag", "\x83\xa6",
    "Cultural City", "Carmina Gadelica", "\x83\xa9",
    "Aerial City", "Fort Ouph", "\x83\xb0",
    "Relic City", "Lia Fail", "\x83\xb6"
};

// invented name: the ccSprite-typed twin of font.h's SetFontRGB (that one takes ccFont *, and this unit's
// sprites are ccKanji). The bytes are the same expression; it belongs in sprite.h beside ccSprite.
static inline void SetSpriteRGB( ccSprite *s, unsigned long col )
{
    s->color[0][0] = ( col & 0xff ) | ( ( col & 0xff00 ) << 24 );
    s->color[0][1] = ( s->color[0][1] & 0xffffffff00000000 ) | ( ( col & 0xff0000 ) >> 16 );
}

// invented name: the ccSprite-typed twin of font.h's SetFontColor (a ccSpriteColorTable index)
static inline void SetSpriteColor( ccSprite *s, int idx )
{
    SetSpriteRGB( s, ccSpriteColorTable[idx] );
}

// invented name: the ccSprite-typed twin of font.h's SetFontPos (places the sprite)
static inline void SetSpritePos( ccSprite *s, float x, float y )
{
    s->dx = x;
    s->dy = y;
}

// invented name: stores the layer a sprite is drawn on (the retail layer store is the one place a helper shows)
static inline void SetSpriteLayer( ccSprite *s, ccLayer *l )
{
    s->layer = l;
}

// invented name: the alpha half of the sprite colour word (color[0][1] keeps its low byte, the alpha lands above it)
static inline void SetSpriteAlpha( ccSprite *s, int a )
{
    s->color[0][1] = ( s->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
}

/*
================
ccLoadDisp::~ccLoadDisp
================
*/
ccLoadDisp::~ccLoadDisp()
{
    switch ( loadType )
    {
    case 0:
        delete kanji[0];
        delete kanji[1];
        delete kanji[3];
        delete kanji[4];
        delete wakuMask;
        break;
    case 1:
        delete kanji[0];
        delete kanji[1];
        delete kanji[2];
        delete kanji[3];
        delete kanji[4];
        delete wakuMask;
        break;
    case 2:
        break;
    }
    delete loadLayer;
    delete backLayer;
    delete backAnm;
    loadDispFlag = 0;
}

/*
================
ccLoadDispInit
================
*/
#ifdef NON_MATCHING // 0019ad70 ccLoadDispInit__Fv OPEN: 472 of 505 words, control flow (branches 44/52) and frame 80 vs 48: retail expands the object block four times, this unit has one shared helper
// invented name: the layer each loading object gets (the four start-up branches share this block in retail)
static inline ccLayer *NewLoadLayer()
{
    ccLayer *l = new ccLayer;
    if ( l )
    {
        l->Init( 0xff, 0 );
    }
    return l;
}

// invented name: the loading object and everything it owns, built by every start-up branch
static inline ccLoadDisp *NewLoadDispObj()
{
    ccLoadDisp *p = new ccLoadDisp;
    if ( p )
    {
        p->loadLayer = NewLoadLayer();
        p->backLayer = NewLoadLayer();
        p->back = ccStream::GetCCSAdrs( "xdl_load" );
        p->backAnm = new ccAnm;
        // GetChunkAdrsF returns the base chunk type; retail passes it to SetAnm unchanged (no typed accessor in the headers)
        p->backAnm->SetAnm( (ccAnmChunk *)p->back->GetChunkAdrsF( "ANM_xdl_lod1", 0 ), 0 );
        p->backAnm->SetFogSw( 0 );
        p->alpha = 0;
        p->loadDispFlag = 1;
    }
    return p;
}

ccTscb *ccLoadDispInit()
{
    if ( game == 0 )
    {
        return 0;
    }
    if ( game->area == 2 )
    {
        if ( game->areaPrev == 0 && worldman->GetFieldType() == 4 && game->dungeon == 0 )
        {
            if ( strPtr != 0 )
            {
                return 0;
            }
            ld = NewLoadDispObj();
            ld->loadType = 1;
            ld->setupInit();
            ld->fieldSetup();
            ld->serverSetup();
        }
        else
        {
            ld = NewLoadDispObj();
            ld->loadType = 2;
        }
    }
    else if ( game->area == 1 )
    {
        if ( game->areaPrev == 0 )
        {
            if ( strPtr != 0 )
            {
                return 0;
            }
            if ( game->field == 8 )
            {
                return 0;
            }
            ld = NewLoadDispObj();
            ld->loadType = 1;
            ld->setupInit();
            ld->fieldSetup();
            ld->serverSetup();
        }
        else
        {
            if ( game->areaPrev != 2 )
            {
                return 0;
            }
            ld = NewLoadDispObj();
            ld->loadType = 2;
        }
    }
    else
    {
        if ( game->area != 0 )
        {
            return 0;
        }
        ld = NewLoadDispObj();
        ld->loadType = 0;
        ld->setupInit();
        ld->townSetup();
        ld->serverSetup();
    }
    return ccStartThread( ccLoadDispTh, 0x11, 0x1000 );
}
#endif

/*
================
ccLoadDisp::setupInit
================
*/
#ifdef NON_MATCHING // 0019b560 setupInit__10ccLoadDispFv MATCH-PENDING: stand-in helper SetSpriteLayer in this unit (its home is sprite.h, off-limits); bytes exact
void ccLoadDisp::setupInit()
{
    switch ( loadType )
    {
    case 0:
    case 1:
        waku = ccStream::GetCCSAdrs( "xdl_tit" );
        wakuMask = new ccMask( 64, 64 );
        SetSpriteLayer( wakuMask, loadLayer );
        wakuMask->SetTex( "xdl_tit", "TEX_xdl_tit", 1 );
        break;
    case 2:
        break;
    }
}
#endif

/*
================
ccLoadDisp::townSetup
================
*/
#ifdef NON_MATCHING // 0019b620 townSetup__10ccLoadDispFv OPEN: 99 of 102 words, inline/call set: new ccKanji calls __ct__7ccKanjiFv (font.h, see report), Init runs on the new temporary (retail stores it after Init)
void ccLoadDisp::townSetup()
{
    int towntype;                            // v0
    int i;                                   // s0

    for ( i = 0; i < 2; i++ )
    {
        kanji[i] = new ccKanji;
        if ( kanji[i] )
        {
            kanji[i]->Init( 3, 10 );
        }
        kanji[i]->layer = loadLayer;
        kanji[i]->kt = 2;
    }
    towntype = worldman->GetTownType();
    strcpy( dest1, townNameTbl[towntype * 3] );
    strcpy( dest2, townNameTbl[towntype * 3 + 1] );
    x1 = 256.0f - (float)ccKanjiStrWidth( dest1, 2 ) / 2.0f;
    y1 = 168.0f;
    x2 = 256.0f - (float)ccKanjiStrWidth( dest2, 2 ) / 2.0f;
    y2 = 196.0f;
    loadType = 0;
}
#endif

/*
================
ccLoadDisp::serverSetup
================
*/
#ifdef NON_MATCHING // 0019b7b0 serverSetup__10ccLoadDispFv OPEN: 64 of 67 words, inline/call set: new ccKanji calls __ct__7ccKanjiFv (font.h, see report), Init runs on the new temporary; sx/sy are stored as integer bits in retail
void ccLoadDisp::serverSetup()
{
    int i;                                   // s0

    for ( i = 3; i < 5; i++ )
    {
        kanji[i] = new ccKanji;
        if ( kanji[i] )
        {
            kanji[i]->Init( 3, 10 );
        }
        kanji[i]->layer = loadLayer;
        kanji[i]->kt = 2;
    }
    strcpy( svname1, serverNameTbl[game->server] );
    strcpy( svname2, "Server" );
    sx = 365.0f;
    sy = 40.0f;
}
#endif

/*
================
ccLoadDisp::fieldSetup
================
*/
#ifdef NON_MATCHING // 0019b8b0 fieldSetup__10ccLoadDispFv OPEN: 39 of 104 words, inline/call set: the same kanji loop as serverSetup (new ccKanji ctor from font.h, Init on the new temporary)
void ccLoadDisp::fieldSetup()
{
    char *strC;                              // s3
    WORDPARAM *paramC;                       // v0
    char *strB;                              // s2
    WORDPARAM *paramB;                       // v0
    char *strA;                              // s0
    WORDPARAM *paramA;                       // v0
    int i;                                   // s0

    for ( i = 0; i < 3; i++ )
    {
        kanji[i] = new ccKanji;
        if ( kanji[i] )
        {
            kanji[i]->Init( 3, 10 );
        }
        kanji[i]->layer = loadLayer;
        kanji[i]->kt = 2;
    }
    paramA = worldman->GetWordParamPtr( worldman->A );
    strA = paramA->word;
    paramB = worldman->GetWordParamPtr( worldman->B );
    strB = paramB->word;
    paramC = worldman->GetWordParamPtr( worldman->C );
    strC = paramC->word;
    strcpy( dest1, strA );
    strcat( dest1, " " );
    strcat( dest1, strB );
    strcat( dest1, " " );
    strcat( dest1, strC );
    x1 = 256.0f - (float)ccKanjiStrWidth( dest1, 2 ) / 2.0f;
    y1 = 182.0f;
    loadType = 1;
}
#endif

/*
================
ccLoadDisp::allDisp
================
*/
#ifdef NON_MATCHING // 0019ba50 allDisp__10ccLoadDispFi OPEN: 86 of 160 words, register/schedule and size: retail keeps wakuMask in a0 across the sprite stores, and its else branch is 12 words shorter
void ccLoadDisp::allDisp( int sw )
{
    switch ( sw )
    {
    case 0:
        alpha += 8;
        if ( alpha > 128 )
        {
            alpha = 128;
        }
        break;
    case 1:
        alpha = 128;
        break;
    case 2:
        ld->alpha -= 8;
        if ( ld->alpha < 0 )
        {
            ld->alpha = 0;
        }
        break;
    }

    switch ( loadType )
    {
    case 0:
        townDisp();
        serverDisp();
        break;
    case 1:
        if ( ccGetStreamCode() != 107 )
        {
            fieldDisp();
            serverDisp();
        }
        break;
    }

    if ( loadType < 2 )
    {
        if ( ccGetStreamCode() != 107 )
        {
            wakuMask->wu = 0;
            wakuMask->wv = 0;
            wakuMask->wi = 1;
            wakuMask->sx = 256.0f;
            wakuMask->sy = 128.0f;
            wakuMask->su = 256;
            wakuMask->sv = 128;
            wakuMask->dx = 56.0f;
            wakuMask->dy = 128.0f;
            wakuMask->cx = 0.0f;
            wakuMask->cy = 0.0f;
            SetSpriteAlpha( wakuMask, alpha );
            wakuMask->MakePacket( 0, 1 );

            wakuMask->wu = 0;
            wakuMask->wv = 2048;
            wakuMask->wi = 1;
            wakuMask->sx = 144.0f;
            wakuMask->sy = 128.0f;
            wakuMask->su = 144;
            wakuMask->sv = 128;
            wakuMask->dx = 312.0f;
            wakuMask->dy = 128.0f;
            wakuMask->cx = 0.0f;
            wakuMask->cy = 0.0f;
            SetSpriteAlpha( wakuMask, alpha );
            wakuMask->MakePacket( 0, 1 );
            wakuMask->SendPacketS();
        }
    }
}
#endif

/*
================
ccLoadDisp::townDisp
================
*/
#ifdef NON_MATCHING // 0019bca0 townDisp__10ccLoadDispFv MATCH-PENDING: stand-in helpers SetSpriteRGB, SetSpriteColor, SetSpriteAlpha, SetSpritePos in this unit (home is sprite.h, off-limits); bytes exact
void ccLoadDisp::townDisp()
{
    SetSpriteColor( kanji[0], 7 );
    SetSpriteAlpha( kanji[0], alpha );
    SetSpritePos( kanji[0], x1, y1 );
    kanji[0]->Disp( dest1, -1, 1.0f, 1.0f );

    SetSpriteColor( kanji[1], 7 );
    SetSpriteAlpha( kanji[1], alpha );
    SetSpritePos( kanji[1], x2, y2 );
    kanji[1]->Disp( dest2, -1, 1.0f, 1.0f );
}
#endif

/*
================
ccLoadDisp::fieldDisp
================
*/
#ifdef NON_MATCHING // 0019bdf0 fieldDisp__10ccLoadDispFv MATCH-PENDING: stand-in helpers SetSpriteColor, SetSpriteAlpha, SetSpritePos in this unit (home is sprite.h, off-limits); bytes exact
void ccLoadDisp::fieldDisp()
{
    SetSpriteColor( kanji[0], 7 );
    SetSpriteAlpha( kanji[0], alpha );
    SetSpritePos( kanji[0], x1, y1 );
    kanji[0]->Disp( dest1, -1, 1.0f, 1.0f );
}
#endif

/*
================
ccLoadDisp::serverDisp
================
*/
#ifdef NON_MATCHING // 0019bea0 serverDisp__10ccLoadDispFv MATCH-PENDING: stand-in helpers SetSpriteColor, SetSpriteAlpha, SetSpritePos in this unit (home is sprite.h, off-limits); bytes exact
void ccLoadDisp::serverDisp()
{
    switch ( game->server )
    {
    case 0:
        SetSpriteColor( kanji[3], 2 );
        SetSpriteColor( kanji[4], 2 );
        break;
    case 1:
        SetSpriteColor( kanji[3], 1 );
        SetSpriteColor( kanji[4], 1 );
        break;
    case 2:
        SetSpriteColor( kanji[3], 4 );
        SetSpriteColor( kanji[4], 4 );
        break;
    case 3:
        SetSpriteColor( kanji[3], 6 );
        SetSpriteColor( kanji[4], 6 );
        break;
    case 4:
        SetSpriteColor( kanji[3], 5 );
        SetSpriteColor( kanji[4], 5 );
        break;
    }
    SetSpriteAlpha( kanji[3], alpha );
    SetSpritePos( kanji[3], sx, sy );
    kanji[3]->Disp( svname1, -1, 1.0f, 1.0f );

    SetSpriteAlpha( kanji[4], alpha );
    SetSpritePos( kanji[4], sx + 24.0f, sy );
    kanji[4]->Disp( svname2, -1, 1.0f, 1.0f );
}
#endif

/*
================
ccLoadDispThDel
================
*/
void ccLoadDispThDel( void * )
{
    delete ld;
    ld = 0;
}

/*
================
ccLoadDispTh
================
*/
#ifdef NON_MATCHING // 0019c290 ccLoadDispTh__FPv OPEN: 65 of 101 words, register/schedule and control flow: retail keeps ld in s1 across the first call and lays the wait loop out with its test at the bottom
void ccLoadDispTh( void *data )
{
    int i;                                   // s1
    ccTscb *tsm;                             // s0

    tsm = (ccTscb *)data;
    tsm->name = "LOAD DISP";
    tsm->mask |= 2;
    tsm->func = ccLoadDispThDel;
    tsm->tmng = 0;
    while ( !ccSnd->gameStart )
    {
        ccBreathThread( 1 );
        ld->allDisp( 0 );
        if ( ccGetStreamCode() != 107 )
        {
            worldman->SetActiveLayer( 0 );
            ld->backAnm->Animate();
            ld->backAnm->Draw();
        }
    }
    if ( ld->loadType < 2 )
    {
        for ( i = 0; i < 30; i++ )
        {
            ccBreathThread( 1 );
            ld->allDisp( 1 );
        }
        for ( i = 0; i < 17; i++ )
        {
            ccBreathThread( 1 );
            ld->allDisp( 2 );
        }
    }
    ccBreathThread( 2 );
    delete ld;
    ld = 0;
    ccDeleteThread( tsm );
}
#endif

/*
================
ccLoadDispCheck
================
*/
int ccLoadDispCheck()
{
    if ( ld )
    {
        return ld->loadDispFlag;
    }
    return 0;
}


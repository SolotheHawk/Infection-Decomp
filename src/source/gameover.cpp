// gameover.cpp -- the game-over screen: its thread and the TV noise effect (ccGameOverNoise)

#include <stdlib.h>

#include "source/gameover.h"
#include "source/calc.h"
#include "source/filelib.h"
#include "source/camera.h"
#include "source/dungeon.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/sndlib.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/sysview.h"
#include "system/syslayer.h"
#include "system/thread.h"
#include "system/system.h"

// the files the game over screen loads
static ccFileList GameOverFileList[] =
{
    { 1, "OVER.CCS" },
    { -1, 0 },
};

/*
================
ccAddRequestFileListGameOver
================
*/
void ccAddRequestFileListGameOver()
{
    ccLoadFLAdd( GameOverFileList );
}

/*
================
ccThGameOverDelete
================
*/
static void ccThGameOverDelete( void *data )
{
    ccGameOverNoise *noiz;

    noiz = (ccGameOverNoise *)data;
    delete noiz;
}

/*
================
ccThGameOver
================
*/
#ifdef NON_MATCHING // 00516a80 ccThGameOver__FP6ccTscb OPEN: 16 of 169 words, register: retail keeps the new ccDrawPacketCtrl in s1 as well as at 108(sp), this build reloads it from the stack
// Parked: retail expands an inline ccLayer constructor (packetCtrl, sort.root = 0, Init( 129, 0 ));
// it would belong in syslayer.h. ccLayerX stands in for it (ccLayer() empties the sort list);
// 16 words differ (the stand-in's
// temporaries: retail keeps the new result in s1 and tests it directly). Tried in syslayer.h:
// ccLayer( short pri, ccView *view ) { sort.root = 0; Init( pri, view ); }: 77 words (size differs,
// frame 96 for retail's 112: retail keeps the object on the stack at sp+108 inside the constructor,
// as a nested inline would).
struct ccLayerX : public ccLayer
{
    ccLayerX()
    {
        Init( 129, 0 );
    }
};

void ccThGameOver( ccTscb *tscb )
{
    ccLayer *OverLay;
    ccStream *ccsc;
    ccAnm *over;
    int Wait;
    int AnmSW;
    unsigned char MainSW;
    int br;
    ccGameOverNoise *GOnoiz;

    tscb->name = "GAME OVER";
    tscb->mask |= 3;
    GOnoiz = new ccGameOverNoise;
    tscb->func = ccThGameOverDelete;
    tscb->tmng = GOnoiz;
    for ( br = 0; br < 180; br++ )
    {
        tscb->Breath( 1 );
    }
    MainSW = 1;
    AnmSW = 0;
    while ( MainSW )
    {
        tscb->Breath( 1 );
        MainSW = GOnoiz->Main();
    }
    tscb->param[0] = 1;
    while ( tscb->param[0] < 2 )
    {
        tscb->Breath( 1 );
    }
    for ( Wait = 0; Wait < 40; Wait++ )
    {
        tscb->Breath( 1 );
    }
    ccsc = ccStream::GetCCSAdrs( "over" );
    OverLay = new ccLayerX;
    over = new ccAnm;
    over->SetAnm( ccsc, "ANM_xdggame0", 0 );
    over->SetFogSw( 0 );
    ccLayer::active = OverLay;
    while ( !AnmSW )
    {
        tscb->Breath( 1 );
        AnmSW = over->AnimateForward();
        over->Draw();
    }
    delete over;
    delete OverLay;
    tscb->mask &= ~1;
    ccOpenGameOverMenu();
}
#endif

/*
================
ccGameOverNoise::Main
================
*/
unsigned char ccGameOverNoise::Main()
{
    if ( MainSW )
    {
        NOISE();
        TV();
    }
    else
    {
        NOISE();
    }
    return MainSW;
}

/*
================
ccGameOverNoise::NOISE
================
*/
#ifdef NON_MATCHING // 00516d90 NOISE__15ccGameOverNoiseFv OPEN: 110 of 202 words (most are shifted branches), one word longer than retail: retail adds 1080 to worldman before indexing, this build indexes first
// 1 word off in case 3: retail forms the address of worldman->dungeon (addiu a0,v0,1080), then
// indexes it; the plain subscript indexes straight from worldman
void ccGameOverNoise::NOISE()
{
    int ran;
    DUNGEON *dng;

    switch ( NoiseAct )
    {
    case 0:
        break;
    case 1:
        if ( noiztime == 0 )
        {
            ran = abs( ccRand() % 8 );
            if ( ran < 4 )
            {
                Noise2();
            }
        }
        if ( NoiseCount++ == 50 )
        {
            NoiseAct = 2;
            NoiseCount = 0;
        }
        break;
    case 2:
        if ( noiztime == 0 )
        {
            ran = abs( ccRand() % 8 );
            if ( ran < 4 )
            {
                Noise3();
            }
        }
        if ( NoiseCount++ == 40 )
        {
            NoiseAct = 3;
            NoiseCount = 0;
        }
        break;
    case 3:
        ccSetBGColor( ccSys, 0 );
        if ( game->area == 2 )
        {
            dng = worldman->dungeon[game->dungeon];
            if ( dng )
            {
                dng->fog = 0;
            }
        }
        Noise();
        NoiseAct = 0;
        NoiseCount = 0;
        S_Sw = 1;
        break;
    case 4:
        if ( noiztime == 0 )
        {
            ran = abs( ccRand() % 8 );
            if ( ran < 2 )
            {
                Noise4();
            }
        }
        break;
    }
    if ( noiztime > 0 )
    {
        if ( noiztime % 10 == 1 && S_Sw == 0 )
        {
            ccSeOn( 94 );
        }
        if ( RnSW <= 0 )
        {
            RnSW = abs( ccRand() % 50 );
        }
        if ( BsSW <= 0 )
        {
            BsSW = abs( ccRand() % 50 );
        }
        if ( RnSW >= 0 )
        {
            noiz->SetNoizRn( 1 );
        }
        noiz->Draw();
        noiztime--;
        RnSW--;
        BsSW--;
    }
}
#endif

/*
================
ccGameOverNoise::TV
================
*/
void ccGameOverNoise::TV()
{
    switch ( S_Sw )
    {
    case 0:
        break;
    case 1:
        StretchTV_Y();
        break;
    case 5:
        StretchTV_X();
        break;
    case 6:
        StretchTV_Init();
        break;
    default:
        S_Sw++;
        break;
    }
}

/*
================
ccGameOverNoise::Noise
================
*/
void ccGameOverNoise::Noise()
{
    noiztime = abs( ccRand() % 120 ) + 30;
    noiz->SetNoizBr( noiztime );
    noiz->SetNoizBs( noiztime );
    noizSW = 1;
}

/*
================
ccGameOverNoise::Noise2
================
*/
void ccGameOverNoise::Noise2()
{
    noiztime = abs( ccRand() % 10 );
    noiz->SetNoizBs( noiztime );
    noizSW = 1;
}

/*
================
ccGameOverNoise::Noise3
================
*/
void ccGameOverNoise::Noise3()
{
    noiztime = abs( ccRand() % 10 );
    noiz->SetNoizBr( noiztime );
    noiz->SetNoizBs( noiztime );
    noizSW = 1;
}

/*
================
ccGameOverNoise::Noise4
================
*/
void ccGameOverNoise::Noise4()
{
    noiztime = abs( ccRand() % 10 ) + 20;
    noiz->SetNoizBs( noiztime );
    noizSW = 1;
}

/*
================
ccGameOverNoise::StretchTV_Y
================
*/
#ifdef NON_MATCHING // 00517330 StretchTV_Y__15ccGameOverNoiseFv OPEN: 47 of 101 words, order: retail loads the 164 member before sysLayer, and materializes the float constants in another order; `uninit` set 6,12 leaves 4: the member order
// argument load order only: retail loads SF1 before &sysLayer, and the 1.0f for SetFrame before 0.0f
void ccGameOverNoise::StretchTV_Y()
{
    int Ay2;

    Ay2 = Ay >> 1;
    if ( Ay2 == 0 )
    {
        Ay2 = 1;
    }
    Ay = Ay - Ay2;
    if ( Ay == 1 )
    {
        S_Sw++;
        FlashSW = 1;
        ccSeOn( 90 );
    }
    Cy = ( 384 - Ay ) / 2;
    as = (float)Ay / 384.0f;
    as2 = 0.857142866f * as;
    if ( FlashSW && 0.5 > as )
    {
        SF1->layer = &sysLayer;
        SF1->EntryFlash( 6, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
        FlashSW = 0;
    }
    SF1->SendPacket();
    view->SetFrame( 0.0f, (float)Cy, 512.0f, (float)Ay, 256.0f, (float)Ay / 2.0f, 1.0f, as );
}
#endif

/*
================
ccGameOverNoise::StretchTV_X
================
*/
void ccGameOverNoise::StretchTV_X()
{
    int Ax2;

    Ax2 = Ax >> 2;
    if ( Ax2 == 0 )
    {
        Ax2 = 1;
    }
    // written out: "Ax -= Ax2" reloads Ax after the Ax2 test; retail subtracts the value it already holds
    Ax = Ax - Ax2;
    if ( Ax == 1 )
    {
        S_Sw = 6;
    }
    Cx = ( 512 - Ax ) / 2;
    as = (float)Ax / 512.0f;
    view->SetFrame( (float)Cx, (float)Cy, (float)Ax, (float)Ay, (float)Ax / 2.0f, (float)Ay / 2.0f, 1.0f, as );
}

/*
================
ccGameOverNoise::StretchTV_Init
================
*/
void ccGameOverNoise::StretchTV_Init()
{
    MainSW = 0;
    NoiseAct = 4;
}

/*
================
ccGameOverNoise::InitData
================
*/
void ccGameOverNoise::InitData()
{
    MainSW = 1;
    noiztime = 0;
    noizSW = 0;
    S_Sw = 0;
    RnSW = 0;
    BsSW = 0;
    FlashSW = 1;
    view = sysLayer.view;
    Ax = 512;
    Ay = 384;
    Cx = 0;
    Cy = 0;
    h = 384.0f;
    w = 512.0f;
    as = 0.0f;
    as2 = 0.0f;
    SF1 = new ccScFade;
    noiz = new ccNoiz;
    NoiseAct = 1;
    NoiseCount = 0;
    GetLayerState( view, &Srect );
}

/*
================
ccGameOverNoise::GetLayerState
================
*/
void ccGameOverNoise::GetLayerState( ccView *view, FrameRECT *rect )
{
    rect->scx = view->scx;
    rect->scy = view->scy;
    rect->ay = view->ay;
    rect->ax = view->ax;
    rect->cy = view->cy;
    rect->cx = view->cx;
    rect->y = view->y;
    rect->x = view->x;
    rect->w = view->w;
    rect->h = view->h;
}

/*
================
ccGameOverNoise::ccGameOverNoise
================
*/
ccGameOverNoise::ccGameOverNoise()
{
    InitData();
}

/*
================
ccGameOverNoise::~ccGameOverNoise
================
*/
ccGameOverNoise::~ccGameOverNoise()
{
    view->SetFrame( Srect.x, Srect.y, Srect.w, Srect.h, Srect.cx, Srect.cy, Srect.ax, Srect.ay );
    delete SF1;
    delete noiz;
}


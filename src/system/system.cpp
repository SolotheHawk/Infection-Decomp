// system.cpp -- the engine's set-up, its frame loop, the screen modes and the display's DMA

#include "system/system.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/sysdrawenv.h"
#include "system/sysmemi.h"
#include "system/syspcm.h"
#include "system/font.h"
#include "sdk/libvu0.h"
#include "sdk/libgraph.h"
#include "sdk/libdma.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/sifdev.h"
#include "sdk/sifrpc.h"
#include "sdk/libsd.h"

// SDK functions and linker labels no header declares yet
extern "C"
{
int sceDevVif0Reset( void );
int sceDevVu0Reset( void );
void sceGsResetPath( void );
int sceDmaReset( int mode );
int AddIntcHandler( int cause, int ( *handler )( int ), int next );
int EnableIntc( int cause );
int iDisableDmac( int dmac_ch );
int iEnableDmac( int dmac_ch );
void iFlushCache( int operation );
void sceGsSetHalfOffset( sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff );
void sceGsSwapDBuff( sceGsDBuff *db, int id );
void sceGsSetDefDBuff( sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear );
void sceGsResetGraph( short mode, short inter, short omode, short ffmode );
}

// the VU microprograms (the linker's labels)
extern unsigned int mcVu0_Top[];
extern unsigned int ccInitDL_dsmS[];
extern unsigned int ccInitDL_dsmE[];

// EE timer 0, DMA channel 1 (VIF1) and the GS privileged registers
#define T0_COUNT    ( (volatile unsigned int *)0x10000000 )
#define T0_MODE     ( (volatile unsigned int *)0x10000010 )
#define D1_CHCR     ( (volatile unsigned int *)0x10009000 )
#define D1_MADR     ( (volatile unsigned int *)0x10009010 )
#define D1_QWC      ( (volatile unsigned int *)0x10009020 )
#define D1_TADR     ( (volatile unsigned int *)0x10009030 )
#define GS_DISPFB1  ( (volatile unsigned long *)0x12000070 )
#define GS_DISPLAY1 ( (volatile unsigned long *)0x12000080 )


float ccDefAmbientColor[4] = { 0.35f, 0.35f, 0.35f, 0.0f };
float ccDefLightColor[4] = { 0.65f, 0.65f, 0.65f, 0.0f };
float ccDefBlackColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
float col255to1Vector[4] = { 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f };
float FZeroVector[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
float FZeroPosition[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
ccChunkIndex nullTexIndex = { 0, "NULL", 0x300 };
ccChunkIndex nullClutIndex = { 0, "NULL", 0x400 };
float lightVector[4] = { 0.0f, 0.0f, -1.0f, 0.0f };
float clipx = 320.0f;
float clipy = 240.0f;
static INTCList IntcList[1] = { { 0, 0 } };
ccDrawEnv *cc3d;
ccSystem *ccSys;
unsigned char dma1trans;
unsigned int tick;
static unsigned char padDeviceFlag;
static short interMode;
#ifdef NON_MATCHING // 00375100 __sinit_system.cpp OPEN: 58 of 59 words, inline/call set: ccPcmSound has no inline constructor in syspcm.h
ccLayer sysLayer;
ccPcmSound sysPcmSound;
#endif

static void ccRefrashDL();

// invented name: the height in GS pages of a buffer of the pixel format
static inline short ccPageHeight( int psm, int h )
{
    short ph;

    if ( psm != 58 && psm != 50 && psm != 10 && psm != 2 )
    {
        ph = ( h + 31 ) / 32;
    }
    else
    {
        ph = ( h + 63 ) / 64;
    }
    return ph;
}

// invented name: the number of GS pages a buffer of the pixel format takes
static inline int ccPageNum( int psm, int w, int h )
{
    short pw = ( w + 63 ) / 64;
    short ph = ccPageHeight( psm, h );

    return pw * ph;
}

// invented name: takes back the unanswered vibration requests of a pad
static inline void ccPadStepActuater( ccPad *pad )
{
    while ( pad->actCtrlNum > 0 && pad->actCtrl[pad->actCtrlNum].time == 0 )
    {
        pad->actCtrlNum--;
    }
    if ( pad->actCtrlNum > 0 )
    {
        int time = pad->actCtrl[pad->actCtrlNum].time;

        time -= ccSys->GetFrameRate();
        if ( time < 0 )
        {
            time = 0;
        }
        pad->actCtrl[pad->actCtrlNum].time = time;
    }
}

// invented name: empties every layer's packet lists for the next frame
static inline void ccLayerRefreshAll()
{
    ccLayer *layer;

    for ( layer = ccLayer::root; layer; layer = layer->next )
    {
        layer->Refresh();
    }
}

// invented name: gives every view its frame again
static inline void ccViewResetFrame()
{
    ccView *view;

    for ( view = ccView::root; view; view = view->next )
    {
        view->SetFrame( view->x, view->y, view->w, view->h, view->cx, view->cy, view->ax, view->ay );
    }
}

/*
================
DmacVIF1
================
*/
static void DmacVIF1()
{
    unsigned int dStat;
    unsigned int d1chcr;
    unsigned int id;
    unsigned int irq;
    unsigned int asp;
    ccDmaFuncTag *ft;

    dStat = *D_STAT;
    if ( dStat & 0x4000 )
    {
        return;
    }
    if ( dStat & 0x2000 )
    {
        return;
    }
    if ( dStat & 0x8000 )
    {
        return;
    }
    d1chcr = *D1_CHCR;
    id = ( d1chcr >> 24 ) & 0x70;
    irq = ( d1chcr >> 31 ) & 1;
    asp = ( d1chcr >> 4 ) & 3;
    if ( irq == 1 )
    {
        return;
    }
    if ( !( id == 0x50 && asp == 2 ) && !( id == 0x60 && asp == 0 ) )
    {
        if ( id != 0x70 && id != 0 )
        {
            return;
        }
    }
    else
    {
        return;
    }
    ft = (ccDmaFuncTag *)( *D1_MADR - 16 );
    if ( !ft->dmaTag.next )
    {
        ccSys->vif1Pcount = *T0_COUNT;
        iDisableDmac( 1 );
        dma1trans = 0;
        ccExitHandler();
        return;
    }
    if ( ft->dmaTag2.p[0] )
    {
        ( (void ( * )( void * ))ft->dmaTag2.p[0] )( (void *)ft->dmaTag2.p[1] );
    }
    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (unsigned int)ft->dmaTag2.next & 0x0fffffff;
    iFlushCache( 0 );
    *D1_CHCR = 325;
    ccExitHandler();
}

/*
================
VSyncCallBack
================
*/
static void VSyncCallBack()
{
    ccSys->frameRateCnt++;
    tick++;
    ccExitHandler();
}

/*
================
InitCCSys
================
*/
#ifdef NON_MATCHING // 00109a10 InitCCSys__Fv OPEN: 758 of 758 words, inline/call set: retail expands inline constructors and members no header has (the menu classes, ccDrawEnv, ccLayer::Init/Add/Refresh)
void InitCCSys()
{
    sceDmaChan *dma0;
    sceGsLoadImage gs_limage;
    int i;
    unsigned int *data;

    sceDevVif0Reset();
    sceDevVu0Reset();
    sceGsResetPath();
    sceDmaReset( 1 );
    sceSifInitRpc( 0 );
    sceSifInitIopHeap();
    sceSdRemoteInit();
    data = (unsigned int *)ccMalloc( 0x40000 );
    for ( int i = 0; i < 0x10000; i++ )
    {
        data[i] = 0;
    }
    for ( i = 0; i < 0x100000; i += 0x10000 )
    {
        sceGsSetDefLoadImage( &gs_limage, i / 64, 4, 0, 0, 0, 256, 256 );
        FlushCache( 0 );
        sceGsExecLoadImage( &gs_limage, (u_long128 *)data );
        sceGsSyncPath( 0, 0 );
    }
    ccFree( data );
    AddDmacHandler( 1, (int ( * )( int ))DmacVIF1, 0 );
    for ( i = 0; IntcList[i].cause; i++ )
    {
        AddIntcHandler( IntcList[i].cause, IntcList[i].handler, -1 );
        EnableIntc( IntcList[i].cause );
    }
    ccSys = new ccSystem;
    ccSys->Init();
    *T0_MODE = 131;
    *T0_COUNT = 0;
    ccSys->vif1Pcount = 0;
    ccSys->cpuPcount = 0;
    dma0 = sceDmaGetChan( 0 );
    dma0->chcr.TTE = 1;
    sceDmaSend( dma0, mcVu0_Top );
    ccDrawPacket *dl = new ccDrawPacket;
    dl->Init( 0x300000 );
    ccSys->sysPacket = dl;
    sysLayer.Init( 0, 0 );
    ccLayer::active = &sysLayer;
    ccSys->debugLayer.Init( 32766, 0 );
    ccSys->stillLayer.Init( 32767, ccSys->debugLayer.view );
    ccRefrashDL();
    ccDLSort::buffTop = (ccDLSortNode *)ccMalloc( 20480 );
    ccDLSort::buffNow = ccDLSort::buffTop;
    ccDLSort::buffEnd = (ccDLSortNode *)( (char *)ccDLSort::buffTop + 20480 );
    fontInit();
    cc3d = new ccDrawEnv;
    ccDrawEnv::active = cc3d;
}
#endif

/*
================
ccSystem::Ctrl
================
*/
void ccSystem::Ctrl()
{
    int changeScreen;

    font = fontSys;
    font->SetType( 0 );
    pad[0].directSave = pad[0].direct;
    pad[1].directSave = pad[1].direct;
    do
    {
        ccShadowPacket::SetShadowPacketAll();
        if ( stillFlag != 1 )
        {
            cpuPcount = *T0_COUNT;
        }
        do
        {
            if ( sceGsSyncPath( 0, 0 ) )
            {
                sceGsResetPath();
                dma1trans = 0;
            }
        } while ( dma1trans == 1 );
        if ( !vblankMode )
        {
            do
            {
                sceGsSyncV( 0 );
            } while ( frameRate > frameRateCnt );
        }
        *T0_COUNT = 0;
        frameRateCnt = 0;
        count++;
        changeScreen = changeScreen_hf;
        if ( !vblankMode )
        {
            if ( changeScreen >= 0 )
            {
                SetScreenModeMain();
            }
            else
            {
                FlushCache( 0 );
                SwapDoubleBuffer( page ^ 1 );
            }
        }
        fontSend( &stillLayer );
        ccLayer::AddAll( rootTagDMA1 );
        if ( changeScreen < 0 )
        {
            SendDMA();
            iEnableDmac( 1 );
        }
        ccPadStepActuater( &ccSys->pad[0] );
        ccPadStepActuater( &ccSys->pad[1] );
        ccSys->pad[0].Read();
        ccSys->pad[1].Read();
        ccRefrashDL();
        ccDLSort::buffNow = ccDLSort::buffTop;
    } while ( stillFlag == 1 );
    font = fontDef;
}

/*
================
ccRefrashDL
================
*/
#ifdef NON_MATCHING // 0010a890 ccRefrashDL__Fv OPEN: 25 of 25 words, inline/call set: retail expands ccLayer::Refresh, which syslayer.h doesn't define inline
static void ccRefrashDL()
{
    ccSys->RefrashDMA();
    ccLayerRefreshAll();
    ccDrawPacket::UnifyFreeWorkAll();
}
#endif

/*
================
ccSystem::Init
================
*/
void ccSystem::Init()
{
    ccSys->spadAdrs = 0x70000000;
    ccSys->spadWork = 0x70000000;
    ccSys->spadSw = 1;
    count = 0;
    page = 0;
    vblankMode = 0;
    changeScreen_w = 0;
    changeScreen_h = 0;
    changeScreen_hf = -1;
    stillFlag = 0;
    pMeterSW = 1;
    memStatusSW = 0;
    harfMode = 0;
    screenW = 0;
    screenH = 0;
    zbuffSw = 1;
    sbuffSw = 0;
    fbuffType = 0;
    zbuffType = 48;
    sbuffType = 48;
    bgColor = 0;
    noendThreadCnt = 0;
    gsDisplayDxOffs = 0;
    gsDisplayDyOffs = 0;
    gsDisplayDx = 0;
    gsDisplayDy = 0;
    SetScreenMode( 512, 448, 0 );
    SetScreenModeMain();
    SetFrameRate( 1 );
    dataFileDir = "cdrom0:\\DATA\\";
    ccSys->pad[0].Init( 0, 0 );
    ccSys->pad[1].Init( 1, 0 );
    padDeviceFlag = 0;
}

/*
================
ccSystem::RefrashDMA
================
*/
void ccSystem::RefrashDMA()
{
    _sceDmaTag *dp;

    dp = rootTagBuff[count & 1];
    sendTagDMA1 = dp;
    *(u_long128 *)&dp[0] = 0;
    dp[0].id = 0x30;
    dp[0].next = (_sceDmaTag *)ccInitDL_dsmS;
    dp[0].qwc = ( (unsigned int)ccInitDL_dsmE - (unsigned int)ccInitDL_dsmS + 15 ) >> 4;
    rootTagDMA1 = &dp[1];
    *(u_long128 *)&dp[1] = 0;
    dp[1].id = 0x20;
    dp[1].next = &dp[2];
    *(u_long128 *)&dp[2] = 0;
    dp[2].id = 0x70;
    *(u_long128 *)&dp[3] = 0;
    dp[3].id = 0x70;
}

/*
================
ccSystem::SendDMA
================
*/
void ccSystem::SendDMA()
{
    sendTagDMAOld = sendTagDMA1;
    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (unsigned int)sendTagDMA1 & 0x0fffffff;
    *D_STAT = 2;
    FlushCache( 0 );
    dma1trans = 1;
    DIntr();
    DPUT_D_ENABLEW( DGET_D_ENABLER() | 0x10000 );
    *D1_CHCR = 325;
    DPUT_D_ENABLEW( DGET_D_ENABLER() & 0xfffeffff );
    EIntr();
}

/*
================
ccSystem::SetDisplayOffset
================
*/
void ccSystem::SetDisplayOffset( int x, int y )
{
    gsDisplayDxOffs = x;
    gsDisplayDyOffs = y;
    x += gsDisplayDx;
    if ( x < 0 )
    {
        x = 0;
    }
    if ( x > 4095 )
    {
        x = 4095;
    }
    y += gsDisplayDy;
    if ( y < 0 )
    {
        y = 0;
    }
    if ( y > 2046 )
    {
        y = 2046;
    }
    db.disp[0].display.DX = x;
    db.disp[1].display.DX = x;
    db.disp[0].display.DY = y;
    db.disp[1].display.DY = y;
    if ( !harfMode )
    {
        fsaaInfo[0].display1.DX = x;
        fsaaInfo[1].display1.DX = x;
        fsaaInfo[0].display1.DY = y + 1;
        fsaaInfo[1].display1.DY = y + 1;
    }
}

/*
================
ccSystem::SwapDoubleBuffer
================
*/
void ccSystem::SwapDoubleBuffer( int l_page )
{
    if ( !harfMode )
    {
        *GS_DISPFB1 = *(unsigned long *)&db.disp[l_page].dispfb;
        *GS_DISPLAY1 = *(unsigned long *)&fsaaInfo[l_page].display1;
    }
    field = ( ( *GS_CSR >> 13 ) & 1 ) != 0;
    if ( harfMode )
    {
        sceGsSetHalfOffset( l_page ? &db.draw1 : &db.draw0, 2048, 2048, field ^ 1 );
    }
    sceGsSwapDBuff( &db, l_page );
    page = l_page;
}

/*
================
ccSystem::SetFrameRate
================
*/
void ccSystem::SetFrameRate( int frame )
{
    frameRate = frame;
    frameRateCnt = 0;
}

/*
================
ccSystem::GetFrameRate
================
*/
int ccSystem::GetFrameRate()
{
    return frameRate;
}

/*
================
ccSystem::SetScreenMode
================
*/
void ccSystem::SetScreenMode( unsigned short w, unsigned short h, unsigned int hf )
{
    changeScreen_w = w;
    changeScreen_h = h;
    changeScreen_hf = hf;
    vblankMode = 0;
}

/*
================
ccSystem::SetScreenModeMain
================
*/
#ifdef NON_MATCHING // 0010ad40 SetScreenModeMain__8ccSystemFv OPEN: 537 of 569 words, control flow: the buffer-address running sum (retail stores zbuffAdrs after the depth buffer's size is worked out, so w/64 is reused), interMode's sign extension and the inlined SwapDoubleBuffer's env choice
void ccSystem::SetScreenModeMain()
{
    sceGsLoadImage gs_limage;
    int tailAdrs;
    int i;
    unsigned int *clearBuff;
    int adrs;
    unsigned short fh;
    int hf;

    hf = changeScreen_hf;
    if ( changeScreen_h <= 256 )
    {
        hf = 0;
    }
    harfMode = hf;
    screenW = changeScreen_w;
    screenH = changeScreen_h;
    if ( changeScreen_h <= 256 )
    {
        fh = 256;
    }
    else
    {
        fh = 512;
    }
    displayH = fh;
    if ( hf )
    {
        fh >>= 1;
        screenH >>= 1;
    }
    screenAspect = 1.3333334f * screenH / screenW;

    fbuffAdrs[0] = 0;
    fbuffAdrs[1] = ccPageNum( fbuffType, screenW, screenH ) * 32;
    sbuffAdrs = ( zbuffAdrs = ccPageNum( fbuffType, screenW, fh ) * 64 ) + ( zbuffSw ? ccPageNum( fbuffType, screenW, fh ) * 32 : 0 );
    buffEndAdrs = adrs = sbuffAdrs + ( sbuffSw ? ccPageNum( sbuffType, screenW, fh ) * 32 : 0 );

    ccASSERT( frameBuffer.page.size == 0 );
    ccASSERT( frameBuffer.free.adrs + frameBuffer.free.size >= adrs );
    frameBuffer.free.size = frameBuffer.free.adrs + frameBuffer.free.size - adrs;
    frameBuffer.free.adrs = adrs;
    frameBuffer.page.adrs = adrs;

    if ( changeScreen_h <= 256 )
    {
        sceGsResetGraph( 0, interMode = 0, 2, 1 );
    }
    else if ( !hf )
    {
        sceGsResetGraph( 0, interMode = 1, 2, 0 );
    }
    else
    {
        sceGsResetGraph( 0, interMode = 1, 2, 1 );
    }
    sceGsSetDefDBuff( &db, fbuffType, screenW, screenH, zbuffSw ? 3 : 0, zbuffType, 1 );
    if ( !hf )
    {
        db.disp[0].dispfb.FBP = fbuffAdrs[1] >> 5;
        db.draw1.frame1.FBP = fbuffAdrs[1] >> 5;
        db.draw0.zbuf1.ZBP = db.draw1.zbuf1.ZBP = zbuffAdrs >> 5;
    }
    zbuf_1 = (unsigned long)( zbuffAdrs >> 5 ) | ( (unsigned long)fbuffType << 24 );
    db.disp[0].pmode.ALP = 0;
    db.disp[1].pmode.ALP = 0;
    FlushCache( 0 );

    SwapDoubleBuffer( page );
    sceGsSyncPath( 0, 0 );
    FlushCache( 0 );
    SwapDoubleBuffer( page ^ 1 );
    sceGsSyncPath( 0, 0 );

    clearBuff = (unsigned int *)ccMalloc( 8192 );
    for ( i = 0; i < 2048; i++ )
    {
        clearBuff[i] = 0;
    }
    tailAdrs = zbuffAdrs * 64;
    for ( adrs = 0; adrs < tailAdrs; adrs += 2048 )
    {
        sceGsSetDefLoadImage( &gs_limage, adrs / 64, 1, 0, 0, 0, 64, 32 );
        FlushCache( 0 );
        sceGsExecLoadImage( &gs_limage, (u_long128 *)clearBuff );
        sceGsSyncPath( 0, 0 );
    }
    ccFree( clearBuff );

    if ( !hf )
    {
        db.disp[0].pmode.EN1 = 1;
        db.disp[1].pmode.EN1 = 1;
        db.disp[0].pmode.ALP = 127;
        db.disp[1].pmode.ALP = 127;
        *(unsigned long *)&fsaaInfo[0].display1 = *(unsigned long *)&db.disp[0].display;
        *(unsigned long *)&fsaaInfo[1].display1 = *(unsigned long *)&db.disp[1].display;
        fsaaInfo[0].display1.DY = fsaaInfo[0].display1.DY + 1;
        fsaaInfo[1].display1.DY = fsaaInfo[1].display1.DY + 1;
    }
    gsDisplayDx = db.disp[0].display.DX;
    gsDisplayDy = db.disp[0].display.DY;
    SetDisplayOffset( gsDisplayDxOffs, gsDisplayDyOffs );
    sceGsSyncVCallback( (int ( * )())VSyncCallBack );
    ccViewResetFrame();
    changeScreen_hf = -1;
}
#endif

// __sinit_system.cpp: the compiler's static initializer for this unit's globals


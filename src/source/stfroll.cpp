// stfroll.cpp -- the staff roll: its text, links and background

#include "source/stfroll.h"
#include "source/filelib.h"
#include "source/mcard.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/calc.h"
#include "source/world_man.h"
#include "string.h"
#include "stdlib.h"
#include "system/system.h"
#include "system/sysview.h"
#include "system/thread.h"

static ccFileList stfRollFileList[4] =
{
    { 3, "stfroll1" },
    { 3, "stfroll2" },
    { 3, "stfroll3" },
    { 3, "stfroll4" },
};
static int SR_RND_FADEIN_TIME = 66;
static int SR_RND_FADEOUT_TIME = 50;
static int SR_BG_FIX_TIME = 110;
static int SR_BG_FADEIN_TIME = 50;
static int SR_BG_FADEOUT_TIME = 30;
static int SR_ONLYBG_FADEIN_TIME = 60;
static int SR_ONLYBG_FADEOUT_TIME = 96;
static int SR_ONLYBG_FIX_TIME = 90;
static char *SR_CCS_NAME;

static void ccTransCode2Name( unsigned char *outBuffer, unsigned char *inBuffer, int bufferSize );

/*
================
ccTransCode2Name
================
*/
#ifdef NON_MATCHING // 00412410 ccTransCode2Name__FPUcPUci OPEN: 76 of 86 words, register/schedule, size or frame: retail recomputes bufferSize & -2 in each copy loop's test, this build keeps it in a register from the outer test
static void ccTransCode2Name( unsigned char *outBuffer, unsigned char *inBuffer, int bufferSize )
{
    int writeIndex;
    int i;

    writeIndex = 0;
    for ( i = 0; i < ( bufferSize & ~1 ) || writeIndex < ( bufferSize & ~1 ); i++ )
    {
        if ( inBuffer[i] == 0 )
        {
            break;
        }
        if ( inBuffer[i] == '#' )
        {
            if ( inBuffer[i + 1] == '0' )
            {
                char *playerName = saveData->plName;
                int readIndex = 0;

                for ( ;; )
                {
                    if ( writeIndex >= ( bufferSize & ~1 ) || playerName[readIndex] == 0 )
                    {
                        break;
                    }
                    outBuffer[writeIndex] = playerName[readIndex];
                    readIndex++;
                    writeIndex++;
                }
                i++;
            }
            else if ( inBuffer[i + 1] == '1' )
            {
                char *playerRealName = saveData->plRealName;
                int readIndex = 0;

                for ( ;; )
                {
                    if ( writeIndex >= ( bufferSize & ~1 ) || playerRealName[readIndex] == 0 )
                    {
                        break;
                    }
                    outBuffer[writeIndex] = playerRealName[readIndex];
                    readIndex++;
                    writeIndex++;
                }
                i++;
            }
            else
            {
                outBuffer[writeIndex] = inBuffer[i];
                writeIndex++;
            }
        }
        else
        {
            outBuffer[writeIndex] = inBuffer[i];
            writeIndex++;
        }
    }
}
#endif

/*
================
ccThStaffRollDelete
================
*/
void ccThStaffRollDelete( void *data )
{
    delete (ccThStaffRollCtrl *)data;
    ccFileListDeleteOne( &stfRollFileList[volumeNum - 1] );
}

/*
================
ccThStaffRoll
================
*/
void ccThStaffRoll( void *data )
{
    ccThStaffRollCtrl *sr;
    ccTscb *tsm = (ccTscb *)data;
    char *ccsNameTbl[4] =
    {
        "stfroll1",
        "stfroll2",
        "stfroll3",
        "stfroll4",
    };

    SR_CCS_NAME = ccsNameTbl[volumeNum - 1];
    ccLoadFLAddOne( &stfRollFileList[volumeNum - 1] );
    sr = new ccThStaffRollCtrl;
    tsm->SetName( "STAFF ROLL" );
    tsm->func = ccThStaffRollDelete;
    tsm->tmng = sr;
    ccBgmPlay( 1 );
    tsm->Breath( 2 );
    do
    {
        tsm->Breath( 1 );
        sr->Main();
    } while ( sr->m_exit == 0 );
    ccBgmStop();
    tsm->param[0] = 1;
    for ( ;; )
    {
        tsm->Breath( 1 );
    }
}

// invented name: the layer its lines draw on, the system layer when there is none
inline ccLayer *ccThStaffRollCtrl::GetLayer()
{
    if ( m_layer == 0 )
    {
        return &sysLayer;
    }
    return m_layer;
}

/*
================
ccThStaffRollCtrl::ccThStaffRollCtrl
================
*/
#ifdef NON_MATCHING // 004126d0 __ct__17ccThStaffRollCtrlFv OPEN: 3 of 188 words, register/schedule: retail stores the lines' layer into the kanji before the line's m_setLayer; lines: same statements
ccThStaffRollCtrl::ccThStaffRollCtrl()
{
    ccSRDataGrp *grp;
    int y;
    int x;
    ccThStaffRollLine *lineTbl;
    int i;

    srand( ccSys->count );
    lineTbl = m_lineTbl;
    m_layer = new ccLayer( 200, 0 );
    m_layer->SetViewFrame( 0, 0, 512.0f, 384.0f );
    for ( i = 0; i < 19; i++ )
    {
        lineTbl->m_kanji->SetLayer( lineTbl->m_setLayer = GetLayer() );
        lineTbl->m_setCtrl = this;
        lineTbl->m_lineIndex = i;
        x = -262;
        lineTbl->m_x = x;
        y = i * 20 - 192;
        lineTbl->m_y = y;
        lineTbl++;
    }
    grp = g_srDataGrp;
    m_pageNum = 0;
    m_pageIndex = 0;
    for ( ;; )
    {
        if ( grp->data == 0 && grp->dataNum == 0 && grp->bgName == 0 )
        {
            break;
        }
        m_pageNum++;
        grp++;
    }
    m_bs = new ccBufferSampling;
    m_scale = 0;
    m_rot = 0;
    m_abgr = 0x40808080;
    m_rad = 0;
    m_maskBG = new ccMask( 1, 0 );
    m_maskBG->layer = m_layer;
    m_maskBackShadow = 0;
    ChangeStatus( 3 );
    ChangePage( 0 );
    m_exit = 0;
    m_stopNumRate = 44 / SR_RND_FADEIN_TIME;
    if ( m_stopNumRate == 0 )
    {
        m_stopNumRate = 1;
    }
    m_stopTimeRate = SR_RND_FADEIN_TIME / 44;
}
#endif

/*
================
ccThStaffRollCtrl::~ccThStaffRollCtrl
================
*/
ccThStaffRollCtrl::~ccThStaffRollCtrl()
{
    delete m_bs;
    delete m_maskBG;
    delete m_layer;
    if ( m_maskBackShadow != 0 )
    {
        delete m_maskBackShadow;
    }
}

/*
================
ccThStaffRollCtrl::Main
================
*/
void ccThStaffRollCtrl::Main()
{
    if ( m_pageIndex < GetPageNum() )
    {
        ccLayer::active = m_layer;
        switch ( m_status )
        {
        case 0:
            _Random();
            break;
        case 1:
            _Fix();
            break;
        case 2:
            _End();
            break;
        case 3:
            _BGOnly();
            break;
        default:
            ChangeStatus( 0 );
            break;
        }
        worldman->SetActiveLayer( 0 );
    }
}

/*
================
ccThStaffRollCtrl::ChangeStatus
================
*/
void ccThStaffRollCtrl::ChangeStatus( int s )
{
    m_status = s;
    m_count = 0;
    m_prevCount = 0;
    m_proccess = 0;
}

// invented name: sets the frame of a layer's view (retail loads the frame last to first, the layer last)
static inline void setLayerFrame( ccLayer *layer, float x, float y, float w, float h, float cx, float cy, float ax, float ay )
{
    layer->view->SetFrame( x, y, w, h, cx, cy, ax, ay );
}

// invented name: gives a full-screen mask its texture
static inline void setMaskTex( ccMask *mask, char *ccs, char *chunk )
{
    mask->SetTex( ccs, chunk, 1 );
}

/*
================
ccThStaffRollCtrl::ChangePage
================
*/
void ccThStaffRollCtrl::ChangePage( int n )
{
    char *bgName;
    ccSRDataGrp *grp;
    int pn;

    m_scale = 0;
    m_rot = 0;
    m_abgr = 0xc0808080;
    m_w = 512.0f;
    m_h = 384.0f;
    m_cx = 256.0f;
    m_cy = 192.0f;
    if ( n == 0 || n == GetPageNum() - 1 )
    {
        m_ax = 1.0f;
        m_ay = 1.0f;
    }
    else
    {
        m_ax = 5.0f;
        m_ay = 5.0f;
    }
    setLayerFrame( m_layer, 0, 0, m_w, m_h, m_cx, m_cy, m_ax, m_ay );
    m_layer->view->SetLayerCenter( m_cx, m_cy );
    m_transparency = 0;
    pn = GetPageNum();
    if ( pn <= n )
    {
        m_exit = 1;
    }
    else
    {
        bgName = g_srDataGrp[n].bgName;
        setMaskTex( m_maskBG, SR_CCS_NAME, bgName );
        m_bgTransparency = 0;
        m_pageIndex = n;
        grp = &g_srDataGrp[n];
        if ( grp->data )
        {
            ChangeStatus( 0 );
            BuildPage( n );
        }
        else
        {
            ChangeStatus( 3 );
        }
    }
}

/*
================
ccThStaffRollCtrl::BuildPage
================
*/
void ccThStaffRollCtrl::BuildPage( int page )
{
    ccThStaffRollLine *lineTbl;
    int tblNum;
    ccSRDataGrp *grp;
    ccSRData *dataTbl;
    int dataNum;
    int lineIndex;

    lineTbl = m_lineTbl;
    tblNum = 19;
    while ( tblNum-- )
    {
        lineTbl->Init();
        lineTbl++;
    }
    grp = g_srDataGrp;
    dataTbl = grp[page].data;
    dataNum = g_srDataGrp[page].dataNum;
    lineTbl = m_lineTbl;
    while ( dataNum-- )
    {
        lineIndex = dataTbl->y;
        if ( lineIndex == -1 )
        {
            lineIndex = 9;
        }
        else if ( lineIndex == -2 )
        {
            lineIndex = 18;
        }
        lineTbl[lineIndex].SetLink( dataTbl );
        dataTbl++;
    }
    tblNum = 19;
    while ( tblNum-- )
    {
        lineTbl->Build();
        lineTbl++;
    }
}

// invented name: fills a line buffer with random printable characters, '#' and '%' replaced
static inline void _MakeRandomString( char *buffer )
{
    int i;

    for ( i = 0; i < 44; i++ )
    {
        buffer[i] = abs( ccRand() ) % 94 + 33;
        if ( buffer[i] == '#' )
        {
            buffer[i] = '$';
        }
        if ( buffer[i] == '%' )
        {
            buffer[i] = '&';
        }
    }
    buffer[44] = 0;
}

/*
================
ccThStaffRollCtrl::_Random
================
*/
#ifdef NON_MATCHING // 00412e50 _Random__17ccThStaffRollCtrlFv OPEN: OPEN: 177 of 240 words, register/schedule: retail masks the inlined all-stopped test with andi 0xff and keeps the line buffer in s4 and loads SetFrame's constants after m_layer, size differs by 4 words
void ccThStaffRollCtrl::_Random()
{
    ccThStaffRollLine *line;
    int i;
    char *lineBuffer;
    float t;
    float w;
    float h;
    float cx;
    float cy;
    float ax;
    float ay;
    int stopNum;
    int allStop;

    line = m_lineTbl;
    lineBuffer = m_lineBuffer;
    t = m_transparency;
    w = m_w;
    h = m_h;
    cx = m_cx;
    cy = m_cy;
    ax = m_ax;
    ay = m_ay;
    ax -= 5.0f / SR_RND_FADEIN_TIME;
    ay -= 5.0f / SR_RND_FADEIN_TIME;
    if ( ax < 1.0f )
    {
        ax = 1.0f;
    }
    if ( ay < 1.0f )
    {
        ay = 1.0f;
    }
    m_ax = ax;
    m_ay = ay;
    t += 1.0f / SR_RND_FADEIN_TIME;
    if ( t > 1.0f )
    {
        t = 1.0f;
    }
    m_transparency = t;
    m_layer->view->SetFrame( 0, 0, w, h, cx, cy, ax, ay );
    for ( i = 0; i < 19; i++ )
    {
        _MakeRandomString( lineBuffer );
        line->m_transparency = t;
        line->Draw( lineBuffer );
        line++;
    }
    stopNum = m_stopNumRate;
    allStop = 1;
    if ( m_stopTimeRate == m_count - m_prevCount )
    {
        m_prevCount = m_count;
        line = m_lineTbl;
        for ( i = 0; i < 19; i++ )
        {
            if ( !line->IsAllStopped() )
            {
                allStop = 0;
                line->StopChar( stopNum );
            }
            line++;
        }
    }
    else if ( m_count + m_stopTimeRate > SR_RND_FADEIN_TIME )
    {
        line = m_lineTbl;
        for ( i = 0; i < 19; i++ )
        {
            if ( !line->IsAllStopped() )
            {
                line->StopChar( 44 );
            }
            line++;
        }
        allStop = 1;
    }
    m_count++;
    if ( allStop && t == 1.0f )
    {
        ChangeStatus( 1 );
        line = m_lineTbl;
        for ( i = 0; i < 19; i++ )
        {
            line->Except();
            line++;
        }
    }
}
#endif

/*
================
ccThStaffRollCtrl::_Fix
================
*/
void ccThStaffRollCtrl::_Fix()
{
    ccThStaffRollLine *line;
    ccMask *maskBG;
    float t;
    float bgt;
    int allOut = 0; // the debug info records it; nothing reads it

    line = m_lineTbl;
    t = m_transparency;
    bgt = m_bgTransparency;
    for ( int i = 0; i < 19; i++ )
    {
        line->m_transparency = 1.0f;
        line->DrawFix();
        line->m_transparency = t;
        line->Draw( 0 );
        line++;
    }
    line = m_lineTbl;
    for ( int i = 0; i < 19; i++ )
    {
        line->m_backShadowAlpha = m_bgTransparency;
        line->DrawBackShadow( m_maskBackShadow );
        line++;
    }
    maskBG = m_maskBG;
    maskBG->SetTransp( m_bgTransparency );
    maskBG->SetUV( 0, 0 );
    maskBG->SetDrawSize( 512.0f, 384.0f );
    maskBG->SetSrcSize( 512, 512 );
    maskBG->SetPos( -256.0f, -192.0f );
    maskBG->MakePacket( 0, 1 );
    maskBG->SendPacket();
    if ( t == 0 && bgt == 1.0f )
    {
        ChangeStatus( 2 );
        m_transparency = 1.0f;
    }
    else
    {
        t -= 1.0f / SR_RND_FADEOUT_TIME;
        if ( t < 0 )
        {
            t = 0;
        }
        m_transparency = t;
        bgt += 1.0f / SR_BG_FADEIN_TIME;
        if ( bgt > 1.0f )
        {
            bgt = 1.0f;
        }
        m_bgTransparency = bgt;
    }
}

/*
================
ccThStaffRollCtrl::_End
================
*/
void ccThStaffRollCtrl::_End()
{
    ccMask *maskBG;
    int i;
    float t;
    float bgt;
    int tblNum;
    ccThStaffRollLine *line;

    tblNum = 19;
    t = m_transparency;
    bgt = m_bgTransparency;
    switch ( m_proccess )
    {
    case 0:
        setLayerFrame( m_layer, 0, 0, m_w, m_h, m_cx, m_cy, m_ax, m_ay );
        if ( m_count++ >= SR_BG_FIX_TIME )
        {
            m_ax -= 1.0f / SR_BG_FADEOUT_TIME;
            m_ay -= 1.0f / SR_BG_FADEOUT_TIME;
            if ( m_ax < 0 )
            {
                m_ax = 0;
            }
            if ( m_ay < 0 )
            {
                m_ay = 0;
            }
            t -= 1.0f / SR_BG_FADEOUT_TIME;
            if ( t < 0 )
            {
                ChangePage( m_pageIndex + 1 );
                return;
            }
            m_transparency = t;
            bgt -= 1.0f / SR_BG_FADEOUT_TIME;
            if ( bgt < 0 )
            {
                bgt = 0;
            }
            m_bgTransparency = bgt;
        }
        break;
    }
    line = m_lineTbl;
    while ( tblNum-- )
    {
        line->m_transparency = t;
        line->DrawFix();
        line++;
    }
    line = m_lineTbl;
    for ( i = 0; i < 19; i++ )
    {
        line->m_backShadowAlpha = m_bgTransparency;
        line->DrawBackShadow( m_maskBackShadow );
        line++;
    }
    maskBG = m_maskBG;
    maskBG->SetTransp( m_bgTransparency );
    maskBG->SetUV( 0, 0 );
    maskBG->SetDrawSize( 512.0f, 384.0f );
    maskBG->SetSrcSize( 512, 512 );
    maskBG->SetPos( -256.0f, -192.0f );
    maskBG->MakePacket( 0, 1 );
    maskBG->SendPacket();
}

/*
================
ccThStaffRollCtrl::_BGOnly
================
*/
void ccThStaffRollCtrl::_BGOnly()
{
    ccMask *maskBG;
    float t;

    t = m_bgTransparency;
    switch ( m_proccess )
    {
    case 0:
        t += 1.0f / SR_ONLYBG_FADEIN_TIME;
        if ( t > 1.0f )
        {
            t = 1.0f;
            m_proccess++;
        }
        break;
    case 1:
        if ( m_count++ == SR_ONLYBG_FIX_TIME )
        {
            m_proccess++;
        }
        break;
    case 2:
        t -= 1.0f / SR_ONLYBG_FADEOUT_TIME;
        if ( t < 0 )
        {
            ChangePage( m_pageIndex + 1 );
            return;
        }
        break;
    }
    maskBG = m_maskBG;
    maskBG->SetTransp( m_bgTransparency );
    maskBG->SetUV( 0, 0 );
    if ( m_pageIndex == GetPageNum() - 1 )
    {
        maskBG->SetSrcSize( 512, 20 );
        maskBG->SetPos( -256.0f, -7.0f );
        maskBG->SetDrawSize( 512.0f, 20.0f );
    }
    else
    {
        maskBG->SetSrcSize( 512, 512 );
        maskBG->SetPos( -256.0f, -192.0f );
        maskBG->SetDrawSize( 512.0f, 384.0f );
    }
    maskBG->MakePacket( 0, 1 );
    maskBG->SendPacket();
    m_bgTransparency = t;
}

// stand-in: only the load order in the constructor argues for it
static inline ccLayer *GetSysLayer()
{
    return &sysLayer;
}

/*
================
ccThStaffRollLine::ccThStaffRollLine
================
*/
#ifdef NON_MATCHING // 00413860 __ct__17ccThStaffRollLineFv MATCH-PENDING: R17, exact only with GetSysLayer, a pass-through nothing but the load order argues for; with &sysLayer passed directly retail loads the address before it reads m_kanji again (3 of 44 words)
ccThStaffRollLine::ccThStaffRollLine()
{
    m_x = 0;
    m_y = 0;
    m_linkRoot = 0;
    m_kanji = new ccKanji;
    m_kanji->SetKt( 3 );
    m_kanji->SetLayer( GetSysLayer() );
    m_setLayer = GetSysLayer();
    Init();
    m_setCtrl = 0;
    m_lineIndex = 0;
    m_backShadowAlpha = 0;
}
#endif

/*
================
ccThStaffRollLine::~ccThStaffRollLine
================
*/
ccThStaffRollLine::~ccThStaffRollLine()
{
    delete m_kanji;
    ClearLink();
}

/*
================
ccThStaffRollLine::Draw
================
*/
void ccThStaffRollLine::Draw( char const *str )
{
    ccKanji *kanji;
    char *stopFlgTbl;
    char *stopStrBuffer;
    char *viewBuffer;
    int i;

    kanji = m_kanji;
    stopFlgTbl = m_stopFlgTbl;
    stopStrBuffer = m_strStop;
    viewBuffer = m_viewBuffer;
    if ( str )
    {
        memcpy( viewBuffer, str, 45 );
        for ( i = 0; i < 44; i++ )
        {
            if ( stopFlgTbl[i] )
            {
                if ( stopStrBuffer[i] != 0 && stopStrBuffer[i] != ' ' )
                {
                    viewBuffer[i] = stopStrBuffer[i];
                }
                else
                {
                    stopStrBuffer[i] = str[i];
                    viewBuffer[i] = stopStrBuffer[i];
                }
            }
        }
    }
    kanji->SetPosInt( m_x, m_y );
    kanji->SetTransp( m_transparency );
    kanji->Disp( viewBuffer, -1, 1.0f, 1.0f );
    SetSpriteColor( kanji, 7 );
}

/*
================
ccThStaffRollLine::Init
================
*/
void ccThStaffRollLine::Init()
{
    m_transparency = 1.0f;
    m_kanji->SetTransp( 1.0f );
    ClearLink();
    memset( m_viewBuffer, 0, 45 );
    memset( m_strBuild, 0, 45 );
    memset( m_strStop, 0, 45 );
    memset( m_stopFlgTbl, 0, 44 );
    memset( m_strFix, 0, 45 );
}

/*
================
ccThStaffRollLine::SetLink
================
*/
#ifdef NON_MATCHING // 00413bb0 SetLink__17ccThStaffRollLineFP8ccSRData OPEN: 5 of 68 words, register/schedule: retail holds the kanji type 3 in v1 and reuses it, ours a0; lines: same statements
void ccThStaffRollLine::SetLink( ccSRData *data )
{
    LINKELEMENT_T *last;
    LINKELEMENT_T *newElm;

    newElm = new LINKELEMENT_T;
    newElm->data = data;
    newElm->next = 0;
    newElm->kanji.layer = m_setLayer;
    newElm->kanji.kt = 3;
    newElm->kanjiBack.layer = m_setLayer;
    newElm->kanjiBack.kt = 3;
    last = m_linkRoot;
    while ( last && last->next )
    {
        last = last->next;
    }
    if ( last )
    {
        last->next = newElm;
    }
    else
    {
        m_linkRoot = newElm;
    }
}
#endif

/*
================
ccThStaffRollLine::ClearLink
================
*/
void ccThStaffRollLine::ClearLink()
{
    LINKELEMENT_T *elm;
    LINKELEMENT_T *next;
    elm = m_linkRoot;
    while ( elm )
    {
        next = elm->next;
        delete elm;
        elm = next;
    }
    m_linkRoot = 0;
}

/*
================
ccThStaffRollLine::StopChar
================
*/
void ccThStaffRollLine::StopChar( int n )
{
    int exitNum;
    int index;
    int tblNum;
    char *tbl;

    while ( n-- )
    {
        exitNum = 44;
        tbl = m_stopFlgTbl;
        tblNum = 44;
        for ( ;; )
        {
            if ( !exitNum-- )
            {
                break;
            }
            index = abs( rand() % tblNum );
            if ( tbl[index] == 1 )
            {
                continue;
            }
            goto found;
        }
        for ( index = 0; index < tblNum; index++ )
        {
            if ( tbl[index] == 0 )
            {
                break;
            }
        }
found:
        tbl[index] = 1;
    }
}

/*
================
ccThStaffRollLine::Build
================
*/
void ccThStaffRollLine::Build()
{
    char tmpBuffer[46];
    int index;
    int bytes;
    int x;
    int len;
    char *buffer;
    LINKELEMENT_T *link;
    ccSRData *data;

    buffer = m_strBuild;
    link = m_linkRoot;
    memset( buffer, 0, 45 );
    if ( !link )
    {
        return;
    }
    while ( link )
    {
        memset( tmpBuffer, 0, 46 );
        data = link->data;
        index = data->x;
        ccTransCode2Name( (unsigned char *)tmpBuffer, (unsigned char *)data->str, 44 );
        tmpBuffer[44] = 0;
        memset( link->convertBuffer, 0, 45 );
        len = strlen( tmpBuffer );
        if ( index == -1 )
        {
            index = ( 41 - len ) / 2;
        }
        else if ( index == -2 )
        {
            index = 42 - len;
        }
        else if ( index <= 0 )
        {
            index = 1;
        }
        else if ( index >= 42 )
        {
            goto skip;
        }
        bytes = len;
        if ( index + len > 42 )
        {
            bytes = 42 - index;
        }
        memcpy( buffer + index, tmpBuffer, bytes );
        memcpy( link->convertBuffer, tmpBuffer, bytes );
skip:
        x = index * 12;
        link->x = x;
        link->y = m_y;
        link = link->next;
    }
    buffer[44] = 0;
    memcpy( m_strStop, buffer, 45 );
}

/*
================
ccThStaffRollLine::DrawFix
================
*/
void ccThStaffRollLine::DrawFix()
{
    int y;
    int x;
    LINKELEMENT_T *link;

    link = m_linkRoot;
    while ( link )
    {
        x = link->x - 262;
        y = link->y;
        link->kanji.dx = x;
        link->kanji.dy = y;
        link->kanji.transp = m_transparency;
        link->kanji.Disp( link->convertBuffer, -1, 1.0f, 1.0f );
        SetSpriteColor( &link->kanji, 7 );
        link = link->next;
    }
}

/*
================
ccThStaffRollLine::Except
================
*/
#ifdef NON_MATCHING // 00414100 Except__17ccThStaffRollLineFv OPEN: 4 of 66 words, register/schedule: retail keeps viewBuffer in s2 and index in s0, ours other saved registers
void ccThStaffRollLine::Except()
{
    int index;
    char *viewBuffer;
    ccSRData *data;
    int bytes;
    int i;
    char *orgnStrBuffer;
    unsigned char *a;
    LINKELEMENT_T *link;

    viewBuffer = m_viewBuffer;
    link = m_linkRoot;
    orgnStrBuffer = m_strBuild;
    a = (unsigned char *)orgnStrBuffer;
    while ( link )
    {
        data = link->data;
        if ( link->x > 0 && link->x < 42 )
        {
            index = link->x / 12;
            bytes = strlen( data->str );
            if ( 44 < index + bytes )
            {
                bytes = 44 - index;
            }
            for ( i = index; i < index + bytes; i++ )
            {
                if ( a[i] != ' ' )
                {
                    viewBuffer[i] = ' ';
                }
            }
        }
        link = link->next;
    }
}
#endif

/*
================
ccThStaffRollLine::DrawBackShadow
================
*/
// invented name: the back shadow's alpha, half the line's (retail loads the argument before the constant)
static inline float ccHalfAlpha( float a )
{
    return 0.5f * a;
}
#ifdef NON_MATCHING // 00414210 DrawBackShadow__17ccThStaffRollLineFP6ccMask MATCH-PENDING: R17, exact only through ccHalfAlpha, a one-site 0.5f * a helper nothing else in the unit uses (a steering device); without it 2 words open
void ccThStaffRollLine::DrawBackShadow( ccMask * )
{
    float t;
    int y;
    int x;
    ccKanji *kanji;
    LINKELEMENT_T *link;

    link = m_linkRoot;
    t = ccHalfAlpha( m_backShadowAlpha );
    while ( link )
    {
        x = link->x;
        y = link->y;
        kanji = &link->kanjiBack;
        kanji->dx = x - 261;
        kanji->dy = y + 1;
        kanji->SetTransp( t );
        kanji->Disp( link->convertBuffer, -1, 1.0f, 1.0f );
        SetSpriteColor( kanji, 15 );
        link = link->next;
    }
}
#endif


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
#ifdef NON_MATCHING // 004126d0 __ct__17ccThStaffRollCtrlFv OPEN: 7 of 188 words, register/schedule: the lines' layer comes out in a0 and the kanji pointer in v0, retail has them the other way round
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
        lineTbl->m_setLayer = lineTbl->m_kanji->layer = GetLayer();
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
#ifdef NON_MATCHING // 00412a80 Main__17ccThStaffRollCtrlFv OPEN: 17 of 50 words, register/schedule: the layer and status loads are in other registers than retail, not closed
void ccThStaffRollCtrl::Main()
{
    if ( m_pageIndex < m_pageNum )
    {
        ccLayer::active = m_layer;
        switch ( m_status )
        {
        case 3:
            _BGOnly();
            break;
        case 2:
            _End();
            break;
        case 1:
            _Fix();
            break;
        case 0:
            _Random();
            break;
        default:
            ChangeStatus( 0 );
            break;
        }
        worldman->SetActiveLayer( 0 );
    }
}
#endif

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
    if ( n == 0 || n == m_pageNum - 1 )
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
    pn = m_pageNum;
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
#ifdef NON_MATCHING // 00412d10 BuildPage__17ccThStaffRollCtrlFi OPEN: 51 of 78 words, size/frame: frame 80 against retail 64; retail records lineIndex, dataNum, dataTbl, grp, tblNum and lineTbl, which the source lacks (locals): the body is not the original's yet
void ccThStaffRollCtrl::BuildPage( int page )
{
    int num;
    int i;
    ccSRData *data;
    int lineNo;
    for ( i = 0; i < 19; i++ )
    {
        m_lineTbl[i].Init();
    }
    data = g_srDataGrp[page].data;
    num = g_srDataGrp[page].dataNum;
    while ( num != 0 )
    {
        lineNo = data->y;
        if ( lineNo == -1 )
        {
            lineNo = 9;
        }
        else if ( lineNo == -2 )
        {
            lineNo = 18;
        }
        m_lineTbl[lineNo].SetLink( data );
        data++;
        num--;
    }
    for ( i = 0; i < 19; i++ )
    {
        m_lineTbl[i].Build();
    }
}
#endif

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
    maskBG->wu = 0;
    maskBG->wv = 0;
    maskBG->wi = 1;
    maskBG->sx = 512.0f;
    maskBG->sy = 384.0f;
    maskBG->su = 512;
    maskBG->sv = 512;
    maskBG->dx = -256.0f;
    maskBG->dy = -192.0f;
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
#ifdef NON_MATCHING // 00413410 _End__17ccThStaffRollCtrlFv OPEN: 145 of 159 words, size: retail has a nop at the entry label of the line loop that this build does not emit (every later word is offset), and loads SetFrame's arguments last to first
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
        m_layer->view->SetFrame( 0, 0, m_w, m_h, m_cx, m_cy, m_ax, m_ay );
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
    for ( line = m_lineTbl; tblNum--; line++ )
    {
        line->m_transparency = t;
        line->DrawFix();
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
    maskBG->wu = 0;
    maskBG->wv = 0;
    maskBG->wi = 1;
    maskBG->sx = 512.0f;
    maskBG->sy = 384.0f;
    maskBG->su = 512;
    maskBG->sv = 512;
    maskBG->dx = -256.0f;
    maskBG->dy = -192.0f;
    maskBG->MakePacket( 0, 1 );
    maskBG->SendPacket();
}
#endif

/*
================
ccThStaffRollCtrl::_BGOnly
================
*/
#ifdef NON_MATCHING // 00413690 _BGOnly__17ccThStaffRollCtrlFv OPEN: 2 of 116 words, register/schedule: retail loads m_pageNum before m_pageIndex in the last-page test (m_pageIndex == m_pageNum - 1), this build loads m_pageIndex first; a GetPageNum() accessor closes it, but every other use of m_pageNum matches with or without one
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
    maskBG->wu = 0;
    maskBG->wv = 0;
    maskBG->wi = 1;
    if ( m_pageIndex == m_pageNum - 1 )
    {
        maskBG->su = 512;
        maskBG->sv = 20;
        maskBG->dx = -256.0f;
        maskBG->dy = -7.0f;
        maskBG->sx = 512.0f;
        maskBG->sy = 20.0f;
    }
    else
    {
        maskBG->su = 512;
        maskBG->sv = 512;
        maskBG->dx = -256.0f;
        maskBG->dy = -192.0f;
        maskBG->sx = 512.0f;
        maskBG->sy = 384.0f;
    }
    maskBG->MakePacket( 0, 1 );
    maskBG->SendPacket();
    m_bgTransparency = t;
}
#endif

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
#ifdef NON_MATCHING // 00413bb0 SetLink__17ccThStaffRollLineFP8ccSRData OPEN: 31 of 70 words, control flow: retail builds the two member kanji inline; the LINKELEMENT_T construction still differs in branch layout and size
void ccThStaffRollLine::SetLink( ccSRData *data )
{
    LINKELEMENT_T *link;
    LINKELEMENT_T *p;
    link = new LINKELEMENT_T;
    if ( link )
    {
        link->data = data;
        link->next = 0;
        link->kanji.layer = m_setLayer;
        link->kanji.kt = 3;
        link->kanjiBack.layer = m_setLayer;
        link->kanjiBack.kt = 3;
    }
    p = m_linkRoot;
    while ( p )
    {
        if ( p->next == 0 )
        {
            break;
        }
        p = p->next;
    }
    if ( p )
    {
        p->next = link;
    }
    else
    {
        m_linkRoot = link;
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
#ifdef NON_MATCHING // 00413d50 StopChar__17ccThStaffRollLineFi OPEN: 60 of 64 words, control flow: the goto-to-found shape lands a branch elsewhere (retail +0x84, compiled +0x70)
void ccThStaffRollLine::StopChar( int n )
{
    int idx;
    int k;
    while ( n != 0 )
    {
        k = 44;
        while ( k != 0 )
        {
            idx = abs( rand() % 44 );
            k--;
            if ( m_stopFlgTbl[idx] != 1 )
            {
                goto found;
            }
        }
        for ( idx = 0; idx < 44 && m_stopFlgTbl[idx] != 0; idx++ )
        {
        }
    found:
        m_stopFlgTbl[idx] = 1;
        n--;
    }
}
#endif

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
#ifdef NON_MATCHING // 00414100 Except__17ccThStaffRollLineFv OPEN: 64 of 66 words, register/schedule, size or frame: frame 64 against retail 80 (retail keeps more locals across the strlen call), not closed
void ccThStaffRollLine::Except()
{
    LINKELEMENT_T *link;
    int index;
    int len;
    int i;
    for ( link = m_linkRoot; link != 0; link = link->next )
    {
        if ( link->x > 0 && link->x < 42 )
        {
            index = link->x / 12;
            len = (int)strlen( link->data->str );
            if ( 44 < index + len )
            {
                len = 44 - index;
            }
            for ( i = index; i < index + len; i++ )
            {
                if ( m_strBuild[i] != ' ' )
                {
                    m_viewBuffer[i] = ' ';
                }
            }
        }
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


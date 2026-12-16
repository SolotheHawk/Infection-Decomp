// stfroll.cpp -- TODO: one-line purpose

#include "source/stfroll.h"
#include "source/filelib.h"
#include "source/mcard.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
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
    tsm->name = "STAFF ROLL";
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

/*
================
ccThStaffRollCtrl::ChangePage
================
*/
#ifdef NON_MATCHING // 00412b70 ChangePage__17ccThStaffRollCtrlFi OPEN: 52 of 104 words, control flow: branch 4 of 7 lands elsewhere (retail +0xf8, compiled +0x17c); the page-select branches are laid out differently
void ccThStaffRollCtrl::ChangePage( int n )
{
    m_transparency = 0;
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
    m_layer->view->SetFrame( 0, 0, m_w, m_h, m_cx, m_cy, m_ax, m_ay );
    m_layer->view->SetLayerCenter( m_cx, m_cy );
    m_bgTransparency = 0;
    if ( n < m_pageNum )
    {
        m_maskBG->SetTex( SR_CCS_NAME, g_srDataGrp[n].bgName, 1 );
        m_bgTransparency = 0;
        m_pageIndex = n;
        if ( g_srDataGrp[n].data == 0 )
        {
            m_status = 3;
            m_count = 0;
            m_prevCount = 0;
            m_proccess = 0;
        }
        else
        {
            m_status = 0;
            m_count = 0;
            m_prevCount = 0;
            m_proccess = 0;
            BuildPage( n );
        }
    }
    else
    {
        m_exit = 1;
    }
}
#endif

/*
================
ccThStaffRollCtrl::BuildPage
================
*/
#ifdef NON_MATCHING // 00412d10 BuildPage__17ccThStaffRollCtrlFi OPEN: 54 of 78 words, register/schedule, size or frame: frame 80 against retail 64; the page loop keeps other values live
void ccThStaffRollCtrl::BuildPage( int page )
{
    int i;
    ccSRData *data;
    int lineNo;
    int num;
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

/*
================
ccThStaffRollCtrl::_Random
================
*/
#ifdef NON_MATCHING // 00412e50 _Random__17ccThStaffRollCtrlFv OPEN: unwritten (empty body): not attempted in this pass
void ccThStaffRollCtrl::_Random()
{
    int allStop;                             // s4
    int stopNum;                             // s3
    float ay;                                // sp+112
    float ax;                                // sp+112
    float cy;                                // sp+112
    float cx;                                // sp+112
    float h;                                 // sp+112
    float w;                                 // sp+112
    float t;                                 // $f20
    char *lineBuffer;                        // v0
    int i;                                   // s2
    ccThStaffRollLine *line;                 // s1
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_Fix
================
*/
#ifdef NON_MATCHING // 00413210 _Fix__17ccThStaffRollCtrlFv OPEN: unwritten (empty body): the SR_RND_FADEOUT_TIME and SR_BG_FADEIN_TIME constants are not recovered
void ccThStaffRollCtrl::_Fix()
{
    ccMask *maskBG;                          // s0
    int i;                                   // s2
    float bgt;                               // $f21
    float t;                                 // $f20
    int allOut;                              // v0
    // int i;                                   // s2 (listed again: an inner block's local of the same name)
    ccThStaffRollLine *line;                 // s0
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_End
================
*/
#ifdef NON_MATCHING // 00413410 _End__17ccThStaffRollCtrlFv OPEN: unwritten (empty body): not attempted in this pass
void ccThStaffRollCtrl::_End()
{
    ccMask *maskBG;                          // s0
    int i;                                   // s0
    float bgt;                               // $f21
    float t;                                 // $f20
    int tblNum;                              // s0
    ccThStaffRollLine *line;                 // s2
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_BGOnly
================
*/
#ifdef NON_MATCHING // 00413690 _BGOnly__17ccThStaffRollCtrlFv OPEN: unwritten (empty body): the SR_ONLYBG_FADEIN_TIME, SR_ONLYBG_FADEOUT_TIME and SR_ONLYBG_FIX_TIME constants are not recovered
void ccThStaffRollCtrl::_BGOnly()
{
    ccMask *maskBG;                          // s0
    float t;                                 // $f20
    // TODO
}
#endif

/*
================
ccThStaffRollLine::ccThStaffRollLine
================
*/
#ifdef NON_MATCHING // 00413860 __ct__17ccThStaffRollLineFv OPEN: 8 of 44 words, register/schedule or referent: with the inline ccKanji constructor retail stores sysLayer through a register loaded after the 3 constant, this build loads it first
ccThStaffRollLine::ccThStaffRollLine()
{
    m_x = 0;
    m_y = 0;
    m_linkRoot = 0;
    m_kanji = new ccKanji;
    m_kanji->kt = 3;
    m_kanji->layer = &sysLayer;
    m_setLayer = &sysLayer;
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
#ifdef NON_MATCHING // 00413990 Draw__17ccThStaffRollLineFPCc OPEN: unwritten (empty body): not attempted in this pass
void ccThStaffRollLine::Draw( char const *str )
{
    int i;                                   // a0
    char *viewBuffer;                        // v0
    char *stopStrBuffer;                     // v0
    char *stopFlgTbl;                        // v0
    ccKanji *kanji;                          // s0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::Init
================
*/
#ifdef NON_MATCHING // 00413b10 Init__17ccThStaffRollLineFv OPEN: 4 of 40 words, register/schedule: the 1.0f constant takes v1 where retail takes v0 (the pointer takes the other); uninit and statement order do not close it
void ccThStaffRollLine::Init()
{
    m_transparency = 1.0f;
    m_kanji->transp = 1.0f;
    ClearLink();
    memset( m_viewBuffer, 0, 45 );
    memset( m_strBuild, 0, 45 );
    memset( m_strStop, 0, 45 );
    memset( m_stopFlgTbl, 0, 44 );
    memset( m_strFix, 0, 45 );
}
#endif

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
#ifdef NON_MATCHING // 00413e50 Build__17ccThStaffRollLineFv OPEN: unwritten (empty body): not attempted in this pass
void ccThStaffRollLine::Build()
{
    char tmpBuffer[46];                      // sp+96
    int index;                               // s0
    int bytes;                               // v0
    int x;                                   // v0
    int len;                                 // v0
    ccSRData *data;                          // v0
    LINKELEMENT_T *link;                     // v0
    char *buffer;                            // v0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::DrawFix
================
*/
#ifdef NON_MATCHING // 00414020 DrawFix__17ccThStaffRollLineFv OPEN: 33 of 54 words, register/schedule, size or frame: the colour words of the kanji are not written (retail packs DAT_002fb468 into the kanji colours); body approximate
void ccThStaffRollLine::DrawFix()
{
    LINKELEMENT_T *link;
    for ( link = m_linkRoot; link != 0; link = link->next )
    {
        link->kanji.dx = (float)( link->x - 262 );
        link->kanji.dy = (float)link->y;
        link->kanji.transp = m_transparency;
        link->kanji.Disp( link->convertBuffer, -1, 1.0f, 1.0f );
    }
}
#endif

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
#ifdef NON_MATCHING // 00414210 DrawBackShadow__17ccThStaffRollLineFP6ccMask OPEN: unwritten (empty body): not attempted in this pass
void ccThStaffRollLine::DrawBackShadow( ccMask * )
{
    float t;                                 // $f20
    int y;                                   // v1
    int x;                                   // v0
    ccKanji *kanji;                          // s0
    LINKELEMENT_T *link;                     // v0
    // TODO
}
#endif


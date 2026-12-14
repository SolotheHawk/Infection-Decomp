// bbs.cpp -- the bulletin board of the toppage: thread list, message pages and the message writer

#include "source/bbs.h"
#include "source/sdmng.h"
#include "source/evmng.h"
#include "source/sndlib.h"
#include "source/bbsmsg.h"
#include "source/bbsmsgP.h"
#include "system/sprite.h"
#include "system/sysview.h"

/*
================
ccStrRangeCopy
================
*/
#ifdef NON_MATCHING // 00401730 ccStrRangeCopy__FPcPCcii OPEN: 4 of 62 words, register/schedule: the five colour letters compare in a different order (retail: W, Y, B, G, R)
static int ccStrRangeCopy( char *pDst, char const *pSrc, int nbegin, int nsize )
{
    int nlast;
    int nstart;
    int i;
    int buffindex;

    nstart = nbegin * 2;
    nlast = nstart + nsize * 2;
    buffindex = 0;
    while ( nstart < nlast )
    {
        if ( pSrc[nstart] == 0 )
        {
            break;
        }
        pDst[buffindex++] = pSrc[nstart];
        if ( pSrc[nstart] == '#' && nstart < nlast - 1 )
        {
            switch ( pSrc[nstart + 1] )
            {
            case 'W':
            case 'Y':
            case 'B':
            case 'G':
            case 'R':
                pDst[buffindex++] = pSrc[nstart + 1];
                nstart += 2;
                nlast += 2;
                break;
            default:
                nstart++;
                break;
            }
        }
        else
        {
            nstart++;
        }
    }
    pDst[buffindex] = 0;
    return buffindex;
}
#endif


/*
================
ccThBBSCtrl::ccThBBSCtrl
================
*/
ccThBBSCtrl::ccThBBSCtrl()
{
    m_scrollMark.m_blinkFlag = 0;
    m_scrollMark.m_setMask = 0;
    m_scrollMark.m_blinkInterval = 0;
    m_scrollMark.m_count = 0;
    m_initialized = 0;
}


/*
================
ccThBBSCtrl::~ccThBBSCtrl
================
*/
ccThBBSCtrl::~ccThBBSCtrl()
{
    Release();
}


/*
================
ccThBBSCtrl::Init
================
*/
void ccThBBSCtrl::Init( ccThToppageCtrl *tc )
{
    ccStream *lpStrm;
    int i;

    Release();
    lpStrm = ccStream::GetCCSAdrs( "xdttopen0" );
    m_lpToppage = tc;
    m_ThreadPage.index = 0;
    m_MsgPage.index = 0;
    m_ThreadPage.m_sb.Init( 62, 329, 18 );
    m_MsgPage.m_sbHigh.Init( 62, 133, 7 );
    m_MsgPage.m_sbLow.Init( 225, 165, 10 );
    m_lpLayer = new ccLayer( 127, 0 );
    m_lpLayer->SetViewFrameDesktop( 0.0f, 0.0f, 512.0f, 448.0f );
    m_maskBbs = new ccMask( 96, 0 );
    SetSpriteLayer( m_maskBbs, m_lpLayer );
    m_maskBbs->SetTex( "xdttopen0", "TEX_xdtbbsp1", 1 );
    for ( i = 0; i < 18; i++ )
    {
        m_ThreadPage.m_kanjiTbl[i] = new ccKanji;
        SetSpriteLayer( m_ThreadPage.m_kanjiTbl[i], m_lpLayer );
    }
    for ( i = 0; i < 7; i++ )
    {
        m_MsgPage.m_kTitleTbl[i] = new ccKanji;
        SetSpriteLayer( m_MsgPage.m_kTitleTbl[i], m_lpLayer );
    }
    for ( i = 0; i < 10; i++ )
    {
        m_MsgPage.m_kMsgTbl[i] = new ccKanji;
        SetSpriteLayer( m_MsgPage.m_kMsgTbl[i], m_lpLayer );
        m_MsgPage.m_kMsgTbl[i]->SetPrim( 32, 0 );
    }
    SetSpriteLayer( &m_MsgPage.m_kThread, m_lpLayer );
    SetSpriteLayer( &m_MsgPage.m_kNoMsg, m_lpLayer );
    m_ThreadPage.m_Anm.SetAnm( lpStrm, "ANM_xdtbbsa1", 0 );
    m_ThreadPage.m_Anm.Animate();
    m_MsgPage.m_Anm.SetAnm( lpStrm, "ANM_xdtbbsa0", 0 );
    m_MsgPage.m_Anm.Animate();
    m_iDrawState = 0;
    for ( i = 0; i < 63; i++ )
    {
        m_ThreadTbl[i] = 0;
    }
    _CreateReadTable();
    InitWritingMsgPage();
    m_scrollMark.m_setMask = m_maskBbs;
    m_scrollMark.m_blinkInterval = 30;
    m_scrollMark.m_count = 0;
    m_exit = 0;
    m_initialized = 1;
}


/*
================
ccThBBSCtrl::Release
================
*/
void ccThBBSCtrl::Release()
{
    int i;

    if ( m_initialized )
    {
        delete m_maskBbs;
        m_maskBbs = 0;
        delete m_lpLayer;
        m_lpLayer = 0;
        for ( i = 0; i < m_thNum; i++ )
        {
            delete m_ThreadTbl[i];
            m_ThreadTbl[i] = 0;
        }
        for ( i = 0; i < 18; i++ )
        {
            delete m_ThreadPage.m_kanjiTbl[i];
            m_ThreadPage.m_kanjiTbl[i] = 0;
        }
        for ( i = 0; i < 7; i++ )
        {
            delete m_MsgPage.m_kTitleTbl[i];
            m_MsgPage.m_kTitleTbl[i] = 0;
        }
        for ( i = 0; i < 10; i++ )
        {
            delete m_MsgPage.m_kMsgTbl[i];
            m_MsgPage.m_kMsgTbl[i] = 0;
        }
    }
    m_scrollMark.m_setMask = 0;
    m_initialized = 0;
}


/*
================
ccThBBSCtrl::_CreateReadTable
================
*/
#ifdef NON_MATCHING // 004020e0 _CreateReadTable__11ccThBBSCtrlFv OPEN: 6 of 77 words, register/schedule: the inner counter k takes a1 and the saveData pointer a0, retail has them the other way round
void ccThBBSCtrl::_CreateReadTable()
{
    int i;
    int k;
    ccBBSThreadList *thTbl;

    thTbl = CheckThreadData();
    m_thNum = 0;
    for ( i = 0; i < 63; i++ )
    {
        for ( k = 0; k < thTbl[i].msgNum; k++ )
        {
            if ( saveData->bbsList[i][k] )
            {
                m_ThreadTbl[m_thNum] = new ccBBSThreadObj;
                m_ThreadTbl[m_thNum]->Init( &thTbl[i], i );
                m_thNum++;
                break;
            }
        }
    }
}
#endif


/*
================
ccThBBSCtrl::CheckThreadData
================
*/
ccBBSThreadList *ccThBBSCtrl::CheckThreadData()
{
    if ( saveData->parodyFlag )
    {
        return bbsThreadTblP;
    }
    return bbsThreadTbl;
}


/*
================
ccThBBSCtrl::CheckNewMessage
================
*/
int ccThBBSCtrl::CheckNewMessage()
{
    int i;
    int k;
    ccBBSThreadList *thList;

    if ( saveData->parodyFlag )
    {
        thList = bbsThreadTblP;
    }
    else
    {
        thList = bbsThreadTbl;
    }
    for ( i = 0; i < 63; i++ )
    {
        for ( k = 0; k < thList[i].msgNum; k++ )
        {
            if ( saveData->bbsList[i][k] == 1 )
            {
                return 1;
            }
        }
    }
    return 0;
}


/*
================
ccThBBSCtrl::DrawBBS
================
*/
void ccThBBSCtrl::DrawBBS()
{
    switch ( m_iDrawState )
    {
    case 0:
        DrawThreadPage();
        break;
    case 1:
        DrawMessagePage();
        break;
    case 2:
        DrawWritingMsgPage();
        break;
    case 3:
        m_exit = 1;
        return;
    }
    m_maskBbs->SendPacket();
}


/*
================
ccThBBSCtrl::InitWritingMsgPage
================
*/
void ccThBBSCtrl::InitWritingMsgPage()
{
    ccBBSMsgObj *pmsg;
    ccBBSThreadObj *pth;
    int thIndex = -1;
    int msgIndex = -1;

    m_WriteMsgPage.Reset();
    saveData->CheckWriteBbs( thIndex, msgIndex );
    if ( thIndex == -1 )
    {
        InitThreadPage();
        return;
    }
    pth = GetThreadObj( thIndex );
    pmsg = pth->GetMsgObj( msgIndex );
    m_WriteMsgPage.thObj = pth;
    m_WriteMsgPage.msgObj = pmsg;
    m_WriteMsgPage.thIndex = thIndex;
    m_WriteMsgPage.msgIndex = msgIndex;
    m_WriteMsgPage.noColLength = pmsg->GetLineLengthNoColor( 0 );
    m_WriteMsgPage.bWrite = 1;
    m_iDrawState = 2;
}


/*
================
ccThBBSCtrl::DrawWritingMsgPage
================
*/
#ifdef NON_MATCHING // 00402530 DrawWritingMsgPage__11ccThBBSCtrlFv
void ccThBBSCtrl::DrawWritingMsgPage()
{
    char *sentence;                          // v0
    char strbuff[128];                       // sp+208
    int copySize;                            // v0
    int maxline;                             // v0
    ccKanji *kanjiTmp;                       // v0
    int rmax;                                // v0
    int dateY;                               // v0
    int dateX;                               // a0
    int bDrawEnd;                            // sp+192
    int noColLength;                         // sp+176
    int lineIndex;                           // s5
    int strCnt;                              // fp
    int frameCnt;                            // sp+160
    ccBBSMsgObj *pmsg;                       // s3
    int nkanji;                              // s2
    int last;                                // s7
    int start;                               // s6
    int line;                                // s1
    int my;                                  // s0
    int y;                                   // v0
    int x;                                   // v0
    // TODO
}
#endif

/*
================
ccThBBSCtrl::ExitWritingMsgPage
================
*/
#ifdef NON_MATCHING // 004029b0 ExitWritingMsgPage__11ccThBBSCtrlFv OPEN: 26 of 55 words, register/schedule: retail loads msgIndex, thIndex, saveData into a3, a1, a2 with the loop index in a0; ours takes a1 for the constant and index
void ccThBBSCtrl::ExitWritingMsgPage()
{
    ccBBSMsgObj *pmsg;
    ccBBSThreadObj *pth;
    int index;

    saveData->bbsList[m_WriteMsgPage.thIndex][m_WriteMsgPage.msgIndex] = 3;
    InitMessagePage();
    for ( index = 0; index < m_thNum; index++ )
    {
        pth = m_ThreadTbl[index];
        if ( pth->m_logicalindex == m_WriteMsgPage.thIndex )
        {
            break;
        }
    }
    m_ThreadPage.index = index;
    for ( index = 0; index < pth->m_maxVisibles; index++ )
    {
        pmsg = pth->m_msgTbl[index];
        if ( pmsg->m_logicalindex == m_WriteMsgPage.msgIndex )
        {
            break;
        }
    }
    m_MsgPage.index = index;
}
#endif

/*
================
ccThBBSCtrl::InitThreadPage
================
*/
void ccThBBSCtrl::InitThreadPage()
{
    int i;

    if ( m_WriteMsgPage.bWrite )
    {
        InitWritingMsgPage();
        m_WriteMsgPage.bWrite = 0;
    }
    else
    {
        m_iDrawState = 0;
        for ( i = 0; i < m_thNum; i++ )
        {
            m_ThreadTbl[i]->m_read = m_ThreadTbl[i]->BbsCheck();
        }
    }
}

/*
================
ccThBBSCtrl::DrawThreadPage
================
*/
void ccThBBSCtrl::DrawThreadPage()
{
    int i;
    int startLine;
    int maxLine;
    int y;
    ccKanji *kanjiTmp;

    m_ThreadPage.m_Anm.Draw();
    if ( m_thNum == 0 )
    {
        if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
        {
            ccSeOn( 7 );
            m_iDrawState = 3;
        }
        return;
    }
    y = 65;
    startLine = m_ThreadPage.startLine;
    if ( m_ThreadPage.index < startLine )
    {
        startLine = m_ThreadPage.index;
    }
    if ( m_ThreadPage.index >= startLine + 18 )
    {
        startLine = m_ThreadPage.index - 17;
    }
    m_ThreadPage.startLine = startLine;
    maxLine = startLine + 18;
    if ( m_thNum < maxLine )
    {
        maxLine = m_thNum;
    }
    SetSpriteColor( m_ThreadPage.m_kanjiTbl[m_ThreadPage.index - startLine], 4 );
    for ( i = startLine; i < maxLine; i++, y += 18 )
    {
        if ( m_ThreadTbl[i]->BbsCheck() == 1 )
        {
            SetSpriteUV( m_maskBbs, 0, 0 );
            SetSpriteSize( m_maskBbs, 32, 16 );
            SetSpritePos( m_maskBbs, 50.0f, y );
            m_maskBbs->MakePacket( 0, 1 );
        }
        kanjiTmp = m_ThreadPage.m_kanjiTbl[i - startLine];
        SetSpritePos( kanjiTmp, 100.0f, y );
        kanjiTmp->Disp( m_ThreadTbl[i]->m_thList->title, -1, 1.0f, 1.0f );
        SetSpriteColor( kanjiTmp, 7 );
    }
    m_ThreadPage.m_sb.SetRange( 0, m_thNum );
    m_ThreadPage.m_sb.SetPos( m_ThreadPage.startLine );
    SetSpriteUV( m_maskBbs, 256, 16 );
    SetSpriteSrcSize( m_maskBbs, 8, 5 );
    SetSpriteDrawSizeInt( m_maskBbs, 5, m_ThreadPage.m_sb.m_bLength );
    SetSpritePosInt( m_maskBbs, 472, m_ThreadPage.m_sb.m_bPos + 62 );
    m_maskBbs->MakePacket( 0, 1 );
    if ( m_thNum - maxLine > 0 )
    {
        if ( m_scrollMark.m_blinkFlag && m_scrollMark.m_setMask )
        {
            DrawScrollMarkMask( m_scrollMark.m_setMask );
        }
        if ( m_scrollMark.m_count++ > m_scrollMark.m_blinkInterval )
        {
            m_scrollMark.m_blinkFlag ^= 1;
            m_scrollMark.m_count = 0;
        }
    }
    if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
    {
        ccSeOn( 4 );
        InitMessagePage();
        return;
    }
    if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
    {
        ccSeOn( 7 );
        m_iDrawState = 3;
        return;
    }
    if ( ccIsKeyRepeat( 0x1000, 6 ) )
    {
        ccSeOn( 6 );
        m_ThreadPage.index--;
        if ( m_ThreadPage.index < 0 )
        {
            m_ThreadPage.index = m_thNum - 1;
        }
    }
    if ( ccIsKeyRepeat( 0x4000, 6 ) )
    {
        ccSeOn( 6 );
        m_ThreadPage.index++;
        if ( m_ThreadPage.index > m_thNum - 1 )
        {
            m_ThreadPage.index = 0;
        }
    }
}

/*
================
ccThBBSCtrl::InitMessagePage
================
*/
void ccThBBSCtrl::InitMessagePage()
{
    m_iDrawState = 1;
}

/*
================
ccThBBSCtrl::DrawMessagePage
================
*/
#ifdef NON_MATCHING // 00403060 DrawMessagePage__11ccThBBSCtrlFv
void ccThBBSCtrl::DrawMessagePage()
{
    int thLine;                              // s6
    ccKanji *kanjiTmp;                       // s4
    int y;                                   // v0
    int extraLines;                          // s2
    int maxLine;                             // s7
    int startLine;                           // s3
    int sbPos;                               // s2
    ccBBSMsgObj *pmsg;                       // s2
    ccBBSThreadObj *pth;                     // s1
    int dateY;                               // s0
    int dateX;                               // a0
    int my;                                  // v0
    int mx;                                  // v0
    int vly;                                 // v0
    int vlx;                                 // v0
    int ty;                                  // v0
    int tx;                                  // v0
    int i;                                   // v0
    // TODO
}
#endif

/*
================
ccThBBSCtrl::SelectMessage
================
*/
#ifdef NON_MATCHING // 004038d0 SelectMessage__11ccThBBSCtrlFv
void ccThBBSCtrl::SelectMessage()
{
    ccBBSThreadObj *pth;                     // s0
    // TODO
}
#endif

/*
================
ccThBBSCtrl::ShowMessage
================
*/
#ifdef NON_MATCHING // 00403b30 ShowMessage__11ccThBBSCtrlFv
void ccThBBSCtrl::ShowMessage()
{
    ccKanji *kanjiTmp;                       // v0
    int my;                                  // s3
    int msgLine;                             // s2
    int lastLine;                            // s1
    int startLine;                           // v0
    int rmax;                                // v0
    int rmin;                                // v0
    int ty;                                  // v0
    int tx;                                  // v0
    int i;                                   // v0
    ccBBSMsgObj *pmsg;                       // s0
    ccBBSThreadObj *pth;                     // v0
    // TODO
}
#endif

/*
================
ccBBSThreadObj::ccBBSThreadObj
================
*/
ccBBSThreadObj::ccBBSThreadObj()
{
    int i;

    for ( i = 0; i < 128; i++ )
    {
        m_msgTbl[i] = 0;
    }
}

/*
================
ccBBSThreadObj::~ccBBSThreadObj
================
*/
#ifdef NON_MATCHING // 00403f70 __dt__14ccBBSThreadObjFv
ccBBSThreadObj::~ccBBSThreadObj()
{
    ccBBSMsgObj *p;                          // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBBSThreadObj::Init
================
*/
#ifdef NON_MATCHING // 00404050 Init__14ccBBSThreadObjFP15ccBBSThreadListi
void ccBBSThreadObj::Init( ccBBSThreadList *th, int logic )
{
    // TODO
}
#endif

/*
================
ccBBSThreadObj::CreateViewTbl
================
*/
#ifdef NON_MATCHING // 004040a0 CreateViewTbl__14ccBBSThreadObjFv
void ccBBSThreadObj::CreateViewTbl()
{
    ccBBSMsgObj *p;                          // v0
    int state;                               // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBBSThreadObj::BbsCheck
================
*/
#ifdef NON_MATCHING // 004041f0 BbsCheck__14ccBBSThreadObjFv
int ccBBSThreadObj::BbsCheck()
{
    int i;                                   // a2
    ccBBSMsgObj * *tbl;                      // a1
    // TODO
}
#endif

/*
================
ccBBSMsgObj::ccBBSMsgObj
================
*/
ccBBSMsgObj::ccBBSMsgObj()
{
    m_read = 0;
    m_lpParent = 0;
    m_lpTransName = 0;
    m_msgList = 0;
    m_MaxMsgTbl = 0;
    m_selectColorF = 7;
}

/*
================
ccBBSMsgObj::~ccBBSMsgObj
================
*/
#ifdef NON_MATCHING // 004042a0 __dt__11ccBBSMsgObjFv
ccBBSMsgObj::~ccBBSMsgObj()
{
    // TODO
}
#endif

/*
================
ccBBSMsgObj::Init
================
*/
#ifdef NON_MATCHING // 00404310 Init__11ccBBSMsgObjFP14ccBBSThreadObjiP12ccBBSMsgListi
void ccBBSMsgObj::Init( ccBBSThreadObj *parent, int logic, ccBBSMsgList *list, int state )
{
    int buffsize;                            // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccBBSMsgObj::_SetupTimeIdolMessage
================
*/
#ifdef NON_MATCHING // 00404490 _SetupTimeIdolMessage__11ccBBSMsgObjFv
void ccBBSMsgObj::_SetupTimeIdolMessage()
{
    int i;                                   // s1
    int rank;                                // s0
    // TODO
}
#endif

/*
================
ccBBSMsgObj::GetLineLengthNoColor
================
*/
#ifdef NON_MATCHING // 00404610 GetLineLengthNoColor__11ccBBSMsgObjFi
int ccBBSMsgObj::GetLineLengthNoColor( int line )
{
    int len;                                 // v0
    int cnt;                                 // s1
    int i;                                   // a2
    char *sentence;                          // s0
    // TODO
}
#endif

/*
================
ccBBSMsgObj::GetLineText
================
*/
#ifdef NON_MATCHING // 00404720 GetLineText__11ccBBSMsgObjFi
char *ccBBSMsgObj::GetLineText( int line )
{
    int i;                                   // a2
    char *tmp;                               // a0
    char *start;                             // v0
    // TODO
}
#endif

/*
================
ccBBSMsgObj::SetSaveState
================
*/
#ifdef NON_MATCHING // 00404770 SetSaveState__11ccBBSMsgObjFi OPEN: 44 of 45 words, register/schedule: retail loads the bbsList index (parent and own logical index) before the store to m_read; ours stores first and loads per branch
void ccBBSMsgObj::SetSaveState( int state )
{
    m_read = state;
    if ( state == 3 )
    {
        saveData->bbsList[m_lpParent->m_logicalindex][m_logicalindex] = 3;
    }
    else if ( state == 1 )
    {
        saveData->bbsList[m_lpParent->m_logicalindex][m_logicalindex] = 1;
    }
    else if ( state == 0 )
    {
        saveData->bbsList[m_lpParent->m_logicalindex][m_logicalindex] = 0;
    }
}
#endif

/*
================
ccScrollBar::ccScrollBar
================
*/
ccScrollBar::ccScrollBar()
{
}

/*
================
ccScrollBar::~ccScrollBar
================
*/
ccScrollBar::~ccScrollBar()
{
}

/*
================
ccScrollBar::Init
================
*/
void ccScrollBar::Init( int sPos, int sLength, int nPage )
{
    m_sPos = sPos;
    m_sLength = sLength;
    m_nPage = nPage;
}

/*
================
ccScrollBar::SetRange
================
*/
void ccScrollBar::SetRange( int lmin, int lmax )
{
    m_lmin = lmin;
    m_lmax = lmax;
    if ( lmax - lmin <= 0 || lmax - lmin < m_nPage )
    {
        m_bLength = m_sLength;
    }
    else
    {
        m_bLength = m_nPage * m_sLength / ( lmax - lmin );
    }
}

/*
================
ccScrollBar::SetPos
================
*/
#ifdef NON_MATCHING // 00404900 SetPos__11ccScrollBarFi OPEN: 20 of 23 words, register/schedule: retail computes m_lmax - m_lmin once and reuses it for the divisor; ours recomputes it
void ccScrollBar::SetPos( int lpos )
{
    m_lPos = lpos;
    if ( m_lmax - m_lmin > 0 )
    {
        m_bPos = lpos * ( m_sLength - m_bLength ) / ( m_lmax - m_lmin - m_nPage );
    }
    else
    {
        m_bPos = 0;
    }
}
#endif


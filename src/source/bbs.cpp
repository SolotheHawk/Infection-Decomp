// bbs.cpp -- the bulletin board of the toppage: thread list, message pages and the message writer

#include "source/bbs.h"
#include "string.h"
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
static int ccStrRangeCopy( char *pDst, char const *pSrc, int nbegin, int nsize )
{
    int nlast;
    int nstart;
    int i = 0; // the debug info records it; nothing reads it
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
            case 'R':
            case 'G':
            case 'B':
            case 'Y':
            case 'W':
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
void ccThBBSCtrl::DrawWritingMsgPage()
{
    int my;
    int line;
    int start;
    int last;
    int nkanji;
    ccBBSMsgObj *pmsg;
    int frameCnt;
    int strCnt;
    int lineIndex;
    int noColLength;
    int bDrawEnd;
    char strbuff[128];
    ccKanji *kanjiTmp;
    int dateX;
    // the debug info records these; nothing reads them
    char *sentence = 0;
    int maxline = 0;
    int x = 0;
    int y = 0;
    int copySize = 0;
    int dateY = 0;
    int rmax = 0;

    my = 216;
    pmsg = m_WriteMsgPage.msgObj;
    m_MsgPage.m_Anm.Draw();
    m_WriteMsgPage.kNewMsg.dx = 100.0f;
    m_WriteMsgPage.kNewMsg.dy = 100.0f;
    m_WriteMsgPage.kNewMsg.Disp( "\x90V\x8bK\x93\xfc\x97\xcd\x89\xe6\x96\xca", -1, 1.0f, 1.0f );
    frameCnt = m_WriteMsgPage.frameCnt;
    strCnt = m_WriteMsgPage.strCnt;
    lineIndex = m_WriteMsgPage.lineIndex;
    noColLength = m_WriteMsgPage.noColLength;
    bDrawEnd = m_WriteMsgPage.bDrawEnd;
    start = m_WriteMsgPage.startLine;
    if ( lineIndex < start )
    {
        start = lineIndex;
    }
    if ( bDrawEnd == 0 && start + 9 < lineIndex )
    {
        start++;
    }
    last = lineIndex;
    if ( start + 10 < lineIndex )
    {
        last = start + 10;
    }
    if ( start == 0 )
    {
        dateX = strlen( pmsg->m_msgList->title ) * 8 + 54;
        SetSpriteUV( m_maskBbs, 512, pmsg->m_msgList->dateindex * 16 );
        SetSpriteSrcSize( m_maskBbs, 64, 16 );
        SetSpriteDrawSize( m_maskBbs, 64.0f, 16.0f );
        SetSpritePosInt( m_maskBbs, dateX, 216 );
        m_maskBbs->MakePacket( 0, 1 );
    }
    m_MsgPage.m_sbLow.SetRange( 0, pmsg->m_msgList->maxLines + 3 );
    m_MsgPage.m_sbLow.SetPos( start );
    SetSpriteUV( m_maskBbs, 256, 16 );
    SetSpriteSrcSize( m_maskBbs, 8, 5 );
    SetSpriteDrawSizeInt( m_maskBbs, 5, m_MsgPage.m_sbLow.m_bLength );
    SetSpritePosInt( m_maskBbs, 472, m_MsgPage.m_sbLow.m_bPos + 225 );
    m_maskBbs->MakePacket( 0, 1 );
    nkanji = 0;
    for ( line = start; line < last; line++, my += 18 )
    {
        if ( pmsg->m_sentenceTbl[line] )
        {
            kanjiTmp = m_MsgPage.m_kMsgTbl[nkanji++];
            SetSpritePos( kanjiTmp, 40.0f, my );
            kanjiTmp->Disp( pmsg->m_sentenceTbl[line], -1, 1.0f, 1.0f );
        }
    }
    if ( lineIndex < pmsg->m_msgList->maxLines + 3 && pmsg->m_sentenceTbl[lineIndex] )
    {
        ccStrRangeCopy( strbuff, pmsg->m_sentenceTbl[lineIndex], 0, strCnt );
        kanjiTmp = m_MsgPage.m_kMsgTbl[nkanji];
        SetSpritePos( kanjiTmp, 40.0f, my );
        kanjiTmp->Disp( strbuff, -1, 1.0f, 1.0f );
    }
    frameCnt++;
    if ( frameCnt > 5 )
    {
        strCnt++;
        frameCnt = 0;
    }
    if ( noColLength >> 1 < strCnt )
    {
        lineIndex++;
        noColLength = -1;
        if ( lineIndex < pmsg->m_msgList->maxLines + 3 )
        {
            noColLength = pmsg->GetLineLengthNoColor( lineIndex - 3 );
        }
        strCnt = 0;
    }
    if ( pmsg->m_msgList->maxLines + 2 < lineIndex )
    {
        bDrawEnd = 1;
        lineIndex = pmsg->m_msgList->maxLines + 3;
    }
    if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
    {
        if ( bDrawEnd )
        {
            ExitWritingMsgPage();
        }
        else
        {
            lineIndex = pmsg->m_msgList->maxLines + 3;
        }
    }
    m_WriteMsgPage.frameCnt = frameCnt;
    m_WriteMsgPage.strCnt = strCnt;
    m_WriteMsgPage.lineIndex = lineIndex;
    m_WriteMsgPage.noColLength = noColLength;
    m_WriteMsgPage.bDrawEnd = bDrawEnd;
    m_WriteMsgPage.startLine = start;
}

/*
================
ccThBBSCtrl::ExitWritingMsgPage
================
*/
#ifdef NON_MATCHING // 004029b0 ExitWritingMsgPage__11ccThBBSCtrlFv OPEN: 14 of 55 words, register/schedule: retail keeps the loop index in a0 and loads the message index into a1; ours has them swapped
void ccThBBSCtrl::ExitWritingMsgPage()
{
    ccBBSMsgObj *pmsg;
    ccBBSThreadObj *pth;
    int index;

    saveData->SetBbsRead( m_WriteMsgPage.thIndex, m_WriteMsgPage.msgIndex );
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
            DrawScrollMarkMask( m_scrollMark.m_setMask, 390.0f );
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
#ifdef NON_MATCHING // 00403060 DrawMessagePage__11ccThBBSCtrlFv OPEN: 4 of 537 words, register/schedule: retail loads the bbsList message index, thread index and saveData in that order (v1, a0, a1); ours loads saveData first (the same shape as ExitWritingMsgPage's store)
void ccThBBSCtrl::DrawMessagePage()
{
    int i;
    int ty;
    int my;
    int dateX;
    int dateY;
    ccBBSThreadObj *pth;
    ccBBSMsgObj *pmsg;
    int sbPos;
    int startLine;
    int maxLine;
    int extraLines;
    ccKanji *kanjiTmp;
    int thLine;

    m_MsgPage.m_Anm.Draw();
    dateY = 81;
    pth = m_ThreadTbl[m_ThreadPage.index];
    if ( pth->m_maxVisibles == 0 )
    {
        m_MsgPage.m_kNoMsg.dx = 151.0f;
        m_MsgPage.m_kNoMsg.dy = 100.0f;
        m_MsgPage.m_kNoMsg.Disp( "\x83\x81\x83" "b\x83Z\x81[\x83W\x82\xcd\x88\xea\x82\xc2\x82\xe0\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81" "B", -1, 1.0f, 1.0f );
        if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
        {
            ccSeOn( 7 );
            m_MsgPage.thStart = 0;
            m_MsgPage.thExtra = 0;
            m_MsgPage.index = 0;
            m_MsgPage.iDrawState = 0;
            m_MsgPage.msgStart = 0;
            m_MsgPage.msgLast = 0;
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
            return;
        }
        return;
    }
    sbPos = 0;
    if ( m_MsgPage.thExtra )
    {
        sbPos = m_MsgPage.thStart + 1;
    }
    m_MsgPage.m_sbHigh.SetRange( 0, pth->m_maxVisibles + 1 );
    m_MsgPage.m_sbHigh.SetPos( sbPos );
    SetSpriteUV( m_maskBbs, 256, 16 );
    SetSpriteSrcSize( m_maskBbs, 8, 5 );
    SetSpriteDrawSizeInt( m_maskBbs, 5, m_MsgPage.m_sbHigh.m_bLength );
    SetSpritePosInt( m_maskBbs, 472, m_MsgPage.m_sbHigh.m_bPos + 62 );
    m_maskBbs->MakePacket( 0, 1 );
    extraLines = m_MsgPage.thExtra;
    startLine = m_MsgPage.thStart;
    if ( m_MsgPage.index < startLine )
    {
        startLine = m_MsgPage.index;
    }
    if ( m_MsgPage.index >= extraLines + ( startLine + 6 ) )
    {
        startLine = m_MsgPage.index - 6 - extraLines;
        extraLines++;
        if ( extraLines > 1 )
        {
            extraLines = 1;
            startLine++;
        }
    }
    m_MsgPage.thStart = startLine;
    m_MsgPage.thExtra = extraLines;
    maxLine = extraLines + ( startLine + 6 );
    if ( pth->m_maxVisibles < maxLine )
    {
        maxLine = pth->m_maxVisibles;
    }
    if ( extraLines == 0 )
    {
        m_MsgPage.m_kThread.dx = 80.0f;
        m_MsgPage.m_kThread.dy = 65.0f;
        m_MsgPage.m_kThread.Disp( pth->m_thList->title, -1, 1.0f, 1.0f );
    }
    if ( extraLines == 0 || extraLines == 1 )
    {
        my = 16 - extraLines * 16;
        ty = my + 65;
        SetSpriteUV( m_maskBbs, 0, 16 );
        SetSpriteSize( m_maskBbs, 16, 16 );
        SetSpritePosInt( m_maskBbs, 80, ty );
        m_maskBbs->MakePacket( 0, 1 );
        if ( extraLines == 0 && pth->BbsCheck() == 1 )
        {
            SetSpriteUV( m_maskBbs, 0, 0 );
            SetSpriteSize( m_maskBbs, 32, 16 );
            SetSpritePos( m_maskBbs, 48.0f, 65.0f );
            m_maskBbs->MakePacket( 0, 1 );
        }
    }
    if ( extraLines == 0 )
    {
        dateY = 97;
    }
    else if ( extraLines > 0 )
    {
        dateY = 81;
    }
    kanjiTmp = m_MsgPage.m_kTitleTbl[m_MsgPage.index - startLine];
    SetSpriteColor( kanjiTmp, 4 );
    thLine = 0;
    for ( ; startLine < maxLine; startLine++, dateY += 16 )
    {
        pmsg = pth->m_msgTbl[startLine];
        kanjiTmp = m_MsgPage.m_kTitleTbl[thLine++];
        SetSpritePos( kanjiTmp, 112.0f, dateY );
        kanjiTmp->Disp( pmsg->m_msgList->title, -1, 1.0f, 1.0f );
        SetSpriteColor( kanjiTmp, 7 );
        if ( saveData->GetBbsState( pth->m_logicalindex, pmsg->m_logicalindex ) == 1 )
        {
            SetSpriteUV( m_maskBbs, 0, 0 );
            SetSpriteSize( m_maskBbs, 32, 16 );
            SetSpritePos( m_maskBbs, 48.0f, dateY );
            m_maskBbs->MakePacket( 0, 1 );
        }
        if ( startLine == pth->m_maxVisibles - 1 )
        {
            SetSpriteUV( m_maskBbs, 0, 48 );
            SetSpriteSize( m_maskBbs, 16, 16 );
            SetSpritePos( m_maskBbs, 80.0f, dateY );
            m_maskBbs->MakePacket( 0, 1 );
        }
        else
        {
            SetSpriteUV( m_maskBbs, 0, 32 );
            SetSpriteSize( m_maskBbs, 16, 16 );
            SetSpritePos( m_maskBbs, 80.0f, dateY );
            m_maskBbs->MakePacket( 0, 1 );
        }
        SetSpriteUV( m_maskBbs, 256, 32 );
        SetSpriteSize( m_maskBbs, 16, 16 );
        SetSpritePos( m_maskBbs, 96.0f, dateY );
        m_maskBbs->MakePacket( 0, 1 );
        dateX = strlen( pmsg->m_msgList->title ) * 8 + 126;
        SetSpriteUV( m_maskBbs, 512, pmsg->m_msgList->dateindex * 16 );
        SetSpriteSrcSize( m_maskBbs, 64, 16 );
        SetSpriteDrawSize( m_maskBbs, 64.0f, 16.0f );
        SetSpritePosInt( m_maskBbs, dateX, dateY );
        m_maskBbs->MakePacket( 0, 1 );
    }
    switch ( m_MsgPage.iDrawState )
    {
    case 0:
        if ( pth->m_maxVisibles - maxLine > 0 )
        {
            if ( m_scrollMark.m_blinkFlag && m_scrollMark.m_setMask )
            {
                DrawScrollMarkMask( m_scrollMark.m_setMask, 195.0f );
            }
            if ( m_scrollMark.m_count++ > m_scrollMark.m_blinkInterval )
            {
                m_scrollMark.m_blinkFlag ^= 1;
                m_scrollMark.m_count = 0;
            }
        }
        SelectMessage();
        break;
    case 1:
        ShowMessage();
        break;
    }
}
#endif

/*
================
ccThBBSCtrl::SelectMessage
================
*/
void ccThBBSCtrl::SelectMessage()
{
    ccBBSThreadObj *pth;

    pth = m_ThreadTbl[m_ThreadPage.index];
    if ( ccIsKeyRepeat( 0x1000, 6 ) )
    {
        m_MsgPage.index--;
        ccSeOn( 6 );
    }
    if ( ccIsKeyRepeat( 0x4000, 6 ) )
    {
        m_MsgPage.index++;
        ccSeOn( 6 );
    }
    if ( m_MsgPage.index < 0 )
    {
        m_MsgPage.thExtra--;
        m_MsgPage.index = 0;
        if ( m_MsgPage.thExtra == -1 )
        {
            m_MsgPage.index = pth->m_maxVisibles - 1;
            if ( m_MsgPage.thStart )
            {
                m_MsgPage.thExtra = 1;
            }
        }
    }
    if ( m_MsgPage.index > pth->m_maxVisibles - 1 )
    {
        m_MsgPage.index = 0;
        m_MsgPage.thExtra = 0;
    }
    if ( m_MsgPage.thExtra < 0 )
    {
        m_MsgPage.thExtra = 0;
    }
    if ( m_MsgPage.thExtra > 1 )
    {
        m_MsgPage.thExtra = 1;
    }
    if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
    {
        m_MsgPage.iDrawState = 1;
        ccSeOn( 4 );
    }
    else if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
    {
        ccSeOn( 7 );
        ReturnToThreadPage();
    }
}

/*
================
ccThBBSCtrl::ShowMessage
================
*/
void ccThBBSCtrl::ShowMessage()
{
    ccBBSThreadObj *pth;
    ccBBSMsgObj *pmsg;
    int lastLine;
    int msgLine;
    int my;
    int startLine;
    ccKanji *kanjiTmp;
    // the debug info records these; nothing reads them
    int tx = 0;
    int ty = 0;
    int i = 0;
    int rmin = 0;
    int rmax = 0;

    pth = m_ThreadTbl[m_ThreadPage.index];
    pmsg = pth->m_msgTbl[m_MsgPage.index];
    if ( m_MsgPage.msgStart > pmsg->m_msgList->maxLines - 7 )
    {
        m_MsgPage.msgStart = pmsg->m_msgList->maxLines - 7;
    }
    if ( m_MsgPage.msgStart < 0 )
    {
        m_MsgPage.msgStart = 0;
    }
    m_MsgPage.msgLast = m_MsgPage.msgStart + 10;
    if ( m_MsgPage.msgLast > pmsg->m_msgList->maxLines + 3 )
    {
        m_MsgPage.msgLast = pmsg->m_msgList->maxLines + 3;
    }
    m_MsgPage.m_sbLow.SetRange( 0, pmsg->m_msgList->maxLines + 3 );
    m_MsgPage.m_sbLow.SetPos( m_MsgPage.msgStart );
    SetSpriteUV( m_maskBbs, 256, 16 );
    SetSpriteSrcSize( m_maskBbs, 8, 5 );
    SetSpriteDrawSizeInt( m_maskBbs, 5, m_MsgPage.m_sbLow.m_bLength );
    SetSpritePosInt( m_maskBbs, 472, m_MsgPage.m_sbLow.m_bPos + 225 );
    m_maskBbs->MakePacket( 0, 1 );
    if ( pmsg->m_msgList->maxLines + 3 - m_MsgPage.msgLast > 0 )
    {
        if ( m_scrollMark.m_blinkFlag && m_scrollMark.m_setMask )
        {
            DrawScrollMarkMask( m_scrollMark.m_setMask, 395.0f );
        }
        if ( m_scrollMark.m_count++ > m_scrollMark.m_blinkInterval )
        {
            m_scrollMark.m_blinkFlag ^= 1;
            m_scrollMark.m_count = 0;
        }
    }
    if ( m_MsgPage.msgStart == 0 )
    {
        SetSpriteUV( m_maskBbs, 512, pmsg->m_msgList->dateindex * 16 );
        SetSpriteSrcSize( m_maskBbs, 64, 16 );
        SetSpriteDrawSize( m_maskBbs, 64.0f, 16.0f );
        SetSpritePosInt( m_maskBbs, strlen( pmsg->m_msgList->title ) * 8 + 54, 216 );
        m_maskBbs->MakePacket( 0, 1 );
    }
    my = 216;
    startLine = m_MsgPage.msgStart;
    lastLine = m_MsgPage.msgLast;
    msgLine = 0;
    for ( ; startLine < lastLine; my += 18, startLine++ )
    {
        if ( pmsg->m_sentenceTbl[startLine] )
        {
            kanjiTmp = m_MsgPage.m_kMsgTbl[msgLine];
            SetSpritePos( kanjiTmp, 48.0f, my );
            kanjiTmp->Disp( pmsg->m_sentenceTbl[startLine], -1, 1.0f, 1.0f );
            msgLine++;
        }
    }
    if ( ccIsKeyRepeat( 0x1000, 6 ) )
    {
        m_MsgPage.msgStart--;
        if ( m_MsgPage.msgStart < 0 )
        {
            m_MsgPage.msgStart = 0;
        }
    }
    if ( ccIsKeyRepeat( 0x4000, 6 ) )
    {
        m_MsgPage.msgStart++;
    }
    if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
    {
        ccSeOn( 7 );
        m_MsgPage.msgStart = 0;
        m_MsgPage.msgLast = 0;
        m_MsgPage.iDrawState = 0;
        pmsg->SetSaveState( 3 );
    }
}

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
ccBBSThreadObj::~ccBBSThreadObj()
{
    ccBBSMsgObj *p;
    int i;

    for ( i = 0; i < m_maxVisibles; i++ )
    {
        p = m_msgTbl[i];
        if ( p->m_read == 3 )
        {
            saveData->SetBbsRead( m_logicalindex, p->m_logicalindex );
        }
        delete p;
        m_msgTbl[i] = 0;
    }
}

/*
================
ccBBSThreadObj::Init
================
*/
void ccBBSThreadObj::Init( ccBBSThreadList *th, int logic )
{
    m_thList = th;
    m_logicalindex = logic;
    CreateViewTbl();
    m_read = BbsCheck();
}

/*
================
ccBBSThreadObj::CreateViewTbl
================
*/
void ccBBSThreadObj::CreateViewTbl()
{
    ccBBSMsgObj *p;
    int i;
    int state;

    m_maxVisibles = 0;
    for ( i = 0; i < 128; i++ )
    {
        m_msgTbl[i] = 0;
    }
    for ( i = 0; i < m_thList->msgNum; i++ )
    {
        state = saveData->GetBbsState( m_logicalindex, i );
        if ( state )
        {
            if ( state == 7 )
            {
                state = 1;
            }
            p = new ccBBSMsgObj;
            p->Init( this, i, &m_thList->msgList[i], state );
            m_msgTbl[m_maxVisibles] = p;
            m_maxVisibles++;
        }
    }
}

/*
================
ccBBSThreadObj::BbsCheck
================
*/
#ifdef NON_MATCHING // 004041f0 BbsCheck__14ccBBSThreadObjFv OPEN: 4 of 31 words, register/schedule: retail loads the message index, then the thread index, then saveData and sums thread offset + saveData before the message index; ours takes saveData in the other register
int ccBBSThreadObj::BbsCheck()
{
    ccBBSMsgObj * *tbl;
    int i;

    tbl = m_msgTbl;
    for ( i = 0; i < m_maxVisibles; i++ )
    {
        if ( saveData->GetBbsState( m_logicalindex, tbl[i]->m_logicalindex ) == 1 )
        {
            return 1;
        }
    }
    return 3;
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
ccBBSMsgObj::~ccBBSMsgObj()
{
    delete[] m_lpTransName;
}

/*
================
ccBBSMsgObj::Init
================
*/
void ccBBSMsgObj::Init( ccBBSThreadObj *parent, int logic, ccBBSMsgList *list, int state )
{
    int buffsize;
    int i;

    m_lpParent = parent;
    m_logicalindex = logic;
    m_msgList = list;
    m_read = state;
    m_MaxMsgTbl = m_msgList->maxLines + 3;
    if ( m_MaxMsgTbl > 10 )
    {
        m_MaxMsgTbl = 10;
    }
    buffsize = strlen( m_msgList->transname ) + strlen( "Author: " );
    m_lpTransName = new char[buffsize + 1];
    strcpy( m_lpTransName, "Author: " );
    strcat( m_lpTransName, m_msgList->transname );
    for ( i = 0; i < 128; i++ )
    {
        m_sentenceTbl[i] = 0;
    }
    m_sentenceTbl[0] = m_msgList->title;
    m_sentenceTbl[1] = m_lpTransName;
    m_sentenceTbl[2] = 0;
    if ( m_lpParent->m_logicalindex == 29 && m_logicalindex == 1 )
    {
        _SetupTimeIdolMessage();
    }
    else
    {
        for ( i = 3; i < m_msgList->maxLines + 3; i++ )
        {
            m_sentenceTbl[i] = GetLineText( i - 3 );
        }
    }
}

/*
================
ccBBSMsgObj::_SetupTimeIdolMessage
================
*/
#ifdef NON_MATCHING // 00404490 _SetupTimeIdolMessage__11ccBBSMsgObjFv OPEN: 30 of 93 words, register/schedule: retail loads saveData before the rank offset and computes the second sentence index (i + 1) separately; ours folds it into the store offset
void ccBBSMsgObj::_SetupTimeIdolMessage()
{
    int rank;
    int i;

    for ( i = 3; i < m_msgList->maxLines + 3; i++ )
    {
        m_sentenceTbl[i] = GetLineText( i - 3 );
    }
    i = 7;
    for ( rank = 0; rank < 5; rank++ )
    {
        memset( m_timeRankTime[rank], 0, 61 );
        memset( m_timeRankName[rank], 0, 61 );
        strcpy( m_timeRankTime[rank], "Time:   " );
        strcpy( m_timeRankName[rank], "Player: " );
        strcat( m_timeRankTime[rank], saveData->timeIdolRankStr[rank][1] );
        strcat( m_timeRankName[rank], saveData->timeIdolRankStr[rank][0] );
        m_sentenceTbl[i] = m_timeRankTime[rank];
        m_sentenceTbl[i + 1] = m_timeRankName[rank];
        i += 5;
    }
}
#endif

/*
================
ccBBSMsgObj::GetLineLengthNoColor
================
*/
int ccBBSMsgObj::GetLineLengthNoColor( int line )
{
    char *sentence;
    int i;
    int cnt;
    int len;

    sentence = m_sentenceTbl[line + 3];
    cnt = 0;
    len = strlen( sentence );
    for ( i = 0; i < len; )
    {
        if ( sentence[i] == 0 )
        {
            break;
        }
        if ( sentence[i] == '#' && i < len - 1 )
        {
            switch ( sentence[i + 1] )
            {
            case 'R':
            case 'G':
            case 'B':
            case 'Y':
            case 'W':
                i += 2;
                break;
            default:
                cnt++;
                i++;
                break;
            }
        }
        else
        {
            i++;
            cnt++;
        }
    }
    return cnt;
}

/*
================
ccBBSMsgObj::GetLineText
================
*/
char *ccBBSMsgObj::GetLineText( int line )
{
    char *start;
    char *tmp;
    int i;

    start = m_msgList->message;
    tmp = start;
    for ( i = 0; i != line; )
    {
        if ( *tmp == 0 )
        {
            i++;
            tmp++;
            start = tmp;
        }
        else
        {
            tmp++;
        }
    }
    return start;
}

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


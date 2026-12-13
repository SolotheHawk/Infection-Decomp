// webnews.cpp -- TODO: one-line purpose

#include "source/webnews.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/filelib.h"
#include "system/sprite.h"
#include "system/thread.h"

/*
================
Web_control::MainWebNews
================
*/
#ifdef NON_MATCHING // 0040d1d0 MainWebNews__11Web_controlFv
int Web_control::MainWebNews() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::Web_control
================
*/
#ifdef NON_MATCHING // 0040d320 __ct__11Web_controlFv OPEN: 101 of 100 words, inline/call set: unwritten (scaffold body; only the members' own constructors and destructors)
Web_control::Web_control() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::~Web_control
================
*/
#ifdef NON_MATCHING // 0040d4b0 __dt__11Web_controlFv OPEN: 66 of 65 words, inline/call set: unwritten (scaffold body; only the members' own constructors and destructors)
Web_control::~Web_control() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::AddHtmlList
================
*/
#ifdef NON_MATCHING // 0040d5c0 AddHtmlList__11Web_controlFv
void Web_control::AddHtmlList() /* from the debug info: check the parameter types */
{
    int checkListNo;                         // s0
    int Flg;                                 // v0
    // TODO
}
#endif

/*
================
Web_control::ResetWebNews
================
*/
#ifdef NON_MATCHING // 0040d6e0 ResetWebNews__11Web_controlFv
void Web_control::ResetWebNews() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::SetData
================
*/
#ifdef NON_MATCHING // 0040d780 SetData__11Web_controlFP8ccStreamP7ccLayer
void Web_control::SetData( ccStream *ccsc, ccLayer *layer ) /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::WebDataSet
================
*/
#ifdef NON_MATCHING // 0040d860 WebDataSet__11Web_controlFv
void Web_control::WebDataSet() /* from the debug info: check the parameter types */
{
    int m;                                   // v1
    // TODO
}
#endif

/*
================
Web_control::WebList
================
*/
#ifdef NON_MATCHING // 0040da30 WebList__11Web_controlFv
HtmlData *Web_control::WebList() /* from the debug info: check the parameter types */
{
    HtmlData *tempHtml;                      // s0
    // TODO
}
#endif

/*
================
Web_control::HtmlDataSet
================
*/
void Web_control::HtmlDataSet()
{
    SetLength();
    WriteList();
    if ( setPage() == 1 )
    {
        Webmode = 3;
        pushflg = 0;
        pushcnt = 0;
        game->enableReset = 1;
    }
}

/*
================
Web_control::DrawBack
================
*/
void Web_control::DrawBack()
{
    if ( Webmode == 3 && WebMask )
    {
        WebMask->SendPacket();
        WebScrmask->SendPacket();
    }
    if ( mask )
    {
        mask->SendPacket();
    }
}

/*
================
Web_control::MoveCur
================
*/
#ifdef NON_MATCHING // 0040dc10 MoveCur__11Web_controlFv
void Web_control::MoveCur() /* from the debug info: check the parameter types */
{
    int SW;                                  // v1
    int Listremit;                           // a2
    // TODO
}
#endif

/*
================
Web_control::WebMove
================
*/
#ifdef NON_MATCHING // 0040ded0 WebMove__11Web_controlFv
void Web_control::WebMove() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::WriteList
================
*/
#ifdef NON_MATCHING // 0040e0f0 WriteList__11Web_controlFv
void Web_control::WriteList() /* from the debug info: check the parameter types */
{
    float kh;                                // $f20
    HtmlData * *theIterator;                 // s3
    int csr;                                 // s2
    HtmlData *Temphtml;                      // s1
    char colorfrom[20];                      // sp+160
    char colortitle[34];                     // sp+112
    int n;                                   // s0
    int counter;                             // v0
    // TODO
}
#endif

/*
================
Web_control::TimeAlphaCurDraw
================
*/
#ifdef NON_MATCHING // 0040e3c0 TimeAlphaCurDraw__11Web_controlFiiiP6ccMask
void Web_control::TimeAlphaCurDraw( int x, int y, int Modeflg, ccMask *MaskData ) /* from the debug info: check the parameter types */
{
    ccMask *TempMask;                        // s0
    int Sw;                                  // v0
    int tp1;                                 // a0
    int tp0;                                 // v0
    int TmpAlpha;                            // v1
    // TODO
}
#endif

/*
================
Web_control::SetLength
================
*/
#ifdef NON_MATCHING // 0040e5d0 SetLength__11Web_controlFv
void Web_control::SetLength() /* from the debug info: check the parameter types */
{
    float Len;                               // $f1
    float moveY;                             // $f1
    float y;                                 // sp+16
    float x;                                 // $f3
    float Temp;                              // $f2
    float T;                                 // sp+16
    float h;                                 // sp+16
    // TODO
}
#endif

/*
================
Web_control::DrawPage
================
*/
#ifdef NON_MATCHING // 0040e700 DrawPage__11Web_controlFv
void Web_control::DrawPage() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::SetWebLength
================
*/
#ifdef NON_MATCHING // 0040e7e0 SetWebLength__11Web_controlFv
void Web_control::SetWebLength() /* from the debug info: check the parameter types */
{
    int moveY;                               // v0
    float breakRemit;                        // $f22
    float Len;                               // $f2
    float y;                                 // sp+64
    float x;                                 // $f21
    float Temp;                              // $f20
    float T;                                 // sp+64
    float h;                                 // sp+64
    // TODO
}
#endif

/*
================
Web_control::SetWeb
================
*/
void Web_control::SetWeb()
{
    if ( delflg != 0 )
    {
        delete WebMask;
        delete WebScrmask;
        WebMask = 0;
        WebScrmask = 0;
        delflg = 0;
    }
    PreMode = 1;
}

/*
================
Web_control::setPage
================
*/
#ifdef NON_MATCHING // 0040ea50 setPage__11Web_controlFv
int Web_control::setPage() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
LoadHtml
================
*/
void Web_control::LoadHtml( ccTscb *tscb )
{
    tscb->name = "PAGE LOAD";
    ccLoadFLAddOne( (ccFileList *)tscb->param[1] );
    tscb->param[0] = 1;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
Web_control::DeleteWeb
================
*/
#ifdef NON_MATCHING // 0040ec10 DeleteWeb__11Web_controlFv
void Web_control::DeleteWeb() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Web_control::PreviwWeb
================
*/
#ifdef NON_MATCHING // 0040ed10 PreviwWeb__11Web_controlFv
void Web_control::PreviwWeb() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

// __sinit_webnews.cpp: the compiler's static initializer for this unit's globals


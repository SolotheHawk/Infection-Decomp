// acces.cpp -- TODO: one-line purpose

#include "source/acces.h"
#include "source/filelib.h"
#include "source/stream.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/thread.h"

/*
================
Acces_control::MainAcces_control
================
*/
#ifdef NON_MATCHING // 00403c40 MainAcces_control__13Acces_controlFv OPEN: unwritten (empty body): reads the wallList vector (its end pointer and size), whose element type is not recovered
int Acces_control::MainAcces_control() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Acces_control::Acces_control
================
*/
#ifdef NON_MATCHING // 00403d50 __ct__13Acces_controlFv OPEN: unwritten (empty body): not attempted in this pass
Acces_control::Acces_control() /* from the debug info: check the parameter types */
{
    int i;                                   // v1
    // TODO
}
#endif

/*
================
Acces_control::~Acces_control
================
*/
#ifdef NON_MATCHING // 00403fb0 __dt__13Acces_controlFv OPEN: 26 of 70 words, size/frame: the MSL vector wallList is released in retail (its storage freed after the arrays); the vector element type is not recovered
Acces_control::~Acces_control()
{
    if ( PhantomAnm != 0 )
    {
        delete [] PhantomAnm;
        PhantomAnm = 0;
    }
    if ( kanji != 0 )
    {
        delete [] kanji;
        kanji = 0;
    }
    if ( mask != 0 )
    {
        delete mask;
        mask = 0;
    }
    if ( scrmask != 0 )
    {
        delete scrmask;
        scrmask = 0;
    }
    if ( ScrLayer != 0 )
    {
        delete ScrLayer;
        ScrLayer = 0;
    }
}
#endif

/*
================
Acces_control::ResetData
================
*/
void Acces_control::ResetData()
{
    pushflg = 0;
    pushcnt = 0;
    listNO = 0;
    MinMax = 0;
    Accesmode = 0;
    KillFlg = 0;
}

/*
================
Acces_control::SetData
================
*/
#ifdef NON_MATCHING // 004040f0 SetData__13Acces_controlFv OPEN: unwritten (empty body): fills wallList, an MSL vector whose element type is not recovered
void Acces_control::SetData() /* from the debug info: check the parameter types */
{
    int m;                                   // a0
    // TODO
}
#endif

/*
================
Acces_control::ControlDataSet
================
*/
#ifdef NON_MATCHING // 004043c0 ControlDataSet__13Acces_controlFP7ccLayerP5ccAnmP8WallData OPEN: 27 of 36 words, register/schedule, size or frame: the SetFrame argument order and the RECT loads are scheduled differently, not closed
void Acces_control::ControlDataSet( ccLayer *TempLayer, ccAnm *Back, WallData *wall )
{
    layer = TempLayer;
    layer->view->SetFrame( laysize.x, laysize.y, laysize.wid, laysize.hi, laysize.wid / 2.0f, laysize.hi / 2.0f, 1.0f, 6.0f / 7.0f );
    OldWall = wall;
    Temp = Back;
}
#endif

/*
================
Acces_control::DelData
================
*/
void Acces_control::DelData()
{
    if ( kanji != 0 )
    {
        delete [] kanji;
        kanji = 0;
    }
    if ( mask != 0 )
    {
        delete mask;
        mask = 0;
    }
    if ( scrmask != 0 )
    {
        delete scrmask;
        scrmask = 0;
    }
    if ( ScrLayer != 0 )
    {
        delete ScrLayer;
        ScrLayer = 0;
    }
}

/*
================
Acces_control::AddWallList
================
*/
#ifdef NON_MATCHING // 004044f0 AddWallList__13Acces_controlFv OPEN: unwritten (empty body): appends to wallList, an MSL vector whose element type is not recovered
void Acces_control::AddWallList() /* from the debug info: check the parameter types */
{
    int ListNo;                              // s1
    int checkListNo;                         // s0
    int Flg;                                 // v0
    // TODO
}
#endif

/*
================
Acces_control::WallList
================
*/
#ifdef NON_MATCHING // 00404710 WallList__13Acces_controlFv OPEN: unwritten (empty body): walks wallList, an MSL vector whose element type is not recovered
void Acces_control::WallList() /* from the debug info: check the parameter types */
{
    // TODO
}
#endif

/*
================
Acces_control::TimeAlphaCurDraw
================
*/
#ifdef NON_MATCHING // 00404860 TimeAlphaCurDraw__13Acces_controlFiii OPEN: unwritten (empty body): not attempted in this pass
void Acces_control::TimeAlphaCurDraw( int x, int y, int Modeflg ) /* from the debug info: check the parameter types */
{
    int Sw;                                  // v0
    int tp1;                                 // a2
    int tp0;                                 // v0
    int TmpAlpha;                            // v1
    // TODO
}
#endif

/*
================
Acces_control::CheckPhantomWall
================
*/
#ifdef NON_MATCHING // 00404a80 CheckPhantomWall__13Acces_controlFP8WallData OPEN: unwritten (empty body): not attempted in this pass
void Acces_control::CheckPhantomWall( WallData *Data ) /* from the debug info: check the parameter types */
{
    ccStream *Phantccsc;                     // s1
    int CharID[9];                           // sp+64
    int i;                                   // s0
    // TODO
}
#endif

/*
================
Acces_control::ChangeWall
================
*/
#ifdef NON_MATCHING // 00404c70 ChangeWall__13Acces_controlFv OPEN: unwritten (empty body): indexes wallList (the vector accessor), whose element type is not recovered
int Acces_control::ChangeWall() /* from the debug info: check the parameter types */
{
    ccStream *Backccsc;                      // v0
    WallData *NewWall;                       // s0
    // TODO
}
#endif

/*
================
ccThWallLoad
================
*/
void Acces_control::ccThWallLoad( void *tscbtemp )
{
    ((ccTscb *)tscbtemp)->name = "WALL LOAD";
    ccLoadFLAddOne( (ccFileList *)((ccTscb *)tscbtemp)->param[1] );
    ((ccTscb *)tscbtemp)->param[0] = 1;
    for ( ;; )
    {
        ((ccTscb *)tscbtemp)->Breath( 1 );
    }
}

/*
================
Acces_control::DrawBack
================
*/
void Acces_control::DrawBack()
{
    if ( mask != 0 )
    {
        mask->SendPacket();
    }
    if ( scrmask != 0 )
    {
        scrmask->SendPacket();
    }
}

/*
================
Acces_control::PhantomDrawBack
================
*/
#ifdef NON_MATCHING // 00404e90 PhantomDrawBack__13Acces_controlFv OPEN: 7 of 36 words, register/schedule: retail computes the PhantomAnm slot before loading the array pointer; not closed
void Acces_control::PhantomDrawBack()
{
    int i;
    for ( i = 0; i < 9; i++ )
    {
        if ( PhantomAnm[i].anmIndex != 0 )
        {
            PhantomAnm[i]._AnimateForward( PhantomAnm[i].frameSpd );
        }
        PhantomAnm[i].Draw();
    }
}
#endif

/*
================
Acces_control::SetLength
================
*/
#ifdef NON_MATCHING // 00404f20 SetLength__13Acces_controlFv OPEN: unwritten (empty body): not attempted in this pass
void Acces_control::SetLength() /* from the debug info: check the parameter types */
{
    float Len;                               // $f2
    float moveY;                             // $f1
    float y;                                 // sp+32
    float x;                                 // $f3
    float Temp;                              // $f2
    float T;                                 // sp+32
    float h;                                 // sp+32
    // TODO
}
#endif

/*
================
Acces_control::WriteList
================
*/
#ifdef NON_MATCHING // 004050c0 WriteList__13Acces_controlFv OPEN: unwritten (empty body): writes wallList, an MSL vector whose element type is not recovered
void Acces_control::WriteList() /* from the debug info: check the parameter types */
{
    WallData * *theIterator;                 // s2
    int csr;                                 // s1
    char colorfrom[20];                      // sp+128
    char colortitle[34];                     // sp+80
    int n;                                   // s0
    int counter;                             // v0
    // TODO
}
#endif

/*
================
Acces_control::ListMove
================
*/
#ifdef NON_MATCHING // 004053d0 ListMove__13Acces_controlFv OPEN: unwritten (empty body): moves entries of wallList, an MSL vector whose element type is not recovered
void Acces_control::ListMove() /* from the debug info: check the parameter types */
{
    int Listremit;                           // a2
    int SW;                                  // v1
    // TODO
}
#endif

// __sinit_acces.cpp: the compiler's static initializer for this unit's globals


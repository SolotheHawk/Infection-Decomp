// loaddisp.cpp -- the loading screen (ccLoadDisp): setup, per-frame display, and the loading thread.

#include "source/loaddisp.h"
#include "source/mother.h"
#include "system/libccs2.h"
#include "system/font.h"
#include "source/camera.h"
#include <string.h>

static ccLoadDisp *ld;

/*
================
ccLoadDisp::~ccLoadDisp
================
*/
#ifdef NON_MATCHING // 0019ac00 __dt__10ccLoadDispFv OPEN: unwritten (scaffold only)
ccLoadDisp::~ccLoadDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDispInit
================
*/
#ifdef NON_MATCHING // 0019ad70 ccLoadDispInit__Fv
ccTscb *ccLoadDispInit()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::setupInit
================
*/
#ifdef NON_MATCHING // 0019b560 setupInit__10ccLoadDispFv OPEN: 3 of 47 words, register/schedule: at the layer store retail loads loadLayer into v0 and the mask into v1 (same order, registers swapped)
void ccLoadDisp::setupInit()
{
    switch ( loadType )
    {
    case 0:
    case 1:
        waku = ccStream::GetCCSAdrs( "xdl_tit" );
        wakuMask = new ccMask( 64, 64 );
        wakuMask->layer = loadLayer;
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
#ifdef NON_MATCHING // 0019b620 townSetup__10ccLoadDispFv
void ccLoadDisp::townSetup()
{
    int towntype;                            // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccLoadDisp::serverSetup
================
*/
#ifdef NON_MATCHING // 0019b7b0 serverSetup__10ccLoadDispFv OPEN: 64 of 67 words, call set: new ccKanji calls __ct__7ccKanjiFv (retail calls __ct__8ccSpriteFv), Init runs on the new temporary (retail reloads it from the stack); sx/sy stored as integer bits (lui+sw), not cvt
// serverNameTbl: retail holds initialised pointers here; its contents are not yet recorded in this unit
static char *serverNameTbl[5];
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
#ifdef NON_MATCHING // 0019b8b0 fieldSetup__10ccLoadDispFv
void ccLoadDisp::fieldSetup()
{
    char *strC;                              // s3
    WORDPARAM *paramC;                       // v0
    char *strB;                              // s2
    WORDPARAM *paramB;                       // v0
    char *strA;                              // s0
    WORDPARAM *paramA;                       // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccLoadDisp::allDisp
================
*/
#ifdef NON_MATCHING // 0019ba50 allDisp__10ccLoadDispFi
void ccLoadDisp::allDisp( int sw )
{
    // TODO
}
#endif

/*
================
ccLoadDisp::townDisp
================
*/
#ifdef NON_MATCHING // 0019bca0 townDisp__10ccLoadDispFv
void ccLoadDisp::townDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::fieldDisp
================
*/
#ifdef NON_MATCHING // 0019bdf0 fieldDisp__10ccLoadDispFv
void ccLoadDisp::fieldDisp()
{
    // TODO
}
#endif

/*
================
ccLoadDisp::serverDisp
================
*/
#ifdef NON_MATCHING // 0019bea0 serverDisp__10ccLoadDispFv
void ccLoadDisp::serverDisp()
{
    // TODO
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
#ifdef NON_MATCHING // 0019c290 ccLoadDispTh__FPv
void ccLoadDispTh( void *data )
{
    int i;                                   // s1
    ccTscb *tsm;                             // s0
    // TODO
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


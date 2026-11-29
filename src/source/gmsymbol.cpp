// gmsymbol.cpp -- TODO: one-line purpose

#include "source/gmsymbol.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"

/*
================
ccSymFire::fade
================
*/
void ccSymFire::fade( int act, int var )
{
    int a;
    int r;
    int g;
    int b;
    unsigned int lcol;

    lcol = eff->color;
    r = lcol & 0xff;
    g = ( lcol >> 8 ) & 0xff;
    b = ( lcol >> 16 ) & 0xff;
    a = ( lcol >> 24 ) & 0xff;
    switch ( act )
    {
    case 0:
        r += var;
        if ( r > 255 )
        {
            r = 255;
        }
        g += var;
        if ( g > 255 )
        {
            g = 255;
        }
        b += var;
        if ( b > 255 )
        {
            b = 255;
        }
        a += var;
        if ( a > 255 )
        {
            a = 255;
        }
        break;
    case 1:
        r -= var;
        if ( r < 0 )
        {
            r = 255;
        }
        g -= var;
        if ( g < 0 )
        {
            g = 255;
        }
        b -= var;
        if ( b < 0 )
        {
            b = 255;
        }
        a -= var;
        if ( a < 0 )
        {
            a = 255;
        }
        break;
    }
    lcol = ( a << 24 ) | ( b << 16 ) | ( g << 8 ) | r;
    eff->color = lcol;
}

/*
================
ccSymFire::main
================
*/
void ccSymFire::main( int sw )
{
    ccTransPosFW2LW( eff->pos, eff->pos );
    switch ( status )
    {
    case 0:
        break;
    case 1:
        switch ( actNum )
        {
        case 0:
            if ( actCnt == 0 )
            {
                eff->scaleY = 1.2f;
                eff->scaleX = 1.2f;
                actCnt++;
            }
            eff->pos[2] += 0.8f;
            if ( anmFlag )
            {
                anmFlag = 0;
                actNum = 1;
                actCnt = 0;
                effAnmPat = 0;
            }
            fade( actNum, 3 );
            break;
        case 1:
            eff->pos[2] += 1.6f;
            fade( actNum, 3 );
            break;
        }
        break;
    case 2:
    case 3:
        break;
    }
    if ( anmFlag == 1 )
    {
        status = 0;
    }
    if ( status )
    {
        if ( sw )
        {
            eff->Draw( effAnmPat );
        }
        effAnmPat++;
        if ( effAnmPat == eff->patNum )
        {
            anmFlag = 1;
        }
    }
}

/*
================
ccEntryGimSymbol
================
*/
ccChar *ccEntryGimSymbol( ccEntry *ent )
{
    ccGimSymbol *gw;

    gw = new ccGimSymbol( ent );
    return gw;
}

/*
================
ccDestGimSymbol
================
*/
static void ccDestGimSymbol( ccEntryObj *obj )
{
    ccGimSymbol *gw;

    gw = (ccGimSymbol *)obj;
    if ( gw->fireFlag )
    {
        gw->deleteFire();
    }
    gw->symDelLight();
    if ( gw->lgt )
    {
        delete gw->lgt;
    }
}

/*
================
ccGimSymbol::ccGimSymbol
================
*/
#ifdef NON_MATCHING // 0045a0d0 __ct__11ccGimSymbolFP7ccEntry
ccGimSymbol::ccGimSymbol( ccEntry *ent )
{
    ccAnm *lanm;                             // s1
    ccClump *lclump;                         // v0
    ccStream *lccsc;                         // s0
    ccCharBaseParam *bParam;                 // v0
    float lposp[4];                          // sp+80
    ccEntryParam *lep;                       // s0
    // TODO
}
#endif

/*
================
ccGimSymbol::initFire
================
*/
void ccGimSymbol::initFire()
{
    ccSymFire *fr;
    int i;

    for ( i = 0; i < 40; i++ )
    {
        fr = &symFire[i];
        fr->status = 0;
        fr->eff = new ccEff( (ccEffChunk *)ccsc->GetChunk( "EFF_x008" ), 0 );
    }
    fireFlag = 1;
}

/*
================
ccGimSymbol::deleteFire
================
*/
void ccGimSymbol::deleteFire()
{
    int i;
    ccSymFire *fr;

    for ( i = 0; i < 40; i++ )
    {
        fr = &symFire[i];
        fr->status = 0;
        delete fr->eff;
    }
    fireFlag = 0;
}

/*
================
ccGimSymbol::setFire
================
*/
#ifdef NON_MATCHING // 0045a600 setFire__11ccGimSymbolFii
void ccGimSymbol::setFire( int ftype, int fnum )
{
    float lpos[4];                           // sp+176
    float lvec[4];                           // sp+160
    float lmat[4][4];                        // sp+96
    int j;                                   // s1
    int i;                                   // a0
    ccSymFire *fr;                           // s0
    // TODO
}
#endif

/*
================
ccGimSymbol::advanceFire
================
*/
void ccGimSymbol::advanceFire()
{
    int i;
    int j;
    ccSymFire *fr;

    for ( i = 0; i < 20; i++ )
    {
        setFire( 1, 1 );
        for ( j = 0; j < 40; j++ )
        {
            fr = &symFire[j];
            if ( fr->status )
            {
                fr->main( 0 );
            }
        }
    }
}

/*
================
ccGimSymbol::invokeEff
================
*/
#ifdef NON_MATCHING // 0045a860 invokeEff__11ccGimSymbolFv
void ccGimSymbol::invokeEff()
{
    float lmat[4][4];                        // sp+64
    float expSpd[4];                         // sp+48
    float expPos[4];                         // sp+32
    // TODO
}
#endif

/*
================
ccGimSymbol::symDelLight
================
*/
void ccGimSymbol::symDelLight()
{
    if ( lgtFlag )
    {
        ccDelLight( lgt );
        lgtFlag = 0;
    }
}

/*
================
ccGimSymbol::main
================
*/
#ifdef NON_MATCHING // 0045aa40 main__11ccGimSymbolFv
unsigned char ccGimSymbol::main()
{
    unsigned char ret;                       // s1
    // TODO
}
#endif

/*
================
ccGimSymbol::symMain
================
*/
#ifdef NON_MATCHING // 0045ab00 symMain__11ccGimSymbolFv
unsigned char ccGimSymbol::symMain()
{
    // TODO
}
#endif

/*
================
ccGimSymbol::objMain
================
*/
#ifdef NON_MATCHING // 0045aed0 objMain__11ccGimSymbolFv
unsigned char ccGimSymbol::objMain()
{
    float lmat[4][4];                        // sp+80
    float expSpd[4];                         // sp+64
    float expPos[4];                         // sp+48
    // TODO
}
#endif


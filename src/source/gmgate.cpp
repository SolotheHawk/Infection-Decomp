// gmgate.cpp -- TODO: one-line purpose

#include "source/gmgate.h"
#include "source/book.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/entctrl.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/roottown.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

static ccChgate *chgate;    // the chaos gate ccEntryGimGate created

#ifdef NON_MATCHING
extern "C" void sceVu0CopyVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );   // libvu0: stand-in for sce.h
#endif

/*
================
ccSetChaosGate
================
*/
#ifdef NON_MATCHING // 00458df0 ccSetChaosGate__Fv
extern ccEntryCtrl *g_entCtrl;  // evmng.cpp: stand-in until a header declares it

void ccSetChaosGate()
{
    ccEntryParam ep;
    float ldirc[4];
    ccDummyPosChunk *dmy;

    dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunkAdrsF( "DMY_gate", 0 );
    ldirc[0] = 0.0f;
    ldirc[1] = 0.0f;
    ldirc[2] = DEG2RAD( -32768 );
    sceVu0CopyVector( ep.pos, dmy->pos );
    sceVu0CopyVector( ep.dirc, ldirc );
    ep.id = 16;
    ep.type = 1;
    ep.area = 0;
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;
    g_entCtrl->entryObject( &ep );
}
#endif

/*
================
ccEntryGimGate
================
*/
ccChar *ccEntryGimGate( ccEntry *ent )
{
    ccChgate *rtgt;

    rtgt = new ccChgate( ent );
    chgate = rtgt;
    return rtgt;
}

/*
================
ccDestChaosGate
================
*/
static void ccDestChaosGate( ccEntryObj *obj )
{
    ccChgate *gw;

    gw = (ccChgate *)obj;
    delete gw->anm1;
    delete gw->clump1;
}

/*
================
ccChgate::ccChgate
================
*/
#ifdef NON_MATCHING // 00458f60 __ct__8ccChgateFP7ccEntry
ccChgate::ccChgate( ccEntry *ent )
{
    ccEntryParam *lep;                       // s1
    // TODO
}
#endif

/*
================
ccChgate::main
================
*/
#ifdef NON_MATCHING // 00459280 main__8ccChgateFv
unsigned char ccChgate::main()
{
    float l;                                 // sp+32
    // TODO
}
#endif

/*
================
ccChgate::gateAnm
================
*/
#ifdef NON_MATCHING // 004593e0 gateAnm__8ccChgateFv
void ccChgate::gateAnm()
{
    // TODO
}
#endif

/*
================
chaosGateInfluence
================
*/
static void chaosGateInfluence( ccChar *p )
{
    ccChgate *gt;

    gt = (ccChgate *)p;
    switch ( gt->affectType )
    {
    case 11:
        if ( gt->gateSw == 0 )
        {
            gt->gateSw = 1;
        }
        else
        {
            gt->gateSw = 3;
        }
        break;
    case 0:
        gt->gateSw = 5;
        break;
    }
}

/*
================
ccGetChgatePosDirc
================
*/
#ifdef NON_MATCHING // 004595d0 ccGetChgatePosDirc__FPfPf
void ccGetChgatePosDirc( float *p, float *d )
{
    sceVu0CopyVector( p, chgate->pos );
    sceVu0CopyVector( d, chgate->dirc );
}
#endif


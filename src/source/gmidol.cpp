// gmidol.cpp -- TODO: one-line purpose

#include "source/gmidol.h"
#include "source/enesub.h"
#include "source/entctrl.h"

/*
================
ccEntryGimIdol
================
*/
ccChar *ccEntryGimIdol( ccEntry *ent )
{
    ccGimIdol *gw;

    gw = new ccGimIdol( ent );
    return gw;
}

/*
================
ccDestGimIdol
================
*/
static void ccDestGimIdol( ccEntryObj *obj )
{
    ccGimIdol *gw;

    gw = (ccGimIdol *)obj;
    if ( gw->boxRadiate )
    {
        delete gw->boxRadiate;
    }
}

/*
================
ccGimIdol::ccGimIdol
================
*/
#ifdef NON_MATCHING // 004596a0 __ct__9ccGimIdolFP7ccEntry
ccGimIdol::ccGimIdol( ccEntry *ent )
{
    ccAnm *lanm;                             // s1
    ccClump *lclump;                         // v0
    ccStream *lccsc;                         // s0
    ccCharBaseParam *bParam;                 // v0
    float lposp[4];                          // sp+80
    ccEntryParam *lep;                       // s1
    // TODO
}
#endif

/*
================
ccGimIdol::main
================
*/
#ifdef NON_MATCHING // 00459920 main__9ccGimIdolFv
unsigned char ccGimIdol::main()
{
    // TODO
}
#endif


// gmfood.cpp -- TODO: one-line purpose

#include "source/gmfood.h"

/*
================
ccEntryGimFood
================
*/
ccChar *ccEntryGimFood( ccEntry *ent )
{
    ccGimFood *gw;

    gw = new ccGimFood( ent );
    return gw;
}

/*
================
ccDestGimFood
================
*/
static void ccDestGimFood( ccEntryObj *obj )
{
}

/*
================
ccGimFood::ccGimFood
================
*/
#ifdef NON_MATCHING // 00458280 __ct__9ccGimFoodFP7ccEntry
ccGimFood::ccGimFood( ccEntry *ent )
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
ccGimFood::actRolling
================
*/
#ifdef NON_MATCHING // 00458580 actRolling__9ccGimFoodFv
void ccGimFood::actRolling()
{
    int yrollEnd;                            // s0
    // TODO
}
#endif

/*
================
ccGimFood::main
================
*/
#ifdef NON_MATCHING // 00458710 main__9ccGimFoodFv
unsigned char ccGimFood::main()
{
    float lcv;                               // sp+32
    int rol_ldf;                             // a0
    int rol_lsf;                             // v0
    float rol_disp;                          // sp+32
    int spr_loop;                            // v0
    int spr_time;                            // v0
    float spr_zoom;                          // sp+32
    // TODO
}
#endif


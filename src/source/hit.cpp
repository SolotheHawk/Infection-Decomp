// hit.cpp -- land hit checks against the current area

#include "source/hit.h"
#include "source/camera.h"
#include "source/mother.h"
#include "system/libhit.h"

/*
================
initHitCheck
================
*/
void initHitCheck()
{
    int area;
    int areaPrev;

    area = game->area;
    areaPrev = game->areaPrev;
    if ( areaPrev == -1 || area == 0 || ( area == 1 && areaPrev == 0 ) )
    {
        initHitCheck1();
    }
}

/*
================
ccLandHitCheck
================
*/
#ifdef NON_MATCHING // 00571e00 ccLandHitCheck__FPfUi
float ccLandHitCheck( float *pos, unsigned int mask )
{
    struct SP
    {
        float s[4];
        float e[4];
        float mp[4];
    };

    SP *sp;                                  // v0
    float resultZ;                           // $f20
    float d;                                 // $f20
    // TODO
}
#endif

/*
================
ccLandHitCheck2
================
*/
#ifdef NON_MATCHING // 00572100 ccLandHitCheck2__FPffUi
float ccLandHitCheck2( float *pos, float offsetZ, unsigned int mask )
{
    struct SP
    {
        float mesh[4];
        float model[4];
        float s[4];
        float mp[4];
    };

    float result;                            // $f22
    SP *sp;                                  // v0
    float z;                                 // $f21
    float d2;                                // sp+64
    float d;                                 // $f20
    // TODO
}
#endif


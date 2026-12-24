// gmetc.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMETC_H
#define GMETC_H

#include "source/gimmick.h"
#include "sdk/sce.h"
#include "source/enesub.h"

struct ccEntry;
class ccSpcChar;
class ccOmniLight;
class ccPrimRadiate;
class ccChar;

class ccGimEtc : public ccGimmick
{   // size 0x270
public:
    virtual unsigned char main();
    ccGimEtc( ccEntry *ent );
    void delLight();
    void setGimRadPos( ccSpcChar *lspc );
    unsigned char ctrlEntrance();
    unsigned char ctrlWarning();
    void initFountain( ccEntry *ent );
    unsigned char ctrlFountain();
    unsigned char ctrlGimRadiator();
    // invented name: takes a pending command and tells whether it is command 11 (retail inlines it in the
    // fountain's states)
    unsigned char CheckCommand()
    {
        if ( affectFlag )
        {
            affectFlag = 0;
            if ( affectType == 11 )
            {
                return 1;
            }
        }
        return 0;
    }

    int effsw;                                   // 0x1e0
    unsigned char spiritFlag : 1;                // 0x1e4
    unsigned char spiritType : 1;                // 0x1e4
    sceVu0FVECTOR scale;                         // 0x1f0
    float vpos[4];                               // 0x200
    float radCnt;                                // 0x210
    float windowOfs;                             // 0x214
    sceVu0FVECTOR scale0;                        // 0x220
    int bounceCnt;                               // 0x230
    short bounceDeg[4];                          // 0x234
    float bounceOfs;                             // 0x23c
    float scale1[4];                             // 0x240
    float springCnt;                             // 0x250
    float springDec;                             // 0x254
    float springZoom;                            // 0x258
    unsigned char lgtFlag : 1;                   // 0x25c
    ccOmniLight * lgt[2];                        // 0x260
    ccPrimRadiate *gimRad;                       // 0x268
};

class ccGimRadiator : public ccPrimRadiate
{   // size 0xa0
public:
    ccGimRadiator( ccPrimRadInfo *inf, ccChar *chr ) : ccPrimRadiate( inf, chr ) {}
    virtual void ctrl();

};
ccChar *ccEntryGimEtc( ccEntry *ent );

#endif // GMETC_H

// gmsymbol.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMSYMBOL_H
#define GMSYMBOL_H

#include "source/gimmick.h"
#include "source/skill.h"
#include "sdk/sce.h"

struct ccEntry;
class ccEff;
class ccOmniLight;
class ccChar;

class ccSymFire
{   // size 0x20
public:
    void main( int sw );
    void fade( int act, int var );

    int status;                                  // 0x00
    int actNum;                                  // 0x04
    int actCnt;                                  // 0x08
    float speed;                                 // 0x0c
    float radCnt;                                // 0x10
    int anmFlag;                                 // 0x14
    int effAnmPat;                               // 0x18
    ccEff *eff;                                  // 0x1c
};

class ccGimSymbol : public ccGimmick
{   // size 0x710
public:
    virtual unsigned char main();
    ccGimSymbol( ccEntry *ent );
    unsigned char symMain();
    void initFire();
    void invokeEff();
    void deleteFire();
    void setFire( int ftype, int fnum );
    unsigned char objMain();
    void symDelLight();
    void advanceFire();
    // invented name: asks for the symbol's skill on tp (retail loads tp, then skillID, then this, as for a
    // member helper's argument before its object)
    void InvokeSkill( ccChar *tp ) { ccItemSkillRequest( this, tp, skillID, 0 ); }
    // invented name: puts every fire out (symMain inlines it: retail records none of its locals there)
    void ClearFire()
    {
        int j;
        ccSymFire *fr;

        for ( j = 0; j < 40; j++ )
        {
            fr = &symFire[j];
            fr->status = 0;
        }
    }
    // invented name: steps every live fire
    void MainFire( int sw )
    {
        int j;
        ccSymFire *fr;

        for ( j = 0; j < 40; j++ )
        {
            fr = &symFire[j];
            if ( fr->status )
            {
                fr->main( sw );
            }
        }
    }

    unsigned char fireFlag : 1;                  // 0x1e0
    ccSymFire symFire[40];                       // 0x1e4
    sceVu0FVECTOR effPos;                        // 0x6f0
    unsigned char lgtFlag : 1;                   // 0x700
    ccOmniLight *lgt;                            // 0x704
};
ccChar *ccEntryGimSymbol( ccEntry *ent );

#endif // GMSYMBOL_H

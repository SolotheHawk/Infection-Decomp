// gmcircle.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GMCIRCLE_H
#define GMCIRCLE_H

#include "source/gimmick.h"
#include "sdk/sce.h"
#include "system/libccs2.h"
#include "system/system.h"

struct ccEntry;
class ccEff;
class ccChar;

class ccMcPart
{   // size 0x70
public:
    ccMcPart() { status = 0; }                   // invented: no out-of-line copy survives
    void main();
    void fade();
    void set( int ptype, float (*lmat)[4], int actCnt )   // invented: setPart's two inline copies read actCnt before
    {                                                     // the first store, as a helper's argument
        status = ptype;
        anmFlag = 0;
        radCnt = 0.0f;
        cnt = 0;
        effAnmPat = 0;
        transparency = 1.0f;
        sceVu0CopyMatrix( mat, lmat );
        mcActCnt = actCnt;
        ccVu0ClearVector( eff->pos );
        eff->rotate = 0;
        eff->color = 0x808080;
    }

    unsigned char anmFlag : 1;                   // 0x00
    int status;                                  // 0x04
    sceVu0FMATRIX mat;                           // 0x10
    float speed;                                 // 0x50
    float radCnt;                                // 0x54
    short mcActCnt;                              // 0x58
    unsigned short effAnmPat;                    // 0x5a
    short cnt;                                   // 0x5c
    short life;                                  // 0x5e
    float transparency;                          // 0x60
    float rnd;                                   // 0x64
    ccEff *eff;                                  // 0x68
};

class ccMagicCircle : public ccGimmick
{   // size 0x39f0
public:
    virtual unsigned char main();
    ccMagicCircle( ccEntry *ent );
    void createPart();
    void initPart();                             // invented
    void movePart();                             // invented
    void drawPart();                             // invented
    void setPart( int ptype, float (*lmat)[4], int num );
    ccMcPart *getPart( int i ) { return &mcpart[i]; } // invented
    void deletePart()                            // invented: frees the parts' effects once (retail inlines it in ccDestMagicCircle)
    {
        int i;

        if ( partFlag )
        {
            for ( i = 0; i < 128; i++ )
            {
                delete getPart( i )->eff;
            }
            partFlag = 0;
        }
    }

    unsigned char partFlag : 1;                  // 0x1e0
    int partTop;                                 // 0x1e4
    ccMcPart mcpart[128];                        // 0x1f0
};
ccChar *ccEntryGimCircle( ccEntry *ent );

#endif // GMCIRCLE_H

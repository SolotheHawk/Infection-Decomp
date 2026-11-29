// tobj.cpp -- TODO: one-line purpose

#include "source/tobj.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

/*
================
TOBJ::TOBJ
================
*/
TOBJ::TOBJ()
{
    anm = 0;
}

/*
================
TOBJ::~TOBJ
================
*/
TOBJ::~TOBJ()
{
    delete anm;
    delete dog[0];
    delete dog[1];
}

/*
================
TOBJ::Init
================
*/
#ifdef NON_MATCHING // 005d0560 Init__4TOBJFP8ccStreamPci
void TOBJ::Init( ccStream *ccsp, char *name, int t )
{
    int tmp;                                 // v0
    // TODO
}
#endif

/*
================
TOBJ::Draw
================
*/
#ifdef NON_MATCHING // 005d08d0 Draw__4TOBJFv
void TOBJ::Draw()
{
    float dogRot[4];                         // sp+80
    float dogPos[4];                         // sp+64
    ccCoord *coord;                          // s1
    ccSubstSearchResult result;              // sp+104
    // TODO
}
#endif

/*
================
TOBJ::Move
================
*/
#ifdef NON_MATCHING // 005d0db0 Move__4TOBJFv
void TOBJ::Move()
{
    float tp[4];                             // sp+64
    float h;                                 // sp+80
    float lp[4];                             // sp+48
    float add[4];                            // sp+32
    int tmp;                                 // v0
    ccMaterial *mat;                         // v0
    float v;                                 // 0x00378da8
    float u;                                 // 0x00378da0
    signed char init;                        // 0x00378dac
    signed char init;                        // 0x00378da4
    // TODO
}
#endif

/*
================
BIRD::BIRD
================
*/
BIRD::BIRD()
{
    clump = 0;
}

/*
================
BIRD::~BIRD
================
*/
BIRD::~BIRD()
{
    delete clump;
}

/*
================
BIRD::Init
================
*/
#ifdef NON_MATCHING // 005d1440 Init__4BIRDFP8ccStreamPci
void BIRD::Init( ccStream *ccs, char *name, int t )
{
    // TODO
}
#endif

/*
================
BIRD::SetPos
================
*/
void BIRD::SetPos( float x, float y )
{
    startpos[0] = x;
    startpos[1] = y;
    pos[0] = startpos[0];
    pos[1] = startpos[1];
}

/*
================
BIRD::Draw
================
*/
void BIRD::Draw()
{
    clump->Draw();
}

/*
================
BIRD::Move
================
*/
#ifdef NON_MATCHING // 005d1590 Move__4BIRDFv
void BIRD::Move()
{
    float lp[4];                             // sp+80
    float rot2[4];                           // sp+64
    float add[4];                            // sp+48
    int y;                                   // v0
    int x;                                   // s1
    // TODO
}
#endif


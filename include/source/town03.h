// town03.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef TOWN03_H
#define TOWN03_H

#include "source/town01.h"

#include "source/area01.h"

#include "source/roottown.h"
#include "system/libcc3d.h"
#include "sdk/sce.h"

class ccAnm;
class ccClump;
class ccTexChunk;
class ccStream;

class ROOTTOWN03 : public ROOTTOWN
{   // size 0x1f0
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    virtual void DrawMap();
    ROOTTOWN03();
    ~ROOTTOWN03();

    ccAnm * waterAnm[3];                         // 0x1b0
    ccClump * bg2[5];                            // 0x1bc
    ccTexChunkDesc desc;                         // 0x1d0
    ccTexChunk *texChunk;                        // 0x1e8
    ccStream *effccs;                            // 0x1ec
};

class AIRSHIP
{   // size 0xd0
public:
    AIRSHIP( ccStream *ccs );
    void Move();
    ~AIRSHIP() { delete ship[0]; }

    unsigned char isMove;                        // 0x00
    int turn;                                    // 0x04
    int point;                                   // 0x08
    int sleep;                                   // 0x0c
    int sleep2;                                  // 0x10
    sceVu0FVECTOR pos;                           // 0x20
    float rot[4];                                // 0x30
    float dist[4];                               // 0x40
    float target[4][4];                          // 0x50
    float startPos[4];                           // 0x90
    float goalPos[4];                            // 0xa0
    float speed;                                 // 0xb0
    int smokeCnt;                                // 0xb4
    int smokeSleep;                              // 0xb8
    ccAnm * ship[2];                             // 0xbc
    ccClump * light[2];                          // 0xc4
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern STATIC_MODEL_INFO RT_MODELTABLE03[34];
extern LIGHT_INFO town03Light[12];
extern ICONPOS RT03ICONPOS[6];

#endif // TOWN03_H

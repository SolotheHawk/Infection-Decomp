// areabk0.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef AREABK0_H
#define AREABK0_H

#include "source/area01.h"

#include "source/eventarea.h"
#include "sdk/sce.h"

class ccCam;
class ccStream;
class ccClump;
class ccAnm;
class CLOUD;

struct FLOATROCK
{   // size 0x40
    unsigned int x;                              // 0x00
    unsigned int y;                              // 0x04
    int cnt;                                     // 0x08
    int life;                                    // 0x0c
    float dirc;                                  // 0x10
    float rot;                                   // 0x14
    float speed;                                 // 0x18
    sceVu0FVECTOR pos;                           // 0x20
    ccClump *rock;                               // 0x30
};

class EVENTAREAB8 : public EVENTAREA
{   // size 0xcc0
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawObj();
    virtual void DrawObj2();
    virtual void DrawFloor();
    void Move();
    void HitEnable( int num );
    int IsMove();
    void HitDisable( int num );
    void DrawRock();
    EVENTAREAB8();
    ~EVENTAREAB8();

    int discCnt;                                 // 0x1c4
    int move;                                    // 0x1c8
    ccCam *cam;                                  // 0x1cc
    ccStream *effccs;                            // 0x1d0
    ccStream *bodyccs;                           // 0x1d4
    ccClump * body[6];                           // 0x1d8
    ccAnm *bodyanm;                              // 0x1f0
    FLOATROCK rock[40];                          // 0x200
    CLOUD * cloud[25];                           // 0xc00
    sceVu0FVECTOR discCenter;                    // 0xc70
    float discDiff[4];                           // 0xc80
    float discPos[4];                            // 0xc90
    float discPrevPos[4];                        // 0xca0
    ccAnm *discAnm;                              // 0xcb0
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern LIGHT_INFO eventareaB8Light[1];
extern STATIC_MODEL_INFO EA_MODELTABLEB8[1];
extern STATIC_OBJ_INFO EA_OBJTABLEB8[1];

#endif // AREABK0_H

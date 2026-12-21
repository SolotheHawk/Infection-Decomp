// eventarea.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef EVENTAREA_H
#define EVENTAREA_H

class ccLight;
class ccBltGrpChunk;
class ccAnm;
class STATICMODEL;
class STATICOBJECT;
class ccStream;
class ccClump;

class EVENTAREA
{   // size 0x1c4
public:
    void AddCenter( float x, float y );
    EVENTAREA();
    void SetCenter( float x, float y );
    ~EVENTAREA();

    int modelNum;                                // 0x00
    int anmNum;                                  // 0x04
    float cx;                                    // 0x08
    float cy;                                    // 0x0c
    int lightNum;                                // 0x10
    ccLight * lightList[20];                     // 0x14
    ccBltGrpChunk *bgTexGrp;                     // 0x64
    ccBltGrpChunk *objTexGrp;                    // 0x68
    ccBltGrpChunk *objTexGrp2;                   // 0x6c
    ccBltGrpChunk *floorTexGrp;                  // 0x70
    ccAnm *lgtAnm;                               // 0x74
    STATICMODEL * modelArray[50];                // 0x78
    STATICOBJECT * anmArray[25];                 // 0x140
    ccStream *ccs;                               // 0x1a4
    ccClump * bg[6];                             // 0x1a8

    virtual void Draw() {}
    virtual void DrawBG() {}
    virtual void DrawObj() {}
    virtual void DrawObj2() {}
    virtual void DrawFloor() {}
};

#endif // EVENTAREA_H

// roottown.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ROOTTOWN_H
#define ROOTTOWN_H

class ccMask;
class ccLight;
class ccClump;
class ccBltGrpChunk;
class ccAnm;
class STATICMODEL;
class STATICOBJECT;
class ccStream;

class ROOTTOWN
{   // size 0x1b0
public:
    void SetCenter( float x, float y );
    void AddCenter( float x, float y );
    ~ROOTTOWN();
    float GetHeight( float , float  );

    int townCode;                                // 0x00
    int cloudFlag;                               // 0x04
    float cx;                                    // 0x08
    float cy;                                    // 0x0c
    ccMask * map[3];                             // 0x10
    int lightNum;                                // 0x1c
    ccLight * lightList[20];                     // 0x20
    ccClump * cbg[3];                            // 0x70
    int mapw;                                    // 0x7c
    int maph;                                    // 0x80
    float stepw;                                 // 0x84
    float steph;                                 // 0x88
    ccBltGrpChunk *bgTexGrp;                     // 0x8c
    ccBltGrpChunk *objTexGrp;                    // 0x90
    ccBltGrpChunk *objTexGrp2;                   // 0x94
    ccBltGrpChunk *floorTexGrp;                  // 0x98
    ccAnm *lgtAnm;                               // 0x9c
    STATICMODEL * modelArray[50];                // 0xa0
    STATICOBJECT * anmArray[15];                 // 0x168
    ccStream *ccs;                               // 0x1a4
    ccClump *bg;                                 // 0x1a8

    virtual void Draw() {}
    virtual void DrawBG() {}
    virtual void DrawObj() {}
    virtual void DrawObj2() {}
    virtual void DrawFloor() {}
    virtual void DrawMap() {}
    virtual void DrawObj( float * ) {}
    virtual void DrawObj2( float * ) {}
    virtual void DrawFloor( float * ) {}
};

#endif // ROOTTOWN_H

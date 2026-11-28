// ccnavi.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef CCNAVI_H
#define CCNAVI_H

#include "sdk/sce.h"
#include "source/camera.h"

struct ccPath;
struct ccPathPos;

class ccNavi
{   // size 0x70
public:
    unsigned char *SearchRouteMainLineLink( unsigned char *rt, int startJCT, int goalJCT );
    int GetDestination( float *p );
    int LinkNum( short *bp, int x, int y );
    int PathFindingInDungeon( int sx, int sy, int gx, int gy );
    int MinimumLinkDirc( short *bp, int x, int y );
    void CheckBeaconPos( float *p, int n );
    ~ccNavi();
    int HeuristicType1( short *bp );
    void SetRouteOptimize( unsigned char *rt, float *, float * );
    void CheckBeaconPos2D( float *p, int n );
    unsigned char *SetRouteMainLine( unsigned char *rt, int num, int start, int goal );
    float CheckMainLineLink( unsigned char *path, int sml, int gml, int sjct, int gjct, int sw );
    ccNavi();
    unsigned char *SetRouteL2L( unsigned char *rt, int startJCT, int goalJCT );
    unsigned char *SetRouteM2M( unsigned char *rt, int start, int goal );
    int SetBeacon( ccPath *tbl );
    int ShortPath( short *bp, int x, int y );
    int LinkInfo( short *bp, int x, int y );
    void DispNaviRoute( int  );
    int RouteSearchByMap( float *start, float *goal );
    int MakeBeaconTbl( ccPath *tbl, short *bp, int gx, int gy );
    unsigned int CheckCommonMainLine( int jct1, int jct2 );
    float CheckDistMainLine( int ml, int sjct, int gjct );
    int PathFindingInDungeon( float *s, float *g );
    unsigned char *SetRouteMainLineLink( unsigned char *rt, unsigned char *link );
    unsigned char *SetRouteM2P( unsigned char *rt, int start, int goal );
    unsigned char *SetRouteP2M( unsigned char *rt, int start, int goal );
    void SetDungeonMapInfo();

    sceVu0FVECTOR goalPos;                       // 0x00
    short startX;                                // 0x10
    short startY;                                // 0x12
    short goalX;                                 // 0x14
    short goalY;                                 // 0x16
    short name;                                  // 0x18
    short finishFlag;                            // 0x1a
    short step;                                  // 0x1c
    short landmark;                              // 0x1e
    float dist;                                  // 0x20
    float dirc;                                  // 0x24
    short mapX;                                  // 0x28
    short mapY;                                  // 0x2a
    short mapS;                                  // 0x2c
    unsigned char route[48];                     // 0x2e
    ccNaviBeacon beacon;                         // 0x60
};

struct ccPathPos
{   // size 0x4
    unsigned char x;                             // 0x00
    unsigned char y;                             // 0x01
    unsigned char prev;                          // 0x02
    unsigned char next;                          // 0x03
};

struct ccPath
{   // size 0xc
    int num;                                     // 0x00
    int max;                                     // 0x04
    ccPathPos *pos;                              // 0x08
};

struct ccLandmark
{   // size 0x30
    sceVu0FVECTOR pos;                           // 0x00
    int name;                                    // 0x10
    char link[8];                                // 0x14
    signed char near[4];                         // 0x1c
    signed char line[4];                         // 0x20
};

struct list
{   // size 0x8
    char num;                                    // 0x00
    float dist;                                  // 0x04
};
int ccNaviGetLandmarkPos( float *pos, int num );
int ccNaviSearchLandmark( int name );
int ccNaviSearchNearLandmark( float *pos );
void ccSetNaviMap();
int ccNaviSearchNearLandmarkN( float *pos, int n );
void SetPathFindingMap();

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int bufFlag;
extern int searchDepth;
extern int landMarkNum;
extern ccLandmark *naviMapPtr;
extern unsigned char **naviMainLineTbl;
extern int linkCheckFlag;
extern unsigned char buf[65536];
extern short buf2[65536];
extern char linkCheckMatrix[128][128];
extern unsigned char jctLink[64];
extern unsigned char ccNaviNearestRoute[16];
extern unsigned char ccNaviTempRoute[16];

#endif // CCNAVI_H

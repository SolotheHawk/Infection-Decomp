// ccnavi.cpp -- route finding over town landmarks and dungeon maps

#include "source/ccnavi.h"
#include "math.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sdk/libvu0.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "system/libccs2.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/roottown.h"
#include "source/navitbl.h"

/*
================
ccSetNaviMap
================
*/
void ccSetNaviMap()
{
    char markerName[14];
    char markerTAB[11] = "DMY_marker";
    char num[4];
    ccDummyPosChunk *dp;
    int j;
    int i;

    landMarkNum = naviMarkTable[game->town];
    naviMapPtr = naviMapTownTable[game->town];
    naviMainLineTbl = naviMainLinesOfTownTable[game->town];
    for ( i = 0; i < landMarkNum; i++ )
    {
        for ( j = 0; j < landMarkNum; j++ )
        {
            linkCheckMatrix[i][j] = 0;
        }
    }
    for ( i = 1; i < landMarkNum; i++ )
    {
        strcpy( markerName, markerTAB );
        sprintf( num, "%02d", i );
        strcat( markerName, num );
        dp = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( markerName );
        sceVu0CopyVector( naviMapPtr[i].pos, dp->pos );
    }
}

/*
================
ccNaviSearchLandmark
================
*/
int ccNaviSearchLandmark( int name )
{
    int i;

    for ( i = 1; i < landMarkNum; i++ )
    {
        if ( name == naviMapPtr[i].name )
        {
            return i;
        }
    }
    return -1;
}

/*
================
ccNaviGetLandmarkPos
================
*/
int ccNaviGetLandmarkPos( float *pos, int num )
{
    if ( num <= 0 || num > landMarkNum )
    {
        return 0;
    }
    sceVu0CopyVector( pos, naviMapPtr[num].pos );
    return 1;
}

/*
================
ccNaviSearchNearLandmark
================
*/
int ccNaviSearchNearLandmark( float *pos )
{
    float tp[4];
    float dist;
    float d;
    int i;
    int result;

    result = -1;
    dist = 10000.0f;
    for ( i = 1; i < landMarkNum; i++ )
    {
        sceVu0SubVector( tp, naviMapPtr[i].pos, pos );
        if ( fabs( tp[2] ) > 301.0 )
        {
            continue;
        }
        tp[2] = 0.0f;
        tp[3] = 1.0f;
        d = sqrtf( sceVu0InnerProduct( tp, tp ) );
        if ( d < dist )
        {
            result = i;
            dist = d;
        }
    }
    return result;
}

/*
================
ccNaviSearchNearLandmarkN
================
*/
int ccNaviSearchNearLandmarkN( float *pos, int n )
{
    int i;
    int j;
    int k;
    int result;
    float d;
    float tp[4];
    list *lp;

    lp = (list *)ccMalloc( n * sizeof( list ) );
    for ( i = 0; i < n; i++ )
    {
        lp[i].num = -1;
        lp[i].dist = 10000.0f;
    }
    for ( i = 1; i < landMarkNum; i++ )
    {
        sceVu0SubVector( tp, naviMapPtr[i].pos, pos );
        if ( fabs( tp[2] ) > 301.0 )
        {
            continue;
        }
        tp[2] = 0.0f;
        tp[3] = 1.0f;
        d = sqrtf( sceVu0InnerProduct( tp, tp ) );
        for ( j = 0; j < n; j++ )
        {
            if ( d < lp[j].dist )
            {
                for ( k = n - 1; k > j; k-- )
                {
                    lp[k].num = lp[k - 1].num;
                    lp[k].dist = lp[k - 1].dist;
                }
                lp[j].num = i;
                lp[j].dist = d;
                break;
            }
        }
    }
    result = lp[n - 1].num;
    ccFree( lp );
    return result;
}

/*
================
ccNavi::ccNavi
================
*/
ccNavi::ccNavi()
{
    int i;

    ccVu0ClearVector( goalPos );
    name = -1;
    finishFlag = 1;
    step = 0;
    landmark = 0;
    dist = 0.0f;
    dirc = 0.0f;
    for ( i = 0; i < 48; i++ )
    {
        route[i] = 0;
    }
    beacon.num = 0;
    beacon.pos = 0;
    if ( game->area == 2 )
    {
        SetDungeonMapInfo();
    }
}

/*
================
ccNavi::~ccNavi
================
*/
ccNavi::~ccNavi()
{
    if ( beacon.pos != 0 )
    {
        ccFree( beacon.pos );
    }
}

/*
================
ccNavi::RouteSearchByMap
================
*/
#ifdef NON_MATCHING // 00513720 RouteSearchByMap__6ccNaviFPfPf
int ccNavi::RouteSearchByMap( float *start, float *goal )
{
    int nn;                                  // a0
    int i;                                   // a0
    float tp[4];                             // sp+176
    float gp[4];                             // sp+160
    float sp[4];                             // sp+144
    unsigned char *temp;                     // v0
    int result;                              // s7
    int glp;                                 // v0
    int slp;                                 // v0
    int gmp;                                 // s1
    int smp;                                 // s0
    // TODO
}
#endif

/*
================
ccNavi::SetRouteP2M
================
*/
#ifdef NON_MATCHING // 00513ae0 SetRouteP2M__6ccNaviFPUcii
unsigned char *ccNavi::SetRouteP2M( unsigned char *rt, int start, int goal )
{
    // TODO
}
#endif

/*
================
ccNavi::SetRouteM2M
================
*/
#ifdef NON_MATCHING // 00513b00 SetRouteM2M__6ccNaviFPUcii
unsigned char *ccNavi::SetRouteM2M( unsigned char *rt, int start, int goal )
{
    int i;                                   // a0
    // TODO
}
#endif

/*
================
ccNavi::SetRouteL2L
================
*/
#ifdef NON_MATCHING // 00513b90 SetRouteL2L__6ccNaviFPUcii
unsigned char *ccNavi::SetRouteL2L( unsigned char *rt, int startJCT, int goalJCT )
{
    int l2;                                  // v0
    int l1;                                  // v0
    int j;                                   // a3
    int i;                                   // v1
    // TODO
}
#endif

/*
================
ccNavi::SetRouteM2P
================
*/
#ifdef NON_MATCHING // 00513c90 SetRouteM2P__6ccNaviFPUcii
unsigned char *ccNavi::SetRouteM2P( unsigned char *rt, int start, int goal )
{
    // TODO
}
#endif

/*
================
ccNavi::SetRouteMainLine
================
*/
#ifdef NON_MATCHING // 00513cb0 SetRouteMainLine__6ccNaviFPUciii
unsigned char *ccNavi::SetRouteMainLine( unsigned char *rt, int num, int start, int goal )
{
    int k;                                   // t2
    int j;                                   // t1
    int i;                                   // a2
    int f;                                   // a0
    unsigned char *line;                     // v1
    // TODO
}
#endif

/*
================
ccNavi::SetRouteOptimize
================
*/
#ifdef NON_MATCHING // 00513d80 SetRouteOptimize__6ccNaviFPUcPfPf
void ccNavi::SetRouteOptimize( unsigned char *rt, float *, float * )
{
    unsigned char *p2;                       // a3
    unsigned char *p1;                       // a2
    int g;                                   // v0
    int s;                                   // v0
    // TODO
}
#endif

/*
================
ccNavi::SearchRouteMainLineLink
================
*/
#ifdef NON_MATCHING // 00513e00 SearchRouteMainLineLink__6ccNaviFPUcii
unsigned char *ccNavi::SearchRouteMainLineLink( unsigned char *rt, int startJCT, int goalJCT )
{
    int t;                                   // a1
    // int t;                                   // a0
    float dd;                                // sp+160
    float dn;                                // $f20
    int findIT;                              // s3
    int ml;                                  // s2
    int ln2;                                 // v0
    int ln1;                                 // v0
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccNavi::CheckMainLineLink
================
*/
#ifdef NON_MATCHING // 005140d0 CheckMainLineLink__6ccNaviFPUciiiii
float ccNavi::CheckMainLineLink( unsigned char *path, int sml, int gml, int sjct, int gjct, int sw )
{
    int t;                                   // a0
    // int t;                                   // a0
    unsigned int linkCheckFlagOrg;           // s7
    unsigned char *m;                        // s5
    float dd;                                // sp+192
    float dn;                                // $f20
    unsigned char *temp;                     // s2
    unsigned char *nearest;                  // s1
    int p;                                   // v0
    int s;                                   // v0
    int a;                                   // s0
    // TODO
}
#endif

/*
================
ccNavi::CheckDistMainLine
================
*/
#ifdef NON_MATCHING // 00514410 CheckDistMainLine__6ccNaviFiii
float ccNavi::CheckDistMainLine( int ml, int sjct, int gjct )
{
    float tp[4];                             // sp+96
    float dn;                                // sp+112
    unsigned char *m;                        // s3
    int j;                                   // s2
    int i;                                   // v1
    int b;                                   // s1
    int a;                                   // s0
    // TODO
}
#endif

/*
================
ccNavi::CheckCommonMainLine
================
*/
#ifdef NON_MATCHING // 00514580 CheckCommonMainLine__6ccNaviFii
unsigned int ccNavi::CheckCommonMainLine( int jct1, int jct2 )
{
    unsigned int result;                     // v0
    int j;                                   // t0
    int i;                                   // a3
    int b;                                   // v0
    int a;                                   // a0
    // TODO
}
#endif

/*
================
ccNavi::SetRouteMainLineLink
================
*/
#ifdef NON_MATCHING // 00514630 SetRouteMainLineLink__6ccNaviFPUcPUc
unsigned char *ccNavi::SetRouteMainLineLink( unsigned char *rt, unsigned char *link )
{
    float dd;                                // sp+176
    float d;                                 // $f20
    unsigned int j;                          // s4
    int goal;                                // s3
    int start;                               // s2
    int line;                                // s7
    int k;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
ccNavi::GetDestination
================
*/
#ifdef NON_MATCHING // 00514770 GetDestination__6ccNaviFPf
int ccNavi::GetDestination( float *p )
{
    // TODO
}
#endif

/*
================
ccNavi::DispNaviRoute
================
*/
void ccNavi::DispNaviRoute( int  )
{
    int i;
    // TODO
}

/*
================
ccNavi::SetDungeonMapInfo
================
*/
#ifdef NON_MATCHING // 00514890 SetDungeonMapInfo__6ccNaviFv
void ccNavi::SetDungeonMapInfo()
{
    int mm[4];                               // sp+32
    // TODO
}
#endif

/*
================
ccNavi::PathFindingInDungeon
================
*/
#ifdef NON_MATCHING // 005148e0 PathFindingInDungeon__6ccNaviFPfPf
int ccNavi::PathFindingInDungeon( float *s, float *g )
{
    float g2[4];                             // sp+96
    float s2[4];                             // sp+80
    // TODO
}
#endif

/*
================
ccNavi::PathFindingInDungeon
================
*/
#ifdef NON_MATCHING // 005149a0 PathFindingInDungeon__6ccNaviFiiii
int ccNavi::PathFindingInDungeon( int sx, int sy, int gx, int gy )
{
    ccPath linkTbl;                          // sp+112
    unsigned char *t;                        // v0
    int n;                                   // v0
    int ty;                                  // v0
    int tx;                                  // v0
    int y;                                   // a2
    int x;                                   // v0
    int result;                              // v0
    // TODO
}
#endif

/*
================
ccNavi::HeuristicType1
================
*/
#ifdef NON_MATCHING // 00514cc0 HeuristicType1__6ccNaviFPs
int ccNavi::HeuristicType1( short *bp )
{
    int result;                              // v0
    int m;                                   // v0
    int n;                                   // v0
    int y;                                   // s3
    int x;                                   // s2
    int b;                                   // s1
    int a;                                   // s0
    // TODO
}
#endif

/*
================
ccNavi::ShortPath
================
*/
#ifdef NON_MATCHING // 00514f60 ShortPath__6ccNaviFPsii
int ccNavi::ShortPath( short *bp, int x, int y )
{
    int a;                                   // v0
    // TODO
}
#endif

/*
================
ccNavi::MakeBeaconTbl
================
*/
#ifdef NON_MATCHING // 005150c0 MakeBeaconTbl__6ccNaviFP6ccPathPsii
int ccNavi::MakeBeaconTbl( ccPath *tbl, short *bp, int gx, int gy )
{
    int result;                              // s6
    int n;                                   // s2
    int i;                                   // v0
    int y;                                   // s1
    int x;                                   // s0
    // TODO
}
#endif

/*
================
ccNavi::SetBeacon
================
*/
#ifdef NON_MATCHING // 00515470 SetBeacon__6ccNaviFP6ccPath
int ccNavi::SetBeacon( ccPath *tbl )
{
    int n;                                   // s0
    int i;                                   // v0
    // TODO
}
#endif

/*
================
ccNavi::LinkInfo
================
*/
#ifdef NON_MATCHING // 00515580 LinkInfo__6ccNaviFPsii
int ccNavi::LinkInfo( short *bp, int x, int y )
{
    int result;                              // v0
    // TODO
}
#endif

/*
================
ccNavi::MinimumLinkDirc
================
*/
#ifdef NON_MATCHING // 005156b0 MinimumLinkDirc__6ccNaviFPsii
int ccNavi::MinimumLinkDirc( short *bp, int x, int y )
{
    short d;                                 // v1
    short m;                                 // v0
    short n;                                 // v0
    // TODO
}
#endif

/*
================
ccNavi::LinkNum
================
*/
#ifdef NON_MATCHING // 005157f0 LinkNum__6ccNaviFPsii
int ccNavi::LinkNum( short *bp, int x, int y )
{
    int t;                                   // v0
    int n;                                   // v0
    // TODO
}
#endif

/*
================
ccNavi::CheckBeaconPos
================
*/
#ifdef NON_MATCHING // 00515900 CheckBeaconPos__6ccNaviFPfi
void ccNavi::CheckBeaconPos( float *p, int n )
{
    float b[4];                              // sp+16
    // TODO
}
#endif

/*
================
ccNavi::CheckBeaconPos2D
================
*/
#ifdef NON_MATCHING // 005159e0 CheckBeaconPos2D__6ccNaviFPfi
void ccNavi::CheckBeaconPos2D( float *p, int n )
{
    // TODO
}
#endif

/*
================
SetPathFindingMap
================
*/
#ifdef NON_MATCHING // 00515aa0 SetPathFindingMap__Fv
void SetPathFindingMap()
{
    int mm[4];                               // sp+16
    unsigned char *t;                        // v0
    int y;                                   // a0
    int x;                                   // v1
    int a;                                   // v0
    // TODO
}
#endif


// ccnavi.cpp -- route finding over town landmarks and dungeon maps

#include "source/ccnavi.h"
#include "math.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sdk/libvu0.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "system/libhit.h"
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
int ccNavi::RouteSearchByMap( float *start, float *goal )
{
    int smp;
    int gmp;
    int slp;
    int glp;
    int result;
    unsigned char *temp;
    float sp[4];
    float gp[4];
    float tp[4];
    int i;
    int nn;

    result = 1;
    smp = ccNaviSearchNearLandmark( start );
    gmp = ccNaviSearchNearLandmark( goal );
    if ( smp == gmp )
    {
        sceVu0CopyVector( sp, start );
        sceVu0CopyVector( gp, goal );
        sp[2] += 150.0f;
        gp[2] += 150.0f;
        tp[0] = ccHitCheckLM2( sp, gp, 1 );
        route[0] = 254;
        route[1] = smp;
        route[2] = 255;
        if ( tp[0] == -1.0f )
        {
            result = 0;
        }
        goto set;
    }
    for ( i = 0; i < 8; i++ )
    {
        nn = naviMapPtr[smp].link[i];
        if ( nn == -1 )
        {
            break;
        }
        if ( gmp == nn )
        {
            route[0] = 254;
            route[1] = smp;
            route[2] = gmp;
            route[3] = 255;
            goto set;
        }
    }
    slp = abs( naviMapPtr[smp].near[0] );
    glp = abs( naviMapPtr[gmp].near[0] );
    temp = route;
    temp = SetRouteP2M( temp, 254, smp );
    if ( smp != slp )
    {
        temp = SetRouteM2M( temp, smp, slp );
    }
    if ( slp != glp )
    {
        temp = SetRouteL2L( temp, slp, glp );
    }
    if ( gmp != glp )
    {
        temp = SetRouteM2M( temp, glp, gmp );
    }
    SetRouteM2P( temp, gmp, 255 );
    temp = route;
    SetRouteOptimize( temp, start, goal );
set:
    name = naviMapPtr[gmp].name;
    finishFlag = 0;
    step = 0;
    while ( route[++step] != 255 )
    {
    }
    if ( step >= 40 )
    {
        i = 0;
        while ( route[++i] != 255 )
        {
        }
        ccASSERT( 0 );
    }
    ccNaviGetLandmarkPos( tp, smp );
    sceVu0SubVector( tp, tp, start );
    dist = sqrtf( sceVu0InnerProduct( tp, tp ) );
    dirc = atan2f( tp[0], -1.0f * tp[1] );
    landmark = 1;
    sceVu0CopyVector( goalPos, goal );
    return result;
}

/*
================
ccNavi::SetRouteP2M
================
*/
unsigned char *ccNavi::SetRouteP2M( unsigned char *rt, int start, int goal )
{
    rt[0] = start;
    rt[1] = goal;
    return rt + 2;
}

/*
================
ccNavi::SetRouteM2M
================
*/
unsigned char *ccNavi::SetRouteM2M( unsigned char *rt, int start, int goal )
{
    int i;

    if ( start == goal )
    {
        *rt = start;
        return rt + 1;
    }
    for ( i = 0; i < 8; i++ )
    {
        if ( goal == naviMapPtr[start].link[i] )
        {
            rt[0] = start;
            rt[1] = goal;
            return rt + 2;
        }
    }
    ccASSERT( 0 );
    return rt;
}

/*
================
ccNavi::SetRouteL2L
================
*/
unsigned char *ccNavi::SetRouteL2L( unsigned char *rt, int startJCT, int goalJCT )
{
    int i;
    int j;
    int l1;
    int l2;

    if ( startJCT == goalJCT )
    {
        *rt = goalJCT;
        return rt + 1;
    }
    for ( i = 0; i < 4; i++ )
    {
        l1 = naviMapPtr[startJCT].line[i];
        if ( l1 < 0 )
        {
            break;
        }
        for ( j = 0; j < 4; j++ )
        {
            l2 = naviMapPtr[goalJCT].line[j];
            if ( l2 < 0 )
            {
                break;
            }
            if ( l1 == l2 )
            {
                return SetRouteMainLine( rt, l1, startJCT, goalJCT );
            }
        }
    }
    return SearchRouteMainLineLink( rt, startJCT, goalJCT );
}

/*
================
ccNavi::SetRouteM2P
================
*/
unsigned char *ccNavi::SetRouteM2P( unsigned char *rt, int start, int goal )
{
    rt[0] = start;
    rt[1] = goal;
    return rt + 2;
}

/*
================
ccNavi::SetRouteMainLine
================
*/
unsigned char *ccNavi::SetRouteMainLine( unsigned char *rt, int num, int start, int goal )
{
    unsigned char *line;
    int f;
    int i;
    int j;
    int k;

    line = naviMainLineTbl[num];
    j = line[line[2] * 2 + 3];
    k = line[2] * 2 + 4;
    f = 0;
    for ( i = 0; i < j; i++, k++ )
    {
        if ( start == line[k] )
        {
            goto found;
        }
        if ( goal == line[k] )
        {
            f = 1;
        }
    }
    ccASSERT( 0 );
found:
    if ( f )
    {
        while ( goal != line[k] )
        {
            *rt++ = line[k];
            k--;
        }
    }
    else
    {
        while ( goal != line[k] )
        {
            *rt++ = line[k];
            k++;
        }
    }
    *rt = goal;
    return rt + 1;
}

/*
================
ccNavi::SetRouteOptimize
================
*/
void ccNavi::SetRouteOptimize( unsigned char *rt, float *, float * )
{
    int s;
    int g;
    unsigned char *p1;
    unsigned char *p2;

    p1 = rt;
    while ( *p1 == 254 )
    {
        p1++;
    }
    p2 = p1;
    p1 = rt;
    for ( ;; )
    {
        g = *p2;
        if ( g == 255 )
        {
            break;
        }
        s = *p1;
        if ( s != g )
        {
            p1[1] = g;
            p1++;
        }
        p2++;
    }
    p1[1] = 255;
}

/*
================
ccNavi::SearchRouteMainLineLink
================
*/
unsigned char *ccNavi::SearchRouteMainLineLink( unsigned char *rt, int startJCT, int goalJCT )
{
    int i;
    int j;
    int ln1;
    int ln2;
    int ml;
    int findIT;
    float dn;
    float dd;

    findIT = 0;
    dn = 50000.0f;
    jctLink[0] = 0;
    ccNaviNearestRoute[0] = 0;
    searchDepth = 0;
    for ( i = 0; i < landMarkNum; i++ )
    {
        for ( j = 0; j < landMarkNum; j++ )
        {
            linkCheckMatrix[i][j] = 0;
        }
    }
    for ( i = 0; i < 4; i++ )
    {
        ml = naviMapPtr[startJCT].line[i];
        if ( ml < 0 )
        {
            break;
        }
        linkCheckFlag = 0;
        for ( j = 0; j < 4; j++ )
        {
            ln2 = naviMapPtr[goalJCT].line[j];
            if ( ln2 < 0 )
            {
                break;
            }
            linkCheckFlag |= 1 << ml;
            ccNaviTempRoute[0] = 0;
            dd = CheckMainLineLink( ccNaviTempRoute, ml, ln2, startJCT, goalJCT, 1 );
            if ( ccNaviTempRoute[0] != 0 )
            {
                if ( dn > dd )
                {
                    dn = dd;
                    for ( int t = 0; t < 16; t++ )
                    {
                        ccNaviNearestRoute[t] = ccNaviTempRoute[t];
                    }
                }
                findIT++;
            }
        }
    }
    for ( int t = 0; t < ccNaviNearestRoute[0]; t++ )
    {
        jctLink[0]++;
        jctLink[jctLink[0]] = ccNaviNearestRoute[t + 1];
    }
    jctLink[0]++;
    jctLink[jctLink[0]] = startJCT;
    return SetRouteMainLineLink( rt, jctLink );
}

/*
================
ccNavi::CheckMainLineLink
================
*/
float ccNavi::CheckMainLineLink( unsigned char *path, int sml, int gml, int sjct, int gjct, int sw )
{
    int a;
    int s;
    int p;
    unsigned char *nearest;
    unsigned char *temp;
    float dn;
    float dd;
    unsigned char *m;
    unsigned int linkCheckFlagOrg;

    dn = 50000.0f;
    if ( ++searchDepth > 4 )
    {
        searchDepth--;
        return -1.0f;
    }
    if ( sml == gml )
    {
        if ( sjct == gjct )
        {
            dn = 0.0f;
            path[0]++;
            path[path[0]] = gjct;
        }
        else
        {
            dn = CheckDistMainLine( sml, sjct, gjct );
            path[0]++;
            path[path[0]] = gjct;
            path[0]++;
            path[path[0]] = sjct;
        }
        searchDepth--;
        return dn;
    }
    nearest = (unsigned char *)ccMalloc( 16 );
    temp = (unsigned char *)ccMalloc( 16 );
    if ( sw != 0 )
    {
        nearest[0] = 0;
        m = naviMainLineTbl[sml];
        for ( a = 0; a < m[2]; a++ )
        {
            p = m[a * 2 + 3];
            s = m[a * 2 + 4];
            if ( linkCheckFlag & ( 1 << p ) )
            {
                continue;
            }
            if ( p != gml )
            {
                linkCheckFlag |= 1 << p;
            }
            linkCheckFlagOrg = linkCheckFlag;
            temp[0] = 0;
            dd = CheckMainLineLink( temp, p, gml, s, gjct, 1 );
            linkCheckFlag = linkCheckFlagOrg;
            if ( temp[0] != 0 && dn > dd )
            {
                dn = dd;
                for ( int t = 0; t < 16; t++ )
                {
                    nearest[t] = temp[t];
                }
            }
        }
        if ( nearest[0] != 0 )
        {
            for ( int t = 0; t < nearest[0]; t++ )
            {
                path[0]++;
                path[path[0]] = nearest[t + 1];
            }
            path[0]++;
            path[path[0]] = sjct;
            dn += CheckDistMainLine( sml, sjct, nearest[nearest[0]] );
        }
    }
    ccFree( nearest );
    ccFree( temp );
    searchDepth--;
    return dn;
}

/*
================
ccNavi::CheckDistMainLine
================
*/
float ccNavi::CheckDistMainLine( int ml, int sjct, int gjct )
{
    int a;
    int b;
    int i;
    int j;
    unsigned char *m;
    float dn;
    float tp[4];

    dn = 0.0f;
    if ( sjct == gjct )
    {
        return dn;
    }
    m = naviMainLineTbl[ml];
    j = m[2] * 2 + 4;
    i = m[j - 1];
    for ( a = 0; a < i; a++ )
    {
        b = m[j + a];
        if ( b == sjct )
        {
            b = gjct;
            goto found;
        }
        if ( b == gjct )
        {
            b = sjct;
            goto found;
        }
    }
    ccASSERT( 0 );
found:
    for ( ; b != ( i = m[j + a] ); a++ )
    {
        sceVu0SubVector( tp, naviMapPtr[i].pos, naviMapPtr[m[j + a + 1]].pos );
        dn += sqrtf( sceVu0InnerProduct( tp, tp ) );
    }
    return dn;
}

/*
================
ccNavi::CheckCommonMainLine
================
*/
unsigned int ccNavi::CheckCommonMainLine( int jct1, int jct2 )
{
    int a;
    int b;
    int i;
    int j;
    unsigned int result;

    result = 0;
    for ( i = 0; i < 4; i++ )
    {
        a = naviMapPtr[jct1].line[i];
        if ( a < 0 )
        {
            break;
        }
        for ( j = 0; j < 4; j++ )
        {
            b = naviMapPtr[jct2].line[j];
            if ( b < 0 )
            {
                break;
            }
            if ( a == b )
            {
                result = ( result << 8 ) | a;
            }
        }
    }
    return result;
}

/*
================
ccNavi::SetRouteMainLineLink
================
*/
#ifdef NON_MATCHING // 00514630 SetRouteMainLineLink__6ccNaviFPUcPUc OPEN: 6 of 78 words, register/schedule: rt and line take each other's saved register
unsigned char *ccNavi::SetRouteMainLineLink( unsigned char *rt, unsigned char *link )
{
    int i;
    int k;
    int start;
    int goal;
    unsigned int j;
    int line;
    float d;
    float dd;

    for ( i = link[0]; i > 1; i-- )
    {
        d = 50000.0f;
        start = link[i];
        goal = link[i - 1];
        j = CheckCommonMainLine( start, goal );
        ccASSERT( j != 0 );
        do
        {
            k = j & 0xff;
            j >>= 8;
            dd = CheckDistMainLine( k, start, goal );
            if ( d >= dd )
            {
                d = dd;
                line = k;
            }
        } while ( j != 0 );
        rt = SetRouteMainLine( rt, line, start, goal );
    }
    return rt;
}
#endif

/*
================
ccNavi::GetDestination
================
*/
int ccNavi::GetDestination( float *p )
{
    switch ( game->area )
    {
    case 0:
        if ( landmark < step )
        {
            sceVu0CopyVector( p, naviMapPtr[route[landmark]].pos );
            return landmark;
        }
        sceVu0CopyVector( p, goalPos );
        return 0;
    case 2:
        if ( landmark < step )
        {
            CheckBeaconPos( p, landmark );
            return landmark;
        }
        sceVu0CopyVector( p, goalPos );
        return 0;
    case 1:
        break;
    }
    return 0;
}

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
void ccNavi::SetDungeonMapInfo()
{
    int mm[4];

    worldman->Get2DMapInfo( mm );
    mapX = mm[0];
    mapY = mm[1];
    mapS = mm[2];
}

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


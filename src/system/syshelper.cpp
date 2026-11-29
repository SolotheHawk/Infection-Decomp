// syshelper.cpp -- chunk name matching, external chunk lookup, search result tables and view clip matrices

#include "system/syshelper.h"
#include "system/system.h"
#include "source/calc.h"

// invented name: the i-th 8 bytes of a chunk name
inline unsigned long ccChunkNameWord( char const *name, int i )
{
    return ( (unsigned long *)name )[i];
}

/*
================
ccCmpChunkName
================
*/
int ccCmpChunkName( char const *name1, char const *name2 )
{
    if ( ccChunkNameWord( name1, 0 ) == ccChunkNameWord( name2, 0 ) )
    {
        if ( ccChunkNameWord( name1, 1 ) == ccChunkNameWord( name2, 1 ) )
        {
            if ( ccChunkNameWord( name1, 2 ) == ccChunkNameWord( name2, 2 ) )
            {
                if ( ( ( ccChunkNameWord( name1, 3 ) ^ ccChunkNameWord( name2, 3 ) )
                    & 0xffffffffffff ) == 0 )
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/*
================
ccCmpChunkPathName
================
*/
#ifdef NON_MATCHING // 00101820 ccCmpChunkPathName__FPCcPCcP12ccChunkIndexi
int ccCmpChunkPathName( char const *cpath, char const *cname, ccChunkIndex *index, int flag )
{
    char *s1;                                // v0
    // TODO
}
#endif

/*
================
ccSetSearchChunkName
================
*/
#ifdef NON_MATCHING // 001019d0 ccSetSearchChunkName__FR17ccSearchChunkNamePCc open: retail enters the first loop through its bottom test (i not constant-folded) and keeps f in t1/i in t0 (22 of 35 words)
void ccSetSearchChunkName( ccSearchChunkName &tmp, char const *name )
{
    unsigned int i;
    int f;
    char c;

    f = 0;
    i = 0;
    while ( i < 30 )
    {
        c = name[i];
        if ( c == '?' || c == '*' )
        {
            f = 1;
        }
        if ( c == 0 )
        {
            break;
        }
        tmp.name[i] = c;
        i++;
    }
    while ( i < 30 )
    {
        tmp.name[i] = 0;
        i++;
    }
    tmp.flag = f != 0;
}
#endif

/*
================
ccGetExternalIndex
================
*/
ccChunkIndex *ccGetExternalIndex( ccChunkIndex const *index )
{
    ccCoordChunk *coordChunk;

    while ( index->ccstag == 0xa00 )
    {
        coordChunk = (ccCoordChunk *)( (ccExtObjChunk *)index->chunk )->objIndex->chunk;
        if ( coordChunk == 0 || coordChunk == (ccCoordChunk *)4 )
        {
            return 0;
        }
        index = coordChunk->index;
    }
    return (ccChunkIndex *)index;
}

/*
================
ccGetExternalCCSIndex
================
*/
ccChunkIndex *ccGetExternalCCSIndex( ccChunkIndex const *index )
{
    if ( index->path[0] == '#' )
    {
        return index->chunk->index;
    }
    return (ccChunkIndex *)index;
}

/*
================
ccMatchIndex
================
*/
#ifdef NON_MATCHING // 00101ad0 ccMatchIndex__FRC17ccSearchChunkNamePC12ccChunkIndex
ccChunkIndex *ccMatchIndex( ccSearchChunkName const &match, ccChunkIndex const *index )
{
    int f;                                   // v0
    // TODO
}
#endif

/*
================
ccChunkSearchResult::Reset
================
*/
void ccChunkSearchResult::Reset( unsigned short tSize )
{
    if ( tbl )
    {
        delete [] tbl;
    }
    if ( tSize == 0 )
    {
        tSize = 64;
    }
    tbl = new ccChunkSearchTbl[tSize];
    tblSize = tSize;
    num = 0;
}

/*
================
ccChunkSearchResult::SetTbl
================
*/
#ifdef NON_MATCHING // 00101c90 SetTbl__19ccChunkSearchResultFP12ccChunkBasis
void ccChunkSearchResult::SetTbl( ccChunkBasis *data )
{
    ccChunkSearchTbl *newTbl;                // s0
    int i;                                   // a1
    // TODO
}
#endif

/*
================
ccSubstSearchResult::Reset
================
*/
void ccSubstSearchResult::Reset( unsigned short tSize )
{
    if ( tbl )
    {
        delete [] tbl;
    }
    if ( tSize == 0 )
    {
        tSize = 64;
    }
    tbl = new ccSubstSearchTbl[tSize];
    tblSize = tSize;
    num = 0;
}

/*
================
ccSubstSearchResult::SetTbl
================
*/
#ifdef NON_MATCHING // 00101e20 SetTbl__19ccSubstSearchResultFPvUs
void ccSubstSearchResult::SetTbl( void *data, unsigned short ccstag )
{
    ccSubstSearchTbl *newTbl;                // s0
    int i;                                   // a1
    // TODO
}
#endif

/*
================
ccSetViewScreenClipMatrix
================
*/
#ifdef NON_MATCHING // 00101f60 ccSetViewScreenClipMatrix__FPA4_fPA4_fPA4_ffffffffff
void ccSetViewScreenClipMatrix( float (*m)[4], float (*mc)[4], float (*mcs)[4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz )
{
    float mt[4][4];                          // sp+128
    float gsy;                               // $f21
    float gsx;                               // $f20
    // TODO
}
#endif

/*
================
ccRotate
================
*/
void ccRotate( float &rot, float rad )
{
    rot += rad;
    if ( rad > 0.0f )
    {
        if ( rot > PI )
        {
            rot -= PI * 2.0f;
        }
    }
    else if ( rot < -PI )
    {
        rot += PI * 2.0f;
    }
}

/*
================
ccMatchStr2
================
*/
static char *ccMatchStr2( char const *sp, char const *p0, char const *p1, int f )
{
    char const *c1;
    char const *c0;

    for ( ; *sp; sp++ )
    {
        if ( *sp == *p0 || *sp == '?' )
        {
            c1 = p0 + 1;
            c0 = sp + 1;
            while ( c1 != p1 )
            {
                if ( *c0 != *c1 && *c1 != '?' )
                {
                    goto nomatch;
                }
                c1++;
                c0++;
            }
            return (char *)c0;
        }
nomatch:
        if ( f == 0 )
        {
            return 0;
        }
    }
    return 0;
}

/*
================
ccMatchStr
================
*/
#ifdef NON_MATCHING // 001022c0 ccMatchStr__FPCcPCc open: branch layout of the pattern-end and return tails differs (26 of 49 words); body is the best-known reading
int ccMatchStr( char const *sp, char const *p0 )
{
    char const *p1;
    int f;

    f = 0;
    if ( *p0 == 0 )
    {
        return 1;
    }
    for ( ;; )
    {
        if ( *p0 == 0 )
        {
            if ( f == 1 )
            {
                return 1;
            }
            if ( *sp != 0 )
            {
                return 0;
            }
            return 1;
        }
        if ( *p0 == '*' )
        {
            f = 1;
            p0++;
            continue;
        }
        for ( p1 = p0; *p1; p1++ )
        {
            if ( *p1 == '*' )
            {
                break;
            }
        }
        sp = ccMatchStr2( sp, p0, p1, f );
        if ( sp == 0 )
        {
            return 0;
        }
        p0 = p1;
        f = 0;
    }
}
#endif


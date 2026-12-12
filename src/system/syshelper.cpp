// syshelper.cpp -- chunk name matching, external chunk lookup, search result tables and view clip matrices

#include "system/syshelper.h"
#include "system/system.h"
#include "source/calc.h"
#include "sdk/libvu0.h"

/*
================
ccChunkNameWord
================
*/
// invented name: the i-th 8 bytes of a chunk name
inline unsigned long ccChunkNameWord( char const *name, int i )
{
    return *(unsigned long *)&name[i * 8];
}

/*
================
ccChunkPathInt
================
*/
// invented names: the i-th 4, 2 and 1 bytes of a chunk path name
inline int ccChunkPathInt( char const *name, int i )
{
    return ( (int *)name )[i];
}

/*
================
ccChunkPathByte
================
*/
inline unsigned char ccChunkPathByte( char const *name, int i )
{
    return ( (unsigned char *)name )[i];
}

/*
================
ccChunkPathHalf
================
*/
inline unsigned short ccChunkPathHalf( char const *name, int i )
{
    return ( (unsigned short *)name )[i];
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
int ccCmpChunkPathName( char const *cpath, char const *cname, ccChunkIndex *index, int flag )
{
    char *s1;

    if ( ccCmpChunkName( cname, index->name ) )
    {
        s1 = index->path;
        switch ( flag )
        {
        case 0:
            if ( ccChunkPathInt( cpath, 0 ) != ccChunkPathInt( s1, 0 ) )
            {
                return 0;
            }
            break;
        case 1:
            if ( ccChunkPathByte( cpath, 1 ) != ccChunkPathByte( s1, 1 )
                || ccChunkPathHalf( cpath, 1 ) != ccChunkPathHalf( s1, 1 ) )
            {
                return 0;
            }
            break;
        case 2:
            if ( s1[0] == '#' || ccChunkPathByte( cpath, 1 ) != ccChunkPathByte( s1, 1 )
                || ccChunkPathHalf( cpath, 1 ) != ccChunkPathHalf( s1, 1 ) )
            {
                return 0;
            }
            break;
        case 3:
            if ( s1[0] != '#' || ccChunkPathByte( cpath, 1 ) != ccChunkPathByte( s1, 1 )
                || ccChunkPathHalf( cpath, 1 ) != ccChunkPathHalf( s1, 1 ) )
            {
                return 0;
            }
            break;
        }
        if ( ccChunkPathInt( cpath, 1 ) == ccChunkPathInt( s1, 1 ) )
        {
            if ( ccChunkNameWord( cpath, 1 ) == ccChunkNameWord( s1, 1 ) )
            {
                if ( ccChunkNameWord( cpath, 2 ) == ccChunkNameWord( s1, 2 ) )
                {
                    if ( ccChunkNameWord( cpath, 3 ) == ccChunkNameWord( s1, 3 ) )
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/*
================
ccSetSearchChunkName
================
*/
void ccSetSearchChunkName( ccSearchChunkName &tmp, char const *name )
{
    int i;
    int f;

    f = 0;
    for ( i = 0; i < sizeof( tmp.name ); i++ )
    {
        if ( name[i] == '?' || name[i] == '*' )
        {
            f = 1;
        }
        if ( name[i] == 0 )
        {
            break;
        }
        tmp.name[i] = name[i];
    }
    for ( ; i < sizeof( tmp.name ); i++ )
    {
        tmp.name[i] = 0;
    }
    tmp.flag = f != 0;
}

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
ccChunkIndex *ccMatchIndex( ccSearchChunkName const &match, ccChunkIndex const *index )
{
    int f;

    if ( match.name[0] == 'E' && match.name[1] == 'X' && match.name[2] == 'T' )
    {
        if ( index->ccstag != 0xa00 )
        {
            return 0;
        }
    }
    else
    {
        index = ccGetExternalIndex( index );
        if ( index == 0 )
        {
            return 0;
        }
    }
    if ( match.flag )
    {
        f = ccMatchStr( index->name, match.name );
    }
    else
    {
        f = ccCmpChunkName( index->name, match.name );
    }
    return (ccChunkIndex *)( f ? index : 0 );
}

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
void ccChunkSearchResult::SetTbl( ccChunkBasis *data )
{
    ccChunkSearchTbl *newTbl;
    int i;

    for ( i = 0; i < num; i++ )
    {
        if ( tbl[i].adrs == data )
        {
            return;
        }
    }
    if ( num == tblSize )
    {
        ccASSERT( tblSize < 0x8000 );
        tblSize <<= 1;
        newTbl = new ccChunkSearchTbl[tblSize];
        for ( i = 0; i < num; i++ )
        {
            newTbl[i] = tbl[i];
        }
        delete [] tbl;
        tbl = newTbl;
    }
    tbl[num++].adrs = data;
}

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
void ccSubstSearchResult::SetTbl( void *data, unsigned short ccstag )
{
    ccSubstSearchTbl *newTbl;
    int i;

    for ( i = 0; i < num; i++ )
    {
        if ( tbl[i].adrs == data )
        {
            return;
        }
    }
    if ( num == tblSize )
    {
        ccASSERT( tblSize < 0x8000 );
        tblSize <<= 1;
        newTbl = new ccSubstSearchTbl[tblSize];
        for ( i = 0; i < num; i++ )
        {
            newTbl[i] = tbl[i];
        }
        delete [] tbl;
        tbl = newTbl;
    }
    tbl[num].adrs = data;
    tbl[num++].ccstag = ccstag;
}

/*
================
ccSetViewScreenClipMatrix
================
*/
void ccSetViewScreenClipMatrix( float (*m)[4], float (*mc)[4],
    float (*mcs)[4], float scrz, float ax, float ay, float cx, float cy,
    float zmin, float zmax, float nearz, float farz )
{
    float mt[4][4];
    float gsx;
    float gsy;

    gsx = nearz * clipx / scrz;
    gsy = nearz * clipy / scrz;
    sceVu0UnitMatrix( m );
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;
    sceVu0UnitMatrix( mt );
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[3][0] = cx;
    mt[2][2] = farz * nearz * ( -zmin + zmax ) / ( -nearz + farz );
    mt[3][2] = ( -zmax * nearz + zmin * farz ) / ( -nearz + farz );
    mt[3][1] = cy;
    sceVu0MulMatrix( m, mt, m );
    sceVu0UnitMatrix( mc );
    mc[0][0] = 2.0f * nearz / ( gsx + gsx );
    mc[1][1] = 2.0f * nearz / ( gsy + gsy );
    mc[2][2] = ( farz + nearz ) / ( farz - nearz );
    mc[3][2] = -2.0f * ( farz * nearz ) / ( farz - nearz );
    mc[2][3] = 1.0f;
    mc[3][3] = 0.0f;
    sceVu0UnitMatrix( mcs );
    mcs[0][0] = gsx * ( scrz * ax ) / nearz;
    mcs[1][1] = gsy * ( scrz * ay ) / nearz;
    mcs[2][2] = ( -zmax + zmin ) / 2.0f;
    mcs[3][2] = ( zmax + zmin ) / 2.0f;
    mcs[3][0] = cx;
    mcs[3][1] = cy;
    mcs[3][3] = 1.0f;
}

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
            if ( f == 1 || *sp == 0 )
            {
                return 1;
            }
            return 0;
        }
        if ( *p0 == '*' )
        {
            f = 1;
            p0++;
            continue;
        }
        p1 = p0;
        while ( *p1 != 0 && *p1 != '*' )
        {
            p1++;
        }
        if ( ( sp = ccMatchStr2( sp, p0, p1, f ) ) == 0 )
        {
            return 0;
        }
        p0 = p1;
        f = 0;
    }
}


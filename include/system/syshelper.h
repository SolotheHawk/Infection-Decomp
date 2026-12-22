// syshelper.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSHELPER_H
#define SYSHELPER_H

struct ccSubstSearchTbl;
struct ccChunkBasis;
struct ccChunkSearchTbl;
struct ccChunkIndex;
struct ccSearchChunkName;

class ccSubstSearchResult
{   // size 0x8
public:
    // inline constructor and destructor (retail has no out-of-line copy; TOBJ::Draw expands both)
    ccSubstSearchResult( unsigned short tSize ) { tbl = 0; Reset( tSize ); }
    ~ccSubstSearchResult() { if ( tbl ) { delete[] tbl; } }
    void SetTbl( void *data, unsigned short ccstag );
    void Reset( unsigned short tSize );

    ccSubstSearchTbl *tbl;                       // 0x00
    unsigned short num;                          // 0x04
    unsigned short tblSize;                      // 0x06
};

class ccChunkSearchResult
{   // size 0x8
public:
    // inline constructor and destructor, as ccSubstSearchResult's (strdemo.cpp's Func_str0580 expands both)
    ccChunkSearchResult( unsigned short tSize ) { tbl = 0; Reset( tSize ); }
    ~ccChunkSearchResult() { if ( tbl ) { delete[] tbl; } }
    void Reset( unsigned short tSize );
    void SetTbl( ccChunkBasis *data );

    ccChunkSearchTbl *tbl;                       // 0x00
    unsigned short num;                          // 0x04
    unsigned short tblSize;                      // 0x06
};
ccChunkIndex *ccGetExternalCCSIndex( ccChunkIndex const *index );
void ccRotate( float &rot, float rad );
int ccMatchStr( char const *sp, char const *p0 );
void ccSetViewScreenClipMatrix( float (*m)[4], float (*mc)[4], float (*mcs)[4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz );
int ccCmpChunkPathName( char const *cpath, char const *cname, ccChunkIndex *index, int flag );
ccChunkIndex *ccMatchIndex( ccSearchChunkName const &match, ccChunkIndex const *index );
int ccCmpChunkName( char const *name1, char const *name2 );
void ccSetSearchChunkName( ccSearchChunkName &tmp, char const *name );
ccChunkIndex *ccGetExternalIndex( ccChunkIndex const *index );

#endif // SYSHELPER_H

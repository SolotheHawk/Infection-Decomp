// libccs.cpp -- the ccStream scene loader: stream setup, chunk index resolution, the chunk delete wrappers,
// the animation-control converters and the scene's play thread.

#include "system/libccs2.h"
#include "system/system.h"
#include "system/sysmem.h"
#include "string.h"
#include "system/syspcm.h"
#include "system/thread.h"
#include "system/font.h"
#include "system/anmctrl.h"
#include "system/syshelper.h"
#include "system/sysview.h"

/*
================
ccStreamReader::ccStreamReader
================
*/
ccStreamReader::ccStreamReader()
{
}

/*
================
ccStreamReader::~ccStreamReader
================
*/
ccStreamReader::~ccStreamReader()
{
}

/*
================
ccStreamReader::SetStreamBuffer
================
*/
void ccStreamReader::SetStreamBuffer( void *blockAdrs, int blockSize, short blockNum, short (*)(), short  )
{
    OpenBuffer( blockAdrs, blockSize, blockNum );
}

/*
================
ccStreamReader::SetDataAdrs
================
*/
void ccStreamReader::SetDataAdrs( void *dataAdrs )
{
    OpenData( dataAdrs );
}

/*
================
ccStream::Init
================
*/
void ccStream::Init( ccStreamReader *_reader )
{
    cpathIndex = 0;
    chunkIndex = 0;
    cpathIndexNum = 0;
    chunkIndexNum = 0;
    ccsName[ 0 ] = 0;
    cnoObjRoot = 0;
    cnoCameraRoot = 0;
    cptr = &defaultCamera;
    sceVu0CopyVector( ambient, ccDefAmbientColor );
    defaultShadow = 0;
    defaultLayer = 0;
    bboxChunkRoot = 0;
    clumpChunkRoot = 0;
    texChunkRoot = 0;
    clutChunkRoot = 0;
    effChunkRoot = 0;
    lightChunkRoot = 0;
    materialChunkRoot = 0;
    camChunkRoot = 0;
    modelChunkRoot = 0;
    objChunkRoot = 0;
    extObjChunkRoot = 0;
    hitChunkRoot = 0;
    anmChunkRoot = 0;
    partChunkRoot = 0;
    dummyPointChunkRoot = 0;
    dummyPosRotChunkRoot = 0;
    layerChunkTbl = 0;
    anmIndex = 0;
    anm = 0;
    funcNoteProcess = funcDefaultNoteProcess;
    modifyMat = 0;
    drawLayerList = 0;
    chunkFlag = 1;
    shadowChunkFlag = 1;
    sceneSizeTbl = 0;
    frameOffsetTbl = 0;
    frameDataStart = 0;
    dupFlag = 0;
    noteRoot = 0;
    frameNow = 0;
    frameEnd = 0;
    frameMax = 1;
    frameSpd = 256;
    frameCnt = 0;
    ctrl = 0;
    error = 0;
    state = 0;
    section = 0;
    overCheck = 0;
    sceneTscb = 0;
    debugCam.spd = 0;
    sceVu0UnitMatrix( debugCam.mat );

    if ( _reader == 0 )
    {
        _reader = new ccStreamReader;
        dupFlag |= 2;
    }
    reader = _reader;
    readBuff = _reader;
    next = ccscRoot;
    ccscRoot = this;
}

/*
================
ccStream::ccStream
================
*/
ccStream::ccStream( ccStreamReader *reader )
{
    Init( reader );
    dataTop = 0;
}

/*
================
ccStream::GetCCSAdrs
================
*/
ccStream *ccStream::GetCCSAdrs( char const *name )
{
    ccStream *ccs;
    ccs = ccscRoot;
    while ( ccs != 0 )
    {
        if ( strcmp( ccs->ccsName, name ) == 0 )
        {
            return ccs;
        }
        ccs = ccs->next;
    }
    ccASSERT( 0 );
    return 0;
}

/*
================
ccStream::GetCCSAdrsNE
================
*/
ccStream *ccStream::GetCCSAdrsNE( char const *name )
{
    ccStream *ccs;
    ccs = ccscRoot;
    while ( ccs != 0 )
    {
        if ( strcmp( ccs->ccsName, name ) == 0 )
        {
            return ccs;
        }
        ccs = ccs->next;
    }
    return 0;
}

/*
================
ccStream::GetCCSAdrs
================
*/
ccStream *ccStream::GetCCSAdrs( ccStream *check )
{
    ccStream *ccs;
    ccs = ccscRoot;
    while ( ccs != 0 )
    {
        if ( check == ccs )
        {
            return ccs;
        }
        ccs = ccs->next;
    }
    return 0;
}

// invented name: whether a chunk index entry belongs to the stream's own table
static inline int IsInChunkIndex( ccStream *stream, ccChunkIndex *p )
{
    if ( p >= stream->chunkIndex )
    {
        if ( p >= stream->chunkIndex + stream->chunkIndexNum )
        {
            return 0;
        }
        else
        {
            return 1;
        }
    }
    else
    {
        return 0;
    }
}

/*
================
ccStream::~ccStream
================
*/
#ifdef NON_MATCHING // 00143b60 __dt__8ccStreamFv OPEN: 8 of 434 words, control flow: the range test's true path (IsInChunkIndex) fills the bnez delay slot with li where ours leaves a nop; the camera case's doubled subst test stands for delete (ccCam *)subst with an inline empty ~ccCam in libcc3d.h
ccStream::~ccStream()
{
    ccStream *now;                           // v0
    void *subst;                             // v0
    void *chunk;                             // s0
    ccChunkIndex *index;                     // t3
    int i;                                   // a2
    ccStream *ccs;                           // v0

    for ( ccs = ccscRoot; ccs != this; ccs = ccs->next )
    {
        if ( ccs == 0 )
        {
            return;
        }
    }
    {
        {
            if ( layerChunkTbl != 0 )
            {
                delete layerChunkTbl;
                layerChunkTbl = 0;
            }
            if ( dupFlag & 2 )
            {
                delete reader;
                reader = 0;
                dupFlag &= ~2;
            }
            for ( ccs = ccscRoot; ccs != 0; ccs = ccs->next )
            {
                if ( ccs == this )
                {
                    continue;
                }
                chunkFlag = 0;
                for ( i = 0; i < ccs->chunkIndexNum; i++ )
                {
                    index = &ccs->chunkIndex[ i ];
                    if ( index->path[ 0 ] == '#' && index->chunk != 0 && index->chunk != (ccChunkBasis *)4
                        && IsInChunkIndex( this, *(ccChunkIndex **)index->chunk ) )
                    {
                        index->chunk = (ccChunkBasis *)4;
                        index->ccstag = 0;
                        chunkFlag = 1;
                    }
                }
                ccs->chunkFlag = ccs->chunkFlag | chunkFlag;
            }
            for ( i = 1; i < chunkIndexNum; i++ )
            {
                index = &chunkIndex[ i ];
                if ( index->path[ 0 ] == '#' )
                {
                    index->chunk = 0;
                    index->subst = 0;
                }
                chunk = index->chunk;
                subst = index->subst;
                switch ( index->ccstag )
                {
                case 0x1900:
                    if ( chunk != 0 )
                    {
                        ::operator delete( chunk );
                    }
                    index->subst = 0;
                    index->chunk = 0;
                    break;
                case 0x0600:
                    if ( subst != 0 )
                    {
                        delete (ccLight *)subst;
                    }
                    if ( chunk != 0 )
                    {
                        DelLightChunk( chunk );
                    }
                    index->subst = 0;
                    index->chunk = 0;
                    break;
                case 0x0500:
                    if ( subst != 0 )
                    {
                        if ( subst != 0 )
                        {
                            ::operator delete( subst );
                        }
                    }
                    if ( chunk != 0 )
                    {
                        DelCamChunk( (ccCamChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0700:
                    if ( chunk != 0 )
                    {
                        delete (ccAnmChunk *)chunk;
                    }
                    index->chunk = 0;
                    break;
                case 0x0900:
                    if ( subst != 0 )
                    {
                        delete (ccClump *)subst;
                    }
                    if ( chunk != 0 )
                    {
                        DelClumpChunk( (ccClumpChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x1700:
                    if ( chunk != 0 )
                    {
                        ::operator delete( chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x1800:
                    if ( chunk != 0 )
                    {
                        ::operator delete( chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0100:
                    if ( chunk != 0 )
                    {
                        DelObjChunk( (ccObjChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0a00:
                    if ( chunk != 0 )
                    {
                        ccFree( chunk );
                        index->chunk = 0;
                    }
                    index->subst = 0;
                    break;
                case 0x0d00:
                    if ( chunk != 0 )
                    {
                        DelPartChunk( (ccPartChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0e00:
                    if ( chunk != 0 )
                    {
                        DelEffChunk( (ccEffChunk *)chunk );
                    }
                    index->subst = 0;
                    index->chunk = 0;
                    break;
                case 0x0b00:
                    if ( chunk != 0 )
                    {
                        DelHitChunk( (ccHitChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0c00:
                    if ( chunk != 0 )
                    {
                        DelBboxChunk( (ccBboxChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0800:
                    if ( chunk != 0 )
                    {
                        DelModelChunk( (ccModelChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0200:
                    if ( subst != 0 )
                    {
                        ::operator delete( subst );
                    }
                    if ( chunk != 0 )
                    {
                        DelMaterialChunk( (ccMaterialChunk *)chunk );
                    }
                    index->chunk = 0;
                    index->subst = 0;
                    break;
                case 0x0300:
                    if ( chunk != 0 )
                    {
                        delete (ccTexChunk *)chunk;
                    }
                    index->chunk = 0;
                    break;
                case 0x0400:
                    if ( chunk != 0 )
                    {
                        delete (ccClutChunk *)chunk;
                    }
                    index->chunk = 0;
                    break;
                case 0x1300:
                    if ( chunk != 0 )
                    {
                        ccFree( chunk );
                    }
                    index->chunk = 0;
                    break;
                case 0x1400:
                    if ( chunk != 0 )
                    {
                        ccFree( chunk );
                    }
                    index->chunk = 0;
                    break;
                case 0x1000:
                    index->chunk = 0;
                    break;
                }
            }
            ccFree( chunkIndex );
            ccFree( cpathIndex );
            ccFree( sceneSizeTbl );
            chunkIndex = 0;
            cpathIndex = 0;
            sceneSizeTbl = 0;
            if ( ccscRoot != 0 )
            {
                if ( ccscRoot == this )
                {
                    ccscRoot = next;
                }
                else
                {
                    now = ccscRoot;
                    while ( now->next != 0 )
                    {
                        if ( now->next == this )
                        {
                            now->next = now->next->next;
                            break;
                        }
                        now = now->next;
                    }
                }
            }
        }
    }
}
#endif

/*
================
ccStream::DelBboxChunk
================
*/
void ccStream::DelBboxChunk( ccBboxChunk *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DelModelChunk
================
*/
void ccStream::DelModelChunk( ccModelChunk *modelChunk )
{
    ccMmatChunk *mmatChunk;
    for ( mmatChunk = modelChunk->mmat; mmatChunk < modelChunk->mmat + modelChunk->mmatNum; mmatChunk++ )
    {
        ccFree( mmatChunk->csBoneData );
        ccFree( mmatChunk->stData );
        ccFree( mmatChunk->colorData );
        ccFree( mmatChunk->normalData );
        ccFree( mmatChunk->vertexData );
        ccFree( mmatChunk->dmaTagData );
        ccFree( mmatChunk->offsetTbl );
        ccFree( mmatChunk->boneData );
        ccFree( mmatChunk->bone2Id );
    }
    ccFree( modelChunk );
}

/*
================
ccStream::DelClumpChunk
================
*/
void ccStream::DelClumpChunk( ccClumpChunk *chunk )
{
    ccFree( chunk->parentTbl );
    ccFree( chunk );
}

/*
================
ccStream::DelPartChunk
================
*/
void ccStream::DelPartChunk( ccPartChunk *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DelObjChunk
================
*/
void ccStream::DelObjChunk( ccObjChunk *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DelEffChunk
================
*/
void ccStream::DelEffChunk( ccEffChunk *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DelHitChunk
================
*/
void ccStream::DelHitChunk( ccHitChunk *chunk )
{
    ccFree( chunk->hitModel );
    ccFree( chunk );
}

/*
================
ccStream::DelMaterialChunk
================
*/
void ccStream::DelMaterialChunk( ccMaterialChunk *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DelCamChunk
================
*/
void ccStream::DelCamChunk( ccCamChunk *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DelLightChunk
================
*/
void ccStream::DelLightChunk( void *chunk )
{
    ccFree( chunk );
}

/*
================
ccStream::DecodeSetup
================
*/
void ccStream::DecodeSetup()
{
    unsigned short category;
    unsigned int vcheck;
    if ( dataTop != 0 )
    {
        reader->OpenData( dataTop );
    }
    readBuff = reader;
    readBuff->overCheck = overCheck;
    vcheck = readBuff->ReadU32();
    ccASSERT( vcheck != 0x46534343 );
    version = 0x80;
    readBuff->ReadU32();
    category = (unsigned short)vcheck;
    ccASSERT( category == 1 );
    readBuff->ReadU32();
    DecodeHeaderSection();
    category = readBuff->ReadU16();
    readBuff->ReadU16();
    readBuff->ReadU32();
    ccASSERT( category == 2 );
    DecodeIndexSection();
    category = readBuff->ReadU16();
    readBuff->ReadU16();
    readBuff->ReadU32();
    ccASSERT( category == 3 );
    DecodeSetupSection();
}

/*
================
ccStream::GetChunkAdrs
================
*/
void ccStream::GetChunkAdrs( char const *name, ccChunkSearchResult *result )
{
    int i;
    ccChunkIndex *index;
    ccSearchChunkName tmp;
    ccSetSearchChunkName( tmp, name );
    for ( i = 0; i < chunkIndexNum; i++ )
    {
        index = &chunkIndex[ i ];
        if ( *index->path != '#' )
        {
            index = ccMatchIndex( tmp, index );
            if ( index != 0 )
            {
                result->SetTbl( index->chunk );
            }
        }
    }
}

/*
================
ccStream::GetChunkAdrsF
================
*/
ccChunkBasis *ccStream::GetChunkAdrsF( char const *name, int f )
{
    int i;
    ccChunkIndex *index;
    ccSearchChunkName tmp;
    ccSetSearchChunkName( tmp, name );
    for ( i = 0; i < chunkIndexNum; i++ )
    {
        index = &chunkIndex[ i ];
        if ( *index->path != '#' )
        {
            index = ccMatchIndex( tmp, index );
            if ( index != 0 )
            {
                return index->chunk;
            }
        }
    }
    ccASSERT( f != 0 );
    return 0;
}

/*
================
ccStream::GetSubstAdrsF
================
*/
void *ccStream::GetSubstAdrsF( char const *name, int f )
{
    unsigned int l_chunkIndexNum;            // s0
    ccChunkIndex *l_chunkIndex;              // s1
    ccAnmIndex *l_anmIndex;                  // s6
    unsigned int i;                          // s2
    ccChunkIndex *index;                     // v0
    ccSearchChunkName tmp;                   // sp+128

    l_chunkIndexNum = chunkIndexNum;
    l_chunkIndex = chunkIndex;
    l_anmIndex = anmIndex;
    ccSetSearchChunkName( tmp, name );
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        index = &l_chunkIndex[ i ];
        if ( *index->path != '#' )
        {
            if ( ccMatchIndex( tmp, index ) != 0 )
            {
                if ( state & 0x8 )
                {
                    return l_anmIndex[ i ].subst;
                }
                return l_chunkIndex[ i ].subst;
            }
        }
    }
    ccASSERT( f != 0 );
    return 0;
}

// invented name: writes the controller table's slot for a local-controller number, adding the number if
// it's new (retail inlines it into every ConvALCNum_ function, none of which records a local)
static inline void ccAnmPutCntIndex( ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int key, unsigned char *&dst )
{
    unsigned int i;

    for ( i = 0; i < num; i++ )
    {
        if ( tbl[ i ].lcnum == key )
        {
            goto found;
        }
    }
    tbl[ i ].lcnum = key;
    tbl[ i ].ctrl = 0;
    num = i + 1;
found:
    *( (unsigned int *&)dst )++ = i;
}

static ccAnmIndexCntTbl ALCNumTbl[ 1024 ];

// invented name: the controller table's slot for a local-controller number, adding the number if it's new
static inline unsigned int ccAnmFindCntIndex( ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int key )
{
    unsigned int i;

    for ( i = 0; i < num; i++ )
    {
        if ( tbl[ i ].lcnum == key )
        {
            goto found;
        }
    }
    tbl[ i ].lcnum = key;
    tbl[ i ].ctrl = 0;
    num = i + 1;
found:
    return i;
}

// invented names: write a word or a float to the converted data and step past it
static inline unsigned int ccAnmPutU32( unsigned char *&dst, unsigned int v )
{
    *( (unsigned int *&)dst )++ = v;
    return v;
}

static inline void ccAnmPutFloat( unsigned char *&dst, float v )
{
    *( (float *&)dst )++ = v;
}

static inline void ccAnmPutU16( unsigned char *&dst, unsigned short v )
{
    *( (unsigned short *&)dst )++ = v;
}

/*
================
ConvALCNum_Obj
================
*/
#ifdef NON_MATCHING // 00144730 ConvALCNum_Obj__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi OPEN: 9 of 147 words, register/schedule: key/offset registers a2/a0 swapped, flag copy order
static void ConvALCNum_Obj( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int flag;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    flag = ccAnmPutU32( dataPtr, readPtr->GetU32() );
    if ( !( flag & 0x2 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x4 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x8 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x10 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x20 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x40 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x80 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x100 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x200 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x400 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x800 ) )
    {
        ccAnmPutU32( dataPtr, readPtr->GetU32() );
    }
}
#endif

/*
================
ConvALCNum_Camera
================
*/
#ifdef NON_MATCHING // 00144980 ConvALCNum_Camera__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi OPEN: 9 of 120 words, register/schedule: key/offset registers a2/a0 swapped, flag copy order
static void ConvALCNum_Camera( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int flag;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    flag = ccAnmPutU32( dataPtr, readPtr->GetU32() );
    if ( !( flag & 0x2 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x4 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x8 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x10 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x20 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x40 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x80 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x100 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
}
#endif

/*
================
ConvALCNum_ModelVertex
================
*/
#ifdef NON_MATCHING // 00144b60 ConvALCNum_ModelVertex__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi OPEN: 11 of 101 words, register/schedule: key/offset registers swapped, i/j registers swapped
static void ConvALCNum_ModelVertex( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int i;                          // s2
    unsigned int j;                          // s3
    unsigned int groupNum;
    unsigned int vertexNum;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );

    groupNum = readPtr->GetU32();
    ccAnmPutU32( dataPtr, groupNum );
    for ( i = 0; i < groupNum; i++ )
    {
        vertexNum = readPtr->GetU32();
        ccAnmPutU32( dataPtr, vertexNum );
        for ( j = 0; j < vertexNum; j++ )
        {
            ccAnmPutU16( dataPtr, readPtr->GetU16() );
            ccAnmPutU16( dataPtr, readPtr->GetU16() );
            ccAnmPutU16( dataPtr, readPtr->GetU16() );
        }
        readPtr->ReadPadding( 4 );
        dataPtr = (unsigned char *)( ( (unsigned int)dataPtr + 3 ) & ~3 );
    }
}
#endif

/*
================
ConvALCNum_FsetMatCtrl
================
*/
#ifdef NON_MATCHING // 00144d00 ConvALCNum_FsetMatCtrl__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUiUi OPEN: 16 of 97 words, register/schedule: retail keeps the table index in s4 and the second ReadU32 in s5 (ours swapped); the key sits in a1 and the scan pointer in a0 (ours a0, a1); count is an invented local (MATCH-PENDING if exact)
static void ConvALCNum_FsetMatCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmMatCtrl *ctrl;                      // s3
    unsigned int count;
    unsigned int i;

    i = ccAnmFindCntIndex( tbl, num, ( readPtr->ReadU32() << 2 ) + 1 );

    count = readPtr->ReadU32();
    ctrl = (ccAnmMatCtrl *)operator new( 16 );
    ctrl->ccstag = 0x0202;
    *(unsigned int *)&ctrl->flag = count;
    ctrl->upos = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, count, frameMax );
    ctrl->vpos = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, count >> 3, frameMax );

    if ( tbl[ i ].ctrl == 0 )
    {
        tbl[ i ].ctrl = ctrl;
    }
    else
    {
        if ( ctrl->upos != 0 && ctrl->flag.upos != 1 )
        {
            ccFree( ctrl->upos );
        }
        if ( ctrl->vpos != 0 && ctrl->flag.vpos != 1 )
        {
            ccFree( ctrl->vpos );
        }
        delete ctrl;
    }
}
#endif

// invented names: the object, material and light animation controllers a local controller number selects
// (retail inlines them into ConvLCNum2ALCNum, none of which records a local)
static inline void ccAnmConvObjCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmObjCtrl *ctrl;
    unsigned int idx;
    unsigned int flag;

    idx = ccAnmFindCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1 );
    flag = readPtr->GetU32();
    ctrl = (ccAnmObjCtrl *)operator new( 24 );
    ctrl->ccstag = 0x102;
    *(unsigned int *)&ctrl->flag = flag;
    tbl[ idx ].ctrl = ctrl;
    ctrl->trans = ccAnmCtrlFVec3_SetCtrl( readPtr, dataPtr, flag, frameMax );
    ctrl->rot = ccAnmCtrlRot_SetCtrl( readPtr, dataPtr, flag >> 3, frameMax );
    ctrl->scale = ccAnmCtrlFVec3_SetCtrl( readPtr, dataPtr, flag >> 6, frameMax );
    ctrl->tp = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, flag >> 9, frameMax );
}

static inline void ccAnmConvDistantLightCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmDistantLightCtrl *ctrl;
    unsigned int idx;

    ctrl = (ccAnmDistantLightCtrl *)operator new( 20 );
    ctrl->ccstag = 0x603;
    idx = ccAnmFindCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1 );
    tbl[ idx ].ctrl = ctrl;
    *(unsigned int *)&ctrl->flag = readPtr->GetU32();
    ctrl->rot = ccAnmCtrlRot_SetCtrl( readPtr, dataPtr, ctrl->flag.rot, frameMax );
    ctrl->color = ccAnmCtrlColor_SetCtrl( readPtr, dataPtr, ctrl->flag.color, frameMax );
    ctrl->intensity = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.intensity, frameMax );
}

static inline void ccAnmConvDirectLightCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmDirectLightCtrl *ctrl;
    unsigned int idx;

    ctrl = (ccAnmDirectLightCtrl *)operator new( 40 );
    ctrl->ccstag = 0x605;
    idx = ccAnmFindCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1 );
    tbl[ idx ].ctrl = ctrl;
    *(unsigned int *)&ctrl->flag = readPtr->GetU32();
    ctrl->trans = ccAnmCtrlFVec3_SetCtrl( readPtr, dataPtr, ctrl->flag.trans, frameMax );
    ctrl->rot = ccAnmCtrlRot_SetCtrl( readPtr, dataPtr, ctrl->flag.rot, frameMax );
    ctrl->color = ccAnmCtrlColor_SetCtrl( readPtr, dataPtr, ctrl->flag.color, frameMax );
    ctrl->intensity = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.intensity, frameMax );
    ctrl->farDownStart = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.farDownStart, frameMax );
    ctrl->farDownEnd = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.farDownEnd, frameMax );
    ctrl->hotSpot = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.hotSpot, frameMax );
    ctrl->fallOff = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.fallOff, frameMax );
}

static inline void ccAnmConvSpotLightCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmSpotLightCtrl *ctrl;
    unsigned int idx;

    ctrl = (ccAnmSpotLightCtrl *)operator new( 40 );
    ctrl->ccstag = 0x607;
    idx = ccAnmFindCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1 );
    tbl[ idx ].ctrl = ctrl;
    *(unsigned int *)&ctrl->flag = readPtr->GetU32();
    ctrl->trans = ccAnmCtrlFVec3_SetCtrl( readPtr, dataPtr, ctrl->flag.trans, frameMax );
    ctrl->rot = ccAnmCtrlRot_SetCtrl( readPtr, dataPtr, ctrl->flag.rot, frameMax );
    ctrl->color = ccAnmCtrlColor_SetCtrl( readPtr, dataPtr, ctrl->flag.color, frameMax );
    ctrl->intensity = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.intensity, frameMax );
    ctrl->farDownStart = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.farDownStart, frameMax );
    ctrl->farDownEnd = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.farDownEnd, frameMax );
    ctrl->hotSpot = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.hotSpot, frameMax );
    ctrl->fallOff = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.fallOff, frameMax );
}

static inline void ccAnmConvOmniLightCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmOmniLightCtrl *ctrl;
    unsigned int idx;

    ctrl = (ccAnmOmniLightCtrl *)operator new( 28 );
    ctrl->ccstag = 0x609;
    idx = ccAnmFindCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1 );
    tbl[ idx ].ctrl = ctrl;
    *(unsigned int *)&ctrl->flag = readPtr->GetU32();
    ctrl->trans = ccAnmCtrlFVec3_SetCtrl( readPtr, dataPtr, ctrl->flag.trans, frameMax );
    ctrl->color = ccAnmCtrlColor_SetCtrl( readPtr, dataPtr, ctrl->flag.color, frameMax );
    ctrl->intensity = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.intensity, frameMax );
    ctrl->farDownStart = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.farDownStart, frameMax );
    ctrl->farDownEnd = ccAnmCtrlFloat_SetCtrl( readPtr, dataPtr, ctrl->flag.farDownEnd, frameMax );
}

// invented names: the pieces of ConvLCNum2ALCNum retail expands in place
static inline void ccAnmConvKeyList( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int i;
    unsigned int n;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    n = readPtr->GetU16();
    ccAnmPutU16( dataPtr, n );
    readPtr->ReadPadding( 4 );
    dataPtr = (unsigned char *)( ( (unsigned int)dataPtr + 3 ) & ~3 );
    for ( i = 0; i < n; i++ )
    {
        ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
        ccAnmPutU32( dataPtr, readPtr->GetU32() );
    }
}

static inline void ccAnmConvNestedList( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int i;
    unsigned int j;
    unsigned int n;
    unsigned int m;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    n = ccAnmPutU32( dataPtr, readPtr->GetU32() );
    for ( i = 0; i < n; i++ )
    {
        m = ccAnmPutU32( dataPtr, readPtr->GetU32() );
        for ( j = 0; j < m; j++ )
        {
            ccAnmPutU32( dataPtr, readPtr->GetU32() );
        }
    }
}

static inline void ccAnmConvFlagRecord( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int flag;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    flag = ccAnmPutU32( dataPtr, readPtr->GetU32() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
    if ( flag & 0x20 )
    {
        ccAnmPutU32( dataPtr, readPtr->GetU32() );
    }
}

static inline void ccAnmConvDirectionalLightFrame( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
}

static inline void ccAnmConvOmniLightFrame( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
}

static inline void ccAnmConvObjColorFrame( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
    ccAnmPutU32( dataPtr, readPtr->GetU32() );
}

static inline void ccAnmConvMatFlags( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int flag;

    ccAnmPutCntIndex( tbl, num, ( readPtr->GetU32() << 2 ) + 1, dataPtr );
    flag = ccAnmPutU32( dataPtr, readPtr->GetU32() );
    if ( !( flag & 0x1 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
    if ( !( flag & 0x2 ) )
    {
        ccAnmPutFloat( dataPtr, readPtr->GetFloat() );
    }
}

/*
================
ccAnmChunk::ConvLCNum2ALCNum
================
*/
#ifdef NON_MATCHING // 00144e90 ConvLCNum2ALCNum__10ccAnmChunkFP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUiUs OPEN: 1046 of 1194 words, inline/call set: retail expands the key search inside each ctrl case and calls ConvALCNum_Camera; ours calls ccAnmFindCntIndex there and expands Camera; the key/offset registers a2/a0 swap at every search site; 0xff01 stores frame before the cursor bump
void ccAnmChunk::ConvLCNum2ALCNum( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned short  )
{
    unsigned int frame;                      // v0
    unsigned short type;

    frame = 0;
    do
    {
        type = readPtr->GetU16();
        ccAnmPutU16( dataPtr, type );
        readPtr->ReadPadding( 4 );
        dataPtr = (unsigned char *)( ( (unsigned int)dataPtr + 3 ) & ~3 );
        ccAnmPutU32( dataPtr, readPtr->GetU32() );
        switch ( type )
        {
        case 0x1901:
            ccAnmConvKeyList( readPtr, dataPtr, tbl, num );
            break;
        case 0x101:
            ConvALCNum_Obj( readPtr, dataPtr, tbl, num );
            break;
        case 0x802:
            ConvALCNum_ModelVertex( readPtr, dataPtr, tbl, num );
            break;
        case 0x803:
            ccAnmConvNestedList( readPtr, dataPtr, tbl, num );
            break;
        case 0x502:
            ConvALCNum_Camera( readPtr, dataPtr, tbl, num );
            break;
        case 0x601:
            ambient = ccAnmPutU32( dataPtr, readPtr->GetU32() ) & 0xffffff;
            break;
        case 0x602:
            ccAnmConvFlagRecord( readPtr, dataPtr, tbl, num );
            break;
        case 0x604:
            ccAnmConvDirectionalLightFrame( readPtr, dataPtr, tbl, num );
            break;
        case 0x606:
            ccAnmConvDirectionalLightFrame( readPtr, dataPtr, tbl, num );
            break;
        case 0x608:
            ccAnmConvOmniLightFrame( readPtr, dataPtr, tbl, num );
            break;
        case 0xff01:
            ccAnmPutU32( dataPtr, frame = readPtr->GetU32() );
            if ( frame == 1 )
            {
                data = (unsigned int *)dataPtr;
            }
            break;
        case 0x108:
            ccAnmConvObjColorFrame( readPtr, dataPtr, tbl, num );
            break;
        case 0x102:
            ccAnmConvObjCtrl( readPtr, dataPtr, tbl, num, frameMax );
            break;
        case 0x202:
            ConvALCNum_FsetMatCtrl( readPtr, dataPtr, tbl, num, frameMax );
            break;
        case 0x603:
            ccAnmConvDistantLightCtrl( readPtr, dataPtr, tbl, num, frameMax );
            break;
        case 0x605:
            ccAnmConvDirectLightCtrl( readPtr, dataPtr, tbl, num, frameMax );
            break;
        case 0x607:
            ccAnmConvSpotLightCtrl( readPtr, dataPtr, tbl, num, frameMax );
            break;
        case 0x609:
            ccAnmConvOmniLightCtrl( readPtr, dataPtr, tbl, num, frameMax );
            break;
        case 0x201:
            ccAnmConvMatFlags( readPtr, dataPtr, tbl, num );
            this->flag |= 0x1;
            break;
        case 0x5:
            ccAnmPutU32( dataPtr, readPtr->GetU32() );
            break;
        default:
            ccASSERT( 0 );
            break;
        }
        ccASSERT( num < 1024 );
    } while ( frame < 0xffffff00 );
}
#endif

// part of this unit from here, as in retail (the line tables of its debug info)
#include "anmctrl.cpp"

/*
================
ccStream::MakeAnimeIndex
================
*/
#ifdef NON_MATCHING // 001474b0 MakeAnimeIndex__8ccStreamFP10ccAnmChunk OPEN: 16 of 132 words (measured with ConvLCNum2ALCNum kept out of line), register/schedule: retail starts the three index loops' strides as sll zero (ours move zero), holds the index table in s0 and the loop limit in s2 (ours s2, t8), and builds the resize in a1
void ccStream::MakeAnimeIndex( ccAnmChunk *anmChunk )
{
    ccCoordChunk *coord;                     // t6
    unsigned int resize;                     // v0
    ccChunkIndex *index;                     // t0
    unsigned int j;                          // v0
    unsigned int i;                          // a1
    unsigned int num;                        // sp+72
    unsigned char *readPtr;                  // sp+76
    ccAnmIndexCntTbl *tbl;                   // s0

    tbl = ALCNumTbl;
    num = 0;
    readPtr = (unsigned char *)anmChunk->data;
    anmChunk->ConvLCNum2ALCNum( readBuff, readPtr, tbl, num, version );
    resize = (unsigned int)readPtr + 15 & ~15;
    resize -= (unsigned int)anmChunk;
    if ( resize > 32 )
    {
        ccMemReduce( anmChunk, resize );
    }
    anmChunk->indexNum = num;
    anmChunk->indexTbl = (ccAnmIndexTbl *)ccMalloc( num * sizeof( ccAnmIndexTbl ) );
    for ( i = 0; i < num; i++ )
    {
        anmChunk->indexTbl[ i ].index = chunkIndex + ( tbl[ i ].lcnum >> 2 );
        anmChunk->indexTbl[ i ].ctrl = tbl[ i ].ctrl;
    }
    anmChunk->matNum = 0;
    anmChunk->parentTbl = (short *)ccMalloc( num * sizeof( short ) );
    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        index = anmChunk->indexTbl[ i ].index;
        switch ( index->ccstag )
        {
        case 0x100:
        case 0xa00:
        case 0xe00:
        case 0xd00:
            coord = (ccCoordChunk *)index->chunk;
            for ( j = 0; j < anmChunk->indexNum; j++ )
            {
                if ( coord->parentIndex == anmChunk->indexTbl[ j ].index )
                {
                    anmChunk->parentTbl[ i ] = j;
                    goto next;
                }
            }
            break;
        case 0x200:
            anmChunk->matNum++;
            break;
        }
        anmChunk->parentTbl[ i ] = -1;
next:
        ;
    }
}
#endif

/*
================
ccStream::CompleteIndexChunkAdrs
================
*/
void ccStream::CompleteIndexChunkAdrs()
{
    unsigned int l_chunkIndexNum;
    ccChunkIndex *index;
    int i;
    int j;
    ccStream *ccs;

    // a reference that resolves skips the "unresolved" mark (the gotos), as retail's branches do
    for ( ccs = ccscRoot; ccs != 0; ccs = ccs->next )
    {
        if ( ccs != this && ccs->chunkFlag )
        {
            chunkFlag = 0;
            for ( i = 0; i < ccs->chunkIndexNum; i++ )
            {
                index = &ccs->chunkIndex[ i ];
                if ( (int)index->chunk == 4 )
                {
                    for ( j = 0; j < chunkIndexNum; j++ )
                    {
                        if ( ccCmpChunkPathName( index->path, (char const *)index->name, &chunkIndex[ j ], 2 ) )
                        {
                            index->ccstag = chunkIndex[ j ].ccstag;
                            index->chunk = chunkIndex[ j ].chunk;
                            goto resolved1;
                        }
                    }
                    chunkFlag = 1;
                }
resolved1:      ;
            }
            ccs->chunkFlag = chunkFlag;
        }
    }

    chunkFlag = 0;
    l_chunkIndexNum = chunkIndexNum;
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        index = &chunkIndex[ i ];
        if ( (int)index->chunk == 4 )
        {
            for ( ccs = ccscRoot; ccs != 0; ccs = ccs->next )
            {
                if ( ccs != this )
                {
                    for ( j = 0; j < ccs->chunkIndexNum; j++ )
                    {
                        if ( ccCmpChunkPathName( index->path, (char const *)index->name, &ccs->chunkIndex[ j ], 2 ) )
                        {
                            index->ccstag = ccs->chunkIndex[ j ].ccstag;
                            index->chunk = ccs->chunkIndex[ j ].chunk;
                            goto resolved2;
                        }
                    }
                }
            }
            chunkFlag = 1;
        }
resolved2:  ;
    }
}

/*
================
ccStream::CompleteChunkAdrs
================
*/
// invented name: turns a stored chunk-index reference (a tagged number) into the index's address
// (retail inlines it in both loops of CompleteChunkAdrs)
static inline void CompleteIndexRef( ccStream *ccs, unsigned int *ref )
{
    if ( *ref & 1 )
    {
        *ref = (unsigned int)&ccs->chunkIndex[ *ref >> 2 ];
    }
}

void ccStream::CompleteChunkAdrs()
{
    ccChunkIndex *index;
    int j;
    int i;
    ccChunkBasis *chunk;
    ccMmatChunk *mmat;
    for ( i = 0; i < chunkIndexNum; i++ )
    {
        index = &chunkIndex[ i ];
        chunk = index->chunk;
        if ( (int)chunk != 4 )
        {
            switch ( index->ccstag )
            {
            case 0x0800:
                if ( chunk != 0 )
                {
                    for ( mmat = ( (ccModelChunk *)chunk )->mmat;
                          mmat < ( (ccModelChunk *)chunk )->mmat + ( (ccModelChunk *)chunk )->mmatNum; mmat++ )
                    {
                        CompleteIndexRef( this, (unsigned int *)&mmat->materialIndex );
                        for ( j = 0; j < mmat->boneNum; j++ )
                        {
                            CompleteIndexRef( this, (unsigned int *)&mmat->boneData[ j ] );
                        }
                    }
                }
                break;
            }
        }
    }
}

/*
================
ccStream::CompleteChunk
================
*/
// invented names: ccModelChunk::type bits the stream's chunk completion tests
#define CC_MODEL_SHARE_OBJ  0x06
#define CC_MODEL_SHADOW     0x08

void ccStream::CompleteChunk()
{
    ccModelChunk *model;
    int n;
    ccChunkIndex *modelIndex;
    int checkFlag;
    ccChunkIndex *parentObjIndex;
    ccStream *ccs;
    ccClumpChunk *clumpChunk;
    int j;
    ccChunkIndex *objIndex;
    ccBboxChunk *next;
    ccBboxChunk *bboxChunk;
    ccHitChunk *hitChunk;
    int i;


    for ( hitChunk = hitChunkRoot; hitChunk != 0; hitChunk = hitChunk->next )
    {
        if ( ccIndexChunk( hitChunk->modelIndex ) )
        {
            ( (ccModelChunk *)ccIndexChunk( hitChunk->modelIndex ) )->hitIndex = hitChunk->index;
        }
    }
    for ( bboxChunk = bboxChunkRoot; bboxChunk != 0; bboxChunk = next )
    {
        if ( ccIndexChunk( bboxChunk->modelIndex ) )
        {
            ( (ccModelChunk *)ccIndexChunk( bboxChunk->modelIndex ) )->bbox = bboxChunk->bbox;
        }
        next = bboxChunk->next;
        bboxChunk->index->chunk = 0;
        ccFree( bboxChunk );
    }
    bboxChunkRoot = 0;
    for ( clumpChunk = clumpChunkRoot; clumpChunk != 0; clumpChunk = clumpChunk->next )
    {
        clumpChunk->parentTbl = (short *)ccMalloc( clumpChunk->objNum * 2 );
        for ( i = 0; i < clumpChunk->objNum; i++ )
        {
            objIndex = clumpChunk->objIndexTbl[ i ];
            if ( objIndex->ccstag == 0x0100 )
            {
                model = (ccModelChunk *)ccIndexChunk( ( (ccObjChunk *)objIndex->chunk )->modelIndex );
                if ( model && ( model->type & CC_MODEL_SHARE_OBJ ) )
                {
                    model->objIndexTbl = clumpChunk->objIndexTbl;
                    model->objIndexNum = clumpChunk->objNum;
                }
            }
            for ( j = 0; j < clumpChunk->objNum; j++ )
            {
                if ( ( (ccObjChunk *)objIndex->chunk )->parentIndex == clumpChunk->objIndexTbl[ j ] )
                {
                    clumpChunk->parentTbl[ i ] = j;
                    goto parentFound;
                }
            }
            j = -1;
parentFound:
            clumpChunk->parentTbl[ i ] = j;
        }
    }
    for ( ccs = ccscRoot; ccs != 0; ccs = ccs->next )
    {
        if ( ccs->shadowChunkFlag )
        {
            for ( clumpChunk = ccs->clumpChunkRoot; clumpChunk != 0; clumpChunk = clumpChunk->next )
            {
                if ( clumpChunk->shadowCheckFlag )
                {
                    checkFlag = 0;
                    for ( j = 0; j < clumpChunk->objNum; j++ )
                    {
                        objIndex = ccGetExternalIndex( clumpChunk->objIndexTbl[ j ] );
                        if ( objIndex != 0 )
                        {
                            if ( objIndex->ccstag == 0x0100 )
                            {
                                modelIndex = ( (ccObjChunk *)objIndex->chunk )->modelIndex;
                                if ( modelIndex->chunk && ( ( (ccModelChunk *)modelIndex->chunk )->type & CC_MODEL_SHADOW ) )
                                {
                                    parentObjIndex = ccGetExternalIndex( clumpChunk->objIndexTbl[ clumpChunk->parentTbl[ j ] ] );
                                    if ( parentObjIndex != 0 && parentObjIndex->ccstag == 0x0100 )
                                    {
                                        ( (ccObjChunk *)parentObjIndex->chunk )->shadowIndex = modelIndex;
                                    }
                                    clumpChunk->objNum--;
                                    for ( i = j; i < clumpChunk->objNum; i++ )
                                    {
                                        n = clumpChunk->parentTbl[ i + 1 ];
                                        if ( j <= n )
                                        {
                                            n--;
                                        }
                                        clumpChunk->parentTbl[ i ] = n;
                                        clumpChunk->objIndexTbl[ i ] = clumpChunk->objIndexTbl[ i + 1 ];
                                    }
                                    j--;
                                }
                            }
                        }
                        else
                        {
                            checkFlag = 1;
                        }
                    }
                    clumpChunk->shadowCheckFlag = checkFlag;
                }
            }
        }
    }
    for ( model = modelChunkRoot; model != 0; model = model->next )
    {
    }
}

// invented names: the two passes that build the substitute objects of a stream's materials and lights
// (retail inlines both into CompleteDecodeSetup, which records no locals)
static inline void ccMakeMaterials( ccStream *ccs )
{
    ccMaterial *mat;
    ccMaterialChunk *chunk;

    for ( chunk = ccs->materialChunkRoot; chunk != 0; chunk = (ccMaterialChunk *)chunk->next )
    {
        mat = (ccMaterial *)operator new( 24 );  // retail: __nw(24) then Init, no constructor call (libcc3d.h declares only the copy constructor)
        if ( mat != 0 )
        {
            mat->Init( chunk );
        }
        chunk->index->subst = mat;
    }
}

static inline void ccMakeLights( ccStream *ccs )
{
    ccLightChunk *chunk;

    for ( chunk = ccs->lightChunkRoot; chunk != 0; chunk = chunk->next )
    {
        chunk->index->subst = ccCreateLight( chunk );
    }
}

/*
================
ccStream::CompleteDecodeSetup
================
*/
void ccStream::CompleteDecodeSetup()
{
    CompleteIndexChunkAdrs();
    CompleteChunkAdrs();
    CompleteChunk();
    ccMakeMaterials( this );
    ccMakeLights( this );
}

/*
================
ccAnmNote::DelAll
================
*/
void ccAnmNote::DelAll()
{
    ccAnmNote *nxt;
    ccAnmNote *now;
    now = this;
    if ( now != 0 )
    {
        do
        {
            nxt = now->next;
            delete now;
            now = nxt;
        } while ( now != 0 );
    }
}

/*
================
ccStream::DeleteAnmIndex
================
*/
void ccStream::DeleteAnmIndex()
{
    ccAnmIndex *l_anmIndex;
    unsigned int l_indexNum;
    unsigned int i;
    l_indexNum = chunkIndexNum;
    l_anmIndex = anmIndex;
    for ( i = 0; i < l_indexNum; i++ )
    {
        if ( l_anmIndex[ i ].flag & 1 )
        {
            switch ( l_anmIndex[ i ].ccstag )
            {
            case 0x0900:
                delete (ccClump *)l_anmIndex[ i ].subst;
                break;
            case 0x0800:
                delete (ccModel *)l_anmIndex[ i ].subst;
                break;
            case 0x1800:
                delete (ccStreamShadow *)l_anmIndex[ i ].subst;
                break;
            case 0x1700:
                delete (ccLayer *)l_anmIndex[ i ].subst;
                break;
            case 0x1900:
                delete (ccModifier *)l_anmIndex[ i ].subst;
                break;
            case 0x0500:
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    ::operator delete( l_anmIndex[ i ].subst );
                }
                break;
            }
        }
    }
    ccFree( anmIndex );
    anmIndex = 0;
}

/*
================
ccStream::DelSceneObject
================
*/
void ccStream::DelSceneObject()
{
    ccLightChunk *lightChunk;
    state &= ~0x40;
    ccFree( frameOffsetTbl );
    frameOffsetTbl = 0;
    lightChunk = lightChunkRoot;
    while ( lightChunk != 0 )
    {
        drawEnv->lightGrp.DelGrp( (ccLight *)lightChunk->index->subst );
        lightChunk = lightChunk->next;
    }
    if ( noteRoot != 0 )
    {
        noteRoot->DelAll();
        noteRoot = 0;
    }
    if ( drawLayerList != 0 )
    {
        delete drawLayerList;
    }
    if ( anmIndex != 0 )
    {
        DeleteAnmIndex();
    }
    if ( modifyMat != 0 )
    {
        delete modifyMat;
    }
    if ( defaultShadow != 0 && ( dupFlag & 8 ) )
    {
        delete defaultShadow;
    }
    if ( defaultLayer != 0 && ( dupFlag & 4 ) )
    {
        delete defaultLayer;
    }
    if ( drawEnv != 0 && ( dupFlag & 1 ) )
    {
        delete drawEnv;
    }
    drawLayerList = 0;
    defaultLayer = 0;
    defaultShadow = 0;
    modifyMat = 0;
    dupFlag &= ~0x0d;
}

// invented name: frees a layer and its draw objects (retail inlines it as the layer's destructor)
static inline void DelDrawLayer( ccStreamDrawLayer *layer )
{
    ccStreamDrawObj *obj;
    ccStreamDrawObj *objNxt;

    if ( layer )
    {
        for ( obj = layer->root; obj != 0; obj = objNxt )
        {
            objNxt = obj->next;
            delete obj;
        }
        layer->root = 0;
        delete layer;
    }
}

/*
================
ccStreamDrawLayerList::~ccStreamDrawLayerList
================
*/
ccStreamDrawLayerList::~ccStreamDrawLayerList()
{
    ccStreamDrawLayer *now;
    ccStreamDrawLayer *nxt;
    for ( now = root; now != 0; now = nxt )
    {
        nxt = now->next;
        DelDrawLayer( now );
    }
    root = 0;
}

// invented name: a layer that isn't mid-flip draws (retail inlines it, materializing the bool)
static inline bool IsLayerDrawable( ccLayer *layer )
{
    if ( layer->flipFlag > 0 )
    {
        return false;
    }
    return true;
}

/*
================
ccStreamDrawLayerList::Draw
================
*/
void ccStreamDrawLayerList::Draw()
{
    ccStreamDrawLayer *now;
    ccStreamDrawObj *onow;
    ccCoord *coord;
    for ( now = root; now != 0; now = now->next )
    {
        ccLayer::active = now->layer;
        if ( IsLayerDrawable( now->layer ) )
        {
            for ( onow = now->root; onow != 0; onow = onow->next )
            {
                coord = onow->coord;
                switch ( coord->ccstag )
                {
                case 0x0100:
                    if ( onow->shadow )
                    {
                        ccDrawEnv::active->SetShadowPacket( onow->shadow );
                        ccDrawEnv::active->shadowLength = onow->shadow->length;
                        sceVu0CopyVector( ccDrawEnv::active->shadowVector, onow->shadow->dirc );
                        ccDrawEnv::active->SetShadowAlpha( onow->shadow->alpha );
                    }
                    ( (ccObj *)coord )->Draw( 1.0f );
                    break;
                case 0x0e00:
                    ( (ccEffObj *)coord )->DrawNoAnm();
                    break;
                }
            }
        }
    }
}

/*
================
ccStreamDrawLayerList::SetTransparency
================
*/
void ccStreamDrawLayerList::SetTransparency( float t )
{
    ccStreamDrawLayer *now;
    ccStreamDrawObj *onow;
    ccCoord *coord;
    for ( now = root; now != 0; now = now->next )
    {
        ccLayer::active = now->layer;
        for ( onow = now->root; onow != 0; onow = onow->next )
        {
            coord = onow->coord;
            switch ( coord->ccstag )
            {
            case 0x0100:
                ( (ccObj *)coord )->SetTransparency( t );
                break;
            case 0x0e00:
                ( (ccEffObj *)coord )->SetTransparency( t );
                ( (ccEffObj *)coord )->eff.transparency = t;
                break;
            }
        }
    }
}

/*
================
ccShadowChunk::ccShadowChunk
================
*/
ccShadowChunk::ccShadowChunk()
{
    pri = buffx = buffy = buffw = buffh = zbuffx = zbuffy = 0;
    multi = 1;
    shift = 0;
    length = 1000.0f;
}

// invented name: a table of the materials the animation modifies, one set of up to 16 for each, in one block
static inline ccAnmModifyMatAll *ccNewModifyMatAll( short num )
{
    ccAnmModifyMatAll *mma;
    unsigned int i;

    mma = (ccAnmModifyMatAll *)ccMalloc( sizeof( ccAnmModifyMatAll ) + num * ( sizeof( ccAnmModifyMat ) + 64 ) );
    mma->modifyMatNum = num;
    mma->matNum = 0;
    mma->substTbl = (ccMaterial **)&mma->modifyMatTbl[num];
    for ( i = 0; i < num; i++ )
    {
        mma->modifyMatTbl[i].substTbl = &mma->substTbl[i * 16];
        mma->modifyMatTbl[i].substNum = 0;
    }
    return mma;
}

// invented name: adds a material, once, to the set of the modified material that names it
static inline void ccAddModifyMaterial( ccAnmModifyMatAll *mma, ccMaterial *material )
{
    int i;
    int j;

    for ( i = 0; i < mma->modifyMatNum; i++ )
    {
        if ( ccCmpChunkName( *mma->modifyMatTbl[i].name, material->chunk->index->name ) )
        {
            int num = mma->modifyMatTbl[i].substNum;
            ccMaterial **tbl = mma->modifyMatTbl[i].substTbl;

            for ( j = 0; j < num; j++ )
            {
                if ( tbl[j] == material )
                {
                    return;
                }
            }
            tbl[mma->modifyMatTbl[i].substNum++] = material;
            return;
        }
    }
}

// invented name: a layer list's new draw object for a coordinate
static inline ccStreamDrawObj *ccNewDrawObj( ccCoord *coord, ccStreamShadow *shadow )
{
    ccStreamDrawObj *obj;

    obj = (ccStreamDrawObj *)operator new( sizeof( ccStreamDrawObj ) );
    if ( obj != 0 )
    {
        obj->next = 0;
        obj->coord = coord;
        obj->shadow = shadow;
    }
    return obj;
}

// invented name: puts a draw object at the head of its layer's list, adding the layer to the stream's when new
static inline void ccAddDrawObj( ccStreamDrawLayerList *list, ccLayer *layer, ccStreamDrawObj *obj )
{
    ccStreamDrawLayer *now;

    for ( now = list->root; now != 0; now = now->next )
    {
        if ( now->layer == layer )
        {
            break;
        }
    }
    if ( now == 0 )
    {
        now = (ccStreamDrawLayer *)operator new( sizeof( ccStreamDrawLayer ) );
        if ( now != 0 )
        {
            now->next = 0;
            now->layer = layer;
            now->root = 0;
        }
        now->next = list->root;
        list->root = now;
    }
    obj->next = now->root;
    now->root = obj;
}

/*
================
ccStream::InitScene
================
*/
#ifdef NON_MATCHING // 00148640 InitScene__8ccStreamFP7ccLayerP9ccDrawEnv OPEN: in progress
void ccStream::InitScene( ccLayer *layer, ccDrawEnv *drawEnv )
{
    ccEffObj *eff;                           // v0
    int l_indexNum;                          // s1
    ccLightChunk *lightChunk;                // s0
    ccStreamShadow *objShadow;               // v0
    ccLayer *objLayer;                       // v0
    ccEffChunk *chunk;                       // v0
    ccChunkIndex *modifierIndex;             // v0
    ccStreamDrawObj *drawObj;                // v0
    ccChunkIndex *shadowIndex;               // fp
    ccChunkIndex *layerIndex;                // sp+256
    ccChunkIndex *index;                     // v1
    ccStreamDrawLayerList *layerList;        // v0
    ccCoord *coord;                          // s2
    ccModel *model;                          // s2
    ccObj *obj;                              // v0
    ccClump *clump;                          // sp+240
    ccMaterialChunk *matChunk;               // v0
    int matNum;                              // s0
    ccStreamShadow *shadow;                  // sp+220
    ccAnmIndex *l_anmIndex;                  // sp+216
    ccChunkIndex *l_chunkIndexTbl;           // sp+192
    int l_chunkIndexNum;                     // sp+176
    int l;                                   // s6
    int k;                                   // sp+160
    int j;                                   // s1
    int i;                                   // s0

    l_chunkIndexNum = chunkIndexNum;
    l_chunkIndexTbl = chunkIndex;

    l_anmIndex = (ccAnmIndex *)ccMalloc( l_chunkIndexNum * sizeof( ccAnmIndex ) );
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        ccChunkIndex *index;

        index = ccGetExternalCCSIndex( &l_chunkIndexTbl[ i ] );
        l_anmIndex[ i ].subst = index->subst;
        l_anmIndex[ i ].flag = 0;
        l_anmIndex[ i ].ccstag = index->ccstag;
        l_anmIndex[ i ].work = 0;
        index->anmIndex = &l_anmIndex[ i ];
    }
    if ( drawEnv != 0 )
    {
        this->drawEnv = drawEnv;
    }
    else
    {
        this->drawEnv = new ccDrawEnv;
        dupFlag |= 0x1;
    }
    shadow = 0;
    if ( layerChunkTbl != 0 )
    {
        if ( layerChunkTbl->defaultLayerChunk != 0 )
        {
            layer = new ccLayer( layerChunkTbl->defaultLayerChunk->pri, layer->view );
            dupFlag |= 0x4;
        }
        if ( layerChunkTbl->defaultShadowChunk != 0 )
        {
            shadow = new ccStreamShadow( layerChunkTbl->defaultShadowChunk, layer->view );
            dupFlag |= 0x8;
        }
    }
    defaultLayer = layer;
    defaultShadow = shadow;
    matNum = 0;
    for ( matChunk = materialChunkRoot; matChunk != 0; matChunk = (ccMaterialChunk *)matChunk->next )
    {
        matNum++;
    }
    if ( matNum != 0 )
    {
        modifyMat = ccNewModifyMatAll( matNum );
        for ( i = 0; i < l_chunkIndexNum; i++ )
        {
            if ( l_chunkIndexTbl[ i ].ccstag == 0x0200 )
            {
                modifyMat->modifyMatTbl[ modifyMat->matNum++ ].name = &l_chunkIndexTbl[ i ].name;
            }
        }
    }
    cptr = 0;
    k = 0;
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        ccChunkIndex *index;

        index = &l_chunkIndexTbl[ i ];
        switch ( index->ccstag )
        {
        case 0x0900:
        {
            ccClumpChunk *chunk;

            chunk = (ccClumpChunk *)index->chunk;
            clump = new ccClump( chunk );
            l_anmIndex[ i ].subst = clump;
            l_anmIndex[ i ].flag = 1;
            for ( l = 0; l < clump->objNum; l++ )
            {
                coord = clump->objTbl[ l ];
                switch ( coord->ccstag )
                {
                case 0x0100:
                    coord->SetTransparency( 0.0f );
                    obj = (ccObj *)coord;
                    obj->index = chunk->objIndexTbl[ l ];
                    if ( obj->index->anmIndex != 0 )
                    {
                        obj->index->anmIndex->subst = obj;
                        obj->index->anmIndex->ccstag = 0x0100;
                        obj->index->anmIndex->flag = 6;
                    }
                    model = obj->model;
                    if ( model != 0 )
                    {
                        if ( model->index->anmIndex != 0 )
                        {
                            if ( model->index->anmIndex->subst != 0 && ( model->index->anmIndex->flag & 1 ) )
                            {
                                delete (ccModel *)model->index->anmIndex->subst;
                            }
                            model->index->anmIndex->subst = model;
                            model->index->anmIndex->flag = 0;
                        }
                        if ( modifyMat != 0 )
                        {
                            for ( j = 0; j < model->useMatNum; j++ )
                            {
                                ccAddModifyMaterial( modifyMat, model->useMatTbl[ j ] );
                            }
                        }
                    }
                    break;
                case 0x0e00:
                    coord->SetTransparency( 0.0f );
                    ( (ccEffObj *)coord )->eff.SetTransparency( 0.0f );
                    eff = (ccEffObj *)coord;
                    eff->index = chunk->objIndexTbl[ l ];
                    if ( eff->index->anmIndex != 0 )
                    {
                        eff->index->anmIndex->subst = eff;
                        eff->index->anmIndex->ccstag = 0x0e00;
                        eff->index->anmIndex->flag = 6;
                    }
                    break;
                case 0x0d00:
                    ccASSERT( 0 );
                    break;
                }
            }
            break;
        }
        case 0x0800:
            if ( index->chunk != 0 && index->chunk != (ccChunkBasis *)4 )
            {
                l_anmIndex[ i ].subst = new ccModel( (ccModelChunk *)index->chunk );
                l_anmIndex[ i ].flag = 1;
            }
            break;
        case 0x0500:
            if ( cptr == 0 )
            {
                cptr = new ccCam( (ccCamChunk *)index->chunk );
                l_anmIndex[ i ].subst = cptr;
                l_anmIndex[ i ].flag = 1;
            }
            break;
        case 0x1900:
            l_anmIndex[ i ].subst = new ccMorpher;
            l_anmIndex[ i ].flag = 1;
            break;
        case 0x0200:
            l_anmIndex[ i ].subst = &modifyMat->modifyMatTbl[ k++ ];
            break;
        case 0x1800:
            ccASSERT( ( (ccShadowChunk *)index->chunk )->buffw != 0 );
            l_anmIndex[ i ].subst = new ccStreamShadow( (ccShadowChunk *)index->chunk, layer->view );
            l_anmIndex[ i ].flag = 1;
            break;
        case 0x1700:
            l_anmIndex[ i ].subst = new ccLayer( ( (ccLayerChunk *)index->chunk )->pri, layer->view );
            l_anmIndex[ i ].flag = 1;
            break;
        }
    }
    ccASSERT( drawLayerList == 0 );
    layerList = (ccStreamDrawLayerList *)operator new( 4 );
    if ( layerList != 0 )
    {
        layerList->root = 0;
    }
    for ( j = 0; j < l_chunkIndexNum; j++ )
    {
        if ( l_chunkIndexTbl[ j ].ccstag == 0x0900 )
        {
            clump = (ccClump *)l_anmIndex[ j ].subst;
            for ( i = 0; i < clump->objNum; i++ )
            {
                coord = clump->objTbl[ i ];
                switch ( coord->ccstag )
                {
                case 0x0100:
                    obj = (ccObj *)coord;
                    index = obj->index;
                    if ( index->ccstag == 0x0a00 )
                    {
                        ccExtObjChunk *chunk;

                        chunk = (ccExtObjChunk *)index->chunk;
                        layerIndex = chunk->layerIndex;
                        modifierIndex = chunk->modifierIndex;
                        shadowIndex = chunk->slayerIndex;
                    }
                    else
                    {
                        ccObjChunk *chunk;

                        chunk = (ccObjChunk *)index->chunk;
                        layerIndex = chunk->layerIndex;
                        shadowIndex = chunk->slayerIndex;
                        modifierIndex = chunk->modifierIndex;
                    }
                    if ( modifierIndex != 0 )
                    {
                        obj->modifier = (ccModifier *)modifierIndex->anmIndex->subst;
                    }
                    break;
                case 0x0e00:
                    index = ( (ccEffObj *)coord )->index;
                    if ( index->ccstag == 0x0a00 )
                    {
                        ccExtObjChunk *chunk;

                        chunk = (ccExtObjChunk *)index->chunk;
                        layerIndex = chunk->layerIndex;
                        shadowIndex = chunk->slayerIndex;
                    }
                    else
                    {
                        shadowIndex = 0;
                        layerIndex = ( (ccEffChunk *)index->chunk )->layerIndex;
                    }
                    break;
                case 0x0d00:
                    continue;
                }
                if ( layerIndex != 0 )
                {
                    objLayer = (ccLayer *)layerIndex->anmIndex->subst;
                }
                else
                {
                    objLayer = layer;
                }
                if ( layerChunkTbl != 0 )
                {
                    if ( shadowIndex != 0 )
                    {
                        objShadow = (ccStreamShadow *)shadowIndex->anmIndex->subst;
                    }
                    else
                    {
                        objShadow = shadow;
                    }
                    drawObj = ccNewDrawObj( coord, objShadow );
                }
                else
                {
                    drawObj = ccNewDrawObj( coord, shadow );
                }
                ccAddDrawObj( layerList, objLayer, drawObj );
            }
        }
    }
    drawLayerList = layerList;
    if ( cptr == 0 )
    {
        float pos[ 4 ] = { 0.0f, 0.0f, -100.0f, 1.0f };    // sp+288
        float rot[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };       // sp+304

        cptr = new ccCam( (ccCamChunk *)0 );
        cptr->SetMatrix_PosRotXYZ( pos, rot );
    }
    for ( lightChunk = lightChunkRoot; lightChunk != 0; lightChunk = lightChunk->next )
    {
        this->drawEnv->lightGrp.AddGrp( (ccLight *)lightChunk->index->subst );
    }
    l_indexNum = chunkIndexNum;
    for ( i = 0; i < l_indexNum; i++ )
    {
        if ( l_anmIndex[ i ].ccstag == 0x0e00 && l_anmIndex[ i ].subst != 0 )
        {
            ( (ccEffObj *)l_anmIndex[ i ].subst )->EndAnm();
        }
    }
    if ( noteRoot != 0 )
    {
        noteRoot->DelAll();
        noteRoot = 0;
    }
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        ccGetExternalCCSIndex( &l_chunkIndexTbl[ i ] )->anmIndex = 0;
    }
    if ( readBuff->buffType == 2 || readBuff->buffType == 1 )
    {
        frameOffsetTbl = (unsigned int *)ccMalloc( frameMax * sizeof( unsigned int ) );
        for ( i = 0; i < frameMax; i++ )
        {
            frameOffsetTbl[ i ] = 0;
        }
        frameOffsetTbl[ 0 ] = (unsigned int)frameDataStart;
    }
    ctrl &= ~0x10;
    state |= 0x48;
    anmIndex = l_anmIndex;
}
#endif

/*
================
ccStream_PlaySceneThread
================
*/
static void ccStream_PlaySceneThread( ccTscb *tscb )
{
    unsigned int flag;
    void *func;
    ccStream *ccsc;
    ccsc = (ccStream *)tscb->param[ 1 ];
    func = (void *)tscb->param[ 2 ];
    flag = tscb->param[ 3 ];
    tscb->name = ccsc->ccsName;
    ccsc->PlaySceneMain( tscb, func, flag );
    ccDeleteThread( tscb );
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccStream::PlayScene
================
*/
ccTscb *ccStream::PlayScene( unsigned int pri, void *func, unsigned int flag )
{
    sceneTscb = ccStartThread( (void (*)(void *))ccStream_PlaySceneThread, pri, 2048 );
    sceneTscb->param[ 0 ] = 0;
    sceneTscb->param[ 1 ] = (int)this;
    sceneTscb->param[ 2 ] = (int)func;
    sceneTscb->param[ 3 ] = (int)flag;
    return sceneTscb;
}

static inline void IncLayerFlip( ccStreamDrawLayerList *list )
{
    ccStreamDrawLayer *now;

    for ( now = list->root; now != 0; now = now->next )
    {
        IncFlipFlag( now->layer );
    }
}

static inline void DecLayerFlip( ccStreamDrawLayerList *list )
{
    ccStreamDrawLayer *now;

    for ( now = list->root; now != 0; now = now->next )
    {
        DecFlipFlag( now->layer );
    }
}

// invented name: hand every queued animation note to the stream's note callback
static inline void ProcessNotes( ccStream *stream )
{
    ccAnmNote *note;

    if ( stream->funcNoteProcess != 0 )
    {
        for ( note = stream->noteRoot; note != 0; note = note->next )
        {
            stream->funcNoteProcess( note );
        }
    }
}

// invented name: draw the stream's layers with its own draw environment and camera, then put the active ones back
static inline void DrawStreamScene( ccStream *stream )
{
    ccLayer *oldLayer;
    ccDrawEnv *oldEnv;

    oldEnv = ccDrawEnv::active;
    oldLayer = ccLayer::active;

    ccDrawEnv::active = stream->drawEnv;
    ccLayer::active = stream->defaultLayer;
    stream->cptr->SetMatrix_PosRotXYZDebug( stream->camPos, stream->camRot, stream->debugCam.mat );
    stream->defaultLayer->view->SetView( *stream->cptr, 0 );
    sceVu0CopyVector( stream->drawEnv->lightColor[ 3 ], stream->ambient );
    if ( stream->drawLayerList != 0 )
    {
        stream->drawLayerList->Draw();
    }
    ccLayer::active = oldLayer;
    ccDrawEnv::active = oldEnv;
}

/*
================
ccStream::PlaySceneMain
================
*/
void ccStream::PlaySceneMain( ccTscb *tscb, void *func, unsigned int flag )
{
    if ( state & 0x80 )
    {
        ccPcmSound::active->StartPlay();
    }
    for ( ;; )
    {
        if ( !( state & 0x10 ) )
        {
            IncLayerFlip( drawLayerList );
            DecodeFrameSection();
            DecLayerFlip( drawLayerList );
        }
        tscb->Breath( 1 );
        if ( ctrl & 0x10 )
        {
            ctrl &= ~0x10;
            break;
        }
        if ( func != 0 )
        {
            ( (void (*)( ccStream * ))func )( this );
        }
        ProcessNotes( this );
        DrawStreamScene( this );
        if ( flag & 0x2 )
        {
            PrtDebugStatus( 0, 0x1a );
        }
        if ( !( state & 0x10 ) )
        {
            continue;
        }
        if ( flag & 0x1 )
        {
            ResetScene();
            continue;
        }
        // the original tests the loop flag twice, on two of its lines
        if ( flag & 0x4 )
        {
            if ( flag & 0x4 )
            {
                continue;
            }
        }
        tscb->Breath( 2 );
        break;
    }
    DelSceneObject();
    state |= 0x20;
}

/*
================
ccStream::EndScene
================
*/
void ccStream::EndScene()
{
    if ( state & 0x80 )
    {
        ccPcmSound::active->EndPlay();
    }
    if ( sceneTscb != 0 )
    {
        ctrl |= 0x10;
        sceneTscb = 0;
    }
    state &= ~0x8;
}

/*
================
ccStream::ResetScene
================
*/
void ccStream::ResetScene()
{
    int i;
    ccAnmIndex *l_anmIndex;
    int l_indexNum;
    if ( frameOffsetTbl != 0 )
    {
        readBuff = reader;
        frameCnt = 0;
        frameNow = 0;
        error = 0;
        ctrl = 0x20;
        section = 2;
        state &= ~0x34;

        l_indexNum = chunkIndexNum;
        l_anmIndex = anmIndex;
        for ( i = 0; i < l_indexNum; i++ )
        {
            if ( l_anmIndex[ i ].ccstag == 0x0e00 && l_anmIndex[ i ].subst != 0 )
            {
                ( (ccEffObj *)l_anmIndex[ i ].subst )->EndAnm();
            }
        }
    }
}

/*
================
ccStream::PrtDebugStatus
================
*/
void ccStream::PrtDebugStatus( int lx, int ly )
{
    SetFontColor( font, 7 );
    SetFontCell( font, lx, ly );
    if ( state & 0x20 )
    {
        font->MakePacketStr( "  END(", 0 );
    }
    else if ( ctrl & 1 )
    {
        font->MakePacketStr( "PAUSE(", 0 );
    }
    else
    {
        font->MakePacketStr( " PLAY(", 0 );
    }
    font->MakeNum( 0, 4, frameNow );
    font->MakePacketStr( ")", 0 );
    font->MakePacketStr( ccsName, 0 );
}


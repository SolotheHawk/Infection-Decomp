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

/*
================
ccStream::~ccStream
================
*/
#ifdef NON_MATCHING // 00143b60 __dt__8ccStreamFv OPEN: skeleton body (teardown order only), 434 of 434 words
ccStream::~ccStream()
{
    ccStream *now;                           // v0
    void *subst;                             // v0
    void *chunk;                             // s0
    ccChunkIndex *index;                     // t3
    int i;                                   // a2
    ccStream *ccs;                           // v0
    // SKELETON: retail's teardown order (the ring buffer, the layer table, each chunk list, then the
    // anim chunks); the per-chunk loops and the unlink from ccscRoot are not recovered.
    if ( readBuff != 0 && ( dupFlag & 2 ) )
    {
        delete readBuff;
    }
    DelSceneObject();
    DeleteAnmIndex();
    if ( layerChunkTbl != 0 )
    {
        delete layerChunkTbl;
    }
    if ( drawEnv != 0 && ( dupFlag & 1 ) )
    {
        delete drawEnv;
    }
    if ( ccscRoot == this )
    {
        ccscRoot = next;
    }
    else
    {
        for ( ccs = ccscRoot; ccs != 0 && ccs->next != this; ccs = ccs->next )
        {
        }
        if ( ccs != 0 )
        {
            ccs->next = next;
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
#ifdef NON_MATCHING // 001443b0 DecodeSetup__8ccStreamFv OPEN: 8 of 72 words, register/schedule or referent
void ccStream::DecodeSetup()
{
    unsigned short category;                 // s1
    unsigned int vcheck;                     // s1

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
    readBuff->ReadU16();
    category = readBuff->ReadU16();
    readBuff->ReadU32();
    ccASSERT( category == 2 );
    DecodeIndexSection();
    readBuff->ReadU16();
    category = readBuff->ReadU16();
    readBuff->ReadU32();
    ccASSERT( category == 3 );
    DecodeSetupSection();
}
#endif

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
#ifdef NON_MATCHING // 00144630 GetSubstAdrsF__8ccStreamFPCci OPEN: 38 of 64 words, register/schedule, size or frame differs
void *ccStream::GetSubstAdrsF( char const *name, int f )
{
    unsigned int i;                          // s2
    ccAnmIndex *l_anmIndex;                  // s6
    ccChunkIndex *l_chunkIndex;              // s1
    unsigned int l_chunkIndexNum;            // s0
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
            index = ccMatchIndex( tmp, index );
            if ( index != 0 )
            {
                if ( state & 0x8 )
                {
                    return l_anmIndex[ i ].subst;
                }
                return index->subst;
            }
        }
    }
    ccASSERT( f != 0 );
    return 0;
}
#endif

/*
================
ConvALCNum_Obj
================
*/
#ifdef NON_MATCHING // 00144730 ConvALCNum_Obj__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi OPEN: 139 of 163 words, control flow
static void ConvALCNum_Obj( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    // the lookup's index and key have no debug-info locals (inline helper): MATCH-PENDING
    unsigned int key;
    unsigned int i;
    unsigned int flag;

    key = ( readPtr->ReadU32() << 2 ) + 1;
    for ( i = 0; i < num; i++ )
    {
        if ( tbl[ i ].lcnum == key )
        {
            break;
        }
    }
    if ( i == num )
    {
        tbl[ i ].lcnum = key;
        tbl[ i ].ctrl = 0;
        num++;
    }
    *(unsigned int *)dataPtr = i;
    dataPtr += 4;

    flag = readPtr->ReadU32();
    *(unsigned int *)dataPtr = flag;
    dataPtr += 4;
    if ( !( flag & 0x2 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x4 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x8 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x10 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x20 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x40 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x80 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x100 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x200 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x400 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x800 ) )
    {
        *(unsigned int *)dataPtr = readPtr->ReadU32();
        dataPtr += 4;
    }
}
#endif

/*
================
ConvALCNum_Camera
================
*/
#ifdef NON_MATCHING // 00144980 ConvALCNum_Camera__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi OPEN: 109 of 133 words, control flow
static void ConvALCNum_Camera( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    // the lookup's index and key have no debug-info locals (inline helper): MATCH-PENDING
    unsigned int key;
    unsigned int i;
    unsigned int flag;

    key = ( readPtr->ReadU32() << 2 ) + 1;
    for ( i = 0; i < num; i++ )
    {
        if ( tbl[ i ].lcnum == key )
        {
            break;
        }
    }
    if ( i == num )
    {
        tbl[ i ].lcnum = key;
        tbl[ i ].ctrl = 0;
        num++;
    }
    *(unsigned int *)dataPtr = i;
    dataPtr += 4;

    flag = readPtr->ReadU32();
    *(unsigned int *)dataPtr = flag;
    dataPtr += 4;
    if ( !( flag & 0x2 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x4 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x8 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x10 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x20 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x40 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x80 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
    if ( !( flag & 0x100 ) )
    {
        *(float *)dataPtr = readPtr->ReadFloat();
        dataPtr += 4;
    }
}
#endif

/*
================
ConvALCNum_ModelVertex
================
*/
#ifdef NON_MATCHING // 00144b60 ConvALCNum_ModelVertex__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi OPEN: 90 of 109 words, control flow
static void ConvALCNum_ModelVertex( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num )
{
    unsigned int j;                          // s3
    unsigned int i;                          // s2
    // the lookup key and the group counts have no debug-info locals (inline helper): MATCH-PENDING
    unsigned int key;
    unsigned int groupNum;
    unsigned int vertexNum;

    key = ( readPtr->ReadU32() << 2 ) + 1;
    for ( i = 0; i < num; i++ )
    {
        if ( tbl[ i ].lcnum == key )
        {
            break;
        }
    }
    if ( i == num )
    {
        tbl[ i ].lcnum = key;
        tbl[ i ].ctrl = 0;
        num++;
    }
    *(unsigned int *)dataPtr = i;
    dataPtr += 4;

    groupNum = readPtr->ReadU32();
    *(unsigned int *)dataPtr = groupNum;
    dataPtr += 4;
    for ( i = 0; i < groupNum; i++ )
    {
        vertexNum = readPtr->ReadU32();
        *(unsigned int *)dataPtr = vertexNum;
        dataPtr += 4;
        for ( j = 0; j < vertexNum; j++ )
        {
            *(unsigned short *)dataPtr = readPtr->ReadU16();
            dataPtr += 2;
            *(unsigned short *)dataPtr = readPtr->ReadU16();
            dataPtr += 2;
            *(unsigned short *)dataPtr = readPtr->ReadU16();
            dataPtr += 2;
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
#ifdef NON_MATCHING // 00144d00 ConvALCNum_FsetMatCtrl__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUiUi OPEN: 76 of 101 words, control flow
static void ConvALCNum_FsetMatCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned int frameMax )
{
    ccAnmMatCtrl *ctrl;                      // s3
    // the lookup key, index and count have no debug-info locals (inline helper): MATCH-PENDING
    unsigned int key;
    unsigned int i;
    unsigned int count;

    key = ( readPtr->ReadU32() << 2 ) + 1;
    for ( i = 0; i < num; i++ )
    {
        if ( tbl[ i ].lcnum == key )
        {
            break;
        }
    }
    if ( i == num )
    {
        tbl[ i ].lcnum = key;
        tbl[ i ].ctrl = 0;
        num++;
    }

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

/*
================
ccAnmChunk::ConvLCNum2ALCNum
================
*/
#ifdef NON_MATCHING // 00144e90 ConvLCNum2ALCNum__10ccAnmChunkFP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUiUs OPEN: skeleton body (controller dispatch not recovered), 1195 of 1194 words
void ccAnmChunk::ConvLCNum2ALCNum( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned short  )
{
    unsigned int frame;                      // v0
    // SKELETON: the controller-type dispatch (retail calls the four ConvALCNum helpers and the Ctrl SetCtrl
    // functions in a loop over the controllers, each guarded by its type) is not recovered; the first
    // frame count and the object-table pass are written.
    frame = readPtr->ReadU32();
    ConvALCNum_Obj( readPtr, dataPtr, tbl, num );
    ConvALCNum_ModelVertex( readPtr, dataPtr, tbl, num );
    ConvALCNum_Camera( readPtr, dataPtr, tbl, num );
    ConvALCNum_FsetMatCtrl( readPtr, dataPtr, tbl, num, frame );
}
#endif

/*
================
ccStream::MakeAnimeIndex
================
*/
#ifdef NON_MATCHING // 001474b0 MakeAnimeIndex__8ccStreamFP10ccAnmChunk OPEN: skeleton body (sizes and arguments not recovered), 131 of 132 words
void ccStream::MakeAnimeIndex( ccAnmChunk *anmChunk )
{
    ccCoordChunk *coord;                     // t6
    unsigned int resize;                     // v0
    ccChunkIndex *index;                     // t0
    unsigned int j;                          // v0
    unsigned int i;                          // a1
    unsigned char *readPtr;                  // sp+76
    unsigned int num;                        // sp+72
    ccAnmIndexCntTbl *tbl;                   // s0
    // SKELETON: retail sizes the index-count table and the byte stream from the chunk's frame data, converts
    // each chunk through ConvLCNum2ALCNum, then reduces the buffer (ccMemReduce). Only the calls are written here.
    tbl = (ccAnmIndexCntTbl *)ccMalloc( 0 );
    anmChunk->ConvLCNum2ALCNum( reader, readPtr, tbl, num, 0 );
    resize = num;
    ccMemReduce( readPtr, resize );
}
#endif

/*
================
ccStream::CompleteIndexChunkAdrs
================
*/
#ifdef NON_MATCHING // 001476c0 CompleteIndexChunkAdrs__8ccStreamFv OPEN: 152 of 167 words, control flow
void ccStream::CompleteIndexChunkAdrs()
{
    unsigned int l_chunkIndexNum;            // s7
    int j;                                   // s2
    int i;                                   // s1
    ccChunkIndex *index;                     // s0
    ccStream *ccs;                           // v0
    // the "resolved" flag below has no debug-info local (the retail loop breaks out of a flag test): MATCH-PENDING
    int found;

    for ( ccs = ccscRoot; ccs != 0; ccs = ccs->next )
    {
        if ( ccs != this && ccs->chunkFlag )
        {
            chunkFlag = 0;
            for ( i = 0; i < (int)ccs->chunkIndexNum; i++ )
            {
                index = &ccs->chunkIndex[ i ];
                if ( (int)index->chunk == 4 )
                {
                    for ( j = 0; j < (int)chunkIndexNum; j++ )
                    {
                        if ( ccCmpChunkPathName( index->path, (char const *)index->name, &chunkIndex[ j ], 2 ) )
                        {
                            index->ccstag = chunkIndex[ j ].ccstag;
                            index->chunk = chunkIndex[ j ].chunk;
                            break;
                        }
                    }
                }
            }
            chunkFlag = 1;
            ccs->chunkFlag = chunkFlag;
        }
    }

    chunkFlag = 0;
    l_chunkIndexNum = chunkIndexNum;
    for ( j = 0; j < (int)l_chunkIndexNum; j++ )
    {
        index = &chunkIndex[ j ];
        if ( (int)index->chunk == 4 )
        {
            found = 0;
            for ( ccs = ccscRoot; ccs != 0 && ccs != this; ccs = ccs->next )
            {
                for ( i = 0; i < (int)ccs->chunkIndexNum; i++ )
                {
                    if ( ccCmpChunkPathName( index->path, (char const *)index->name, &ccs->chunkIndex[ i ], 2 ) )
                    {
                        index->ccstag = ccs->chunkIndex[ i ].ccstag;
                        index->chunk = ccs->chunkIndex[ i ].chunk;
                        found = 1;
                        break;
                    }
                }
                if ( found )
                {
                    break;
                }
            }
            if ( !found )
            {
                chunkFlag = 1;
            }
        }
    }
}
#endif

/*
================
ccStream::CompleteChunkAdrs
================
*/
#ifdef NON_MATCHING // 00147940 CompleteChunkAdrs__8ccStreamFv OPEN: 65 of 72 words, control flow
void ccStream::CompleteChunkAdrs()
{
    ccMmatChunk *mmat;                       // t0
    ccChunkBasis *chunk;                     // a3
    ccChunkIndex *index;                     // t0
    int j;                                   // t4
    int i;                                   // a2

    for ( i = 0; i < chunkIndexNum; i++ )
    {
        index = &chunkIndex[ i ];
        chunk = index->chunk;
        if ( (int)chunk != 4 && index->ccstag == 0x0800 && chunk != 0 )
        {
            for ( mmat = ( (ccModelChunk *)chunk )->mmat;
                  mmat < ( (ccModelChunk *)chunk )->mmat + ( (ccModelChunk *)chunk )->mmatNum; mmat++ )
                  {
                if ( (unsigned int)mmat->materialIndex & 1 )
                {
                    mmat->materialIndex = (ccChunkIndex *)( (char *)chunkIndex + ( ( (unsigned int)mmat->materialIndex >> 2 ) << 6 ) );
                }
                for ( j = 0; j < (int)mmat->boneNum; j++ )
                {
                    if ( (unsigned int)mmat->boneData[ j ] & 1 )
                    {
                        mmat->boneData[ j ] = (ccChunkIndex *)( (char *)chunkIndex + ( ( (unsigned int)mmat->boneData[ j ] >> 2 ) << 6 ) );
                    }
                }
            }
        }
    }
}
#endif

/*
================
ccStream::CompleteChunk
================
*/
#ifdef NON_MATCHING // 00147a60 CompleteChunk__8ccStreamFv OPEN: skeleton body (per-list loops not recovered), 304 of 305 words
void ccStream::CompleteChunk()
{
    ccModelChunk *model;                     // v1
    int n;                                   // v1
    int checkFlag;                           // s1
    ccChunkIndex *parentObjIndex;            // v0
    ccChunkIndex *modelIndex;                // s0
    ccStream *ccs;                           // v0
    ccClumpChunk *clumpChunk;                // s0
    ccChunkIndex *objIndex;                  // t4
    ccBboxChunk *next;                       // s0
    ccBboxChunk *bboxChunk;                  // v0
    ccHitChunk *hitChunk;                    // a1
    int j;                                   // t3
    int i;                                   // a1
    // SKELETON: retail walks the chunk lists in order (objects, clumps, bboxes, hits, models, each resolving
    // its parent and model index) and calls ccGetExternalIndex for the references it cannot resolve in this
    // stream. The per-list conditions and the parent resolution are not recovered.
    for ( i = 0; i < (int)chunkIndexNum; i++ )
    {
        if ( (int)chunkIndex[ i ].chunk == 4 )
        {
            ccGetExternalIndex( &chunkIndex[ i ] );
        }
    }
}
#endif

/*
================
ccStream::CompleteDecodeSetup
================
*/
#ifdef NON_MATCHING // 00147f30 CompleteDecodeSetup__8ccStreamFv OPEN: 52 of 60 words, inline/call set
void ccStream::CompleteDecodeSetup()
{
    ccMaterialChunk *matChunk;
    ccMaterial *mat;
    ccLightChunk *lightChunk;

    CompleteIndexChunkAdrs();
    CompleteChunkAdrs();
    CompleteChunk();

    for ( matChunk = materialChunkRoot; matChunk != 0; matChunk = (ccMaterialChunk *)matChunk->next )
    {
        mat = (ccMaterial *)operator new( 24 );  // retail: __nw(24) then Init, no constructor call (libcc3d.h declares only the copy constructor)
        if ( mat != 0 )
        {
            mat->Init( matChunk );
        }
        matChunk->index->subst = mat;
    }
    for ( lightChunk = lightChunkRoot; lightChunk != 0; lightChunk = lightChunk->next )
    {
        lightChunk->index->subst = ccCreateLight( lightChunk );
    }
}
#endif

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
#ifdef NON_MATCHING // 00148030 DeleteAnmIndex__8ccStreamFv OPEN: 92 of 98 words, control flow
void ccStream::DeleteAnmIndex()
{
    unsigned int i;                          // s2
    unsigned int l_indexNum;                 // s1
    ccAnmIndex *l_anmIndex;                  // s0

    l_indexNum = chunkIndexNum;
    l_anmIndex = anmIndex;
    for ( i = 0; i < l_indexNum; i++ )
    {
        if ( l_anmIndex[ i ].flag & 1 )
        {
            if ( l_anmIndex[ i ].ccstag == 0x0500 )
            {
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    ::operator delete( l_anmIndex[ i ].subst );
                }
            }
            else if ( l_anmIndex[ i ].ccstag == 0x1900 )
            {
                // retail: a virtual deleting destructor through the subst object's vtable
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    ::operator delete( l_anmIndex[ i ].subst );
                }
            }
            else if ( l_anmIndex[ i ].ccstag == 0x1700 )
            {
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    delete (ccLayer *)l_anmIndex[ i ].subst;
                }
            }
            else if ( l_anmIndex[ i ].ccstag == 0x1800 )
            {
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    delete (ccShadowPacket *)l_anmIndex[ i ].subst;
                }
            }
            else if ( l_anmIndex[ i ].ccstag == 0x0800 )
            {
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    delete (ccModel *)l_anmIndex[ i ].subst;
                }
            }
            else if ( l_anmIndex[ i ].ccstag == 0x0900 )
            {
                if ( l_anmIndex[ i ].subst != 0 )
                {
                    delete (ccClump *)l_anmIndex[ i ].subst;
                }
            }
        }
    }
    ccFree( anmIndex );
    anmIndex = 0;
}
#endif

/*
================
ccStream::DelSceneObject
================
*/
#ifdef NON_MATCHING // 001481c0 DelSceneObject__8ccStreamFv OPEN: 1 of 95 words, register/schedule or referent
void ccStream::DelSceneObject()
{
    ccLightChunk *lightChunk;                // s1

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
    }
    noteRoot = 0;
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
#endif

/*
================
ccStreamDrawLayerList::~ccStreamDrawLayerList
================
*/
#ifdef NON_MATCHING // 00148340 __dt__21ccStreamDrawLayerListFv OPEN: 35 of 47 words, control flow
ccStreamDrawLayerList::~ccStreamDrawLayerList()
{
    ccStreamDrawLayer *now;                  // s0
    ccStreamDrawLayer *nxt;                  // s1

    now = root;
    while ( now != 0 )
    {
        nxt = now->next;
        if ( now->root != 0 )
        {
            ccStreamDrawObj *obj = now->root;
            do
            {
                ccStreamDrawObj *objNxt = obj->next;
                delete obj;
                obj = objNxt;
            } while ( obj != 0 );
        }
        now->root = 0;
        delete now;
        now = nxt;
    }
}
#endif

/*
================
ccStreamDrawLayerList::Draw
================
*/
#ifdef NON_MATCHING // 00148400 Draw__21ccStreamDrawLayerListFv OPEN: 73 of 76 words, inline/call set
void ccStreamDrawLayerList::Draw()
{
    ccCoord *coord;                          // s2
    ccStreamDrawObj *onow;                   // s1
    ccStreamDrawLayer *now;                  // s0

    // retail tests the layer's visibility byte (+6) before each list and sets up the active
    // ccDrawEnv's shadow for a ccObj entry; neither is written yet (their fields are not recorded)
    for ( now = root; now != 0; now = now->next )
    {
        ccLayer::active = now->layer;
        for ( onow = now->root; onow != 0; onow = onow->next )
        {
            coord = onow->coord;
            if ( coord->ccstag == 0x0e00 )
            {
                ( (ccEffObj *)coord )->DrawNoAnm();
            }
            else if ( coord->ccstag == 0x0100 )
            {
                ( (ccObj *)coord )->Draw( 1.0f );
            }
        }
    }
}
#endif

/*
================
ccStreamDrawLayerList::SetTransparency
================
*/
#ifdef NON_MATCHING // 00148530 SetTransparency__21ccStreamDrawLayerListFf OPEN: 42 of 50 words, control flow
void ccStreamDrawLayerList::SetTransparency( float t )
{
    ccCoord *coord;                          // t1
    ccStreamDrawObj *onow;                   // t0
    ccStreamDrawLayer *now;                  // a3

    for ( now = root; now != 0; now = now->next )
    {
        ccLayer::active = now->layer;
        for ( onow = now->root; onow != 0; onow = onow->next )
        {
            coord = onow->coord;
            if ( coord->ccstag == 0x0e00 )
            {
                coord->localtp = t;
                if ( coord->flag & 1 )
                {
                    coord->flag |= 4;
                }
                else
                {
                    coord->worldtp = t;
                }
                // retail also stores t at +0xc4 here: a field of the derived coord class, not yet recorded
            }
            else if ( coord->ccstag == 0x0100 )
            {
                coord->localtp = t;
                if ( coord->flag & 1 )
                {
                    coord->flag |= 4;
                }
                else
                {
                    coord->worldtp = t;
                }
            }
        }
    }
}
#endif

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

/*
================
ccStream::InitScene
================
*/
#ifdef NON_MATCHING // 00148640 InitScene__8ccStreamFP7ccLayerP9ccDrawEnv OPEN: skeleton body (scene setup not recovered), 878 of 877 words
void ccStream::InitScene( ccLayer *layer, ccDrawEnv *drawEnv )
{
    ccEffObj *eff;                           // v0
    int l_indexNum;                          // s1
    ccLightChunk *lightChunk;                // s0
    float rot[4];                            // sp+304
    float pos[4];                            // sp+288
    ccStreamShadow *objShadow;               // v0
    ccLayer *objLayer;                       // v0
    ccEffChunk *chunk;                       // v0
    // ccExtObjChunk *chunk;                    // v1 (listed again: an inner block's local of the same name)
    // ccObjChunk *chunk;                       // v1 (listed again: an inner block's local of the same name)
    // ccExtObjChunk *chunk;                    // v1 (listed again: an inner block's local of the same name)
    ccChunkIndex *modifierIndex;             // v0
    ccStreamDrawObj *drawObj;                // v0
    ccChunkIndex *shadowIndex;               // fp
    ccChunkIndex *layerIndex;                // sp+256
    ccChunkIndex *index;                     // v1
    ccStreamDrawLayerList *layerList;        // v0
    // ccChunkIndex *index;                     // s1 (listed again: an inner block's local of the same name)
    ccCoord *coord;                          // s2
    ccModel *model;                          // s2
    // ccEffObj *eff;                           // v0 (listed again: an inner block's local of the same name)
    ccObj *obj;                              // v0
    ccClump *clump;                          // sp+240
    // ccClumpChunk *chunk;                     // sp+224 (listed again: an inner block's local of the same name)
    ccMaterialChunk *matChunk;               // v0
    int matNum;                              // s0
    ccStreamShadow *shadow;                  // sp+220
    ccAnmIndex *l_anmIndex;                  // sp+216
    // ccChunkIndex *index;                     // v0 (listed again: an inner block's local of the same name)
    ccChunkIndex *l_chunkIndexTbl;           // sp+192
    int l_chunkIndexNum;                     // sp+176
    int l;                                   // s6
    int k;                                   // sp+160
    int j;                                   // s1
    int i;                                   // s0
    // SKELETON: the scene setup is not recovered. Retail allocates the draw environment, the layer's view
    // packets, the camera and each object, model and clump from the chunk lists, and links the lights
    // (AddGrp) and the effect objects. Only the first allocations and the layer and camera inits are written.
    this->drawEnv = new ccDrawEnv;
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

/*
================
ccStream::PlaySceneMain
================
*/
#ifdef NON_MATCHING // 001494c0 PlaySceneMain__8ccStreamFP6ccTscbPvUi OPEN: skeleton body (loop conditions not recovered), 154 of 155 words
void ccStream::PlaySceneMain( ccTscb *tscb, void *func, unsigned int flag )
{
    // SKELETON: the call order and the start/stop flags of retail's play loop. The loop's conditions, the
    // per-layer counters it touches (the layer byte at +6) and the camera and view arguments are not recovered.
    if ( state & 0x80 )
    {
        ccPcmSound::active->StartPlay();
    }
    while ( !( state & 0x10 ) )
    {
        DecodeFrameSection();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    if ( flag & 0x2 )
    {
        ccDrawEnv::active = drawEnv;
    }
    ccLayer::active = defaultLayer;
    if ( drawLayerList != 0 )
    {
        drawLayerList->Draw();
    }
    if ( flag & 0x2 )
    {
        PrtDebugStatus( 0, 0x1a );
    }
    if ( state & 0x10 )
    {
        if ( flag & 0x1 )
        {
            ResetScene();
        }
    }
    if ( !( flag & 0x4 ) )
    {
        tscb->Breath( 2 );
    }
    DelSceneObject();
    state |= 0x20;
}
#endif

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
#ifdef NON_MATCHING // 00149790 ResetScene__8ccStreamFv OPEN: 5 of 49 words, register/schedule or referent
void ccStream::ResetScene()
{
    int i;                                   // s0
    int l_indexNum;                          // s2
    ccAnmIndex *l_anmIndex;                  // s1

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
#endif

/*
================
ccStream::PrtDebugStatus
================
*/
#ifdef NON_MATCHING // 00149860 PrtDebugStatus__8ccStreamFii OPEN: 73 of 76 words, register/schedule, size or frame differs
void ccStream::PrtDebugStatus( int lx, int ly )
{
    // retail first sets the font's packet colour and scale from ccSpriteColorTable and lx/ly
    // (not yet written: the ccSprite fields it stores to are not recorded)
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
#endif


// libccs2.cpp -- reading ccs streams: the chunk and frame decoders (ccStream) and the animations (ccAnm)

#include "system/libccs2.h"
#include "system/system.h"
#include "system/libcc3d.h"
#include "system/libhit.h"
#include "system/sysmem.h"
#include "system/syshelper.h"
#include "system/anmctrl.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/sysdrawenv.h"
#include "system/syspcm.h"
#include "system/sysblt.h"
#include "system/sysframe.h"
#include "string.h"
#include "math.h"

// invented name: clears the last quadword of a DMA data block of the given size
static inline void ccClearLastQword( void *data, unsigned int size )
{
    ( (u_long128 *)( (char *)data + ( size & ~15 ) ) )[-1] = 0;
}

/*
================
ccSetHitData
================
*/
void ccSetHitData( HIT_POLYGON *hit, float (*vt)[4], int , unsigned int attlibute )
{
    unsigned int nd;
    unsigned short d;
    float t[4];

    sceVu0CopyVector( hit->vp1, vt[0] );
    sceVu0CopyVector( hit->vp2, vt[1] );
    sceVu0CopyVector( hit->vp3, vt[2] );
    hit->vp1[3] = hit->vp2[3] = hit->vp3[3] = 1.0f;
    hit->xmin = hit->vp1[0];
    if ( hit->vp2[0] < hit->xmin )
    {
        hit->xmin = hit->vp2[0];
    }
    if ( hit->vp3[0] < hit->xmin )
    {
        hit->xmin = hit->vp3[0];
    }
    hit->ymin = hit->vp1[1];
    if ( hit->vp2[1] < hit->ymin )
    {
        hit->ymin = hit->vp2[1];
    }
    if ( hit->vp3[1] < hit->ymin )
    {
        hit->ymin = hit->vp3[1];
    }
    hit->zmin = hit->vp1[2];
    if ( hit->vp2[2] < hit->zmin )
    {
        hit->zmin = hit->vp2[2];
    }
    if ( hit->vp3[2] < hit->zmin )
    {
        hit->zmin = hit->vp3[2];
    }
    hit->xmax = hit->vp1[0];
    if ( hit->vp2[0] > hit->xmax )
    {
        hit->xmax = hit->vp2[0];
    }
    if ( hit->vp3[0] > hit->xmax )
    {
        hit->xmax = hit->vp3[0];
    }
    hit->ymax = hit->vp1[1];
    if ( hit->vp2[1] > hit->ymax )
    {
        hit->ymax = hit->vp2[1];
    }
    if ( hit->vp3[1] > hit->ymax )
    {
        hit->ymax = hit->vp3[1];
    }
    hit->zmax = hit->vp1[2];
    if ( hit->vp2[2] > hit->zmax )
    {
        hit->zmax = hit->vp2[2];
    }
    if ( hit->vp3[2] > hit->zmax )
    {
        hit->zmax = hit->vp3[2];
    }
    makeNormal( hit->vp1, hit->vp2, hit->vp3, hit->nv );
    sceVu0CopyVector( t, hit->nv );
    t[2] = 0.0f;
    d = (unsigned int)( 32768.0f * ( atan2f( hit->nv[2], sqrtf( sceVu0InnerProduct( t, t ) ) ) + 3.14159265f )
                        / 3.14159265f - 32768.0f );
    if ( d > 7168 && d < 25600 )
    {
        nd = 0x20000000;
    }
    else if ( d > 40960 && d < 57344 )
    {
        nd = 0x80000000;
    }
    else
    {
        nd = 0x40000000;
    }
    hit->attlibute = ( attlibute & 0x1fffffff ) | nd;
    sceVu0SubVector( hit->dv1, hit->vp2, hit->vp1 );
    hit->dv1[3] = 1.0f;
    hit->dvs[0] = sqrtf( sceVu0InnerProduct( hit->dv1, hit->dv1 ) );
    sceVu0Normalize( hit->dv1, hit->dv1 );
    sceVu0SubVector( hit->dv2, hit->vp3, hit->vp2 );
    hit->dv2[3] = 1.0f;
    hit->dvs[1] = sqrtf( sceVu0InnerProduct( hit->dv2, hit->dv2 ) );
    sceVu0Normalize( hit->dv2, hit->dv2 );
    sceVu0SubVector( hit->dv3, hit->vp1, hit->vp3 );
    hit->dv3[3] = 1.0f;
    hit->dvs[2] = sqrtf( sceVu0InnerProduct( hit->dv3, hit->dv3 ) );
    sceVu0Normalize( hit->dv3, hit->dv3 );
    hit->d = -1.0f * sceVu0InnerProduct( hit->nv, hit->vp1 );
}

/*
================
ccStream::DecodeHeaderSection
================
*/
void ccStream::DecodeHeaderSection()
{
    int i;

    readBuff->ReadStruct( ccsName, sizeof( ccsName ) );
    version = readBuff->ReadU16();
    readBuff->ReadPadding( 4 );
    ccASSERT( version >= 0x90 );
    frameMax = readBuff->ReadU32();
    sceneNum = readBuff->ReadU32();
    if ( sceneNum )
    {
        sceneSizeTbl = (unsigned int *)ccMalloc( sceneNum << 2 );
        for ( i = 0; i < sceneNum; i++ )
        {
            sceneSizeTbl[i] = readBuff->ReadU32();
        }
    }
    else
    {
        sceneSizeTbl = 0;
    }
    state |= 1;
}

/*
================
ccStream::DecodeIndexSection
================
*/
void ccStream::DecodeIndexSection()
{
    unsigned int l_cpathIndexNum;
    unsigned int l_chunkIndexNum;
    ccCpathIndex *l_cpathIndex;
    ccChunkIndex *l_chunkIndex;
    int n;
    int i;

    l_cpathIndexNum = readBuff->ReadU32();
    l_chunkIndexNum = readBuff->ReadU32();
    l_cpathIndex = (ccCpathIndex *)ccMalloc( l_cpathIndexNum * sizeof( ccCpathIndex ) );
    l_chunkIndex = (ccChunkIndex *)ccMalloc( l_chunkIndexNum * sizeof( ccChunkIndex ) );
    for ( i = 0; i < l_cpathIndexNum; i++ )
    {
        int j;

        readBuff->ReadStruct( &l_cpathIndex[i], sizeof( ccCpathIndex ) );
        for ( j = 0; j < 32; j++ )
        {
            if ( !l_cpathIndex[i].name[j] )
            {
                break;
            }
        }
        for ( ; j < 32; j++ )
        {
            l_cpathIndex[i].name[j] = 0;
        }
    }
    for ( i = 0; i < l_chunkIndexNum; i++ )
    {
        int j;

        l_chunkIndex[i].chunk = CC_CHUNK_UNSET;
        l_chunkIndex[i].subst = 0;
        l_chunkIndex[i].anmIndex = 0;
        l_chunkIndex[i].ccstag = 0;
        readBuff->ReadStruct( l_chunkIndex[i].name, 30 );
        n = readBuff->ReadU16();
        l_chunkIndex[i].path = l_cpathIndex[n].name;
        for ( j = 0; j < 32; j++ )
        {
            if ( !l_chunkIndex[i].name[j] )
            {
                break;
            }
        }
        for ( ; j < 32; j++ )
        {
            l_chunkIndex[i].name[j] = 0;
        }
    }
    l_chunkIndex[0].name[0] = 0;
    l_chunkIndex[0].chunk = 0;
    cpathIndex = l_cpathIndex;
    chunkIndex = l_chunkIndex;
    cpathIndexNum = l_cpathIndexNum;
    chunkIndexNum = l_chunkIndexNum;
}

/*
================
ccStream::DecodeSetupSection
================
*/
void ccStream::DecodeSetupSection()
{
    unsigned short ccstag;
    unsigned int dp;

    section = 1;
    while ( section == 1 )
    {
        dp = (unsigned int)readBuff->GetReadPointer();
        ccstag = readBuff->ReadU16();
        readBuff->ReadU16();
        readBuff->ReadU32();
        switch ( ccstag )
        {
        case 0x2200:
            Decode_Pcm();
            break;
        case 0x1000:
            Decode_BltGrp();
            break;
        case 0x1800:
            Decode_Shadow();
            break;
        case 0x1900:
            Decode_Morpher();
            break;
        case 0x1700:
            Decode_Layer();
            break;
        case 0x1200:
            Decode_FBPage();
            break;
        case 0x1100:
            Decode_FBRect();
            break;
        case 0x3:
            Decode_Setup();
            break;
        case 0x700:
            Decode_Anime();
            break;
        case 0xc00:
            Decode_Bbox();
            break;
        case 0xd00:
            Decode_Particle();
            break;
        case 0x100:
            Decode_Obj();
            break;
        case 0x2000:
            Decode_Obj2();
            break;
        case 0xa00:
            Decode_ExtObj();
            break;
        case 0xe00:
            Decode_Eff();
            break;
        case 0xb00:
            Decode_Hit();
            break;
        case 0x800:
            Decode_Model();
            break;
        case 0x900:
            Decode_Clump();
            break;
        case 0x500:
            Decode_Camera();
            break;
        case 0x200:
            Decode_Material();
            break;
        case 0x600:
            Decode_Light();
            break;
        case 0x1300:
            Decode_DummyPos();
            break;
        case 0x1400:
            Decode_DummyPosRot();
            break;
        case 0x300:
            Decode_Texture();
            break;
        case 0x400:
            Decode_Clut();
            break;
        case 0x5:
            Decode_Frame();
            if ( readBuff->buffType == 2 || readBuff->buffType == 1 )
            {
                frameDataStart = (unsigned int *)dp;
            }
            CompleteDecodeSetup();
            section = 2;
            state |= 2;
            return;
        default:
            ccASSERT( 0 );
            break;
        }
    }
}

/*
================
ccStream::Decode_Setup
================
*/
void ccStream::Decode_Setup()
{
}

// invented name: marks a chunk index with its section's tag
static inline void ccSetIndexTag( ccChunkIndex &index, unsigned short tag )
{
    index.ccstag = tag;
}

/*
================
ccStream::Decode_FBPage
================
*/
void ccStream::Decode_FBPage()
{
    int i;
    CCSTRM_FB_PAGE s0[1];
    CCSTRM_FB_PAGE_INFO s1[1];

    readBuff->ReadStruct( s0, sizeof( CCSTRM_FB_PAGE ) );
    ccSetIndexTag( chunkIndex[s0->myID], 0x1200 );
    for ( i = 0; i < s0->infoNum; i++ )
    {
        readBuff->ReadStruct( s1, sizeof( CCSTRM_FB_PAGE_INFO ) );
    }
}

/*
================
ccStream::Decode_FBRect
================
*/
void ccStream::Decode_FBRect()
{
    CCSTRM_FB_RECT s0[1];

    readBuff->ReadStruct( s0, sizeof( CCSTRM_FB_RECT ) );
    ccSetIndexTag( chunkIndex[s0->myID], 0x1100 );
}

// invented name: a blt group's chunk index: its section tag, and no chunk of its own
static inline void ccSetBltGrpIndex( ccChunkIndex &index )
{
    index.ccstag = 0x1000;
    index.chunk = 0;
}

/*
================
ccStream::Decode_BltGrp
================
*/
void ccStream::Decode_BltGrp()
{
    int i;
    CCSTRM_BLT_GRP s0[1];

    readBuff->ReadStruct( s0, sizeof( CCSTRM_BLT_GRP ) );
    ccSetBltGrpIndex( chunkIndex[s0->myID] );
    for ( i = 0; i < s0->texNum; i++ )
    {
        readBuff->ReadU32();
    }
}

// invented name: a box from its corners, with the centre between them
static inline void ccSetBbox( ccBbox &bbox, const float &minX, const float &minY, const float &minZ,
                              const float &maxX, const float &maxY, const float &maxZ )
{
    bbox.vertex[0][0] = minX;
    bbox.vertex[1][0] = maxX;
    bbox.vertex[0][1] = minY;
    bbox.vertex[1][1] = maxY;
    bbox.vertex[0][2] = minZ;
    bbox.vertex[1][2] = maxZ;
    bbox.vertex[1][3] = 1.0f;
    bbox.vertex[0][3] = 1.0f;
    bbox.center[0] = ( minX + maxX ) / 2.0f;
    bbox.center[1] = ( minY + maxY ) / 2.0f;
    bbox.center[2] = ( minZ + maxZ ) / 2.0f;
    bbox.center[3] = 1.0f;
}

/*
================
ccStream::Decode_Bbox
================
*/
void ccStream::Decode_Bbox()
{
    ccBboxChunk *chunk;
    CCSTRM_BBOX s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_BBOX ) );
    ccChunkIndex *index = GetIndex( s->myID );
    ccChunkIndex *modelIndex = GetIndex( s->modelID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccBboxChunk *)ccMalloc( sizeof( ccBboxChunk ) );
        index->chunk = chunk;
        index->ccstag = 0xc00;
        chunk->next = bboxChunkRoot;
        bboxChunkRoot = chunk;
        chunk->index = index;
        chunk->modelIndex = modelIndex;
        ccSetBbox( chunk->bbox, s->minX, s->minY, s->minZ, s->maxX, s->maxY, s->maxZ );
    }
}

// invented name: the words of the bone list part of a skinned mesh's transfer
static inline unsigned int ccBoneBlockSize( unsigned int num )
{
    return ( ( 3 * num + 1 ) >> 1 ) + 6 + 3 * num;
}

// invented name: the words of a rigid mesh's transfer of num vertices
static inline unsigned int ccVertexBlockSize( unsigned int num )
{
    return num == 0 ? 0 : ( num + 6 ) + ( ( num + 1 ) + ( 3 * num + 12 ) );
}

/*
================
ccStream::Decode_Mmat02
================
*/
#ifdef NON_MATCHING // 0014a600 Decode_Mmat02__8ccStreamFP12ccModelChunkP11ccMmatChunkUsR14ccVertexMinMum OPEN: 600 of 1188 words, size: four words short; register assignment and scheduling differ, and retail masks the ST word with an and before shifting where ours folds mask and shift into a shift pair
void ccStream::Decode_Mmat02( ccModelChunk *model, ccMmatChunk *mmat, unsigned short , ccVertexMinMum &vmm )
{
    unsigned int size;
    unsigned int *vd32;
    unsigned int *d32;

    mmat->dmaTagData = 0;
    mmat->vertexData = 0;
    mmat->normalData = 0;
    mmat->colorData = 0;
    mmat->stData = 0;
    mmat->offsetTbl = 0;
    mmat->boneData = 0;
    mmat->bone2Id = 0;
    if ( mmat->offsetNum )
    {
        // a skinned mesh: the bone offsets go out in groups that fit VU1's memory, then the normals,
        // the texture coordinates, a GIF tag and the microprogram call of each group
        struct S
        {
            ccBoneData ofs[128];
            short onumTbl[2048];
            short vnumTbl[2048];
            float v0[4];
            int vi0[4];
            unsigned int *data;
            unsigned int offsetNum;
            unsigned int transNum;
            unsigned int tvnum;
            unsigned int tonum;
            ccDma gtag;
            float sc;
            int calAdrs;
        };
        S *s;
        int k;
        int i;
        unsigned int ofsNum;
        unsigned short *d16;
        short ocnt;

        s = new S;
        s->sc = model->vertexScale / 256.0f;
        size = mmat->vertexNum + 13 + ( mmat->offsetNum + 1 + ccBoneBlockSize( mmat->offsetNum ) );
        size += ( ( 3 * mmat->offsetNum + 1 + 3 * mmat->vertexNum ) / 248 + 1 ) * 20;
        size = ( size * 11 / 10 + 3 ) & ~3;
        s->data = (unsigned int *)ccMalloc( size * 4 );
        mmat->csBoneData = s->data;
        mmat->csBoneSize = size >> 2;
        s->offsetNum = mmat->offsetNum;
        s->transNum = -1;
        s->tvnum = 0;
        s->tonum = 0;
        vd32 = s->data;
        ofsNum = 0;
        for ( k = 0; k < s->transNum; k++ )
        {
            static int transAdrs[3] = { 0x118, 0x210, 0x308 };

            for ( ;; )
            {
                if ( ofsNum == 0 )
                {
                    do
                    {
                        readBuff->ReadStruct( &s->ofs[s->tonum], sizeof( ccBoneData ) );
                        s->offsetNum--;
                        ofsNum++;
                    } while ( !s->ofs[s->tonum++].flag );
                }
                else
                {
                    for ( i = 0; i < ofsNum; i++ )
                    {
                        s->ofs[i] = s->ofs[s->tonum + i];
                    }
                    s->tvnum = 0;
                    s->tonum = ofsNum;
                }
                if ( 3 * s->tonum + 1 + 3 * s->tvnum >= 249 )
                {
                    s->tonum -= ofsNum;
                    break;
                }
                if ( s->offsetNum == 0 )
                {
                    s->tvnum++;
                    s->transNum = k + 1;
                    ofsNum = 0;
                    break;
                }
                s->tvnum++;
                ofsNum = 0;
            }
            s->vnumTbl[k] = s->tvnum;
            s->onumTbl[k] = s->tonum;
            d32 = vd32;
            vd32 += s->tvnum + 13 + ( s->tonum + 1 + ccBoneBlockSize( s->tonum ) );
            d32[0] = transAdrs[k % 3] | 0x03000000;
            d32[1] = 0x02000000;
            d32[2] = 0x01000103;
            d32[3] = 0x05000000;
            d32[4] = ( s->tonum << 16 ) | 0x6900c001;
            d16 = (unsigned short *)( d32 + 5 );
            ocnt = 0;
            for ( i = 0; i < s->tonum; i++ )
            {
                d16[0] = s->ofs[i].pow << 4;
                d16[1] = ( s->ofs[i].id << 2 ) + 20;
                if ( !s->ofs[i].flag )
                {
                    ocnt++;
                }
                else
                {
                    d16[-3 * ocnt + 2] = ocnt + 1;
                    ocnt = 0;
                }
                d16[2] = 1;
                d16 += 3;
            }
            if ( (unsigned int)d16 & 2 )
            {
                *d16++ = 0;
            }
            d32 = (unsigned int *)d16;
            *d32++ = ( s->tonum << 16 ) | 0x68008002;
            for ( i = 0; i < s->tonum; i++ )
            {
                if ( vmm.minx > s->ofs[i].x )
                {
                    vmm.minx = s->ofs[i].x;
                }
                else if ( vmm.maxx < s->ofs[i].x )
                {
                    vmm.maxx = s->ofs[i].x;
                }
                if ( vmm.miny > s->ofs[i].y )
                {
                    vmm.miny = s->ofs[i].y;
                }
                else if ( vmm.maxy < s->ofs[i].y )
                {
                    vmm.maxy = s->ofs[i].y;
                }
                if ( vmm.minz > s->ofs[i].z )
                {
                    vmm.minz = s->ofs[i].z;
                }
                else if ( vmm.maxz < s->ofs[i].z )
                {
                    vmm.maxz = s->ofs[i].z;
                }
                s->vi0[0] = s->ofs[i].x;
                s->vi0[1] = s->ofs[i].y;
                s->vi0[2] = s->ofs[i].z;
                sceVu0ITOF4Vector( s->v0, s->vi0 );
                sceVu0ScaleVector( s->v0, s->v0, s->sc );
                d32[0] = ( (unsigned int *)s->v0 )[0];
                d32[1] = ( (unsigned int *)s->v0 )[1];
                d32[2] = ( (unsigned int *)s->v0 )[2];
                d32 += 3;
            }
        }
        vd32 = s->data;
        for ( k = 0; k < s->transNum; k++ )
        {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ccBoneBlockSize( s->tonum );
            vd32 += s->tvnum + 13 + ( s->tonum + 1 + ccBoneBlockSize( s->tonum ) );
            *d32++ = ( s->tonum << 16 ) | 0x6e008003;
            for ( i = 0; i < s->tonum; i++ )
            {
                *d32++ = readBuff->ReadU32();
            }
        }
        vd32 = s->data;
        for ( k = 0; k < s->transNum; k++ )
        {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ccBoneBlockSize( s->tonum ) + ( s->tonum + 1 );
            vd32 += s->tvnum + 13 + ( s->tonum + 1 + ccBoneBlockSize( s->tonum ) );
            d32[0] = 0x01000404;
            d32[1] = 0x05000001;
            d32[2] = 0x20000000;
            d32[3] = 0x50505050;
            d32[4] = ( s->tvnum << 16 ) | ( ( 3 * s->tonum + 1 ) | 0xc000 ) | 0x75000000;
            d32 += 5;
            for ( i = 0; i < s->tvnum; i++ )
            {
                *d32++ = ( readBuff->ReadU32() & 0x0fffffff ) * 16;
            }
        }
        vd32 = s->data;
        for ( k = 0; k < s->transNum; k++ )
        {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ccBoneBlockSize( s->tonum ) + ( s->tonum + 1 ) + ( s->tvnum + 5 );
            vd32 += s->tvnum + 13 + ( s->tonum + 1 + ccBoneBlockSize( s->tonum ) );
            *d32++ = 0x05000000;
            *d32++ = 0x6c01c000;
            s->gtag.ul64[0] = s->tvnum | 0x3000000000008000;
            s->gtag.ul64[1] = 0x512;
            *d32++ = s->gtag.ul32[0];
            *d32++ = s->gtag.ul32[1];
            *d32++ = s->gtag.ul32[2];
            *d32++ = 3 * s->tonum + 1;
        }
        vd32 = s->data;
        s->calAdrs = (int)mc03b_DrawModel0 >> 3;
        for ( k = 0; k < s->transNum; k++ )
        {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ccBoneBlockSize( s->tonum ) + ( s->tonum + 1 ) + ( s->tvnum + 5 ) + 6;
            vd32 += s->tvnum + 13 + ( s->tonum + 1 + ccBoneBlockSize( s->tonum ) );
            d32[0] = 0x11000000;
            d32[1] = s->calAdrs | 0x14000000;
            s->calAdrs = (int)mc03b_DrawModel1 >> 3;
            d32 += 2;
        }
        while ( (unsigned int)d32 & 0xf )
        {
            *d32++ = 0;
        }
        mmat->csBoneSize = ( (char *)d32 - (char *)mmat->csBoneData ) >> 4;
        ccASSERT( size >> 2 >= mmat->csBoneSize );
        delete s;
    }
    else
    {
        // a rigid mesh: up to 82 vertices a transfer
        struct S
        {
            float v0[4];
            int vi0[4];
            ccDma gtag;
            unsigned int *data;
            ccsVertex vert;
            float sc;
            int vertexNum;
            int matrixAdrs;
            int calAdrs;
        };
        static int transAdrs[3] = { 0x118, 0x210, 0x308 };
        S s[1];
        int vcnt;
        int k;
        int i;
        int n;

        s->vertexNum = mmat->vertexNum;
        s->sc = model->vertexScale / 256.0f;
        size = 1 + s->vertexNum / 82 * ccVertexBlockSize( 82 );
        size += ccVertexBlockSize( s->vertexNum % 82 );
        size = ( size + 3 ) & ~3;
        s->data = (unsigned int *)ccMalloc( size * 4 );
        *(u_long128 *)&s->data[size - 4] = 0;
        mmat->csBoneData = s->data;
        mmat->csBoneSize = size >> 2;
        s->matrixAdrs = readBuff->ReadU32();
        s->matrixAdrs = ( s->matrixAdrs << 2 ) + 20;
        *s->data = 0x01000103;
        s->data++;
        vd32 = s->data;
        k = 0;
        for ( vcnt = s->vertexNum; vcnt > 0; vcnt -= n )
        {
            if ( vcnt >= 83 )
            {
                n = 82;
            }
            else
            {
                n = vcnt;
            }
            d32 = vd32;
            vd32 += ccVertexBlockSize( n );
            d32[0] = transAdrs[k % 3] | 0x03000000;
            d32[1] = 0x02000000;
            d32[2] = 0x05000000;
            d32[3] = 0x6c01c000;
            s->gtag.ul64[0] = n | 0x3000000000008000;
            s->gtag.ul64[1] = 0x512;
            d32[4] = s->gtag.ul32[0];
            d32[5] = s->gtag.ul32[1];
            d32[6] = s->gtag.ul32[2];
            d32[7] = s->matrixAdrs;
            k++;
        }
        vd32 = s->data;
        for ( vcnt = s->vertexNum; vcnt > 0; vcnt -= n )
        {
            if ( vcnt >= 83 )
            {
                n = 82;
            }
            else
            {
                n = vcnt;
            }
            d32 = vd32 + 8;
            vd32 += ccVertexBlockSize( n );
            d32[0] = 0x05000000;
            d32[1] = 0x20000000;
            d32[2] = 0x40404040;
            d32[3] = ( n << 16 ) | 0x7800c001;
            d32 += 4;
            for ( i = 0; i < n; i++ )
            {
                s->vi0[0] = readBuff->ReadS16();
                s->vi0[1] = readBuff->ReadS16();
                s->vi0[2] = readBuff->ReadS16();
                if ( vmm.minx > s->vi0[0] )
                {
                    vmm.minx = s->vi0[0];
                }
                else if ( vmm.maxx < s->vi0[0] )
                {
                    vmm.maxx = s->vi0[0];
                }
                if ( vmm.miny > s->vi0[1] )
                {
                    vmm.miny = s->vi0[1];
                }
                else if ( vmm.maxy < s->vi0[1] )
                {
                    vmm.maxy = s->vi0[1];
                }
                if ( vmm.minz > s->vi0[2] )
                {
                    vmm.minz = s->vi0[2];
                }
                else if ( vmm.maxz < s->vi0[2] )
                {
                    vmm.maxz = s->vi0[2];
                }
                sceVu0ITOF4Vector( s->v0, s->vi0 );
                sceVu0ScaleVector( s->v0, s->v0, s->sc );
                d32[0] = ( (unsigned int *)s->v0 )[0];
                d32[1] = ( (unsigned int *)s->v0 )[1];
                d32[2] = ( (unsigned int *)s->v0 )[2];
                d32 += 3;
            }
        }
        readBuff->ReadPadding( 4 );
        vd32 = s->data;
        for ( vcnt = s->vertexNum; vcnt > 0; vcnt -= n )
        {
            if ( vcnt >= 83 )
            {
                n = 82;
            }
            else
            {
                n = vcnt;
            }
            d32 = vd32 + 3 * n + 12;
            vd32 += ccVertexBlockSize( n );
            *d32++ = ( n << 16 ) | 0x6e008002;
            for ( i = 0; i < n; i++ )
            {
                *d32++ = readBuff->ReadU32();
            }
        }
        vd32 = s->data;
        for ( vcnt = s->vertexNum; vcnt > 0; vcnt -= n )
        {
            if ( vcnt >= 83 )
            {
                n = 82;
            }
            else
            {
                n = vcnt;
            }
            d32 = vd32 + 8 + ( 3 * n + 4 ) + ( n + 1 );
            vd32 += ccVertexBlockSize( n );
            d32[0] = 0x05000001;
            d32[1] = 0x20000000;
            d32[2] = 0x50505050;
            d32[3] = ( n << 16 ) | 0x7500c003;
            d32 += 4;
            for ( i = 0; i < n; i++ )
            {
                *d32++ = ( readBuff->ReadU32() & 0x0fffffff ) * 16;
            }
        }
        s->calAdrs = (int)mc03m_DrawModel0 >> 3;
        vd32 = s->data;
        for ( vcnt = s->vertexNum; vcnt > 0; vcnt -= n )
        {
            if ( vcnt >= 83 )
            {
                n = 82;
            }
            else
            {
                n = vcnt;
            }
            d32 = vd32 + 8 + ( 3 * n + 4 ) + ( n + 1 ) + ( n + 4 );
            vd32 += ccVertexBlockSize( n );
            d32[0] = 0x11000000;
            d32[1] = s->calAdrs | 0x14000000;
            s->calAdrs = (int)mc03m_DrawModel1 >> 3;
        }
    }
}
#endif

/*
================
ccStream::Decode_Mmat01
================
*/
void ccStream::Decode_Mmat01( ccModelChunk *, ccMmatChunk *mmat, unsigned short type, ccVertexMinMum &vmm )
{
    int i;
    unsigned int size;

    if ( type & 2 )
    {
        ccASSERT( 0 );
    }
    else
    {
        mmat->boneData = 0;
        mmat->offsetTbl = 0;
        mmat->bone2Id = 0;
    }
    mmat->stData = 0;
    if ( !( type & 0x400 ) )
    {
        size = ccModelDmaST_GetUseSize( mmat->vertexNum );
        mmat->stData = (ccModelDmaST *)ccMemalign( 128, size );
        ccClearLastQword( mmat->stData, size );
    }
    mmat->colorData = 0;
    if ( !( type & 0x200 ) )
    {
        size = ccModelDmaColor_GetUseSize( mmat->vertexNum );
        mmat->colorData = (ccModelDmaColor *)ccMemalign( 128, size );
        ccClearLastQword( mmat->colorData, size );
    }
    mmat->normalData = 0;
    if ( !( type & 0x40 ) )
    {
        size = ccModelDmaNormal_GetUseSize( mmat->vertexNum );
        mmat->normalData = (ccModelDmaNormal *)ccMemalign( 128, size );
        ccClearLastQword( mmat->normalData, size );
    }
    if ( type & 2 )
    {
        mmat->dmaTagSize = ccModelDmaTag_GetUseSize( mmat->vertexNum, type );
        mmat->dmaTagData = 0;
        mmat->vertexData = 0;
    }
    else
    {
        size = ccModelDmaVertex_GetUseSize( mmat->vertexNum );
        mmat->vertexData = (ccModelDmaVertex *)ccMemalign( 128, size );
        ccClearLastQword( mmat->vertexData, size );
        size = ccModelDmaTag_GetUseSize( mmat->vertexNum, type );
        mmat->dmaTagSize = size;
        mmat->dmaTagData = (_sceDmaTag *)ccMemalign( 128, size );
        ccModelDmaTag_SetTag( mmat->dmaTagData, mmat->vertexNum, type );
        ccModelDmaTag_SetVertex( mmat->dmaTagData, mmat->vertexNum, type, mmat->vertexData );
        ccModelDmaTag_SetNormal( mmat->dmaTagData, mmat->vertexNum, type, mmat->normalData );
        ccModelDmaTag_SetColor( mmat->dmaTagData, mmat->vertexNum, type, mmat->colorData );
        ccModelDmaTag_SetST( mmat->dmaTagData, mmat->vertexNum, type, mmat->stData );
        for ( i = 0; i < mmat->vertexNum; i++ )
        {
            mmat->vertexData[i].x = readBuff->ReadS16();
            mmat->vertexData[i].y = readBuff->ReadS16();
            mmat->vertexData[i].z = readBuff->ReadS16();
            if ( vmm.minx > mmat->vertexData[i].x )
            {
                vmm.minx = mmat->vertexData[i].x;
            }
            else if ( vmm.maxx < mmat->vertexData[i].x )
            {
                vmm.maxx = mmat->vertexData[i].x;
            }
            if ( vmm.miny > mmat->vertexData[i].y )
            {
                vmm.miny = mmat->vertexData[i].y;
            }
            else if ( vmm.maxy < mmat->vertexData[i].y )
            {
                vmm.maxy = mmat->vertexData[i].y;
            }
            if ( vmm.minz > mmat->vertexData[i].z )
            {
                vmm.minz = mmat->vertexData[i].z;
            }
            else if ( vmm.maxz < mmat->vertexData[i].z )
            {
                vmm.maxz = mmat->vertexData[i].z;
            }
        }
        readBuff->ReadPadding( 4 );
    }
    if ( !( type & 0x40 ) )
    {
        for ( i = 0; i < mmat->vertexNum; i++ )
        {
            ( (unsigned int *)mmat->normalData )[i] = readBuff->ReadU32();
        }
    }
    if ( !( type & 0x200 ) )
    {
        if ( !( type & 1 ) )
        {
            for ( i = 0; i < mmat->vertexNum; i++ )
            {
                ( (unsigned int *)mmat->colorData )[i] = readBuff->ReadU32();
            }
        }
        else
        {
            for ( i = 0; i < mmat->vertexNum; i++ )
            {
                readBuff->ReadU32();
            }
        }
    }
    if ( !( type & 0x400 ) )
    {
        for ( i = 0; i < mmat->vertexNum; i++ )
        {
            ( (unsigned int *)mmat->stData )[i] = readBuff->ReadU32();
        }
    }
}

/*
================
ccStream::Decode_Model
================
*/
void ccStream::Decode_Model()
{
    float vertexScale;
    unsigned short mtype;
    unsigned short flag;
    unsigned short mmatNum;
    short zoffs;
    ccModelChunk *chunk;
    ccMmatChunk *mmat;
    ccVertexMinMum vmm;
    ccChunkIndex *mmatIndex;
    int c;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    vertexScale = readBuff->ReadFloat();
    mtype = readBuff->ReadU16();
    mmatNum = readBuff->ReadU16();
    flag = readBuff->ReadU16();
    zoffs = readBuff->ReadS16();
    readBuff->ReadU8();
    readBuff->ReadPadding( 4 );
    if ( version < 0x100 )
    {
        mtype &= 0xff;
    }
    index->ccstag = 0x800;
    if ( mmatNum == 0 )
    {
        index->chunk = 0;
        return;
    }
    ccASSERT( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET );
    chunk = (ccModelChunk *)ccMalloc( sizeof( ccModelChunk ) + mmatNum * sizeof( ccMmatChunk ) );
    index->chunk = chunk;
    chunk->next = modelChunkRoot;
    modelChunkRoot = chunk;
    chunk->index = index;
    chunk->mmatNum = mmatNum;
    chunk->vertexScale = vertexScale;
    chunk->type = mtype;
    chunk->blendType = (signed char)flag & 3;
    chunk->zoffs = zoffs;
    chunk->hitIndex = 0;
    chunk->objIndexTbl = 0;
    chunk->objIndexNum = 0;
    vmm.minx = vmm.miny = vmm.minz = 0x10000;
    vmm.maxx = vmm.maxy = vmm.maxz = -0x10000;
    for ( mmat = chunk->mmat; mmat < &chunk->mmat[mmatNum]; mmat++ )
    {
        if ( chunk->type & 2 )
        {
            mmatIndex = GetIndex( readBuff->ReadU32() );
            mmat->materialIndex = GetIndex( readBuff->ReadU32() );
            mmat->vertexNum = readBuff->ReadU32();
            mmat->boneNum = readBuff->ReadU32();
            mmat->offsetNum = readBuff->ReadU32();
            mmat->csBoneData = 0;
            mmat->csBoneSize = 0;
        }
        else if ( chunk->type & 4 )
        {
            mmatIndex = 0;
            mmat->materialIndex = GetIndex( readBuff->ReadU32() );
            mmat->vertexNum = readBuff->ReadU32();
            mmat->offsetNum = readBuff->ReadU32();
            mmat->boneNum = 0;
        }
        else
        {
            mmat->boneNum = 0;
            mmat->offsetNum = 0;
            mmat->csBoneData = 0;
            mmat->csBoneSize = 0;
            if ( chunk->type & 8 )
            {
                mmatIndex = 0;
                mmat->materialIndex = GetIndex( 0 );
                mmat->vertexNum = 0;
            }
            else
            {
                mmatIndex = GetIndex( readBuff->ReadU32() );
                mmat->materialIndex = GetIndex( readBuff->ReadU32() );
                mmat->vertexNum = readBuff->ReadU32();
            }
        }
        if ( mmatIndex )
        {
            mmatIndex->ccstag = 0;
            mmatIndex->chunk = 0;
        }
        if ( mtype & 4 )
        {
            Decode_Mmat02( chunk, mmat, chunk->type, vmm );
        }
        else if ( chunk->type & 8 )
        {
            DecodeShadowModel( mmat, index, readBuff, vmm );
        }
        else
        {
            Decode_Mmat01( chunk, mmat, chunk->type, vmm );
        }
    }
    if ( mtype & 6 )
    {
        c = -( ( vmm.maxx - vmm.minx ) >> 1 );
        vmm.minx = ( vmm.minx << 1 ) + c;
        vmm.maxx = ( vmm.maxx << 1 ) + c;
        c = -( ( vmm.maxy - vmm.miny ) >> 1 );
        vmm.miny = ( vmm.miny << 1 ) + c;
        vmm.maxy = ( vmm.maxy << 1 ) + c;
        c = -( ( vmm.maxz - vmm.minz ) >> 1 );
        vmm.minz = ( vmm.minz << 1 ) + c;
        vmm.maxz = ( vmm.maxz << 1 ) + c;
    }
    ccBbox_SetBox( &chunk->bbox, &vmm, chunk->vertexScale );
}

/*
================
ccStream::Decode_Anime
================
*/
#ifdef NON_MATCHING // 0014c130 Decode_Anime__8ccStreamFv OPEN: 4 of 50 words, register: retail keeps data in a3 and the old list head in a2
void ccStream::Decode_Anime()
{
    unsigned int *data;
    unsigned int size;
    unsigned int frameMax;
    ccAnmChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    frameMax = readBuff->ReadU32();
    size = readBuff->ReadU32();
    chunk = (ccAnmChunk *)ccMalloc( sizeof( ccAnmChunk ) + size * 4 );
    data = (unsigned int *)( chunk + 1 );
    index->ccstag = 0x700;
    index->chunk = chunk;
    index->subst = 0;
    chunk->next = anmChunkRoot;
    anmChunkRoot = chunk;
    chunk->index = index;
    chunk->indexTbl = 0;
    chunk->indexNum = 0;
    chunk->parentTbl = 0;
    chunk->flag = 0;
    chunk->frameMax = frameMax;
    chunk->size = size;
    chunk->data = data;
    chunk->stream = this;
    chunk->ambient = 0x80000000;
    MakeAnimeIndex( chunk );
}
#endif

/*
================
ccStream::Decode_Clump
================
*/
void ccStream::Decode_Clump()
{
    ccClumpChunk *chunk;
    unsigned int objNum;
    int i;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    objNum = readBuff->ReadU16();
    readBuff->ReadPadding( 4 );
    chunk = (ccClumpChunk *)ccMalloc( sizeof( ccClumpChunk ) + objNum * 4 );
    chunk->index = index;
    chunk->parentTbl = 0;
    chunk->objNum = objNum;
    chunk->objIndexTbl = (ccChunkIndex **)( chunk + 1 );
    chunk->shadowCheckFlag = 1;
    for ( i = 0; i < objNum; i++ )
    {
        chunk->objIndexTbl[i] = GetIndex( readBuff->ReadU32() );
    }
    index->ccstag = 0x900;
    index->chunk = chunk;
    index->subst = 0;
    if ( chunk->objIndexTbl[0]->ccstag == 0xe00 )
    {
        chunk->index->chunk = 0;
        DelClumpChunk( chunk );
    }
    else
    {
        chunk->next = clumpChunkRoot;
        clumpChunkRoot = chunk;
    }
}

/*
================
ccStream::Decode_Particle
================
*/
void ccStream::Decode_Particle()
{
    ccPartChunk *chunk;
    CCSTRM_PARTICLE s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_PARTICLE ) );
    ccChunkIndex *index = GetIndex( s->myID );
    ccChunkIndex *parent = GetIndex( s->parentID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccPartChunk *)ccMalloc( sizeof( ccPartChunk ) );
        chunk->next = partChunkRoot;
        partChunkRoot = chunk;
        chunk->index = index;
        chunk->parentIndex = parent;
        index->chunk = chunk;
        index->ccstag = 0xd00;
    }
}

/*
================
ccStream::Decode_Shadow
================
*/
#ifdef NON_MATCHING // 0014c3e0 Decode_Shadow__8ccStreamFv OPEN: 44 of 60 words, control flow: retail branches over the alloc block from the chunk-present path; ours inverts the test
void ccStream::Decode_Shadow()
{
    ccShadowChunk *chunk;
    struct S
    {
        CCSTRM_SHADOW shd;
    };

    S s[1];

    readBuff->ReadStruct( &s->shd, sizeof( CCSTRM_SHADOW ) );
    ccChunkIndex *index = GetIndex( s->shd.myID );
    if ( s->shd.myID )
    {
        chunk = (ccShadowChunk *)index->chunk;
        if ( chunk == 0 || chunk == CC_CHUNK_UNSET )
        {
            chunk = (ccShadowChunk *)ccMalloc( sizeof( ccShadowChunk ) );
            chunk->index = index;
            index->ccstag = 0x1800;
            index->chunk = chunk;
            chunk->pri = 0;
        }
    }
    else
    {
        ccASSERT( layerChunkTbl );
        chunk = layerChunkTbl->defaultShadowChunk;
    }
    chunk->buffx = s->shd.buffx;
    chunk->buffy = s->shd.buffy;
    chunk->buffw = s->shd.buffw;
    chunk->buffh = s->shd.buffh;
    chunk->zbuffx = s->shd.zbuffx;
    chunk->zbuffy = s->shd.zbuffy;
    chunk->multi = s->shd.multi;
    chunk->shift = s->shd.shift;
    chunk->length = s->shd.length;
}
#endif

/*
================
ccLayerChunkTbl::~ccLayerChunkTbl
================
*/
ccLayerChunkTbl::~ccLayerChunkTbl()
{
    if ( defaultLayerChunk )
    {
        delete defaultLayerChunk;
    }
    if ( defaultShadowChunk )
    {
        delete defaultShadowChunk;
    }
}

/*
================
ccStream::Decode_Morpher
================
*/
void ccStream::Decode_Morpher()
{
    ccMorpherChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *model = GetIndexN( readBuff->ReadU32() );
    chunk = (ccMorpherChunk *)ccMalloc( sizeof( ccMorpherChunk ) );
    index->ccstag = 0x1900;
    index->chunk = chunk;
    chunk->index = index;
    chunk->modelIndex = model;
}

/*
================
ccStream::Decode_Layer
================
*/
void ccStream::Decode_Layer()
{
    unsigned short layerNum;
    StreamLayer *sltbl;
    unsigned int lnum;
    unsigned int dlnum;
    unsigned int snum;
    unsigned int dsnum;
    unsigned int i;
    int pri;
    ccLayerChunk *layerChunk;
    ccShadowChunk *shadowChunk;

    ccASSERT( !layerChunkTbl );
    layerNum = readBuff->ReadU16();
    readBuff->ReadPadding( 4 );
    sltbl = new StreamLayer[layerNum];
    lnum = 0;
    dlnum = 0;
    snum = 0;
    dsnum = 0;
    for ( i = 0; i < layerNum; i++ )
    {
        sltbl[i].layerType = readBuff->ReadU8();
        readBuff->ReadPadding( 4 );
        sltbl[i].layerIndex = GetIndexN( readBuff->ReadU32() );
        switch ( sltbl[i].layerType )
        {
        case 0:
            if ( !sltbl[i].layerIndex )
            {
                dlnum++;
            }
            lnum++;
            break;
        case 1:
            if ( !sltbl[i].layerIndex )
            {
                dsnum++;
            }
            snum++;
            break;
        }
    }
    ccLayerChunkTbl *tbl = new ccLayerChunkTbl( lnum + 1 - dlnum, snum + 1 - dsnum );
    pri = 0;
    if ( !dlnum )
    {
        tbl->defaultLayerChunk = new ccLayerChunk;
        tbl->defaultLayerChunk->pri = pri++;
    }
    if ( !dsnum )
    {
        tbl->defaultShadowChunk = new ccShadowChunk;
        tbl->defaultShadowChunk->pri = pri++;
    }
    for ( i = 0; i < layerNum; i++ )
    {
        switch ( sltbl[i].layerType )
        {
        case 0:
            if ( sltbl[i].layerIndex )
            {
                layerChunk = new ccLayerChunk;
                sltbl[i].layerIndex->ccstag = 0x1700;
                sltbl[i].layerIndex->chunk = layerChunk;
            }
            else
            {
                layerChunk = new ccLayerChunk;
                tbl->defaultLayerChunk = layerChunk;
            }
            layerChunk->pri = pri;
            break;
        case 1:
            if ( sltbl[i].layerIndex )
            {
                if ( sltbl[i].layerIndex->chunk != 0 && sltbl[i].layerIndex->chunk != CC_CHUNK_UNSET )
                {
                    shadowChunk = (ccShadowChunk *)sltbl[i].layerIndex->chunk;
                }
                else
                {
                    shadowChunk = new ccShadowChunk;
                    sltbl[i].layerIndex->ccstag = 0x1800;
                    sltbl[i].layerIndex->chunk = shadowChunk;
                }
            }
            else
            {
                shadowChunk = new ccShadowChunk;
                tbl->defaultShadowChunk = shadowChunk;
            }
            shadowChunk->pri = pri;
            break;
        }
        pri++;
    }
    layerChunkTbl = tbl;
    delete[] sltbl;
}

/*
================
ccStream::Decode_Obj2
================
*/
void ccStream::Decode_Obj2()
{
    unsigned int succession;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    succession = readBuff->ReadU32();
    ccChunkIndex *modifierIndex = GetIndexN( readBuff->ReadU32() );
    ccChunkIndex *layerIndex = GetIndexN( readBuff->ReadU32() );
    ccChunkIndex *slayerIndex = GetIndexN( readBuff->ReadU32() );
    if ( index->ccstag == 0x100 )
    {
        ccObjChunk *chunk = (ccObjChunk *)index->chunk;

        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
    }
    else if ( index->ccstag == 0xe00 )
    {
        ccEffChunk *chunk = (ccEffChunk *)index->chunk;

        chunk->succession = succession;
        chunk->layerIndex = layerIndex;
    }
    else if ( index->ccstag == 0xa00 )
    {
        ccExtObjChunk *chunk = (ccExtObjChunk *)index->chunk;

        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
    }
    else
    {
        ccObj2Chunk *chunk = new ccObj2Chunk;

        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
        index->ccstag = 0x2000;
        index->chunk = chunk;
    }
}

/*
================
ccStream::Decode_Obj
================
*/
void ccStream::Decode_Obj()
{
    ccChunkIndex *shadowIndex;
    unsigned int succession;
    ccChunkIndex *modifierIndex;
    ccChunkIndex *layerIndex;
    ccChunkIndex *slayerIndex;
    ccObj2Chunk *obj2chunk;
    ccObjChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *parentIndex = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *modelIndex = GetIndex( readBuff->ReadU32() );
    shadowIndex = 0;
    if ( version >= 0x96 )
    {
        shadowIndex = GetIndexN( readBuff->ReadU32() );
    }
    succession = 0;
    modifierIndex = 0;
    layerIndex = 0;
    slayerIndex = 0;
    if ( index->ccstag == 0x2000 )
    {
        obj2chunk = (ccObj2Chunk *)index->chunk;
        succession = obj2chunk->succession;
        modifierIndex = obj2chunk->modifierIndex;
        layerIndex = obj2chunk->layerIndex;
        slayerIndex = obj2chunk->slayerIndex;
        delete obj2chunk;
    }
    chunk = (ccObjChunk *)ccMalloc( sizeof( ccObjChunk ) );
    chunk->next = objChunkRoot;
    objChunkRoot = chunk;
    index->ccstag = 0x100;
    index->chunk = chunk;
    chunk->index = index;
    chunk->succession = succession;
    chunk->modifierIndex = modifierIndex;
    chunk->layerIndex = layerIndex;
    chunk->slayerIndex = slayerIndex;
    chunk->parentIndex = parentIndex;
    chunk->modelIndex = modelIndex;
    chunk->shadowIndex = shadowIndex;
}

/*
================
ccStream::Decode_ExtObj
================
*/
void ccStream::Decode_ExtObj()
{
    unsigned int succession;
    ccChunkIndex *modifierIndex;
    ccChunkIndex *layerIndex;
    ccChunkIndex *slayerIndex;
    ccObj2Chunk *obj2chunk;
    ccExtObjChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *parentIndex = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *objIndex = GetIndex( readBuff->ReadU32() );
    succession = 0;
    modifierIndex = 0;
    layerIndex = 0;
    slayerIndex = 0;
    if ( index->ccstag == 0x2000 )
    {
        obj2chunk = (ccObj2Chunk *)index->chunk;
        succession = obj2chunk->succession;
        modifierIndex = obj2chunk->modifierIndex;
        layerIndex = obj2chunk->layerIndex;
        slayerIndex = obj2chunk->slayerIndex;
        delete obj2chunk;
    }
    chunk = (ccExtObjChunk *)ccMalloc( sizeof( ccExtObjChunk ) );
    chunk->next = extObjChunkRoot;
    extObjChunkRoot = chunk;
    index->ccstag = 0xa00;
    index->chunk = chunk;
    index->name[0] = 'E';
    index->name[1] = 'X';
    index->name[2] = 'T';
    chunk->index = index;
    chunk->succession = succession;
    chunk->modifierIndex = modifierIndex;
    chunk->layerIndex = layerIndex;
    chunk->slayerIndex = slayerIndex;
    chunk->parentIndex = parentIndex;
    chunk->objIndex = objIndex;
}

/*
================
ccStream::Decode_Eff
================
*/
void ccStream::Decode_Eff()
{
    CCSTRM_EFF s[1];
    unsigned int succession;
    ccChunkIndex *layerIndex;
    ccObj2Chunk *obj2chunk;
    ccEffChunk *chunk;
    int i;

    readBuff->ReadStruct( s, sizeof( CCSTRM_EFF ) );
    ccChunkIndex *index = GetIndex( s->myID );
    ccChunkIndex *texIndex = GetIndex( s->texID );
    succession = 0;
    layerIndex = 0;
    if ( index->ccstag == 0x2000 )
    {
        obj2chunk = (ccObj2Chunk *)index->chunk;
        succession = obj2chunk->succession;
        layerIndex = obj2chunk->layerIndex;
        delete obj2chunk;
    }
    chunk = (ccEffChunk *)ccMalloc( sizeof( ccEffChunk ) + s->patNum * sizeof( ccEffUVPat ) );
    chunk->next = effChunkRoot;
    effChunkRoot = chunk;
    index->ccstag = 0xe00;
    index->chunk = chunk;
    chunk->index = index;
    chunk->succession = succession;
    chunk->layerIndex = layerIndex;
    chunk->texIndex = texIndex;
    chunk->flag = s->flag;
    chunk->zoffs = s->zoffs;
    chunk->patNum = s->patNum;
    chunk->x0 = s->x0;
    chunk->x1 = s->x1;
    chunk->y0 = s->y0;
    chunk->y1 = s->y1;
    chunk->wh = s->w + ( s->h << 16 );
    chunk->pat = (ccEffUVPat *)( chunk + 1 );
    for ( i = 0; i < s->patNum; i++ )
    {
        chunk->pat[i].u = readBuff->ReadU16();
        chunk->pat[i].v = readBuff->ReadU16();
        chunk->pat[i].transparency = readBuff->ReadU16();
        readBuff->ReadPadding( 4 );
    }
}

/*
================
ccStream::Decode_Hit
================
*/
void ccStream::Decode_Hit()
{
    CCSTRM_HIT s[1];
    H h[1];
    unsigned int vertexNum;
    ccHitChunk *chunk;
    HIT_MODEL *hitModel;
    HIT_OBJECT *hitObject;
    HIT_POLYGON *hitPolygon;
    int i;

    readBuff->ReadStruct( s, sizeof( CCSTRM_HIT ) );
    ccChunkIndex *index = GetIndex( s->myID );
    ccChunkIndex *modelIndex = GetIndex( s->parentID );
    if ( s->hmatNum )
    {
        chunk = (ccHitChunk *)ccMalloc( sizeof( ccHitChunk ) );
        chunk->next = hitChunkRoot;
        hitChunkRoot = chunk;
        chunk->index = index;
        chunk->modelIndex = modelIndex;
        index->ccstag = 0xb00;
        index->chunk = chunk;
        h->v[0][3] = 0.0f;
        h->v[1][3] = 0.0f;
        h->v[2][3] = 0.0f;
        h->xmin = h->ymin = h->zmin = 16777216.0f;
        h->xmax = h->ymax = h->zmax = -16777216.0f;
        s->totalVertexNum /= 3;
        hitModel = (HIT_MODEL *)ccMalloc( sizeof( HIT_MODEL ) + sizeof( HIT_OBJECT )
                                          + s->totalVertexNum * sizeof( HIT_POLYGON ) );
        hitObject = (HIT_OBJECT *)( hitModel + 1 );
        hitPolygon = (HIT_POLYGON *)( hitObject + 1 );
        for ( i = 0; i < s->hmatNum; i++ )
        {
            vertexNum = readBuff->ReadU32();
            h->color = readBuff->ReadU32();
            for ( int j = 0; j < vertexNum / 3; j++ )
            {
                h->v[0][0] = readBuff->ReadFloat();
                h->v[0][1] = readBuff->ReadFloat();
                h->v[0][2] = readBuff->ReadFloat();
                h->v[1][0] = readBuff->ReadFloat();
                h->v[1][1] = readBuff->ReadFloat();
                h->v[1][2] = readBuff->ReadFloat();
                h->v[2][0] = readBuff->ReadFloat();
                h->v[2][1] = readBuff->ReadFloat();
                h->v[2][2] = readBuff->ReadFloat();
                ccSetHitData( &hitPolygon[j], h->v, 3, h->color );
                if ( h->xmin > hitPolygon[j].xmin )
                {
                    h->xmin = hitPolygon[j].xmin;
                }
                if ( h->ymin > hitPolygon[j].ymin )
                {
                    h->ymin = hitPolygon[j].ymin;
                }
                if ( h->zmin > hitPolygon[j].zmin )
                {
                    h->zmin = hitPolygon[j].zmin;
                }
                if ( h->xmax < hitPolygon[j].xmax )
                {
                    h->xmax = hitPolygon[j].xmax;
                }
                if ( h->ymax < hitPolygon[j].ymax )
                {
                    h->ymax = hitPolygon[j].ymax;
                }
                if ( h->zmax < hitPolygon[j].zmax )
                {
                    h->zmax = hitPolygon[j].zmax;
                }
            }
            for ( int j = 0; j < vertexNum / 3; j++ )
            {
                h->v[0][0] = readBuff->ReadFloat();
                h->v[0][1] = readBuff->ReadFloat();
                h->v[0][2] = readBuff->ReadFloat();
                h->v[1][0] = readBuff->ReadFloat();
                h->v[1][1] = readBuff->ReadFloat();
                h->v[1][2] = readBuff->ReadFloat();
                h->v[2][0] = readBuff->ReadFloat();
                h->v[2][1] = readBuff->ReadFloat();
                h->v[2][2] = readBuff->ReadFloat();
            }
            hitPolygon += vertexNum / 3;
        }
        chunk->hitModel = hitModel;
        hitObject->xmin = h->xmin;
        hitObject->ymin = h->ymin;
        hitObject->zmin = h->zmin;
        hitObject->dummy = 0.0f;
        hitObject->xmax = h->xmax;
        hitObject->ymax = h->ymax;
        hitObject->zmax = h->zmax;
        hitObject->polygonNum = s->totalVertexNum;
        hitModel->xmin = h->xmin;
        hitModel->ymin = h->ymin;
        hitModel->zmin = h->zmin;
        hitModel->dummy = 0.0f;
        hitModel->xmax = h->xmax;
        hitModel->ymax = h->ymax;
        hitModel->zmax = h->zmax;
        hitModel->objectNum = 1;
    }
}

/*
================
ccStream::Decode_Material
================
*/
void ccStream::Decode_Material()
{
    ccMaterialChunk *chunk;
    unsigned short cropU;
    unsigned short cropV;
    float transparency;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *texIndex = GetIndex( readBuff->ReadU32() );
    transparency = readBuff->ReadFloat();
    cropU = readBuff->ReadU16();
    cropV = readBuff->ReadU16();
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccMaterialChunk *)ccMalloc( sizeof( ccMaterialChunk ) );
        chunk->next = materialChunkRoot;
        materialChunkRoot = chunk;
        chunk->index = index;
        chunk->texIndex = texIndex;
        chunk->transparency = transparency;
        chunk->cropU = cropU;
        chunk->cropV = cropV;
        index->ccstag = 0x200;
        index->chunk = chunk;
    }
}

/*
================
ccStream::Decode_Camera
================
*/
void ccStream::Decode_Camera()
{
    ccCamChunk *chunk;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    chunk = (ccCamChunk *)ccMalloc( sizeof( ccCamChunk ) );
    chunk->next = camChunkRoot;
    camChunkRoot = chunk;
    chunk->index = index;
    index->ccstag = 0x500;
    index->chunk = chunk;
}

/*
================
ccStream::Decode_Light
================
*/
void ccStream::Decode_Light()
{
    ccLightChunk *chunk;
    short type;

    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    type = readBuff->ReadS16();
    readBuff->ReadPadding( 4 );
    chunk = (ccLightChunk *)ccMalloc( sizeof( ccLightChunk ) );
    chunk->next = lightChunkRoot;
    lightChunkRoot = chunk;
    chunk->index = index;
    chunk->type = type;
    index->chunk = chunk;
    index->ccstag = 0x600;
}

/*
================
ccStream::Decode_DummyPos
================
*/
void ccStream::Decode_DummyPos()
{
    ccDummyPosChunk *chunk;
    CCSTRM_DUMMY_POS s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_DUMMY_POS ) );
    ccChunkIndex *index = GetIndex( s->myID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccDummyPosChunk *)ccMalloc( sizeof( ccDummyPosChunk ) );
        chunk->next = dummyPointChunkRoot;
        dummyPointChunkRoot = chunk;
        chunk->index = index;
        chunk->pos[0] = s->x;
        chunk->pos[1] = s->y;
        chunk->pos[2] = s->z;
        chunk->pos[3] = 1.0f;
        index->ccstag = 0x1300;
        index->chunk = chunk;
    }
}

/*
================
ccStream::Decode_DummyPosRot
================
*/
void ccStream::Decode_DummyPosRot()
{
    ccDummyPosRotChunk *chunk;
    CCSTRM_DUMMY_POSROT s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_DUMMY_POSROT ) );
    ccChunkIndex *index = GetIndex( s->myID );
    if ( index->chunk == 0 || index->chunk == CC_CHUNK_UNSET )
    {
        chunk = (ccDummyPosRotChunk *)ccMalloc( sizeof( ccDummyPosRotChunk ) );
        chunk->next = dummyPosRotChunkRoot;
        dummyPosRotChunkRoot = chunk;
        chunk->index = index;
        chunk->pos[0] = s->tx;
        chunk->pos[1] = s->ty;
        chunk->pos[2] = s->tz;
        chunk->pos[3] = 1.0f;
        chunk->rot[0] = 3.14159265f * s->rx / 180.0f;
        chunk->rot[1] = 3.14159265f * s->ry / 180.0f;
        chunk->rot[2] = 3.14159265f * s->rz / 180.0f;
        chunk->rot[3] = 0.0f;
        index->chunk = chunk;
        index->ccstag = 0x1400;
    }
}

// the CSM1 order of a 256-colour palette's entries
static unsigned char clut256Tbl[256] =
{
    0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23,
    8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 48, 49, 50, 51, 52, 53, 54, 55,
    40, 41, 42, 43, 44, 45, 46, 47, 56, 57, 58, 59, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71, 80, 81, 82, 83, 84, 85, 86, 87,
    72, 73, 74, 75, 76, 77, 78, 79, 88, 89, 90, 91, 92, 93, 94, 95,
    96, 97, 98, 99, 100, 101, 102, 103, 112, 113, 114, 115, 116, 117, 118, 119,
    104, 105, 106, 107, 108, 109, 110, 111, 120, 121, 122, 123, 124, 125, 126, 127,
    128, 129, 130, 131, 132, 133, 134, 135, 144, 145, 146, 147, 148, 149, 150, 151,
    136, 137, 138, 139, 140, 141, 142, 143, 152, 153, 154, 155, 156, 157, 158, 159,
    160, 161, 162, 163, 164, 165, 166, 167, 176, 177, 178, 179, 180, 181, 182, 183,
    168, 169, 170, 171, 172, 173, 174, 175, 184, 185, 186, 187, 188, 189, 190, 191,
    192, 193, 194, 195, 196, 197, 198, 199, 208, 209, 210, 211, 212, 213, 214, 215,
    200, 201, 202, 203, 204, 205, 206, 207, 216, 217, 218, 219, 220, 221, 222, 223,
    224, 225, 226, 227, 228, 229, 230, 231, 240, 241, 242, 243, 244, 245, 246, 247,
    232, 233, 234, 235, 236, 237, 238, 239, 248, 249, 250, 251, 252, 253, 254, 255,
};

// invented: ccClutChunk's inline constructor, written out (its place is libcc3d.h)
static inline ccClutChunk *ccNewClutChunk( ccChunkIndex *index, ccClutChunkDesc *desc )
{
    ccClutChunk *chunk = new ccClutChunk;

    if ( chunk )
    {
        chunk->Init( index, desc );
    }
    return chunk;
}

/*
================
ccStream::Decode_Clut
================
*/
void ccStream::Decode_Clut()
{
    unsigned int alpha;
    unsigned int d;
    int f;
    unsigned int i;
    ccChunkIndex *bltIndex;
    struct S
    {
        ccBltData *bltData;
        ccClutChunkDesc desc;
        unsigned short w;
        unsigned short h;
        unsigned int dataSize;
        unsigned int *dataAdrs;
    };

    S s[1];

    bltIndex = 0;
    s->desc.pos.x = s->desc.pos.y = 0;
    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    if ( version >= 0x92 )
    {
        bltIndex = GetIndex( readBuff->ReadU32() );
    }
    if ( version >= 0x90 )
    {
        s->desc.flag = readBuff->ReadU8();
        s->desc.cpsm = readBuff->ReadU8();
        readBuff->ReadU8();
        readBuff->ReadU8();
        s->desc.pos.x = readBuff->ReadU16();
        s->desc.pos.y = readBuff->ReadU16();
        s->dataSize = readBuff->ReadU32();
    }
    if ( s->dataSize > 16 )
    {
        s->desc.psm = 19;
        s->w = 16;
        s->h = 16;
    }
    else
    {
        s->desc.psm = 20;
        s->w = 8;
        s->h = 2;
    }
    f = 0;
    if ( ( s->desc.pos.x | s->desc.pos.y ) == 0 )
    {
        f = 1;
    }
    else if ( s->desc.pos.x < 768 )
    {
        f = 1;
    }
    if ( f )
    {
        s->desc.pos.x = 896;
        s->desc.pos.y = 992;
        s->desc.flag |= 1;
    }
    if ( index->chunk != 0 && index->chunk != CC_CHUNK_UNSET )
    {
        for ( i = 0; i < s->dataSize; i++ )
        {
            readBuff->ReadU32();
        }
    }
    else
    {
        ccClutChunk *chunk = ccNewClutChunk( index, &s->desc );

        chunk->next = clutChunkRoot;
        clutChunkRoot = chunk;
        index->chunk = chunk;
        index->ccstag = 0x400;
        alpha = 0;
        s->dataAdrs = chunk->bltData ? (unsigned int *)chunk->bltData->dataAdrs : 0;
        if ( s->desc.psm == 19 )
        {
            for ( i = 0; i < s->dataSize; i++ )
            {
                d = readBuff->ReadU32();
                s->dataAdrs[clut256Tbl[i]] = d;
                alpha |= d & 0xff000000;
            }
        }
        else
        {
            for ( i = 0; i < s->dataSize; i++ )
            {
                d = readBuff->ReadU32();
                s->dataAdrs[i] = d;
                alpha |= d & 0xff000000;
            }
        }
        s->desc.flag |= ( ( alpha & 0x7f000000 ) == 0 ) ? 0 : 4;
        if ( !( s->desc.flag & 1 ) )
        {
            chunk->bltData->LoadData();
            chunk->DelBltData();
        }
        chunk->flag = s->desc.flag;
        if ( bltIndex && bltIndex->name[0] )
        {
            chunk->AddBltGrp( bltIndex );
        }
    }
}

// invented name: sends a texture's images, every mipmap level
static inline void ccLoadTexData( ccTexChunk *chunk )
{
    int i;

    for ( i = 0; i <= chunk->mipmap; i++ )
    {
        chunk->bltData[i].LoadData();
    }
}

/*
================
ccStream::Decode_Texture
================
*/
void ccStream::Decode_Texture()
{
    ccChunkIndex *bltIndex;
    unsigned int i;
    unsigned short w;
    unsigned short h;
    unsigned int dataSize;
    unsigned int alpha;
    int j;
    unsigned int size;
    unsigned int *dp;
    int f;
    struct S
    {
        ccTexChunkDesc desc;
        ccBltData *bltData;
        u_long128 *dataAdrs;
        unsigned int dataSize;
        unsigned short w;
        unsigned short h;
    };

    S s[1];
    static short warnPos[4][2] = { { 896, 0 }, { 960, 0 }, { 960, 512 }, { 960, 768 } };

    bltIndex = 0;
    ccChunkIndex *index = GetIndex( readBuff->ReadU32() );
    ccChunkIndex *clutIndex = GetIndex( readBuff->ReadU32() );
    if ( version >= 0x92 )
    {
        bltIndex = GetIndex( readBuff->ReadU32() );
    }
    s->desc.flag = readBuff->ReadU8();
    s->desc.psm = readBuff->ReadU8();
    if ( version >= 0x90 )
    {
        s->desc.mipmap = readBuff->ReadU8();
        s->desc.aref = readBuff->ReadU8();
        s->desc.tw = readBuff->ReadU8();
        s->desc.th = readBuff->ReadU8();
        readBuff->ReadPadding( 4 );
    }
    w = 1 << s->desc.tw;
    h = 1 << s->desc.th;
    s->dataSize = 0;
    for ( i = 0; i <= s->desc.mipmap; i++ )
    {
        s->desc.pos[i].x = 0;
        s->desc.pos[i].y = 0;
        dataSize = ccGetTexTransSize( s->desc.psm, w, h ) * 4;
        s->dataSize += dataSize;
    }
    if ( index->chunk != 0 && index->chunk != CC_CHUNK_UNSET )
    {
        for ( i = 0; i < s->dataSize; i++ )
        {
            readBuff->ReadU32();
        }
    }
    else
    {
        ccTexChunk *chunk = new ccTexChunk( index, clutIndex, &s->desc );

        chunk->next = texChunkRoot;
        texChunkRoot = chunk;
        index->chunk = chunk;
        index->ccstag = 0x300;
        alpha = 0;
        for ( j = 0; j <= s->desc.mipmap; j++ )
        {
            dp = chunk->bltData ? (unsigned int *)chunk->bltData[j].dataAdrs : 0;
            s->desc.pos[j].x = readBuff->ReadU16();
            s->desc.pos[j].y = readBuff->ReadU16();
            for ( size = readBuff->ReadU32(); size; size-- )
            {
                alpha |= ( *dp++ = readBuff->ReadU32() ) >> 24;
            }
        }
        if ( !clutIndex && !( alpha & 0x7f ) )
        {
            s->desc.flag |= 4;
        }
        for ( i = 0; i <= s->desc.mipmap; i++ )
        {
            f = 0;
            if ( ( s->desc.pos[i].x | s->desc.pos[i].y ) == 0 )
            {
                f = 1;
            }
            else if ( s->desc.pos[i].x < 768 )
            {
                f = 1;
            }
            if ( f )
            {
                s->desc.pos[i].x = warnPos[i][0];
                s->desc.pos[i].y = warnPos[i][1];
                s->desc.flag |= 1;
                chunk->SetBuffAdrs( s->desc.pos );
            }
        }
        chunk->SetBuffAdrs( s->desc.pos );
        if ( !( s->desc.flag & 1 ) )
        {
            ccLoadTexData( chunk );
            chunk->DelBltData();
        }
        chunk->flag = s->desc.flag;
        if ( bltIndex && bltIndex->name[0] )
        {
            chunk->AddBltGrp( bltIndex );
        }
    }
}

// invented name: the PCM stream that is playing
static inline ccPcmSound *ccGetActivePcm()
{
    return ccPcmSound::active;
}

/*
================
ccStream::Decode_Pcm
================
*/
#ifdef NON_MATCHING // 0014ddb0 Decode_Pcm__8ccStreamFv OPEN: 5 of 72 words, schedule: retail has a nop before the adrs test and a shorter inner loop head
void ccStream::Decode_Pcm()
{
    unsigned int *adrs;
    int i;
    int j;
    struct S
    {
        CCSTRM_PCM setPcm;
    };

    S s;

    readBuff->ReadStruct( &s.setPcm, sizeof( CCSTRM_PCM ) );
    state |= 0x80;
    ccPcmSound *pcm = ccGetActivePcm();
    if ( pcm )
    {
        pcm->NextData();
        pcmTransStream = this;
    }
    for ( i = 0; i < s.setPcm.dataNum; i++ )
    {
        adrs = pcm ? (unsigned int *)pcm->GetWriteBlock() : 0;
        if ( adrs )
        {
            for ( j = 0; j < s.setPcm.dataSize; j++ )
            {
                *adrs++ = readBuff->ReadU32();
            }
            pcm->SetWriteBlock();
        }
        else
        {
            for ( j = 0; j < s.setPcm.dataSize; j++ )
            {
                readBuff->ReadU32();
            }
        }
    }
}
#endif

/*
================
ccStream::DecodeFrameSection
================
*/
void ccStream::DecodeFrameSection()
{
    int add;
    unsigned int decf;
    unsigned int nowf;

    noteRoot->DelAll();
    noteRoot = 0;
    if ( ctrl & 0x20 )
    {
        ctrl &= ~0x20;
        if ( frameOffsetTbl )
        {
            readBuff->SetReadPointer( (void *)frameOffsetTbl[0] );
            if ( frameSpd != 256 )
            {
                drawLayerList->SetTransparency( 0.0f );
            }
            frameNow = 1;
            DecodeFrameChunk( 0, 1, 0 );
        }
        return;
    }
    decf = frameNow;
    add = 0;
    nowf = decf;
    if ( ctrl & 4 )
    {
        ctrl &= ~4;
        goto step;
    }
    if ( ~ctrl & 1 )
    {
step:
        frameCnt += frameSpd;
        add = frameCnt >> 8;
        frameCnt = (char)frameCnt;
    }
    if ( add >= 0 )
    {
        decf += add;
        if ( decf > frameEnd )
        {
            ctrl |= 1;
            decf = frameEnd;
        }
        if ( decf != nowf )
        {
            if ( frameOffsetTbl )
            {
                for ( unsigned int i = decf; i > nowf; i-- )
                {
                    if ( frameOffsetTbl[i] )
                    {
                        readBuff->SetReadPointer( (void *)frameOffsetTbl[i] );
                        break;
                    }
                }
            }
            if ( frameSpd != 256 )
            {
                drawLayerList->SetTransparency( 0.0f );
            }
            frameNow = decf;
            decf = DecodeFrameChunk( nowf, decf, 0 );
            if ( decf == -1 )
            {
                state |= 4;
                state |= 0x10;
            }
            else if ( decf == -2 )
            {
                state |= 4;
                state |= 0x10;
                ResetScene();
            }
        }
    }
    else
    {
        if ( decf < 1 - add )
        {
            decf = 1;
            ctrl |= 1;
        }
        else
        {
            decf += add;
        }
        if ( decf < nowf )
        {
            if ( frameOffsetTbl )
            {
                for ( unsigned int i = decf; ; i-- )
                {
                    if ( frameOffsetTbl[i] )
                    {
                        readBuff->SetReadPointer( (void *)frameOffsetTbl[i] );
                        if ( frameSpd != 256 )
                        {
                            drawLayerList->SetTransparency( 0.0f );
                        }
                        frameNow = decf;
                        DecodeFrameChunk( i, decf, 0 );
                        break;
                    }
                }
            }
        }
    }
}

/*
================
ccStream::DecodeFrameChunk
================
*/
unsigned int ccStream::DecodeFrameChunk( unsigned int nowf, unsigned int decf, int over )
{
    int oberCheckSave;
    unsigned int dp;
    unsigned short fchunk;

    oberCheckSave = overCheck;
    overCheck = over;
    if ( readBuff )
    {
        readBuff->overCheck = over;
    }
    for ( ; nowf <= decf; )
    {
        dp = (unsigned int)readBuff->GetReadPointer();
        fchunk = readBuff->ReadU16();
        readBuff->ReadPadding( 4 );
        readBuff->ReadU32();
        switch ( fchunk )
        {
        case 0x1901:
            DecodeF_Morpher();
            break;
        case 0x201:
            DecodeF_Material();
            break;
        case 0x1801:
            DecodeF_Shadow();
            break;
        case 0x101:
            DecodeF_Obj();
            break;
        case 0x802:
            DecodeF_ModelVertex();
            break;
        case 0x803:
            DecodeF_ModelNormal();
            break;
        case 0x502:
            DecodeF_Camera();
            break;
        case 0x601:
            DecodeF_Ambient();
            break;
        case 0x602:
            DecodeF_DistantLight();
            break;
        case 0x604:
            DecodeF_DirectLight();
            break;
        case 0x606:
            DecodeF_SpotLight();
            break;
        case 0x608:
            DecodeF_OmniLight();
            break;
        case 0x108:
            DecodeF_Note( nowf );
            break;
        case 0xff01:
            nowf = DecodeF_Top();
            if ( frameOffsetTbl && nowf < frameMax )
            {
                frameOffsetTbl[nowf] = dp;
            }
            break;
        case 0x5:
            Decode_Frame();
            break;
        case 0x2201:
            DecodeF_Pcm();
            break;
        default:
            ccASSERT( 0 );
            break;
        }
    }
    overCheck = oberCheckSave;
    if ( readBuff )
    {
        readBuff->overCheck = oberCheckSave;
    }
    return nowf;
}

/*
================
ccStream::Decode_Frame
================
*/
void ccStream::Decode_Frame()
{
    frameEnd = readBuff->ReadU32() - 1;
}

/*
================
ccStream::DecodeF_Top
================
*/
unsigned int ccStream::DecodeF_Top()
{
    unsigned int frame = readBuff->ReadU32();

    return frame;
}

/*
================
ccStream::DecodeF_Pcm
================
*/
void ccStream::DecodeF_Pcm()
{
    struct S
    {
        CCSTRM_FSET_PCM fsetPcm;
    };

    S s;
    int i;
    int j;
    unsigned int *adrs;

    readBuff->ReadStruct( &s.fsetPcm, sizeof( CCSTRM_FSET_PCM ) );
    ccPcmSound *pcm = ccGetActivePcm();
    for ( i = 0; i < s.fsetPcm.dataNum; i++ )
    {
        adrs = 0;
        if ( !pcmTransStream || pcmTransStream == this )
        {
            if ( pcm )
            {
                adrs = (unsigned int *)pcm->GetWriteBlock();
            }
        }
        if ( adrs )
        {
            for ( j = 0; j < s.fsetPcm.dataSize; j++ )
            {
                *adrs++ = readBuff->ReadU32();
            }
            pcm->SetWriteBlock();
        }
        else
        {
            for ( j = 0; j < s.fsetPcm.dataSize; j++ )
            {
                readBuff->ReadU32();
            }
        }
    }
}

// invented names: the next value of a frame's record, which the stream leaves out when the record's flag bit
// is set (the value is then not used); a texture coordinate in 4096ths
static inline float ccReadAnmValue( ccStream *ccs, unsigned int flag, unsigned int omit )
{
    float value;

    if ( !( flag & omit ) )
    {
        value = ccs->readBuff->ReadFloat();
    }
    return value;
}

static inline unsigned short ccFixUV( float value )
{
    return (int)( 4096.0f * value );
}

/*
================
ccStream::DecodeF_Material
================
*/
#ifdef NON_MATCHING // 0014e5b0 DecodeF_Material__8ccStreamFv OPEN: 8 of 76 words, register: retail keeps myID in s1 and flag & 2 in s0, ours the reverse
void ccStream::DecodeF_Material()
{
    ccAnmModifyMat *mma;
    ccMaterial *material;
    unsigned int myID;
    unsigned int flag;
    int i;

    myID = readBuff->ReadU32();
    flag = readBuff->ReadU32();
    float u = ccReadAnmValue( this, flag, 2 );
    float v = ccReadAnmValue( this, flag, 2 );
    unsigned short su = ccFixUV( u );
    unsigned short sv = ccFixUV( v );
    mma = (ccAnmModifyMat *)GetAnmSubst( myID );
    if ( mma )
    {
        for ( i = 0; i < mma->substNum; i++ )
        {
            material = mma->substTbl[i];
            material->u = su - material->chunk->cropU;
            material->v = sv - material->chunk->cropV;
        }
    }
}
#endif

/*
================
ccStream::DecodeF_Morpher
================
*/
void ccStream::DecodeF_Morpher()
{
    struct S
    {
        CCSTRM_FSET_MORPHER f;
        CCSTRM_FSET_MORPHER_TBL t;
    };

    S s[1];
    int i;
    int tnum;
    ccMorpher *morpher;
    int num;
    ccModel *targetModel;

    readBuff->ReadStruct( &s->f, sizeof( CCSTRM_FSET_MORPHER ) );
    tnum = s->f.targetNum;
    morpher = (ccMorpher *)GetAnmSubst( s->f.myID );
    if ( morpher )
    {
        num = 0;
        for ( i = 0; i < tnum; i++ )
        {
            readBuff->ReadStruct( &s->t, sizeof( CCSTRM_FSET_MORPHER_TBL ) );
            targetModel = (ccModel *)GetAnmSubst( s->t.targetID );
            if ( targetModel )
            {
                morpher->SetTarget( targetModel, s->t.blendRate, num++ );
            }
        }
        morpher->SetTargetNum( num );
    }
    else
    {
        for ( i = 0; i < tnum; i++ )
        {
            readBuff->ReadStruct( &s->t, sizeof( CCSTRM_FSET_MORPHER_TBL ) );
        }
    }
}

/*
================
ccStream::DecodeF_Shadow
================
*/
void ccStream::DecodeF_Shadow()
{
    ccStreamShadow *shadow;
    struct S
    {
        CCSTRM_FSET_SHADOW f;
        sceVu0FMATRIX m;
        sceVu0FVECTOR rot;
        sceVu0FVECTOR vec;
        float tp;
    };

    S s[1];

    readBuff->ReadStruct( &s->f, sizeof( CCSTRM_FSET_SHADOW ) );
    shadow = (ccStreamShadow *)GetAnmSubst( s->f.myID );
    if ( !shadow )
    {
        shadow = defaultShadow;
    }
    if ( shadow )
    {
        s->rot[0] = 3.14159265f * s->f.rx / 180.0f;
        s->rot[1] = 3.14159265f * s->f.ry / 180.0f;
        s->rot[2] = 3.14159265f * s->f.rz / 180.0f;
        s->vec[0] = 0.0f;
        s->vec[2] = -1.0f;
        s->vec[1] = 0.0f;
        sceVu0UnitMatrix( s->m );
        sceVu0RotMatrix( s->m, s->m, s->rot );
        sceVu0ApplyMatrix( shadow->dirc, s->m, s->vec );
        shadow->alpha = s->f.transparency;
    }
}

// invented name: an effect object's transparency, for its place in the hierarchy and for its sprite
static inline void ccSetEffTransparency( ccEffObj *eff, float transparency )
{
    eff->SetTransparency( transparency );
    eff->eff.transparency = transparency;
}

/*
================
ccStream::DecodeF_Obj
================
*/
void ccStream::DecodeF_Obj()
{
    ccEffObj *eff;
    ccObj *obj;
    ccCoord *coord;
    S2 s2[1];
    CCSTRM_FSET_OBJ s[1];

    readBuff->ReadStruct( s, sizeof( CCSTRM_FSET_OBJ ) );
    coord = (ccCoord *)GetAnmSubst( s->myID );
    if ( coord )
    {
        s2->pos[0] = s->tx;
        s2->pos[1] = s->ty;
        s2->pos[2] = s->tz;
        s2->pos[3] = 1.0f;
        s2->rot[0] = 3.14159265f * s->rx / 180.0f;
        s2->rot[1] = 3.14159265f * s->ry / 180.0f;
        s2->rot[2] = 3.14159265f * s->rz / 180.0f;
        s2->rot[3] = 0.0f;
        s2->scale[0] = s->sx;
        s2->scale[1] = s->sy;
        s2->scale[2] = s->sz;
        s2->scale[3] = 1.0f;
        if ( s->transparency < 0.0f )
        {
            s->transparency = 0.0f;
        }
        else if ( s->transparency > 1.0f )
        {
            s->transparency = 1.0f;
        }
        switch ( coord->ccstag )
        {
        case 0x100:
            obj = (ccObj *)coord;
            if ( obj->partFlag & 1 )
            {
                if ( s2->pos[0] != 0.0f || s2->pos[1] != 0.0f || s2->pos[2] != 0.0f )
                {
                    obj->dispSW = ( s->dispSW & 1 ) | 2;
                }
                else
                {
                    obj->dispSW = s->dispSW & 1;
                }
            }
            else
            {
                obj->dispSW = ( s->dispSW & 1 ) | 2;
            }
            obj->SetMatrix_PosRotZYXScale( s2->pos, s2->rot, s2->scale );
            obj->SetTransparency( s->transparency );
            break;
        case 0xe00:
            eff = (ccEffObj *)coord;
            if ( ( eff->partFlag & 1 ) && !eff->CheckAnimate() )
            {
                if ( s2->pos[0] != 0.0f || s2->pos[1] != 0.0f || s2->pos[2] != 0.0f )
                {
                    eff->StartAnm();
                }
            }
            else if ( eff->localtp == 0.0f && s->transparency != 0.0f )
            {
                eff->StartAnm();
            }
            eff->Animate( 1 );
            eff->SetTransMatrix( s2->pos );
            ccSetEffTransparency( eff, s->transparency );
            eff->eff.rotate = s2->rot[2];
            eff->eff.scaleX = s2->scale[0];
            eff->eff.scaleY = s2->scale[1];
            break;
        case 0xd00:
            coord->SetMatrix_PosRotZYXScale( s2->pos, s2->rot, s2->scale );
            break;
        }
    }
}

/*
================
ccStream::DecodeF_Camera
================
*/
#ifdef NON_MATCHING // 0014ece0 DecodeF_Camera__8ccStreamFv OPEN: 5 of 132 words, schedule: retail stores cptr before it sets up the first vector copy
void ccStream::DecodeF_Camera()
{
    float pos[4];
    float rot[4];
    unsigned int flag;
    unsigned int myID;
    ccCam *cam;

    myID = readBuff->ReadU32();
    flag = readBuff->ReadU32();
    cam = (ccCam *)GetAnmSubst( myID );
    if ( cam )
    {
        if ( !( flag & 1 ) )
        {
            if ( !( flag & 2 ) )
            {
                pos[0] = readBuff->ReadFloat();
            }
            if ( !( flag & 4 ) )
            {
                pos[1] = readBuff->ReadFloat();
            }
            if ( !( flag & 8 ) )
            {
                pos[2] = readBuff->ReadFloat();
            }
            if ( !( flag & 0x10 ) )
            {
                rot[0] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
            }
            if ( !( flag & 0x20 ) )
            {
                rot[1] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
            }
            if ( !( flag & 0x40 ) )
            {
                rot[2] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
            }
            if ( !( flag & 0x80 ) )
            {
                rot[3] = readBuff->ReadFloat();
            }
            if ( !( flag & 0x100 ) )
            {
                cam->viewRange = readBuff->ReadFloat();
            }
            cam->SetMatrix_PosRotXYZ( pos, rot );
            cptr = cam;
            sceVu0CopyVector( camPos, pos );
            sceVu0CopyVector( camRot, rot );
        }
    }
    else
    {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}
#endif

/*
================
ccStream::DecodeF_Ambient
================
*/
void ccStream::DecodeF_Ambient()
{
    struct S
    {
        int ivec[4];
        float fvec[4];
        unsigned int rgb;
    };

    S s[1];

    s->rgb = readBuff->ReadU32();
    s->ivec[0] = s->rgb & 0xff;
    s->ivec[1] = ( s->rgb >> 8 ) & 0xff;
    s->ivec[2] = ( s->rgb >> 16 ) & 0xff;
    s->ivec[3] = 0;
    sceVu0ITOF0Vector( s->fvec, s->ivec );
    sceVu0MulVector( ambient, s->fvec, col255to1Vector );
}

/*
================
ccStream::DecodeF_DistantLight
================
*/
void ccStream::DecodeF_DistantLight()
{
    ccDistantLight *light;
    struct S
    {
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR rot;
        unsigned int color;
        float intensity;
    };

    S s[1];

    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = (ccDistantLight *)GetAnmSubst( s->myID );
    if ( light )
    {
        s->rot[0] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->rot[1] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->rot[2] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->color = readBuff->ReadU32();
        light->SetMatrix_RotZYX( s->rot );
        ccSetColor( light->color, s->color, 1.0f );
        if ( s->flag & 0x20 )
        {
            s->intensity = readBuff->ReadFloat();
            light->SetIntensity( s->intensity );
        }
    }
    else
    {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        if ( s->flag & 0x20 )
        {
            readBuff->ReadFloat();
        }
    }
}

// invented name: the fall-off of a direct light, with its square (as ccOmniLight::SetFarDownEnd)
static inline void ccSetDirectFallOff( ccDirectLight *light, float fallOff )
{
    light->fallOff = fallOff;
    light->fallOff2 = fallOff * fallOff;
}

/*
================
ccStream::DecodeF_DirectLight
================
*/
void ccStream::DecodeF_DirectLight()
{
    ccDirectLight *light;
    struct S
    {
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR trans;
        sceVu0FVECTOR rot;
        unsigned int color;
        float intensity;
        float farDownStart;
        float farDownEnd;
        float hotSpot;
        float fallOff;
    };

    S s[1];

    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = (ccDirectLight *)GetAnmSubst( s->myID );
    if ( light )
    {
        s->trans[0] = readBuff->ReadFloat();
        s->trans[1] = readBuff->ReadFloat();
        s->trans[2] = readBuff->ReadFloat();
        s->trans[3] = 1.0f;
        s->rot[0] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->rot[1] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->rot[2] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->color = readBuff->ReadU32();
        s->intensity = readBuff->ReadFloat();
        s->hotSpot = readBuff->ReadFloat();
        s->fallOff = readBuff->ReadFloat();
        s->farDownStart = readBuff->ReadFloat();
        s->farDownEnd = readBuff->ReadFloat();
        ccSetColor( light->color, s->color, 1.0f );
        light->intensity = s->intensity;
        light->SetMatrix_PosRotZYX( s->trans, s->rot );
        light->farDownStart = s->farDownStart;
        light->farDownEnd = s->farDownEnd;
        light->hotSpot = s->hotSpot;
        ccSetDirectFallOff( light, s->fallOff );
    }
    else
    {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}

// invented names: the angles of a spot light's cone, each with its tangent
static inline void ccSetSpotHotSpot( ccSpotLight *light, float hotSpot )
{
    light->hotSpot = hotSpot;
    light->hotSpotTan = tanf( hotSpot );
}

static inline void ccSetSpotFallOff( ccSpotLight *light, float fallOff )
{
    light->fallOff = fallOff;
    light->fallOffTan = tanf( fallOff );
}

/*
================
ccStream::DecodeF_SpotLight
================
*/
void ccStream::DecodeF_SpotLight()
{
    ccSpotLight *light;
    struct S
    {
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR trans;
        sceVu0FVECTOR rot;
        unsigned int color;
        float intensity;
        float farDownStart;
        float farDownEnd;
        float hotSpot;
        float fallOff;
    };

    S s[1];

    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = (ccSpotLight *)GetAnmSubst( s->myID );
    if ( light )
    {
        s->trans[0] = readBuff->ReadFloat();
        s->trans[1] = readBuff->ReadFloat();
        s->trans[2] = readBuff->ReadFloat();
        s->trans[3] = 1.0f;
        s->rot[0] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->rot[1] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->rot[2] = 3.14159265f * readBuff->ReadFloat() / 180.0f;
        s->color = readBuff->ReadU32();
        s->intensity = readBuff->ReadFloat();
        s->hotSpot = 3.14159265f * readBuff->ReadFloat() / 180.0f / 2.0f;
        s->fallOff = 3.14159265f * readBuff->ReadFloat() / 180.0f / 2.0f;
        s->farDownStart = readBuff->ReadFloat();
        s->farDownEnd = readBuff->ReadFloat();
        light->SetMatrix_PosRotZYX( s->trans, s->rot );
        ccSetColor( light->color, s->color, 1.0f );
        light->intensity = s->intensity;
        ccSetSpotHotSpot( light, s->hotSpot );
        ccSetSpotFallOff( light, s->fallOff );
        light->farDownStart = s->farDownStart;
        light->farDownEnd = s->farDownEnd;
    }
    else
    {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}

/*
================
ccStream::DecodeF_OmniLight
================
*/
void ccStream::DecodeF_OmniLight()
{
    ccOmniLight *light;
    struct S
    {
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR trans;
        unsigned int color;
        float intensity;
        float farDownStart;
        float farDownEnd;
    };

    S s[1];

    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = (ccOmniLight *)GetAnmSubst( s->myID );
    if ( light )
    {
        s->trans[0] = readBuff->ReadFloat();
        s->trans[1] = readBuff->ReadFloat();
        s->trans[2] = readBuff->ReadFloat();
        s->trans[3] = 1.0f;
        s->color = readBuff->ReadU32();
        s->intensity = readBuff->ReadFloat();
        s->farDownStart = readBuff->ReadFloat();
        s->farDownEnd = readBuff->ReadFloat();
        light->SetTransMatrix( s->trans );
        light->SetColor( s->color, 1.0f );
        light->intensity = s->intensity;
        light->farDownStart = s->farDownStart;
        light->SetFarDownEnd( s->farDownEnd );
    }
    else
    {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}

/*
================
ccStream::DecodeF_Note
================
*/
void ccStream::DecodeF_Note( unsigned int time )
{
    ccAnmNote *note;

    unsigned int id = readBuff->GetU32();
    unsigned int event = readBuff->GetU32();
    unsigned int param = readBuff->GetU32();
    note = new ccAnmNote;
    note->event = event;
    note->param = param;
    note->coord = (ccCoord *)GetAnmSubst( id );
    note->ccstag = GetAnmTag( id );
    note->time = time;
    if ( anm )
    {
        note->next = anm->noteRoot;
        anm->noteRoot = note;
    }
    else
    {
        note->next = noteRoot;
        noteRoot = note;
    }
}

/*
================
ccStream::DecodeF_ModelVertex
================
*/
void ccStream::DecodeF_ModelVertex()
{
    unsigned int myID;
    unsigned int mmatNum;
    unsigned int vertexNum;
    unsigned int i;
    unsigned int j;
    ccCoord *coord;
    ccModel *model;
    ccMmat *mmat;

    myID = readBuff->ReadU32();
    mmatNum = readBuff->ReadU32();
    coord = (ccCoord *)GetAnmSubst( myID );
    if ( coord )
    {
        switch ( coord->ccstag )
        {
        case 0x100:
            model = ( (ccObj *)coord )->model;
            if ( model )
            {
                for ( mmat = model->mmat; mmat < &model->mmat[model->mmatNum]; mmat++ )
                {
                    vertexNum = readBuff->ReadU32();
                    for ( j = 0; j < vertexNum; j++ )
                    {
                        mmat->vertexData[j].x = readBuff->ReadS16();
                        mmat->vertexData[j].y = readBuff->ReadS16();
                        mmat->vertexData[j].z = readBuff->ReadS16();
                    }
                    readBuff->ReadPadding( 4 );
                }
                goto done;
            }
            break;
        }
    }
    for ( i = 0; i < mmatNum; i++ )
    {
        vertexNum = readBuff->ReadU32();
        for ( j = 0; j < vertexNum; j++ )
        {
            readBuff->ReadS16();
            readBuff->ReadS16();
            readBuff->ReadS16();
        }
        readBuff->ReadPadding( 4 );
    }
done:
    return;
}

/*
================
ccStream::DecodeF_ModelNormal
================
*/
void ccStream::DecodeF_ModelNormal()
{
    unsigned int myID;
    unsigned int mmatNum;
    unsigned int vertexNum;
    unsigned int i;
    unsigned int j;
    ccCoord *coord;
    ccModel *model;
    ccMmat *mmat;

    myID = readBuff->ReadU32();
    mmatNum = readBuff->ReadU32();
    coord = (ccCoord *)GetAnmSubst( myID );
    if ( coord )
    {
        switch ( coord->ccstag )
        {
        case 0x100:
            model = ( (ccObj *)coord )->model;
            if ( model )
            {
                for ( mmat = model->mmat; mmat < &model->mmat[model->mmatNum]; mmat++ )
                {
                    vertexNum = readBuff->ReadU32();
                    for ( j = 0; j < vertexNum; j++ )
                    {
                        ( (int *)mmat->normalData )[j] = readBuff->ReadS32();
                    }
                }
                goto done;
            }
            break;
        }
    }
    for ( i = 0; i < mmatNum; i++ )
    {
        vertexNum = readBuff->ReadU32();
        for ( j = 0; j < vertexNum; j++ )
        {
            readBuff->ReadS32();
        }
    }
done:
    return;
}

/*
================
ccAnm::ccAnm
================
*/
ccAnm::ccAnm()
{
    lightGrp.begin = 0;
    lightGrp.end = 0;
    clumpListRoot = 0;
    frameSpd = 0x100;
    anmIndex = 0;
    anmChunk = 0;
    noteRoot = 0;
    cam = 0;
    modifyMat = 0;
    workRoot = 0;
    optFlag = 0;
    funcNoteProcess = funcDefaultNoteProcess;
}

// invented name: the PRIM register's blend bit of a model (libcc3d.cpp defines the same)
#define CC_MODEL_BLEND      0x20

// Copies of libcc3d.cpp's inline members: retail expands them here as well, so their bodies belong in
// libcc3d.h
inline void ccModel::SetHitMatrix( ccCoord *coord )
{
    if ( hit )
    {
        coord->SetLWMatrix();
        sceVu0CopyMatrix( hit->rm, coord->lwMatrix );
        sceVu0InversMatrix( hit->im, coord->lwMatrix );
    }
}

inline void ccModel::HitEnable( int type )
{
    if ( hit )
    {
        hit->HitEnable( 0 );
        hit->type = type;
    }
}

inline void ccModel::SetBlendType( int type )
{
    *(unsigned long *)&alpha = alphaBlendTbl[type];
    if ( type == 0 )
    {
        SetRenderState( S_ZWRITEENABLE, 1 );
        flag &= ~CC_MODEL_BLEND;
    }
    else
    {
        SetRenderState( S_ZWRITEENABLE, 0 );
        flag |= CC_MODEL_BLEND;
    }
}

// invented name: gives an object's hit model the object's matrix
static inline void ccSetObjHitMatrix( ccObj *obj )
{
    if ( obj->model )
    {
        obj->SetLWMatrix();
        obj->model->SetHitMatrix( obj );
    }
}

// invented name: sets the blend type of an object's model, if it has one
static inline void ccSetObjBlendType( ccObj *obj, int type )
{
    if ( obj->model )
    {
        obj->model->SetBlendType( type );
    }
}

// invented name: frees an animation's list of controller work areas
static inline void ccFreeWorkList( ccAnmCtrlWork *now )
{
    ccAnmCtrlWork *next;

    while ( now )
    {
        next = now->next;
        ccFree( now );
        now = next;
    }
}

/*
================
ccAnm::~ccAnm
================
*/
ccAnm::~ccAnm()
{
    ccAnmClumpList *next;
    ccAnmClumpList *now;

    if ( anmChunk )
    {
        HitDisable();
    }
    now = clumpListRoot;
    while ( now )
    {
        next = now->next;
        ccFree( now );
        now = next;
    }
    if ( workRoot )
    {
        ccFreeWorkList( workRoot );
        workRoot = 0;
    }
    if ( anmIndex )
    {
        DeleteAnmIndex();
    }
    if ( modifyMat )
    {
        ccFree( modifyMat );
    }
    if ( noteRoot )
    {
        noteRoot->DelAll();
        noteRoot = 0;
    }
}

/*
================
ccAnm::DeleteAnmIndex
================
*/
void ccAnm::DeleteAnmIndex()
{
    ccAnmIndex *l_anmIndex;
    unsigned int l_indexNum;
    unsigned int i;

    l_anmIndex = anmIndex;
    l_indexNum = anmChunk->indexNum;
    for ( i = 0; i < l_indexNum; i++ )
    {
        if ( l_anmIndex[i].flag & 1 )
        {
            switch ( anmIndex[i].ccstag )
            {
            case 0x100:
                delete (ccObj *)l_anmIndex[i].subst;
                break;
            case 0xd00:
                delete (ccPart *)l_anmIndex[i].subst;
                break;
            case 0xe00:
                delete (ccEffObj *)l_anmIndex[i].subst;
                break;
            case 0x500:
                if ( l_anmIndex[i].subst )
                {
                    ::operator delete( l_anmIndex[i].subst );
                }
                break;
            case 0x600:
                delete (ccLight *)l_anmIndex[i].subst;
                break;
            case 0x800:
                delete (ccModel *)l_anmIndex[i].subst;
                break;
            case 0x1900:
                delete (ccMorpher *)l_anmIndex[i].subst;
                break;
            }
        }
    }
    ccFree( anmIndex );
}

/*
================
ccAnm::ApplyClump
================
*/
void ccAnm::ApplyClump( ccClump *clump, ccStream * )
{
    ccAnmClumpList *cl;

    cl = (ccAnmClumpList *)ccMalloc( sizeof( ccAnmClumpList ) );
    cl->clump = clump;
    cl->next = clumpListRoot;
    clumpListRoot = cl;
}

/*
================
ccAnm::ResetAnmCtrlWork
================
*/
void ccAnm::ResetAnmCtrlWork( ccAnmCtrlWork *wp )
{
    char *work;

    work = (char *)( wp + 1 );
    switch ( wp->ctrl->ccstag )
    {
    case 0x102:
    {
        ccAnmObjCtrl *ctrl = (ccAnmObjCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Init( work, ctrl->trans, ctrl->flag.trans );
        ccAnmCtrlRot_Init( work, ctrl->rot, ctrl->flag.rot );
        ccAnmCtrlFVec3_Init( work, ctrl->scale, ctrl->flag.scale );
        ccAnmCtrlFloat_Init( work, ctrl->tp, ctrl->flag.tp );
        break;
    }
    case 0x202:
    {
        ccAnmMatCtrl *ctrl = (ccAnmMatCtrl *)wp->ctrl;
        ccAnmCtrlFloat_Init( work, ctrl->upos, ctrl->flag.upos );
        ccAnmCtrlFloat_Init( work, ctrl->vpos, ctrl->flag.vpos );
        break;
    }
    case 0x603:
    {
        ccAnmDistantLightCtrl *ctrl = (ccAnmDistantLightCtrl *)wp->ctrl;
        ccAnmCtrlRot_Init( work, ctrl->rot, ctrl->flag.rot );
        ccAnmCtrlColor_Init( work, ctrl->color, ctrl->flag.color );
        ccAnmCtrlFloat_Init( work, ctrl->intensity, ctrl->flag.intensity );
        break;
    }
    case 0x605:
    {
        ccAnmDirectLightCtrl *ctrl = (ccAnmDirectLightCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Init( work, ctrl->trans, ctrl->flag.trans );
        ccAnmCtrlRot_Init( work, ctrl->rot, ctrl->flag.rot );
        ccAnmCtrlColor_Init( work, ctrl->color, ctrl->flag.color );
        ccAnmCtrlFloat_Init( work, ctrl->intensity, ctrl->flag.intensity );
        ccAnmCtrlFloat_Init( work, ctrl->farDownStart, ctrl->flag.farDownStart );
        ccAnmCtrlFloat_Init( work, ctrl->farDownEnd, ctrl->flag.farDownEnd );
        ccAnmCtrlFloat_Init( work, ctrl->hotSpot, ctrl->flag.hotSpot );
        ccAnmCtrlFloat_Init( work, ctrl->fallOff, ctrl->flag.fallOff );
        break;
    }
    case 0x607:
    {
        ccAnmSpotLightCtrl *ctrl = (ccAnmSpotLightCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Init( work, ctrl->trans, ctrl->flag.trans );
        ccAnmCtrlRot_Init( work, ctrl->rot, ctrl->flag.rot );
        ccAnmCtrlColor_Init( work, ctrl->color, ctrl->flag.color );
        ccAnmCtrlFloat_Init( work, ctrl->intensity, ctrl->flag.intensity );
        ccAnmCtrlFloat_Init( work, ctrl->farDownStart, ctrl->flag.farDownStart );
        ccAnmCtrlFloat_Init( work, ctrl->farDownEnd, ctrl->flag.farDownEnd );
        ccAnmCtrlFloat_Init( work, ctrl->hotSpot, ctrl->flag.hotSpot );
        ccAnmCtrlFloat_Init( work, ctrl->fallOff, ctrl->flag.fallOff );
        break;
    }
    case 0x609:
    {
        ccAnmOmniLightCtrl *ctrl = (ccAnmOmniLightCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Init( work, ctrl->trans, ctrl->flag.trans );
        ccAnmCtrlColor_Init( work, ctrl->color, ctrl->flag.color );
        ccAnmCtrlFloat_Init( work, ctrl->intensity, ctrl->flag.intensity );
        ccAnmCtrlFloat_Init( work, ctrl->farDownStart, ctrl->flag.farDownStart );
        ccAnmCtrlFloat_Init( work, ctrl->farDownEnd, ctrl->flag.farDownEnd );
        break;
    }
    }
}

/*
================
ccAnm::InitAnmCtrlWork
================
*/
void ccAnm::InitAnmCtrlWork( ccAnmCtrl *c, ccAnmIndex *anmIndex )
{
    ccAnmCtrlWork *wp;
    unsigned int size;

    size = sizeof( ccAnmCtrlWork );
    switch ( c->ccstag )
    {
    case 0x102:
    {
        ccAnmObjCtrl *ctrl = (ccAnmObjCtrl *)c;
        size += ccAnmCtrlFVec3_GetSize( ctrl->flag.trans );
        size += ccAnmCtrlRot_GetSize( ctrl->flag.rot );
        size += ccAnmCtrlFVec3_GetSize( ctrl->flag.scale );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.tp );
        break;
    }
    case 0x202:
    {
        ccAnmMatCtrl *ctrl = (ccAnmMatCtrl *)c;
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.upos );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.vpos );
        break;
    }
    case 0x603:
    {
        ccAnmDistantLightCtrl *ctrl = (ccAnmDistantLightCtrl *)c;
        size += ccAnmCtrlRot_GetSize( ctrl->flag.rot );
        size += ccAnmCtrlColor_GetSize( ctrl->flag.color );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.intensity );
        break;
    }
    case 0x605:
    {
        ccAnmDirectLightCtrl *ctrl = (ccAnmDirectLightCtrl *)c;
        size += ccAnmCtrlFVec3_GetSize( ctrl->flag.trans );
        size += ccAnmCtrlRot_GetSize( ctrl->flag.rot );
        size += ccAnmCtrlColor_GetSize( ctrl->flag.color );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.intensity );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.farDownStart );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.farDownEnd );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.hotSpot );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.fallOff );
        break;
    }
    case 0x607:
    {
        ccAnmSpotLightCtrl *ctrl = (ccAnmSpotLightCtrl *)c;
        size += ccAnmCtrlFVec3_GetSize( ctrl->flag.trans );
        size += ccAnmCtrlRot_GetSize( ctrl->flag.rot );
        size += ccAnmCtrlColor_GetSize( ctrl->flag.color );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.intensity );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.farDownStart );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.farDownEnd );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.hotSpot );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.fallOff );
        break;
    }
    case 0x609:
    {
        ccAnmOmniLightCtrl *ctrl = (ccAnmOmniLightCtrl *)c;
        size += ccAnmCtrlFVec3_GetSize( ctrl->flag.trans );
        size += ccAnmCtrlColor_GetSize( ctrl->flag.color );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.intensity );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.farDownStart );
        size += ccAnmCtrlFloat_GetSize( ctrl->flag.farDownEnd );
        break;
    }
    }
    wp = (ccAnmCtrlWork *)ccMalloc( size );
    wp->next = workRoot;
    workRoot = wp;
    wp->ctrl = c;
    wp->anmIndex = anmIndex;
    ResetAnmCtrlWork( wp );
}

// invented name: places a material's texture, from its chunk's crop
static inline void ccSetMaterialUV( ccMaterial *material, int u, int v )
{
    material->u = u - material->chunk->cropU;
    material->v = v - material->chunk->cropV;
}

// the scratchpad work areas of SetAnmCtrlWork (its lights' is SLightWork)
struct S0
{   // size 0xe0
    sceVu0FVECTOR tr;
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m2;
    float tp;
};

struct S1
{   // size 0xc
    float uf;
    float vf;
    unsigned short u;
    unsigned short v;
};

/*
================
ccAnm::SetAnmCtrlWork
================
*/
void ccAnm::SetAnmCtrlWork( ccAnmCtrlWork *wp, int time )
{
    char *work;

    work = (char *)( wp + 1 );
    switch ( wp->ctrl->ccstag )
    {
    case 0x102:
    {
        ccPart *part;
        ccEffObj *eff;
        ccObj *obj;
        ccAnmObjCtrl *ctrl;
        S0 *s;

        s = (S0 *)ccSys->spadAdrs;
        ccSys->spadAdrs += ( sizeof( S0 ) + 15 ) & ~15;
        ctrl = (ccAnmObjCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Set( s->tr, work, time, ctrl->flag.trans );
        ccAnmCtrlRot_Set( s->m2, work, time, ctrl->flag.rot );
        ccAnmCtrlFVec3_Set( s->m1, work, time, ctrl->flag.scale );
        ccAnmCtrlFloat_Set( s->tp, work, time, ctrl->flag.tp, 1.0f );
        sceVu0MulMatrix( s->m0, s->m2, s->m1 );
        sceVu0TransMatrix( s->m0, s->m0, s->tr );
        switch ( wp->anmIndex->ccstag )
        {
        case 0x100:
            obj = (ccObj *)wp->anmIndex->subst;
            ccSetCoordMatrix( obj, s->m0 );
            obj->SetTransparency( s->tp );
            break;
        case 0xe00:
            eff = (ccEffObj *)wp->anmIndex->subst;
            if ( ( eff->partFlag & 1 ) && !eff->CheckAnimate() )
            {
                if ( 0.0f != s->tr[0] || 0.0f != s->tr[1] || 0.0f != s->tr[2] )
                {
                    eff->StartAnm();
                }
            }
            else
            {
                if ( 0.0f == eff->localtp && 0.0f != s->tp )
                {
                    eff->StartAnm();
                }
            }
            ccSetCoordMatrix( eff, s->m0 );
            ccSetEffTransparency( eff, s->tp );
            eff->eff.scaleX = s->m1[0][0];
            eff->eff.scaleY = s->m1[1][1];
            break;
        case 0xd00:
            part = (ccPart *)wp->anmIndex->subst;
            ccSetCoordMatrix( part, s->m0 );
            break;
        }
        ccSys->spadAdrs = (unsigned int)s;
        break;
    }
    case 0x202:
    {
        S1 *s;
        ccAnmMatCtrl *ctrl;
        ccAnmModifyMat *mma;
        ccMaterial *material;
        int i;

        s = (S1 *)ccSys->spadAdrs;
        ccSys->spadAdrs += ( sizeof( S1 ) + 15 ) & ~15;
        ctrl = (ccAnmMatCtrl *)wp->ctrl;
        ccAnmCtrlFloat_Set( s->uf, work, time, ctrl->flag.upos, 0.0f );
        ccAnmCtrlFloat_Set( s->vf, work, time, ctrl->flag.vpos, 0.0f );
        s->u = (int)( 4096.0f * s->uf );
        s->v = (int)( 4096.0f * s->vf );
        mma = (ccAnmModifyMat *)wp->anmIndex->subst;
        for ( i = 0; i < mma->substNum; i++ )
        {
            material = mma->substTbl[i];
            ccSetMaterialUV( material, s->u, s->v );
        }
        ccSys->spadAdrs = (unsigned int)s;
        break;
    }
    case 0x603:
    {
        ccDistantLight *light0;
        ccAnmDistantLightCtrl *ctrl0;
        SLightWork *s0;

        s0 = (SLightWork *)ccSys->spadAdrs;
        ccSys->spadAdrs += ( sizeof( SLightWork ) + 15 ) & ~15;
        light0 = (ccDistantLight *)wp->anmIndex->subst;
        ctrl0 = (ccAnmDistantLightCtrl *)wp->ctrl;
        ccAnmCtrlRot_Set( s0->rot, work, time, ctrl0->flag.rot );
        ccAnmCtrlColor_Set( s0->color, work, time, ctrl0->flag.color );
        ccAnmCtrlFloat_Set( s0->inten, work, time, ctrl0->flag.intensity, 1.0f );
        ccSetCoordMatrix( light0, s0->rot );
        sceVu0CopyVector( light0->color, s0->color );
        light0->intensity = s0->inten;
        ccSys->spadAdrs = (unsigned int)s0;
        break;
    }
    case 0x605:
    {
        ccDirectLight *light1;
        ccAnmDirectLightCtrl *ctrl1;
        SLightWork *s1;

        s1 = (SLightWork *)ccSys->spadAdrs;
        ccSys->spadAdrs += ( sizeof( SLightWork ) + 15 ) & ~15;
        light1 = (ccDirectLight *)wp->anmIndex->subst;
        ctrl1 = (ccAnmDirectLightCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Set( s1->trans, work, time, ctrl1->flag.trans );
        ccAnmCtrlRot_Set( s1->rot, work, time, ctrl1->flag.rot );
        ccAnmCtrlColor_Set( s1->color, work, time, ctrl1->flag.color );
        ccAnmCtrlFloat_Set( s1->inten, work, time, ctrl1->flag.intensity, 1.0f );
        ccAnmCtrlFloat_Set( s1->fards, work, time, ctrl1->flag.farDownStart, 0.0f );
        ccAnmCtrlFloat_Set( s1->farde, work, time, ctrl1->flag.farDownEnd, 0.0f );
        ccAnmCtrlFloat_Set( s1->hotsp, work, time, ctrl1->flag.hotSpot, 0.0f );
        ccAnmCtrlFloat_Set( s1->falof, work, time, ctrl1->flag.fallOff, 0.0f );
        sceVu0TransMatrix( s1->rot, s1->rot, s1->trans );
        ccSetCoordMatrix( light1, s1->rot );
        sceVu0CopyVector( light1->color, s1->color );
        light1->intensity = s1->inten;
        light1->farDownStart = s1->fards;
        light1->farDownEnd = s1->farde;
        light1->hotSpot = s1->hotsp;
        ccSetDirectFallOff( light1, s1->falof );
        ccSys->spadAdrs = (unsigned int)s1;
        break;
    }
    case 0x607:
    {
        ccSpotLight *light2;
        ccAnmSpotLightCtrl *ctrl2;
        SLightWork *s2;

        s2 = (SLightWork *)ccSys->spadAdrs;
        ccSys->spadAdrs += ( sizeof( SLightWork ) + 15 ) & ~15;
        light2 = (ccSpotLight *)wp->anmIndex->subst;
        ctrl2 = (ccAnmSpotLightCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Set( s2->trans, work, time, ctrl2->flag.trans );
        ccAnmCtrlRot_Set( s2->rot, work, time, ctrl2->flag.rot );
        ccAnmCtrlColor_Set( s2->color, work, time, ctrl2->flag.color );
        ccAnmCtrlFloat_Set( s2->inten, work, time, ctrl2->flag.intensity, 1.0f );
        ccAnmCtrlFloat_Set( s2->fards, work, time, ctrl2->flag.farDownStart, 0.0f );
        ccAnmCtrlFloat_Set( s2->farde, work, time, ctrl2->flag.farDownEnd, 0.0f );
        ccAnmCtrlFloat_Set( s2->hotsp, work, time, ctrl2->flag.hotSpot, 0.0f );
        ccAnmCtrlFloat_Set( s2->falof, work, time, ctrl2->flag.fallOff, 0.0f );
        sceVu0TransMatrix( s2->rot, s2->rot, s2->trans );
        ccSetCoordMatrix( light2, s2->rot );
        sceVu0CopyVector( light2->color, s2->color );
        light2->intensity = s2->inten;
        light2->farDownStart = s2->fards;
        light2->farDownEnd = s2->farde;
        ccSetSpotHotSpot( light2, 3.14159265f * s2->hotsp / 180.0f / 2.0f );
        ccSetSpotFallOff( light2, 3.14159265f * s2->falof / 180.0f / 2.0f );
        ccSys->spadAdrs = (unsigned int)s2;
        break;
    }
    case 0x609:
    {
        ccOmniLight *light3;
        ccAnmOmniLightCtrl *ctrl3;
        SLightWork *s3;

        s3 = (SLightWork *)ccSys->spadAdrs;
        ccSys->spadAdrs += ( sizeof( SLightWork ) + 15 ) & ~15;
        light3 = (ccOmniLight *)wp->anmIndex->subst;
        ctrl3 = (ccAnmOmniLightCtrl *)wp->ctrl;
        ccAnmCtrlFVec3_Set( s3->trans, work, time, ctrl3->flag.trans );
        ccAnmCtrlColor_Set( s3->color, work, time, ctrl3->flag.color );
        ccAnmCtrlFloat_Set( s3->inten, work, time, ctrl3->flag.intensity, 1.0f );
        ccAnmCtrlFloat_Set( s3->fards, work, time, ctrl3->flag.farDownStart, 0.0f );
        ccAnmCtrlFloat_Set( s3->farde, work, time, ctrl3->flag.farDownEnd, 0.0f );
        light3->SetTransMatrix( s3->trans );
        sceVu0CopyVector( light3->color, s3->color );
        light3->intensity = s3->inten;
        light3->farDownStart = s3->fards;
        light3->SetFarDownEnd( s3->farde );
        ccSys->spadAdrs = (unsigned int)s3;
        break;
    }
    }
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

// invented name: adds each of a model's materials to the modified materials of the animation
static inline void ccAddModelMaterials( ccAnm *anm, ccModel *model )
{
    unsigned int i;

    for ( i = 0; i < model->useMatNum; i++ )
    {
        ccAddModifyMaterial( anm->modifyMat, model->useMatTbl[i] );
    }
}

// invented name: as ccAddModelMaterials, for the model an object has now
static inline void ccAddObjMaterials( ccAnm *anm, ccObj *obj )
{
    unsigned int i;

    for ( i = 0; i < obj->model->useMatNum; i++ )
    {
        ccAddModifyMaterial( anm->modifyMat, obj->model->useMatTbl[i] );
    }
}

// invented names: ccPart's, ccMorpher's and ccCam's inline constructors, written out (their place is libcc3d.h)
static inline ccPart *ccNewPart( ccPartChunk *chunk )
{
    ccPart *part = new ccPart;

    if ( part )
    {
        part->Init( chunk );
    }
    return part;
}

static inline ccMorpher *ccNewMorpher()
{
    ccMorpher *morpher = new ccMorpher;

    if ( morpher )
    {
        morpher->type = 1;
        morpher->targetNum = 0;
    }
    return morpher;
}

static inline ccCam *ccNewCam( ccCamChunk *chunk )
{
    ccCam *cam = new ccCam;

    if ( cam )
    {
        cam->Init( chunk );
    }
    return cam;
}

// invented name: gives a skinned model the objects its bones follow, those the animation has
static inline void ccSetModelObjTbl( ccModel *model )
{
    ccModelChunk *chunk = (ccModelChunk *)model->index->chunk;
    int i;

    model->dupFlag |= 0x40;
    model->objNum = chunk->objIndexNum;
    model->objTbl = (ccCoord **)ccMalloc( model->objNum * sizeof( ccCoord * ) );
    for ( i = 0; i < model->objNum; i++ )
    {
        ccAnmIndex *anmIndex = chunk->objIndexTbl[i]->anmIndex;

        if ( anmIndex )
        {
            model->objTbl[i] = (ccCoord *)anmIndex->subst;
        }
        else
        {
            model->objTbl[i] = 0;
        }
    }
}

/*
================
ccAnm::SetAnm
================
*/
#ifdef NON_MATCHING // 00150f50 SetAnm__5ccAnmFP10ccAnmChunkUi OPEN: 339 of 838 words, size: needs the inline constructors of ccPart, ccMorpher and ccCam in libcc3d.h (with them 94 of 836, register assignment only)
void ccAnm::SetAnm( ccAnmChunk *l_anmChunk, unsigned int )
{
    static ccModel *modelTbl[64];
    unsigned int i;
    unsigned int j;
    ccAnmClumpList *cl;
    ccObj *obj;
    ccModel *model;
    ccChunkIndex *index;
    unsigned int l_indexNum;
    ccAnmIndexTbl *l_anmIndexTbl;
    ccChunkIndex **l_indexTbl;
    ccAnmIndex *l_anmIndex;
    ccCoord *coord;
    ccModel **modelTblP0;
    ccLight *light;
    ccModel **modelTblP1;
    ccModelChunk *modelChunk;

    if ( anmIndex )
    {
        DeleteAnmIndex();
    }
    if ( workRoot )
    {
        ccFreeWorkList( workRoot );
        workRoot = 0;
    }
    cam = 0;
    reader.SetDataAdrs( l_anmChunk->data );
    stream = l_anmChunk->stream;
    stream->readBuff = &reader;
    frameNow = 0;
    frameCnt = 0;
    anmChunk = l_anmChunk;
    l_indexNum = l_anmChunk->indexNum;
    l_anmIndexTbl = l_anmChunk->indexTbl;
    l_indexTbl = (ccChunkIndex **)ccMalloc( l_indexNum * sizeof( ccChunkIndex * ) );
    for ( i = 0; i < l_indexNum; i++ )
    {
        l_indexTbl[i] = ccGetExternalIndex( l_anmIndexTbl[i].index );
    }
    l_anmIndex = anmIndex = (ccAnmIndex *)ccMalloc( l_indexNum * sizeof( ccAnmIndex ) );
    for ( i = 0; i < l_indexNum; i++ )
    {
        l_anmIndex[i].subst = 0;
        l_anmIndex[i].flag = 1;
        l_anmIndex[i].ccstag = l_indexTbl[i]->ccstag;
        l_indexTbl[i]->anmIndex = &l_anmIndex[i];
        if ( l_anmIndexTbl[i].ctrl )
        {
            InitAnmCtrlWork( l_anmIndexTbl[i].ctrl, &l_anmIndex[i] );
        }
    }
    if ( modifyMat )
    {
        ccFree( modifyMat );
        modifyMat = 0;
    }
    if ( l_anmChunk->matNum )
    {
        modifyMat = ccNewModifyMatAll( l_anmChunk->matNum );
        for ( i = 0; i < l_indexNum; i++ )
        {
            index = l_anmIndexTbl[i].index;
            if ( index->ccstag == 0x200 )
            {
                modifyMat->modifyMatTbl[modifyMat->matNum++].name = &index->name;
            }
        }
    }
    for ( cl = clumpListRoot; cl; cl = cl->next )
    {
        for ( i = 0; i < cl->clump->objNum; i++ )
        {
            coord = cl->clump->objTbl[i];
            switch ( coord->ccstag )
            {
            case 0x100:
                obj = (ccObj *)coord;
                index = ccGetExternalIndex( obj->index );
                obj->modifier = 0;
                if ( index->anmIndex )
                {
                    index->anmIndex->subst = obj;
                    index->anmIndex->flag = 6;
                }
                model = obj->model;
                if ( model )
                {
                    if ( model->index->anmIndex )
                    {
                        model->index->anmIndex->subst = model;
                        model->index->anmIndex->flag = 0;
                    }
                    if ( modifyMat )
                    {
                        ccAddModelMaterials( this, model );
                    }
                }
                break;
            case 0xe00:
            case 0xd00:
                ccASSERT( 0 );
                break;
            }
        }
    }
    modelTblP0 = modelTbl;
    j = 0;
    for ( i = 0; i < l_indexNum; i++ )
    {
        if ( l_anmIndex[i].flag & 1 )
        {
            index = l_indexTbl[i];
            switch ( index->ccstag )
            {
            case 0x100:
                obj = new ccObj( (ccObjChunk *)index->chunk );
                obj->index = l_anmIndexTbl[i].index;
                l_anmIndex[i].subst = obj;
                l_anmIndex[i].flag |= 6;
                if ( obj->model )
                {
                    if ( obj->model->type & 6 )
                    {
                        *modelTblP0++ = obj->model;
                    }
                    if ( modifyMat )
                    {
                        ccAddObjMaterials( this, obj );
                    }
                }
                break;
            case 0xe00:
                l_anmIndex[i].subst = new ccEffObj( (ccEffChunk *)index->chunk );
                l_anmIndex[i].flag |= 6;
                break;
            case 0xd00:
                l_anmIndex[i].subst = ccNewPart( (ccPartChunk *)index->chunk );
                l_anmIndex[i].flag |= 2;
                break;
            case 0x800:
                l_anmIndex[i].subst = new ccModel( (ccModelChunk *)index->chunk );
                l_anmIndex[i].flag = 1;
                break;
            case 0x1900:
                l_anmIndex[i].subst = ccNewMorpher();
                l_anmIndex[i].flag = 1;
                break;
            case 0x500:
                cam = ccNewCam( (ccCamChunk *)index->chunk );
                l_anmIndex[i].subst = cam;
                break;
            case 0x600:
                light = ccCreateLight( (ccLightChunk *)index->chunk );
                light->parent = this;
                l_anmIndex[i].subst = light;
                if ( optFlag & 1 )
                {
                    ccDrawEnv::active->lightGrp.AddGrp( light );
                }
                else
                {
                    lightGrp.AddGrp( light );
                }
                break;
            case 0x200:
                l_anmIndex[i].subst = &modifyMat->modifyMatTbl[j];
                j++;
                break;
            }
        }
    }
    for ( modelTblP1 = modelTbl; modelTblP1 < modelTblP0; modelTblP1++ )
    {
        ccSetModelObjTbl( *modelTblP1 );
    }
    for ( i = 0; i < l_indexNum; i++ )
    {
        if ( l_anmIndex[i].flag & 2 )
        {
            if ( l_anmChunk->parentTbl[i] != -1 )
            {
                ( (ccCoord *)l_anmIndex[i].subst )->parent = (ccCoord *)l_anmIndex[l_anmChunk->parentTbl[i]].subst;
            }
            else
            {
                ( (ccCoord *)l_anmIndex[i].subst )->parent = this;
            }
        }
    }
    for ( i = 0; i < l_indexNum; i++ )
    {
        switch ( l_indexTbl[i]->ccstag )
        {
        case 0x100:
            index = l_anmIndexTbl[i].index;
            if ( index->ccstag == 0x100 )
            {
                ccObjChunk *chunk = (ccObjChunk *)index->chunk;

                if ( chunk && chunk->modifierIndex )
                {
                    ( (ccObj *)l_anmIndex[i].subst )->modifier = (ccModifier *)chunk->modifierIndex->anmIndex->subst;
                }
            }
            else
            {
                ccExtObjChunk *chunk = (ccExtObjChunk *)index->chunk;

                if ( chunk && chunk->modifierIndex )
                {
                    ( (ccObj *)l_anmIndex[i].subst )->modifier = (ccModifier *)chunk->modifierIndex->anmIndex->subst;
                }
            }
            break;
        }
    }
    for ( i = 0; i < l_indexNum; i++ )
    {
        l_indexTbl[i]->anmIndex = 0;
    }
    ccFree( l_indexTbl );
}
#endif

/*
================
ccAnm::SetAnm
================
*/
void ccAnm::SetAnm( ccStream *ccsc, char *name, unsigned int chgframe )
{
    SetAnm( (ccAnmChunk *)ccsc->GetChunk( name ), chgframe );
}

/*
================
ccAnm::SetLightEnv
================
*/
#ifdef NON_MATCHING // 00151cb0 SetLightEnv__5ccAnmF11ccAnmOption OPEN: 9 of 9 words, size: retail sign-extends the option through a byte before masking it in
void ccAnm::SetLightEnv( ccAnmOption opt )
{
    optFlag = ( optFlag & ~1 ) | ( opt & 1 );
}
#endif

/*
================
ccAnm::GetSubstAdrs
================
*/
void ccAnm::GetSubstAdrs( char const *name, ccSubstSearchResult *result )
{
    int i;
    ccSearchChunkName tmp;

    ccSetSearchChunkName( tmp, name );
    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        if ( ccMatchIndex( tmp, anmChunk->indexTbl[i].index ) )
        {
            result->SetTbl( anmIndex[i].subst, anmIndex[i].ccstag );
        }
    }
}

/*
================
ccAnm::GetSubstAdrsF
================
*/
void *ccAnm::GetSubstAdrsF( char const *name, bool f )
{
    int i;
    ccSearchChunkName tmp;

    ccSetSearchChunkName( tmp, name );
    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        if ( ccMatchIndex( tmp, anmChunk->indexTbl[i].index ) )
        {
            return anmIndex[i].subst;
        }
    }
    ccASSERT( f != 0 );
    return 0;
}

/*
================
ccAnm::HitEnable
================
*/
void ccAnm::HitEnable()
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x800:
            if ( ( (ccModel *)anmIndex[i].subst )->hit )
            {
                ( (ccModel *)anmIndex[i].subst )->hit->HitEnable( 0 );
            }
            break;
        case 0x100:
            if ( ( (ccObj *)anmIndex[i].subst )->model && ( (ccObj *)anmIndex[i].subst )->model->hit )
            {
                ( (ccObj *)anmIndex[i].subst )->model->hit->HitEnable( 0 );
            }
            break;
        }
    }
}

/*
================
ccAnm::HitEnable
================
*/
void ccAnm::HitEnable( int type )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x800:
            ( (ccModel *)anmIndex[i].subst )->HitEnable( type );
            break;
        case 0x100:
            if ( ( (ccObj *)anmIndex[i].subst )->model )
            {
                ( (ccObj *)anmIndex[i].subst )->model->HitEnable( type );
            }
            break;
        }
    }
}

/*
================
ccAnm::HitDisable
================
*/
void ccAnm::HitDisable()
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x800:
            if ( ( (ccModel *)anmIndex[i].subst )->hit )
            {
                ( (ccModel *)anmIndex[i].subst )->hit->HitDisable();
            }
            break;
        case 0x100:
            if ( ( (ccObj *)anmIndex[i].subst )->model && ( (ccObj *)anmIndex[i].subst )->model->hit )
            {
                ( (ccObj *)anmIndex[i].subst )->model->hit->HitDisable();
            }
            break;
        }
    }
}

/*
================
ccAnm::SetHitMatrix
================
*/
void ccAnm::SetHitMatrix()
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            ccSetObjHitMatrix( (ccObj *)anmIndex[i].subst );
            break;
        }
    }
}

/*
================
ccAnm::NoteProcess
================
*/
void ccAnm::NoteProcess()
{
    ccAnmNote *note;

    if ( funcNoteProcess )
    {
        for ( note = noteRoot; note; note = note->next )
        {
            funcNoteProcess( note );
        }
    }
}

/*
================
ccAnm::_AnimateForward
================
*/
#ifdef NON_MATCHING // 00152270 _AnimateForward__5ccAnmFUi OPEN: 60 of 98 words, register: the shifted frame is coalesced into a2 (retail keeps it in s1 and moves it), one move and one nop short
int ccAnm::_AnimateForward( unsigned int addframe )
{
    ccAnmCtrlWork *now;
    int flg;
    unsigned int fmax;
    unsigned int fdec;
    unsigned int fnow;

    noteRoot->DelAll();
    noteRoot = 0;
    fnow = frameNow;
    fmax = ( anmChunk->frameMax - 1 ) << 8;
    fdec = addframe + ( ( frameNow << 8 ) + frameCnt );
    flg = 0;
    if ( fdec > fmax )
    {
        flg = 1;
        addframe -= fdec - fmax;
        fdec = fmax;
    }
    if ( addframe )
    {
        for ( now = workRoot; now; now = now->next )
        {
            SetAnmCtrlWork( now, addframe );
        }
    }
    stream->readBuff = &reader;
    frameCnt = fdec & 0xff;
    fdec >>= 8;
    if ( fnow != fdec )
    {
        frameNow = fdec;
        stream->anm = this;
        stream->anmIndex = anmIndex;
        flg = 0;
        fnow = stream->DecodeFrameChunk( fnow, fdec, 0 );
        if ( fnow == -2 )
        {
            for ( now = workRoot; now; now = now->next )
            {
                ResetAnmCtrlWork( now );
            }
            reader.SetDataAdrs( anmChunk->data );
            frameNow = 0;
            frameCnt = 0;
        }
        else if ( fnow == -1 )
        {
            flg = 1;
        }
    }
    return flg;
}
#endif

/*
================
ccAnm::_AnimateFrame
================
*/
int ccAnm::_AnimateFrame( unsigned int frame )
{
    ccAnmCtrlWork *now;
    void (*funcSave)(ccAnmNote *);
    unsigned int f;
    unsigned int fn;

    if ( anmIndex == 0 )
    {
        return 0;
    }
    fn = ( frameNow << 8 ) + frameCnt;
    if ( frame == fn )
    {
        noteRoot->DelAll();
        noteRoot = 0;
        return 0;
    }
    if ( frame < fn )
    {
        for ( now = workRoot; now; now = now->next )
        {
            ResetAnmCtrlWork( now );
        }
        frameNow = 0;
        frameCnt = 0;
        fn = 0;
    }
    funcSave = funcNoteProcess;
    funcNoteProcess = 0;
    f = _AnimateForward( frame - fn );
    funcNoteProcess = funcSave;
    return f;
}

/*
================
ccAnm::Draw
================
*/
void ccAnm::Draw()
{
    int i;
    ccView *localView;
    unsigned int saveAmbient;
    ccView *saveView;

    if ( cam )
    {
        saveView = ccLayer::active->view;
        localView = (ccView *)ccMalloc( sizeof( ccView ) );
        *localView = *saveView;
        ccLayer::active->view = localView;
        ccLayer::active->view->SetView( *cam, 0 );
    }
    ccDrawEnv::active->localLightGrp = &lightGrp;
    if ( anmChunk->ambient != 0x80000000 )
    {
        saveAmbient = ccDrawEnv::active->GetAmbient();
        ccDrawEnv::active->SetAmbient( anmChunk->ambient );
    }
    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        if ( anmIndex[i].flag & 4 )
        {
            switch ( anmIndex[i].ccstag )
            {
            case 0x100:
                ( (ccObj *)anmIndex[i].subst )->Draw( localtp );
                break;
            case 0xe00:
                ( (ccEffObj *)anmIndex[i].subst )->DrawNoAnm();
                break;
            }
        }
    }
    if ( cam )
    {
        ccFree( localView );
        ccLayer::active->view = saveView;
    }
    if ( anmChunk->ambient != 0x80000000 )
    {
        ccDrawEnv::active->SetAmbient( saveAmbient );
    }
    ccDrawEnv::active->localLightGrp = 0;
}

/*
================
ccAnm::GetAmbient
================
*/
void ccAnm::GetAmbient( float *amb )
{
    amb[0] = (float)( anmChunk->ambient & 0xff ) / 255.0f;
    amb[1] = (float)( ( anmChunk->ambient >> 8 ) & 0xff ) / 255.0f;
    amb[2] = (float)( ( anmChunk->ambient >> 16 ) & 0xff ) / 255.0f;
}

/*
================
ccAnm::SetShadowSw
================
*/
void ccAnm::SetShadowSw( int sw )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            ( (ccObj *)anmIndex[i].subst )->shadowSW = sw;
            break;
        }
    }
}

// invented name: the fog switch of an effect object's sprite (its place is ccEffObj, libcc3d.h)
static inline void ccSetEffFog( ccEffObj *obj, int sw )
{
    obj->eff.SetFogSw( sw );
}

/*
================
ccAnm::SetFogSw
================
*/
void ccAnm::SetFogSw( int sw )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            ( (ccObj *)anmIndex[i].subst )->fogSW = sw;
            break;
        case 0xe00:
            ccSetEffFog( (ccEffObj *)anmIndex[i].subst, sw );
            break;
        }
    }
}

/*
================
ccAnm::SetRenderState
================
*/
void ccAnm::SetRenderState( CC_RENDER_STATE_TYPE state, int value )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            ( (ccObj *)anmIndex[i].subst )->SetRenderState( state, value );
            break;
        case 0xe00:
            ( (ccEffObj *)anmIndex[i].subst )->SetRenderState( state, value );
            break;
        }
    }
}

/*
================
ccAnm::SetBlendType
================
*/
void ccAnm::SetBlendType( unsigned char type )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            ccSetObjBlendType( (ccObj *)anmIndex[i].subst, type );
            break;
        case 0xe00:
            ( (ccEffObj *)anmIndex[i].subst )->eff.SetBlendType( type );
            break;
        }
    }
}

/*
================
ccAnm::ChangeClut
================
*/
void ccAnm::ChangeClut( ccClutChunk *clut1, ccClutChunk *clut2 )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            if ( ( (ccObj *)anmIndex[i].subst )->model )
            {
                ( (ccObj *)anmIndex[i].subst )->model->ChangeClut( clut1, clut2 );
            }
            break;
        case 0xe00:
            ( (ccEffObj *)anmIndex[i].subst )->ChangeClut( clut1, clut2 );
            break;
        }
    }
}

/*
================
ccAnm::SetUV
================
*/
void ccAnm::SetUV( int u, int v, ccMaterialChunk *check, int mask )
{
    int i;

    for ( i = 0; i < anmChunk->indexNum; i++ )
    {
        switch ( anmIndex[i].ccstag )
        {
        case 0x100:
            if ( ( (ccObj *)anmIndex[i].subst )->model )
            {
                ( (ccObj *)anmIndex[i].subst )->model->SetUV( u, v, check, mask );
            }
            break;
        }
    }
}


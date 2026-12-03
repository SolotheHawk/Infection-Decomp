// sysdl.cpp -- the draw-packet heap: DMA packet work handed out from free-tag lists

#include "system/sysdl.h"
#include "system/system.h"
#include "system/sysmemi.h"

/*
================
ccDrawPacket::Init
================
*/
void ccDrawPacket::Init( int size )
{
    ccDrawPacket *p;

    workTop = (ccDrawPacketTag *)ccMalloc( size );
    workTop->size = size;
    workTop->next = 0;
    workTop->grpRootPtr = 0;
    workEnd = (ccDrawPacketTag *)( (unsigned char *)workTop + size );
    searchTop = workTop;
    if ( root )
    {
        p = root;
        while ( p->next )
        {
            p = p->next;
        }
        next = 0;
        p->next = this;
    }
    else
    {
        next = root;
        root = this;
    }
}

/*
================
ccDrawPacket::FreeTag

invented name: no out-of-line copy survives
================
*/
inline void ccDrawPacket::FreeTag( ccDrawPacketTag *tag, unsigned int size )
{
    tag->size = size;
    tag->grpRootPtr = 0;
}

/*
================
ccDrawPacket::ReleaseCheckWork

invented name: no out-of-line copy survives; gives the unused rest of the check work back to its free tag
================
*/
inline void ccDrawPacket::ReleaseCheckWork( int size )
{
    checkTag->size -= size;
    FreeTag( (ccDrawPacketTag *)checkAdrs, size );
}

/*
================
ccDrawPacket::UnifyFreeWork

invented name: no out-of-line copy survives
================
*/
inline void ccDrawPacket::UnifyFreeWork()
{
    ccDrawPacketTag *tag;
    ccDrawPacketTag *ntag;
    ccDrawPacketTag **grpRootPtr;
    ccDrawPacketTag **nGrpRootPtr;

    tag = workTop;
    grpRootPtr = tag->grpRootPtr;
    ntag = (ccDrawPacketTag *)( (unsigned char *)tag + tag->size );
    while ( ntag != workEnd )
    {
        nGrpRootPtr = ntag->grpRootPtr;
        if ( ( (int)grpRootPtr | (int)nGrpRootPtr ) == 0 )
        {
            tag->size += ntag->size;
        }
        else
        {
            grpRootPtr = nGrpRootPtr;
            tag = ntag;
        }
        ntag = (ccDrawPacketTag *)( (unsigned char *)ntag + ntag->size );
    }
}

/*
================
ccDrawPacket::UnifyFreeWorkAll
================
*/
void ccDrawPacket::UnifyFreeWorkAll()
{
    ccDrawPacket *now;
    ccDrawPacketTag *ntag;
    int i;
    int delNum;

    delNum = delGrpNum;
    for ( i = 0; i < delNum; i++ )
    {
        for ( ntag = delGrpTbl[i]; ntag; ntag = ntag->next )
        {
            ntag->grpRootPtr = 0;
        }
    }
    delGrpNum = 0;
    if ( checkSize )
    {
        ReleaseCheckWork( checkSize + 16 );
        checkSize = 0;
        checkTag = 0;
    }
    for ( now = root; now; now = now->next )
    {
        now->UnifyFreeWork();
    }
}

/*
================
ccDrawPacket::GetFreeWork
================
*/
ccDrawPacketTag *ccDrawPacket::GetFreeWork( int size, ccDrawPacketTag * & )
{
    ccDrawPacketTag *ctag;
    ccDrawPacketTag *tag;
    ccDrawPacketTag *stag;

    stag = searchTop;
    ctag = checkTag;
    for ( tag = stag; tag != workEnd; tag = (ccDrawPacketTag *)( (unsigned char *)tag + tag->size ) )
    {
        if ( size < tag->size && !tag->grpRootPtr && tag != ctag )
        {
            goto found;
        }
    }
    for ( tag = workTop; tag != stag; tag = (ccDrawPacketTag *)( (unsigned char *)tag + tag->size ) )
    {
        if ( size < tag->size && !tag->grpRootPtr && tag != ctag )
        {
            goto found;
        }
    }
    return 0;

found:
    searchTop = (ccDrawPacketTag *)( (unsigned char *)tag + tag->size ) == workEnd
        ? (ccDrawPacketTag *)( (unsigned char *)tag + tag->size ) : workTop;
    return tag;
}

/*
================
ccDrawPacket::SearchFreeWork
================
*/
_sceDmaTag *ccDrawPacket::SearchFreeWork( int size, ccDrawPacketTag * &grpRoot, int csize1 )
{
    ccDrawPacket *now;
    ccDrawPacketTag *tag;
    unsigned char *cadrs1;
    unsigned char *cadrs2;
    int csize2;

    for ( now = root; now; now = now->next )
    {
        tag = now->GetFreeWork( size + 16, grpRoot );
        if ( tag )
        {
            tag->grpRootPtr = &grpRoot;
            tag->next = grpRoot;
            grpRoot = tag;
            cadrs1 = checkAdrs;
            cadrs2 = (unsigned char *)tag + ( size + 16 );
            csize2 = tag->size - ( size + 16 );
            csize1 += sizeof( ccDrawPacketTag );
            if ( csize2 < csize1 )
            {
                if ( csize2 > sizeof( ccDrawPacketTag ) * 2 )
                {
                    tag->size = size + 16;
                    FreeTag( (ccDrawPacketTag *)cadrs2, csize2 );
                }
            }
            else
            {
                checkAdrs = cadrs2;
                checkSize = csize2 - sizeof( ccDrawPacketTag );
                checkRoot = &grpRoot;
                checkTag = tag;
                if ( csize1 != sizeof( ccDrawPacketTag ) )
                {
                    FreeTag( (ccDrawPacketTag *)cadrs1, csize1 );
                }
            }
            return (_sceDmaTag *)( tag + 1 );
        }
    }
    return 0;
}

/*
================
ccDrawPacket::GetCheckWork

invented name: no out-of-line copy survives
================
*/
#ifdef NON_MATCHING // 00103eb0 (helper of GetWork)
inline void *ccDrawPacket::GetCheckWork( int size, ccDrawPacketTag * &grpRoot, int csize1 )
{
    ccDrawPacketTag *tag;
    unsigned char *adrs;
    unsigned int rest;

    if ( !csize1 || csize1 < size )
    {
        return SearchFreeWork( size, grpRoot, csize1 );
    }
    if ( checkRoot != &grpRoot )
    {
        size += sizeof( ccDrawPacketTag );
        csize1 += sizeof( ccDrawPacketTag );
        tag = (ccDrawPacketTag *)checkAdrs;
        checkTag->size = checkAdrs - (unsigned char *)checkTag;
        tag->size = csize1;
        rest = csize1 - size;
        tag->grpRootPtr = &grpRoot;
        tag->next = grpRoot;
        grpRoot = tag;
        if ( rest <= sizeof( ccDrawPacketTag ) * 2 )
        {
            checkSize = 0;
        }
        else
        {
            checkAdrs = (unsigned char *)tag + size;
            checkSize = rest - sizeof( ccDrawPacketTag );
            checkRoot = &grpRoot;
            checkTag = tag;
        }
        return tag + 1;
    }
    adrs = checkAdrs;
    checkSize = csize1 - size;
    checkAdrs += size;
    return adrs;
}
#endif

/*
================
ccDrawPacketCtrl::ccDrawPacketCtrl
================
*/
ccDrawPacketCtrl::ccDrawPacketCtrl()
{
    grp[0].grpRoot = 0;
    grp[0].dtag0 = 0;
    grp[0].dtag1 = 0;
    grp[1].grpRoot = 0;
    grp[1].dtag0 = 0;
    grp[1].dtag1 = 0;
    useGrp = &grp[0];
    drawGrp = &grp[1];
}

/*
================
ccDrawPacketCtrl::GetWork
================
*/
// open: retail computes (csize1 + 16) - (size + 16) unfolded and from registers; every spelling
// tried either reloads tag->size or folds it to csize1 - size
#ifdef NON_MATCHING // 00103eb0 GetWork__16ccDrawPacketCtrlFi OPEN: 23 of 47 words, order: retail loads checkAdrs and checkTag after the size arithmetic
void *ccDrawPacketCtrl::GetWork( int size )
{
    return ccDrawPacket::GetCheckWork( size, useGrp->grpRoot, ccDrawPacket::checkSize );
}
#endif


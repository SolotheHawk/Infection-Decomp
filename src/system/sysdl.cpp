// sysdl.cpp -- the draw-packet heap: DMA packet work handed out from free-tag lists

#include "system/sysdl.h"
#include "system/system.h"

/*
================
ccDrawPacket::Init
================
*/
// parked: retail calls _ccMalloc( 0, size, 0, 0 ) directly, so sysmem.h must declare _ccMalloc
// and make ccMalloc the inline wrapper that expands to that call; untested until then
#ifdef NON_MATCHING // 00103b10 Init__12ccDrawPacketFi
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
#endif

/*
================
ccDrawPacket::UnifyFreeWork

invented name: no out-of-line copy survives
================
*/
#ifdef NON_MATCHING // 00103bc0 (helper of UnifyFreeWorkAll)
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
        if ( !grpRootPtr && !nGrpRootPtr )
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
#endif

/*
================
ccDrawPacket::UnifyFreeWorkAll
================
*/
// open: retail keeps checkSize + 16 in a register across the checkTag store (this reloads it),
// and tests the two grpRootPtrs with one or (this branches twice)
#ifdef NON_MATCHING // 00103bc0 UnifyFreeWorkAll__12ccDrawPacketFv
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
        checkTag->size -= checkSize + 16;
        ((ccDrawPacketTag *)checkAdrs)->size = checkSize + 16;
        ((ccDrawPacketTag *)checkAdrs)->grpRootPtr = 0;
        checkSize = 0;
        checkTag = 0;
    }
    for ( now = root; now; now = now->next )
    {
        now->UnifyFreeWork();
    }
}
#endif

/*
================
ccDrawPacket::GetFreeWork
================
*/
// open: one word short; retail has a nop between the workTop load and the searchTop store
#ifdef NON_MATCHING // 00103cd0 GetFreeWork__12ccDrawPacketFiRP15ccDrawPacketTag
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
    if ( (ccDrawPacketTag *)( (unsigned char *)tag + tag->size ) == workEnd )
    {
        searchTop = (ccDrawPacketTag *)( (unsigned char *)tag + tag->size );
    }
    else
    {
        searchTop = workTop;
    }
    return tag;
}
#endif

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
                    ((ccDrawPacketTag *)cadrs2)->size = csize2;
                    ((ccDrawPacketTag *)cadrs2)->grpRootPtr = 0;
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
                    ((ccDrawPacketTag *)cadrs1)->size = csize1;
                    ((ccDrawPacketTag *)cadrs1)->grpRootPtr = 0;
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
#ifdef NON_MATCHING // 00103eb0 GetWork__16ccDrawPacketCtrlFi
void *ccDrawPacketCtrl::GetWork( int size )
{
    return ccDrawPacket::GetCheckWork( size, useGrp->grpRoot, ccDrawPacket::checkSize );
}
#endif


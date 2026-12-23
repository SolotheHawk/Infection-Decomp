// sysblt.cpp -- block transfer lists: texture and clut images loaded into GS local memory

#include "system/sysblt.h"
#include "system/system.h"
#include "system/syslayer.h"
#include "system/sysdl.h"
#include "system/sysframe.h"
#include "system/sysmemi.h"
#include "sdk/eekernel.h"

// GS pixel storage formats (the SDK's SCE_GS_PSM names)
enum
{
    SCE_GS_PSMCT16 = 2,
    SCE_GS_PSMCT16S = 10,
    SCE_GS_PSMT8 = 19,
    SCE_GS_PSMT4 = 20,
    SCE_GS_PSMT8H = 27,
    SCE_GS_PSMT4HL = 36,
    SCE_GS_PSMT4HH = 44,
    SCE_GS_PSMZ16 = 50,
    SCE_GS_PSMZ16S = 58
};

/*
================
ccBltData::~ccBltData
================
*/
// no out-of-line copy survives: the destructor is inline
inline ccBltData::~ccBltData()
{
    if ( dupFlag )
    {
        ccFree( dataAdrs );
    }
}

/*
================
ccGetBltBufW
================
*/
// invented name: the GS texture buffer width, in 64-pixel blocks, of a w-wide image
inline unsigned short ccGetBltBufW( unsigned char psm, unsigned short w )
{
    unsigned short tbw;

    switch ( psm )
    {
    default:
        tbw = ( w + 63 ) >> 6;
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT4:
        tbw = ( ( w + 127 ) >> 7 ) << 1;
        break;
    }
    return tbw;
}

/*
================
ccGetBltDataSize
================
*/
// invented name: the size, in quadwords, of a w by h image of format psm
inline unsigned int ccGetBltDataSize( unsigned char psm, unsigned short w, unsigned short h )
{
    unsigned int bits;

    switch ( psm )
    {
    default:
        bits = 32;
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        bits = 16;
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        bits = 8;
        break;
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        bits = 4;
        break;
    }
    return ( bits * ( w * h ) + 127 ) >> 7;
}

/*
================
ccBltData::Init
================
*/
void ccBltData::Init( unsigned char type, unsigned char psm, unsigned short w, unsigned short h )
{
    unsigned short tbw;

    tbw = ccGetBltBufW( psm, w );
    this->type = type;
    dataSize = ccGetBltDataSize( psm, w, h );
    buffSize = ccGetTexBuffSizeSub( psm, w, h );
    dataAdrs = (u_long128 *)ccMalloc( dataSize << 4 );
    flag = 0;
    dupFlag = 1;
    *(unsigned long *)&bitbltbuf = (unsigned long)tbw << 16 | (unsigned long)psm << 24
        | (unsigned long)tbw << 48 | (unsigned long)psm << 56;
    *(unsigned long *)&trxreg = (unsigned long)w | (unsigned long)h << 32;
}

/*
================
ccDrawPacketCtrl::AddPacketFront
================
*/
// as fade.cpp and libcc3d.cpp define it (sysdl.h)
inline void ccDrawPacketCtrl::AddPacketFront( _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    _sceDmaTag *tag;

    if ( useGrp->dtag0 )
    {
        tag = tailTag;
        if ( ( 1 << ( tailTag->id >> 4 ) ) & 0x39 )
        {
            tag = tailTag + ( tailTag->qwc + 1 );
        }
        tag->next = useGrp->dtag0;
        useGrp->dtag0 = headTag;
    }
    else
    {
        useGrp->dtag0 = headTag;
        useGrp->dtag1 = tailTag;
    }
}

/*
================
ccBltData::MakePacketLoadDataSub
================
*/
void ccBltData::MakePacketLoadDataSub( ccLayer *layer, int num, _sceDmaTag *tag )
{
    int i;

    for ( i = 0; i < num; i++ )
    {
        this[i].MakePacketLoadDataSub( layer, tag );
    }
}

#ifdef NON_MATCHING
// invented names: one image's transfer packet, and a tag list linked in behind another
static inline void ccSetLoadImageDL( ccLoadImageDL *dl, ccBltData *blt )
{
    *(u_long128 *)&dl->dmaTag0 = 0;
    dl->dmaTag0.qwc = 6;
    dl->dmaTag0.id = 0x10;
    dl->dmaTag0.p[0] = 0x13000000;
    dl->dmaTag0.p[1] = 0x51000006;
    *(u_long128 *)&dl->gifTag0 = 0;
    dl->gifTag0.NLOOP = 4;
    dl->gifTag0.EOP = 1;
    dl->gifTag0.NREG = 1;
    dl->gifTag0.REGS0 = 14;
    *(unsigned long *)&dl->bitbltbuf = *(unsigned long *)&blt->bitbltbuf & 0xffffffff00000000UL;
    dl->bitbltbufAdrs = 80;
    *(unsigned long *)&dl->trxpos = 0;
    dl->trxposAdrs = 81;
    *(unsigned long *)&dl->trxreg = *(unsigned long *)&blt->trxreg;
    dl->trxregAdrs = 82;
    *(unsigned long *)&dl->trxdir = 0;
    dl->trxdirAdrs = 83;
    *(u_long128 *)&dl->gifTag1 = 0;
    dl->gifTag1.NLOOP = blt->dataSize;
    dl->gifTag1.EOP = 1;
    dl->gifTag1.FLG = 2;
    *(u_long128 *)&dl->dmaTag1 = 0;
    dl->dmaTag1.qwc = blt->dataSize;
    dl->dmaTag1.next = (_sceDmaTag *)blt->dataAdrs;
    dl->dmaTag1.id = 0x30;
    dl->dmaTag1.p[1] = blt->dataSize | 0x51000000;
    *(u_long128 *)&dl->dmaTag2 = 0;
    dl->dmaTag2.id = 0x20;
}

static inline void ccLinkPacketAfter( _sceDmaTag *tag, _sceDmaTag *headTag, _sceDmaTag *tailTag )
{
    if ( ( 1 << ( tag->id >> 4 ) ) & 0x39 )
    {
        tag += tag->qwc + 1;
    }
    if ( ( 1 << ( tailTag->id >> 4 ) ) & 0x39 )
    {
        tailTag += tailTag->qwc + 1;
    }
    tailTag->next = tag->next;
    tag->next = headTag;
}

#endif

/*
================
ccBltData::MakePacketLoadDataSub
================
*/
#ifdef NON_MATCHING // 001041b0 MakePacketLoadDataSub__9ccBltDataFP7ccLayerP10_sceDmaTag OPEN: 28 of 201 words, size: AddPacketFront steps past the tail tag from dl where retail reads it through its own pointer
void ccBltData::MakePacketLoadDataSub( ccLayer *layer, _sceDmaTag *tag )
{
    ccLoadImageDL *dl;

    dl = (ccLoadImageDL *)ccDrawPacket::GetCheckWork( sizeof( ccLoadImageDL ),
                                                      layer->packetCtrl.useGrp->grpRoot,
                                                      ccDrawPacket::checkSize );
    if ( dl )
    {
        ccSetLoadImageDL( dl, this );
        if ( tag )
        {
            ccLinkPacketAfter( tag, &dl->dmaTag0, &dl->dmaTag2 );
        }
        else
        {
            layer->packetCtrl.AddPacketFront( &dl->dmaTag0, &dl->dmaTag2 );
        }
    }
}
#endif

/*
================
ccBltData::LoadData
================
*/
void ccBltData::LoadData()
{
    sceGsLoadImage gsLdImage;

    sceGsSetDefLoadImage( &gsLdImage, bitbltbuf.DBP, bitbltbuf.DBW, bitbltbuf.DPSM, 0, 0, trxreg.RRW,
        trxreg.RRH );
    FlushCache( 0 );
    sceGsExecLoadImage( &gsLdImage, dataAdrs );
    sceGsSyncPath( 0, 0 );
}

/*
================
ccBltData::SetDataAdrs
================
*/
void ccBltData::SetDataAdrs( u_long128 *dataAdrs )
{
    if ( dupFlag )
    {
        ccFree( this->dataAdrs );
    }
    dupFlag = 0;
    this->dataAdrs = dataAdrs;
}

/*
================
ccBltGrp::ccBltGrp
================
*/
ccBltGrp::ccBltGrp()
{
    infoRoot = 0;
    infoEnd = 0;
}

/*
================
ccBltGrp::~ccBltGrp
================
*/
ccBltGrp::~ccBltGrp()
{
    ccBltData *now;
    ccBltData *nxt;

    for ( now = infoRoot; now; now = nxt )
    {
        nxt = now->next;
        delete now;
    }
}

/*
================
ccBltGrp::SetBuffAdrs
================
*/
void ccBltGrp::SetBuffAdrs( short adrs )
{
    ccBltData *now;

    for ( now = infoRoot; now; now = now->next )
    {
        now->bitbltbuf.DBP = now->bitbltbuf.SBP = adrs;
        adrs += now->buffSize;
    }
}

/*
================
ccBltGrp::AddBltInfo
================
*/
void ccBltGrp::AddBltInfo( ccBltData *blt )
{
    if ( infoRoot == 0 )
    {
        infoRoot = blt;
    }
    else
    {
        infoEnd->next = blt;
    }
    infoEnd = blt;
    blt->next = 0;
}

/*
================
ccBltGrp::AddLoadImageDL
================
*/
#ifdef NON_MATCHING // 001046f0 AddLoadImageDL__8ccBltGrpFP7ccLayer OPEN: 33 of 187 words, size: as MakePacketLoadDataSub, in AddPacketFront's tail tag
void ccBltGrp::AddLoadImageDL( ccLayer *layer )
{
    ccLoadImageDL *dl;
    ccBltData *blt;

    FlushCache( 0 );
    for ( blt = infoRoot; blt; blt = blt->next )
    {
        dl = (ccLoadImageDL *)ccDrawPacket::GetCheckWork( sizeof( ccLoadImageDL ),
                                                          layer->packetCtrl.useGrp->grpRoot,
                                                          ccDrawPacket::checkSize );
        if ( dl )
        {
            ccSetLoadImageDL( dl, blt );
            layer->packetCtrl.AddPacketFront( &dl->dmaTag0, &dl->dmaTag2 );
        }
    }
}
#endif


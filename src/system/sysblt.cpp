// sysblt.cpp -- block transfer lists: texture and clut images loaded into GS local memory

#include "system/sysblt.h"
#include "system/system.h"
#include "system/sysframe.h"
#include "system/sysmemi.h"
#include "sdk/eekernel.h"

// stand-ins for declarations the SDK headers lack (shared headers belong to the orchestrator)
#ifdef NON_MATCHING
extern "C" {
void sceGsSetDefLoadImage( sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w,
    short h );
void sceGsExecLoadImage( sceGsLoadImage *lp, u_long128 *srcaddr );
void sceGsSyncPath( int mode, int timeout );
}
#endif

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
ccBltData::Init
================
*/
void ccBltData::Init( unsigned char type, unsigned char psm, unsigned short w, unsigned short h )
{
    unsigned short tbw;
    unsigned int bits;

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
    this->type = type;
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
    dataSize = ( bits * ( w * h ) + 127 ) >> 7;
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

/*
================
ccBltData::MakePacketLoadDataSub
================
*/
// open: allocates through the ccDrawPacket::GetCheckWork inline (body only in sysdl.cpp) and links the packet into the layer inline
#ifdef NON_MATCHING // 001041b0 MakePacketLoadDataSub__9ccBltDataFP7ccLayerP10_sceDmaTag
void ccBltData::MakePacketLoadDataSub( ccLayer *layer, _sceDmaTag *tag )
{
    ccLoadImageDL *dl;                       // v0
    // TODO
}
#endif

/*
================
ccBltData::LoadData
================
*/
#ifdef NON_MATCHING // 001044d0 LoadData__9ccBltDataFv MATCH-PENDING: sceGsSetDefLoadImage, sceGsExecLoadImage and sceGsSyncPath missing from the SDK headers (stand-in externs)
void ccBltData::LoadData()
{
    sceGsLoadImage gsLdImage;

    sceGsSetDefLoadImage( &gsLdImage, bitbltbuf.DBP, bitbltbuf.DBW, bitbltbuf.DPSM, 0, 0, trxreg.RRW,
        trxreg.RRH );
    FlushCache( 0 );
    sceGsExecLoadImage( &gsLdImage, dataAdrs );
    sceGsSyncPath( 0, 0 );
}
#endif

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
// open: same GetCheckWork inline and layer packet linking as MakePacketLoadDataSub
#ifdef NON_MATCHING // 001046f0 AddLoadImageDL__8ccBltGrpFP7ccLayer
void ccBltGrp::AddLoadImageDL( ccLayer *layer )
{
    ccLoadImageDL *dl;                       // v0
    ccBltData *blt;                          // s0
    // TODO
}
#endif


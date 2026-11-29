// gmcircle.cpp -- TODO: one-line purpose

#include "source/gmcircle.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/entctrl.h"
#include "source/evmng.h"
#include "source/gamectrl.h"
#include "source/dfcomplete.h"
#include "source/player.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/thread.h"


static void ccDestMagicCircle( ccEntryObj *obj );

/*
================
ccMcPart::fade
================
*/
void ccMcPart::fade()
{
    unsigned int a;
    unsigned int r;
    unsigned int g;
    unsigned int b;
    unsigned int lcol;

    lcol = eff->color;
    r = lcol & 0xff;
    g = ( lcol >> 8 ) & 0xff;
    b = ( lcol >> 16 ) & 0xff;
    a = ( lcol >> 24 ) & 0xff;
    if ( ( cnt & 3 ) == 0 )
    {
        if ( r )
        {
            r--;
        }
        if ( g )
        {
            g--;
        }
        if ( b )
        {
            b--;
        }
    }
    if ( a++ > 255 )
    {
        a = 255;
    }
    lcol = ( a << 24 ) | ( b << 16 ) | ( g << 8 ) | r;
    eff->color = lcol;
}

/*
================
ccMcPart::main
================
*/
#ifdef NON_MATCHING // 004548e0 main__8ccMcPartFv
void ccMcPart::main()
{
    short deg;                               // v0
    float lmat[4][4];                        // sp+64
    float lpos[4];                           // sp+48
    float lvec[4];                           // sp+32
    // TODO
}
#endif

/*
================
ccMagicCircle::setPart
================
*/
#ifdef NON_MATCHING // 00455510 setPart__13ccMagicCircleFiPA4_fi OPEN: inline sqc2 $vf0 vector clear (no C spelling, AGENTS wall); also actCnt is loaded before the stores (a hoisted temporary retail names nowhere)
// sceVu0ClearVector stands in for the inline clear, which the headers don't declare.
void sceVu0ClearVector( float *v );

void ccMagicCircle::setPart( int ptype, float (*lmat)[4], int num )
{
    int k;
    int j;
    int i;
    ccMcPart *pa;

    for ( j = 0; j < num; j++ )
    {
        for ( i = 0; i < 128; i++ )
        {
            k = partTop + i;
            if ( k >= 128 )
            {
                k -= 128;
            }
            pa = &mcpart[k];
            if ( pa->status == 0 )
            {
                pa->status = ptype;
                pa->anmFlag = 0;
                pa->radCnt = 0;
                pa->cnt = 0;
                pa->effAnmPat = 0;
                pa->transparency = 1.0f;
                sceVu0CopyMatrix( pa->mat, lmat );
                pa->mcActCnt = actCnt;
                sceVu0ClearVector( pa->eff->pos );
                pa->eff->rotate = 0;
                pa->eff->color = 0x808080;
                goto next;
            }
        }
        pa = &mcpart[partTop];
        pa->status = ptype;
        pa->anmFlag = 0;
        pa->radCnt = 0;
        pa->cnt = 0;
        pa->effAnmPat = 0;
        pa->transparency = 1.0f;
        sceVu0CopyMatrix( pa->mat, lmat );
        pa->mcActCnt = actCnt;
        sceVu0ClearVector( pa->eff->pos );
        pa->eff->rotate = 0;
        pa->eff->color = 0x808080;
        partTop++;
        if ( partTop >= 128 )
        {
            partTop -= 128;
        }
next:;
    }
}
#endif

/*
================
ccMagicCircle::createPart
================
*/
void ccMagicCircle::createPart()
{
    float lmat[4][4];

    sceVu0UnitMatrix( lmat );
    lmat[3][0] = pos[0];
    lmat[3][1] = pos[1];
    lmat[3][2] = pos[2];
    lmat[3][3] = pos[3];
    switch ( actNum )
    {
    case 0:
        setPart( 1, lmat, 3 );
        break;
    case 1:
        setPart( 2, lmat, ( actCnt >> 2 ) + 1 );
        break;
    case 2:
        setPart( 4, lmat, 8 );
        break;
    case 3:
        if ( actCnt < 16 )
        {
            setPart( 3, lmat, 2 );
        }
        break;
    }
}

/*
================
ccEntryGimCircle
================
*/
ccChar *ccEntryGimCircle( ccEntry *ent )
{
    ccMagicCircle *gw;

    gw = new ccMagicCircle( ent );
    return gw;
}

/*
================
ccDestMagicCircle
================
*/
#ifdef NON_MATCHING // 00455870 ccDestMagicCircle__FP10ccEntryObj OPEN: 1 word, addu operand order of the mcpart index (AGENTS.md, inline context)
static void ccDestMagicCircle( ccEntryObj *obj )
{
    ccMagicCircle *gw;
    int i;

    gw = (ccMagicCircle *)obj;
    if ( gw->partFlag )
    {
        for ( i = 0; i < 128; i++ )
        {
            delete gw->mcpart[i].eff;
        }
        gw->partFlag = 0;
    }
}
#endif

/*
================
ccMagicCircle::ccMagicCircle
================
*/
ccMagicCircle::ccMagicCircle( ccEntry *ent )
{
    float lposp[4];
    ccEntryParam *lep;
    ccMcPart *pa;

    pa = mcpart;
    do
    {
        pa->status = 0;
        pa++;
    } while ( pa < &mcpart[128] );
    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    ccTransPosW2P( lposp, lep->pos );
    sceVu0CopyVector( posP, lposp );
    sceVu0CopyVector( dirc, lep->dirc );
    actNum = 0;
    actCnt = 0;
    gimId = lep->id;
    SetBaseParam( ccGetGimmickParam( gimId ) );
    ccsc = ent->ccsc;
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_xmagcir0" ) );
    clump->SetFogSw( 0 );
    ccEntryChangeCLUT( ent, clump );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( "ANM_xmagcir1" ), 0 );
    partFlag = 0;
    destFunc = ccDestMagicCircle;
    deleteCmnd( 1 );
}

/*
================
ccMagicCircle::main
================
*/
#ifdef NON_MATCHING // 00455b60 main__13ccMagicCircleFv
unsigned char ccMagicCircle::main()
{
    // TODO
}
#endif


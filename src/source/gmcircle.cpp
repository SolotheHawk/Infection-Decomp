// gmcircle.cpp -- ccMagicCircle: the magic circle gimmick and its particle parts

#include "source/gmcircle.h"
#include "sdk/libvu0.h"
#include <math.h>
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
void ccMcPart::main()
{
    float lvec[4];
    float lpos[4];
    float lmat[4][4];
    short deg;

    ccTransPosFW2LW( eff->pos, eff->pos );
    switch ( status )
    {
    case 1:
        if ( cnt == 0 )
        {
            life = 120;
            eff->scaleX = eff->scaleY = 5.0f;
            sceVu0CopyMatrix( lmat, mat );
            lpos[0] = lmat[3][0];
            lpos[1] = lmat[3][1];
            lpos[2] = lmat[3][2];
            lpos[3] = 1.0f;
            sceVu0CopyVector( eff->pos, lpos );
            sceVu0UnitMatrix( lmat );
            sceVu0RotMatrixX( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixY( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0CopyMatrix( mat, lmat );
            rnd = ccRandF( 0.2f );
            if ( rnd < 0.0f )
            {
                rnd *= -1.0f;
            }
        }
        else
        {
            deg = RAD2DEG( radCnt );
            deg += 0x346;
            radCnt = DEG2RAD( deg );
            speed = 6.0f * sinf( radCnt );
            ccVu0ClearVector( lvec );
            lvec[0] = speed;
            sceVu0CopyMatrix( lmat, mat );
            sceVu0ApplyMatrix( lvec, lmat, lvec );
            sceVu0AddVector( eff->pos, eff->pos, lvec );
            *(u_long128 *)lvec = 0;
            lvec[2] = 6.0f * sinf( DEG2RAD( cnt * 0x567 ) );
            sceVu0AddVector( eff->pos, eff->pos, lvec );
            if ( eff->scaleX > 1.0f )
            {
                eff->scaleX -= 0.04f;
            }
            if ( eff->scaleY > 1.0f )
            {
                eff->scaleY -= 0.04f;
            }
        }
        break;
    case 2:
        if ( cnt == 0 )
        {
            life = 10;
            eff->scaleX = eff->scaleY = 5.0f;
            sceVu0CopyMatrix( lmat, mat );
            lpos[0] = lmat[3][0];
            lpos[1] = lmat[3][1];
            lpos[2] = lmat[3][2];
            lpos[3] = 1.0f;
            sceVu0UnitMatrix( lmat );
            sceVu0RotMatrixX( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixY( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            ccVu0ClearVector( lvec );
            lvec[0] = 400.0f - 6.0f * mcActCnt + ccRandF( 20.0f );
            sceVu0ApplyMatrix( lvec, lmat, lvec );
            sceVu0AddVector( lpos, lpos, lvec );
            sceVu0CopyVector( eff->pos, lpos );
            sceVu0CopyMatrix( mat, lmat );
        }
        else
        {
            deg = RAD2DEG( radCnt );
            deg += 0x666;
            radCnt = DEG2RAD( deg );
            speed = 20.0f * ( 0.9f * sinf( radCnt ) );
            ccVu0ClearVector( lvec );
            lvec[0] = speed;     // retail stores both; only the second counts
            lvec[0] = -speed;
            sceVu0CopyMatrix( lmat, mat );
            speed = 0.072f * cosf( radCnt );
            if ( speed > PI )
            {
                speed -= 2.0f * PI;
            }
            if ( speed < -PI )
            {
                speed += 2.0f * PI;
            }
            sceVu0RotMatrixX( lmat, lmat, speed );
            sceVu0RotMatrixY( lmat, lmat, speed );
            sceVu0RotMatrixZ( lmat, lmat, speed );
            sceVu0CopyMatrix( mat, lmat );
            sceVu0ApplyMatrix( lvec, lmat, lvec );
            sceVu0AddVector( eff->pos, eff->pos, lvec );
            if ( eff->scaleX > 1.0f )
            {
                eff->scaleX -= 0.28f;
            }
            if ( eff->scaleY > 1.0f )
            {
                eff->scaleY -= 0.28f;
            }
        }
        break;
    case 3:
        if ( cnt == 0 )
        {
            life = 30;
            eff->scaleX = eff->scaleY = 5.0f;
            speed = 30.0f;
            sceVu0CopyMatrix( lmat, mat );
            lpos[0] = lmat[3][0];
            lpos[1] = lmat[3][1];
            lpos[2] = lmat[3][2];
            lpos[3] = 1.0f;
            sceVu0CopyVector( eff->pos, lpos );
            sceVu0UnitMatrix( lmat );
            sceVu0RotMatrixX( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixY( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0CopyMatrix( mat, lmat );
        }
        else
        {
            deg = RAD2DEG( radCnt );
            deg += 0x246;
            radCnt = DEG2RAD( deg );
            speed -= sinf( radCnt );
            *(u_long128 *)lvec = 0;
            lvec[0] = speed;
            sceVu0CopyMatrix( lmat, mat );
            sceVu0ApplyMatrix( lvec, lmat, lvec );
            sceVu0AddVector( eff->pos, eff->pos, lvec );
            *(u_long128 *)lvec = 0;
            lvec[2] = -4.0f;
            sceVu0AddVector( eff->pos, eff->pos, lvec );
            if ( eff->scaleX > 2.0f )
            {
                eff->scaleX -= 0.06f;
            }
            if ( eff->scaleY > 2.0f )
            {
                eff->scaleY -= 0.06f;
            }
        }
        break;
    case 4:
        if ( cnt == 0 )
        {
            life = 120;
            eff->scaleY = eff->scaleX = 5.0f;
            sceVu0CopyMatrix( lmat, mat );
            lpos[0] = lmat[3][0];
            lpos[1] = lmat[3][1];
            lpos[2] = lmat[3][2];
            lpos[3] = 1.0f;
            sceVu0CopyVector( eff->pos, lpos );
            sceVu0UnitMatrix( lmat );
            sceVu0RotMatrixX( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixY( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( ccRand() & 0xffff ) );
            sceVu0CopyMatrix( mat, lmat );
        }
        else
        {
            deg = RAD2DEG( radCnt );
            deg += 0x2f6;
            radCnt = DEG2RAD( deg );
            speed = 8.0f * sinf( radCnt );
            ccVu0ClearVector( lvec );
            lvec[0] = speed;
            lvec[2] = ccRandF( 1.2f );
            sceVu0CopyMatrix( lmat, mat );
            sceVu0ApplyMatrix( lvec, lmat, lvec );
            sceVu0AddVector( eff->pos, eff->pos, lvec );
            if ( eff->scaleX > 1.0f )
            {
                eff->scaleX -= 0.03f;
            }
            if ( eff->scaleY > 1.0f )
            {
                eff->scaleY -= 0.03f;
            }
        }
        break;
    }
    fade();
    if ( cnt++ > life )
    {
        anmFlag = 1;
    }
    effAnmPat++;
    if ( effAnmPat >= eff->patNum )
    {
        effAnmPat = 0;
    }
    if ( anmFlag == 1 )
    {
        status = 0;
    }
}

/*
================
ccMagicCircle::setPart
================
*/
void ccMagicCircle::setPart( int ptype, float (*lmat)[4], int num )
{
    ccMcPart *pa;
    int i;
    int j;
    int k;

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
                pa->set( ptype, lmat, actCnt );
                goto next;
            }
        }
        pa = &mcpart[partTop];
        pa->set( ptype, lmat, actCnt );
        partTop++;
        if ( partTop >= 128 )
        {
            partTop -= 128;
        }
next:;
    }
}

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
#ifdef NON_MATCHING // 00455870 ccDestMagicCircle__FP10ccEntryObj OPEN: 1 word, addu operand order of the mcpart index: retail records no i, so the loop is an inline helper (deletePart, invented); it matches only when the helper is called through a fresh (ccMagicCircle *)obj instead of gw, a steering cast (AGENTS.md, inline context)
static void ccDestMagicCircle( ccEntryObj *obj )
{
    ccMagicCircle *gw;

    gw = (ccMagicCircle *)obj;
    if ( gw->partFlag )
    {
        gw->deletePart();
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
#ifdef NON_MATCHING // 00455b60 main__13ccMagicCircleFv OPEN: 276 of 439 words, 8 words longer than retail: this and pa swap s1/s2 (AGENTS.md, inline context), and retail reaches saveData's counter with one folded lh where this build forms the address first

unsigned char ccMagicCircle::main()
{
    float rate;
    int i;
    ccMcPart *pa;

    if ( actNum == 0 && freezeFlag )
    {
        if ( partFlag )
        {
            for ( i = 0; i < 128; i++ )
            {
                pa = &mcpart[i];
                delete pa->eff;
            }
            partFlag = 0;
        }
        return 0;
    }
    if ( !partFlag )
    {
        for ( i = 0; i < 128; i++ )
        {
            pa = &mcpart[i];
            pa->status = 0;
            pa->eff = new ccEff( (ccEffChunk *)ccsc->GetChunk( "EFF_xmagpat1" ), 0 );
        }
        partFlag = 1;
        partTop = 0;
    }
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( actNum )
    {
    case 0:
        if ( ccCheckTarget( plw.pw ) && plDist <= 3000.0f )
        {
            ccSeOn3D( 216, pos );
            ccSeOn3D( 217, pos );
            actNum = 1;
            actCnt = 0;
        }
        break;
    case 1:
        if ( actCnt++ > 30 )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( "ANM_xmagcir2" ), 0 );
            actNum = 2;
            actCnt = 0;
            destFlag = 1;
        }
        break;
    case 2:
        if ( actCnt++ > 20 )
        {
            ccSeOn3D( 215, pos );
            g_entCtrl->entryCircleObject( this );
            actNum = 3;
            actCnt = 0;
        }
        break;
    case 3:
        actCnt++;
        if ( anmFlag )
        {
            actNum = 4;
            actCnt = 0;
        }
        break;
    case 4:
        if ( actCnt++ > 64 )
        {
            if ( entParam.entRoot )
            {
                saveData->circleCount++;
                if ( saveData->circleCount > 10000 )
                {
                    saveData->circleCount = 10000;
                }
                if ( g_entCtrl->mcNum == 1 )
                {
                    ccStartThread( (void (*)( void * ))ccThDfComp, 33, 4096 );
                    switch ( game->area )
                    {
                    case 1:
                        saveData->circleCompleteFieldCount++;
                        if ( saveData->circleCompleteFieldCount > 10000 )
                        {
                            saveData->circleCompleteFieldCount = 10000;
                        }
                        break;
                    case 2:
                        if ( worldman->GetFieldType() == 4 && game->dungeon == 0 )
                        {
                            saveData->circleCompleteFieldCount++;
                            if ( saveData->circleCompleteFieldCount > 10000 )
                            {
                                saveData->circleCompleteFieldCount = 10000;
                            }
                        }
                        else
                        {
                            saveData->circleCompleteDungeonCount++;
                            if ( saveData->circleCompleteDungeonCount > 10000 )
                            {
                                saveData->circleCompleteDungeonCount = 10000;
                            }
                        }
                        break;
                    }
                }
            }
            return 1;
        }
        break;
    }
    createPart();
    for ( i = 0; i < 128; i++ )
    {
        pa = &mcpart[i];
        if ( pa->status )
        {
            pa->main();
        }
    }
    if ( actNum == 0 || plDist < 7000.0f )
    {
        anmFlag = anm->AnimateForward();
        if ( dispSW )
        {
            dispSW = ccCheckCameraDeg( pos, 12288 ) != 0;
            if ( dispSW )
            {
                rate = ccGetCameraTransparency( pos, 0.0f, 0.0f, 7000.0f, 600.0f );
                rate *= setTransparency;
                anm->SetLocalTp( rate );
                worldman->SetActiveLayer( 3 );
                anm->SetMatrix_PosRotZYX( pos, dirc );
                anm->Draw();
                for ( i = 0; i < 128; i++ )
                {
                    pa = &mcpart[i];
                    if ( pa->status )
                    {
                        rate *= pa->transparency;
                        if ( rate > 1.0f )
                        {
                            rate = 1.0f;
                        }
                        if ( rate < 0.0f )
                        {
                            rate = 0.0f;
                        }
                        pa->eff->transparency = rate;
                        pa->eff->Draw( pa->effAnmPat );
                    }
                }
                worldman->SetActiveLayer( 0 );
            }
        }
    }
    return 0;
}
#endif


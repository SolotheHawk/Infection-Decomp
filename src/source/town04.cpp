// town04.cpp -- ROOTTOWN04: a root town, its backdrop, drawing and minimap

#include <math.h>

#include "source/town04.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sdmng.h"
#include "source/snow.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "system/sysview.h"

STATIC_MODEL_INFO RT_MODELTABLE04[16] =
{
    { 1, "MDL_sr4flo1", 2, "DMY_sr4flo1pos", 100000.0f },
    { 1, "MDL_sr4flo2", 2, "DMY_sr4flo2pos", 100000.0f },
    { 1, "MDL_sr4flo3", 2, "DMY_sr4flo3pos", 100000.0f },
    { 2, "MDL_sr4obj1_1", 2, "DMY_sr4obj1_1pos", 100000.0f },
    { 2, "MDL_sr4obj1_2", 2, "DMY_sr4obj1_2pos", 100000.0f },
    { 2, "MDL_sr4obj1_3", 2, "DMY_sr4obj1_3pos", 100000.0f },
    { 2, "MDL_sr4wep1", 2, "DMY_sr4wep1pos", 100000.0f },
    { 2, "MDL_sr4mag1", 2, "DMY_sr4mag1pos", 100000.0f },
    { 2, "MDL_sr4fai1", 2, "DMY_sr4fai1pos", 100000.0f },
    { 2, "MDL_sr4ite1", 2, "DMY_sr4ite1pos", 100000.0f },
    { 2, "MDL_sr4sav1", 2, "DMY_sr4sav1pos", 100000.0f },
    { 3, "MDL_sr4obj2_1", 2, "DMY_sr4obj2_1pos", 100000.0f },
    { 3, "MDL_sr4obj2_2", 2, "DMY_sr4obj2_2pos", 100000.0f },
    { 3, "MDL_sr4obj2_3", 2, "DMY_sr4obj2_3pos", 100000.0f },
    { 3, "MDL_sr4obj2_2", 2, "DMY_sr4obj2_2pos", 100000.0f },
    { 3, "MDL_sr4obj2_2", 2, "DMY_sr4obj2_2pos", 100000.0f },
};

STATIC_OBJ_INFO RT_OBJTABLE04[1] =
{
    { 2, 0, "ANM_sr4tre1a", 0, 0, 100000.0f },
};

LIGHT_INFO town04Light[6] =
{
    { 0, "LGT_sr4lig1" },
    { 1, "LGT_sr4omn1" },
    { 1, "LGT_sr4omn2" },
    { 1, "LGT_sr4omn3" },
    { 1, "LGT_sr4omn4" },
    { 1, "LGT_sr4omn5" },
};

ICONPOS RT04ICONPOS[6] =
{
    { 70, 74, 231, 120, -1, -1, -1, -1, 128 },
    { 70, 121, 231, 96, -1, -1, -1, -1, 128 },
    { 28, 50, 231, 48, -1, -1, -1, -1, 128 },
    { 17, 128, 231, 24, -1, -1, -1, -1, 128 },
    { 112, 50, 231, 72, -1, -1, -1, -1, 128 },
    { 121, 128, 231, 0, -1, -1, -1, -1, 128 },
};

/*
================
ROOTTOWN04::ROOTTOWN04
================
*/
ROOTTOWN04::ROOTTOWN04()
{
    int i;
    int r;
    int g;
    int b;
    float amb[4];
    ccDistantLight *dist;
    ccOmniLight *omni;
    float pos[4] = { 0.0f, 4200.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;

    townCode = 3;
    cloudFlag = 0;
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->SetViewFrame( 340.0f, 36.0f, 160.0f, 160.0f );
    mapw = 140;
    maph = 256;
    stepw = 0.8f;
    steph = 0.8f;
    if ( saveData->crisis )
    {
        ccs = ccStream::GetCCSAdrs( "town04d" );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( "town04" );
    }
    r = 251;
    g = 240;
    b = 200;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    ccSetFog( 1500.0f, 10000.0f, 30.0f, fogcolor );
    ccSetBGColor( ccSys, fogcolor );
    for ( i = 0; i < 50; i++ )
    {
        modelArray[i] = 0;
    }
    for ( i = 0; i < 15; i++ )
    {
        anmArray[i] = 0;
    }
    for ( i = 0; i < sizeof( RT_MODELTABLE04 ) / sizeof( RT_MODELTABLE04[0] ); i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &RT_MODELTABLE04[i] );
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE04 ) / sizeof( RT_OBJTABLE04[0] ); i++ )
    {
        anmArray[i] = new STATICOBJECT( ccs, &RT_OBJTABLE04[i] );
    }
    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;
    bg2[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4bac1" ) );
    bg2[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4clo1_1" ) );
    bg2[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4clo1_2" ) );
    bg2[3] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4clo2" ) );
    bg2[4] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4sun1" ) );
    bg2[0]->SetFogSw( 0 );
    bg2[1]->SetFogSw( 0 );
    bg2[2]->SetFogSw( 0 );
    bg2[3]->SetFogSw( 0 );
    bg2[4]->SetFogSw( 0 );
    if ( saveData->crisis )
    {
        cbg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4dat1_1" ) );
        cbg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4dat1_2" ) );
        cbg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr4dat1_3" ) );
        cbg[0]->SetFogSw( 0 );
        cbg[1]->SetFogSw( 0 );
        cbg[2]->SetFogSw( 0 );
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town04d", "TEX_sr4map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town04d", "TEX_sr4map1", 1 );
    }
    else
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town04", "TEX_sr4map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town04", "TEX_sr4map1", 1 );
    }
    map[2] = new ccMask( 6, 6 );
    SetSpriteLayer( map[2], worldman->mapLayer );
    map[2]->SetTex( "xallow0", "TEX_xallow0", 1 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr4bac1a", 0 ), 0 );
    lgtAnm->GetLight( town04Light[0].lightName );
    lgtAnm->Animate();
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( town04Light ) / sizeof( town04Light[0] ); i++ )
    {
        switch ( town04Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( town04Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( town04Light[i].lightName );
            cc3d->lightGrp.AddGrp( omni );
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    bgTexGrp = (ccBltGrpChunk *)ccs->GetChunk( "BLT_bg" );
    objTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj", 0 );
    objTexGrp2 = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj2", 0 );
    floorTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_floor", 0 );
    effccs = ccStream::GetCCSAdrs( "town_z" );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i] = new CLOUD;
    }
    lensflare = new LENSFLARE( effccs );
}

/*
================
ROOTTOWN04::~ROOTTOWN04
================
*/
ROOTTOWN04::~ROOTTOWN04()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    delete bg2[4];
    delete lensflare;
    for ( i = 0; i < 25; i++ )
    {
        delete cloud[i];
    }
}

/*
================
ROOTTOWN04::DrawBG
================
*/
#ifdef NON_MATCHING // 0042a900 DrawBG__10ROOTTOWN04Fv OPEN: 10 of 229 words, register only: after the vftoi12 conversions retail does qmfc2 into a0 and sign-extends in place, this build does qmfc2 into v1 (TOBJ::Move's wall)
void ROOTTOWN04::DrawBG()
{
    ccDummyPosChunk *dmy;
    ccMaterial *mat;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float v[2];

    v[0] += 0.01f;
    v[1] += 0.002f;
    if ( v[0] > 1.0f )
    {
        v[0] = 0.0f;
    }
    if ( v[1] > 1.0f )
    {
        v[1] = 0.0f;
    }
    mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr4clo1", 0 );
    mat->u = ccTexCoordI12( v[0] ) - mat->chunk->cropU;
    mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr4clo2", 0 );
    mat->u = ccTexCoordI12( v[0] ) - mat->chunk->cropU;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ccLayer::active = worldman->bgLayer[0];
    bg2[0]->SetMatrix_PosRotZYX( pos, rot );
    bg2[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
    dmy = (ccDummyPosChunk *)ccs->GetChunkAdrsF( "DMY_sr4lig1point", 0 );
    bg2[4]->SetMatrix_PosRotZYX( dmy->pos, rot );
    bg2[4]->Draw();
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    if ( saveData->crisis )
    {
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr4dat1_2", 0 );
        mat->u = ccTexCoordI12( v[1] ) - mat->chunk->cropU;
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr4dat1_3", 0 );
        mat->u = ccTexCoordI12( v[1] ) - mat->chunk->cropU;
        mat->v = ccTexCoordI12( v[1] ) - mat->chunk->cropV;
        ccLayer::active = worldman->bgLayer[2];
        cbg[0]->SetMatrix_PosRotZYX( pos, rot );
        cbg[0]->Draw();
        ccLayer::active = worldman->bgLayer[3];
        cbg[1]->SetMatrix_PosRotZYX( pos, rot );
        cbg[1]->Draw();
        ccLayer::active = worldman->bgLayer[4];
        cbg[2]->SetMatrix_PosRotZYX( pos, rot );
        cbg[2]->Draw();
    }
    worldman->SetActiveLayer( 3 );
    bg2[1]->SetMatrix_PosRotZYX( pos, rot );
    bg2[1]->Draw();
    bg2[2]->SetMatrix_PosRotZYX( pos, rot );
    bg2[2]->Draw();
    bg2[3]->SetMatrix_PosRotZYX( pos, rot );
    bg2[3]->Draw();
}
#endif

/*
================
ROOTTOWN04::DrawObj
================
*/
void ROOTTOWN04::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE04 ) / sizeof( RT_MODELTABLE04[0] ); i++ )
    {
        if ( modelArray[i]->type == 2 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE04 ) / sizeof( RT_OBJTABLE04[0] ); i++ )
    {
        if ( anmArray[i]->type == 2 )
        {
            anmArray[i]->Draw();
        }
    }
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN04::DrawObj2
================
*/
void ROOTTOWN04::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE04 ) / sizeof( RT_MODELTABLE04[0] ); i++ )
    {
        if ( modelArray[i]->type == 3 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE04 ) / sizeof( RT_OBJTABLE04[0] ); i++ )
    {
        if ( anmArray[i]->type == 3 )
        {
            anmArray[i]->Draw();
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN04::DrawFloor
================
*/
void ROOTTOWN04::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE04 ) / sizeof( RT_MODELTABLE04[0] ); i++ )
    {
        if ( modelArray[i]->type == 1 )
        {
            modelArray[i]->Draw();
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN04::DrawMap
================
*/
#ifdef NON_MATCHING // 0042af00 DrawMap__10ROOTTOWN04Fv OPEN: 147 of 993 words, register/schedule: same operations; the float constants of the icon positions load after their operand where retail loads them first (the uninitialized byte, no set found yet), and the RT04ICONPOS x test sits in a0 where retail has a2
void ROOTTOWN04::DrawMap()
{
    int bx1;
    int bx2;
    int by1;
    int by2;
    int py;
    int px;
    int alpha2;
    float direc[4];
    float pos[4];
    int i;
    int addy = 0;
    int cy = ( maph - 160 ) / 2;
    float x;
    float y;
    int alpha;
    int coveralpha;
    static float r = 0.0f;

    if ( worldman->townMapMode != 1 )
    {
        ccRotate( r, 0.31415927f );
        alpha = (int)( 64.0f * cosf( r ) ) + 80;
        if ( alpha > 128 )
        {
            alpha = 128;
        }
        if ( cy < 0 )
        {
            cy = 0;
        }
        SetSpriteTransp( map[0], worldman->GetMapAlpha() );
        SetSpriteTransp( map[1], worldman->GetMapAlpha() );
        SetSpriteTransp( map[2], worldman->GetMapAlpha() );
        sceVu0CopyVector( direc, plw.pw->dirc );
        sceVu0CopyVector( pos, plw.pw->pos );
        x = pos[0] / 100.0f;
        x *= stepw;
        y = -1.0f * pos[1];
        y /= 100.0f;
        y *= steph;
        y += 16.0f;
        if ( cy )
        {
            addy = (int)y;
            if ( addy > cy )
            {
                addy = cy;
                y -= cy;
            }
            else if ( addy < -cy )
            {
                addy = -cy;
                y += cy;
            }
            else
            {
                y = 0.0f;
            }
        }
        SetSpriteDrawSize( map[0], 140.0f, 160.0f );
        SetSpriteSrcSize( map[0], 140, 160 );
        SetSpriteTexel( map[0], 0, cy + addy );
        SetSpritePos( map[0], 0.0f, 0.0f );
        SetSpriteCenter( map[0], 0.0f, 0.0f );
        SetSpriteAlpha( map[0], 128 );
        map[0]->MakePacket( 0, 1 );
        SetSpriteTexel( map[2], 0, 0 );
        SetSpriteDrawSize( map[2], 16.0f, 16.0f );
        SetSpriteSrcSize( map[2], 16, 16 );
        SetSpritePos( map[2], 70.0f + x, 80.0f + y - 14.0f );
        SetSpriteRot( map[2], direc[2] );
        SetSpriteCenter( map[2], -8.0f, -10.0f );
        SetSpriteAlpha( map[2], alpha );
        map[2]->MakePacketS( 0, 1 );
        px = (int)( 340.0f + x + 70.0f );
        py = (int)( 36.0f + 80.0f + y - 14.0f );
        SetSpriteCenter( map[1], 0.0f, 0.0f );
        for ( i = 0; i < sizeof( RT04ICONPOS ) / sizeof( RT04ICONPOS[0] ); i++ )
        {
            if ( cy + addy < RT04ICONPOS[i].y )
            {
                SetSpriteTexel( map[1], 164, 0 );
                SetSpriteSrcSize( map[1], 54, 59 );
                SetSpriteCenter( map[0], -27.0f, -29.0f );
                SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                if ( RT04ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT04ICONPOS[i].x, 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f );
                    RT04ICONPOS[i].tmpx = 340.0f + RT04ICONPOS[i].x;
                    RT04ICONPOS[i].tmpy = 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT04ICONPOS[i].x + 6.0f - 54.0f,
                                  36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f );
                    RT04ICONPOS[i].tmpx = 340.0f + RT04ICONPOS[i].x + 6.0f - 54.0f;
                    RT04ICONPOS[i].tmpy = 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f;
                    map[1]->ctrl |= 0x20;
                }
                bx1 = RT04ICONPOS[i].tmpx;
                by1 = RT04ICONPOS[i].tmpy + 10;
                bx2 = bx1 + 46;
                by2 = by1 + 35;
                if ( bx1 + 8 <= px && px <= bx2 && by1 <= py && py <= by2 )
                {
                    alpha2 = 64;
                }
                else
                {
                    alpha2 = 128;
                }
                if ( alpha2 == 128 )
                {
                    SetSpriteAlpha( map[1], RT04ICONPOS[i].alpha );
                }
                else
                {
                    SetSpriteAlpha( map[1], alpha2 );
                }
                map[1]->MakePacket( 0, 1 );
                ClearSpriteCtrl( map[1], 0x20 );
                SetSpriteTexel( map[1], RT04ICONPOS[i].u, RT04ICONPOS[i].v );
                SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                SetSpriteSrcSize( map[1], 25, 24 );
                if ( RT04ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT04ICONPOS[i].x + 15.0f,
                                  36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT04ICONPOS[i].tmpx2 = 340.0f + RT04ICONPOS[i].x + 15.0f;
                    RT04ICONPOS[i].tmpy2 = 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT04ICONPOS[i].x + 15.0f - 54.0f + 6.0f,
                                  36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT04ICONPOS[i].tmpx2 = 340.0f + RT04ICONPOS[i].x + 15.0f - 54.0f + 6.0f;
                    RT04ICONPOS[i].tmpy2 = 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                if ( alpha2 == 128 )
                {
                    SetSpriteAlpha( map[1], RT04ICONPOS[i].alpha );
                }
                else
                {
                    SetSpriteAlpha( map[1], alpha2 );
                }
                map[1]->MakePacket( 0, 1 );
                if ( RT04ICONPOS[i].alpha != 128 )
                {
                    RT04ICONPOS[i].alpha += 4;
                    if ( RT04ICONPOS[i].alpha > 128 )
                    {
                        RT04ICONPOS[i].alpha = 128;
                    }
                }
            }
            else
            {
                if ( RT04ICONPOS[i].alpha != 0 && RT04ICONPOS[i].tmpx != -1 )
                {
                    SetSpriteTexel( map[1], 164, 0 );
                    SetSpriteSrcSize( map[1], 54, 59 );
                    SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                    SetSpritePosInt( map[1], RT04ICONPOS[i].tmpx, RT04ICONPOS[i].tmpy );
                    SetSpriteAlpha( map[1], RT04ICONPOS[i].alpha );
                    if ( RT04ICONPOS[i].x > mapw / 2 )
                    {
                        ClearSpriteCtrl( map[1], 0x20 );
                    }
                    else
                    {
                        map[1]->ctrl |= 0x20;
                    }
                    map[1]->MakePacket( 0, 1 );
                    ClearSpriteCtrl( map[1], 0x20 );
                    SetSpriteTexel( map[1], RT04ICONPOS[i].u, RT04ICONPOS[i].v );
                    SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                    SetSpriteSrcSize( map[1], 25, 24 );
                    SetSpritePosInt( map[1], RT04ICONPOS[i].tmpx2, RT04ICONPOS[i].tmpy2 );
                    SetSpriteAlpha( map[1], RT04ICONPOS[i].alpha );
                    map[1]->MakePacket( 0, 1 );
                    RT04ICONPOS[i].alpha -= 4;
                    if ( RT04ICONPOS[i].alpha < 0 )
                    {
                        RT04ICONPOS[i].alpha = 0;
                    }
                }
                else
                {
                    RT04ICONPOS[i].alpha = 0;
                }
            }
        }
        coveralpha = 128;
        SetSpriteTexel( map[0], 140, 0 );
        SetSpriteDrawSize( map[0], 24.0f, 140.0f );
        SetSpriteSrcSize( map[0], 24, 140 );
        SetSpritePos( map[0], 71.0f, 12.0f );
        SetSpriteRot( map[0], -1.5707964f );
        SetSpriteCenter( map[0], -12.0f, -70.0f );
        if ( cy + addy < 10 )
        {
            coveralpha = ( cy + addy ) * 128 / 10;
        }
        SetSpriteAlpha( map[0], coveralpha );
        map[0]->MakePacketS( 0, 1 );
        SetSpriteTexel( map[0], 140, 0 );
        SetSpriteDrawSize( map[0], 24.0f, 140.0f );
        SetSpriteSrcSize( map[0], 24, 140 );
        SetSpritePos( map[0], 71.0f, 148.0f );
        SetSpriteRot( map[0], 1.5707964f );
        SetSpriteCenter( map[0], -12.0f, -70.0f );
        coveralpha = 128;
        if ( addy > 38 )
        {
            coveralpha = ( cy - addy ) * 128 / 10;
        }
        SetSpriteAlpha( map[0], coveralpha );
        map[0]->MakePacketS( 0, 1 );
        map[2]->SendPacketS();
        map[0]->SendPacketS();
        map[1]->SendPacketS();
    }
}
#endif

/*
================
ROOTTOWN04::Draw
================
*/
void ROOTTOWN04::Draw()
{
    float camPos[4];
    int i;
    static float u = 0.0f;

    if ( !cloudFlag )
    {
        cloudFlag = 1;
        for ( i = 0; i < 25; i++ )
        {
            cloud[i]->Init( effccs, 0 );
        }
    }
    cameraGetPos( camPos, camID );
    worldman->SetActiveLayer( 1 );
    DrawBG();
    worldman->SetActiveLayer( 1 );
    DrawObj2();
    DrawObj();
    DrawFloor();
    DrawMap();
    worldman->SetActiveLayer( 3 );
    lensflare->Draw( ccs, "DMY_sr4lig1point", 0 );
    if ( cloudFlag )
    {
        for ( i = 0; i < 25; i++ )
        {
            cloud[i]->Move();
            cloud[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 0 );
}


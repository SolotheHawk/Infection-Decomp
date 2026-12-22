// town05.cpp -- ROOTTOWN05: a root town, its backdrop, drawing and minimap

#include <math.h>

#include "source/town05.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sdmng.h"
#include "source/snow.h"
#include "source/sobj.h"
#include "source/water.h"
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

STATIC_MODEL_INFO RT_MODELTABLE05[7] =
{
    { 1, "MDL_sr5flo1", 1, "DMY_sr5flo1pos", 100000.0f },
    { 2, "MDL_sr5obj1", 1, "DMY_sr5obj1pos", 100000.0f },
    { 2, "MDL_sr5obj2", 1, "DMY_sr5obj2pos", 100000.0f },
    { 2, "MDL_sr5obj3", 1, "DMY_sr5obj3pos", 100000.0f },
    { 3, "MDL_sr5oba1", 1, "DMY_sr5oba1pos", 100000.0f },
    { 3, "MDL_sr5oba2", 1, "DMY_sr5oba2pos", 100000.0f },
    { 3, "MDL_sr5oba3", 1, "DMY_sr5oba3pos", 100000.0f },
};

LIGHT_INFO town05Light[20] =
{
    { 0, "LGT_fdirect01" },
    { 1, "LGT_omni01" },
    { 1, "LGT_omni02" },
    { 1, "LGT_omni03" },
    { 1, "LGT_omni04" },
    { 1, "LGT_omni05" },
    { 1, "LGT_omni06" },
    { 1, "LGT_omni07" },
    { 1, "LGT_omni08" },
    { 1, "LGT_omni09" },
    { 1, "LGT_omni10" },
    { 1, "LGT_omni11" },
    { 1, "LGT_omni12" },
    { 1, "LGT_omni13" },
    { 1, "LGT_omni14" },
    { 1, "LGT_omni15" },
    { 1, "LGT_omni16" },
    { 1, "LGT_omni17" },
    { 1, "LGT_omni18" },
    { 1, "LGT_omni19" },
};

ICONPOS RT05ICONPOS[6] =
{
    { 92, 215, 231, 120, -1, -1, -1, -1, 128 },
    { 62, 82, 231, 96, -1, -1, -1, -1, 128 },
    { 14, 66, 231, 48, -1, -1, -1, -1, 128 },
    { 76, 130, 231, 24, -1, -1, -1, -1, 128 },
    { 48, 23, 231, 72, -1, -1, -1, -1, 128 },
    { 111, 67, 231, 0, -1, -1, -1, -1, 128 },
};

/*
================
ROOTTOWN05::ROOTTOWN05
================
*/
ROOTTOWN05::ROOTTOWN05()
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

    townCode = 4;
    cloudFlag = 0;
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->SetViewFrame( 340.0f, 36.0f, 160.0f, 160.0f );
    mapw = 140;
    maph = 256;
    stepw = 2.0f;
    steph = 2.0f;
    if ( saveData->crisis )
    {
        ccs = ccStream::GetCCSAdrs( "town05" );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( "town05" );
    }
    r = 128;
    g = 192;
    b = 240;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    ccSetFog( 1500.0f, 10000.0f, 75.0f, fogcolor );
    ccSetBGColor( ccSys, fogcolor );
    for ( i = 0; i < 50; i++ )
    {
        modelArray[i] = 0;
    }
    for ( i = 0; i < 15; i++ )
    {
        anmArray[i] = 0;
    }
    for ( i = 0; i < sizeof( RT_MODELTABLE05 ) / sizeof( RT_MODELTABLE05[0] ); i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &RT_MODELTABLE05[i] );
    }
    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;
    bg2[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr5bac1" ) );
    bg2[0]->SetFogSw( 0 );
    bg2[1] = 0;
    bg2[2] = 0;
    bg2[3] = 0;
    map[0] = 0;
    map[1] = 0;
    map[2] = 0;
    map[0] = new ccMask( 128, 32 );
    SetSpriteLayer( map[0], worldman->mapLayer );
    map[0]->SetTex( "town05", "TEX_sr5map1", 1 );
    map[1] = new ccMask( 128, 32 );
    SetSpriteLayer( map[1], fontLayer );
    map[1]->SetTex( "town05", "TEX_sr5map1", 1 );
    map[2] = new ccMask( 6, 6 );
    SetSpriteLayer( map[2], worldman->mapLayer );
    map[2]->SetTex( "xallow0", "TEX_xallow0", 1 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr5bac1a", 0 ), 0 );
    lgtAnm->GetSubst( town05Light[0].lightName );
    lgtAnm->Animate();
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( town05Light ) / sizeof( town05Light[0] ); i++ )
    {
        switch ( town05Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetSubst( town05Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetSubst( town05Light[i].lightName );
            cc3d->lightGrp.AddGrp( omni );
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    bgTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_bg", 0 );
    objTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj", 0 );
    objTexGrp2 = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj2", 0 );
    floorTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_floor", 0 );
    effccs = ccStream::GetCCSAdrs( "town_z" );
    LensFlare[0] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sflenz_2", 0 ), 1 );
    LensFlare[1] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sflenz_3", 0 ), 1 );
    LensFlare[2] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sflenz_4", 0 ), 1 );
    LensFlare[3] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sflenz_5", 0 ), 1 );
    LensFlare[4] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sflenz_6", 0 ), 1 );
    LensFlare[5] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sflenz_1", 0 ), 1 );
}

/*
================
ROOTTOWN05::~ROOTTOWN05
================
*/
ROOTTOWN05::~ROOTTOWN05()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    for ( i = 0; i < 6; i++ )
    {
        delete LensFlare[i];
    }
}

/*
================
ROOTTOWN05::DrawBG
================
*/
void ROOTTOWN05::DrawBG()
{
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float v[2];
    static float v2 = 0.0f;

    v[0] += 0.01f;
    v[1] += 0.02f;
    v2 += 0.001f;
    if ( v[0] > 1.0f )
    {
        v[0] = 0.0f;
    }
    if ( v[1] > 1.0f )
    {
        v[1] = 0.0f;
    }
    if ( v2 > 1.0f )
    {
        v2 = 0.0f;
    }
    pos[0] = cx;
    pos[1] = cy;
    pos[2] = 0.0f;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ccLayer::active = worldman->bgLayer[0];
    bg2[0]->SetMatrix_PosRotZYX( pos, rot );
    bg2[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
}

/*
================
ROOTTOWN05::DrawObj
================
*/
void ROOTTOWN05::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE05 ) / sizeof( RT_MODELTABLE05[0] ); i++ )
    {
        if ( modelArray[i]->type == 2 )
        {
            modelArray[i]->Draw();
        }
    }
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN05::DrawObj2
================
*/
void ROOTTOWN05::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE05 ) / sizeof( RT_MODELTABLE05[0] ); i++ )
    {
        if ( modelArray[i]->type == 3 )
        {
            modelArray[i]->Draw();
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN05::DrawFloor
================
*/
void ROOTTOWN05::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE05 ) / sizeof( RT_MODELTABLE05[0] ); i++ )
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
ROOTTOWN05::DrawMap
================
*/
#ifdef NON_MATCHING // 0042ce10 DrawMap__10ROOTTOWN05Fv OPEN: 713 of 1027 words, register/schedule: same operations; the float constants of the icon positions load after their operand where retail loads them first (the uninitialized byte, no set found yet), and the RT05ICONPOS x test sits in a0 where retail has a2
void ROOTTOWN05::DrawMap()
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
        SetSpritePos( map[2], 87.0f + x, 92.0f + y - 14.0f );
        SetSpriteRot( map[2], direc[2] );
        SetSpriteCenter( map[2], -8.0f, -10.0f );
        SetSpriteAlpha( map[2], alpha );
        map[2]->MakePacketS( 0, 1 );
        px = (int)( 340.0f + x + 87.0f );
        py = (int)( 36.0f + 92.0f + y - 14.0f );
        SetSpriteCenter( map[1], 0.0f, 0.0f );
        for ( i = 0; i < sizeof( RT05ICONPOS ) / sizeof( RT05ICONPOS[0] ); i++ )
        {
            if ( cy + addy < RT05ICONPOS[i].y && RT05ICONPOS[i].y < cy + addy + 160 )
            {
                SetSpriteTexel( map[1], 164, 0 );
                SetSpriteSrcSize( map[1], 54, 59 );
                SetSpriteCenter( map[0], -27.0f, -29.0f );
                SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                if ( RT05ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT05ICONPOS[i].x, 36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f );
                    RT05ICONPOS[i].tmpx = 340.0f + RT05ICONPOS[i].x;
                    RT05ICONPOS[i].tmpy = 36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT05ICONPOS[i].x + 6.0f - 54.0f,
                                  36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f );
                    RT05ICONPOS[i].tmpx = 340.0f + RT05ICONPOS[i].x + 6.0f - 54.0f;
                    RT05ICONPOS[i].tmpy = 36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f;
                    map[1]->ctrl |= 0x20;
                }
                bx1 = RT05ICONPOS[i].tmpx;
                by1 = RT05ICONPOS[i].tmpy + 10;
                bx2 = bx1 + 46;
                by2 = by1 + 35;
                if ( bx1 + 8 <= px && bx2 >= px && by1 <= py && by2 >= py )
                {
                    alpha2 = 64;
                }
                else
                {
                    alpha2 = 128;
                }
                if ( alpha2 == 128 )
                {
                    SetSpriteAlpha( map[1], RT05ICONPOS[i].alpha );
                }
                else
                {
                    SetSpriteAlpha( map[1], alpha2 );
                }
                map[1]->MakePacket( 0, 1 );
                ClearSpriteCtrl( map[1], 0x20 );
                SetSpriteTexel( map[1], RT05ICONPOS[i].u, RT05ICONPOS[i].v );
                SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                SetSpriteSrcSize( map[1], 25, 24 );
                if ( RT05ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT05ICONPOS[i].x + 15.0f,
                                  36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT05ICONPOS[i].tmpx2 = 340.0f + RT05ICONPOS[i].x + 15.0f;
                    RT05ICONPOS[i].tmpy2 = 36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT05ICONPOS[i].x + 15.0f - 54.0f + 6.0f,
                                  36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT05ICONPOS[i].tmpx2 = 340.0f + RT05ICONPOS[i].x + 15.0f - 54.0f + 6.0f;
                    RT05ICONPOS[i].tmpy2 = 36.0f + RT05ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                if ( bx1 + 8 <= px && bx2 >= px && by1 <= py && by2 >= py )
                {
                    alpha2 = 64;
                }
                else
                {
                    alpha2 = 128;
                }
                if ( alpha2 == 128 )
                {
                    SetSpriteAlpha( map[1], RT05ICONPOS[i].alpha );
                }
                else
                {
                    SetSpriteAlpha( map[1], alpha2 );
                }
                map[1]->MakePacket( 0, 1 );
                if ( RT05ICONPOS[i].alpha != 128 )
                {
                    RT05ICONPOS[i].alpha += 4;
                    if ( RT05ICONPOS[i].alpha > 128 )
                    {
                        RT05ICONPOS[i].alpha = 128;
                    }
                }
            }
            else
            {
                if ( RT05ICONPOS[i].alpha != 0 && RT05ICONPOS[i].tmpx != -1 )
                {
                    SetSpriteTexel( map[1], 164, 0 );
                    SetSpriteSrcSize( map[1], 54, 59 );
                    SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                    SetSpritePosInt( map[1], RT05ICONPOS[i].tmpx, RT05ICONPOS[i].tmpy );
                    SetSpriteAlpha( map[1], RT05ICONPOS[i].alpha );
                    if ( RT05ICONPOS[i].x > mapw / 2 )
                    {
                        ClearSpriteCtrl( map[1], 0x20 );
                    }
                    else
                    {
                        map[1]->ctrl |= 0x20;
                    }
                    map[1]->MakePacket( 0, 1 );
                    ClearSpriteCtrl( map[1], 0x20 );
                    SetSpriteTexel( map[1], RT05ICONPOS[i].u, RT05ICONPOS[i].v );
                    SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                    SetSpriteSrcSize( map[1], 25, 24 );
                    SetSpritePosInt( map[1], RT05ICONPOS[i].tmpx2, RT05ICONPOS[i].tmpy2 );
                    SetSpriteAlpha( map[1], RT05ICONPOS[i].alpha );
                    map[1]->MakePacket( 0, 1 );
                    RT05ICONPOS[i].alpha -= 4;
                    if ( RT05ICONPOS[i].alpha < 0 )
                    {
                        RT05ICONPOS[i].alpha = 0;
                    }
                }
                else
                {
                    RT05ICONPOS[i].alpha = 0;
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
ROOTTOWN05::Draw
================
*/
void ROOTTOWN05::Draw()
{
    int i;

    DrawBG();
    worldman->SetActiveLayer( 1 );
    DrawObj2();
    DrawObj();
    DrawFloor();
    DrawMap();
    for ( i = 0; i < sizeof( RT_MODELTABLE05 ) / sizeof( RT_MODELTABLE05[0] ); i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 0 );
}


// town01.cpp -- ROOTTOWN01: the first root town, its water, drawing and minimap

#include <math.h>

#include "source/town01.h"
#include "source/calc.h"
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

STATIC_MODEL_INFO RT_MODELTABLE00[32] =
{
    { 1, "MDL_floor_01", 1, "DMY_floor_01pos", 100000.0f },
    { 1, "MDL_floor_02", 1, "DMY_floor_02pos", 100000.0f },
    { 1, "MDL_floor_03", 1, "DMY_floor_03pos", 100000.0f },
    { 1, "MDL_floor_04", 1, "DMY_floor_04pos", 100000.0f },
    { 1, "MDL_floor_05", 1, "DMY_floor_05pos", 100000.0f },
    { 1, "MDL_floor_06", 1, "DMY_floor_06pos", 100000.0f },
    { 1, "MDL_floor_07", 1, "DMY_floor_07pos", 100000.0f },
    { 2, "MDL_obj_01", 1, "DMY_floor_01pos", 100000.0f },
    { 2, "MDL_obj_02", 1, "DMY_floor_02pos", 100000.0f },
    { 2, "MDL_obj_03", 1, "DMY_floor_03pos", 100000.0f },
    { 2, "MDL_obj_04", 1, "DMY_floor_04pos", 100000.0f },
    { 2, "MDL_obj_05", 1, "DMY_floor_05pos", 100000.0f },
    { 2, "MDL_obj_06", 1, "DMY_floor_06pos", 100000.0f },
    { 2, "MDL_obj_07", 1, "DMY_floor_07pos", 100000.0f },
    { 2, "MDL_obj_29", 1, "DMY_floor_29pos", 100000.0f },
    { 2, "MDL_obj_30", 1, "DMY_floor_30pos", 100000.0f },
    { 2, "MDL_obj_31", 1, "DMY_floor_31pos", 100000.0f },
    { 2, "MDL_obj_32", 1, "DMY_floor_32pos", 100000.0f },
    { 3, "MDL_obj2_01", 1, "DMY_floor_01pos", 100000.0f },
    { 3, "MDL_obj2_02", 1, "DMY_floor_02pos", 100000.0f },
    { 3, "MDL_obj2_03", 1, "DMY_floor_03pos", 100000.0f },
    { 3, "MDL_obj2_04", 1, "DMY_floor_04pos", 100000.0f },
    { 3, "MDL_obj2_05", 1, "DMY_floor_05pos", 100000.0f },
    { 3, "MDL_obj2_06", 1, "DMY_floor_06pos", 100000.0f },
    { 3, "MDL_obj2_07", 1, "DMY_floor_07pos", 100000.0f },
    { 3, "MDL_obj2_29", 1, "DMY_floor_29pos", 100000.0f },
    { 3, "MDL_obj2_30", 1, "DMY_floor_30pos", 100000.0f },
    { 3, "MDL_obj2_31", 1, "DMY_floor_31pos", 100000.0f },
    { 3, "MDL_obj2_32", 1, "DMY_floor_32pos", 100000.0f },
    { 2, "MDL_obj_05lod", 1, "DMY_floor_05pos", 100000.0f },
    { 2, "MDL_obj_02lod", 1, "DMY_floor_02pos", 100000.0f },
    { 0, "MDL_sr1tow01", 1, "DMY_floor_05pos", 100000.0f },
};

STATIC_OBJ_INFO RT_OBJTABLE00[11] =
{
    { 3, "CMP_sr1sim1_00", "ANM_sr1sim1_a", 0, 0, 5500.0f },
    { 3, "CMP_sr1sim2_00", "ANM_sr1sim2_a", 0, 0, 5500.0f },
    { 3, "CMP_sr1sim3_00", "ANM_sr1sim3_a", 0, 0, 5500.0f },
    { 3, 0, "ANM_sr1fla1_a", 2, "DMY_sr1fla1_01pos", 5500.0f },
    { 3, 0, "ANM_sr1fla1_a", 2, "DMY_sr1fla1_02pos", 5500.0f },
    { 3, 0, "ANM_sr1fla1_a", 2, "DMY_sr1fla1_03pos", 5500.0f },
    { 3, 0, "ANM_sr1fla1_a", 2, "DMY_sr1fla1_04pos", 5500.0f },
    { 3, 0, "ANM_sr1fla1_a", 2, "DMY_sr1fla1_05pos", 5500.0f },
    { 3, 0, "ANM_sr1fla1_a", 2, "DMY_sr1fla1_06pos", 5500.0f },
    { 0, 0, "ANM_sr1shi1_a", 2, "DMY_sr1shi01", 7500.0f },
    { 0, 0, "ANM_sr1shi1_a", 2, "DMY_sr1shi02", 7500.0f },
};

char *watername[4] =
{
    "OBJ_wat00",
    "OBJ_wat2_00",
    "OBJ_wat3_00",
    "OBJ_wat4_00",
};

char *wateranmname[4] =
{
    "ANM_sr1wat1_a",
    "ANM_sr1wat2_a",
    "ANM_sr1wat3_a",
    "ANM_sr1wat4_a",
};

LIGHT_INFO town00Light[6] =
{
    { 0, "LGT_sr1lig1" },
    { 1, "LGT_sr1omn01" },
    { 1, "LGT_sr1omn02" },
    { 1, "LGT_sr1omn03" },
    { 1, "LGT_sr1omn04" },
    { 1, "LGT_sr1omn05" },
};

ICONPOS RT01ICONPOS[6] =
{
    { 66, 31, 231, 120, -1, -1, -1, -1, 128 },
    { 53, 73, 231, 96, -1, -1, -1, -1, 128 },
    { 27, 91, 231, 48, -1, -1, -1, -1, 128 },
    { 107, 91, 231, 24, -1, -1, -1, -1, 128 },
    { 26, 164, 231, 72, -1, -1, -1, -1, 128 },
    { 107, 163, 231, 0, -1, -1, -1, -1, 128 },
};

/*
================
ROOTTOWN01::ROOTTOWN01
================
*/
#ifdef NON_MATCHING // 00421470 __ct__10ROOTTOWN01Fv OPEN: 322 of 838 words, size: retail builds the texture chunk through a ccTexChunk( index, clutIndex, desc ) constructor (null test around Init) that libcc3d.h does not declare; with it added this body and its uninit row are exact
ROOTTOWN01::ROOTTOWN01()
{
    int i;
    int r;
    int g;
    int b;
    ccObj *obj;
    float amb[4];
    ccDistantLight *dist;
    ccOmniLight *omni;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
    ccTexChunk *texc;

    townCode = 0;
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->SetViewFrame( 340.0f, 36.0f, 160.0f, 160.0f );
    mapw = 140;
    maph = 256;
    stepw = 1.55f;
    steph = 1.6f;
    if ( saveData->crisis )
    {
        ccs = ccStream::GetCCSAdrs( "town01d" );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( "town01" );
    }
    wat1 = ccStream::GetCCSAdrs( "wat1" );
    r = 112;
    g = 72;
    b = 20;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    ccSetFog( 1000.0f, 7500.0f, 85.0f, fogcolor );
    for ( i = 0; i < 50; i++ )
    {
        modelArray[i] = 0;
    }
    for ( i = 0; i < 15; i++ )
    {
        anmArray[i] = 0;
    }
    for ( i = 0; i < sizeof( RT_MODELTABLE00 ) / sizeof( RT_MODELTABLE00[0] ); i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &RT_MODELTABLE00[i] );
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE00 ) / sizeof( RT_OBJTABLE00[0] ); i++ )
    {
        anmArray[i] = new STATICOBJECT( ccs, &RT_OBJTABLE00[i] );
    }
    bg = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr1bac1" ) );
    bg->SetFogSw( 0 );
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;
    if ( saveData->crisis )
    {
        cbg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr1dat1_1" ) );
        cbg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr1dat1_2" ) );
        cbg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr1dat1_3" ) );
        cbg[0]->SetFogSw( 0 );
        cbg[1]->SetFogSw( 0 );
        cbg[2]->SetFogSw( 0 );
    }
    waterAnm[0] = new ccAnm;
    waterAnm[0]->SetAnm( (ccAnmChunk *)wat1->GetChunk( wateranmname[0] ), 0 );
    waterAnm[0]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_wat00", 0 );
    obj->Duplicate( 0x2008 );
    waterAnm[1] = new ccAnm;
    waterAnm[1]->SetAnm( (ccAnmChunk *)wat1->GetChunk( wateranmname[0] ), 0 );
    waterAnm[1]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[1]->GetSubstAdrsF( "OBJ_wat00", 0 );
    obj->Duplicate( 0x2000 );
    waterAnm[2] = new ccAnm;
    waterAnm[2]->SetAnm( (ccAnmChunk *)wat1->GetChunk( wateranmname[0] ), 0 );
    waterAnm[2]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[2]->GetSubstAdrsF( "OBJ_wat00", 0 );
    obj->Duplicate( 0x2000 );
    waterAnm[0]->SetMatrix_PosRotZYX( pos, rot );
    waterAnm[0]->Animate();
    waterAnm[1]->SetMatrix_PosRotZYX( pos, rot );
    waterAnm[1]->Animate();
    waterAnm[2]->SetMatrix_PosRotZYX( pos, rot );
    waterAnm[2]->Animate();
    desc.flag = 80;
    desc.psm = 0;
    desc.tw = 7;
    desc.th = 7;
    desc.aref = 0x70;
    desc.mipmap = 0;
    desc.pos[0].x = 0x380;
    desc.pos[0].y = 0;
    texChunk = new ccTexChunk;
    texChunk->Init( &nullTexIndex, &nullClutIndex, &desc );
    obj = (ccObj *)waterAnm[0]->GetLight( watername[0] );
    texc = texChunk;
    if ( obj->model )
    {
        obj->model->ChangeTex( texc, (ccTexChunk *)0 );
    }
    waterObj[0] = obj;
    if ( saveData->crisis )
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town01d", "TEX_sr1map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town01d", "TEX_sr1map1", 1 );
    }
    else
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town01", "TEX_sr1map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town01", "TEX_sr1map1", 1 );
    }
    map[2] = new ccMask( 6, 6 );
    SetSpriteLayer( map[2], worldman->mapLayer );
    map[2]->SetTex( "xallow0", "TEX_xallow0", 1 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr1town1a", 0 ), 0 );
    lgtAnm->GetLight( town00Light[0].lightName );
    lgtAnm->Animate();
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( town00Light ) / sizeof( town00Light[0] ); i++ )
    {
        switch ( town00Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( town00Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( town00Light[i].lightName );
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
}
#endif

/*
================
ROOTTOWN01::~ROOTTOWN01
================
*/
ROOTTOWN01::~ROOTTOWN01()
{
    int i;

    for ( i = 0; i < 3; i++ )
    {
        delete waterAnm[i];
    }
    delete texChunk;
}

/*
================
ROOTTOWN01::DrawBG
================
*/
#ifdef NON_MATCHING // 00422250 DrawBG__10ROOTTOWN01Fv OPEN: 6 of 154 words, register only: after the vftoi12 conversions retail does qmfc2 into a0 and sign-extends in place, this build does qmfc2 into v1 (TOBJ::Move's wall)
void ROOTTOWN01::DrawBG()
{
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
    bgTexGrp->LockBlt();
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    bg->SetMatrix_PosRotZYX( pos, rot );
    bg->Draw();
    bgTexGrp->UnlockBlt();
    bgTexGrp->MakePacketLoadData( ccLayer::active );
    if ( saveData->crisis )
    {
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr1dat1_2", 0 );
        mat->u = ccTexCoordI12( v[1] ) - mat->chunk->cropU;
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr1dat1_3", 0 );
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
}
#endif

/*
================
ROOTTOWN01::DrawObj
================
*/
void ROOTTOWN01::DrawObj( float *camPos )
{
    int i;

    objTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE00 ) / sizeof( RT_MODELTABLE00[0] ); i++ )
    {
        if ( modelArray[i]->type == 2 )
        {
            if ( clip[0] )
            {
                if ( i != 7 && i != 9 && i != 10 && i != 12 && i != 14
                     && i != 15 )
                {
                    if ( i == 11 && camPos[1] > 2000.0f )
                    {
                        modelArray[29]->Draw();
                    }
                    else if ( i == 8 && camPos[1] > 2200.0f )
                    {
                        modelArray[30]->Draw();
                    }
                    else if ( i != 29 && i != 30 )
                    {
                        modelArray[i]->Draw();
                    }
                }
            }
            else if ( clip[1] )
            {
                if ( i != 7 && i != 9 && i != 10 && i != 16 && i != 17 )
                {
                    if ( !clip[2] )
                    {
                        if ( i == 11 && camPos[1] > 2000.0f )
                        {
                            modelArray[29]->Draw();
                        }
                        else if ( i == 8 && camPos[1] > 2200.0f )
                        {
                            modelArray[30]->Draw();
                        }
                        else if ( i != 29 && i != 30 )
                        {
                            modelArray[i]->Draw();
                        }
                    }
                    else if ( i != 12 )
                    {
                        if ( i == 11 && camPos[1] > 2000.0f )
                        {
                            modelArray[29]->Draw();
                        }
                        else if ( i == 8 && camPos[1] > 2200.0f )
                        {
                            modelArray[30]->Draw();
                        }
                        else if ( i != 29 && i != 30 )
                        {
                            modelArray[i]->Draw();
                        }
                    }
                }
            }
            else
            {
                if ( camPos[1] > 1600.0f && i == 23 )
                {
                }
                else if ( i == 11 && camPos[1] > 1600.0f )
                {
                    modelArray[29]->Draw();
                }
                else if ( i == 8 && camPos[1] > 2400.0f )
                {
                    modelArray[30]->Draw();
                }
                else if ( i != 29 && i != 30 )
                {
                    modelArray[i]->Draw();
                }
            }
        }
    }
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN01::DrawObj2
================
*/
void ROOTTOWN01::DrawObj2( float *camPos )
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE00 ) / sizeof( RT_MODELTABLE00[0] ); i++ )
    {
        if ( modelArray[i]->type == 3 )
        {
            if ( clip[0] )
            {
                if ( i != 18 && i != 20 && i != 21 && i != 23 && i != 25
                     && i != 26 )
                {
                    modelArray[i]->Draw();
                }
            }
            else if ( clip[1] )
            {
                if ( i != 18 && i != 20 && i != 21 && i != 27 && i != 28 )
                {
                    modelArray[i]->Draw();
                }
            }
            else
            {
                if ( !( camPos[1] > 2600.0f && ( i == 12 || i == 25 || i == 26 ) ) )
                {
                    if ( !( camPos[0] < -3000.0f && camPos[1] < -3200.0f
                            && ( i == 21 || i == 25 || i == 28 ) ) )
                    {
                        modelArray[i]->Draw();
                    }
                }
            }
        }
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE00 ) / sizeof( RT_OBJTABLE00[0] ); i++ )
    {
        if ( anmArray[i]->type == 3 )
        {
            if ( !( camPos[0] < -3000.0f && camPos[1] < -3200.0f ) )
            {
                anmArray[i]->Draw();
            }
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN01::DrawFloor
================
*/
void ROOTTOWN01::DrawFloor( float *camPos )
{
    int i;

    floorTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE00 ) / sizeof( RT_MODELTABLE00[0] ); i++ )
    {
        if ( modelArray[i]->type == 1 )
        {
            if ( clip[0] )
            {
                if ( i != 0 && i != 2 && i != 3 && i != 5 )
                {
                    modelArray[i]->Draw();
                }
            }
            else if ( clip[1] )
            {
                if ( i != 0 && i != 2 && i != 3 )
                {
                    modelArray[i]->Draw();
                }
            }
            else
            {
                if ( !( camPos[1] > 1600.0f && i == 5 ) )
                {
                    modelArray[i]->Draw();
                }
            }
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN01::DrawMap
================
*/
#ifdef NON_MATCHING // 00422d00 DrawMap__10ROOTTOWN01Fv OPEN: 573 of 902 words, register/schedule: same operations; the float constants of the icon positions load after their operand where retail loads them first (the uninitialized byte, no set found yet), and the RT01ICONPOS x test sits in a0 where retail has a2
void ROOTTOWN01::DrawMap()
{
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
        SetSpriteSrcSize( map[2], 16, 16 );
        SetSpriteDrawSize( map[2], 16.0f, 16.0f );
        SetSpritePos( map[2], 68.0f + x, 80.0f + y + 4.0f );
        SetSpriteRot( map[2], direc[2] );
        SetSpriteCenter( map[2], -8.0f, -10.0f );
        SetSpriteAlpha( map[2], alpha );
        map[2]->MakePacketS( 0, 1 );
        SetSpriteCenter( map[1], 0.0f, 0.0f );
        for ( i = 0; i < sizeof( RT01ICONPOS ) / sizeof( RT01ICONPOS[0] ); i++ )
        {
            if ( cy + addy < RT01ICONPOS[i].y )
            {
                SetSpriteTexel( map[1], 164, 0 );
                SetSpriteSrcSize( map[1], 54, 59 );
                SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                if ( RT01ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT01ICONPOS[i].x, 36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f );
                    RT01ICONPOS[i].tmpx = 340.0f + RT01ICONPOS[i].x;
                    RT01ICONPOS[i].tmpy = 36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT01ICONPOS[i].x + 6.0f - 54.0f,
                                  36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f );
                    RT01ICONPOS[i].tmpx = 340.0f + RT01ICONPOS[i].x + 6.0f - 54.0f;
                    RT01ICONPOS[i].tmpy = 36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f;
                    map[1]->ctrl |= 0x20;
                }
                SetSpriteAlpha( map[1], RT01ICONPOS[i].alpha );
                map[1]->MakePacket( 0, 1 );
                ClearSpriteCtrl( map[1], 0x20 );
                SetSpriteTexel( map[1], RT01ICONPOS[i].u, RT01ICONPOS[i].v );
                SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                SetSpriteSrcSize( map[1], 25, 24 );
                if ( RT01ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT01ICONPOS[i].x + 15.0f,
                                  36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT01ICONPOS[i].tmpx2 = 340.0f + RT01ICONPOS[i].x + 15.0f;
                    RT01ICONPOS[i].tmpy2 = 36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT01ICONPOS[i].x + 15.0f - 54.0f + 6.0f,
                                  36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT01ICONPOS[i].tmpx2 = 340.0f + RT01ICONPOS[i].x + 15.0f - 54.0f + 6.0f;
                    RT01ICONPOS[i].tmpy2 = 36.0f + RT01ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                SetSpriteAlpha( map[1], RT01ICONPOS[i].alpha );
                map[1]->MakePacket( 0, 1 );
                if ( RT01ICONPOS[i].alpha != 128 )
                {
                    RT01ICONPOS[i].alpha += 4;
                    if ( RT01ICONPOS[i].alpha > 128 )
                    {
                        RT01ICONPOS[i].alpha = 128;
                    }
                }
            }
            else
            {
                if ( RT01ICONPOS[i].alpha != 0 && RT01ICONPOS[i].tmpx != -1 )
                {
                    SetSpriteTexel( map[1], 164, 0 );
                    SetSpriteSrcSize( map[1], 54, 59 );
                    SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                    SetSpritePosInt( map[1], RT01ICONPOS[i].tmpx, RT01ICONPOS[i].tmpy );
                    SetSpriteCenter( map[1], 0.0f, 0.0f );
                    SetSpriteAlpha( map[1], RT01ICONPOS[i].alpha );
                    if ( RT01ICONPOS[i].x > mapw / 2 )
                    {
                        ClearSpriteCtrl( map[1], 0x20 );
                    }
                    else
                    {
                        map[1]->ctrl |= 0x20;
                    }
                    map[1]->MakePacket( 0, 1 );
                    ClearSpriteCtrl( map[1], 0x20 );
                    SetSpriteTexel( map[1], RT01ICONPOS[i].u, RT01ICONPOS[i].v );
                    SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                    SetSpriteSrcSize( map[1], 25, 24 );
                    SetSpritePosInt( map[1], RT01ICONPOS[i].tmpx2, RT01ICONPOS[i].tmpy2 );
                    SetSpriteCenter( map[1], 0.0f, 0.0f );
                    SetSpriteAlpha( map[1], RT01ICONPOS[i].alpha );
                    map[1]->MakePacket( 0, 1 );
                    RT01ICONPOS[i].alpha -= 4;
                    if ( RT01ICONPOS[i].alpha < 0 )
                    {
                        RT01ICONPOS[i].alpha = 0;
                    }
                }
                else
                {
                    RT01ICONPOS[i].alpha = 0;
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
ROOTTOWN01::Draw
================
*/
#ifdef NON_MATCHING // 00423b10 Draw__10ROOTTOWN01Fv OPEN: 39 of 331 words, register: this, the nearest-water index and its loop counter take s-registers in another order (invented ccNearestObj)
// invented name: the water surface nearest to a point, its position left in pos
static inline int ccNearestObj( ccObj **obj, int num, float *center, float *pos )
{
    int j;
    int n = 0;
    float dist;
    float min = 600000.0f;

    for ( j = 0; j < num; j++ )
    {
        sceVu0CopyVector( pos, obj[j]->matrix[3] );
        dist = ccGetDist( pos, center );
        if ( dist < min )
        {
            min = dist;
            n = j;
        }
    }
    return n;
}

void ROOTTOWN01::Draw()
{
    float camPos[4];
    float cpos[4];
    float pos[4];
    int i;
    static float u = 0.0f;

    clip[0] = 0;
    clip[1] = 0;
    clip[2] = 0;
    cameraGetPos( camPos, camID );
    if ( camPos[1] > 1600.0f )
    {
        clip[2] = 1;
    }
    if ( camPos[0] > -600.0f && camPos[0] < 600.0f && camPos[1] > 4900.0f && camPos[1] < 6900.0f )
    {
        clip[0] = 1;
    }
    if ( camPos[0] > -1200.0f && camPos[0] < 1200.0f && camPos[1] > -6300.0f && camPos[1] < -4600.0f )
    {
        clip[1] = 2;
    }
    cpos[0] = cx;
    cpos[1] = cy;
    cpos[2] = 0.0f;
    i = ccNearestObj( waterObj, 1, cpos, pos );
    sceVu0CopyVector( pos, waterObj[i]->matrix[3] );
    worldman->SetActiveLayer( 1 );
    for ( i = 0; i < sizeof( RT_OBJTABLE00 ) / sizeof( RT_OBJTABLE00[0] ); i++ )
    {
        if ( anmArray[i]->type == 0 )
        {
            anmArray[i]->Draw();
        }
    }
    DrawBG();
    worldman->SetActiveLayer( 1 );
    DrawObj2( camPos );
    worldman->SetActiveLayer( 1 );
    DrawObj( camPos );
    SetAnmUV( waterAnm[1], u, 0.0f, 2 );
    SetAnmUV( waterAnm[2], 0.0f, u, 1 );
    u += 0.005f;
    if ( u > 1.0f )
    {
        u -= 1.0f;
    }
    worldman->SetActiveLayer( 1 );
    waterUVModifi2( waterObj[0], camPos, 9000.0f );
    waterAnm[2]->Animate();
    waterAnm[2]->Draw();
    waterAnm[1]->Animate();
    waterAnm[1]->Draw();
    waterAnm[0]->Animate();
    waterAnm[0]->Draw();
    worldman->objLayer->MakePacketDrawBuffTrans( texChunk );
    DrawFloor( camPos );
    DrawMap();
    for ( i = 0; i < sizeof( RT_MODELTABLE00 ) / sizeof( RT_MODELTABLE00[0] ); i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
}
#endif


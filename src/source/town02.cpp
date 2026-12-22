// town02.cpp -- ROOTTOWN02: a root town, its backdrop, water, drawing and minimap

#include <math.h>

#include "source/town02.h"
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

STATIC_MODEL_INFO RT_MODELTABLE02[20] =
{
    { 1, "MDL_floor_01", 2, "DMY_floor_01pos", 100000.0f },
    { 1, "MDL_floor_02", 2, "DMY_floor_02pos", 100000.0f },
    { 1, "MDL_floor_03", 2, "DMY_floor_03pos", 100000.0f },
    { 1, "MDL_floor_04", 2, "DMY_floor_04pos", 100000.0f },
    { 1, "MDL_floor_05", 2, "DMY_floor_05pos", 100000.0f },
    { 2, "MDL_obj_01", 2, "DMY_floor_01pos", 100000.0f },
    { 2, "MDL_obj_02", 2, "DMY_floor_02pos", 100000.0f },
    { 2, "MDL_obj_03", 2, "DMY_floor_03pos", 100000.0f },
    { 2, "MDL_obj_04", 2, "DMY_floor_04pos", 100000.0f },
    { 2, "MDL_obj_05", 2, "DMY_floor_05pos", 100000.0f },
    { 2, "MDL_sr2wep1", 2, "DMY_sr2wep1pos", 100000.0f },
    { 2, "MDL_sr2mag1", 2, "DMY_sr2mag1pos", 100000.0f },
    { 2, "MDL_sr2fai1", 2, "DMY_sr2fai1pos", 100000.0f },
    { 2, "MDL_sr2ite1", 2, "DMY_sr2ite1pos", 100000.0f },
    { 2, "MDL_sr2sav1", 2, "DMY_sr2sav1pos", 100000.0f },
    { 3, "MDL_obj2_01", 2, "DMY_floor_01pos", 100000.0f },
    { 3, "MDL_obj2_02", 2, "DMY_floor_02pos", 100000.0f },
    { 3, "MDL_obj2_03", 2, "DMY_floor_03pos", 100000.0f },
    { 3, "MDL_obj2_04", 2, "DMY_floor_04pos", 100000.0f },
    { 3, "MDL_obj2_05", 2, "DMY_floor_05pos", 100000.0f },
};

STATIC_OBJ_INFO RT_OBJTABLE02[9] =
{
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_1pos", 100000.0f },
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_2pos", 100000.0f },
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_3pos", 100000.0f },
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_4pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_1pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_2pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_3pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_4pos", 100000.0f },
    { 3, "CMP_sr2bal1", "ANM_sr2bal1a", 0, 0, 100000.0f },
};

LIGHT_INFO town02Light[6] =
{
    { 0, "LGT_sr2lig1" },
    { 1, "LGT_sr2omn01" },
    { 1, "LGT_sr2omn02" },
    { 1, "LGT_sr2omn03" },
    { 1, "LGT_sr2omn04" },
    { 1, "LGT_sr2omn05" },
};

ICONPOS RT02ICONPOS[6] =
{
    { 65, 58, 231, 120, -1, -1, -1, -1, 128 },
    { 110, 84, 231, 96, -1, -1, -1, -1, 128 },
    { 116, 167, 231, 48, -1, -1, -1, -1, 128 },
    { 84, 155, 231, 24, -1, -1, -1, -1, 128 },
    { 16, 120, 231, 72, -1, -1, -1, -1, 128 },
    { 46, 108, 231, 0, -1, -1, -1, -1, 128 },
};

/*
================
ROOTTOWN02::ROOTTOWN02
================
*/
#ifdef NON_MATCHING // 004240c0 __ct__10ROOTTOWN02Fv OPEN: 36 of 967 words, size: retail builds the texture chunk through a ccTexChunk( index, clutIndex, desc ) constructor (null test around Init) that libcc3d.h does not declare; with it added this body and its uninit row are exact
ROOTTOWN02::ROOTTOWN02()
{
    int i;
    int r;
    int g;
    int b;
    ccObj *obj;
    float amb[4];
    ccDistantLight *dist;
    ccOmniLight *omni;
    float pos[4] = { 0.0f, 4200.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
    ccTexChunk *texc;

    townCode = 1;
    cloudFlag = 0;
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->SetViewFrame( 340.0f, 36.0f, 160.0f, 160.0f );
    mapw = 140;
    maph = 256;
    stepw = 1.28f;
    steph = 1.296f;
    if ( saveData->crisis )
    {
        ccs = ccStream::GetCCSAdrs( "town02d" );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( "town02" );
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
    for ( i = 0; i < sizeof( RT_MODELTABLE02 ) / sizeof( RT_MODELTABLE02[0] ); i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &RT_MODELTABLE02[i] );
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE02 ) / sizeof( RT_OBJTABLE02[0] ); i++ )
    {
        anmArray[i] = new STATICOBJECT( ccs, &RT_OBJTABLE02[i] );
    }
    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;
    bg2[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2bac1" ) );
    bg2[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2clo_1_1" ) );
    bg2[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2clo_1_2" ) );
    bg2[3] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2sun1" ) );
    bg2[0]->SetFogSw( 0 );
    bg2[1]->SetFogSw( 0 );
    bg2[2]->SetFogSw( 0 );
    bg2[3]->SetFogSw( 0 );
    if ( saveData->crisis )
    {
        cbg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2dat1_1" ) );
        cbg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2dat1_2" ) );
        cbg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr2dat1_3" ) );
        cbg[0]->SetFogSw( 0 );
        cbg[1]->SetFogSw( 0 );
        cbg[2]->SetFogSw( 0 );
    }
    if ( saveData->crisis )
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town02d", "TEX_sr2map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town02d", "TEX_sr2map1", 1 );
    }
    else
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town02", "TEX_sr2map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town02", "TEX_sr2map1", 1 );
    }
    map[2] = new ccMask( 6, 6 );
    SetSpriteLayer( map[2], fontLayer );
    map[2]->SetTex( "xallow0", "TEX_xallow0", 1 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr2bac1a", 0 ), 0 );
    lgtAnm->GetLight( town02Light[0].lightName );
    lgtAnm->Animate();
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( town02Light ) / sizeof( town02Light[0] ); i++ )
    {
        switch ( town02Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( town02Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( town02Light[i].lightName );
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
    lensflare = new LENSFLARE( effccs );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i] = new CLOUD;
    }
    waterAnm[0] = new ccAnm;
    waterAnm[0]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr2wat1a", 0 ), 0 );
    waterAnm[0]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_sr2wat00", 0 );
    obj->Duplicate( 0x2008 );
    waterAnm[1] = new ccAnm;
    waterAnm[1]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr2wat1a", 0 ), 0 );
    waterAnm[1]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[1]->GetSubstAdrsF( "OBJ_sr2wat00", 0 );
    obj->Duplicate( 0x2000 );
    waterAnm[2] = new ccAnm;
    waterAnm[2]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr2wat1a", 0 ), 0 );
    waterAnm[2]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[2]->GetSubstAdrsF( "OBJ_sr2wat00", 0 );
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
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_sr2wat00", 0 );
    texc = texChunk;
    if ( obj->model )
    {
        obj->model->ChangeTex( texc, (ccTexChunk *)0 );
    }
}
#endif

/*
================
ROOTTOWN02::~ROOTTOWN02
================
*/
ROOTTOWN02::~ROOTTOWN02()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    delete lensflare;
    for ( i = 0; i < 25; i++ )
    {
        delete cloud[i];
    }
    for ( i = 0; i < 3; i++ )
    {
        delete waterAnm[i];
    }
    delete texChunk;
}

/*
================
ROOTTOWN02::DrawBG
================
*/
#ifdef NON_MATCHING // 00425130 DrawBG__10ROOTTOWN02Fv OPEN: 10 of 243 words, register only: after the vftoi12 conversions retail does qmfc2 into a0 and sign-extends in place, this build does qmfc2 into v1 (TOBJ::Move's wall)
void ROOTTOWN02::DrawBG()
{
    ccDummyPosChunk *dmy;
    ccMaterial *mat;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float v2 = 0.0f;
    static float v[2];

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
    mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr2clo_1", 0 );
    mat->v = ccTexCoordI12( v[0] ) - mat->chunk->cropV;
    mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr2clo_2", 0 );
    mat->v = ccTexCoordI12( v[1] ) - mat->chunk->cropV;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ccLayer::active = worldman->bgLayer[0];
    bg2[0]->SetMatrix_PosRotZYX( pos, rot );
    bg2[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
    dmy = (ccDummyPosChunk *)ccs->GetChunkAdrsF( "DMY_sr2lig_1point", 0 );
    bg2[3]->SetMatrix_PosRotZYX( dmy->pos, rot );
    bg2[3]->Draw();
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    worldman->SetActiveLayer( 3 );
    bg2[1]->SetMatrix_PosRotZYX( pos, rot );
    bg2[1]->Draw();
    bg2[2]->SetMatrix_PosRotZYX( pos, rot );
    bg2[2]->Draw();
    if ( saveData->crisis )
    {
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr2dat1_2", 0 );
        mat->u = ccTexCoordI12( v2 ) - mat->chunk->cropU;
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr2dat1_3", 0 );
        mat->u = ccTexCoordI12( v2 ) - mat->chunk->cropU;
        mat->v = ccTexCoordI12( v2 ) - mat->chunk->cropV;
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
ROOTTOWN02::DrawObj
================
*/
void ROOTTOWN02::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE02 ) / sizeof( RT_MODELTABLE02[0] ); i++ )
    {
        if ( modelArray[i]->type == 2 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE02 ) / sizeof( RT_OBJTABLE02[0] ); i++ )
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
ROOTTOWN02::DrawObj2
================
*/
void ROOTTOWN02::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE02 ) / sizeof( RT_MODELTABLE02[0] ); i++ )
    {
        if ( modelArray[i]->type == 3 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < sizeof( RT_OBJTABLE02 ) / sizeof( RT_OBJTABLE02[0] ); i++ )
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
ROOTTOWN02::DrawFloor
================
*/
void ROOTTOWN02::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE02 ) / sizeof( RT_MODELTABLE02[0] ); i++ )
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
ROOTTOWN02::DrawMap
================
*/
#ifdef NON_MATCHING // 00425760 DrawMap__10ROOTTOWN02Fv OPEN: 147 of 975 words, register/schedule: same operations; the float constants of the icon positions load after their operand where retail loads them first (the uninitialized byte, no set found yet), and the RT02ICONPOS x test sits in a0 where retail has a2
void ROOTTOWN02::DrawMap()
{
    float direc[4];
    float pos[4];
    int i;
    int addy = 0;
    int cy = ( maph - 160 ) / 2;
    float x;
    float y;
    int bx1;
    int bx2;
    int by1;
    int by2;
    int py;
    int px;
    int alpha2;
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
        SetSpritePos( map[2], 340.0f + x + 68.0f, 36.0f + 80.0f + y - 14.0f );
        SetSpriteRot( map[2], direc[2] );
        SetSpriteCenter( map[2], -8.0f, -10.0f );
        SetSpriteAlpha( map[2], alpha );
        map[2]->MakePacketS( 0, 1 );
        px = (int)( 340.0f + x + 68.0f );
        py = (int)( 36.0f + 80.0f + y - 14.0f );
        SetSpriteCenter( map[1], 0.0f, 0.0f );
        for ( i = 0; i < sizeof( RT02ICONPOS ) / sizeof( RT02ICONPOS[0] ); i++ )
        {
            if ( cy + addy < RT02ICONPOS[i].y )
            {
                SetSpriteTexel( map[1], 164, 0 );
                SetSpriteSrcSize( map[1], 54, 59 );
                SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                if ( RT02ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT02ICONPOS[i].x, 36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f );
                    RT02ICONPOS[i].tmpx = 340.0f + RT02ICONPOS[i].x;
                    RT02ICONPOS[i].tmpy = 36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT02ICONPOS[i].x + 6.0f - 54.0f,
                                  36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f );
                    RT02ICONPOS[i].tmpx = 340.0f + RT02ICONPOS[i].x + 6.0f - 54.0f;
                    RT02ICONPOS[i].tmpy = 36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f;
                    map[1]->ctrl |= 0x20;
                }
                bx1 = RT02ICONPOS[i].tmpx;
                by1 = RT02ICONPOS[i].tmpy + 10;
                bx2 = bx1 + 54;
                by2 = by1 + 39;
                if ( bx1 <= px && px <= bx2 && by1 <= py && py <= by2 )
                {
                    alpha2 = 64;
                }
                else
                {
                    alpha2 = 128;
                }
                if ( alpha2 == 128 )
                {
                    SetSpriteAlpha( map[1], RT02ICONPOS[i].alpha );
                }
                else
                {
                    SetSpriteAlpha( map[1], alpha2 );
                }
                map[1]->MakePacket( 0, 1 );
                ClearSpriteCtrl( map[1], 0x20 );
                SetSpriteTexel( map[1], RT02ICONPOS[i].u, RT02ICONPOS[i].v );
                SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                SetSpriteSrcSize( map[1], 25, 24 );
                if ( RT02ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT02ICONPOS[i].x + 15.0f,
                                  36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT02ICONPOS[i].tmpx2 = 340.0f + RT02ICONPOS[i].x + 15.0f;
                    RT02ICONPOS[i].tmpy2 = 36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT02ICONPOS[i].x + 15.0f - 54.0f + 6.0f,
                                  36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT02ICONPOS[i].tmpx2 = 340.0f + RT02ICONPOS[i].x + 15.0f - 54.0f + 6.0f;
                    RT02ICONPOS[i].tmpy2 = 36.0f + RT02ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                if ( alpha2 == 128 )
                {
                    SetSpriteAlpha( map[1], RT02ICONPOS[i].alpha );
                }
                else
                {
                    SetSpriteAlpha( map[1], alpha2 );
                }
                map[1]->MakePacket( 0, 1 );
                if ( RT02ICONPOS[i].alpha != 128 )
                {
                    RT02ICONPOS[i].alpha += 4;
                    if ( RT02ICONPOS[i].alpha > 128 )
                    {
                        RT02ICONPOS[i].alpha = 128;
                    }
                }
            }
            else
            {
                if ( RT02ICONPOS[i].alpha != 0 && RT02ICONPOS[i].tmpx != -1 )
                {
                    SetSpriteTexel( map[1], 164, 0 );
                    SetSpriteSrcSize( map[1], 54, 59 );
                    SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                    SetSpritePosInt( map[1], RT02ICONPOS[i].tmpx, RT02ICONPOS[i].tmpy );
                    SetSpriteAlpha( map[1], RT02ICONPOS[i].alpha );
                    if ( RT02ICONPOS[i].x > mapw / 2 )
                    {
                        ClearSpriteCtrl( map[1], 0x20 );
                    }
                    else
                    {
                        map[1]->ctrl |= 0x20;
                    }
                    map[1]->MakePacket( 0, 1 );
                    ClearSpriteCtrl( map[1], 0x20 );
                    SetSpriteTexel( map[1], RT02ICONPOS[i].u, RT02ICONPOS[i].v );
                    SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                    SetSpriteSrcSize( map[1], 25, 24 );
                    SetSpritePosInt( map[1], RT02ICONPOS[i].tmpx2, RT02ICONPOS[i].tmpy2 );
                    SetSpriteAlpha( map[1], RT02ICONPOS[i].alpha );
                    map[1]->MakePacket( 0, 1 );
                    RT02ICONPOS[i].alpha -= 4;
                    if ( RT02ICONPOS[i].alpha < 0 )
                    {
                        RT02ICONPOS[i].alpha = 0;
                    }
                }
                else
                {
                    RT02ICONPOS[i].alpha = 0;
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
ROOTTOWN02::Draw
================
*/
void ROOTTOWN02::Draw()
{
    float camPos[4];
    ccObj *obj;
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
    SetAnmUV( waterAnm[1], u, 0.0f, 2 );
    SetAnmUV( waterAnm[2], 0.0f, u, 1 );
    worldman->SetActiveLayer( 3 );
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_sr2wat00", 0 );
    waterUVModifi2( obj, camPos, 32000.0f );
    waterAnm[2]->Animate();
    waterAnm[2]->Draw();
    waterAnm[1]->Animate();
    waterAnm[1]->Draw();
    worldman->SetActiveLayer( 1 );
    waterAnm[0]->Animate();
    waterAnm[0]->Draw();
    worldman->objLayer->MakePacketDrawBuffTrans( texChunk );
    u += 0.005f;
    if ( u >= 1.0f )
    {
        u = 0.0f;
    }
    DrawBG();
    worldman->SetActiveLayer( 1 );
    DrawObj2();
    DrawObj();
    DrawFloor();
    DrawMap();
    for ( i = 0; i < sizeof( RT_MODELTABLE02 ) / sizeof( RT_MODELTABLE02[0] ); i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 3 );
    lensflare->Draw( ccs, "DMY_sr2lig_1point", 0 );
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


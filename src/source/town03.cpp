// town03.cpp -- ROOTTOWN03: a root town with an airship: backdrop, water, drawing and minimap

#include <math.h>

#include "source/town03.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/sndlib.h"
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

static AIRSHIP *town03Ship;

STATIC_MODEL_INFO RT_MODELTABLE03[34] =
{
    { 1, "MDL_sr3flo1_1", 2, "DMY_sr3flo1_1pos", 100000.0f },
    { 1, "MDL_sr3flo1_2", 2, "DMY_sr3flo1_2pos", 100000.0f },
    { 1, "MDL_sr3flo1_3", 2, "DMY_sr3flo1_3pos", 100000.0f },
    { 1, "MDL_sr3flo1_4", 2, "DMY_sr3flo1_4pos", 100000.0f },
    { 1, "MDL_sr3flo2_1", 2, "DMY_sr3flo1_1pos", 100000.0f },
    { 1, "MDL_sr3flo2_2", 2, "DMY_sr3flo1_2pos", 100000.0f },
    { 1, "MDL_sr3flo2_3", 2, "DMY_sr3flo1_3pos", 100000.0f },
    { 1, "MDL_sr3flo2_4", 2, "DMY_sr3flo1_4pos", 100000.0f },
    { 2, "MDL_sr3wep1", 2, "DMY_sr3wep1pos", 100000.0f },
    { 2, "MDL_sr3mag1", 2, "DMY_sr3mag1pos", 100000.0f },
    { 2, "MDL_sr3fai1", 2, "DMY_sr3fai1pos", 100000.0f },
    { 2, "MDL_sr3ite1", 2, "DMY_sr3ite1pos", 100000.0f },
    { 2, "MDL_sr3sav1", 2, "DMY_sr3sav1pos", 100000.0f },
    { 3, "MDL_sr3oba1_1", 2, "DMY_sr3oba1_1pos", 100000.0f },
    { 3, "MDL_sr3oba1_2", 2, "DMY_sr3oba1_2pos", 100000.0f },
    { 3, "MDL_sr3oba1_3", 2, "DMY_sr3oba1_3pos", 100000.0f },
    { 3, "MDL_sr3oba1_4", 2, "DMY_sr3oba1_4pos", 100000.0f },
    { 3, "MDL_sr3oba2_1", 2, "DMY_sr3oba1_1pos", 100000.0f },
    { 3, "MDL_sr3oba2_2", 2, "DMY_sr3oba1_2pos", 100000.0f },
    { 3, "MDL_sr3oba2_3", 2, "DMY_sr3oba1_3pos", 100000.0f },
    { 3, "MDL_sr3oba2_4", 2, "DMY_sr3oba1_4pos", 100000.0f },
    { 2, "MDL_sr3obj1_1", 2, "DMY_sr3obj1_1pos", 100000.0f },
    { 2, "MDL_sr3obj1_2", 2, "DMY_sr3obj1_2pos", 100000.0f },
    { 2, "MDL_sr3obj2_2", 2, "DMY_sr3obj1_2pos", 100000.0f },
    { 0, "MDL_sr3ray1_1", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray1_2", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray1_3", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray1_4", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray1_5", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray2_1", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray2_2", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray2_3", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray2_4", 0, 0, 100000.0f },
    { 0, "MDL_sr3ray2_5", 0, 0, 100000.0f },
};

LIGHT_INFO town03Light[12] =
{
    { 0, "LGT_sr3lig1" },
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
};

ICONPOS RT03ICONPOS[6] =
{
    { 86, 160, 231, 120, -1, -1, -1, -1, 128 },
    { 112, 98, 231, 96, -1, -1, -1, -1, 128 },
    { 49, 74, 231, 48, -1, -1, -1, -1, 128 },
    { 49, 181, 231, 24, -1, -1, -1, -1, 128 },
    { 86, 49, 231, 72, -1, -1, -1, -1, 128 },
    { 11, 98, 231, 0, -1, -1, -1, -1, 128 },
};

/*
================
AIRSHIP::AIRSHIP
================
*/
AIRSHIP::AIRSHIP( ccStream *ccs )
{
    ccDummyPosChunk *dmy;

    smokeCnt = 0;
    smokeSleep = 1;
    isMove = 1;
    turn = 0;
    speed = 0.0f;
    point = 0;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    sleep = 0;
    sleep2 = 0;
    dmy = (ccDummyPosChunk *)ccs->GetChunk( "DMY_marker69" );
    sceVu0CopyVector( target[0], dmy->pos );
    sceVu0CopyVector( startPos, dmy->pos );
    sceVu0CopyVector( pos, dmy->pos );
    dmy = (ccDummyPosChunk *)ccs->GetChunk( "DMY_marker70" );
    sceVu0CopyVector( target[1], dmy->pos );
    sceVu0CopyVector( goalPos, dmy->pos );
    dmy = (ccDummyPosChunk *)ccs->GetChunk( "DMY_marker71" );
    sceVu0CopyVector( target[2], dmy->pos );
    dmy = (ccDummyPosChunk *)ccs->GetChunk( "DMY_marker72" );
    sceVu0CopyVector( target[3], dmy->pos );
    sceVu0SubVector( dist, goalPos, pos );
    ship[0] = new ccAnm;
    ship[0]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sr3shi01_a" ), 0 );
}

/*
================
AIRSHIP::Move
================
*/
void AIRSHIP::Move()
{
    float m[4][4];
    float add[4];
    float smokePos[4];
    float pos2[4];

    pos[2] = -500.0f;
    ship[0]->SetMatrix_PosRotXYZ( pos, rot );
    ship[0]->Animate();
    pos[2] = 0.0f;
    if ( sleep )
    {
        sleep--;
        switch ( turn )
        {
        case 0:
            rot[2] -= 0.010471975f;
            if ( sleep == 0 )
            {
                rot[2] = 0.0f;
            }
            break;
        case 1:
            rot[2] += -0.0052359877f;
            if ( sleep == 0 )
            {
                rot[2] = -1.5707964f;
            }
            break;
        case 2:
            rot[2] += -0.0052359877f;
            if ( sleep == 0 )
            {
                rot[2] = 3.1415927f;
            }
            break;
        case 3:
            rot[2] += -0.010471975f;
            if ( sleep == 0 )
            {
                rot[2] = 0.0f;
            }
            break;
        case 4:
            rot[2] -= -0.0052359877f;
            if ( sleep == 0 )
            {
                rot[2] = 1.5707964f;
            }
            break;
        case 5:
            rot[2] -= -0.0052359877f;
            if ( sleep == 0 )
            {
                rot[2] = 3.1415927f;
            }
            break;
        }
        if ( sleep == 0 )
        {
            sleep2 = 300;
        }
        return;
    }
    if ( sleep2 )
    {
        sleep2--;
        if ( smokeSleep == 0 )
        {
            smokePos[0] = -180.0f;
            smokePos[1] = 500.0f;
            smokePos[2] = 900.0f;
            pos2[0] = -2.0f;
            pos2[1] = 1.0f;
            pos2[2] = -8.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( smokePos, m, smokePos );
            sceVu0ApplyMatrix( pos2, m, pos2 );
            sceVu0AddVector( smokePos, smokePos, pos );
            effSmokeN( smokePos, pos2, fieldrand( 3 ) + 3, fieldrand( 40 ) + 40, 0x6d, 0x200, 0x20 );
            smokePos[0] = 180.0f;
            smokePos[1] = 500.0f;
            smokePos[2] = 900.0f;
            pos2[0] = 2.0f;
            pos2[1] = 1.0f;
            pos2[2] = -8.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( smokePos, m, smokePos );
            sceVu0ApplyMatrix( pos2, m, pos2 );
            sceVu0AddVector( smokePos, smokePos, pos );
            effSmokeN( smokePos, pos2, fieldrand( 3 ) + 3, fieldrand( 40 ) + 40, 0x6d, 0x200, 0x20 );
            ccSeOn3D( 235, pos );
            smokeSleep = fieldrand( 8 ) + 6;
        }
        else
        {
            smokeSleep--;
        }
        return;
    }
    speed = 0.0005f + speed;
    if ( speed >= 1.0f )
    {
        speed = 0.0f;
        sceVu0CopyVector( pos, goalPos );
        sleep = 300;
        turn++;
        if ( turn == 6 )
        {
            turn = 0;
        }
        switch ( turn )
        {
        case 0:
            sceVu0CopyVector( startPos, target[0] );
            sceVu0CopyVector( goalPos, target[1] );
            break;
        case 1:
            sceVu0CopyVector( startPos, target[1] );
            sceVu0CopyVector( goalPos, target[2] );
            break;
        case 2:
            sceVu0CopyVector( startPos, target[2] );
            sceVu0CopyVector( goalPos, target[3] );
            break;
        case 3:
            sceVu0CopyVector( startPos, target[3] );
            sceVu0CopyVector( goalPos, target[2] );
            break;
        case 4:
            sceVu0CopyVector( startPos, target[2] );
            sceVu0CopyVector( goalPos, target[1] );
            break;
        case 5:
            sceVu0CopyVector( startPos, target[1] );
            sceVu0CopyVector( goalPos, target[0] );
            break;
        }
        sceVu0SubVector( dist, goalPos, pos );
    }
    else
    {
        sceVu0ScaleVector( add, dist, speed );
        sceVu0AddVector( pos, add, startPos );
        if ( smokeSleep == 0 )
        {
            smokePos[0] = -180.0f;
            smokePos[1] = 500.0f;
            smokePos[2] = 900.0f;
            pos2[0] = -2.0f;
            pos2[1] = 3.0f;
            pos2[2] = 5.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( smokePos, m, smokePos );
            sceVu0ApplyMatrix( pos2, m, pos2 );
            sceVu0AddVector( smokePos, smokePos, pos );
            effSmokeN( smokePos, pos2, fieldrand( 3 ) + 3, fieldrand( 40 ) + 40, 0x6d, 0x200, 0x20 );
            smokePos[0] = 180.0f;
            smokePos[1] = 500.0f;
            smokePos[2] = 900.0f;
            pos2[0] = 2.0f;
            pos2[1] = 3.0f;
            pos2[2] = 5.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( smokePos, m, smokePos );
            sceVu0ApplyMatrix( pos2, m, pos2 );
            sceVu0AddVector( smokePos, smokePos, pos );
            effSmokeN( smokePos, pos2, fieldrand( 3 ) + 3, fieldrand( 40 ) + 40, 0x6d, 0x200, 0x20 );
            smokeSleep = fieldrand( 8 ) + 6;
        }
        else
        {
            smokeSleep--;
        }
    }
}

/*
================
ROOTTOWN03::ROOTTOWN03
================
*/
#ifdef NON_MATCHING // 004274f0 __ct__10ROOTTOWN03Fv OPEN: 43 of 915 words, size: retail builds the texture chunk through a ccTexChunk( index, clutIndex, desc ) constructor (null test around Init) that libcc3d.h does not declare; with it added this body and its uninit row are exact
ROOTTOWN03::ROOTTOWN03()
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

    townCode = 2;
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->SetViewFrame( 340.0f, 36.0f, 160.0f, 160.0f );
    map[0] = 0;
    map[1] = 0;
    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;
    mapw = 140;
    maph = 256;
    stepw = 1.02f;
    steph = 1.013f;
    if ( saveData->crisis )
    {
        ccs = ccStream::GetCCSAdrs( "town03d" );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( "town03" );
    }
    town03Ship = new AIRSHIP( ccs );
    r = 12;
    g = 20;
    b = 20;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    ccSetFog( 3000.0f, 15000.0f, 85.0f, fogcolor );
    ccSetBGColor( ccSys, fogcolor );
    for ( i = 0; i < 50; i++ )
    {
        modelArray[i] = 0;
    }
    for ( i = 0; i < 15; i++ )
    {
        anmArray[i] = 0;
    }
    for ( i = 0; i < sizeof( RT_MODELTABLE03 ) / sizeof( RT_MODELTABLE03[0] ); i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &RT_MODELTABLE03[i] );
    }
    bg2[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3bac1" ) );
    bg2[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3bac2" ) );
    bg2[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3mou1" ) );
    bg2[3] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3mou2" ) );
    bg2[0]->SetFogSw( 0 );
    bg2[1]->SetFogSw( 0 );
    bg2[2]->SetFogSw( 0 );
    bg2[3]->SetFogSw( 0 );
    if ( saveData->crisis )
    {
        cbg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3dat1_1" ) );
        cbg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3dat1_2" ) );
        cbg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_sr3dat1_3" ) );
        cbg[0]->SetFogSw( 0 );
        cbg[1]->SetFogSw( 0 );
        cbg[2]->SetFogSw( 0 );
    }
    if ( saveData->crisis )
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town03d", "TEX_sr3map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town03d", "TEX_sr3map1", 1 );
    }
    else
    {
        map[0] = new ccMask( 128, 32 );
        SetSpriteLayer( map[0], worldman->mapLayer );
        map[0]->SetTex( "town03", "TEX_sr3map1", 1 );
        map[1] = new ccMask( 128, 32 );
        SetSpriteLayer( map[1], fontLayer );
        map[1]->SetTex( "town03", "TEX_sr3map1", 1 );
    }
    map[2] = new ccMask( 6, 6 );
    SetSpriteLayer( map[2], worldman->mapLayer );
    map[2]->SetTex( "xallow0", "TEX_xallow0", 1 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr3bac1a", 0 ), 0 );
    lgtAnm->GetLight( town03Light[0].lightName );
    lgtAnm->Animate();
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( town03Light ) / sizeof( town03Light[0] ); i++ )
    {
        switch ( town03Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( town03Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( town03Light[i].lightName );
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
    waterAnm[0] = new ccAnm;
    waterAnm[0]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr3wat1a", 0 ), 0 );
    waterAnm[0]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_sr3wat00", 0 );
    obj->Duplicate( 0x2008 );
    waterAnm[1] = new ccAnm;
    waterAnm[1]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr3wat1a", 0 ), 0 );
    waterAnm[1]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[1]->GetSubstAdrsF( "OBJ_sr3wat00", 0 );
    obj->Duplicate( 0x2000 );
    waterAnm[2] = new ccAnm;
    waterAnm[2]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_sr3wat1a", 0 ), 0 );
    waterAnm[2]->SetFogSw( 0 );
    obj = (ccObj *)waterAnm[2]->GetSubstAdrsF( "OBJ_sr3wat00", 0 );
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
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_sr3wat00", 0 );
    texc = texChunk;
    if ( obj->model )
    {
        obj->model->ChangeTex( texc, (ccTexChunk *)0 );
    }
}
#endif

/*
================
ROOTTOWN03::~ROOTTOWN03
================
*/
ROOTTOWN03::~ROOTTOWN03()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    for ( i = 0; i < 3; i++ )
    {
        delete waterAnm[i];
    }
    delete texChunk;
    delete town03Ship;
}

/*
================
ROOTTOWN03::DrawBG
================
*/
#ifdef NON_MATCHING // 00428470 DrawBG__10ROOTTOWN03Fv OPEN: 6 of 161 words, register only: after the vftoi12 conversions retail does qmfc2 into a0 and sign-extends in place, this build does qmfc2 into v1 (TOBJ::Move's wall)
void ROOTTOWN03::DrawBG()
{
    ccMaterial *mat;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int i;
    static float v[2];

    v[0] += 0.001f;
    v[1] += 0.002f;
    if ( v[0] > 1.0f )
    {
        v[0] = 0.0f;
    }
    if ( v[1] > 1.0f )
    {
        v[1] = 0.0f;
    }
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    for ( i = 0; i < 4; i++ )
    {
        ccLayer::active = worldman->bgLayer[i];
        bg2[i]->SetMatrix_PosRotZYX( pos, rot );
        bg2[i]->Draw();
    }
    if ( saveData->crisis )
    {
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr3dat1_2", 0 );
        mat->u = ccTexCoordI12( v[1] ) - mat->chunk->cropU;
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sr3dat1_3", 0 );
        mat->u = ccTexCoordI12( v[1] ) - mat->chunk->cropU;
        mat->v = ccTexCoordI12( v[1] ) - mat->chunk->cropV;
        ccLayer::active = worldman->bgLayer[4];
        cbg[0]->SetMatrix_PosRotZYX( pos, rot );
        cbg[0]->Draw();
        ccLayer::active = worldman->bgLayer[5];
        cbg[1]->SetMatrix_PosRotZYX( pos, rot );
        cbg[1]->Draw();
        ccLayer::active = worldman->bgLayer[6];
        cbg[2]->SetMatrix_PosRotZYX( pos, rot );
        cbg[2]->Draw();
    }
}
#endif

/*
================
ROOTTOWN03::DrawObj
================
*/
void ROOTTOWN03::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE03 ) / sizeof( RT_MODELTABLE03[0] ); i++ )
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
ROOTTOWN03::DrawObj2
================
*/
void ROOTTOWN03::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < sizeof( RT_MODELTABLE03 ) / sizeof( RT_MODELTABLE03[0] ); i++ )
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
ROOTTOWN03::DrawFloor
================
*/
void ROOTTOWN03::DrawFloor()
{
    floorTexGrp->LockBlt();
    modelArray[0]->Draw();
    modelArray[1]->Draw();
    modelArray[2]->Draw();
    modelArray[3]->Draw();
    modelArray[4]->Draw();
    modelArray[5]->Draw();
    modelArray[6]->Draw();
    modelArray[7]->Draw();
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
ROOTTOWN03::DrawMap
================
*/
#ifdef NON_MATCHING // 004288f0 DrawMap__10ROOTTOWN03Fv OPEN: 678 of 1014 words, register/schedule: same calls and branches; s-registers rotated (retail i in s7, alpha in s3, cy in s2) and the icon positions' float constants load after their operand
void ROOTTOWN03::DrawMap()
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
        x += 16.0f;
        y = -1.0f * pos[1];
        y /= 100.0f;
        y *= steph;
        y += 46.0f;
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
        SetSpriteCenter( map[1], 0.0f, 0.0f );
        for ( i = 0; i < sizeof( RT03ICONPOS ) / sizeof( RT03ICONPOS[0] ); i++ )
        {
            if ( cy + addy < RT03ICONPOS[i].y )
            {
                SetSpriteTexel( map[1], 164, 0 );
                SetSpriteSrcSize( map[1], 54, 59 );
                SetSpriteCenter( map[0], -27.0f, -29.0f );
                SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                if ( i == 3 )
                {
                    SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                    map[1]->ctrl |= 0x20;
                    map[1]->ctrl |= 0x40;
                }
                else
                {
                    ClearSpriteCtrl( map[1], 0x20 );
                    ClearSpriteCtrl( map[1], 0x40 );
                }
                if ( RT03ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT03ICONPOS[i].x, 36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f );
                    RT03ICONPOS[i].tmpx = 340.0f + RT03ICONPOS[i].x;
                    RT03ICONPOS[i].tmpy = 36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f;
                }
                else
                {
                    SetSpritePos( map[1], 340.0f + RT03ICONPOS[i].x + 6.0f - 54.0f,
                                  36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f );
                    RT03ICONPOS[i].tmpx = 340.0f + RT03ICONPOS[i].x + 6.0f - 54.0f;
                    RT03ICONPOS[i].tmpy = 36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f;
                    map[1]->ctrl |= 0x20;
                }
                SetSpriteAlpha( map[1], RT03ICONPOS[i].alpha );
                map[1]->MakePacket( 0, 1 );
                ClearSpriteCtrl( map[1], 0x20 );
                SetSpriteTexel( map[1], RT03ICONPOS[i].u, RT03ICONPOS[i].v );
                SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                SetSpriteSrcSize( map[1], 25, 24 );
                ClearSpriteCtrl( map[1], 0x20 );
                ClearSpriteCtrl( map[1], 0x40 );
                if ( RT03ICONPOS[i].x > mapw / 2 )
                {
                    SetSpritePos( map[1], 340.0f + RT03ICONPOS[i].x + 15.0f,
                                  36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    RT03ICONPOS[i].tmpx2 = 340.0f + RT03ICONPOS[i].x + 15.0f;
                    RT03ICONPOS[i].tmpy2 = 36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                else
                {
                    if ( i == 3 )
                    {
                        SetSpritePos( map[1], 340.0f + RT03ICONPOS[i].x + 15.0f - 54.0f + 6.0f,
                                      36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f + 14.0f + 6.0f );
                    }
                    else
                    {
                        SetSpritePos( map[1], 340.0f + RT03ICONPOS[i].x + 15.0f - 54.0f + 6.0f,
                                      36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f + 14.0f );
                    }
                    RT03ICONPOS[i].tmpx2 = 340.0f + RT03ICONPOS[i].x + 15.0f - 54.0f + 6.0f;
                    RT03ICONPOS[i].tmpy2 = 36.0f + RT03ICONPOS[i].y - cy - addy - 59.0f + 14.0f;
                }
                SetSpriteAlpha( map[1], RT03ICONPOS[i].alpha );
                map[1]->MakePacket( 0, 1 );
                if ( RT03ICONPOS[i].alpha != 128 )
                {
                    RT03ICONPOS[i].alpha += 4;
                    if ( RT03ICONPOS[i].alpha > 128 )
                    {
                        RT03ICONPOS[i].alpha = 128;
                    }
                }
            }
            else
            {
                if ( RT03ICONPOS[i].alpha != 0 && RT03ICONPOS[i].tmpx != -1 )
                {
                    SetSpriteTexel( map[1], 164, 0 );
                    SetSpriteSrcSize( map[1], 54, 59 );
                    SetSpriteDrawSize( map[1], 54.0f, 59.0f );
                    SetSpritePosInt( map[1], RT03ICONPOS[i].tmpx, RT03ICONPOS[i].tmpy );
                    SetSpriteAlpha( map[1], RT03ICONPOS[i].alpha );
                    if ( RT03ICONPOS[i].x > mapw / 2 )
                    {
                        ClearSpriteCtrl( map[1], 0x20 );
                    }
                    else
                    {
                        map[1]->ctrl |= 0x20;
                    }
                    map[1]->MakePacket( 0, 1 );
                    ClearSpriteCtrl( map[1], 0x20 );
                    SetSpriteTexel( map[1], RT03ICONPOS[i].u, RT03ICONPOS[i].v );
                    SetSpriteDrawSize( map[1], 25.0f, 24.0f );
                    SetSpriteSrcSize( map[1], 25, 24 );
                    SetSpritePosInt( map[1], RT03ICONPOS[i].tmpx2, RT03ICONPOS[i].tmpy2 );
                    SetSpriteAlpha( map[1], RT03ICONPOS[i].alpha );
                    map[1]->MakePacket( 0, 1 );
                    RT03ICONPOS[i].alpha -= 4;
                    if ( RT03ICONPOS[i].alpha < 0 )
                    {
                        RT03ICONPOS[i].alpha = 0;
                    }
                }
                else
                {
                    RT03ICONPOS[i].alpha = 0;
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
ROOTTOWN03::Draw
================
*/
void ROOTTOWN03::Draw()
{
    float camPos[4];
    int i;
    ccObj *obj;
    static float u = 0.0f;

    worldman->SetActiveLayer( 1 );
    SetAnmUV( waterAnm[1], u, 0.0f, 2 );
    SetAnmUV( waterAnm[2], 0.0f, u, 1 );
    cameraGetPos( camPos, camID );
    worldman->SetActiveLayer( 3 );
    obj = (ccObj *)waterAnm[0]->GetSubstAdrsF( "OBJ_sr3wat00", 0 );
    waterUVModifi2( obj, camPos, 32000.0f );
    worldman->SetActiveLayer( 1 );
    waterAnm[0]->Animate();
    waterAnm[0]->Draw();
    worldman->objLayer->MakePacketDrawBuffTrans( texChunk );
    town03Ship->Move();
    town03Ship->ship[0]->Draw();
    DrawBG();
    worldman->SetActiveLayer( 2 );
    DrawObj2();
    DrawObj();
    DrawFloor();
    modelArray[29]->DrawWithOutFog();
    modelArray[30]->DrawWithOutFog();
    modelArray[31]->DrawWithOutFog();
    modelArray[32]->DrawWithOutFog();
    modelArray[33]->DrawWithOutFog();
    for ( i = 0; i < sizeof( RT_MODELTABLE03 ) / sizeof( RT_MODELTABLE03[0] ); i++ )
    {
        if ( modelArray[i]->type == 0 && i < 29 )
        {
            modelArray[i]->DrawWithOutFog();
        }
    }
    DrawMap();
    u += 0.005f;
    if ( u >= 1.0f )
    {
        u = 0.0f;
    }
    worldman->SetActiveLayer( 0 );
}


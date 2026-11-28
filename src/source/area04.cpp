// area04.cpp -- EVENTAREA04: event area 04, its clouds and lens flare

#include "source/area04.h"
#include "source/camera.h"
#include "source/mother.h"
#include "source/snow.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"

static STATIC_MODEL_INFO EA_MODELTABLE04[11] =
{
    { 0, "MDL_se2_6f01", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f01b", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f04", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f05", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f06", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f07", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f09", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o01", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o02", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o03", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o04", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE04[1] =
{
    { 0, 0, "ANM_se2_6f02", 0, 0, 100000.0f },
};

static char *EA_BGNAME04[6] =
{
    "CMP_se2_6bg2",
    "CMP_se2_6bg1",
    "CMP_se2_6cl3",
    "CMP_se2_6cl2",
    "CMP_se2_6cl1",
    "CMP_se2_6su1",
};

MOVETEX EA_moveTex04[1] =
{
    { 0.0f, 0.0f, 0.0f, 0.005f, "MAT_se1_7clo1" },
};

static LIGHT_INFO eventarea04Light[1] =
{
    { 0, "LGT_se2_6lig1" },
};

/*
================
EVENTAREA04::EVENTAREA04
================
*/
#ifdef NON_MATCHING // 00403f00 __ct__11EVENTAREA04Fv OPEN: needs stand-ins SetFogX and ccClumpX (invented names); the ccClump inline constructor still differs (argument order, spill of the new object)
// Byte-exact through two stand-ins that belong in shared headers:
//   ccDrawEnv::SetFog( near, far, max, col ) sysdrawenv.h (fogMin 0 is materialized first)
//   ccClump::ccClump( ccClumpChunk * )       libcc3d.h   (inline: ccCoord constructor, then Init)
inline void SetFogX( float fogNear, float fogFar, float fogMax, unsigned int color )
{
    cc3d->SetFog( fogNear, fogFar, 0.0f, fogMax, color );
}

struct ccClumpX : public ccClump
{
    ccClumpX( ccClumpChunk *chunk ) { Init( chunk ); }
};

EVENTAREA04::EVENTAREA04()
{
    int i;
    float amb[4];
    ccDistantLight *dist;
    ccOmniLight *omni;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccDummyPosRotChunk *dmy;
    int r;
    int g;
    int b;
    unsigned int fogcolor;

    anmFlag = 0;
    cloudFlag = 0;
    ccs = ccStream::GetCCSAdrs( "se2_6" );
    effccs = ccStream::GetCCSAdrs( "town_z" );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i] = 0;
    }
    for ( i = 0; i < 50; i++ )
    {
        modelArray[i] = 0;
    }
    for ( i = 0; i < 25; i++ )
    {
        anmArray[i] = 0;
    }
    for ( i = 0; i < 5; i++ )
    {
        bg[i] = 0;
    }
    lgtAnm = 0;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    dirc = 0;
    lightNum = 0;
    r = 189;
    g = 185;
    b = 200;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    SetFogX( 9000.0f, 14000.0f, 70.0f, fogcolor );
    ccSys->SetBGColor( fogcolor );
    for ( i = 0; i < 50; i++ )
    {
        modelArray[i] = 0;
    }
    for ( i = 0; i < 25; i++ )
    {
        anmArray[i] = 0;
    }
    for ( i = 0; i < 5; i++ )
    {
        bg[i] = 0;
    }
    modelNum = 11;
    anmNum = 1;
    for ( i = 0; i < modelNum; i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLE04[i] );
    }
    for ( i = 0; i < anmNum; i++ )
    {
        anmArray[i] = new STATICOBJECT( ccs, &EA_OBJTABLE04[i] );
    }
    for ( i = 0; i < sizeof( EA_BGNAME04 ) / sizeof( EA_BGNAME04[0] ); i++ )
    {
        bg[i] = new ccClumpX( (ccClumpChunk *)ccs->GetChunkAdrsF( EA_BGNAME04[i], 0 ) );
        bg[i]->SetFogSw( 0 );
    }
    bg[2]->SetFogSw( 1 );
    bg[3]->SetFogSw( 1 );
    bg[4]->SetFogSw( 1 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se2_6a", 0 ), 0 );
    lgtAnm->GetLight( eventarea04Light[0].lightName );
    if ( lgtAnm->anmIndex )
    {
        lgtAnm->_AnimateForward( lgtAnm->frameSpd );
    }
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( eventarea04Light ) / sizeof( eventarea04Light[0] ); i++ )
    {
        switch ( eventarea04Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( eventarea04Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( eventarea04Light[i].lightName );
            cc3d->lightGrp.AddGrp( omni );
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    if ( game->server == 2 )
    {
        dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_dummy2", 0 );
        dmy->pos[0] = -8000.0f;
        dmy->pos[1] = 5800.0f;
        dmy->pos[2] = 920.0f;
        dmy->pos[3] = 0.0f;
    }
    else
    {
        dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_dummy1", 0 );
        dmy->pos[0] = 4600.0f;
        dmy->pos[1] = -4700.0f;
        dmy->pos[2] = 910.0f;
        dmy->pos[3] = 3.1415927f;
    }
    worldman->SetStartPos( dmy->pos );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i] = new CLOUD;
    }
    lensflare = new LENSFLARE( effccs );
}
#endif

/*
================
EVENTAREA04::~EVENTAREA04
================
*/
EVENTAREA04::~EVENTAREA04()
{
    int i;

    delete lensflare;
    for ( i = 0; i < 25; i++ )
    {
        delete cloud[i];
    }
}

/*
================
EVENTAREA04::DrawBG
================
*/
void EVENTAREA04::DrawBG()
{
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int i;

    for ( i = 0; i < sizeof( EA_moveTex04 ) / sizeof( EA_moveTex04[0] ); i++ )
    {
        MoveTexture( &EA_moveTex04[i], ccs );
    }
    for ( i = 0; i < 6; i++ )
    {
        ccLayer::active = worldman->bgLayer[i];
        bg[i]->SetMatrix_PosRotZYX( pos, rot );
        bg[i]->Draw();
    }
}

/*
================
EVENTAREA04::DrawObj
================
*/
void EVENTAREA04::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 2 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < anmNum; i++ )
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
EVENTAREA04::DrawObj2
================
*/
void EVENTAREA04::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 3 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < anmNum; i++ )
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
EVENTAREA04::DrawFloor
================
*/
void EVENTAREA04::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 1 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < anmNum; i++ )
    {
        if ( anmArray[i]->type == 1 )
        {
            anmArray[i]->Draw();
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
EVENTAREA04::Draw
================
*/
void EVENTAREA04::Draw()
{
    int i;

    if ( cloudFlag == 0 )
    {
        cloudFlag = 1;
        for ( i = 0; i < 25; i++ )
        {
            cloud[i]->Init( effccs, 0 );
        }
    }
    DrawBG();
    worldman->SetActiveLayer( 1 );
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
    for ( i = 0; i < anmNum; i++ )
    {
        if ( anmArray[i]->type == 0 )
        {
            anmArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 3 );
    lensflare->Draw( ccs, "DMY_dummy5", 0 );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i]->Move();
        cloud[i]->Draw();
    }
}

// area06.cpp -- EVENTAREA06: event area 04, its clouds and lens flares

#include "source/area06.h"
#include "source/camera.h"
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

static STATIC_MODEL_INFO EA_MODELTABLE06[3] =
{
    { 0, "MDL_se3_5fl1", 0, 0, 100000.0f },
    { 0, "MDL_se3_5ob1", 0, 0, 100000.0f },
    { 0, "MDL_se3_5ob2", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE06[21] =
{
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy00", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy01", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy02", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy03", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy04", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy05", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy06", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy07", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy08", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy09", 100000.0f },
    { 0, 0, "ANM_se3_5fe1a", 2, "DMY_fe_dummy10", 100000.0f },
    { 0, 0, "ANM_se3_5pl1a", 2, "DMY_pl1_dummy00", 100000.0f },
    { 0, 0, "ANM_se3_5pl1a", 2, "DMY_pl1_dummy01", 100000.0f },
    { 0, 0, "ANM_se3_5pl1a", 2, "DMY_pl1_dummy02", 100000.0f },
    { 0, 0, "ANM_se3_5pl1a", 2, "DMY_pl1_dummy03", 100000.0f },
    { 0, 0, "ANM_se3_5pl1a", 2, "DMY_pl1_dummy04", 100000.0f },
    { 0, 0, "ANM_se3_5pl2a", 2, "DMY_pl2_dummy00", 100000.0f },
    { 0, 0, "ANM_se3_5pl2a", 2, "DMY_pl2_dummy01", 100000.0f },
    { 0, 0, "ANM_se3_5pl2a", 2, "DMY_pl2_dummy02", 100000.0f },
    { 0, 0, "ANM_se3_5pl2a", 2, "DMY_pl2_dummy03", 100000.0f },
    { 0, 0, "ANM_se3_5pl2a", 2, "DMY_pl2_dummy04", 100000.0f },
};

static char *EA_BGNAME06[5] =
{
    "CMP_se3_5bac1",
    "CMP_se3_5clo1_1",
    "CMP_se3_5clo1_2",
    "CMP_se3_5clo2",
    "CMP_se3_5su1",
};

MOVETEX EA_moveTex06[1] =
{
    { 0.0f, 0.0f, -0.03f, 0.0025f, "MAT_se3_5clo2" },
};

static LIGHT_INFO eventarea06Light[1] =
{
    { 0, "LGT_se3_5lig1" },
};

/*
================
EVENTAREA06::EVENTAREA06
================
*/
#ifdef NON_MATCHING // 00406ce0 __ct__11EVENTAREA06Fv OPEN: needs stand-ins SetFogX and ccClumpX (invented names); the ccClump inline constructor still differs (spill of the new object, argument order)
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

EVENTAREA06::EVENTAREA06()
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
    ccs = ccStream::GetCCSAdrs( "se3_5_1" );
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
    r = 109;
    g = 122;
    b = 167;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    SetFogX( 15000.0f, 35000.0f, 80.0f, fogcolor );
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
    modelNum = 3;
    anmNum = 21;
    for ( i = 0; i < modelNum; i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLE06[i] );
    }
    for ( i = 0; i < anmNum; i++ )
    {
        anmArray[i] = new STATICOBJECT( ccs, &EA_OBJTABLE06[i] );
    }
    for ( i = 0; i < sizeof( EA_BGNAME06 ) / sizeof( EA_BGNAME06[0] ); i++ )
    {
        bg[i] = new ccClumpX( (ccClumpChunk *)ccs->GetChunkAdrsF( EA_BGNAME06[i], 0 ) );
        bg[i]->SetFogSw( 0 );
    }
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se3_5_1a", 0 ), 0 );
    lgtAnm->GetLight( eventarea06Light[0].lightName );
    if ( lgtAnm->anmIndex )
    {
        lgtAnm->_AnimateForward( lgtAnm->frameSpd );
    }
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( eventarea06Light ) / sizeof( eventarea06Light[0] ); i++ )
    {
        switch ( eventarea06Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( eventarea06Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( eventarea06Light[i].lightName );
            cc3d->lightGrp.AddGrp( omni );
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    if ( game->server == 2 )
    {
        dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_marker02", 0 );
    }
    else
    {
        dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_marker01", 0 );
    }
    dmy->pos[3] = dmy->rot[2];
    worldman->SetStartPos( dmy->pos );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i] = new CLOUD;
    }
}
#endif

/*
================
EVENTAREA06::~EVENTAREA06
================
*/
EVENTAREA06::~EVENTAREA06()
{
    int i;

    for ( i = 0; i < 25; i++ )
    {
        delete cloud[i];
    }
}

/*
================
EVENTAREA06::DrawBG
================
*/
void EVENTAREA06::DrawBG()
{
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int i;

    for ( i = 0; i < sizeof( EA_moveTex06 ) / sizeof( EA_moveTex06[0] ); i++ )
    {
        MoveTexture( &EA_moveTex06[i], ccs );
    }
    for ( i = 0; i < 5; i++ )
    {
        ccLayer::active = worldman->bgLayer[i];
        bg[i]->SetMatrix_PosRotZYX( pos, rot );
        bg[i]->Draw();
    }
}

/*
================
EVENTAREA06::DrawObj
================
*/
void EVENTAREA06::DrawObj()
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
EVENTAREA06::DrawObj2
================
*/
void EVENTAREA06::DrawObj2()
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
EVENTAREA06::DrawFloor
================
*/
void EVENTAREA06::DrawFloor()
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
EVENTAREA06::Draw
================
*/
void EVENTAREA06::Draw()
{
    int i;

    if ( cloudFlag == 0 )
    {
        cloudFlag = 1;
        for ( i = 0; i < 25; i++ )
        {
            cloud[i]->Init( effccs, 3 );
        }
    }
    DrawBG();
    worldman->SetActiveLayer( 1 );
    worldman->SetActiveLayer( 4 );
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 1 );
    for ( i = 0; i < anmNum; i++ )
    {
        if ( anmArray[i]->type == 0 )
        {
            anmArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 3 );
    for ( i = 0; i < 25; i++ )
    {
        cloud[i]->Move();
        cloud[i]->Draw();
    }
}

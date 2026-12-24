// areab0.cpp -- EVENTAREAB0: the boss event areas' floors, background and fireflies, and their last stage

#include "source/areab0.h"
#include "source/fractal.h"
#include "source/mother.h"
#include "source/camera.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"

STATIC_MODEL_INFO EA_MODELTABLEB0[9] =
{
    { 1, "MDL_se1_5fl0", 0, 0, 100000.0f },
    { 1, "MDL_se1_5fl1", 0, 0, 100000.0f },
    { 1, "MDL_se1_5fl2", 0, 0, 100000.0f },
    { 1, "MDL_se1_5fl3", 0, 0, 100000.0f },
    { 1, "MDL_se1_5fl4", 0, 0, 100000.0f },
    { 0, "MDL_se1_5ob0", 0, 0, 100000.0f },
    { 2, "MDL_se1_5ob1", 0, 0, 100000.0f },
    { 2, "MDL_se1_5ob2", 0, 0, 100000.0f },
    { 2, "MDL_se1_5ob3", 0, 0, 100000.0f },
};

static LIGHT_INFO eventareaB0Light[20] =
{
    { 0, "LGT_se1_5lig1" },
    { 1, "LGT_se1_5omn01" },
    { 1, "LGT_se1_5omn02" },
    { 1, "LGT_se1_5omn03" },
    { 1, "LGT_se1_5omn04" },
    { 1, "LGT_se1_5omn05" },
    { 1, "LGT_se1_5omn06" },
    { 1, "LGT_se1_5omn07" },
    { 1, "LGT_se1_5omn08" },
    { 1, "LGT_se1_5omn09" },
    { 1, "LGT_se1_5omn10" },
    { 1, "LGT_se1_5omn11" },
    { 1, "LGT_se1_5omn12" },
    { 1, "LGT_se1_5omn13" },
    { 1, "LGT_se1_5omn14" },
    { 1, "LGT_se1_5omn15" },
    { 1, "LGT_se1_5omn16" },
    { 1, "LGT_se1_5omn17" },
    { 1, "LGT_se1_5omn18" },
    { 1, "LGT_se1_5omn19" },
};

static char *bossFireFlyEff[9] =
{
    0,
    "EFF_se1_5fir1",
    "EFF_se2_3fir1",
    "EFF_se2_4fir1",
    "EFF_se3_2fir1",
    "EFF_se3_4fir1",
    "EFF_se4_3fir1",
    "EFF_se4_5fir1",
    "EFF_se4_7fir1",
};

/*
================
EVENTAREAB0::EVENTAREAB0
================
*/
EVENTAREAB0::EVENTAREAB0()
{
    int i;
    int r;
    int g;
    int b;
    float amb[4];
    ccDistantLight *dist;
    ccOmniLight *omni;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
    ccDummyPosRotChunk *dmy;

    sw[2] = 0;
    sw[0] = 0;
    sw[1] = 1;
    layerSw = 0;
    switch ( game->field )
    {
    case 1:
        ccs = ccStream::GetCCSAdrs( "se1_5" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '1';
            EA_MODELTABLEB0[i].modelname[8] = '5';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '1';
            eventareaB0Light[i].lightName[8] = '5';
        }
        break;
    case 2:
        ccs = ccStream::GetCCSAdrs( "se2_3" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '2';
            EA_MODELTABLEB0[i].modelname[8] = '3';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '2';
            eventareaB0Light[i].lightName[8] = '3';
        }
        break;
    case 3:
        ccs = ccStream::GetCCSAdrs( "se2_4" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '2';
            EA_MODELTABLEB0[i].modelname[8] = '4';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '2';
            eventareaB0Light[i].lightName[8] = '4';
        }
        break;
    case 4:
        ccs = ccStream::GetCCSAdrs( "se3_2" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '3';
            EA_MODELTABLEB0[i].modelname[8] = '2';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '3';
            eventareaB0Light[i].lightName[8] = '2';
        }
        break;
    case 5:
        ccs = ccStream::GetCCSAdrs( "se3_4" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '3';
            EA_MODELTABLEB0[i].modelname[8] = '4';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '3';
            eventareaB0Light[i].lightName[8] = '4';
        }
        break;
    case 6:
        ccs = ccStream::GetCCSAdrs( "se4_3" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '4';
            EA_MODELTABLEB0[i].modelname[8] = '3';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '4';
            eventareaB0Light[i].lightName[8] = '3';
        }
        break;
    case 7:
        ccs = ccStream::GetCCSAdrs( "se4_5" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '4';
            EA_MODELTABLEB0[i].modelname[8] = '5';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '4';
            eventareaB0Light[i].lightName[8] = '5';
        }
        break;
    case 8:
        ccs = ccStream::GetCCSAdrs( "se4_7" );
        for ( i = 0; i < sizeof( EA_MODELTABLEB0 ) / sizeof( EA_MODELTABLEB0[0] ); i++ )
        {
            EA_MODELTABLEB0[i].modelname[6] = '4';
            EA_MODELTABLEB0[i].modelname[8] = '7';
        }
        for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
        {
            eventareaB0Light[i].lightName[6] = '4';
            eventareaB0Light[i].lightName[8] = '7';
        }
        ccs2 = ccStream::GetCCSAdrs( "se4_8" );
        lastStage = new ccAnm;
        lastStage->SetAnm( (ccAnmChunk *)ccs2->GetChunkAdrsF( "ANM_se4_8bac1a", 0 ), 0 );
        break;
    }
    r = 30;
    g = 30;
    b = 30;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    ccSetFog( 1500.0f, 12000.0f, 70.0f, fogcolor );
    ccSetBGColor( ccSys, fogcolor );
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
    modelNum = 9;
    anmNum = 0;
    for ( i = 0; i < modelNum; i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLEB0[i] );
    }
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( HT_ENV_GLOBAL );
    switch ( game->field )
    {
    case 1:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se1_5bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se1_5bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se1_5clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se1_5clo2", 0 ) );
        break;
    case 2:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se2_3bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se2_3bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se2_3clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se2_3clo2", 0 ) );
        break;
    case 3:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se2_4bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se2_4bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se2_4clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se2_4clo2", 0 ) );
        break;
    case 4:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se3_2bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se3_2bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se3_2clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se3_2clo2", 0 ) );
        break;
    case 5:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se3_4bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se3_4bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se3_4clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se3_4clo2", 0 ) );
        break;
    case 6:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se4_3bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_3bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_3clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_3clo2", 0 ) );
        break;
    case 7:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se4_5bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_5bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_5clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_5clo2", 0 ) );
        break;
    case 8:
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se4_7bac1a", 0 ), 0 );
        bg[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_7bac1", 0 ) );
        bg[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_7clo1", 0 ) );
        bg[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se4_7clo2", 0 ) );
        break;
    }
    bg[0]->SetFogSw( 0 );
    bg[1]->SetFogSw( 0 );
    bg[2]->SetFogSw( 0 );
    lgtAnm->GetSubst( eventareaB0Light[0].lightName );
    lgtAnm->Animate();
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( eventareaB0Light ) / sizeof( eventareaB0Light[0] ); i++ )
    {
        switch ( eventareaB0Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetSubst( eventareaB0Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetSubst( eventareaB0Light[i].lightName );
            cc3d->lightGrp.AddGrp( omni );
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    bgTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_bg", 0 );
    objTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj", 0 );
    floorTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_floor", 0 );
    dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_center01", 0 );
    dmy->pos[3] = dmy->rot[2];
    worldman->SetStartPos( dmy->pos );
    char *dmyname[18] =
    {
        "DMY_marker01", "DMY_marker02", "DMY_marker03", "DMY_marker04", "DMY_marker05", "DMY_marker06",
        "DMY_marker07", "DMY_marker08", "DMY_marker09", "DMY_marker10", "DMY_marker11", "DMY_marker12",
        "DMY_marker13", "DMY_marker14", "DMY_marker15", "DMY_marker16", "DMY_marker17", "DMY_marker18",
    };
    for ( i = 0; i < 54; i++ )
    {
        dmy = (ccDummyPosRotChunk *)ccs->GetChunk( dmyname[i % 18] );
        fly[i] = new FIREFLY2;
        fly[i]->Init( ccs, bossFireFlyEff[game->GetField()] );
        fly[i]->SetBasePosition( dmy->pos );
    }
    stageSW = 0;
}

/*
================
EVENTAREAB0::~EVENTAREAB0
================
*/
EVENTAREAB0::~EVENTAREAB0()
{
    int i;

    for ( i = 0; i < 54; i++ )
    {
        delete fly[i];
    }
    if ( game->field == 8 )
    {
        delete lastStage;
    }
}

/*
================
EVENTAREAB0::DrawBG
================
*/
void EVENTAREAB0::DrawBG()
{
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float v = 0.0f;
    ccMaterial *mat;

    mat = 0;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    switch ( game->field )
    {
    case 1:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se1_5clo1", 0 );
        break;
    case 2:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se2_3clo1", 0 );
        break;
    case 3:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se2_4clo1", 0 );
        break;
    case 4:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se3_2clo1", 0 );
        break;
    case 5:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se3_4clo1", 0 );
        break;
    case 6:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se4_3clo1", 0 );
        break;
    case 7:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se4_5clo1", 0 );
        break;
    case 8:
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_se4_7clo1", 0 );
        break;
    }
    if ( mat )
    {
        mat->v = ccFtoI12( v ) - mat->chunk->cropV;
        v += 0.0015f;
        if ( v > 1.0f )
        {
            v -= 1.0f;
        }
    }
    ccLayer::active = worldman->bgLayer[0];
    bg[0]->SetMatrix_PosRotZYX( pos, rot );
    bg[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
    bg[1]->SetMatrix_PosRotZYX( pos, rot );
    bg[1]->Draw();
    ccLayer::active = worldman->bgLayer[2];
    bg[2]->SetMatrix_PosRotZYX( pos, rot );
    bg[2]->Draw();
}

/*
================
EVENTAREAB0::DrawObj
================
*/
void EVENTAREAB0::DrawObj()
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
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
EVENTAREAB0::DrawObj2
================
*/
void EVENTAREAB0::DrawObj2()
{
}

/*
================
EVENTAREAB0::DrawFloor
================
*/
void EVENTAREAB0::DrawFloor()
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
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData( ccLayer::active );
}

/*
================
EVENTAREAB0::SwitchLayer
================
*/
void EVENTAREAB0::SwitchLayer()
{
    if ( layerSw == 0 )
    {
        layerSw = 1;
    }
    else
    {
        layerSw = 0;
    }
}

/*
================
EVENTAREAB0::Draw
================
*/
void EVENTAREAB0::Draw()
{
    int i;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    if ( !stageSW )
    {
        DrawBG();
        worldman->SetActiveLayer( 1 );
        DrawObj();
        worldman->SetActiveLayer( 4 );
        DrawFloor();
        if ( layerSw == 0 )
        {
            worldman->SetActiveLayer( 6 );
        }
        else
        {
            worldman->SetActiveLayer( 1 );
        }
        modelArray[5]->Draw();
        worldman->SetActiveLayer( 3 );
        for ( i = 0; i < 54; i++ )
        {
            fly[i]->Draw();
            fly[i]->Move();
        }
        for ( i = 0; i < 3; i++ )
        {
            modelArray[i + 6]->GetPos( pos );
            if ( sw[i] == 0 )
            {
                pos[2] += fieldrand( 5 );
                if ( pos[2] > 50.0f )
                {
                    sw[i] = 1;
                }
            }
            else
            {
                pos[2] -= fieldrand( 5 );
                if ( pos[2] < -50.0f )
                {
                    sw[i] = 0;
                }
            }
            modelArray[i + 6]->SetPos( pos );
        }
    }
    else
    {
        float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

        lastStage->Animate();
        lastStage->SetMatrix_PosRotZYX( pos, rot );
        lastStage->Draw();
    }
}

/*
================
EVENTAREAB0::NextStage
================
*/
void EVENTAREAB0::NextStage()
{
    int i;

    if ( game->field == 8 && !stageSW )
    {
        for ( i = 0; i < 50; i++ )
        {
            delete modelArray[i];
            modelArray[i] = 0;
        }
        for ( i = 0; i < 25; i++ )
        {
            delete anmArray[i];
            anmArray[i] = 0;
        }
        for ( i = lightNum - 1; i > 0; i-- )
        {
            ccDelLight( lightList[i] );
        }
        stageSW = 1;
        lastStage->HitEnable();
        lastStage->SetHitMatrix();
    }
}

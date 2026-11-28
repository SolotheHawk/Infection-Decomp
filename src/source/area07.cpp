// area07.cpp -- EVENTAREA07: event area 04, its moving clouds and lens flare

#include "source/area07.h"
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

static STATIC_MODEL_INFO EA_MODELTABLE07[8] =
{
    { 2, "MDL_se1_7ob1_1", 0, 0, 100000.0f },
    { 2, "MDL_se1_7ob1_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_7ob1_3", 0, 0, 100000.0f },
    { 2, "MDL_se1_7ob1_4", 0, 0, 100000.0f },
    { 3, "MDL_se1_7ob2_1", 0, 0, 100000.0f },
    { 3, "MDL_se1_7ob2_2", 0, 0, 100000.0f },
    { 3, "MDL_se1_7ob2_3", 0, 0, 100000.0f },
    { 3, "MDL_se1_7ob2_4", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE07[2] =
{
    { 1, 0, "ANM_se1_7fl1a", 0, 0, 100000.0f },
    { 2, 0, "ANM_se1_7wi1a", 0, 0, 100000.0f },
};

static char *EA_BGNAME07[4] =
{
    "CMP_se1_7bg1",
    "CMP_se1_7cl3",
    "CMP_se1_7cl1",
    "CMP_se1_7cl2",
};

MOVETEX EA_moveTex07[2] =
{
    { 0.0f, 0.0f, 0.0f, 0.1f, "MAT_se1_7clo1" },
    { 0.0f, 0.0f, 0.0f, 0.1f, "MAT_se1_7cl3" },
};

STATIC_MODEL_INFO EA_MODELTABLE0702[2] =
{
    { 1, "MDL_se1_7fl1_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_7ob1_5", 0, 0, 100000.0f },
};

LIGHT_INFO eventarea0702Light[3] =
{
    { 0, "LGT_se1_7lig2" },
    { 1, "LGT_omn01" },
    { 1, "LGT_omn02" },
};

static LIGHT_INFO eventarea07Light[1] =
{
    { 0, "LGT_se1_7lig1" },
};

/*
================
EVENTAREA07::EVENTAREA07
================
*/
EVENTAREA07::EVENTAREA07()
{
    int i;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    anmFlag = 0;
    ccs = ccStream::GetCCSAdrs( "se1_7_1" );
    effccs = ccStream::GetCCSAdrs( "town_z" );
    lensflare = new LENSFLARE( effccs );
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
    ChangeBlock( 0 );
}

/*
================
EVENTAREA07::ChangeBlock
================
*/
#ifdef NON_MATCHING // 00405c80 ChangeBlock__11EVENTAREA07Fi OPEN: needs stand-ins SetFogX, ccClumpX (invented names); teardown and block 1 agree with retail, the ccClump inline constructor spills the new object
// Stand-ins that belong in shared headers (invented names):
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

void EVENTAREA07::ChangeBlock( int block )
{
    int i;
    ccDistantLight *dist;
    ccOmniLight *omni;
    float amb[4];

    blk = block;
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
    for ( i = 0; i < 5; i++ )
    {
        delete bg[i];
        bg[i] = 0;
    }
    if ( lightNum )
    {
        for ( i = lightNum - 1; i > 0; i-- )
        {
            ccDelLight( lightList[i] );
        }
    }
    delete lgtAnm;
    for ( i = 0; i < 25; i++ )
    {
        delete cloud[i];
        cloud[i] = 0;
    }
    if ( block == 0 )
    {
        ccDummyPosRotChunk *dmy;
        unsigned int fogcolor;
        int r;
        int g;
        int b;

        r = 230;
        g = 250;
        b = 220;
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
        modelNum = 8;
        anmNum = 2;
        for ( i = 0; i < modelNum; i++ )
        {
            modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLE07[i] );
        }
        for ( i = 0; i < anmNum; i++ )
        {
            anmArray[i] = new STATICOBJECT( ccs, &EA_OBJTABLE07[i] );
        }
        for ( i = 0; i < sizeof( EA_BGNAME07 ) / sizeof( EA_BGNAME07[0] ); i++ )
        {
            bg[i] = new ccClumpX( (ccClumpChunk *)ccs->GetChunkAdrsF( EA_BGNAME07[i], 0 ) );
            bg[i]->SetFogSw( 0 );
        }
        lgtAnm = new ccAnm;
        lgtAnm->SetLightEnv( (ccAnmOption)1 );
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se1_7bg1a", 0 ), 0 );
        lgtAnm->GetLight( eventarea07Light[0].lightName );
        if ( lgtAnm->anmIndex )
        {
            lgtAnm->_AnimateForward( lgtAnm->frameSpd );
        }
        lightNum = 0;
        lgtAnm->GetAmbient( amb );
        cc3d->SetAmbient( amb );
        for ( i = 0; i < sizeof( eventarea07Light ) / sizeof( eventarea07Light[0] ); i++ )
        {
            switch ( eventarea07Light[i].type )
            {
            case 0:
                dist = (ccDistantLight *)lgtAnm->GetLight( eventarea07Light[i].lightName );
                cc3d->lightGrp.AddGrp( dist );
                worldman->SetLightDirection( dist );
                lightList[lightNum] = dist;
                lightNum++;
                break;
            case 1:
                omni = (ccOmniLight *)lgtAnm->GetLight( eventarea07Light[i].lightName );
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
            cloud[i]->Init( effccs, 1 );
        }
        anmArray[1]->SetPos( pos );
        modelArray[0]->SetPos( pos );
        modelArray[4]->SetPos( pos );
    }
    else
    {
        ccDummyPosRotChunk *dmy;
        unsigned int fogcolor;

        fogcolor = 0;
        SetFogX( 500.0f, 5000.0f, 80.0f, fogcolor );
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
        modelNum = 2;
        anmNum = 0;
        for ( i = 0; i < modelNum; i++ )
        {
            modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLE0702[i] );
        }
        lgtAnm = new ccAnm;
        lgtAnm->SetLightEnv( (ccAnmOption)1 );
        lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se1_7bg2a", 0 ), 0 );
        lgtAnm->GetLight( eventarea0702Light[0].lightName );
        if ( lgtAnm->anmIndex )
        {
            lgtAnm->_AnimateForward( lgtAnm->frameSpd );
        }
        lightNum = 0;
        lgtAnm->GetAmbient( amb );
        cc3d->SetAmbient( amb );
        for ( i = 0; i < sizeof( eventarea0702Light ) / sizeof( eventarea0702Light[0] ); i++ )
        {
            switch ( eventarea0702Light[i].type )
            {
            case 0:
                dist = (ccDistantLight *)lgtAnm->GetLight( eventarea0702Light[i].lightName );
                cc3d->lightGrp.AddGrp( dist );
                worldman->SetLightDirection( dist );
                lightList[lightNum] = dist;
                lightNum++;
                break;
            case 1:
                omni = (ccOmniLight *)lgtAnm->GetLight( eventarea0702Light[i].lightName );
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
        dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_marker03", 0 );
        dmy->pos[3] = dmy->rot[2];
        worldman->SetStartPos( dmy->pos );
    }
}
#endif

/*
================
EVENTAREA07::~EVENTAREA07
================
*/
EVENTAREA07::~EVENTAREA07()
{
    int i;

    for ( i = 0; i < 25; i++ )
    {
        delete cloud[i];
    }
    delete lensflare;
}

/*
================
EVENTAREA07::DrawBG
================
*/
void EVENTAREA07::DrawBG()
{
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int i;

    i = fieldrand( 25 ); // the original reuses i: retail's debug info records no other local
    if ( dirc )
    {
        pos[2] += i;
        if ( pos[2] > 350.0f )
        {
            pos[2] = 350.0f;
            dirc = 0;
        }
    }
    else
    {
        pos[2] -= i;
        if ( pos[2] < 0.0f )
        {
            pos[2] = 0.0f;
            dirc = 1;
        }
    }
    for ( i = 0; i < sizeof( EA_moveTex07 ) / sizeof( EA_moveTex07[0] ); i++ )
    {
        MoveTexture( &EA_moveTex07[i], ccs );
    }
    for ( i = 0; i < 4; i++ )
    {
        ccLayer::active = worldman->bgLayer[i];
        bg[i]->SetMatrix_PosRotZYX( pos, rot );
        bg[i]->Draw();
    }
}

/*
================
EVENTAREA07::DrawObj
================
*/
void EVENTAREA07::DrawObj()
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
EVENTAREA07::DrawObj2
================
*/
void EVENTAREA07::DrawObj2()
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
EVENTAREA07::DrawFloor
================
*/
void EVENTAREA07::DrawFloor()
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
EVENTAREA07::Draw
================
*/
void EVENTAREA07::Draw()
{
    int i;

    if ( blk == 0 )
    {
        DrawBG();
        worldman->SetActiveLayer( 1 );
        DrawObj2();
        DrawObj();
        DrawFloor();
        worldman->SetActiveLayer( 3 );
        for ( i = 0; i < 25; i++ )
        {
            cloud[i]->Move();
            cloud[i]->Draw();
        }
        lensflare->Draw( ccs, "DMY_se1_7lig1point", 0 );
    }
    else
    {
        worldman->SetActiveLayer( 1 );
        DrawObj();
        worldman->SetActiveLayer( 4 );
        DrawFloor();
    }
}

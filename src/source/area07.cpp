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

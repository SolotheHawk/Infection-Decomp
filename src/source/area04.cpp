// area04.cpp -- EVENTAREA04: event area 04, its clouds and lens flare

#include "source/area04.h"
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

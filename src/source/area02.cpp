// area02.cpp -- EVENTAREA02: event area 02, its two blocks, reversed lighting and lens flare

#include "source/area02.h"
#include "source/camera.h"
#include "source/evmng.h"
#include "source/mother.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "sdk/libvu0.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"

STATIC_MODEL_INFO EA_MODELTABLE02[4] =
{
    { 1, "MDL_se1_2fl1_1", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_1", 0, 0, 100000.0f },
    { 3, "MDL_se1_2mou1", 0, 0, 100000.0f },
    { 3, "MDL_se1_2ob2_1", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE02[1] =
{
    { 2, "MDL_", 0, 0, 0, 100000.0f },
};

STATIC_MODEL_INFO EA_MODELTABLE0202[7] =
{
    { 1, "MDL_se1_2fl1_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_3", 0, 0, 100000.0f },
    { 2, "MDL_se1_2do2_1", 0, 0, 100000.0f },
    { 2, "MDL_se1_2do2_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_4", 1, "DMY_marker04_2", 100000.0f },
    { 2, "MDL_se1_2ob1_5", 1, "DMY_marker04_2", 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE0202[1] =
{
    { 2, 0, "ANM_se1_2la1a", 0, 0, 100000.0f },
};

LIGHT_INFO eventarea0202Light[5] =
{
    { 0, "LGT_se1_2lig2" },
    { 1, "LGT_omni01" },
    { 1, "LGT_omni02" },
    { 1, "LGT_omni03" },
    { 1, "LGT_omni13" },
};

MOVETEX EA_moveTex02[2] =
{
    { 0.0f, 0.0f, 0.0f, 0.01f, "MAT_se1_2cl1" },
    { 0.0f, 0.0f, 0.0f, 0.01f, "MAT_se1_2wa1" },
};

LIGHT_INFO eventarea02Light[1] =
{
    { 0, "LGT_se1_2lig1" },
};

/*
================
EVENTAREA02::~EVENTAREA02
================
*/
EVENTAREA02::~EVENTAREA02()
{
    int i;

    delete revAnm;
    for ( i = 0; i < 6; i++ )
    {
        delete LensFlare[i];
    }
}

/*
================
EVENTAREA02::DrawBG
================
*/
void EVENTAREA02::DrawBG()
{
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int i;

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    switch ( blk )
    {
    case 0:
        for ( i = 0; i < sizeof( EA_moveTex02 ) / sizeof( EA_moveTex02[0] ); i++ )
        {
            MoveTexture( &EA_moveTex02[i], ccs );
        }
        ccLayer::active = worldman->bgLayer[3];
        bg[3]->SetMatrix_PosRotZYX( pos, rot );
        bg[3]->Draw();
        ccLayer::active = worldman->bgLayer[2];
        bg[2]->SetMatrix_PosRotZYX( pos, rot );
        bg[2]->Draw();
        worldman->SetActiveLayer( 3 );
        bg[1]->SetMatrix_PosRotZYX( pos, rot );
        bg[1]->Draw();
        bg[0]->SetMatrix_PosRotZYX( pos, rot );
        bg[0]->Draw();
        break;
    case 1:
        ccLayer::active = worldman->bgLayer[0];
        bg[0]->SetMatrix_PosRotZYX( pos, rot );
        bg[0]->Draw();
        break;
    }
}

/*
================
EVENTAREA02::DrawObj
================
*/
void EVENTAREA02::DrawObj()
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
EVENTAREA02::DrawObj2
================
*/
void EVENTAREA02::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 3 )
        {
            if ( i == 2 )
            {
                modelArray[i]->DrawWithOutFog();
            }
            else
            {
                modelArray[i]->Draw();
            }
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData( ccLayer::active );
}

/*
================
EVENTAREA02::DrawFloor
================
*/
void EVENTAREA02::DrawFloor()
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
EVENTAREA02::Draw
================
*/
void EVENTAREA02::Draw()
{
    int i;

    DrawBG();
    worldman->SetActiveLayer( 2 );
    DrawObj2();
    worldman->SetActiveLayer( 2 );
    DrawObj();
    float rot[4] = { 0.0f, 3.14f, -3.14f, 0.0f };
    float pos[4] = { 0.0f, 5400.0f, 0.0f, 0.0f };

    if ( revAnm )
    {
        if ( revAnm->anmIndex )
        {
            revAnm->_AnimateForward( revAnm->frameSpd );
        }
        revAnm->SetMatrix_PosRotZYX( pos, rot );
        revAnm->Draw();
    }
    worldman->SetActiveLayer( 1 );
    DrawFloor();
    worldman->SetActiveLayer( 1 );
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 3 );
    if ( blk == 1 && eventMng->puppetShow == 0 )
    {
        DrawLensFlare();
    }
}

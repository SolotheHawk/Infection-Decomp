// area01.cpp -- EVENTAREA01: event area 01, its fog lights and drifting effects

#include "source/area01.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "sdk/libvu0.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"

STATIC_MODEL_INFO EA_MODELTABLE01[7] =
{
    { 1, "MDL_se1_1fl1", 1, "DMY_se1_1fl1pos", 100000.0f },
    { 2, "MDL_se1_1o_1", 1, "DMY_se1_1o_1pos", 100000.0f },
    { 2, "MDL_se1_1o_2", 1, "DMY_se1_1o_2pos", 100000.0f },
    { 2, "MDL_se1_1o_3", 1, "DMY_se1_1o_3pos", 100000.0f },
    { 2, "MDL_se1_1o_4", 1, "DMY_se1_1o_4pos", 100000.0f },
    { 2, "MDL_se1_1o_5", 1, "DMY_se1_1o_5pos", 100000.0f },
    { 3, "MDL_se11obj2", 1, "DMY_se11obj2pos", 5500.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE01[1] =
{
    { 2, 0, "ANM_se1_1obj1a", 1, "DMY_se1_1fl1pos", 100000.0f },
};

LIGHT_INFO eventarea01Light[11] =
{
    { 0, "LGT_se1_1lig1" },
    { 1, "LGT_se1_1omn01" },
    { 1, "LGT_se1_1omn02" },
    { 1, "LGT_se1_1omn03" },
    { 1, "LGT_se1_1omn04" },
    { 1, "LGT_se1_1omn05" },
    { 1, "LGT_se1_1omn06" },
    { 1, "LGT_se1_1omn07" },
    { 1, "LGT_se1_1omn08" },
    { 1, "LGT_se1_1omn09" },
    { 1, "LGT_se1_1omn10" },
};

#ifdef NON_MATCHING // 00401110 __ct__11EVENTAREA01Fv OPEN: stand-ins SetFogX, ccClumpX, ccEffX (invented names); see note
// With the real ccClump( ccClumpChunk * ) inline constructor in libcc3d.h (probed) only 7 words differ: the last loop's
// argument evaluation order (name before ccs), and effPosName, whose pointer words fcheck can't compare.
// Two stand-ins that belong in shared headers:
//   ccDrawEnv::SetFog( near, far, max, col ) sysdrawenv.h (fogMin 0 is materialized first)
//   ccClump::ccClump( ccClumpChunk * )       libcc3d.h   (inline: ccCoord constructor, then Init)
//   ccEff::ccEff( ccEffChunk *, int )        libcc3d.h   (inline: Init)
inline void SetFogX( float fogNear, float fogFar, float fogMax, unsigned int color )
{
    cc3d->SetFog( fogNear, fogFar, 0.0f, fogMax, color );
}


struct ccClumpX : public ccClump
{
    ccClumpX( ccClumpChunk *chunk ) { Init( chunk ); }
};

struct ccEffX : public ccEff
{
    ccEffX( ccEffChunk *chunk, int fogSw ) { Init( chunk, fogSw ); }
};

/*
================
EVENTAREA01::EVENTAREA01
================
*/
EVENTAREA01::EVENTAREA01()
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
    ccDummyPosChunk *dmyPos;

    ccs = ccStream::GetCCSAdrs( "se1_1" );
    r = 30;
    g = 30;
    b = 30;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    SetFogX( 150.0f, 4000.0f, 80.0f, fogcolor );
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
    modelNum = 7;
    anmNum = 1;
    for ( i = 0; i < modelNum; i++ )
    {
        modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLE01[i] );
    }
    for ( i = 0; i < anmNum; i++ )
    {
        anmArray[i] = new STATICOBJECT( ccs, &EA_OBJTABLE01[i] );
    }
    bg[0] = new ccClumpX( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_se1_1bg1", 0 ) );
    bg[0]->SetFogSw( 0 );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se1_1bac1a", 0 ), 0 );
    lgtAnm->GetLight( eventarea01Light[0].lightName );
    if ( lgtAnm->anmIndex )
    {
        lgtAnm->_AnimateForward( lgtAnm->frameSpd );
    }
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( eventarea01Light ) / sizeof( eventarea01Light[0] ); i++ )
    {
        switch ( eventarea01Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)lgtAnm->GetLight( eventarea01Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)lgtAnm->GetLight( eventarea01Light[i].lightName );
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
    dmy = (ccDummyPosRotChunk *)ccs->GetChunkAdrsF( "DMY_marker_ev01", 0 );
    dmy->pos[3] = dmy->rot[2];
    worldman->SetStartPos( dmy->pos );
    char *effPosName[7] =
    {
        "DMY_effpoint01", "DMY_effpoint02", "DMY_effpoint03", "DMY_effpoint04",
        "DMY_effpoint05", "DMY_effpoint06", "DMY_effpoint07",
    };
    for ( i = 0; i < 7; i++ )
    {
        eff[i] = new ccEffX( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_se1_1ef1", 0 ), 1 );
        eff[i]->prim = eff[i]->prim & ~0x20u; // clear the fog bit of the GS primitive
        effCnt[i] = fieldrand( eff[i]->patNum );
        effLife[i] = fieldrand( 100 ) + 30;
        effLife2[i] = fieldrand( 15 ) + 1;
    }
    for ( i = 0; i < 7; i++ )
    {
        dmyPos = (ccDummyPosChunk *)ccs->GetChunkAdrsF( effPosName[i], 0 );
        sceVu0CopyVector( effPos[i], dmyPos->pos );
    }
}
#endif

/*
================
EVENTAREA01::~EVENTAREA01
================
*/
EVENTAREA01::~EVENTAREA01()
{
    int i;

    for ( i = 0; i < 7; i++ )
    {
        delete eff[i];
    }
}

/*
================
EVENTAREA01::DrawBG
================
*/
void EVENTAREA01::DrawBG()
{
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ccLayer::active = worldman->bgLayer[0];
    bg[0]->SetMatrix_PosRotZYX( pos, rot );
    bg[0]->Draw();
}

/*
================
EVENTAREA01::DrawObj
================
*/
void EVENTAREA01::DrawObj()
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
EVENTAREA01::DrawObj2
================
*/
void EVENTAREA01::DrawObj2()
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
EVENTAREA01::DrawFloor
================
*/
void EVENTAREA01::DrawFloor()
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
EVENTAREA01::Draw
================
*/
void EVENTAREA01::Draw()
{
    int i;

    DrawBG();
    worldman->SetActiveLayer( 1 );
    DrawObj2();
    DrawObj();
    DrawFloor();
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer( 3 );
    for ( i = 0; i < 7; i++ )
    {
        if ( effLife[i] == 0 )
        {
            eff[i]->Draw( effPos[i], fieldrand( eff[i]->patNum ) );
            effLife2[i]--;
            if ( effLife2[i] == 0 )
            {
                effLife[i] = fieldrand( 100 ) + 30;
                effLife2[i] = fieldrand( 15 ) + 1;
            }
        }
        else
        {
            effLife[i]--;
            eff[i]->Draw( effPos[i], effCnt[i] );
            effCnt[i]++;
            if ( effCnt[i] == eff[i]->patNum )
            {
                effCnt[i] = 0;
            }
        }
    }
}

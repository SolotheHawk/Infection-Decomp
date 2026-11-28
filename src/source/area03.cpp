// area03.cpp -- EVENTAREA03: event area 03, its camera fly-through and Kite's monologue

#include "source/area03.h"
#include "source/area01.h"
#include "source/camera.h"
#include "source/evmng.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/sdmng.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"
#include "system/system.h"

/*
================
EVENTAREA03::EVENTAREA03
================
*/
STATIC_MODEL_INFO EA_MODELTABLE03[2] =
{
    { 0, "MDL_se2_1fl1", 0, 0, 100000.0f },
    { 0, "MDL_se2_1ba1", 0, 0, 100000.0f },
};

LIGHT_INFO eventarea03Light[1] =
{
    { 0, "LGT_se2_1lig1" },
};

#ifdef NON_MATCHING // 00403590 __ct__11EVENTAREA03Fv
// Byte-exact, parked: retail inlines four helpers whose classes live in shared headers. These are
// stand-ins with invented names; each belongs in its class's header as an inline member:
//   ccSystem::SetBGColor( color )            system.h     (26 GCMN sites store bgColor and both clear rgbaq)
//   ccAnm::GetLight( name )                  libccs2.h    (the name is evaluated before lgtAnm)
//   ccSaveData::GetGateListMark( t, n )      sdmng.h      (saveData is loaded before the index)
//   ccDrawEnv::SetFog( near, far, max, col ) sysdrawenv.h (fogMin 0 is materialized first)
inline void SetBGColorX( ccSystem *sys, unsigned int color )
{
    sys->bgColor = color;
    *(unsigned long *)&sys->db.clear0.rgbaq = *(unsigned long *)&sys->db.clear1.rgbaq =
        (unsigned long)( sys->bgColor | 0x80000000 ) | ( (unsigned long)0x3f800000 << 32 );
}

inline void *GetLightX( ccAnm *anm, char const *name )
{
    return anm->GetSubstAdrsF( name, 0 );
}

inline int GetGateListMarkX( ccSaveData *sd, int t, int n )
{
    return sd->gateListMark[t][n];
}

inline void SetFogX( float fogNear, float fogFar, float fogMax, unsigned int color )
{
    cc3d->SetFog( fogNear, fogFar, 0.0f, fogMax, color );
}

EVENTAREA03::EVENTAREA03()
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

    cnt = 0;
    flag = GetGateListMarkX( saveData, game->server, 1 ) & 0x800;
    ccs = ccStream::GetCCSAdrs( "se2_1" );
    r = 30;
    g = 30;
    b = 30;
    fogcolor = r | ( g << 8 ) | ( b << 16 );
    SetFogX( 150.0f, 4000.0f, 80.0f, fogcolor );
    SetBGColorX( ccSys, fogcolor );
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
        modelArray[i] = new STATICMODEL( ccs, &EA_MODELTABLE03[i] );
    }
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    lgtAnm->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_se2_1_1a", 0 ), 0 );
    GetLightX( lgtAnm, eventarea03Light[0].lightName );
    if ( lgtAnm->anmIndex )
    {
        lgtAnm->_AnimateForward( lgtAnm->frameSpd );
    }
    lightNum = 0;
    lgtAnm->GetAmbient( amb );
    cc3d->SetAmbient( amb );
    for ( i = 0; i < sizeof( eventarea03Light ) / sizeof( eventarea03Light[0] ); i++ )
    {
        switch ( eventarea03Light[i].type )
        {
        case 0:
            dist = (ccDistantLight *)GetLightX( lgtAnm, eventarea03Light[i].lightName );
            cc3d->lightGrp.AddGrp( dist );
            worldman->SetLightDirection( dist );
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight *)GetLightX( lgtAnm, eventarea03Light[i].lightName );
            cc3d->lightGrp.AddGrp( omni );
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    bgTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_bg", 0 );
    objTexGrp = 0;
    floorTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_floor", 0 );
    float tpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    worldman->SetStartPos( tpos );
}
#endif

/*
================
EVENTAREA03::~EVENTAREA03
================
*/
EVENTAREA03::~EVENTAREA03()
{
}

/*
================
EVENTAREA03::DrawBG
================
*/
void EVENTAREA03::DrawBG()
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
EVENTAREA03::DrawObj
================
*/
void EVENTAREA03::DrawObj()
{
}

/*
================
EVENTAREA03::DrawObj2
================
*/
void EVENTAREA03::DrawObj2()
{
}

/*
================
EVENTAREA03::DrawFloor
================
*/
void EVENTAREA03::DrawFloor()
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
EVENTAREA03::Draw
================
*/
#ifdef NON_MATCHING // 00403bf0 Draw__11EVENTAREA03Fv
extern short camID;         // camera.cpp
extern ccMessage *ccMsg;    // message.cpp
extern ccEvent *eventMng;   // evmng.cpp
extern ccEvMsgData kiteSelfTalk[];

void EVENTAREA03::Draw()
{
    int i;
    float dirc[4];
    float area03CamViewStart[4] = { 1322.0f, -1128.0f, 1014.0f, 0.0f };
    float area03CamPosStart[4] = { 1678.0f, -1433.0f, 1188.0f, 0.0f };
    float area03CamViewEnd[4] = { -210.0f, 167.0f, 36.0f, 0.0f };
    float area03CamPosEnd[4] = { 162.0f, -133.0f, 178.0f, 0.0f };
    float view[4];
    float pos[4];
    float time;

    if ( !flag )
    {
        if ( cnt == 0 )
        {
            changeCamera( 3 );
            cameraSetView( area03CamViewStart, camID );
            cameraSetPos( area03CamPosStart, camID );
            cameraGetRot( dirc, camID );
            cameraSetRot( dirc, camID );
            eventMng->MenuBan();
        }
        if ( cnt < 140 )
        {
            time = cnt / 120.0f;
            if ( time > 1.0f )
            {
                time = 1.0f;
            }
            view[0] = area03CamViewStart[0] + time * ( area03CamViewEnd[0] - area03CamViewStart[0] );
            view[1] = area03CamViewStart[1] + time * ( area03CamViewEnd[1] - area03CamViewStart[1] );
            view[2] = area03CamViewStart[2] + time * ( area03CamViewEnd[2] - area03CamViewStart[2] );
            pos[0] = area03CamPosStart[0] + time * ( area03CamPosEnd[0] - area03CamPosStart[0] );
            pos[1] = area03CamPosStart[1] + time * ( area03CamPosEnd[1] - area03CamPosStart[1] );
            pos[2] = area03CamPosStart[2] + time * ( area03CamPosEnd[2] - area03CamPosStart[2] );
            cameraSetView( view, camID );
            cameraSetPos( pos, camID );
            cameraGetRot( dirc, camID );
            cameraSetRot( dirc, camID );
            cnt++;
        }
        if ( cnt == 140 )
        {
            ccMsg->Open( kiteSelfTalk, 0, -1, -1 );
            cnt++;
        }
        if ( cnt == 141 && ccMsg->Check( 0 ) )
        {
            eventMng->MenuClr();
            changeCamera( 1 );
            game->ChangeArea( 0, 1 );
        }
    }
    worldman->SetActiveLayer( 1 );
    DrawFloor();
    for ( i = 0; i < modelNum; i++ )
    {
        if ( modelArray[i]->type == 0 )
        {
            modelArray[i]->Draw();
        }
    }
}
#endif

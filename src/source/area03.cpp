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
#ifdef NON_MATCHING // 00403590 __ct__11EVENTAREA03Fv
EVENTAREA03::EVENTAREA03()
{
    float tpos[4];                           // sp+112
    unsigned int fogcolor;                   // v0
    float rot[4];                            // sp+96
    float pos[4];                            // sp+80
    ccOmniLight *omni;                       // s1
    ccDistantLight *dist;                    // s1
    float amb[4];                            // sp+64
    int b;                                   // v0
    int g;                                   // v0
    int r;                                   // v0
    int i;                                   // s0
    // TODO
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

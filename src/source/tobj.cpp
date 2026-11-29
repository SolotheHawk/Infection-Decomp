// tobj.cpp -- TODO: one-line purpose

#include <math.h>

#include "source/tobj.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

/*
================
TOBJ::TOBJ
================
*/
TOBJ::TOBJ()
{
    anm = 0;
}

/*
================
TOBJ::~TOBJ
================
*/
TOBJ::~TOBJ()
{
    delete anm;
    delete dog[0];
    delete dog[1];
}

/*
================
TOBJ::Init
================
*/
void TOBJ::Init( ccStream *ccsp, char *name, int t )
{
    int tmp;

    type = t;
    pai = 0;
    ccs = ccsp;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    anm = new ccAnm;
    anm->SetAnm( (ccAnmChunk *)ccs->GetChunk( name ), 0 );
    dog[0] = 0;
    dog[1] = 0;
    if ( type == 4 )
    {
        dog[0] = new ccAnm;
        dog[0]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sft5run0" ), 0 );
        dog[1] = new ccAnm;
        dog[1]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sft5run0" ), 0 );
    }
    tmp = fieldrand( 360 ) - 180;
    r = tmp / 57.295776f;
    speed = 10.0f;
    life = fieldrand( 600 ) + 630;
    if ( type != 3 )
    {
        pos[0] = fieldrand( 12000 );
        pos[1] = fieldrand( 12000 );
    }
    else
    {
        pos[0] = fieldrand( 5000 );
        pos[1] = fieldrand( 5000 );
        pos[0] -= 2500.0f;
        pos[1] -= 2500.0f;
    }
    alpha = 0;
    rot[2] = r;
    sleep = 0;
    if ( type == 3 )
    {
        rot[0] = 1.0471976f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        life = 1;
    }
    if ( type == 0 || type == 2 )
    {
        tobjSeLoopStart( pos );
    }
}

/*
================
TOBJ::Draw
================
*/
#ifdef NON_MATCHING // 005d08d0 Draw__4TOBJFv
void TOBJ::Draw()
{
    float dogRot[4];                         // sp+80
    float dogPos[4];                         // sp+64
    ccCoord *coord;                          // s1
    ccSubstSearchResult result;              // sp+104
    // TODO
}
#endif

/*
================
TOBJ::Move
================
*/
#ifdef NON_MATCHING // 005d0db0 Move__4TOBJFv
void TOBJ::Move()
{
    float tp[4];                             // sp+64
    float h;                                 // sp+80
    float lp[4];                             // sp+48
    float add[4];                            // sp+32
    int tmp;                                 // v0
    ccMaterial *mat;                         // v0
    float v;                                 // 0x00378da8
    float u;                                 // 0x00378da0
    signed char init;                        // 0x00378dac
    signed char init;                        // 0x00378da4
    // TODO
}
#endif

/*
================
BIRD::BIRD
================
*/
BIRD::BIRD()
{
    clump = 0;
}

/*
================
BIRD::~BIRD
================
*/
BIRD::~BIRD()
{
    delete clump;
}

/*
================
BIRD::Init
================
*/
void BIRD::Init( ccStream *ccs, char *name, int t )
{
    type = t;
    clump = new ccClump( (ccClumpChunk *)ccs->GetChunk( name ) );
    step = 0.031415927f;
    rot = 3.1415927f;
    center = -200.0f;
    bank = 0.785f;
    startpos[0] = 24000.0f;
    startpos[1] = 24000.0f;
    startpos[2] = 800.0f;
    pos[0] = startpos[0];
    pos[1] = startpos[1];
    pos[2] = startpos[2];
}

/*
================
BIRD::SetPos
================
*/
void BIRD::SetPos( float x, float y )
{
    startpos[0] = x;
    startpos[1] = y;
    pos[0] = startpos[0];
    pos[1] = startpos[1];
}

/*
================
BIRD::Draw
================
*/
void BIRD::Draw()
{
    clump->Draw();
}

/*
================
BIRD::Move
================
*/
void BIRD::Move()
{
    float add[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot2[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float lp[4];
    int y;
    int x;

    x = (int)( 20.0f * sinf( rot ) );
    y = (int)( -20.0f * cosf( rot ) );
    add[0] = x;
    add[1] = y;
    ccTransPosW2P( lp, pos );
    ccTransPosP2W( pos, lp );
    sceVu0AddVector( pos, pos, add );
    clip = 0;
    if ( sqrt( lp[0] * lp[0] + lp[1] + lp[1] ) > 9600.0 )
    {
        clip = 1;
    }
    rot2[2] = rot;
    clump->SetMatrix_PosRotZYX( pos, rot2 );
    rot += step;
    if ( step > 0.0f )
    {
        if ( rot >= 3.1415927f )
        {
            rot -= step;
            step = -0.031415927f;
            pos[0] = startpos[0];
            pos[1] = startpos[1];
            pos[2] = startpos[2];
        }
    }
    else
    {
        if ( rot <= -3.1415927f )
        {
            rot -= step;
            step = 0.031415927f;
            pos[0] = startpos[0];
            pos[1] = startpos[1];
            pos[2] = startpos[2];
        }
    }
}


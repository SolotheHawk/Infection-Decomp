// snow.cpp -- the weather effects: lens flare, snow, falling leaves and clouds

#include "source/snow.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "source/world_man.h"
#include "source/calc.h"
#include "source/player.h"
#include "system/system.h"
#include "system/sysdrawenv.h"
#include "system/sysview.h"
#include <math.h>

// the scratchpad frame LEAF::Draw builds its draw parameters in (unit-private, as the debug info
// records it)
struct S
{
    float local_world[4][4];
    ccDrawModelParam param;
};

/*
================
calcPos
================
*/
static void calcPos( float *pos, float *direc, float range, float speed )
{
    float cp[4];
    float h;
    float r;

    worldman->GetCenter( cp );
    pos[0] = fieldrand( 2600 );
    pos[1] = fieldrand( 2600 );
    pos[0] = cp[0] + ( pos[0] - 1300.0f );
    pos[1] = cp[1] + ( pos[1] - 1300.0f );
    h = worldman->GetHeight( pos[0], pos[1] );
    if ( h < 0.0f )
    {
        h = 0.0f;
    }
    pos[2] = 800.0f + h;
    pos[3] = 1.0f;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[0] = r;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[1] = r;
    r = -1.0f * ( fieldrand( 5 ) + 1 );
    direc[2] = r * speed;
    direc[3] = 1.0f;
}

/*
================
calcPos2
================
*/
static void calcPos2( float *pos, float *direc, float range, float speed )
{
    float cp[4];
    float r;

    worldman->GetCenter( cp );
    pos[0] = fieldrand( 2600 );
    pos[1] = fieldrand( 2600 );
    pos[0] = cp[0] + ( pos[0] - 1300.0f );
    pos[1] = cp[1] + ( pos[1] - 1300.0f );
    pos[2] = worldman->GetHeight( pos[0], pos[1] );
    pos[3] = 1.0f;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[0] = r;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[1] = r;
    r = fieldrand( 3 ) + 2;
    direc[2] = r * speed;
    direc[3] = 1.0f;
}

/*
================
calcPos3
================
*/
static void calcPos3( float *base, float *pos, float *direc, float range, float speed )
{
    float r;

    pos[0] = fieldrand( 300 );
    pos[1] = fieldrand( 300 );
    pos[0] = ( pos[0] - 150.0f ) + base[0];
    pos[1] = ( pos[1] - 150.0f ) + base[1];
    pos[2] = base[2];
    // the original overwrites the position just computed with the base
    sceVu0CopyVector( pos, base );
    pos[3] = 1.0f;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[0] = r;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[1] = r;
    r = fieldrand( 3 ) + 2;
    direc[2] = r * speed;
    direc[3] = 1.0f;
}

/*
================
LENSFLARE::LENSFLARE
================
*/
LENSFLARE::LENSFLARE( ccStream *ccs )
{
    int i;

    eff[0] = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sflenz_2", 0 ), 1 );
    eff[1] = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sflenz_3", 0 ), 1 );
    eff[2] = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sflenz_4", 0 ), 1 );
    eff[3] = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sflenz_5", 0 ), 1 );
    eff[4] = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sflenz_6", 0 ), 1 );
    eff[5] = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sflenz_1", 0 ), 1 );
    for ( i = 0; i < 6; i++ )
    {
        eff[i]->SetRenderState( S_ZENABLE, 0 );
        eff[i]->SetFogSw( 0 );
    }
}

/*
================
LENSFLARE::~LENSFLARE
================
*/
LENSFLARE::~LENSFLARE()
{
    int i;

    for ( i = 0; i < 6; i++ )
    {
        delete eff[i];
    }
}

/*
================
LENSFLARE::Draw
================
*/
#ifdef NON_MATCHING // 00503360 Draw__9LENSFLAREFP8ccStreamPci
void LENSFLARE::Draw( ccStream *flare, char *target, int flag )
{
    float dist[6];                           // sp+240
    float targetPos[4];                      // sp+224
    float viewPos[4];                        // sp+208
    float m[4][4];                           // sp+144
    ccDummyPosChunk *dmy;                    // v0
    float lpos[4];                           // sp+128
    float crot[4];                           // sp+112
    float cpos[4];                           // sp+96
    int i;                                   // s2
    // TODO
}
#endif

/*
================
SNOW::SNOW
================
*/
#ifdef NON_MATCHING // 00503650 __ct__4SNOWFP8ccStreami
SNOW::SNOW( ccStream *ccs, int tp )
{
    float r;                                 // $f20
    int rd;                                  // s0
    // TODO
}
#endif

/*
================
SNOW::SNOW
================
*/
SNOW::SNOW( ccStream *ccs, float *base )
{
    type = 3;
    range = 15.0f;
    speed = 1.0f;
    cnt = fieldrand( 10 ) + 3;
    life = fieldrand( 50 ) + 10;
    sceVu0CopyVector( basePos, base );
    eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_o_spark_s0_", 0 ), 1 );
    eff->scaleX = 0.5f;
    eff->scaleY = 0.5f;
    calcPos3( basePos, pos, direc, range, speed );
    eff->SetFogSw( 0 );
}

/*
================
SNOW::~SNOW
================
*/
SNOW::~SNOW()
{
    delete eff;
}

/*
================
SNOW::Move
================
*/
#ifdef NON_MATCHING // 00503e80 Move__4SNOWFv
void SNOW::Move()
{
    float lp[4];                             // sp+48
    float r;                                 // $f2
    int rd;                                  // v0
    // TODO
}
#endif

/*
================
SNOW::Draw
================
*/
#ifdef NON_MATCHING // 005042f0 Draw__4SNOWFv
void SNOW::Draw()
{
    if ( type == 2 || type == 3 )
    {
        if ( life < 32 )
        {
            eff->transparency = life / 100.0f;
        }
        else
        {
            eff->transparency = 1.0f;
        }
    }
    eff->Draw( 0 );
}
#endif

/*
================
CLOUD::CLOUD
================
*/
CLOUD::CLOUD()
{
}

/*
================
CLOUD::~CLOUD
================
*/
CLOUD::~CLOUD()
{
    delete eff;
}

/*
================
CLOUD::SetPos
================
*/
#ifdef NON_MATCHING // 00504400 SetPos__5CLOUDFv
void CLOUD::SetPos()
{
    float ppos[4];                           // sp+48
    int p;                                   // s1
    // TODO
}
#endif

/*
================
CLOUD::Init
================
*/
void CLOUD::Init( ccStream *ccs, int t )
{
    type = t;
    patNum = 0;
    rotSpeed = 0.25f;
    switch ( type )
    {
    case 0:
    case 3:
        eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_srzsmo1", 0 ), 1 );
        break;
    case 1:
        eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_srzsmo1", 0 ), 1 );
        break;
    case 2:
        rotSpeed = 5.0f;
        eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfsmo1", 0 ), 1 );
        break;
    }
    eff->SetRenderState( S_ZENABLE, 0 );
    eff->SetFogSw( 0 );
    SetPos();
}

/*
================
CLOUD::Move
================
*/
#ifdef NON_MATCHING // 00504a10 Move__5CLOUDFv MATCH-PENDING: byte-exact only with DegToRad's short volatile (R17): retail sends the converted angle through a stack slot (sh/lh 62(sp)); the same short round trip as calc.cpp RAD2DEG/DEG2RAD and anmctrl ccAnmCtrlRot_SetCtrl
// degrees to radians through a 16-bit angle, as anmctrl.cpp's (invented name: retail inlines it; its
// short leaves no debug-info entry)
static inline float DegToRad( float deg )
{
    volatile short t;

    t = (short)( deg * ( 32768.0f / 180.0f ) );
    return t * ( PI / 32768.0f );
}

void CLOUD::Move()
{
    float l;
    float lp[4];

    patNum++;
    if ( patNum == eff->patNum )
    {
        patNum = 0;
    }
    rot += rotSpeed;
    if ( rot == 360.0f )
    {
        rot = 0.0f;
    }
    eff->rotate = DegToRad( rot );
    switch ( type )
    {
    case 0:
        pos[0] += speed;
        ccTransPosW2P( lp, pos );
        l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
        if ( l > 5000.0f )
        {
            SetPos();
        }
        break;
    case 1:
        pos[1] -= speed;
        if ( pos[1] < -25000.0f )
        {
            SetPos();
        }
        break;
    case 2:
        pos[0] -= speed;
        pos[1] -= speed;
        ccTransPosW2P( lp, pos );
        ccTransPosP2W( pos, lp );
        pos[2] = worldman->GetHeight( pos[0], pos[1] );
        if ( pos[2] < 0.0f )
        {
            pos[2] = 0.0f;
        }
        break;
    case 3:
        pos[0] += speed;
        ccTransPosW2P( lp, pos );
        l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
        if ( l > 3000.0f )
        {
            SetPos();
        }
        break;
    }
}
#endif

/*
================
CLOUD::Draw
================
*/
void CLOUD::Draw()
{
    float l;
    float lp[4];

    if ( ccCheckCameraDeg( pos, 12288 ) == 1 )
    {
        ccTransPosW2P( lp, pos );
        l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
        if ( l < 7000.0f )
        {
            eff->Draw( pos, patNum );
        }
    }
}

/*
================
calcLeafPos
================
*/
static void calcLeafPos( float *pos, float *direc, float range, float speed )
{
    float cp[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float r;

    pos[0] = fieldrand( 100 );
    pos[1] = fieldrand( 100 );
    pos[0] -= 50.0f;
    pos[1] -= 50.0f;
    pos[2] = fieldrand( 600 ) + 400;
    pos[3] = 1.0f;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[0] = r;
    r = fieldrand( (int)range );
    r = ( r - range / 2.0f ) / 10.0f;
    direc[1] = r;
    r = -1.0f * ( fieldrand( 5 ) + 1 );
    direc[2] = r * speed;
    direc[3] = 1.0f;
}

/*
================
LEAF::LEAF
================
*/
LEAF::LEAF( ccStream *ccs, float *p )
{
    sceVu0CopyVector( base, p );
    range = 15.0f;
    speed = 0.6f;
    cnt = fieldrand( 20 ) + 10;
    roll = 0.0f;
    if ( fieldrand( 100 ) > 50 )
    {
        rollspeed = 0.05f;
    }
    else
    {
        rollspeed = -0.05f;
    }
    pitch = -2.0f * ccRandF();
    model = new ccModel( (ccModelChunk *)ccs->GetChunkAdrsF( "MDL_se4_2lea", 0 ) );
    calcLeafPos( pos, direc, range, speed );
}

/*
================
LEAF::~LEAF
================
*/
LEAF::~LEAF()
{
    delete model;
}

/*
================
LEAF::Draw
================
*/
void LEAF::Draw()
{
    S *s;
    float p[4];

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0AddVector( p, base, pos );
    sceVu0UnitMatrix( s->local_world );
    sceVu0RotMatrixZ( s->local_world, s->local_world, roll );
    sceVu0RotMatrixX( s->local_world, s->local_world, pitch );
    sceVu0TransMatrix( s->local_world, s->local_world, p );
    roll += rollspeed;
    cnt--;
    if ( cnt == 0 )
    {
        cnt = fieldrand( 20 ) + 10;
        if ( roll < 0.0f )
        {
            rollspeed = 0.05f;
        }
        else
        {
            rollspeed = -0.05f;
        }
    }
    s->param.modifier = 0;
    s->param.local_world = &s->local_world;
    s->param.layer = ccLayer::active;
    s->param.view = s->param.layer->view;
    s->param.env = ccDrawEnv::active;
    s->param.transparency = 1.0f;
    s->param.tex1 = *(unsigned long *)&s->param.env->tex1;
    s->param.prim = 12;
    model->Draw( &s->param );
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
LEAF::Move
================
*/
void LEAF::Move()
{
    sceVu0AddVector( pos, pos, direc );
    pos[3] = 1.0f;
    if ( pos[2] < 300.0f )
    {
        calcLeafPos( pos, direc, range, speed );
    }
}


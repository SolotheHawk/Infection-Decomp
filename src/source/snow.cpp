// snow.cpp -- the weather effects: lens flare, snow, falling leaves and clouds

#include "source/snow.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "source/world_man.h"
#include "source/calc.h"
#include "source/player.h"
#include "source/camera.h"
#include "source/evmng.h"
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

// invented name: sets a billboard effect's transparency (retail inlines it: the effect is loaded ahead
// of a constant value)
static inline void ccSetEffTransparency( ccEff *e, float t )
{
    e->transparency = t;
}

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
void LENSFLARE::Draw( ccStream *flare, char *target, int flag )
{
    int i;
    float cpos[4];
    float crot[4];
    float lpos[4];
    ccDummyPosChunk *dmy;
    float m[4][4];
    float viewPos[4];
    float targetPos[4];
    float dist[6] = { 0.2f, 0.3f, 0.5f, 0.55f, 0.75f, 0.8f };

    if ( eventMng->puppetShow == 1 )
    {
        return;
    }
    cameraGetPos( cpos, camID );
    if ( ccCheckCameraDeg( cpos, 12288 ) != 0 || !flag )
    {
        dmy = (ccDummyPosChunk *)flare->GetChunkAdrsF( target, 0 );
        if ( !flag && ccCheckCameraDeg( dmy->pos, 12288 ) == 0 )
        {
            return;
        }
        for ( i = 0; i < 6; i++ )
        {
            sceVu0CopyVector( lpos, dmy->pos );
            if ( flag )
            {
                ccTransPosP2W( lpos, lpos );
            }
            cameraGetPos( cpos, camID );
            if ( checkCameraType() == 1 )
            {
                cameraGetRot2( crot, 1 );
            }
            else
            {
                cameraGetRot( crot, 1 );
            }
            cameraGetView( viewPos, camID );
            viewPos[0] = 0.0f;
            viewPos[1] = -2500.0f;
            viewPos[2] = 0.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, crot );
            sceVu0ApplyMatrix( viewPos, m, viewPos );
            sceVu0AddVector( viewPos, viewPos, cpos );
            viewPos[2] += 500.0f;
            sceVu0SubVector( targetPos, lpos, viewPos );
            targetPos[0] *= -0.2f;
            targetPos[1] *= -0.2f;
            targetPos[2] = 0.0f;
            sceVu0AddVector( targetPos, targetPos, viewPos );
            targetPos[2] = -200.0f;
            sceVu0SubVector( cpos, targetPos, lpos );
            sceVu0ScaleVector( cpos, cpos, dist[i] );
            sceVu0AddVector( cpos, cpos, lpos );
            if ( flag )
            {
                ccTransPosW2P( lpos, cpos );
                ccTransPosP2W( cpos, lpos );
            }
            eff[i]->Draw( cpos, 0 );
        }
    }
}

/*
================
SNOW::SNOW
================
*/
SNOW::SNOW( ccStream *ccs, int tp )
{
    float r;
    int rd;

    type = tp;
    switch ( type )
    {
    case 0:
        range = 50.0f;
        speed = 2.0f;
        break;
    case 1:
        // the original sets them twice
        range = 360.0f;
        speed = 9.6f;
        range = 200.0f;
        speed = 4.0f;
        break;
    case 2:
    case 3:
        range = 15.0f;
        speed = 1.0f;
        cnt = fieldrand( 10 ) + 3;
        life = fieldrand( 50 ) + 10;
        break;
    }
    if ( type == 0 || type == 1 )
    {
        r = fieldrand( 100 );
        if ( worldman->GetFieldType() == 5 )
        {
            if ( r < 25.0f )
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfg8sno1", 0 ), 1 );
            }
            else if ( r < 50.0f )
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfg8sno2", 0 ), 1 );
            }
            else if ( r < 75.0f )
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfg8sno3", 0 ), 1 );
            }
            else
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfg8sno4", 0 ), 1 );
            }
        }
        else
        {
            if ( r < 25.0f )
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfh8sno1", 0 ), 1 );
            }
            else if ( r < 50.0f )
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfh8sno2", 0 ), 1 );
            }
            else if ( r < 75.0f )
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfh8sno3", 0 ), 1 );
            }
            else
            {
                eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfh8sno4", 0 ), 1 );
            }
        }
        calcPos( pos, direc, range, speed );
        rd = fieldrand( 800 );
        // the original's misplaced parenthesis: the comparison is GetHeight's y
        if ( worldman->GetHeight( pos[0], pos[1] != -500.0f ) )
        {
            pos[2] = rd + worldman->GetHeight( pos[0], pos[1] );
        }
        else
        {
            pos[2] = rd;
        }
        if ( type == 1 )
        {
            rd = fieldrand( 40 );
            direc[2] = -( rd + 10 );
        }
    }
    else
    {
        if ( type == 3 )
        {
            eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_o_spark_s0_", 0 ), 1 );
        }
        else
        {
            eff = new ccEff( (ccEffChunk *)ccs->GetChunkAdrsF( "EFF_sfa8fir1", 0 ), 1 );
        }
        eff->scaleX = 0.5f;
        eff->scaleY = 0.5f;
        calcPos2( pos, direc, range, speed );
    }
    eff->SetFogSw( 0 );
}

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
void SNOW::Move()
{
    float lp[4];
    float r;
    int rd;

    sceVu0AddVector( pos, pos, direc );
    pos[3] = 1.0f;
    if ( type != 3 )
    {
        ccTransPosW2P( lp, pos );
    }
    if ( type != 3 )
    {
        if ( lp[0] > 1300.0f )
        {
            lp[0] -= 2600.0f;
            ccTransPosP2W( pos, lp );
        }
        if ( lp[0] < -1300.0f )
        {
            lp[0] += 2600.0f;
            ccTransPosP2W( pos, lp );
        }
        if ( lp[1] > 1300.0f )
        {
            lp[1] -= 2600.0f;
            ccTransPosP2W( pos, lp );
        }
        if ( lp[1] < -1300.0f )
        {
            lp[1] += 2600.0f;
            ccTransPosP2W( pos, lp );
        }
    }
    if ( type != 3 )
    {
        ccTransPosP2W( eff->pos, lp );
    }
    else
    {
        sceVu0CopyVector( eff->pos, pos );
    }
    if ( type == 0 || type == 1 )
    {
        if ( pos[2] < 0.0f )
        {
            calcPos( pos, direc, range, speed );
            if ( type == 1 )
            {
                rd = fieldrand( 40 );
                direc[2] = -( rd + 10 );
            }
        }
    }
    else
    {
        life--;
        cnt--;
        if ( cnt == 0 )
        {
            cnt = fieldrand( 10 ) + 3;
            r = fieldrand( (int)range );
            r = ( r - range / 2.0f ) / 10.0f;
            direc[0] = r;
            r = fieldrand( (int)range );
            r = ( r - range / 2.0f ) / 10.0f;
            direc[1] = r;
        }
        if ( life == 0 )
        {
            if ( type == 3 )
            {
                calcPos3( basePos, pos, direc, range, speed );
            }
            else
            {
                calcPos2( pos, direc, range, speed );
            }
            if ( type != 3 )
            {
                ccTransPosW2P( lp, pos );
            }
            if ( type != 3 )
            {
                ccTransPosP2W( eff->pos, lp );
            }
            else
            {
                sceVu0CopyVector( eff->pos, pos );
            }
            life = fieldrand( 60 ) + 20;
        }
    }
}

/*
================
SNOW::Draw
================
*/
void SNOW::Draw()
{
    if ( type == 2 || type == 3 )
    {
        if ( life < 32 )
        {
            ccSetEffTransparency( eff, life / 100.0f );
        }
        else
        {
            ccSetEffTransparency( eff, 1.0f );
        }
    }
    eff->Draw( 0 );
}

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

#ifdef NON_MATCHING
// degrees to radians through a 16-bit angle, as anmctrl.cpp's (invented name: retail inlines it; its
// short leaves no debug-info entry)
static inline float DegToRad( float deg )
{
    volatile short t;

    t = (short)( deg * ( 32768.0f / 180.0f ) );
    return t * ( PI / 32768.0f );
}
#endif

/*
================
CLOUD::SetPos
================
*/
#ifdef NON_MATCHING // 00504400 SetPos__5CLOUDFv MATCH-PENDING: byte-exact only with DegToRad's short volatile (R17): the same short round trip as CLOUD::Move (sh/lh 78(sp))
void CLOUD::SetPos()
{
    float ppos[4];
    int p;

    eff->scaleX = 2.0f;
    eff->scaleY = 2.0f;
    switch ( type )
    {
    case 0:
        sceVu0CopyVector( ppos, plw.pw->pos );
        ccSetEffTransparency( eff, 0.8f );
        p = fieldrand( 5000 );
        pos[0] = ( p - 2500 ) + ppos[0];
        p = fieldrand( 5000 );
        pos[1] = ( p - 2500 ) + ppos[1];
        p = fieldrand( 400 );
        pos[2] = ( p - 200 ) + ppos[2];
        speed = fieldrand( 15 ) + 5;
        rot = (int)fieldrand( 360 );
        break;
    case 1:
        p = fieldrand( 25000 );
        pos[0] = p - 12500;
        p = fieldrand( 25000 );
        pos[1] = p - 12500;
        p = fieldrand( 300 );
        pos[2] = -800 - p;
        speed = fieldrand( 100 );
        speed += 100;
        rot = (int)fieldrand( 360 );
        break;
    case 2:
        eff->scaleX = 0.5f;
        eff->scaleY = 0.5f;
        p = fieldrand( 15000 );
        pos[0] = p - 7500;
        p = fieldrand( 15000 );
        pos[1] = p - 7500;
        pos[2] = 0.0f;
        speed = fieldrand( 20 );
        speed += 60;
        rot = (int)fieldrand( 360 );
        break;
    case 3:
        sceVu0CopyVector( ppos, plw.pw->pos );
        ccSetEffTransparency( eff, 0.8f );
        p = fieldrand( 1000 );
        if ( fieldrand( 100 ) > 50 )
        {
            pos[0] = ppos[0] + ( p + 500 );
        }
        else
        {
            pos[0] = ppos[0] - ( p + 500 );
        }
        p = fieldrand( 1000 );
        if ( fieldrand( 100 ) > 50 )
        {
            pos[1] = ppos[1] + ( p + 500 );
        }
        else
        {
            pos[1] = ppos[1] - ( p + 500 );
        }
        p = fieldrand( 400 );
        pos[2] = ( p - 200 ) + ppos[2];
        speed = fieldrand( 15 ) + 20;
        rot = (int)fieldrand( 360 );
        break;
    }
    eff->rotate = DegToRad( rot );
    patNum = fieldrand( eff->patNum );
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


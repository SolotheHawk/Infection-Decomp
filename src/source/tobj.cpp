// tobj.cpp -- TOBJ and BIRD: the field's wandering objects and flying birds

#include <math.h>

#include "source/tobj.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/syshelper.h"
#include "system/sysdrawenv.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "source/calc.h"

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
#ifdef NON_MATCHING // 005d08d0 Draw__4TOBJFv OPEN: 53 of 309 words, size or frame: retail holds ccDrawEnv::active across the shadowAlpha conversion (a setter), keeps type in a2 where this build uses a0, and one word of size elsewhere (AGENTS.md, inline context)
void TOBJ::Draw()
{
    float dogPos[4];
    float dogRot[4];
    ccCoord *coord;
    ccSubstSearchResult result( 64 );

    if ( sleep )
    {
        return;
    }
    anm->Animate();
    if ( type == 4 )
    {
        dog[0]->Animate();
        dog[1]->Animate();
    }
    if ( type == 0 )
    {
        anm->SetLocalTp( 0.8f );
    }
    else
    {
        anm->SetLocalTp( 1.0f );
    }
    if ( life > 100 && alpha < 1.0f )
    {
        alpha += 0.01f;
        if ( type == 0 || type == 2 )
        {
            if ( alpha > 0.8f )
            {
                alpha = 0.8f;
            }
        }
        else
        {
            if ( alpha > 1.0f )
            {
                alpha = 1.0f;
            }
        }
        anm->SetLocalTp( alpha );
        if ( type == 4 )
        {
            dog[0]->SetLocalTp( alpha );
            dog[1]->SetLocalTp( alpha );
        }
    }
    if ( life < 100 )
    {
        alpha -= 0.01f;
        if ( alpha < 0.0f )
        {
            alpha = 0.0f;
        }
        anm->SetLocalTp( alpha );
        if ( type == 4 )
        {
            dog[0]->SetLocalTp( alpha );
            dog[1]->SetLocalTp( alpha );
        }
    }
    if ( type != 3 )
    {
        anm->SetMatrix_PosRotZYX( pos, rot );
        if ( type == 4 )
        {
            dogRot[0] = rot[0];
            dogRot[1] = 0.0f;
            dogRot[2] = rot[2];
            result.num = 0;
            anm->GetSubstAdrs( "OBJ_dummy_rei0", &result );
            coord = (ccCoord *)result.tbl[0].adrs;
            if ( coord->parent == 0 )
            {
                sceVu0CopyMatrix( coord->lwMatrix, coord->matrix );
                coord->matCalcSW = 0;
            }
            else
            {
                coord->_SetLWMatrix();
            }
            sceVu0CopyVector( dogPos, coord->lwMatrix[3] );
            dog[0]->SetMatrix_PosRotZYX( dogPos, dogRot );
            result.num = 0;
            anm->GetSubstAdrs( "OBJ_dummy_rei1", &result );
            coord = (ccCoord *)result.tbl[0].adrs;
            if ( coord->parent == 0 )
            {
                sceVu0CopyMatrix( coord->lwMatrix, coord->matrix );
                coord->matCalcSW = 0;
            }
            else
            {
                coord->_SetLWMatrix();
            }
            sceVu0CopyVector( dogPos, coord->lwMatrix[3] );
            dog[1]->SetMatrix_PosRotZYX( dogPos, dogRot );
        }
    }
    else
    {
        rot[0] = 1.0471976f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        anm->SetMatrix_PosRotZYX( pos, rot );
    }
    if ( type == 0 || type == 2 || type == 4 )
    {
        if ( alpha != 0.0f )
        {
            tobjSeLoop( pos, alpha );
        }
    }
    if ( clip == 0 )
    {
        ccDrawEnv::active->shadowLength = 3.0f * pos[2];
        ccDrawEnv::active->shadowAlpha = ( (int)( 256.0f * alpha ) + 1 ) >> 1;
        ccDrawEnv::active->shadowPacket = worldman->shadow2;
        anm->Draw();
        if ( type == 4 )
        {
            dog[0]->Draw();
            dog[1]->Draw();
        }
        ccDrawEnv::active->shadowPacket = worldman->shadow;
    }
}
#endif

/*
================
TOBJ::Move
================
*/
#ifdef NON_MATCHING // 005d0db0 Move__4TOBJFv OPEN: 4 of 388 words, register only: after both vftoi12 conversions retail does qmfc2 into a0 and sign-extends in place, this build does qmfc2 into v1 (the dead input) and sign-extends into a0; tried int, long and u_long128 results, early-clobber, clobbers, split asm statements, several wrapper shapes
// invented name: the conversion as a value (retail records no local for the VU0 result). It belongs beside
// ccVu0FtoI12 in system.h once a compiled function uses it; there it shifts other units' inline context
static inline int ccFtoI12( float f )
{
    u_long128 d;

    ccVu0FtoI12( d, f );
    return (int)d;
}

void TOBJ::Move()
{
    float add[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float u = 0.0f;
    static float v = 0.0f;
    ccMaterial *mat;
    int tmp;
    float lp[4];
    float h;
    float tp[4];

    if ( sleep )
    {
        sleep--;
        return;
    }
    switch ( type )
    {
    case 0:
    case 2:
    case 4:
        add[0] = speed * sinf( r );
        add[1] = -speed * cosf( r );
        sceVu0AddVector( pos, pos, add );
        ccTransPosW2P( lp, pos );
        ccTransPosP2W( pos, lp );
        clip = 0;
        if ( sqrt( lp[0] * lp[0] + lp[1] * lp[1] ) > 19200.0 )
        {
            clip = 1;
        }
        h = worldman->GetHeight( pos[0], pos[1] );
        if ( h > 0.0f )
        {
            pos[2] = h + 2400.0f;
        }
        else
        {
            pos[2] = 2400.0f;
        }
        break;
    case 1:
        clip = 0;
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sft2clo1", 0 );
        mat->v = ccFtoI12( u ) - mat->chunk->cropV;
        u += 0.003f;
        if ( u > 1.0f )
        {
            u -= 1.0f;
        }
        mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sft2clo2", 0 );
        mat->v = ccFtoI12( v ) - mat->chunk->cropV;
        v += 0.0015f;
        if ( v > 1.0f )
        {
            v -= 1.0f;
        }
        ccTransPosW2P( lp, pos );
        ccTransPosP2W( pos, lp );
        h = worldman->GetHeight( pos[0], pos[1] );
        if ( h > 0.0f )
        {
            pos[2] = h + 4000.0f;
        }
        else
        {
            pos[2] = 4000.0f;
        }
        break;
    case 3:
        clip = 0;
        ccTransPosW2P( lp, pos );
        ccTransPosP2W( pos, lp );
        h = worldman->GetHeight( pos[0], pos[1] );
        if ( h > 0.0f )
        {
            pos[2] = h + 6000.0f;
        }
        else
        {
            pos[2] = 6000.0f;
        }
        break;
    }
    life--;
    if ( life == 0 )
    {
        tmp = fieldrand( 360 ) - 180;
        r = tmp / 57.295776f;
        rot[2] = r;
        life = fieldrand( 500 ) + 230;
        alpha = 0.0f;
        sceVu0CopyVector( pos, plw.pw->pos );
        tmp = fieldrand( 15000 ) - 7500;
        pos[0] += tmp;
        tmp = fieldrand( 15000 ) - 7500;
        pos[1] += tmp;
        h = worldman->GetHeight( pos[0], pos[1] );
        if ( h > 0.0f )
        {
            pos[2] = h + 2400.0f;
        }
        else
        {
            pos[2] = 2400.0f;
        }
        if ( type == 1 )
        {
            pos[2] += 1600.0f;
            rot[2] = 0.0f;
            tp[0] = pos[0];
            tp[1] = pos[1];
            rot[0] = ccGetDirc( tp, lp );
            rot[0] /= 4.0f;
            tp[0] = pos[0];
            tp[1] = pos[2];
        }
        if ( type == 3 )
        {
            sceVu0CopyVector( pos, plw.pw->pos );
            tmp = fieldrand( 4000 );
            pos[0] += tmp - 2000.0f;
            tmp = fieldrand( 4000 );
            pos[1] += tmp - 2000.0f;
        }
        sleep = fieldrand( 100 ) + 30;
    }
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


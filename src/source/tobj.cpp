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
#ifdef NON_MATCHING // 005d08d0 Draw__4TOBJFv OPEN: 60 of 309 words, ccDrawEnv::active loaded before the shadowAlpha value, anm->localtp constant order, type in a2 (AGENTS.md, inline context); also stand-ins (ccAnm animate helper, ccSubstSearchResult inline ctor/dtor, ccSubstSearchTbl layout)
// Parked: retail expands an inline ccAnm animate helper (it belongs in libccs2.h) and
// ccSubstSearchResult's inline constructor and destructor (they belong in syshelper.h, with
// ccSubstSearchTbl's definition). AnimateX, the explicit Reset and delete[] and the adrs cast stand
// in for them.

inline void AnimateX( ccAnm *anm )
{
    if ( anm->anmIndex )
    {
        anm->_AnimateForward( anm->frameSpd );
    }
}

void TOBJ::Draw()
{
    float dogPos[4];
    float dogRot[4];
    ccCoord *coord;
    ccSubstSearchResult result;

    result.tbl = 0;
    result.Reset( 64 );
    if ( sleep )
    {
        if ( result.tbl )
        {
            delete[] result.tbl;
        }
        return;
    }
    AnimateX( anm );
    if ( type == 4 )
    {
        AnimateX( dog[0] );
        AnimateX( dog[1] );
    }
    if ( type == 0 )
    {
        anm->localtp = 0.8f;
    }
    else
    {
        anm->localtp = 1.0f;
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
        anm->localtp = alpha;
        if ( type == 4 )
        {
            dog[0]->localtp = alpha;
            dog[1]->localtp = alpha;
        }
    }
    if ( life < 100 )
    {
        alpha -= 0.01f;
        if ( alpha < 0.0f )
        {
            alpha = 0.0f;
        }
        anm->localtp = alpha;
        if ( type == 4 )
        {
            dog[0]->localtp = alpha;
            dog[1]->localtp = alpha;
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
            coord = *(ccCoord **)result.tbl;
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
            coord = *(ccCoord **)result.tbl;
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
    if ( result.tbl )
    {
        delete[] result.tbl;
    }
}
#endif

/*
================
TOBJ::Move
================
*/
#ifdef NON_MATCHING // 005d0db0 Move__4TOBJFv OPEN: not reconstructed; two function-static floats (u, v) with init guards, and VU0 vftoi12 conversions (no C spelling)
void TOBJ::Move()
{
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


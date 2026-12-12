// hit.cpp -- land hit checks against the current area

#include "source/hit.h"
#include "source/camera.h"
#include "source/mother.h"
#include "system/libhit.h"
#include "system/system.h"
#include "source/world_man.h"
#include "source/player.h"
#include "sdk/libvu0.h"

/*
================
ccSpadAlloc
================
*/
// invented name: takes size bytes, rounded up to a quadword, off the scratch-pad stack (the caller gives them
// back)
inline void *ccSpadAlloc( int size )
{
    void *p;

    size = ( size + 15 ) & ~15;
    p = (void *)ccSys->spadAdrs;
    ccSys->spadAdrs += size;
    return p;
}

/*
================
initHitCheck
================
*/
void initHitCheck()
{
    int area;
    int areaPrev;

    area = game->area;
    areaPrev = game->areaPrev;
    if ( areaPrev == -1 || area == 0 || ( area == 1 && areaPrev == 0 ) )
    {
        initHitCheck1();
    }
}

/*
================
ccLandHitCheck
================
*/
float ccLandHitCheck( float *pos, unsigned int mask )
{
    struct SP
    {
        float mesh[4];
        float model[4];
        float s[4];
        float mp[4];
    };

    SP *sp;
    float resultZ;
    float d;

    sp = (SP *)ccSpadAlloc( sizeof( SP ) );
    ccTransPosW2M( sp->mp, pos );
    sceVu0CopyVector( sp->s, sp->mp );
    sceVu0CopyVector( sp->model, sp->mp );
    sp->s[2] += 105.0f;
    sp->model[2] -= 1000.0f;
    d = ccHitCheckLM2( sp->s, sp->model, mask );
    if ( d == -1.0f )
    {
        sp->model[2] = sp->mp[2];
    }
    switch ( game->area )
    {
    case 0:
        resultZ = sp->model[2];
        break;
    case 2:
        resultZ = sp->model[2];
        break;
    case 1:
        if ( !worldman->CheckEventArea() )
        {
            if ( d == -1.0f )
            {
                sceVu0CopyVector( sp->mesh, sp->mp );
                sp->mesh[3] = 1.0f;
                resultZ = sp->mesh[2] = ccSetGroundHeight( sp->mesh[0], sp->mesh[1] );
                if ( resultZ < 0.0f )
                {
                    resultZ = sp->mp[2];
                    sp->mesh[2] = resultZ;
                }
                sceVu0CopyVector( hitResultNearest.cp, sp->mesh );
                ccVu0ClearVector( hitResultNearest.nv );
                hitResultNearest.nv[2] = 1.0f;
                hitResultNearest.dist = 0.0f;
                hitResultNearest.model = 0;
                hitResultNearest.face.attlibute = worldman->defSE | 0x20000f0f;
                hitResult[0] = hitResultNearest;
                hitResultNum = 1;
            }
            else
            {
                resultZ = sp->model[2];
            }
        }
        else
        {
            resultZ = sp->model[2];
        }
        break;
    default:
        resultZ = sp->model[2];
        break;
    }
    ccSys->spadAdrs = (unsigned int)sp;
    return resultZ;
}

/*
================
ccLandHitCheck2
================
*/
float ccLandHitCheck2( float *pos, float offsetZ, unsigned int mask )
{
    struct SP
    {
        float s[4];
        float e[4];
        float mp[4];
    };

    float d;
    float d2;
    float z;
    SP *sp;
    float result;

    result = 9900.0f;
    sp = (SP *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( sp + 1 );
    ccTransPosW2M( sp->mp, pos );
    sceVu0CopyVector( sp->s, sp->mp );
    sceVu0CopyVector( sp->e, sp->s );
    z = sp->e[2] + offsetZ;
    sp->e[2] = z;
    d = ccHitCheckLM2( sp->s, sp->e, mask );
    if ( game->area == 1 && !worldman->CheckEventArea() )
    {
        d2 = ccSetGroundHeight( sp->mp[0], sp->mp[1] );
        if ( d == -1.0f )
        {
            if ( d2 >= z )
            {
                result = d2;
            }
        }
        else if ( d2 >= z && d2 > sp->e[2] )
        {
            result = d2;
        }
        else if ( sp->e[2] >= z && sp->e[2] > d2 )
        {
            result = sp->e[2];
        }
        if ( result != -1.0f )
        {
            goto done;
        }
    }
    if ( d != -1.0f && sp->e[2] >= z )
    {
        result = sp->e[2];
    }
done:
    ccSys->spadAdrs = (unsigned int)sp;
    return result;
}

// fractal.cpp -- fractal terrain heights, natural splines and the fireflies of the fields

#include "source/fractal.h"
#include "source/camera.h"
#include "source/calc.h"
#include "source/player.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include <math.h>
#include <string.h>

/*
================
NSPLINE::PreCalc
================
*/
void NSPLINE::PreCalc()
{
    float r2;
    float r3;
    float r0;
    float r1;
    float *localVal;
    int step;
    int i;

    step = size / ( keyNum - 1 );
    localVal = new float[keyNum + 2];
    nowFrame = 0;
    nowKey = 0;
    for ( i = 0; i < keyNum; i++ )
    {
        localVal[i] = path[i].val;
    }
    localVal[keyNum] = path[keyNum - 1].val;
    localVal[keyNum + 1] = path[keyNum - 1].val;
    for ( i = 0; i < keyNum; i++ )
    {
        path[i].frameno = step * i;
        if ( i == 0 )
        {
            path[i].frameno = 0;
        }
        if ( i == keyNum - 1 )
        {
            path[i].frameno = size;
        }
    }
    for ( i = 0; i < keyNum; i++ )
    {
        if ( i < keyNum - 1 )
        {
            path[i].framespan = path[i + 1].frameno - path[i].frameno;
        }
        else
        {
            path[i].framespan = 10.0f;
        }
    }
    for ( i = 0; i < keyNum; i++ )
    {
        r0 = localVal[i];
        r1 = localVal[i + 1];
        if ( i == 0 )
        {
            r2 = r1 - r0;
        }
        else
        {
            r2 = ( path[i].framespan * ( r0 - localVal[i - 1] ) +
                   path[i - 1].framespan * ( r1 - r0 ) ) /
                 ( path[i - 1].framespan + path[i].framespan );
        }
        if ( i == keyNum - 1 )
        {
            r3 = localVal[i + 2] - r1;
        }
        else
        {
            r3 = ( path[i].framespan * ( localVal[i + 2] - r1 ) +
                   path[i + 1].framespan * ( r1 - r0 ) ) /
                 ( path[i].framespan + path[i + 1].framespan );
        }
        path[i].a = 2.0f * r0 - 2.0f * r1 + r2 + r3;
        path[i].b = -3.0f * r0 + 3.0f * r1 - 2.0f * r2 - r3;
        path[i].c = r2;
        path[i].d = r0;
    }
    delete[] localVal;
}

/*
================
FIREFLY::FIREFLY
================
*/
FIREFLY::FIREFLY()
{
    int i;

    t = 0.0f;
    flag = 0;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    anum = fieldrand( 100 );
    eff = 0;
    for ( i = 0; i < 3; i++ )
    {
        spark[i] = 0;
    }
    for ( i = 0; i < 16; i++ )
    {
        blur[i] = 0;
    }
    sparkNum = 0;
    blurNum = 0;
    hack = 0;
    sleep = step = 1;
    blurMax = 8;
}

/*
================
FIREFLY::~FIREFLY
================
*/
FIREFLY::~FIREFLY()
{
    int i;

    delete eff;
    for ( i = 0; i < 3; i++ )
    {
        delete spark[i];
    }
    for ( i = 0; i < 16; i++ )
    {
        delete blur[i];
    }
    delete pathX1;
    delete pathY1;
    delete pathZ1;
}

/*
================
FIREFLY::SetBasePosition
================
*/
void FIREFLY::SetBasePosition( float *p )
{
    sceVu0CopyVector( base, p );
    base[2] += fieldrand( 200 ) + 100;
    sceVu0CopyVector( oldPos, base );
}

/*
================
FIREFLY::Init
================
*/
void FIREFLY::Init( ccStream *c, char *name, char *name2, int l )
{
    float scale = 0.6f;
    int i;

    ccs = c;
    eff = new ccEff( ccs, name, 1 );
    eff->SetFogSw( 0 );
    for ( i = 0; i < 16; i++ )
    {
        blur[i] = new ccEff( ccs, name2, 1 );
        blur[i]->scaleX = scale;
        blur[i]->scaleY = scale;
        blur[i]->SetFogSw( 0 );
        scale -= 0.04f;
    }
    pathX1 = new NSPLINE;
    pathX1->SetKeyNum( 5 );
    pathX1->size = l;
    if ( fieldrand( 100 ) > 50 )
    {
        pathX1->SetKey( 0, 0.0f );
        pathX1->SetKey( 1, 600.0f );
        pathX1->SetKey( 2, 1200.0f );
        pathX1->SetKey( 3, 600.0f );
        pathX1->SetKey( 4, 0.0f );
    }
    else
    {
        pathX1->SetKey( 0, 1200.0f );
        pathX1->SetKey( 1, 600.0f );
        pathX1->SetKey( 2, 0.0f );
        pathX1->SetKey( 3, 600.0f );
        pathX1->SetKey( 4, 1200.0f );
    }
    pathY1 = new NSPLINE;
    pathY1->size = l;
    for ( i = 0; i < pathY1->keyNum; i++ )
    {
        scale = fieldrand( 1200 );
        pathY1->SetKey( i, scale );
    }
    pathZ1 = new NSPLINE;
    pathZ1->size = l;
    for ( i = 0; i < pathZ1->keyNum; i++ )
    {
        scale = fieldrand( 350 );
        pathZ1->SetKey( i, scale );
    }
    scale = pathY1->path[0].val;
    i = pathY1->keyNum - 1;
    pathY1->SetKey( i, scale );
    scale = pathZ1->path[0].val;
    i = pathZ1->keyNum - 1;
    pathZ1->SetKey( i, scale );
    pathX1->PreCalc();
    pathY1->PreCalc();
    pathZ1->PreCalc();
}

/*
================
FIREFLY::Init
================
*/
#ifdef NON_MATCHING // 005b2900 Init__7FIREFLYFP8ccStreami OPEN: 130 of 485 words, register/schedule: the saved registers of this, i, the temporary and l are rotated
void FIREFLY::Init( ccStream *c, int l )
{
    float tp = 1.0f;
    float scale = 2.4f;
    int i;

    hack = 1;
    ccs = c;
    eff = new ccEff( ccs, "EFF_sfzdigi0", 1 );
    eff->SetFogSw( 0 );
    eff->scaleX = scale;
    eff->scaleY = scale;
    sleep = 6;
    for ( i = 0; i < 16; i++ )
    {
        blur[i] = new ccEff( ccs, "EFF_sfzdigi1", 1 );
        blur[i]->scaleX = scale;
        blur[i]->scaleY = scale;
        blur[i]->SetFogSw( 0 );
        tp -= 0.04f;
    }
    pathX1 = new NSPLINE;
    pathX1->SetKeyNum( 5 );
    pathX1->size = l;
    if ( fieldrand( 100 ) > 50 )
    {
        pathX1->SetKey( 0, 0.0f );
        pathX1->SetKey( 1, 600.0f );
        pathX1->SetKey( 2, 1200.0f );
        pathX1->SetKey( 3, 600.0f );
        pathX1->SetKey( 4, 0.0f );
    }
    else
    {
        pathX1->SetKey( 0, 1200.0f );
        pathX1->SetKey( 1, 600.0f );
        pathX1->SetKey( 2, 0.0f );
        pathX1->SetKey( 3, 600.0f );
        pathX1->SetKey( 4, 1200.0f );
    }
    pathY1 = new NSPLINE;
    pathY1->size = l;
    for ( i = 0; i < pathY1->keyNum; i++ )
    {
        tp = fieldrand( 1200 );
        pathY1->SetKey( i, tp );
    }
    pathZ1 = new NSPLINE;
    pathZ1->size = l;
    for ( i = 0; i < pathZ1->keyNum; i++ )
    {
        tp = fieldrand( 350 );
        pathZ1->SetKey( i, tp );
    }
    tp = pathY1->path[0].val;
    i = pathY1->keyNum - 1;
    pathY1->SetKey( i, tp );
    tp = pathZ1->path[0].val;
    i = pathZ1->keyNum - 1;
    pathZ1->SetKey( i, tp );
    pathX1->PreCalc();
    pathY1->PreCalc();
    pathZ1->PreCalc();
    alpha = 0;
    dirc = 0;
    step = 6;
    blurMax = 16;
}
#endif

/*
================
FIREFLY::Move
================
*/
#ifdef NON_MATCHING // 005b30a0 Move__7FIREFLYFv OPEN: 24 of 621 words, register/schedule: float registers in the random step of vec, and a2 where ours loads a0 (the helpers' register record closes part of it)
void FIREFLY::Move()
{
    float lp[4];
    float vec[4];
    float y;
    float x;
    float l;
    int r;
    int j;
    int i;

    if ( t < 1.0f )
    {
        t += 0.1f;
    }
    pos[0] = base[0] + pathX1->GetValue();
    pos[1] = base[1] + pathY1->GetValue();
    pos[2] = base[2] + pathZ1->GetValue();
    sleep--;
    if ( sleep == 0 )
    {
        for ( i = blurMax - 1; i > 0; i-- )
        {
            sceVu0CopyVector( blurPos[i], blurPos[i - 1] );
        }
        sceVu0CopyVector( blurPos[0], oldPos );
        if ( blurNum < blurMax )
        {
            blurNum++;
        }
        sleep = step;
    }
    sceVu0SubVector( vec, oldPos, pos );
    sceVu0CopyVector( oldPos, pos );
    anum++;
    if ( anum >= 100 )
    {
        anum = 0;
    }
    ccTransPosW2P( lp, pos );
    l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    if ( l > 3000.0f )
    {
        t = 0.0f;
        base[0] = fieldrand( 5000 );
        base[1] = fieldrand( 5000 );
        base[0] -= 2500.0f;
        base[1] -= 2500.0f;
        ccTransPosP2W( base, base );
        if ( worldman->GetFieldType() != 4 )
        {
            base[2] = worldman->GetHeight( base[0], base[1] );
        }
        else
        {
            base[2] = 0.0f;
        }
    }
    if ( !hack )
    {
        if ( sparkNum < 3 && fieldrand( 100 ) > 80 )
        {
            for ( i = 0; i < 3; i++ )
            {
                if ( !spark[i] )
                {
                    break;
                }
            }
            sparkNum++;
            spark[i] = new FIREFLY2;
            if ( fieldrand( 100 ) > 40 )
            {
                sceVu0Normalize( vec, vec );
                r = fieldrand( 100 );
                vec[0] += r / 100.0f - 0.5f;
                r = fieldrand( 100 );
                vec[1] += r / 100.0f - 0.5f;
                r = fieldrand( 100 );
                vec[2] += r / 100.0f - 0.5f;
                if ( worldman->GetFieldType() == 9 )
                {
                    spark[i]->Init( ccs, "EFF_sfzfir1", pos, vec );
                }
                else
                {
                    spark[i]->Init( ccs, "EFF_sfpfir_1", pos, vec );
                }
                spark[i]->speed = 1.5f;
                spark[i]->eff[0]->scaleX = 0.5f;
                spark[i]->eff[0]->scaleY = 0.5f;
            }
            else
            {
                for ( j = 0; j < 3; j++ )
                {
                    r = fieldrand( 200 );
                    vec[j] = r / 100.0f - 1.0f;
                }
                if ( worldman->GetFieldType() == 9 )
                {
                    spark[i]->Init( ccs, "EFF_sfzfir1", pos, vec,
                                    fieldrand( 5 ) + 15 );
                }
                else
                {
                    spark[i]->Init( ccs, "EFF_sfpfir_1", pos, vec,
                                    fieldrand( 5 ) + 15 );
                }
                spark[i]->speed = 5.0f;
                spark[i]->eff[0]->scaleX = 0.7f;
                spark[i]->eff[0]->scaleY = 0.7f;
            }
        }
        if ( sparkNum )
        {
            for ( i = 0; i < 3; i++ )
            {
                if ( spark[i] )
                {
                    spark[i]->Move();
                    if ( spark[i]->eff[0]->scaleX == 0.7f )
                    {
                        sceVu0AddVector( spark[i]->pos[0], pos, spark[i]->ofs );
                    }
                    if ( spark[i]->life == 0 )
                    {
                        delete spark[i];
                        spark[i] = 0;
                        sparkNum--;
                    }
                }
            }
        }
    }
}
#endif

/*
================
FIREFLY::Draw
================
*/
void FIREFLY::Draw()
{
    int i;

    if ( base[2] != -500.0f )
    {
        eff->transparency = t;
        ccTransPosW2P( pos, pos );
        ccTransPosP2W( pos, pos );
        if ( hack == 1 )
        {
            eff->Draw( pos, 0 );
        }
        else
        {
            eff->Draw( pos, anum );
        }
        for ( i = 0; i < blurNum; i++ )
        {
            ccTransPosW2P( blurPos[i], blurPos[i] );
            ccTransPosP2W( blurPos[i], blurPos[i] );
            if ( hack == 1 )
            {
                blur[i]->Draw( blurPos[i], fieldrand( 15 ) );
            }
            else
            {
                blur[i]->Draw( blurPos[i], anum );
            }
        }
        if ( sparkNum )
        {
            for ( i = 0; i < 3; i++ )
            {
                if ( spark[i] )
                {
                    spark[i]->Draw();
                }
            }
        }
    }
}

/*
================
FRACTAL2::FRACTAL2
================
*/
FRACTAL2::FRACTAL2( int len )
{
    size = len;
    keyNum = 5;
    min = 128;
    max = 768;
    height = new float[size * size];
    splineData = new tagNSPLINEDATA[keyNum];
}

/*
================
FRACTAL2::~FRACTAL2
================
*/
FRACTAL2::~FRACTAL2()
{
    delete[] height;
    delete[] splineData;
}

/*
================
FRACTAL2::getHeight
================
*/
float FRACTAL2::getHeight( int x, int y )
{
    return height[y * size + x];
}

/*
================
FRACTAL2::InitNaturalSpline
================
*/
void FRACTAL2::InitNaturalSpline( tagNSPLINEDATA *data )
{
    float r2;
    float r3;
    float r0;
    float r1;
    float *localVal;
    int step;
    int i;

    step = size / ( keyNum - 1 );
    localVal = new float[keyNum + 2];
    nowFrame = 0;
    nowKey = 0;
    for ( i = 0; i < keyNum; i++ )
    {
        localVal[i] = data[i].val;
    }
    localVal[keyNum] = data[keyNum - 1].val;
    localVal[keyNum + 1] = data[keyNum - 1].val;
    for ( i = 0; i < keyNum; i++ )
    {
        data[i].frameno = step * i;
        if ( i == 0 )
        {
            data[i].frameno = 0;
        }
        if ( i == keyNum - 1 )
        {
            data[i].frameno = size;
        }
    }
    for ( i = 0; i < keyNum; i++ )
    {
        if ( i < keyNum - 1 )
        {
            data[i].framespan = data[i + 1].frameno - data[i].frameno;
        }
        else
        {
            data[i].framespan = 10.0f;
        }
    }
    for ( i = 0; i < keyNum; i++ )
    {
        r0 = localVal[i];
        r1 = localVal[i + 1];
        if ( i == 0 )
        {
            r2 = r1 - r0;
        }
        else
        {
            r2 = ( data[i].framespan * ( r0 - localVal[i - 1] ) +
                   data[i - 1].framespan * ( r1 - r0 ) ) /
                 ( data[i - 1].framespan + data[i].framespan );
        }
        if ( i == keyNum - 1 )
        {
            r3 = localVal[i + 2] - r1;
        }
        else
        {
            r3 = ( data[i].framespan * ( localVal[i + 2] - r1 ) +
                   data[i + 1].framespan * ( r1 - r0 ) ) /
                 ( data[i].framespan + data[i + 1].framespan );
        }
        data[i].a = 2.0f * r0 - 2.0f * r1 + r2 + r3;
        data[i].b = -3.0f * r0 + 3.0f * r1 - 2.0f * r2 - r3;
        data[i].c = r2;
        data[i].d = r0;
    }
    delete[] localVal;
}

/*
================
FRACTAL2::Generate
================
*/
void FRACTAL2::Generate()
{
    int i;
    int j;
    float *val;
    float vv;

    val = new float[size * keyNum];
    vv = 100.0f;
    for ( j = 0; j < keyNum; j++ )
    {
        for ( i = 0; i < keyNum; i++ )
        {
            if ( i == 0 || i == keyNum - 1 || j == 0 || j == keyNum - 1 )
            {
                splineData[i].val = fieldrand( min );
            }
            else
            {
                splineData[i].val = fieldrand( max );
            }
        }
        InitNaturalSpline( splineData );
        for ( i = 0; i < size; i++ )
        {
            val[j * size + i] = GetValue( splineData );
        }
    }
    for ( j = 0; j < size; j++ )
    {
        for ( i = 0; i < keyNum; i++ )
        {
            splineData[i].val = val[i * size + j];
        }
        InitNaturalSpline( splineData );
        CheckKey( splineData );
        for ( i = 0; i < size; i++ )
        {
            height[j * size + i] = GetValue( splineData );
            if ( height[j * size + i] < 0.0f )
            {
                if ( vv > height[j * size + i] )
                {
                    vv = height[j * size + i];
                }
                height[j * size + i] = 0.0f;
            }
        }
    }
    delete[] val;
}

/*
================
FIREFLY2::FIREFLY2
================
*/
FIREFLY2::FIREFLY2()
{
    int i;

    type = 0;
    t = 0.0f;
    flag = 0;
    range = 15.0f;
    cnt = fieldrand( 20 ) + 10;
    pos[0][0] = 0.0f;
    pos[0][1] = 0.0f;
    pos[0][2] = 0.0f;
    anum = fieldrand( 100 );
    sparkNum = 0;
    eff[0] = 0;
    for ( i = 0; i < 3; i++ )
    {
        spark[i] = 0;
    }
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 1.0f;
    isSpark = 0;
    speed = 1.0f;
}

/*
================
FIREFLY2::~FIREFLY2
================
*/
FIREFLY2::~FIREFLY2()
{
    int i;

    delete eff[0];
    for ( i = 0; i < 3; i++ )
    {
        delete spark[i];
    }
}

/*
================
FIREFLY2::SetBasePosition
================
*/
void FIREFLY2::SetBasePosition( float *b )
{
    int r;

    sceVu0CopyVector( base, b );
    if ( type == 0 )
    {
        r = fieldrand( 500 );
        pos[0][0] = r - 250;
        r = fieldrand( 500 );
        pos[0][1] = r - 250;
    }
    else
    {
        r = fieldrand( 3000 );
        pos[0][0] = r - 1500;
        r = fieldrand( 3000 );
        pos[0][1] = r - 1500;
    }
    sceVu0AddVector( pos[0], pos[0], base );
    pos[0][2] = fieldrand( 100 );
    if ( type == 1 )
    {
        pos[0][2] = worldman->GetHeight( pos[0][0], pos[0][1] ) +
                    fieldrand( 300 );
    }
    pos[0][3] = 1.0f;
}

/*
================
FIREFLY2::SetBasePosition2
================
*/
void FIREFLY2::SetBasePosition2( float *b )
{
    float camDirc[4];
    float m[4][4];
    int r;

    sceVu0CopyVector( base, b );
    if ( type == 0 )
    {
        r = fieldrand( 500 );
        pos[0][0] = r - 250;
        r = fieldrand( 500 );
        pos[0][1] = r - 250;
    }
    else
    {
        r = checkCameraType();
        if ( r == 1 )
        {
            cameraGetRot2( camDirc, 1 );
        }
        else
        {
            cameraGetRot( camDirc, 1 );
        }
        r = fieldrand( 3000 );
        pos[0][0] = r - 1500;
        r = fieldrand( 3000 );
        pos[0][1] = r - 1500;
        r = fieldrand( 300 );
        pos[0][2] = r;
        camDirc[0] = 0.0f;
        camDirc[1] = 0.0f;
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, camDirc );
        sceVu0ApplyMatrix( pos[0], m, pos[0] );
        pos[0][2] = worldman->GetHeight( pos[0][0], pos[0][1] );
    }
    sceVu0AddVector( pos[0], pos[0], base );
    pos[0][3] = 1.0f;
}

/*
================
FIREFLY2::Init
================
*/
void FIREFLY2::Init( ccStream *c, char *name )
{
    ofs[0] = ofs[1] = ofs[2] = 0.0f;
    ccs = c;
    life = fieldrand( 200 ) + 220;
    eff[0] = new ccEff( ccs, name, 1 );
    eff[0]->scaleX = 1.5f;
    eff[0]->scaleY = 1.5f;
    strcpy( effname, name );
}

/*
================
FIREFLY2::Init
================
*/
void FIREFLY2::Init( ccStream *c, char *name, float *p, float *d )
{
    ofs[0] = ofs[1] = ofs[2] = 0.0f;
    ccs = c;
    life = fieldrand( 30 ) + 60;
    isSpark = 1;
    sceVu0CopyVector( pos[0], p );
    sceVu0CopyVector( vec, d );
    eff[0] = new ccEff( ccs, name, 1 );
    eff[0]->scaleX = 0.75f;
    eff[0]->scaleY = 0.75f;
    strcpy( effname, name );
}

/*
================
FIREFLY2::Init
================
*/
void FIREFLY2::Init( ccStream *c, char *name, float *p, float *d, int l )
{
    ofs[0] = ofs[1] = ofs[2] = 0.0f;
    speed = 2.0f;
    ccs = c;
    life = l;
    isSpark = 1;
    sceVu0CopyVector( pos[0], p );
    sceVu0CopyVector( base, p );
    sceVu0CopyVector( vec, d );
    eff[0] = new ccEff( ccs, name, 1 );
    eff[0]->scaleX = 1.2f;
    eff[0]->scaleY = 1.2f;
    strcpy( effname, name );
}

/*
================
FIREFLY2::SetDirc
================
*/
void FIREFLY2::SetDirc( float *v )
{
    type = 1;
    speed = 2.0f;
    sceVu0CopyVector( vec, v );
}

/*
================
FIREFLY2::Move
================
*/
#ifdef NON_MATCHING // 005b5050 Move__8FIREFLY2Fv OPEN: 39 of 919 words, register/schedule: float register allocation only
void FIREFLY2::Move()
{
    float lp[4];
    float iVec[4];
    float y;
    float x;
    float l;
    int r;
    int j;
    int i;

    cameraGetPos( lp, camID );
    l = ccGetDist( lp, pos[0] );
    switch ( type )
    {
    case 0:
        ccTransPosW2P( lp, pos[0] );
        l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
        if ( l > 1000.0f )
        {
            return;
        }
        break;

    case 1:
        if ( l > 2000.0f )
        {
            t = 0.0f;
            sceVu0CopyVector( lp, plw.pw->pos );
            SetBasePosition2( lp );
            j = fieldrand( 2000 ) - 1000;
            vec[0] = j / 1000.0f;
            j = fieldrand( 2000 ) - 1000;
            vec[1] = j / 1000.0f;
            j = fieldrand( 2000 ) - 1000;
            vec[2] = j / 1000.0f;
        }
        break;
    }
    if ( !isSpark )
    {
        if ( life > 100 )
        {
            if ( t < 1.0f )
            {
                t += 0.1f;
                if ( t > 1.0f )
                {
                    t = 1.0f;
                }
            }
        }
        if ( life < 100 )
        {
            t = life / 100.0f;
        }
    }
    else
    {
        if ( t < 1.0f )
        {
            t += 0.1f;
            if ( t > 1.0f )
            {
                t = 1.0f;
            }
        }
    }
    life--;
    pos[0][0] += vec[0] * speed;
    pos[0][1] += vec[1] * speed;
    pos[0][2] += vec[2] * speed;
    ofs[0] += vec[0] * speed;
    ofs[1] += vec[1] * speed;
    ofs[2] += vec[2] * speed;
    anum++;
    if ( anum >= 100 )
    {
        anum = 0;
    }
    if ( !isSpark )
    {
        if ( sparkNum < 3 && fieldrand( 100 ) > 60 )
        {
            for ( i = 0; i < 3; i++ )
            {
                if ( !spark[i] )
                {
                    break;
                }
            }
            sparkNum++;
            spark[i] = new FIREFLY2;
            if ( fieldrand( 100 ) > 60 )
            {
                r = fieldrand( 100 );
                x = r / 100.0f - 0.5f;
                iVec[0] = -1.0f * vec[0];
                iVec[1] = -1.0f * vec[1];
                iVec[2] = -1.0f * vec[2];
                iVec[0] += x;
                r = fieldrand( 100 );
                iVec[1] += r / 100.0f - 0.5f;
                r = fieldrand( 100 );
                iVec[2] += r / 100.0f - 0.5f;
                spark[i]->Init( ccs, effname, pos[0], iVec );
            }
            else
            {
                for ( j = 0; j < 3; j++ )
                {
                    r = fieldrand( 200 );
                    iVec[j] = r / 100.0f - 1.0f;
                }
                spark[i]->Init( ccs, effname, pos[0], iVec,
                                fieldrand( 5 ) + 5 );
            }
            if ( type == 1 )
            {
                spark[i]->type = 1;
            }
            spark[i]->t = 0.2f;
        }
    }
    if ( sparkNum )
    {
        for ( i = 0; i < 3; i++ )
        {
            if ( spark[i] )
            {
                spark[i]->Move();
                if ( spark[i]->life == 0 )
                {
                    delete spark[i];
                    spark[i] = 0;
                    sparkNum--;
                }
            }
        }
    }
    if ( !isSpark )
    {
        cnt--;
        if ( cnt == 0 )
        {
            if ( type == 0 )
            {
                cnt = fieldrand( 20 ) + 10;
                vec[0] = ( fieldrand( (int)range ) - range / 2.0f ) / 10.0f;
                vec[1] = ( fieldrand( (int)range ) - range / 2.0f ) / 10.0f;
            }
            else
            {
                cnt = fieldrand( 60 ) + 60;
                j = fieldrand( 2000 ) - 1000;
                vec[0] = j / 1000.0f;
                j = fieldrand( 2000 ) - 1000;
                vec[1] = j / 1000.0f;
                j = fieldrand( 2000 ) - 1000;
                vec[2] = j / 1000.0f;
            }
        }
        if ( life == 0 )
        {
            if ( type == 0 )
            {
                SetBasePosition( lp );
            }
            else
            {
                SetBasePosition2( lp );
            }
            life = fieldrand( 200 ) + 220;
        }
    }
}
#endif

/*
================
FIREFLY2::Draw
================
*/
void FIREFLY2::Draw()
{
    float l;
    // the debug info records y and x; nothing reads them
    float y = 0.0f;
    float x = 0.0f;
    float lp[4];
    float wp[4];
    int i;

    if ( !isSpark && life < 100 )
    {
        t = 0.1f * life;
    }
    eff[0]->transparency = t;
    ccTransPosW2P( lp, pos[0] );
    l = sqrt( lp[0] * lp[0] + lp[1] * lp[1] );
    if ( l > 1000.0f )
    {
        return;
    }
    ccTransPosP2W( wp, lp );
    eff[0]->Draw( wp, anum );
    if ( sparkNum )
    {
        for ( i = 0; i < 3; i++ )
        {
            if ( spark[i] )
            {
                spark[i]->Draw();
            }
        }
    }
}


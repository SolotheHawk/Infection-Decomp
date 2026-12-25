// BreakMirror.cpp -- BreakMirror: the breaking-mirror effect, its pieces' setup and animation

#include "source/BreakMirror.h"
#include <math.h>
#include <stdlib.h>

#include "source/calc.h"
#include "system/system.h"
#include "sdk/libvu0.h"
#include "source/hit.h"
#include "source/boss02.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

/*
================
BreakMirror::MainMirror
================
*/
void BreakMirror::MainMirror()
{
    if ( f == 0 )
    {
        SetData();
    }
    if ( f == 1 )
    {
        Mbreak();
    }
    if ( f == 2 )
    {
        EndData();
    }
}

/*
================
BreakMirror::SetStream
================
*/
void BreakMirror::SetStream( ccStream *Setccs, int ID )
{
    int n;
    int i;

    n = 0;
    ccsc = Setccs;
    switch ( ID )
    {
    case 0:
        CluName[0] = "CMP_ex21ef01";
        CluName[1] = "CMP_ex21ef02";
        CluName[2] = "CMP_ex21ef03";
        CluName[3] = "CMP_ex21ef04";
        CluName[4] = "CMP_ex21ef05";
        break;
    case 1:
        CluName[0] = "CMP_ex21ef11";
        CluName[1] = "CMP_ex21ef12";
        CluName[2] = "CMP_ex21ef13";
        CluName[3] = "CMP_ex21ef14";
        CluName[4] = "CMP_ex21ef15";
        break;
    case 2:
        CluName[0] = "CMP_ex21ef21";
        CluName[1] = "CMP_ex21ef22";
        CluName[2] = "CMP_ex21ef23";
        CluName[3] = "CMP_ex21ef24";
        CluName[4] = "CMP_ex21ef25";
        break;
    }
    for ( i = 0; i < 60; i++ )
    {
        if ( n > 4 )
        {
            n = 0;
        }
        Mirclump[i] = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( CluName[n], 0 ) );
        n++;
    }
}

/*
================
BreakMirror::BreakMirror
================
*/
BreakMirror::BreakMirror()
{
    int i;

    for ( i = 0; i < 60; i++ )
    {
        Mirclump[i] = 0;
    }
    g = 9.8f;
    dt = 0.6f;
    AX = 0.0f;
    AZ = -g;
    bound = 0.8f;
    f = 0;
}

/*
================
BreakMirror::~BreakMirror
================
*/
BreakMirror::~BreakMirror()
{
    int i;

    for ( i = 0; i < 60; i++ )
    {
        if ( Mirclump[i] )
        {
            delete Mirclump[i];
        }
    }
}

/*
================
BreakMirror::SetData
================
*/
#ifdef NON_MATCHING // 00516080 SetData__11BreakMirrorFv OPEN: not yet retail's shape: frame 112 against retail's 64 (three more saved registers), 198 of 210 words
// Open: retail clears m_pos[i] and m_rot[i] with one inline "sqc2 $vf0" store each (a vector
// initialiser with no C spelling; it would need inline assembly), and its V0 and spin loops
// schedule differently (V0's sum stays in $f12; spin[i] is re-addressed per store).

void BreakMirror::SetData()
{
    int i;

    SetPointFlg = 1;
    for ( i = 0; i < 60; i++ )
    {
        m_pos[i][0] = 0.0f;
        m_pos[i][1] = 0.0f;
        m_pos[i][2] = 0.0f;
        m_pos[i][3] = 1.0f;
        m_rot[i][0] = 0.0f;
        m_rot[i][1] = 0.0f;
        m_rot[i][2] = 0.0f;
        m_rot[i][3] = 1.0f;
    }
    for ( i = 0; i < 60; i++ )
    {
        V0[i] = 80.0f + abs( (int)(float)( ccRand() % 6 * 10 ) );
    }
    for ( i = 0; i < 60; i++ )
    {
        spin[i][0] = ccRandF( 0.4f );
        spin[i][1] = ccRandF( 0.6f );
        spin[i][2] = ccRandF( 0.5f );
    }
    for ( i = 0; i < 60; i++ )
    {
        theta[i] = ( (float)( rand() % 1 * 10 ) + 55.0f ) * PI / 180.0f;
    }
    for ( i = 0; i < 60; i++ )
    {
        Zrot[i] = ccRandF( 3.14f );
    }
    for ( i = 0; i < 60; i++ )
    {
        VX[i] = V0[i] * cos( theta[i] );
        VZ[i] = V0[i] * sin( theta[i] );
    }
    for ( i = 0; i < 60; i++ )
    {
        X[i] = 0.0f;
        Z[i] = 0.0f;
    }
    f = 1;
}
#endif

/*
================
BreakMirror::Mbreak
================
*/
#ifdef NON_MATCHING // 005163d0 Mbreak__11BreakMirrorFv OPEN: 6 of 359 words, register/extension: retail masks check with andi 0xff before testing it at i == 59 (only a redundant mask reproduces it, a steering cast); nesting, == 0, Flg[i], an assignment in the switch and a helper do not; `lines`: retail loads check on one line and tests it on the next, as written (an `if` in place of the switch is 24 words)
// a redundant "check & 0xff" in that test reproduces retail exactly, and is steering, not source
void BreakMirror::Mbreak()
{
    float pos[4];
    float tes[4];
    float Mat[4][4];
    unsigned char check;
    int i;
    float hi;

    sceVu0UnitMatrix( Mat );
    ccVu0ClearVector( pos );
    ccVu0ClearVector( tes );
    unsigned char Flg[60] = { 0 };
    if ( SetPointFlg )
    {
        SlaveMaster->GetPosRot( &Nut_Pos, &Nut_Rot );
        SetPointFlg = 0;
    }
    for ( i = 0; i < 60; i++ )
    {
        ccVu0ClearVector( m_pos[i] );
        VX[i] = VX[i] + AX * dt;
        VZ[i] = VZ[i] + AZ * dt;
        X[i] += VX[i] * dt;
        Z[i] += VZ[i] * dt;
        m_pos[i][0] = X[i];
        m_pos[i][1] = 0.0f;
        m_pos[i][2] = Z[i];
        m_rot[i][0] += spin[i][0];
        m_rot[i][2] += spin[i][2];
        if ( m_rot[i][0] > PI )
        {
            m_rot[i][0] -= 2.0f * PI;
        }
        if ( m_rot[i][1] > PI )
        {
            m_rot[i][1] -= 2.0f * PI;
        }
        if ( m_rot[i][2] > PI )
        {
            m_rot[i][2] -= 2.0f * PI;
        }
        if ( m_rot[i][0] < -PI )
        {
            m_rot[i][0] += 2.0f * PI;
        }
        if ( m_rot[i][1] < -PI )
        {
            m_rot[i][1] += 2.0f * PI;
        }
        if ( m_rot[i][2] < -PI )
        {
            m_rot[i][2] += 2.0f * PI;
        }
        sceVu0RotMatrixZ( Mat, Mat, -PI / 2.0f );
        sceVu0RotMatrixZ( Mat, Mat, Zrot[i] );
        sceVu0ApplyMatrix( tes, Mat, m_pos[i] );
        sceVu0AddVector( tes, tes, Nut_Pos );
        if ( tes[2] < 5.0f && VZ[i] < 0.0f )
        {
            hi = ccLandHitCheck( tes, 0x20000000 );
            if ( tes[2] < hi )
            {
                VX[i] = VX[i] * 0.7;
                VZ[i] = -bound * VZ[i];
                tes[2] = hi;
            }
        }
        Mirclump[i]->SetMatrix_PosRotZYX( tes, m_rot[i] );
        if ( ( 20.0f > VX[i] ) | ( tes[2] < -300.0f ) )
        {
            Flg[i] = 0;
        }
        else
        {
            Flg[i] = 1;
        }
        if ( Flg[i] == 1 )
        {
            SlaveMaster->DrawPartsClump( Mirclump[i] );
        }
    }
    for ( i = 0; i < 60; i++ )
    {
        check = Flg[i];
        switch ( check )
        {
        case 0:
            if ( i == 59 && !check )
            {
                f = 2;
            }
            continue;
        }
        break;
    }
}
#endif

/*
================
BreakMirror::EndData
================
*/
void BreakMirror::EndData()
{
    int i;

    SetData();
    f = 2;
    for ( i = 0; i < 60; i++ )
    {
        delete Mirclump[i];
        Mirclump[i] = 0;
    }
}

/*
================
BreakMirror::CheckAnmEnd
================
*/
unsigned char BreakMirror::CheckAnmEnd()
{
    if ( f == 2 )
    {
        f = 0;
        return 1;
    }
    return 0;
}


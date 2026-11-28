// BreakMirror.cpp -- TODO: one-line purpose

#include "source/BreakMirror.h"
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
#ifdef NON_MATCHING // 00515da0 SetStream__11BreakMirrorFP8ccStreami
// Parked: retail expands an inline ccClump( ccClumpChunk * ) constructor (it would belong in
// libcc3d.h); ccClumpX stands in for it.
struct ccClumpX : public ccClump
{
    ccClumpX( ccClumpChunk *chunk ) { Init( chunk ); }
};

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
        if ( n >= 5 )
        {
            n = 0;
        }
        Mirclump[i] = new ccClumpX( (ccClumpChunk *)ccsc->GetChunkAdrsF( CluName[n], 0 ) );
        n++;
    }
}
#endif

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
#ifdef NON_MATCHING // 00516080 SetData__11BreakMirrorFv
void BreakMirror::SetData()
{
    float SubV0;                             // sp+64
    int i;                                   // s0
    float subT;                              // $f1
    // TODO
}
#endif

/*
================
BreakMirror::Mbreak
================
*/
#ifdef NON_MATCHING // 005163d0 Mbreak__11BreakMirrorFv
void BreakMirror::Mbreak()
{
    float hi;                                // $f20
    int i;                                   // s0
    unsigned char check;                     // v0
    unsigned char Flg[60];                   // sp+160
    float Mat[4][4];                         // sp+96
    float tes[4];                            // sp+80
    float pos[4];                            // sp+64
    // TODO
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


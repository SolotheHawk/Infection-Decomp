// BreakMirror.cpp -- TODO: one-line purpose

#include "source/BreakMirror.h"
#include "system/libcc3d.h"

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
void BreakMirror::SetStream( ccStream *Setccs, int ID )
{
    int i;                                   // s1
    int n;                                   // s0
    // TODO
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


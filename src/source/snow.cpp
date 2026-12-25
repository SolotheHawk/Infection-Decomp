// snow.cpp -- the weather effects: lens flare, snow, falling leaves and clouds

#include "source/snow.h"
#include "source/world_man.h"
#include "source/calc.h"
#include "system/system.h"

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
#ifdef NON_MATCHING // 00503090 __ct__9LENSFLAREFP8ccStream
LENSFLARE::LENSFLARE( ccStream *ccs )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
LENSFLARE::~LENSFLARE
================
*/
#ifdef NON_MATCHING // 005032d0 __dt__9LENSFLAREFv
LENSFLARE::~LENSFLARE()
{
    int i;                                   // s0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00503cf0 __ct__4SNOWFP8ccStreamPf
SNOW::SNOW( ccStream *ccs, float *base )
{
    // TODO
}
#endif

/*
================
SNOW::~SNOW
================
*/
#ifdef NON_MATCHING // 00503e10 __dt__4SNOWFv
SNOW::~SNOW()
{
    // TODO
}
#endif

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
    // TODO
}
#endif

/*
================
CLOUD::CLOUD
================
*/
#ifdef NON_MATCHING // 00504380 __ct__5CLOUDFv
CLOUD::CLOUD()
{
    // TODO
}
#endif

/*
================
CLOUD::~CLOUD
================
*/
#ifdef NON_MATCHING // 00504390 __dt__5CLOUDFv
CLOUD::~CLOUD()
{
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00504860 Init__5CLOUDFP8ccStreami
void CLOUD::Init( ccStream *ccs, int t )
{
    // TODO
}
#endif

/*
================
CLOUD::Move
================
*/
#ifdef NON_MATCHING // 00504a10 Move__5CLOUDFv
void CLOUD::Move()
{
    float l;                                 // sp+64
    float lp[4];                             // sp+32
    // TODO
}
#endif

/*
================
CLOUD::Draw
================
*/
#ifdef NON_MATCHING // 00504ce0 Draw__5CLOUDFv
void CLOUD::Draw()
{
    float l;                                 // sp+48
    float lp[4];                             // sp+32
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 00505050 __ct__4LEAFFP8ccStreamPf
LEAF::LEAF( ccStream *ccs, float *p )
{
    // TODO
}
#endif

/*
================
LEAF::~LEAF
================
*/
#ifdef NON_MATCHING // 00505180 __dt__4LEAFFv
LEAF::~LEAF()
{
    // TODO
}
#endif

/*
================
LEAF::Draw
================
*/
#ifdef NON_MATCHING // 005051f0 Draw__4LEAFFv
void LEAF::Draw()
{
    S *s;                                    // v0
    float p[4];                              // sp+48
    // TODO
}
#endif

/*
================
LEAF::Move
================
*/
#ifdef NON_MATCHING // 00505360 Move__4LEAFFv
void LEAF::Move()
{
    // TODO
}
#endif


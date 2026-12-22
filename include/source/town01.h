// town01.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef TOWN01_H
#define TOWN01_H

#include "source/area01.h"

#include "source/roottown.h"
#include "system/libcc3d.h"
#include "system/sprite.h"
#include "system/libccs2.h"
#include "system/system.h"

class ccAnm;
class ccTexChunk;
class ccStream;
class ccObj;

class ROOTTOWN01 : public ROOTTOWN
{   // size 0x220
public:
    virtual void Draw();
    virtual void DrawBG();
    virtual void DrawMap();
    virtual void DrawObj( float *camPos );
    virtual void DrawObj2( float *camPos );
    virtual void DrawFloor( float *camPos );
    ~ROOTTOWN01();
    ROOTTOWN01();

    int clip[3];                                 // 0x1b0
    ccAnm * waterAnm[5];                         // 0x1bc
    ccTexChunkDesc desc;                         // 0x1d0
    ccTexChunk *texChunk;                        // 0x1e8
    ccStream *wat1;                              // 0x1ec
    ccObj * waterObj[12];                        // 0x1f0
};

struct ICONPOS
{   // size 0x24
    int x;                                       // 0x00
    int y;                                       // 0x04
    int u;                                       // 0x08
    int v;                                       // 0x0c
    int tmpx;                                    // 0x10
    int tmpy;                                    // 0x14
    int tmpx2;                                   // 0x18
    int tmpy2;                                   // 0x1c
    int alpha;                                   // 0x20
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern STATIC_MODEL_INFO RT_MODELTABLE00[32];
extern STATIC_OBJ_INFO RT_OBJTABLE00[11];
extern char *watername[4];
extern char *wateranmname[4];
extern LIGHT_INFO town00Light[6];
extern ICONPOS RT01ICONPOS[6];

// invented names: the source corner in texels, and the sprite's rotation
static inline void SetSpriteTexel( ccSprite *s, int u, int v )
{
    s->wu = u * 16;
    s->wv = v * 16;
    s->wi = 1;
}

static inline void SetSpriteRot( ccSprite *s, float rot )
{
    s->rot = rot;
}

// invented name: the centre a sprite turns about, in the family of sprite.h's SetSprite* (retail loads the sprite
// once for the two stores, in the root towns' map drawing)
static inline void SetSpriteCenter( ccSprite *s, float x, float y )
{
    s->cx = x;
    s->cy = y;
}

// invented name: the 4.12 fixed point of a texture coordinate, with system.h's ccVu0FtoI12
static inline int ccTexCoordI12( float f )
{
    u_long128 d;

    ccVu0FtoI12( d, f );
    return (int)d;
}

// invented name: a water surface's scroll, given in texture coordinates (the root towns' water animations)
static inline void SetAnmUV( ccAnm *a, float u, float v, int mask )
{
    unsigned short iu = ccTexCoordI12( u );
    unsigned short iv = ccTexCoordI12( v );

    a->SetUV( iu, iv, 0, mask );
}

#endif // TOWN01_H

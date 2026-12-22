// sprite.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SPRITE_H
#define SPRITE_H

#include "sdk/sce.h"

struct ccSpriteTex;
extern unsigned long ccSpriteColorTable[];   // system.cpp

class ccSprite;
union ccDma;
class ccLayer;
class ccBltGrp;
class ccTexChunk;
class ccClutChunk;

class ccSprite
{   // size 0xd0
public:
    ccSprite();
    void MakePacket( int code, int t );
    ~ccSprite();
    void Trans();
    void MakePacketStr( char *str, int t );
    void SetPrim( int m, int t );
    void SetTag( ccSpriteTex *t );
    void SetTex( char *ccs, char *chunk, int tr );
    void CopyTex( ccSprite *m );
    void SendPacket();
    // invented name: the packet's free end, the packet allocated in the layer's work memory on first use; 0
    // when there is none (retail inlines it in MakePacketStr and ccMask::SendPacketS)
    ccDma *GetPacket();
    // invented names: the drawn size from ints and the place (ccMenuWindow's line drawing; retail takes no
    // address of the members there, which the pointer forms below do)
    void SetDrawSizeInt( int w, int h )
    {
        sx = w;
        sy = h;
    }
    void SetDrawSize( float w, float h )
    {
        sx = w;
        sy = h;
    }
    void SetSrcSize( int w, int h )
    {
        su = w;
        sv = h;
    }
    void SetSource( int u, int v, int w )
    {
        wu = u * 16;
        wv = v * 16;
        wi = w;
    }
    // the member form of SetSpriteColor (defined below the class)
    void SetColor( int idx );
    void SetCenter( float x, float y )
    {
        cx = x;
        cy = y;
    }
    // invented name: scales the drawn size and the centre the sprite turns about (the page cursor's arrows)
    void Scale( float x, float y )
    {
        sx *= x;
        sy *= y;
        cx *= x;
        cy *= y;
    }
    // invented name: the alpha word as a member (ccMenuWindow::DispSelectCursol takes no address of the colour)
    void SetAlpha( int a )
    {
        color[0][1] = ( color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
    }
    // invented name: the layer the packets go to
    void SetLayer( ccLayer *l )
    {
        layer = l;
    }
    // invented name: the place from ints, converted as they are stored (ccChatMsg::Disp)
    void SetPosInt( int x, int y )
    {
        dx = x;
        dy = y;
    }
    void SetPos( float x, float y )
    {
        dx = x;
        dy = y;
    }

    int flipFlag;                                // 0x00
    int ctrl;                                    // 0x04
    int type;                                    // 0x08
    int nreg;                                    // 0x0c
    unsigned long tag[2];                        // 0x10
    int packetNum;                               // 0x20
    int packetMax;                               // 0x24
    int packetSize;                              // 0x28
    ccDma *packet;                               // 0x2c
    float transp;                                // 0x30
    float cx;                                    // 0x34
    float cy;                                    // 0x38
    float rot;                                   // 0x3c
    float dx;                                    // 0x40
    float dy;                                    // 0x44
    float sx;                                    // 0x48
    float sy;                                    // 0x4c
    int su;                                      // 0x50
    int sv;                                      // 0x54
    int wu;                                      // 0x58
    int wv;                                      // 0x5c
    int wi;                                      // 0x60
    unsigned long color[4][2];                   // 0x68
    ccLayer *layer;                              // 0xa8
    int alphaBlendType;                          // 0xac
    sceGsTex0 tex0;                              // 0xb0
    sceGsTex1 tex1;                              // 0xb8
    ccBltGrp *bltGrp;                            // 0xc0
    ccTexChunk *texChunk;                        // 0xc4
    ccClutChunk *clutChunk;                      // 0xc8
};

// invented names: ccSprite inlines retail expands wherever a sprite is coloured or placed (font.h's SetFont*
// are the ccFont twins). SetSpriteRGB sets the first vertex colour from a packed colour, SetSpriteColor takes a
// ccSpriteColorTable index, SetSpriteAlpha the alpha word above colour[0][1]'s low byte.
static inline void SetSpriteRGB( ccSprite *s, unsigned long col )
{
    s->color[0][0] = ( col & 0xff ) | ( ( col & 0xff00 ) << 24 );
    s->color[0][1] = ( s->color[0][1] & 0xffffffff00000000 ) | ( ( col & 0xff0000 ) >> 16 );
}

static inline void SetSpriteColor( ccSprite *s, int idx )
{
    SetSpriteRGB( s, ccSpriteColorTable[idx] );
}

inline void ccSprite::SetColor( int idx )
{
    unsigned long col = ccSpriteColorTable[idx];

    color[0][0] = ( col & 0xff ) | ( ( col & 0xff00 ) << 24 );
    color[0][1] = ( color[0][1] & 0xffffffff00000000 ) | ( ( col & 0xff0000 ) >> 16 );
}

static inline void SetSpriteAlpha( ccSprite *s, int a )
{
    s->color[0][1] = ( s->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
}

static inline void SetSpritePos( ccSprite *s, float x, float y )
{
    s->dx = x;
    s->dy = y;
}

// invented names: the same two with int parameters, which retail converts at the store (the bbs scroll bar)
static inline void SetSpritePosInt( ccSprite *s, int x, int y )
{
    s->dx = x;
    s->dy = y;
}

// invented names: SetSpriteSize sets the drawn and the source size, SetSpriteUV the source corner (v in lines of 16)
static inline void SetSpriteSize( ccSprite *s, int w, int h )
{
    s->sx = w;
    s->su = w;
    s->sy = h;
    s->sv = h;
}

// invented names: the drawn size and the source size set apart (PreviwWeb)
static inline void SetSpriteDrawSize( ccSprite *s, float w, float h )
{
    s->sx = w;
    s->sy = h;
}

static inline void SetSpriteDrawSizeInt( ccSprite *s, int w, int h )
{
    s->sx = w;
    s->sy = h;
}

static inline void SetSpriteSrcSize( ccSprite *s, int w, int h )
{
    s->su = w;
    s->sv = h;
}

static inline void SetSpriteUV( ccSprite *s, int u, int v )
{
    s->wu = u;
    s->wv = v * 16;
    s->wi = 1;
}

// invented name: clears bits of the sprite's control word
static inline void ClearSpriteCtrl( ccSprite *s, int bits )
{
    s->ctrl &= ~bits;
}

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

static inline void SetSpriteTransp( ccSprite *s, float t )
{
    s->transp = t;
}

static inline void SetSpriteLayer( ccSprite *s, ccLayer *l )
{
    s->layer = l;
}

// invented names: the first vertex colour as one packed colour (0xAABBGGRR, ccMask hands it to its second
// sprite), and its alpha
static inline unsigned long GetSpriteRGBA( ccSprite *s )
{
    return ( s->color[0][0] & 0xff ) | ( ( s->color[0][0] & 0xff00000000 ) >> 24 )
        | ( ( s->color[0][1] & 0xff ) << 16 ) | ( ( s->color[0][1] & 0xff00000000 ) >> 8 );
}

static inline int GetSpriteAlpha( ccSprite *s )
{
    return ( s->color[0][1] >> 32 ) & 0xff;
}

// invented name: the source corner in texels with its width mode
static inline void SetSpriteSource( ccSprite *s, int u, int v, int wi )
{
    s->wu = u * 16;
    s->wv = v * 16;
    s->wi = wi;
}

// invented name: sets or clears bits of the sprite's control word
static inline void SetSpriteCtrl( ccSprite *s, int bits, int on )
{
    if ( on )
    {
        s->ctrl |= bits;
    }
    else
    {
        s->ctrl &= ~bits;
    }
}

struct ccSpriteZbuf
{   // size 0x30
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsZbuf zbuf;                              // 0x20
    long zbufaddr;                               // 0x28
};

class ccMask : public ccSprite
{   // size 0xd8
public:
    void MakePacketS( int code, int t );
    void SendPacketS();
    ~ccMask();
    ccMask( int m, int ms );

    ccSprite *msp;                               // 0xd0
};

struct ccSpriteTex
{   // size 0x90
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsTest test;                              // 0x20
    long testaddr;                               // 0x28
    sceGsZbuf zbuf;                              // 0x30
    long zbufaddr;                               // 0x38
    sceGsTexflush texflush;                      // 0x40
    long texflushaddr;                           // 0x48
    sceGsTex0 tex0;                              // 0x50
    long tex0addr;                               // 0x58
    sceGsTex1 tex1;                              // 0x60
    long tex1addr;                               // 0x68
    sceGsClamp clamp1;                           // 0x70
    long clamp1addr;                             // 0x78
    sceGsAlpha alpha1;                           // 0x80
    long alpha1addr;                             // 0x88
};

#endif // SPRITE_H

// strdemo.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef STRDEMO_H
#define STRDEMO_H

#include "system/syslayer.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/fade.h"
#include "system/sprite.h"
#include "system/system.h"
#include "system/sysview.h"
#include "system/syshelper.h"
#include "system/thread.h"
#include "sdk/sce.h"
#include "sdk/libvu0.h"
#include "source/camera.h"
#include "source/mother.h"
#include <stdlib.h>

class ccStream;
class ccLayer;
class ccRasterNoizeSDM_sc;
class ccScFade_sc;
class ccBufferSampling_sc;
class ccBufferReverce_sc;
struct ccBufferShade_sc;
struct BossSkillName;
struct ccPartList;
struct ccStrPartGrp;
class ccEffChunk;
class ccCoord;
struct ccEffPartParam0580;
struct ccEventObjTbl;
class ccKanji;
struct ccStrMsg;
struct ccEvMsgData;
class ccObjChunk;
struct ccObjPartParam0580;
class ccObj;
class ccMask;


// a node of a ring of parts, linked to itself while it is in none
struct ccPartList
{   // size 0x8
    ccPartList() { back = this; next = this; }
    ~ccPartList()
    {
        back->next = next;
        next->back = back;
    }
    // invented name: links a part in behind this node
    void Add( ccPartList *part )
    {
        part->next = next;
        part->back = this;
        next->back = part;
        next = part;
    }

    ccPartList *back;                            // 0x00
    ccPartList *next;                            // 0x04
};

class ccBufferReverce_sc : public ccBufferReverce
{   // size 0xc
public:
    // the constructors and the per-frame steps of the effects below are inline
    // (retail has no copy of them); their names are invented
    ccBufferReverce_sc( ccStream *l_ccs, ccLayer *l_layer )
    {
        ccs = l_ccs;
        layer = l_layer;
        flag = 0;
    }
    void Start() { flag = 1; }
    void Stop() { flag = 0; }
    void Exec()
    {
        if ( flag )
        {
            ccLayer::active = layer;
            MakePacket();
        }
    }

    ccStream *ccs;                               // 0x00
    ccLayer *layer;                              // 0x04
    unsigned char flag;                          // 0x08
};

class ccRasterNoizeSD : public ccRasterNoize
{   // size 0x64
public:
    ccRasterNoizeSD() {}
    void Init( ccLayer *l_layer )
    {
        ccRasterNoize::Init( l_layer );
        moveY = 0;
        offsY = 0;
        posY = 0;
    }
    // invented name: starts a new burst l_h lines high at line l_y
    void Start( int l_y, int l_h )
    {
        offsY = 0;
        posY = l_y;
        moveY = rand() % 32 - 16;
        time = rand() % 15 + 5;
        SetYH( l_y, l_h );
    }
    // invented name: one frame of the burst
    void Exec()
    {
        SetNoize( 20 );
        offsY += moveY;
        SetY( posY + ( offsY >> 4 ) );
    }
    // invented name: one frame off the burst's time
    int CountDown()
    {
        if ( --time <= 0 )
        {
            return 1;
        }
        return 0;
    }

    int moveY;                                   // 0x54
    int offsY;                                   // 0x58
    int posY;                                    // 0x5c
    int time;                                    // 0x60
};

struct ccRasterNoizeSDM
{   // size 0x320
    ccRasterNoizeSDM( ccLayer *l_layer )
    {
        int i;

        for ( i = 0; i < 8; i++ )
        {
            noize[i].Init( l_layer );
        }
    }
    void SetTex( unsigned int fx, unsigned int fy )
    {
        int i;

        for ( i = 0; i < 8; i++ )
        {
            noize[i].SetTex( fx, fy );
        }
    }
    // invented name: starts a new burst in the i-th band of the screen
    void Start( int i )
    {
        int l_y;
        int l_h;
        ccRasterNoizeSD *n;

        l_y = rand() % 50;
        l_y += i * 48;
        l_h = rand() % 11 + 2;
        n = &noize[i];
        n->Start( l_y, l_h );
    }

    // invented name: one frame of the i-th band's burst, a new one started as
    // its time runs out
    void Exec( int i )
    {
        ccRasterNoizeSD *n;

        n = &noize[i];
        n->Exec();
        if ( n->CountDown() )
        {
            Start( i );
        }
    }
    void MakePacket()
    {
        int i;

        for ( i = 0; i < 8; i++ )
        {
            noize[i].MakePacket();
        }
    }

    ccRasterNoizeSD noize[8];                    // 0x00
};

class ccRasterNoizeSDM_sc : public ccRasterNoizeSDM
{   // size 0x328
public:
    ccRasterNoizeSDM_sc( ccStream *l_ccs, ccLayer *l_layer ) : ccRasterNoizeSDM( l_layer )
    {
        ccs = l_ccs;
        flag = 0;
        SetTex( 0x380, 0 );
    }
    void Start()
    {
        int i;

        for ( i = 0; i < 8; i++ )
        {
            ccRasterNoizeSDM::Start( i );
        }
        flag = 1;
    }
    void Stop() { flag = 0; }
    void Exec()
    {
        int i;

        if ( flag )
        {
            if ( !( ccs->ctrl & 1 ) )
            {
                for ( i = 0; i < 8; i++ )
                {
                    ccRasterNoizeSDM::Exec( i );
                }
            }
            ccRasterNoizeSDM::MakePacket();
        }
    }

    ccStream *ccs;                               // 0x320
    unsigned char flag;                          // 0x324
};

class ccStrPart : public ccPartList
{   // size 0xc
public:
    virtual ~ccStrPart();
    virtual int Ctrl();
};

class ccEffPart0580 : public ccStrPart
{   // size 0xd0
public:
    ccEffPart0580()
    {
        ccVu0ClearVector( pos );
        ccVu0ClearVector( spd );
        ccVu0ZeroVector( acl );
        patNum = patNow = 0;
        xscale = 1.0f;
        yscale = 1.0f;
        tr = 1.0f;
        xscaleSpd = 0.0f;
        yscaleSpd = 0.0f;
        trSpd = 0.0f;
    }
    virtual int Ctrl();
    // static: retail passes no this
    static void Create( ccStrPartGrp *grp, ccEffChunk *chunk, ccCoord *coord, ccEffPartParam0580 *param );

    ccEff eff;                                   // 0x10
    float pos[4];                                // 0x80
    float spd[4];                                // 0x90
    float acl[4];                                // 0xa0
    float xscale;                                // 0xb0
    float yscale;                                // 0xb4
    float xscaleSpd;                             // 0xb8
    float yscaleSpd;                             // 0xbc
    float tr;                                    // 0xc0
    float trSpd;                                 // 0xc4
    short patNum;                                // 0xc8
    short patNow;                                // 0xca
};

class ccScFade_sc : public ccScFade
{   // size 0xa8
public:
    ccScFade_sc( ccStream *l_ccs, ccLayer *l_layer )
    {
        ccs = l_ccs;
        layer = l_layer;
        flag = 0;
        fdpn = -1;
    }
    void Delete()
    {
        if ( fdpn != -1 )
        {
            DeleteFade( fdpn );
            fdpn = -1;
        }
        flag = 0;
    }
    // a fade over the layer's view
    void Entry( int t, int c0, int c1 )
    {
        float x;
        float y;
        float w;
        float h;

        flag = 1;
        x = layer->view->x;
        y = layer->view->y;
        w = layer->view->w;
        h = layer->view->h;
        fdpn = EntryFade( t ? t : 1, c0, c1, x, y, w, h );
    }
    void Fade( int t, int c0, int c1 )
    {
        Delete();
        Entry( t, c0, c1 );
    }
    void Exec()
    {
        if ( flag )
        {
            ccLayer::active = layer;
            SendPacket();
        }
    }

    ccStream *ccs;                               // 0x98
    ccLayer *layer;                              // 0x9c
    unsigned char flag;                          // 0xa0
    int fdpn;                                    // 0xa4
};

struct demoFuncTbl
{   // size 0x8
    char *ccsName;                               // 0x00
    void (*func)(ccTscb *);                      // 0x04
};

struct ccEventObjTbl
{   // size 0x10
    unsigned int eventNum;                       // 0x00
    char *name;                                  // 0x04
    unsigned int type;                           // 0x08
    void *param;                                 // 0x0c
};

class ccEventObj
{   // size 0xc
public:
    // starts at the table's first object. The coordinate of an object
    // without a name is left unset
    ccEventObj( ccStream *l_ccs, ccEventObjTbl *l_tbl )
    {
        ccCoord *l_coord;

        ccs = l_ccs;
        tbl = l_tbl;
        if ( l_tbl->name )
        {
            l_coord = (ccCoord *)ccs->GetSubstAdrsF( l_tbl->name, 1 );
        }
        coord = l_coord;
    }
    ccCoord *SetObj( unsigned int eventNum );

    ccStream *ccs;                               // 0x00
    ccCoord *coord;                              // 0x04
    ccEventObjTbl *tbl;                          // 0x08
};

struct ccStrMsgLine
{   // size 0x40
    ccKanji *kanji;                              // 0x00
    int state;                                   // 0x04
    int mesNum;                                  // 0x08
    char mes[41];                                // 0x0c
    int xpos;                                    // 0x38
    int ypos;                                    // 0x3c
};

struct ccStrMsg
{   // size 0x298
    ccStrMsgLine ml[10];                         // 0x00
    float alpha;                                 // 0x280
    float alphaAdd;                              // 0x284
    float alphaEnd;                              // 0x288
    int lineNum;                                 // 0x28c
    int fontDx;                                  // 0x290
    int fontDy;                                  // 0x294
};

class ccBufferSampling_sc : public ccBufferSampling
{   // size 0x50
public:
    ccBufferSampling_sc( ccStream *l_ccs, ccLayer *l_layer )
    {
        ccs = l_ccs;
        layer = l_layer;
        flag = 0;
        execTime = 0;
        fadeTime = 0;
        fadeAlpha0 = 0;
        fadeAlpha1 = 0;
    }
    // a lasting reflection of the screen, turned by r
    void Reflex( float scale, float r, unsigned int abgr )
    {
        SetReflex( scale, r, abgr );
        flag = 1;
        execTime = 0;
        fadeTime = 0;
        fadeAlpha0 = 0;
        fadeAlpha1 = 0;
    }
    // a lasting reflection of the screen
    void Reflex( float scale, unsigned int abgr )
    {
        SetReflex( scale, 0.0f, abgr );
        flag = 1;
        execTime = 0;
        fadeTime = 0;
        fadeAlpha0 = 0;
        fadeAlpha1 = 0;
    }
    void Stop()
    {
        flag = 0;
        execTime = 0;
        fadeTime = 0;
    }
    // invented names: sets how long the reflection takes to fade from its
    // present alpha, and starts that fade
    void SetFadeOut( int time )
    {
        char a;

        a = color >> 24;
        fadeAlpha0 = 0;
        fadeAlpha1 = ( a << 12 ) / time;
        fadeTime = time;
    }
    // invented name: how many frames the reflection lasts before it fades
    void SetExecTime( int time ) { execTime = time; }
    void StartFadeOut() { flag = 2; }
    // invented name: the layer the samples are drawn on. A pass-through
    // accessor: only the load order of MakePacket's argument shows it, so the
    // functions that expand Exec are MATCH-PENDING
    ccLayer *Layer() { return layer; }
    // flag 1: drawing, for execTime frames if it is set; 2: fading out
    void Exec()
    {
        int a;

        switch ( flag )
        {
        case 1:
            MakePacket( Layer() );
            if ( !( ccs->ctrl & 1 ) )
            {
                if ( execTime )
                {
                    execTime--;
                    if ( execTime == 0 )
                    {
                        flag = 2;
                    }
                }
            }
            break;
        case 2:
            if ( !( ccs->ctrl & 1 ) )
            {
                fadeTime--;
                if ( fadeTime == 0 )
                {
                    flag = 0;
                    execTime = 0;
                    fadeTime = 0;
                    if ( fadeAlpha0 )
                    {
                        flag = 1;
                    }
                }
            }
            a = fadeAlpha0 + ( ( fadeTime * fadeAlpha1 ) >> 12 );
            if ( a > 255 )
            {
                a = 255;
            }
            if ( a < 0 )
            {
                a = 0;
            }
            color = ( color & 0xffffff ) + ( a << 24 );
            MakePacket( Layer() );
            break;
        }
    }

    ccStream *ccs;                               // 0x38
    ccLayer *layer;                              // 0x3c
    int execTime;                                // 0x40
    int fadeTime;                                // 0x44
    int fadeAlpha1;                              // 0x48
    short fadeAlpha0;                            // 0x4c
    unsigned char flag;                          // 0x4e
};

class ccObjPart0580 : public ccStrPart
{   // size 0x120
public:
    virtual int Ctrl();

    ccObj obj __attribute__( ( aligned( 8 ) ) ); // 0x10
    float pos[4];                                // 0xc0
    float spd[4];                                // 0xd0
    float acl[4];                                // 0xe0
    float rot[4];                                // 0xf0
    float rotspd[4];                             // 0x100
    float scale[4];                              // 0x110
};

struct ccStrMsgEasy
{   // size 0x18
    ccStrMsg * msg[2];                           // 0x00
    ccEvMsgData *msgTbl;                         // 0x08
    ccLayer *msgLayer;                           // 0x0c
    short msgCnt;                                // 0x10
    short msgf;                                  // 0x12
    int color;                                   // 0x14
};

class ccPartCreate
{   // size 0x30
public:

    ccPartList list;                             // 0x00
    int time;                                    // 0x08
    int timeEnd;                                 // 0x0c
    int birthNum1;                               // 0x10
    int birthNum2;                               // 0x14
    int birthCnt1;                               // 0x18
    int birthCnt2;                               // 0x1c
    int numCnt;                                  // 0x20
    int NumCnt;                                  // 0x24
    int maxNum;                                  // 0x28

    virtual ~ccPartCreate();
    virtual int Ctrl();
};

struct ccStrPartGrp
{   // size 0x10
    // deletes what is still linked in: the creators, then the parts
    ~ccStrPartGrp()
    {
        ccPartList *p;
        ccPartList *next;

        for ( p = createrRoot.next; p != &createrRoot; p = next )
        {
            next = p->next;
            delete (ccPartCreate *)p;
        }
        for ( p = root.next; p != &root; p = next )
        {
            next = p->next;
            delete (ccStrPart *)p;
        }
    }

    // invented name: one frame of the creators and of the parts; one that
    // does not return 0 is deleted
    void Ctrl()
    {
        ccPartList *p;
        ccPartList *next;

        for ( p = createrRoot.next; p != &createrRoot; p = next )
        {
            next = p->next;
            if ( ( (ccPartCreate *)p )->Ctrl() )
            {
                delete (ccPartCreate *)p;
            }
        }
        for ( p = root.next; p != &root; p = next )
        {
            next = p->next;
            if ( ( (ccStrPart *)p )->Ctrl() )
            {
                delete (ccStrPart *)p;
            }
        }
    }

    ccPartList createrRoot;                      // 0x00
    ccPartList root;                             // 0x08
};

struct BossSkillNameTbl
{   // size 0xc
    char *ccsName;                               // 0x00
    char *texName;                               // 0x04
    int index;                                   // 0x08
};

class ccObjPartCreate0580 : public ccPartCreate
{   // size 0x44
public:
    virtual int Ctrl();
    // invented name: gives a part one of the three rocks, at the rock's scale
    void SetRock( ccObjPart0580 *op, float *scale );
    ccObjPartCreate0580( ccStrPartGrp *l_grp, ccObjChunk **l_chunk,
                         ccCoord *l_coord, ccObjPartParam0580 *l_param );
    // invented name: starts a creator of rocks at a coordinate, as
    // ccEffPart0580::Create starts the effects
    static void Create( ccStrPartGrp *l_grp, ccObjChunk **l_chunk,
                        ccCoord *l_coord, ccObjPartParam0580 *l_param )
    {
        new ccObjPartCreate0580( l_grp, l_chunk, l_coord, l_param );
    }

    ccStrPartGrp *grp;                           // 0x30
    ccObjChunk * *chunk;                         // 0x34
    ccCoord *coord;                              // 0x38
    ccObjPartParam0580 *param;                   // 0x3c
    ccObj *obj;                                  // 0x40
};

struct ccEffPartParam0580
{   // size 0x60
    sceVu0FVECTOR spd;                           // 0x00
    sceVu0FVECTOR acl;                           // 0x10
    float xscale;                                // 0x20
    float yscale;                                // 0x24
    float xscaleSpd;                             // 0x28
    float yscaleSpd;                             // 0x2c
    float tr;                                    // 0x30
    float trSpd;                                 // 0x34
    float offsetPosA;                            // 0x38
    float offsetPosR;                            // 0x3c
    float offsetPosZ;                            // 0x40
    float offsetPosZ2;                           // 0x44
    int birthNum;                                // 0x48
    int birthNum2;                               // 0x4c
    unsigned int color;                          // 0x50
};

struct ccPartCreateParam
{   // size 0xc
    int birthNum1;                               // 0x00
    int birthNum2;                               // 0x04
    int timeEnd;                                 // 0x08
};

struct ccObjPartParam0580
{   // size 0x34
    float xyspd;                                 // 0x00
    float xyacl;                                 // 0x04
    float zspd;                                  // 0x08
    float zspd2;                                 // 0x0c
    float zacl;                                  // 0x10
    float offsetPosR;                            // 0x14
    float yrot;                                  // 0x18
    float yrot2;                                 // 0x1c
    float zrot;                                  // 0x20
    float zrot2;                                 // 0x24
    ccPartCreateParam create;                    // 0x28
};

struct ccBufferShade_sc
{   // size 0xf8
    ccBufferShade_sc( ccStream *l_ccs, ccLayer *l_layer )
    {
        ccs = l_ccs;
        layer = l_layer;
        flag = 0;
        alphaFadeTime = 0;
    }
    // invented name: shades the first two buffers as a growing blur
    void Start()
    {
        float offset;
        int size;
        int i;

        offset = -0.0041f;
        size = 2;
        for ( i = 0; i < 2; i++ )
        {
            bs[i].SetShade( size, 1000.0f, ( ( 4 - i ) << 28 ) + 0x808080 );
            bs[i].ox = offset;
            bs[i].oy = offset;
            bs[i].sx = 1.0f;
            bs[i].sy = 1.0f;
            offset *= 2.0f;
            size <<= 1;
        }
        flag = 2;
    }
    void Stop() { flag = 0; }
    // draws the first flag buffers, their alpha stepping to alphaFadeEnd
    void Exec()
    {
        int i;

        if ( alphaFadeTime )
        {
            alpha = alphaFadeEnd + ( ( alphaFadeAdd * alphaFadeTime ) >> 16 );
            for ( i = flag - 1; i >= 0; i-- )
            {
                bs[i].color = ( alpha << 24 ) + ( bs[i].color & 0xffffff );
            }
            alphaFadeTime--;
        }
        for ( i = flag - 1; i >= 0; i-- )
        {
            bs[i].MakePacket( layer );
        }
    }

    ccBufferSampling bs[4];                      // 0x00
    ccStream *ccs;                               // 0xe0
    ccLayer *layer;                              // 0xe4
    unsigned char flag;                          // 0xe8
    short alpha;                                 // 0xea
    short alphaFadeTime;                         // 0xec
    short alphaFadeEnd;                          // 0xee
    int alphaFadeAdd;                            // 0xf0
};

struct BossSkillName
{   // size 0xc
    // the name's sprite is made only on the screens that show the game
    BossSkillName( BossSkillNameTbl *tbl )
    {
        if ( !game || game->status == 2 || game->status == 7 )
        {
            layer = 0;
            mask = 0;
        }
        else
        {
            layer = new ccLayer( 101, 0 );
            mask = new ccMask( 128, 0 );
            mask->layer = layer;
            mask->SetTex( tbl->ccsName, tbl->texName, 1 );
            index = tbl->index;
        }
    }
    ~BossSkillName()
    {
        delete mask;
        delete layer;
    }
    // draws the name, the index-th line of 256 by 20 texels
    void Exec()
    {
        if ( mask )
        {
            mask->SendPacket();
            SetSpriteTransp( mask, 1.0f );
            SetSpriteUV( mask, 0, index * 20 );
            SetSpriteDrawSize( mask, 256.0f, 20.0f );
            SetSpriteSrcSize( mask, 256, 20 );
            SetSpritePos( mask, 128.0f, 10.0f );
            mask->MakePacket( 0, 1 );
            mask->SendPacket();
        }
    }

    ccMask *mask;                                // 0x00
    ccLayer *layer;                              // 0x04
    short index;                                 // 0x08
};

struct ccPartParam0580
{   // size 0x8
    ccEffPartParam0580 *param0;                  // 0x00
    ccObjPartParam0580 *param1;                  // 0x04
};

// the constructor is inline, after the group it links itself into
inline ccObjPartCreate0580::ccObjPartCreate0580(
    ccStrPartGrp *l_grp, ccObjChunk **l_chunk, ccCoord *l_coord,
    ccObjPartParam0580 *l_param )
{
    grp = l_grp;
    chunk = l_chunk;
    coord = l_coord;
    param = l_param;
    l_grp->createrRoot.Add( &list );
    time = 0;
    birthCnt1 = 0;
    birthCnt2 = 0;
    birthNum1 = l_param->create.birthNum1;
    birthNum2 = l_param->create.birthNum2;
    timeEnd = l_param->create.timeEnd;
}

// invented name: a chunk search's result that clears and frees itself
// (ccSubstSearchResult in syshelper.h does; ccChunkSearchResult is declared
// there without the pair)
struct ccStrChunkSearch : public ccChunkSearchResult
{
    ccStrChunkSearch( unsigned short tSize )
    {
        tbl = 0;
        Reset( tSize );
    }
    ~ccStrChunkSearch()
    {
        if ( tbl )
        {
            delete[] tbl;
        }
    }
};

// the effects a streamed demo draws over its scene
struct ccStrEffectCtrl
{   // size 0x20
    ccStrEffectCtrl( ccStream *l_ccs )
    {
        ccs = l_ccs;
        layer = new ccLayer( 100, l_ccs->defaultLayer->view );
        rn = new ccRasterNoizeSDM_sc( ccs, layer );
        fd = new ccScFade_sc( ccs, layer );
        bs = new ccBufferSampling_sc( ccs, layer );
        br = new ccBufferReverce_sc( ccs, layer );
        sd = new ccBufferShade_sc( ccs, layer );
        bsn = 0;
    }
    ~ccStrEffectCtrl()
    {
        delete bsn;
        delete sd;
        delete rn;
        delete fd;
        delete br;
        delete bs;
        delete layer;
    }
    // invented name: one frame of every effect
    void Exec()
    {
        bs->Exec();
        fd->Exec();
        rn->Exec();
        br->Exec();
        sd->Exec();
        if ( bsn )
        {
            bsn->Exec();
        }
    }

    ccStream *ccs;                               // 0x00
    ccLayer *layer;                              // 0x04
    ccRasterNoizeSDM_sc *rn;                     // 0x08
    ccScFade_sc *fd;                             // 0x0c
    ccBufferSampling_sc *bs;                     // 0x10
    ccBufferReverce_sc *br;                      // 0x14
    ccBufferShade_sc *sd;                        // 0x18
    BossSkillName *bsn;                          // 0x1c
};
void ccSetStreamDemoThread( ccStream *ccs );
void ccEndStreamDemoThread();
void ccInitStreamDemoThread();
int ccGetStreamDemoMsg();

#endif // STRDEMO_H

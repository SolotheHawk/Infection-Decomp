// strdemo.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef STRDEMO_H
#define STRDEMO_H

#include "system/syslayer.h"
#include "system/libcc3d.h"
#include "system/fade.h"
#include "sdk/sce.h"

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

struct ccStrEffectCtrl
{   // size 0x20
    ccStream *ccs;                               // 0x00
    ccLayer *layer;                              // 0x04
    ccRasterNoizeSDM_sc *rn;                     // 0x08
    ccScFade_sc *fd;                             // 0x0c
    ccBufferSampling_sc *bs;                     // 0x10
    ccBufferReverce_sc *br;                      // 0x14
    ccBufferShade_sc *sd;                        // 0x18
    BossSkillName *bsn;                          // 0x1c
};

struct ccPartList
{   // size 0x8
    ccPartList *back;                            // 0x00
    ccPartList *next;                            // 0x04
};

class ccBufferReverce_sc : public ccBufferReverce
{   // size 0xc
public:
    ccStream *ccs;                               // 0x00
    ccLayer *layer;                              // 0x04
    unsigned char flag;                          // 0x08
};

class ccRasterNoizeSD : public ccRasterNoize
{   // size 0x64
public:
    int moveY;                                   // 0x54
    int offsY;                                   // 0x58
    int posY;                                    // 0x5c
    int time;                                    // 0x60
};

struct ccRasterNoizeSDM
{   // size 0x320
    ccRasterNoizeSD noize[8];                    // 0x00
};

class ccRasterNoizeSDM_sc : public ccRasterNoizeSDM
{   // size 0x328
public:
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
    virtual ~ccEffPart0580();
    virtual int Ctrl();
    void Create(ccStrPartGrp *grp, ccEffChunk *chunk, ccCoord *coord, ccEffPartParam0580 *param);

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

class ccEventObj
{   // size 0xc
public:
    ccCoord * SetObj(unsigned int eventNum);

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
    virtual ~ccObjPart0580();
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

struct ccEventObjTbl
{   // size 0x10
    unsigned int eventNum;                       // 0x00
    char *name;                                  // 0x04
    unsigned int type;                           // 0x08
    void *param;                                 // 0x0c
};

struct ccStrPartGrp
{   // size 0x10
    ccPartList createrRoot;                      // 0x00
    ccPartList root;                             // 0x08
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

struct BossSkillNameTbl
{   // size 0xc
    char *ccsName;                               // 0x00
    char *texName;                               // 0x04
    int index;                                   // 0x08
};

class ccObjPartCreate0580 : public ccPartCreate
{   // size 0x44
public:
    virtual ~ccObjPartCreate0580();
    virtual int Ctrl();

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
    ccMask *mask;                                // 0x00
    ccLayer *layer;                              // 0x04
    short index;                                 // 0x08
};

struct ccPartParam0580
{   // size 0x8
    ccEffPartParam0580 *param0;                  // 0x00
    ccObjPartParam0580 *param1;                  // 0x04
};
void ccSetStreamDemoThread(ccStream *ccs);
void ccEndStreamDemoThread(void);
void ccInitStreamDemoThread(void);
int ccGetStreamDemoMsg(void);

#endif // STRDEMO_H

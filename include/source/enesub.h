// enesub.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ENESUB_H
#define ENESUB_H

#include "sdk/sce.h"

union cczQW;
struct ccEnemyWpInfo;
class ccEntryObj;
struct ccEnemyCell;
struct ccPrimVert;
class ccDummyPosRotChunk;
class ccObj;
class ccPrimRadiate;
class ccEnemyWeapon;
struct ccEnemyDustInfo;
struct ccEnemyDust;
struct ccEnemyBrInfo;
struct ccEnemyBrParam;
class ccEnemyBrPart;
class ccAnmNote;
class ccPrimPart;
struct ccPrimRadInfo;
class ccChar;
class ccOmniLight;
class ccStream;
class ccEff;

class ccPrimPacket
{   // size 0x14
public:
    // inlined into the constructors of the classes that hold a packet (the stores come first)
    ccPrimPacket() { flip = 0; sortZ = 0; packetNum = 0; packetSize = 0; packetTop = 0; }
    // empty, but it has to be declared: with it the constructors of ccPrimRadiate and ccEnemyWeapon keep
    // `this` on the stack, as retail does
    ~ccPrimPacket() {}
    void sendPacket( int sw );
    // invented name: the buffer setup ccPrimRadiate::disp inlines (retail reads pnum before it clears the counters)
    unsigned char beginPacket( int pnum );
    void makePacket( cczQW v1, cczQW c1, cczQW v2, cczQW c2, int k );

    int flip;                                    // 0x00
    float sortZ;                                 // 0x04
    int packetNum;                               // 0x08
    int packetSize;                              // 0x0c
    cczQW *packetTop;                            // 0x10
};

class ccEnemyWeapon
{   // size 0x74
public:
    void setEdgeRate();
    void ctrlRadiate();
    ccEnemyWeapon( ccEnemyWpInfo *wi, ccEntryObj *op );
    void initCellColorHSV( ccEnemyCell *lc );
    void interpolateCell();
    void dispCell();
    unsigned char checkWeapon( int lact, int latk );
    ccEnemyCell *getNewCell();
    void setCell();
    ~ccEnemyWeapon();
    void makePacketCell( ccPrimVert *lv0, int k );
    void ctrlCell();
    void initCell( ccEnemyCell *lc );
    void init( int stype );
    // invented name: see enesub.cpp
    void getMatrix( float (*lm)[4] );

    int extObjFlag : 1;                          // 0x00
    int flashFlag : 1;                           // 0x00
    int flashType : 1;                           // 0x00
    int type;                                    // 0x04
    int attr;                                    // 0x08
    short cellNum;                               // 0x0c
    short edgeNum;                               // 0x0e
    float edgeRate[4];                           // 0x10
    ccEnemyCell *cell;                           // 0x20
    ccEnemyCell *head;                           // 0x24
    ccEnemyCell *tail;                           // 0x28
    int cellActive;                              // 0x2c
    ccEnemyWpInfo *info;                         // 0x30
    ccEntryObj *user;                            // 0x34
    ccDummyPosRotChunk *dmyp;                    // 0x38
    ccObj *objp;                                 // 0x3c
    int flashLife;                               // 0x40
    ccPrimRadiate *wpRadiate;                    // 0x44
    ccPrimPacket packet;                         // 0x48
    ccPrimPacket packetL;                        // 0x5c
    ccEnemyWeapon *next;                         // 0x70
};

class ccEnemyDustCtrl
{   // size 0x8
public:
    void ctrl( ccEntryObj *lobj, int note );
    ccEnemyDustCtrl( int dn, ccEnemyDustInfo *di, ccEntryObj *op );
    ~ccEnemyDustCtrl();

    int dsNum;                                   // 0x00
    ccEnemyDust *dsTop;                          // 0x04
};

struct ccPrimVert
{   // size 0x30
    unsigned char calcFlag : 1;                  // 0x00
    unsigned int color;                          // 0x04
    sceVu0FVECTOR pos;                           // 0x10
    int pos2[4];                                 // 0x20
};

struct ccEnemyCell
{   // size 0xd0
    short insert : 1;                            // 0x00
    short life;                                  // 0x02
    float alpha;                                 // 0x04
    ccEnemyCell *pre;                            // 0x08
    ccEnemyCell *next;                           // 0x0c
    ccPrimVert vert[4];                          // 0x10
};

class ccEnemyBreath
{   // size 0x10
public:
    void ctrlBreath();
    void initBreath( ccEnemyBrInfo *bi );
    void setBreath( ccEnemyBrParam *pa, ccEntryObj *en );
    ccEnemyBreath();
    ~ccEnemyBreath();

    int breathNum;                               // 0x00
    ccObj *objMouth;                             // 0x04
    ccEnemyBrInfo *binfo;                        // 0x08
    ccEnemyBrPart *bpart;                        // 0x0c
};

class ccEnemyWeaponCtrl
{   // size 0x8
public:
    void ctrl( ccEntryObj *lobj );
    ccEnemyWeaponCtrl( int wn, ccEnemyWpInfo *wi, ccEntryObj *op );
    void note( ccEntryObj *lobj, ccAnmNote *note );
    ~ccEnemyWeaponCtrl();

    int wpNum;                                   // 0x00
    ccEnemyWeapon *wpTop;                        // 0x04
};

class ccPrimRadiate
{   // size 0xa0
public:
    void createRing( float (*mat0)[4] );
    void init();
    ~ccPrimRadiate();
    void disp( ccPrimPart *ptop );
    void setLight( float *lp );
    void delLight();
    void create();
    ccPrimRadiate( ccPrimRadInfo *inf, ccChar *chr );
    void setColorRadiate( unsigned int col0, unsigned int col1 );
    // invented name: restarts the burst at p (ccEnemyWeapon::setCell inlines it: its arguments are read
    // before the call to init)
    void start( float *p, int at, int lf, float sc )
    {
        init();
        sceVu0CopyVector( pos, p );
        attr = at;
        life = lf;
        scale = sc;
        radFlag = 1;
    }
    void main();
    void createPlate( float (*mat0)[4] );

    unsigned char radFlag : 1;                   // 0x00
    unsigned char lgtFlag : 1;                   // 0x00
    short type;                                  // 0x02
    short pnum;                                  // 0x04
    float center;                                // 0x08
    float scale;                                 // 0x0c
    float lscale;                                // 0x10
    float angle;                                 // 0x14
    float bank;                                  // 0x18
    float alpha;                                 // 0x1c
    float length;                                // 0x20
    float width;                                 // 0x24
    float fzoom;                                 // 0x28
    float dpLength;                              // 0x2c
    float dpBank;                                // 0x30
    ccChar *user;                                // 0x34
    ccPrimRadInfo *info;                         // 0x38
    ccPrimPart *part;                            // 0x3c
    ccPrimPart *partC;                           // 0x40
    ccPrimPacket packet;                         // 0x44
    ccOmniLight *lgt;                            // 0x58

    sceVu0FVECTOR pos;                           // 0x60
    sceVu0FVECTOR rot;                           // 0x70
    short attr;                                  // 0x80
    short life;                                  // 0x82
    short actNum;                                // 0x84
    short actCnt;                                // 0x86
    float param[4];                              // 0x88
    virtual void ctrl();                         // the vptr: 0x98
};

class ccGimBoxRad : public ccPrimRadiate
{   // size 0xa0
public:
    ccGimBoxRad( ccPrimRadInfo *inf, ccChar *chr ) : ccPrimRadiate( inf, chr ) {}
    virtual void ctrl();

};

union cczQW
{   // size 0x10
    u_long128 ul128;                             // 0x00
    unsigned long ul64[2];                       // 0x00
    unsigned int ui32[4];                        // 0x00
    int i32[4];                                  // 0x00
    float fv[4];                                 // 0x00
};

struct ccEnemyDustInfo
{   // size 0x20
    unsigned char anmNum;                        // 0x00
    unsigned char div;                           // 0x01
    unsigned char life;                          // 0x02
    unsigned char blank;                         // 0x03
    short frame0;                                // 0x04
    short frame1;                                // 0x06
    float scale;                                 // 0x08
    float radius;                                // 0x0c
    float opos[4];                               // 0x10
};

struct ccEnemyBrInfo
{   // size 0x1c
    int axis;                                    // 0x00
    int effType;                                 // 0x04
    ccObj *objp;                                 // 0x08
    ccStream *ccsc;                              // 0x0c
    char *objName;                               // 0x10
    char *effName;                               // 0x14
    char *cltName;                               // 0x18
};

struct ccEnemyWpInfo
{   // size 0x60
    char *dmyName;                               // 0x00
    char *objName;                               // 0x04
    int type;                                    // 0x08
    float scale;                                 // 0x0c
    float inpAlpha;                              // 0x10
    unsigned short inpNum;                       // 0x14
    unsigned short life;                         // 0x16
    unsigned short edgeNum;                      // 0x18
    sceVu0FMATRIX pos;                           // 0x20
};

struct ccEnemyBrParam
{   // size 0x40
    unsigned short life;                         // 0x00
    unsigned short start;                        // 0x02
    unsigned short end;                          // 0x04
    unsigned short inter;                        // 0x06
    sceVu0FVECTOR param0;                        // 0x10
    float param1[4];                             // 0x20
    float param2[4];                             // 0x30
};

struct ccPrimRadInfo
{   // size 0x1c
    short type;                                  // 0x00
    short pnum;                                  // 0x02
    float center;                                // 0x04
    float length;                                // 0x08
    float width;                                 // 0x0c
    float fzoom;                                 // 0x10
    unsigned int col0;                           // 0x14
    unsigned int col1;                           // 0x18
};

class ccEnemyBrPart
{   // size 0x50
public:
    void move();
    void anim();
    void explode();
    // invented name: counts the life down; true when the part just ended (retail tests a bool in ctrlBreath)
    bool tick() { if ( --life == 0 ) { status = 0; return true; } return false; }
    void init( float (*lmat)[4], ccEnemyBrParam *pa );

    unsigned char landFlag : 1;                  // 0x00
    unsigned char wallFlag : 1;                  // 0x00
    unsigned short life;                         // 0x02
    unsigned short type;                         // 0x04
    unsigned short actNum;                       // 0x06
    unsigned short actCnt;                       // 0x08
    unsigned short effAnmPat;                    // 0x0a
    float transparency;                          // 0x0c
    sceVu0FVECTOR mdirc;                         // 0x10
    sceVu0FVECTOR velocity;                      // 0x20
    int status;                                  // 0x30
    float rate;                                  // 0x34
    ccEff *eff;                                  // 0x38
    ccEnemyBrInfo *binfo;                        // 0x3c
    ccEnemyBrParam *bparam;                      // 0x40
    ccEnemyBrPart *next;                         // 0x44
};

class ccPrimPart
{   // size 0xd0
public:
    void setAlphaPart( float rate );
    // invented name: retail expands it in every colour loop of ccPrimRadiate::setColorRadiate
    void setColorPart( unsigned int c0, unsigned int c1 )
    {
        ccPrimVert *lv;
        int j;

        col0 = c0;
        col1 = c1;
        for ( j = 0; j < 4; j++ )
        {
            lv = &vert[j];
            if ( j & 1 )
            {
                lv->color = col1;
            }
            else
            {
                lv->color = col0;
            }
        }
    }

    int life;                                    // 0x00
    float alpha;                                 // 0x04
    unsigned int col0;                           // 0x08
    unsigned int col1;                           // 0x0c
    ccPrimVert vert[4];                          // 0x10
};

struct ccEnemyDust
{   // size 0x10
    // inline in retail's ccEnemyDustCtrl constructor and destructor
    ccEnemyDust( ccEnemyDustInfo *di, ccEntryObj *op ) { info = di; user = op; frameNum = 0; }
    ~ccEnemyDust() { info = 0; user = 0; }
    ccEnemyDustInfo *info;                       // 0x00
    ccEntryObj *user;                            // 0x04
    short frameNum;                              // 0x08
    ccEnemyDust *next;                           // 0x0c
};

class ccEnemyWeaponRad : public ccPrimRadiate
{   // size 0xa0
public:
    ccEnemyWeaponRad( ccPrimRadInfo *inf, ccChar *chr ) : ccPrimRadiate( inf, chr ) {}
    virtual void ctrl();

};

struct cczEffDlVert
{   // size 0x20
    cczQW rgbaq;                                 // 0x00
    cczQW xyz2;                                  // 0x10
};

struct cczEffDl
{   // size 0x60
    _sceDmaTag nextTag;                          // 0x00
    sceGifTag giftag1;                           // 0x10
    sceGsTest test1;                             // 0x20
    long test1addr;                              // 0x28
    sceGsTest zbuf1;                             // 0x30
    long zbuf1addr;                              // 0x38
    sceGsAlpha alpha1;                           // 0x40
    long alpha1addr;                             // 0x48
    sceGifTag giftag2;                           // 0x50
    cczEffDlVert vert[0][2];                     // 0x60
};
ccPrimRadiate *entryBoxRadiate( ccChar *user );
void eneSplineB( float *dp, float *p0, float *p1, float *p2, float *p3, float t );
void ccEnemyEffDustRing( float *lpos, float scale, float radius, int div, int life, int ptcl );
void lwmat2lmat( float (*lmat)[4], int type );
void ccEnemyEffDust( float *lpos, int num, float scale );
unsigned int ccFractionalHsv( unsigned int c0, float per0, float per1 );
void ccEnemyEffDustRing( ccChar *chr, float *opos, float scale, float radius, int div, int life, int ptcl );
float ccPiLimit( float rot );
int ccCheckDustColor( ccChar *tp );
unsigned int hsv2rgb( unsigned int col );
void eneSplineH( float *dp, float *p0, float *p1, float *p2, float *p3, float t, float alpha );
void ccPiLimit( float *rot );
void ccEnemyEffDust( float *lpos, int num, float scale, int life, int ptcl );
void ccSetMat2Rot( float (*mat)[4], float *rot );
unsigned int ccFractionalRgba( unsigned int c0, unsigned int c1, float per );

#endif // ENESUB_H

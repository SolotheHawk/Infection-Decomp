// enesub.cpp -- TODO: one-line purpose

#include "source/enesub.h"
#include "math.h"
#include "source/enemy.h"

/*
================
hsv2rgb
================
*/
#ifdef NON_MATCHING // 00437bd0 hsv2rgb__FUi OPEN: 2 of 126 words, register/schedule: h is loaded into $f12 in retail, $f1 here; mul operand order
unsigned int hsv2rgb( unsigned int col )
{
    int ivec[4];
    float fvec[4];
    float p1;
    float p2;
    float p3;
    float h;
    float s;
    float v;
    unsigned int dcol;
    float f;
    float i;

    ivec[0] = col & 0xff;
    ivec[1] = ( col >> 8 ) & 0xff;
    ivec[2] = ( col >> 16 ) & 0xff;
    ivec[3] = 0;
    sceVu0ITOF0Vector( fvec, ivec );
    sceVu0ScaleVector( fvec, fvec, 1.0f / 255.0f );
    h = fvec[2];
    s = fvec[1];
    v = fvec[0];
    f = modff( h * 6.0f, &i );
    p1 = v * ( 1.0f - s );
    p2 = v * ( 1.0f - s * f );
    p3 = v * ( 1.0f - s * ( 1.0f - f ) );
    switch ( (int)i )
    {
    case 0:
        fvec[0] = v;
        fvec[1] = p3;
        fvec[2] = p1;
        break;
    case 1:
        fvec[0] = p2;
        fvec[1] = v;
        fvec[2] = p1;
        break;
    case 2:
        fvec[0] = p1;
        fvec[1] = v;
        fvec[2] = p3;
        break;
    case 3:
        fvec[0] = p1;
        fvec[1] = p2;
        fvec[2] = v;
        break;
    case 4:
        fvec[0] = p3;
        fvec[1] = p1;
        fvec[2] = v;
        break;
    case 5:
        fvec[0] = v;
        fvec[1] = p1;
        fvec[2] = p2;
        break;
    }
    sceVu0ScaleVector( fvec, fvec, 255.0f );
    sceVu0FTOI0Vector( ivec, fvec );
    dcol = ivec[0] | ( ivec[1] << 8 ) | ( ivec[2] << 16 );
    return dcol;
}
#endif


/*
================
ccFractionalRgba
================
*/
#ifdef NON_MATCHING // 00437dd0 ccFractionalRgba__FUiUif
unsigned int ccFractionalRgba( unsigned int c0, unsigned int c1, float per )
{
    unsigned int ret;                        // v0
    float af;                                // sp+144
    int a;                                   // s0
    int b;                                   // v0
    int g;                                   // s2
    int r;                                   // s1
    int a1;                                  // a2
    int b1;                                  // s6
    int g1;                                  // s5
    int r1;                                  // s4
    int a0;                                  // v1
    int b0;                                  // s3
    int g0;                                  // s2
    int r0;                                  // s1
    // TODO
}
#endif

/*
================
ccFractionalHsv
================
*/
#ifdef NON_MATCHING // 004380c0 ccFractionalHsv__FUiff
unsigned int ccFractionalHsv( unsigned int c0, float per0, float per1 )
{
    unsigned int col;                        // v0
    unsigned int hsv;                        // v0
    float af;                                // $f1
    int a;                                   // s1
    int v;                                   // s0
    int s;                                   // s3
    int h;                                   // s2
    // TODO
}
#endif

/*
================
eneSplineB
================
*/
#ifdef NON_MATCHING // 004381d0 eneSplineB__FPfPfPfPfPff
void eneSplineB( float *dp, float *p0, float *p1, float *p2, float *p3, float t )
{
    float T;                                 // $f1
    float b3;                                // $f5
    float b2;                                // $f4
    float b1;                                // $f3
    float b0;                                // $f2
    // TODO
}
#endif

/*
================
eneSplineH
================
*/
#ifdef NON_MATCHING // 004382a0 eneSplineH__FPfPfPfPfPfff
void eneSplineH( float *dp, float *p0, float *p1, float *p2, float *p3, float t, float alpha )
{
    float lf;                                // $f22
    float b3[4];                             // sp+192
    float b2[4];                             // sp+176
    float b1[4];                             // sp+160
    float b0[4];                             // sp+144
    float m1[4];                             // sp+128
    float m0[4];                             // sp+112
    float t3;                                // $f21
    float t2;                                // $f20
    // TODO
}
#endif

/*
================
ccPrimPacket::makePacket
================
*/
#ifdef NON_MATCHING // 00438580 makePacket__12ccPrimPacketF5cczQW5cczQW5cczQW5cczQWi
void ccPrimPacket::makePacket( cczQW , cczQW , cczQW , cczQW , int k )
{
    cczEffDlVert *dlvt;                      // v0
    cczEffDl *dl;                            // a1
    unsigned int kick;                       // s0
    //S *s;                                  // v0
    cczQW c2;                                // sp+128
    cczQW v2;                                // sp+112
    cczQW c1;                                // sp+96
    cczQW v1;                                // sp+80
    // TODO
}
#endif

/*
================
ccPrimPacket::sendPacket
================
*/
#ifdef NON_MATCHING // 00438820 sendPacket__12ccPrimPacketFi
void ccPrimPacket::sendPacket( int sw )
{
    unsigned int qwc;                        // v1
    cczQW *pack;                             // v0
    // TODO
}
#endif

/*
================
ccPrimPart::setAlphaPart
================
*/
#ifdef NON_MATCHING // 004389c0 setAlphaPart__10ccPrimPartFf
void ccPrimPart::setAlphaPart( float rate )
{
    int i;                                   // s1
    float af;                                // sp+80
    int ai;                                  // a2
    ccPrimVert *lv;                          // s0
    // TODO
}
#endif

/*
================
ccPrimRadiate::ccPrimRadiate
================
*/
#ifdef NON_MATCHING // 00438ac0 __ct__13ccPrimRadiateFP13ccPrimRadInfoP6ccChar
ccPrimRadiate::ccPrimRadiate( ccPrimRadInfo *inf, ccChar *chr )
{
    // TODO
}
#endif

/*
================
ccPrimRadiate::~ccPrimRadiate
================
*/
#ifdef NON_MATCHING // 00438c40 __dt__13ccPrimRadiateFv
ccPrimRadiate::~ccPrimRadiate()
{
    // TODO
}
#endif

/*
================
ccPrimRadiate::init
================
*/
#ifdef NON_MATCHING // 00438d10 init__13ccPrimRadiateFv
void ccPrimRadiate::init()
{
    // TODO
}
#endif

/*
================
ccPrimRadiate::setColorRadiate
================
*/
#ifdef NON_MATCHING // 00438e30 setColorRadiate__13ccPrimRadiateFUiUi
void ccPrimRadiate::setColorRadiate( unsigned int col0, unsigned int col1 )
{
    float lrate;                             // sp+64
    unsigned int col2;                       // a1
    int i;                                   // a0
    ccPrimPart *lc;                          // v1
    // TODO
}
#endif

/*
================
ccPrimRadiate::setLight
================
*/
#ifdef NON_MATCHING // 00439290 setLight__13ccPrimRadiateFPf
void ccPrimRadiate::setLight( float *lp )
{
    // TODO
}
#endif

/*
================
ccPrimRadiate::delLight
================
*/
#ifdef NON_MATCHING // 00439330 delLight__13ccPrimRadiateFv
void ccPrimRadiate::delLight()
{
    // TODO
}
#endif

/*
================
ccPrimRadiate::create
================
*/
#ifdef NON_MATCHING // 004393a0 create__13ccPrimRadiateFv
void ccPrimRadiate::create()
{
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccPrimRadiate::createPlate
================
*/
#ifdef NON_MATCHING // 00439520 createPlate__13ccPrimRadiateFPA4_f
void ccPrimRadiate::createPlate( float (*mat0)[4] )
{
    int i;                                   // s1
    float fz;                                // $f23
    float coffs;                             // $f22
    float zoffs;                             // $f21
    float yoffs;                             // $f20
    float ang;                               // sp+316
    float bmat[4][4];                        // sp+240
    float bmat0[4][4];                       // sp+176
    float mat1[4][4];                        // sp+112
    float vec[4];                            // sp+96
    ccPrimPart *lc;                          // s0
    // TODO
}
#endif

/*
================
ccPrimRadiate::createRing
================
*/
#ifdef NON_MATCHING // 00439aa0 createRing__13ccPrimRadiateFPA4_f
void ccPrimRadiate::createRing( float (*mat0)[4] )
{
    int i;                                   // s1
    float coffs;                             // $f21
    float zoffs;                             // $f20
    float ang;                               // sp+316
    float bmat0[4][4];                       // sp+240
    float bmat[4][4];                        // sp+176
    float mat1[4][4];                        // sp+112
    float vec[4];                            // sp+96
    ccPrimPart *lc;                          // s0
    // TODO
}
#endif

/*
================
ccPrimRadiate::disp
================
*/
#ifdef NON_MATCHING // 00439df0 disp__13ccPrimRadiateFP10ccPrimPart
void ccPrimRadiate::disp( ccPrimPart *ptop )
{
    int i;                                   // s2
    ccPrimVert *lv;                          // s1
    ccPrimPart *lc;                          // s0
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccPrimRadiate::main
================
*/
#ifdef NON_MATCHING // 0043a1c0 main__13ccPrimRadiateFv
void ccPrimRadiate::main()
{
    // TODO
}
#endif

/*
================
ccCheckDustColor
================
*/
#ifdef NON_MATCHING // 0043a250 ccCheckDustColor__FP6ccChar
int ccCheckDustColor( ccChar *tp )
{
    float p[4];                              // sp+16
    int ha;                                  // v0
    int c;                                   // v0
    // TODO
}
#endif

/*
================
ccEnemyEffDust
================
*/
#ifdef NON_MATCHING // 0043a3b0 ccEnemyEffDust__FPfif
void ccEnemyEffDust( float *lpos, int num, float scale )
{
    // TODO
}
#endif

/*
================
ccEnemyEffDust
================
*/
#ifdef NON_MATCHING // 0043a3e0 ccEnemyEffDust__FPfifii
void ccEnemyEffDust( float *lpos, int num, float scale, int life, int ptcl )
{
    int i;                                   // s0
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemyEffDustRing
================
*/
#ifdef NON_MATCHING // 0043a590 ccEnemyEffDustRing__FPfffiii
void ccEnemyEffDustRing( float *lpos, float scale, float radius, int div, int life, int ptcl )
{
    int i;                                   // s0
    float lrad;                              // $f20
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemyEffDustRing
================
*/
#ifdef NON_MATCHING // 0043a7a0 ccEnemyEffDustRing__FP6ccCharPfffiii
void ccEnemyEffDustRing( ccChar *chr, float *opos, float scale, float radius, int div, int life, int ptcl )
{
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemyDustCtrl::ccEnemyDustCtrl
================
*/
#ifdef NON_MATCHING // 0043a8e0 __ct__15ccEnemyDustCtrlFiP15ccEnemyDustInfoP10ccEntryObj
ccEnemyDustCtrl::ccEnemyDustCtrl( int dn, ccEnemyDustInfo *di, ccEntryObj *op )
{
    int i;                                   // s1
    ccEnemyDust *pre;                        // s0
    ccEnemyDust *lds;                        // v0
    // TODO
}
#endif

/*
================
ccEnemyDustCtrl::~ccEnemyDustCtrl
================
*/
#ifdef NON_MATCHING // 0043a9d0 __dt__15ccEnemyDustCtrlFv
ccEnemyDustCtrl::~ccEnemyDustCtrl()
{
    int i;                                   // s1
    ccEnemyDust *ldsn;                       // s0
    ccEnemyDust *lds;                        // v0
    // TODO
}
#endif

/*
================
ccEnemyDustCtrl::ctrl
================
*/
#ifdef NON_MATCHING // 0043aa90 ctrl__15ccEnemyDustCtrlFP10ccEntryObji
void ccEnemyDustCtrl::ctrl( ccEntryObj *lobj, int note )
{
    //S *s;                                  // v0
    short ft;                                // v0
    short fn;                                // v0
    int i;                                   // s3
    ccEnemyDustInfo *info;                   // s2
    ccEnemyDust *ldp;                        // s1
    ccEnemy *ene;                            // s0
    // TODO
}
#endif

/*
================
ccPiLimit
================
*/
#ifdef NON_MATCHING // 0043ace0 ccPiLimit__FPf
void ccPiLimit( float *rot )
{
    // TODO
}
#endif

/*
================
ccPiLimit
================
*/
#ifdef NON_MATCHING // 0043ad60 ccPiLimit__Ff
float ccPiLimit( float rot )
{
    // TODO
}
#endif

/*
================
lwmat2lmat
================
*/
#ifdef NON_MATCHING // 0043ade0 lwmat2lmat__FPA4_fi
void lwmat2lmat( float (*lmat)[4], int type )
{
    float umat[4][4];                        // sp+80
    float lrot[4];                           // sp+64
    float ltrans[4];                         // sp+48
    // TODO
}
#endif

/*
================
ccSetMat2Rot
================
*/
#ifdef NON_MATCHING // 0043ae90 ccSetMat2Rot__FPA4_fPf
void ccSetMat2Rot( float (*mat)[4], float *rot )
{
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
mov2rot
================
*/
#ifdef NON_MATCHING // 0043b000 mov2rot__FPfPfPf
static void mov2rot( float *mov, float *rot ) /* from the debug info: check the parameter types */
{
    float zd;                                // $f25
    float yd;                                // $f24
    float xd;                                // $f23
    float zz;                                // $f22
    float yy;                                // $f21
    float xx;                                // $f20
    float zz1;                               // sp+176
    float yy1;                               // sp+176
    float xx1;                               // sp+176
    float zz0;                               // sp+176
    float yy0;                               // sp+176
    float xx0;                               // sp+176
    float lrot[4];                           // sp+160
    float lvec[4];                           // sp+144
    float lmat[4][4];                        // sp+80
    // TODO
}
#endif

/*
================
ccEnemyBrPart::init
================
*/
#ifdef NON_MATCHING // 0043b2e0 init__13ccEnemyBrPartFPA4_fP14ccEnemyBrParam
void ccEnemyBrPart::init( float (*lmat)[4], ccEnemyBrParam *pa )
{
    float lpos[4];                           // sp+64
    // TODO
}
#endif

/*
================
ccEnemyBrPart::anim
================
*/
#ifdef NON_MATCHING // 0043b480 anim__13ccEnemyBrPartFv
void ccEnemyBrPart::anim()
{
    // TODO
}
#endif

/*
================
ccEnemyBrPart::move
================
*/
#ifdef NON_MATCHING // 0043b620 move__13ccEnemyBrPartFv
void ccEnemyBrPart::move()
{
    float lpp[4];                            // sp+48
    float lrate;                             // sp+64
    float lrad;                              // sp+64
    //S *s;                                  // v0
    float hrf;                               // sp+64
    float hrw;                               // sp+64
    // TODO
}
#endif

/*
================
ccEnemyBrPart::explode
================
*/
#ifdef NON_MATCHING // 0043bb00 explode__13ccEnemyBrPartFv
void ccEnemyBrPart::explode()
{
    float lrate;                             // sp+48
    float lrad;                              // sp+48
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemyBreath::ccEnemyBreath
================
*/
#ifdef NON_MATCHING // 0043bcf0 __ct__13ccEnemyBreathFv
ccEnemyBreath::ccEnemyBreath()
{
    // TODO
}
#endif

/*
================
ccEnemyBreath::~ccEnemyBreath
================
*/
#ifdef NON_MATCHING // 0043bd00 __dt__13ccEnemyBreathFv
ccEnemyBreath::~ccEnemyBreath()
{
    int i;                                   // s2
    ccEnemyBrPart *bp1;                      // s1
    ccEnemyBrPart *bp;                       // s0
    // TODO
}
#endif

/*
================
ccEnemyBreath::initBreath
================
*/
#ifdef NON_MATCHING // 0043bdb0 initBreath__13ccEnemyBreathFP13ccEnemyBrInfo
void ccEnemyBreath::initBreath( ccEnemyBrInfo *bi )
{
    int i;                                   // s4
    ccEnemyBrPart *bp;                       // s3
    ccEnemyBrPart *bp0;                      // s2
    // TODO
}
#endif

/*
================
ccEnemyBreath::ctrlBreath
================
*/
#ifdef NON_MATCHING // 0043bee0 ctrlBreath__13ccEnemyBreathFv
void ccEnemyBreath::ctrlBreath()
{
    int i;                                   // s1
    ccEnemyBrPart *bp;                       // s0
    // TODO
}
#endif

/*
================
ccEnemyBreath::setBreath
================
*/
#ifdef NON_MATCHING // 0043bfe0 setBreath__13ccEnemyBreathFP14ccEnemyBrParamP10ccEntryObj
void ccEnemyBreath::setBreath( ccEnemyBrParam *pa, ccEntryObj *en )
{
    ccEnemy *len;                            // v0
    // TODO
}
#endif

/*
================
entryBoxRadiate
================
*/
#ifdef NON_MATCHING // 0043c140 entryBoxRadiate__FP6ccChar
ccPrimRadiate *entryBoxRadiate( ccChar *user )
{
    ccPrimRadiate *pp;                       // v0
    // TODO
}
#endif

/*
================
ccGimBoxRad::ctrl
================
*/
#ifdef NON_MATCHING // 0043c1b0 ctrl__11ccGimBoxRadFv
void ccGimBoxRad::ctrl()
{
    unsigned int col1;                       // v0
    unsigned int col0;                       // s1
    unsigned int hsv;                        // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponRad::ctrl
================
*/
#ifdef NON_MATCHING // 0043c600 ctrl__16ccEnemyWeaponRadFv
void ccEnemyWeaponRad::ctrl()
{
    unsigned int col1;                       // v0
    unsigned int col0;                       // s2
    unsigned int hsv;                        // s1
    // TODO
}
#endif

/*
================
ccEnemyWeapon::ccEnemyWeapon
================
*/
#ifdef NON_MATCHING // 0043c970 __ct__13ccEnemyWeaponFP13ccEnemyWpInfoP10ccEntryObj
ccEnemyWeapon::ccEnemyWeapon( ccEnemyWpInfo *wi, ccEntryObj *op )
{
    // TODO
}
#endif

/*
================
ccEnemyWeapon::~ccEnemyWeapon
================
*/
#ifdef NON_MATCHING // 0043cc30 __dt__13ccEnemyWeaponFv
ccEnemyWeapon::~ccEnemyWeapon()
{
    // TODO
}
#endif

/*
================
ccEnemyWeapon::init
================
*/
#ifdef NON_MATCHING // 0043cda0 init__13ccEnemyWeaponFi
void ccEnemyWeapon::init( int stype )
{
    int i;                                   // s0
    ccEnemyCell *lc;                         // v0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::setEdgeRate
================
*/
#ifdef NON_MATCHING // 0043ce60 setEdgeRate__13ccEnemyWeaponFv
void ccEnemyWeapon::setEdgeRate()
{
    int ax;                                  // s1
    int i;                                   // s0
    float wl;                                // $f21
    float zl;                                // sp+128
    float yl;                                // $f20
    float xl;                                // sp+128
    float lv1[4];                            // sp+112
    float lv0[4];                            // sp+96
    // TODO
}
#endif

/*
================
ccEnemyWeapon::initCell
================
*/
#ifdef NON_MATCHING // 0043d130 initCell__13ccEnemyWeaponFP11ccEnemyCell
void ccEnemyWeapon::initCell( ccEnemyCell *lc )
{
    // TODO
}
#endif

/*
================
ccEnemyWeapon::initCellColorHSV
================
*/
#ifdef NON_MATCHING // 0043d190 initCellColorHSV__13ccEnemyWeaponFP11ccEnemyCell
void ccEnemyWeapon::initCellColorHSV( ccEnemyCell *lc )
{
    float rate;                              // sp+96
    float per1;                              // sp+96
    float per0;                              // sp+96
    int i;                                   // s2
    unsigned int hsv;                        // s1
    ccPrimVert *lv;                          // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::getNewCell
================
*/
#ifdef NON_MATCHING // 0043d2c0 getNewCell__13ccEnemyWeaponFv
ccEnemyCell *ccEnemyWeapon::getNewCell()
{
    int i;                                   // a1
    ccEnemyCell *lc;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::interpolateCell
================
*/
#ifdef NON_MATCHING // 0043d3b0 interpolateCell__13ccEnemyWeaponFv
void ccEnemyWeapon::interpolateCell()
{
    int inum;                                // sp+176
    float rate;                              // $f20
    ccPrimVert *lvp;                         // a1
    ccEnemyCell *lnext;                      // v0
    ccEnemyCell *lpre;                       // s0
    ccEnemyCell *icp;                        // v0
    int j;                                   // s0
    int i;                                   // fp
    ccEnemyCell * lc[4];                     // sp+224
    ccEnemyCell *lcp;                        // a0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::makePacketCell
================
*/
#ifdef NON_MATCHING // 0043d720 makePacketCell__13ccEnemyWeaponFP10ccPrimVerti
void ccEnemyWeapon::makePacketCell( ccPrimVert *lv0, int k )
{
    unsigned int kick;                       // v0
    ccPrimVert *lv2;                         // s0
    ccPrimVert *lv1;                         // v0
    //S *s;                                  // v0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::setCell
================
*/
#ifdef NON_MATCHING // 0043db50 setCell__13ccEnemyWeaponFv
void ccEnemyWeapon::setCell()
{
    ccPrimVert *lv1;                         // v0
    ccPrimVert *lv0;                         // a1
    int i;                                   // s1
    float lmat[4][4];                        // sp+112
    float lpos[4];                           // sp+96
    ccPrimVert *lv;                          // v0
    ccEnemyCell *lc;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::ctrlCell
================
*/
#ifdef NON_MATCHING // 0043de90 ctrlCell__13ccEnemyWeaponFv
void ccEnemyWeapon::ctrlCell()
{
    float af;                                // sp+112
    unsigned int ai;                         // v0
    ccPrimVert *lv;                          // s4
    int ac;                                  // s3
    int j;                                   // s2
    int i;                                   // s1
    ccEnemyCell *lc;                         // s0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::dispCell
================
*/
#ifdef NON_MATCHING // 0043e110 dispCell__13ccEnemyWeaponFv
void ccEnemyWeapon::dispCell()
{
    int kick;                                // v0
    int c_edge;                              // s2
    ccEnemyCell *c_cell;                     // s3
    int pnum;                                // s2
    int j;                                   // s1
    int i;                                   // s0
    ccPrimVert *lv;                          // v0
    ccEnemyCell *lc;                         // v0
    // TODO
}
#endif

/*
================
ccEnemyWeapon::ctrlRadiate
================
*/
#ifdef NON_MATCHING // 0043e3f0 ctrlRadiate__13ccEnemyWeaponFv
void ccEnemyWeapon::ctrlRadiate()
{
    ccPrimVert *lv1;                         // v0
    ccPrimVert *lv0;                         // a1
    int i;                                   // s0
    float lmat[4][4];                        // sp+272
    float lpos[4];                           // sp+256
    ccPrimVert *lv;                          // v0
    ccEnemyCell llc;                         // sp+48
    // TODO
}
#endif

/*
================
ccEnemyWeapon::checkWeapon
================
*/
#ifdef NON_MATCHING // 0043e680 checkWeapon__13ccEnemyWeaponFii
unsigned char ccEnemyWeapon::checkWeapon( int lact, int latk )
{
    unsigned char ret;                       // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::ccEnemyWeaponCtrl
================
*/
#ifdef NON_MATCHING // 0043e760 __ct__17ccEnemyWeaponCtrlFiP13ccEnemyWpInfoP10ccEntryObj
ccEnemyWeaponCtrl::ccEnemyWeaponCtrl( int wn, ccEnemyWpInfo *wi, ccEntryObj *op )
{
    int i;                                   // s1
    ccEnemyWeapon *pre;                      // s0
    ccEnemyWeapon *lwp;                      // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl
================
*/
#ifdef NON_MATCHING // 0043e850 __dt__17ccEnemyWeaponCtrlFv
ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl()
{
    int i;                                   // s1
    ccEnemyWeapon *lwpn;                     // s0
    ccEnemyWeapon *lwp;                      // v0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::ctrl
================
*/
#ifdef NON_MATCHING // 0043e900 ctrl__17ccEnemyWeaponCtrlFP10ccEntryObj
void ccEnemyWeaponCtrl::ctrl( ccEntryObj *lobj )
{
    int st;                                  // v0
    int i;                                   // s2
    ccEnemyWeapon *lwp;                      // s1
    ccEnemy *ene;                            // s0
    // TODO
}
#endif

/*
================
ccEnemyWeaponCtrl::note
================
*/
#ifdef NON_MATCHING // 0043eae0 note__17ccEnemyWeaponCtrlFP10ccEntryObjP9ccAnmNote
void ccEnemyWeaponCtrl::note( ccEntryObj *lobj, ccAnmNote *note )
{
    int i;                                   // s2
    int sw;                                  // a3
    int afw;                                 // a1
    ccEnemyWeapon *lwp;                      // s1
    ccEnemy *ene;                            // s0
    // TODO
}
#endif


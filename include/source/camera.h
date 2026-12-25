// camera.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef CAMERA_H
#define CAMERA_H

#include "sdk/sce.h"
#include "system/syslayer.h"

class ccCam;
class ccPlayer;
struct ccNaviBeaconPos;
struct CAMERA;

struct CAMERA
{   // size 0x70
    sceVu0FVECTOR pos;                           // 0x00
    float view[4];                               // 0x10  // float[4]: the struct copy moves them word by word
    float rot[4];                                // 0x20
    float rot2[4];                               // 0x30
    float rot3[4];                               // 0x40
    ccCam *cptr;                                 // 0x50
    float dist;                                  // 0x54
    short deg[2];                                // 0x58
    int type;                                    // 0x5c
    int resetFlag;                               // 0x60
    float resetDirc;                             // 0x64

    // invented name: retail evaluates both angles before it loads the camera (cameraParamChange)
    void SetDeg( short dz, short dx, float d );
};

struct ccEvPoint
{   // size 0x8
    short floor;                                 // 0x00
    short block;                                 // 0x02
    int evnum;                                   // 0x04
};

struct PLWORK
{   // size 0x30
    unsigned char pauseSW : 1;                   // 0x00
    int skill;                                   // 0x04
    int attack;                                  // 0x08
    sceVu0FVECTOR camPos;                        // 0x10
    ccPlayer *pw;                                // 0x20
};

struct ccEvPhase
{   // size 0x4
    short phase;                                 // 0x00
    short comp;                                  // 0x02
};

struct STPOS
{   // size 0x40
    float type;                                  // 0x00
    float xp;                                    // 0x04
    float yp;                                    // 0x08
    float zp;                                    // 0x0c
    float rot_z;                                 // 0x10
    sceVu0FVECTOR pos;                           // 0x20
    float dirc[4];                               // 0x30
};

struct ccEvPos
{   // size 0x20
    short floor;                                 // 0x00
    short block;                                 // 0x02
    int posnum;                                  // 0x04
    float dirc;                                  // 0x08
    sceVu0FVECTOR pos;                           // 0x10
};

class ccRasterNoizeMenuSD : public ccRasterNoize
{   // size 0x60
public:
    unsigned int moveY;                          // 0x54
    unsigned int offsY;                          // 0x58
    unsigned int posY;                           // 0x5c
    // empty, so that new ccRasterNoizeMenuSDM runs the array's constructor loop, as retail does
    ccRasterNoizeMenuSD() {}
};

struct ccEvOpenStatus
{   // size 0x6
    short index;                                 // 0x00
    short num;                                   // 0x02
    short comp;                                  // 0x04
};

struct ccEvGstatus
{   // size 0x2
    short status;                                // 0x00
};

struct ccRasterNoizeMenuSDM
{   // size 0x300
    // invented: ccNoiz's constructor sets the eight bands up before it stores the set's address
    ccRasterNoizeMenuSDM( ccLayer *layer )
    {
        for ( int i = 0; i < 8; i++ )
        {
            ccRasterNoizeMenuSD *n = &noize[i];

            n->Init( layer );
            n->moveY = 0;
            n->offsY = 0;
            n->posY = 0;
        }
    }
    ccRasterNoizeMenuSD noize[8];                // 0x00
};

struct ccEvScene
{   // size 0xc
    short area;                                  // 0x00
    short town;                                  // 0x02
    short field;                                 // 0x04
    short dungeon;                               // 0x06
    short floor;                                 // 0x08
    short block;                                 // 0x0a
};

struct ccCondition
{   // size 0x24
    short dead;                                  // 0x00
    short hold;                                  // 0x02
    short drainHP;                               // 0x04
    short drainSP;                               // 0x06
    short critical;                              // 0x08
    short dying;                                 // 0x0a
    short invincible;                            // 0x0c
    short regeneSP;                              // 0x0e
    short curse;                                 // 0x10
    short sleep;                                 // 0x12
    short confusion;                             // 0x14
    short charm;                                 // 0x16
    short regeneHP;                              // 0x18
    short poison;                                // 0x1a
    short paralysis;                             // 0x1c
    short speed;                                 // 0x1e
    float speedValue;                            // 0x20
};

struct ccEvCamz
{   // size 0x150
    short ctrlType;                              // 0x00
    short spdType;                               // 0x02
    short inpNum;                                // 0x04
    short pad;                                   // 0x06 (named so in the retail debug info)
    float inpAlpha;                              // 0x08
    float rate;                                  // 0x0c
    float cnt;                                   // 0x10
    sceVu0FVECTOR now;                           // 0x20
    float start[4];                              // 0x30
    float target[4];                             // 0x40
    float inpPos[16][4];                         // 0x50
};

union ccQW
{   // size 0x10
    u_long128 ul128;                             // 0x00
    unsigned long ul64[2];                       // 0x00
    unsigned int ui32[4];                        // 0x00
    int i32[4];                                  // 0x00
    float fv[4];                                 // 0x00
};

struct ccAIParam
{   // size 0x24
    int job;                                     // 0x00
    float cautionRange;                          // 0x04
    float territory;                             // 0x08
    float armsRange;                             // 0x0c
    float attackRange;                           // 0x10
    float stopRange;                             // 0x14
    float noTurnRange;                           // 0x18
    short healRate;                              // 0x1c
    short mercy;                                 // 0x1e
    short savingSP;                              // 0x20
    short dymmyParam3;                           // 0x22
};

struct ccEvAreaCode
{   // size 0x4
    short code;                                  // 0x00
    short except;                                // 0x02
};

struct ccEvTarget
{   // size 0x4
    short type;                                  // 0x00
    short code;                                  // 0x02
};

struct ccEvFlagLocal
{   // size 0x2
    short num;                                   // 0x00
};

struct ccEvCurrentOpen
{   // size 0x20
    ccEvPhase phase;                             // 0x00
    ccEvGstatus status;                          // 0x04
    ccEvScene scene;                             // 0x06
    ccEvFlagLocal flag;                          // 0x12
    ccEvOpenStatus openStatus;                   // 0x14
    int openStatusRangeFlag;                     // 0x1c
};

struct ccEvCamCtrl
{   // size 0x310
    short vpCtrl;                                // 0x00
    short cpCtrl;                                // 0x02
    int charType;                                // 0x04
    int charID;                                  // 0x08
    float height;                                // 0x0c
    float vpRate;                                // 0x10
    sceVu0FVECTOR vp;                            // 0x20
    float vpTarget[4];                           // 0x30
    float cpRate;                                // 0x40
    float dist;                                  // 0x44
    float distTarget;                            // 0x48
    float rot[2];                                // 0x4c
    short rotTarget[2];                          // 0x54
    sceVu0FVECTOR cp;                            // 0x60
    ccEvCamz zcam[2];                            // 0x70
};

struct ccNaviBeaconPos
{   // size 0x2
    unsigned char x;                             // 0x00
    unsigned char y;                             // 0x01
};

struct camShockForce
{   // size 0x8
    int power : 4;                               // 0x00
    int cycle : 4;                               // 0x00
    int rot : 4;                                 // 0x00
    short time;                                  // 0x02
    short dirc;                                  // 0x04
};

struct ccEvEntry
{   // size 0x8
    short type;                                  // 0x00
    short code;                                  // 0x02
    short marker;                                // 0x04
    short param;                                 // 0x06
};

struct ccAISysMsg
{   // size 0x18
    int name;                                    // 0x00
    int param;                                   // 0x04
    void *pointer;                               // 0x08
    short state;                                 // 0x0c
    unsigned short sender;                       // 0x0e
    unsigned short receiver;                     // 0x10
    unsigned short priority;                     // 0x12
    unsigned int deliveryTime;                   // 0x14
};

struct ccNaviBeacon
{   // size 0x8
    int num;                                     // 0x00
    ccNaviBeaconPos *pos;                        // 0x04
};

struct ccEvEntryMc
{   // size 0x8
    short type;                                  // 0x00
    short code;                                  // 0x02
    short marker;                                // 0x04
    short param;                                 // 0x06
};

struct ccLatticeVertex
{   // size 0x70
    float pos[3][4];                             // 0x00
    int pos2[3][4];                              // 0x30
    short calcFlag[3];                           // 0x60
    short cnt;                                   // 0x66
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccAIEntry
{   // size 0xfc
    short id;                                    // 0x00
    short msgMax;                                // 0x02
    short msgNum;                                // 0x04
    short msgTop;                                // 0x06
    short msgTail;                               // 0x08
    ccAISysMsg msgBuff[10];                      // 0x0c
    // invented name: inline accessor (retail's inlined ccSpcChar::CheckSysMsgID returns through it)
    int GetID() { return id; }
};
void cameraPosCalc( float *target, CAMERA *cam );
void cameraGetView( float *pos, int id );
void cameraSet();
void cameraSetManual( float *target );
void cameraGetRot( float *rot, int id );
void cameraGetRot2( float *rot, int id );
void ccThCameraDelete( void * );
void ccTransPosW2CZW( float *np, float *bp, float dist );
void cameraSetRot( float *rot, int id );
void setCameraCtrlType( int n );
float checkCameraDistModValue();
void cameraParamChange( float *view, float *pos );
void cameraSoftResetParam( short dz, short dx, float dist );
void cameraSetView( float *view, int id );
void cameraSetEyeLevel( float *pos, float *rot );
int checkCameraID();
int checkCameraCtrlType();
unsigned char checkCameraShakeRange( float *pos );
void cameraShockAbsorber();
void ccThCamera( void *data );
void cameraMain();
void cameraGetPos( float *pos, int id );
void cameraSetPos( float *pos, int id );
void cameraSoftReset();
int checkCameraType();
void cameraShake( int power, int cycle, int time, int dirc );
void cameraInit( int type );
void changeCamera( int id );

extern PLWORK plw;          // camera.cpp
class ccGame;
extern ccGame *game;        // camera.cpp

extern short camID;               // camera.cpp
extern int camCtrlType;           // its defining unit is not settled by the data layout
extern int camRevLR;              // its defining unit is not settled by the data layout

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern CAMERA *cameraList[4];
extern CAMERA *activeCamPtr;
extern short memDircZ;
extern short camResetFlag;
extern short camTypeLock;
extern int camRevUD;
extern int cameraControlType;
extern int camDResetZ;
extern int camDResetX;
extern int camDResetD;
extern short vibrateCycle;
extern float vibrateForce;
extern int vibrateRotate;
extern short oscillator;
extern CAMERA tcam;
extern CAMERA bcam;
extern CAMERA ecam;
extern camShockForce sfList[8];
extern float vibrateOffset[4];
extern float vibrateMatrix[4][4];

#endif // CAMERA_H

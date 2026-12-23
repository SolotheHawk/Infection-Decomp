// player.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef PLAYER_H
#define PLAYER_H

#include "source/spc.h"
#include "sdk/sce.h"

class ccAnmNote;
class ccChar;
class ccAnm;
class ccSpcChar;

class ccPlayer : public ccSpcChar
{   // size 0x2f0
public:
    int W2MPos( float *mp, float *wp );
    void DamageActuate( int dmg );
    void AnimCtrl();
    int ControlMove();
    void AttackCancel();
    void CameraPosSet();
    void CheckNote( ccAnmNote *note );
    void BreakSomething( ccChar *tp );
    int W2PPos( float *pp, float *wp );
    int Attack( ccChar *tp, int  );
    float PadLeverPower( float p );
    void Main();
    void ResultOfConditions();
    void CollisionTest();
    ccPlayer( int listNum );
    void MapLoopAdjustPos();
    void CameraPosCalc();
    ~ccPlayer();
    void GateHackingOut();
    int P2WPos( float *wp, float *pp );
    void SetTargetDirc();
    void SetTargetDist();
    // invented name: the character's parameters as a party member's (the
    // constructor reads the velocity and the width through it: retail loads
    // this into v0 at both)
    ccSpcParam *GetSpcParam() { return (ccSpcParam *)personality; }
    // invented names: copy the start position and heading in (the constructor
    // forms the source's address before the member it copies into)
    void SetPos( float *p ) { sceVu0CopyVector( pos, p ); }
    void SetDirc( float *p ) { sceVu0CopyVector( dirc, p ); }
    // invented names, after ccFellow's (AnimCtrl expands both at the end of a
    // skill's motion): back to the walk or the stand, then free the player
    void SettleMotion()
    {
        if ( moveFlag )
        {
            SetActNum( 5 );
        }
        if ( stopFlag )
        {
            SetActNum( 0 );
        }
    }
    void EndSkillMotion()
    {
        restraintSW = 0;
        trajectorySW = 0;
    }
    // invented name: plays reaction motion act, which holds the player still
    // (Influence; retail narrows the number it passes)
    void SetDamageMotion( short act )
    {
        SetActNum( act );
        restraintSW = 1;
        stopFlag = 1;
        moveFlag = 0;
        trajectorySW = 0;
    }

    unsigned char cameraFlag : 1;                // 0x200
    unsigned char inactiveSW : 1;                // 0x200
    unsigned char installSW : 1;                 // 0x200
    int ctrlType;                                // 0x204
    int progCtrlFlag;                            // 0x208
    float angleL;                                // 0x20c
    float speedZ;                                // 0x210
    float speedRate2;                            // 0x214
    float camRotX;                               // 0x218
    float camRotZ;                               // 0x21c
    float camDist;                               // 0x220
    float camOfsZ;                               // 0x224
    int camStep;                                 // 0x228
    int camRotSpeedX;                            // 0x22c
    int camRotSpeedZ;                            // 0x230
    float camDistSpeed;                          // 0x234
    int distTg;                                  // 0x238
    float dircTg;                                // 0x23c
    float posView[4];                            // 0x240
    float posCam[4];                             // 0x250
    float posEye[4];                             // 0x260
    float angle[4];                              // 0x270
    float (*posTarget)[4];                       // 0x280
    sceVu0FVECTOR movePos;                       // 0x290
    float startPos[4];                           // 0x2a0
    float goalPos[4];                            // 0x2b0
    float offsetPos[4];                          // 0x2c0
    float diskOffset[4];                         // 0x2d0
    ccAnm *skillAnm;                             // 0x2e0
    short targetCount;                           // 0x2e4
    short actOneTwoCnt;                          // 0x2e6
    short stressMeter;                           // 0x2e8
};
int ccPlayerMenuCheck();
void ccPlayerCheckNote( ccAnmNote *note );
ccSpcChar *ccPlayerStart( int listNum, int cmd );
void ccThPlayer( void *data );
void ccThPlayerDelete( void * );
float ccSetGroundHeight( float x, float y );
int ccTransPosW2M( float *m, float *w );
int ccTransPosP2W( float *w, float *p );
int ccTransPosW2P( float *p, float *w );
int ccTransPosFW2LW( float *lw, float *fw );
int ccCheckGtHackAnm();

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern float tsp;
extern short DamActuTbl[3];
extern int ghoFlag;
extern ccAnm *ghoCam;
extern ccObj *ghoCamPosM;
extern ccObj *ghoCamPosC;
extern ccObj *ghoCamPosV;
extern float ghoCamArmsT;
extern int dneFlag;
extern int pgRideFlag;

#endif // PLAYER_H

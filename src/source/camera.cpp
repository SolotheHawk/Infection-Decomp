// camera.cpp -- the game camera: follow cameras, control types, shake

#include "source/camera.h"
#include "math.h"
#include <stdlib.h>
#include "sdk/libvu0.h"
#include "system/system.h"
#include "system/syslayer.h"
#include "system/syspad.h"
#include "system/thread.h"
#include "system/libcc3d.h"
#include "source/calc.h"
#include "source/spc.h"
#include "source/player.h"
#include "source/party.h"
#include "source/menu.h"
#include "source/evmng.h"
#include "source/sdmng.h"
#include "source/gamectrl.h"
#include "source/field.h"
#include "system/sysview.h"
#include "system/libhit.h"

static const float shakePowerTbl[3] = { 10.0f, 20.0f, 30.0f };
static const unsigned short shakeCycleTbl[3] = { 8, 6, 4 };

CAMERA *cameraList[4] = { &tcam, &tcam, &bcam, &ecam };
CAMERA *activeCamPtr;
short memDircZ;
short camResetFlag;
short camTypeLock;
short camID;
int camRevUD;
int cameraControlType;
int camDResetZ;
int camDResetX;
int camDResetD;
short vibrateCycle;
float vibrateForce;
int vibrateRotate;
short oscillator;
CAMERA tcam;
CAMERA bcam;
CAMERA ecam;
camShockForce sfList[8];
float vibrateOffset[4];
float vibrateMatrix[4][4];

/*
================
CAMERA::SetDeg
================
*/
inline void CAMERA::SetDeg( short dz, short dx, float d )
{
    deg[0] = dz;
    deg[1] = dx;
    rot[2] = DEG2RAD( dz );
    rot[0] = DEG2RAD( dx );
    dist = d;
}

/*
================
ccSetLayerView
================
*/
// invented name: retail loads the camera before the layer's view, as a helper's arguments are
static inline void ccSetLayerView( ccLayer &layer, ccCam const &cam )
{
    layer.view->SetView( cam, 0 );
}

static void avoidObstacle( float *np, float *tp, float *cp, CAMERA *cam );

/*
================
ccThCamera
================
*/
#ifdef NON_MATCHING // 00160610 ccThCamera__FPv OPEN: 223 of 237 words, size/frame: retail has both camera copies on one source line (pos by lq into ecam, by four floats into bcam; a chained assignment calls operator= out of line here) and the new ccCam result goes through v0; loop counter register
void ccThCamera( void *data )
{
    ccTscb *tsm = (ccTscb *)data;
    int area = 0; // the debug info records it; nothing reads it
    int i;

    tsm->SetName( "CAMERA" );
    tcam.cptr = new ccCam( 0 );
    changeCamera( 1 );
    camResetFlag = 0;
    camTypeLock = 0;
    for ( i = 0; i < 8; i++ )
    {
        sfList[i].power = -1;
        sfList[i].cycle = 0;
        sfList[i].time = 0;
        sfList[i].dirc = 0;
    }
    vibrateForce = 0.0f;
    *(u_long128 *)vibrateOffset = 0;
    tcam.cptr->viewRange = 45.0f;
    cameraInit( 0 );
    tcam.resetFlag = 0;
    ecam = tcam;
    bcam = ecam;
    tsm->func = ccThCameraDelete;
    tsm->tmng = 0;
    for ( ;; )
    {
        tsm->Breath( 1 );
        cameraMain();
    }
}
#endif

/*
================
ccThCameraDelete
================
*/
#ifdef NON_MATCHING // 001609d0 ccThCameraDelete__FPv MATCH-PENDING: R17, operator delete stands in for delete (ccCam's inline destructor is only visible in libcc3d.cpp)
void ccThCameraDelete( void * )
{
    if ( tcam.cptr != 0 )
    {
        operator delete( tcam.cptr );
    }
}
#endif

/*
================
cameraInit
================
*/
#ifdef NON_MATCHING // 00160a00 cameraInit__Fi OPEN: 66 of 166 words, size/frame: retail compares dungeonPrev == dungeon (that order fixes the compares), does not sign-extend cameraMode and keeps no address of t[2] in a saved register
void cameraInit( int type )
{
    float dd;
    int allResetFlag;
    float df;
    float t[4];

    allResetFlag = 1;
    if ( game->area == 2 && game->dungeon == game->dungeonPrev && game->floor == game->floorPrev )
    {
        allResetFlag = 0;
    }
    switch ( type )
    {
    case 0:
        if ( saveData->cameraMode != 0 )
        {
            tcam.type = saveData->cameraMode;
        }
        else
        {
            tcam.type = 3;
        }
        // fall through
    case 1:
        sceVu0CopyVector( t, StartPos[0].pos );
        t[2] += 120.0f;
        sceVu0CopyVector( tcam.view, t );
        sceVu0CopyVector( t, StartPos[0].dirc );
        if ( camDResetZ != 0 || allResetFlag != 0 )
        {
            tcam.deg[0] = RAD2DEG( t[2] );
        }
        tcam.rot[2] = DEG2RAD( tcam.deg[0] );
        if ( camDResetX != 0 || allResetFlag != 0 )
        {
            tcam.deg[1] = 0x5e8;
        }
        tcam.rot[0] = DEG2RAD( tcam.deg[1] );
        if ( camDResetD != 0 || allResetFlag != 0 )
        {
            tcam.dist = 970.0f;
        }
        *(u_long128 *)tcam.rot2 = 0;
        *(u_long128 *)tcam.rot3 = 0;
        df = tcam.rot[0];
        t[2] = tcam.dist * sinf( df );
        dd = tcam.dist * cosf( df );
        df = DEG2RAD( RAD2DEG( tcam.rot[2] ) + 0x8000 );
        t[0] = dd * sinf( df );
        t[1] = -1.0f * dd * cosf( df );
        t[3] = 0.0f;
        sceVu0AddVector( tcam.pos, tcam.view, t );
        break;
    }
}
#endif

/*
================
checkCameraID
================
*/
int checkCameraID()
{
    return camID;
}

/*
================
checkCameraType
================
*/
int checkCameraType()
{
    return activeCamPtr->type;
}

/*
================
cameraMain
================
*/
#ifdef NON_MATCHING // 00160cc0 cameraMain__Fv OPEN: 12 of 312 words, register/schedule: retail materializes 970 before it loads the distance. `lines`: only conditions split over two lines differ (`/ 4.0f` in place of the product reaches retail's order, but divides)
void cameraMain()
{
    int check;
    short dv;
    float t[4];

    if ( checkPartyAnnihilation() )
    {
        if ( camID != 1 || activeCamPtr->type != 1 )
        {
            goto reset;
        }
        activeCamPtr->type = 3;
    }
    if ( ( ccSys->pad[0].push & 1 ) && ccMenu->CheckMenuType() == -1 && camID == 1 && eventMng->puppetShow == 0
            && camResetFlag == 0 && camTypeLock == 0 )
    {
        switch ( activeCamPtr->type )
        {
        case 1:
            activeCamPtr->type = 3;
            saveData->cameraMode = activeCamPtr->type;
            break;
        case 3:
            tcam.rot2[0] = 0.0f;
            tcam.rot2[2] = 0.0f;
            activeCamPtr->type = 1;
            saveData->cameraMode = activeCamPtr->type;
            break;
        }
        activeCamPtr->resetFlag = 0;
    }
    if ( ( camCtrlType == 0 && ( ccSys->pad[0].push & 4 ) ) || ( camCtrlType == 1 && ( ccSys->pad[0].push & 2 ) ) )
    {
        check = 1;
    }
    else
    {
        check = 0;
    }
    if ( check )
    {
        if ( camID != 3 && camID != 2 && activeCamPtr->type == 3 && camResetFlag == 0 && plw.pw != 0 )
        {
            sceVu0CopyVector( t, plw.pw->dirc );
            memDircZ = RAD2DEG( t[2] );
            camResetFlag = 1;
            if ( (float)ccSys->pad[0].powL != 0.0f )
            {
                activeCamPtr->resetFlag = 1;
                activeCamPtr->resetDirc = ccSys->pad[0].dircL;
            }
        }
    }
reset:
    if ( activeCamPtr->type == 3 && camResetFlag == 1 )
    {
        dv = memDircZ - tcam.deg[0];
        if ( abs( dv ) > 0x5000 )
        {
            if ( dv > 0 )
            {
                dv = 0x5000;
            }
            else
            {
                dv = -0x5000;
            }
        }
        if ( abs( dv ) < 0x80 )
        {
            if ( dv > 0 )
            {
                dv = 0x80;
            }
            else
            {
                dv = -0x80;
            }
        }
        tcam.deg[0] += (short)( dv >> 2 );
        if ( abs( memDircZ - tcam.deg[0] ) <= 0x20 )
        {
            tcam.deg[0] = memDircZ;
        }
        if ( abs( 0x5e8 - tcam.deg[1] ) < 0x80 )
        {
            tcam.deg[1] = 0x5e8;
        }
        tcam.deg[1] += (short)( ( 0x5e8 - tcam.deg[1] ) >> 2 );
        tcam.rot[2] = DEG2RAD( tcam.deg[0] );
        tcam.rot[0] = DEG2RAD( tcam.deg[1] );
        if ( fabs( 970.0f - tcam.dist ) < 4.0 )
        {
            tcam.dist = 970.0f;
        }
        tcam.dist = tcam.dist + 0.25f * ( 970.0f - tcam.dist );
        if ( tcam.deg[0] == memDircZ && tcam.deg[1] == 0x5e8 && tcam.dist == 970.0f )
        {
            camResetFlag = 0;
        }
    }
    cameraShockAbsorber();
}
#endif

/*
================
setCameraCtrlType
================
*/
void setCameraCtrlType( int n )
{
    switch ( n )
    {
    case 0:
        camCtrlType = 1;
        camRevLR = 1;
        camRevUD = 0;
        break;
    case 1:
        camCtrlType = 1;
        camRevLR = 0;
        camRevUD = 0;
        break;
    case 2:
        camCtrlType = 0;
        camRevLR = 1;
        camRevUD = 0;
        break;
    case 3:
        camCtrlType = 0;
        camRevLR = 0;
        camRevUD = 0;
        break;
    default:
        camCtrlType = 1;
        camRevLR = 1;
        camRevUD = 0;
        n = 0;
        break;
    }
    cameraControlType = n;
}

/*
================
checkCameraCtrlType
================
*/
int checkCameraCtrlType()
{
    return cameraControlType;
}

/*
================
cameraSet
================
*/
void cameraSet()
{
    float cp[4];
    float vp[4];
    float vo[4];
    float vd[4];
    float mm[4][4];
    float dz;
    float dd;

    if ( camID == 1 )
    {
        sceVu0SubVector( vo, activeCamPtr->view, activeCamPtr->pos );
        vo[2] = 0.0f;
        dz = atan2( vo[0], -1.0f * vo[1] );
        sceVu0UnitMatrix( mm );
        sceVu0RotMatrixZ( mm, mm, dz );
        sceVu0MulMatrix( mm, mm, vibrateMatrix );
        sceVu0ApplyMatrix( vo, mm, vibrateOffset );
        sceVu0ScaleVector( vo, vo, 0.5f );
        sceVu0SubVector( vd, activeCamPtr->view, activeCamPtr->pos );
        dd = sqrtf( sceVu0InnerProduct( vd, vd ) );
        if ( dd < 280.0f )
        {
            dd = dd / 280.0f;
        }
        else
        {
            dd = 1.0f;
        }
        sceVu0AddVector( cp, activeCamPtr->pos, vo );
        sceVu0AddVector( vp, activeCamPtr->view, vo );
        sceVu0ScaleVector( vo, vo, dd );
        sceVu0AddVector( vp, vp, vo );
    }
    else
    {
        sceVu0CopyVector( cp, activeCamPtr->pos );
        sceVu0CopyVector( vp, activeCamPtr->view );
    }
    if ( plw.pw != 0 )
    {
        ccTransPosFW2LW( cp, cp );
        ccTransPosFW2LW( vp, vp );
    }
    activeCamPtr->cptr->SetMatrix_PosTarget( cp, vp );
    ccSetLayerView( sysLayer, *activeCamPtr->cptr );
    ccLayer::active = &sysLayer;
}

/*
================
cameraSetPos
================
*/
void cameraSetPos( float *pos, int id )
{
    sceVu0CopyVector( cameraList[id]->pos, pos );
}

/*
================
cameraSetView
================
*/
void cameraSetView( float *view, int id )
{
    sceVu0CopyVector( cameraList[id]->view, view );
}

/*
================
cameraSetRot
================
*/
void cameraSetRot( float *rot, int id )
{
    sceVu0CopyVector( cameraList[id]->rot, rot );
}

/*
================
cameraGetPos
================
*/
void cameraGetPos( float *pos, int id )
{
    sceVu0CopyVector( pos, cameraList[id]->pos );
}

/*
================
cameraGetView
================
*/
void cameraGetView( float *pos, int id )
{
    sceVu0CopyVector( pos, cameraList[id]->view );
}

/*
================
cameraGetRot
================
*/
void cameraGetRot( float *rot, int id )
{
    CAMERA *cam;
    float t[4];

    if ( id == 1 )
    {
        sceVu0CopyVector( rot, cameraList[1]->rot );
    }
    else
    {
        cam = cameraList[id];
        sceVu0SubVector( t, cam->view, cam->pos );
        t[2] = 0.0f;
        rot[0] = atan2f( cam->pos[2] - cam->view[2], sqrtf( sceVu0InnerProduct( t, t ) ) );
        rot[2] = atan2f( cam->view[0] - cam->pos[0], -1.0f * ( cam->view[1] - cam->pos[1] ) );
    }
}

/*
================
cameraGetRot2
================
*/
void cameraGetRot2( float *rot, int id )
{
    CAMERA *cam;
    float t[4];

    if ( id == 1 )
    {
        sceVu0CopyVector( rot, cameraList[1]->rot3 );
    }
    else
    {
        cam = cameraList[id];
        sceVu0SubVector( t, cam->view, cam->pos );
        t[2] = 0.0f;
        rot[0] = atan2f( cam->pos[2] - cam->view[2], sqrtf( sceVu0InnerProduct( t, t ) ) );
        rot[2] = atan2f( cam->view[0] - cam->pos[0], -1.0f * ( cam->view[1] - cam->pos[1] ) );
    }
}

/*
================
changeCamera
================
*/
void changeCamera( int id )
{
    camID = id;
    activeCamPtr = cameraList[id];
}

/*
================
cameraSetManual
================
*/
void cameraSetManual( float *target )
{
    if ( camID == 1 && activeCamPtr->type == 3 )
    {
        cameraPosCalc( target, &tcam );
    }
}

/*
================
cameraPosCalc
================
*/
#ifdef NON_MATCHING // 00161870 cameraPosCalc__FPfP6CAMERA OPEN: 469 of 489 words, size/frame: ccSys held in a saved register (frame 192 vs 176)
void cameraPosCalc( float *target, CAMERA *cam )
{
    float dist[4];
    float cp[4];
    float ap[4];
    float bp[4];
    float dd;
    float df;
    float dm;
    float cofst;
    float temp[4];
    float deg1;
    float mp[4];
    float pp[4];

    if ( !checkPartyAnnihilation() && camResetFlag != 1 )
    {
        if ( activeCamPtr->type == 2 )
        {
            ccTransPosW2P( cp, cam->pos );
            ccTransPosP2W( cam->pos, cp );
            sceVu0SubVector( temp, cam->pos, target );
            temp[3] = 1.0f;
            cam->dist = sqrtf( sceVu0InnerProduct( temp, temp ) );
            deg1 = temp[2];
            temp[2] = 0.0f;
            cam->rot[0] = atan2f( deg1, sqrtf( sceVu0InnerProduct( temp, temp ) ) );
            cam->rot[2] = DEG2RAD( RAD2DEG( atan2f( temp[0], -1.0f * temp[1] ) ) + 0x8000 );
            cam->deg[1] = RAD2DEG( cam->rot[0] );
            cam->deg[0] = RAD2DEG( cam->rot[2] );
            goto set;
        }
        cam->dist += checkCameraDistModValue();
        if ( cam->dist < 280.0f )
        {
            cam->dist = 280.0f;
        }
        if ( cam->dist > 1950.0f )
        {
            cam->dist = 1950.0f;
        }
        if ( ( ccSys->pad[0].direct & 0xf000 ) == 0 && ccSys->pad[0].powL == 0 )
        {
            activeCamPtr->resetFlag = 0;
        }
        if ( camCtrlType != 0 )
        {
            short pow;

            pow = 2.0f * sinf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
            if ( pow != 0 )
            {
                if ( camRevLR == 0 )
                {
                    pow = -pow;
                }
            }
            else
            {
                if ( ccSys->pad[0].direct & 8 )
                {
                    if ( ccSys->pad[0].pow[9] > 10 )
                    {
                        pow = ( ccSys->pad[0].pow[9] - 10 ) * 2 + 0x180;
                    }
                    else if ( ccSys->pad[0].pow[9] == 0 )
                    {
                        pow = 500;
                    }
                }
                if ( ccSys->pad[0].direct & 4 )
                {
                    if ( ccSys->pad[0].pow[8] > 10 )
                    {
                        pow = -0x180 - ( ccSys->pad[0].pow[8] - 10 ) * 2;
                    }
                    else if ( ccSys->pad[0].pow[8] == 0 )
                    {
                        pow = -500;
                    }
                }
                if ( camRevLR != 0 )
                {
                    pow = -pow;
                }
            }
            cam->deg[0] = cam->deg[0] + pow;
            cam->deg[1] = 0x5e8;
        }
        else
        {
            short pow;

            pow = 2.0f * sinf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
            if ( camRevLR != 0 )
            {
                pow = -pow;
            }
            cam->deg[0] = cam->deg[0] - pow;
            pow = 2.0f * cosf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
            if ( camRevUD != 0 )
            {
                pow = -pow;
            }
            cam->deg[1] = cam->deg[1] - pow;
        }
        if ( cam->deg[1] < 0x7fff && cam->deg[1] > 0x1fff )
        {
            cam->deg[1] = 0x1fff;
        }
        dm = 1950.0f;
        df = ( dm - cam->dist ) / ( dm - 280.0f );
        cofst = 896.0f;
        if ( cam->deg[1] < cofst - cofst * df )
        {
            cam->deg[1] = cofst - cofst * df;
        }
        cam->rot[2] = DEG2RAD( cam->deg[0] );
        cam->rot[0] = DEG2RAD( cam->deg[1] );
    }
    df = cam->rot[0];
    dist[2] = cam->dist * sinf( df );
    dd = cam->dist * cosf( df );
    df = DEG2RAD( RAD2DEG( cam->rot[2] ) + 0x8000 );
    dist[0] = dd * sinf( df );
    dist[1] = -1.0f * dd * cosf( df );
    dist[3] = 0.0f;
    sceVu0AddVector( cp, target, dist );
    if ( game->area == 1 )
    {
        avoidObstacle( cp, target, cp, cam );
    }
    sceVu0CopyVector( ap, target );
    sceVu0CopyVector( bp, cp );
    if ( ccHitCheckLM( ap, bp, 4 ) != -1.0f )
    {
        sceVu0SubVector( ap, bp, target );
        sceVu0Normalize( ap, ap );
        dd = hitResultNearest.dist - 10.0f;
        if ( dd < 0.1f )
        {
            dd = 0.1f;
        }
        sceVu0ScaleVector( ap, ap, dd );
        sceVu0AddVector( cp, target, ap );
    }
    if ( game->area == 0 )
    {
        *(u_long128 *)mp = 0;
        sceVu0CopyVector( pp, cp );
        if ( ccModelHitCheckQZ( mp, pp, 25.0f, 1, 0 ) != -1.0f )
        {
            sceVu0AddVector( cp, cp, mp );
            cp[3] = 1.0f;
        }
    }
    sceVu0CopyVector( cam->pos, cp );
set:
    sceVu0CopyVector( cam->view, target );
}
#endif

/*
================
cameraSetEyeLevel
================
*/
#ifdef NON_MATCHING // 00162020 cameraSetEyeLevel__FPfPf OPEN: 253 of 265 words, size/frame: deg[4] promoted to saved registers, retail keeps it on the stack
void cameraSetEyeLevel( float *pos, float *rot )
{
    float view[4];
    short deg[4];

    if ( camID == 1 )
    {
        if ( eventMng->puppetShow == 0 )
        {
            short pow;

            deg[0] = RAD2DEG( rot[2] );
            deg[1] = RAD2DEG( rot[0] );
            pow = ccSys->pad[0].powR * ( 2.5f * sinf( ccSys->pad[0].dircR ) );
            if ( pow == 0 )
            {
                if ( ccSys->pad[0].direct & 8 )
                {
                    if ( ccSys->pad[0].pow[9] > 10 )
                    {
                        pow = -384.0 - 1.5 * ( ccSys->pad[0].pow[9] - 10 );
                    }
                    else if ( ccSys->pad[0].pow[9] == 0 )
                    {
                        pow = -500;
                    }
                }
                if ( ccSys->pad[0].direct & 4 )
                {
                    if ( ccSys->pad[0].pow[8] > 10 )
                    {
                        pow = 384.0 + 1.5 * ( ccSys->pad[0].pow[8] - 10 );
                    }
                    else if ( ccSys->pad[0].pow[8] == 0 )
                    {
                        pow = 500;
                    }
                }
            }
            deg[0] += pow;
            float rateUD = 1.0f;
            deg[1] += (int)( ccSys->pad[0].powR * ( rateUD * cosf( ccSys->pad[0].dircR ) ) );
            if ( deg[1] < 0x7fff && deg[1] > 0x1f00 )
            {
                deg[1] = 0x1f00;
            }
            if ( deg[1] > -0x7fff && deg[1] < -0x1f00 )
            {
                deg[1] = -0x1f00;
            }
            rot[2] = DEG2RAD( deg[0] );
            rot[0] = DEG2RAD( deg[1] );
            rot[1] = 0.0f;
        }
        sceVu0CopyVector( view, pos );
        float r0 = rot[0];
        float r2 = rot[2];
        *(u_long128 *)tcam.rot3 = 0;
        tcam.rot3[0] = r0;
        tcam.rot3[2] = r2;
        *(u_long128 *)tcam.rot = 0;
        tcam.rot[0] = r0;
        tcam.rot[2] = r2;
        tcam.rot2[2] = r2;
        tcam.deg[0] = deg[0];
        tcam.deg[1] = 0x5e8;
        tcam.dist = 970.0f;
        view[2] += 280.0f * sinf( r0 );
        float dd = 280.0f * cosf( r0 );
        view[0] += dd * sinf( r2 );
        view[1] -= dd * cosf( r2 );
        sceVu0CopyVector( tcam.pos, pos );
        sceVu0CopyVector( tcam.view, view );
    }
}
#endif

/*
================
avoidObstacle
================
*/
static void avoidObstacle( float *np, float *tp, float *cp, CAMERA *cam )
{
    float offset[4];
    float check[4];
    float mp[4];
    int i;
    int n;
    unsigned short deg;
    float angle;
    float step;
    float stepXY;
    float dist;
    float distXY;

    deg = cam->deg[0];
    if ( deg >= 0x8000 )
    {
        deg += 0x8000;
    }
    if ( deg > 0x4000 )
    {
        deg = deg - 0x4000;
    }
    if ( deg > 0x2000 )
    {
        deg = 0x4000 - deg;
    }
    angle = DEG2RAD( deg );
    stepXY = 300.0f / cosf( angle );
    sceVu0SubVector( offset, cp, tp );
    offset[3] = 1.0f;
    dist = sqrtf( sceVu0InnerProduct( offset, offset ) );
    offset[2] = 0.0f;
    distXY = sqrtf( sceVu0InnerProduct( offset, offset ) );
    sceVu0Normalize( offset, offset );
    if ( distXY < stepXY )
    {
        stepXY = 300.0f / cosf( angle );
        stepXY = stepXY / 4.0f;
    }
    sceVu0ScaleVector( offset, offset, stepXY );
    offset[2] = stepXY * tanf( cam->rot[0] );
    offset[3] = 1.0f;
    step = sqrtf( sceVu0InnerProduct( offset, offset ) );
    n = dist / step;
    if ( fmodf( dist, step ) < step / 4.0f )
    {
        n--;
    }
    sceVu0AddVector( check, tp, offset );
    check[3] = 1.0f;
    if ( n != 0 )
    {
        for ( i = 0; i < n; i++ )
        {
            ccTransPosW2M( mp, check );
            mp[2] = ccSetGroundHeight( mp[0], mp[1] );
            if ( mp[2] > check[2] - 50.0f )
            {
                check[2] = 50.0f + mp[2];
                goto hit;
            }
            sceVu0AddVector( check, check, offset );
            check[3] = 1.0f;
        }
        sceVu0CopyVector( check, cp );
        check[3] = 1.0f;
        ccTransPosW2M( mp, check );
        mp[2] = ccSetGroundHeight( mp[0], mp[1] );
        if ( mp[2] > check[2] - 50.0f )
        {
            check[2] = 50.0f + mp[2];
            goto hit;
        }
    }
    else
    {
        sceVu0CopyVector( check, cp );
        check[3] = 1.0f;
        ccTransPosW2M( mp, check );
        mp[2] = ccSetGroundHeight( mp[0], mp[1] );
        if ( mp[2] > check[2] - 50.0f )
        {
            check[2] = 50.0f + mp[2];
            goto hit;
        }
    }
    sceVu0CopyVector( np, cp );
    return;
hit:
    sceVu0CopyVector( np, check );
}

/*
================
cameraParamChange
================
*/
void cameraParamChange( float *view, float *pos )
{
    float temp[4];
    float dist;
    float deg0;
    float deg1;

    sceVu0SubVector( temp, view, pos );
    temp[3] = 1.0f;
    dist = sqrtf( sceVu0InnerProduct( temp, temp ) );
    deg1 = temp[2];
    temp[2] = 0.0f;
    deg0 = sqrtf( sceVu0InnerProduct( temp, temp ) );
    deg1 = atan2f( deg0, -1.0f * deg1 );
    deg0 = atan2f( temp[0], temp[1] );
    activeCamPtr->SetDeg( RAD2DEG( deg0 ), RAD2DEG( deg1 ) - 0x4000, dist );
}

/*
================
cameraShockAbsorber
================
*/
#ifdef NON_MATCHING // 001629b0 cameraShockAbsorber__Fv OPEN: 39 of 200 words, register/schedule: registers of p, t, c, r only; retail sign-extends os in both halves of the zero-crossing test (the (short) cast stands for that and is not explained)
void cameraShockAbsorber()
{
    int mp;
    int i;
    int p;
    int t;
    int c;
    int d;
    int r;
    short os;

    r = t = p = -1;
    for ( i = 0; i < 8; i++ )
    {
        if ( sfList[i].power != -1 && sfList[i].power > p && sfList[i].time > t )
        {
            p = sfList[i].power;
            c = sfList[i].cycle;
            d = sfList[i].dirc;
            r = sfList[i].rot;
            mp = i;
        }
    }
    if ( p != -1 && vibrateForce < shakePowerTbl[p] )
    {
        vibrateForce = shakePowerTbl[p];
        vibrateCycle = shakeCycleTbl[c];
        vibrateRotate = r != 0 ? mp : -1;
        sceVu0UnitMatrix( vibrateMatrix );
        sceVu0RotMatrixY( vibrateMatrix, vibrateMatrix, DEG2RAD( d ) );
    }
    if ( vibrateRotate != -1 )
    {
        sfList[vibrateRotate].dirc += 0x1000;
        sceVu0UnitMatrix( vibrateMatrix );
        sceVu0RotMatrixY( vibrateMatrix, vibrateMatrix, DEG2RAD( sfList[vibrateRotate].dirc ) );
    }
    os = oscillator;
    oscillator += (short)( 0x10000 / vibrateCycle );
    *(u_long128 *)vibrateOffset = 0;
    vibrateOffset[2] = vibrateForce * sinf( DEG2RAD( oscillator ) );
    if ( ( os >= 0 && oscillator < 0 ) || ( (short)os < 0 && oscillator >= 0 ) )
    {
        vibrateForce *= 0.2f;
    }
    if ( vibrateForce < 1.0f )
    {
        vibrateForce = 0.0f;
        oscillator = 0;
    }
    for ( i = 0; i < 8; i++ )
    {
        if ( sfList[i].time > 0 )
        {
            if ( --sfList[i].time <= 0 )
            {
                sfList[i].time = 0;
                sfList[i].power = -1;
            }
        }
    }
}
#endif

/*
================
cameraShake
================
*/
void cameraShake( int power, int cycle, int time, int dirc )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( sfList[i].power != -1 )
        {
            if ( sfList[i].power > power && sfList[i].time > time )
            {
                return;
            }
            if ( sfList[i].power <= power && sfList[i].time <= time )
            {
                goto set;
            }
        }
    }
    for ( i = 0; i < 8; i++ )
    {
        if ( sfList[i].power == -1 )
        {
            goto set;
        }
    }
    return;
set:
    sfList[i].power = power;
    sfList[i].cycle = cycle;
    sfList[i].time = time;
    switch ( dirc )
    {
    case 1:
        sfList[i].dirc = 0x4000;
        sfList[i].rot = 0;
        break;
    case 0:
        sfList[i].dirc = 0;
        sfList[i].rot = 0;
        break;
    case 2:
        sfList[i].dirc = ( rand() << 7 ) & 0xf800;
        sfList[i].rot = 1;
        break;
    }
}

/*
================
checkCameraShakeRange
================
*/
unsigned char checkCameraShakeRange( float *pos )
{
    float dist;
    float tv[4];

    if ( ccCheckCameraDeg( pos, 0x3000 ) )
    {
        sceVu0SubVector( tv, pos, activeCamPtr->pos );
        dist = sqrtf( sceVu0InnerProduct( tv, tv ) );
        if ( dist < 2000.0f )
        {
            return 1;
        }
    }
    return 0;
}

/*
================
checkCameraDistModValue
================
*/
float checkCameraDistModValue()
{
    float value;

    value = 0.0f;
    if ( camCtrlType == 0 )
    {
        if ( ccSys->pad[0].direct & 8 )
        {
            float pow = 30.0f;

            if ( ccSys->pad[0].pow[9] > 0x80 )
            {
                pow += 0.75f * (float)( ccSys->pad[0].pow[9] - 0x80 );
            }
            else if ( ccSys->pad[0].pow[9] == 0 )
            {
                pow += 95.25f;
            }
            value = -pow;
        }
        if ( ccSys->pad[0].direct & 2 )
        {
            float pow = 30.0f;

            if ( ccSys->pad[0].pow[11] > 0x80 )
            {
                pow += 0.75f * (float)( ccSys->pad[0].pow[11] - 0x80 );
            }
            else if ( ccSys->pad[0].pow[11] == 0 )
            {
                pow += 95.25f;
            }
            value = pow;
        }
    }
    else
    {
        float powUD;

        powUD = ccSys->pad[0].powR * cosf( ccSys->pad[0].dircR );
        if ( fabs( powUD ) > 64.0 )
        {
            if ( powUD > 0.0f )
            {
                powUD -= 32.0f;
            }
            else
            {
                powUD += 32.0f;
            }
            powUD *= 0.4f;
            if ( camRevUD != 0 )
            {
                powUD = -powUD;
            }
            value = powUD;
        }
    }
    return value;
}

/*
================
cameraSoftReset
================
*/
void cameraSoftReset()
{
    float t[4];

    sceVu0CopyVector( t, plw.pw->dirc );
    cameraSoftResetParam( RAD2DEG( t[2] ), 0x5e8, 970.0f );
}

/*
================
cameraSoftResetParam
================
*/
void cameraSoftResetParam( short dz, short dx, float dist )
{
    float df;
    float dd;
    CAMERA *cp;

    if ( dist == -1.0f )
    {
        dist = 970.0f;
    }
    if ( dist < 280.0f )
    {
        dist = 280.0f;
    }
    if ( dist > 1950.0f )
    {
        dist = 1950.0f;
    }
    if ( camCtrlType != 0 )
    {
        dx = 0x5e8;
    }
    else
    {
        if ( dx < 0x7fff && dx > 0x1fff )
        {
            dx = 0x1fff;
        }
        dd = ( 1950.0f - dist ) / 1670.0f;
        df = 896.0f - 896.0f * dd;
        if ( (float)dx < df )
        {
            dx = (short)df;
        }
    }
    cp = &tcam;
    cp->rot[2] = DEG2RAD( dz );
    cp->rot[0] = DEG2RAD( dx );
    cp->deg[0] = dz;
    cp->deg[1] = dx;
    cp->dist = dist;
}

/*
================
ccTransPosW2CZW
================
*/
void ccTransPosW2CZW( float *np, float *bp, float dist )
{
    float tp[4];

    sceVu0SubVector( tp, bp, activeCamPtr->pos );
    sceVu0Normalize( tp, tp );
    sceVu0ScaleVector( tp, tp, dist );
    sceVu0AddVector( np, tp, activeCamPtr->pos );
    np[3] = 1.0f;
}


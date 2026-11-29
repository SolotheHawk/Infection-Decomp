// bosscam.cpp -- ccBossCam: the camera of the boss battles, which follows the
// player around a fixed view point with the right stick's rotation and zoom

#include "source/bosscam.h"
#include <math.h>
#include <stdlib.h>

#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/player.h"
#include "system/syspad.h"
#include "system/system.h"

/*
================
ccBossCam::CamMain
================
*/
#ifdef NON_MATCHING // 0045fbe0 CamMain__9ccBossCamFv OPEN: rot, Temprot, tempPos, TtempPos and Quakevector are cleared by inline "sqc2 $vf0" vector stores (no C spelling, AGENTS.md wall); the rest of the body is in place; diff class: register/schedule, size or frame differs (words 231/254, frame 224/272)
void ccBossCam::CamMain()
{
    float Qview[4];
    float Qpos[4];
    float ren;
    float Renp;
    float TempZrot;
    float TempXrot;
    float Mat[4][4];
    float n[4];
    float Temprot[4];
    float rot[4];
    float TtempPos[4];
    float tempPos[4];

    if ( lock != 1 )
    {
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        Temprot[0] = 0.0f;
        Temprot[1] = 0.0f;
        Temprot[2] = 0.0f;
        Temprot[3] = 1.0f;
        tempPos[0] = 0.0f;
        tempPos[1] = 0.0f;
        tempPos[2] = 0.0f;
        tempPos[3] = 1.0f;
        TtempPos[0] = 0.0f;
        TtempPos[1] = 0.0f;
        TtempPos[2] = 0.0f;
        TtempPos[3] = 1.0f;
        sceVu0UnitMatrix( Mat );
        sceVu0CopyVector( CamView, *PView );
        SetTransfer();
        GetPosViewDirc( n );
        sceVu0CopyVector( Temprot, n );
        sceVu0RotMatrixZ( Mat, Mat, ZrotCont );
        sceVu0ApplyMatrix( CamRot, Mat, CamRot );
        sceVu0UnitMatrix( Mat );
        memDircZ = RAD2DEG( Temprot[2] );
        deg = RAD2DEG( CamRot[2] );
        CamRot[2] = CamZRotDeg2Dad( memDircZ, deg );
        sceVu0RotMatrixZ( Mat, Mat, CamRot[2] );
        if ( ResetFlg == 0 || ResetFlg == 1 || ResetFlg == 2 || ResetFlg == 4 || ResetFlg == 3 )
        {
            Renp = 0.0f;
            ren = transfer[1] + MaxRenge - MoveTransfer[1];
            if ( ren >= 0.0f )
            {
                Renp = ren / MaxRenge;
            }
            if ( Renp <= 0.0f )
            {
                Renp = 0.0f;
            }
            if ( RenXrotFlg == 0 )
            {
                TempXrot = Xrot;
            }
            else
            {
                TempXrot = Xrot * ( BasisRot + Renp * LimitRot );
            }
            TempZrot = ZrotCont;
            sceVu0UnitMatrix( Mat );
            sceVu0RotMatrixZ( Mat, Mat, CamRot[2] );
            sceVu0RotMatrixZ( Mat, Mat, TempZrot );
            sceVu0ApplyMatrix( tempPos, Mat, MoveTransfer );
            sceVu0AddVector( CamPos, CamPos, tempPos );
            TtempPos[0] = 0.0f;
            TtempPos[1] = 0.0f;
            TtempPos[2] = 0.0f;
            TtempPos[3] = 1.0f;
            TtempPos[1] = -1000.0f;
            sceVu0UnitMatrix( Mat );
            sceVu0RotMatrixX( Mat, Mat, TempXrot );
            sceVu0RotMatrixZ( Mat, Mat, CamRot[2] );
            sceVu0RotMatrixZ( Mat, Mat, TempZrot );
            sceVu0ApplyMatrix( TtempPos, Mat, TtempPos );
        }
        else
        {
            TtempPos[1] = -1000.0f;
            sceVu0ApplyMatrix( tempPos, Mat, MoveTransfer );
            sceVu0AddVector( CamPos, CamPos, tempPos );
            sceVu0ApplyMatrix( TtempPos, Mat, TtempPos );
        }
        sceVu0AddVector( CamView, CamPos, TtempPos );
    }
    if ( QuakeFlg )
    {
        sceVu0AddVector( Qpos, CamPos, Quakevector );
        sceVu0AddVector( Qview, CamView, Quakevector );
        cameraSetPos( Qpos, 2 );
        cameraSetView( Qview, 2 );
    }
    else
    {
        cameraSetPos( CamPos, 2 );
        cameraSetView( CamView, 2 );
    }
    Quakevector[0] = 0.0f;
    Quakevector[1] = 0.0f;
    Quakevector[2] = 0.0f;
    Quakevector[3] = 1.0f;
    QuakeFlg = 0;
}
#endif

/*
================
ccBossCam::QuakeCam
================
*/
void ccBossCam::QuakeCam( float *vec )
{
    Quakevector[0] = ccRandF( vec[0] );
    Quakevector[1] = ccRandF( vec[1] );
    Quakevector[2] = ccRandF( vec[2] );
    QuakeFlg = 1;
}

/*
================
ccBossCam::SetRotXLimit
================
*/
void ccBossCam::SetRotXLimit( float rot )
{
    BasisRot = rot;
    LimitRot = 1.0f - rot;
}

/*
================
ccBossCam::GetPosViewDirc
================
*/
#ifdef NON_MATCHING // 00460010 GetPosViewDirc__9ccBossCamFPf OPEN: PosP, TPosP and Rot are cleared by inline "sqc2 $vf0" vector stores (no C spelling, AGENTS.md wall); the rest of the body is in place; diff class: register/schedule, size or frame differs (words 32/34, frame 96/80)
void ccBossCam::GetPosViewDirc( float *SetRot )
{
    float Rot[4];
    float TPosP[4];
    float PosP[4];

    PosP[0] = 0.0f;
    PosP[1] = 0.0f;
    PosP[2] = 0.0f;
    PosP[3] = 1.0f;
    TPosP[0] = 0.0f;
    TPosP[1] = 0.0f;
    TPosP[2] = 0.0f;
    TPosP[3] = 1.0f;
    Rot[0] = 0.0f;
    Rot[1] = 0.0f;
    Rot[2] = 0.0f;
    Rot[3] = 1.0f;
    sceVu0CopyVector( CamPos, tempChar->pos );
    Rot[2] = ccGetDirc( CamPos, *PView );
    sceVu0CopyVector( SetRot, Rot );
}
#endif

/*
================
ccBossCam::SetMode
================
*/
void ccBossCam::SetMode( int mode, float SetRenge, float *SetHi, ccChar *tmpchar )
{
    ResetFlg = mode;
    Range = SetRenge;
    if ( SetHi )
    {
        HiRange = SetHi[2];
    }
    switch ( mode )
    {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        ExLock |= 0x10;
        break;
    case 4:
        ExLock &= 1;
        break;
    case 5:
        ExLock |= 1;
        lock = 1;
        sceVu0CopyVector( TempCamView, CamView );
        sceVu0CopyVector( TempCamPos, CamPos );
        sceVu0CopyVector( TempCamRot, CamRot );
        break;
    case 6:
        ExLock &= 0x10;
        lock = 0;
        sceVu0CopyVector( CamView, TempCamView );
        sceVu0CopyVector( CamPos, TempCamPos );
        cameraSetPos( CamPos, 2 );
        cameraSetView( CamView, 2 );
        ResetFlg = 0;
        break;
    case 7:
        tempChar = tmpchar;
        break;
    case 8:
        ResetFlg = 0;
        tempChar = plw.pw;
        break;
    case 9:
        tempChar = tmpchar;
        break;
    case 10:
        ResetFlg = 0;
        tempChar = plw.pw;
        break;
    }
}

/*
================
ccBossCam::SetFreeCamPosView
================
*/
void ccBossCam::SetFreeCamPosView( float *pos, float *view )
{
    if ( ResetFlg == 5 )
    {
        sceVu0CopyVector( CamView, view );
        sceVu0CopyVector( CamPos, pos );
    }
}

/*
================
ccBossCam::Pad_Control
================
*/
void ccBossCam::Pad_Control()
{
    float pow;
    float DircR;
    char ExLockFlg;
    int PadMoveFlg;

    PadMoveFlg = -1;
    ExLockFlg = (char)( ExLock >> 4 | ExLock & 1 ) ^ 1;
    DircR = ccSys->pad[0].dircR;
    CameraType = checkCameraCtrlType();
    switch ( CameraType )
    {
    case 1:
    case 0:
        if ( ExLockFlg )
        {
            if ( ccSys->pad[0].powR > 1 )
            {
                if ( DircR > 2.3561945f )
                {
                    PadMoveFlg = 0;
                }
                else if ( DircR < -2.3561945f )
                {
                    PadMoveFlg = 0;
                }
                if ( DircR < 0.7853982f && DircR > -0.7853982f )
                {
                    PadMoveFlg = 1;
                }
                switch ( PadMoveFlg )
                {
                case 1:
                    MoveTransfer[1] += checkCameraDistModValue();
                    if ( transfer[1] + MaxRenge < MoveTransfer[1] )
                    {
                        MoveTransfer[1] = transfer[1] + MaxRenge;
                    }
                    break;
                case 0:
                    MoveTransfer[1] += checkCameraDistModValue();
                    if ( transfer[1] > MoveTransfer[1] )
                    {
                        MoveTransfer[1] = transfer[1];
                    }
                    break;
                }
            }
            if ( ccSys->pad[0].direct & 2 )
            {
                ResetFlg = 1;
            }
            else if ( ccSys->pad[0].direct & 1 )
            {
                ResetFlg = 2;
            }
            if ( ZrotControlFlg )
            {
                float powUD;

                pow = 0.015f;
                powUD = ccSys->pad[0].powR * sinf( ccSys->pad[0].dircR );
                if ( fabs( powUD ) > 1.0 )
                {
                    powUD *= 0.00023f;
                    if ( CameraType == 0 )
                    {
                        ZrotCont += powUD;
                    }
                    else
                    {
                        ZrotCont -= powUD;
                    }
                }
                else if ( ccSys->pad[0].direct & 4 )
                {
                    if ( ccSys->pad[0].pow[8] > 155 )
                    {
                        pow += 0.0008f * ( ccSys->pad[0].pow[8] - 155 );
                    }
                    else if ( ccSys->pad[0].pow[8] == 0 )
                    {
                        pow += 0.08f;
                    }
                    if ( CameraType == 0 )
                    {
                        ZrotCont += pow;
                    }
                    else
                    {
                        ZrotCont -= pow;
                    }
                }
                else if ( ccSys->pad[0].direct & 8 )
                {
                    if ( ccSys->pad[0].pow[9] > 155 )
                    {
                        pow += 0.0008f * ( ccSys->pad[0].pow[9] - 155 );
                    }
                    else if ( ccSys->pad[0].pow[9] == 0 )
                    {
                        pow += 0.08f;
                    }
                    if ( CameraType == 0 )
                    {
                        ZrotCont -= pow;
                    }
                    else
                    {
                        ZrotCont += pow;
                    }
                }
                if ( ZrotCont > 0.5f )
                {
                    ZrotCont = 0.5f;
                }
                if ( ZrotCont < -0.5f )
                {
                    ZrotCont = -0.5f;
                }
            }
        }
        break;
    case 3:
    case 2:
        if ( ExLockFlg )
        {
            if ( ccSys->pad[0].direct & 2 )
            {
                MoveTransfer[1] += checkCameraDistModValue();
                if ( transfer[1] + MaxRenge < MoveTransfer[1] )
                {
                    MoveTransfer[1] = transfer[1] + MaxRenge;
                }
            }
            if ( ccSys->pad[0].direct & 8 )
            {
                MoveTransfer[1] += checkCameraDistModValue();
                if ( transfer[1] > MoveTransfer[1] )
                {
                    MoveTransfer[1] = transfer[1];
                }
            }
            if ( ccSys->pad[0].direct & 4 )
            {
                ResetFlg = 1;
            }
            if ( ccSys->pad[0].direct & 1 )
            {
                ResetFlg = 2;
            }
            if ( ZrotControlFlg )
            {
                float powUD;

                powUD = ccSys->pad[0].powR * sinf( ccSys->pad[0].dircR );
                if ( fabs( powUD ) > 1.0 )
                {
                    powUD *= 0.00023f;
                    if ( CameraType == 2 )
                    {
                        ZrotCont += powUD;
                    }
                    else
                    {
                        ZrotCont -= powUD;
                    }
                }
                if ( ZrotCont > 0.5f )
                {
                    ZrotCont = 0.5f;
                }
                if ( ZrotCont < -0.5f )
                {
                    ZrotCont = -0.5f;
                }
            }
        }
        break;
    }
}

/*
================
ccBossCam::SetTransfer
================
*/
void ccBossCam::SetTransfer()
{
    int TempRan;
    float temp[4];
    int tr;
    float HiLen;
    float Len;

    switch ( ResetFlg )
    {
    case 0:
        Pad_Control();
        break;
    case 1:
        Len = MoveTransfer[1] - transfer[1];
        MoveTransfer[1] -= Len / 4.0f;
        if ( Len < 8.0f )
        {
            MoveTransfer[1] = transfer[1];
            ResetFlg = 0;
        }
        break;
    case 2:
        HiLen = transfer[1] + MaxRenge - MoveTransfer[1];
        MoveTransfer[1] += HiLen / 4.0f;
        if ( HiLen < 8.0f )
        {
            MoveTransfer[1] = transfer[1] + MaxRenge;
            ResetFlg = 0;
        }
        break;
    case 4:
    case 3:
        if ( ExFlg == 0 )
        {
            if ( ResetFlg == 3 )
            {
                sceVu0SubVector( temp, CamPos, CamView );
                TempRan = fabs( temp[1] );
                tr = fabs( TempRan - Range );
                if ( fabs( CamPos[1] ) < Range )
                {
                    Range = MoveTransfer[1] + tr;
                }
                else
                {
                    Range = MoveTransfer[1] - tr;
                }
                ExTransfer = MoveTransfer[1];
            }
            else
            {
                if ( ExTransfer )
                {
                    Range = ExTransfer;
                }
                ExTransfer = 0.0f;
            }
            ExFlg = 1;
        }
        else
        {
            if ( MoveTransfer[1] > Range )
            {
                Len = MoveTransfer[1] - Range;
                MoveTransfer[1] -= Len / 4.0f;
                if ( Len < 8.0f )
                {
                    MoveTransfer[1] = Range;
                    ResetFlg = 0;
                    ExFlg = 0;
                }
            }
            else
            {
                HiLen = Range - MoveTransfer[1];
                MoveTransfer[1] += HiLen / 4.0f;
                if ( HiLen < 8.0f )
                {
                    MoveTransfer[1] = Range;
                    ResetFlg = 0;
                    ExFlg = 0;
                }
            }
        }
        break;
    }
}

/*
================
ccBossCam::CheckMoveCamera
================
*/
#ifdef NON_MATCHING // 00460c80 CheckMoveCamera__9ccBossCamFv MATCH-PENDING: byte-exact only with a dead store to cou (the debug info records cou, so it had a use; without it the bytes match but the census loses cou); FLG = count & 0xffff narrows the load to lhu
int ccBossCam::CheckMoveCamera()
{
    short cou;
    int FLG;

    FLG = 0xffff;
    cou = count;
    FLG &= count;
    return FLG;
}
#endif

/*
================
ccBossCam::ccBossCam
================
*/
#ifdef NON_MATCHING // 00460ca0 __ct__9ccBossCamFPfPA4_f OPEN: tempPos, Quakevector, MoveTransfer and CamRot are cleared by inline "sqc2 $vf0" vector stores (no C spelling, AGENTS.md wall); the rest of the body is in place; retail also inlines GetPosViewDirc( RotZ ) (-inline auto), which the element-wise clears make too big to inline; diff class: inline/call set (calls differ: retail 12, compiled 10)
ccBossCam::ccBossCam( float *pos, float (*view)[4] )
{
    float Mat[4][4];
    float tempPos[4];

    tempPos[0] = 0.0f;
    tempPos[1] = 0.0f;
    tempPos[2] = 0.0f;
    tempPos[3] = 1.0f;
    sceVu0UnitMatrix( Mat );
    count = 0;
    lock = 0;
    ResetFlg = 0;
    Pushcount = 0;
    ExFlg = 0;
    ExLock = 0;
    Xrot = 0.0f;
    RemitRotMax = 1280;
    RemitRot = 1280;
    MaxRenge = 1000.0f;
    ExTransfer = 0.0f;
    QuakeFlg = 0;
    InitLock = 1;
    tempChar = plw.pw;
    RenXrotFlg = 1;
    ZrotCont = 0.0f;
    CameraType = 0;
    BasisRot = 0.0f;
    LimitRot = 1.0f;
    Quakevector[0] = 0.0f;
    Quakevector[1] = 0.0f;
    Quakevector[2] = 0.0f;
    Quakevector[3] = 1.0f;
    ZrotControlFlg = 0;
    PView = view;
    MoveTransfer[0] = 0.0f;
    MoveTransfer[1] = 0.0f;
    MoveTransfer[2] = 0.0f;
    MoveTransfer[3] = 1.0f;
    sceVu0CopyVector( transfer, pos );
    sceVu0CopyVector( MoveTransfer, transfer );
    changeCamera( 2 );
    activeCamPtr->type = 3;
    CamRot[0] = 0.0f;
    CamRot[1] = 0.0f;
    CamRot[2] = 0.0f;
    CamRot[3] = 1.0f;
    sceVu0CopyVector( CamPos, tempChar->pos );
    sceVu0RotMatrixZ( Mat, Mat, CamRot[2] );
    sceVu0ApplyMatrix( tempPos, Mat, transfer );
    sceVu0AddVector( CamPos, CamPos, tempPos );
    GetPosViewDirc( RotZ );
    switch ( checkCameraCtrlType() )
    {
    case 0:
    case 1:
        CameraType = 0;
        break;
    case 2:
    case 3:
        CameraType = 1;
        break;
    }
}
#endif

/*
================
ccBossCam::CamZRotDeg2Dad
================
*/
float ccBossCam::CamZRotDeg2Dad( short memDircZ, short deg )
{
    short Checkdv;
    short dv;
    float rot;

    dv = memDircZ - deg;
    Checkdv = abs( dv );
    if ( InitLock == 0 )
    {
        if ( Checkdv > RemitRotMax )
        {
            if ( dv > 0 )
            {
                dv = RemitRotMax;
            }
            else
            {
                dv = -RemitRotMax;
            }
            count++;
        }
    }
    if ( count > 20 )
    {
        dv = dv * 2;
    }
    if ( Checkdv < 128 && Checkdv > 112 )
    {
        if ( dv > 0 )
        {
            dv = 128;
        }
        else
        {
            dv = -128;
        }
        count = 2;
    }
    if ( Checkdv < 112 )
    {
        dv = 0;
        count = 0;
    }
    if ( InitLock == 0 && dv )
    {
        deg += dv >> 2;
    }
    else
    {
        deg = memDircZ;
        InitLock = 0;
    }
    if ( abs( memDircZ - deg ) <= 128 )
    {
        deg = memDircZ;
        count = 0;
        RemitRotMax = RemitRot;
    }
    rot = DEG2RAD( deg );
    return rot;
}

/*
================
ccBossCam::~ccBossCam
================
*/
ccBossCam::~ccBossCam()
{
    changeCamera( 1 );
}

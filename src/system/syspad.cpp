// syspad.cpp -- controller (ccPad): libpad port setup, mode negotiation, actuater control and the pad thread

#include "system/syspad.h"
#include "system/system.h"
#include "system/thread.h"
#include "sdk/libpad.h"
#include <math.h>

#define PAD_RETRY_MAX 20

unsigned char ccPad::actuaterSw = 1;

static float dircTbl[16] =
{
    4.0f, 3.1415927f, -1.5707964f, -2.3561945f,
    0.0f, 4.0f, -0.7853982f, 4.0f,
    1.5707964f, 2.3561945f, 4.0f, 4.0f,
    0.7853982f, 4.0f, 4.0f, 4.0f
};
static u_long128 dmaBuff0[16];
static u_long128 dmaBuff1[16];
static unsigned char padDeviceFlag;

/*
================
StickPow
================
*/
// the stick's deflection as a 0..255 power (invented name: retail inlines it into SetAnalogStick)
static inline int StickPow( int xx, int yy )
{
    int n;

    n = (int)( 255.0f * sqrtf( (float)( xx * xx + yy * yy ) ) / 80.0f );
    if ( n > 255 )
    {
        n = 255;
    }
    return n;
}

/*
================
SetAnalogStick
================
*/
static int SetAnalogStick( float *dirc, unsigned char *pow, int x, int y )
{
    float f;
    int yy;
    int xx;
    int n;      // invented name: assigned from an inline, it leaves no debug-info entry

    if ( x - 128 > 48 )
    {
        xx = x - 176;
    }
    else if ( x - 128 < -48 )
    {
        xx = x - 80;
    }
    else
    {
        xx = 0;
    }
    if ( y - 128 > 48 )
    {
        yy = y - 176;
    }
    else if ( y - 128 < -48 )
    {
        yy = y - 80;
    }
    else
    {
        yy = 0;
    }
    n = StickPow( xx, yy );
    if ( n != 0 )
    {
        if ( y - 128 != 0 )
        {
            f = atan2f( (float)-( x - 128 ), (float)( y - 128 ) );
            if ( f < -3.1415927f )
            {
                f = 6.2831855f + f;
            }
            *dirc = f;
        }
        else
        {
            *dirc = 0.0f;
        }
        *pow = n;
        return 0;
    }
    *dirc = 0.0f;
    *pow = 0;
    return 1;
}

/*
================
ccPad::Init
================
*/
void ccPad::Init( unsigned char _port, unsigned char _slot )
{
    int i;

    if ( _port )
    {
        dmaBuff = dmaBuff1;
    }
    else
    {
        dmaBuff = dmaBuff0;
    }
    direct = 0;
    repeat = 0;
    unpush = 0;
    push = 0;
    dircR = 0.0f;
    dircL = 0.0f;
    powR = 0;
    powL = 0;
    connect = 0;
    port = _port;
    slot = _slot;
    repeatCnt = 0;
    for ( i = 0; i < 12; i++ )
    {
        pow[0] = 0;   // retail clears only pow[0], twelve times
    }
    status = 0;
    id = 0;
    press = 0;
    actFlag = 0;
    actErr = 0;
    actCtrlNum = 0;
    actData[0] = 255;
    actData[1] = 255;
    actData[2] = 255;
    actData[3] = 255;
    actData[4] = 255;
    actData[5] = 255;
    for ( i = 0; i < 4; i++ )
    {
        actCtrl[i].time = 0;
        actCtrl[i].act0 = 0;
        actCtrl[i].act1 = 0;
        actCtrl[i].issue = 0;
    }
}

/*
================
ccPad::SetActuater
================
*/
void ccPad::SetActuater( int act0, int act1, int time )
{
    int num;
    int i;
    int j;

    if ( actuaterSw )
    {
        time = ( time * 3 + 25 ) / 50;
        if ( connect == PADCON_READY && actFlag != PADACT_IDLE )
        {
            num = actCtrlNum;
            for ( i = num; i > 0; i-- )
            {
                if ( actCtrl[i].time <= time )
                {
                    for ( j = i; j < num; j++ )
                    {
                        actCtrl[j] = actCtrl[j + 1];
                    }
                    num--;
                }
                else
                {
                    actCtrl[i].time = actCtrl[i].time - time;
                }
            }
            if ( num < 3 )
            {
                actCtrl[num].issue = 1;
                num++;
                actCtrl[num].time = time;
                actCtrl[num].act0 = act0;
                actCtrl[num].act1 = act1;
                actCtrl[num].issue = 1;
                actCtrlNum = num;
            }
        }
    }
}

/*
================
ccPad::Ctrl
================
*/
void ccPad::Ctrl()
{
    int stat;
    int nowid;

    nowid = id;
    switch ( connect )
    {
    case PADCON_IDENT:
        press = 0;
        if ( nowid == 4 )
        {
            goto modeInfo;
        }
        if ( nowid == 7 )
        {
            goto pressInfo;
        }
        if ( nowid == 5 )
        {
            goto ready;
        }
        break;
    modeInfo:
        connect = PADCON_MODE_INFO;
    case PADCON_MODE_INFO:
        if ( scePadInfoMode( port, slot, InfoModeIdTable, -1 ) == 0 )
        {
            goto actInfo;
        }
        connect = PADCON_MODE_SET;
        retry = 0;
    case PADCON_MODE_SET:
        stat = scePadSetMainMode( port, slot, 1, 3 );
        if ( stat == 1 )
        {
            connect = PADCON_MODE_WAIT;
            break;
        }
        if ( ++retry > PAD_RETRY_MAX )
        {
            goto actInfo;
        }
        break;
    case PADCON_MODE_WAIT:
        stat = scePadGetReqState( port, slot );
        if ( stat == 0 )
        {
            connect = PADCON_IDENT;
        }
        else if ( stat == 1 )
        {
            connect = PADCON_MODE_SET;
        }
        break;
    pressInfo:
        connect = PADCON_PRESS_INFO;
    case PADCON_PRESS_INFO:
        if ( scePadInfoPressMode( port, slot ) != 1 )
        {
            goto actInfo;
        }
        connect = PADCON_PRESS_ENTER;
        retry = 0;
    case PADCON_PRESS_ENTER:
        press = 1;
        if ( scePadEnterPressMode( port, slot ) == 1 )
        {
            connect = PADCON_PRESS_WAIT;
            break;
        }
        if ( ++retry > PAD_RETRY_MAX )
        {
            goto ready;
        }
        break;
    case PADCON_PRESS_WAIT:
        stat = scePadGetReqState( port, slot );
        if ( stat == 0 )
        {
            goto actInfo;
        }
        if ( stat == 1 )
        {
            connect = PADCON_PRESS_ENTER;
        }
        break;
    actInfo:
        actFlag = 0;
        retry = 0;
        connect = PADCON_ACT_INFO;
    case PADCON_ACT_INFO:
        if ( status != scePadStateStable )
        {
            if ( ++retry > PAD_RETRY_MAX )
            {
                goto ready;
            }
        }
        else
        {
            if ( scePadInfoAct( port, slot, -1, 0 ) != 2 )
            {
                goto ready;
            }
            if ( scePadInfoAct( port, slot, 0, InfoActFunc ) != 1 )
            {
                goto ready;
            }
            if ( scePadInfoAct( port, slot, 1, InfoActFunc ) != 1 )
            {
                goto ready;
            }
            if ( scePadInfoAct( port, slot, 0, InfoActSub1 ) != 2 )
            {
                goto ready;
            }
            if ( scePadInfoAct( port, slot, 1, InfoActSub1 ) != 1 )
            {
                goto ready;
            }
            if ( scePadInfoAct( port, slot, 0, InfoActSub2 ) != 0 )
            {
                goto ready;
            }
            if ( scePadInfoAct( port, slot, 1, InfoActSub2 ) != 1 )
            {
                goto ready;
            }
        }
        connect = PADCON_ACT_ALIGN;
        retry = 0;
    case PADCON_ACT_ALIGN:
        actData[0] = 0;
        actData[1] = 1;
        if ( scePadSetActAlign( port, slot, actData ) == 1 )
        {
            connect = PADCON_ACT_WAIT;
            break;
        }
        if ( ++retry > PAD_RETRY_MAX )
        {
            goto ready;
        }
        break;
    case PADCON_ACT_WAIT:
        stat = scePadGetReqState( port, slot );
        if ( stat == 0 )
        {
            actFlag = PADACT_CHECK;
            actCtrlNum = 0;
            actCtrl[0].issue = 1;
            goto ready;
        }
        if ( stat == 1 )
        {
            connect = PADCON_ACT_ALIGN;
        }
        break;
    ready:
        connect = PADCON_READY;
    case PADCON_READY:
        switch ( actFlag )
        {
        case PADACT_CHECK:
            if ( actCtrlNum == 0 )
            {
                if ( actCtrl[0].issue )
                {
                    actCtrl[0].issue = 0;
                    actData[0] = 0;
                    actData[1] = 0;
                    actFlag = PADACT_SEND;
                }
            }
            else if ( actCtrl[actCtrlNum].time >= 6 && actCtrl[actCtrlNum].issue )
            {
                actCtrl[actCtrlNum].issue = 0;
                actData[0] = actCtrl[actCtrlNum].act0;
                actData[1] = actCtrl[actCtrlNum].act1;
                actFlag = PADACT_SEND_ACTIVE;
            }
            break;
        case PADACT_SEND:
            if ( scePadSetActDirect( port, slot, actData ) == 1 )
            {
                actFlag = PADACT_WAIT;
            }
            break;
        case PADACT_SEND_ACTIVE:
            if ( scePadSetActDirect( port, slot, actData ) == 1 )
            {
                actFlag = PADACT_WAIT;
            }
            else
            {
                actFlag = PADACT_SEND;
                actErr++;
            }
            break;
        case PADACT_WAIT:
            stat = scePadGetReqState( port, slot );
            if ( stat == 0 )
            {
                actFlag = PADACT_CHECK;
            }
            else if ( stat == 1 )
            {
                actFlag = PADACT_CHECK;
                actErr++;
            }
            break;
        }
        break;
    }
}

/*
================
ccPad::Read
================
*/
void ccPad::Read()
{
    unsigned int p0;
    int pf;
    int nowid;

    if ( connect != PADCON_NONE && connect != PADCON_CLOSED )
    {
        p0 = 0;
        pf = 0;
        status = scePadGetState( port, slot );
        switch ( status )
        {
        case scePadStateDiscon:
            connect = PADCON_FOUND;
            id = 0;
            break;
        case scePadStateStable:
        case scePadStateFindCTP1:
            if ( scePadRead( port, slot, data ) )
            {
                nowid = data[1] >> 4;
                if ( connect == PADCON_FOUND || ( nowid != id && nowid == 7 ) )
                {
                    connect = PADCON_IDENT;
                    id = nowid;
                }
                else if ( connect == PADCON_READY && press == 1 && data[1] == 0x73 )
                {
                    connect = PADCON_IDENT;
                    id = nowid;
                }
                else if ( connect == PADCON_READY )
                {
                    p0 = ( ( data[2] << 8 ) | data[3] ) ^ 0xffff;
                    if ( data[1] == 0x79 )
                    {
                        pf = 1;
                        for ( int i = 0; i < 12; i++ )
                        {
                            pow[i] = data[i + 8];
                        }
                    }
                    if ( nowid == 5 || nowid == 7 )
                    {
                        if ( SetAnalogStick( &dircL, &powL, data[6], data[7] ) )
                        {
                            if ( dircTbl[( p0 >> 12 ) & 0xf] == 4.0f )
                            {
                                dircL = 0.0f;
                                powL = 0;
                            }
                            else
                            {
                                dircL = dircTbl[( p0 >> 12 ) & 0xf];
                                powL = 255;
                            }
                        }
                        else if ( ( p0 & 0xf000 ) == 0 )
                        {
                            if ( dircL > 2.7488937f )
                            {
                                p0 |= 0x1000;
                            }
                            else if ( dircL > 1.9634955f )
                            {
                                p0 |= 0x9000;
                            }
                            else if ( dircL > 1.1780972f )
                            {
                                p0 |= 0x8000;
                            }
                            else if ( dircL > 0.3926991f )
                            {
                                p0 |= 0xc000;
                            }
                            else if ( dircL > -0.3926991f )
                            {
                                p0 |= 0x4000;
                            }
                            else if ( dircL > -1.1780972f )
                            {
                                p0 |= 0x6000;
                            }
                            else if ( dircL > -1.9634955f )
                            {
                                p0 |= 0x2000;
                            }
                            else if ( dircL > -2.7488937f )
                            {
                                p0 |= 0x2000;
                            }
                            else
                            {
                                p0 |= 0x1000;
                            }
                        }
                        SetAnalogStick( &dircR, &powR, data[4], data[5] );
                    }
                    else
                    {
                        if ( dircTbl[( p0 >> 12 ) & 0xf] == 4.0f )
                        {
                            dircL = 0.0f;
                            powL = 0;
                        }
                        else
                        {
                            dircL = dircTbl[( p0 >> 12 ) & 0xf];
                            powL = 255;
                        }
                        dircR = 0.0f;
                        powR = 0;
                    }
                }
            }
            break;
        }
        if ( pf == 0 )
        {
            for ( int i = 0; i < 12; i++ )
            {
                pow[i] = 0;
            }
        }
        push = ~direct & p0;
        unpush = direct & ~p0;
        if ( p0 != 0 && p0 == direct )
        {
            if ( repeatCnt < 15 )
            {
                repeatCnt++;
                repeat = 0;
            }
            else
            {
                repeat = p0;
            }
        }
        else
        {
            repeat = p0;
            repeatCnt = 0;
        }
        direct = p0;
    }
}

/*
================
ccPadThread
================
*/
void ccPadThread( ccTscb *tscb )
{
    ccPad *pad0;                             // named so in the retail debug info
    ccPad *pad1;                             // named so in the retail debug info

    tscb->name = "PAD";
    tscb->mask |= 3;
    pad0 = &ccSys->pad[0];                   // ccSystem::pad: named so in the retail debug info
    pad1 = &ccSys->pad[1];                   // ccSystem::pad: retail debug info
    while ( scePadInit( 0 ) != 1 )
    {
        tscb->Breath( 1 );
    }
    scePadSetWarningLevel( 0 );
    while ( pad0->PortOpen() != 1 )
    {
        tscb->Breath( 1 );
    }
    while ( pad1->PortOpen() != 1 )
    {
        tscb->Breath( 1 );
    }
    padDeviceFlag = 1;
    while ( padDeviceFlag != 2 )
    {
        pad0->Ctrl();
        pad1->Ctrl();
        tscb->Breath( 1 );
    }
    while ( pad0->PortClose() != 1 )
    {
        tscb->Breath( 1 );
    }
    while ( pad1->PortClose() != 1 )
    {
        tscb->Breath( 1 );
    }
    while ( scePadEnd() != 1 )
    {
        tscb->Breath( 1 );
    }
    padDeviceFlag = 3;
}

// syspad.cpp -- controller (ccPad): libpad port setup, mode negotiation, actuater control and the pad thread

#include "system/syspad.h"
#include "system/system.h"
#include "system/thread.h"
#include "sdk/libpad.h"
#include <math.h>

// ccPad::connect states (invented names; the values are retail's)
enum
{
    PADCON_NONE = 0x00,
    PADCON_FOUND = 0x01,
    PADCON_IDENT = 0x02,
    PADCON_MODE_INFO = 0x10,
    PADCON_MODE_SET = 0x11,
    PADCON_MODE_WAIT = 0x12,
    PADCON_PRESS_INFO = 0x20,
    PADCON_PRESS_ENTER = 0x21,
    PADCON_PRESS_WAIT = 0x22,
    PADCON_ACT_INFO = 0x30,
    PADCON_ACT_ALIGN = 0x31,
    PADCON_ACT_WAIT = 0x32,
    PADCON_READY = 0x40,
    PADCON_CLOSED = 0x50
};

// ccPad::actFlag states (invented names)
enum
{
    PADACT_IDLE = 0,
    PADACT_CHECK = 1,
    PADACT_SEND = 2,
    PADACT_SEND_ACTIVE = 3,
    PADACT_WAIT = 4
};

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
SetAnalogStick
================
*/
static int SetAnalogStick( float *dirc, unsigned char *pow, int x, int y )
{
    float f;
    int yy;
    int xx;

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
    {
        int n = (int)( 255.0f * sqrtf( (float)( xx * xx + yy * yy ) ) / 80.0f );
        if ( n > 255 )
        {
            n = 255;
        }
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
        pow[0] = 0;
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

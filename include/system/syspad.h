// syspad.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSPAD_H
#define SYSPAD_H

#include "sdk/sce.h"
#include "sdk/libpad.h"

class ccTscb;

struct ccPadActCtrl
{   // size 0x4
    unsigned short time;                         // 0x00
    unsigned char issue : 1;                     // 0x02
    unsigned char act0 : 1;                      // 0x02
    unsigned char act1;                          // 0x03
};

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

class ccPad
{   // size 0x74
public:
    void Ctrl();
    void Init( unsigned char _port, unsigned char _slot );
    void Read();
    void SetActuater( int act0, int act1, int time );
    // PortOpen and PortClose are always inlined (invented names)
    int PortOpen()
    {
        int r;

        r = scePadPortOpen( port, slot, dmaBuff );
        if ( r == 1 )
        {
            connect = PADCON_FOUND;
        }
        return r;
    }
    int PortClose()
    {
        int r;

        r = scePadPortClose( port, slot );
        if ( r == 1 )
        {
            connect = PADCON_CLOSED;
        }
        return r;
    }
    static unsigned char actuaterSw;

    u_long128 *dmaBuff;                          // 0x00
    int status;                                  // 0x04
    unsigned char data[32];                      // 0x08
    unsigned char actData[6];                    // 0x28
    unsigned char actFlag;                       // 0x2e
    unsigned char actCtrlNum;                    // 0x2f
    ccPadActCtrl actCtrl[4];                     // 0x30
    unsigned char actErr;                        // 0x40
    unsigned char press;                         // 0x41
    unsigned char id;                            // 0x42
    unsigned char connect;                       // 0x43
    unsigned char repeatCnt;                     // 0x44
    signed char retry;                           // 0x45
    unsigned char port;                          // 0x46
    unsigned char slot;                          // 0x47
    unsigned char powL;                          // 0x48
    unsigned char powR;                          // 0x49
    float dircL;                                 // 0x4c
    float dircR;                                 // 0x50
    unsigned char pow[12];                       // 0x54
    unsigned int directSave;                     // 0x60
    unsigned int direct;                         // 0x64
    unsigned int push;                           // 0x68
    unsigned int unpush;                         // 0x6c
    unsigned int repeat;                         // 0x70
};
void ccPadThread( ccTscb *tscb );

#endif // SYSPAD_H

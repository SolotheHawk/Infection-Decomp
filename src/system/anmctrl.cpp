// anmctrl.cpp -- animation controllers: Color, Float, FVec3 and Rot readers (size, init, set, load)

#include "system/anmctrl.h"
#include "system/libccs.h"
#include "system/sysmem.h"

// Controller kinds in an animation chunk (invented names; the retail code only compares against 1 and 2).
enum
{
    ANMCTRL_NONE = 0,
    ANMCTRL_FIX = 1,
    ANMCTRL_LINER = 2
};

/*
================
ccAnmCtrlColor_GetSize
================
*/
unsigned int ccAnmCtrlColor_GetSize( unsigned int flag )
{
    unsigned int size;

    switch ( flag )
    {
    case ANMCTRL_FIX:
        size = sizeof( ccAnmCtrlColorFixWork );
        break;
    case ANMCTRL_LINER:
        size = sizeof( ccAnmCtrlColorLinerWork );
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

/*
================
ccAnmCtrlColor_Init
================
*/
void ccAnmCtrlColor_Init( char * &work, void *ctrl, unsigned int flag )
{
    switch ( flag )
    {
    case ANMCTRL_FIX:
        ( (ccAnmCtrlColorFixWork *)work )->val = ( (ccAnmCtrlColorFix *)ctrl )->val;
        work += sizeof( ccAnmCtrlColorFixWork );
        break;
    case ANMCTRL_LINER:
    {
        ccAnmCtrlColorLiner *liner = (ccAnmCtrlColorLiner *)ctrl;
        ccAnmCtrlColorLinerWork *w = (ccAnmCtrlColorLinerWork *)work;

        w->val = liner->keyTbl[0].val;
        w->key = &liner->keyTbl[1];
        w->fcnt = 0;
        work += sizeof( ccAnmCtrlColorLinerWork );
        break;
    }
    }
}

/*
================
ccAnmCtrlColor_Set
================
*/
void ccAnmCtrlColor_Set( float *val, char * &work, unsigned int time, unsigned int flag )
{
    switch ( flag )
    {
    case ANMCTRL_NONE:
        break;
    case ANMCTRL_FIX:
    {
        ccAnmCtrlColorFixWork *w = (ccAnmCtrlColorFixWork *)work;

        float rate = 1.0f;

        ccSetColor( val, w->val, rate );
        work += sizeof( ccAnmCtrlColorFixWork );
        break;
    }
    case ANMCTRL_LINER:
    {
        ccAnmCtrlColorLinerWork *w = (ccAnmCtrlColorLinerWork *)work;
        ccAnmCtrlColorLinerKey *key = w->key;

        time += w->fcnt;
        while ( time > key->time )
        {
            w->val = key->val;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        ccSetBlendColor( val, w->val, key->val, (float)time / (float)key->time );
        work += sizeof( ccAnmCtrlColorLinerWork );
        break;
    }
    default:
        break;
    }
}

/*
================
ccAnmCtrlColor_SetCtrl
================
*/
void *ccAnmCtrlColor_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax )
{
    unsigned int tf;
    unsigned int val;
    unsigned int time;
    void *fix;
    unsigned int dt;
    unsigned int i;
    ccAnmCtrlColorLinerKey *key;
    unsigned int num;
    ccAnmCtrlColorLiner *liner;
    unsigned int keyNum;

    switch ( flag & 7 )
    {
    case ANMCTRL_FIX:
        fix = dataPtr;
        val = readPtr->ReadU32();
        *( (unsigned int *&)dataPtr )++ = val;
        return fix;
    case ANMCTRL_LINER:
        keyNum = readPtr->ReadU32();
        time = readPtr->ReadU32() << 8;
        val = readPtr->ReadU32();
        tf = time ? 1 : 0;
        num = keyNum + tf;
        liner = (ccAnmCtrlColorLiner *)ccMalloc( sizeof( ccAnmCtrlColorLiner ) + ( num + 1 ) * sizeof( ccAnmCtrlColorLinerKey ) );
        key = liner->keyTbl;
        key->time = 0;
        key->val = val;
        key++;
        if ( tf )
        {
            key->time = time;
            key->val = val;
            key++;
        }
        for ( i = 1; i < keyNum; i++ )
        {
            dt = ( readPtr->ReadU32() << 8 ) - time;
            key->time = dt;
            time += dt;
            key->val = val = readPtr->ReadU32();
            key++;
        }
        liner->keyNum = num + ( ( time < ( frameMax << 8 ) ) ? 1 : 0 );
        key->time = ( frameMax << 8 ) - time;
        key->val = val;
        return liner;
    }
    return 0;
}

/*
================
ccAnmCtrlFloat_GetSize
================
*/
unsigned int ccAnmCtrlFloat_GetSize( unsigned int flag )
{
    unsigned int size;

    switch ( flag )
    {
    case ANMCTRL_FIX:
        size = sizeof( ccAnmCtrlFloatFixWork );
        break;
    case ANMCTRL_LINER:
        size = sizeof( ccAnmCtrlFloatLinerWork );
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

/*
================
ccAnmCtrlFloat_Init
================
*/
void ccAnmCtrlFloat_Init( char * &work, void *ctrl, unsigned int flag )
{
    switch ( flag )
    {
    case ANMCTRL_FIX:
        ( (ccAnmCtrlFloatFixWork *)work )->val = ( (ccAnmCtrlFloatFix *)ctrl )->val;
        work += sizeof( ccAnmCtrlFloatFixWork );
        break;
    case ANMCTRL_LINER:
    {
        ccAnmCtrlFloatLiner *liner = (ccAnmCtrlFloatLiner *)ctrl;
        ccAnmCtrlFloatLinerWork *w = (ccAnmCtrlFloatLinerWork *)work;

        w->val = liner->keyTbl[0].val;
        w->key = &liner->keyTbl[1];
        w->fcnt = 0;
        work += sizeof( ccAnmCtrlFloatLinerWork );
        break;
    }
    }
}

/*
================
ccAnmCtrlFloat_Set
================
*/
void ccAnmCtrlFloat_Set( float &val, char * &work, unsigned int time, unsigned int flag, float defval )
{
    switch ( flag )
    {
    case ANMCTRL_NONE:
        val = defval;
        break;
    case ANMCTRL_FIX:
    {
        ccAnmCtrlFloatFixWork *w = (ccAnmCtrlFloatFixWork *)work;

        val = w->val;
        work += sizeof( ccAnmCtrlFloatFixWork );
        break;
    }
    case ANMCTRL_LINER:
    {
        ccAnmCtrlFloatLinerKey *key;
        ccAnmCtrlFloatLinerWork *w;
        float rate;

        w = (ccAnmCtrlFloatLinerWork *)work;
        key = w->key;
        time += w->fcnt;
        while ( time > key->time )
        {
            w->val += key->val;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        rate = (float)time / (float)key->time;
        val = w->val + key->val * rate;
        work += sizeof( ccAnmCtrlFloatLinerWork );
        break;
    }
    default:
        break;
    }
}

/*
================
ccAnmCtrlFloat_SetCtrl
================
*/
void *ccAnmCtrlFloat_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax )
{
    unsigned int num;
    unsigned int tf;
    float val;
    void *fix;
    ccAnmCtrlFloatLiner *liner;
    unsigned int time;
    unsigned int i;
    ccAnmCtrlFloatLinerKey *key;
    unsigned int keyNum;

    switch ( flag & 7 )
    {
    case ANMCTRL_FIX:
        fix = dataPtr;
        val = readPtr->ReadFloat();
        *( (float *&)dataPtr )++ = val;
        return fix;
    case ANMCTRL_LINER:
        keyNum = readPtr->ReadU32();
        time = readPtr->ReadU32() << 8;
        val = readPtr->ReadFloat();
        tf = time ? 1 : 0;
        num = keyNum + tf;
        liner = (ccAnmCtrlFloatLiner *)ccMalloc( sizeof( ccAnmCtrlFloatLiner ) + ( num + 1 ) * sizeof( ccAnmCtrlFloatLinerKey ) );
        key = liner->keyTbl;
        key->time = 0;
        key->val = val;
        key++;
        if ( tf )
        {
            key->time = time;
            key->val = 0.0f;
            key++;
        }
        for ( i = 1; i < keyNum; i++ )
        {
            unsigned int dt = ( readPtr->ReadU32() << 8 ) - time;

            key->time = dt;
            time += dt;
            key->val = readPtr->ReadFloat() - val;
            val += key->val;
            key++;
        }
        liner->keyNum = num + ( ( time < ( frameMax << 8 ) ) ? 1 : 0 );
        key->time = ( frameMax << 8 ) - time;
        key->val = 0.0f;
        return liner;
    }
    return 0;
}

/*
================
ccAnmCtrlFVec3_GetSize
================
*/
#ifdef NON_MATCHING // 001467f0 ccAnmCtrlFVec3_GetSize__FUi
unsigned int ccAnmCtrlFVec3_GetSize( unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlFVec3_Init
================
*/
#ifdef NON_MATCHING // 00146820 ccAnmCtrlFVec3_Init__FRPcPvUi
void ccAnmCtrlFVec3_Init( char * &work, void *ctrl, unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlFVec3_Set
================
*/
#ifdef NON_MATCHING // 00146890 ccAnmCtrlFVec3_Set__FPfRPcUiUi
void ccAnmCtrlFVec3_Set( float *vec, char * &work, unsigned int time, unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlFVec3_Set
================
*/
#ifdef NON_MATCHING // 00146a20 ccAnmCtrlFVec3_Set__FPA4_fRPcUiUi
void ccAnmCtrlFVec3_Set( float (*m1)[4], char * &work, unsigned int time, unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlFVec3_SetCtrl
================
*/
#ifdef NON_MATCHING // 00146be0 ccAnmCtrlFVec3_SetCtrl__FP14ccStreamReaderRPUcUiUi
void *ccAnmCtrlFVec3_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax )
{
    ccAnmCtrlFVec3LinerKey *key;             // s0
    unsigned int tf;                         // s4
    unsigned int time;                       // s6
    ccAnmCtrlFVec3Liner *liner;              // s5
    void *fix;                               // s1
    unsigned int i;                          // s4
    // TODO
}
#endif

/*
================
ccAnmCtrlRot_GetSize
================
*/
#ifdef NON_MATCHING // 00146e00 ccAnmCtrlRot_GetSize__FUi
unsigned int ccAnmCtrlRot_GetSize( unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlRot_Init
================
*/
#ifdef NON_MATCHING // 00146e30 ccAnmCtrlRot_Init__FRPcPvUi
void ccAnmCtrlRot_Init( char * &work, void *ctrl, unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlRot_Set
================
*/
#ifdef NON_MATCHING // 00146f30 ccAnmCtrlRot_Set__FPA4_fRPcUiUi
void ccAnmCtrlRot_Set( float (*m0)[4], char * &work, unsigned int time, unsigned int flag )
{
    // TODO
}
#endif

/*
================
ccAnmCtrlRot_SetCtrl
================
*/
#ifdef NON_MATCHING // 001470c0 ccAnmCtrlRot_SetCtrl__FP14ccStreamReaderRPUcUiUi
void *ccAnmCtrlRot_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax )
{
    float a[4];                              // sp+384
    float md[4][4];                          // sp+320
    float m1[4][4];                          // sp+256
    float m0[4][4];                          // sp+192
    float rot[4];                            // sp+176
    ccAnmCtrlRotLiner *liner;                // s5
    unsigned int tf;                         // s4
    unsigned int t1;                         // s3
    unsigned int t0;                         // s2
    void *fix;                               // s2
    unsigned int keyNum;                     // s2
    unsigned int i;                          // v0
    // TODO
}
#endif


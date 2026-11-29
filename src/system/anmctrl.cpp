// anmctrl.cpp -- animation controllers: Color, Float, FVec3 and Rot readers (size, init, set, load)

#include "system/anmctrl.h"
#include "system/libccs.h"
#include "system/sysmem.h"
#include "sdk/libvu0.h"
#include "system/sysaxis.h"
#include "source/calc.h"

// Controller kinds in an animation chunk (invented names; the retail code only compares against 1 and 2).
enum
{
    ANMCTRL_NONE = 0,
    ANMCTRL_FIX = 1,
    ANMCTRL_LINER = 2
};

// Work area of a linear rotation controller (invented: retail records no such type, only the 0x50 size
// ccAnmCtrlRot_GetSize reports). The accumulated rotation, the elapsed frames and the current key.
struct ccAnmCtrlRotLinerWork
{
    sceVu0FMATRIX mat;                           // 0x00
    unsigned int fcnt;                           // 0x40
    ccAnmCtrlRotLinerKey *key;                   // 0x44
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
unsigned int ccAnmCtrlFVec3_GetSize( unsigned int flag )
{
    unsigned int size;

    switch ( flag )
    {
    case ANMCTRL_FIX:
        size = sizeof( ccAnmCtrlFVec3FixWork );
        break;
    case ANMCTRL_LINER:
        size = sizeof( ccAnmCtrlFVec3LinerWork );
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

/*
================
ccAnmCtrlFVec3_Init
================
*/
void ccAnmCtrlFVec3_Init( char * &work, void *ctrl, unsigned int flag )
{
    switch ( flag )
    {
    case ANMCTRL_FIX:
        ( (ccAnmCtrlFVec3FixWork *)work )->fix = (ccAnmCtrlFVec3Fix *)ctrl;
        work += sizeof( ccAnmCtrlFVec3FixWork );
        break;
    case ANMCTRL_LINER:
    {
        ccAnmCtrlFVec3Liner *liner = (ccAnmCtrlFVec3Liner *)ctrl;
        ccAnmCtrlFVec3LinerWork *w = (ccAnmCtrlFVec3LinerWork *)work;

        w->x = liner->keyTbl[0].x;
        w->y = liner->keyTbl[0].y;
        w->z = liner->keyTbl[0].z;
        w->key = &liner->keyTbl[1];
        w->fcnt = 0;
        work += sizeof( ccAnmCtrlFVec3LinerWork );
        break;
    }
    }
}

/*
================
ccAnmCtrlFVec3_Set
================
*/
void ccAnmCtrlFVec3_Set( float *vec, char * &work, unsigned int time, unsigned int flag )
{
    switch ( flag )
    {
    case ANMCTRL_NONE:
        vec[0] = vec[1] = vec[2] = 0.0f;
        break;
    case ANMCTRL_FIX:
    {
        ccAnmCtrlFVec3Fix *fix = ( (ccAnmCtrlFVec3FixWork *)work )->fix;

        vec[0] = fix->x;
        vec[1] = fix->y;
        vec[2] = fix->z;
        work += sizeof( ccAnmCtrlFVec3FixWork );
        break;
    }
    case ANMCTRL_LINER:
    {
        ccAnmCtrlFVec3LinerKey *key;
        ccAnmCtrlFVec3LinerWork *w;
        float rate;

        w = (ccAnmCtrlFVec3LinerWork *)work;
        key = w->key;
        time += w->fcnt;
        while ( time > key->time )
        {
            w->x += key->x;
            w->y += key->y;
            w->z += key->z;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        rate = (float)time / (float)key->time;
        vec[0] = w->x + key->x * rate;
        vec[1] = w->y + key->y * rate;
        vec[2] = w->z + key->z * rate;
        work += sizeof( ccAnmCtrlFVec3LinerWork );
        break;
    }
    default:
        break;
    }
}

/*
================
ccAnmCtrlFVec3_Set
================
*/
void ccAnmCtrlFVec3_Set( float (*m1)[4], char * &work, unsigned int time, unsigned int flag )
{
    sceVu0UnitMatrix( m1 );
    switch ( flag )
    {
    case ANMCTRL_NONE:
        break;
    case ANMCTRL_FIX:
    {
        ccAnmCtrlFVec3Fix *fix = ( (ccAnmCtrlFVec3FixWork *)work )->fix;

        m1[0][0] = fix->x;
        m1[1][1] = fix->y;
        m1[2][2] = fix->z;
        work += sizeof( ccAnmCtrlFVec3FixWork );
        break;
    }
    case ANMCTRL_LINER:
    {
        ccAnmCtrlFVec3LinerKey *key;
        ccAnmCtrlFVec3LinerWork *w;
        float rate;

        w = (ccAnmCtrlFVec3LinerWork *)work;
        key = w->key;
        time += w->fcnt;
        while ( time > key->time )
        {
            w->x += key->x;
            w->y += key->y;
            w->z += key->z;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        rate = (float)time / (float)key->time;
        m1[0][0] = w->x + key->x * rate;
        m1[1][1] = w->y + key->y * rate;
        m1[2][2] = w->z + key->z * rate;
        work += sizeof( ccAnmCtrlFVec3LinerWork );
        break;
    }
    default:
        break;
    }
}

/*
================
ccAnmCtrlFVec3_SetCtrl
================
*/
void *ccAnmCtrlFVec3_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax )
{
    unsigned int i;
    ccAnmCtrlFVec3Liner *liner;
    unsigned int num;
    unsigned int time;
    float x;
    float y;
    unsigned int tf;
    void *fix;
    ccAnmCtrlFVec3LinerKey *key;
    unsigned int keyNum;
    float z;

    switch ( flag & 7 )
    {
    case ANMCTRL_FIX:
        fix = dataPtr;
        *( (float *&)dataPtr )++ = readPtr->ReadFloat();
        *( (float *&)dataPtr )++ = readPtr->ReadFloat();
        *( (float *&)dataPtr )++ = readPtr->ReadFloat();
        return fix;
    case ANMCTRL_LINER:
        keyNum = readPtr->ReadU32();
        time = readPtr->ReadU32() << 8;
        x = readPtr->ReadFloat();
        y = readPtr->ReadFloat();
        z = readPtr->ReadFloat();
        tf = time ? 1 : 0;
        num = keyNum + tf;
        liner = (ccAnmCtrlFVec3Liner *)ccMalloc( sizeof( ccAnmCtrlFVec3Liner ) + ( num + 1 ) * sizeof( ccAnmCtrlFVec3LinerKey ) );
        key = liner->keyTbl;
        key->time = 0;
        key->x = x;
        key->y = y;
        key->z = z;
        key++;
        if ( tf )
        {
            key->time = time;
            key->x = key->y = key->z = 0.0f;
            key++;
        }
        for ( i = 1; i < keyNum; i++ )
        {
            unsigned int dt = ( readPtr->ReadU32() << 8 ) - time;

            key->time = dt;
            time += dt;
            key->x = readPtr->ReadFloat() - x;
            x += key->x;
            key->y = readPtr->ReadFloat() - y;
            y += key->y;
            key->z = readPtr->ReadFloat() - z;
            z += key->z;
            key++;
        }
        liner->keyNum = num + ( ( time < ( frameMax << 8 ) ) ? 1 : 0 );
        key->time = ( frameMax << 8 ) - time;
        key->x = key->y = key->z = 0.0f;
        return liner;
    }
    return 0;
}

/*
================
ccAnmCtrlRot_GetSize
================
*/
unsigned int ccAnmCtrlRot_GetSize( unsigned int flag )
{
    unsigned int size;

    switch ( flag )
    {
    case ANMCTRL_FIX:
        size = sizeof( ccAnmCtrlRotFixWork );
        break;
    case ANMCTRL_LINER:
        size = sizeof( ccAnmCtrlRotLinerWork );
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

/*
================
ccAnmCtrlRot_Init
================
*/
void ccAnmCtrlRot_Init( char * &work, void *ctrl, unsigned int flag )
{
    switch ( flag )
    {
    case ANMCTRL_FIX:
    {
        ccAnmCtrlRotFix *fix = (ccAnmCtrlRotFix *)ctrl;
        ccAnmCtrlRotFixWork *w = (ccAnmCtrlRotFixWork *)work;
        sceVu0FVECTOR rot;

        rot[0] = PI * fix->vec[0] / 180.0f;
        rot[1] = PI * fix->vec[1] / 180.0f;
        rot[2] = PI * fix->vec[2] / 180.0f;
        rot[3] = 1.0f;
        sceVu0UnitMatrix( w->mat );
        sceVu0RotMatrix( w->mat, w->mat, rot );
        work += sizeof( ccAnmCtrlRotFixWork );
        break;
    }
    case ANMCTRL_LINER:
    {
        ccAnmCtrlRotLinerWork *w = (ccAnmCtrlRotLinerWork *)work;

        sceVu0CopyMatrix( w->mat, ( (ccAnmCtrlRotLiner *)ctrl )->mat );
        w->key = ( (ccAnmCtrlRotLiner *)ctrl )->keyTbl;
        w->fcnt = 0;
        work += sizeof( ccAnmCtrlRotLinerWork );
        break;
    }
    }
}

/*
================
ccAnmCtrlRot_Set
================
*/
void ccAnmCtrlRot_Set( float (*m0)[4], char * &work, unsigned int time, unsigned int flag )
{
    sceVu0UnitMatrix( m0 );
    switch ( flag )
    {
    case ANMCTRL_FIX:
    {
        ccAnmCtrlRotFixWork *w = (ccAnmCtrlRotFixWork *)work;

        sceVu0CopyMatrix( m0, w->mat );
        work += sizeof( ccAnmCtrlRotFixWork );
        break;
    }
    case ANMCTRL_LINER:
    {
        ccAnmCtrlRotLinerKey *key;
        ccAnmCtrlRotLinerWork *w;
        float rate;
        sceVu0FVECTOR axis;

        w = (ccAnmCtrlRotLinerWork *)work;
        key = w->key;
        time += w->fcnt;
        while ( time > key->time )
        {
            a2m( m0, key->axis );
            sceVu0MulMatrix( w->mat, m0, w->mat );
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        rate = (float)time / (float)key->time;
        axis[0] = key->axis[0];
        axis[1] = key->axis[1];
        axis[2] = key->axis[2];
        axis[3] = key->axis[3] * rate;
        a2m( m0, axis );
        sceVu0MulMatrix( m0, m0, w->mat );
        work += sizeof( ccAnmCtrlRotLinerWork );
        break;
    }
    }
}

/*
================
ccAnmCtrlRot_SetCtrl
================
*/
#ifdef NON_MATCHING // 001470c0 ccAnmCtrlRot_SetCtrl__FP14ccStreamReaderRPUcUiUi OPEN: each of the six angle conversions (deg*32768/180 -> short -> *PI/32768) keeps its short in its own stack slot (sh/lh 404..414(sp), 416-byte frame) at constant offsets; a short array here is promoted to registers (384-byte frame), a loop spills it through a pointer; same wall as calc.cpp RAD2DEG/DEG2RAD
void *ccAnmCtrlRot_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax )
{
    short deg[3];
    float a[4];
    sceVu0FMATRIX md;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m0;
    sceVu0FVECTOR rot;
    ccAnmCtrlRotLiner *liner;
    unsigned int tf;
    unsigned int t1;
    unsigned int t0;
    void *fix;
    unsigned int keyNum;
    unsigned int i;
    unsigned int num;

    switch ( flag & 7 )
    {
    case ANMCTRL_FIX:
        fix = dataPtr;
        *( (float *&)dataPtr )++ = readPtr->ReadFloat();
        *( (float *&)dataPtr )++ = readPtr->ReadFloat();
        *( (float *&)dataPtr )++ = readPtr->ReadFloat();
        return fix;
    case ANMCTRL_LINER:
        keyNum = readPtr->ReadU32() - 1;
        t1 = readPtr->ReadU32() << 8;
        tf = t1 ? 1 : 0;
        num = keyNum + tf;
        liner = (ccAnmCtrlRotLiner *)ccMalloc( sizeof( ccAnmCtrlRotLiner ) + ( num + 1 ) * sizeof( ccAnmCtrlRotLinerKey ) );
        if ( tf )
        {
            liner->keyTbl[0].time = t1;
            liner->keyTbl[0].axis[0] = 0.0f;
            liner->keyTbl[0].axis[1] = 0.0f;
            liner->keyTbl[0].axis[2] = 0.0f;
            liner->keyTbl[0].axis[3] = 0.0f;
        }
        deg[0] = (short)( readPtr->ReadFloat() * ( 32768.0f / 180.0f ) );
        rot[0] = deg[0] * ( PI / 32768.0f );
        deg[1] = (short)( readPtr->ReadFloat() * ( 32768.0f / 180.0f ) );
        rot[1] = deg[1] * ( PI / 32768.0f );
        deg[2] = (short)( readPtr->ReadFloat() * ( 32768.0f / 180.0f ) );
        rot[2] = deg[2] * ( PI / 32768.0f );
        rot[3] = 0.0f;
        sceVu0UnitMatrix( m0 );
        sceVu0RotMatrix( m0, m0, rot );
        sceVu0CopyMatrix( liner->mat, m0 );
        liner->keyNum = keyNum;
        for ( i = tf; i < num; i++ )
        {
            t0 = t1;
            t1 = readPtr->ReadU32() << 8;
            deg[0] = (short)( readPtr->ReadFloat() * ( 32768.0f / 180.0f ) );
            rot[0] = deg[0] * ( PI / 32768.0f );
            deg[1] = (short)( readPtr->ReadFloat() * ( 32768.0f / 180.0f ) );
            rot[1] = deg[1] * ( PI / 32768.0f );
            deg[2] = (short)( readPtr->ReadFloat() * ( 32768.0f / 180.0f ) );
            rot[2] = deg[2] * ( PI / 32768.0f );
            sceVu0UnitMatrix( m1 );
            sceVu0RotMatrix( m1, m1, rot );
            sceVu0TransposeMatrix( md, m0 );
            sceVu0MulMatrix( md, m1, md );
            m2a( a, md );
            liner->keyTbl[i].time = t1 - t0;
            liner->keyTbl[i].axis[0] = a[0];
            liner->keyTbl[i].axis[1] = a[1];
            liner->keyTbl[i].axis[2] = a[2];
            liner->keyTbl[i].axis[3] = a[3];
            sceVu0CopyMatrix( m0, m1 );
        }
        if ( t1 < ( frameMax << 8 ) )
        {
            liner->keyNum++;
            liner->keyTbl[i].time = ( frameMax << 8 ) - t1;
            liner->keyTbl[i].axis[0] = a[0];
            liner->keyTbl[i].axis[1] = a[1];
            liner->keyTbl[i].axis[2] = a[2];
            liner->keyTbl[i].axis[3] = a[3];
        }
        return liner;
    }
    return 0;
}
#endif


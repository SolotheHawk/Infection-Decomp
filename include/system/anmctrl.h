// anmctrl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef ANMCTRL_H
#define ANMCTRL_H

class ccStreamReader;
unsigned int ccAnmCtrlFVec3_GetSize( unsigned int flag );
void ccAnmCtrlRot_Init( char * &work, void *ctrl, unsigned int flag );
void *ccAnmCtrlFloat_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax );
void *ccAnmCtrlColor_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax );
unsigned int ccAnmCtrlRot_GetSize( unsigned int flag );
void ccAnmCtrlColor_Set( float *val, char * &work, unsigned int time, unsigned int flag );
void ccAnmCtrlFloat_Set( float &val, char * &work, unsigned int time, unsigned int flag, float defval );
void *ccAnmCtrlFVec3_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax );
void ccAnmCtrlColor_Init( char * &work, void *ctrl, unsigned int flag );
void ccAnmCtrlFloat_Init( char * &work, void *ctrl, unsigned int flag );
void ccAnmCtrlRot_Set( float (*m0)[4], char * &work, unsigned int time, unsigned int flag );
void ccAnmCtrlFVec3_Init( char * &work, void *ctrl, unsigned int flag );
void *ccAnmCtrlRot_SetCtrl( ccStreamReader *readPtr, unsigned char * &dataPtr, unsigned int flag, unsigned int frameMax );
unsigned int ccAnmCtrlColor_GetSize( unsigned int flag );
void ccAnmCtrlFVec3_Set( float (*m1)[4], char * &work, unsigned int time, unsigned int flag );
unsigned int ccAnmCtrlFloat_GetSize( unsigned int flag );
void ccAnmCtrlFVec3_Set( float *vec, char * &work, unsigned int time, unsigned int flag );

#endif // ANMCTRL_H

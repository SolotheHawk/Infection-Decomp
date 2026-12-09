// calc.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef CALC_H
#define CALC_H

float ccGetDirc0( float *pos0, float *pos1 );
float ccGetDist( float *pos0, float *pos1 );
float ccRandF( float sc );
float ccRandF();
float ccGetCameraTransparency( float *pos, float lw, float lh, float farDist, float farTrans );
short ccGetDircChg( short nd, short td, int param );
float ccGetCameraTransparency( float *pos, float lw, float lh, float farDist, float farTrans, int &near );
float ccGetDirc( float *pos0, float *pos1 );
void ccSetDist( float *ndp, float td, float param );
float ccGetDist3D( float *pos0, float *pos1 );
void ccSetDirc( float *ndp, float td, int param );
void ccSetRad( float *ndp, float td, float param );
short ccRandS();
float ccRandF( float sc, float abs );
float ccGetDircPL( float *pos );
void ccSetRadDisperse( float *nrp, float dsp );
int ccCheckCameraDeg( float *pos, short pdeg );
int ccRand();
short RAD2DEG( float r );
void ccInitRand();
float ccGetDircChgF( float nd, float td, int param );
float DEG2RAD( short d );

#define PI  3.14159265f
// invented name: pi as a typed constant. Retail loads it ahead of the angle it
// is added to, where the macro's literal comes after
static const float fPI = 3.14159265f;

#endif // CALC_H

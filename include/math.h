// math.h -- the C library's math functions the game uses (no library headers are available)

#ifndef MATH_H
#define MATH_H

#ifdef __cplusplus
extern "C" {
#endif

double atan2( double y, double x );
float atan2f( float y, float x );
float sqrtf( float x );
float modff( float x, float *iptr );
float fmodf( float x, float y );
double fmod( double x, double y );
double fabs( double x );
float sinf( float x );
float cosf( float x );
float tanf( float x );
float acosf( float x );
float asinf( float x );
double sqrt( double x );
double sin( double x );
double cos( double x );

#ifdef __cplusplus
}
#endif

#endif // MATH_H

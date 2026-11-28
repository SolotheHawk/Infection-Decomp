// sysaxis.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSAXIS_H
#define SYSAXIS_H

int EigenVector( float *t, float *v0, float (*m)[4] );
void EigenVec2Mat( float (*smat)[4], float *ev, float *t );
void a2m( float (*m)[4], float *a );
void m2a( float *a, float (*m)[4] );

#endif // SYSAXIS_H

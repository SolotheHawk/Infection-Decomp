// sysaxis.cpp -- TODO: one-line purpose

#include "system/sysaxis.h"

/*
================
EigenVector
================
*/
#ifdef NON_MATCHING // 00105be0 EigenVector__FPfPfPA4_f
int EigenVector( float *t, float *v0, float (*m)[4] )
{
    float maxf;                              // $f20
    float f;                                 // sp+208
    int maxcol;                              // s2
    int j;                                   // s1
    int i;                                   // s0
    float nv[4];                             // sp+192
    float v1[4];                             // sp+176
    float me[4][4];                          // sp+112
    // TODO
}
#endif

/*
================
EigenVec2Mat
================
*/
#ifdef NON_MATCHING // 00105e00 EigenVec2Mat__FPA4_fPfPf
void EigenVec2Mat( float (*smat)[4], float *ev, float *t )
{
    float mv2[4];                            // sp+96
    float mv1[4];                            // sp+80
    float mv0[4];                            // sp+64
    // TODO
}
#endif

/*
================
m2a
================
*/
#ifdef NON_MATCHING // 00105ec0 m2a__FPfPA4_f
void m2a( float *a, float (*m)[4] )
{
    float vt[4];                             // sp+304
    float xrot[4][4];                        // sp+240
    float ieig[4][4];                        // sp+176
    float eig[4][4];                         // sp+112
    float r1[4][4];                          // sp+48
    // TODO
}
#endif

/*
================
a2m
================
*/
#ifdef NON_MATCHING // 00105f80 a2m__FPA4_fPf
void a2m( float (*m)[4], float *a )
{
    float c;                                 // sp+176
    int j;                                   // t1
    int i;                                   // s1
    float s[4];                              // sp+160
    float xyz[3][4];                         // sp+112
    // TODO
}
#endif


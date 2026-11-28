// sysaxis.cpp -- rotation axis and angle: matrix to axis-angle (m2a) and back (a2m)

#include "system/sysaxis.h"
#include "sdk/sce.h"


/*
================
EigenVector
================
*/
// parked: needs sceVu0CopyMatrix/OuterProduct/Normalize and fabs declared in sdk/sce.h.
// Open even then: register residue only (the constant 3 and the index temporaries get
// t0/a3/a2 in retail, a2/a1/a0 here); same calls, same CFG
#ifdef NON_MATCHING // 00105be0 EigenVector__FPfPfPA4_f
int EigenVector( float *t, float *v0, float (*m)[4] )
{
    float me[4][4];
    float v1[4];
    float nv[4];
    int i;
    int j;
    int maxcol;
    float f;
    float maxf;

    sceVu0CopyMatrix( me, m );
    me[0][0] -= 1.0f;
    me[1][1] -= 1.0f;
    me[2][2] -= 1.0f;
    maxf = -1.0f;
    for ( i = 0; i < 3; i++ )
    {
        for ( j = 0; j < 3; j++ )
        {
            f = fabs( me[( i + 1 ) % 3][( j + 1 ) % 3] * me[( i + 2 ) % 3][( j + 2 ) % 3]
                - me[( i + 1 ) % 3][( j + 2 ) % 3] * me[( i + 2 ) % 3][( j + 1 ) % 3] );
            if ( f > maxf )
            {
                maxf = f;
                maxcol = i;
            }
        }
    }
    for ( j = 0; j < 3; j++ )
    {
        v0[j] = me[( maxcol + 1 ) % 3][j];
        v1[j] = me[( maxcol + 2 ) % 3][j];
    }
    v0[3] = v1[3] = 1.0f;
    sceVu0OuterProduct( nv, v0, v1 );
    sceVu0Normalize( t, nv );
    if ( maxf < 1.0e-11f )
    {
        return -1;
    }
    return 1;
}
#endif

/*
================
EigenVec2Mat
================
*/
// parked: byte-exact once sdk/sce.h declares sceVu0UnitMatrix, sceVu0Normalize and
// sceVu0OuterProduct
#ifdef NON_MATCHING // 00105e00 EigenVec2Mat__FPA4_fPfPf
void EigenVec2Mat( float (*smat)[4], float *ev, float *t )
{
    float mv0[4];
    float mv1[4];
    float mv2[4];

    sceVu0UnitMatrix( smat );
    sceVu0Normalize( mv0, ev );
    sceVu0Normalize( mv1, t );
    sceVu0OuterProduct( mv2, mv0, mv1 );
    sceVu0Normalize( mv2, mv2 );
    smat[0][0] = mv0[0];
    smat[1][0] = mv0[1];
    smat[2][0] = mv0[2];
    smat[0][1] = mv1[0];
    smat[1][1] = mv1[1];
    smat[2][1] = mv1[2];
    smat[0][2] = mv2[0];
    smat[1][2] = mv2[1];
    smat[2][2] = mv2[2];
}
#endif

/*
================
m2a
================
*/
// parked: byte-exact once sdk/sce.h declares sceVu0TransposeMatrix, sceVu0MulMatrix and atan2
#ifdef NON_MATCHING // 00105ec0 m2a__FPfPA4_f
void m2a( float *a, float (*m)[4] )
{
    float r1[4][4];
    float eig[4][4];
    float ieig[4][4];
    float xrot[4][4];
    float vt[4];

    if ( EigenVector( a, vt, m ) < 0 )
    {
        a[0] = 0.0f;
        a[1] = 0.0f;
        a[2] = 0.0f;
        a[3] = 0.0f;
        return;
    }
    EigenVec2Mat( eig, a, vt );
    sceVu0TransposeMatrix( ieig, eig );
    sceVu0MulMatrix( r1, m, ieig );
    sceVu0MulMatrix( xrot, eig, r1 );
    a[3] = atan2( xrot[1][2], xrot[1][1] );
}
#endif

/*
================
a2m
================
*/
// parked: byte-exact once sdk/sce.h declares sceVu0UnitMatrix, sceVu0ScaleVector, sinf and cosf
#ifdef NON_MATCHING // 00105f80 a2m__FPA4_fPf
void a2m( float (*m)[4], float *a )
{
    float c;
    int j;
    int i;
    float xyz[3][4];
    float s[4];

    sceVu0UnitMatrix( m );
    sceVu0ScaleVector( s, a, sinf( a[3] ) );
    c = cosf( a[3] );
    for ( i = 0; i < 3; i++ )
    {
        sceVu0ScaleVector( xyz[i], a, a[i] );
    }
    for ( i = 0; i < 3; i++ )
    {
        for ( j = 0; j < 3; j++ )
        {
            if ( i == j )
            {
                m[i][j] = c;
            }
            else if ( ( i - j + 3 ) % 3 == 1 )
            {
                m[i][j] = -s[3 - ( i + j )];
            }
            else
            {
                m[i][j] = s[3 - ( i + j )];
            }
        }
    }
    c = 1.0f - c;
    for ( i = 0; i < 3; i++ )
    {
        sceVu0ScaleVector( xyz[i], xyz[i], c );
    }
    for ( i = 0; i < 3; i++ )
    {
        for ( j = 0; j < 3; j++ )
        {
            m[i][j] += xyz[i][j];
        }
    }
}
#endif


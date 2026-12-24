// libvu0.h -- the VU0 vector and matrix library
// SCE SDK declarations, reconstructed from retail's debug info and call sites (no SDK headers are available);
// valid C, so the C unit mwUtils_PS2.c can include it

#ifndef LIBVU0_H
#define LIBVU0_H

// the VU vector and matrix types, 16-byte aligned; the debug info records them as plain arrays,
// the retail layouts show the alignment
typedef int   sceVu0IVECTOR[4] __attribute__( ( aligned( 16 ) ) );
typedef float sceVu0FVECTOR[4] __attribute__( ( aligned( 16 ) ) );
typedef float sceVu0FMATRIX[4][4] __attribute__( ( aligned( 16 ) ) );
typedef int   sceVu0IMATRIX[4][4] __attribute__( ( aligned( 16 ) ) );

#ifdef __cplusplus
extern "C" {
#endif

void sceVu0UnitMatrix( sceVu0FMATRIX m );
void sceVu0CopyVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );
void sceVu0CopyMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1 );
void sceVu0ApplyMatrix( sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1 );
void sceVu0TransposeMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1 );
void sceVu0MulMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2 );
void sceVu0Normalize( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );
void sceVu0OuterProduct( sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2 );
void sceVu0ScaleVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t );
void sceVu0DivVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1, float q );
void sceVu0ScaleVectorXYZ( sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t );
void sceVu0AddVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2 );
float sceVu0InnerProduct( sceVu0FVECTOR v0, sceVu0FVECTOR v1 );
void sceVu0SubVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2 );
void sceVu0MulVector( sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2 );
void sceVu0ITOF0Vector( sceVu0FVECTOR v0, sceVu0IVECTOR v1 );
void sceVu0TransMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv );
void sceVu0InversMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1 );
void sceVu0RotMatrix( sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot );
void sceVu0RotMatrixX( sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx );
void sceVu0RotMatrixY( sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry );
void sceVu0RotMatrixZ( sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz );
void sceVu0CameraMatrix( sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd );
void sceVu0RotTransPers( sceVu0IVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1, int mode );
void sceVu0FTOI0Vector( sceVu0IVECTOR v0, sceVu0FVECTOR v1 );
void sceVu0FTOI4Vector( sceVu0IVECTOR v0, sceVu0FVECTOR v1 );
void sceVu0ITOF4Vector( sceVu0FVECTOR v0, sceVu0IVECTOR v1 );
void sceVu0NormalLightMatrix( sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2 );
void sceVu0LightColorMatrix( sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2,
                             sceVu0FVECTOR a );

#ifdef __cplusplus
}
#endif

#endif // LIBVU0_H

// hit.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef HIT_H
#define HIT_H

void initHitCheck(void);
float ccLandHitCheck(float *pos, unsigned int mask);
float ccLandHitCheck2(float *pos, float offsetZ, unsigned int mask);

#endif // HIT_H

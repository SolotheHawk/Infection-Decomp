// water.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef WATER_H
#define WATER_H

class ccObj;
int waterUVModifi2( ccObj *obj, float *camPos, float clp );
void waterUVModifi( ccObj *obj );

#endif // WATER_H

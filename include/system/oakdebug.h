// oakdebug.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef OAKDEBUG_H
#define OAKDEBUG_H

void vLineSysInit(int );
void vLineSend(void);

#endif // OAKDEBUG_H

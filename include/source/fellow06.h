// fellow06.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW06_H
#define FELLOW06_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow06 : public ccFellow
{   // size 0x250
public:
    ccFellow06( int listNum );

};
void ccThFellow06Delete( void * );
ccSpcChar *ccFellow06Start( int listNum, int cmd );
void ccThFellow06( void *data );

#endif // FELLOW06_H

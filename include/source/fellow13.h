// fellow13.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW13_H
#define FELLOW13_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow13 : public ccFellow
{   // size 0x250
public:
    ccFellow13( int listNum );

};
void ccThFellow13Delete( void * );
ccSpcChar *ccFellow13Start( int listNum, int cmd );
void ccThFellow13( void *data );

#endif // FELLOW13_H

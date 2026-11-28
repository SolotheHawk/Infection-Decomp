// fellow15.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW15_H
#define FELLOW15_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow15 : public ccFellow
{   // size 0x250
public:
    ccFellow15( int listNum );

};
ccSpcChar *ccFellow15Start( int listNum, int cmd );
void ccThFellow15Delete( void * );
void ccThFellow15( void *data );

#endif // FELLOW15_H

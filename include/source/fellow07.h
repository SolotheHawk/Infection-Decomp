// fellow07.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW07_H
#define FELLOW07_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow07 : public ccFellow
{   // size 0x250
public:
    ccFellow07( int listNum );

};
void ccThFellow07Delete( void * );
ccSpcChar *ccFellow07Start( int listNum, int cmd );
void ccThFellow07( void *data );

#endif // FELLOW07_H

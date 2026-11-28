// fellow10.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW10_H
#define FELLOW10_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow10 : public ccFellow
{   // size 0x250
public:
    ccFellow10( int listNum );

};
void ccThFellow10Delete( void * );
ccSpcChar *ccFellow10Start( int listNum, int cmd );
void ccThFellow10( void *data );

#endif // FELLOW10_H

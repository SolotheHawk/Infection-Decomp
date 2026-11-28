// fellow17.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW17_H
#define FELLOW17_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow17 : public ccFellow
{   // size 0x250
public:
    ccFellow17( int listNum );

};
void ccThFellow17Delete( void * );
ccSpcChar *ccFellow17Start( int listNum, int cmd );
void ccThFellow17( void *data );

#endif // FELLOW17_H

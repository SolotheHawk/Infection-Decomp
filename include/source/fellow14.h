// fellow14.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW14_H
#define FELLOW14_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow14 : public ccFellow
{   // size 0x250
public:
    ccFellow14( int listNum );

};
ccSpcChar *ccFellow14Start( int listNum, int cmd );
void ccThFellow14Delete( void * );
void ccThFellow14( void *data );

#endif // FELLOW14_H

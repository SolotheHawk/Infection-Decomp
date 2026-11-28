// fellow12.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW12_H
#define FELLOW12_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow12 : public ccFellow
{   // size 0x250
public:
    ccFellow12( int listNum );

};
void ccThFellow12Delete( void * );
ccSpcChar *ccFellow12Start( int listNum, int cmd );
void ccThFellow12( void *data );

#endif // FELLOW12_H

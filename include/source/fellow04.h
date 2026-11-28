// fellow04.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW04_H
#define FELLOW04_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow04 : public ccFellow
{   // size 0x250
public:
    ccFellow04( int listNum );

};
ccSpcChar *ccFellow04Start( int listNum, int cmd );
void ccThFellow04Delete( void * );
void ccThFellow04( void *data );

#endif // FELLOW04_H

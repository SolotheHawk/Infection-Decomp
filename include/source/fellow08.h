// fellow08.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW08_H
#define FELLOW08_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow08 : public ccFellow
{   // size 0x250
public:
    ccFellow08( int listNum );

};
void ccThFellow08Delete( void * );
void ccThFellow08( void *data );
ccSpcChar *ccFellow08Start( int listNum, int cmd );

#endif // FELLOW08_H

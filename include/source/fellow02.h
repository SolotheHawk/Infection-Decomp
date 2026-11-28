// fellow02.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW02_H
#define FELLOW02_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow02 : public ccFellow
{   // size 0x250
public:
    ccFellow02( int listNum );

};
void ccThFellow02Delete( void * );
ccSpcChar *ccFellow02Start( int listNum, int cmd );
void ccThFellow02( void *data );

#endif // FELLOW02_H

// fellow05.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW05_H
#define FELLOW05_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow05 : public ccFellow
{   // size 0x250
public:
    ccFellow05( int listNum );

};
ccSpcChar *ccFellow05Start( int listNum, int cmd );
void ccThFellow05Delete( void * );
void ccThFellow05( void *data );

#endif // FELLOW05_H

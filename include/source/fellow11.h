// fellow11.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW11_H
#define FELLOW11_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow11 : public ccFellow
{   // size 0x250
public:
    ccFellow11( int listNum );

};
void ccThFellow11Delete( void * );
ccSpcChar *ccFellow11Start( int listNum, int cmd );
void ccThFellow11( void *data );

#endif // FELLOW11_H

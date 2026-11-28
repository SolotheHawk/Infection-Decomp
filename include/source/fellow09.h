// fellow09.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW09_H
#define FELLOW09_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow09 : public ccFellow
{   // size 0x250
public:
    ccFellow09( int listNum );

};
void ccThFellow09Delete( void * );
void ccThFellow09( void *data );
ccSpcChar *ccFellow09Start( int listNum, int cmd );

#endif // FELLOW09_H

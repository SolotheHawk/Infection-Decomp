// fellow01.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW01_H
#define FELLOW01_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow01 : public ccFellow
{   // size 0x250
public:
    ccFellow01( int listNum );

};
void ccThFellow01Delete( void * );
ccSpcChar *ccFellow01Start( int listNum, int cmd );
void ccThFellow01( void *data );

#endif // FELLOW01_H

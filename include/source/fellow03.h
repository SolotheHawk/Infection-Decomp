// fellow03.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW03_H
#define FELLOW03_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow03 : public ccFellow
{   // size 0x250
public:
    ccFellow03( int listNum );

};
void ccThFellow03Delete( void * );
ccSpcChar *ccFellow03Start( int listNum, int cmd );
void ccThFellow03( void *data );

#endif // FELLOW03_H

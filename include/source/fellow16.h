// fellow16.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW16_H
#define FELLOW16_H

#include "source/fellow.h"

class ccSpcChar;

class ccFellow16 : public ccFellow
{   // size 0x250
public:
    ccFellow16( int listNum );

};
ccSpcChar *ccFellow16Start( int listNum, int cmd );
void ccThFellow16Delete( void * );
void ccThFellow16( void *data );

#endif // FELLOW16_H

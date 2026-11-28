// useitem.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef USEITEM_H
#define USEITEM_H

class ccChar;
void ccUseItemRequest( ccChar *cp, ccChar *tp, int itemID, int pn );
int ccCheckSkillUseful( int sid );
int ccCheckItemUseful( int ca, int id );

#endif // USEITEM_H

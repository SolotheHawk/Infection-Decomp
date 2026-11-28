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

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char *epitaphStr00[2];
extern char *epitaphStr00p[2];
extern char *epitaphStr01[1];
extern char *epitaphStr01p[1];
extern char *epitaphStr03[2];
extern char *epitaphStr03p[2];
extern char *epitaphStrM3[2];
extern char *epitaphStr02[3];
extern char *epitaphStr02p[3];
extern char *epitaphStr04[3];
extern char *epitaphStr04p[3];
extern char *epitaphStr10[3];
extern char *epitaphStr10p[3];
extern char *epitaphStr11[4];
extern char *epitaphStr11p[4];
extern char *epitaphStrM0[3];
extern char *epitaphStrM1[3];
extern char *epitaphStrM2[3];

#endif // USEITEM_H

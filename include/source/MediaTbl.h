// MediaTbl.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef MEDIATBL_H
#define MEDIATBL_H


struct StrData
{   // size 0xc
    char *name;                                  // 0x00
    char *comment;                               // 0x04
    int StrNum;                                  // 0x08
};

extern StrData Stream[];

#endif // MEDIATBL_H

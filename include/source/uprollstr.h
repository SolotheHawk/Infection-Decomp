// uprollstr.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef UPROLLSTR_H
#define UPROLLSTR_H

#include "source/gamectrl.h"

class ccList2;
class ccDamUprStr;
class ccChar;

class ccList2
{   // size 0x8
public:
    ccList2() { before = this; next = this; }
    ~ccList2() { next->before = before; before->next = next; }

    ccList2 *before;                             // 0x00
    ccList2 *next;                               // 0x04
};

class ccUprollStr
{   // size 0x2cc
public:
    ccUprollStr();
    void Draw();
    void Ctrl();
    // invented name: the string's place (CtrlAll stores both halves on one line, the second computed first)
    void SetPos( int px, int py ) { x = px; y = py; }
    void AddStr( char const *str, int fontColor, int fontType, float _sx, float _sy );

    ccUprollStrLine line[16];                    // 0x00
    short lineNum;                               // 0x2c0
    short lineTop;                               // 0x2c2
    short x;                                     // 0x2c4
    short y;                                     // 0x2c6
    unsigned char dispSw;                        // 0x2c8
};

class ccDamUprStr
{   // size 0x2d8
public:
    // the constructor links the new entry in at the front of root (retail inlines it into AddStr)
    ccDamUprStr()
    {
        list.next = root.next;
        list.before = &root;
        root.next->before = &list;
        root.next = &list;
        ch = 0;
    }
    // invented name: the entry of a character, 0 without one (retail inlines the search into AddStr)
    static ccDamUprStr *Find( ccChar *ch )
    {
        ccDamUprStr *damupr;

        for ( damupr = (ccDamUprStr *)root.next; &damupr->list != &root; damupr = (ccDamUprStr *)damupr->list.next )
        {
            if ( damupr->ch == ch )
            {
                return damupr;
            }
        }
        return 0;
    }
    static void ResetAll();
    static void CtrlAll();
    static ccDamUprStr *AddStr( char const *str, int col, int ftype, ccChar *ch, float sx, float sy );
    static void DrawAll();
    static ccList2 root;

    ccList2 list;                                // 0x00
    ccChar *ch;                                  // 0x08
    ccUprollStr uproll;                          // 0x0c
};
int ccConditionIconNum( ccChar *cmnd );

#endif // UPROLLSTR_H

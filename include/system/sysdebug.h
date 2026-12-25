// sysdebug.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSDEBUG_H
#define SYSDEBUG_H

class ccSysMenuItem;
struct ccChunkIndex;

class ccSysMenuItem
{   // size 0x18
public:
    static unsigned int resetEvent;

    // the items have no out-of-line constructors: InitCCSys expands them in ccSystem's
    ccSysMenuItem() { Init(); }
    // invented name: an item at no place, with no event and no name of its own
    void Init()
    {
        x = 0;
        y = 0;
        event = 0;
        status = 0;
        next = 0;
        name = "----";
    }

    ccSysMenuItem *next;                         // 0x00
    char *name;                                  // 0x04
    short x;                                     // 0x08
    short y;                                     // 0x0a
    unsigned int event;                          // 0x0c
    short status;                                // 0x10

    virtual int MenuFunc();
};

class ccSysMenuItemSel : public ccSysMenuItem
{   // size 0x24
public:
    ccSysMenuItemSel()
    {
        Init();
        sw = 0;
        swnum = 0;
        swmes = 0;
        func = 0;
    }
    virtual int MenuFunc();

    char * *swmes;                               // 0x18
    unsigned char swnum;                         // 0x1c
    unsigned char sw;                            // 0x1d
    void *func;                                  // 0x20
};

class ccSysMenuItemPush : public ccSysMenuItem
{   // size 0x1c
public:
    ccSysMenuItemPush() { Init(); }
    virtual int MenuFunc();

    void *func;                                  // 0x18
};

class ccSysMenu : public ccSysMenuItem
{   // size 0x24
public:
    ccSysMenu() { Init(); }
    // invented name: an item with no items under it
    void Init()
    {
        ccSysMenuItem::Init();
        root = 0;
        activeItem = 0;
        itemMax = 0;
    }
    virtual int MenuFunc();

    // invented name: both MenuFuncs expand it (sysdebug.cpp)
    int ItemsFunc( short ix, short iy, unsigned int mask );

    ccSysMenuItem *root;                         // 0x18
    int activeItem;                              // 0x1c
    int itemMax;                                 // 0x20
};

class ccSysMenuItemOnOff : public ccSysMenuItem
{   // size 0x1c
public:
    ccSysMenuItemOnOff()
    {
        Init();
        sw = 0;
    }
    virtual int MenuFunc();

    unsigned char sw;                            // 0x18
};

class ccSysSubMenu : public ccSysMenu
{   // size 0x28
public:
    ccSysSubMenu()
    {
        Init();
        flag = 0;
    }
    virtual int MenuFunc();

    unsigned char flag;                          // 0x24
};
void ccPrtChunkName( ccChunkIndex * );

#endif // SYSDEBUG_H

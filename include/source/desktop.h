// desktop.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef DESKTOP_H
#define DESKTOP_H

struct ccFileList;

struct WallData
{   // size 0x18
    char *title;                                 // 0x00
    int No;                                      // 0x04
    ccFileList *Wall;                            // 0x08
    char *name;                                  // 0x0c
    char *AnmName;                               // 0x10
    char *comment;                               // 0x14
};

struct RECT
{   // size 0x10
    float x;                                     // 0x00
    float y;                                     // 0x04
    float hi;                                    // 0x08
    float wid;                                   // 0x0c
};

struct HtmlData
{   // size 0x1c
    int No;                                      // 0x00
    int flg;                                     // 0x04
    char *title;                                 // 0x08
    char *ccsName;                               // 0x0c
    char *chunk;                                 // 0x10
    ccFileList *html;                            // 0x14
    int hight;                                   // 0x18
};

struct ccReMailData
{   // size 0x14
    int mailFlg;                                 // 0x00
    char *title;                                 // 0x04
    char *from;                                  // 0x08
    int line;                                    // 0x0c
    char *sentence;                              // 0x10
};

struct ccMailData
{   // size 0x48
    int NO;                                      // 0x00
    int reFlg;                                   // 0x04
    int mailFlg;                                 // 0x08
    char *title;                                 // 0x0c
    char *from;                                  // 0x10
    int fromNO;                                  // 0x14
    int line;                                    // 0x18
    char *sentence;                              // 0x1c
    ccReMailData oneRes;                         // 0x20
    ccReMailData twoRes;                         // 0x34
};
extern WallData WallTbl[];    // walltbl.cpp

void ccThDesktop( void *data );
void ccAddRequestFileListDesktop();
void ccThDesktopDelete( void *data );

#endif // DESKTOP_H

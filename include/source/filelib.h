// filelib.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FILELIB_H
#define FILELIB_H

struct ccFileList;
class ccTscb;
struct FILEDATA;
struct FILELIST;

struct ccFileList
{   // size 0x8
    int category;                                // 0x00
    char *name;                                  // 0x04
};

struct FILELIST
{   // size 0x28
    int category;                                // 0x00
    char name[32];                               // 0x04
    short deleteCnt;                             // 0x24
    short addFlag;                               // 0x26
};

struct FILEDATA
{   // size 0x2c
    char fn[32];                                 // 0x00
    int ofs;                                     // 0x20
    int size;                                    // 0x24
    int flag;                                    // 0x28
};
void ccLoadFLAdd( ccFileList *fl );
void UngzipTh( ccTscb *tsm );
void ccFileExistCheck( int loadtype );
void ccLoadResourceFL();
FILEDATA *searchFname( FILELIST *list );
void ccAddFileListOne( ccFileList *fl );
void ccLoadFLAddOne( ccFileList *fl );
void ccAddFileList( ccFileList *fl );
void ccInitFileList();
int ccFileListDeleteOne( ccFileList *fl );
void ccAddFileListName( int c, char *n );
void FileReadTh( ccTscb *tsm );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern int sceneFileListNum;
extern int sceneFileListNumOld;
extern FILELIST sceneFileList[128];

#endif // FILELIB_H

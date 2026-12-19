// libccs.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef LIBCCS_H
#define LIBCCS_H

#include "system/libcc3d.h"
#include "system/ringbuff.h"
#include "sdk/sce.h"

class ccStreamReader;
struct ccAnmIndexCntTbl;
class ccAnmChunk;
class ccStream;
struct ccAnmIndexTbl;
struct ccStreamDrawLayer;
class ccAnmNote;
class ccCoord;
struct ccAnmCtrlFloatLinerKey;
struct ccAnmCtrl;
struct ccAnmCtrlFVec3LinerKey;
struct ccAnmCtrlColorLinerKey;
struct ccAnmCtrlFVec3Fix;

class ccAnmChunk : public ccChunkBasis
{   // size 0x30
public:
    void ConvLCNum2ALCNum( ccStreamReader *readPtr, unsigned char * &dataPtr, ccAnmIndexCntTbl *tbl, unsigned int &num, unsigned short  );
    ~ccAnmChunk();

    ccAnmChunk *next;                            // 0x08
    ccStream *stream;                            // 0x0c
    unsigned int frameMax;                       // 0x10
    unsigned int size;                           // 0x14
    unsigned int *data;                          // 0x18
    ccAnmIndexTbl *indexTbl;                     // 0x1c
    unsigned int indexNum;                       // 0x20
    unsigned int ambient;                        // 0x24
    short *parentTbl;                            // 0x28
    unsigned short flag;                         // 0x2c
    short matNum;                                // 0x2e
};

class ccShadowChunk : public ccChunkBasis
{   // size 0x1c
public:
    ccShadowChunk();

    short pri;                                   // 0x08
    unsigned short buffx;                        // 0x0a
    unsigned short buffy;                        // 0x0c
    unsigned short buffw;                        // 0x0e
    unsigned short buffh;                        // 0x10
    unsigned short zbuffx;                       // 0x12
    unsigned short zbuffy;                       // 0x14
    unsigned char multi;                         // 0x16
    unsigned char shift;                         // 0x17
    float length;                                // 0x18
};

class ccStreamDrawLayerList
{   // size 0x4
public:
    ~ccStreamDrawLayerList();
    void SetTransparency( float t );
    void Draw();

    ccStreamDrawLayer *root;                     // 0x00
};

class ccStreamReader : public ccRingBufferTh
{   // size 0x40
public:
    ~ccStreamReader();
    void SetDataAdrs( void *dataAdrs );
    ccStreamReader();
    void SetStreamBuffer( void *blockAdrs, int blockSize, short blockNum, short (*)(), short  );

    // the next word of the stream (invented names: retail inlines them; a local assigned from one
    // leaves no debug-info entry, as the animation controllers' key counts show)
    unsigned int GetU32() { return ReadU32(); }
    unsigned short GetU16() { return ReadU16(); }
    float GetFloat() { return ReadFloat(); }
};

class ccAnmNote
{   // size 0x18
public:
    void DelAll();

    ccAnmNote *next;                             // 0x00
    unsigned int event;                          // 0x04
    unsigned int param;                          // 0x08
    unsigned int time;                           // 0x0c
    ccCoord *coord;                              // 0x10
    unsigned short ccstag;                       // 0x14
};

struct ccAnmCtrlRotLinerKey
{   // size 0x20
    sceVu0FVECTOR axis;                          // 0x00
    unsigned int time;                           // 0x10
};

struct ccAnmCtrlRotLiner
{   // size 0x50
    unsigned int keyNum;                         // 0x00
    sceVu0FMATRIX mat;                           // 0x10
    ccAnmCtrlRotLinerKey keyTbl[0];              // 0x50
};

struct ccAnmCtrlFVec3LinerKey
{   // size 0x10
    unsigned int time;                           // 0x00
    float x;                                     // 0x04
    float y;                                     // 0x08
    float z;                                     // 0x0c
};

struct ccAnmCtrlFloatLinerWork
{   // size 0x10
    float val;                                   // 0x00
    unsigned int fcnt;                           // 0x04
    ccAnmCtrlFloatLinerKey *key;                 // 0x08
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct ccAnmCtrlColorFixWork
{   // size 0x10
    unsigned int val;                            // 0x00
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccAnmIndexCntTbl
{   // size 0x8
    unsigned int lcnum;                          // 0x00
    ccAnmCtrl *ctrl;                             // 0x04
};

struct ccAnmCtrlColorLinerKey
{   // size 0x8
    unsigned int time;                           // 0x00
    unsigned int val;                            // 0x04
};

struct ccAnmCtrlColorLiner
{   // size 0x4
    unsigned int keyNum;                         // 0x00
    ccAnmCtrlColorLinerKey keyTbl[0];            // 0x04
};

struct ccAnmCtrlFloatFixWork
{   // size 0x10
    float val;                                   // 0x00
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccAnmCtrlFVec3LinerWork
{   // size 0x20
    float x;                                     // 0x00
    float y;                                     // 0x04
    float z;                                     // 0x08
    unsigned int fcnt;                           // 0x0c
    ccAnmCtrlFVec3LinerKey *key;                 // 0x10
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccAnmCtrlFVec3Liner
{   // size 0x4
    unsigned int keyNum;                         // 0x00
    ccAnmCtrlFVec3LinerKey keyTbl[0];            // 0x04
};

struct ccAnmCtrlFloatLinerKey
{   // size 0x8
    unsigned int time;                           // 0x00
    float val;                                   // 0x04
};

struct ccAnmCtrlFloatFix
{   // size 0x4
    float val;                                   // 0x00
};

struct ccAnmCtrlColorLinerWork
{   // size 0x10
    unsigned int val;                            // 0x00
    unsigned int fcnt;                           // 0x04
    ccAnmCtrlColorLinerKey *key;                 // 0x08
} __attribute__( ( aligned( 8 ) ) ); // alignment from the retail layout

struct ccAnmCtrlColorFix
{   // size 0x4
    unsigned int val;                            // 0x00
};

struct ccAnmCtrlFloatLiner
{   // size 0x4
    unsigned int keyNum;                         // 0x00
    ccAnmCtrlFloatLinerKey keyTbl[0];            // 0x04
};

struct ccAnmCtrlFVec3FixWork
{   // size 0x10
    ccAnmCtrlFVec3Fix *fix;                      // 0x00
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout

struct ccAnmCtrlFVec3Fix
{   // size 0xc
    float x;                                     // 0x00
    float y;                                     // 0x04
    float z;                                     // 0x08
};

struct ccAnmCtrlRotFixWork
{   // size 0x40
    float mat[4][4];                             // 0x00
};

struct ccAnmCtrlRotFix
{   // size 0x10
    float vec[4];                                // 0x00
};

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccStream *ccscRoot;
extern void (*funcDefaultNoteProcess)(ccAnmNote *);

#endif // LIBCCS_H

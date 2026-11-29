// fieldmesh.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FIELDMESH_H
#define FIELDMESH_H

#include "sdk/sce.h"

class FIELD;
class ccStream;
class ccModel;
class ccModelDmaVertex;
class ccModelDmaColor;

class FIELD_MESH
{   // size 0x60
public:
    FIELD_MESH();
    void RelocateMesh( int x, int y );
    void SetParent( FIELD *p );
    void draw();
    ~FIELD_MESH();
    void SetMESH2( int x, int y, int , int  );
    void SetClump( ccStream *ccs, char *name );
    // invented names: SetMESH2's per-vertex steps (defined in fieldmesh.cpp,
    // inlined 24 times each)
    void SetHeight( ccModelDmaVertex *v, int x, int y );
    void SetColor( ccModelDmaColor *c, int x, int y );

    FIELD *parent;                               // 0x00
    float minz;                                  // 0x04
    float maxz;                                  // 0x08
    int dispSW;                                  // 0x0c
    sceVu0FVECTOR pos;                           // 0x10
    sceVu0FVECTOR rot;                           // 0x20
    sceVu0FVECTOR wp;                            // 0x30
    int disp;                                    // 0x40
    int mx;                                      // 0x44
    int my;                                      // 0x48
    ccModel *model;                              // 0x4c
    float ofs_x;                                 // 0x50
    float ofs_y;                                 // 0x54
};

#endif // FIELDMESH_H

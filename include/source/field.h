// field.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FIELD_H
#define FIELD_H

#include "source/mother.h"

class ccModel;
struct ccModelDmaVertex;
struct ccModelDmaColor;
class ccStream;
class ccClump;
class ccDistantLight;

class FIELD
{   // size 0xcfd40
public:
    float GetHeight( int x, int y );
    void SetSmallMESH( int x, int y, ccModel *model );
    // invented names (SetSmallMESH expands six of each)
    void SetVertexHeight( ccModelDmaVertex *v, float h, float scale, float *z );
    void SetVertexColor( ccModelDmaColor *c, int x, int y );
    void SetCCS( ccStream *p );
    void SetHeight( int x, int y, float z );
    ~FIELD();
    FIELD();
    int CheckAreaHeight( int x, int y, int w, int h );
    void Flat( int x, int y, int w, int h );
    int CheckArea( int x, int y, int x2, int y2 );
    void CalcQuadVertexNormal();
    void InitQuad();
    void MakeField( int type );
    int CheckMount( int x, int y, int x2, int y2 );
    void SetObjectPosition2( unsigned int x, unsigned int y, int w, int h, ccClump *, int flatflag, float  );
    void CalcWorldMeshPosition( float *pos, int x, int y );
    void GetColor( float *n, int x, int y );
    void Hide( int x, int y, int w, int h );
    void CalcVertexColor( float *ambient, ccDistantLight *light );
    // invented name: the quad at a wrapping grid position (CalcQuadVertexNormal expands the same wrap for each
    // of its four neighbours)
    tagQUAD *GetQuad( int x, int y )
    {
        if ( x >= 80 )
        {
            x -= 80;
        }
        if ( x < 0 )
        {
            x += 80;
        }
        if ( y >= 80 )
        {
            y -= 80;
        }
        if ( y < 0 )
        {
            y += 80;
        }
        return &quad[x][y];
    }

    tagQUAD quad[80][80];                        // 0x00
    float vn[80][80][4];                         // 0x96000
    int flagx;                                   // 0xaf000
    int flagy;                                   // 0xaf004
    int chg;                                     // 0xaf008
    int mx;                                      // 0xaf00c
    int my;                                      // 0xaf010
    int cx;                                      // 0xaf014
    int cy;                                      // 0xaf018
    float minx;                                  // 0xaf01c
    float miny;                                  // 0xaf020
    float maxx;                                  // 0xaf024
    float maxy;                                  // 0xaf028
    float map[80][80];                           // 0xaf02c
    float color[80][80][4] __attribute__( ( aligned( 8 ) ) ); // 0xb5430
    char check[40][40];                          // 0xce430
    char check2[40][40];                         // 0xcea70
    char check3[40][40];                         // 0xcf0b0
    char mnt[40][40];                            // 0xcf6f0
    ccStream *ccsc;                              // 0xcfd30
} __attribute__( ( aligned( 16 ) ) ); // alignment from the retail layout
void Lambert( float *light, float *n, float *color, float *ambient, float *lightcolor );

#endif // FIELD_H

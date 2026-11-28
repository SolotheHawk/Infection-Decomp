// dfcomplete.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef DFCOMPLETE_H
#define DFCOMPLETE_H

class ccSprite;
class ccLayer;
class ccTscb;

class ccDfComp
{   // size 0x2c
public:
    ccDfComp() { Clear(); }  // inline: retail null-checks the new and calls Clear
    void Delete();
    int Main();
    void Clear();
    void Init();

    short m_Mode;                                // 0x00
    int m_n0;                                    // 0x04
    int m_n1;                                    // 0x08
    int m_n2;                                    // 0x0c
    float m_scale;                               // 0x10
    int m_Sy;                                    // 0x14
    int m_Sx;                                    // 0x18
    float m_Y;                                   // 0x1c
    float m_X;                                   // 0x20
    ccSprite *m_dfInfo;                          // 0x24
    ccLayer *m_layer;                            // 0x28
};
void ccThDfComp( ccTscb *tscb );

#endif // DFCOMPLETE_H

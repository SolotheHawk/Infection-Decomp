// gameover.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef GAMEOVER_H
#define GAMEOVER_H

class ccView;
struct FrameRECT;
class ccNoiz;
class ccLayer;
class ccScFade;
class ccTscb;

struct FrameRECT
{   // size 0x28
    float scx;                                   // 0x00
    float scy;                                   // 0x04
    float ax;                                    // 0x08
    float ay;                                    // 0x0c
    float cx;                                    // 0x10
    float cy;                                    // 0x14
    float x;                                     // 0x18
    float y;                                     // 0x1c
    float w;                                     // 0x20
    float h;                                     // 0x24
};

class ccGameOverNoise
{   // size 0xa8
public:
    unsigned char Main();
    void Noise4();
    ccGameOverNoise();
    void StretchTV_X();
    ~ccGameOverNoise();
    void TV();
    void StretchTV_Init();
    void StretchTV_Y();
    void GetLayerState(ccView *view, FrameRECT *rect);
    void Noise();
    void NOISE();
    void Noise3();
    void InitData();
    void Noise2();

    ccNoiz *noiz;                                // 0x00
    int noiztime;                                // 0x04
    int noizSW;                                  // 0x08
    int S_Sw;                                    // 0x0c
    int NoiseAct;                                // 0x10
    int NoiseCount;                              // 0x14
    int RnSW;                                    // 0x18
    int BsSW;                                    // 0x1c
    int FlashSW;                                 // 0x20
    ccLayer *lay;                                // 0x24
    ccView *view;                                // 0x28
    ccView *mview;                               // 0x2c
    unsigned char MainSW;                        // 0x30
    FrameRECT Mrect;                             // 0x34
    FrameRECT Srect;                             // 0x5c
    int Ax;                                      // 0x84
    int Ay;                                      // 0x88
    int Cx;                                      // 0x8c
    int Cy;                                      // 0x90
    float h;                                     // 0x94
    float w;                                     // 0x98
    float as;                                    // 0x9c
    float as2;                                   // 0xa0
    ccScFade *SF1;                               // 0xa4
};
void ccAddRequestFileListGameOver(void);
void ccThGameOver(ccTscb *tscb);

#endif // GAMEOVER_H

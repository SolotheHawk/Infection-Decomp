// syspcm.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SYSPCM_H
#define SYSPCM_H

class ccTscb;
class ccPcmSound;

// invented names: the PCM ring buffer is PCM_BLOCK_NUM blocks of PCM_BLOCK_SIZE bytes
#define PCM_BLOCK_SIZE  1024
#define PCM_BLOCK_NUM   256

// invented names: the requests StartPlay, EndPlay and Close post to the play thread (param[1])
#define PCM_CMD_START   0x01
#define PCM_CMD_END     0x02
#define PCM_CMD_CLOSE   0x04

class ccPcmSound
{   // size 0x1c
public:
    // retail expands it in __sinit_system.cpp
    ccPcmSound()
    {
        pcmBuff = 0;
        pcmBuffCnt = 0;
        pcmBuffWNum = 0;
        pcmBuffRNum = 0;
        pcmBuffCntNext = -1;
        pcmSema = -1;
        tscb = 0;
        thPri = 5;
    }
    void EndPlay();
    void NextData();
    void PlayThread( ccTscb *tsm );
    void Close();
    char *GetWriteBlock();
    void SetWriteBlock();
    void StartPlay();
    void Open();
    ~ccPcmSound();
    static int sbuff[16];
    static ccPcmSound *active;

    char *pcmBuff;                               // 0x00
    int pcmSema;                                 // 0x04
    ccTscb *tscb;                                // 0x08
    short pcmBuffCnt;                            // 0x0c
    short pcmBuffWNum;                           // 0x0e
    short pcmBuffRNum;                           // 0x10
    volatile short pcmBuffCntNext;               // 0x12  // volatile: shared between the PlayThread consumer and the NextData producer; retail rereads it at each test (all 10 syspcm functions match only with it)
    short pcmBuffMax;                            // 0x14
    short thPri;                                 // 0x16
    int pcmErr0;                                 // 0x18
};
void ccPsmSoundPlayTh( ccTscb *tsm );

#endif // SYSPCM_H

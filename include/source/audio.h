// audio.h -- Audio_control, the sound and movie player of the desktop
//
// Bootstrapped from the retail debug info; maintained by hand from here.
// WaveList and StrList are MSL std::vectors of pointers into Wave and Stream; StrNumList is a vector of int,
// which MSL keeps in the same unsigned storage.

#ifndef AUDIO_H
#define AUDIO_H

#include "source/desktop.h"
#include "source/mother.h"
#include "source/MediaTbl.h"
#include "source/sdmng.h"
#include "system/mslvector.h"
#include "system/system.h"

class ccLayer;
class ccMask;
class ccKanji;
class ccTscb;

namespace std
{

// invented spelling: the int vector's inline parts, as the game's code expands them
template <> class vector<int> : public __vector_imp<unsigned int, allocator<unsigned int> >
{
public:
    ~vector() { }
    unsigned int size() { return size_; }
    int *begin() { return (int *)data_; }
    int &operator[]( unsigned int n ) { return *(int *)&data_[n]; }
    void push_back( const int &x ) { insert( data_ + size_, 1, (const unsigned int &)x ); }
};

}

extern StrData Stream[];                         // MediaTbl.cpp

// the player's messages (file-static in every unit that includes them, as namemsg.h's are)
static char *STR_STR_MODE = "Movie Mode";
static char *STR_SND_MODE = "Sound Mode";
static char *STR_STR_LOCK =
    "#YClear the game#W\0for #YVol.\0#W movies.\0Watch movies \0you've obtained.\0Change desktop \0"
    "music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0";

// invented names: the save data's tests of an unlocked movie and music track (CheckWallpaper's counterparts;
// retail loads saveData ahead of the index, as a call's arguments are)
static inline int ccCheckStreamList( ccSaveData *save, int n )
{
    return save->dtStrList[n / 32] & ( 1 << ( n % 32 ) );
}

static inline int ccCheckBgmList( ccSaveData *save, int n )
{
    return save->dtBgmList[n / 32] & ( 1 << ( n % 32 ) );
}

// invented name: the chosen music written to the save data (SetWallpaper's counterpart)
static inline void ccSetSaveBgm( ccSaveData *save, int n )
{
    save->dtBgm = n;
}

class Audio_control
{   // size 0xc0
public:
    Audio_control();
    ~Audio_control();
    int MainAudio_control();
    void ResetData();
    void SetData();
    void ControlDataSet( ccLayer *TempLayer );
    void DelData();
    void AddWaveList();
    void AddStrList();
    int SelectMode();
    void Strlist();
    void StartStream();
    void SimplePlayStream( int num );
    void Wavelist();
    void ChangeWeve();
    void TimeAlphaCurDraw( int x, int y, int Modeflg );
    void DrawBack();
    void SetLength( int MinMax, int Number );
    void WriteStrList( int listNO, int MinMax );
    void WriteList();
    void ListMove( int &listNO, int &MinMax, int &Number );
    // invented name: a pad direction with key repeat (a press, then every few frames while held), expanded
    // wherever the cursor is moved
    bool PadRepeat( int btn );

    std::vector<WaveData> WaveList;              // 0x00
    std::vector<StrData> StrList;                // 0x0c
    std::vector<int> StrNumList;                 // 0x18
    int pushflg;                                 // 0x24
    int pushcnt;                                 // 0x28
    int ClearFlg;                                // 0x2c
    int listNO;                                  // 0x30
    int Numremit;                                // 0x34
    int WaveNumber;                              // 0x38
    int StrNumber;                               // 0x3c
    int Accesmode;                               // 0x40
    int MinMax;                                  // 0x44
    char KillFlg;                                // 0x48
    int NowNum;                                  // 0x4c
    int PreviewCount;                            // 0x50
    RECT scrsize;                                // 0x54
    RECT laysize;                                // 0x64
    RECT Tmpsize;                                // 0x74
    short RepeatCount;                           // 0x84
    int shiftRemit;                              // 0x88
    int UpRemit;                                 // 0x8c
    int AccsMode;                                // 0x90
    ccKanji *kanji;                              // 0x94
    ccKanji *Strkanji;                           // 0x98
    ccKanji *Infokanji;                          // 0x9c
    ccLayer *layer;                              // 0xa0
    ccLayer *ScrLayer;                           // 0xa4
    ccMask *mask;                                // 0xa8
    ccMask *scrmask;                             // 0xac
    WaveData *TempWave;                          // 0xb0
    StrData *TempStr;                            // 0xb4
    ccTscb *bgmLoad;                             // 0xb8
    unsigned char loadFlag;                      // 0xbc
};

inline bool Audio_control::PadRepeat( int btn )
{
    if ( ccSys->pad[0].push & btn )
    {
        pushflg = 1;
        return true;
    }
    if ( ccSys->pad[0].unpush & btn )
    {
        RepeatCount = 30;
        pushflg = 0;
        return false;
    }
    if ( ccSys->pad[0].repeat & btn )
    {
        pushcnt++;
        if ( pushcnt == RepeatCount )
        {
            RepeatCount = 9;
            pushcnt = 2;
            return true;
        }
    }
    return false;
}

#endif // AUDIO_H

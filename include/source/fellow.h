// fellow.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW_H
#define FELLOW_H

#include "source/spc.h"
#include "source/personal.h"
#include "sdk/sce.h"

class ccChar;
class ccAnmNote;

class ccFellow : public ccSpcChar
{   // size 0x250
public:
    virtual void Brains();
    virtual void Move();
    virtual void Privately();
    virtual void Main();
    virtual int Attack( ccChar *tp, int  );
    virtual void Influence();
    virtual void CheckNote( ccAnmNote *note );
    virtual int UseSkill( int sid, ccChar *tp );
    void Initialize( char * *mtbl );
    void Action();
    ~ccFellow();

    // invented name: inline accessor (Main reads the flag as an unsigned char)
    unsigned char GetNoDeathFlag() { return noDeathFlag; }

    unsigned char followSW : 1;                  // 0x200
    unsigned char targetFlag : 1;                // 0x200
    int dispWait;                                // 0x204
    int atkDellay;                               // 0x208
    float distTg;                                // 0x20c
    float dircTg;                                // 0x210
    float hitZOffset;                            // 0x214
    sceVu0FVECTOR diskOffset;                    // 0x220
    float movePos[4];                            // 0x230
    char * *motionTbl;                           // 0x240
};
// invented name: inline helper that belongs to ccAI; Main's recall sets the three fields
// through the pointer it loads once
inline void ccAIRecall( ccAI *ai )
{
    ai->inviteFlag = 1;
    ai->actType = 95;
    ai->arrivalChatCnt = -1;
}
void ccFellowCheckNote( ccAnmNote *note );
void fellowsAffectFunc( ccChar *p );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern ccFellow *nowFellowPtr;

#endif // FELLOW_H

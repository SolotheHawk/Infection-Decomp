// fellow.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef FELLOW_H
#define FELLOW_H

#include "source/spc.h"
#include "source/personal.h"
#include "source/gamectrl.h"
#include "source/calc.h"
#include "sdk/sce.h"
#include <math.h>
#include <stdlib.h>

class ccChar;
class ccAnmNote;

class ccFellow : public ccSpcChar
{   // size 0x250
public:
    virtual void Brains() {}
    virtual void Move();
    virtual void Privately() {}
    virtual void Main();
    virtual int Attack( ccChar *tp, int  );
    virtual void Influence();
    virtual void CheckNote( ccAnmNote *note );
    virtual int UseSkill( int sid, ccChar *tp );
    void Initialize( char * *mtbl );
    // invented names: copy the start position and heading in (Initialize reads the
    // source address before the member it copies into)
    void SetPos( float *p ) { sceVu0CopyVector( pos, p ); }
    void SetDirc( float *p ) { sceVu0CopyVector( dirc, p ); }
    void Action();
    ~ccFellow();

    // invented name: inline accessor (Main reads the flag as an unsigned char)
    unsigned char GetNoDeathFlag() { return noDeathFlag; }
    // invented name: inline accessor (Action tests the flag as an unsigned char)
    unsigned char GetGhostFlag() { return ghostFlag; }

    // invented names: inline helpers Action expands
    void FaceTarget()
    {
        sceVu0FVECTOR tp;

        if ( ccCheckTarget( targetChar ) && targetChar != this )
        {
            sceVu0CopyVector( tp, targetChar->posP );
            dirc[2] = atan2f( tp[0] - posP[0], -( tp[1] - posP[1] ) );
            if ( ai->manualSW == 1 )
            {
                ai->SetDircZ( RAD2DEG( dirc[2] ) );
            }
        }
    }
    void IdleChat()
    {
        if ( ai && game->area && game->inBattle != 1 && GetGhostFlag() == 0 )
        {
            ccAISysMsgDeleteDelay( 0x10015, CheckSysMsgID(), CheckSysMsgID() );
            ccAISysMsgSendP( 0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, ( rand() >> 3 ) % 3 * 11, -1, this );
        }
    }
    void SettleMotion()
    {
        if ( moveFlag )
        {
            SetActNum( 5 );
        }
        if ( stopFlag )
        {
            SetActNum( 0 );
        }
    }
    void EndSkillMotion()
    {
        restraintSW = 0;
        trajectorySW = 0;
        pauseSW = 0;
        atkDellay = 70 + ( ( rand() >> 3 ) & 0x1f );
        atkAnmCnt = 0;
    }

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

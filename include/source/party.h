// party.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef PARTY_H
#define PARTY_H

class ccChar;

class ccParty
{   // size 0x1c
public:
    void DelMember( int listNum );
    void InitParty();
    int CheckMemberID( int spcID );
    int AddMember( int spcID );
    unsigned char CheckAnnihilation();      // invented name: inline, see party.cpp

    ccChar * memberChar[3];                      // 0x00
    int memberID[3];                             // 0x0c
    int num;                                     // 0x18
};
extern ccParty ccPartyManager;

// invented name: a party member by slot (menu.cpp and ccChatMsg::Disp; party.cpp's getPartyMenberChar is a
// call)
static inline ccChar *ccGetPartyChar( int n )
{
    return ccPartyManager.memberChar[n];
}

// invented name: ccGetPartyChar's counterpart (ccSPC::SetParty)
static inline void ccSetPartyChar( int n, ccChar *ch )
{
    ccPartyManager.memberChar[n] = ch;
}

int checkPartyMenberNum( int n );
int getPartyMenberID( int n );
int getPartyMenberNum();
unsigned char checkPartyAnnihilation();
ccChar *getPartyMenberChar( int n );
void resignParty( int spcID );

#endif // PARTY_H

// party.cpp -- ccParty: the player's party, its members and the party queries

#include "source/party.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/player.h"
#include "source/spc.h"
#include "system/font.h"

// belongs in source/camera.h: the debug info records it in camera.cpp
extern PLWORK plw;

/*
================
ccParty::InitParty
================
*/
void ccParty::InitParty()
{
    int i;

    num = 1;
    memberChar[0] = plw.pw;
    memberID[0] = (unsigned short)ccGetCharParam( 0 )->base.id;
    for ( i = 1; i < 3; i++ )
    {
        memberChar[i] = 0;
        memberID[i] = -1;
    }
}

/*
================
ccParty::AddMember
================
*/
int ccParty::AddMember( int spcID )
{
    int i;

    for ( i = 0; i < 3; i++ )
    {
        if ( memberID[i] == -1 )
        {
            memberChar[i] = inviteSpc( spcID );
            if ( memberChar[i] == 0 )
            {
                return -1;
            }
            memberID[i] = (unsigned short)spcID;
            num++;
            return i;
        }
    }
    return -1;
}

/*
================
ccParty::DelMember
================
*/
void ccParty::DelMember( int listNum )
{
    if ( listNum > 0 && memberID[listNum] != -1 )
    {
        memberChar[listNum] = 0;
        disbandSpc( memberID[listNum] );
        memberID[listNum] = -1;
        num--;
    }
}

/*
================
ccParty::CheckMemberID
================
*/
int ccParty::CheckMemberID( int spcID )
{
    int i;

    for ( i = 0; i < 3; i++ )
    {
        if ( memberID[i] == (unsigned short)spcID )
        {
            return i;
        }
    }
    return -1;
}

/*
================
getPartyMenberID
================
*/
int getPartyMenberID( int n )
{
    return ccPartyManager.memberID[n];
}

/*
================
getPartyMenberChar
================
*/
ccChar *getPartyMenberChar( int n )
{
    return ccPartyManager.memberChar[n];
}

/*
================
getPartyMenberNum
================
*/
int getPartyMenberNum()
{
    return ccPartyManager.num;
}

/*
================
ccParty::CheckAnnihilation

invented name: checkPartyAnnihilation records no locals, so its loop sat in
an inline helper, and retail has no out-of-line copy of one
================
*/
inline unsigned char ccParty::CheckAnnihilation()
{
    int i;
    int dead;
    int memberNum;

    memberNum = num;
    for ( i = 0, dead = 0; i < 3; i++ )
    {
        if ( memberChar[i] &&
             memberChar[i]->condition.dead != 0 &&
             memberChar[i]->condition.dead != 5 )
        {
            dead++;
        }
    }
    return dead == memberNum;
}

/*
================
checkPartyAnnihilation
================
*/
unsigned char checkPartyAnnihilation()
{
    return ccPartyManager.CheckAnnihilation();
}

/*
================
checkPartyMenberNum
================
*/
int checkPartyMenberNum( int n )
{
    return ccPartyManager.CheckMemberID( n );
}

/*
================
resignParty
================
*/
void resignParty( int spcID )
{
    int listNum;

    listNum = ccPartyManager.CheckMemberID( spcID );
    if ( listNum != -1 )
    {
        ccPartyManager.DelMember( listNum );
    }
}

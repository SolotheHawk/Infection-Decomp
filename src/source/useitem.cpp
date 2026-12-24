// useitem.cpp -- whether an item or skill is of use now, using them, and the Epitaph's lines

#include "source/useitem.h"
#include "system/thread.h"
#include "source/spc.h"
#include "source/evmng.h"
#include "source/boss.h"
#include "system/font.h"
#include "source/common.h"
#include "source/party.h"
#include "source/gamectrl.h"
#include "source/enemy.h"
#include "source/calc.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/sdmng.h"
#include "system/system.h"

// invented name: opens the message's information window without showing it
static inline void ccChangeInfoHidden( ccMessage *msg, char *s0, char *s1, char *s2, char *s3, int grp, int num )
{
    msg->ChangeInfo( s0, s1, s2, s3, grp, num );
    msg->windowStatus = 0;
    msg->windowAlpha = 0;
}

// invented name: a message's line by number, or 0 when it is empty
static inline char *ccGetMsgLine( char *m, int n )
{
    char *line = ccKanjiStrSeparate( m, n );

    if ( *line == '\0' )
    {
        line = 0;
    }
    return line;
}

// invented name: shows a window of the Epitaph's lines, three to a message
static inline void ccEpitaphOpen( char **str )
{
    char *m0 = ccGetMsgLine( *str, 0 );
    char *m1 = ccGetMsgLine( *str, 1 );
    char *m2 = ccGetMsgLine( *str, 2 );

    ccChangeInfoHidden( ccMsg, m0, m1, m2, 0, -1, -1 );
}

/*
================
ccCheckItemUseful
================
*/
int ccCheckItemUseful( int ca, int id )
{
    int ret = 0;

    switch ( ca )
    {
    case 10:
        ret = 1;
        break;
    case 11:
        ret = 1;
        break;
    case 12:
        ret = 2;
        break;
    case 13:
        switch ( id )
        {
        case 0:
            ret = 1;
            break;
        default:
            ret = 2;
            break;
        }
        break;
    case 14:
        break;
    case 15:
        switch ( id )
        {
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 68:
        case 49:
        case 60:
        case 61:
        case 69:
        case 287:
        case 288:
        case 289:
        case 290:
            ret = 2;
            break;
        case 273:
        case 274:
        case 275:
        case 276:
        case 277:
        case 278:
        case 279:
        case 280:
            ret = 2;
            break;
        }
        break;
    }
    return ret;
}

/*
================
ccCheckSkillUseful
================
*/
int ccCheckSkillUseful( int sid )
{
    int ret = 0;

    if ( sid > 0 )
    {
        ccSkillParam *sk = ccGetSkillParam( sid );

        ccChar *cmnd;

        if ( sk->targetType & 3 )
        {
            for ( int i = 0; i < 3; i++ )
            {
                cmnd = ccGetPartyChar( i );

                if ( cmnd )
                {
                    if ( sid != 180 || ( cmnd->condition.dead != 0 && cmnd->condition.dead != 5 ) )
                    {
                        ret = 1;
                        break;
                    }
                }
            }
        }
        else
        {
            cmnd = cmndSortRoot;
            while ( cmnd )
            {
                if ( ( sk->targetType & cmnd->GetType() )
                     && ccGetCmndDist( cmnd ) <= sk->triggerRange + cmnd->base->width
                     && cmnd->condition.dead == 0 )
                {
                    float pos[4];

                    sceVu0CopyVector( pos, cmnd->pos );
                    if ( ccCheckCameraDeg( pos, 0x1400 ) )
                    {
                        if ( sid == 2 || sid == 3 || sid == 4 || sid == 5 )
                        {
                            if ( cmnd->base->type & 0x60 )
                            {
                                ccEnemyParam *ep = (ccEnemyParam *)cmnd->personality;

                                if ( !ep->PPcount )
                                {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                            else if ( cmnd->base->type & 0x80 )
                            {
                                ccBossParam *ep = (ccBossParam *)cmnd->personality;

                                if ( !ep->PPcount )
                                {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                        }
                        ret = 1;
                        break;
                    }
                }
                cmnd = cmnd->cmndSort;
            }
        }
    }
    return ret;
}

/*
================
ccUseItemRequest
================
*/
#ifdef NON_MATCHING // 0057aa80 ccUseItemRequest__FP6ccCharP6ccCharii
void ccUseItemRequest( ccChar *cp, ccChar *tp, int itemID, int pn )
{
    ccTscb *booktsm;                         // s1
    int i;                                   // s0
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    // int i;                                   // s2 (listed again: an inner block's local of the same name)
    int ndf;                                 // s0
    int cnt;                                 // s0
    ccSpcChar *ch;                           // v0
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // int i;                                   // s2 (listed again: an inner block's local of the same name)
    int boxent;                              // s0
    int un;                                  // s1
    int sn;                                  // v0
    ccAttribute *atr;                        // a0
    ccBattleAbility *bta;                    // v1
    ccSpcParam *spc;                         // v0
    // int i;                                   // s1 (listed again: an inner block's local of the same name)
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    float pos[4];                            // sp+224
    char strNum[34];                         // sp+176
    char str[52];                            // sp+112
    int id;                                  // s0
    int category;                            // v0
    // TODO
}
#endif

/*
================
ccEpitaphMsg
================
*/
static void ccEpitaphMsg( char **estr0, int mn )
{
    for ( int i = 0; i < 8; i++ )
    {
        ccMenu->Disp();
        ccBreathThread( 1 );
    }
    for ( int i = 0; i < mn; i++ )
    {
        ccEpitaphOpen( &estr0[i] );
        for ( int j = 0; j < 5; j++ )
        {
            ccMenu->Disp();
            ccBreathThread( 1 );
        }
        do
        {
            ccMenu->Disp();
            ccBreathThread( 1 );
        }
        while ( !( ccSys->pad[0].push & saveData->assignPADok ) );
    }
    ccMsg->Close();
    for ( int i = 0; i < 8; i++ )
    {
        ccMenu->Disp();
        ccBreathThread( 1 );
    }
}


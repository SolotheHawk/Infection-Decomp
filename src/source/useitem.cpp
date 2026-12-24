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
#include "source/menumsg.h"
#include "source/world_man.h"
#include "source/player.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/skill.h"
#include "source/personal.h"
#include "source/pgrider.h"
#include "source/uprollstr.h"
#include "source/entctrl.h"
#include "source/sndlib.h"
#include "source/book.h"

#include <string.h>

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

// invented name: sets the menu's background state (retail loads the menu before the constant)
static inline void ccSetBgStatus( ccMenuCtrl *menu, int s )
{
    menu->bgStatus = s;
}

// invented name: shows the menu for some frames
static inline void ccMenuWait( int n )
{
    for ( int i = 0; i < n; i++ )
    {
        ccMenu->Disp();
        ccBreathThread( 1 );
    }
}

// invented name: opens an information window of one line (retail loads the line before the message)
static inline void ccOpenInfoLine( char *line )
{
    ccMsg->OpenInfo( line, 0, 0, 0, -1, -1 );
}

// invented name: opens an information window of three lines
static inline void ccOpenInfoLines( char *m0, char *m1, char *m2 )
{
    ccMsg->OpenInfo( m0, m1, m2, 0, -1, -1 );
}

// invented name: shows a window of the Epitaph's lines, three to a message
static inline void ccEpitaphOpen( char **str )
{
    char *m0 = ccGetMsgLine( *str, 0 );
    char *m1 = ccGetMsgLine( *str, 1 );
    char *m2 = ccGetMsgLine( *str, 2 );

    ccChangeInfoHidden( ccMsg, m0, m1, m2, 0, -1, -1 );
}

static void ccEpitaphMsg( char **estr0, int mn );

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
#ifdef NON_MATCHING // 0057aa80 ccUseItemRequest__FP6ccCharP6ccCharii OPEN: 353 of 1623 words, referent: epitaphStr0X is reached absolutely, so menumsg.h must declare it unsized
void ccUseItemRequest( ccChar *cp, ccChar *tp, int itemID, int pn )
{
    int category;
    int id;
    char str[52];
    char strNum[34];
    float pos[4];

    if ( itemID < 0 )
    {
        return;
    }
    if ( cp == plw.pw )
    {
        plw.pw->pauseSW = 1;
    }
    category = itemID >> 16;
    id = itemID & 0xffff;
    sceVu0CopyVector( pos, tp->pos );
    switch ( category )
    {
    case 10:
        if ( ccCheckTarget( tp ) )
        {
            switch ( id )
            {
            case 21:
            case 22:
                effHeal( tp, 1 );
                tp->EntryAffect( cp, 7, tp->GetMaxHP(), 0, 0 );
                ccMenu->CloseMenuDisp();
                for ( int i = 0; i < 10; i++ )
                {
                    ccMenu->Disp();
                    ccBreathThread( 1 );
                }
                tp->EntryAffect( cp, 8, tp->GetMaxSP(), 0, 0 );
                break;
            case 20:
                tp->EntryAffect( cp, 8, tp->GetMaxSP(), 0, 0 );
                effHeal( tp, 1 );
                break;
            case 19:
                tp->EntryAffect( cp, 8, 250, 0, 0 );
                effHeal( tp, 1 );
                break;
            case 18:
                tp->EntryAffect( cp, 8, 100, 0, 0 );
                effHeal( tp, 1 );
                break;
            case 23:
                ccItemSkillRequestParam( cp, tp, ccGetItemParam( itemID )->skillID, 800, 0 );
                break;
            default:
                ccItemSkillRequest( cp, tp, ccGetItemParam( itemID )->skillID, 0 );
                break;
            }
        }
        break;
    case 11:
        ccItemSkillRequest( cp, tp, ccGetItemParam( itemID )->skillID, 1 );
        break;
    case 12:
    {
        if ( cp == plw.pw && tp == plw.pw )
        {
            ccSeOn( 92 );
            for ( int i = 0; i < 8; i++ )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
        }
        ccSpcParam *spc = (ccSpcParam *)tp->personality;
        ccBattleAbility *bta = &spc->elm.battleAbility;
        ccAttribute *atr = &spc->elm.attribute;
        int sn = 0;
        int un = 0;

        switch ( id )
        {
        case 0:
                bta->pAtk += 10;
                if ( bta->pAtk > 999 )
                {
                    bta->pAtk = 999;
                }
                sn = 2;
                un = 1;
                break;
        case 1:
                bta->pDef += 10;
                if ( bta->pDef > 999 )
                {
                    bta->pDef = 999;
                }
                sn = 3;
                un = 1;
                break;
        case 2:
                bta->mAtk += 10;
                if ( bta->mAtk > 999 )
                {
                    bta->mAtk = 999;
                }
                sn = 6;
                un = 1;
                break;
        case 3:
                bta->mDef += 10;
                if ( bta->mDef > 999 )
                {
                    bta->mDef = 999;
                }
                sn = 7;
                un = 1;
                break;
        case 4:
                bta->pHit += 10;
                if ( bta->pHit > 999 )
                {
                    bta->pHit = 999;
                }
                sn = 4;
                un = 1;
                break;
        case 5:
                bta->pEva += 10;
                if ( bta->pEva > 999 )
                {
                    bta->pEva = 999;
                }
                sn = 5;
                un = 1;
                break;
        case 6:
                atr->soil += 10;
                if ( atr->soil > 999 )
                {
                    atr->soil = 999;
                }
                sn = 10;
                un = 1;
                break;
        case 7:
                atr->water += 10;
                if ( atr->water > 999 )
                {
                    atr->water = 999;
                }
                sn = 11;
                un = 1;
                break;
        case 8:
                atr->fire += 10;
                if ( atr->fire > 999 )
                {
                    atr->fire = 999;
                }
                sn = 12;
                un = 1;
                break;
        case 9:
                atr->wind += 10;
                if ( atr->wind > 999 )
                {
                    atr->wind = 999;
                }
                sn = 13;
                un = 1;
                break;
        case 10:
                atr->thunder += 10;
                if ( atr->thunder > 999 )
                {
                    atr->thunder = 999;
                }
                sn = 14;
                un = 1;
                break;
        case 11:
                atr->dark += 10;
                if ( atr->dark > 999 )
                {
                    atr->dark = 999;
                }
                sn = 15;
                un = 1;
                break;
        case 12:
                bta->pAtk += 20;
                if ( bta->pAtk > 999 )
                {
                    bta->pAtk = 999;
                }
                sn = 2;
                un = 2;
                break;
        case 13:
                bta->pDef += 20;
                if ( bta->pDef > 999 )
                {
                    bta->pDef = 999;
                }
                sn = 3;
                un = 2;
                break;
        case 14:
                bta->mAtk += 20;
                if ( bta->mAtk > 999 )
                {
                    bta->mAtk = 999;
                }
                sn = 6;
                un = 2;
                break;
        case 15:
                bta->mDef += 20;
                if ( bta->mDef > 999 )
                {
                    bta->mDef = 999;
                }
                sn = 7;
                un = 2;
                break;
        case 16:
                bta->pHit += 20;
                if ( bta->pHit > 999 )
                {
                    bta->pHit = 999;
                }
                sn = 4;
                un = 2;
                break;
        case 17:
                bta->pEva += 20;
                if ( bta->pEva > 999 )
                {
                    bta->pEva = 999;
                }
                sn = 5;
                un = 2;
                break;
        case 18:
                atr->soil += 20;
                if ( atr->soil > 999 )
                {
                    atr->soil = 999;
                }
                sn = 10;
                un = 2;
                break;
        case 19:
                atr->water += 20;
                if ( atr->water > 999 )
                {
                    atr->water = 999;
                }
                sn = 11;
                un = 2;
                break;
        case 20:
                atr->fire += 20;
                if ( atr->fire > 999 )
                {
                    atr->fire = 999;
                }
                sn = 12;
                un = 2;
                break;
        case 21:
                atr->wind += 20;
                if ( atr->wind > 999 )
                {
                    atr->wind = 999;
                }
                sn = 13;
                un = 2;
                break;
        case 22:
                atr->thunder += 20;
                if ( atr->thunder > 999 )
                {
                    atr->thunder = 999;
                }
                sn = 14;
                un = 2;
                break;
        case 23:
                atr->dark += 20;
                if ( atr->dark > 999 )
                {
                    atr->dark = 999;
                }
                sn = 15;
                un = 2;
                break;
        case 24:
                bta->mAtk -= 10;
                if ( bta->mAtk < 0 )
                {
                    bta->mAtk = 0;
                }
                sn = 6;
                un = -1;
                break;
        case 25:
                atr->water += 30;
                if ( atr->water > 999 )
                {
                    atr->water = 999;
                }
                sn = 11;
                un = 3;
                break;
        case 26:
                bta->mHit += 10;
                if ( bta->mHit > 999 )
                {
                    bta->mHit = 999;
                }
                sn = 8;
                un = 1;
                break;
        case 27:
                bta->mEva += 10;
                if ( bta->mEva > 999 )
                {
                    bta->mEva = 999;
                }
                sn = 9;
                un = 1;
                break;
        case 28:
                bta->mHit += 20;
                if ( bta->mHit > 999 )
                {
                    bta->mHit = 999;
                }
                sn = 8;
                un = 2;
                break;
        case 29:
                bta->mEva += 20;
                if ( bta->mEva > 999 )
                {
                    bta->mEva = 999;
                }
                sn = 9;
                un = 2;
                break;
        case 30:
                spc->maxHP += 30;
                sn = tp->HP;
                sn += 30;
                if ( sn > 9999 )
                {
                    sn = 9999;
                }
                tp->HP = sn;
                sn = 16;
                un = 30;
                break;
        case 31:
                spc->maxSP += 15;
                sn = tp->SP;
                sn += 15;
                if ( sn > 999 )
                {
                    sn = 999;
                }
                tp->SP = sn;
                sn = 17;
                un = 15;
                break;
        case 32:
                spc->maxHP += 10;
                sn = tp->HP;
                sn += 10;
                if ( sn > 9999 )
                {
                    sn = 9999;
                }
                tp->HP = sn;
                sn = 16;
                un = 10;
                break;
        case 33:
                spc->maxSP += 5;
                sn = tp->SP;
                sn += 5;
                if ( sn > 999 )
                {
                    sn = 999;
                }
                tp->SP = sn;
                sn = 17;
                un = 5;
                break;
        }
        if ( cp == plw.pw && tp == plw.pw )
        {
            strcpy( str, ccKanjiStrSeparate( statusUpStr, sn ) );
            if ( un < 0 )
            {
                un = -un;
                dec2sjis( un, strNum, 16, 0 );
                strcat( str, ccKanjiStrSeparate( statusUpStr, 1 ) );
                strcat( str, strNum );
                strcat( str, "." );
            }
            else
            {
                dec2sjis( un, strNum, 16, 0 );
                strcat( str, ccKanjiStrSeparate( statusUpStr, 0 ) );
                strcat( str, strNum );
                strcat( str, "." );
            }
            ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
            ccMenu->SetPanelStatus( 3 );
            ccSetBgStatus( ccMenu, 1 );
            while ( !ccMsg->Check( 0 ) )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccMsg->Close();
        }
        break;
    }
    case 13:
        switch ( id )
        {
        case 0:
        {
            ccChangeCmndTarget( 0 );
            ccSeOn( 228 );
            effRemoveTrap( pos, -1, -1 );
            ccMenu->CloseMenuDisp();
            int boxent = ( (ccEntryObj *)tp )->entParam.entRoot;
            ( (ccEntryObj *)tp )->entParam.entRoot = -1;
            for ( int i = 0; i < 20; i++ )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccOpenInfoLine( trapDischargeStr );
            ccMenu->SetPanelStatus( 3 );
            ccSetBgStatus( ccMenu, 1 );
            ccSleepAllThread();
            ccMenu->StillOn();
            while ( !ccMsg->Check( 0 ) )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccMsg->Close();
            ( (ccEntryObj *)tp )->entParam.entRoot = boxent;
            tp->EntryAffect( cp, 12, 0, 0, 0 );
            break;
        }
        case 1:
            ccSeOn( 96 );
            dneFlag = 1;
            ccDisableThEvent();
            if ( cp == plw.pw && !plw.pw->CheckControlMode() )
            {
                plw.pw->ManualModeAI( 1 );
                ccAISysMsgSend( 6, -1, plw.pw->CheckSysMsgID(), 0xffff, 0, 1 );
                ccAISysMsgSend( 7, -1, plw.pw->CheckSysMsgID(), 0xffff, 0, 50 );
            }
            for ( int i = 0; i < 3; i++ )
            {
                ccSpcChar *ch = (ccSpcChar *)ccGetPartyChar( i );

                if ( ch )
                {
                    ch->noDeathFlag = 1;
                }
            }
            ccMenu->ChangeMenu( 86 );
            break;
        case 2:
        {
            ccSeOn( 97 );
            ccMenuWait( 7 );
            ccOpenInfoLine( showMapInfo );
            ccMenuWait( 7 );
            int cnt = 0;
            while ( !worldman->ShowMap() )
            {
                cnt++;
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            while ( cnt++ < 20 )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccMsg->Close();
            break;
        }
        }
        break;
    case 14:
        break;
    case 15:
        switch ( id )
        {
        case 49:
        {
            int ndf = plw.pw->noDeathFlag;
            plw.pw->noDeathFlag = 1;
            ccMenu->CloseMenuDisp();
            ccMenu->SetPanelStatus( 3 );
            ccWakeAllThread();
            ccMenu->Disp();
            ccBreathThread( 1 );
            ccMenu->StillOff();
            for ( int i = 0; i < 8; i++ )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccMsg->CloseInstant();
            while ( checkPartyAnnihilation() || compulsionGameOver )
            {
                ccDamUprStr::CtrlAll();
                ccChat->Disp( 0 );
                ccMenu->menuIcon->Trans();
                menuWin->Trans();
                ccBreathThread( 1 );
            }
            ccSeOn( 81 );
            ccClearConditionAllEnemy();
            if ( pn < 0 || pn > 8 )
            {
                pn = 0;
            }
            ccPuccigusoStart( pn );
            plw.pauseSW = 0;
            while ( pgRideFlag )
            {
                ccDamUprStr::CtrlAll();
                ccChat->Disp( 0 );
                ccMenu->menuIcon->Trans();
                menuWin->Trans();
                ccBreathThread( 1 );
            }
            plw.pw->noDeathFlag = ndf != 0;
            break;
        }
        case 42:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr00p, 2 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr00, 2 );
            }
            ccMsg->Close();
            break;
        case 43:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr01p, 1 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr01, 1 );
            }
            ccMsg->Close();
            break;
        case 44:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr02p, 3 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr02, 3 );
            }
            ccMsg->Close();
            break;
        case 45:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr03p, 2 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr03, 2 );
            }
            ccMsg->Close();
            break;
        case 46:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr04p, 3 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr04, 3 );
            }
            ccMsg->Close();
            break;
        case 47:
            ccMsg->OpenInfo( ccKanjiStrSeparate( epitaphStr0X[0], 0 ), 0, 0, 0, -1, -1 );
            for ( int i = 0; i < 8; i++ )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            while ( !ccMsg->Check( 0 ) )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccMsg->Close();
            break;
        case 48:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr10p, 3 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr10, 3 );
            }
            ccMsg->Close();
            break;
        case 68:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStr11p, 4 );
            }
            else
            {
                ccEpitaphMsg( epitaphStr11, 4 );
            }
            ccMsg->Close();
            break;
        case 60:
        case 61:
        case 69:
        {
            ccOpenInfoLines( ccKanjiStrSeparate( installWarnStr, 0 ), ccKanjiStrSeparate( installWarnStr, 1 ),
                             ccKanjiStrSeparate( installWarnStr, 2 ) );
            for ( int i = 0; i < 8; i++ )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccSeOnNote( 196, 52 );
            for ( int i = 0; i < 8; i++ )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            while ( !ccMsg->Check( 0 ) )
            {
                ccMenu->Disp();
                ccBreathThread( 1 );
            }
            ccMsg->Close();
            break;
        }
        case 273:
        case 274:
        case 275:
        case 276:
        case 277:
        case 278:
        case 279:
        case 280:
        {
            ccTscb *booktsm = ccStartThread( (void (*)( void * ))ccThBook, 35, 4096 );

            booktsm->SetParam( 0, id - 273 );
            booktsm->SetParam( 1, 1 );
            ccChat->CloseChat();
            ccSetBgStatus( ccMenu, 3 );
            ccMenu->Disp();
            ccBreathThread( 1 );
            while ( booktsm->GetParam( 1 ) )
            {
                if ( booktsm->GetParam( 1 ) == 1 )
                {
                    ccMenu->Disp();
                }
                ccBreathThread( 1 );
            }
            ccDeleteThread( booktsm );
            break;
        }
        case 287:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStrM0, 3 );
            }
            else
            {
                ccEpitaphMsg( epitaphStrM0, 3 );
            }
            ccMsg->Close();
            break;
        case 288:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStrM1, 3 );
            }
            else
            {
                ccEpitaphMsg( epitaphStrM1, 3 );
            }
            ccMsg->Close();
            break;
        case 289:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStrM2, 3 );
            }
            else
            {
                ccEpitaphMsg( epitaphStrM2, 3 );
            }
            ccMsg->Close();
            break;
        case 290:
            if ( saveData->parodyFlag )
            {
                ccEpitaphMsg( epitaphStrM3, 2 );
            }
            else
            {
                ccEpitaphMsg( epitaphStrM3, 2 );
            }
            ccMsg->Close();
            break;
        }
        break;
    default:
        ccItemSkillRequest( cp, tp, ccGetItemParam( itemID )->skillID, 0 );
        break;
    }
    if ( cp == plw.pw )
    {
        plw.pw->pauseSW = 0;
    }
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


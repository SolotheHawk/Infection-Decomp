// evmng.cpp -- TODO: one-line purpose

#include <math.h>
#include "source/evmng.h"
#include "source/NameEntry.h"
#include "source/mother.h"
#include "system/libccs2.h"
#include "source/message.h"
#include "source/enemy.h"
#include "system/system.h"
#include "source/world_man.h"
#include "source/namemsg.h"
#include "source/mcard.h"
#include "source/camera.h"
#include "source/spc.h"
#include "source/party.h"
#include "source/entctrl.h"
#include "source/enesub.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/gamectrl.h"
#include "source/player.h"
#include "source/personal.h"
#include "source/common.h"
#include "system/sysview.h"
#include "system/thread.h"
#include "system/sprite.h"
#include "source/sdmng.h"
#include "source/strmsg.h"
#include "source/strdemo.h"
#include "source/stream.h"
#include "source/calc.h"
#include "source/rtownnpc.h"
#include "source/pgbreed.h"
#include "source/merchan.h"
#include "source/gmgate.h"
#include "source/dog.h"
#include "source/boss.h"
#include "source/entctrl.h"
#include "source/dungeon.h"
#include "source/roottown.h"
#include "source/player.h"

int gtHackFlag;
ccSprite *menuWin;

static void eventSub( int grp );
static void ccEntryRandomNpc();
static void ccRegisterRegularGimmick();
static void ccRegisterRegularNpc();
static void ccRegisterDifficultyEnemy();
static void ccRegisterRandomNpc( int entNum );

static char *markerEvTbl[33] =
{
    "DMY_gate", "DMY_marker_ev01", "DMY_marker_ev02",
    "DMY_marker_ev03", "DMY_marker_ev04", "DMY_marker_ev05",
    "DMY_marker_ev06", "DMY_marker_ev07", "DMY_marker_ev08",
    "DMY_marker_ev09", "DMY_marker_ev10", "DMY_marker_ev11",
    "DMY_marker_ev12", "DMY_marker_ev13", "DMY_marker_ev14",
    "DMY_marker_ev15", "DMY_marker_ev16", "DMY_marker_ev17",
    "DMY_marker_ev18", "DMY_marker_ev19", "DMY_marker_ev20",
    "DMY_marker_ev21", "DMY_marker_ev22", "DMY_marker_ev23",
    "DMY_marker_ev24", "DMY_marker_ev25", "DMY_marker_ev26",
    "DMY_marker_ev27", "DMY_marker_ev28", "DMY_marker_ev29",
    "DMY_marker_ev30", "DMY_marker71", "DMY_marker30",
};

/*
================
ccEvent::ccEvent
================
*/
ccEvent::ccEvent()
{
    Init();
}

/*
================
ccEvent::Init
================
*/
void ccEvent::Init()
{
    int i;

    enablePhase = -1;
    for ( i = 0; i < 16; i++ )
    {
        ccEvEntry *ent = &entry[i];
        ent->type = -1;
        ent->code = -1;
        ent->marker = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccEvEntryMc *ent = &entryMc[i];
        ent->type = -1;
        ent->code = -1;
        ent->marker = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccEvTarget *t = &target[i];
        t->type = -1;
        t->code = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccEvPos *ep = &evPos[i];
        ep->floor = -1;
        ep->block = -1;
        ep->posnum = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccEvPoint *ep = &evPoint[i];
        ep->floor = -1;
        ep->block = -1;
        ep->evnum = -1;
    }
    for ( i = 0; i < 16; i++ )
    {
        ccEvAreaCode *ea = &areaCode[i];
        ea->code = -1;
        ea->except = -1;
    }
    ClearCurrentOpen();
    entryNpcNum = 0;
    registNpcNum = 0;
    operateSet = -1;
    operate = 0;
    operateTarget = 0;
    areaCodeSet[0] = -1;
    areaCodeSet[1] = -1;
    areaCodeSet[2] = -1;
    msgSelect = 0;
    msgNum = 0;
    crisis = 0;
    fadeNum = -1;
    puppetShow = 0;
    actEvent = -1;
    status = 0;
    bossEntry = -1;
    bossTscb = 0;
    camTscb = 0;
    holdTscb = 0;
}

/*
================
ccEvent::ClearCurrentOpen
================
*/
void ccEvent::ClearCurrentOpen()
{
    currentOpen.phase.phase = -1;
    currentOpen.phase.comp = -1;
    currentOpen.status.status = -1;
    currentOpen.scene.area = -1;
    currentOpen.scene.town = -1;
    currentOpen.scene.field = -1;
    currentOpen.scene.dungeon = -1;
    currentOpen.scene.floor = -1;
    currentOpen.scene.block = -1;
    currentOpen.flag.num = -1;
    currentOpen.openStatus.index = -1;
    currentOpen.openStatus.num = -1;
    currentOpen.openStatus.comp = -1;
    currentOpen.openStatusRangeFlag = 0;
}

/*
================
ccEvent::SetCurrentOpen
================
*/
short *ccEvent::SetCurrentOpen( short *tbl )
{
    short *eot = tbl + 1;
    short tag = *eot++;

    switch ( tag )
    {
    case 3:
    {
        ccEvPhase *eos = (ccEvPhase *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.phase.phase = eos->phase;
        currentOpen.phase.comp = eos->comp;
        break;
    }
    case 4:
    {
        ccEvGstatus *eos = (ccEvGstatus *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.status.status = eos->status;
        if ( eos->status != 5 )
        {
            currentOpen.scene.area = -1;
            currentOpen.scene.town = -1;
            currentOpen.scene.field = -1;
            currentOpen.scene.dungeon = -1;
            currentOpen.scene.floor = -1;
            currentOpen.scene.block = -1;
        }
        break;
    }
    case 6:
    {
        ccEvScene *eos = (ccEvScene *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.scene.area = eos->area;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = eos->field;
        currentOpen.scene.dungeon = eos->dungeon;
        currentOpen.scene.floor = eos->floor;
        currentOpen.scene.block = eos->block;
        break;
    }
    case 7:
    {
        ccEvTown *eos = (ccEvTown *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.scene.area = 0;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = -1;
        currentOpen.scene.dungeon = -1;
        currentOpen.scene.floor = -1;
        currentOpen.scene.block = -1;
        break;
    }
    case 8:
    {
        ccEvField *eos = (ccEvField *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.scene.area = 1;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = eos->field;
        currentOpen.scene.dungeon = -1;
        currentOpen.scene.floor = -1;
        currentOpen.scene.block = -1;
        break;
    }
    case 9:
    {
        ccEvDungeon *eos = (ccEvDungeon *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.scene.area = 2;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = eos->field;
        currentOpen.scene.dungeon = eos->dungeon;
        currentOpen.scene.floor = -1;
        currentOpen.scene.block = -1;
        break;
    }
    case 2:
    {
        ccEvFlagLocal *eos = (ccEvFlagLocal *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.flag.num = eos->num;
        break;
    }
    case 5:
    {
        ccEvPointNum *eos = (ccEvPointNum *)eot;
        eot = (short *)( eos + 1 );
        for ( int i = 0; i < 16; i++ )
        {
            ccEvPoint *p = &evPoint[i];
            if ( p->evnum == eos->num )
            {
                currentOpen.scene.floor = p->floor;
                currentOpen.scene.block = p->block;
                break;
            }
        }
        break;
    }
    case 10:
    {
        ccEvOpenStatus *eos = (ccEvOpenStatus *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.openStatus.index = eos->index;
        currentOpen.openStatus.num = eos->num;
        currentOpen.openStatus.comp = eos->comp;
        currentOpen.openStatusRangeFlag = 0;
        break;
    }
    case 11:
    {
        ccEvOpenStatus *eos = (ccEvOpenStatus *)eot;
        eot = (short *)( eos + 1 );
        currentOpen.openStatus.index = eos->index;
        currentOpen.openStatus.num = eos->num;
        currentOpen.openStatus.comp = eos->comp;
        currentOpen.openStatusRangeFlag = 1;
        break;
    }
    }
    return eot;
}

// invented name: counts the phase condition that holds; retail loads the phase
// once, before the comparison switch (CheckOpen)
static inline void ccEvCompPhase( int phase, ccEvPhase *eos, int &onum1 )
{
    switch ( eos->comp )
    {
    case 0:
        if ( phase == eos->phase )
        {
            onum1++;
        }
        break;
    case 1:
        if ( phase >= eos->phase )
        {
            onum1++;
        }
        break;
    case 2:
        if ( phase <= eos->phase )
        {
            onum1++;
        }
        break;
    }
}

/*
================
ccEvent::CheckCurrentOpen
================
*/
#ifdef NON_MATCHING // 001a7120 CheckCurrentOpen__7ccEventFi OPEN: 38 of 181 words, register/schedule: the member value (a3) and the game or save pointer (t0) swap registers
int ccEvent::CheckCurrentOpen( int grp )
{
    int ret = 0;
    int onum0 = 0;
    int onum1 = 0;
    int phase;
    ccEvScene *sc;
    int num;

    if ( currentOpen.phase.phase >= 0 )
    {
        onum0++;
        phase = eventMng->enablePhase;
        switch ( currentOpen.phase.comp )
        {
        case 0:
            if ( phase == currentOpen.phase.phase )
            {
                onum1++;
            }
            break;
        case 1:
            if ( phase >= currentOpen.phase.phase )
            {
                onum1++;
            }
            break;
        case 2:
            if ( phase <= currentOpen.phase.phase )
            {
                onum1++;
            }
            break;
        }
        if ( onum0 != onum1 )
        {
            return 0;
        }
    }
    if ( currentOpen.status.status >= 0 )
    {
        onum0++;
        if ( game->status == currentOpen.status.status )
        {
            onum1++;
        }
        if ( onum0 != onum1 )
        {
            return 0;
        }
    }
    if ( currentOpen.scene.area >= 0 )
    {
        onum0++;
        sc = &currentOpen.scene;
        if ( sc->area == game->area && ( sc->town < 0 || sc->town == game->town )
             && ( sc->field < 0 || sc->field == game->field ) && ( sc->dungeon < 0 || sc->dungeon == game->dungeon )
             && ( sc->floor < 0 || sc->floor == game->floor ) && ( sc->block < 0 || sc->block == game->block ) )
        {
            onum1++;
        }
        if ( onum0 != onum1 )
        {
            return 0;
        }
    }
    if ( currentOpen.flag.num >= 0 )
    {
        onum0++;
        if ( saveData->eventFlag[grp] & ( (long)1 << currentOpen.flag.num ) )
        {
            onum1++;
        }
        if ( onum0 != onum1 )
        {
            return 0;
        }
    }
    if ( currentOpen.openStatus.index >= 0 )
    {
        onum0++;
        num = saveData->eventStatus[currentOpen.openStatus.index];
        if ( !currentOpen.openStatusRangeFlag )
        {
            switch ( currentOpen.openStatus.comp )
            {
            case 0:
                if ( num == currentOpen.openStatus.num )
                {
                    onum1++;
                }
                break;
            case 1:
                if ( num >= currentOpen.openStatus.num )
                {
                    onum1++;
                }
                break;
            case 2:
                if ( num <= currentOpen.openStatus.num )
                {
                    onum1++;
                }
                break;
            }
            if ( onum0 != onum1 )
            {
                return 0;
            }
        }
        else
        {
            if ( num >= currentOpen.openStatus.num && num <= currentOpen.openStatus.comp )
            {
                onum1++;
            }
            if ( onum0 != onum1 )
            {
                return 0;
            }
        }
    }
    if ( onum0 == onum1 )
    {
        ret = 1;
    }
    return ret;
}
#endif

/*
================
ccEvent::CheckOpen
================
*/
#ifdef NON_MATCHING // 001a7400 CheckOpen__7ccEventFRPsiii OPEN: 288 of 1606 words, register/schedule: eos pointers, loop counters and item locals take other registers; retail masks ccCheckActiveObject to 8 bits, ours does not; 234 words with ccSaveData event flag, member, news and friendship accessors and ccGame::GetFloor
int ccEvent::CheckOpen( short * &eot, int grp, int ev, int lv )
{
    int ret = 0;
    int i;
    int onum0 = 0;
    int onum1 = 0;
    int tag;

    if ( ev >= 0 && lv > 0 )
    {
        onum0++;
        if ( CheckCurrentOpen( grp ) == 1 )
        {
            onum1++;
        }
    }
    for ( ;; )
    {
        tag = *eot++;
        if ( tag == 0 )
        {
            break;
        }
        switch ( tag )
        {
        case 1:
        {
            ccEvFlagGrp *eos = (ccEvFlagGrp *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->eventFlag[eos->grp] & ( (long)1 << 62 ) )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 2:
        {
            ccEvFlagLocal *eos = (ccEvFlagLocal *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->eventFlag[grp] & ( (long)1 << eos->num ) )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 3:
        {
            ccEvPhase *eos = (ccEvPhase *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    ccEvCompPhase( eventMng->enablePhase, eos, onum1 );
                }
            }
            break;
        }
        case 4:
        {
            ccEvGstatus *eos = (ccEvGstatus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( game->status == eos->status )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 5:
        {
            ccEvPointNum *eos = (ccEvPointNum *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    for ( i = 0; i < 16; i++ )
                    {
                        ccEvPoint *p = &evPoint[i];
                        if ( p->evnum == eos->num )
                        {
                            if ( p->floor == game->floor && p->block == game->GetBlock() )
                            {
                                onum1++;
                            }
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 6:
        {
            ccEvScene *eos = (ccEvScene *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( eos->area == game->GetArea() && eos->town == game->GetTown() && eos->field == game->GetField()
                         && eos->dungeon == game->GetDungeon() && eos->floor == game->floor && eos->block == game->GetBlock() )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 7:
        {
            ccEvTown *eos = (ccEvTown *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( game->area == 0 && eos->town == game->GetTown() )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 8:
        {
            ccEvField *eos = (ccEvField *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( game->area == 1 && eos->town == game->GetTown() && eos->field == game->GetField() )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 9:
        {
            ccEvDungeon *eos = (ccEvDungeon *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( game->area == 2 && eos->town == game->GetTown() && eos->field == game->GetField() && eos->dungeon == game->GetDungeon() )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 40:
        {
            ccEvRoom *eos = (ccEvRoom *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( eos->floor == game->floor && eos->block == game->GetBlock() )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 10:
        {
            ccEvOpenStatus *eos = (ccEvOpenStatus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    int num = saveData->GetEventStatus( eos->index );
                    switch ( eos->comp )
                    {
                    case 0:
                        if ( num == eos->num )
                        {
                            onum1++;
                        }
                        break;
                    case 1:
                        if ( num >= eos->num )
                        {
                            onum1++;
                        }
                        break;
                    case 2:
                        if ( num <= eos->num )
                        {
                            onum1++;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 11:
        {
            ccEvOpenStatus *eos = (ccEvOpenStatus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    int num = saveData->GetEventStatus( eos->index );
                    if ( num >= eos->num && num <= eos->comp )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 12:
        {
            ccEvAreaCode *eos = (ccEvAreaCode *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    EVENTAREA_INFO *info = worldman->GetEventAreaInfo( eos->code );
                    WORDPARAM *a = worldman->GetWordParamFromEvCode( eos->code, 0 );
                    WORDPARAM *b = worldman->GetWordParamFromEvCode( eos->code, 1 );
                    WORDPARAM *c = worldman->GetWordParamFromEvCode( eos->code, 2 );
                    if ( areaCodeSet[0] >= 0 && areaCodeSet[1] >= 0 && areaCodeSet[2] >= 0 )
                    {
                        if ( info->server == game->GetServer() )
                        {
                            if ( areaCodeSet[0] == a->ID && areaCodeSet[1] == b->ID && areaCodeSet[2] == c->ID )
                            {
                                if ( eos->except == 0 )
                                {
                                    onum1++;
                                }
                            }
                            else
                            {
                                if ( eos->except == 1 )
                                {
                                    onum1++;
                                }
                            }
                        }
                        else
                        {
                            if ( eos->except == 1 )
                            {
                                onum1++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 13:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( operateSet == 9 )
                    {
                        if ( ccCheckTarget( operateTarget ) )
                        {
                            ccCharBaseParam *bp = operateTarget->GetBaseParam();
                            if ( ( bp->type & ( 1 << eos->type ) ) && bp->id == eos->code )
                            {
                                onum1++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 14:
        {
            ccEvOperate *eos = (ccEvOperate *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( eos->except == 0 )
                    {
                        if ( eos->num == -1 )
                        {
                            if ( !( operate & ( 1 << operateSet ) ) )
                            {
                                onum1++;
                            }
                        }
                        else
                        {
                            if ( eos->num == operateSet )
                            {
                                onum1++;
                            }
                        }
                    }
                    else if ( eos->except == 1 )
                    {
                        if ( eos->num == -1 )
                        {
                            if ( operate & ( 1 << operateSet ) )
                            {
                                onum1++;
                            }
                        }
                        else
                        {
                            if ( operateSet != -1 && eos->num != operateSet )
                            {
                                onum1++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 15:
        {
            ccEvMarker *eos = (ccEvMarker *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    float pos[4];
                    float posP[4];
                    float posPl[4];
                    float dist;
                    float bounds;
                    switch ( game->area )
                    {
                    case 0:
                    {
                        ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                        sceVu0CopyVector( pos, dmy->pos );
                        break;
                    }
                    case 1:
                    case 2:
                    {
                        for ( int i = 0; i < 16; i++ )
                        {
                            ccEvPos *ep = &evPos[i];
                            if ( ep->posnum == eos->marker )
                            {
                                sceVu0CopyVector( pos, ep->pos );
                                break;
                            }
                        }
                        break;
                    }
                    }
                    ccTransPosW2P( posP, pos );
                    sceVu0CopyVector( posPl, plw.pw->posP );
                    dist = ccGetDist( posP, posPl );
                    bounds = 10.0f * (float)eos->bounds;
                    switch ( eos->comp )
                    {
                    case 0:
                        if ( dist == bounds )
                        {
                            onum1++;
                        }
                        break;
                    case 2:
                        if ( bounds >= dist )
                        {
                            onum1++;
                        }
                        break;
                    case 1:
                        if ( bounds <= dist )
                        {
                            onum1++;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 16:
        {
            ccEvSelect *eos = (ccEvSelect *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( msgNum == eos->num && msgSelect == eos->select )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 17:
        {
            ccEvBbs *eos = (ccEvBbs *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->GetBbsState( eos->thread, eos->msg ) == 3 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 18:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    int msg = saveData->GetMailState( eos->msg );
                    if ( msg != 4 && msg != 5 && msg != 6 )
                    {
                        break;
                    }
                    onum1++;
                }
            }
            break;
        }
        case 19:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->GetMailState( eos->msg ) == 4 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 20:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->GetMailState( eos->msg ) == 5 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 21:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->GetMailState( eos->msg ) == 6 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 22:
        {
            ccEvNews *eos = (ccEvNews *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->webnewsList[eos->news] == 3 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 23:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( eos->code == -1 )
                    {
                        if ( ccPartyManager.num >= 2 )
                        {
                            onum1++;
                        }
                    }
                    else
                    {
                        if ( ccPartyManager.CheckMemberID( eos->code ) != -1 )
                        {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 24:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( eos->code == -1 )
                    {
                        if ( ccPartyManager.num < 2 )
                        {
                            onum1++;
                        }
                    }
                    else
                    {
                        if ( ccPartyManager.CheckMemberID( eos->code ) == -1 )
                        {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 25:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( ccPartyManager.num == 2 && ccPartyManager.CheckMemberID( eos->code ) != -1 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 26:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    for ( int i = 1; i < 3; i++ )
                    {
                        int id = ccPartyManager.memberID[i];
                        if ( id != -1 && id != eos->code )
                        {
                            onum1++;
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 27:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->partyMemberCall & ( 1 << eos->code ) )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 28:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    ccEntryObj *lobj = 0;
                    int num = 0;
                    switch ( eos->type )
                    {
                    case 2:
                        for ( i = 0; i < 5; i++ )
                        {
                            if ( eos->code == ccSpcManager.GetID( i ) )
                            {
                                onum1++;
                                break;
                            }
                        }
                        break;
                    case 6:
                    case 5:
                        lobj = g_entCtrl->enHead;
                        num = g_entCtrl->enNum;
                        break;
                    case 20:
                        lobj = g_entCtrl->gimHead;
                        num = g_entCtrl->gimNum;
                        break;
                    case 7:
                        if ( bossEntry == eos->code && bossTscb && bossTscb->param[0] == 0 )
                        {
                            onum1++;
                        }
                        break;
                    }
                    if ( eos->type != 2 && eos->type != 7 )
                    {
                        int en = 0;
                        if ( num )
                        {
                            for ( i = 0; i < num; i++ )
                            {
                                ccCharBaseParam *bp = lobj->GetBaseParam();
                                if ( ( bp->type & ( 1 << eos->type ) ) && bp->id == eos->code )
                                {
                                    en++;
                                    break;
                                }
                                lobj = lobj->next;
                            }
                        }
                        if ( en )
                        {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 29:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    ccEntryObj *lobj = 0;
                    int num = 0;
                    switch ( eos->type )
                    {
                    case 6:
                    case 5:
                        lobj = g_entCtrl->enHead;
                        num = g_entCtrl->enNum;
                        break;
                    case 20:
                        lobj = g_entCtrl->gimHead;
                        num = g_entCtrl->gimNum;
                        break;
                    case 7:
                        if ( bossEntry == eos->code && bossTscb && bossTscb->param[0] != 0 )
                        {
                            onum1++;
                        }
                        break;
                    }
                    if ( eos->type != 7 )
                    {
                        int en = 0;
                        if ( num )
                        {
                            for ( i = 0; i < num; i++ )
                            {
                                ccCharBaseParam *bp = lobj->GetBaseParam();
                                if ( ( bp->type & ( 1 << eos->type ) ) && bp->id == eos->code )
                                {
                                    en++;
                                    break;
                                }
                                lobj = lobj->next;
                            }
                        }
                        if ( !en )
                        {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 30:
        {
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    int ret = 0;
                    if ( !ccCheckActiveObject() )
                    {
                        ret++;
                    }
                    if ( !ret )
                    {
                        ccEntryObj *lobj = g_entCtrl->gimHead;
                        for ( i = 0; i < g_entCtrl->gimNum; i++ )
                        {
                            if ( lobj->objFlag && ( lobj->GetType() & 0x100000 ) && lobj->cmndFlag != 1 )
                            {
                                ret++;
                                break;
                            }
                            lobj = lobj->next;
                        }
                    }
                    if ( !ret )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 31:
        {
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( g_entCtrl->enNum == 0 && g_entCtrl->mcNum == 0 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 32:
        {
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( ccMenu->CheckMenuType() == -1 )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 33:
        {
            ccEvItem *eos = (ccEvItem *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    int ret = 0;
                    ccItemList *il;
                    if ( eos->num == 0 && ( eos->comp == 2 || eos->comp == 0 ) )
                    {
                        il = saveData->GetItemList( eos->code );
                        for ( i = 0; i < 40; i++ )
                        {
                            if ( il->category == eos->category && il->id == eos->id )
                            {
                                ret++;
                                break;
                            }
                            il++;
                        }
                        if ( !eos->code && !ret )
                        {
                            char *imp = saveData->impItemList;
                            if ( eos->category == 15 && imp[eos->id] > 0 )
                            {
                                break;
                            }
                        }
                        if ( !ret )
                        {
                            onum1++;
                        }
                    }
                    else
                    {
                        il = saveData->GetItemList( eos->code );
                        for ( i = 0; i < 40; i++ )
                        {
                            if ( il->category == eos->category && il->id == eos->id )
                            {
                                switch ( eos->comp )
                                {
                                case 0:
                                    if ( il->num == eos->num )
                                    {
                                        ret++;
                                    }
                                    break;
                                case 1:
                                    if ( il->num >= eos->num )
                                    {
                                        ret++;
                                    }
                                    break;
                                case 2:
                                    if ( il->num <= eos->num )
                                    {
                                        ret++;
                                    }
                                    break;
                                }
                                break;
                            }
                            il++;
                        }
                        if ( !eos->code && !ret )
                        {
                            char *imp = saveData->impItemList;
                            if ( eos->category == 15 && imp[eos->id] > 0 )
                            {
                                switch ( eos->comp )
                                {
                                case 0:
                                    if ( eos->num == imp[eos->id] )
                                    {
                                        ret++;
                                    }
                                    break;
                                case 1:
                                    if ( imp[eos->id] >= eos->num )
                                    {
                                        ret++;
                                    }
                                    break;
                                case 2:
                                    if ( imp[eos->id] <= eos->num )
                                    {
                                        ret++;
                                    }
                                    break;
                                }
                            }
                        }
                        if ( ret )
                        {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 34:
        {
            ccEvOpenFriendship *eos = (ccEvOpenFriendship *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    int num = saveData->spcParam[eos->code].friendship;
                    switch ( eos->comp )
                    {
                    case 0:
                        if ( num == eos->num )
                        {
                            onum1++;
                        }
                        break;
                    case 1:
                        if ( num >= eos->num )
                        {
                            onum1++;
                        }
                        break;
                    case 2:
                        if ( num <= eos->num )
                        {
                            onum1++;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 35:
        {
            ccEvInput *eos = (ccEvInput *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( ccSys->pad[0].push & eos->pad )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 36:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    ccChar *ch = GetEnemy( eos->code );
                    if ( ch )
                    {
                        ccEnemyParam *ep = (ccEnemyParam *)ch->personality;
                        if ( ep->PPcount )
                        {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 37:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->CheckPartyMember( eos->code ) )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 38:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    if ( saveData->partyMemberSave & ( 1 << eos->code ) )
                    {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 39:
        {
            ccEvNumComp *eos = (ccEvNumComp *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( onum0 == onum1 )
                {
                    onum0++;
                    switch ( eos->comp )
                    {
                    case 0:
                        if ( volumeNum == eos->num )
                        {
                            onum1++;
                        }
                        break;
                    case 1:
                        if ( volumeNum >= eos->num )
                        {
                            onum1++;
                        }
                        break;
                    case 2:
                        if ( volumeNum <= eos->num )
                        {
                            onum1++;
                        }
                        break;
                    }
                }
            }
            break;
        }
        }
    }
    if ( onum0 == onum1 )
    {
        ret = 1;
    }
    return ret;
}
#endif

/*
================
ccEvent::Execute
================
*/
#ifdef NON_MATCHING // 001a8d20 Execute__7ccEventFRPsiii
int ccEvent::Execute( short * &eot, int grp, int ev, int lv )
{
    int t;                                   // a0
    ccChar *ch;                              // v0
    ccEvTarget *eos;                         // a1
    // int t;                                   // a0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvTarget *eos;                         // a1 (listed again: an inner block's local of the same name)
    ccEvSoundCtrl *snd;                      // v1
    int flg;                                 // v0
    NameEntry_Control *nameEntry;            // v0
    // ccEvTown *eos;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvNum *eos;                            // v1 (listed again: an inner block's local of the same name)
    ccEnemy *ene;                            // v0
    // ccEvMenuReq *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvExecFriendship *eos;                 // v1 (listed again: an inner block's local of the same name)
    ccTscb *tscb;                            // s0
    ccScFade *fd;                            // v0
    // ccEvFade *eos;                           // v1 (listed again: an inner block's local of the same name)
    int fn;                                  // v0
    // ccScFade *fd;                            // v0 (listed again: an inner block's local of the same name)
    // ccEvFade *eos;                           // v1 (listed again: an inner block's local of the same name)
    int dn;                                  // v0
    ccDummyPosRotChunk *dmy;                 // sp+232
    // ccEvMarker2Pos *eos;                     // s0 (listed again: an inner block's local of the same name)
    int tn;                                  // a0
    // ccEvTalkNum *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvAreaCodeAdd *eos;                    // v1 (listed again: an inner block's local of the same name)
    int num;                                 // v0
    // ccEvExecStatus *eos;                     // a1 (listed again: an inner block's local of the same name)
    // int num;                                 // v0 (listed again: an inner block's local of the same name)
    // ccEvExecStatus *eos;                     // a1 (listed again: an inner block's local of the same name)
    // ccEvExecStatus *eos;                     // a0 (listed again: an inner block's local of the same name)
    int j;                                   // s4
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    int i;                                   // s6
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    // int i;                                   // s6 (listed again: an inner block's local of the same name)
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    // int i;                                   // s6 (listed again: an inner block's local of the same name)
    // int j;                                   // s3 (listed again: an inner block's local of the same name)
    // int j;                                   // s3 (listed again: an inner block's local of the same name)
    int col;                                 // sp+208
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    // int j;                                   // s4 (listed again: an inner block's local of the same name)
    // int i;                                   // s6 (listed again: an inner block's local of the same name)
    int cnt;                                 // s3
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    ccEvMsgData *sm;                         // s4
    // ccEvPiroCol *eos;                        // s6 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvSpcCol *eos;                         // s4 (listed again: an inner block's local of the same name)
    // ccEvTarget *eos;                         // s0 (listed again: an inner block's local of the same name)
    ccEvPoint *p;                            // v0
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // ccEvPointNum *eos;                       // a0 (listed again: an inner block's local of the same name)
    // ccEvRoom *eos;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvRoomBan *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvRoomBan *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvTown *eos;                           // v1 (listed again: an inner block's local of the same name)
    EVENTAREA_INFO *info;                    // s0
    WORDPARAM *c;                            // v0
    WORDPARAM *b;                            // s0
    WORDPARAM *a;                            // s4
    // ccEvVirus *eos;                          // s3 (listed again: an inner block's local of the same name)
    float pos[4];                            // sp+1296
    // WORDPARAM *c;                            // v0 (listed again: an inner block's local of the same name)
    // WORDPARAM *b;                            // s3 (listed again: an inner block's local of the same name)
    // WORDPARAM *a;                            // s4 (listed again: an inner block's local of the same name)
    // ccEvAreaCodeAdd *eos;                    // s0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+1280 (listed again: an inner block's local of the same name)
    // ccEvSetPos *eos;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvSetPoint *eos;                       // v1 (listed again: an inner block's local of the same name)
    // ccEvOverlay *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvFrameRate *eos;                      // v1 (listed again: an inner block's local of the same name)
    // ccEvNum *eos;                            // v1 (listed again: an inner block's local of the same name)
    // ccEvChangeReq *eos;                      // v1 (listed again: an inner block's local of the same name)
    // ccEvScene *eos;                          // v1 (listed again: an inner block's local of the same name)
    int dtid;                                // a1
    char str1[8];                            // sp+1320
    char str0[64];                           // sp+1216
    // ccEvDtItem *eos;                         // s0 (listed again: an inner block's local of the same name)
    // ccSpcParam *ch;                          // a2 (listed again: an inner block's local of the same name)
    // ccEvAddGold *eos;                        // a1 (listed again: an inner block's local of the same name)
    // ccEvAddItem *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvAddItem *eos;                        // a0 (listed again: an inner block's local of the same name)
    ccChar *spc;                             // v0
    // ccEvAddItem *eos;                        // s0 (listed again: an inner block's local of the same name)
    // EVENTAREA_INFO *info;                    // v0 (listed again: an inner block's local of the same name)
    // ccEvAreaCodeAdd *eos;                    // s0 (listed again: an inner block's local of the same name)
    // EVENTAREA_INFO *info;                    // v0 (listed again: an inner block's local of the same name)
    // ccEvAreaCodeAdd *eos;                    // s0 (listed again: an inner block's local of the same name)
    // char str0[64];                           // sp+1152 (listed again: an inner block's local of the same name)
    // WORDPARAM *c;                            // s4 (listed again: an inner block's local of the same name)
    // WORDPARAM *b;                            // s6 (listed again: an inner block's local of the same name)
    // WORDPARAM *a;                            // sp+204 (listed again: an inner block's local of the same name)
    // EVENTAREA_INFO *info;                    // s3 (listed again: an inner block's local of the same name)
    // ccEvAreaCodeAdd *eos;                    // s0 (listed again: an inner block's local of the same name)
    // WORDPARAM *c;                            // s3 (listed again: an inner block's local of the same name)
    // WORDPARAM *b;                            // s4 (listed again: an inner block's local of the same name)
    // WORDPARAM *a;                            // s6 (listed again: an inner block's local of the same name)
    // EVENTAREA_INFO *info;                    // sp+200 (listed again: an inner block's local of the same name)
    // ccEvAreaCodeAdd *eos;                    // s0 (listed again: an inner block's local of the same name)
    int id;                                  // v0
    // ccEvMember *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // a1 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // a1 (listed again: an inner block's local of the same name)
    // char *str1;                              // s3 (listed again: an inner block's local of the same name)
    // char str0[64];                           // sp+1088 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // a1 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccEvMember *eos;                         // s0 (listed again: an inner block's local of the same name)
    // int t;                                   // a0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvAffect *eos;                         // s0 (listed again: an inner block's local of the same name)
    // int t;                                   // a0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvAffect *eos;                         // s0 (listed again: an inner block's local of the same name)
    float rot[4];                            // sp+1072
    ccEvPos *ep;                             // v0
    // int i;                                   // a0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // s0 (listed again: an inner block's local of the same name)
    // ccEvPcPos *eos;                          // s4 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvCondition *eos;                      // s0 (listed again: an inner block's local of the same name)
    float dirc;                              // sp+1344
    float post[4];                           // sp+1056
    // float pos[4];                            // sp+1040 (listed again: an inner block's local of the same name)
    // int t;                                   // v1 (listed again: an inner block's local of the same name)
    ccChar *tch;                             // s4
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcRotChar *eos;                      // s0 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcRot *eos;                          // s0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+1024 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcPosDirect *eos;                    // a0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+1008 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcPosDirect *eos;                    // s0 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // s3 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcPos *eos;                          // v0 (listed again: an inner block's local of the same name)
    float td;                                // $f20
    float tp[4];                             // sp+992
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // v1 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // s3 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcPos *eos;                          // s3 (listed again: an inner block's local of the same name)
    // int p;                                   // v0 (listed again: an inner block's local of the same name)
    ccEntryObj *lo;                          // s3
    // float rot[4];                            // sp+976 (listed again: an inner block's local of the same name)
    // float post[4];                           // sp+960 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+944 (listed again: an inner block's local of the same name)
    // int t;                                   // v1 (listed again: an inner block's local of the same name)
    // ccChar *tch;                             // s4 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvPcRotChar *eos;                      // s0 (listed again: an inner block's local of the same name)
    // int p;                                   // v0 (listed again: an inner block's local of the same name)
    // ccEntryObj *lo;                          // s3 (listed again: an inner block's local of the same name)
    // float rot[4];                            // sp+928 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvPcRot *eos;                          // s0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+912 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvPcPosDirect *eos;                    // s0 (listed again: an inner block's local of the same name)
    // float rot[4];                            // sp+896 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a0 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // s3 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // s0 (listed again: an inner block's local of the same name)
    // ccEvPcPos *eos;                          // s4 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    int code;                                // v0
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // int code;                                // v0 (listed again: an inner block's local of the same name)
    // int j;                                   // s0 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcAct *eos;                          // s4 (listed again: an inner block's local of the same name)
    // int code;                                // v0 (listed again: an inner block's local of the same name)
    // int code;                                // v0 (listed again: an inner block's local of the same name)
    // int j;                                   // a1 (listed again: an inner block's local of the same name)
    // ccEvPcAct *eos;                          // v0 (listed again: an inner block's local of the same name)
    float dist;                              // $f21
    // float rot;                               // $f20 (listed again: an inner block's local of the same name)
    // float post[4];                           // sp+880 (listed again: an inner block's local of the same name)
    // int t;                                   // a0 (listed again: an inner block's local of the same name)
    // ccChar *tch;                             // v0 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcMoveChar *eos;                     // s4 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a0 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // v0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+864 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcMoveMarker *eos;                   // s4 (listed again: an inner block's local of the same name)
    // float dist;                              // $f21 (listed again: an inner block's local of the same name)
    // float rot;                               // $f20 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+848 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcMoveRD *eos;                       // s4 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+832 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcMovePos *eos;                      // s0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+816 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcMovePos *eos;                      // s0 (listed again: an inner block's local of the same name)
    // int code;                                // v0 (listed again: an inner block's local of the same name)
    // int code;                                // v0 (listed again: an inner block's local of the same name)
    // int j;                                   // s6 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcAct *eos;                          // s0 (listed again: an inner block's local of the same name)
    // float dist;                              // $f21 (listed again: an inner block's local of the same name)
    // float rot;                               // $f20 (listed again: an inner block's local of the same name)
    // float post[4];                           // sp+800 (listed again: an inner block's local of the same name)
    // int t;                                   // a0 (listed again: an inner block's local of the same name)
    // ccChar *tch;                             // v0 (listed again: an inner block's local of the same name)
    // ccRtownPC *ch;                           // s3 (listed again: an inner block's local of the same name)
    // ccEvPcMoveChar *eos;                     // s0 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a0 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // v0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+784 (listed again: an inner block's local of the same name)
    // ccRtownPC *ch;                           // s0 (listed again: an inner block's local of the same name)
    // ccEvPcMoveMarker *eos;                   // s3 (listed again: an inner block's local of the same name)
    // float dist;                              // $f21 (listed again: an inner block's local of the same name)
    // float rot;                               // $f20 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+768 (listed again: an inner block's local of the same name)
    // ccRtownPC *ch;                           // s0 (listed again: an inner block's local of the same name)
    // ccEvPcMoveRD *eos;                       // s3 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+752 (listed again: an inner block's local of the same name)
    // ccRtownPC *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcMovePos *eos;                      // s0 (listed again: an inner block's local of the same name)
    // ccRtownPC *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccMerchan *ch;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvPcAct *eos;                          // s0 (listed again: an inner block's local of the same name)
    // int i;                                   // s3 (listed again: an inner block's local of the same name)
    ccEntryObj *lobj;                        // s0
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // ccEntryObj *lobj;                        // a0 (listed again: an inner block's local of the same name)
    ccEntryParam param;                      // sp+656
    // ccEvBossSmoke *eos;                      // s0 (listed again: an inner block's local of the same name)
    // int t;                                   // v0 (listed again: an inner block's local of the same name)
    // ccEvRadiator *eos;                       // s0 (listed again: an inner block's local of the same name)
    // ccEntryParam param;                      // sp+560 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // s3 (listed again: an inner block's local of the same name)
    // ccEvCamzInpChg *eos;                     // a0 (listed again: an inner block's local of the same name)
    ccEvCamz *lzp;                           // v0
    // ccEvCamzInpSet *eos;                     // s0 (listed again: an inner block's local of the same name)
    float lvec[4];                           // sp+544
    // ccEvCamz *lzp;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvCamzType *eos;                       // v1 (listed again: an inner block's local of the same name)
    // ccEvCamz *lzp;                           // v0 (listed again: an inner block's local of the same name)
    // ccEvCamzChg *eos;                        // s0 (listed again: an inner block's local of the same name)
    // float lvec[4];                           // sp+528 (listed again: an inner block's local of the same name)
    // ccEvCamz *lzp;                           // s3 (listed again: an inner block's local of the same name)
    // ccEvCamzSet *eos;                        // s0 (listed again: an inner block's local of the same name)
    // float lvec[4];                           // sp+512 (listed again: an inner block's local of the same name)
    // ccEvCamz *lzp;                           // v1 (listed again: an inner block's local of the same name)
    // int t;                                   // v0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvCamera *eos;                         // s0 (listed again: an inner block's local of the same name)
    ccMsgData m;                             // sp+480
    // ccEvMsgData *sm;                         // s0 (listed again: an inner block's local of the same name)
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    // ccMsgData m;                             // sp+448 (listed again: an inner block's local of the same name)
    // ccEvMsgData *sm;                         // s0 (listed again: an inner block's local of the same name)
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    // ccMsgData m;                             // sp+416 (listed again: an inner block's local of the same name)
    // ccEvMsgData *sm;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvCamChgCp *eos;                       // s0 (listed again: an inner block's local of the same name)
    // ccEvCamChgCp *eos;                       // v1 (listed again: an inner block's local of the same name)
    // ccEvCamSetCp *eos;                       // v1 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // v0 (listed again: an inner block's local of the same name)
    // ccEvCamChgVpMarker *eos;                 // a0 (listed again: an inner block's local of the same name)
    // ccEvCamChgVpChar *eos;                   // v1 (listed again: an inner block's local of the same name)
    // int t;                                   // v0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvCamChgVpChar *eos;                   // s0 (listed again: an inner block's local of the same name)
    // ccEvCamChgVpPos *eos;                    // v1 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // v0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+400 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpMarker *eos;                 // a0 (listed again: an inner block's local of the same name)
    // int t;                                   // v0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+384 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpChar *eos;                   // s0 (listed again: an inner block's local of the same name)
    // float pos[4];                            // sp+368 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpPos *eos;                    // v1 (listed again: an inner block's local of the same name)
    // ccEvPos *ep;                             // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // a1 (listed again: an inner block's local of the same name)
    // ccDummyPosRotChunk *dmy;                 // v0 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpMarker *eos;                 // a0 (listed again: an inner block's local of the same name)
    // int t;                                   // v0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpChar *eos;                   // s0 (listed again: an inner block's local of the same name)
    // int t;                                   // v0 (listed again: an inner block's local of the same name)
    // ccChar *ch;                              // v0 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpChar *eos;                   // s0 (listed again: an inner block's local of the same name)
    // ccEvCamSetVpPos *eos;                    // v1 (listed again: an inner block's local of the same name)
    // ccEvNews *eos;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvNews *eos;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvMail *eos;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvMailMemSave *eos;                    // a2 (listed again: an inner block's local of the same name)
    int vol;                                 // v0
    // int vol;                                 // v0 (listed again: an inner block's local of the same name)
    // ccEvMail *eos;                           // a1 (listed again: an inner block's local of the same name)
    // ccEvMail *eos;                           // v1 (listed again: an inner block's local of the same name)
    // ccEvBbs *eos;                            // v1 (listed again: an inner block's local of the same name)
    // ccEvBbs *eos;                            // v1 (listed again: an inner block's local of the same name)
    // ccEvBbs *eos;                            // v1 (listed again: an inner block's local of the same name)
    // ccEvDtList *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccEvDtList *eos;                         // v1 (listed again: an inner block's local of the same name)
    // ccEvAreaCode *eos;                       // v0 (listed again: an inner block's local of the same name)
    // ccEvAreaCode *eos;                       // v0 (listed again: an inner block's local of the same name)
    // ccEvTarget *eos;                         // v0 (listed again: an inner block's local of the same name)
    // ccEvTarget *eos;                         // v0 (listed again: an inner block's local of the same name)
    // ccEvOperate *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvOperate *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvOperate *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEvOperate *eos;                        // v1 (listed again: an inner block's local of the same name)
    // ccEntryObj *ch;                          // v0 (listed again: an inner block's local of the same name)
    // ccEvTarget *eos;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvEntryMc *eos;                        // v0 (listed again: an inner block's local of the same name)
    // ccEvEntry *eos;                          // v0 (listed again: an inner block's local of the same name)
    // ccEvStream *eos;                         // s0 (listed again: an inner block's local of the same name)
    ccLayer *msgLayer;                       // v0
    // ccEvMsgData *sm;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvMessage *eos;                        // s4 (listed again: an inner block's local of the same name)
    // ccLayer *msgLayer;                       // v0 (listed again: an inner block's local of the same name)
    // ccEvMsgData *sm;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvMessage *eos;                        // s4 (listed again: an inner block's local of the same name)
    // ccLayer *msgLayer;                       // v0 (listed again: an inner block's local of the same name)
    int dmr;                                 // v0
    int dmt;                                 // v0
    // ccMsgData m;                             // sp+336 (listed again: an inner block's local of the same name)
    // ccEvMsgData *sm;                         // s0 (listed again: an inner block's local of the same name)
    // ccEvMessage *eos;                        // s4 (listed again: an inner block's local of the same name)
    // ccEvWait *eos;                           // s0 (listed again: an inner block's local of the same name)
    // ccEvFlagLocal *eos;                      // v1 (listed again: an inner block's local of the same name)
    // ccEvFlagLocal *eos;                      // v1 (listed again: an inner block's local of the same name)
    int ig;                                  // v0
    // ccEvFlagGrp *eos;                        // v1 (listed again: an inner block's local of the same name)
    int tag;                                 // v0
    int fset;                                // sp+176
    int ret;                                 // v0
    // int i;                                   // v0 (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
ccEvent::MenuBan
================
*/
#ifdef NON_MATCHING // 001b2460 MenuBan__7ccEventFv OPEN: 5 of 88 words, register/schedule: the menu and the constants swap registers; 0 words with SetForbid/SetTargetForbid/SetPanel/SetMap setters in menu.h
void ccEvent::MenuBan()
{
    int i;

    puppetShow = 1;
    dneFlag = 1;
    normalCamID = checkCameraID();
    ccMenu->Forbid();
    ccMenu->targetForbid = 1;
    ccMenu->panelStatus = 0;
    ccMenu->mapStatus = 0;
    ccStoreSpcCondition();
    for ( i = 0; i < 3; i++ )
    {
        ccSpcChar *ch = (ccSpcChar *)ccGetPartyChar( i );
        if ( ch )
        {
            spcMode[i] = ch->ai->manualSW;
            ch->ManualModeAI( 1 );
            ch->ai->SetRemoteCmd( 0 );
        }
    }
    ccSpcConditionEffectOFF();
    for ( i = 0; i < 5; i++ )
    {
        ccSpcChar *ch = ccSpcManager.registry[i].charPtr;
        if ( ch )
        {
            ccDeleteCmnd( ch );
            ch->ClearCondition( (ccSpcParam *)ch->personality );
            ch->transDist = 0;
        }
    }
}
#endif

/*
================
ccEvent::MenuClr
================
*/
#ifdef NON_MATCHING // 001b25c0 MenuClr__7ccEventFv OPEN: 5 of 122 words, register/schedule: the menu and the constants swap registers; 0 words with SetForbid/SetTargetForbid/SetPanel/SetMap setters in menu.h
void ccEvent::MenuClr()
{
    int i;

    puppetShow = 0;
    dneFlag = 0;
    ccMenu->forbid = 0;
    ccMenu->targetForbid = 0;
    ccMenu->panelStatus = 1;
    ccMenu->mapStatus = 1;
    for ( i = 0; i < 5; i++ )
    {
        ccSpcChar *ch = ccSpcManager.registry[i].charPtr;
        if ( ch )
        {
            if ( ch->actNum != 14 )
            {
                ccEntryCmnd( ch );
            }
            ccRestoreSpcCondition( ch );
            ch->ConditionAdjustment();
            ch->transDist = 1;
            ch->skillID = 0;
            ch->skillStatus = 0;
        }
    }
    for ( i = 0; i < 3; i++ )
    {
        ccSpcChar *ch = (ccSpcChar *)ccGetPartyChar( i );
        if ( ch )
        {
            if ( game->GetArea() == 0 )
            {
                if ( spcMode[i] )
                {
                    ch->ManualModeAI( 1 );
                }
                else
                {
                    ch->ai->manualSW = 0;
                }
                if ( i == 0 )
                {
                    ch->ai->manualSW = 0;
                }
            }
            else
            {
                ch->ai->manualSW = 0;
            }
        }
    }
    ccSpcConditionEffectON();
    menuClrWait = 2;
}
#endif

/*
================
ccEvent::DispInfo
================
*/
void ccEvent::DispInfo( char *str0, char *str1, char *str2 )
{
    ccLayer *msgLayer;
    int i;

    i = eventMng->enablePhase;
    if ( i >= 4 )
    {
        i = game->status;
        if ( i == 2 || i == 3 )
        {
            while ( dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7 )
            {
                ccBreathThread( 1 );
            }
            if ( dtMenu->menu == -1 )
            {
                dtMenu->openReqNum = 7;
            }
            ccMsg->ChangeInfo( str0, str1, str2, 0, -1, -1 );
            ccBreathThread( 5 );
            while ( !ccMsg->Check( 0 ) )
            {
                ccBreathThread( 1 );
            }
            ccMsg->Close();
            dtMenu->SetExternFlag( 1 );
        }
        else
        {
            while ( ccMenu->CheckMenuType() != -1 )
            {
                ccBreathThread( 1 );
            }
            ccMsg->ChangeInfo( str0, str1, str2, 0, -1, -1 );
            ccBreathThread( 5 );
            while ( !ccMsg->Check( 0 ) )
            {
                ccBreathThread( 1 );
            }
            ccMsg->Close();
        }
        ccBreathThread( 10 );
    }
    else
    {
        msgLayer = new ccLayer( 242, 0 );
        msgLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 6.0f / 7.0f );
        ccInitMenuWindow( msgLayer );
        ccMsg = new ccMessage;
        ccMsg->layer = msgLayer;
        ccMsg->ChangeInfo( str0, str1, str2, 0, -1, -1 );
        for ( i = 0; i < 10; i++ )
        {
            ccBreathThread( 1 );
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
        while ( !ccMsg->Check( 0 ) )
        {
            ccBreathThread( 1 );
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
        for ( i = 0; i < 8; i++ )
        {
            ccBreathThread( 1 );
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
        ccBreathThread( 2 );
        delete ccMsg;
        delete menuWin;
        delete msgLayer;
    }
}

/*
================
ccEvent::GetSpc
================
*/
ccSpcChar *ccEvent::GetSpc( int code )
{
    ccSpcChar *ch = 0;

    if ( code >= 0 )
    {
        for ( int i = 0; i < 5; i++ )
        {
            if ( ccSpcManager.registry[i].id == code )
            {
                ch = ccSpcManager.registry[i].charPtr;
                break;
            }
        }
    }
    else
    {
        int n = -code;
        if ( ccPartyManager.memberID[n] >= 0 )
        {
            for ( int i = 0; i < 5; i++ )
            {
                if ( ccSpcManager.registry[i].id == ccPartyManager.memberID[n] )
                {
                    ch = ccSpcManager.registry[i].charPtr;
                    break;
                }
            }
        }
    }
    return ch;
}

/*
================
ccEvent::GetNpc
================
*/
ccEntryObj *ccEvent::GetNpc( int code )
{
    ccEntryObj *ch = g_entCtrl->npcHead;
    ccEntryObj *ret = 0;
    int t;

    if ( code == 29 || code == 158 )
    {
        t = 16;
    }
    else
    {
        t = 8;
    }
    for ( int i = 0; i < g_entCtrl->npcNum; i++ )
    {
        if ( ( ch->GetType() & t ) && code == ch->GetBaseParam()->id )
        {
            ret = ch;
            break;
        }
        ch = ch->next;
    }
    return ret;
}

/*
================
ccEvent::GetEnemy
================
*/
ccEntryObj *ccEvent::GetEnemy( int code )
{
    ccEntryObj *ch = g_entCtrl->enHead;
    ccEntryObj *ret = 0;

    for ( int i = 0; i < g_entCtrl->enNum; i++ )
    {
        if ( ( ch->GetType() & 0x60 ) && code == ch->GetBaseParam()->id )
        {
            ret = ch;
            break;
        }
        ch = ch->next;
    }
    return ret;
}

/*
================
ccEvent::AddTarget
================
*/
int ccEvent::AddTarget( ccEvTarget *e )
{
    int ret = -1;

    for ( int i = 0; i < 16; i++ )
    {
        ccEvTarget *t = &target[i];
        if ( t->type == e->type && t->code == e->code )
        {
            return ret;
        }
    }
    for ( int i = 0; i < 16; i++ )
    {
        ccEvTarget *t = &target[i];
        if ( t->type == -1 )
        {
            t->type = e->type;
            t->code = e->code;
            ret = 0;
            break;
        }
    }
    return ret;
}

/*
================
ccEvent::DelTarget
================
*/
void ccEvent::DelTarget( ccEvTarget *e )
{
    for ( int i = 0; i < 16; i++ )
    {
        ccEvTarget *t = &target[i];
        if ( t->type == e->type && t->code == e->code )
        {
            t->type = -1;
            t->code = -1;
            break;
        }
    }
}

/*
================
ccEvent::AddEntry
================
*/
int ccEvent::AddEntry( ccEvEntry *e )
{
    int ret = -1;

    for ( int i = 0; i < 16; i++ )
    {
        ccEvEntry *ent = &entry[i];
        if ( ent->type == -1 )
        {
            ent->type = e->type;
            ent->code = e->code;
            ent->marker = e->marker;
            ent->param = e->param;
            ret = 0;
            break;
        }
    }
    return ret;
}

/*
================
ccEvent::AddEntryMc
================
*/
int ccEvent::AddEntryMc( ccEvEntryMc *e )
{
    int ret = -1;

    for ( int i = 0; i < 16; i++ )
    {
        ccEvEntryMc *ent = &entryMc[i];
        if ( ent->type == -1 )
        {
            ent->type = e->type;
            ent->code = e->code;
            ent->marker = e->marker;
            ent->param = e->param;
            ret = 0;
            break;
        }
    }
    return ret;
}

/*
================
ccEvent::AddAreaCode
================
*/
void ccEvent::AddAreaCode( ccEvAreaCode *e )
{
    for ( int i = 0; i < 16; i++ )
    {
        ccEvAreaCode *ac = &areaCode[i];
        if ( ac->code == e->code && ac->except == e->except )
        {
            return;
        }
    }
    for ( int i = 0; i < 16; i++ )
    {
        ccEvAreaCode *ac = &areaCode[i];
        if ( ac->code < 0 )
        {
            ac->code = e->code;
            ac->except = e->except;
            break;
        }
    }
}

/*
================
ccEvent::DelAreaCode
================
*/
void ccEvent::DelAreaCode( ccEvAreaCode *e )
{
    for ( int i = 0; i < 16; i++ )
    {
        if ( areaCode[i].code == e->code && areaCode[i].except == e->except )
        {
            ccEvAreaCode *ent = &areaCode[i];
            ent->code = -1;
            ent->except = -1;
        }
    }
}

/*
================
ccEvent::CheckAreaCode
================
*/
#ifdef NON_MATCHING // 001b3100 CheckAreaCode__7ccEventFsss OPEN: 12 of 123 words, register/schedule: the four word codes take a0, a2, a3, t0 in another order
int ccEvent::CheckAreaCode( short c0, short c1, short c2 )
{
    int ret;

    areaCodeSet[0] = c0;
    areaCodeSet[1] = c1;
    areaCodeSet[2] = c2;
    ret = 1;
    for ( int i = 0; i < 16; i++ )
    {
        ccEvAreaCode *t = &areaCode[i];
        int sv = -1;
        int cc = -1;
        int bc = -1;
        int ac = -1;
        if ( t->code >= 0 )
        {
            EVENTAREA_INFO *info = worldman->GetEventAreaInfo( t->code );
            WORDPARAM *a = worldman->GetWordParamFromEvCode( t->code, 0 );
            WORDPARAM *b = worldman->GetWordParamFromEvCode( t->code, 1 );
            WORDPARAM *c = worldman->GetWordParamFromEvCode( t->code, 2 );
            ac = a->ID;
            bc = b->ID;
            cc = c->ID;
            sv = info->server;
        }
        if ( t->except == 0 )
        {
            if ( ac == c0 && bc == c1 && cc == c2 && sv == game->server )
            {
                ret = 0;
            }
        }
        else if ( t->except == 1 )
        {
            if ( ac != c0 || bc != c1 || cc != c2 || sv != game->server )
            {
                ret = 0;
            }
        }
    }
    return ret;
}
#endif

/*
================
ccEvent::CheckOperate
================
*/
#ifdef NON_MATCHING // 001b32f0 CheckOperate__7ccEventFii OPEN: 5 of 56 words, register/schedule: the base parameters (a3) and the target (t0) swap registers
int ccEvent::CheckOperate( int num, int flag )
{
    int ret = 1;

    if ( num >= 0 )
    {
        if ( flag == 0 && operateSet < 0 )
        {
            operateSet = num;
        }
        if ( operate != 0 && ( operate & ( 1 << num ) ) )
        {
            ret = 0;
        }
        if ( num == 9 && cmndTarget != 0 )
        {
            operateTarget = cmndTarget;
            ccCharBaseParam *b = operateTarget->GetBaseParam();
            for ( int i = 0; i < 16; i++ )
            {
                ccEvTarget *t = &target[i];
                if ( ( b->type & ( 1 << t->type ) ) && b->id == t->code )
                {
                    ret = 0;
                    break;
                }
            }
        }
    }
    return ret;
}
#endif

/*
================
ccEvent::AddOperate
================
*/
void ccEvent::AddOperate( int num, int except, int sf )
{
    // retail truncates both bounds of the operation range to a signed byte
    int m0 = (char)( sf ? 19 : 0 );
    int m1 = (char)( sf ? 29 : 18 );

    if ( except == 0 )
    {
        if ( num < 0 )
        {
            for ( int i = m0; i < m1; i++ )
            {
                operate |= 1 << i;
            }
        }
        else
        {
            operate |= 1 << num;
        }
    }
    else
    {
        for ( int i = m0; i < m1; i++ )
        {
            if ( num != i )
            {
                operate |= 1 << i;
            }
        }
    }
}

/*
================
ccEvent::DelOperate
================
*/
void ccEvent::DelOperate( int num, int except, int sf )
{
    // retail truncates both bounds of the operation range to a signed byte
    int m0 = (char)( sf ? 19 : 0 );
    int m1 = (char)( sf ? 29 : 18 );

    if ( except == 0 )
    {
        if ( num < 0 )
        {
            for ( int i = m0; i < m1; i++ )
            {
                operate &= ~( 1 << i );
            }
        }
        else
        {
            operate &= ~( 1 << num );
        }
    }
    else
    {
        for ( int i = m0; i < m1; i++ )
        {
            if ( num != i )
            {
                operate &= ~( 1 << i );
            }
        }
    }
}

/*
================
ccEvent::SetEventPos
================
*/
void ccEvent::SetEventPos( int floor, int block, int posnum, float dirc, float *pos )
{
    for ( int i = 0; i < 16; i++ )
    {
        ccEvPos *ep = &evPos[i];
        if ( ep->posnum < 0 )
        {
            ep->floor = floor;
            ep->block = block;
            ep->posnum = posnum;
            ep->dirc = dirc;
            sceVu0CopyVector( ep->pos, pos );
            ep->pos[3] = 1.0f;
            break;
        }
    }
}

/*
================
ccEvent::SetEventPoint
================
*/
void ccEvent::SetEventPoint( int floor, int block, int evnum )
{
    for ( int i = 0; i < 16; i++ )
    {
        ccEvPoint *ep = &evPoint[i];
        if ( ep->evnum < 0 )
        {
            ep->floor = floor;
            ep->block = block;
            ep->evnum = evnum;
            break;
        }
    }
}

/*
================
ccEvent::CamCtrl
================
*/
#ifdef NON_MATCHING // 001b3680 CamCtrl__7ccEventFv OPEN: 982 of 1086 words, register/schedule: retail reloads the enemy parameter in the inlined enemy search (charType 0x60 branch)
void ccEvent::CamCtrl()
{
    short dv;
    short r1;
    short r0;
    short tr1;

    if ( cam.vpCtrl == 8 )
    {
        CamzCtrl();
    }
    else if ( cam.vpCtrl == 9 )
    {
        CamzInpCtrl();
    }
    else
    {
        struct S
        {
            float pos[4];
            float view[4];
            float rot[4];
            float m[4][4];
        };
        S *s;

        s = (S *)ccSpadAlloc( sizeof( S ) );
        if ( cam.vpCtrl == 1 )
        {
            ccChar *ch = 0;
            int t = 1 << cam.charType;
            if ( t & 0x4 )
            {
                ch = GetSpc( cam.charID );
            }
            else if ( t & 0x18 )
            {
                ch = GetNpc( cam.charID );
            }
            else if ( t & 0x60 )
            {
                ch = GetEnemy( cam.charID );
            }
            else
            {
                ch = ccCheckTargetTypeId( t, cam.charID );
            }
            if ( !ch )
            {
                ch = ccGetPartyChar( 0 );
            }
            sceVu0CopyVector( cam.vpTarget, ch->pos );
            cam.vpTarget[2] += cam.height;
        }
        if ( cam.vpRate != 0.0f )
        {
            sceVu0SubVector( s->view, cam.vpTarget, cam.vp );
            float r = cam.vpRate;
            s->view[0] /= r;
            s->view[1] /= r;
            s->view[2] /= r;
            sceVu0AddVector( cam.vp, cam.vp, s->view );
            cam.vp[3] = 1.0f;
            cam.vpRate -= 1.0f;
            if ( cam.vpRate < 0.0f )
            {
                cam.vpRate = 0.0f;
            }
        }
        else
        {
            sceVu0CopyVector( cam.vp, cam.vpTarget );
        }
        sceVu0CopyVector( s->view, cam.vp );
        cameraSetView( s->view, camID );
        switch ( cam.cpCtrl )
        {
        case 0:
        case 1:
            break;
        case 3:
            cam.rotTarget[1] += RAD2DEG( cam.cpRate );
            cam.rot[0] = DEG2RAD( cam.rotTarget[0] );
            cam.rot[1] = DEG2RAD( cam.rotTarget[1] );
            cam.dist = cam.distTarget;
            break;
        case 2:
            if ( cam.cpRate != 0.0f )
            {
                s->rot[0] = DEG2RAD( cam.rotTarget[0] ) - cam.rot[0];
                if ( s->rot[0] > PI )
                {
                    s->rot[0] = -( PI * 2 - s->rot[0] );
                }
                else if ( s->rot[0] < -PI )
                {
                    s->rot[0] = PI * 2 + s->rot[0];
                }
                s->rot[1] = DEG2RAD( cam.rotTarget[1] ) - cam.rot[1];
                if ( s->rot[1] > PI )
                {
                    s->rot[1] = -( PI * 2 - s->rot[1] );
                }
                else if ( s->rot[1] < -PI )
                {
                    s->rot[1] = PI * 2 + s->rot[1];
                }
                s->rot[2] = cam.distTarget - cam.dist;
                float r = cam.cpRate;
                s->rot[0] /= r;
                s->rot[1] /= r;
                s->rot[2] /= r;
                cam.rot[0] += s->rot[0];
                if ( s->rot[0] > PI / 2 )
                {
                    s->rot[0] = -( PI - s->rot[0] );
                }
                else if ( s->rot[0] < PI / 2 )
                {
                    s->rot[0] = PI + s->rot[0];
                }
                cam.rot[1] += s->rot[1];
                if ( s->rot[1] > PI / 2 )
                {
                    s->rot[1] = -( PI - s->rot[1] );
                }
                else if ( s->rot[1] < PI / 2 )
                {
                    s->rot[1] = PI + s->rot[1];
                }
                cam.dist += s->rot[2];
                cam.cpRate -= 1.0f;
                if ( cam.cpRate < 0.0f )
                {
                    cam.cpRate = 0.0f;
                }
            }
            else
            {
                cam.rot[0] = DEG2RAD( cam.rotTarget[0] );
                cam.rot[1] = DEG2RAD( cam.rotTarget[1] );
                cam.dist = cam.distTarget;
            }
            break;
        case 5:
            if ( camCtrlType != 0 )
            {
                short pow = 0;

                if ( ccSys->pad[0].direct & 8 )
                {
                    if ( ccSys->pad[0].pow[9] > 10 )
                    {
                        pow += ( ccSys->pad[0].pow[9] - 10 ) * 2 + 0x180;
                    }
                    else if ( ccSys->pad[0].pow[9] == 0 )
                    {
                        pow += 500;
                    }
                }
                if ( ccSys->pad[0].direct & 4 )
                {
                    if ( ccSys->pad[0].pow[8] > 10 )
                    {
                        pow += -0x180 - ( ccSys->pad[0].pow[8] - 10 ) * 2;
                    }
                    else if ( ccSys->pad[0].pow[8] == 0 )
                    {
                        pow += -500;
                    }
                }
                if ( camRevLR != 0 )
                {
                    pow = -pow;
                }
                cam.rot[1] = DEG2RAD( pow + RAD2DEG( cam.rot[1] ) );
                cam.rot[0] = DEG2RAD( 0x5e8 );
            }
            else
            {
                short pow;

                pow = 2.0f * sinf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
                if ( camRevLR != 0 )
                {
                    pow = -pow;
                }
                cam.rot[1] = DEG2RAD( RAD2DEG( cam.rot[1] ) - pow );
                pow = 2.0f * cosf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
                if ( camRevUD != 0 )
                {
                    pow = -pow;
                }
                short r = RAD2DEG( cam.rot[0] );
                r -= pow;
                if ( r < 0x7fff && r > 0x1fff )
                {
                    r = 0x1fff;
                }
                if ( r < 896 )
                {
                    r = 896;
                }
                cam.rot[0] = DEG2RAD( r );
            }
            break;
        case 6:
            if ( camCtrlType != 0 )
            {
                short pow = 0;

                if ( ccSys->pad[0].direct & 8 )
                {
                    if ( ccSys->pad[0].pow[9] > 10 )
                    {
                        pow += ( ccSys->pad[0].pow[9] - 10 ) * 2 + 0x180;
                    }
                    else if ( ccSys->pad[0].pow[9] == 0 )
                    {
                        pow += 500;
                    }
                }
                if ( ccSys->pad[0].direct & 4 )
                {
                    if ( ccSys->pad[0].pow[8] > 10 )
                    {
                        pow += -0x180 - ( ccSys->pad[0].pow[8] - 10 ) * 2;
                    }
                    else if ( ccSys->pad[0].pow[8] == 0 )
                    {
                        pow += -500;
                    }
                }
                if ( camRevLR != 0 )
                {
                    pow = -pow;
                }
                cam.rot[1] = DEG2RAD( pow + RAD2DEG( cam.rot[1] ) );
                cam.rot[0] = DEG2RAD( 0x5e8 );

                float powUD = ccSys->pad[0].powR * cosf( ccSys->pad[0].dircR );
                if ( fabs( powUD ) > 64.0 )
                {
                    if ( powUD > 0.0f )
                    {
                        powUD -= 32.0f;
                    }
                    else
                    {
                        powUD += 32.0f;
                    }
                    powUD *= 0.4f;
                    if ( camRevUD != 0 )
                    {
                        powUD = -powUD;
                    }
                    cam.dist += powUD;
                }
            }
            else
            {
                short pow;

                pow = 2.0f * sinf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
                if ( camRevLR != 0 )
                {
                    pow = -pow;
                }
                cam.rot[1] = DEG2RAD( RAD2DEG( cam.rot[1] ) - pow );
                pow = 2.0f * cosf( ccSys->pad[0].dircR ) * ccSys->pad[0].powR;
                if ( camRevUD != 0 )
                {
                    pow = -pow;
                }
                short r = RAD2DEG( cam.rot[0] );
                r -= pow;
                if ( r < 0x7fff && r > 0x1fff )
                {
                    r = 0x1fff;
                }
                if ( r < 896 )
                {
                    r = 896;
                }
                cam.rot[0] = DEG2RAD( r );
                if ( ccSys->pad[0].direct & saveData->assignPADcamIn )
                {
                    float pow = 30.0f;

                    if ( ccSys->pad[0].pow[9] > 0x80 )
                    {
                        pow += 0.75f * (float)( ccSys->pad[0].pow[9] - 0x80 );
                    }
                    else if ( ccSys->pad[0].pow[9] == 0 )
                    {
                        pow += 95.25f;
                    }
                    cam.dist -= pow;
                }
                if ( ccSys->pad[0].direct & saveData->assignPADcamOut )
                {
                    float pow = 30.0f;

                    if ( ccSys->pad[0].pow[11] > 0x80 )
                    {
                        pow += 0.75f * (float)( ccSys->pad[0].pow[11] - 0x80 );
                    }
                    else if ( ccSys->pad[0].pow[11] == 0 )
                    {
                        pow += 95.25f;
                    }
                    cam.dist += pow;
                }
            }
            if ( cam.dist < 280.0f )
            {
                cam.dist = 280.0f;
            }
            if ( cam.dist > 1950.0f )
            {
                cam.dist = 1950.0f;
            }
            break;
        case 7:
            sceVu0CopyVector( s->rot, plw.pw->dirc );
            tr1 = RAD2DEG( s->rot[2] );
            r0 = RAD2DEG( cam.rot[0] );
            r1 = RAD2DEG( cam.rot[1] );
            dv = tr1 - r1;
            if ( abs( dv ) > 0x5000 )
            {
                if ( dv > 0 )
                {
                    dv = 0x5000;
                }
                else
                {
                    dv = -0x5000;
                }
            }
            if ( abs( dv ) < 128 )
            {
                if ( dv > 0 )
                {
                    dv = 128;
                }
                else
                {
                    dv = -128;
                }
            }
            r1 += (short)( dv >> 2 );
            if ( abs( tr1 - r1 ) <= 32 )
            {
                r1 = tr1;
            }
            r0 += (short)( ( 0x5e8 - r0 ) >> 2 );
            if ( abs( 0x5e8 - r0 ) < 128 )
            {
                r0 = 0x5e8;
            }
            cam.rot[0] = DEG2RAD( r0 );
            cam.rot[1] = DEG2RAD( r1 );
            if ( fabs( 970.0f - cam.dist ) < 4.0 )
            {
                cam.dist = 970.0f;
            }
            cam.dist += 0.25f * ( 970.0f - cam.dist );
            break;
        }
        if ( cam.cpCtrl != 4 )
        {
            ccVu0ClearVector( s->pos );
            s->pos[1] = cam.dist;
            sceVu0UnitMatrix( s->m );
            sceVu0RotMatrixX( s->m, s->m, cam.rot[0] );
            sceVu0RotMatrixZ( s->m, s->m, cam.rot[1] );
            sceVu0ApplyMatrix( s->pos, s->m, s->pos );
            sceVu0AddVector( s->pos, s->view, s->pos );
            cameraSetPos( s->pos, camID );
        }
        sceVu0CopyVector( cam.cp, s->pos );
        cameraGetRot( s->rot, camID );
        cameraSetRot( s->rot, camID );
        ccSys->spadAdrs = (unsigned int)s;
    }
}
#endif

/*
================
ccEvent::CamzCtrl
================
*/
void ccEvent::CamzCtrl()
{
    struct S
    {
        float pos[4];
        float view[4];
    };
    ccEvCamz *lzp;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    lzp = &cam.zcam[0];
    if ( lzp->rate )
    {
        CamzMovMain( lzp );
    }
    else
    {
        sceVu0CopyVector( lzp->now, lzp->target );
    }
    sceVu0CopyVector( s->view, lzp->now );
    cameraSetView( s->view, camID );
    sceVu0CopyVector( cam.vp, lzp->now );
    lzp = &cam.zcam[1];
    if ( lzp->rate )
    {
        CamzMovMain( lzp );
    }
    else
    {
        sceVu0CopyVector( lzp->now, lzp->target );
    }
    sceVu0CopyVector( s->pos, lzp->now );
    cameraSetPos( s->pos, camID );
    sceVu0CopyVector( cam.cp, lzp->now );
    cameraGetRot( s->pos, camID );
    cameraSetRot( s->pos, camID );
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccEvent::CamzMovMain
================
*/
#ifdef NON_MATCHING // 001b48e0 CamzMovMain__7ccEventFP8ccEvCamz MATCH-PENDING: R17, byte-exact with a local `rate` the debug info does not record (retail keeps lzp->rate in f21 across the vector calls)
void ccEvent::CamzMovMain( ccEvCamz *lzp )
{
    struct S
    {
        float pos[4];
    };
    S *s;
    float lper;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    if ( lzp->cnt < lzp->rate )
    {
        lzp->cnt += 1.0f;
    }
    const float rate = lzp->rate;
    lper = lzp->cnt / rate;
    switch ( lzp->spdType )
    {
    case 0:
    case 1:
    default:
        sceVu0SubVector( s->pos, lzp->target, lzp->now );
        s->pos[0] /= rate;
        s->pos[1] /= rate;
        s->pos[2] /= rate;
        sceVu0AddVector( lzp->now, lzp->now, s->pos );
        lzp->now[3] = 1.0f;
        if ( lzp->spdType != 1 )
        {
            lzp->rate -= 1.0f;
            if ( lzp->rate < 0.0f )
            {
                lzp->rate = 0.0f;
            }
        }
        break;
    case 2:
        lper = sinf( PI * ( 0.5f * lper ) );
        sceVu0SubVector( s->pos, lzp->target, lzp->start );
        s->pos[0] *= lper;
        s->pos[1] *= lper;
        s->pos[2] *= lper;
        sceVu0AddVector( lzp->now, lzp->start, s->pos );
        lzp->now[3] = 1.0f;
        break;
    case 3:
        sceVu0SubVector( s->pos, lzp->target, lzp->start );
        s->pos[0] *= lper;
        s->pos[1] *= lper;
        s->pos[2] *= lper;
        sceVu0AddVector( lzp->now, lzp->start, s->pos );
        lzp->now[3] = 1.0f;
        break;
    }
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccEvent::CamzInpCtrl
================
*/
void ccEvent::CamzInpCtrl()
{
    struct S
    {
        float pos[4];
        float view[4];
    };
    ccEvCamz *lzp;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    lzp = &cam.zcam[0];
    if ( lzp->rate )
    {
        CamzInpMain( lzp );
    }
    else
    {
        sceVu0CopyVector( lzp->now, lzp->target );
    }
    sceVu0CopyVector( s->view, lzp->now );
    cameraSetView( s->view, camID );
    sceVu0CopyVector( cam.vp, lzp->now );
    lzp = &cam.zcam[1];
    if ( lzp->rate )
    {
        CamzInpMain( lzp );
    }
    else
    {
        sceVu0CopyVector( lzp->now, lzp->target );
    }
    sceVu0CopyVector( s->pos, lzp->now );
    cameraSetPos( s->pos, camID );
    sceVu0CopyVector( cam.cp, lzp->now );
    cameraGetRot( s->pos, camID );
    cameraSetRot( s->pos, camID );
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccEvent::CamzInpMain
================
*/
#ifdef NON_MATCHING // 001b4c80 CamzInpMain__7ccEventFP8ccEvCamz MATCH-PENDING: R17, byte-exact with block locals p1/p2 the debug info does not record (retail keeps the two inpPos addresses in saved registers)
void ccEvent::CamzInpMain( ccEvCamz *lzp )
{
    struct S
    {
        float p0[4];
        float p1[4];
        float p2[4];
        float p3[4];
    };
    int lnum;
    S *s;
    float i;
    float f;
    float lper1;
    float lper0;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    if ( lzp->cnt < lzp->rate )
    {
        lzp->cnt += 1.0f;
    }
    lper0 = lzp->cnt / lzp->rate;
    lper1 = (float)( lzp->inpNum - 1 ) * lper0;
    f = modff( lper1, &i );
    lnum = (int)i;
    switch ( lzp->spdType )
    {
    case 4:
        lnum--;
        if ( lnum < 0 )
        {
            lnum = 0;
        }
        if ( lzp->inpNum - 4 < lnum )
        {
            lnum = lzp->inpNum - 4;
        }
        i = (float)lnum;
        lper1 -= i;
        lper1 /= 3.0f;
        eneSplineB( lzp->now, lzp->inpPos[lnum], lzp->inpPos[lnum + 1], lzp->inpPos[lnum + 2], lzp->inpPos[lnum + 3], lper1 );
        break;
    case 5:
    default:
        if ( lnum - 1 < 0 )
        {
            float *p1 = lzp->inpPos[1];
            float *p2 = lzp->inpPos[2];
            sceVu0SubVector( s->p0, p1, p2 );
            sceVu0AddVector( s->p0, s->p0, p1 );
            sceVu0CopyVector( s->p1, lzp->inpPos[0] );
            sceVu0CopyVector( s->p2, p1 );
            sceVu0CopyVector( s->p3, p2 );
        }
        else if ( lzp->inpNum - 4 < lnum - 1 )
        {
            i = 1.0f + (float)( lnum - 1 );
            lper1 -= i;
            sceVu0CopyVector( s->p0, lzp->inpPos[lnum - 1] );
            float *p2;
            float *p1;
            p1 = lzp->inpPos[lnum];
            sceVu0CopyVector( s->p1, p1 );
            p2 = lzp->inpPos[lnum + 1];
            sceVu0CopyVector( s->p2, p2 );
            sceVu0SubVector( s->p3, p1, p2 );
            sceVu0AddVector( s->p3, s->p3, p2 );
        }
        else
        {
            i = 1.0f + (float)( lnum - 1 );
            lper1 -= i;
            sceVu0CopyVector( s->p0, lzp->inpPos[lnum - 1] );
            sceVu0CopyVector( s->p1, lzp->inpPos[lnum] );
            sceVu0CopyVector( s->p2, lzp->inpPos[lnum + 1] );
            sceVu0CopyVector( s->p3, lzp->inpPos[lnum + 2] );
        }
        eneSplineH( lzp->now, s->p0, s->p1, s->p2, s->p3, lper1, lzp->inpAlpha );
        break;
    }
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccThCameraExecute
================
*/
static void ccThCameraExecute( ccTscb *tscb )
{
    tscb->name = "EV CAM EXEC";
    changeCamera( 3 );
    for ( ;; )
    {
        eventMng->CamCtrl();
        tscb->Breath( 1 );
    }
}

/*
================
ccThEvHold
================
*/
static void ccThEvHold( ccTscb *tscb )
{
    ccEntryObj *lobj;
    int num;
    int i;
    int cate;
    int id;

    tscb->name = "EVENT HOLD";
    cate = tscb->param[0];
    id = tscb->param[1];
    for ( ;; )
    {
        tscb->Breath( 1 );
        switch ( cate )
        {
        case 5:
        case 6:
            lobj = g_entCtrl->enHead;
            num = g_entCtrl->enNum;
            if ( num )
            {
                for ( i = 0; i < num; i++ )
                {
                    ccCharBaseParam *bp = lobj->GetBaseParam();
                    if ( ( bp->type & ( 1 << cate ) ) && bp->id == id )
                    {
                        lobj->EntryAffect( 0, 5, 0, 0, 0 );
                        if ( id == 130 )
                        {
                            float pos0[4];
                            float pos1[4];
                            sceVu0CopyVector( pos0, plw.pw->pos );
                            sceVu0CopyVector( pos1, lobj->pos );
                            pos0[2] = ccGetDirc( pos1, pos0 );
                            pos0[0] = 0.0f;
                            pos0[1] = 0.0f;
                            pos0[3] = 1.0f;
                            sceVu0CopyVector( lobj->dirc, pos0 );
                        }
                    }
                    lobj = lobj->next;
                }
            }
            break;
        case 7:
        {
            ccTscb *bossTscb = eventMng->bossTscb;
            if ( id == eventMng->GetBossEntry() && bossTscb && bossTscb->param[0] )
            {
                ccChar *ch = ccCheckTargetTypeId( 1 << cate, id );
                ch->EntryAffect( 0, 5, 0, 0, 0 );
            }
            break;
        }
        default:
            for ( ;; )
            {
                tscb->Breath( 1 );
            }
        }
    }
}

/*
================
ccStartThEvent
================
*/
void ccStartThEvent()
{
    eventMng->registNpcNum = 0;
    eventMng->Init();
    ccClearGtHack();
    for ( int grp = 0; grp < 450; grp++ )
    {
        if ( saveData->eventFlag[grp] & ( (long)1 << 63 ) )
        {
            saveData->eventFlag[grp] |= (long)1 << 62;
        }
    }
}

/*
================
ccEnableThEvent
================
*/
void ccEnableThEvent( int lv )
{
    eventMng->enablePhase = lv;
    switch ( lv )
    {
    case 0:
        for ( ;; )
        {
            int ph = eventMng->enablePhase;
            if ( ph == 1 || ph < 0 )
            {
                break;
            }
            ccBreathThread( 1 );
        }
        break;
    case 2:
        for ( ;; )
        {
            int ph = eventMng->enablePhase;
            if ( ph == 3 || ph < 0 )
            {
                break;
            }
            ccBreathThread( 1 );
        }
        break;
    }
}

/*
================
ccDisableThEvent
================
*/
void ccDisableThEvent()
{
    eventMng->SetEnablePhase( -1 );
}

/*
================
ccStartEvent
================
*/
#ifdef NON_MATCHING // 001b5380 ccStartEvent__Fii OPEN: 9 of 154 words, register/schedule: the save data and the loop counter swap registers; 0 words with ccSaveData::AddClearFlag and SetCrisis in sdmng.h
void ccStartEvent( int vol, int sf )
{
    int grp;
    int i;

    for ( i = 1; i < vol; i++ )
    {
        saveData->clearFlag++;
    }
    grp = 0;
    if ( vol >= 2 )
    {
        for ( ; grp < 50; grp++ )
        {
            ccEventFlagSet( grp );
        }
        if ( sf == 0 )
        {
            saveData->eventFlag[62] |= (long)1 << 62;
        }
        else
        {
            for ( grp = 50; grp < 100; grp++ )
            {
                ccEventFlagSet( grp );
            }
        }
        grp = 100;
    }
    if ( vol >= 3 )
    {
        saveData->crisis = 1;
        for ( grp = 100; grp < 150; grp++ )
        {
            ccEventFlagSet( grp );
        }
        if ( sf == 0 )
        {
            saveData->eventFlag[163] |= (long)1 << 62;
        }
        else
        {
            for ( grp = 150; grp < 200; grp++ )
            {
                ccEventFlagSet( grp );
            }
        }
        grp = 200;
    }
    if ( vol >= 4 )
    {
        for ( grp = 200; grp < 250; grp++ )
        {
            ccEventFlagSet( grp );
        }
        if ( sf == 0 )
        {
            saveData->eventFlag[263] |= (long)1 << 62;
        }
        else
        {
            for ( grp = 250; grp < 300; grp++ )
            {
                ccEventFlagSet( grp );
            }
        }
        grp = 300;
    }
    saveData->eventFlag[grp] |= (long)1 << 62;
}
#endif

/*
================
ccStartEventConvert
================
*/
void ccStartEventConvert()
{
    int grp = 0;

    switch ( volumeNum )
    {
    case 2:
        grp = 100;
        break;
    case 3:
        grp = 200;
        break;
    case 4:
        grp = 300;
        break;
    }
    saveData->eventFlag[grp] |= (long)1 << 62;
}

/*
================
ccEventStream
================
*/
#ifdef NON_MATCHING // 001b5670 ccEventStream__Fii OPEN: 154 of 252 words, register/schedule: the name is loaded after ccMsg and the float order needs uninit; 0 words with a ccEvMsgData::GetName accessor (sdmng.h) and the uninit set 7
void ccEventStream( int num, int mf )
{
    ccLayer *msgLayer;
    ccEvMsgData *sm;
    ccStream *ccs;
    ccTscb *tsmStrm;
    unsigned int bgcol;

    bgcol = ccSys->bgColor;
    ccSetBGColor( ccSys, 0 );
    tsmStrm = ccStartThread( (void ( * )( void * ))ccThExecuteStream, 33, 4096 );
    tsmStrm->param[0] = num;
    while ( !( ccs = ccGetStreamAdrs() ) )
    {
        ccBreathThread( 1 );
    }
    while ( !( ccs->state & 8 ) )
    {
        ccBreathThread( 1 );
    }
    sm = 0;
    if ( mf )
    {
        if ( saveData->parodyFlag )
        {
            sm = evStrMsgTblp[num];
        }
        else
        {
            sm = evStrMsgTbl[num];
        }
    }
    if ( sm )
    {
        msgLayer = new ccLayer( 242, 0 );
        msgLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 6.0f / 7.0f );
        ccInitMenuWindow( msgLayer );
        ccMsg = new ccMessage;
        ccMsg->layer = msgLayer;
    }
    for ( ;; )
    {
        if ( tsmStrm->param[0] == -1 )
        {
            if ( sm )
            {
                ccMsg->Close();
            }
            break;
        }
        if ( sm )
        {
            int msg = ccGetStreamDemoMsg();
            if ( msg == -1 )
            {
                ccMsg->Close();
            }
            else if ( msg != -2 )
            {
                ccEvMsgData *smn = &sm[msg];
                if ( saveData->strWinMode || ( smn->emode & 0x800 ) )
                {
                    ccMsgData m;
                    m.emode = 512;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate( smn->str, 0 );
                    m.str[2] = ccKanjiStrSeparate( smn->str, 1 );
                    m.str[3] = ccKanjiStrSeparate( smn->str, 2 );
                    ccMsg->Change( &m, smn->name, -1, -1 );
                }
            }
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
        ccBreathThread( 1 );
    }
    ccDeleteThread( tsmStrm );
    if ( sm )
    {
        ccBreathThread( 3 );
        delete ccMsg;
        delete menuWin;
        delete msgLayer;
    }
    ccSetBGColor( ccSys, bgcol & 0x00ffffff );
}
#endif

/*
================
ccThEvent
================
*/
#ifdef NON_MATCHING // 001b5a60 ccThEvent__FP6ccTscb OPEN: 269 of 293 words, size/frame: 0 words with ccSaveData::AddPartyTime (sdmng.h) and ccGame::GetStatus (mother.h)
void ccThEvent( ccTscb *tscb )
{
    int i;
    int id;
    int grp;
    int m;

    tscb->name = "EVENT";
    tscb->mask |= 3;
    for ( ;; )
    {
        eventMng->ResetOperateSet();
        eventMng->ResetAreaCodeSet();
        tscb->Breath( 1 );
        if ( game->status == 5 && eventMng->enablePhase >= 4 && compulsionGameOver )
        {
            continue;
        }
        if ( game->status == 5 && game->gameCntStop == 0 && eventMng->enablePhase >= 4 )
        {
            for ( i = 1; i < 3; i++ )
            {
                id = ccPartyManager.memberID[i];
                if ( id > 0 )
                {
                    saveData->partyTime[id - 1] += ccSys->GetFrameRate();
                    if ( saveData->partyTime[id - 1] > PLAYTIME_MAX )
                    {
                        saveData->partyTime[id - 1] = PLAYTIME_MAX;
                    }
                    if ( saveData->partyTime[id - 1] % 7560 == 0 )
                    {
                        saveData->AddFriendship( id, 1 );
                    }
                }
            }
        }
        if ( eventMng->enablePhase >= 0 )
        {
            eventMng->actEvent = -1;
            if ( volumeNum == 1 )
            {
                for ( grp = 0; grp < 50; grp++ )
                {
                    eventSub( grp );
                }
            }
            for ( grp = 50; grp < 100; grp++ )
            {
                eventSub( grp );
            }
            for ( grp = 150; grp < 200; grp++ )
            {
                eventSub( grp );
            }
            for ( grp = 250; grp < 300; grp++ )
            {
                eventSub( grp );
            }
            for ( grp = 350; grp < 400; grp++ )
            {
                eventSub( grp );
            }
            if ( !saveData->parodyFlag )
            {
                m = 1;
                if ( ( saveData->eventFlag[100] & ( (long)1 << 62 ) ) && !( saveData->eventFlag[101] & ( (long)1 << 62 ) ) )
                {
                    m = 0;
                }
                else if ( ( saveData->eventFlag[200] & ( (long)1 << 62 ) )
                          && !( saveData->eventFlag[203] & ( (long)1 << 62 ) ) )
                {
                    m = 0;
                }
                if ( ( saveData->eventFlag[203] & ( (long)1 << 62 ) ) && !( saveData->eventFlag[308] & ( (long)1 << 62 ) ) )
                {
                    m = 2;
                }
                if ( m )
                {
                    for ( grp = 400; grp < 500; grp++ )
                    {
                        if ( grp < 407 || grp >= 411 || m != 2 )
                        {
                            eventSub( grp );
                        }
                    }
                }
            }
            switch ( eventMng->enablePhase )
            {
            case 0:
                eventMng->enablePhase = 1;
                while ( eventMng->enablePhase == 1 )
                {
                    tscb->Breath( 1 );
                }
                break;
            case 2:
                eventMng->enablePhase = 3;
                while ( eventMng->enablePhase == 3 )
                {
                    tscb->Breath( 1 );
                }
                break;
            case 4:
                if ( worldman->hackFlag == 3 && ccMenu )
                {
                    ccMenu->interNoiz = 1;
                }
                eventMng->SetEnablePhase( 5 );
                break;
            }
        }
    }
}
#endif

/*
================
eventSub
================
*/
#ifdef NON_MATCHING // 001b5ef0 eventSub__Fi OPEN: 2 of 153 words, control flow: the end-of-script test is beq/b to the loop exit instead of bne/b
static void eventSub( int grp )
{
    int ev;
    short *eot;
    ccEvTbl *tbl;

    if ( saveData->eventFlag[grp] & ( (long)1 << 62 ) )
    {
        return;
    }
    if ( saveData->eventFlag[grp] & ( (long)1 << 63 ) )
    {
        return;
    }
    tbl = eventTbl[grp / 50];
    eot = tbl[grp % 50].tbl;
    if ( !eot )
    {
        return;
    }
    if ( !eventMng->CheckOpen( eot, grp, -1, 2 ) )
    {
        return;
    }
    eventMng->ClearCurrentOpen();
    for ( ev = 0; ev < 62; ev++ )
    {
        if ( *eot == -1 )
        {
            break;
        }
        while ( *eot == -2 )
        {
            eot = eventMng->SetCurrentOpen( eot );
        }
        if ( !( saveData->eventFlag[grp] & ( (long)1 << ev ) ) )
        {
            if ( eventMng->CheckOpen( eot, grp, ev, 2 ) )
            {
                eventMng->Execute( eot, grp, ev, 2 );
            }
            else
            {
                eventMng->Execute( eot, grp, ev, 0 );
            }
        }
        else
        {
            eventMng->CheckOpen( eot, grp, ev, 0 );
            eventMng->Execute( eot, grp, ev, 0 );
        }
    }
}
#endif

/*
================
ccEventFlagSet
================
*/
#ifdef NON_MATCHING // 001b6160 ccEventFlagSet__Fi OPEN: 2 of 96 words, control flow: the end-of-script test is beq/b to the loop exit instead of bne/b
void ccEventFlagSet( int grp )
{
    int ev;
    short *eot;
    ccEvTbl *tbl;

    if ( saveData->eventFlag[grp] & ( (long)1 << 62 ) )
    {
        return;
    }
    if ( saveData->eventFlag[grp] & ( (long)1 << 63 ) )
    {
        return;
    }
    tbl = eventTbl[grp / 50];
    eot = tbl[grp % 50].tbl;
    if ( !eot )
    {
        return;
    }
    eventMng->CheckOpen( eot, grp, -1, 0 );
    for ( ev = 0; ev < 62; ev++ )
    {
        if ( *eot == -1 )
        {
            break;
        }
        while ( *eot == -2 )
        {
            eot = eventMng->SetCurrentOpen( eot );
        }
        eventMng->CheckOpen( eot, grp, ev, 0 );
        eventMng->Execute( eot, grp, ev, 1 );
    }
}
#endif

// invented name: closes the doors of a dungeon room; retail loads the floor and
// block before the dungeon (ccEntryEventMng)
static inline void ccCloseDungeonDoor( int floor, int block )
{
    worldman->dungeon[game->GetDungeon()]->CloseDoor( floor, block );
}

/*
================
ccEntryEventMng
================
*/
#ifdef NON_MATCHING // 001b62e0 ccEntryEventMng__Fv OPEN: 314 of 646 words, register/schedule: retail passes ccSetRtownPC no marker (a1 already 0 from the party loop counter), ours sets a1
void ccEntryEventMng()
{
    float pos[4];
    float rot[4];

    for ( int i = 0; i < 16; i++ )
    {
        ccEvEntry *ent = eventMng->GetEntry( i );
        if ( ent->type != -1 )
        {
            int t = 1 << ent->type;
            if ( t & 7 )
            {
                for ( int i = 0; i < 5; i++ )
                {
                    if ( ccSpcManager.GetID( i ) == ent->code )
                    {
                        ccSpcChar *ch = ccSpcManager.registry[i].charPtr;
                        if ( ent->marker >= 0 )
                        {
                            switch ( game->area )
                            {
                            case 0:
                            {
                                ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[ent->marker] );
                                sceVu0CopyVector( pos, dmy->pos );
                                sceVu0CopyVector( rot, dmy->rot );
                                break;
                            }
                            case 1:
                            case 2:
                            {
                                ccEvPos *ep = 0;
                                for ( int i = 0; i < 16; i++ )
                                {
                                    ep = eventMng->GetEvPos( i );
                                    if ( ep->posnum == ent->marker )
                                    {
                                        sceVu0CopyVector( pos, ep->pos );
                                        break;
                                    }
                                }
                                if ( ep->floor >= 9999 && ep->block >= 9999 )
                                {
                                    float posP[4];
                                    sceVu0CopyVector( posP, plw.pw->pos );
                                    sceVu0AddVector( pos, pos, posP );
                                }
                                rot[0] = 0.0f;
                                rot[1] = 0.0f;
                                rot[2] = ep->dirc;
                                rot[3] = 1.0f;
                                break;
                            }
                            }
                        }
                        else
                        {
                            ccVu0ClearVector( pos );
                            ccVu0ClearVector( rot );
                        }
                        sceVu0CopyVector( ch->pos, pos );
                        ch->ai->SetDircZ( RAD2DEG( rot[2] ) );
                        if ( ent->param == 5 )
                        {
                            ccEntryCmnd( ch );
                        }
                        break;
                    }
                }
            }
            else if ( t & 0x60 )
            {
                ccEvPos *ep = 0;
                for ( int i = 0; i < 16; i++ )
                {
                    ep = eventMng->GetEvPos( i );
                    if ( ep->posnum == ent->marker )
                    {
                        break;
                    }
                }
                ccEntryParam param;
                ccEntryParamClear( &param );
                if ( ep->posnum == ent->marker )
                {
                    sceVu0CopyVector( param.pos, ep->pos );
                    if ( ep->floor >= 9999 && ep->block >= 9999 )
                    {
                        float posP[4];
                        sceVu0CopyVector( posP, plw.pw->pos );
                        sceVu0AddVector( param.pos, param.pos, posP );
                    }
                    param.dirc[0] = 0.0f;
                    param.dirc[1] = 0.0f;
                    param.dirc[2] = ep->dirc;
                    param.dirc[3] = 1.0f;
                }
                else
                {
                    ccVu0ClearVector( param.pos );
                    ccVu0ClearVector( param.dirc );
                }
                param.type = 0;
                param.id = ent->code;
                param.area = game->area;
                param.floor = game->floor;
                param.block = game->block;
                param.entRoot = 0;
                param.param[2] = 0;
                switch ( game->area )
                {
                case 1:
                    param.areaNum = game->field;
                    break;
                case 2:
                    ccCloseDungeonDoor( game->floor, game->block );
                    param.areaNum = game->dungeon;
                    break;
                }
                if ( ent->param == 0 || ent->param == 1 )
                {
                    g_entCtrl->entryObject( &param, 1 );
                }
                else
                {
                    g_entCtrl->entryObject( &param, ent->param );
                }
                eventMng->DelEntry( i );
            }
            else if ( t & 0x80 )
            {
                ccTscb *tscb = ccBossEntryStart( ent->code );
                eventMng->bossTscb = tscb;
                eventMng->bossEntry = ent->code;
            }
            else if ( t & 0x18 )
            {
                ccChar *ch;
                if ( t & 0x10 )
                {
                    ch = ccSetMerchant( ent->code );
                }
                else
                {
                    ch = ccSetRtownPC( ent->code, 0 );
                }
                if ( ch )
                {
                    if ( ent->marker >= 0 )
                    {
                        switch ( game->area )
                        {
                        case 0:
                        {
                            ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[ent->marker] );
                            sceVu0CopyVector( pos, dmy->pos );
                            sceVu0CopyVector( rot, dmy->rot );
                            break;
                        }
                        case 1:
                        case 2:
                        {
                            ccEvPos *ep = 0;
                            for ( int i = 0; i < 16; i++ )
                            {
                                ep = eventMng->GetEvPos( i );
                                if ( ep->posnum == ent->marker )
                                {
                                    break;
                                }
                            }
                            sceVu0CopyVector( pos, ep->pos );
                            if ( ep->floor >= 9999 && ep->block >= 9999 )
                            {
                                float posP[4];
                                sceVu0CopyVector( posP, plw.pw->pos );
                                sceVu0AddVector( pos, pos, posP );
                            }
                            rot[0] = 0.0f;
                            rot[1] = 0.0f;
                            rot[2] = ep->dirc;
                            rot[3] = 1.0f;
                            break;
                        }
                        }
                    }
                    else
                    {
                        ccVu0ClearVector( pos );
                        ccVu0ClearVector( rot );
                    }
                    sceVu0CopyVector( ch->pos, pos );
                    sceVu0CopyVector( ch->dirc, rot );
                }
            }
            eventMng->DelEntry( i );
        }
    }
    for ( int i = 0; i < 16; i++ )
    {
        ccEvEntryMc *ent = eventMng->GetEntryMc( i );
        if ( ent->type != -1 )
        {
            if ( ent->type == 0 || ent->type == 1 )
            {
                ccEvPos *ep = 0;
                for ( int i = 0; i < 16; i++ )
                {
                    ep = eventMng->GetEvPos( i );
                    if ( ep->posnum == ent->marker )
                    {
                        break;
                    }
                }
                ccEntryParam param;
                ccEntryParamClear( &param );
                if ( ep->posnum == ent->marker )
                {
                    sceVu0CopyVector( param.pos, ep->pos );
                    if ( ep->floor >= 9999 && ep->block >= 9999 )
                    {
                        float posP[4];
                        sceVu0CopyVector( posP, plw.pw->pos );
                        sceVu0AddVector( param.pos, param.pos, posP );
                    }
                }
                else
                {
                    ccVu0ClearVector( param.pos );
                }
                param.type = 1;
                param.id = 15;
                param.area = game->area;
                param.floor = game->floor;
                param.block = game->block;
                param.entRoot = 0;
                param.x = (int)( param.pos[0] / 600.0f );
                param.y = (int)( param.pos[1] / 600.0f );
                switch ( game->area )
                {
                case 1:
                    param.areaNum = game->field;
                    break;
                case 2:
                    param.areaNum = game->dungeon;
                    ccCloseDungeonDoor( game->floor, game->block );
                    break;
                }
                param.param[0] = -1;
                param.param[1] = ent->type;
                param.param[2] = ent->code;
                if ( ent->param == 0 || ent->param == 1 )
                {
                    param.param[3] = 1;
                }
                else
                {
                    param.param[3] = ent->param;
                }
                g_entCtrl->entryObject( &param );
                eventMng->DelEntryMc( i );
            }
        }
    }
    if ( game->area == 0 )
    {
        ccSetMerchant( 0 );
        ccSetChaosGate();
        switch ( game->town )
        {
        case 0:
            ccEntryRandomNpc();
            break;
        case 1:
            ccSetDog();
        case 2:
        case 3:
            ccSetChibiGuso();
            ccEntryRandomNpc();
            break;
        case 4:
            ccSetChibiGuso();
            break;
        }
    }
}
#endif

/*
================
ccEntryRandomNpc
================
*/
static void ccEntryRandomNpc()
{
    int id;
    int i;

    if ( game->area == 0 )
    {
        for ( i = 0; i < 16; i++ )
        {
            id = eventMng->registNpc[i];
            if ( id != -1 )
            {
                ccSetRtownPC( id, i );
            }
        }
    }
}

/*
================
ccRegisterEventMng
================
*/
void ccRegisterEventMng( int flag )
{
    ccInitRegisterAll();
    if ( flag )
    {
        ccRegisterRegularGimmick();
    }
    else
    {
        switch ( game->field )
        {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            break;
        default:
        {
            int de = 0;
            for ( int i = 0; i < 16; i++ )
            {
                ccEvEntry *ent = eventMng->GetEntry( i );
                if ( ent->type != -1 )
                {
                    int t = ent->type;
                    // the original tests the type itself here, not its bit
                    if ( t & 0x40 )
                    {
                        de = 1;
                        break;
                    }
                }
            }
            if ( !de )
            {
                ccRegisterDifficultyEnemy();
            }
            break;
        }
        }
        ccRegisterRegularGimmick();
        ccRegisterRegularNpc();
        for ( int i = 0; i < 16; i++ )
        {
            ccEvEntry *ent = eventMng->GetEntry( i );
            if ( ent->type != -1 )
            {
                int t = 1 << ent->type;
                if ( t & 7 )
                {
                    int sn = ccSpcManager.EntrySpc( ent->code );
                    if ( sn >= 0 )
                    {
                        ccSpcManager.registry[sn].bootParam = ent->param;
                    }
                }
                else if ( t & 0x60 )
                {
                    ccRegisterEnemyOne( ent->code );
                }
                else if ( t & 0x80 )
                {
                    ccSetFileListBoss( ent->code );
                }
                else if ( t & 0x18 )
                {
                    int lid = ent->code;
                    ccRegisterNpc( lid );
                    eventMng->registNpcNum++;
                }
            }
        }
        for ( int i = 0; i < 16; i++ )
        {
            ccEvEntryMc *ent = eventMng->GetEntryMc( i );
            if ( ent->type != -1 )
            {
                if ( ent->type == 0 )
                {
                    ccRegisterEnemyOne( ent->code );
                }
                else if ( ent->type == 1 )
                {
                    int lid = ent->code;
                    ccRegisterGimmick( lid );
                }
            }
        }
        eventMng->AddRegistNpcNum( ccSpcManager.registryNum );
        ccRegisterRandomNpc( eventMng->registNpcNum );
    }
}

/*
================
ccRegisterDifficultyEnemy
================
*/
static void ccRegisterDifficultyEnemy()
{
    int lrk;
    int ltp;
    int lsv;

    switch ( game->area )
    {
    case 0:
        break;
    case 1:
    case 2:
        if ( game->field > 0 )
        {
            EVENTAREA_INFO *info;
            lsv = game->server;
            ltp = 6;
            info = worldman->GetEventAreaInfo();
            lrk = info->enemy;
            switch ( lrk )
            {
            case 255:
            {
                WORDPARAM *wp = worldman->wordparam;
                lrk = wp->enemyOfs + ( 25 * ( wp->areaLevel - 1 ) + 10 );
                break;
            }
            }
            if ( lrk < 0 )
            {
                lrk = 0;
            }
            if ( game->area == 2 )
            {
                int fl = game->floor + 1;
                if ( fl < 0 )
                {
                    fl = 0;
                }
                lrk += fl;
            }
        }
        else
        {
            lsv = game->server;
            ltp = worldman->GetFieldAttrb();
            WORDPARAM *wp = worldman->wordparam;
            lrk = wp->enemyOfs + ( 25 * ( wp->areaLevel - 1 ) + 10 );
            if ( game->area == 2 )
            {
                int fl = game->floor + 1;
                if ( fl < 0 )
                {
                    fl = 0;
                }
                lrk += fl;
            }
        }
        eventMng->entServer = lsv;
        eventMng->entWorldType = ltp;
        eventMng->entWorldRank = lrk;
        ccRegisterEnemyList( lsv, ltp, lrk );
        break;
    }
}

/*
================
ccRegisterRegularGimmick
================
*/
static void ccRegisterRegularGimmick()
{
    switch ( game->area )
    {
    case 0:
        ccRegisterGimmick( 16 );
        break;
    case 1:
        ccRegisterGimmick( 0 );
        ccRegisterGimmick( 1 );
        ccRegisterGimmick( 6 );
        ccRegisterGimmick( 15 );
        ccRegisterGimmick( 18 );
        ccRegisterGimmick( 20 );
        ccRegisterGimmick( 21 );
        switch ( worldman->GetFieldType() )
        {
        case 0:
            ccRegisterGimmick( 23 );
            break;
        case 1:
            ccRegisterGimmick( 24 );
            break;
        case 2:
            ccRegisterGimmick( 25 );
            break;
        case 3:
            ccRegisterGimmick( 26 );
            break;
        case 5:
            ccRegisterGimmick( 27 );
            break;
        case 6:
            ccRegisterGimmick( 28 );
            break;
        case 7:
            ccRegisterGimmick( 29 );
            break;
        case 8:
            ccRegisterGimmick( 30 );
            break;
        case 9:
            ccRegisterGimmick( 31 );
            break;
        case 10:
            ccRegisterGimmick( 32 );
            break;
        }
        break;
    case 2:
        ccRegisterGimmick( 0 );
        ccRegisterGimmick( 1 );
        ccRegisterGimmick( 2 );
        ccRegisterGimmick( 3 );
        ccRegisterGimmick( 4 );
        ccRegisterGimmick( 5 );
        ccRegisterGimmick( 6 );
        ccRegisterGimmick( 15 );
        ccRegisterGimmick( 17 );
        ccRegisterGimmick( 19 );
        ccRegisterGimmick( 22 );
        switch ( worldman->GetDungeonType() )
        {
        case 0:
        case 4:
            ccRegisterGimmick( 34 );
            ccRegisterGimmick( 7 );
            ccRegisterGimmick( 8 );
            ccRegisterGimmick( 10 );
            ccRegisterGimmick( 12 );
            break;
        case 1:
        case 5:
            ccRegisterGimmick( 35 );
            ccRegisterGimmick( 7 );
            ccRegisterGimmick( 8 );
            ccRegisterGimmick( 9 );
            ccRegisterGimmick( 12 );
            break;
        case 2:
        case 6:
            ccRegisterGimmick( 36 );
            ccRegisterGimmick( 9 );
            ccRegisterGimmick( 10 );
            ccRegisterGimmick( 11 );
            ccRegisterGimmick( 12 );
            break;
        case 3:
        case 7:
            ccRegisterGimmick( 37 );
            ccRegisterGimmick( 11 );
            ccRegisterGimmick( 12 );
            ccRegisterGimmick( 13 );
            ccRegisterGimmick( 14 );
            break;
        case 8:
        case 9:
            ccRegisterGimmick( 33 );
            break;
        }
        if ( worldman->timeSym )
        {
            ccRegisterGimmick( 44 );
        }
        else
        {
            switch ( worldman->GetFieldAttrb() )
            {
            case 1:
                ccRegisterGimmick( 38 );
                break;
            case 2:
                ccRegisterGimmick( 39 );
                break;
            case 3:
                ccRegisterGimmick( 40 );
                break;
            case 4:
                ccRegisterGimmick( 41 );
                break;
            case 0:
                ccRegisterGimmick( 42 );
                break;
            case 5:
                ccRegisterGimmick( 43 );
                break;
            }
        }
        if ( worldman->GetFieldType() == 4 )
        {
            ccRegisterGimmick( 20 );
        }
        break;
    }
}

/*
================
ccRegisterRegularNpc
================
*/
static void ccRegisterRegularNpc()
{
    switch ( game->area )
    {
    case 0:
        ccRegisterInu();
        ccRegisterMerchant();
        break;
    }
}

/*
================
ccRegisterRandomNpc
================
*/
static void ccRegisterRandomNpc( int entNum )
{
    int id;
    char list[50];
    int m;

    if ( game->area == 0 )
    {
        for ( int i = 0; i < 16; i++ )
        {
            eventMng->SetRegistNpc( i, -1 );
        }
        m = 16 - entNum;
        if ( m > 0 )
        {
            for ( int i = 0; i < 50; i++ )
            {
                list[i] = 0;
            }
            for ( int i = 0; i < m; i++ )
            {
                id = ccRand() % 50;
                if ( id < 0 )
                {
                    id = -id;
                }
                for ( ;; )
                {
                    if ( !list[id] )
                    {
                        list[id] = 1;
                        eventMng->SetRegistNpc( i, id + 30 );
                        ccRegisterNpc( id + 30 );
                        break;
                    }
                    id++;
                    if ( id >= 50 )
                    {
                        id = 0;
                    }
                }
            }
        }
    }
}

/*
================
ccClearGtHack
================
*/
void ccClearGtHack()
{
    if ( !( game->GetArea() == 1
            || ( game->GetArea() == 2 && ( worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9 ) ) )
         || game->areaPrev )
    {
        gtHackFlag = 0;
    }
}

/*
================
ccSetGtHack
================
*/
void ccSetGtHack()
{
    gtHackFlag = 1;
}

/*
================
ccCheckGtHack
================
*/
int ccCheckGtHack()
{
    return gtHackFlag;
}

// __sinit_evmng.cpp: the compiler's static initializer for this unit's globals


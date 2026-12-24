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
#include "source/sndlib.h"
#include "source/menumsg.h"
#include "source/book.h"
#include "source/skill.h"
#include "source/filelib.h"
#include "source/effect.h"
#include "source/eventarea.h"
#include "source/player.h"

int gtHackFlag;
ccSprite *menuWin;

static void eventSub( int grp );
static void ccThCameraExecute( ccTscb *tscb );
static void ccThEvHold( ccTscb *tscb );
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
#ifdef NON_MATCHING // 001a8d20 Execute__7ccEventFRPsiii OPEN: 8954 of 9677 words, control flow: every case written, but the code is shorter than retail, so most words only shifted; cases 6, 37 to 39 load sm->name before ccMsg (ccEvMsgData has no accessor); 8, 9 hold their strings elsewhere; 102 to 112 read saveData in another order (ccSaveData accessors); 45, 68 to 71 differ in argument order or branches; cases from 72 on are not compared one by one; the stack frame is 48 bytes short
// invented name: the registered party character with that code (the code is
// read again on every turn of the loop)
static inline ccSpcChar *ccEvFindSpc( const short &code )
{
    ccSpcChar *ch = 0;
    for ( int j = 0; j < 5; j++ )
    {
        if ( code == ccSpcManager.GetID( j ) )
        {
            ch = ccSpcManager.registry[j].charPtr;
            break;
        }
    }
    return ch;
}

// invented name: opens the message's information window without showing it
static inline void ccEvChangeInfoHidden( ccMessage *msg, char *s0, char *s1, char *s2, char *s3, int grp, int num )
{
    msg->ChangeInfo( s0, s1, s2, s3, grp, num );
    msg->windowStatus = 0;
    msg->windowAlpha = 0;
}

// invented name: turns a scripted turn's speed into the object's rotation speed
// (1 stands for the default speed)
static inline void ccEvSetObjRot( ccEntryObj *o, short deg, short spd )
{
    if ( spd == 1 )
    {
        spd = 64;
    }
    o->grotDeg = deg;
    o->grotSpd = spd;
}

// invented name: the same, towards a direction in radians
static inline void ccEvSetObjDirc( ccEntryObj *o, float dirc, short spd )
{
    if ( spd == 1 )
    {
        spd = 64;
    }
    o->grotDeg = RAD2DEG( dirc );
    o->grotSpd = spd;
}

// invented name: the same, for a party member's AI
static inline void ccEvSetAiRot( ccAI *ai, unsigned short deg, short spd )
{
    if ( spd == 1 )
    {
        ai->gRotSp = 64;
    }
    else
    {
        ai->gRotSp = spd;
    }
    ai->gDeg = deg;
}

// invented name: the same, towards a direction in radians
static inline void ccEvSetAiDirc( ccAI *ai, float dirc, short spd )
{
    if ( spd == 1 )
    {
        ai->gRotSp = 64;
    }
    else
    {
        ai->gRotSp = spd;
    }
    ai->gDeg = RAD2DEG( dirc );
}

// declared here until stfroll.h has it (the desktop overlay's staff roll thread)
void ccThStaffRoll( void *p );

int ccEvent::Execute( short * &eot, int grp, int ev, int lv )
{
    int i;
    int ret = 0;
    int fset;
    int tag;

    status = 1;
    fset = 0;
    if ( lv > 0 )
    {
        fset = 1;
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
                int ig = eos->grp;
                if ( ig < 0 )
                {
                    ig = grp;
                }
                saveData->eventFlag[ig] |= (long)1 << 63;
                if ( eos->grp == -2 )
                {
                    saveData->eventFlag[ig] |= (long)1 << 62;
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
                if ( eos->num >= 30 )
                {
                    ccASSERT( 0 );
                }
                else if ( eos->num >= 0 )
                {
                    saveData->eventFlag[grp] |= (long)1 << eos->num;
                }
                else
                {
                    for ( i = 0; i < ev; i++ )
                    {
                        saveData->eventFlag[grp] |= (long)1 << i;
                    }
                }
            }
            break;
        }
        case 3:
        {
            ccEvFlagLocal *eos = (ccEvFlagLocal *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->eventFlag[grp] &= ~( (long)1 << eos->num );
            }
            break;
        }
        case 4:
        {
            if ( lv > 0 )
            {
                fset = 0;
            }
            break;
        }
        case 5:
        {
            ccEvWait *eos = (ccEvWait *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                i = 0;
                while ( i++ <= eos->count )
                {
                    ccBreathThread( 1 );
                }
            }
            break;
        }
        case 6:
        {
            ccEvMessage *eos = (ccEvMessage *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccEvMsgData *sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                sm += eos->msg;
                ccMsgData m;
                int dmt;
                int dmr;
                ccLayer *msgLayer;
                if ( sm )
                {
                    m.emode = sm->emode;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate( sm->str, 0 );
                    m.str[2] = ccKanjiStrSeparate( sm->str, 1 );
                    m.str[3] = ccKanjiStrSeparate( sm->str, 2 );
                }
                else
                {
                    m.emode = 0;
                    m.str[0] = 0;
                    m.str[1] = 0;
                    m.str[2] = 0;
                    m.str[3] = 0;
                }
                if ( eventMng->enablePhase >= 4 )
                {
                    if ( game->status == 2 || game->status == 3 )
                    {
                        for ( ;; )
                        {
                            dmt = dtMenu->CheckMenuType();
                            if ( dtMenu->openReqNum < 0 && ( dmt == -1 || dmt == 7 ) )
                            {
                                break;
                            }
                            ccBreathThread( 1 );
                        }
                        if ( dtMenu->menu == -1 )
                        {
                            dtMenu->openReqNum = 7;
                        }
                        ccMsg->Change( &m, sm->name, grp, eos->msg );
                        ccBreathThread( 5 );
                        while ( ccMsg->Check( 0 ) == 0 )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( ( m.emode & 0xff ) == 0 )
                        {
                            dtMenu->SetExternFlag( 1 );
                            ccBreathThread( 10 );
                        }
                    }
                    else
                    {
                        while ( ccMenu->CheckMenuType() != -1 && ccMenu->CheckMenuType() != 62 )
                        {
                            ccBreathThread( 1 );
                        }
                        ccMsg->Change( &m, sm->name, grp, eos->msg );
                        ccBreathThread( 5 );
                        while ( ( dmr = ccMsg->Check( 0 ) ) == 0 )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( ( m.emode & 0xff ) == 3 )
                        {
                            msgNum = eos->msg;
                            msgSelect = dmr;
                            ccBreathThread( 10 );
                        }
                        else if ( ( m.emode & 0xff ) == 0 )
                        {
                            ccBreathThread( 10 );
                        }
                    }
                    ccBreathThread( 1 );
                }
                else
                {
                    if ( sm )
                    {
                        msgLayer = new ccLayer( 242, 0 );
                        msgLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 6.0f / 7.0f );
                        ccInitMenuWindow( msgLayer );
                        ccMsg = new ccMessage;
                        ccMsg->layer = msgLayer;
                    }
                    ccMsg->Change( &m, sm->name, grp, eos->msg );
                    for ( i = 0; i < 10; i++ )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    while ( ( dmr = ccMsg->Check( 0 ) ) == 0 )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    if ( ( m.emode & 0xff ) == 3 )
                    {
                        msgNum = eos->msg;
                        msgSelect = dmr;
                    }
                    for ( i = 0; i < 15; i++ )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    ccBreathThread( 2 );
                    if ( sm )
                    {
                        delete ccMsg;
                        delete menuWin;
                        delete msgLayer;
                    }
                }
            }
            break;
        }
        case 7:
        {
            if ( lv >= 2 )
            {
                msgNum = 0;
                msgSelect = 0;
            }
            break;
        }
        case 8:
        {
            ccEvMessage *eos = (ccEvMessage *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccEvMsgData *sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                sm += eos->msg;
                char *str[3];
                str[0] = ccKanjiStrSeparate( sm->str, 0 );
                if ( *str[0] == 0 )
                {
                    str[0] = 0;
                }
                str[1] = ccKanjiStrSeparate( sm->str, 1 );
                if ( *str[1] == 0 )
                {
                    str[1] = 0;
                }
                str[2] = ccKanjiStrSeparate( sm->str, 2 );
                if ( *str[2] == 0 )
                {
                    str[2] = 0;
                }
                ccLayer *msgLayer;
                if ( eventMng->enablePhase >= 4 )
                {
                    if ( game->status == 2 || game->status == 3 )
                    {
                        while ( dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7 )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( dtMenu->menu == -1 )
                        {
                            dtMenu->openReqNum = 7;
                        }
                        ccMsg->ChangeInfo( str[0], str[1], str[2], 0, grp, eos->msg );
                        ccBreathThread( 5 );
                        while ( ccMsg->Check( 0 ) == 0 )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( ( sm->emode & 0xff ) == 0 )
                        {
                            ccMsg->Close();
                            dtMenu->SetExternFlag( 1 );
                        }
                    }
                    else
                    {
                        while ( ccMenu->CheckMenuType() != -1 )
                        {
                            ccBreathThread( 1 );
                        }
                        ccMsg->ChangeInfo( str[0], str[1], str[2], 0, grp, eos->msg );
                        ccBreathThread( 5 );
                        while ( ccMsg->Check( 0 ) == 0 )
                        {
                            ccBreathThread( 1 );
                        }
                        ccMsg->Close();
                    }
                    ccBreathThread( 10 );
                }
                else
                {
                    if ( sm )
                    {
                        msgLayer = new ccLayer( 242, 0 );
                        msgLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 6.0f / 7.0f );
                        ccInitMenuWindow( msgLayer );
                        ccMsg = new ccMessage;
                        ccMsg->layer = msgLayer;
                    }
                    ccMsg->ChangeInfo( str[0], str[1], str[2], 0, grp, eos->msg );
                    for ( i = 0; i < 10; i++ )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    while ( ccMsg->Check( 0 ) == 0 )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    if ( sm )
                    {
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
                    else
                    {
                        ccBreathThread( 1 );
                    }
                }
            }
            break;
        }
        case 9:
        {
            ccEvMessage *eos = (ccEvMessage *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccEvMsgData *sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                sm += eos->msg;
                char *str[3];
                str[0] = ccKanjiStrSeparate( sm->str, 0 );
                if ( *str[0] == 0 )
                {
                    str[0] = 0;
                }
                str[1] = ccKanjiStrSeparate( sm->str, 1 );
                if ( *str[1] == 0 )
                {
                    str[1] = 0;
                }
                str[2] = ccKanjiStrSeparate( sm->str, 2 );
                if ( *str[2] == 0 )
                {
                    str[2] = 0;
                }
                ccLayer *msgLayer;
                if ( eventMng->enablePhase >= 4 )
                {
                    if ( game->status == 2 || game->status == 3 )
                    {
                        while ( dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7 )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( dtMenu->menu == -1 )
                        {
                            dtMenu->openReqNum = 7;
                        }
                        ccEvChangeInfoHidden( ccMsg, str[0], str[1], str[2], 0, grp, eos->msg );
                        ccBreathThread( 10 );
                        while ( ccMsg->Check( 0 ) == 0 )
                        {
                            ccBreathThread( 1 );
                        }
                        if ( ( sm->emode & 0xff ) == 0 )
                        {
                            ccMsg->Close();
                            dtMenu->SetExternFlag( 1 );
                        }
                    }
                    else
                    {
                        while ( ccMenu->CheckMenuType() != -1 )
                        {
                            ccBreathThread( 1 );
                        }
                        ccEvChangeInfoHidden( ccMsg, str[0], str[1], str[2], 0, grp, eos->msg );
                        ccBreathThread( 10 );
                        while ( ccMsg->Check( 0 ) == 0 )
                        {
                            ccBreathThread( 1 );
                        }
                        ccMsg->Close();
                    }
                    ccBreathThread( 10 );
                }
                else
                {
                    if ( sm )
                    {
                        msgLayer = new ccLayer( 242, 0 );
                        msgLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 6.0f / 7.0f );
                        ccInitMenuWindow( msgLayer );
                        ccMsg = new ccMessage;
                        ccMsg->layer = msgLayer;
                    }
                    ccEvChangeInfoHidden( ccMsg, str[0], str[1], str[2], 0, grp, eos->msg );
                    for ( i = 0; i < 10; i++ )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    while ( ccMsg->Check( 0 ) == 0 )
                    {
                        ccBreathThread( 1 );
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    if ( sm )
                    {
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
                    else
                    {
                        ccBreathThread( 1 );
                    }
                }
            }
            break;
        }
        case 10:
        {
            ccEvStream *eos = (ccEvStream *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( game->status == 5 && game->areaPrev == game->area )
                {
                    switch ( game->area )
                    {
                    case 0:
                        ccSetFileListTownDel();
                        break;
                    case 1:
                        fieldSel();
                        ccSetFileListFieldDel();
                        break;
                    case 2:
                        dungeonSel();
                        ccSetFileListDungeonDel();
                        break;
                    }
                    ccFileExistCheck( 0 );
                }
                ccEventStream( eos->num, 1 );
                if ( game->status == 5 && game->areaPrev == game->area )
                {
                    switch ( game->area )
                    {
                    case 0:
                        ccSetFileListTown();
                        break;
                    case 1:
                        fieldSel();
                        ccSetFileListField();
                        break;
                    case 2:
                        dungeonSel();
                        ccSetFileListDungeon();
                        break;
                    }
                    ccFileExistCheck( 0 );
                }
            }
            break;
        }
        case 11:
        {
            ccEvEntry *eos = (ccEvEntry *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( AddEntry( eos ) == -1 )
                {
                    ccASSERT( 0 );
                }
            }
            break;
        }
        case 12:
        {
            ccEvEntryMc *eos = (ccEvEntryMc *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( AddEntryMc( eos ) == -1 )
                {
                    ccASSERT( 0 );
                }
            }
            break;
        }
        case 13:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->type == 2 )
                {
                    for ( i = 0; i < 3; i++ )
                    {
                        if ( ccPartyManager.memberID[i] == eos->code )
                        {
                            ccPartyManager.DelMember( i );
                            break;
                        }
                    }
                    for ( i = 0; i < 5; i++ )
                    {
                        if ( eos->code == ccSpcManager.GetID( i ) )
                        {
                            ccSpcManager.DelSpc( i );
                        }
                    }
                }
                else if ( eos->type == 6 || eos->type == 5 )
                {
                    ccEntryObj *ch = GetEnemy( eos->code );
                    if ( ch )
                    {
                        g_entCtrl->deleteEnemy( ch );
                    }
                }
                else if ( eos->type == -1 )
                {
                    g_entCtrl->deleteAllObject();
                }
            }
            break;
        }
        case 14:
        {
            ccEvOperate *eos = (ccEvOperate *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                AddOperate( eos->num, eos->except, 0 );
            }
            break;
        }
        case 15:
        {
            ccEvOperate *eos = (ccEvOperate *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                DelOperate( eos->num, eos->except, 0 );
            }
            break;
        }
        case 165:
        {
            ccEvOperate *eos = (ccEvOperate *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                AddOperate( eos->num, eos->except, 1 );
            }
            break;
        }
        case 166:
        {
            ccEvOperate *eos = (ccEvOperate *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                DelOperate( eos->num, eos->except, 1 );
            }
            break;
        }
        case 16:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                AddTarget( eos );
            }
            break;
        }
        case 17:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                DelTarget( eos );
            }
            break;
        }
        case 18:
        {
            if ( lv >= 2 )
            {
                MenuBan();
            }
            break;
        }
        case 19:
        {
            if ( lv >= 2 )
            {
                MenuClr();
            }
            break;
        }
        case 20:
        {
            ccEvAreaCode *eos = (ccEvAreaCode *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                AddAreaCode( eos );
            }
            break;
        }
        case 21:
        {
            ccEvAreaCode *eos = (ccEvAreaCode *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                DelAreaCode( eos );
            }
            break;
        }
        case 102:
        {
            ccEvDtList *eos = (ccEvDtList *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( !saveData->CheckWallpaper( eos->num ) )
                {
                    saveData->dtWallpaperList[eos->num / 32] |= 1 << ( eos->num % 32 );
                }
            }
            break;
        }
        case 103:
        {
            ccEvDtList *eos = (ccEvDtList *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( ( saveData->dtBgmList[eos->num / 32] & ( 1 << ( eos->num % 32 ) ) ) == 0 )
                {
                    saveData->dtBgmList[eos->num / 32] |= 1 << ( eos->num % 32 );
                }
            }
            break;
        }
        case 104:
        {
            ccEvBbs *eos = (ccEvBbs *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( saveData->GetBbsState( eos->thread, eos->msg ) == 0 )
                {
                    saveData->bbsList[eos->thread][eos->msg] = 1;
                }
            }
            else if ( lv > 0 )
            {
                saveData->SetBbsRead( eos->thread, eos->msg );
            }
            break;
        }
        case 105:
        {
            ccEvBbs *eos = (ccEvBbs *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->bbsList[eos->thread][eos->msg] = 0;
            }
            break;
        }
        case 106:
        {
            ccEvBbs *eos = (ccEvBbs *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( saveData->GetBbsState( eos->thread, eos->msg ) == 0 )
                {
                    saveData->bbsList[eos->thread][eos->msg] = 7;
                }
            }
            else if ( lv > 0 )
            {
                saveData->SetBbsRead( eos->thread, eos->msg );
            }
            break;
        }
        case 107:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( saveData->GetMailState( eos->msg ) == 0 )
                {
                    saveData->NewMail( eos->msg );
                }
            }
            else if ( lv > 0 )
            {
                saveData->ReadNewMail( eos->msg );
            }
            break;
        }
        case 108:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( saveData->GetMailState( eos->msg ) == 0 )
                {
                    int vol = grp / 50 / 2;
                    if ( vol >= saveData->clearFlag )
                    {
                        saveData->NewMail( eos->msg );
                    }
                }
            }
            else if ( lv > 0 )
            {
                int vol = grp / 50 / 2;
                if ( vol >= saveData->clearFlag )
                {
                    saveData->ReadNewMail( eos->msg );
                }
            }
            break;
        }
        case 109:
        {
            ccEvMailMemSave *eos = (ccEvMailMemSave *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( saveData->GetMailState( eos->msg ) == 0 && ( saveData->partyMemberSave & ( 1 << eos->code ) ) )
                {
                    saveData->NewMail( eos->msg );
                }
            }
            else if ( lv > 0 )
            {
                if ( saveData->partyMemberSave & ( 1 << eos->code ) )
                {
                    saveData->ReadNewMail( eos->msg );
                }
            }
            break;
        }
        case 110:
        {
            ccEvMail *eos = (ccEvMail *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->SetMailState( eos->msg, 0 );
            }
            break;
        }
        case 111:
        {
            ccEvNews *eos = (ccEvNews *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( saveData->webnewsList[eos->news] == 0 )
                {
                    saveData->SetWebnewsList( eos->news, 1 );
                }
            }
            break;
        }
        case 112:
        {
            ccEvNews *eos = (ccEvNews *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->SetWebnewsList( eos->news, 0 );
            }
            break;
        }
        case 22:
        {
            ccEvCamSetVpPos *eos = (ccEvCamSetVpPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                cam.vpTarget[0] = 10.0f * (float)eos->p0;
                cam.vpTarget[1] = 10.0f * (float)eos->p1;
                cam.vpTarget[2] = 10.0f * (float)eos->p2;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 23:
        {
            ccEvCamSetVpChar *eos = (ccEvCamSetVpChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                else
                {
                    ch = ccCheckTargetTypeId( t, eos->code );
                }
                if ( ch == 0 )
                {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector( cam.vpTarget, ch->pos );
                cam.vpTarget[2] += 10.0f * (float)eos->height;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 24:
        {
            ccEvCamSetVpChar *eos = (ccEvCamSetVpChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 1;
                cam.vpRate = 0.0f;
                cam.charType = eos->type;
                cam.charID = eos->code;
                cam.height = 10.0f * (float)eos->height;
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                else
                {
                    ch = ccCheckTargetTypeId( t, eos->code );
                }
                if ( ch == 0 )
                {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector( cam.vpTarget, ch->pos );
                cam.vpTarget[2] += 10.0f * (float)eos->height;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 25:
        {
            ccEvCamSetVpMarker *eos = (ccEvCamSetVpMarker *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                switch ( game->area )
                {
                case 0:
                {
                    ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                    sceVu0CopyVector( cam.vpTarget, dmy->pos );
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
                            sceVu0CopyVector( cam.vpTarget, ep->pos );
                            break;
                        }
                    }
                    break;
                }
                }
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 26:
        {
            ccEvCamSetVpPos *eos = (ccEvCamSetVpPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                float pos[4];
                pos[0] = 10.0f * (float)eos->p0;
                pos[1] = 10.0f * (float)eos->p1;
                pos[2] = 10.0f * (float)eos->p2;
                sceVu0SubVector( pos, pos, cam.vpTarget );
                pos[0] /= 2.0f;
                pos[1] /= 2.0f;
                pos[2] /= 2.0f;
                sceVu0AddVector( cam.vpTarget, cam.vpTarget, pos );
                cam.vpTarget[3] = 1.0f;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 27:
        {
            ccEvCamSetVpChar *eos = (ccEvCamSetVpChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                float pos[4];
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                else
                {
                    ch = ccCheckTargetTypeId( t, eos->code );
                }
                if ( ch == 0 )
                {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector( pos, ch->pos );
                pos[2] += 10.0f * (float)eos->height;
                sceVu0SubVector( pos, pos, cam.vpTarget );
                pos[0] /= 2.0f;
                pos[1] /= 2.0f;
                pos[2] /= 2.0f;
                sceVu0AddVector( cam.vpTarget, cam.vpTarget, pos );
                cam.vpTarget[3] = 1.0f;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 28:
        {
            ccEvCamSetVpMarker *eos = (ccEvCamSetVpMarker *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                float pos[4];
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
                sceVu0SubVector( pos, pos, cam.vpTarget );
                pos[0] /= 2.0f;
                pos[1] /= 2.0f;
                pos[2] /= 2.0f;
                sceVu0AddVector( cam.vpTarget, cam.vpTarget, pos );
                cam.vpTarget[3] = 1.0f;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 29:
        {
            ccEvCamChgVpPos *eos = (ccEvCamChgVpPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = (float)eos->rate;
                cam.vpTarget[0] = 10.0f * (float)eos->p0;
                cam.vpTarget[1] = 10.0f * (float)eos->p1;
                cam.vpTarget[2] = 10.0f * (float)eos->p2;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 30:
        {
            ccEvCamChgVpChar *eos = (ccEvCamChgVpChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = (float)eos->rate;
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                else
                {
                    ch = ccCheckTargetTypeId( t, eos->code );
                }
                if ( ch == 0 )
                {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector( cam.vpTarget, ch->pos );
                cam.vpTarget[2] += 10.0f * (float)eos->height;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 31:
        {
            ccEvCamChgVpChar *eos = (ccEvCamChgVpChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 1;
                cam.vpRate = (float)eos->rate;
                cam.charType = eos->type;
                cam.charID = eos->code;
                cam.height = 10.0f * (float)eos->height;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 32:
        {
            ccEvCamChgVpMarker *eos = (ccEvCamChgVpMarker *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 0;
                cam.vpRate = (float)eos->rate;
                switch ( game->area )
                {
                case 0:
                {
                    ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                    sceVu0CopyVector( cam.vpTarget, dmy->pos );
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
                            sceVu0CopyVector( cam.vpTarget, ep->pos );
                            break;
                        }
                    }
                    break;
                }
                }
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 33:
        {
            ccEvCamSetCp *eos = (ccEvCamSetCp *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.cpCtrl = 2;
                cam.cpRate = 0.0f;
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * (float)eos->dist;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 34:
        {
            ccEvCamChgCp *eos = (ccEvCamChgCp *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.cpCtrl = 2;
                cam.cpRate = (float)eos->rate;
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * (float)eos->dist;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 35:
        {
            ccEvCamChgCp *eos = (ccEvCamChgCp *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.cpCtrl = 3;
                cam.cpRate = DEG2RAD( eos->rate );
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * (float)eos->dist;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 36:
        {
            if ( lv >= 2 )
            {
                cam.cpCtrl = 4;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 37:
        {
            if ( lv >= 2 )
            {
                ccEvMsgData *sm;
                sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                if ( camCtrlType )
                {
                    sm += 55;
                }
                else
                {
                    sm += 7;
                }
                ccMsgData m;
                m.emode = sm->emode;
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate( sm->str, 0 );
                m.str[2] = ccKanjiStrSeparate( sm->str, 1 );
                m.str[3] = ccKanjiStrSeparate( sm->str, 2 );
                if ( camCtrlType )
                {
                    ccMsg->Open( &m, sm->name, 3, 55 );
                }
                else
                {
                    ccMsg->Open( &m, sm->name, 3, 7 );
                }
                cam.cpCtrl = 5;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
                int i = 0;
                while ( i < 150 )
                {
                    if ( camCtrlType == 0 )
                    {
                        if ( ccSys->pad[0].powR >= 32 )
                        {
                            i++;
                        }
                    }
                    else if ( ccSys->pad[0].direct & 0xc )
                    {
                        i++;
                    }
                    ccBreathThread( 1 );
                }
                ccEvVoiceStop();
                ccMsg->Close();
            }
            break;
        }
        case 38:
        {
            if ( lv >= 2 )
            {
                ccEvMsgData *sm;
                sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                if ( camCtrlType )
                {
                    sm += 56;
                }
                else
                {
                    sm += 9;
                }
                ccMsgData m;
                m.emode = sm->emode;
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate( sm->str, 0 );
                m.str[2] = ccKanjiStrSeparate( sm->str, 1 );
                m.str[3] = ccKanjiStrSeparate( sm->str, 2 );
                if ( camCtrlType )
                {
                    ccMsg->Open( &m, sm->name, 3, 56 );
                }
                else
                {
                    ccMsg->Open( &m, sm->name, 3, 9 );
                }
                cam.cpCtrl = 6;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
                int i = 0;
                while ( i < 150 )
                {
                    if ( camCtrlType == 0 )
                    {
                        if ( ccSys->pad[0].direct & 0xa )
                        {
                            i++;
                        }
                    }
                    else if ( ccSys->pad[0].powR >= 32 )
                    {
                        i++;
                    }
                    ccBreathThread( 1 );
                }
                ccEvVoiceStop();
                ccMsg->Close();
            }
            break;
        }
        case 39:
        {
            if ( lv >= 2 )
            {
                ccEvMsgData *sm;
                sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                if ( camCtrlType )
                {
                    sm += 57;
                }
                else
                {
                    sm += 11;
                }
                ccMsgData m;
                m.emode = sm->emode;
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate( sm->str, 0 );
                m.str[2] = ccKanjiStrSeparate( sm->str, 1 );
                m.str[3] = ccKanjiStrSeparate( sm->str, 2 );
                if ( camCtrlType )
                {
                    ccMsg->Open( &m, sm->name, 3, 57 );
                }
                else
                {
                    ccMsg->Open( &m, sm->name, 3, 11 );
                }
                for ( ;; )
                {
                    if ( ccSys->pad[0].push & ( camCtrlType ? 2 : 4 ) )
                    {
                        cam.cpCtrl = 7;
                        if ( camTscb == 0 )
                        {
                            camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                        }
                        break;
                    }
                    ccBreathThread( 1 );
                }
                ccBreathThread( 45 );
                ccEvVoiceStop();
                ccMsg->Close();
            }
            break;
        }
        case 48:
        {
            ccEvCamera *eos = (ccEvCamera *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                cam.vpCtrl = 1;
                cam.vpRate = 0.0f;
                cam.charType = eos->type;
                cam.charID = eos->code;
                cam.height = 10.0f * (float)eos->height;
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                else
                {
                    ch = ccCheckTargetTypeId( t, eos->code );
                }
                if ( ch == 0 )
                {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector( cam.vpTarget, ch->pos );
                cam.vpTarget[2] += 10.0f * (float)eos->height;
                cam.cpCtrl = 2;
                cam.cpRate = 0.0f;
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * (float)eos->dist;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 40:
        {
            ccEvCamz *lzp;
            float lvec[4];
            ccEvCamzSet *eos = (ccEvCamzSet *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                lzp = &cam.zcam[0];
                lzp->ctrlType = 8;
                lzp->spdType = 0;
                lzp->rate = 0.0f;
                lzp->cnt = 0.0f;
                lvec[0] = 10.0f * (float)eos->v0;
                lvec[1] = 10.0f * (float)eos->v1;
                lvec[2] = 10.0f * (float)eos->v2;
                lvec[3] = 1.0f;
                sceVu0CopyVector( lzp->target, lvec );
                cam.vpCtrl = 8;
                cam.vpRate = 0.0f;
                sceVu0CopyVector( cam.vpTarget, lvec );
                lzp = &cam.zcam[1];
                lzp->ctrlType = 8;
                lzp->spdType = 0;
                lzp->rate = 0.0f;
                lzp->cnt = 0.0f;
                lvec[0] = 10.0f * (float)eos->c0;
                lvec[1] = 10.0f * (float)eos->c1;
                lvec[2] = 10.0f * (float)eos->c2;
                lvec[3] = 1.0f;
                sceVu0CopyVector( lzp->target, lvec );
                cam.cpCtrl = 8;
                cam.cpRate = 0.0f;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 41:
        {
            ccEvCamz *lzp;
            float lvec[4];
            ccEvCamzChg *eos = (ccEvCamzChg *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                lzp = &cam.zcam[0];
                lzp->ctrlType = 8;
                lzp->rate = (float)eos->vpRate;
                lzp->cnt = 0.0f;
                lvec[0] = 10.0f * (float)eos->v0;
                lvec[1] = 10.0f * (float)eos->v1;
                lvec[2] = 10.0f * (float)eos->v2;
                lvec[3] = 1.0f;
                sceVu0CopyVector( lzp->target, lvec );
                sceVu0CopyVector( lzp->start, cam.vp );
                sceVu0CopyVector( lzp->now, cam.vp );
                cam.vpCtrl = 8;
                cam.vpRate = (float)eos->vpRate;
                sceVu0CopyVector( cam.vpTarget, lvec );
                lzp = &cam.zcam[1];
                lzp->ctrlType = 8;
                lzp->rate = (float)eos->cpRate;
                lzp->cnt = 0.0f;
                lvec[0] = 10.0f * (float)eos->c0;
                lvec[1] = 10.0f * (float)eos->c1;
                lvec[2] = 10.0f * (float)eos->c2;
                lvec[3] = 1.0f;
                sceVu0CopyVector( lzp->target, lvec );
                sceVu0CopyVector( lzp->start, cam.cp );
                sceVu0CopyVector( lzp->now, cam.cp );
                cam.cpCtrl = 8;
                cam.vpRate = (float)eos->cpRate;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 42:
        {
            ccEvCamz *lzp;
            ccEvCamzType *eos = (ccEvCamzType *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                lzp = &cam.zcam[0];
                lzp->spdType = eos->vsType;
                lzp = &cam.zcam[1];
                lzp->spdType = eos->csType;
            }
            break;
        }
        case 43:
        {
            ccEvCamz *lzp;
            float lvec[4];
            ccEvCamzInpSet *eos = (ccEvCamzInpSet *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->num > 16 )
                {
                    eos->num = 16;
                }
                lzp = &cam.zcam[0];
                lvec[0] = 10.0f * (float)eos->v0;
                lvec[1] = 10.0f * (float)eos->v1;
                lvec[2] = 10.0f * (float)eos->v2;
                lvec[3] = 1.0f;
                sceVu0CopyVector( lzp->inpPos[eos->num], lvec );
                lzp = &cam.zcam[1];
                lvec[0] = 10.0f * (float)eos->c0;
                lvec[1] = 10.0f * (float)eos->c1;
                lvec[2] = 10.0f * (float)eos->c2;
                lvec[3] = 1.0f;
                sceVu0CopyVector( lzp->inpPos[eos->num], lvec );
            }
            break;
        }
        case 44:
        {
            ccEvCamz *lzp;
            ccEvCamzInpChg *eos = (ccEvCamzInpChg *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->num > 16 )
                {
                    eos->num = 16;
                }
                lzp = &cam.zcam[0];
                lzp->ctrlType = 9;
                lzp->inpNum = eos->num;
                lzp->inpAlpha = (float)eos->alpha / 10.0f;
                lzp->rate = (float)eos->vpRate;
                lzp->cnt = 0.0f;
                cam.vpCtrl = 9;
                cam.vpRate = (float)eos->vpRate;
                lzp = &cam.zcam[1];
                lzp->ctrlType = 9;
                lzp->inpNum = eos->num;
                lzp->inpAlpha = (float)eos->alpha / 10.0f;
                lzp->rate = (float)eos->cpRate;
                lzp->cnt = 0.0f;
                cam.cpCtrl = 9;
                cam.vpRate = (float)eos->cpRate;
                if ( camTscb == 0 )
                {
                    camTscb = ccStartThread( (void ( * )( void * ))ccThCameraExecute, 33, 2048 );
                }
            }
            break;
        }
        case 45:
        {
            ccChar *ch = 0;
            ccEvRadiator *eos = (ccEvRadiator *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->type )
                {
                    int t = 1 << eos->type;
                    if ( t & 4 )
                    {
                        ch = GetSpc( eos->code );
                    }
                    else if ( t & 0x18 )
                    {
                        ch = (ccChar *)GetNpc( eos->code );
                    }
                    else if ( t & 0x60 )
                    {
                        ch = (ccChar *)GetEnemy( eos->code );
                    }
                    else
                    {
                        ch = ccCheckTargetTypeId( t, eos->code );
                    }
                }
                ccEntryParam param;
                ccEntryParamClear( &param );
                param.pos[0] = 10.0f * (float)eos->px;
                param.pos[1] = 10.0f * (float)eos->py;
                param.pos[2] = 10.0f * (float)eos->pz;
                param.dirc[0] = 0.0f;
                param.dirc[1] = DEG2RAD( eos->dy );
                param.dirc[2] = DEG2RAD( eos->dz );
                param.type = 1;
                param.id = 19;
                param.area = game->area;
                param.floor = game->floor;
                param.block = game->block;
                param.entRoot = 0;
                param.param[2] = eos->rtype;
                param.param[3] = (int)ch;
                switch ( game->area )
                {
                case 0:
                    param.areaNum = game->town;
                    break;
                case 1:
                    param.areaNum = game->field;
                    break;
                case 2:
                    param.areaNum = game->dungeon;
                    break;
                }
                g_entCtrl->entryObject( &param );
            }
            break;
        }
        case 46:
        {
            ccEvBossSmoke *eos = (ccEvBossSmoke *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccEntryObj *lobj = g_entCtrl->gimHead;
                for ( int i = 0; i < g_entCtrl->gimNum; i++ )
                {
                    if ( lobj->entParam.id == 19 )
                    {
                        goto found;
                    }
                    lobj = lobj->next;
                }
                ccEntryParam param;
                ccEntryParamClear( &param );
                param.pos[0] = 10.0f * (float)eos->px;
                param.pos[1] = 10.0f * (float)eos->py;
                param.pos[2] = 10.0f * (float)eos->pz;
                param.dirc[0] = 0.0f;
                param.dirc[1] = 0.0f;
                param.dirc[2] = 0.0f;
                param.type = 1;
                param.id = 19;
                param.area = 2;
                param.floor = eos->floor;
                param.block = eos->block;
                param.entRoot = 0;
                param.areaNum = game->dungeon;
                g_entCtrl->entryObject( &param );
                found:;
            }
            break;
        }
        case 47:
        {
            if ( lv >= 2 )
            {
                ccEntryObj *lobj = g_entCtrl->gimHead;
                for ( int i = 0; i < g_entCtrl->gimNum; i++ )
                {
                    if ( lobj->entParam.id == 19 )
                    {
                        g_entCtrl->deleteGimmick( lobj );
                    }
                    lobj = lobj->next;
                }
            }
            break;
        }
        case 49:
        {
            if ( lv >= 2 )
            {
                changeCamera( 1 );
                camResetFlag = 0;
                if ( camTscb )
                {
                    ccDeleteThread( camTscb );
                    camTscb = 0;
                }
            }
            break;
        }
        case 50:
        {
            if ( lv >= 2 )
            {
                changeCamera( normalCamID );
                camResetFlag = 0;
                cameraSoftReset();
                if ( camTscb )
                {
                    ccDeleteThread( camTscb );
                    camTscb = 0;
                }
            }
            break;
        }
        case 51:
        {
            ccEvPcAct *eos = (ccEvPcAct *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code == 29 || eos->code == 158 )
                {
                    ccMerchan *ch = (ccMerchan *)GetNpc( eos->code );
                    if ( ch )
                    {
                        ch->actNum = eos->param;
                        ch->actProcess = 0;
                    }
                }
                else
                {
                    ccRtownPC *ch = (ccRtownPC *)GetNpc( eos->code );
                    if ( ch )
                    {
                        ch->evActNum = eos->param;
                        ch->evActProcess = 0;
                    }
                }
            }
            break;
        }
        case 52:
        {
            ccEvPcMovePos *eos = (ccEvPcMovePos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code != 29 && eos->code != 158 )
                {
                    ccRtownPC *ch = (ccRtownPC *)GetNpc( eos->code );
                    if ( ch )
                    {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        float pos[4];
                        pos[0] = 10.0f * (float)eos->p0;
                        pos[1] = 10.0f * (float)eos->p1;
                        pos[2] = 10.0f * (float)eos->p2;
                        pos[3] = 1.0f;
                        sceVu0CopyVector( ch->evNextPos, pos );
                    }
                }
            }
            break;
        }
        case 53:
        {
            ccEvPcMoveRD *eos = (ccEvPcMoveRD *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code != 29 && eos->code != 158 )
                {
                    ccRtownPC *ch = (ccRtownPC *)GetNpc( eos->code );
                    if ( ch )
                    {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        float pos[4];
                        sceVu0CopyVector( pos, ch->pos );
                        float rot = DEG2RAD( eos->rot );
                        float dist = 10.0f * (float)eos->dist;
                        pos[0] += dist * sinf( rot );
                        pos[1] -= dist * cosf( rot );
                        sceVu0CopyVector( ch->evNextPos, pos );
                    }
                }
            }
            break;
        }
        case 54:
        {
            ccEvPcMoveMarker *eos = (ccEvPcMoveMarker *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code != 29 && eos->code != 158 )
                {
                    ccRtownPC *ch = (ccRtownPC *)GetNpc( eos->code );
                    if ( ch )
                    {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        float pos[4];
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
                        pos[3] = 1.0f;
                        sceVu0CopyVector( ch->evNextPos, pos );
                    }
                }
            }
            break;
        }
        case 55:
        {
            ccEvPcMoveChar *eos = (ccEvPcMoveChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code != 29 && eos->code != 158 )
                {
                    ccRtownPC *ch = (ccRtownPC *)GetNpc( eos->code );
                    if ( ch )
                    {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        ccChar *tch = 0;
                        int t = 1 << eos->typet;
                        if ( t & 4 )
                        {
                            tch = GetSpc( eos->codet );
                        }
                        else if ( t & 0x18 )
                        {
                            tch = (ccChar *)GetNpc( eos->codet );
                        }
                        else if ( t & 0x60 )
                        {
                            tch = (ccChar *)GetEnemy( eos->codet );
                        }
                        if ( tch )
                        {
                            float post[4];
                            sceVu0CopyVector( post, tch->pos );
                            float rot = DEG2RAD( eos->rot );
                            float dist = 10.0f * (float)eos->dist;
                            post[0] += dist * sinf( rot );
                            post[1] -= dist * cosf( rot );
                            sceVu0CopyVector( ch->evNextPos, post );
                        }
                    }
                }
            }
            break;
        }
        case 60:
        {
            ccEvPcAct *eos = (ccEvPcAct *)eot;
            ccSpcChar *ch;
            int j;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ch = 0;
                if ( eos->code >= 0 )
                {
                    for ( j = 0; j < 5; j++ )
                    {
                        if ( eos->code == ccSpcManager.GetID( j ) )
                        {
                            ch = ccSpcManager.registry[j].charPtr;
                            break;
                        }
                    }
                    if ( ch )
                    {
                        switch ( eos->param )
                        {
                        case 0:
                            ch->ai->manualSW = 0;
                            break;
                        case 1:
                            if ( ch->base->id == 0 )
                            {
                                ch->ManualModeAI( 1 );
                            }
                            else
                            {
                                ch->ai->manualSW = 0;
                            }
                            break;
                        case 2:
                        case 8:
                            ch->ManualModeAI( 1 );
                            ch->ai->SetRemoteCmd( 0 );
                            break;
                        case 3:
                            ch->ManualModeAI( 1 );
                            ch->ai->SetRemoteCmd( 3 );
                            break;
                        case 4:
                            ch->ManualModeAI( 1 );
                            ch->ai->SetRemoteCmd( 4 );
                            break;
                        case 5:
                            ch->ManualModeAI( 1 );
                            ch->ai->SetRemoteCmd( 5 );
                            break;
                        case 6:
                            ch->ManualModeAI( 1 );
                            ch->ai->SetRemoteCmd( 6 );
                            break;
                        case 7:
                            ch->ManualModeAI( 1 );
                            ch->ai->SetRemoteCmd( 7 );
                            break;
                        }
                        switch ( eos->param )
                        {
                        case 1:
                        case 8:
                            ch->noDeathFlag = 1;
                            ccEntryCmnd( ch );
                            break;
                        case 5:
                            ch->noDeathFlag = 1;
                            break;
                        default:
                            ch->noDeathFlag = 0;
                            break;
                        }
                    }
                }
                else if ( eos->code == -3 )
                {
                    for ( i = 0; i < 3; i++ )
                    {
                        int code = ccPartyManager.memberID[i];
                        if ( code >= 0 )
                        {
                            for ( j = 0; j < 5; j++ )
                            {
                                if ( code == ccSpcManager.GetID( j ) )
                                {
                                    ch = ccSpcManager.registry[j].charPtr;
                                    if ( ch )
                                    {
                                        switch ( eos->param )
                                        {
                                        case 0:
                                        case 1:
                                            ch->ai->manualSW = 0;
                                            break;
                                        case 2:
                                        case 8:
                                            ch->ManualModeAI( 1 );
                                            ch->ai->SetRemoteCmd( 0 );
                                            break;
                                        case 3:
                                            ch->ManualModeAI( 1 );
                                            ch->ai->SetRemoteCmd( 3 );
                                            break;
                                        case 4:
                                            ch->ManualModeAI( 1 );
                                            ch->ai->SetRemoteCmd( 4 );
                                            break;
                                        case 5:
                                            ch->ManualModeAI( 1 );
                                            ch->ai->SetRemoteCmd( 5 );
                                            break;
                                        case 6:
                                            ch->ManualModeAI( 1 );
                                            ch->ai->SetRemoteCmd( 6 );
                                            break;
                                        case 7:
                                            ch->ManualModeAI( 1 );
                                            ch->ai->SetRemoteCmd( 7 );
                                            break;
                                        }
                                        switch ( eos->param )
                                        {
                                        case 1:
                                        case 8:
                                            ch->noDeathFlag = 1;
                                            ccEntryCmnd( ch );
                                            break;
                                        case 5:
                                            ch->noDeathFlag = 1;
                                            break;
                                        default:
                                            ch->noDeathFlag = 0;
                                            break;
                                        }
                                    }

                                    break;
                                }
                            }
                        }
                    }
                }
                else
                {
                    int code = ccPartyManager.memberID[-eos->code];
                    if ( code >= 0 )
                    {
                        for ( j = 0; j < 5; j++ )
                        {
                            if ( code == ccSpcManager.GetID( j ) )
                            {
                                ch = ccSpcManager.registry[j].charPtr;
                                if ( ch )
                                {
                                    switch ( eos->param )
                                    {
                                    case 0:
                                    case 1:
                                        ch->ai->manualSW = 0;
                                        break;
                                    case 2:
                                    case 8:
                                        ch->ManualModeAI( 1 );
                                        ch->ai->SetRemoteCmd( 0 );
                                        break;
                                    case 3:
                                        ch->ManualModeAI( 1 );
                                        ch->ai->SetRemoteCmd( 3 );
                                        break;
                                    case 4:
                                        ch->ManualModeAI( 1 );
                                        ch->ai->SetRemoteCmd( 4 );
                                        break;
                                    case 5:
                                        ch->ManualModeAI( 1 );
                                        ch->ai->SetRemoteCmd( 5 );
                                        break;
                                    case 6:
                                        ch->ManualModeAI( 1 );
                                        ch->ai->SetRemoteCmd( 6 );
                                        break;
                                    case 7:
                                        ch->ManualModeAI( 1 );
                                        ch->ai->SetRemoteCmd( 7 );
                                        break;
                                    }
                                    switch ( eos->param )
                                    {
                                    case 1:
                                    case 8:
                                        ch->noDeathFlag = 1;
                                        ccEntryCmnd( ch );
                                        break;
                                    case 5:
                                        ch->noDeathFlag = 1;
                                        break;
                                    default:
                                        ch->noDeathFlag = 0;
                                        break;
                                    }
                                }

                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 61:
        {
            ccEvPcMovePos *eos = (ccEvPcMovePos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch;
                if ( eos->code >= 0 )
                {
                    ch = GetSpc( eos->code );
                }
                else
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[-eos->code];
                }
                if ( ch )
                {
                    ch->ManualModeAI( 1 );
                    ch->ai->SetRemoteCmd( 1 );
                    float pos[4];
                    pos[0] = 10.0f * (float)eos->p0;
                    pos[1] = 10.0f * (float)eos->p1;
                    pos[2] = 10.0f * (float)eos->p2;
                    pos[3] = 1.0f;
                    ch->ai->SetGoalPos( pos, 0 );
                }
            }
            break;
        }
        case 164:
        {
            ccEvPcMovePos *eos = (ccEvPcMovePos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch;
                if ( eos->code >= 0 )
                {
                    ch = GetSpc( eos->code );
                }
                else
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[-eos->code];
                }
                if ( ch )
                {
                    ch->ManualModeAI( 1 );
                    ch->ai->SetRemoteCmd( 2 );
                    float pos[4];
                    pos[0] = 10.0f * (float)eos->p0;
                    pos[1] = 10.0f * (float)eos->p1;
                    pos[2] = 10.0f * (float)eos->p2;
                    pos[3] = 1.0f;
                    ch->ai->SetGoalPos( pos, 0 );
                }
            }
            break;
        }
        case 62:
        {
            ccEvPcMoveRD *eos = (ccEvPcMoveRD *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch = ccEvFindSpc( eos->code );
                if ( ch )
                {
                    ch->ManualModeAI( 1 );
                    ch->ai->SetRemoteCmd( 1 );
                    float pos[4];
                    sceVu0CopyVector( pos, ch->pos );
                    float rot = DEG2RAD( eos->rot );
                    float dist = 10.0f * (float)eos->dist;
                    pos[0] += dist * sinf( rot );
                    pos[1] -= dist * cosf( rot );
                    ch->ai->SetGoalPos( pos, 0 );
                }
            }
            break;
        }
        case 63:
        {
            ccEvPcMoveMarker *eos = (ccEvPcMoveMarker *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch = ccEvFindSpc( eos->code );
                if ( ch )
                {
                    ch->ManualModeAI( 1 );
                    ch->ai->SetRemoteCmd( 1 );
                    float pos[4];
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
                    pos[3] = 1.0f;
                    ch->ai->SetGoalPos( pos, 0 );
                }
            }
            break;
        }
        case 64:
        {
            ccEvPcMoveChar *eos = (ccEvPcMoveChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch = ccEvFindSpc( eos->code );
                if ( ch )
                {
                    ch->ManualModeAI( 1 );
                    ch->ai->SetRemoteCmd( 1 );
                    ccChar *tch = 0;
                    int t = 1 << eos->typet;
                    if ( t & 4 )
                    {
                        tch = (ccChar *)GetSpc( eos->codet );
                    }
                    else if ( t & 0x18 )
                    {
                        tch = (ccChar *)GetNpc( eos->codet );
                    }
                    else if ( t & 0x60 )
                    {
                        tch = (ccChar *)GetEnemy( eos->codet );
                    }
                    if ( tch )
                    {
                        float post[4];
                        sceVu0CopyVector( post, tch->pos );
                        float rot = DEG2RAD( eos->rot );
                        float dist = 10.0f * (float)eos->dist;
                        post[0] += dist * sinf( rot );
                        post[1] -= dist * cosf( rot );
                        ch->ai->SetGoalPos( post, 0 );
                    }
                }
            }
            break;
        }
        case 65:
        {
            ccEvPcAct *eos = (ccEvPcAct *)eot;
            int j;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code >= 0 )
                {
                    for ( j = 0; j < 5; j++ )
                    {
                        if ( eos->code == ccSpcManager.GetID( j ) )
                        {
                            ccSpcManager.registry[j].bootParam = eos->param;
                            break;
                        }
                    }
                }
                else if ( eos->code == -3 )
                {
                    for ( i = 0; i < 3; i++ )
                    {
                        int code = ccPartyManager.memberID[i];
                        if ( code >= 0 )
                        {
                            for ( j = 0; j < 5; j++ )
                            {
                                if ( code == ccSpcManager.GetID( j ) )
                                {
                                    ccSpcManager.registry[j].bootParam = eos->param;
                                    break;
                                }
                            }
                        }
                    }
                }
                else
                {
                    int code = ccPartyManager.memberID[-eos->code];
                    if ( code >= 0 )
                    {
                        for ( j = 0; j < 5; j++ )
                        {
                            if ( code == ccSpcManager.GetID( j ) )
                            {
                                ccSpcManager.registry[j].bootParam = eos->param;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 66:
        {
            ccEvPcAct *eos = (ccEvPcAct *)eot;
            ccSpcChar *ch;
            int j;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code >= 0 )
                {
                    for ( j = 0; j < 5; j++ )
                    {
                        if ( eos->code == ccSpcManager.GetID( j ) )
                        {
                            ch = ccSpcManager.registry[j].charPtr;
                            if ( ch )
                            {
                                if ( eos->param == 0 )
                                {
                                    ccDeleteCmnd( ch );
                                }
                                else
                                {
                                    ccEntryCmnd( ch );
                                }
                            }
                            break;
                        }
                    }
                }
                else if ( eos->code == -3 )
                {
                    for ( i = 0; i < 3; i++ )
                    {
                        int code = ccPartyManager.memberID[i];
                        ccSpcChar *ch;
                        if ( code >= 0 )
                        {
                            for ( j = 0; j < 5; j++ )
                            {
                                if ( code == ccSpcManager.GetID( j ) )
                                {
                                    ch = ccSpcManager.registry[j].charPtr;
                                    if ( ch )
                                    {
                                        if ( eos->param == 0 )
                                        {
                                            ccDeleteCmnd( ch );
                                        }
                                        else
                                        {
                                            ccEntryCmnd( ch );
                                        }
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                else
                {
                    int code = ccPartyManager.memberID[-eos->code];
                    ccSpcChar *ch;
                    if ( code >= 0 )
                    {
                        for ( j = 0; j < 5; j++ )
                        {
                            if ( code == ccSpcManager.GetID( j ) )
                            {
                                ch = ccSpcManager.registry[j].charPtr;
                                if ( ch )
                                {
                                    if ( eos->param == 0 )
                                    {
                                        ccDeleteCmnd( ch );
                                    }
                                    else
                                    {
                                        ccEntryCmnd( ch );
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 56:
        {
            ccEvPcPos *eos = (ccEvPcPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = (ccChar *)GetNpc( eos->code );
                if ( ch )
                {
                    switch ( game->area )
                    {
                    case 0:
                    {
                        ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                        sceVu0CopyVector( ch->pos, dmy->pos );
                        sceVu0CopyVector( ch->dirc, dmy->rot );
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
                                sceVu0CopyVector( ch->pos, ep->pos );
                                float rot[4];
                                rot[0] = 0.0f;
                                rot[1] = 0.0f;
                                rot[2] = ep->dirc;
                                rot[3] = 1.0f;
                                sceVu0CopyVector( ch->dirc, rot );
                                break;
                            }
                        }
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 57:
        {
            ccEvPcPosDirect *eos = (ccEvPcPosDirect *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = (ccChar *)GetNpc( eos->code );
                if ( ch )
                {
                    float pos[4];
                    pos[0] = 10.0f * (float)eos->p0;
                    pos[1] = 10.0f * (float)eos->p1;
                    pos[2] = 10.0f * (float)eos->p2;
                    pos[3] = 1.0f;
                    sceVu0CopyVector( ch->pos, pos );
                }
            }
            break;
        }
        case 58:
        {
            ccEvPcRot *eos = (ccEvPcRot *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = (ccChar *)GetNpc( eos->code );
                if ( ch )
                {
                    float rot[4];
                    ccEntryObj *lo = (ccEntryObj *)ch;
                    rot[0] = 0.0f;
                    rot[1] = 0.0f;
                    rot[2] = DEG2RAD( eos->dirc );
                    rot[3] = 1.0f;
                    int p = eos->chg;
                    if ( p != 0 )
                    {
                        ccEvSetObjRot( lo, eos->dirc, p );
                    }
                    else
                    {
                        sceVu0CopyVector( ch->dirc, rot );
                    }
                }
            }
            break;
        }
        case 59:
        {
            ccEvPcRotChar *eos = (ccEvPcRotChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = (ccChar *)GetNpc( eos->code );
                if ( ch )
                {
                    ccChar *tch = 0;
                    int t = 1 << eos->typet;
                    if ( t & 4 )
                    {
                        tch = (ccChar *)GetSpc( eos->codet );
                    }
                    else if ( t & 0x18 )
                    {
                        tch = (ccChar *)GetNpc( eos->codet );
                    }
                    else if ( t & 0x60 )
                    {
                        tch = (ccChar *)GetEnemy( eos->codet );
                    }
                    if ( tch )
                    {
                        float pos[4];
                        float post[4];
                        float rot[4];
                        ccEntryObj *lo = (ccEntryObj *)ch;
                        sceVu0CopyVector( pos, ch->pos );
                        sceVu0CopyVector( post, tch->pos );
                        rot[0] = 0.0f;
                        rot[1] = 0.0f;
                        rot[2] = ccGetDirc( pos, post );
                        rot[3] = 1.0f;
                        int p = eos->chg;
                        if ( p != 0 )
                        {
                            ccEvSetObjDirc( lo, rot[2], p );
                        }
                        else
                        {
                            sceVu0CopyVector( ch->dirc, rot );
                        }
                    }
                }
            }
            break;
        }
        case 67:
        {
            ccEvPcPos *eos = (ccEvPcPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch;
                if ( eos->code >= 0 )
                {
                    ch = GetSpc( eos->code );
                }
                else
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[-eos->code];
                }
                if ( ch )
                {
                    switch ( game->area )
                    {
                    case 0:
                    {
                        ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                        sceVu0CopyVector( ch->pos, dmy->pos );
                        ch->ai->SetDircZ( RAD2DEG( dmy->rot[2] ) );
                        break;
                    }
                    case 1:
                    case 2:
                    {
                        if ( eos->marker >= 0 )
                        {
                            for ( int i = 0; i < 16; i++ )
                            {
                                ccEvPos *ep = &evPos[i];
                                if ( ep->posnum == eos->marker )
                                {
                                    sceVu0CopyVector( ch->pos, ep->pos );
                                    ch->ai->SetDircZ( RAD2DEG( ep->dirc ) );
                                    break;
                                }
                            }
                        }
                        else
                        {
                            float tp[4];
                            sceVu0CopyVector( tp, ch->pos );
                            float td = ccGetDircPL( tp );
                            tp[0] = -200.0f * sinf( td );
                            tp[1] = 200.0f * cosf( td );
                            ccTransPosP2W( tp, tp );
                            sceVu0CopyVector( ch->pos, tp );
                        }
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 68:
        {
            ccEvPcPos *eos = (ccEvPcPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch = (ccSpcChar *)ccPartyManager.memberChar[1];
                if ( ch == 0 )
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[2];
                }
                else if ( eos->code == ch->GetBaseParam()->id )
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[2];
                }
                if ( ch && eos->code == ch->GetBaseParam()->id )
                {
                    ch = 0;
                }
                if ( ch )
                {
                    switch ( game->area )
                    {
                    case 0:
                    {
                        ccDummyPosRotChunk *dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                        sceVu0CopyVector( ch->pos, dmy->pos );
                        ch->ai->SetDircZ( RAD2DEG( dmy->rot[2] ) );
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
                                sceVu0CopyVector( ch->pos, ep->pos );
                                ch->ai->SetDircZ( RAD2DEG( ep->dirc ) );
                                break;
                            }
                        }
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 70:
        {
            ccEvPcPosDirect *eos = (ccEvPcPosDirect *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch;
                if ( eos->code >= 0 )
                {
                    ch = GetSpc( eos->code );
                }
                else
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[-eos->code];
                }
                if ( ch )
                {
                    float pos[4];
                    pos[0] = 10.0f * (float)eos->p0;
                    pos[1] = 10.0f * (float)eos->p1;
                    pos[2] = 10.0f * (float)eos->p2;
                    pos[3] = 1.0f;
                    sceVu0CopyVector( ch->pos, pos );
                }
            }
            break;
        }
        case 69:
        {
            ccEvPcPosDirect *eos = (ccEvPcPosDirect *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch = (ccSpcChar *)ccPartyManager.memberChar[1];
                if ( ch == 0 )
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[2];
                }
                else if ( eos->code == ch->GetBaseParam()->id )
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[2];
                }
                if ( ch && eos->code == ch->GetBaseParam()->id )
                {
                    ch = 0;
                }
                if ( ch )
                {
                    float pos[4];
                    pos[0] = 10.0f * (float)eos->p0;
                    pos[1] = 10.0f * (float)eos->p1;
                    pos[2] = 10.0f * (float)eos->p2;
                    pos[3] = 1.0f;
                    sceVu0CopyVector( ch->pos, pos );
                }
            }
            break;
        }
        case 71:
        {
            ccEvPcRot *eos = (ccEvPcRot *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch;
                if ( eos->code >= 0 )
                {
                    ch = GetSpc( eos->code );
                }
                else
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[-eos->code];
                }
                if ( ch )
                {
                    if ( eos->chg != 0 )
                    {
                        ccEvSetAiRot( ch->ai, eos->dirc, eos->chg );
                    }
                    else
                    {
                        ch->ai->SetDircZ( eos->dirc );
                    }
                }
            }
            break;
        }
        case 72:
        {
            ccEvPcRotChar *eos = (ccEvPcRotChar *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSpcChar *ch;
                if ( eos->code >= 0 )
                {
                    ch = GetSpc( eos->code );
                }
                else
                {
                    ch = (ccSpcChar *)ccPartyManager.memberChar[-eos->code];
                }
                if ( ch )
                {
                    ccChar *tch = 0;
                    int t = 1 << eos->typet;
                    if ( t & 4 )
                    {
                        tch = (ccChar *)GetSpc( eos->codet );
                    }
                    else if ( t & 0x18 )
                    {
                        tch = (ccChar *)GetNpc( eos->codet );
                    }
                    else if ( t & 0x60 )
                    {
                        tch = (ccChar *)GetEnemy( eos->codet );
                    }
                    if ( tch )
                    {
                        float pos[4];
                        float post[4];
                        sceVu0CopyVector( pos, ch->pos );
                        sceVu0CopyVector( post, tch->pos );
                        float dirc = ccGetDirc( pos, post );
                        if ( eos->chg != 0 )
                        {
                            ccEvSetAiDirc( ch->ai, dirc, eos->chg );
                        }
                        else
                        {
                            ch->ai->SetDircZ( RAD2DEG( dirc ) );
                        }
                    }
                }
            }
            break;
        }
        case 73:
        {
            ccEvCondition *eos = (ccEvCondition *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = GetSpc( eos->code );
                if ( ch )
                {
                    ccItemSkillCompel( ch, ch, eos->skill, 0 );
                }
            }
            break;
        }
        case 74:
        {
            ccEvPcPos *eos = (ccEvPcPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = (ccChar *)GetEnemy( eos->code );
                if ( ch )
                {
                    for ( int i = 0; i < 16; i++ )
                    {
                        ccEvPos *ep = &evPos[i];
                        if ( ep->posnum == eos->marker )
                        {
                            sceVu0CopyVector( ch->pos, ep->pos );
                            float rot[4];
                            rot[0] = 0.0f;
                            rot[1] = 0.0f;
                            rot[2] = ep->dirc;
                            rot[3] = 1.0f;
                            sceVu0CopyVector( ch->dirc, rot );
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 75:
        {
            ccEvAffect *eos = (ccEvAffect *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = (ccChar *)GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                if ( ch )
                {
                    ch->affectMask |= 1 << eos->param;
                }
            }
            break;
        }
        case 76:
        {
            ccEvAffect *eos = (ccEvAffect *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = (ccChar *)GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                if ( ch )
                {
                    ch->affectMask &= ~( 1 << eos->param );
                }
            }
            break;
        }
        case 77:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccPartyManager.AddMember( eos->code );
                if ( enablePhase > 3 )
                {
                    ccMenu->SetMenuFace( eos->code );
                }
            }
            break;
        }
        case 78:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->code < 0 )
                {
                    if ( eos->code == -3 )
                    {
                        for ( i = 0; i < 3; i++ )
                        {
                            ccPartyManager.DelMember( i );
                        }
                    }
                    else
                    {
                        for ( i = 0; i < 3; i++ )
                        {
                            if ( -eos->code == i )
                            {
                                ccPartyManager.DelMember( i );
                                break;
                            }
                        }
                    }
                }
                else
                {
                    for ( i = 0; i < 3; i++ )
                    {
                        if ( eos->code == ccPartyManager.memberID[i] )
                        {
                            ccPartyManager.DelMember( i );
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 79:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->partyMemberFlag |= 1 << eos->code;
                saveData->partyMemberExp |= 1 << eos->code;
            }
            break;
        }
        case 80:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( lv >= 2 )
                {
                    ccSeOn( 74 );
                    char str0[64];
                    strcpy( str0, "#Y" );
                    char *str1 = ccKanjiStrSeparate( getItemMenuStr, 0 );
                    strcat( str0, saveData->spcParam[eos->code].base.name );
                    strcat( str0, ccKanjiStrSeparate( getItemMenuStr, 6 ) );
                    DispInfo( str1, str0, 0 );
                }
                saveData->partyMemberFlag |= 1 << eos->code;
                saveData->partyMemberExp |= 1 << eos->code;
            }
            break;
        }
        case 81:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->partyMemberCall |= 1 << eos->code;
                if ( saveData->partyMemberCall & 0x80000000 )
                {
                    saveData->partyMemberCallStore |= 1 << eos->code;
                }
            }
            break;
        }
        case 82:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( saveData->partyMemberCall & 0x80000000 )
                {
                    saveData->partyMemberCallStore |= 1 << eos->code;
                }
                else
                {
                    saveData->partyMemberCall |= 1 << eos->code;
                }
            }
            break;
        }
        case 83:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->partyMemberCall &= ~( 1 << eos->code );
                if ( saveData->partyMemberCall & 0x80000000 )
                {
                    saveData->partyMemberCallStore &= ~( 1 << eos->code );
                }
            }
            break;
        }
        case 84:
        {
            if ( lv > 0 )
            {
                saveData->partyMemberCallStore = saveData->partyMemberCall;
                saveData->partyMemberCall |= 0x80000000;
                for ( i = 0; i < 18; i++ )
                {
                    saveData->partyMemberCall &= ~( 1 << i );
                }
            }
            break;
        }
        case 85:
        {
            if ( lv > 0 )
            {
                saveData->partyMemberCall = saveData->partyMemberCallStore;
                saveData->partyMemberCallStore = 0;
            }
            break;
        }
        case 86:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->partyMemberExp |= 1 << eos->code;
            }
            break;
        }
        case 87:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->partyMemberExp &= ~( 1 << eos->code );
            }
            break;
        }
        case 88:
        {
            if ( lv >= 2 )
            {
                saveData->partyMemberSave = 0;
                for ( i = 0; i < 3; i++ )
                {
                    int id = ccPartyManager.memberID[i];
                    if ( id >= 0 )
                    {
                        saveData->partyMemberSave |= 1 << id;
                    }
                }
            }
            break;
        }
        case 89:
        {
            ccEvAreaCodeAdd *eos = (ccEvAreaCodeAdd *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                EVENTAREA_INFO *info = worldman->GetEventAreaInfo( eos->code );
                WORDPARAM *a = worldman->GetWordParamFromEvCode( eos->code, 0 );
                WORDPARAM *b = worldman->GetWordParamFromEvCode( eos->code, 1 );
                WORDPARAM *c = worldman->GetWordParamFromEvCode( eos->code, 2 );
                saveData->SetGateList( info->server, eos->code );
                saveData->wordList[a->ID / 32] |= 1 << ( a->ID % 32 );
                saveData->wordList[b->ID / 32] |= 1 << ( b->ID % 32 );
                saveData->wordList[c->ID / 32] |= 1 << ( c->ID % 32 );
            }
            break;
        }
        case 90:
        {
            ccEvAreaCodeAdd *eos = (ccEvAreaCodeAdd *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                EVENTAREA_INFO *info = worldman->GetEventAreaInfo( eos->code );
                WORDPARAM *a = worldman->GetWordParamFromEvCode( eos->code, 0 );
                WORDPARAM *b = worldman->GetWordParamFromEvCode( eos->code, 1 );
                WORDPARAM *c = worldman->GetWordParamFromEvCode( eos->code, 2 );
                if ( lv >= 2 )
                {
                    ccSeOn( 74 );
                    char str0[64];
                    strcpy( str0, "#B" );
                    strcat( str0, ccKanjiStrSeparate( serverStr, info->server ) );
                    strcat( str0, " " );
                    strcat( str0, info->wordA );
                    strcat( str0, " " );
                    strcat( str0, info->wordB );
                    strcat( str0, " " );
                    strcat( str0, info->wordC );
                    DispInfo( str0, ccKanjiStrSeparate( getItemMenuStr, 7 ), 0 );
                }
                saveData->SetGateList( info->server, eos->code );
                saveData->wordList[a->ID / 32] |= 1 << ( a->ID % 32 );
                saveData->wordList[b->ID / 32] |= 1 << ( b->ID % 32 );
                saveData->wordList[c->ID / 32] |= 1 << ( c->ID % 32 );
            }
            break;
        }
        case 91:
        {
            ccEvAreaCodeAdd *eos = (ccEvAreaCodeAdd *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                EVENTAREA_INFO *info = worldman->GetEventAreaInfo( eos->code );
                saveData->gateListMark[info->server][eos->code / 32] |= 1 << ( eos->code % 32 );
            }
            break;
        }
        case 92:
        {
            ccEvAreaCodeAdd *eos = (ccEvAreaCodeAdd *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                EVENTAREA_INFO *info = worldman->GetEventAreaInfo( eos->code );
                saveData->gateListMark[info->server][eos->code / 32] &= ~( 1 << ( eos->code % 32 ) );
            }
            break;
        }
        case 93:
        {
            ccEvAddItem *eos = (ccEvAddItem *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                ccChar *spc;
                if ( lv < 2 || eos->code == 0 || eos->category < 0 || eos->category > 9 || ( spc = (ccChar *)GetSpc( eos->code ) ) == 0 )
                {
                    saveData->AddItem( eos->code, eos->category, eos->id, eos->num );
                }
                else
                {
                    ccMenu->AddSpcItem( spc, eos->category, eos->id, eos->num, 0 );
                }
            }
            break;
        }
        case 94:
        {
            ccEvAddItem *eos = (ccEvAddItem *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( lv < 2 )
                {
                    saveData->AddItem( eos->code, eos->category, eos->id, eos->num );
                }
                else
                {
                    ccMenu->itemNum = ( eos->category << 16 ) | eos->id;
                    ccMenu->openReqNum = 29;
                    ccMenu->mode = 0;
                    ccMenu->firstTime = 1;
                    ccBreathThread( eos->code );
                    while ( ccMenu->CheckMenuType() != -1 )
                    {
                        ccBreathThread( 1 );
                    }
                    ccMenu->panelStatus = 3;
                }
            }
            break;
        }
        case 95:
        {
            ccEvAddItem *eos = (ccEvAddItem *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->DelItem( eos->code, eos->category, eos->id, eos->num );
            }
            break;
        }
        case 96:
        {
            ccEvAddGold *eos = (ccEvAddGold *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                ccSpcParam *ch = &saveData->spcParam[eos->code];
                ch->base.gold += eos->num;
                if ( ch->base.gold > 9999999 )
                {
                    ch->base.gold = 9999999;
                }
                else if ( ch->base.gold < 0 )
                {
                    ch->base.gold = 0;
                }
            }
            break;
        }
        case 167:
        {
            ccEvDtItem *eos = (ccEvDtItem *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( lv >= 2 )
                {
                    ccSeOn( 74 );
                    char str0[64];
                    char str1[8];
                    str0[0] = 0;
                    switch ( eos->type )
                    {
                    case 2:
                        strcpy( str0, bookMovieAdd );
                        break;
                    case 1:
                        strcpy( str0, bookBgmAdd );
                        break;
                    case 0:
                        strcpy( str0, bookWallPaperAdd );
                        break;
                    }
                    dec2sjis( eos->id, str1, 3, 0 );
                    strcat( str0, str1 );
                    strcat( str0, bookItemAddMsg );
                    DispInfo( str0, 0, 0 );
                }
                int dtid = eos->id - 1;
                if ( dtid < 0 )
                {
                    dtid = 0;
                }
                switch ( eos->type )
                {
                case 2:
                    saveData->dtStrList[dtid / 32] |= 1 << ( dtid % 32 );
                    break;
                case 1:
                    saveData->dtBgmList[dtid / 32] |= 1 << ( dtid % 32 );
                    break;
                case 0:
                    saveData->dtWallpaperList[dtid / 32] |= 1 << ( dtid % 32 );
                    break;
                }
            }
            break;
        }
        case 97:
        {
            if ( lv >= 2 )
            {
                ccMenu->interNoiz = 2;
            }
            break;
        }
        case 98:
        {
            if ( lv >= 2 )
            {
                ccMenu->interNoiz = 1;
            }
            break;
        }
        case 99:
        {
            if ( lv >= 2 )
            {
                ccMenu->interNoiz = 3;
            }
            break;
        }
        case 100:
        {
            ccEvScene *eos = (ccEvScene *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                game->ChangeScene( eos->area, eos->town, eos->field, eos->dungeon, eos->floor, eos->block );
            }
            break;
        }
        case 101:
        {
            ccEvChangeReq *eos = (ccEvChangeReq *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->num == 5 )
                {
                    game->ChangeRequest( 5, 8 );
                    game->ChangeArea( 0, saveData->lastTown );
                }
                else
                {
                    game->ChangeRequest( eos->num, 7 );
                }
            }
            break;
        }
        case 115:
        {
            ccEvNum *eos = (ccEvNum *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                if ( eos->num == 0 )
                {
                    saveData->crisis = 0;
                }
                else
                {
                    saveData->crisis = 1;
                }
            }
            break;
        }
        case 113:
        {
            ccEvFrameRate *eos = (ccEvFrameRate *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccSys->SetFrameRate( eos->rate );
            }
            break;
        }
        case 114:
        {
            ccEvOverlay *eos = (ccEvOverlay *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                switch ( eos->num )
                {
                case 3:
                    ccLoadOverlay( 1, "cdrom0:\\DATA\\GCMN.PRG" );
                    break;
                case 2:
                    ccLoadOverlay( 1, "cdrom0:\\DATA\\TOPPAGE.PRG" );
                    break;
                case 1:
                    ccLoadOverlay( 1, "cdrom0:\\DATA\\DESKTOP.PRG" );
                    break;
                case 0:
                    ccLoadOverlay( 1, "cdrom0:\\DATA\\DEMO.PRG" );
                    break;
                }
            }
            break;
        }
        case 116:
        {
            ccEvSetPoint *eos = (ccEvSetPoint *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                SetEventPoint( eos->floor, eos->block, eos->evnum );
            }
            break;
        }
        case 117:
        {
            ccEvSetPos *eos = (ccEvSetPos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                float pos[4];
                pos[0] = 10.0f * (float)eos->pos[0];
                pos[1] = 10.0f * (float)eos->pos[1];
                pos[2] = 10.0f * (float)eos->pos[2];
                pos[3] = 1.0f;
                SetEventPos( eos->floor, eos->block, eos->posnum, DEG2RAD( eos->dirc ), pos );
            }
            break;
        }
        case 118:
        {
            ccEvAreaCodeAdd *eos = (ccEvAreaCodeAdd *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                switch ( eos->code )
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
                    if ( game->area != 0 )
                    {
                        worldman->Quit();
                    }
                    worldman->eventAreaNumber = eos->code;
                    break;
                default:
                {
                    WORDPARAM *a = worldman->GetWordParamFromEvCode( eos->code, 0 );
                    WORDPARAM *b = worldman->GetWordParamFromEvCode( eos->code, 1 );
                    WORDPARAM *c = worldman->GetWordParamFromEvCode( eos->code, 2 );
                    worldman->SimGenerateCode( a->ID, b->ID, c->ID );
                    break;
                }
                }
            }
            break;
        }
        case 119:
        {
            if ( lv >= 2 )
            {
                ResetOperateSet();
            }
            break;
        }
        case 120:
        {
            if ( lv >= 2 )
            {
                ResetAreaCodeSet();
            }
            break;
        }
        case 121:
        {
            if ( lv >= 2 )
            {
                ccMenu->mapStatus = 1;
            }
            break;
        }
        case 122:
        {
            if ( lv >= 2 )
            {
                ccSeOn( 97 );
                while ( worldman->ShowMap() == 0 )
                {
                    ccBreathThread( 1 );
                }
            }
            break;
        }
        case 123:
        {
            if ( lv >= 2 )
            {
                ccSeOn( 228 );
                float pos[4];
                sceVu0CopyVector( pos, cmndTarget->pos );
                effRemoveTrap( pos, -1, -1 );
                ccBreathThread( 20 );
                cmndTarget->EntryAffect( (ccChar *)plw.pw, 12, 0, 0, 0 );
            }
            break;
        }
        case 124:
        {
            ccEvVirus *eos = (ccEvVirus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv < 2 )
            {
                if ( lv > 0 )
                {
                    WORDPARAM *a = worldman->GetWordParamFromEvCode( eos->code, 0 );
                    WORDPARAM *b = worldman->GetWordParamFromEvCode( eos->code, 1 );
                    WORDPARAM *c = worldman->GetWordParamFromEvCode( eos->code, 2 );
                    worldman->SimGenerateCode( a->ID, b->ID, c->ID );
                    EVENTAREA_INFO *info = worldman->GetEventAreaInfo( eos->code );
                    saveData->protectArea[eos->code / 32] |= 1 << ( eos->code % 32 );
                    if ( info->protect[1] )
                    {
                        saveData->DelItem( 0, 15, info->protect[0], info->protect[1] );
                    }
                    if ( info->protect[3] )
                    {
                        saveData->DelItem( 0, 15, info->protect[2], info->protect[3] );
                    }
                    if ( info->protect[5] )
                    {
                        saveData->DelItem( 0, 15, info->protect[4], info->protect[5] );
                    }
                    if ( info->protect[7] )
                    {
                        saveData->DelItem( 0, 15, info->protect[6], info->protect[7] );
                    }
                }
            }
            break;
        }
        case 125:
        {
            ccEvTown *eos = (ccEvTown *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->townMoveFlag |= 1 << eos->town;
            }
            break;
        }
        case 126:
        {
            if ( lv > 0 )
            {
                saveData->plcol = 1;
                saveData->AddSkill( 0, 2 );
            }
            break;
        }
        case 127:
        {
            if ( lv >= 2 )
            {
                worldman->GoPrevRoom();
            }
            break;
        }
        case 128:
        {
            ccEvRoomBan *eos = (ccEvRoomBan *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->SetAreaBan( eos->field, eos->dungeon, eos->floor, eos->block );
            }
            break;
        }
        case 129:
        {
            ccEvRoomBan *eos = (ccEvRoomBan *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->ClearAreaBan( eos->field, eos->dungeon, eos->floor, eos->block );
            }
            break;
        }
        case 130:
        {
            ccEvRoom *eos = (ccEvRoom *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                worldman->RoomSelect( eos->floor, eos->block );
            }
            break;
        }
        case 131:
        {
            ccEvPointNum *eos = (ccEvPointNum *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                for ( int i = 0; i < 16; i++ )
                {
                    ccEvPoint *p = &evPoint[i];
                    if ( p->evnum == eos->num )
                    {
                        worldman->RoomSelect( p->floor, p->block );
                        break;
                    }
                }
            }
            break;
        }
        case 132:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( holdTscb == 0 )
                {
                    holdTscb = ccStartThread( (void ( * )( void * ))ccThEvHold, 33, 2048 );
                    if ( holdTscb )
                    {
                        holdTscb->param[0] = eos->type;
                        holdTscb->param[1] = eos->code;
                    }
                }
            }
            break;
        }
        case 133:
        {
            if ( lv >= 2 )
            {
                if ( holdTscb )
                {
                    ccDeleteThread( holdTscb );
                    holdTscb = 0;
                }
            }
            break;
        }
        case 135:
        {
            ccEvSpcCol *eos = (ccEvSpcCol *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                for ( i = 0; i < 5; i++ )
                {
                    if ( eos->code == ccSpcManager.GetID( i ) )
                    {
                        ccChar *ch = ccSpcManager.registry[i].charPtr;
                        if ( ch )
                        {
                            ch->affectColorFix = 1;
                            ch->affectColor = eos->r | ( eos->b << 16 ) | ( eos->g << 8 );
                            ch->affectColorRate = (short)(float)eos->rate;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 136:
        {
            ccEvMember *eos = (ccEvMember *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                for ( i = 0; i < 5; i++ )
                {
                    if ( eos->code == ccSpcManager.GetID( i ) )
                    {
                        ccChar *ch = ccSpcManager.registry[i].charPtr;
                        if ( ch )
                        {
                            ch->affectColorFix = 0;
                            ch->affectColor = 0;
                            ch->affectColorRate = 0;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 137:
        {
            ccEvPiroCol *eos = (ccEvPiroCol *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccEvMsgData *sm = ( saveData->parodyFlag ? evMsgTblp[grp / 50] : evMsgTbl[grp / 50] )[grp % 50];
                ccChar *ch = 0;
                int cnt;
                for ( int i = 0; i < 5; i++ )
                {
                    if ( ccSpcManager.registry[i].id == 8 )
                    {
                        ch = ccSpcManager.registry[i].charPtr;
                        break;
                    }
                }
                if ( ch )
                {
                    switch ( saveData->eventStatus[1] )
                    {
                    case 0:
                    {
                        ch->affectColorFix = 0;
                        ch->affectColor = 0;
                        ch->affectColorRate = 0;
                        break;
                    }
                    case 1:
                    {
                        scFadeDef->EntryFlash( 8, 0x602080ff, 0.0f, 0.0f, 512.0f, 384.0f );
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        ccBreathThread( 5 );
                    }
                    case 2:
                    {
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 3:
                    {
                        ccSeOn( 74 );
                        DispInfo( ccKanjiStrSeparate( sm[saveData->eventStatus[24]].str, 0 ), 0, 0 );
                        scFadeDef->EntryFlash( 8, 0x608080ff, 0.0f, 0.0f, 512.0f, 384.0f );
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x8080ff;
                        ch->affectColorRate = 65;
                        ccBreathThread( 5 );
                    }
                    case 4:
                    {
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x8080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 5:
                    {
                        ccSeOn( 74 );
                        DispInfo( ccKanjiStrSeparate( sm[saveData->eventStatus[24]].str, 0 ), 0, 0 );
                        scFadeDef->EntryFlash( 8, 0x6000ffff, 0.0f, 0.0f, 512.0f, 384.0f );
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x40c8ff;
                        ch->affectColorRate = 65;
                        ccBreathThread( 5 );
                    }
                    case 6:
                    {
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x40c8ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 7:
                    {
                        ccSeOn( 74 );
                        DispInfo( ccKanjiStrSeparate( sm[saveData->eventStatus[24]].str, 0 ), 0, 0 );
                        scFadeDef->EntryFlash( 8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                        cnt = 1;
                        for ( int i = 0; i < 13; i++ )
                        {
                            if ( i & 1 )
                            {
                                for ( int j = 0; j <= cnt; j++ )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            else
                            {
                                for ( int j = cnt; j >= 0; j-- )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            cnt++;
                        }
                        break;
                    }
                    case 8:
                    {
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 9:
                    {
                        int col;
                        switch ( eos->code )
                        {
                        case 0:
                            ccSeOn( 74 );
                            DispInfo( ccKanjiStrSeparate( sm[saveData->eventStatus[24]].str, 0 ), 0, 0 );
                            scFadeDef->EntryFlash( 8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                            break;
                        case 1:
                            col = 0x2080ff;
                            break;
                        case 2:
                            col = 0x8080ff;
                            break;
                        case 3:
                            col = 0x204070;
                            break;
                        case 4:
                            col = 0xff;
                            break;
                        case 5:
                            scFadeDef->EntryFlash( 20, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                            ch->affectColorFix = 0;
                            ch->affectColor = 0;
                            ch->affectColorRate = 0;
                            break;
                        }
                        if ( eos->code != 0 && eos->code != 5 )
                        {
                            scFadeDef->EntryFlash( 8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                            for ( int j = 6; j >= 0; j-- )
                            {
                                ch->affectColorFix = 1;
                                ch->affectColor = col;
                                ch->affectColorRate = (short)( 65.0f * (float)j / 6.0f );
                                ccBreathThread( 1 );
                            }
                            for ( int j = 0; j < 7; j++ )
                            {
                                ch->affectColorFix = 1;
                                ch->affectColor = col;
                                ch->affectColorRate = (short)( 65.0f * (float)j / 6.0f );
                                ccBreathThread( 1 );
                            }
                        }
                        break;
                    }
                    case 10:
                    {
                        ch->affectColorFix = 0;
                        ch->affectColor = 0;
                        ch->affectColorRate = 0;
                        break;
                    }
                    case 11:
                    {
                        scFadeDef->EntryFlash( 8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                        cnt = 1;
                        for ( int i = 0; i < 13; i++ )
                        {
                            if ( i & 1 )
                            {
                                for ( int j = 0; j <= cnt; j++ )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            else
                            {
                                for ( int j = cnt; j >= 0; j-- )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            cnt++;
                        }
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 12:
                    {
                        scFadeDef->EntryFlash( 8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                        cnt = 1;
                        for ( int i = 0; i < 13; i++ )
                        {
                            if ( i & 1 )
                            {
                                for ( int j = 0; j <= cnt; j++ )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x8080ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            else
                            {
                                for ( int j = cnt; j >= 0; j-- )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x8080ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            cnt++;
                        }
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x8080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 13:
                    {
                        scFadeDef->EntryFlash( 8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                        cnt = 1;
                        for ( int i = 0; i < 13; i++ )
                        {
                            if ( i & 1 )
                            {
                                for ( int j = 0; j <= cnt; j++ )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x40c8ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            else
                            {
                                for ( int j = cnt; j >= 0; j-- )
                                {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x40c8ff;
                                    ch->affectColorRate = (short)( 65.0f * (float)j / (float)cnt );
                                    ccBreathThread( 1 );
                                }
                            }
                            cnt++;
                        }
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x40c8ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 138:
        {
            ccEvExecStatus *eos = (ccEvExecStatus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->eventStatus[eos->index] = eos->num;
            }
            break;
        }
        case 139:
        {
            ccEvExecStatus *eos = (ccEvExecStatus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                int num = eos->index;
                saveData->eventStatus[num] += eos->num;
            }
            break;
        }
        case 140:
        {
            ccEvExecStatus *eos = (ccEvExecStatus *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                int num = eos->index;
                saveData->eventStatus[num] -= eos->num;
            }
            break;
        }
        case 141:
        {
            ccEvAreaCodeAdd *eos = (ccEvAreaCodeAdd *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->protectArea[eos->code / 32] |= 1 << ( eos->code % 32 );
            }
            break;
        }
        case 142:
        {
            ccEvTalkNum *eos = (ccEvTalkNum *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                int tn = eos->num;
                if ( eos->code == 1 && saveData->parodyFlag )
                {
                    tn = 0;
                }
                saveData->talkNum[eos->code] = tn;
            }
            break;
        }
        case 143:
        {
            if ( lv >= 2 )
            {
                registNpcNum = 16;
            }
            break;
        }
        case 144:
        {
            ccEvMarker2Pos *eos = (ccEvMarker2Pos *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccDummyPosRotChunk *dmy;
                switch ( game->area )
                {
                case 2:
                {
                    int dn = game->dungeon;
                    dmy = (ccDummyPosRotChunk *)worldman->dungeon[dn]->ccs->GetChunk( markerEvTbl[eos->marker] );
                    break;
                }
                case 1:
                    if ( game->field == 0 )
                    {
                        ccASSERT( 0 );
                    }
                    else
                    {
                        dmy = (ccDummyPosRotChunk *)worldman->eventmap->ccs->GetChunk( markerEvTbl[eos->marker] );
                    }
                    break;
                case 0:
                    dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markerEvTbl[eos->marker] );
                    break;
                }
                SetEventPos( game->floor, game->block, eos->posnum, dmy->rot[2], dmy->pos );
            }
            break;
        }
        case 145:
        {
            ccEvFade *eos = (ccEvFade *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccScFade *fd = ccMenu->menuFade;
                int fn = fd->EntryFade( eos->cnt, 0, eos->alpha << 24, 0.0f, 0.0f, 512.0f, 448.0f );
                eventMng->fadeNum = fn;
            }
            break;
        }
        case 146:
        {
            ccEvFade *eos = (ccEvFade *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccScFade *fd = ccMenu->menuFade;
                fd->ContinueFade( eventMng->fadeNum, eos->cnt, eos->alpha << 24 );
            }
            break;
        }
        case 147:
        {
            if ( lv >= 2 )
            {
                game->pauseFlag = 1;
                dtMenu->forbid = 1;
                ccSleepAllThread();
                ccTscb *tscb = ccStartThread( (void ( * )( void * ))ccThStaffRoll, 33, 2048 );
                tscb->param[0] = 0;
                while ( tscb->param[0] == 0 )
                {
                    ccBreathThread( 1 );
                }
                ccDeleteThread( tscb );
                ccBreathThread( 30 );
                game->pauseFlag = 0;
                ccSys->SetFrameRate( 2 );
                if ( saveData->parodyFlag == 0 )
                {
                    dtMenu->openReqNum = 8;
                    ccBreathThread( 1 );
                    while ( dtMenu->CheckMenuType() != -1 )
                    {
                        ccBreathThread( 1 );
                    }
                }
                ccSndBgmCtrl();
                ccBreathThread( 1 );
                ccWakeAllThread();
                dtMenu->forbid = 0;
            }
            break;
        }
        case 148:
        {
            if ( lv >= 2 )
            {
                if ( saveData->parodyFlag == 0 )
                {
                    saveData->clearFlag++;
                }
            }
            break;
        }
        case 149:
        {
            ccEvExecFriendship *eos = (ccEvExecFriendship *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->AddFriendship( eos->code, eos->num );
            }
            break;
        }
        case 150:
        {
            ccEvMenuReq *eos = (ccEvMenuReq *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccMenu->openReqNum = eos->num;
                ccMenu->mode = 1;
                ccMenu->firstTime = 1;
                ccBreathThread( 2 );
                while ( ccMenu->CheckMenuType() != -1 )
                {
                    ccBreathThread( 1 );
                }
            }
            break;
        }
        case 151:
        {
            if ( lv >= 2 )
            {
                ccSpcConditionEffectON();
            }
            break;
        }
        case 152:
        {
            if ( lv >= 2 )
            {
                ccSpcConditionEffectOFF();
            }
            break;
        }
        case 153:
        {
            if ( lv >= 2 )
            {
                ccMenu->panelStatus = 1;
                ccMenu->targetForbid = 0;
                cmndTargetFix = 1;
                ccEnemy *ene = (ccEnemy *)cmndTarget;
                ene->entParam.param[2] = 0;
                while ( cmndTarget->condition.dead == 0 )
                {
                    ccBreathThread( 1 );
                    if ( ccSkillCheck( (ccChar *)plw.pw ) == 0 )
                    {
                        if ( ccSys->pad[0].push & saveData->assignPADok )
                        {
                            ccSkillRequest( (ccChar *)plw.pw, cmndTarget, 1 );
                            ccMenu->plAttack = 1;
                        }
                        else
                        {
                            ccMenu->plAttack = 0;
                        }
                    }
                }
                cmndTargetFix = 0;
                ccMenu->plAttack = 0;
                ccMenu->panelStatus = 3;
                ccMenu->mapStatus = 3;
            }
            break;
        }
        case 154:
        {
            ccEvNum *eos = (ccEvNum *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                if ( eos->num == 0 )
                {
                    ccMenu->targetForbid = 0;
                }
                else
                {
                    ccMenu->targetForbid = 1;
                }
            }
            break;
        }
        case 155:
        {
            ccEvTown *eos = (ccEvTown *)eot;
            eot = (short *)( eos + 1 );
            if ( lv > 0 )
            {
                saveData->lastTown = eos->town;
            }
            break;
        }
        case 156:
        {
            if ( lv >= 2 )
            {
                NameEntry_Control *nameEntry = new NameEntry_Control;
                int flg = 0;
                while ( flg == 0 )
                {
                    ccBreathThread( 1 );
                    flg = nameEntry->Main();
                }
                ccBreathThread( 2 );
                delete nameEntry;
            }
            break;
        }
        case 157:
        {
            if ( lv >= 2 )
            {
                ccMenu->forbid = 1;
                ccMenu->targetForbid = 1;
                ccMenu->panelStatus = 3;
                ccMenu->mapStatus = 3;
                while ( ccCheckGtHackAnm() )
                {
                    ccBreathThread( 1 );
                }
                ccMenu->forbid = 0;
                ccMenu->targetForbid = 0;
                ccMenu->panelStatus = 1;
                ccMenu->mapStatus = 1;
            }
            break;
        }
        case 158:
        {
            if ( lv >= 2 )
            {
                worldman->dungeon[game->dungeon]->OpenDoor( game->floor, game->block );
            }
            break;
        }
        case 159:
        {
            if ( lv >= 2 )
            {
                worldman->dungeon[game->dungeon]->CloseDoor2( game->floor, game->block );
            }
            break;
        }
        case 160:
        {
            ccEvSoundCtrl *snd = (ccEvSoundCtrl *)eot;
            eot = (short *)( snd + 1 );
            if ( lv >= 2 )
            {
                ccSndEvRequest( snd->cmd, snd->param0, snd->param1, snd->param2 );
            }
            break;
        }
        case 161:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = (ccChar *)GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                if ( ch )
                {
                    ch->transDist = 0;
                }
            }
            break;
        }
        case 162:
        {
            ccEvTarget *eos = (ccEvTarget *)eot;
            eot = (short *)( eos + 1 );
            if ( lv >= 2 )
            {
                ccChar *ch = 0;
                int t = 1 << eos->type;
                if ( t & 4 )
                {
                    ch = (ccChar *)GetSpc( eos->code );
                }
                else if ( t & 0x18 )
                {
                    ch = (ccChar *)GetNpc( eos->code );
                }
                else if ( t & 0x60 )
                {
                    ch = (ccChar *)GetEnemy( eos->code );
                }
                if ( ch )
                {
                    ch->transDist = 1;
                }
            }
            break;
        }
        case 163:
        {
            if ( lv >= 2 )
            {
                game->inBattleDist = -1.0f;
                AddOperate( 14, 0, 0 );
            }
            break;
        }
        }
    }
    if ( fset )
    {
        saveData->eventFlag[grp] |= (long)1 << ev;
    }
    status = 0;
    return ret;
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


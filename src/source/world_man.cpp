// world_man.cpp -- WORLD_MAN: the manager of towns, fields, dungeons and event areas, and the Chaos Gate words

#include "source/world_man.h"
#include "sdk/libvu0.h"
#include "string.h"
#include "source/areab0.h"
#include "source/camera.h"
#include "source/dungeon.h"
#include "source/eventarea.h"
#include "source/area01.h"
#include "source/area02.h"
#include "source/area03.h"
#include "source/area04.h"
#include "source/area05.h"
#include "source/area06.h"
#include "source/area07.h"
#include "source/areabk0.h"
#include "source/mcard.h"
#include "source/sdmng.h"
#include "source/filelib.h"
#include "source/evmng.h"
#include "source/roottown.h"
#include "source/world.h"
#include "source/town01.h"
#include "source/town02.h"
#include "source/town03.h"
#include "source/town04.h"
#include "source/town05.h"
#include "system/shadow.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/libcc3d.h"
#include "system/system.h"
#include "system/sysdrawenv.h"
#include "system/sysframe.h"
#include "system/sysview.h"
#include "system/thread.h"

// size of eventAreaInfo, kept as a variable
static int eventAreaInfoNum = 126;

WORLD_MAN *worldman = new WORLD_MAN;

/*
================
SearchEventAreaInfo
================
*/
// invented name: retail expands this search in IsProtectArea, both GetEventAreaInfo and others
static inline EVENTAREA_INFO *SearchEventAreaInfo( int code )
{
    unsigned int i;

    for ( i = 0; i < sizeof( eventAreaInfo ) / sizeof( eventAreaInfo[0] ); i++ )
    {
        if ( code == eventAreaInfo[i].code )
        {
            return &eventAreaInfo[i];
        }
    }
    return 0;
}

/*
================
fieldrand
================
*/
unsigned int fieldrand( unsigned int range )
{
    randcnt++;
    seed = ( seed * 109 + 1021 ) % 0xfffffffe;
    return seed % range;
}

/*
================
MoveTexture
================
*/
#ifdef NON_MATCHING // 0019c4b0 MoveTexture__FP7MOVETEXP8ccStream OPEN: 4 of 63 words, register only: after both vftoi12 conversions retail does qmfc2 into a0 and sign-extends in place, this build does qmfc2 into v1 (the dead input) and sign-extends into a0 (TOBJ::Move's wall)
// invented name: the conversion as a value (retail records no local for the VU0 result); also in tobj.cpp, parked
static inline int ccFtoI12( float f )
{
    u_long128 d;

    ccVu0FtoI12( d, f );
    return (int)d;
}

void MoveTexture( MOVETEX *tex, ccStream *ccs )
{
    ccMaterial *mat;

    tex->u += tex->u_step;
    tex->v += tex->v_step;
    if ( tex->u > 1.0f )
    {
        tex->u = 0.0f;
    }
    if ( tex->v > 1.0f )
    {
        tex->v = 0.0f;
    }
    mat = (ccMaterial *)ccs->GetSubstAdrsF( tex->matname, 0 );
    mat->u = ccFtoI12( tex->u ) - mat->chunk->cropU;
    mat->v = ccFtoI12( tex->v ) - mat->chunk->cropV;
}
#endif

/*
================
WORLD_MAN::WORLD_MAN
================
*/
WORLD_MAN::WORLD_MAN()
{
    int i;

    flag = 0;
    roottown = 0;
    world = 0;
    eventmap = 0;
    for ( i = 0; i < 4; i++ )
    {
        entryFlag[i] = 0;
    }
    for ( i = 0; i < 3; i++ )
    {
        dungeon[i] = 0;
    }
    bgnum = 0;
    GateNum = 0;
    fieldtype = 0;
    shadow = 0;
    shadow2 = 0;
    dof = new ccBufferSampling;
    dof->SetShade( 0, 896, 0, 8, 7, 3000.0f, 0x48808080 );
    dof2 = new ccBufferSampling;
    dof2->SetShade( 0, 896, 0, 7, 6, 6000.0f, 0x48808080 );
    dungeonType[0] = 0;
    dungeonType[1] = 0;
    dungeonType[2] = 0;
    wordparam = new WORDPARAM;
    memset( wordparam, 0, sizeof( WORDPARAM ) );
    transMode = 0;
}

/*
================
WORLD_MAN::Quit
================
*/
void WORLD_MAN::Quit()
{
    int i;

    for ( i = 0; i < 10; i++ )
    {
        delete bgLayer[i];
        bgLayer[i] = 0;
    }
    delete objLayer;
    objLayer = 0;
    delete obj2Layer;
    obj2Layer = 0;
    delete floorLayer;
    floorLayer = 0;
    delete effLayer;
    effLayer = 0;
    delete charLayer;
    charLayer = 0;
    delete refLayer;
    refLayer = 0;
    if ( shadow )
    {
        delete shadow;
        shadow = 0;
    }
    if ( shadow2 )
    {
        delete shadow2;
        shadow2 = 0;
    }
    switch ( game->area )
    {
    case 0:
        if ( roottown )
        {
            switch ( roottown->townCode )
            {
            case 0:
                delete (ROOTTOWN01 *)roottown;
                break;
            case 1:
                delete (ROOTTOWN02 *)roottown;
                break;
            case 2:
                delete (ROOTTOWN03 *)roottown;
                break;
            case 3:
                delete (ROOTTOWN04 *)roottown;
                break;
            case 4:
                delete (ROOTTOWN05 *)roottown;
                break;
            }
        }
        roottown = 0;
        delete world;
        world = 0;
        DeleteEvent();
        eventmap = 0;
        for ( i = 0; i < 3; i++ )
        {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    case 1:
        if ( roottown )
        {
            switch ( roottown->townCode )
            {
            case 0:
                delete (ROOTTOWN01 *)roottown;
                break;
            case 1:
                delete (ROOTTOWN02 *)roottown;
                break;
            case 2:
                delete (ROOTTOWN03 *)roottown;
                break;
            case 3:
                delete (ROOTTOWN04 *)roottown;
                break;
            case 4:
                delete (ROOTTOWN05 *)roottown;
                break;
            }
        }
        roottown = 0;
        if ( eventAreaNumber != 15 )
        {
            DeleteEvent();
            eventmap = 0;
        }
        for ( i = 0; i < 3; i++ )
        {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    case 2:
        if ( world )
        {
            delete world;
        }
        world = 0;
        DeleteEvent();
        eventmap = 0;
        if ( roottown )
        {
            switch ( roottown->townCode )
            {
            case 0:
                delete (ROOTTOWN01 *)roottown;
                break;
            case 1:
                delete (ROOTTOWN02 *)roottown;
                break;
            case 2:
                delete (ROOTTOWN03 *)roottown;
                break;
            case 3:
                delete (ROOTTOWN04 *)roottown;
                break;
            case 4:
                delete (ROOTTOWN05 *)roottown;
                break;
            }
        }
        roottown = 0;
        if ( !game->CompDungeon() )
        {
            delete dungeon[game->dungeonPrev];
            dungeon[game->dungeonPrev] = 0;
        }
        break;
    default:
        if ( roottown )
        {
            switch ( roottown->townCode )
            {
            case 0:
                delete (ROOTTOWN01 *)roottown;
                break;
            case 1:
                delete (ROOTTOWN02 *)roottown;
                break;
            case 2:
                delete (ROOTTOWN03 *)roottown;
                break;
            case 3:
                delete (ROOTTOWN04 *)roottown;
                break;
            case 4:
                delete (ROOTTOWN05 *)roottown;
                break;
            }
        }
        roottown = 0;
        delete world;
        world = 0;
        DeleteEvent();
        eventmap = 0;
        for ( i = 0; i < 3; i++ )
        {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    }
}

/*
================
WORLD_MAN::Init
================
*/
void WORLD_MAN::Init()
{
    int err;

    mirageFlag = 0;
    warpFlag = 0;
    hackFlag = 2;
    prevFlag = 0;
    eventAreaNumber = 0;
    townMapMode = 0;
    fieldMapMode = 0;
    dungeonMapMode = 0;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    position[3] = 0.0f;
    seed = ccSys->count;
    while ( 1 )
    {
        SimGenerateCode( word_a1[fieldrand( 29 )].ID,
                         word_b1[fieldrand( 28 )].ID,
                         word_c1[fieldrand( 28 )].ID );
        err = ccCheckEventAreaNum( A, B, C );
        if ( err )
        {
            seed++;
            continue;
        }
        if ( fieldtype == 4 )
        {
            continue;
        }
        break;
    }
    if ( game->field != 0 )
    {
        eventAreaNumber = game->field;
        SetABC();
    }
    randcnt = 0;
    SetDungeonTypeFromField();
}

/*
================
WORLD_MAN::IsProtectArea
================
*/
int WORLD_MAN::IsProtectArea()
{
    EVENTAREA_INFO *info;

    info = SearchEventAreaInfo( eventAreaNumber );
    if ( eventAreaNumber == 0 )
    {
        return 0;
    }
    if ( info == 0 )
    {
        return 0;
    }
    // retail inverts the test with an xor, which ! doesn't give an int
    return ( info->protect[1] == 0 ) ^ 1;
}

/*
================
WORLD_MAN::SetDungeonTypeFromField
================
*/
void WORLD_MAN::SetDungeonTypeFromField()
{
    EVENTAREA_INFO *info;

    info = SearchEventAreaInfo( eventAreaNumber );
    if ( eventAreaNumber == 0 )
    {
        switch ( fieldtype )
        {
        case 0:
            dungeonType[0] = 2;
            break;
        case 1:
            dungeonType[0] = 1;
            break;
        case 2:
        case 3:
            dungeonType[0] = 3;
            break;
        case 4:
            dungeonType[0] = 8;
            dungeonType[1] = 2;
            break;
        case 5:
        case 6:
            dungeonType[0] = 1;
            break;
        case 7:
            dungeonType[0] = 0;
            break;
        case 8:
            dungeonType[0] = 3;
            break;
        case 9:
            dungeonType[0] = 2;
            break;
        case 10:
            dungeonType[0] = 0;
            break;
        default:
            dungeonType[0] = 0;
            break;
        }
    }
    else
    {
        switch ( eventAreaNumber )
        {
        case -1:
            break;
        case 21:
            dungeonType[0] = 6;
            break;
        case 18:
            dungeonType[0] = 4;
            break;
        case 16:
        case 91:
            dungeonType[0] = 7;
            break;
        case 66:
            dungeonType[0] = 5;
            break;
        case 120:
            dungeonType[0] = 3;
            break;
        default:
            switch ( fieldtype )
            {
            case 0:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 6;
                }
                else
                {
                    dungeonType[0] = 2;
                }
                break;
            case 1:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 5;
                }
                else
                {
                    dungeonType[0] = 1;
                }
                break;
            case 9:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 6;
                }
                else
                {
                    dungeonType[0] = 2;
                }
                break;
            case 2:
            case 3:
            case 8:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 7;
                }
                else
                {
                    dungeonType[0] = 3;
                }
                break;
            case 4:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 9;
                }
                else
                {
                    dungeonType[0] = 8;
                }
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[1] = 6;
                }
                else
                {
                    dungeonType[1] = 2;
                }
                break;
            case 5:
            case 6:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 5;
                }
                else
                {
                    dungeonType[0] = 1;
                }
                break;
            case 7:
            case 10:
                if ( info->flag == 3 || saveData->crisis )
                {
                    dungeonType[0] = 4;
                }
                else
                {
                    dungeonType[0] = 0;
                }
                break;
            default:
                dungeonType[0] = 4;
                break;
            }
            break;
        }
    }
}

/*
================
WORLD_MAN::GetEventAreaInfo
================
*/
EVENTAREA_INFO *WORLD_MAN::GetEventAreaInfo()
{
    return SearchEventAreaInfo( eventAreaNumber );
}

/*
================
WORLD_MAN::GetEventAreaInfo
================
*/
EVENTAREA_INFO *WORLD_MAN::GetEventAreaInfo( int n )
{
    return SearchEventAreaInfo( n );
}

/*
================
SearchEventAreaCCS
================
*/
// invented name: the event area's CCS file entry (retail records no local for the search)
static inline EVENTAREACCS *SearchEventAreaCCS( int code )
{
    unsigned int i;

    for ( i = 0; i < sizeof( eventAreaCCS ) / sizeof( eventAreaCCS[0] ); i++ )
    {
        if ( code == eventAreaCCS[i].code )
        {
            return &eventAreaCCS[i];
        }
    }
    return 0;
}

/*
================
WORLD_MAN::RequestCCS
================
*/
void WORLD_MAN::RequestCCS( int f )
{
    EVENTAREACCS *evarea;
    EVENTAREA_INFO *info;

    ccAddFileListName( 0, "xallow0.ccs" );
    switch ( f )
    {
    case 0:
        if ( saveData->crisis )
        {
            ccAddFileListName( 15, TownDCCS[game->town] );
        }
        else
        {
            ccAddFileListName( 15, TownCCS[game->town] );
        }
        switch ( game->town )
        {
        case 0:
            ccAddFileListName( 15, "WAT1.CCS" );
            break;
        case 1:
        case 4:
            ccAddFileListName( 15, "town_z.CCS" );
            break;
        case 3:
            ccAddFileListName( 15, "town_z.CCS" );
            break;
        }
        break;
    case 1:
        eventAreaNumber = game->field;
        info = SearchEventAreaInfo( eventAreaNumber );
        if ( game->field != 0 )
        {
            if ( info->model == 0 )
            {
                if ( info->flag == 3 || saveData->crisis )
                {
                    FIELDINFO2[fieldtype].backname[6] = (char)bgnum + '1';
                    ccAddFileListName( 16, FIELDINFO2[fieldtype].ccsname );
                    ccAddFileListName( 16, FIELDINFO2[fieldtype].backname );
                }
                else
                {
                    ccAddFileListName( 16, FIELDINFO[fieldtype].ccsname );
                    FIELDINFO[fieldtype].backname[4] = (char)bgnum + '1';
                    ccAddFileListName( 16, FIELDINFO[fieldtype].backname );
                }
                if ( game->server == 0 || game->server == 1 || game->server == 2
                     || game->server == 3 || game->server == 4 )
                {
                    ccAddFileListName( 16, tobjName[game->server] );
                }
                ccAddFileListName( 16, "field_eff.CCS" );
                if ( fieldtype == 0 || fieldtype == 1 || fieldtype == 2 || fieldtype == 3 )
                {
                    ccAddFileListName( 16, "sfzair1.CCS" );
                }
            }
            else
            {
                evarea = SearchEventAreaCCS( eventAreaNumber );
                ccAddFileListName( 18, evarea->ccsname );
                if ( eventAreaNumber == 8 )
                {
                    ccAddFileListName( 18, "se4_8.CCS" );
                }
                if ( eventAreaNumber == 12 )
                {
                    ccAddFileListName( 18, "se4_9.CCS" );
                }
                ccAddFileListName( 15, "town_z.CCS" );
            }
        }
        else
        {
            if ( worldman->hackFlag != 3 )
            {
                ccAddFileListName( 16, FIELDINFO[fieldtype].ccsname );
                FIELDINFO[fieldtype].backname[4] = (char)bgnum + '1';
                ccAddFileListName( 16, FIELDINFO[fieldtype].backname );
            }
            else
            {
                FIELDINFO2[fieldtype].backname[6] = (char)bgnum + '1';
                ccAddFileListName( 16, FIELDINFO2[fieldtype].ccsname );
                ccAddFileListName( 16, FIELDINFO2[fieldtype].backname );
            }
            if ( game->server == 0 || game->server == 1 || game->server == 2
                 || game->server == 3 || game->server == 4 )
            {
                ccAddFileListName( 16, tobjName[game->server] );
            }
            ccAddFileListName( 16, "field_eff.CCS" );
            if ( fieldtype == 0 || fieldtype == 1 || fieldtype == 2 || fieldtype == 3 )
            {
                ccAddFileListName( 16, "sfzair1.CCS" );
            }
        }
        break;
    case 2:
        SetDungeonTexClut();
        if ( texType == 1 )
        {
            ccAddFileListName( 17,
                               DungeonName2[dungeonType[game->dungeon] * 2] );
        }
        else
        {
            ccAddFileListName( 17,
                               DungeonName[dungeonType[game->dungeon] * 2] );
        }
        if ( dungeonType[game->dungeon] == 8
             || dungeonType[game->dungeon] == 9 )
        {
            ccAddFileListName( 16, "field_eff.CCS" );
        }
        switch ( eventAreaNumber )
        {
        case 16:
            ccAddFileListName( 18, "se1_7_2.ccs" );
            break;
        case 91:
            ccAddFileListName( 18, "se3_5_2.ccs" );
            break;
        case 23:
            ccAddFileListName( 18, "se1_3.ccs" );
            break;
        case 25:
            ccAddFileListName( 18, "se1_4.ccs" );
            break;
        case 71:
            ccAddFileListName( 18, "se3_1.ccs" );
            break;
        case 77:
            ccAddFileListName( 18, "se3_3.ccs" );
            break;
        case 101:
            ccAddFileListName( 18, "se4_2.ccs" );
            break;
        case 48:
            if ( game->dungeon == 1 )
            {
                ccAddFileListName( 18, "se2_2.ccs" );
            }
            break;
        }
        break;
    }
}

/*
================
WORLD_MAN::RoomSelect
================
*/
void WORLD_MAN::RoomSelect( int floor, int block )
{
    unsigned int bgcol;

    bgcol = 0;
    ccSetBGColor( ccSys, bgcol );
    dungeon[game->dungeon]->ClearRoom();
    dungeon[game->dungeon]->SetRoom( floor, block );
    dungeon[game->dungeon]->RoomSelect( position, floor, block );
    game->ChangeScene( -2, -2, -2, -2, floor, block );
}

/*
================
WORLD_MAN::Enter
================
*/
void WORLD_MAN::Enter( float *pos )
{
    int n;
    EVENTAREA_INFO *info;

    warpFlag = 0;
    switch ( flag )
    {
    case 0:
        break;
    case 1:
        eventAreaNumber = game->field;
        info = SearchEventAreaInfo( eventAreaNumber );
        if ( game->field != 0 )
        {
            if ( info->model == 1 )
            {
                switch ( eventAreaNumber )
                {
                case 15:
                    if ( game->block == 0 || game->block == -1 )
                    {
                        ( (EVENTAREA02 *)eventmap )->ChangeBlock( 1 );
                        game->ChangeScene( -2, -2, -2, -2, -2, 1 );
                    }
                    else
                    {
                        ( (EVENTAREA02 *)eventmap )->ChangeBlock( 0 );
                        game->ChangeScene( -2, -2, -2, -2, -2, 0 );
                    }
                    break;
                case 16:
                case 91:
                    if ( game->block == 0 || game->block == -1 )
                    {
                        game->ChangeArea( 2, 0 );
                    }
                    else
                    {
                        ( (EVENTAREA07 *)eventmap )->ChangeBlock( 0 );
                        game->ChangeScene( -2, -2, -2, -2, -2, 0 );
                    }
                    break;
                case 66:
                    game->ChangeArea( 2, 0 );
                    break;
                case 67:
                    break;
                }
            }
            else
            {
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                game->ChangeArea( 2, 0 );
            }
        }
        else
        {
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            game->ChangeArea( 2, 0 );
        }
        break;
    case 2:
        n = dungeon[game->dungeon]->GotoNextRoom( position, pos );
        if ( n != -100 )
        {
            if ( n != 15 && n != -1 && n != -255 )
            {
                game->ChangeScene( -2, -2, -2, -2, -2, n );
            }
            else
            {
                if ( n == 15 )
                {
                    if ( game->floor == 0 )
                    {
                        if ( fieldtype != 4 )
                        {
                            if ( eventAreaNumber != 0 )
                            {
                                game->ChangeArea( 1, eventAreaNumber );
                            }
                            else
                            {
                                game->ChangeArea( 1, 0 );
                            }
                        }
                        else
                        {
                            entryFlag[game->dungeon + 1] = 0;
                            game->ChangeScene( 2, -2, -2, 0, 0,
                                               GetLastRoom() );
                        }
                    }
                    else
                    {
                        dungeon[game->dungeon]->level--;
                        game->ChangeScene(
                            2, -2, -2, -2, dungeon[game->dungeon]->GetLevel(),
                            dungeon[game->dungeon]->GetDownRoom() );
                    }
                }
                else if ( n == -1 )
                {
                    if ( fieldtype != 4 )
                    {
                        dungeon[game->dungeon]->level++;
                        game->ChangeScene(
                            2, -2, -2, -2, dungeon[game->dungeon]->GetLevel(),
                            0 );
                    }
                    else
                    {
                        switch ( game->dungeon )
                        {
                        case 0:
                            entryFlag[game->dungeon + 1] = 0;
                            lastRoom = game->block;
                            game->ChangeScene( 2, -2, -2, 1, 0, 0 );
                            break;
                        case 1:
                            dungeon[game->dungeon]->level++;
                            game->ChangeScene(
                                2, -2, -2, -2,
                                dungeon[game->dungeon]->GetLevel(), 0 );
                            break;
                        }
                    }
                }
                else if ( n == -255 )
                {
                    switch ( eventAreaNumber )
                    {
                    case 27:
                        game->ChangeArea( 1, 1 );
                        // falls into the next case, as retail does
                    case 46:
                        game->ChangeArea( 1, 2 );
                        break;
                    case 73:
                        game->ChangeArea( 1, 4 );
                        break;
                    case 47:
                        if ( volumeNum == 2 )
                        {
                            game->ChangeArea( 1, 9 );
                        }
                        else
                        {
                            game->ChangeArea( 1, 10 );
                        }
                        break;
                    case 108:
                        game->ChangeArea( 1, 9 );
                        break;
                    case 66:
                        game->ChangeArea( 1, 67 );
                        break;
                    }
                }
            }
        }
        break;
    }
}

/*
================
WORLD_MAN::GoField
================
*/
void WORLD_MAN::GoField()
{
    switch ( flag )
    {
    case 2:
        if ( fieldtype == 4 )
        {
            if ( game->dungeon == 1 )
            {
                entryFlag[game->dungeon + 1] = 0;
                game->ChangeScene( 2, -2, -2, 0, 0, GetLastRoom() );
            }
        }
        else if ( eventAreaNumber != 0 )
        {
            game->ChangeArea( 1, eventAreaNumber );
        }
        else
        {
            game->ChangeArea( 1, 0 );
        }
        break;
    }
}

/*
================
WORLD_MAN::GetCenter
================
*/
void WORLD_MAN::GetCenter( float *c )
{
    sceVu0CopyVector( c, centerPos );
}

/*
================
CopyWordParam
================
*/
static void CopyWordParam( WORDPARAM *wp, WORDPARAM *wp2 )
{
    if ( wp2->fieldType != 0xff )
    {
        wp->fieldType = wp2->fieldType;
    }
    if ( wp2->dungeonSize != 0 )
    {
        wp->dungeonSize = wp2->dungeonSize;
    }
    if ( wp2->weather != 0xff )
    {
        wp->weather = wp2->weather;
    }
    if ( wp2->ground != 0xff )
    {
        wp->ground = wp2->ground;
    }
    if ( wp2->object != 0xff )
    {
        wp->object = wp2->object;
    }
    if ( wp2->areaLevel != 0xff )
    {
        wp->areaLevel = wp2->areaLevel;
    }
    if ( wp2->enemyOfs != 0xff )
    {
        wp->enemyOfs = wp2->enemyOfs;
    }
    if ( wp2->itemOfs != 0xff )
    {
        wp->itemOfs = wp2->itemOfs;
    }
    if ( wp2->circleOfs != 0xff )
    {
        wp->circleOfs = wp2->circleOfs;
    }
}

/*
================
WORLD_MAN::SimGenerateCode
================
*/
#ifdef NON_MATCHING // 0019e5c0 SimGenerateCode__9WORLD_MANFiii MATCH-PENDING: R30, p0-p2 are stand-ins: retail holds the three GetWordParamPtr results in registers across the seeding and records no local for them; assigning paramsort directly stores each at once (537 of 567 words)
// invented name: the weather a field type allows (retail expands it twice in SimGenerateCode)
static inline int LimitWeather( int fieldType, int weather )
{
    switch ( fieldType )
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if ( weather > 3 )
        {
            weather = 0;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        if ( weather > 7 )
        {
            weather = 0;
        }
        break;
    case 5:
    case 6:
        if ( weather == 8 )
        {
            weather = 4;
        }
        else if ( weather == 9 )
        {
            weather = 5;
        }
        else if ( weather > 3 )
        {
            weather = 0;
        }
        break;
    }
    return weather;
}

void WORLD_MAN::SimGenerateCode( int w0, int w1, int w2 )
{
    EVENTAREA_INFO *areaInfo;
    WORDPARAM tmpparam[3];
    WORDPARAM *tmp;
    WORDPARAM *paramsort[3];
    int root;
    int j;
    int i;

    A = w0;
    B = w1;
    C = w2;
    // invented locals: see the note on the #ifdef line
    WORDPARAM *p0 = GetWordParamPtr( 0, 0, w0 );
    WORDPARAM *p1 = GetWordParamPtr( 0, 1, w1 );
    WORDPARAM *p2 = GetWordParamPtr( 0, 2, w2 );
    root = w0 * 1000000 + w1 * 1000 + w2;
    seed = root;
    fieldSeed = fieldrand( 0xfffffffe );
    dungeonSeed[0] = fieldrand( 0xfffffffe );
    dungeonSeed[1] = fieldrand( 0xfffffffe );
    dungeonSeed[2] = fieldrand( 0xfffffffe );
    paramsort[0] = p0;
    paramsort[1] = p1;
    paramsort[2] = p2;
    for ( i = 1; i < 3; i++ )
    {
        for ( j = i - 1; j >= 0; j-- )
        {
            if ( paramsort[j]->pri > paramsort[j + 1]->pri )
            {
                tmp = paramsort[j];
                paramsort[j] = paramsort[j + 1];
                paramsort[j + 1] = tmp;
            }
            else
            {
                break;
            }
        }
    }
    wordparam->fieldType = fieldrand( 11 );
    wordparam->weather = LimitWeather( wordparam->fieldType, fieldrand( 10 ) );
    wordparam->dungeonSize = fieldrand( 10 ) + 1;
    wordparam->ground = fieldrand( 3 );
    wordparam->object = fieldrand( 3 );
    wordparam->areaLevel = fieldrand( 5 ) + 1;
    wordparam->enemyOfs = fieldrand( 20 ) - 9;
    wordparam->itemOfs = fieldrand( 20 ) - 9;
    wordparam->circleOfs = fieldrand( 3 );
    for ( i = 0; i < 3; i++ )
    {
        memcpy( &tmpparam[i], paramsort[i], sizeof( WORDPARAM ) );
    }
    CopyWordParam( &tmpparam[0], &tmpparam[1] );
    CopyWordParam( &tmpparam[0], &tmpparam[2] );
    CopyWordParam( wordparam, &tmpparam[0] );
    eventAreaNumber = ccCheckEventAreaNum( w0, w1, w2 );
    if ( eventAreaNumber != 0 )
    {
        areaInfo = ccGetEventAreaInfo( eventAreaNumber );
        if ( areaInfo->circle != 0xff )
        {
            wordparam->circleOfs = areaInfo->circle;
        }
        if ( areaInfo->enemy != 0xff )
        {
            wordparam->enemyOfs = areaInfo->enemy;
        }
        if ( areaInfo->item != 0xff )
        {
            wordparam->itemOfs = areaInfo->item;
        }
        if ( areaInfo->type != 0xff )
        {
            wordparam->fieldType = areaInfo->type;
        }
        if ( areaInfo->bgnum != 0xff )
        {
            wordparam->weather = areaInfo->bgnum;
        }
        if ( eventAreaNumber == 71
             && ( saveData->eventFlag[217] & ( (long)1 << 62 ) ) )
        {
            wordparam->enemyOfs = 119;
            wordparam->itemOfs = 119;
        }
        if ( eventAreaNumber == 47 && volumeNum >= 3 )
        {
            wordparam->enemyOfs = 78;
            wordparam->itemOfs = 122;
        }
    }
    wordparam->weather =
        LimitWeather( wordparam->fieldType, wordparam->weather );
    fieldtype = wordparam->fieldType;
    bgnum = wordparam->weather;
    dungeonType[0] = 0;
    SetDungeonTypeFromField();
    wordparam->ID = root;
    if ( A == 131 )
    {
        timeSym = 1;
    }
    else
    {
        timeSym = 0;
    }
    if ( wordparam->dungeonSize > 10 )
    {
        wordparam->dungeonSize = 1;
    }
    dungeonLevelNum = dungeonData[wordparam->dungeonSize].levelMax;
    dungeonRoomNum = dungeonData[wordparam->dungeonSize].roomMax;
}
#endif

/*
================
WORLD_MAN::SetGenerateCode
================
*/
void WORLD_MAN::SetGenerateCode( int w0, int w1, int w2 )
{
    SimGenerateCode( w0, w1, w2 );
    if ( wordparam->fieldType != 4 )
    {
        game->ChangeArea( 1, eventAreaNumber );
    }
    else if ( eventAreaNumber == 0 )
    {
        game->ChangeArea( 2, 0 );
    }
    else
    {
        game->ChangeScene( 2, -2, eventAreaNumber, 0, 0, 0 );
    }
}

/*
================
WORLD_MAN::GetTime
================
*/
int WORLD_MAN::GetTime()
{
    if ( fieldtype == 4 || fieldtype == 7 || fieldtype == 8 || fieldtype == 9
         || fieldtype == 10 )
    {
        switch ( bgnum )
        {
        case 0:
        case 3:
        case 4:
        case 6:
            return 0;
        case 1:
            return 1;
        default:
            return 2;
        }
    }
    else if ( fieldtype == 5 || fieldtype == 6 )
    {
        switch ( bgnum )
        {
        case 0:
        case 3:
        case 4:
            return 0;
        case 1:
            return 1;
        default:
            return 2;
        }
    }
    else
    {
        switch ( bgnum )
        {
        case 0:
        case 3:
            return 0;
        case 1:
            return 1;
        default:
            return 2;
        }
    }
}

/*
================
WORLD_MAN::GetBG
================
*/
int WORLD_MAN::GetBG()
{
    return bgnum;
}

/*
================
WORLD_MAN::GetFieldType
================
*/
int WORLD_MAN::GetFieldType()
{
    return fieldtype;
}

/*
================
WORLD_MAN::CheckLensFlare
================
*/
int WORLD_MAN::CheckLensFlare()
{
    if ( hackFlag == 3 )
    {
        return 0;
    }
    if ( GetWeather() == 0 || GetWeather() == 1 || GetWeather() == 4 )
    {
        if ( GetTime() == 0 || GetTime() == 1 )
        {
            return 1;
        }
    }
    return 0;
}

/*
================
FieldWeather
================
*/
// invented names: the weather of the two families of field type (retail records no local for either result)
static inline int FieldWeather( int bg )
{
    switch ( bg )
    {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
        return 1;
    default:
        return 0;
    }
}

/*
================
FieldWeather2
================
*/
static inline int FieldWeather2( int bg )
{
    switch ( bg )
    {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
    case 5:
        return 2;
    case 6:
    case 7:
        return 3;
    default:
        return 0;
    }
}

/*
================
WORLD_MAN::GetWeather
================
*/
int WORLD_MAN::GetWeather()
{
    switch ( fieldtype )
    {
    case 0:
    case 1:
    case 2:
    case 3:
        return FieldWeather( bgnum );
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
        return FieldWeather2( bgnum );
    default:
        switch ( bgnum )
        {
        case 0:
        case 1:
        case 2:
        case 3:
            return 4;
        default:
            return 5;
        }
    }
}

/*
================
WORLD_MAN::DeleteEvent
================
*/
void WORLD_MAN::DeleteEvent()
{
    switch ( eventAreaNumber )
    {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        delete (EVENTAREAB0 *)eventmap;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        delete (EVENTAREAB8 *)eventmap;
        break;
    case 13:
        delete (EVENTAREA01 *)eventmap;
        break;
    case 15:
        delete (EVENTAREA02 *)eventmap;
        break;
    case 16:
        delete (EVENTAREA07 *)eventmap;
        break;
    case 66:
        delete (EVENTAREA04 *)eventmap;
        break;
    case 91:
        delete (EVENTAREA06 *)eventmap;
        break;
    case 67:
        delete (EVENTAREA05 *)eventmap;
        break;
    case 43:
        delete (EVENTAREA03 *)eventmap;
        break;
    }
}

/*
================
WORLD_MAN::SetDungeonTexClut
================
*/
// shipped as is: the event area is looked up and never read
void WORLD_MAN::SetDungeonTexClut()
{
    EVENTAREA_INFO *info;
    int flag;

    flag = 2;
    texType = 0;
    clutType = flag;
    if ( eventAreaNumber != 120 )
    {
        if ( eventAreaNumber != 0 )
        {
            info = SearchEventAreaInfo( eventAreaNumber );
        }
        switch ( game->server )
        {
        case 0:
            switch ( fieldtype )
            {
            case 0:
                texType = 1;
                break;
            case 1:
                texType = 1;
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                texType = 1;
                break;
            case 9:
                break;
            case 10:
                texType = 1;
                break;
            }
            break;
        case 1:
            switch ( fieldtype )
            {
            case 0:
                texType = 1;
                break;
            case 1:
                texType = 1;
                clutType = 3;
                break;
            case 2:
                clutType = 3;
                break;
            case 3:
                clutType = 3;
                break;
            case 4:
                clutType = 3;
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                clutType = 3;
                break;
            case 8:
                texType = 1;
                break;
            case 9:
                clutType = 3;
                break;
            case 10:
                texType = 1;
                break;
            }
            break;
        case 2:
            switch ( fieldtype )
            {
            case 0:
                texType = 1;
                clutType = 3;
                break;
            case 1:
                texType = 1;
                clutType = 3;
                break;
            case 2:
                clutType = 3;
                break;
            case 3:
                clutType = 3;
                break;
            case 4:
                clutType = 3;
                break;
            case 5:
                clutType = 3;
                break;
            case 6:
                clutType = 3;
                break;
            case 7:
                clutType = 3;
                break;
            case 8:
                texType = 1;
                clutType = 3;
                break;
            case 9:
                clutType = 3;
                break;
            case 10:
                texType = 1;
                clutType = 3;
                break;
            }
            break;
        case 3:
            switch ( fieldtype )
            {
            case 0:
                texType = 1;
                clutType = 3;
                break;
            case 1:
                texType = 1;
                clutType = 4;
                break;
            case 2:
                clutType = 4;
                break;
            case 3:
                clutType = 4;
                break;
            case 4:
                clutType = 4;
                break;
            case 5:
                clutType = 3;
                break;
            case 6:
                clutType = 3;
                break;
            case 7:
                clutType = 3;
                break;
            case 8:
                texType = 1;
                clutType = 3;
                break;
            case 9:
                clutType = 4;
                break;
            case 10:
                texType = 1;
                clutType = 3;
                break;
            }
            break;
        case 4:
            switch ( fieldtype )
            {
            case 0:
                texType = 1;
                clutType = 4;
                break;
            case 1:
                texType = 1;
                clutType = 4;
                break;
            case 2:
                clutType = 4;
                break;
            case 3:
                clutType = 4;
                break;
            case 4:
                clutType = 4;
                break;
            case 5:
                clutType = 4;
                break;
            case 6:
                clutType = 4;
                break;
            case 7:
                clutType = 4;
                break;
            case 8:
                texType = 1;
                clutType = 4;
                break;
            case 9:
                clutType = 4;
                break;
            case 10:
                texType = 1;
                clutType = 4;
                break;
            }
            break;
        }
    }
}

/*
================
WORLD_MAN::GO
================
*/
#ifdef NON_MATCHING // 0019f8e0 GO__9WORLD_MANFi OPEN: size differs (1345 of 1404 words): retail keeps each of the 16 new ccLayers in its own stack slot (sp+64..124) through the inline constructor, this build keeps it in s3 (frame 80 for 128; ccThGameOver's wall)
// Besides that: both zbuffAdrs stores load the ccShadowPacket before calling ccGetPageAdrs (a missing
// inline setter?), the lastRoom test's bne takes its operands the other way round, and one loop nop.
// Compiling with exceptions on gives the stack slot but also a register copy, and breaks the constructor.
void WORLD_MAN::GO( int f )
{
    int dseed;
    EVENTAREA_INFO *info;
    int i;
    static int fogflag = 0; // the debug info records it; nothing reads it

    mapAlpha = 1.0f;
    dof->ox = 0.0f;
    dof2->ox = 0.0f;
    bgLayer[0] = new ccLayer( -100, sysLayer.view );
    bgLayer[0]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[1] = new ccLayer( -90, sysLayer.view );
    bgLayer[1]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[2] = new ccLayer( -80, sysLayer.view );
    bgLayer[2]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[3] = new ccLayer( -70, sysLayer.view );
    bgLayer[3]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[4] = new ccLayer( -60, sysLayer.view );
    bgLayer[4]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[5] = new ccLayer( -50, sysLayer.view );
    bgLayer[5]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[6] = new ccLayer( -45, sysLayer.view );
    bgLayer[6]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[7] = new ccLayer( -40, sysLayer.view );
    bgLayer[7]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[8] = new ccLayer( -35, sysLayer.view );
    bgLayer[8]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    bgLayer[9] = new ccLayer( -30, sysLayer.view );
    bgLayer[9]->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    objLayer = new ccLayer( 0, sysLayer.view );
    objLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    obj2Layer = new ccLayer( -10, sysLayer.view );
    obj2Layer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    floorLayer = new ccLayer( -20, sysLayer.view );
    floorLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    charLayer = new ccLayer( 10, sysLayer.view );
    charLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    effLayer = new ccLayer( 20, sysLayer.view );
    effLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    refLayer = new ccLayer( 30, sysLayer.view );
    refLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    if ( shadow )
    {
        delete shadow;
        shadow = 0;
    }
    if ( shadow2 )
    {
        delete shadow2;
        shadow2 = 0;
    }
    centerPos[0] = 0.0f;
    centerPos[1] = 0.0f;
    hackFlag = 2;
    if ( saveData->crisis )
    {
        hackFlag = 3;
    }
    flag = f;
    switch ( f )
    {
    case 0:
        for ( i = 0; i < 4; i++ )
        {
            entryFlag[i] = 0;
        }
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[3] = 0.0f;
        minx = -24000.0f;
        miny = -24000.0f;
        maxx = 24000.0f;
        maxy = 24000.0f;
        if ( !roottown )
        {
            switch ( game->town )
            {
            case 0:
                roottown = new ROOTTOWN01;
                break;
            case 1:
                roottown = new ROOTTOWN02;
                break;
            case 2:
                roottown = new ROOTTOWN03;
                break;
            case 3:
                roottown = new ROOTTOWN04;
                break;
            case 4:
                roottown = new ROOTTOWN05;
                break;
            }
        }
        GateNum = 0;
        break;
    case 1:
        for ( i = 1; i < 4; i++ )
        {
            entryFlag[i] = 0;
        }
        eventAreaNumber = game->field;
        info = SearchEventAreaInfo( eventAreaNumber );
        switch ( fieldtype )
        {
        case 0:
            defSE = 0x20f0;
            break;
        case 1:
            defSE = 0x20f0;
            break;
        case 2:
            defSE = 0x90b0c0;
            break;
        case 3:
            defSE = 0x90b0c0;
            break;
        case 5:
            defSE = 0xe0e0e0;
            break;
        case 6:
            defSE = 0xd0d0d0;
            break;
        case 7:
            defSE = 0x405060;
            break;
        case 8:
            defSE = 0x6040;
            break;
        case 9:
            defSE = 0x6040;
            break;
        case 10:
            defSE = 0xc000;
            break;
        default:
            defSE = 0xc000;
            break;
        }
        if ( game->field == 0 )
        {
            seed = fieldSeed;
            randcnt = 0;
            eventAreaFlag = 0;
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            minx = 0.0f;
            miny = 0.0f;
            maxx = 48000.0f;
            maxy = 48000.0f;
            if ( !world )
            {
                world = new WORLD;
                world->SetHackFlag( hackFlag );
                world->Init();
                world->Generate();
            }
        }
        else if ( info->model == 0 )
        {
            seed = fieldSeed;
            randcnt = 0;
            eventAreaFlag = 0;
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            minx = 0.0f;
            miny = 0.0f;
            maxx = 48000.0f;
            maxy = 48000.0f;
            if ( !world )
            {
                world = new WORLD;
                world->SetHackFlag( info->flag );
                worldman->hackFlag = info->flag;
                if ( saveData->crisis )
                {
                    world->SetHackFlag( 3 );
                    worldman->hackFlag = 3;
                }
                world->Init();
                world->Generate();
            }
        }
        else
        {
            eventAreaFlag = 1;
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            minx = -48000.0f;
            miny = -48000.0f;
            maxx = 48000.0f;
            maxy = 48000.0f;
            if ( !eventmap )
            {
                switch ( eventAreaNumber )
                {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                    eventmap = new EVENTAREAB0;
                    break;
                case 9:
                case 10:
                case 11:
                case 12:
                    eventmap = new EVENTAREAB8;
                    break;
                case 13:
                    eventmap = new EVENTAREA01;
                    break;
                case 15:
                    eventmap = new EVENTAREA02;
                    break;
                case 16:
                    eventmap = new EVENTAREA07;
                    break;
                case 66:
                    eventmap = new EVENTAREA04;
                    break;
                case 91:
                    eventmap = new EVENTAREA06;
                    break;
                case 67:
                    eventmap = new EVENTAREA05;
                    break;
                case 43:
                    eventmap = new EVENTAREA03;
                    break;
                default:
                    ccASSERT( 0 );
                    break;
                }
            }
        }
        break;
    case 2:
        minx = 0.0f;
        miny = 0.0f;
        maxx = 60000.0f;
        maxy = 60000.0f;
        dungeonback = 0;
        info = SearchEventAreaInfo( eventAreaNumber );
        if ( eventAreaNumber != 0 && info != 0 )
        {
            worldman->hackFlag = info->flag;
            if ( saveData->crisis )
            {
                worldman->hackFlag = 3;
            }
        }
        if ( !dungeon[game->dungeon] )
        {
            seed = dungeonSeed[game->dungeon];
            randcnt = 0;
            dungeon[game->dungeon] = new DUNGEON( game->GetDungeon() );
            dungeon[game->dungeon]->Generate();
            dungeon[game->dungeon]->GetStartPosition( position );
        }
        else if ( worldman->prevFlag )
        {
            dungeon[game->dungeon]->ClearRoom();
            dungeon[game->GetDungeon()]->SetRoom( worldman->prevFloor, worldman->prevBlock );
            worldman->prevFlag = 0;
        }
        if ( worldman->fieldtype == 4 && game->dungeonPrev == 1 && lastRoom == game->block && game->dungeon == 0 )
        {
            dseed = seed;
            sceVu0CopyVector( position, dungeon[0]->startpos[1][0] );
            dungeon[game->dungeon]->ClearRoom();
            dungeon[game->dungeon]->SetRoom( 0, lastRoom );
            seed = dseed;
            randcnt = 0;
            dungeonback = 1;
        }
        break;
    }
    shadow = new ccShadowPacket( objLayer->priority + 2, sysLayer.view );
    shadow->SetBuffer( 0x380, 0, 0x100, 0x100 );
    shadow->zbuffAdrs = ccGetPageAdrs( 0x30, 0x3c0, 0 ) << 5;
    shadow->shift = 14;
    shadow->alpha = 0x30;
    shadow2 = new ccShadowPacket( objLayer->priority + 2, sysLayer.view );
    shadow2->SetBuffer( 0x380, 0, 0x80, 0x80 );
    shadow2->zbuffAdrs = ccGetPageAdrs( 0x30, 0x3c0, 0 ) << 5;
    shadow2->multi = 2;
    shadow2->shift = 14;
    shadow2->alpha = 0x20;
    ccDrawEnv::active->shadowPacket = shadow;
    sceVu0CopyVector( ccDrawEnv::active->shadowVector, lightDirc );
}
#endif

/*
================
WORLD_MAN::SetCenter
================
*/
void WORLD_MAN::SetCenter( float x, float y )
{
    centerPos[0] = x;
    centerPos[1] = y;
    switch ( flag )
    {
    case 0:
        roottown->SetCenter( x, y );
        break;
    case 1:
        if ( game->field == 0 )
        {
            world->SetCenter( x, y );
        }
        else if ( eventAreaFlag == 1 )
        {
            eventmap->SetCenter( x, y );
        }
        else
        {
            world->SetCenter( x, y );
        }
        break;
    case 2:
        dungeon[game->dungeon]->SetCenter( x, y );
        break;
    }
}

/*
================
WORLD_MAN::AddCenter
================
*/
void WORLD_MAN::AddCenter( float x, float y )
{
    centerPos[0] += x;
    centerPos[1] += y;
    switch ( flag )
    {
    case 0:
        roottown->AddCenter( x, y );
        break;
    case 1:
        if ( game->field == 0 )
        {
            world->AddCenter( x, y );
        }
        else if ( eventAreaFlag == 1 )
        {
            eventmap->AddCenter( x, y );
        }
        else
        {
            world->AddCenter( x, y );
        }
        break;
    case 2:
        dungeon[game->dungeon]->AddCenter( x, y );
        break;
    }
}

/*
================
WORLD_MAN::GetHeight
================
*/
float WORLD_MAN::GetHeight( float x, float y )
{
    switch ( flag )
    {
    case 0:
        return roottown->GetHeight( x, y );
    case 1:
        if ( game->field == 0 )
        {
            return world->GetHeight( x, y );
        }
        else if ( eventAreaFlag == 0 )
        {
            return world->GetHeight( x, y );
        }
        break;
    case 2:
        return dungeon[game->dungeon]->GetHeight( x, y );
    }
    return 0.0f;
}

/*
================
WORLD_MAN::SetCharPosition
================
*/
// p and f0..f2 are the player's and the party's STPOS records seen as floats:
// type, then x, y, z and the heading; a record of type -1 is left alone. Retail
// carries the field's start-position block twice
void WORLD_MAN::SetCharPosition( float *p, float *f0, float *f1, float *f2 )
{
    float pos[4];
    float temp[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float m[4][4];

    switch ( flag )
    {
    case 0:
        switch ( game->town )
        {
        case 0:
            p[1] = 0.0f;
            p[2] = 5600.0f;
            p[3] = 600.0f;
            p[4] = 0.0f;
            break;
        case 1:
            p[1] = 0.0f;
            p[2] = 3500.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 2:
            p[1] = 0.0f;
            p[2] = 600.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 3:
            p[1] = 0.0f;
            p[2] = 6000.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 4:
            p[1] = 600.0f;
            p[2] = -3900.0f;
            p[3] = 0.0f;
            p[4] = 3.1415927f;
            break;
        }
        if ( f0[0] != -1.0f )
        {
            f0[1] = p[1] + 200.0f;
            f0[2] = p[2] + 100.0f;
            f0[3] = p[3];
            f0[4] = p[4];
        }
        if ( f1[0] != -1.0f )
        {
            f1[1] = p[1] - 200.0f;
            f1[2] = p[2] + 100.0f;
            f1[3] = p[3];
            f1[4] = p[4];
        }
        if ( f2[0] != -1.0f )
        {
            f2[1] = p[1];
            f2[2] = p[2] + 300.0f;
            f2[3] = p[3];
            f2[4] = p[4];
        }
        break;
    case 1:
        if ( game->field != 0 )
        {
            if ( eventAreaFlag == 1 )
            {
                p[1] = eventStartPos[0];
                p[2] = eventStartPos[1];
                p[3] = eventStartPos[2];
                p[4] = eventStartPos[3];
                switch ( game->field )
                {
                case 16:
                case 66:
                    if ( f0[0] != -1.0f )
                    {
                        f0[1] = p[1] + 200.0f;
                        f0[2] = p[2] - 150.0f;
                        f0[3] = p[3];
                        f0[4] = p[4];
                    }
                    if ( f1[0] != -1.0f )
                    {
                        f1[1] = p[1] - 200.0f;
                        f1[2] = p[2] - 150.0f;
                        f1[3] = p[3];
                        f1[4] = p[4];
                    }
                    if ( f2[0] != -1.0f )
                    {
                        f2[1] = p[1];
                        f2[2] = p[2] + 300.0f;
                        f2[3] = p[3];
                        f2[4] = p[4];
                    }
                    break;
                case 12:
                    p[1] = 82.0f;
                    p[2] = -11122.0f;
                    p[3] = 910.0f;
                    p[4] = 3.1415927f;
                    if ( f0[0] != -1.0f )
                    {
                        f0[1] = -54.0f;
                        f0[2] = -11525.0f;
                        f0[3] = 910.0f;
                        f0[4] = p[4];
                    }
                    if ( f1[0] != -1.0f )
                    {
                        f1[1] = 256.0f;
                        f1[2] = -11519.0f;
                        f1[3] = 910.0f;
                        f1[4] = p[4];
                    }
                    if ( f2[0] != -1.0f )
                    {
                        f2[1] = p[1];
                        f2[2] = p[2] + 300.0f;
                        f2[3] = p[3];
                        f2[4] = p[4];
                    }
                    break;
                default:
                    if ( f0[0] != -1.0f )
                    {
                        f0[1] = p[1] + 300.0f;
                        f0[2] = p[2] + 150.0f;
                        f0[3] = p[3];
                        f0[4] = p[4];
                    }
                    if ( f1[0] != -1.0f )
                    {
                        f1[1] = p[1] - 300.0f;
                        f1[2] = p[2] + 150.0f;
                        f1[3] = p[3];
                        f1[4] = p[4];
                    }
                    if ( f2[0] != -1.0f )
                    {
                        f2[1] = p[1];
                        f2[2] = p[2] + 300.0f;
                        f2[3] = p[3];
                        f2[4] = p[4];
                    }
                    break;
                }
            }
            else
            {
                if ( game->areaPrev == 2 )
                {
                    switch ( fieldtype )
                    {
                    case 10:
                        position[0] = dungeonPos[0][0] + 900.0f;
                        position[1] = dungeonPos[0][1];
                        position[2] = dungeonPos[0][2] + 500.0f;
                        position[3] = 1.57f;
                        break;
                    case 6:
                        position[0] = dungeonPos[0][0];
                        position[1] = dungeonPos[0][1] + 900.0f;
                        position[2] = dungeonPos[0][2] + 500.0f;
                        position[3] = 3.1415927f;
                        break;
                    default:
                        position[0] = dungeonPos[0][0];
                        position[1] = dungeonPos[0][1] - 900.0f;
                        position[2] = dungeonPos[0][2] + 500.0f;
                        position[3] = 0.0f;
                        break;
                    }
                }
                else
                {
                    position[0] = fieldStartPos[0];
                    position[1] = fieldStartPos[1];
                    position[2] = fieldStartPos[2];
                    position[3] = 0.0f;
                }
                p[1] = position[0];
                p[2] = position[1];
                p[3] = position[2];
                p[4] = position[3];
                if ( f0[0] != -1.0f )
                {
                    f0[1] = p[1] + 200.0f;
                    f0[2] = p[2] + 100.0f;
                    f0[3] = p[3];
                    f0[4] = p[4];
                }
                if ( f1[0] != -1.0f )
                {
                    f1[1] = p[1] - 200.0f;
                    f1[2] = p[2] + 100.0f;
                    f1[3] = p[3];
                    f1[4] = p[4];
                }
                if ( f2[0] != -1.0f )
                {
                    f2[1] = p[1];
                    f2[2] = p[2] + 300.0f;
                    f2[3] = p[3];
                    f2[4] = p[4];
                }
            }
        }
        else
        {
            if ( game->areaPrev == 2 )
            {
                switch ( fieldtype )
                {
                case 10:
                    position[0] = dungeonPos[0][0] + 900.0f;
                    position[1] = dungeonPos[0][1];
                    position[2] = dungeonPos[0][2] + 500.0f;
                    position[3] = 1.57f;
                    break;
                case 6:
                    position[0] = dungeonPos[0][0];
                    position[1] = dungeonPos[0][1] + 900.0f;
                    position[2] = dungeonPos[0][2] + 500.0f;
                    position[3] = 3.1415927f;
                    break;
                default:
                    position[0] = dungeonPos[0][0];
                    position[1] = dungeonPos[0][1] - 900.0f;
                    position[2] = dungeonPos[0][2] + 500.0f;
                    position[3] = 0.0f;
                    break;
                }
            }
            else
            {
                position[0] = fieldStartPos[0];
                position[1] = fieldStartPos[1];
                position[2] = fieldStartPos[2];
                position[3] = 0.0f;
            }
            p[1] = position[0];
            p[2] = position[1];
            p[3] = position[2];
            p[4] = position[3];
            if ( f0[0] != -1.0f )
            {
                f0[1] = p[1] + 200.0f;
                f0[2] = p[2] + 100.0f;
                f0[3] = p[3];
                f0[4] = p[4];
            }
            if ( f1[0] != -1.0f )
            {
                f1[1] = p[1] - 200.0f;
                f1[2] = p[2] + 100.0f;
                f1[3] = p[3];
                f1[4] = p[4];
            }
            if ( f2[0] != -1.0f )
            {
                f2[1] = p[1];
                f2[2] = p[2] + 300.0f;
                f2[3] = p[3];
                f2[4] = p[4];
            }
        }
        break;
    case 2:
        p[1] = position[0];
        p[2] = position[1];
        p[3] = position[2];
        rot[2] = p[4] = position[3];
        if ( f0[0] != -1.0f )
        {
            temp[0] = 300.0f;
            temp[1] = -150.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( pos, m, temp );
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f0[1] = pos[0];
            f0[2] = pos[1];
            f0[3] = pos[2];
            f0[4] = p[4];
        }
        if ( f1[0] != -1.0f )
        {
            temp[0] = -300.0f;
            temp[1] = -150.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( pos, m, temp );
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f1[1] = pos[0];
            f1[2] = pos[1];
            f1[3] = pos[2];
            f1[4] = p[4];
        }
        if ( f2[0] != -1.0f )
        {
            temp[0] = 0.0f;
            temp[1] = -300.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, rot );
            sceVu0ApplyMatrix( pos, m, temp );
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f2[1] = pos[0];
            f2[2] = pos[1];
            f2[3] = pos[2];
            f2[4] = p[4];
        }
        break;
    }
}

/*
================
WORLD_MAN::SetStartPos
================
*/
void WORLD_MAN::SetStartPos( float *pos )
{
    switch ( flag )
    {
    case 1:
        if ( game->field != 0 )
        {
            if ( eventAreaFlag == 1 )
            {
                sceVu0CopyVector( eventStartPos, pos );
            }
            else
            {
                sceVu0CopyVector( fieldStartPos, pos );
            }
        }
        else
        {
            sceVu0CopyVector( fieldStartPos, pos );
        }
        break;
    }
}

/*
================
WORLD_MAN::EntryGimmick
================
*/
void WORLD_MAN::EntryGimmick()
{
    switch ( flag )
    {
    case 1:
        if ( game->field == 0 )
        {
            if ( entryFlag[0] == 0 )
            {
                world->SetFood();
                world->SetMagicCircle();
                world->SetSpecialObj();
            }
        }
        else if ( eventAreaFlag == 0 )
        {
            if ( entryFlag[0] == 0 )
            {
                world->SetFood();
                world->SetMagicCircle();
                world->SetSpecialObj();
            }
        }
        break;
    case 2:
        if ( entryFlag[game->GetDungeon() + 1] == 0 )
        {
            dungeon[game->dungeon]->SetItemBox();
            if ( volumeNum != 2 || game->field != 27 )
            {
                dungeon[game->dungeon]->SetMagicCircle();
            }
            dungeon[game->dungeon]->SetIDOL();
            entryFlag[game->GetDungeon() + 1] = 1;
        }
        dungeon[game->dungeon]->EntryBreakObject();
        break;
    }
}

/*
================
WORLD_MAN::SetActiveLayer
================
*/
void WORLD_MAN::SetActiveLayer( int layer )
{
    switch ( layer )
    {
    case 0:
        ccLayer::active = &sysLayer;
        break;
    case 1:
        ccLayer::active = objLayer;
        break;
    case 2:
        ccLayer::active = obj2Layer;
        break;
    case 4:
        ccLayer::active = floorLayer;
        break;
    case 3:
        ccLayer::active = effLayer;
        break;
    case 6:
        ccLayer::active = refLayer;
        break;
    case 5:
        ccLayer::active = charLayer;
        break;
    }
}

/*
================
WORLD_MAN::GetTownType
================
*/
int WORLD_MAN::GetTownType()
{
    return game->town;
}

/*
================
WORLD_MAN::GetDungeonType
================
*/
int WORLD_MAN::GetDungeonType()
{
    return dungeonType[game->dungeon];
}

/*
================
WORLD_MAN::CheckEventArea
================
*/
int WORLD_MAN::CheckEventArea()
{
    return eventAreaFlag;
}

/*
================
WORLD_MAN::GetEventAreaNumber
================
*/
int WORLD_MAN::GetEventAreaNumber()
{
    return eventAreaNumber;
}

/*
================
WORLD_MAN::SetLightDirection
================
*/
void WORLD_MAN::SetLightDirection( ccDistantLight *light )
{
    mainLight = light;
    light->GetDirc( lightDirc );
}

/*
================
WORLD_MAN::SleepDistantLight
================
*/
void WORLD_MAN::SleepDistantLight()
{
    mainLight->SetIntensity( 0.3f );
}

/*
================
WORLD_MAN::AwakeDistantLight
================
*/
void WORLD_MAN::AwakeDistantLight()
{
    mainLight->SetIntensity( 1.0f );
}

/*
================
WORLD_MAN::Get2DPos
================
*/
void WORLD_MAN::Get2DPos( float *pos3d, float *pos2d )
{
    switch ( flag )
    {
    case 2:
        pos2d[0] = pos3d[0] / 300.0f;
        pos2d[1] = pos3d[1] / 300.0f;
        break;
    }
}

/*
================
WORLD_MAN::Get3DPos
================
*/
void WORLD_MAN::Get3DPos( float *pos3d, float *pos2d )
{
    switch ( flag )
    {
    case 2:
        pos3d[0] = 150.0f + 300.0f * pos2d[0];
        pos3d[1] = 150.0f + 300.0f * pos2d[1];
        pos3d[2] = 0.0f;
        pos3d[3] = 1.0f;
        break;
    }
}

/*
================
WORLD_MAN::Get2DMapPtr
================
*/
unsigned char *WORLD_MAN::Get2DMapPtr()
{
    return &dungeon[game->dungeon]->smallmap[dungeon[game->dungeon]->level][0][0];
}

/*
================
WORLD_MAN::Get2DMapInfo
================
*/
void WORLD_MAN::Get2DMapInfo( int *data )
{
    switch ( flag )
    {
    case 2:
        dungeon[game->dungeon]->GetRoom2DPos( data );
        break;
    }
}

/*
================
WORLD_MAN::GetWordParamPtr
================
*/
// shipped as is: for a part other than 0..2, top and num are never set
WORDPARAM *WORLD_MAN::GetWordParamPtr( int , int part, int id )
{
    WORDPARAM *res;
    WORDPARAM *top;
    int i;
    int num;

    switch ( part )
    {
    case 0:
        top = word_a1;
        num = sizeof( word_a1 ) / sizeof( word_a1[0] );
        break;
    case 1:
        top = word_b1;
        num = sizeof( word_b1 ) / sizeof( word_b1[0] );
        break;
    case 2:
        top = word_c1;
        num = sizeof( word_c1 ) / sizeof( word_c1[0] );
        break;
    }
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    switch ( part )
    {
    case 0:
        top = word_a2;
        num = sizeof( word_a2 ) / sizeof( word_a2[0] );
        break;
    case 1:
        top = word_b2;
        num = sizeof( word_b2 ) / sizeof( word_b2[0] );
        break;
    case 2:
        top = word_c2;
        num = sizeof( word_c2 ) / sizeof( word_c2[0] );
        break;
    }
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    switch ( part )
    {
    case 0:
        top = word_a3;
        num = sizeof( word_a3 ) / sizeof( word_a3[0] );
        break;
    case 1:
        top = word_b3;
        num = sizeof( word_b3 ) / sizeof( word_b3[0] );
        break;
    case 2:
        top = word_c3;
        num = sizeof( word_c3 ) / sizeof( word_c3[0] );
        break;
    }
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    switch ( part )
    {
    case 0:
        top = word_a4;
        num = sizeof( word_a4 ) / sizeof( word_a4[0] );
        break;
    case 1:
        top = word_b4;
        num = sizeof( word_b4 ) / sizeof( word_b4[0] );
        break;
    case 2:
        top = word_c4;
        num = sizeof( word_c4 ) / sizeof( word_c4[0] );
        break;
    }
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }
    return 0;
}

/*
================
WORLD_MAN::GetWordParamPtr
================
*/
WORDPARAM *WORLD_MAN::GetWordParamPtr( int id )
{
    WORDPARAM *res;
    WORDPARAM *top;
    int i;
    int num;

    top = word_a1;
    num = sizeof( word_a1 ) / sizeof( word_a1[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_b1;
    num = sizeof( word_b1 ) / sizeof( word_b1[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_c1;
    num = sizeof( word_c1 ) / sizeof( word_c1[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_a2;
    num = sizeof( word_a2 ) / sizeof( word_a2[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_b2;
    num = sizeof( word_b2 ) / sizeof( word_b2[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_c2;
    num = sizeof( word_c2 ) / sizeof( word_c2[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_a3;
    num = sizeof( word_a3 ) / sizeof( word_a3[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_b3;
    num = sizeof( word_b3 ) / sizeof( word_b3[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_c3;
    num = sizeof( word_c3 ) / sizeof( word_c3[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_a4;
    num = sizeof( word_a4 ) / sizeof( word_a4[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_b4;
    num = sizeof( word_b4 ) / sizeof( word_b4[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }

    top = word_c4;
    num = sizeof( word_c4 ) / sizeof( word_c4[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return res;
        }
    }
    return 0;
}

/*
================
WORLD_MAN::GetWordParamFromEvCode
================
*/
WORDPARAM *WORLD_MAN::GetWordParamFromEvCode( int evcode, int part )
{
    EVENTAREA_INFO *info;
    WORDPARAM *res;
    WORDPARAM *top;
    int i;
    int num;

    info = SearchEventAreaInfo( evcode );

    switch ( part )
    {
    case 0:
        top = word_a1;
        num = sizeof( word_a1 ) / sizeof( word_a1[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordA ) == 0 )
            {
                return res;
            }
        }
        break;
    case 1:
        top = word_b1;
        num = sizeof( word_b1 ) / sizeof( word_b1[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordB ) == 0 )
            {
                return res;
            }
        }
        break;
    case 2:
        top = word_c1;
        num = sizeof( word_c1 ) / sizeof( word_c1[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordC ) == 0 )
            {
                return res;
            }
        }
        break;
    }

    switch ( part )
    {
    case 0:
        top = word_a2;
        num = sizeof( word_a2 ) / sizeof( word_a2[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordA ) == 0 )
            {
                return res;
            }
        }
        break;
    case 1:
        top = word_b2;
        num = sizeof( word_b2 ) / sizeof( word_b2[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordB ) == 0 )
            {
                return res;
            }
        }
        break;
    case 2:
        top = word_c2;
        num = sizeof( word_c2 ) / sizeof( word_c2[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordC ) == 0 )
            {
                return res;
            }
        }
        break;
    }

    switch ( part )
    {
    case 0:
        top = word_a3;
        num = sizeof( word_a3 ) / sizeof( word_a3[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordA ) == 0 )
            {
                return res;
            }
        }
        break;
    case 1:
        top = word_b3;
        num = sizeof( word_b3 ) / sizeof( word_b3[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordB ) == 0 )
            {
                return res;
            }
        }
        break;
    case 2:
        top = word_c3;
        num = sizeof( word_c3 ) / sizeof( word_c3[0] );
        for ( i = 0; i < num; i++ )
        {
            res = &top[i];
            if ( strcmp( res->word, info->wordC ) == 0 )
            {
                return res;
            }
        }
        break;
    }

    switch ( part )
    {
    case 0:
        top = word_a4;
        num = sizeof( word_a4 ) / sizeof( word_a4[0] );
        for ( i = 0; i < num; i++ )
        {
            if ( strcmp( top[i].word, info->wordA ) == 0 )
            {
                return &top[i];
            }
        }
        break;
    case 1:
        top = word_b4;
        num = sizeof( word_b4 ) / sizeof( word_b4[0] );
        for ( i = 0; i < num; i++ )
        {
            if ( strcmp( top[i].word, info->wordB ) == 0 )
            {
                return &top[i];
            }
        }
        break;
    case 2:
        top = word_c4;
        num = sizeof( word_c4 ) / sizeof( word_c4[0] );
        for ( i = 0; i < num; i++ )
        {
            if ( strcmp( top[i].word, info->wordC ) == 0 )
            {
                return &top[i];
            }
        }
        break;
    }
    return 0;
}

/*
================
WORLD_MAN::GetWordParamPart
================
*/
// res is stored on a hit and never read
int WORLD_MAN::GetWordParamPart( int id )
{
    WORDPARAM *res;
    WORDPARAM *top;
    int i;
    int num;

    top = word_a1;
    num = sizeof( word_a1 ) / sizeof( word_a1[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 0;
        }
    }

    top = word_b1;
    num = sizeof( word_b1 ) / sizeof( word_b1[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 1;
        }
    }

    top = word_c1;
    num = sizeof( word_c1 ) / sizeof( word_c1[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 2;
        }
    }

    top = word_a2;
    num = sizeof( word_a2 ) / sizeof( word_a2[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 0;
        }
    }

    top = word_b2;
    num = sizeof( word_b2 ) / sizeof( word_b2[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 1;
        }
    }

    top = word_c2;
    num = sizeof( word_c2 ) / sizeof( word_c2[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 2;
        }
    }

    top = word_a3;
    num = sizeof( word_a3 ) / sizeof( word_a3[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 0;
        }
    }

    top = word_b3;
    num = sizeof( word_b3 ) / sizeof( word_b3[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 1;
        }
    }

    top = word_c3;
    num = sizeof( word_c3 ) / sizeof( word_c3[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 2;
        }
    }

    top = word_a4;
    num = sizeof( word_a4 ) / sizeof( word_a4[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 0;
        }
    }

    top = word_b4;
    num = sizeof( word_b4 ) / sizeof( word_b4[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 1;
        }
    }

    top = word_c4;
    num = sizeof( word_c4 ) / sizeof( word_c4[0] );
    for ( i = 0; i < num; i++ )
    {
        if ( id == top[i].ID )
        {
            res = &top[i];
            return 2;
        }
    }
    return -1;
}

/*
================
WORLD_MAN::GetWordParamID
================
*/
int WORLD_MAN::GetWordParamID( char *str )
{
    WORDPARAM *res;
    WORDPARAM *top;
    int i;
    int num;

    top = word_a1;
    num = sizeof( word_a1 ) / sizeof( word_a1[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_b1;
    num = sizeof( word_b1 ) / sizeof( word_b1[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_c1;
    num = sizeof( word_c1 ) / sizeof( word_c1[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_a2;
    num = sizeof( word_a2 ) / sizeof( word_a2[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_b2;
    num = sizeof( word_b2 ) / sizeof( word_b2[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_c2;
    num = sizeof( word_c2 ) / sizeof( word_c2[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_a3;
    num = sizeof( word_a3 ) / sizeof( word_a3[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_b3;
    num = sizeof( word_b3 ) / sizeof( word_b3[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_c3;
    num = sizeof( word_c3 ) / sizeof( word_c3[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_a4;
    num = sizeof( word_a4 ) / sizeof( word_a4[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_b4;
    num = sizeof( word_b4 ) / sizeof( word_b4[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }

    top = word_c4;
    num = sizeof( word_c4 ) / sizeof( word_c4[0] );
    for ( i = 0; i < num; i++ )
    {
        res = &top[i];
        if ( strcmp( res->word, str ) == 0 )
        {
            return top[i].ID;
        }
    }
    return -1;
}

/*
================
WORLD_MAN::GetFieldAttrb
================
*/
int WORLD_MAN::GetFieldAttrb()
{
    switch ( wordparam->fieldType )
    {
    case 0:
    case 1:
    case 2:
    case 3:
        return 2;
    case 4:
        return wordparam->weather > 5 ? 4 : 3;
    case 5:
    case 6:
        return 1;
    case 7:
        return 0;
    case 8:
        return wordparam->weather > 5 ? 4 : 5;
    case 9:
        if ( wordparam->weather < 4 )
        {
            return 3;
        }
        return wordparam->weather < 6 ? 1 : 4;
    case 10:
        if ( wordparam->weather < 4 )
        {
            return 3;
        }
        return wordparam->weather < 6 ? 5 : 4;
    }
    return 2;
}

/*
================
WORLD_MAN::GetFood
================
*/
int WORLD_MAN::GetFood()
{
    switch ( flag )
    {
    case 1:
        switch ( fieldtype )
        {
        case 0:
            return 23;
        case 1:
            return 24;
        case 2:
            return 25;
        case 3:
            return 26;
        case 5:
            return 27;
        case 6:
            return 28;
        case 7:
            return 29;
        case 8:
            return 30;
        case 9:
            return 31;
        case 10:
            return 32;
        case 4:
            return 33;
        }
        break;
    case 2:
        switch ( dungeonType[game->dungeon] )
        {
        case 0:
        case 4:
            return 34;
        case 1:
        case 5:
            return 35;
        case 2:
        case 6:
            return 36;
        case 3:
        case 7:
            return 37;
        case 8:
        case 9:
            return 33;
        }
        break;
    }
    return 23;
}

/*
================
WORLD_MAN::SetTransMode
================
*/
void WORLD_MAN::SetTransMode( int m )
{
    transMode = m;
}

/*
================
WORLD_MAN::GetTransMode
================
*/
int WORLD_MAN::GetTransMode()
{
    return transMode;
}

/*
================
WORLD_MAN::SetTransCenter
================
*/
void WORLD_MAN::SetTransCenter( float *p )
{
    sceVu0CopyVector( transCenter, p );
}

/*
================
WORLD_MAN::GetTransCenter
================
*/
void WORLD_MAN::GetTransCenter( float *p )
{
    sceVu0CopyVector( p, transCenter );
}

/*
================
WORLD_MAN::SetTransDiff
================
*/
void WORLD_MAN::SetTransDiff( float *p )
{
    sceVu0CopyVector( transDiff, p );
}

/*
================
WORLD_MAN::SetMapAlpha
================
*/
void WORLD_MAN::SetMapAlpha( float a )
{
    mapAlpha = a;
}

/*
================
WORLD_MAN::GetMapAlpha
================
*/
float WORLD_MAN::GetMapAlpha()
{
    return mapAlpha;
}

/*
================
WORLD_MAN::SetABC
================
*/
void WORLD_MAN::SetABC()
{
    EVENTAREA_INFO *code;

    if ( eventAreaNumber > 12 )
    {
        code = ccGetEventAreaInfo( eventAreaNumber );
        if ( code )
        {
            A = GetWordParamID( code->wordA );
            B = GetWordParamID( code->wordB );
            C = GetWordParamID( code->wordC );
            SimGenerateCode( A, B, C );
        }
    }
}

/*
================
WORLD_MAN::SetEventData
================
*/
void WORLD_MAN::SetEventData()
{
    EDITDUNGEON *now;
    ROOMDATA *roomdata;
    float dmy[4];
    float dirc;
    int i;

    now = GetEditDungeonPtr( eventAreaNumber );
    if ( now != 0 && game->area == 2 )
    {
        if ( now != 0 )
        {
            roomdata = now->roomname;
            for ( i = 0; i < now->roomnum; i++ )
            {
                if ( roomdata[i].eventFlag )
                {
                    eventMng->SetEventPoint( roomdata[i].floor,
                                             roomdata[i].index,
                                             roomdata[i].eventFlag );
                }
            }
            for ( i = 0; i < now->gimnum; i++ )
            {
                switch ( now->gimname[i].type )
                {
                case 2:
                    dmy[0] = now->gimname[i].x;
                    dmy[1] = now->gimname[i].y;
                    dmy[2] = 0.0f;
                    switch ( now->gimname[i].direc )
                    {
                    case 0:
                        dirc = 0.0f;
                        break;
                    case 1:
                        dirc = 3.1415927f;
                        break;
                    case 2:
                        dirc = 1.5707964f;
                        break;
                    case 3:
                        dirc = -1.5707964f;
                        break;
                    }
                    eventMng->SetEventPos( now->gimname[i].floor,
                                           now->gimname[i].index,
                                           now->gimname[i].kind, dirc, dmy );
                    break;
                case 3:
                    if ( now->gimname[i].kind >= 7
                         && now->gimname[i].kind < 27 )
                    {
                        dmy[0] = now->gimname[i].x;
                        dmy[1] = now->gimname[i].y;
                        dmy[2] = 0.0f;
                        sceVu0CopyVector( warpPoint[now->gimname[i].kind - 7].pos,
                                          dmy );
                        warpPoint[now->gimname[i].kind - 7].block =
                            now->gimname[i].index;
                    }
                    break;
                }
            }
        }
    }
}

/*
================
WORLD_MAN::ShowMap
================
*/
int WORLD_MAN::ShowMap()
{
    EVENTAREA_INFO *info;

    switch ( flag )
    {
    case 1:
        if ( eventAreaNumber != 0 )
        {
            info = SearchEventAreaInfo( eventAreaNumber );
            if ( info->model == 1 )
            {
                return 1;
            }
        }
        world->ShowMap();
        return 1;
    case 2:
        return dungeon[game->dungeon]->ShowMap();
    }
    return 1;
}

/*
================
WORLD_MAN::ChangeMapMode
================
*/
void WORLD_MAN::ChangeMapMode()
{
    switch ( flag )
    {
    case 0:
        townMapMode++;
        if ( townMapMode == 2 )
        {
            townMapMode = 0;
        }
        break;
    case 1:
        fieldMapMode++;
        if ( fieldMapMode == 3 )
        {
            fieldMapMode = 0;
        }
        break;
    case 2:
        dungeonMapMode++;
        if ( dungeonMapMode == 2 )
        {
            dungeonMapMode = 0;
        }
        break;
    }
}

/*
================
WORLD_MAN::SetPrevRoom
================
*/
void WORLD_MAN::SetPrevRoom( float *pos )
{
    prevBlock = game->block;
    prevFloor = game->floor;
    sceVu0CopyVector( prevPos, pos );
}

/*
================
WORLD_MAN::GoPrevRoom
================
*/
void WORLD_MAN::GoPrevRoom()
{
    prevFlag = 1;
    eventAreaNumber = ccCheckEventAreaNum( A, B, C );
    sceVu0CopyVector( position, prevPos );
    game->ChangeScene( 2, game->GetTown(), game->GetField(),
                       game->GetDungeon(), prevFloor, prevBlock );
}

/*
================
WORLD_MAN::SetDungeonMarkerPoint
================
*/
void WORLD_MAN::SetDungeonMarkerPoint( float *in0, float *in1 )
{
    sceVu0CopyVector( inPoint[0], in0 );
    sceVu0CopyVector( inPoint[1], in1 );
}

/*
================
WORLD_MAN::GetDungeonMarkerPoint
================
*/
void WORLD_MAN::GetDungeonMarkerPoint( float *in0, float *in1 )
{
    sceVu0CopyVector( in0, inPoint[0] );
    sceVu0CopyVector( in1, inPoint[1] );
}

/*
================
WORLD_MAN::SetLastStage
================
*/
void WORLD_MAN::SetLastStage()
{
    switch ( flag )
    {
    case 1:
        if ( eventAreaNumber < 9 )
        {
            ( (EVENTAREAB0 *)eventmap )->NextStage();
        }
        break;
    }
}

/*
================
ccGetEventAreaInfo
================
*/
EVENTAREA_INFO *ccGetEventAreaInfo( int num )
{
    int i;
    EVENTAREA_INFO *ret;

    ret = 0;
    for ( i = 0; i < eventAreaInfoNum; i++ )
    {
        if ( num == eventAreaInfo[i].code )
        {
            ret = &eventAreaInfo[i];
            break;
        }
    }
    return ret;
}

/*
================
ccCheckEventAreaNum
================
*/
int ccCheckEventAreaNum( int A, int B, int C )
{
    WORDPARAM *wA;
    WORDPARAM *wB;
    WORDPARAM *wC;
    int ret;
    int i;

    wA = worldman->GetWordParamPtr( A );
    wB = worldman->GetWordParamPtr( B );
    wC = worldman->GetWordParamPtr( C );
    for ( i = 0; i < eventAreaInfoNum; i++ )
    {
        if ( eventAreaInfo[i].wordA
             && eventAreaInfo[i].server == game->GetServer()
             && strcmp( eventAreaInfo[i].wordA, wA->word ) == 0
             && strcmp( eventAreaInfo[i].wordB, wB->word ) == 0
             && strcmp( eventAreaInfo[i].wordC, wC->word ) == 0 )
        {
            ret = eventAreaInfo[i].code;
            return ret;
        }
    }
    return 0;
}

/*
================
ccThFieldDispDelete
================
*/
void ccThFieldDispDelete( void * )
{
    worldman->Quit();
}

/*
================
ccThFieldDisp
================
*/
void ccThFieldDisp( void *data )
{
    ccTscb *tsm = (ccTscb *)data;

    tsm->name = "WORLD";
    tsm->func = ccThFieldDispDelete;
    tsm->tmng = 0;
    tsm->Breath( 1 );
    while ( 1 )
    {
        tsm->Breath( 1 );
        switch ( worldman->flag )
        {
        case 0:
            worldman->roottown->Draw();
            break;
        case 1:
            if ( game->field == 0 )
            {
                worldman->world->Draw();
            }
            else if ( worldman->eventAreaFlag == 1 )
            {
                worldman->eventmap->Draw();
            }
            else
            {
                worldman->world->Draw();
            }
            break;
        case 2:
            worldman->dungeon[game->dungeon]->Draw();
            break;
        }
    }
}

/*
================
fieldSel
================
*/
void fieldSel()
{
}

/*
================
dungeonSel
================
*/
void dungeonSel()
{
}

// __sinit_world_man.cpp: the compiler's static initializer for this unit's globals


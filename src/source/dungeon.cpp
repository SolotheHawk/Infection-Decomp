// dungeon.cpp -- TODO: one-line purpose

#include "source/dungeon.h"
#include "source/evmng.h"
#include "source/entctrl.h"
#include "source/calc.h"
#include "source/menu.h"
#include "source/ccnavi.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "system/libhit.h"
#include "source/fractal.h"
#include "source/snow.h"
#include "system/sysdrawenv.h"
#include "system/sysview.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/system.h"
#include "source/world_man.h"
#include <math.h>
#include <string.h>
#include "source/sdmng.h"
#include "source/effect.h"
#include "source/water.h"
#include "source/camera.h"
#include "source/mcard.h"
#include "system/libccs2.h"
#include "system/syshelper.h"

/*
================
DUNGEON::GetBanRoom
================
*/
void DUNGEON::GetBanRoom( BLOCKOBJECT_INFO *info )
{
    int i;

    if ( !edit )
    {
        info->lvl = -1;
        return;
    }
    for ( i = 0; i < edit->roomnum; i++ )
    {
        info->lvl = edit->roomname[i].floor;
        info->roomNum = edit->roomname[i].index;
        if ( saveData->CheckAreaBan( game->GetField(), game->GetDungeon(), info->lvl, info->roomNum ) )
        {
            if ( edit->roomname[i].next0 != 20 )
            {
                info->prevRoom = edit->roomname[i].next0;
            }
            if ( edit->roomname[i].next1 != 20 )
            {
                info->prevRoom = edit->roomname[i].next1;
            }
            if ( edit->roomname[i].next2 != 20 )
            {
                info->prevRoom = edit->roomname[i].next2;
            }
            if ( edit->roomname[i].next3 != 20 )
            {
                info->prevRoom = edit->roomname[i].next3;
            }
            return;
        }
    }
    info->lvl = -1;
}

/*
================
CheckBossEffect
================
*/
static int CheckBossEffect()
{
    switch ( game->field )
    {
    case 17:
        if ( saveData->eventFlag[14] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 19:
        if ( saveData->eventFlag[18] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 18:
        if ( saveData->eventFlag[17] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 21:
        if ( saveData->eventFlag[21] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 22:
        if ( saveData->eventFlag[24] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 44:
        if ( saveData->eventFlag[104] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 45:
        if ( saveData->eventFlag[105] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 50:
        if ( saveData->eventFlag[113] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 72:
        if ( saveData->eventFlag[206] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 74:
        if ( saveData->eventFlag[209] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 75:
        if ( saveData->eventFlag[213] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 76:
        if ( saveData->eventFlag[214] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 100:
        if ( saveData->eventFlag[302] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 103:
    case 104:
    case 105:
    case 106:
        if ( saveData->eventFlag[311] & ( (long)1 << 62 ) )
        {
            return 0;
        }
        break;
    case 23:
    case 25:
    case 48:
    case 71:
    case 77:
    case 101:
        return 0;
    default:
        return 1;
    }
    return 1;
}

/*
================
GetEditDungeonPtr
================
*/
EDITDUNGEON *GetEditDungeonPtr( int val )
{
    int i;

    if ( val )
    {
        for ( i = 0; i < sizeof( EditDungeon ) / sizeof( EditDungeon[0] ); i++ )
        {
            if ( val == EditDungeon[i].evNumber )
            {
                return &EditDungeon[i];
            }
        }
    }
    return 0;
}

/*
================
ChooseRoomSize
================
*/
static int ChooseRoomSize()
{
    unsigned int s = fieldrand( 100 );
    int exit = 1;

    if ( volumeNum == 1 && ( game->server == 0 || game->server == 1 ) )
    {
        if ( s < 20 )
        {
            exit = 0;
        }
        else if ( s < 50 )
        {
            exit = 2;
        }
    }
    else
    {
        if ( s < 20 )
        {
            exit = 0;
        }
        else if ( s < 40 )
        {
            exit = 2;
        }
    }
    return exit;
}

/*
================
FOOT::FOOT
================
*/
FOOT::FOOT( int level, MAP_INFO (*RealMap)[80][80] )
{
    const float blocksize = 750.0f;
    int s;
    int exit;
    int door;
    int roomsize;
    int i;
    int j;

    x = y = 40;
    roomNumber = 0;
    live = 1;
    direc = 0;
    oldDirec = 0;
    s = fieldrand( 1000 );
    size = ChooseRoomSize();
    if ( volumeNum != 1 && game->server >= 2 && size == 2 )
    {
        if ( fieldrand( 100 ) > 30 )
        {
            size = 1;
        }
    }
    switch ( size )
    {
    case 0:
        door = 1;
        roomsize = 4;
        break;
    case 1:
        door = 3;
        roomsize = 8;
        break;
    case 2:
        door = 7;
        roomsize = 16;
        break;
    }
    x -= roomsize / 2;
    y -= roomsize / 2;
    pos[0] = blocksize * ( x + roomsize / 2 );
    pos[1] = blocksize * ( y + roomsize / 2 );
    exitNum = 1;
    for ( i = 0; i < 4; i++ )
    {
        exitSize[i] = 128;
    }
    if ( !( direc & 2 ) )
    {
        direc = 2;
        exit = ChooseRoomSize();
        exitSize[1] = exit;
    }
    for ( j = y; j < y + roomsize; j++ )
    {
        for ( i = x; i < x + roomsize; i++ )
        {
            RealMap[level][i][j].here = 0;
        }
    }
    if ( direc & 1 )
    {
        RealMap[level][x + door][y].d = 1;
        RealMap[level][x + door + 1][y].d = 1;
    }
    if ( direc & 2 )
    {
        RealMap[level][x + door][y + roomsize - 1].d = 2;
        RealMap[level][x + door + 1][y + roomsize - 1].d = 2;
    }
    if ( direc & 4 )
    {
        RealMap[level][x][y + door].d = 4;
        RealMap[level][x][y + door + 1].d = 4;
    }
    if ( direc & 8 )
    {
        RealMap[level][x + roomsize - 1][y + door].d = 8;
        RealMap[level][x + roomsize - 1][y + door + 1].d = 8;
    }
}

/*
================
FOOT::FOOT
================
*/
#ifdef NON_MATCHING // 005b6ce0 __ct__4FOOTFiiiiiUcPA80_A80_8MAP_INFO OPEN: 222 of 406 words, register/schedule: retail keeps i in s0, door in s1, roomsize in s2 and the map pointer in s3, ours differ; two extra nops in the exit switches
FOOT::FOOT( int level, int n, int xpos, int ypos, int s, unsigned char d, MAP_INFO (*RealMap)[80][80] )
{
    const float blocksize = 750.0f;
    int i;
    int door;
    int roomsize;
    int exit;
    int j;

    x = xpos;
    y = ypos;
    roomNumber = n;
    live = 1;
    direc = 0;
    oldDirec = d;
    size = s;
    switch ( s )
    {
    case 0:
        door = 1;
        roomsize = 4;
        break;
    case 1:
        door = 3;
        roomsize = 8;
        break;
    case 2:
        door = 7;
        roomsize = 16;
        break;
    }
    for ( j = y; j < y + roomsize; j++ )
    {
        for ( i = x; i < x + roomsize; i++ )
        {
            RealMap[level][i][j].here = n;
        }
    }
    pos[0] = blocksize * ( x + roomsize / 2 );
    pos[1] = blocksize * ( y + roomsize / 2 );
    while ( 1 )
    {
        exitNum = fieldrand( 4000 ) / 1000;
        if ( !exitNum )
        {
            exitNum = 1;
        }
        for ( i = 0; i < 4; i++ )
        {
            exitSize[i] = 128;
        }
        i = exitNum;
        while ( i != 0 )
        {
            switch ( fieldrand( 400 ) / 4 )
            {
            case 0:
                if ( !( direc & 1 ) )
                {
                    direc |= 1;
                    exit = ChooseRoomSize();
                    exitSize[0] = exit;
                    i--;
                }
                break;
            case 1:
                if ( !( direc & 2 ) )
                {
                    direc |= 2;
                    exit = ChooseRoomSize();
                    exitSize[1] = exit;
                    i--;
                }
                break;
            case 2:
                if ( !( direc & 4 ) )
                {
                    direc |= 4;
                    exit = ChooseRoomSize();
                    exitSize[2] = exit;
                    i--;
                }
                break;
            case 3:
                if ( !( direc & 8 ) )
                {
                    direc |= 8;
                    exit = ChooseRoomSize();
                    exitSize[3] = exit;
                    i--;
                }
                break;
            }
        }
        if ( direc & d )
        {
            switch ( d )
            {
            case 1:
                exitSize[0] = 128;
                break;
            case 2:
                exitSize[1] = 128;
                break;
            case 4:
                exitSize[2] = 128;
                break;
            case 8:
                exitSize[3] = 128;
                break;
            }
            direc -= d;
            exitNum--;
            if ( exitNum == 0 )
            {
                continue;
            }
        }
        break;
    }
    if ( level == worldman->dungeonLevelNum - 1 )
    {
        for ( i = 0; i < 4; i++ )
        {
            if ( exitSize[i] != 128 )
            {
                exitSize[i] = 1;
            }
        }
    }
    if ( oldDirec & 1 )
    {
        RealMap[level][x + door][y].d = 1;
        RealMap[level][x + door + 1][y].d = 1;
    }
    if ( oldDirec & 2 )
    {
        RealMap[level][x + door][y + roomsize - 1].d = 2;
        RealMap[level][x + door + 1][y + roomsize - 1].d = 2;
    }
    if ( oldDirec & 4 )
    {
        RealMap[level][x][y + door].d = 4;
        RealMap[level][x][y + door + 1].d = 4;
    }
    if ( oldDirec & 8 )
    {
        RealMap[level][x + roomsize - 1][y + door].d = 8;
        RealMap[level][x + roomsize - 1][y + door + 1].d = 8;
    }
}
#endif

/*
================
FOOT::Move
================
*/
int FOOT::Move( int level, int d, MAP_INFO (*RealMap)[80][80], int flag, int )
{
    int i;
    int j;
    int roomsize;
    int loopsize;
    int door;
    int ofs;

    if ( exitSize[d] == 128 )
    {
        return 0;
    }
    switch ( size )
    {
    case 0:
        door = 1;
        roomsize = 4;
        break;
    case 1:
        door = 3;
        roomsize = 8;
        break;
    case 2:
        door = 7;
        roomsize = 16;
        break;
    }
    switch ( exitSize[d] )
    {
    case 0:
        switch ( size )
        {
        case 0:
            ofs = 0;
            break;
        case 1:
            ofs = 2;
            break;
        case 2:
            ofs = 6;
            break;
        }
        loopsize = 4;
        break;
    case 1:
        switch ( size )
        {
        case 0:
            ofs = -2;
            break;
        case 1:
            ofs = 0;
            break;
        case 2:
            ofs = 4;
            break;
        }
        loopsize = 8;
        break;
    case 2:
        switch ( size )
        {
        case 0:
            ofs = -6;
            break;
        case 1:
            ofs = -4;
            break;
        case 2:
            ofs = 0;
            break;
        }
        loopsize = 16;
        break;
    }
    switch ( d )
    {
    case 0:
        nextX[d] = x + ofs;
        nextY[d] = y - loopsize;
        break;
    case 1:
        nextX[d] = x + ofs;
        nextY[d] = y + roomsize;
        break;
    case 2:
        nextX[d] = x - loopsize;
        nextY[d] = y + ofs;
        break;
    case 3:
        nextX[d] = x + roomsize;
        nextY[d] = y + ofs;
        break;
    }
    if ( nextX[d] >= 80 || nextX[d] < 0 )
    {
        return 0;
    }
    if ( nextY[d] >= 80 || nextY[d] < 0 )
    {
        return 0;
    }
    for ( j = nextY[d]; j < nextY[d] + loopsize; j++ )
    {
        for ( i = nextX[d]; i < nextX[d] + loopsize; i++ )
        {
            if ( i >= 80 || j >= 80 )
            {
                return 0;
            }
            if ( RealMap[level][i][j].here != 15 )
            {
                return 0;
            }
        }
    }
    if ( !flag )
    {
        return 1;
    }
    switch ( d )
    {
    case 0:
        RealMap[level][x + door][y].d = 1;
        RealMap[level][x + door + 1][y].d = 1;
        break;
    case 1:
        RealMap[level][x + door][y + roomsize - 1].d = 2;
        RealMap[level][x + door + 1][y + roomsize - 1].d = 2;
        break;
    case 2:
        RealMap[level][x][y + door].d = 4;
        RealMap[level][x][y + door + 1].d = 4;
        break;
    case 3:
        RealMap[level][x + roomsize - 1][y + door].d = 8;
        RealMap[level][x + roomsize - 1][y + door + 1].d = 8;
        break;
    }
    return 1;
}

/*
================
FOOT::CheckDirection
================
*/
unsigned char FOOT::CheckDirection( int level, MAP_INFO (*RealMap)[80][80] )
{
    int roomsize;
    int door;
    int d;

    d = 0;
    switch ( size )
    {
    case 0:
        roomsize = 4;
        door = 1;
        break;
    case 1:
        roomsize = 8;
        door = 3;
        break;
    case 2:
        roomsize = 16;
        door = 7;
        break;
    }
    if ( y - 1 > 0 )
    {
        if ( RealMap[level][x + door][y].d && RealMap[level][x + door][y - 1].d && RealMap[level][x + door + 1][y - 1].d )
        {
            RealMap[level][x + door][y].next = RealMap[level][x + door][y - 1].here;
            RealMap[level][x + door + 1][y].next = RealMap[level][x + door][y - 1].here;
            d |= 1;
        }
    }
    if ( y + roomsize < 80 )
    {
        if ( RealMap[level][x + door][y + roomsize - 1].d && RealMap[level][x + door][y + roomsize].d && RealMap[level][x + door + 1][y + roomsize].d )
        {
            RealMap[level][x + door][y + roomsize - 1].next = RealMap[level][x + door][y + roomsize].here;
            RealMap[level][x + door + 1][y + roomsize - 1].next = RealMap[level][x + door + 1][y + roomsize].here;
            d |= 2;
        }
    }
    if ( x - 1 > 0 )
    {
        if ( RealMap[level][x][y + door].d && RealMap[level][x - 1][y + door].d && RealMap[level][x - 1][y + door + 1].d )
        {
            RealMap[level][x][y + door].next = RealMap[level][x - 1][y + door].here;
            RealMap[level][x][y + door + 1].next = RealMap[level][x - 1][y + door + 1].here;
            d |= 4;
        }
    }
    if ( x + roomsize < 80 )
    {
        if ( RealMap[level][x + roomsize - 1][y + door].d && RealMap[level][x + roomsize][y + door].d && RealMap[level][x + roomsize][y + door + 1].d )
        {
            RealMap[level][x + roomsize - 1][y + door].next = RealMap[level][x + roomsize][y + door].here;
            RealMap[level][x + roomsize - 1][y + door + 1].next = RealMap[level][x + roomsize][y + door + 1].here;
            d |= 8;
        }
    }
    return d;
}

// invented name: the fog table of a clut and texture set, and the row in it for the dungeon's type
inline void DUNGEON::SetFogParam( float *normal, float *hacked )
{
    if ( type == 8 || type == 9 )
    {
        fogParam = dungeonFog_forest;
        fogIndex = worldman->GetBG();
    }
    else if ( type >= 4 )
    {
        fogParam = hacked;
        fogIndex = type - 4;
    }
    else
    {
        fogParam = normal;
        fogIndex = type;
    }
}

// invented name: the edited dungeon of an event area and dungeon code, or 0
static inline EDITDUNGEON *FindEditDungeon( int area, int code )
{
    int i;

    if ( worldman->GetFieldType() == 4 && !code )
    {
        return 0;
    }
    if ( area )
    {
        for ( i = 0; i < sizeof( EditDungeon ) / sizeof( EditDungeon[0] ); i++ )
        {
            if ( area == EditDungeon[i].evNumber && code == EditDungeon[i].index )
            {
                return &EditDungeon[i];
            }
        }
    }
    return 0;
}

/*
================
DUNGEON::DUNGEON
================
*/
#ifdef NON_MATCHING // 005b7c00 __ct__7DUNGEONFi OPEN: 47 of 2146 words, register/schedule: a0/a1 for a2/a3 around the fog tables (a config/helper-regs.tsv row for the unit removes it), float-constant load order at ccView::SetFrame, ccSys loaded after the mask
DUNGEON::DUNGEON( int c )
{
    int i;
    int j;
    int k;
    int r;
    int g;
    int b;
    ccTexChunk *texc;

    roomEnterFlag = 1;
    mapHideFlag = 0;
    gimIdx = 0;
    symFlag = 0;
    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    lakeFlag = 0;
    isEventArea = worldman->GetEventAreaNumber();
    if ( isEventArea && worldman->GetFieldType() == 4 && !c )
    {
        isEventArea = 0;
    }
    clutAnm = 0;
    tree = 0;
    float amb[4] = { 0.2f, 0.2f, 0.2f, 1.0f };
    level = 0;
    blockObject = 0;
    for ( i = 0; i < 3; i++ )
    {
        water[i] = 0;
    }
    for ( i = 0; i < 20; i++ )
    {
        leaf[i] = 0;
    }
    directLight = 0;
    for ( i = 0; i < 32; i++ )
    {
        roomlight[i] = 0;
    }
    gimPos = new GIMPOS[750];
    for ( i = 0; i < 750; i++ )
    {
        gimPos[i].type = -1;
    }
    type = worldman->GetDungeonType();
    if ( worldman->texType == 1 )
    {
        ccs = ccStream::GetCCSAdrs( DungeonName2[worldman->GetDungeonType() * 2 + 1] );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( DungeonName[worldman->GetDungeonType() * 2 + 1] );
    }
    for ( i = 0; i < 64; i++ )
    {
        clut0[i] = 0;
        clut1[i] = 0;
    }
    if ( type == 8 || type == 9 )
    {
        switch ( worldman->GetBG() )
        {
        case 1:
            SetClutList( "c1" );
            break;
        case 2:
            SetClutList( "c2" );
            break;
        case 3:
            SetClutList( "c3" );
            break;
        }
    }
    else
    {
        switch ( type )
        {
        case 0:
        case 1:
        case 2:
        case 3:
            if ( worldman->clutType == 3 )
            {
                SetClutList( "c1" );
            }
            if ( worldman->clutType == 4 )
            {
                SetClutList( "c2" );
            }
            break;
        }
    }
    ishack = worldman->hackFlag;
    for ( i = 0; i < 10; i++ )
    {
        object[i] = 0;
        anmobj[i] = 0;
        anmobj2[i] = 0;
    }
    code = c;
    center[0] = 0.0f;
    center[1] = 0.0f;
    kanji[0] = ccInitKanji( 16, 0 );
    kanji[0]->ctrl |= 0x10;
    SetSpriteLayer( kanji[0], fontLayer );
    fog = 0;
    fogParam = dungeonFog;
    fogIndex = 0;
    if ( worldman->clutType == 2 && worldman->texType == 0 )
    {
        SetFogParam( dungeonFog, dungeonFog_hacked );
    }
    if ( worldman->clutType == 3 && worldman->texType == 0 )
    {
        SetFogParam( dungeonFog_C1, dungeonFog_hacked_C1 );
    }
    if ( worldman->clutType == 4 && worldman->texType == 0 )
    {
        SetFogParam( dungeonFog_C2, dungeonFog_hacked_C2 );
    }
    if ( worldman->clutType == 2 && worldman->texType == 1 )
    {
        SetFogParam( dungeonFog_TEX, dungeonFog_hacked_TEX );
    }
    if ( worldman->clutType == 3 && worldman->texType == 1 )
    {
        SetFogParam( dungeonFog_TEX_C1, dungeonFog_hacked_TEX_C1 );
    }
    if ( worldman->clutType == 4 && worldman->texType == 1 )
    {
        SetFogParam( dungeonFog_TEX_C2, dungeonFog_hacked_TEX_C2 );
    }
    r = (int)fogParam[fogIndex * 9];
    g = (int)fogParam[fogIndex * 9 + 1];
    b = (int)fogParam[fogIndex * 9 + 2];
    amb[0] = fogParam[fogIndex * 9 + 6] / 255.0f;
    amb[1] = fogParam[fogIndex * 9 + 7] / 255.0f;
    amb[2] = fogParam[fogIndex * 9 + 8] / 255.0f;
    fog = r | ( ( b << 16 ) | ( g << 8 ) );
    cc3d->SetFog( fogParam[fogIndex * 9 + 3], fogParam[fogIndex * 9 + 4], 0.0f, fogParam[fogIndex * 9 + 5], fog );
    ccSetBGColor( ccSys, fog & 0x00ffffff );
    cc3d->SetAmbient( amb );
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->view->SetFrame( 340.0f, 28.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f );
    map1 = new ccMask( 50, 5 );
    SetSpriteLayer( map1, worldman->mapLayer );
    if ( worldman->texType == 1 )
    {
        map1->SetTex( DungeonName2[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1 );
    }
    else
    {
        map1->SetTex( DungeonName[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1 );
    }
    map = new ccMask( 2, 0 );
    SetSpriteLayer( map, worldman->mapLayer );
    if ( worldman->texType == 1 )
    {
        map->SetTex( DungeonName2[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1 );
    }
    else
    {
        map->SetTex( DungeonName[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1 );
    }
    map2 = new ccMask( 2, 0 );
    SetSpriteLayer( map2, worldman->mapLayer );
    if ( worldman->texType == 1 )
    {
        map2->SetTex( DungeonName2[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap02", 1 );
    }
    else
    {
        map2->SetTex( DungeonName[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap02", 1 );
    }
    map3 = new ccMask( 50, 5 );
    SetSpriteLayer( map3, worldman->mapLayer );
    map3->SetTex( "xallow0", "TEX_xallow0", 1 );
    for ( i = 0; i < 10; i++ )
    {
        UpRoom[i] = 15;
        DownRoom[i] = 15;
    }
    for ( i = 0; i < 10; i++ )
    {
        for ( j = 0; j < 15; j++ )
        {
            animIdx[i][j].info = 0;
            flag[i][j] = 0;
            room[i][j] = 0;
            minimap[i][j].flag = 0;
        }
    }
    for ( k = 0; k < 10; k++ )
    {
        for ( i = 0; i < 80; i++ )
        {
            for ( j = 0; j < 80; j++ )
            {
                realmap[k][i][j].d = 0;
                realmap[k][i][j].next = 15;
                realmap[k][i][j].here = 15;
            }
        }
    }
    for ( i = 0; i < 150; i++ )
    {
        roomdata[i].floor = 10;
    }
    edit = FindEditDungeon( worldman->eventAreaNumber, code );
    if ( edit )
    {
        for ( i = 0; i < edit->roomnum; i++ )
        {
            memcpy( &roomdata[i], &edit->roomname[i], sizeof( ROOMDATA ) );
        }
    }
    float color[4] = { 0.7f, 0.7f, 0.7f, 0.7f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    rot[0] = -0.8f;
    rot[1] = 0.0f;
    rot[2] = -0.6f;
    envLight[0] = new ccDistantLight;
    sceVu0CopyVector( envLight[0]->color, color );
    envLight[0]->SetMatrix_RotZYX( rot );
    ccAddLight( envLight[0] );
    worldman->SetLightDirection( envLight[0] );
    for ( k = 0; k < 10; k++ )
    {
        for ( j = 0; j < 200; j++ )
        {
            for ( i = 0; i < 200; i++ )
            {
                smallmap[k][i][j] = 0;
            }
        }
    }
    desc.flag = 80;
    desc.psm = 0;
    desc.tw = 7;
    desc.th = 7;
    desc.aref = 112;
    desc.mipmap = 0;
    desc.pos[0].x = 896;
    desc.pos[0].y = 0;
    texc = new ccTexChunk( &nullTexIndex, &nullClutIndex, &desc );
    texChunk = texc;
    for ( i = 0; i < 4; i++ )
    {
        door[i] = 0;
    }
    worldman->specialRoom = -1;
    BG[0] = 0;
    BG[1] = 0;
    BG[2] = 0;
    BG[3] = 0;
    BG[4] = 0;
    for ( i = 0; i < 5; i++ )
    {
        firefly[i] = 0;
    }
    if ( type == 8 )
    {
        effccs = ccStream::GetCCSAdrs( "field_eff" );
        switch ( worldman->GetBG() )
        {
        case 0:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l0_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m0_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_l0_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_m0_", 0 ) );
            break;
        case 1:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l1_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m1_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_l1_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_m1_", 0 ) );
            break;
        case 2:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l2_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m2_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_l2_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_m2_", 0 ) );
            break;
        case 3:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l3_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m3_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_l3_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_clo_m3_", 0 ) );
            break;
        }
        BG[0]->SetFogSw( 0 );
        BG[1]->SetFogSw( 0 );
        BG[2]->SetFogSw( 0 );
        BG[3]->SetFogSw( 0 );
    }
    if ( type == 9 )
    {
        effccs = ccStream::GetCCSAdrs( "field_eff" );
        switch ( worldman->GetBG() )
        {
        case 0:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l0_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m0_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_l0_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_m0_", 0 ) );
            BG[4] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_s0_", 0 ) );
            break;
        case 1:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l1_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m1_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_l1_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_m1_", 0 ) );
            BG[4] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_s1_", 0 ) );
            break;
        case 2:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l2_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m2_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_l2_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_m2_", 0 ) );
            BG[4] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_s2_", 0 ) );
            break;
        case 3:
            BG[0] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_l3_", 0 ) );
            BG[1] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_bac_m3_", 0 ) );
            BG[2] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_l3_", 0 ) );
            BG[3] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_m3_", 0 ) );
            BG[4] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( "CMP_o_ero_s3_", 0 ) );
            break;
        }
        BG[0]->SetFogSw( 0 );
        BG[1]->SetFogSw( 0 );
        BG[2]->SetFogSw( 0 );
        BG[3]->SetFogSw( 0 );
        BG[4]->SetFogSw( 0 );
    }
    for ( i = 0; i < 60; i++ )
    {
        fire[i] = 0;
    }
    if ( type == 9 )
    {
        objTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj", 0 );
    }
}
#endif

/*
================
DUNGEON::~DUNGEON
================
*/
DUNGEON::~DUNGEON()
{
    int i;
    int j;

    for ( i = 0; i < 60; i++ )
    {
        delete fire[i];
    }
    for ( i = 0; i < 20; i++ )
    {
        delete leaf[i];
    }
    delete tree;
    delete clutAnm;
    delete texChunk;
    delete kanji[0];
    for ( i = 0; i < 3; i++ )
    {
        delete water[i];
    }
    for ( i = 0; i < 5; i++ )
    {
        delete BG[i];
    }
    delete blockObject;
    blockObject = 0;
    for ( i = 0; i < 4; i++ )
    {
        delete door[i];
    }
    if ( directLight )
    {
        ccDelLight( directLight );
    }
    for ( i = 0; i < 10; i++ )
    {
        for ( j = 0; j < 15; j++ )
        {
            delete room[i][j];
        }
    }
    for ( i = 0; i < 5; i++ )
    {
        delete firefly[i];
    }
    ccDelLight( envLight[0] );
    delete envLight[0];
    delete[] gimPos;
    delete map;
    delete map1;
    delete map2;
    delete map3;
    delete worldman->mapLayer;
    for ( i = 0; i < 10; i++ )
    {
        delete object[i];
        delete anmobj[i];
        delete anmobj2[i];
    }
    for ( i = 0; i < 32; i++ )
    {
        delete roomlight[i];
    }
}

/*
================
DUNGEON::MakeRoom
================
*/
void DUNGEON::MakeRoom( int idx, FOOT *foot, ROOM_INFO *info, int num )
{
    int k;
    int r;
    int exit;
    unsigned char direc;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float circlePos[4];
    ccCoord *coord;
    ccSubstSearchResult result( 64 );
    ccSubstSearchResult result2( 64 );
    ccSubstSearchResult result3( 64 );
    ccSubstSearchResult result4( 64 );
    char *symroom[10] = { "ANM_sd1m0n90", "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd1m0n90",
        "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd4m0n80", "ANM_sd4m0n80" };
    char name[128];

    direc = foot->CheckDirection( level, realmap );
    if ( idx == UpRoom[level] )
    {
        direc |= 0x10;
    }
    if ( idx == DownRoom[level] )
    {
        direc |= 0x20;
    }
    for ( k = 0; k < num; k++ )
    {
        if ( direc == info[k].exit )
        {
            r = fieldrand( info[k].num );
            room[level][idx] = new ccAnm;
            exit = 0;
            if ( direc & 1 )
            {
                exit++;
            }
            if ( direc & 2 )
            {
                exit++;
            }
            if ( direc & 4 )
            {
                exit++;
            }
            if ( direc & 8 )
            {
                exit++;
            }
            if ( !( direc & 0x10 ) && !( direc & 0x20 ) )
            {
                if ( type != 8 && type != 9 )
                {
                    if ( exit == 1 && foot->size == 1 && level == worldman->dungeonLevelNum - 1 && !symFlag )
                    {
                        room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( symroom[type] ), 0 );
                        symFlag = 1;
                        symFloor = level;
                        symBlock = idx;
                    }
                    else
                    {
                        room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( info[k].roomobj[r] ), 0 );
                    }
                }
                else
                {
                    if ( exit == 1 && foot->size == 1 && !lakeFlag )
                    {
                        room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( symroom[type] ), 0 );
                        lakeFlag = 1;
                        symFloor = level;
                        symBlock = idx;
                    }
                    else
                    {
                        room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( info[k].roomobj[r] ), 0 );
                    }
                }
            }
            else
            {
                room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( info[k].roomobj[r] ), 0 );
            }
            room[level][idx]->Animate();
            animIdx[level][idx].k = k;
            animIdx[level][idx].r = r;
            animIdx[level][idx].size = foot->size;
            animIdx[level][idx].info = info;
            rotate[level][idx] = info[k].r;
            pos[level][idx][0] = foot->pos[0];
            pos[level][idx][1] = foot->pos[1];
            rot[2] = rotate[level][idx];
            p[0] = pos[level][idx][0];
            p[1] = pos[level][idx][1];
            room[level][idx]->SetMatrix_PosRotZYX( p, rot );
            minimap[level][idx].size = foot->size;
            minimap[level][idx].direc = 128;
            if ( direc & 0x20 )
            {
                minimap[level][idx].direc = 4;
            }
            else if ( direc & 0x10 )
            {
                minimap[level][idx].direc = 3;
            }
            else if ( exit == 2 && ( direc & 1 ) && ( direc & 2 ) )
            {
                minimap[level][idx].direc = 5;
            }
            else if ( exit == 2 && ( direc & 4 ) && ( direc & 8 ) )
            {
                minimap[level][idx].direc = 5;
            }
            else if ( exit == 2 )
            {
                minimap[level][idx].direc = 6;
            }
            else if ( exit == 3 )
            {
                minimap[level][idx].direc = 0;
            }
            else if ( exit == 4 )
            {
                minimap[level][idx].direc = 1;
            }
            else if ( exit == 1 )
            {
                if ( minimap[level][idx].direc == 128 )
                {
                    minimap[level][idx].direc = 2;
                }
            }
            if ( direc & 0x10 )
            {
                if ( type != 8 && type != 9 )
                {
                    strcpy( name, "OBJ_0ppp" );
                    coord = (ccCoord *)room[level][idx]->GetSubstAdrsF( name, 0 );
                    coord->SetLWMatrix();
                    coord->GetWorldPos( circlePos );
                    sceVu0CopyVector( startpos[0][level], circlePos );
                    if ( rotate[level][idx] == 0.0f )
                    {
                        startpos[0][level][3] = 3.1415927f;
                    }
                    if ( rotate[level][idx] == 3.1415927f )
                    {
                        startpos[0][level][3] = 0.0f;
                    }
                    if ( rotate[level][idx] == 1.5707964f )
                    {
                        startpos[0][level][3] = -1.5707964f;
                    }
                    if ( rotate[level][idx] == -1.5707964f )
                    {
                        startpos[0][level][3] = 1.5707964f;
                    }
                }
                else
                {
                    sceVu0CopyVector( startpos[0][0], p );
                    if ( worldman->GetFieldType() == 4 && !code && !level && !idx )
                    {
                        if ( rotate[level][idx] == 0.0f )
                        {
                            startpos[0][level][3] = 3.1415927f;
                        }
                        if ( rotate[level][idx] == 3.1415927f )
                        {
                            startpos[0][level][3] = 0.0f;
                        }
                        if ( rotate[level][idx] == 1.5707964f )
                        {
                            startpos[0][level][3] = -1.5707964f;
                        }
                        if ( rotate[level][idx] == -1.5707964f )
                        {
                            startpos[0][level][3] = 1.5707964f;
                        }
                    }
                }
            }
            if ( direc & 0x20 )
            {
                strcpy( name, "OBJ_0ppp" );
                coord = (ccCoord *)room[level][idx]->GetSubstAdrsF( name, 0 );
                coord->SetLWMatrix();
                coord->GetWorldPos( circlePos );
                sceVu0CopyVector( startpos[1][level], circlePos );
                if ( rotate[level][idx] == 0.0f )
                {
                    startpos[1][level][3] = 3.1415927f;
                }
                if ( rotate[level][idx] == 3.1415927f )
                {
                    startpos[1][level][3] = 0.0f;
                }
                if ( rotate[level][idx] == 1.5707964f )
                {
                    startpos[1][level][3] = -1.5707964f;
                }
                if ( rotate[level][idx] == -1.5707964f )
                {
                    startpos[1][level][3] = 1.5707964f;
                }
            }
            SetAllGim( idx );
            DeleteRoom( level, idx );
            return;
        }
    }
}

// invented name: fills the first free gimmick place
inline void DUNGEON::AddGimPos( float *p, float *dirc, int room, int kind )
{
    int i;

    for ( i = 0; i < 750; i++ )
    {
        if ( gimPos[i].type == -1 )
        {
            break;
        }
    }
    sceVu0CopyVector( gimPos[i].pos, p );
    sceVu0CopyVector( gimPos[i].dirc, dirc );
    gimPos[i].floor = level;
    gimPos[i].room = room;
    gimPos[i].type = kind;
}

// invented name: the heading of a matrix's x axis, as a rotation vector
static inline void GetMatrixDirc( float *dirc, float (*m)[4] )
{
    float mat[4][4];
    float v[4];
    float angle;

    sceVu0CopyMatrix( mat, m );
    v[0] = 1.0f;
    sceVu0ApplyMatrix( v, mat, v );
    angle = atan2f( v[1], v[0] );
    dirc[0] = 0.0f;
    dirc[1] = 0.0f;
    dirc[2] = angle;
    dirc[3] = 0.0f;
}

/*
================
DUNGEON::SetAllGim
================
*/
#ifdef NON_MATCHING // 005bb340 SetAllGim__7DUNGEONFi OPEN: 1489 of 1562 words, size/frame: ours holds idx*4, idx*16, &p[2] and &result.num in s4-s8 across the eight searches, retail recomputes them (frame 768, ours 848)
void DUNGEON::SetAllGim( int idx )
{
    int i;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float circlePos[4];
    float tmp[4];
    float tmp2[4];
    float dirc[4];
    float m[4][4];
    ccCoord *coord;
    ccSubstSearchResult result( 64 );
    ccSubstSearchResult result2( 64 );
    ccSubstSearchResult result3( 64 );
    ccSubstSearchResult result4( 64 );
    float ofs[4];

    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ppi*", &result );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        tmp[0] = 0.0f;
        tmp[1] = -150.0f;
        tmp[2] = 0.0f;
        tmp[3] = 1.0f;
        sceVu0ApplyMatrix( tmp, coord->lwMatrix, tmp );
        sceVu0SubVector( tmp2, tmp, circlePos );
        dirc[0] = 0.0f;
        dirc[1] = 0.0f;
        dirc[2] = atan2( tmp2[0], -1.0f * tmp2[1] );
        dirc[3] = 0.0f;
        if ( CheckEntryItemBox( level, idx ) == 1 )
        {
            AddGimPos( circlePos, dirc, idx, 0 );
        }
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result2.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ppm*", &result2 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result2.num; i++ )
    {
        coord = (ccCoord *)result2.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        tmp[0] = 0.0f;
        tmp[1] = -150.0f;
        tmp[2] = 0.0f;
        tmp[3] = 1.0f;
        sceVu0ApplyMatrix( tmp, coord->lwMatrix, tmp );
        sceVu0SubVector( tmp2, tmp, circlePos );
        dirc[0] = 0.0f;
        dirc[1] = 0.0f;
        dirc[2] = atan2f( tmp2[0], tmp2[1] );
        dirc[2] = atan2f( tmp[0], tmp[1] );
        dirc[3] = 0.0f;
        if ( CheckEntryCircle( level, idx ) == 1 )
        {
            AddGimPos( circlePos, dirc, idx, 1 );
        }
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result3.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ppg", &result3 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result3.num; i++ )
    {
        coord = (ccCoord *)result3.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        sceVu0CopyMatrix( m, coord->lwMatrix );
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        GetMatrixDirc( dirc, m );
        AddGimPos( circlePos, dirc, idx, 2 );
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result3.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_o_fountain_l0_", &result3 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result3.num; i++ )
    {
        coord = (ccCoord *)result3.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        sceVu0CopyMatrix( m, coord->lwMatrix );
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        GetMatrixDirc( dirc, m );
        AddGimPos( circlePos, dirc, idx, 2 );
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ps0*", &result4 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result4.num; i++ )
    {
        ofs[0] = 0.0f;
        ofs[1] = -400.0f;
        ofs[2] = 0.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord *)result4.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        sceVu0ApplyMatrix( ofs, coord->lwMatrix, ofs );
        sceVu0AddVector( circlePos, ofs, circlePos );
        sceVu0CopyMatrix( m, coord->lwMatrix );
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        GetMatrixDirc( dirc, m );
        if ( fieldrand( 100 ) > 30 )
        {
            AddGimPos( circlePos, dirc, idx, 3 );
        }
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ps1*", &result4 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result4.num; i++ )
    {
        ofs[0] = -200.0f;
        ofs[1] = -100.0f;
        ofs[2] = 150.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord *)result4.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        sceVu0ApplyMatrix( ofs, coord->lwMatrix, ofs );
        sceVu0AddVector( circlePos, ofs, circlePos );
        sceVu0CopyMatrix( m, coord->lwMatrix );
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        GetMatrixDirc( dirc, m );
        if ( fieldrand( 100 ) > 30 )
        {
            AddGimPos( circlePos, dirc, idx, 4 );
        }
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ps2*", &result4 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result4.num; i++ )
    {
        ofs[0] = 0.0f;
        ofs[1] = 0.0f;
        ofs[2] = 150.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord *)result4.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        sceVu0ApplyMatrix( ofs, coord->lwMatrix, ofs );
        sceVu0AddVector( circlePos, ofs, circlePos );
        sceVu0CopyMatrix( m, coord->lwMatrix );
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        GetMatrixDirc( dirc, m );
        if ( fieldrand( 100 ) > 30 )
        {
            AddGimPos( circlePos, dirc, idx, 5 );
        }
    }
    rot[0] = rot[1] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs( "OBJ_0ps3*", &result4 );
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result4.num; i++ )
    {
        ofs[0] = 0.0f;
        ofs[1] = -150.0f;
        ofs[2] = 0.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord *)result4.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( circlePos );
        sceVu0ApplyMatrix( ofs, coord->lwMatrix, ofs );
        sceVu0AddVector( circlePos, ofs, circlePos );
        sceVu0CopyMatrix( m, coord->lwMatrix );
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        GetMatrixDirc( dirc, m );
        if ( fieldrand( 100 ) > 30 )
        {
            AddGimPos( circlePos, dirc, idx, 6 );
        }
    }
}
#endif

// invented name: the type of an edited dungeon's large room (type 16 and up) at a floor and room number, or 0
static inline int GetBigRoomType( EDITDUNGEON *edit, int floor, int index )
{
    int i;

    if ( !edit )
    {
        return 0;
    }
    for ( i = 0; i < edit->roomnum; i++ )
    {
        if ( edit->roomname[i].type >= 16 && floor == edit->roomname[i].floor && index == edit->roomname[i].index )
        {
            return edit->roomname[i].type;
        }
    }
    return 0;
}

/*
================
DUNGEON::MakeRoom
================
*/
#ifdef NON_MATCHING // 005bcbb0 MakeRoom__7DUNGEONFP8ROOMDATAP9ROOM_INFOi OPEN: 42 of 1307 words, register/schedule: retail keeps level in a3 across ccASSERT
void DUNGEON::MakeRoom( ROOMDATA *roomdata, ROOM_INFO *info, int num )
{
    int k;
    int r;
    int exit;
    int idx;
    int roomsize;
    int ret;
    unsigned char direc;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float circlePos[4];
    char name[128];
    const float blocksize = 750.0f;
    float org[2];
    ccSubstSearchResult result3( 64 );
    char *symroom[10] = { "ANM_sd1m0n90", "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd1m0n90",
        "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd4m0n80", "ANM_sd4m0n80" };
    ccCoord *coord;

    if ( roomdata->floor != level )
    {
        return;
    }
    idx = roomdata->index;
    ccASSERT( idx < 15 );
    if ( !GetBigRoomType( edit, level, idx ) )
    {
        switch ( roomdata->size )
        {
        case 0:
            roomsize = 4;
            break;
        case 1:
            roomsize = 8;
            break;
        case 2:
            roomsize = 16;
            break;
        }
    }
    else
    {
        roomsize = 16;
    }
    org[0] = blocksize * ( roomdata->x + roomsize / 2 );
    org[1] = blocksize * ( roomdata->y + roomsize / 2 );
    direc = roomdata->dirc;
    for ( k = 0; k < num; k++ )
    {
        if ( direc == info[k].exit )
        {
            r = roomdata->type;
            if ( r >= 6 )
            {
                r = 0;
            }
            room[level][idx] = new ccAnm;
            if ( roomdata->type >= 12 )
            {
                switch ( roomdata->type )
                {
                case 12:
                case 13:
                    r = 0;
                    room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( info[k].roomobj[r] ), 0 );
                    break;
                case 14:
                    room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( symroom[type] ), 0 );
                    symFlag = 1;
                    symFloor = level;
                    symBlock = idx;
                    break;
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 34:
                    pos[level][idx][0] = org[0];
                    pos[level][idx][1] = org[1];
                    DeleteRoom( level, idx );
                    return;
                case 25:
                    if ( worldman->eventAreaNumber == 23 )
                    {
                        spccs = ccStream::GetCCSAdrs( "se1_3" );
                        room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se1_3_1a" ), 0 );
                    }
                    else if ( worldman->eventAreaNumber == 25 )
                    {
                        spccs = ccStream::GetCCSAdrs( "se1_4" );
                        room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se1_4_1a" ), 0 );
                    }
                    break;
                case 28:
                    spccs = ccStream::GetCCSAdrs( "se1_4" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se1_4_1a" ), 0 );
                    break;
                case 26:
                    spccs = ccStream::GetCCSAdrs( "se1_7_2" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se1_7sh2a" ), 0 );
                    break;
                case 35:
                    spccs = ccStream::GetCCSAdrs( "se3_5_2" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se3_5_2a" ), 0 );
                    break;
                case 29:
                    spccs = ccStream::GetCCSAdrs( "se2_2" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se2_2_1a" ), 0 );
                    break;
                case 30:
                    spccs = ccStream::GetCCSAdrs( "se3_1" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se3_1_1a" ), 0 );
                    break;
                case 31:
                    spccs = ccStream::GetCCSAdrs( "se3_3" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se3_3_1a" ), 0 );
                    break;
                case 32:
                    spccs = ccStream::GetCCSAdrs( "se4_2" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se4_2_1a" ), 0 );
                    break;
                case 33:
                    spccs = ccStream::GetCCSAdrs( "se4_6" );
                    room[level][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunk( "ANM_se4_6_1a" ), 0 );
                    break;
                default:
                    r = 0;
                    break;
                }
            }
            else
            {
                room[level][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunk( info[k].roomobj[r] ), 0 );
            }
            room[level][idx]->Animate();
            animIdx[level][idx].k = k;
            animIdx[level][idx].r = r;
            animIdx[level][idx].size = roomdata->size;
            animIdx[level][idx].info = info;
            rotate[level][idx] = info[k].r;
            pos[level][idx][0] = org[0];
            pos[level][idx][1] = org[1];
            rot[2] = rotate[level][idx];
            p[0] = pos[level][idx][0];
            p[1] = pos[level][idx][1];
            room[level][idx]->SetMatrix_PosRotZYX( p, rot );
            exit = 0;
            if ( direc & 1 )
            {
                exit++;
            }
            if ( direc & 2 )
            {
                exit++;
            }
            if ( direc & 4 )
            {
                exit++;
            }
            if ( direc & 8 )
            {
                exit++;
            }
            minimap[level][idx].size = roomdata->size;
            minimap[level][idx].direc = 128;
            if ( direc & 0x20 )
            {
                minimap[level][idx].direc = 4;
            }
            else if ( direc & 0x10 )
            {
                minimap[level][idx].direc = 3;
            }
            else if ( exit == 2 && ( direc & 1 ) && ( direc & 2 ) )
            {
                minimap[level][idx].direc = 5;
            }
            else if ( exit == 2 && ( direc & 4 ) && ( direc & 8 ) )
            {
                minimap[level][idx].direc = 5;
            }
            else if ( exit == 2 )
            {
                minimap[level][idx].direc = 6;
            }
            else if ( exit == 3 )
            {
                minimap[level][idx].direc = 0;
            }
            else if ( exit == 4 )
            {
                minimap[level][idx].direc = 1;
            }
            else if ( exit == 1 )
            {
                if ( minimap[level][idx].direc == 128 )
                {
                    minimap[level][idx].direc = 2;
                }
            }
            minimap[level][idx].flag = 0;
            if ( direc & 0x10 )
            {
                if ( type != 8 && type != 9 )
                {
                    strcpy( name, "OBJ_0ppp" );
                    coord = (ccCoord *)room[level][idx]->GetSubstAdrsF( name, 0 );
                    coord->SetLWMatrix();
                    coord->GetWorldPos( circlePos );
                    sceVu0CopyVector( startpos[0][level], circlePos );
                    if ( rotate[level][idx] == 0.0f )
                    {
                        startpos[0][level][3] = 3.1415927f;
                    }
                    if ( rotate[level][idx] == 3.1415927f )
                    {
                        startpos[0][level][3] = 0.0f;
                    }
                    if ( rotate[level][idx] == 1.5707964f )
                    {
                        startpos[0][level][3] = -1.5707964f;
                    }
                    if ( rotate[level][idx] == -1.5707964f )
                    {
                        startpos[0][level][3] = 1.5707964f;
                    }
                }
            }
            if ( direc & 0x20 )
            {
                strcpy( name, "OBJ_0ppp" );
                coord = (ccCoord *)room[level][idx]->GetSubstAdrsF( name, 0 );
                coord->SetLWMatrix();
                coord->GetWorldPos( circlePos );
                sceVu0CopyVector( startpos[1][level], circlePos );
                if ( rotate[level][idx] == 0.0f )
                {
                    startpos[1][level][3] = 3.1415927f;
                }
                if ( rotate[level][idx] == 3.1415927f )
                {
                    startpos[1][level][3] = 0.0f;
                }
                if ( rotate[level][idx] == 1.5707964f )
                {
                    startpos[1][level][3] = -1.5707964f;
                }
                if ( rotate[level][idx] == -1.5707964f )
                {
                    startpos[1][level][3] = 1.5707964f;
                }
            }
            SetAllGim( idx );
            DeleteRoom( level, idx );
            return;
        }
    }
}
#endif

/*
================
DUNGEON::MakeRealMap
================
*/
#ifdef NON_MATCHING // 005be020 MakeRealMap__7DUNGEONFv OPEN: 73 of 459 words, register/schedule: retail keeps roomsize in t0, door in a3 and the inner index in t2; ours differ
void DUNGEON::MakeRealMap()
{
    int i;
    int door;
    int roomsize;
    int j;
    int k;

    for ( i = 0; i < 150; i++ )
    {
        if ( roomdata[i].floor != level )
        {
            continue;
        }
        switch ( roomdata[i].size )
        {
        case 0:
            door = 1;
            roomsize = 4;
            break;
        case 1:
            door = 3;
            roomsize = 8;
            break;
        case 2:
            door = 7;
            roomsize = 16;
            break;
        }
        for ( j = 0; j < roomsize; j++ )
        {
            for ( k = 0; k < roomsize; k++ )
            {
                realmap[level][j + roomdata[i].x][k + roomdata[i].y].here = roomdata[i].index;
            }
        }
        if ( roomdata[i].dirc & 1 )
        {
            realmap[level][roomdata[i].x + door][roomdata[i].y].d = 1;
            realmap[level][roomdata[i].x + door + 1][roomdata[i].y].d = 1;
            realmap[level][roomdata[i].x + door][roomdata[i].y].next = roomdata[i].next0;
            realmap[level][roomdata[i].x + door + 1][roomdata[i].y].next = roomdata[i].next0;
        }
        if ( roomdata[i].dirc & 2 )
        {
            realmap[level][roomdata[i].x + door][roomdata[i].y + roomsize - 1].d = 2;
            realmap[level][roomdata[i].x + door + 1][roomdata[i].y + roomsize - 1].d = 2;
            realmap[level][roomdata[i].x + door][roomdata[i].y + roomsize - 1].next = roomdata[i].next1;
            realmap[level][roomdata[i].x + door + 1][roomdata[i].y + roomsize - 1].next = roomdata[i].next1;
        }
        if ( roomdata[i].dirc & 4 )
        {
            realmap[level][roomdata[i].x][roomdata[i].y + door].d = 4;
            realmap[level][roomdata[i].x][roomdata[i].y + door + 1].d = 4;
            realmap[level][roomdata[i].x][roomdata[i].y + door].next = roomdata[i].next2;
            realmap[level][roomdata[i].x][roomdata[i].y + door + 1].next = roomdata[i].next2;
        }
        if ( roomdata[i].dirc & 8 )
        {
            realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door].d = 8;
            realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door + 1].d = 8;
            realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door].next = roomdata[i].next3;
            realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door + 1].next = roomdata[i].next3;
        }
    }
}
#endif

// invented name: an edit data's item word (the attribute above, the three-digit number below) as the four
// characters ccGetItemEditCode reads
static inline int MakeItemEditText( int item )
{
    int h;
    int t;
    int o;
    int attr;
    int num;

    attr = item >> 16;
    num = item - ( attr << 16 );
    h = num / 100 + '0';
    num %= 100;
    t = num / 10 + '0';
    o = num % 10 + '0';
    return ( attr << 24 ) | ( h << 16 ) | ( t << 8 ) | o;
}

// invented name: MakeItemEditText for an item box's flag (the attribute above, a byte-sized number below)
static inline int MakeBoxItemEditText( int item )
{
    int h;
    int t;
    int o;
    int attr;
    int num;

    attr = item >> 16;
    num = item & 0xff;
    h = ( num - num % 100 ) / 100 + '0';
    t = ( num - num % 10 ) / 10 + '0';
    o = ( item & 0xff ) % 10 + '0';
    return ( attr << 24 ) | ( h << 16 ) | ( t << 8 ) | o;
}

// invented name: takes the next place of one kind off the list: its index, or -1
inline int DUNGEON::GetGimPos( int kind )
{
    int i;

    for ( i = 0; i < 750; i++ )
    {
        if ( gimPos[i].type == kind )
        {
            gimPos[i].type = -1;
            return i;
        }
    }
    return -1;
}

// invented name: the edited dungeon's room at a floor and room number, or 0
static inline ROOMDATA *GetRoomData( EDITDUNGEON *edit, int floor, int index )
{
    int i;

    if ( !edit )
    {
        return 0;
    }
    for ( i = 0; i < edit->roomnum; i++ )
    {
        if ( floor == edit->roomname[i].floor && index == edit->roomname[i].index )
        {
            return &edit->roomname[i];
        }
    }
    return 0;
}

/*
================
DUNGEON::SetIDOL
================
*/
void DUNGEON::SetIDOL()
{
    ccEntryParam param;
    float rot;
    ROOMDATA *roomdata;
    int i;
    int id;

    while ( 1 )
    {
        i = GetGimPos( 2 );
        if ( i == -1 )
        {
            break;
        }
        ccEntryParamClear( &param );
        sceVu0CopyVector( param.pos, gimPos[i].pos );
        param.type = 1;
        if ( worldman->timeSym == 1 && type != 8 && type != 9 )
        {
            param.id = 44;
        }
        else if ( lakeFlag == 1 )
        {
            param.id = 20;
        }
        else
        {
            switch ( worldman->GetFieldAttrb() )
            {
            case 0:
                param.id = 42;
                break;
            case 1:
                param.id = 38;
                break;
            case 2:
                param.id = 39;
                break;
            case 3:
                param.id = 40;
                break;
            case 4:
                param.id = 41;
                break;
            case 5:
                param.id = 43;
                break;
            }
        }
        param.area = 2;
        param.floor = gimPos[i].floor;
        param.block = gimPos[i].room;
        param.land = 0;
        rot = rotate[param.floor][param.block];
        ccRotate( rot, 3.14f );
        param.dirc[2] = rot;
        param.entRoot = -1;
        param.areaNum = game->dungeon;
        if ( isEventArea )
        {
            param.entRoot = 0;
            param.param[0] = gimIdx;
            roomdata = GetRoomData( edit, gimPos[i].floor, gimPos[i].room );
            if ( roomdata->itemID )
            {
                id = roomdata->itemID;
                param.param[1] = ccGetItemEditCode( MakeItemEditText( id ) );
            }
            gimIdx++;
        }
        g_entCtrl->entryObject( &param );
    }
}

/*
================
DUNGEON::SetItemBox
================
*/
#ifdef NON_MATCHING // 005beb30 SetItemBox__7DUNGEONFv OPEN: 37 of 663 words, register/schedule: the constants 1 and 2 before the direction switch are colored a1/a0 in retail, v1/v0 ours, and the item-text digits follow
void DUNGEON::SetItemBox()
{
    int i;
    int idx;
    int cnt;
    ccEntryParam param;
    float dmy[4];
    int paramTbl[53] = { 6, 1, 0, 0, 17, 0, 19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
        6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6 };
    BLOCKOBJECT_INFO info;

    DeleteRoom( 0, 0 );
    paramTbl[5] = worldman->GetFood();
    while ( 1 )
    {
        i = GetGimPos( 0 );
        if ( i == -1 )
        {
            break;
        }
        ccEntryParamClear( &param );
        sceVu0CopyVector( param.pos, gimPos[i].pos );
        sceVu0CopyVector( param.dirc, gimPos[i].dirc );
        param.type = 1;
        cnt = fieldrand( 100 );
        param.id = 0;
        if ( cnt < 10 )
        {
            if ( type == 8 || type == 9 )
            {
                param.id = worldman->GetFood();
            }
            else
            {
                param.id = 22;
            }
        }
        else if ( cnt < 30 )
        {
            param.id = worldman->GetFood();
        }
        param.area = 2;
        param.floor = gimPos[i].floor;
        param.block = gimPos[i].room;
        param.entRoot = -1;
        param.areaNum = game->dungeon;
        SetRoom( gimPos[i].floor, gimPos[i].room );
        g_entCtrl->entryObject( &param );
        DeleteRoom( gimPos[i].floor, gimPos[i].room );
    }
    if ( isEventArea && edit )
    {
        for ( i = 0; i < edit->gimnum; i++ )
        {
            ccEntryParamClear( &param );
            dmy[0] = edit->gimname[i].x;
            dmy[1] = edit->gimname[i].y;
            dmy[2] = 0.0f;
            sceVu0CopyVector( param.pos, dmy );
            param.type = 1;
            param.area = 2;
            param.floor = edit->gimname[i].floor;
            param.block = edit->gimname[i].index;
            param.entRoot = 0;
            param.areaNum = game->dungeon;
            dmy[0] = dmy[1] = dmy[2] = dmy[3] = 0.0f;
            switch ( edit->gimname[i].direc )
            {
            case 0:
                dmy[2] = 0.0f;
                break;
            case 1:
                dmy[2] = 3.1415927f;
                break;
            case 2:
                dmy[2] = 1.5707964f;
                break;
            case 3:
                dmy[2] = -1.5707964f;
                break;
            }
            sceVu0CopyVector( param.dirc, dmy );
            switch ( GetBigRoomType( edit, param.floor, param.block ) )
            {
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 34:
                break;
            default:
                SetRoom( param.floor, param.block );
                break;
            }
            switch ( edit->gimname[i].type )
            {
            case 0:
                dmy[0] = edit->gimname[i].x;
                dmy[1] = edit->gimname[i].y;
                dmy[2] = 250.0f;
                sceVu0CopyVector( param.pos, dmy );
                param.id = 0;
                switch ( edit->gimname[i].kind )
                {
                case 0:
                    param.id = 0;
                    break;
                case 1:
                    param.id = 2;
                    break;
                case 2:
                    param.id = 4;
                    break;
                }
                idx = edit->gimname[i].flag;
                if ( idx )
                {
                    param.param[1] = ccGetItemEditCode( MakeBoxItemEditText( idx ) );
                }
                param.param[0] = gimIdx;
                gimIdx++;
                g_entCtrl->entryObject( &param );
                break;
            case 3:
                if ( edit->gimname[i].kind < 7 || edit->gimname[i].kind >= 27 )
                {
                    param.id = paramTbl[edit->gimname[i].kind];
                    if ( param.id == 19 )
                    {
                        GetBanRoom( &info );
                        if ( info.lvl == -1 )
                        {
                            GetNearDoorPosition( param.pos, param.pos, param.floor, param.block );
                            param.param[0] = gimIdx;
                            gimIdx++;
                            if ( CheckBossEffect() == 1 )
                            {
                                g_entCtrl->entryObject( &param );
                            }
                        }
                    }
                    else
                    {
                        if ( edit->gimname[i].kind >= 27 )
                        {
                            param.param[1] = ( edit->gimname[i].kind - 27 ) | 0xf0000;
                        }
                        if ( !edit->gimname[i].kind )
                        {
                            param.param[1] = 0;
                        }
                        param.param[0] = gimIdx;
                        gimIdx++;
                        g_entCtrl->entryObject( &param );
                    }
                }
                break;
            }
            switch ( GetBigRoomType( edit, param.floor, param.block ) )
            {
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 34:
                break;
            default:
                DeleteRoom( param.floor, param.block );
                break;
            }
        }
    }
    if ( !worldman->dungeonback )
    {
        SetRoom( 0, 0 );
    }
    else
    {
        DeleteRoom( 0, worldman->lastRoom );
        SetRoom( 0, worldman->lastRoom );
    }
    worldman->dungeonback = 0;
}
#endif

/*
================
DUNGEON::SetMagicCircle
================
*/
void DUNGEON::SetMagicCircle()
{
    ccEntryParam param;
    float dmy[4];
    int i;

    while ( 1 )
    {
        i = GetGimPos( 1 );
        if ( i == -1 )
        {
            break;
        }
        ccEntryParamClear( &param );
        sceVu0CopyVector( param.pos, gimPos[i].pos );
        param.pos[2] = 0.0f;
        param.type = 1;
        param.id = 15;
        param.area = 2;
        param.floor = gimPos[i].floor;
        param.block = gimPos[i].room;
        param.entRoot = -1;
        param.areaNum = game->dungeon;
        g_entCtrl->entryObject( &param );
    }
    if ( isEventArea && edit )
    {
        for ( i = 0; i < edit->gimnum; i++ )
        {
            if ( edit->gimname[i].type == 1 )
            {
                ccEntryParamClear( &param );
                dmy[0] = edit->gimname[i].x;
                dmy[1] = edit->gimname[i].y;
                dmy[2] = 0.0f;
                sceVu0CopyVector( param.pos, dmy );
                param.type = 1;
                param.id = 15;
                param.area = 2;
                param.floor = edit->gimname[i].floor;
                param.block = edit->gimname[i].index;
                param.entRoot = -1;
                param.areaNum = game->dungeon;
                param.param[0] = gimIdx;
                gimIdx++;
                g_entCtrl->entryObject( &param );
            }
        }
    }
    if ( type == 8 || type == 9 )
    {
        while ( 1 )
        {
            i = GetGimPos( 3 );
            if ( i == -1 )
            {
                break;
            }
            ccEntryParamClear( &param );
            sceVu0CopyVector( param.pos, gimPos[i].pos );
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = game->dungeon;
            param.land = 0;
            g_entCtrl->entryObject( &param );
        }
        while ( 1 )
        {
            i = GetGimPos( 4 );
            if ( i == -1 )
            {
                break;
            }
            ccEntryParamClear( &param );
            sceVu0CopyVector( param.pos, gimPos[i].pos );
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = game->dungeon;
            param.land = 0;
            g_entCtrl->entryObject( &param );
        }
        while ( 1 )
        {
            i = GetGimPos( 5 );
            if ( i == -1 )
            {
                break;
            }
            ccEntryParamClear( &param );
            sceVu0CopyVector( param.pos, gimPos[i].pos );
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = game->dungeon;
            param.land = 0;
            g_entCtrl->entryObject( &param );
        }
        while ( 1 )
        {
            i = GetGimPos( 6 );
            if ( i == -1 )
            {
                break;
            }
            ccEntryParamClear( &param );
            sceVu0CopyVector( param.pos, gimPos[i].pos );
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = game->dungeon;
            param.land = 0;
            g_entCtrl->entryObject( &param );
        }
    }
}

/*
================
DUNGEON::EntryBreakObjectMain
================
*/
#ifdef NON_MATCHING // 005bfc40 EntryBreakObjectMain__7DUNGEONFPci OPEN: 3 of 177 words, register/schedule: retail forms room[level] + this in v0 before idx*4 in v1, ours the reverse
void DUNGEON::EntryBreakObjectMain( char *name, int gimID )
{
    float entryPos[4];
    int i;
    ccSubstSearchResult result( 64 );
    ccEntryParam param;
    int breakID[4];
    ccCoord *coord;
    int idx;

    idx = game->block;
    result.num = 0;
    switch ( type )
    {
    case 0:
    case 4:
        breakID[0] = 8;
        breakID[1] = 10;
        breakID[2] = 7;
        breakID[3] = 12;
        break;
    case 1:
    case 5:
        breakID[0] = 8;
        breakID[1] = 9;
        breakID[2] = 7;
        breakID[3] = 12;
        break;
    case 2:
    case 6:
        breakID[0] = 10;
        breakID[1] = 9;
        breakID[2] = 11;
        breakID[3] = 12;
        break;
    case 3:
    case 7:
        breakID[0] = 13;
        breakID[1] = 14;
        breakID[2] = 11;
        breakID[3] = 12;
        break;
    }
    room[level][idx]->GetSubstAdrs( name, &result );
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        coord->SetLWMatrix();
        coord->GetWorldPos( entryPos );
        ccEntryParamClear( &param );
        sceVu0CopyVector( param.pos, entryPos );
        param.type = 1;
        param.id = breakID[fieldrand( 4 )];
        if ( gimID )
        {
            param.id = gimID;
        }
        param.area = 2;
        param.floor = level;
        param.block = idx;
        param.entRoot = 2;
        param.areaNum = game->dungeon;
        param.land = 0;
        g_entCtrl->entryObject( &param );
    }
}
#endif

/*
================
DUNGEON::EntryBreakObject
================
*/
void DUNGEON::EntryBreakObject()
{
    int i;
    ROOMDATA *roomdata;
    int gimID[4];

    if ( type == 8 || type == 9 )
    {
        return;
    }
    if ( game->field == 14 )
    {
        return;
    }
    if ( edit )
    {
        roomdata = edit->roomname;
        for ( i = 0; i < edit->roomnum; i++ )
        {
            if ( roomdata[i].eventFlag && level == roomdata[i].floor && game->GetBlock() == roomdata[i].index )
            {
                return;
            }
        }
    }
    switch ( type )
    {
    case 0:
    case 4:
        gimID[0] = 8;
        gimID[1] = 10;
        gimID[2] = 7;
        gimID[3] = 12;
        break;
    case 1:
    case 5:
        gimID[0] = 8;
        gimID[1] = 9;
        gimID[2] = 7;
        gimID[3] = 12;
        break;
    case 2:
    case 6:
        gimID[0] = 10;
        gimID[1] = 9;
        gimID[2] = 11;
        gimID[3] = 12;
        break;
    case 3:
    case 7:
        gimID[0] = 13;
        gimID[1] = 14;
        gimID[2] = 11;
        gimID[3] = 12;
        break;
    }
    EntryBreakObjectMain( "OBJ_0pr2*", 0 );
    EntryBreakObjectMain( "OBJ_0pr4*", gimID[0] );
    EntryBreakObjectMain( "OBJ_0pr5*", gimID[1] );
    EntryBreakObjectMain( "OBJ_0pr6*", gimID[2] );
    EntryBreakObjectMain( "OBJ_0pr7*", gimID[3] );
}

/*
================
DUNGEON::MakeFloor
================
*/
#ifdef NON_MATCHING // 005c0110 MakeFloor__7DUNGEONFv OPEN: 28 of 1123 words, register/schedule, size differs: registers of the volumeNum/server test, and a nop retail has after the new FOOT store
void DUNGEON::MakeFloor()
{
    int i;
    int j;
    int k;
    int roomNum = 0;
    int result;
    int d;
    int flag = 1;
    FOOT *foot[15];
    int cnt;

    if ( isEventArea )
    {
        UpRoom[level] = 0;
        if ( level != 9 )
        {
            for ( i = 0; i < 150; i++ )
            {
                if ( roomdata[i].floor == level && ( roomdata[i].dirc & 0x20 ) )
                {
                    DownRoom[level] = roomdata[i].index;
                }
            }
        }
        k = edit->roomnum;
        for ( i = 0; i < k; i++ )
        {
            switch ( type )
            {
            case 0:
            case 4:
                if ( !roomdata[i].size )
                {
                    MakeRoom( &roomdata[i], sroom_infoE0, 23 );
                }
                if ( roomdata[i].size == 1 )
                {
                    MakeRoom( &roomdata[i], mroom_infoE0, 23 );
                }
                if ( roomdata[i].size == 2 )
                {
                    MakeRoom( &roomdata[i], lroom_infoE0, 23 );
                }
                break;
            case 1:
            case 5:
                if ( !roomdata[i].size )
                {
                    MakeRoom( &roomdata[i], sroom_infoE1, 23 );
                }
                if ( roomdata[i].size == 1 )
                {
                    MakeRoom( &roomdata[i], mroom_infoE1, 23 );
                }
                if ( roomdata[i].size == 2 )
                {
                    MakeRoom( &roomdata[i], lroom_infoE1, 23 );
                }
                break;
            case 2:
            case 6:
                if ( !roomdata[i].size )
                {
                    MakeRoom( &roomdata[i], sroom_infoE2, 23 );
                }
                if ( roomdata[i].size == 1 )
                {
                    MakeRoom( &roomdata[i], mroom_infoE2, 23 );
                }
                if ( roomdata[i].size == 2 )
                {
                    MakeRoom( &roomdata[i], lroom_infoE2, 23 );
                }
                break;
            case 3:
            case 7:
                if ( !roomdata[i].size )
                {
                    MakeRoom( &roomdata[i], sroom_infoE4, 23 );
                }
                if ( roomdata[i].size == 1 )
                {
                    MakeRoom( &roomdata[i], mroom_infoE4, 23 );
                }
                if ( roomdata[i].size == 2 )
                {
                    MakeRoom( &roomdata[i], lroom_infoE4, 23 );
                }
                break;
            }
        }
    }
    else
    {
        unsigned char direc[4] = { 1, 2, 4, 8 };
        unsigned char rDirec[4] = { 2, 1, 8, 4 };

    retry:
        for ( i = 0; i < 80; i++ )
        {
            for ( j = 0; j < 80; j++ )
            {
                realmap[level][i][j].d = 0;
                realmap[level][i][j].next = 15;
                realmap[level][i][j].here = 15;
            }
        }
        for ( i = 0; i < 15; i++ )
        {
            foot[i] = 0;
        }
        foot[roomNum] = new FOOT( level, realmap );
        ccASSERT( foot[roomNum] );
        cnt = 0;
        while ( 1 )
        {
            cnt++;
            if ( floorRoomNum * 2 < cnt )
            {
                for ( i = 0; i < 15; i++ )
                {
                    if ( foot[i] )
                    {
                        delete foot[i];
                    }
                }
                roomNum = 0;
                goto retry;
            }
            for ( i = 0; i < roomNum + 1; i++ )
            {
                if ( foot[i]->live == 1 )
                {
                    for ( j = 0; j < 4; j++ )
                    {
                        if ( foot[i]->exitSize[j] != 128 )
                        {
                            if ( !foot[i]->Move( level, j, realmap, 0, i ) )
                            {
                                foot[i]->exitSize[j] = 128;
                                foot[i]->direc -= direc[j];
                            }
                        }
                    }
                    for ( j = 0; j < 4; j++ )
                    {
                        if ( foot[i]->exitSize[j] != 128 )
                        {
                            if ( foot[i]->Move( level, j, realmap, 1, i ) == 1 )
                            {
                                foot[i]->live = 0;
                                roomNum++;
                                foot[roomNum] = new FOOT( level, roomNum, foot[i]->nextX[j], foot[i]->nextY[j],
                                    foot[i]->exitSize[j], rDirec[j], realmap );
                                if ( roomNum == floorRoomNum - 1 )
                                {
                                    goto made;
                                }
                            }
                        }
                    }
                }
            }
        }
    made:
        cnt = 0;
        for ( i = 0; i < floorRoomNum; i++ )
        {
            if ( foot[i]->exitNum == 1 )
            {
                cnt++;
            }
        }
        if ( cnt < 2 )
        {
            for ( i = 0; i < 15; i++ )
            {
                if ( foot[i] )
                {
                    delete foot[i];
                }
            }
            roomNum = 0;
            goto retry;
        }
        UpRoom[level] = 0;
        if ( level != worldman->dungeonLevelNum - 1 )
        {
            while ( flag )
            {
                for ( i = 0; i < floorRoomNum; i++ )
                {
                    d = foot[i]->CheckDirection( level, realmap );
                    if ( d == 1 || d == 2 || d == 4 || d == 8 )
                    {
                        if ( fieldrand( 100 ) > 90 )
                        {
                            if ( UpRoom[level] != i )
                            {
                                DownRoom[level] = i;
                                flag = 0;
                            }
                        }
                    }
                }
            }
        }
        for ( i = 0; i < floorRoomNum; i++ )
        {
            if ( !foot[i]->size )
            {
                switch ( type )
                {
                case 0:
                    MakeRoom( i, foot[i], sroom_infoA, 23 );
                    break;
                case 4:
                    MakeRoom( i, foot[i], sroom_infoE0, 23 );
                    break;
                case 1:
                    MakeRoom( i, foot[i], sroom_infoB, 23 );
                    break;
                case 5:
                    MakeRoom( i, foot[i], sroom_infoE1, 23 );
                    break;
                case 2:
                    MakeRoom( i, foot[i], sroom_infoC, 23 );
                    break;
                case 6:
                    MakeRoom( i, foot[i], sroom_infoE2, 23 );
                    break;
                case 3:
                    MakeRoom( i, foot[i], sroom_info4, 23 );
                    break;
                case 7:
                    MakeRoom( i, foot[i], sroom_infoE4, 23 );
                    break;
                case 8:
                    MakeRoom( i, foot[i], sroom_infoX, 23 );
                    break;
                case 9:
                    MakeRoom( i, foot[i], sroom_infoX, 23 );
                    break;
                }
            }
            if ( foot[i]->size == 1 )
            {
                switch ( type )
                {
                case 0:
                    MakeRoom( i, foot[i], mroom_infoA, 23 );
                    break;
                case 4:
                    MakeRoom( i, foot[i], mroom_infoE0, 23 );
                    break;
                case 1:
                    MakeRoom( i, foot[i], mroom_infoB, 23 );
                    break;
                case 5:
                    MakeRoom( i, foot[i], mroom_infoE1, 23 );
                    break;
                case 2:
                    MakeRoom( i, foot[i], mroom_infoC, 23 );
                    break;
                case 6:
                    MakeRoom( i, foot[i], mroom_infoE2, 23 );
                    break;
                case 3:
                    MakeRoom( i, foot[i], mroom_info4, 23 );
                    break;
                case 7:
                    MakeRoom( i, foot[i], mroom_infoE4, 23 );
                    break;
                case 8:
                    MakeRoom( i, foot[i], mroom_infoX, 23 );
                    break;
                case 9:
                    MakeRoom( i, foot[i], mroom_infoX, 23 );
                    break;
                }
            }
            if ( foot[i]->size == 2 )
            {
                if ( volumeNum == 1 && ( game->server == 0 || game->server == 1 ) )
                {
                    switch ( type )
                    {
                    case 0:
                        MakeRoom( i, foot[i], lroom_infoA, 23 );
                        break;
                    case 4:
                        MakeRoom( i, foot[i], lroom_infoE0, 23 );
                        break;
                    case 1:
                        MakeRoom( i, foot[i], lroom_infoB, 23 );
                        break;
                    case 5:
                        MakeRoom( i, foot[i], lroom_infoE1, 23 );
                        break;
                    case 2:
                        MakeRoom( i, foot[i], lroom_infoC, 23 );
                        break;
                    case 6:
                        MakeRoom( i, foot[i], lroom_infoE2, 23 );
                        break;
                    case 3:
                        MakeRoom( i, foot[i], lroom_info4, 23 );
                        break;
                    case 7:
                        MakeRoom( i, foot[i], lroom_infoE4, 23 );
                        break;
                    case 8:
                        MakeRoom( i, foot[i], lroom_infoX, 23 );
                        break;
                    case 9:
                        MakeRoom( i, foot[i], lroom_infoX, 23 );
                        break;
                    }
                }
                else
                {
                    switch ( type )
                    {
                    case 0:
                        MakeRoom( i, foot[i], lroom_infoA_2, 23 );
                        break;
                    case 4:
                        MakeRoom( i, foot[i], lroom_infoE0, 23 );
                        break;
                    case 1:
                        MakeRoom( i, foot[i], lroom_infoB_2, 23 );
                        break;
                    case 5:
                        MakeRoom( i, foot[i], lroom_infoE1, 23 );
                        break;
                    case 2:
                        MakeRoom( i, foot[i], lroom_infoC_2, 23 );
                        break;
                    case 6:
                        MakeRoom( i, foot[i], lroom_infoE2, 23 );
                        break;
                    case 3:
                        MakeRoom( i, foot[i], lroom_info4_2, 23 );
                        break;
                    case 7:
                        MakeRoom( i, foot[i], lroom_infoE4, 23 );
                        break;
                    case 8:
                        MakeRoom( i, foot[i], lroom_infoX, 23 );
                        break;
                    case 9:
                        MakeRoom( i, foot[i], lroom_infoX, 23 );
                        break;
                    }
                }
            }
        }
        for ( i = 0; i < 15; i++ )
        {
            if ( foot[i] )
            {
                delete foot[i];
            }
        }
    }
}
#endif

/*
================
DUNGEON::Generate
================
*/
void DUNGEON::Generate()
{
    int k = 10;

    if ( isEventArea )
    {
        for ( level = 0; level < k; level++ )
        {
            MakeRealMap();
        }
    }
    else
    {
        if ( worldman->A == 131 && type != 8 && type != 9 )
        {
            worldman->dungeonLevelNum = 4;
        }
        k = worldman->dungeonLevelNum;
    }
    if ( type == 8 || type == 9 )
    {
        k = 1;
    }
    for ( level = 0; level < k; level++ )
    {
        floorRoomNum = worldman->dungeonRoomNum + fieldrand( 5 );
        if ( floorRoomNum >= 15 )
        {
            floorRoomNum = 12;
        }
        MakeFloor();
    }
    level = 0;
    if ( worldman->prevFlag )
    {
        SetRoom( worldman->prevFloor, worldman->prevBlock );
        worldman->prevFlag = 0;
    }
    else
    {
        SetRoom( 0, 0 );
    }
}

/*
================
DUNGEON::SetClutList
================
*/
void DUNGEON::SetClutList( char *add )
{
    int i;
    int num;
    char *clutlist;
    char *clutlist0[52] = {
        "CLT_sd100c00", "CLT_sd100c01", "CLT_sd100c02", "CLT_sd100c03",
        "CLT_sd100f00", "CLT_sd100f01", "CLT_sd100f02", "CLT_sd100f03",
        "CLT_sd100f04", "CLT_sd100f05", "CLT_sd100f06", "CLT_sd100f07",
        "CLT_sd100f08", "CLT_sd100g00", "CLT_sd100g01", "CLT_sd100g02",
        "CLT_sd100g03", "CLT_sd100g04", "CLT_sd100g05", "CLT_sd100g06",
        "CLT_sd100g07", "CLT_sd100g08", "CLT_sd100o00", "CLT_sd100o01",
        "CLT_sd100o02", "CLT_sd100o03", "CLT_sd100o04", "CLT_sd100o05",
        "CLT_sd100o06", "CLT_sd100o07", "CLT_sd100o08", "CLT_sd100o09",
        "CLT_sd100o10", "CLT_sd100p00", "CLT_sd100p01", "CLT_sd100p02",
        "CLT_sd100p03", "CLT_sd100p04", "CLT_sd100p05", "CLT_sd100w00",
        "CLT_sd100w01", "CLT_sd100w02", "CLT_sd100w03", "CLT_sd100w04",
        "CLT_sd100w05", "CLT_sd100w06", "CLT_sd100w07", "CLT_sd100w08",
        "CLT_sd100w09", "CLT_sd100w10", "CLT_sd100w11", "CLT_sd100w14"
    };
    char *clutlist1[62] = {
        "CLT_sd200c00", "CLT_sd200c01", "CLT_sd200c02", "CLT_sd200c03",
        "CLT_sd200f00", "CLT_sd200f01", "CLT_sd200f02", "CLT_sd200f03",
        "CLT_sd200f04", "CLT_sd200f05", "CLT_sd200f06", "CLT_sd200f07",
        "CLT_sd200f08", "CLT_sd200g00", "CLT_sd200g01", "CLT_sd200g02",
        "CLT_sd200g03", "CLT_sd200g04", "CLT_sd200g05", "CLT_sd200g06",
        "CLT_sd200g07", "CLT_sd200g08", "CLT_sd200o00", "CLT_sd200o01",
        "CLT_sd200o02", "CLT_sd200o03", "CLT_sd200o04", "CLT_sd200o05",
        "CLT_sd200o06", "CLT_sd200o07", "CLT_sd200o08", "CLT_sd200o09",
        "CLT_sd200o10", "CLT_sd200o11", "CLT_sd200o12", "CLT_sd200o13",
        "CLT_sd200o14", "CLT_sd200p00", "CLT_sd200p01", "CLT_sd200p02",
        "CLT_sd200p03", "CLT_sd200p04", "CLT_sd200p06", "CLT_sd200p07",
        "CLT_sd200w00", "CLT_sd200w01", "CLT_sd200w02", "CLT_sd200w03",
        "CLT_sd200w04", "CLT_sd200w05", "CLT_sd200w06", "CLT_sd200w07",
        "CLT_sd200w08", "CLT_sd200w09", "CLT_sd200w10", "CLT_sd200w11",
        "CLT_sd200w12", "CLT_sd200w13", "CLT_sd200o15", "CLT_sd200o16",
        "CLT_sd200o17", "CLT_sd200o18"
    };
    char *clutlist2[37] = {
        "CLT_sd300f00", "CLT_sd300f01", "CLT_sd300f02", "CLT_sd300f03",
        "CLT_sd300f04", "CLT_sd300f05", "CLT_sd300f06", "CLT_sd300f07",
        "CLT_sd300g00", "CLT_sd300g01", "CLT_sd300g02", "CLT_sd300g03",
        "CLT_sd300g04", "CLT_sd300g05", "CLT_sd300g06", "CLT_sd300g07",
        "CLT_sd300g08", "CLT_sd300o00", "CLT_sd300o01", "CLT_sd300o02",
        "CLT_sd300o03", "CLT_sd300o04", "CLT_sd300o05", "CLT_sd300o06",
        "CLT_sd300o07", "CLT_sd300o08", "CLT_sd300o09", "CLT_sd300o10",
        "CLT_sd300o11", "CLT_sd300w00", "CLT_sd300w01", "CLT_sd300w02",
        "CLT_sd300w03", "CLT_sd300w04", "CLT_sd300w05", "CLT_sd300w06",
        "CLT_sd300w07"
    };
    char *clutlist3[42] = {
        "CLT_sd500c00", "CLT_sd500c01", "CLT_sd500c02", "CLT_sd500c03",
        "CLT_sd500f00", "CLT_sd500f01", "CLT_sd500f02", "CLT_sd500f03",
        "CLT_sd500f04", "CLT_sd500g00", "CLT_sd500g01", "CLT_sd500g02",
        "CLT_sd500g03", "CLT_sd500g04", "CLT_sd500g05", "CLT_sd500g06",
        "CLT_sd500g07", "CLT_sd500g08", "CLT_sd500o00", "CLT_sd500o01",
        "CLT_sd500o02", "CLT_sd500o03", "CLT_sd500o04", "CLT_sd500o05",
        "CLT_sd500o06", "CLT_sd500o07", "CLT_sd500o08", "CLT_sd500o09",
        "CLT_sd500o10", "CLT_sd500o12", "CLT_sd500o13", "CLT_sd500o14",
        "CLT_sd500p00", "CLT_sd500p01", "CLT_sd500p02", "CLT_sd500w00",
        "CLT_sd500w01", "CLT_sd500w02", "CLT_sd500w03", "CLT_sd500w04",
        "CLT_sd500w05", "CLT_sd500w06"
    };
    char *clutlist4[40] = {
        "CLT_sd400f00", "CLT_sd400f01", "CLT_sd400f02", "CLT_sd400f03",
        "CLT_sd400f04", "CLT_sd400f05", "CLT_sd400f06", "CLT_sd400o00",
        "CLT_sd400o01", "CLT_sd400o02", "CLT_sd400o03", "CLT_sd400o04",
        "CLT_sd400o05", "CLT_sd400o06", "CLT_sd400o07", "CLT_sd400o08",
        "CLT_sd400o09", "CLT_sd400o10", "CLT_sd400o11", "CLT_sd400o12",
        "CLT_sd400o13", "CLT_sd400o14", "CLT_sd400o15", "CLT_sd400o16",
        "CLT_sd400o17", "CLT_sd400o18", "CLT_sd400o19", "CLT_sd400o20",
        "CLT_sd400o21", "CLT_sd400o22", "CLT_sd400o23", "CLT_sd400o24",
        "CLT_sd400o25", "CLT_sd400w00", "CLT_sd400w01", "CLT_sd400w02",
        "CLT_sd400w03", "CLT_sd400w04", "CLT_sd400w05", "CLT_sd400w06"
    };
    char clutname[128];

    switch ( type )
    {
    case 0:
        num = 52;
        clutlist = clutlist0[0];
        break;
    case 1:
        num = 62;
        clutlist = clutlist1[0];
        break;
    case 2:
        num = 37;
        clutlist = clutlist2[0];
        break;
    case 3:
        num = 42;
        clutlist = clutlist3[0];
        break;
    case 8:
    case 9:
        num = 40;
        clutlist = clutlist4[0];
        break;
    default:
        return;
    }
    for ( i = 0; i < num; i++ )
    {
        switch ( type )
        {
        case 0:
            clutlist = clutlist0[i];
            break;
        case 1:
            clutlist = clutlist1[i];
            break;
        case 2:
            clutlist = clutlist2[i];
            break;
        case 3:
            clutlist = clutlist3[i];
            break;
        case 8:
        case 9:
            clutlist = clutlist4[i];
            break;
        }
        strcpy( clutname, clutlist );
        strcat( clutname, add );
        if ( num < 64 )
        {
            clut0[i] = (ccClutChunk *)ccs->GetChunkAdrsF( clutlist, 0 );
            clut1[i] = (ccClutChunk *)ccs->GetChunkAdrsF( clutname, 0 );
        }
        clutlist++;
    }
}

/*
================
DUNGEON::ChangeClut
================
*/
void DUNGEON::ChangeClut( ccEff *eff, char *add )
{
    int i;
    int num;
    char *clutlist;
    ccClutChunk *clutA;
    ccClutChunk *clutB;
    char clutname[128];

    if ( type == 8 || type == 9 )
    {
        return;
    }
    char *clutlist0[1] = { "CLT_sd100o11" };
    char *clutlist1[1] = { "CLT_sd200o19" };
    switch ( type )
    {
    case 0:
        clutlist = clutlist0[0];
        num = 1;
        break;
    case 1:
        clutlist = clutlist1[0];
        num = 1;
        break;
    default:
        return;
    }
    for ( i = 0; i < num; i++ )
    {
        switch ( type )
        {
        case 0:
        case 4:
            clutlist = clutlist0[i];
            break;
        case 1:
        case 5:
            clutlist = clutlist1[i];
            break;
        }
        strcpy( clutname, clutlist );
        strcat( clutname, add );
        clutA = (ccClutChunk *)ccs->GetChunkAdrsF( clutlist, 0 );
        clutB = (ccClutChunk *)ccs->GetChunkAdrsF( clutname, 0 );
        eff->ChangeClut( clutB, clutA );
        clutlist++;
    }
}

/*
================
DUNGEON::DeleteRoom
================
*/
void DUNGEON::DeleteRoom( int lvl, int idx )
{
    int i;

    delete clutAnm;
    clutAnm = 0;
    delete tree;
    tree = 0;
    for ( i = 0; i < 20; i++ )
    {
        delete leaf[i];
        leaf[i] = 0;
    }
    for ( i = 0; i < 60; i++ )
    {
        delete fire[i];
        fire[i] = 0;
    }
    delete room[lvl][idx];
    room[lvl][idx] = 0;
    delete blockObject;
    blockObject = 0;
    if ( directLight )
    {
        ccDelLight( directLight );
    }
    for ( i = 0; i < 3; i++ )
    {
        delete water[i];
        water[i] = 0;
    }
    for ( i = 0; i < 5; i++ )
    {
        delete firefly[i];
        firefly[i] = 0;
    }
    for ( i = 0; i < 10; i++ )
    {
        delete object[i];
        delete anmobj[i];
        delete anmobj2[i];
        object[i] = 0;
        anmobj[i] = 0;
        anmobj2[i] = 0;
    }
    for ( i = 0; i < 32; i++ )
    {
        delete roomlight[i];
        roomlight[i] = 0;
    }
    for ( i = 0; i < 4; i++ )
    {
        delete door[i];
        door[i] = 0;
    }
}

// invented name: gives an animated object the dungeon's replacement color tables, outside the field areas 8 and 9
inline void DUNGEON::ChangeFieldClut( ccAnm *anm )
{
    int i;

    if ( type != 8 && type != 9 )
    {
        for ( i = 0; i < 64; i++ )
        {
            if ( !clut0[i] )
            {
                break;
            }
            anm->ChangeClut( clut1[i], clut0[i] );
        }
    }
}

// invented name: ChangeDungeonClut for an animation
inline void DUNGEON::ChangeDungeonClut( ccAnm *anm )
{
    int i;

    if ( type == 8 || type == 9 )
    {
        if ( worldman->GetBG() )
        {
            for ( i = 0; i < 64; i++ )
            {
                if ( !clut0[i] )
                {
                    break;
                }
                anm->ChangeClut( clut1[i], clut0[i] );
            }
        }
    }
}

/*
================
DUNGEON::SetRoom
================
*/
#ifdef NON_MATCHING // 005c1ca0 SetRoom__7DUNGEONFii OPEN: 53 of 1898 words, register/schedule: float-constant load order at the SetFog calls; the best uninit set leaves the operand order of the blocksize products (20 words)
void DUNGEON::SetRoom( int lvl, int idx )
{
    const float blocksize = 750.0f;
    float ambient[4];
    float amb[4] = { 0.2f, 0.2f, 0.2f, 1.0f };
    float p[4];
    float rot[4];
    float rpos[4];
    char *symroom[10] = { "ANM_sd1m0n90", "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd1m0n90",
        "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd4m0n80", "ANM_sd4m0n80" };
    ROOMDATA *roomdata;
    int ret;
    int i;

    stillOpenDoor = 0;
    CloseStart = 0;
    if ( directLight )
    {
        ccDelLight( directLight );
    }
    room[lvl][idx] = new ccAnm;
    if ( ( lakeFlag == 1 || symFlag == 1 ) && symFloor == lvl && symBlock == idx )
    {
        amb[0] = fogParam[fogIndex * 9 + 6] / 255.0f;
        amb[1] = fogParam[fogIndex * 9 + 7] / 255.0f;
        amb[2] = fogParam[fogIndex * 9 + 8] / 255.0f;
        cc3d->SetFog( fogParam[fogIndex * 9 + 3], fogParam[fogIndex * 9 + 4], 0.0f, fogParam[fogIndex * 9 + 5], fog );
        cc3d->SetAmbient( amb );
        if ( symFlag == 1 )
        {
            room[lvl][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( symroom[type], 0 ), 0 );
            ChangeDungeonClut( room[lvl][idx] );
            if ( worldman->clutType == 3 )
            {
                ChangeFieldClut( room[lvl][idx] );
            }
            if ( worldman->clutType == 4 )
            {
                ChangeFieldClut( room[lvl][idx] );
            }
        }
        else
        {
            room[lvl][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( symroom[type], 0 ), 0 );
            ChangeDungeonClut( room[lvl][idx] );
            if ( worldman->clutType == 3 )
            {
                ChangeFieldClut( room[lvl][idx] );
            }
            if ( worldman->clutType == 4 )
            {
                ChangeFieldClut( room[lvl][idx] );
            }
        }
    }
    else
    {
        ret = GetBigRoomType( edit, lvl, idx );
        switch ( ret )
        {
        case 25:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            if ( worldman->eventAreaNumber == 23 )
            {
                room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_3_1a", 0 ), 0 );
                room[lvl][idx]->Animate();
                directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se1_3lig1", 0 );
            }
            else if ( worldman->eventAreaNumber == 25 )
            {
                room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_4_1a", 0 ), 0 );
                room[lvl][idx]->Animate();
                directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se1_3lig1", 0 );
            }
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        case 28:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_4_1a", 0 ), 0 );
            room[lvl][idx]->Animate();
            directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se1_3lig1", 0 );
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        case 26:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 8 );
            rpos[1] = blocksize * ( roomdata->y + 8 );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_7sh2a", 0 ), 0 );
            room[lvl][idx]->Animate();
            room[lvl][idx]->GetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 3.1415927f;
            break;
        case 29:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se2_2_1a", 0 ), 0 );
            room[lvl][idx]->Animate();
            directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se2_2lig1", 0 );
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        case 30:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se3_1_1a", 0 ), 0 );
            room[lvl][idx]->Animate();
            directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se3_1lig1", 0 );
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        case 31:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se3_3_1a", 0 ), 0 );
            room[lvl][idx]->Animate();
            directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se3_3lig1", 0 );
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        case 32:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se4_2_1a", 0 ), 0 );
            room[lvl][idx]->Animate();
            directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se4_2lig1", 0 );
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rpos[0] = pos[lvl][idx][0];
            rpos[1] = pos[lvl][idx][1];
            rpos[2] = 0.0f;
            tree = new ccAnm;
            tree->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se4_2lea", 0 ), 0 );
            tree->SetTransMatrix( rpos );
            tree->Animate();
            for ( i = 0; i < 20; i++ )
            {
                leaf[i] = new LEAF( spccs, rpos );
            }
            rotate[lvl][idx] = 0.0f;
            break;
        case 33:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se4_6_1a", 0 ), 0 );
            room[lvl][idx]->Animate();
            directLight = (ccDirectLight *)room[lvl][idx]->GetSubstAdrsF( "LGT_se4_6lig1", 0 );
            directLight->SetMatrix_PosRotZYX( rpos, rot );
            room[lvl][idx]->GetAmbient( ambient );
            ccAddLight( directLight );
            cc3d->SetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        case 35:
            roomdata = GetRoomData( edit, lvl, idx );
            rpos[0] = blocksize * ( roomdata->x + 4 );
            rpos[1] = blocksize * ( roomdata->y + 4 );
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv( (ccAnmOption)1 );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se3_5_2a", 0 ), 0 );
            room[lvl][idx]->Animate();
            room[lvl][idx]->GetAmbient( ambient );
            cc3d->SetFog( 32767.0f, 65536.0f, 0.0f, 100.0f, 0 );
            rotate[lvl][idx] = 0.0f;
            break;
        default:
            amb[0] = fogParam[fogIndex * 9 + 6] / 255.0f;
            amb[1] = fogParam[fogIndex * 9 + 7] / 255.0f;
            amb[2] = fogParam[fogIndex * 9 + 8] / 255.0f;
            cc3d->SetFog( fogParam[fogIndex * 9 + 3], fogParam[fogIndex * 9 + 4], 0.0f, fogParam[fogIndex * 9 + 5], fog );
            cc3d->SetAmbient( amb );
            room[lvl][idx]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( animIdx[lvl][idx].info[animIdx[lvl][idx].k].roomobj[animIdx[lvl][idx].r], 0 ), 0 );
            ChangeDungeonClut( room[lvl][idx] );
            if ( worldman->clutType == 3 )
            {
                ChangeFieldClut( room[lvl][idx] );
            }
            if ( worldman->clutType == 4 )
            {
                ChangeFieldClut( room[lvl][idx] );
            }
            break;
        }
    }
    room[lvl][idx]->Animate();
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = rotate[lvl][idx];
    room[lvl][idx]->SetMatrix_PosRotZYX( p, rot );
    room[lvl][idx]->HitEnable( 1 );
    room[lvl][idx]->SetHitMatrix();
    SetWater( lvl, idx );
    SetLight( lvl, idx );
    SetObject( lvl, idx );
    SetDoor( lvl, idx );
    SetAnmObject( lvl, idx );
    if ( type == 8 || type == 9 )
    {
        if ( worldman->GetTime() == 2 || ishack == 3 )
        {
            for ( i = 0; i < 5; i++ )
            {
                delete firefly[i];
            }
            for ( i = 0; i < 5; i++ )
            {
                firefly[i] = new FIREFLY;
                rpos[0] = p[0] + fieldrand( 1000 );
                rpos[1] = p[1] + fieldrand( 1000 );
                rpos[2] = 0.0f;
                firefly[i]->SetBasePosition( rpos );
                if ( ishack == 3 )
                {
                    firefly[i]->Init( effccs, 600 );
                }
                else
                {
                    firefly[i]->Init( effccs, "EFF_sfpfir_1", "EFF_sfpfir_2", 300 );
                }
            }
        }
    }
}
#endif

/*
================
DUNGEON::ClearRoom
================
*/
void DUNGEON::ClearRoom()
{
    int i;
    int j;

    for ( i = 0; i < 10; i++ )
    {
        for ( j = 0; j < 15; j++ )
        {
            DeleteRoom( i, j );
        }
    }
}

/*
================
DUNGEON::SetAnmObject
================
*/
void DUNGEON::SetAnmObject( int lvl, int idx )
{
    int i;
    int k = 0;
    ccSubstSearchResult result( 64 );
    float p[4];
    float dmy[4];
    float rot[4];
    float m[4][4];
    char *serachName[4] = { "OBJ_0pag0_*", "OBJ_0pac0_*", "OBJ_0par0_*", "OBJ_0pab0_*" };
    char *anmName[4] = { "ANM_sd1ag0_a", "ANM_sd2ag0_a", "ANM_sd3ag0_a", "ANM_sd5ag0_a" };
    ccCoord *coord;

    if ( type >= 4 )
    {
        return;
    }
    for ( i = 0; i < 10; i++ )
    {
        delete anmobj2[i];
        anmobj2[i] = 0;
    }
    room[lvl][idx]->GetSubstAdrs( serachName[type], &result );
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        if ( !anmobj2[k] )
        {
            anmobj2[k] = new ccAnm;
            anmobj2[k]->SetAnm( (ccAnmChunk *)ccs->GetChunkAdrsF( anmName[type], 0 ), 0 );
            anmobj2[k]->Animate();
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyVector( dmy, coord->matrix[3] );
            sceVu0CopyMatrix( m, coord->matrix );
            sceVu0RotMatrix( m, m, rot );
            sceVu0TransMatrix( m, m, p );
            sceVu0CopyMatrix( anmobj2[i]->matrix, m );
            anmobj2[k]->matCalcSW = 1;
            anmobj2[k]->HitEnable( 1 );
            anmobj2[k]->SetHitMatrix();
            if ( worldman->clutType == 3 )
            {
                ChangeFieldClut( anmobj2[k] );
            }
            if ( worldman->clutType == 4 )
            {
                ChangeFieldClut( anmobj2[k] );
            }
            k++;
            if ( k == 10 )
            {
                return;
            }
        }
    }
}

// invented name: places a coordinate object by a matrix
static inline void SetCoordMatrix( ccCoord *coord, float (*mat)[4] )
{
    sceVu0CopyMatrix( coord->matrix, mat );
    coord->matCalcSW = 1;
}

// invented name: gives an object's model another texture
static inline void ChangeObjTex( ccObj *obj, ccTexChunk *texChunk )
{
    if ( obj->model )
    {
        obj->model->ChangeTex( texChunk, (ccTexChunk *)0 );
    }
}

/*
================
DUNGEON::SetWater
================
*/
#ifdef NON_MATCHING // 005c3f30 SetWater__7DUNGEONFii OPEN: 74 of 354 words, register/schedule: retail loads the first subst's coordinate into a1 where ours uses v0 (two places), and ours has a nop after the SNOW constructor
void DUNGEON::SetWater( int lvl, int idx )
{
    int i;
    float p[4];
    ccSubstSearchResult result( 64 );
    float mat[4][4];
    char *waterAnmName[10] = { "ANM_sd1af0_a", "ANM_sd2af0_a", "ANM_sd3af0_a", "ANM_sd5af0_a", "ANM_sd1af0_a",
        "ANM_sd2af0_a", "ANM_sd3af0_a", "ANM_sd5af0_a", "ANM_sd4af0_a", "ANM_sd4af0_a" };
    char *waterObjName[10] = { "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_",
        "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_" };
    float firePos[4];
    ccObj *obj;

    for ( i = 0; i < 3; i++ )
    {
        delete water[i];
        water[i] = 0;
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_0paf0_", &result );
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    if ( result.num )
    {
        sceVu0CopyMatrix( mat, ( (ccCoord *)result.tbl[0].adrs )->matrix );
        sceVu0TransMatrix( mat, mat, p );
        water[0] = new ccAnm;
        water[0]->SetAnm( (ccAnmChunk *)ccs->GetChunk( waterAnmName[type] ), 0 );
        water[0]->SetFogSw( 0 );
        obj = (ccObj *)water[0]->GetSubstAdrsF( waterObjName[type], 0 );
        obj->Duplicate( 0x2008 );
        ChangeObjTex( obj, texChunk );
        water[1] = new ccAnm;
        water[1]->SetAnm( (ccAnmChunk *)ccs->GetChunk( waterAnmName[type] ), 0 );
        water[1]->SetFogSw( 0 );
        obj = (ccObj *)water[1]->GetSubstAdrsF( waterObjName[type], 0 );
        obj->Duplicate( 0x2000 );
        water[2] = new ccAnm;
        water[2]->SetAnm( (ccAnmChunk *)ccs->GetChunk( waterAnmName[type] ), 0 );
        water[2]->SetFogSw( 0 );
        obj = (ccObj *)water[2]->GetSubstAdrsF( waterObjName[type], 0 );
        obj->Duplicate( 0x2000 );
        SetCoordMatrix( water[0], mat );
        water[0]->Animate();
        SetCoordMatrix( water[1], mat );
        water[1]->Animate();
        SetCoordMatrix( water[2], mat );
        water[2]->Animate();
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_o_magma*", &result );
    for ( i = 0; i < result.num; i++ )
    {
        sceVu0CopyMatrix( mat, ( (ccCoord *)result.tbl[i].adrs )->matrix );
        sceVu0CopyVector( firePos, mat[3] );
        firePos[2] = -100.0f;
        fire[i] = new SNOW( ccs, firePos );
        if ( worldman->clutType == 3 )
        {
            ChangeClut( fire[i]->eff, "c1" );
        }
        if ( worldman->clutType == 4 )
        {
            ChangeClut( fire[i]->eff, "c2" );
        }
    }
}
#endif

/*
================
ROOMLIGHT::~ROOMLIGHT
================
*/
ROOMLIGHT::~ROOMLIGHT()
{
    use = 0;
    delete eff;
    delete eff2;
    if ( light )
    {
        ccDelLight( light );
    }
    delete light;
}

// invented name: the near end of an omni light's fall-off; retail loads the
// light before the constant, as through an argument
static inline void SetFarDownStart( ccOmniLight *light, float start )
{
    light->farDownStart = start;
}

/*
================
ROOMLIGHT::SetLamp

invented name: puts a flame and its omni light at an offset from a room's
light object
================
*/
inline void ROOMLIGHT::SetLamp( ccCoord *coord, ccStream *stream,
    char const *name, float x, float y, float z, unsigned int col )
{
    float ofs[4];
    float wpos[4];

    ofs[0] = x;
    ofs[1] = y;
    ofs[2] = z;
    ofs[3] = 0.0f;
    eff = new ccEff( stream, name, 1 );
    eff->prim = eff->prim & ~0x20u; // clear the fog bit of the GS primitive
    coord->GetWorldPos( wpos );
    sceVu0ApplyMatrix( effPos, coord->lwMatrix, ofs );
    sceVu0AddVector( effPos, effPos, wpos );
    patNum = fieldrand( eff->patNum );
    use = 1;
    light = new ccOmniLight;
    light->SetColor( col, 1.0f );
    SetFarDownStart( light, 100.0f );
    light->SetFarDownEnd( 250.0f );
    light->SetTransMatrix( wpos );
    ccAddLight( light );
}

/*
================
ROOMLIGHT::SetFlame

invented name: as SetLamp, the flame alone
================
*/
inline void ROOMLIGHT::SetFlame( ccCoord *coord, ccStream *stream,
    char const *name, float x, float y, float z )
{
    float ofs[4];
    float wpos[4];

    ofs[0] = x;
    ofs[1] = y;
    ofs[2] = z;
    ofs[3] = 0.0f;
    eff = new ccEff( stream, name, 1 );
    eff->prim = eff->prim & ~0x20u; // clear the fog bit of the GS primitive
    coord->GetWorldPos( wpos );
    sceVu0ApplyMatrix( effPos, coord->lwMatrix, ofs );
    sceVu0AddVector( effPos, effPos, wpos );
    patNum = fieldrand( eff->patNum );
    use = 1;
}

/*
================
ROOMLIGHT::SetFlame2

invented name: the second flame of a lamp
================
*/
inline void ROOMLIGHT::SetFlame2( ccCoord *coord, ccStream *stream,
    char const *name, float x, float y, float z )
{
    float ofs[4];
    float wpos[4];

    ofs[0] = x;
    ofs[1] = y;
    ofs[2] = z;
    ofs[3] = 0.0f;
    eff2 = new ccEff( stream, name, 1 );
    coord->GetWorldPos( wpos );
    sceVu0ApplyMatrix( effPos2, coord->lwMatrix, ofs );
    sceVu0AddVector( effPos2, effPos2, wpos );
    patNum2 = fieldrand( eff2->patNum );
}

/*
================
DUNGEON::SetLight
================
*/
#ifdef NON_MATCHING // 005c4560 SetLight__7DUNGEONFii OPEN: 2432 of 2629 words, size differs: retail works out i*8 once above the switch on the dungeon type; ours does it in each case, so later rows are shifted
void DUNGEON::SetLight( int lvl, int idx )
{
    ccCoord *coord;
    unsigned int color;
    int cnt;
    int j;
    int i;

    i = 0;
    cnt = 0;
    ccSubstSearchResult result( 64 );

    for ( ; i < 32; i++ )
    {
        if ( roomlight[i] )
        {
            delete roomlight[i];
        }
        roomlight[i] = 0;
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_o_light_m0*", &result );
    for ( i = 0; i < result.num; i++ )
    {
        if ( cnt >= 32 )
        {
            return;
        }
        switch ( type )
        {
        case 0:
        case 4:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0xe6fafa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0lel0_", 0.0f, -2.35f, 310.0f, color );
            cnt++;
            break;
        case 1:
        case 5:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0xe6fafa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0lel0_", 0.0f, -0.35f, 310.0f, color );
            cnt++;
            break;
        case 2:
        case 6:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0lec0_", 0.0f, 175.0f, 215.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[cnt]->SetFlame2( coord, ccs, "EFF_0lec1_", 0.0f, 175.0f, 215.0f );
            cnt++;
            break;
        case 3:
        case 7:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x6ec3e1;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0leb0_", 0.0f, 64.0f, 416.0f, color );
            cnt++;
            break;
        }
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_o_light_s0*", &result );
    for ( i = 0; i < result.num; i++ )
    {
        if ( cnt >= 32 )
        {
            return;
        }
        switch ( type )
        {
        case 0:
        case 4:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0let0_", 0.0f, 0.0f, 90.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[cnt]->SetFlame2( coord, ccs, "EFF_0let1_", 0.0f, 0.0f, 90.0f );
            cnt++;
            break;
        case 1:
        case 5:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0lec0_", 45.0f, 0.0f, 205.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[cnt]->SetFlame2( coord, ccs, "EFF_0lec1_", 45.0f, 0.0f, 205.0f );
            j = cnt + 1;
            if ( j >= 32 )
            {
                return;
            }
            roomlight[j] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[j]->SetLamp( coord, ccs, "EFF_0lec0_", -45.0f, 0.0f, 205.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[j]->SetFlame2( coord, ccs, "EFF_0lec1_", -45.0f, 0.0f, 205.0f );
            cnt += 2;
            break;
        case 2:
        case 6:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0lec0_", 0.0f, 10.0f, 215.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[cnt]->SetFlame2( coord, ccs, "EFF_0lec1_", 0.0f, 10.0f, 215.0f );
            cnt++;
            break;
        case 3:
        case 7:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0xe6fafa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0leb0_", 0.0f, 0.0f, 400.0f, color );
            j = cnt + 1;
            if ( j >= 32 )
            {
                return;
            }
            roomlight[j] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0xe6fafa;
            roomlight[j]->SetLamp( coord, ccs, "EFF_0leb0_", 100.0f, 0.0f, 275.0f, color );
            j = cnt + 2;
            if ( j >= 32 )
            {
                return;
            }
            roomlight[j] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0xe6fafa;
            roomlight[j]->SetLamp( coord, ccs, "EFF_0leb0_", -100.0f, 0.0f, 200.0f, color );
            cnt += 3;
            break;
        }
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_o_altar_l0*", &result );
    for ( i = 0; i < result.num; i++ )
    {
        if ( cnt >= 32 )
        {
            return;
        }
        switch ( type )
        {
        case 2:
        case 6:
            roomlight[cnt] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[cnt]->SetLamp( coord, ccs, "EFF_0lec0_", 200.0f, 310.0f, 215.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[cnt]->SetFlame2( coord, ccs, "EFF_0lec1_", 200.0f, 310.0f, 215.0f );
            j = cnt + 1;
            if ( j >= 32 )
            {
                return;
            }
            roomlight[j] = new ROOMLIGHT;
            coord = (ccCoord *)result.tbl[i].adrs;
            color = 0x96b4fa;
            roomlight[j]->SetLamp( coord, ccs, "EFF_0lec0_", -200.0f, 310.0f, 215.0f, color );
            coord = (ccCoord *)result.tbl[i].adrs;
            roomlight[j]->SetFlame2( coord, ccs, "EFF_0lec1_", -200.0f, 310.0f, 215.0f );
            cnt += 2;
            break;
        }
    }
}
#endif

// invented name: gives a model the dungeon's replacement color tables (the field areas 8 and 9 only)
inline void DUNGEON::ChangeDungeonClut( ccClump *clump )
{
    int i;

    if ( type == 8 || type == 9 )
    {
        if ( worldman->GetBG() )
        {
            for ( i = 0; i < 64; i++ )
            {
                if ( !clut0[i] )
                {
                    break;
                }
                clump->ChangeClut( clut1[i], clut0[i] );
            }
        }
    }
}

/*
================
DUNGEON::EntryObject
================
*/
void DUNGEON::EntryObject( ccCoord *coord, int lvl, int idx, char *name, int num )
{
    float p[4];
    float rot[4];
    float m[4][4];

    if ( num < 10 )
    {
        object[num] = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( name, 0 ) );
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix( m, coord->matrix );
        sceVu0RotMatrix( m, m, rot );
        sceVu0TransMatrix( m, m, p );
        sceVu0CopyMatrix( object[num]->matrix, m );
        object[num]->matCalcSW = 1;
        object[num]->HitEnable( 1 );
        object[num]->SetHitMatrix( object[num]->matrix );
        ChangeDungeonClut( object[num] );
        return;
    }
}

/*
================
DUNGEON::SetObject
================
*/
void DUNGEON::SetObject( int lvl, int idx )
{
    int i;
    int k;
    float p[4];
    float dmy[4];
    float rot[4];
    float m[4][4];
    ccSubstSearchResult result( 64 );
    ccCoord *coord;

    if ( type == 8 || type == 9 )
    {
        k = 0;
        result.num = 0;
        room[level][idx]->GetSubstAdrs( "OBJ_0ps0*", &result );
        for ( i = 0; i < result.num; i++ )
        {
            coord = (ccCoord *)result.tbl[i].adrs;
            EntryObject( coord, lvl, idx, "CMP_o_statue_l2_", k );
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs( "OBJ_0ps1*", &result );
        for ( i = 0; i < result.num; i++ )
        {
            coord = (ccCoord *)result.tbl[i].adrs;
            EntryObject( coord, lvl, idx, "CMP_o_statue_l3_", k );
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs( "OBJ_0ps2*", &result );
        for ( i = 0; i < result.num; i++ )
        {
            coord = (ccCoord *)result.tbl[i].adrs;
            EntryObject( coord, lvl, idx, "CMP_o_flower_l2_", k );
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs( "OBJ_0ps3*", &result );
        for ( i = 0; i < result.num; i++ )
        {
            coord = (ccCoord *)result.tbl[i].adrs;
            EntryObject( coord, lvl, idx, "CMP_o_flower_l3_", k );
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs( "OBJ_0ps4*", &result );
        for ( i = 0; i < result.num; i++ )
        {
            coord = (ccCoord *)result.tbl[i].adrs;
            switch ( fieldrand( 4 ) )
            {
            case 0:
                EntryObject( coord, lvl, idx, "CMP_o_statue_l0_", k );
                break;
            case 1:
                EntryObject( coord, lvl, idx, "CMP_o_statue_l1_", k );
                break;
            case 2:
                EntryObject( coord, lvl, idx, "CMP_o_flower_l0_", k );
                break;
            case 3:
                EntryObject( coord, lvl, idx, "CMP_o_flower_l1_", k );
                break;
            }
            k++;
        }
    }
    if ( type != 3 && type != 7 )
    {
        return;
    }
    for ( i = 0; i < 10; i++ )
    {
        delete anmobj[i];
        anmobj[i] = 0;
    }
    k = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_0paw0*", &result );
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        if ( !anmobj[k] )
        {
            anmobj[k] = new ccAnm;
            anmobj[k]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5aw0_a" ), 0 );
            anmobj[k]->Animate();
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyVector( dmy, coord->matrix[3] );
            sceVu0CopyMatrix( m, coord->matrix );
            sceVu0RotMatrix( m, m, rot );
            sceVu0TransMatrix( m, m, p );
            sceVu0CopyMatrix( anmobj[i]->matrix, m ); // indexed by i, not k: so in retail
            anmobj[k]->matCalcSW = 1;
            anmobj[k]->HitEnable( 1 );
            anmobj[k]->SetHitMatrix();
            if ( worldman->clutType == 3 )
            {
                ChangeFieldClut( anmobj[k] );
            }
            if ( worldman->clutType == 4 )
            {
                ChangeFieldClut( anmobj[k] );
            }
        }
        k++;
        if ( k == 10 )
        {
            return;
        }
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs( "OBJ_0paw1*", &result );
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        if ( !anmobj[k] )
        {
            anmobj[k] = new ccAnm;
            anmobj[k]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5aw1_a" ), 0 );
            anmobj[k]->Animate();
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyVector( dmy, coord->matrix[3] );
            sceVu0CopyMatrix( m, coord->matrix );
            sceVu0RotMatrix( m, m, rot );
            sceVu0TransMatrix( m, m, p );
            sceVu0CopyMatrix( anmobj[i]->matrix, m ); // indexed by i, not k: so in retail
            anmobj[k]->matCalcSW = 1;
            anmobj[k]->HitEnable( 1 );
            anmobj[k]->SetHitMatrix();
            if ( worldman->clutType == 3 )
            {
                ChangeFieldClut( anmobj[k] );
            }
            if ( worldman->clutType == 4 )
            {
                ChangeFieldClut( anmobj[k] );
            }
        }
        k++;
        if ( k == 10 )
        {
            return;
        }
    }
}

// invented name: the number of frames of an animation
static inline unsigned int GetFrameMax( ccAnm *anm )
{
    return anm->anmChunk->frameMax;
}

/*
================
DUNGEON::SetDoor
================
*/
#ifdef NON_MATCHING // 005c7c30 SetDoor__7DUNGEONFii OPEN: 14 of 755 words, register/schedule: the nearest-door pick keeps minA in v1 and minB in a0 and clears minA before the compare; ours the reverse
void DUNGEON::SetDoor( int lvl, int idx )
{
    int i;
    int j;
    ccSubstSearchResult result( 64 );
    ccCoord *coord;
    float p[4];
    float rot[4];
    float m[4][4];
    unsigned char flag;
    char *doorname[1] = { "OBJ_0pae0_*" };
    EDITDUNGEON *now;
    float nxtRoomPos[4];
    float doorPos[4][4];
    BLOCKOBJECT_INFO info;
    float gDist[4];
    int minA;
    int minB;

    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    doorFlag = 0;
    room[lvl][idx]->GetSubstAdrs( doorname[0], &result );
    lockNum = result.num;
    for ( i = 0; i < 4; i++ )
    {
        delete door[i];
        door[i] = 0;
    }
    now = GetEditDungeonPtr( isEventArea );
    if ( now )
    {
        for ( j = 0; j < now->gimnum; j++ )
        {
        }
    }
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        door[i] = new ccAnm;
        switch ( type )
        {
        case 0:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd1ae0_a" ), 0 );
            break;
        case 1:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd2ae0_a" ), 0 );
            break;
        case 2:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd3ae0_a" ), 0 );
            break;
        case 3:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5ae0_a" ), 0 );
            break;
        case 4:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd1ae0_a" ), 0 );
            break;
        case 5:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd2ae0_a" ), 0 );
            break;
        case 6:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd3ae0_a" ), 0 );
            break;
        case 7:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5ae0_a" ), 0 );
            break;
        case 8:
        case 9:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd4ae0_a" ), 0 );
            ChangeDungeonClut( door[i] );
            break;
        }
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix( m, coord->matrix );
        sceVu0RotMatrix( m, m, rot );
        sceVu0TransMatrix( m, m, p );
        sceVu0CopyMatrix( door[i]->matrix, m );
        door[i]->matCalcSW = 1;
        flag = ccCheckActiveObject( lvl, idx );
        if ( flag == 1 )
        {
            doorFlag = 1;
            for ( j = 0; j < GetFrameMax( door[i] ); j++ )
            {
                door[i]->Animate();
            }
        }
        else
        {
            door[i]->Animate();
        }
        door[i]->HitEnable( 1 );
        door[i]->SetHitMatrix();
        if ( worldman->clutType == 3 )
        {
            ChangeFieldClut( door[i] );
        }
        if ( worldman->clutType == 4 )
        {
            ChangeFieldClut( door[i] );
        }
    }
    delete blockObject;
    blockObject = 0;
    if ( game->field )
    {
        GetBanRoom( &info );
        if ( info.lvl == lvl && info.prevRoom == idx )
        {
            blockObject = new ccClump( (ccClumpChunk *)ccs->GetChunk( "CMP_o_block_m0_" ) );
            sceVu0CopyVector( nxtRoomPos, pos[info.lvl][info.roomNum] );
            result.num = 0;
            room[lvl][idx]->GetSubstAdrs( "OBJ_w_0g10_*", &result );
            if ( !result.num )
            {
                room[lvl][idx]->GetSubstAdrs( doorname[0], &result );
            }
            for ( i = 0; i < result.num; i++ )
            {
                coord = (ccCoord *)result.tbl[i].adrs;
                p[0] = pos[lvl][idx][0];
                p[1] = pos[lvl][idx][1];
                p[2] = 0.0f;
                rot[0] = 0.0f;
                rot[1] = 0.0f;
                rot[2] = rotate[lvl][idx];
                sceVu0CopyMatrix( m, coord->matrix );
                sceVu0RotMatrix( m, m, rot );
                sceVu0TransMatrix( m, m, p );
                sceVu0CopyVector( doorPos[i], m[3] );
            }
            gDist[0] = 100000.0f;
            gDist[1] = 100000.0f;
            gDist[2] = 100000.0f;
            gDist[3] = 100000.0f;
            if ( result.num > 0 )
            {
                gDist[0] = ccGetDist( nxtRoomPos, doorPos[0] );
            }
            if ( result.num >= 2 )
            {
                gDist[1] = ccGetDist( nxtRoomPos, doorPos[1] );
            }
            if ( result.num >= 3 )
            {
                gDist[2] = ccGetDist( nxtRoomPos, doorPos[2] );
            }
            if ( result.num >= 4 )
            {
                gDist[3] = ccGetDist( nxtRoomPos, doorPos[3] );
            }
            minA = gDist[0] < gDist[1] ? 0 : 1;
            minB = gDist[2] < gDist[3] ? 2 : 3;
            minA = gDist[minA] < gDist[minB] ? minA : minB;
            coord = (ccCoord *)result.tbl[minA].adrs;
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyMatrix( m, coord->matrix );
            sceVu0RotMatrix( m, m, rot );
            sceVu0TransMatrix( m, m, p );
            SetCoordMatrix( blockObject, m );
            blockObject->HitEnable( 1 );
            blockObject->SetHitMatrix( m );
        }
    }
}
#endif

/*
================
DUNGEON::CloseDoor2
================
*/
void DUNGEON::CloseDoor2( int, int )
{
    stillOpenDoor = 0;
    CloseStart = door[0]->anmChunk->frameMax;
}

/*
================
DUNGEON::OpenDoor
================
*/
void DUNGEON::OpenDoor( int lvl, int idx )
{
    int i;
    int j;
    ccCoord *coord;
    float p[4];
    float rot[4];
    float m[4][4];
    unsigned char flag;
    EDITDUNGEON *now;
    ccSubstSearchResult result( 64 );
    char *doorname[1] = { "OBJ_0pae0_*" };

    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    doorFlag = 0;
    room[lvl][idx]->GetSubstAdrs( doorname[0], &result );
    lockNum = result.num;
    for ( i = 0; i < 4; i++ )
    {
        delete door[i];
        door[i] = 0;
    }
    now = GetEditDungeonPtr( isEventArea );
    if ( now )
    {
        for ( j = 0; j < now->gimnum; j++ )
        {
        }
    }
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        door[i] = new ccAnm;
        switch ( type )
        {
        case 0:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd1ae0_a" ), 0 );
            break;
        case 1:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd2ae0_a" ), 0 );
            break;
        case 2:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd3ae0_a" ), 0 );
            break;
        case 3:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5ae0_a" ), 0 );
            break;
        case 4:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd1ae0_a" ), 0 );
            break;
        case 5:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd2ae0_a" ), 0 );
            break;
        case 6:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd3ae0_a" ), 0 );
            break;
        case 7:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5ae0_a" ), 0 );
            break;
        case 8:
        case 9:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd4ae0_a" ), 0 );
            ChangeDungeonClut( door[i] );
            break;
        }
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix( m, coord->matrix );
        sceVu0RotMatrix( m, m, rot );
        sceVu0TransMatrix( m, m, p );
        sceVu0CopyMatrix( door[i]->matrix, m );
        door[i]->matCalcSW = 1;
        doorFlag = 1;
        stillOpenDoor = 1;
        for ( j = 0; j < GetFrameMax( door[i] ); j++ )
        {
            door[i]->Animate();
        }
        door[i]->HitEnable( 1 );
        door[i]->SetHitMatrix();
        if ( worldman->clutType == 3 )
        {
            ChangeFieldClut( door[i] );
        }
        if ( worldman->clutType == 4 )
        {
            ChangeFieldClut( door[i] );
        }
    }
}

/*
================
DUNGEON::CloseDoor
================
*/
void DUNGEON::CloseDoor( int lvl, int idx )
{
    int i;
    ccCoord *coord;
    float p[4];
    float rot[4];
    float m[4][4];
    ccSubstSearchResult result( 64 );
    char *doorname[1] = { "OBJ_0pae0_*" };

    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    doorFlag = 0;
    room[lvl][idx]->GetSubstAdrs( doorname[0], &result );
    lockNum = result.num;
    for ( i = 0; i < 4; i++ )
    {
        delete door[i];
        door[i] = 0;
    }
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        door[i] = new ccAnm;
        switch ( type )
        {
        case 0:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd1ae0_a" ), 0 );
            break;
        case 1:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd2ae0_a" ), 0 );
            break;
        case 2:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd3ae0_a" ), 0 );
            break;
        case 3:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5ae0_a" ), 0 );
            break;
        case 4:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd1ae0_a" ), 0 );
            break;
        case 5:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd2ae0_a" ), 0 );
            break;
        case 6:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd3ae0_a" ), 0 );
            break;
        case 7:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd5ae0_a" ), 0 );
            break;
        case 8:
        case 9:
            door[i]->SetAnm( (ccAnmChunk *)ccs->GetChunk( "ANM_sd4ae0_a" ), 0 );
            ChangeDungeonClut( door[i] );
            break;
        }
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix( m, coord->matrix );
        sceVu0RotMatrix( m, m, rot );
        sceVu0TransMatrix( m, m, p );
        sceVu0CopyMatrix( door[i]->matrix, m );
        door[i]->matCalcSW = 1;
        door[i]->Animate();
        door[i]->HitEnable( 1 );
        door[i]->SetHitMatrix();
        if ( worldman->clutType == 3 )
        {
            ChangeFieldClut( door[i] );
        }
        if ( worldman->clutType == 4 )
        {
            ChangeFieldClut( door[i] );
        }
    }
}

// invented name (menu.h is where it belongs)
static inline void SetMapStatus( ccMenuCtrl *menu, int s )
{
    menu->mapStatus = s;
}

/*
================
DUNGEON::RoomSelect
================
*/
void DUNGEON::RoomSelect( float *nxt, int floor, int block )
{
    ccCoord *coord;
    int ret;
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccSubstSearchResult result( 64 );
    float dmy[4];
    float lp[4];
    float rot[4];
    float m[4][4];

    roomEnterFlag = 1;
    mapHideFlag = 2;
    SetMapStatus( ccMenu, 3 );
    p[0] = pos[floor][block][0];
    p[1] = pos[floor][block][1];
    p[2] = 0.0f;
    level = floor;
    sceVu0CopyVector( nxt, p );
    switch ( isEventArea )
    {
    case 71:
        ret = GetBigRoomType( edit, floor, block );
        switch ( ret )
        {
        case 30:
            worldman->specialRoom = 0;
            room[floor][block]->SetTransMatrix( p );
            room[floor][block]->Animate();
            coord = (ccCoord *)room[floor][block]->GetSubstAdrsF( "OBJ_user_point", 0 );
            coord->GetWorldPos( dmy );
            sceVu0CopyVector( nxt, dmy );
            return;
        }
        break;
    case 77:
        ret = GetBigRoomType( edit, floor, block );
        switch ( ret )
        {
        case 31:
            worldman->specialRoom = 0;
            room[floor][block]->SetTransMatrix( p );
            room[floor][block]->Animate();
            coord = (ccCoord *)room[floor][block]->GetSubstAdrsF( "OBJ_user_point", 0 );
            coord->GetWorldPos( dmy );
            sceVu0CopyVector( nxt, dmy );
            return;
        }
        break;
    }
    result.num = 0;
    room[floor][block]->GetSubstAdrs( "OBJ_w_0g10_*", &result );
    if ( !result.num )
    {
        room[floor][block]->GetSubstAdrs( "OBJ_0pae0_*", &result );
    }
    if ( !result.num )
    {
        return;
    }
    coord = (ccCoord *)result.tbl[0].adrs;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = worldman->dungeon[game->GetDungeon()]->rotate[floor][block];
    lp[0] = 0.0f;
    lp[1] = -200.0f;
    lp[2] = 0.0f;
    lp[3] = 1.0f;
    coord->GetWorldPos( p );
    sceVu0UnitMatrix( m );
    sceVu0RotMatrix( m, m, rot );
    sceVu0ApplyMatrix( lp, coord->lwMatrix, lp );
    sceVu0CopyVector( nxt, lp );
}

/*
================
DUNGEON::GetNearDoorPosition
================
*/
int DUNGEON::GetNearDoorPosition( float *nxt, float *now, int floor, int block )
{
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float doorPos[4];
    ccSubstSearchResult result( 64 );
    float dist;
    ccCoord *coord;
    int i;

    dist = 12000.0f;
    p[0] = pos[floor][block][0];
    p[1] = pos[floor][block][1];
    p[2] = 0.0f;
    sceVu0CopyVector( nxt, now );
    result.num = 0;
    room[floor][block]->GetSubstAdrs( "OBJ_w_0g10_*", &result );
    if ( !result.num )
    {
        room[floor][block]->GetSubstAdrs( "OBJ_0pae0_*", &result );
    }
    if ( !result.num )
    {
        return 0;
    }
    for ( i = 0; i < result.num; i++ )
    {
        coord = (ccCoord *)result.tbl[i].adrs;
        coord->GetWorldPos( p );
        if ( dist > ccGetDist( now, p ) )
        {
            dist = ccGetDist( now, p );
            sceVu0CopyVector( doorPos, p );
        }
    }
    sceVu0CopyVector( nxt, doorPos );
    return 1;
}

// invented name: the block numbers of a shifted position. Nothing reads them,
// but retail still makes the two conversions
static inline void GetShiftedBlock( float *wpos )
{
    const float blocksize = 750.0f;
    float x = 30000.0f + wpos[0];
    float y = 30000.0f + -1.0f * wpos[1];
    int col = (int)( x / blocksize );
    int row = (int)( y / blocksize );
}

// invented names: the save data's area bans, through helpers (retail loads the
// dungeon number before saveData)
static inline int CheckAreaBan( int field, int dungeon, int floor, int block )
{
    return saveData->CheckAreaBan( field, dungeon, floor, block );
}

static inline void SetAreaBan( int field, int dungeon, int floor, int block )
{
    saveData->SetAreaBan( field, dungeon, floor, block );
}

/*
================
DUNGEON::GotoNextRoom
================
*/
#ifdef NON_MATCHING // 005c9e10 GotoNextRoom__7DUNGEONFPfPf OPEN: 2178 of 2260 words, size/frame: retail saves s7 and f22 and reads the map cell after all four conversions; ours works level*19200 out first, so later rows are shifted
int DUNGEON::GotoNextRoom( float *nxt, float *now )
{
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float dmy[4];
    float blocksize = 750.0f;
    ccCoord *coord;
    ROOMDATA *roomdata;
    int ret;
    unsigned char here;
    unsigned char next;
    unsigned char direc;
    ccDummyPosRotChunk *dmyPosRot;

    GetShiftedBlock( now );
    here = realmap[level][(int)( now[0] / blocksize )][(int)( now[1] / blocksize )].here;
    next = realmap[level][(int)( now[0] / blocksize )][(int)( now[1] / blocksize )].next;
    direc = realmap[level][(int)( now[0] / blocksize )][(int)( now[1] / blocksize )].d;
    p[0] = pos[level][here][0];
    p[1] = pos[level][here][1];
    worldman->SetPrevRoom( p );
    room[level][here]->HitDisable();
    DeleteRoom( level, here );
    worldman->specialRoom = -1;
    if ( next == 15 && UpRoom[level] == here )
    {
        mapHideFlag = 1;
        SetMapStatus( ccMenu, 3 );
        if ( level )
        {
            sceVu0CopyVector( nxt, startpos[1][level - 1] );
            SetRoom( level - 1, DownRoom[level - 1] );
        }
        roomEnterFlag = 1;
        return 15;
    }
    if ( next == 15 && DownRoom[level] == here )
    {
        mapHideFlag = 1;
        SetMapStatus( ccMenu, 3 );
        if ( type == 8 || type == 9 )
        {
            return -1;
        }
        sceVu0CopyVector( nxt, startpos[0][level + 1] );
        SetRoom( level + 1, UpRoom[level + 1] );
        roomEnterFlag = 1;
        return -1;
    }
    switch ( isEventArea )
    {
    case 23:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 25:
                if ( CheckAreaBan( 23, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                worldman->specialRoom = 0;
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_3_1a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                coord = (ccCoord *)room[level][next]->GetSubstAdrsF( "OBJ_user_point", 0 );
                coord->GetWorldPos( dmy );
                sceVu0CopyVector( nxt, dmy );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 25:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 25:
        case 28:
                if ( CheckAreaBan( 25, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                worldman->specialRoom = 0;
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_4_1a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                coord = (ccCoord *)room[level][next]->GetSubstAdrsF( "OBJ_user_point", 0 );
                coord->GetWorldPos( dmy );
                sceVu0CopyVector( nxt, dmy );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 48:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 29:
                if ( CheckAreaBan( 48, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                worldman->specialRoom = 0;
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se2_2_1a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                coord = (ccCoord *)room[level][next]->GetSubstAdrsF( "OBJ_user_point", 0 );
                coord->GetWorldPos( dmy );
                sceVu0CopyVector( nxt, dmy );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 71:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 30:
                if ( CheckAreaBan( 71, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                worldman->specialRoom = 0;
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se3_1_1a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                coord = (ccCoord *)room[level][next]->GetSubstAdrsF( "OBJ_user_point", 0 );
                coord->GetWorldPos( dmy );
                sceVu0CopyVector( nxt, dmy );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 77:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 31:
                if ( CheckAreaBan( 77, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                worldman->specialRoom = 0;
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se3_3_1a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                coord = (ccCoord *)room[level][next]->GetSubstAdrsF( "OBJ_user_point", 0 );
                coord->GetWorldPos( dmy );
                sceVu0CopyVector( nxt, dmy );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 101:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 32:
                if ( CheckAreaBan( 101, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                worldman->specialRoom = 0;
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se4_2_1a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                coord = (ccCoord *)room[level][next]->GetSubstAdrsF( "OBJ_user_point", 0 );
                coord->GetWorldPos( dmy );
                sceVu0CopyVector( nxt, dmy );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 16:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 26:
                if ( CheckAreaBan( 108, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se1_7sh2a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                delete room[level][next];
                room[level][next] = 0;
                goto move;
        }
        break;
    case 91:
        switch ( GetBigRoomType( edit, level, next ) )
        {
        case 35:
                if ( CheckAreaBan( 108, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                p[0] = pos[level][next][0];
                p[1] = pos[level][next][1];
                room[level][next] = new ccAnm;
                room[level][next]->SetAnm( (ccAnmChunk *)spccs->GetChunkAdrsF( "ANM_se3_5_2a", 0 ), 0 );
                room[level][next]->SetTransMatrix( p );
                room[level][next]->Animate();
                dmyPosRot = (ccDummyPosRotChunk *)spccs->GetChunkAdrsF( "DMY_marker01", 0 );
                sceVu0CopyVector( nxt, dmyPosRot->pos );
                sceVu0AddVector( nxt, nxt, p );
                delete room[level][next];
                room[level][next] = 0;
                goto set;
        }
        break;
    case 27:
    case 46:
    case 66:
    case 47:
    case 73:
    case 108:
        switch ( GetBigRoomType( edit, level, next ) )
        {
                if ( CheckAreaBan( isEventArea, game->dungeon, level, next ) )
                {
                    SetRoom( level, here );
                    return -100;
                }
                if ( isEventArea == 66 )
                {
                    SetAreaBan( isEventArea, game->dungeon, level, next );
                }
                return -255;
        }
        break;
    }
    worldman->warpFlag = 0;
    if ( isEventArea )
    {
        roomdata = GetRoomData( edit, level, here );
        if ( next == roomdata->next0 && roomdata->nFlag )
        {
            sceVu0CopyVector( nxt, worldman->warpPoint[roomdata->nFlag - 1].pos );
            if ( isEventArea == 52 )
            {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->nFlag - 1].block;
            worldman->warpFlag = 1;
            goto set;
        }
        if ( next == roomdata->next1 && roomdata->sFlag )
        {
            sceVu0CopyVector( nxt, worldman->warpPoint[roomdata->sFlag - 1].pos );
            if ( isEventArea == 52 )
            {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->sFlag - 1].block;
            worldman->warpFlag = 1;
            goto set;
        }
        if ( next == roomdata->next2 && roomdata->eFlag )
        {
            sceVu0CopyVector( nxt, worldman->warpPoint[roomdata->wFlag - 1].pos );
            if ( isEventArea == 52 )
            {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->wFlag - 1].block;
            worldman->warpFlag = 1;
            goto set;
        }
        if ( next == roomdata->next3 && roomdata->wFlag )
        {
            sceVu0CopyVector( nxt, worldman->warpPoint[roomdata->eFlag - 1].pos );
            if ( isEventArea == 52 )
            {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->eFlag - 1].block;
            worldman->warpFlag = 1;
            goto set;
        }
    }
    move:
    sceVu0CopyVector( nxt, now );
    switch ( direc )
    {
    case 2:
        nxt[1] += 1.5f * blocksize;
        nxt[3] = 3.1415927f;
        break;
    case 1:
        nxt[1] -= 1.5f * blocksize;
        nxt[3] = 0.0f;
        break;
    case 8:
        nxt[0] += 1.5f * blocksize;
        nxt[3] = 1.5707964f;
        break;
    case 4:
        nxt[0] -= 1.5f * blocksize;
        nxt[3] = -1.5707964f;
        break;
    }
    set:
    SetRoom( level, next );
    roomEnterFlag = 1;
    return next;
}
#endif

static char *levelstr[10] = { "B 1", "B 2", "B 3", "B 4", "B 5", "B 6", "B 7", "B 8", "B 9", "B 10" };

/*
================
DUNGEON::DrawMap
================
*/
#ifdef NON_MATCHING // 005cc160 DrawMap__7DUNGEONFv OPEN: 75 of 1177 words, register/schedule: exact with a config/helper-regs.tsv row for the unit (a0/a2 around float to int conversions)
void DUNGEON::DrawMap()
{
    static float r = 0.0f;
    static float alpharate = 0.7f;
    int i;
    int j;
    int k;
    int x;
    int y;
    int sx;
    int sy;
    int idol;
    int tx;
    int ty;
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float d[4];
    ccTexChunk *tex;
    unsigned char *texp;
    int alpha;
    ccEntryObj *temp;

    if ( worldman->dungeonMapMode != 1 && worldman->specialRoom == -1 )
    {
        if ( mapHideFlag )
        {
            tex = (ccTexChunk *)ccs->GetChunkAdrsF( "TEX_xdsmap02", 0 );
            texp = tex->bltData ? (unsigned char *)tex->bltData->dataAdrs : 0;
            for ( j = 0; j < 200; j++ )
            {
                k = 199;
                for ( i = 0; i < 200; i++ )
                {
                    switch ( smallmap[level][i][j] )
                    {
                    case 1:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 255;
                        break;
                    case 2:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 254;
                        break;
                    case 3:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 253;
                        break;
                    case 4:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 251;
                        break;
                    default:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 1;
                        break;
                    }
                    k--;
                }
            }
            if ( mapHideFlag != 2 && !eventMng->puppetShow )
            {
                SetMapStatus( ccMenu, 1 );
            }
            mapHideFlag = 0;
        }
        map->transp = worldman->GetMapAlpha();
        map1->transp = worldman->GetMapAlpha();
        map2->transp = worldman->GetMapAlpha();
        map3->transp = worldman->GetMapAlpha();
        kanji[0]->transp = worldman->GetMapAlpha();
        ccRotate( r, 0.31415927f );
        alpha = (int)( 64.0f * cosf( r ) ) + 80;
        if ( alpha > 128 )
        {
            alpha = 128;
        }
        sceVu0CopyVector( p, plw.pw->pos );
        sx = (int)( p[0] / 300.0f );
        sx = 200 - sx;
        sy = (int)( p[1] / 300.0f );
        sx = (int)( (float)( sx * 2 ) - 80.0f );
        sy = (int)( (float)( sy * 2 ) - 80.0f );
        sceVu0CopyVector( d, plw.pw->dirc );
        temp = g_entCtrl->mcHead;
        map1->rot = 0.0f;
        SetSpriteCenter( map1, 0.0f, 0.0f );
        SetSpriteUV( map1, 3824, 1 );
        SetSpriteSrcSize( map1, 4, 4 );
        SetSpriteDrawSize( map1, 4.0f, 4.0f );
        for ( ; temp; temp = temp->next )
        {
            if ( temp->entParam.floor == level && minimap[level][temp->entParam.block].flag == 1 )
            {
                tx = (int)temp->entParam.pos[0];
                ty = (int)temp->entParam.pos[1];
                x = tx / 300;
                x = 200 - x;
                y = ty / 300;
                x *= 2;
                y *= 2;
                x--;
                if ( tx % 300 > 200 )
                {
                    x -= 2;
                }
                if ( ty % 300 <= 200 )
                {
                    y -= 2;
                }
                SetSpritePosInt( map1, x - sx, y - sy );
                SetSpriteAlpha( map1, 128 );
                map1->MakePacket( 0, 1 );
            }
        }
        temp = g_entCtrl->gimHead;
        map1->rot = 0.0f;
        SetSpriteCenter( map1, 0.0f, 0.0f );
        SetSpriteUV( map1, 3888, 1 );
        SetSpriteSrcSize( map1, 4, 4 );
        SetSpriteDrawSize( map1, 4.0f, 4.0f );
        for ( ; temp; temp = temp->next )
        {
            if ( temp->entParam.floor == level && minimap[level][temp->entParam.block].flag == 1 )
            {
                idol = 0;
                if ( temp->entParam.id >= 38 && temp->entParam.id < 45 )
                {
                    idol = 1;
                }
                if ( temp->entParam.id <= 5 || temp->entParam.id == 17 || idol == 1 )
                {
                    tx = (int)temp->entParam.pos[0];
                    ty = (int)temp->entParam.pos[1];
                    x = tx / 300;
                x = 200 - x;
                    y = ty / 300;
                    x *= 2;
                    y *= 2;
                    x--;
                    if ( tx % 300 > 200 )
                    {
                        x -= 2;
                    }
                    if ( ty % 300 <= 200 )
                    {
                        y -= 2;
                    }
                    SetSpritePosInt( map1, x - sx, y - sy );
                    SetSpriteAlpha( map1, 128 );
                    if ( temp->entParam.id == 17 || idol == 1 )
                    {
                        if ( temp->entParam.param[2] )
                        {
                            map1->MakePacket( 0, 1 );
                        }
                    }
                    else
                    {
                        map1->MakePacket( 0, 1 );
                    }
                }
            }
        }
        if ( UpRoom[level] != 15 && minimap[level][UpRoom[level]].flag == 1 )
        {
            x = (int)( startpos[0][level][0] / 300.0f );
            x = 200 - x;
            y = (int)( startpos[0][level][1] / 300.0f );
            SetSpriteUV( map1, 3728, 45 );
            SetSpriteSrcSize( map1, 14, 10 );
            SetSpriteDrawSize( map1, 14.0f, 10.0f );
            SetSpritePosInt( map1, x * 2 - sx, y * 2 - sy );
            map1->rot = 0.0f;
            SetSpriteCenter( map1, -6.0f, -5.0f );
            SetSpriteAlpha( map1, alpha );
            if ( type != 8 && type != 9 )
            {
                map1->MakePacket( 0, 1 );
            }
        }
        if ( DownRoom[level] != 15 && minimap[level][DownRoom[level]].flag == 1 )
        {
            x = (int)( startpos[1][level][0] / 300.0f );
            x = 200 - x;
            y = (int)( startpos[1][level][1] / 300.0f );
            SetSpriteUV( map1, 3600, 19 );
            SetSpriteSrcSize( map1, 29, 10 );
            SetSpriteDrawSize( map1, 29.0f, 10.0f );
            SetSpritePosInt( map1, x * 2 - sx, y * 2 - sy );
            map1->rot = 0.0f;
            SetSpriteCenter( map1, -15.0f, -5.0f );
            SetSpriteAlpha( map1, alpha );
            map1->MakePacket( 0, 1 );
        }
        if ( type == 8 || type == 9 )
        {
            temp = g_entCtrl->gimHead;
            for ( i = 0; i < g_entCtrl->gimNum; temp = temp->next, i++ )
            {
                if ( temp->entParam.id == 20 && minimap[level][temp->entParam.block].flag == 1 )
                {
                    x = (int)( temp->entParam.pos[0] / 300.0f );
                    x = 200 - x;
                    y = (int)( temp->entParam.pos[1] / 300.0f );
                    map1->rot = 0.0f;
                    SetSpriteCenter( map1, 0.0f, 0.0f );
                    SetSpriteUV( map1, 3600, 70 );
                    SetSpriteSrcSize( map1, 18, 18 );
                    SetSpriteDrawSize( map1, 18.0f, 18.0f );
                    SetSpritePosInt( map1, x * 2 - 9 - sx, y * 2 - 9 - sy );
                    SetSpriteAlpha( map1, 128 );
                    map1->MakePacket( 0, 1 );
                    break;
                }
            }
        }
        SetSpriteUV( map3, 0, 0 );
        SetSpriteSrcSize( map3, 16, 16 );
        SetSpriteDrawSize( map3, 16.0f, 16.0f );
        SetSpritePos( map3, 80.0f, 80.0f );
        map3->rot = d[2];
        SetSpriteCenter( map3, -8.0f, -4.0f );
        SetSpriteAlpha( map3, alpha );
        map3->ctrl |= 0x40;
        map3->MakePacketS( 0, 1 );
        ClearSpriteCtrl( map3, 0x40 );
        SetSpriteUV( map, 0, 0 );
        SetSpriteDrawSize( map, 448.0f, 448.0f );
        SetSpriteSrcSize( map, 224, 224 );
        SetSpritePosInt( map, -24 - sx, -24 - sy );
        SetSpriteAlpha( map, (int)( 64.0f * alpharate ) );
        map->MakePacket( 0, 1 );
        SetSpriteUV( map2, 0, 0 );
        SetSpriteDrawSize( map2, 448.0f, 448.0f );
        SetSpriteSrcSize( map2, 224, 224 );
        SetSpritePosInt( map2, -24 - sx, -24 - sy );
        SetSpriteAlpha( map2, 128 );
        map2->MakePacket( 0, 1 );
        map3->SendPacketS();
        map1->SendPacketS();
        map2->SendPacket();
        map->SendPacket();
        worldman->SetActiveLayer( 1 );
        if ( type != 8 && type != 9 )
        {
            SetSpritePos( kanji[0], 350.0f, 34.0f );
            SetSpriteColor( kanji[0], 7 );
            kanji[0]->Disp( levelstr[level], -1, 1.0f, 1.0f );
        }
    }
}
#endif

// invented name: the sound of a moving door, by the dungeon's type
inline void DUNGEON::DoorSe( float *pos )
{
    switch ( type )
    {
    case 0:
    case 4:
        ccSeOn3D( 45, pos );
        break;
    case 1:
    case 5:
        ccSeOn3D( 46, pos );
        break;
    case 2:
    case 6:
        ccSeOn3D( 47, pos );
        break;
    case 3:
    case 7:
        ccSeOn3D( 51, pos );
        break;
    case 8:
    case 9:
        ccSeOn3D( 48, pos );
        break;
    }
}

/*
================
DUNGEON::MoveDoor
================
*/
void DUNGEON::MoveDoor( int here )
{
    int i;
    ccObj *obj;
    float n[4] = { 0.0f, 0.0f, -1.0f, 1.0f };

    doorAnm = ccCheckActiveObject();
    if ( room[level][here] )
    {
        for ( i = 0; i < 4; i++ )
        {
            if ( door[i] )
            {
                if ( !stillOpenDoor )
                {
                    if ( doorAnm )
                    {
                        if ( !doorFlag )
                        {
                            sceVu0CopyVector( n, door[i]->matrix[3] );
                            DoorSe( n );
                        }
                        lockOff = door[i]->AnimateForward();
                        door[i]->HitEnable( 1 );
                        if ( type != 3 && type != 7 && type != 8 && type != 9 )
                        {
                            door[i]->SetHitMatrix();
                        }
                        if ( lockOff && type != 0 && type != 1 && type != 4 && type != 5 && type != 2 && type != 6 )
                        {
                            obj = (ccObj *)door[i]->GetSubstAdrsF( "OBJ_w_9e20_", 0 );
                            if ( obj->model && obj->model->hit )
                            {
                                obj->model->hit->HitDisable();
                            }
                        }
                    }
                    else
                    {
                        if ( CloseStart == GetFrameMax( door[i] ) )
                        {
                            sceVu0CopyVector( n, door[i]->matrix[3] );
                            DoorSe( n );
                        }
                        if ( CloseStart )
                        {
                            obj = (ccObj *)door[i]->GetSubstAdrsF( "OBJ_w_9e20_", 0 );
                            sceVu0CopyVector( n, obj->matrix[3] );
                            n[2] = n[2] - 6.4f;
                            sceVu0UnitMatrix( obj->matrix );
                            sceVu0TransMatrix( obj->matrix, obj->matrix, n );
                            obj->matCalcSW = 1;
                            door[i]->HitEnable( 1 );
                            door[i]->SetHitMatrix();
                        }
                    }
                }
                door[i]->Draw();
            }
        }
        if ( doorAnm )
        {
            doorFlag = 1;
        }
        if ( CloseStart == 1 )
        {
            SetDoor( level, here );
        }
        if ( CloseStart )
        {
            CloseStart--;
        }
    }
}

/*
================
DUNGEON::MakeMiniMap
================
*/
#ifdef NON_MATCHING // 005cd850 MakeMiniMap__7DUNGEONFi OPEN: 31 of 420 words, register/schedule: exact with a config/helper-regs.tsv row for the unit
int DUNGEON::MakeMiniMap( int here )
{
    int i;
    int j;
    int ret;
    int sx;
    int sy;
    int step;
    float x;
    float y;
    float length;
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float n[4] = { 0.0f, 0.0f, -1.0f, 1.0f };

    if ( here >= 15 )
    {
        return 0;
    }
    if ( !minimap[level][here].flag )
    {
        minimap[level][here].flag = 1;
        p[0] = pos[level][here][0];
        p[1] = pos[level][here][1];
        p[2] = 1500.0f;
        p2[0] = pos[level][here][0];
        p2[1] = pos[level][here][1];
        p2[2] = -500.0f;
        if ( !GetBigRoomType( edit, level, here ) )
        {
            switch ( minimap[level][here].size )
            {
            case 0:
                x = 150.0f + ( p[0] - 1800.0f );
                y = 15.0f + ( 150.0f + ( p[1] - 1800.0f ) );
                step = 12;
                break;
            case 1:
                x = 150.0f + ( p[0] - 3300.0f );
                y = 15.0f + ( 150.0f + ( p[1] - 3300.0f ) );
                step = 22;
                break;
            case 2:
                x = 150.0f + ( p[0] - 6300.0f );
                y = 15.0f + ( 150.0f + ( p[1] - 6300.0f ) );
                step = 42;
                break;
            }
        }
        else
        {
            x = 150.0f + ( p[0] - 6300.0f );
            y = 15.0f + ( 150.0f + ( p[1] - 6300.0f ) );
            step = 82;
        }
        p[1] = y;
        p2[1] = y;
        for ( j = 0; j < step; j++ )
        {
            p[0] = x;
            p2[0] = x;
            for ( i = 0; i < step; i++ )
            {
                // the first cell of each pair is overwritten at once: retail keeps both conversions
                sx = p[0] / 375.0f;
                sx = ( p[0] - 150.0f ) / 300.0f;
                sy = p[1] / 375.0f;
                sy = ( p[1] - 165.0f ) / 300.0f;
                if ( sx < 200 && sy < 200 )
                {
                    if ( ccHitCheckLM( p, p2, -1 ) != -1.0f )
                    {
                        if ( !smallmap[level][sx][sy] )
                        {
                            if ( hitResultNearest.face.attlibute & 0x20000 )
                            {
                                smallmap[level][sx][sy] = 3;
                            }
                            else if ( hitResultNearest.face.attlibute & 0x80000 )
                            {
                                smallmap[level][sx][sy] = 2;
                            }
                            else
                            {
                                if ( ( hitResultNearest.face.attlibute & 0x00f0f0f0 ) == 0x00c0c0 )
                                {
                                    smallmap[level][sx][sy] = 4;
                                }
                                else if ( ( hitResultNearest.face.attlibute & 0x00f0f0f0 ) == 0x303030 )
                                {
                                    smallmap[level][sx][sy] = 0;
                                }
                                else
                                {
                                    smallmap[level][sx][sy] = 1;
                                }
                            }
                        }
                    }
                }
                p[0] += 300.0f;
                p2[0] += 300.0f;
                p[2] = 1500.0f;
                p2[2] = -500.0f;
            }
            p[1] += 300.0f;
            p2[1] += 300.0f;
        }
        return 1;
    }
    return 0;
}
#endif

// invented name: the opacity an effect sprite shows at one frame of its pattern
static inline float GetEffAlpha( ccEff *eff, unsigned short patNum )
{
    return eff->transparency * ( (unsigned int)eff->pat[patNum].transparency / 4096.0f );
}

// invented name: draws a room's lamp sprites and sets its light to the first sprite's opacity
inline void ROOMLIGHT::Draw()
{
    if ( eff )
    {
        eff->Draw( effPos, patNum );
        if ( eff2 )
        {
            eff2->Draw( effPos2, patNum2 );
            patNum2++;
            if ( patNum2 >= eff2->patNum )
            {
                patNum2 = 0;
            }
        }
        light->intensity = GetEffAlpha( eff, patNum );
        patNum++;
        if ( patNum >= eff->patNum )
        {
            patNum = 0;
        }
    }
}

/*
================
DUNGEON::DrawEff
================
*/
void DUNGEON::DrawEff()
{
    int flag;
    int i;

    for ( i = 0; i < 60; i++ )
    {
        if ( fire[i] )
        {
            fire[i]->Move();
            fire[i]->Draw();
        }
    }
    for ( i = 0; i < 32; i++ )
    {
        if ( roomlight[i] )
        {
            roomlight[i]->Draw();
        }
    }
    if ( type == 8 || type == 9 )
    {
        flag = worldman->GetTime();
        if ( flag == 2 || ishack == 3 )
        {
            for ( i = 0; i < 5; i++ )
            {
                firefly[i]->Move();
                firefly[i]->Draw();
            }
        }
    }
    if ( tree )
    {
        tree->Animate();
        tree->Draw();
        for ( i = 0; i < 20; i++ )
        {
            leaf[i]->Move();
            leaf[i]->Draw();
        }
    }
}

/*
================
DUNGEON::DrawWater
================
*/
void DUNGEON::DrawWater()
{
    static float u = 0.0f;

    if ( water[0] )
    {
        water[0]->Animate();
        water[1]->Animate();
        water[2]->Animate();
        SetAnmUV( water[1], u, 0.0f, 2 );
        SetAnmUV( water[2], 0.0f, u, 1 );
        u = 0.005f + u;
        if ( !( u < 1.0f ) )
        {
            u = 0.0f;
        }
        waterUVModifi( (ccObj *)water[0]->GetSubst( "OBJ_f_8s40_" ) );
        worldman->SetActiveLayer( 1 );
        water[1]->Draw();
        water[2]->Draw();
        worldman->SetActiveLayer( 6 );
        water[0]->Draw();
        worldman->refLayer->MakePacketDrawBuffTrans( texChunk );
    }
}

/*
================
DUNGEON::DrawBG
================
*/
void DUNGEON::DrawBG( int here )
{
    static float v = 0.0f;
    static float v2 = 1.0f;
    ccMaterial *mat;
    float BGPos[4];
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float scale[4];
    static float rot2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float rot3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    if ( type == 8 || type == 9 )
    {
        BGPos[0] = pos[level][here][0];
        BGPos[1] = pos[level][here][1];
        BGPos[2] = 0.0f;
        if ( type == 8 )
        {
            switch ( worldman->GetBG() )
            {
            case 0:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp7bac1", 0 );
                break;
            case 1:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp7bac2", 0 );
                break;
            case 2:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp7bac3", 0 );
                break;
            case 3:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp7bac4", 0 );
                break;
            }
            mat->v = ccFtoI12( v ) - mat->chunk->cropV;
            v += 0.003f;
            if ( v > 1.0f )
            {
                v = v - 1.0f;
            }
        }
        if ( type == 9 )
        {
            switch ( worldman->GetBG() )
            {
            case 0:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp9dat1_3", 0 );
                break;
            case 1:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp9dat2_3", 0 );
                break;
            case 2:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp9dat3_3", 0 );
                break;
            case 3:
                mat = (ccMaterial *)ccs->GetSubstAdrsF( "MAT_sfp9dat4_3", 0 );
                break;
            }
            mat->v = ccFtoI12( v ) - mat->chunk->cropV;
            v += 0.003f;
            if ( v > 1.0f )
            {
                v = v - 1.0f;
            }
        }
        switch ( minimap[level][here].size )
        {
        case 0:
            scale[0] = scale[1] = scale[2] = 0.5f;
            break;
        case 1:
            scale[0] = scale[1] = scale[2] = 1.0f;
            break;
        case 2:
            scale[0] = scale[1] = scale[2] = 1.5f;
            break;
        }
        ccLayer::active = worldman->bgLayer[0];
        BG[0]->SetMatrix_PosRotZYXScale( BGPos, rot, scale );
        BG[0]->Draw();
        ccLayer::active = worldman->bgLayer[1];
        BG[1]->SetMatrix_PosRotZYXScale( BGPos, rot, scale );
        BG[1]->Draw();
        ccLayer::active = worldman->bgLayer[2];
        BG[2]->SetMatrix_PosRotZYXScale( BGPos, rot2, scale );
        BG[2]->Draw();
        ccLayer::active = worldman->bgLayer[3];
        BG[3]->SetMatrix_PosRotZYXScale( BGPos, rot3, scale );
        BG[3]->Draw();
        if ( type == 9 )
        {
            ccLayer::active = worldman->bgLayer[4];
            BG[4]->SetMatrix_PosRotZYXScale( BGPos, rot2, scale );
            BG[4]->Draw();
        }
    }
}

// invented name: the room number under a position, from the floor's map of 750-wide cells
inline int DUNGEON::GetRoomNumber( float *p )
{
    float xofs;
    float yofs;
    int xp;
    int yp;
    int mx;
    int my;

    xofs = p[0] + 30000.0f;
    yofs = 30000.0f + -1.0f * p[1];
    xp = xofs / 750.0f;
    yp = yofs / 750.0f;
    mx = p[0] / 750.0f;
    my = p[1] / 750.0f;
    return realmap[level][mx][my].here;
}

/*
================
DUNGEON::Draw
================
*/
#ifdef NON_MATCHING // 005ce930 Draw__7DUNGEONFv OPEN: 1 of 421 words, register/schedule: the operand order of the background colour compare's beq
void DUNGEON::Draw()
{
    int i;
    int j;
    int k;
    int ret;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float n[4] = { 0.0f, 0.0f, -1.0f, 1.0f };
    int pos2d[4];
    float postmp[4];
    int here;
    ccTexChunk *tex;
    unsigned char *texp;
    unsigned int bgcol;

    GetRoom2DPos( pos2d );
    sceVu0CopyVector( p, plw.pw->pos );
    here = GetRoomNumber( p );
    worldman->Get2DPos( p, postmp );
    DrawBG( here );
    worldman->SetActiveLayer( 1 );
    DrawWater();
    worldman->SetActiveLayer( 3 );
    DrawEff();
    worldman->SetActiveLayer( 1 );
    rot[2] = rotate[level][here];
    if ( type == 9 )
    {
        objTexGrp->LockBlt();
    }
    for ( i = 0; i < 10; i++ )
    {
        if ( object[i] )
        {
            object[i]->Draw();
        }
        if ( anmobj[i] )
        {
            anmobj[i]->Animate();
            anmobj[i]->Draw();
        }
        if ( anmobj2[i] )
        {
            anmobj2[i]->Animate();
            anmobj2[i]->Draw();
        }
    }
    MoveDoor( here );
    worldman->SetActiveLayer( 1 );
    ret = MakeMiniMap( here );
    if ( ret )
    {
        tex = (ccTexChunk *)ccs->GetChunkAdrsF( "TEX_xdsmap02", 0 );
        texp = tex->bltData ? (unsigned char *)tex->bltData->dataAdrs : 0;
        for ( j = 0; j < 200; j++ )
        {
            k = 199;
            for ( i = 0; i < 200; i++ )
            {
                switch ( smallmap[level][i][j] )
                {
                case 1:
                    texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 255;
                    break;
                case 2:
                    texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 254;
                    break;
                case 3:
                    texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 253;
                    break;
                case 4:
                    texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 251;
                    break;
                }
                k--;
            }
        }
    }
    if ( room[level][here] )
    {
        if ( ccSys->bgColor != fog )
        {
            bgcol = fog & 0x00ffffff;
            ccSetBGColor( ccSys, bgcol );
        }
        if ( roomEnterFlag )
        {
            SetPathFindingMap();
            roomEnterFlag = 0;
        }
        room[level][here]->Draw();
    }
    if ( blockObject )
    {
        blockObject->Draw();
    }
    if ( type == 9 )
    {
        objTexGrp->UnlockBlt();
        objTexGrp->MakePacketLoadData( ccLayer::active );
    }
    worldman->SetActiveLayer( 1 );
    if ( !game->inBattle )
    {
        DrawMap();
    }
    worldman->SetActiveLayer( 0 );
}
#endif

/*
================
DUNGEON::SetCenter
================
*/
void DUNGEON::SetCenter( float x, float y )
{
    center[0] = x;
    center[1] = y;
}

/*
================
DUNGEON::AddCenter
================
*/
void DUNGEON::AddCenter( float x, float y )
{
    center[0] += x;
    center[1] += y;
}

/*
================
DUNGEON::GetHeight
================
*/
float DUNGEON::GetHeight( float, float )
{
    return 0.0f;
}

/*
================
DUNGEON::GetStartPosition
================
*/
void DUNGEON::GetStartPosition( float *p )
{
    sceVu0CopyVector( p, startpos[0][0] );
}

/*
================
DUNGEON::GetRoom2DPos
================
*/
void DUNGEON::GetRoom2DPos( int *pos2d )
{
    int here;
    int size;
    int ret;
    float tmp[4];

    here = game->block;
    ret = GetBigRoomType( edit, level, here );
    if ( !ret )
    {
        switch ( minimap[level][here].size )
        {
        case 0:
            size = 10;
            break;
        case 1:
            size = 20;
            break;
        case 2:
            size = 40;
            break;
        }
    }
    else
    {
        size = 80;
    }
    worldman->Get2DPos( pos[level][here], tmp );
    pos2d[0] = tmp[0];
    pos2d[1] = tmp[1];
    pos2d[0] -= size / 2;
    pos2d[1] -= size / 2;
    pos2d[2] = size;
}

/*
================
DUNGEON::ShowMap
================
*/
int DUNGEON::ShowMap()
{
    int now;
    int i;
    int j;
    int k;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float n[4] = { 0.0f, 0.0f, -1.0f, 1.0f };
    int here;
    ccTexChunk *tex;
    unsigned char *texp;

    sceVu0CopyVector( p, plw.pw->pos );
    here = GetRoomNumber( p );
    DeleteRoom( level, here );
    tex = (ccTexChunk *)ccs->GetChunkAdrsF( "TEX_xdsmap02", 0 );
    texp = tex->bltData ? (unsigned char *)tex->bltData->dataAdrs : 0;
    for ( now = 0; now < 15; now++ )
    {
        if ( animIdx[level][now].info && !minimap[level][now].flag )
        {
            SetRoom( level, now );
            MakeMiniMap( now );
            for ( j = 0; j < 200; j++ )
            {
                k = 199;
                for ( i = 0; i < 200; i++ )
                {
                    switch ( smallmap[level][i][j] )
                    {
                    case 1:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 255;
                        break;
                    case 2:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 254;
                        break;
                    case 3:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 253;
                        break;
                    case 4:
                        texp[( 255 - ( j + 12 ) ) * 256 + k + 12] = 251;
                        break;
                    }
                    k--;
                }
            }
            DeleteRoom( level, now );
            return 0;
        }
    }
    SetRoom( level, here );
    return 1;
}

/*
================
DUNGEON::CheckEntryCircle
================
*/
int DUNGEON::CheckEntryCircle( int lvl, int idx )
{
    int i;
    ROOMDATA *roomdata;

    if ( !edit )
    {
        return 1;
    }
    for ( i = 0; i < edit->gimnum; i++ )
    {
        if ( lvl == edit->gimname[i].floor && idx == edit->gimname[i].index )
        {
            switch ( edit->gimname[i].type )
            {
            case 0:
                break;
            case 1:
                return 0;
            case 2:
                return 0;
            case 3:
                return 0;
            case 4:
                return 0;
            }
        }
    }
    roomdata = edit->roomname;
    for ( i = 0; i < edit->roomnum; i++ )
    {
        if ( roomdata[i].eventFlag && lvl == roomdata[i].floor && idx == roomdata[i].index )
        {
            return 0;
        }
    }
    return 1;
}

/*
================
DUNGEON::CheckEntryItemBox
================
*/
int DUNGEON::CheckEntryItemBox( int lvl, int idx )
{
    int i;
    ROOMDATA *roomdata;

    if ( !edit )
    {
        return ( fieldrand( 100 ) < 20 ) ^ 1;
    }
    for ( i = 0; i < edit->gimnum; i++ )
    {
        if ( lvl == edit->gimname[i].floor && idx == edit->gimname[i].index )
        {
            switch ( edit->gimname[i].type )
            {
            case 0:
                return 0;
            case 1:
                return 0;
            case 2:
                return 0;
            case 3:
                return 0;
            case 4:
                return 0;
            }
        }
    }
    roomdata = edit->roomname;
    for ( i = 0; i < edit->roomnum; i++ )
    {
        if ( roomdata[i].eventFlag && lvl == roomdata[i].floor && idx == roomdata[i].index )
        {
            return 0;
        }
    }
    return ( fieldrand( 100 ) < 20 ) ^ 1;
}


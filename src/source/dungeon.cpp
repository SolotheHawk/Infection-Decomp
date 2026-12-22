// dungeon.cpp -- TODO: one-line purpose

#include "source/dungeon.h"
#include "source/evmng.h"
#include "source/entctrl.h"
#include "source/calc.h"
#include "system/system.h"
#include "source/world_man.h"
#include <string.h>
#include "source/sdmng.h"
#include "source/effect.h"
#include "source/water.h"
#include "source/evmng.h"
#include "source/entctrl.h"
#include "source/camera.h"
#include "source/mcard.h"
#include "system/sysdrawenv.h"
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
#ifdef NON_MATCHING // 005b63a0 CheckBossEffect__Fv
static int CheckBossEffect()
{
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 005b6840 __ct__4FOOTFiPA80_A80_8MAP_INFO
FOOT::FOOT( int level, MAP_INFO (*RealMap)[80][80] )
{
    int s;                                   // v0
    float blocksize;                         // sp+96
    int exit;                                // v0
    int roomsize;                            // s1
    int door;                                // s0
    int j;                                   // v1
    int i;                                   // v0
    // TODO
}
#endif

/*
================
FOOT::FOOT
================
*/
#ifdef NON_MATCHING // 005b6ce0 __ct__4FOOTFiiiiiUcPA80_A80_8MAP_INFO
FOOT::FOOT( int level, int n, int xpos, int ypos, int s, unsigned char d, MAP_INFO (*RealMap)[80][80] )
{
    float blocksize;                         // sp+128
    int exit;                                // v0
    int roomsize;                            // s2
    int door;                                // s1
    int j;                                   // v0
    int i;                                   // s0
    // TODO
}
#endif

/*
================
FOOT::Move
================
*/
#ifdef NON_MATCHING // 005b7330 Move__4FOOTFiiPA80_A80_8MAP_INFOii
int FOOT::Move( int level, int d, MAP_INFO (*RealMap)[80][80], int flag, int  )
{
    int ofs;                                 // v0
    int door;                                // t3
    int loopsize;                            // t2
    int roomsize;                            // t1
    int j;                                   // v1
    int i;                                   // v0
    // TODO
}
#endif

/*
================
FOOT::CheckDirection
================
*/
#ifdef NON_MATCHING // 005b78c0 CheckDirection__4FOOTFiPA80_A80_8MAP_INFO
unsigned char FOOT::CheckDirection( int level, MAP_INFO (*RealMap)[80][80] )
{
    int d;                                   // t0
    int door;                                // a3
    int roomsize;                            // v1
    // TODO
}
#endif

/*
================
DUNGEON::DUNGEON
================
*/
#ifdef NON_MATCHING // 005b7c00 __ct__7DUNGEONFi
DUNGEON::DUNGEON( int c )
{
    ccTexChunk *texc;                        // v0
    float rot[4];                            // sp+128
    float color[4];                          // sp+112
    int b;                                   // v0
    int g;                                   // s2
    int r;                                   // s1
    float amb[4];                            // sp+96
    int k;                                   // v1
    int j;                                   // v0
    int i;                                   // s1
    // TODO
}
#endif

/*
================
DUNGEON::~DUNGEON
================
*/
#ifdef NON_MATCHING // 005b9d90 __dt__7DUNGEONFv
DUNGEON::~DUNGEON()
{
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::MakeRoom
================
*/
#ifdef NON_MATCHING // 005ba1d0 MakeRoom__7DUNGEONFiP4FOOTP9ROOM_INFOi
void DUNGEON::MakeRoom( int idx, FOOT *foot, ROOM_INFO *info, int num )
{
    char name[128];                          // sp+352
    char * symroom[10];                      // sp+304
    // ccSubstSearchResult result4;             // sp+504
    // ccSubstSearchResult result3;             // sp+496
    // ccSubstSearchResult result2;             // sp+488
    // ccSubstSearchResult result;              // sp+480
    ccCoord *coord;                          // s0
    float circlePos[4];                      // sp+288
    float p[4];                              // sp+272
    float rot[4];                            // sp+256
    unsigned char direc;                     // a1
    int exit;                                // s0
    int r;                                   // sp+172
    int k;                                   // fp
    // TODO
}
#endif

/*
================
DUNGEON::SetAllGim
================
*/
#ifdef NON_MATCHING // 005bb340 SetAllGim__7DUNGEONFi
void DUNGEON::SetAllGim( int idx )
{
    float ofs[4];                            // sp+240
    // ccSubstSearchResult result4;             // sp+760
    // ccSubstSearchResult result3;             // sp+752
    // ccSubstSearchResult result2;             // sp+744
    // ccSubstSearchResult result;              // sp+736
    ccCoord *coord;                          // s3
    float m[4][4];                           // sp+176
    float dirc[4];                           // sp+160
    float tmp2[4];                           // sp+144
    float tmp[4];                            // sp+128
    float circlePos[4];                      // sp+112
    float p[4];                              // sp+96
    float rot[4];                            // sp+80
    int i;                                   // s2
    // TODO
}
#endif

/*
================
DUNGEON::MakeRoom
================
*/
#ifdef NON_MATCHING // 005bcbb0 MakeRoom__7DUNGEONFP8ROOMDATAP9ROOM_INFOi
void DUNGEON::MakeRoom( ROOMDATA *roomdata, ROOM_INFO *info, int num )
{
    ccCoord *coord;                          // s2
    // ccCoord *coord;                          // s2 (listed again: an inner block's local of the same name)
    char * symroom[10];                      // sp+352
    // ccSubstSearchResult result3;             // sp+392
    float blocksize;                         // sp+400
    char name[128];                          // sp+224
    float circlePos[4];                      // sp+208
    float p[4];                              // sp+192
    float rot[4];                            // sp+176
    unsigned char direc;                     // a0
    int ret;                                 // v0
    int roomsize;                            // s2
    int idx;                                 // v0
    int exit;                                // v0
    int r;                                   // s5
    int k;                                   // s7
    // TODO
}
#endif

/*
================
DUNGEON::MakeRealMap
================
*/
#ifdef NON_MATCHING // 005be020 MakeRealMap__7DUNGEONFv
void DUNGEON::MakeRealMap()
{
    int roomsize;                            // t0
    int door;                                // a3
    int k;                                   // v0
    int j;                                   // a1
    int i;                                   // a2
    // TODO
}
#endif

/*
================
DUNGEON::SetIDOL
================
*/
#ifdef NON_MATCHING // 005be750 SetIDOL__7DUNGEONFv
void DUNGEON::SetIDOL()
{
    int id;                                  // a1
    ROOMDATA *roomdata;                      // v0
    float rot;                               // sp+156
    ccEntryParam param;                      // sp+48
    int i;                                   // v0
    // TODO
}
#endif

/*
================
DUNGEON::SetItemBox
================
*/
#ifdef NON_MATCHING // 005beb30 SetItemBox__7DUNGEONFv
void DUNGEON::SetItemBox()
{
    BLOCKOBJECT_INFO info;                   // sp+464
    int paramTbl[53];                        // sp+240
    float dmy[4];                            // sp+224
    ccEntryParam param;                      // sp+128
    int cnt;                                 // v0
    int idx;                                 // v0
    int i;                                   // v0
    // TODO
}
#endif

/*
================
DUNGEON::SetMagicCircle
================
*/
#ifdef NON_MATCHING // 005bf590 SetMagicCircle__7DUNGEONFv
void DUNGEON::SetMagicCircle()
{
    float dmy[4];                            // sp+160
    ccEntryParam param;                      // sp+64
    int i;                                   // v0
    // TODO
}
#endif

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
        if ( !coord->parent )
        {
            sceVu0CopyMatrix( coord->lwMatrix, coord->matrix );
            coord->matCalcSW = 0;
        }
        else
        {
            coord->_SetLWMatrix();
        }
        if ( !coord->parent )
        {
            sceVu0CopyMatrix( coord->lwMatrix, coord->matrix );
            coord->matCalcSW = 0;
        }
        else
        {
            coord->_SetLWMatrix();
        }
        sceVu0CopyVector( entryPos, coord->lwMatrix[3] );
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
#ifdef NON_MATCHING // 005c0110 MakeFloor__7DUNGEONFv
void DUNGEON::MakeFloor()
{
    int cnt;                                 // fp
    FOOT * foot[15];                         // sp+160
    unsigned char rDirec[4];                 // sp+236
    unsigned char direc[4];                  // sp+232
    int flag;                                // s6
    int d;                                   // a0
    int result;                              // v0
    int roomNum;                             // s2
    int k;                                   // s1
    int j;                                   // s1
    int i;                                   // s0
    // TODO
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
#ifdef NON_MATCHING // 005c1440 SetClutList__7DUNGEONFPc
void DUNGEON::SetClutList( char *add )
{
    char clutname[128];                      // sp+1072
    char * clutlist4[40];                    // sp+912
    char * clutlist3[42];                    // sp+736
    char * clutlist2[37];                    // sp+576
    char * clutlist1[62];                    // sp+320
    char * clutlist0[52];                    // sp+112
    char *clutlist;                          // s2
    int num;                                 // s1
    int i;                                   // s0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 005c1980 DeleteRoom__7DUNGEONFii
void DUNGEON::DeleteRoom( int lvl, int idx )
{
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::SetRoom
================
*/
#ifdef NON_MATCHING // 005c1ca0 SetRoom__7DUNGEONFii
void DUNGEON::SetRoom( int lvl, int idx )
{
    float blocksize;                         // sp+272
    char * symroom[10];                      // sp+224
    float rpos[4];                           // sp+208
    float rot[4];                            // sp+192
    float p[4];                              // sp+176
    ROOMDATA *roomdata;                      // v0
    float amb[4];                            // sp+160
    float ambient[4];                        // sp+144
    int ret;                                 // v0
    int i;                                   // s0
    // TODO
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
#ifdef NON_MATCHING // 005c3ad0 SetAnmObject__7DUNGEONFii
void DUNGEON::SetAnmObject( int lvl, int idx )
{
    char * anmName[4];                       // sp+304
    char * serachName[4];                    // sp+288
    ccCoord *coord;                          // s2
    // ccSubstSearchResult result;              // sp+328
    float m[4][4];                           // sp+224
    float rot[4];                            // sp+208
    float dmy[4];                            // sp+192
    float p[4];                              // sp+176
    int k;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::SetWater
================
*/
#ifdef NON_MATCHING // 005c3f30 SetWater__7DUNGEONFii
void DUNGEON::SetWater( int lvl, int idx )
{
    float firePos[4];                        // sp+272
    char * waterObjName[10];                 // sp+224
    char * waterAnmName[10];                 // sp+176
    ccObj *obj;                              // s0
    float mat[4][4];                         // sp+112
    ccCoord *coord;                          // v0
    // ccSubstSearchResult result;              // sp+296
    float p[4];                              // sp+96
    int i;                                   // s3
    // TODO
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

/*
================
DUNGEON::SetLight
================
*/
#ifdef NON_MATCHING // 005c4560 SetLight__7DUNGEONFii
void DUNGEON::SetLight( int lvl, int idx )
{
    ccCoord *coord;                          // v0
    // ccSubstSearchResult result;              // sp+816
    unsigned int color;                      // v0
    int cnt;                                 // s2
    int j;                                   // v0
    int i;                                   // s1
    // TODO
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
#ifdef NON_MATCHING // 005c70c0 SetObject__7DUNGEONFii
void DUNGEON::SetObject( int lvl, int idx )
{
    ccCoord *coord;                          // s2
    // ccSubstSearchResult result;              // sp+312
    float m[4][4];                           // sp+240
    float rot[4];                            // sp+224
    float dmy[4];                            // sp+208
    float p[4];                              // sp+192
    int k;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::SetDoor
================
*/
#ifdef NON_MATCHING // 005c7c30 SetDoor__7DUNGEONFii
void DUNGEON::SetDoor( int lvl, int idx )
{
    int minB;                                // a0
    int minA;                                // v1
    float gDist[4];                          // sp+368
    BLOCKOBJECT_INFO info;                   // sp+400
    float doorPos[4][4];                     // sp+304
    float nxtRoomPos[4];                     // sp+288
    EDITDUNGEON *now;                        // v0
    char * doorname[1];                      // sp+412
    unsigned char flag;                      // v0
    float m[4][4];                           // sp+224
    float rot[4];                            // sp+208
    float p[4];                              // sp+192
    ccCoord *coord;                          // s6
    // ccSubstSearchResult result;              // sp+392
    int j;                                   // s4
    int i;                                   // s3
    // TODO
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
#ifdef NON_MATCHING // 005c8820 OpenDoor__7DUNGEONFii
void DUNGEON::OpenDoor( int lvl, int idx )
{
    EDITDUNGEON *now;                        // v0
    char * doorname[1];                      // sp+284
    unsigned char flag;                      // v0
    float m[4][4];                           // sp+208
    float rot[4];                            // sp+192
    float p[4];                              // sp+176
    ccCoord *coord;                          // s6
    // ccSubstSearchResult result;              // sp+272
    int j;                                   // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::CloseDoor
================
*/
#ifdef NON_MATCHING // 005c8f50 CloseDoor__7DUNGEONFii
void DUNGEON::CloseDoor( int lvl, int idx )
{
    char * doorname[1];                      // sp+284
    float m[4][4];                           // sp+208
    float rot[4];                            // sp+192
    float p[4];                              // sp+176
    ccCoord *coord;                          // s6
    // ccSubstSearchResult result;              // sp+272
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::RoomSelect
================
*/
#ifdef NON_MATCHING // 005c95c0 RoomSelect__7DUNGEONFPfii
void DUNGEON::RoomSelect( float *nxt, int floor, int block )
{
    float m[4][4];                           // sp+160
    // ccSubstSearchResult result;              // sp+232
    float rot[4];                            // sp+144
    float lp[4];                             // sp+128
    float dmy[4];                            // sp+112
    float p[4];                              // sp+96
    ccCoord *coord;                          // s3
    int ret;                                 // v0
    // TODO
}
#endif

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
        if ( !coord->parent )
        {
            sceVu0CopyMatrix( coord->lwMatrix, coord->matrix );
            coord->matCalcSW = 0;
        }
        else
        {
            coord->_SetLWMatrix();
        }
        sceVu0CopyVector( p, coord->lwMatrix[3] );
        if ( dist > ccGetDist( now, p ) )
        {
            dist = ccGetDist( now, p );
            sceVu0CopyVector( doorPos, p );
        }
    }
    sceVu0CopyVector( nxt, doorPos );
    return 1;
}

/*
================
DUNGEON::GotoNextRoom
================
*/
#ifdef NON_MATCHING // 005c9e10 GotoNextRoom__7DUNGEONFPfPf
int DUNGEON::GotoNextRoom( float *nxt, float *now )
{
    ccDummyPosRotChunk *dmyPosRot;           // v0
    float blocksize;                         // sp+208
    unsigned char direc;                     // v0
    unsigned char next;                      // v0
    unsigned char here;                      // v0
    int ret;                                 // v0
    ROOMDATA *roomdata;                      // v0
    ccCoord *coord;                          // s1
    float dmy[4];                            // sp+192
    float p[4];                              // sp+176
    float rot[4];                            // sp+160
    // TODO
}
#endif

/*
================
DUNGEON::DrawMap
================
*/
#ifdef NON_MATCHING // 005cc160 DrawMap__7DUNGEONFv
void DUNGEON::DrawMap()
{
    ccEntryObj *temp;                        // s3
    float d[4];                              // sp+160
    int alpha;                               // s7
    unsigned char *texp;                     // v0
    ccTexChunk *tex;                         // v0
    float p[4];                              // sp+144
    int ty;                                  // v0
    int tx;                                  // s2
    int idol;                                // s6
    int sy;                                  // s5
    int sx;                                  // s1
    int y;                                   // a3
    int x;                                   // s0
    int k;                                   // a0
    int j;                                   // v1
    int i;                                   // v0
    static float alpharate;                         // 0x00378d80
    static float r;                                 // 0x00378d78
    // (MW's init guard for a function static: compiler-made)
    // signed char init;                        // 0x00378d7c (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
DUNGEON::MoveDoor
================
*/
#ifdef NON_MATCHING // 005cd3d0 MoveDoor__7DUNGEONFi
void DUNGEON::MoveDoor( int here )
{
    float n[4];                              // sp+96
    ccObj *obj;                              // s1
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::MakeMiniMap
================
*/
#ifdef NON_MATCHING // 005cd850 MakeMiniMap__7DUNGEONFi
int DUNGEON::MakeMiniMap( int here )
{
    float n[4];                              // sp+224
    float p3[4];                             // sp+208
    float p2[4];                             // sp+192
    float p[4];                              // sp+176
    float length;                            // sp+240
    float y;                                 // $f1
    float x;                                 // $f20
    int step;                                // s3
    int sy;                                  // s2
    int sx;                                  // s1
    int ret;                                 // v0
    int j;                                   // fp
    int i;                                   // s0
    // TODO
}
#endif

/*
================
DUNGEON::DrawEff
================
*/
#ifdef NON_MATCHING // 005cdee0 DrawEff__7DUNGEONFv
void DUNGEON::DrawEff()
{
    int flag;                                // v0
    int i;                                   // s0
    // TODO
}
#endif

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
#ifdef NON_MATCHING // 005ce3d0 DrawBG__7DUNGEONFi
void DUNGEON::DrawBG( int here )
{
    ccMaterial *mat;                         // s0
    float scale[4];                          // sp+96
    float rot[4];                            // sp+80
    float BGPos[4];                          // sp+64
    static float rot2[4];                           // 0x00696c00
    static float rot3[4];                           // 0x00696c10
    static float v;                                 // 0x00378d90
    // (MW's init guard for a function static: compiler-made)
    static float v2;                                // 0x00378d98
    // signed char init;                        // 0x00378d94 (listed again: an inner block's local of the same name)
    // TODO
}
#endif

/*
================
DUNGEON::Draw
================
*/
#ifdef NON_MATCHING // 005ce930 Draw__7DUNGEONFv
void DUNGEON::Draw()
{
    unsigned int bgcol;                      // v0
    unsigned char *texp;                     // v0
    ccTexChunk *tex;                         // v0
    int here;                                // s3
    float postmp[4];                         // sp+224
    int pos2d[4];                            // sp+208
    float n[4];                              // sp+192
    float p3[4];                             // sp+176
    float p2[4];                             // sp+160
    float p[4];                              // sp+144
    float rot[4];                            // sp+128
    int ret;                                 // v0
    int yp;                                  // v0
    int xp;                                  // v0
    int k;                                   // v1
    int j;                                   // v0
    int i;                                   // s2
    // TODO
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
#ifdef NON_MATCHING // 005cf260 ShowMap__7DUNGEONFv
int DUNGEON::ShowMap()
{
    unsigned char *texp;                     // v0
    ccTexChunk *tex;                         // v0
    int here;                                // s2
    float n[4];                              // sp+160
    float p3[4];                             // sp+144
    float p2[4];                             // sp+128
    float p[4];                              // sp+112
    float rot[4];                            // sp+96
    int k;                                   // a0
    int j;                                   // v1
    int i;                                   // v0
    int now;                                 // s1
    // TODO
}
#endif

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


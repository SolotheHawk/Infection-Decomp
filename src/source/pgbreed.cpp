// pgbreed.cpp -- ccPGuso: the dungeon-town guso that grows from the food it is given

#include "source/pgbreed.h"
#include <math.h>
#include <stdlib.h>
#include "system/libcc3d.h"
#include "system/system.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/hit.h"
#include "source/filelib.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/roottown.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libccs2.h"
#include "system/libhit.h"

static char *pgAnmTblA[5] =
{
    "ANM_cdganut0",
    "ANM_cdganut1",
    "ANM_cdgaeat0",
    "ANM_cdgawal0",
    "ANM_cdgaevo0",
};

static char *pgAnmTblB[5] =
{
    "ANM_cdgbnut0",
    "ANM_cdgbnut1",
    "ANM_cdgbeat0",
    "ANM_cdgbwal0",
    "ANM_cdgbevo0",
};

static char *pgAnmTbl0[4] =
{
    "ANM_cdg0nut0",
    "ANM_cdg0nut1",
    "ANM_cdg0run0",
    "ANM_cdg0wal0",
};

static char *pgAnmTbl2[4] =
{
    "ANM_cdg2nut0",
    "ANM_cdg2nut1",
    "ANM_cdg2run0",
    "ANM_cdg2wal0",
};

static char *pgAnmTbl3[4] =
{
    "ANM_cdg3nut0",
    "ANM_cdg3nut1",
    "ANM_cdg3run0",
    "ANM_cdg3wal0",
};

static char *pgAnmTbl4[4] =
{
    "ANM_cdg4nut0",
    "ANM_cdg4nut1",
    "ANM_cdg4run0",
    "ANM_cdg4wal0",
};

static char *pgAnmTbl5[4] =
{
    "ANM_cdg5nut0",
    "ANM_cdg5nut1",
    "ANM_cdg5run0",
    "ANM_cdg5wal0",
};

static char *pgAnmTbl6[4] =
{
    "ANM_cdg6nut0",
    "ANM_cdg6nut1",
    "ANM_cdg6run0",
    "ANM_cdg6wal0",
};

static char *pgAnmTbl7[4] =
{
    "ANM_cdg7nut0",
    "ANM_cdg7nut1",
    "ANM_cdg7run0",
    "ANM_cdg7wal0",
};

static char *pgAnmTbl8[4] =
{
    "ANM_cdg8nut0",
    "ANM_cdg8nut1",
    "ANM_cdg8run0",
    "ANM_cdg8wal0",
};

static char *pgAnmTbl9[4] =
{
    "ANM_cdg9nut0",
    "ANM_cdg9nut1",
    "ANM_cdg9run0",
    "ANM_cdg9wal0",
};

static char **pgAnmPtr[4] =
{
    pgAnmTblA,
    pgAnmTblA,
    pgAnmTblB,
    pgAnmTblB,
};

static char **pgAnmPtrAdult[9] =
{
    pgAnmTbl0,
    pgAnmTbl2,
    pgAnmTbl3,
    pgAnmTbl4,
    pgAnmTbl5,
    pgAnmTbl6,
    pgAnmTbl7,
    pgAnmTbl8,
    pgAnmTbl9,
};

static char *ccsTblPG[9] =
{
    "cdogbod0",
    "cdogbod2",
    "cdogbod3",
    "cdogbod4",
    "cdogbod5",
    "cdogbod6",
    "cdogbod7",
    "cdogbod8",
    "cdogbod9",
};

static char *markerTbl1[4] =
{
    "DMY_marker34",
    "DMY_marker35",
    "DMY_marker36",
    0,
};

static char *markerTbl2[4] =
{
    "DMY_marker27",
    "DMY_marker26",
    "DMY_marker30",
    0,
};

static char *markerTbl3[4] =
{
    "DMY_marker118",
    "DMY_marker119",
    "DMY_marker120",
    0,
};

static char *markerTbl4[4] =
{
    "DMY_marker01",
    "DMY_marker02",
    "DMY_marker03",
    0,
};

static char *markerTblAdult[4] =
{
    "DMY_cdog0",
    "DMY_cdog1",
    "DMY_cdog2",
    0,
};

// each town's marker tables: a chibi guso's and an adult's
static char **markPosTbl[4][2] =
{
    { markerTbl1, markerTblAdult },
    { markerTbl2, markerTblAdult },
    { markerTbl3, markerTblAdult },
    { markerTbl4, markerTblAdult },
};

// the values each town's adult guso is judged against
static GROWTH_PARAM adultGusoParam[4] =
{
    { 0, 30, 10, 5, 20, 15, 5, { 0, 0, 0 }, 0 },
    { 0, 40, 20, 10, 15, 15, 5, { 0, 0, 0 }, 0 },
    { 0, 40, 15, 15, 5, 20, 10, { 0, 0, 0 }, 0 },
    { 0, 40, 10, 15, 5, 15, 20, { 0, 0, 0 }, 0 },
};

static char pgSizeParam[4][4] =
{
    { 5, 10, 20, 30 },
    { 7, 15, 25, 40 },
    { 7, 15, 25, 40 },
    { 7, 15, 25, 40 },
};

FOOD_PARAM foodTbl[16] =
{
    { 2, 0, 0, 0, 0, 0 },
    { 1, 0, 4, -4, -2, -1 },
    { 1, 4, 3, -3, 0, 1 },
    { 1, 1, 5, -2, -1, 2 },
    { 1, 3, 1, -1, 1, 0 },
    { 1, 2, 2, 0, 2, 4 },
    { 1, -1, 0, 1, 3, 5 },
    { 1, -2, -1, 2, 0, 3 },
    { 1, -3, -2, 3, 5, 0 },
    { 1, -4, -3, 0, -3, -3 },
    { 1, 5, 0, 4, -4, -4 },
    { 1, 0, -4, 5, 4, -2 },
    { 2, -3, -1, 3, 2, 1 },
    { 2, -1, -3, 1, 2, 3 },
    { 2, 3, 1, 0, -1, -3 },
    { 2, 1, 3, 0, -3, -1 },
};

static char needFoodTbl1[5][4] =
{
    { 2, 4, 10, 14 },
    { 1, 2, 3, 15 },
    { 8, 10, 11, 12 },
    { 6, 8, 11, 5 },
    { 5, 6, 7, 13 },
};

static char needFoodTbl2[5][4] =
{
    { 7, 8, 9, 12 },
    { 8, 9, 11, 13 },
    { 1, 2, 3, 1 },
    { 1, 9, 10, 15 },
    { 9, 10, 11, 14 },
};

static float camPosDef[4][4] =
{
    { -2006.958f, -5058.859f, 152.4267f, 1.0f },
    { -2981.531f, -3324.147f, 179.4688f, 1.0f },
    { 97.25f, -7202.98f, -154.41f, 1.0f },
    { 1095.294f, -3130.975f, 156.6264f, 1.0f },
};

static float camViewDef[4][4] =
{
    { -2110.715f, -5543.461f, 86.13396f, 1.0f },
    { -3466.502f, -3421.387f, 106.3407f, 1.0f },
    { 47.26f, -7683.18f, -284.44f, 1.0f },
    { 846.3719f, -2705.281f, 74.02788f, 1.0f },
};

static float inuPos[4][4] =
{
    { -2021.7f, -5459.25f, 0.0f, 1.0f },
    { -3536.7f, -3600.25f, 2.0f, 1.0f },
    { 93.3f, -7669.33f, -337.99f, 1.0f },
    { 848.56f, -2826.16f, 2e+01f, 1.0f },
};

static float playerPos[4][4] =
{
    { -2088.34f, -5257.87f, 0.0f, 1.0f },
    { -3486.2f, -3325.04f, 2.0f, 1.0f },
    { -10.38f, -7470.14f, -337.99f, 1.0f },
    { 1008.81f, -2881.62f, 0.0f, 1.0f },
};

static char *pgChatTbl[16] =
{
    "I wanna eat some Grunt Mints oink!",
    "I wanna eat Twilight Onions oink!",
    "I wanna eat Snaky Cactus oink!",
    "I wanna eat Oh No Melon oink!",
    "I wanna eat Cordyceps oink!",
    "I wanna eat White Cherries oink!",
    "I wanna eat Root Vegetables oink!",
    "I wanna eat La Pumpkins oink!",
    "I wanna eat Mushrooms oink!",
    "I wanna eat Mandragoras oink!",
    "I wanna eat Piney Apples oink!",
    "I wanna eat Immature Eggs oink!",
    "I wanna eat Bear Cat Eggs oink!",
    "I wanna eat Invisible Eggs oink!",
    "I wanna eat Bloody Eggs oink!",
    "I wanna eat Golden Eggs oink!",
};

static ccFileList chibiFileList[4] =
{
    { 11, "cdogboda.ccs" },
    { 11, "cdogbodb.ccs" },
    { 11, "cdogbod0.ccs" },
    { -1, 0 },
};

static ccPGuso *pgPtr;    // the guso whose motion note is being processed

// invented names: an adult guso's motions and a town's markers (retail
// computes the index on its own before the table, as a call does)
static inline char **GetAdultAnmTbl( int type )
{
    return pgAnmPtrAdult[type];
}

static inline char **GetMarkPos( int town )
{
    return markPosTbl[town][0];
}

// invented name: a town's guso in the save data (retail reads the town, then
// saveData, then indexes, as a call through a helper does)
static inline GROWTH_PARAM *GetTownGrowth( ccSaveData *data, int town )
{
    return &data->growth[town];
}

// invented name: a character speaks in the chat (retail reads the message
// before ccChat)
static inline void ccOpenChat( ccChar *c, char *m )
{
    ccChat->OpenChat( c, m );
}

// invented name: whether each of the guso's values is close to the adult's
// (retail computes all five differences first, then tests them)
static inline void JudgeGrowth( short *judge, GROWTH_PARAM *adult,
                                GROWTH_PARAM *now )
{
    short pure;
    short iq;
    short cruel;
    short crooked;
    short smell;

    smell = adult->smell - now->smell;
    crooked = adult->crooked - now->crooked;
    cruel = adult->cruel - now->cruel;
    iq = adult->iq - now->iq;
    pure = adult->pure - now->pure;

    if ( smell >= -7 && smell < 8 )
    {
        judge[0] = 1;
    }
    else
    {
        judge[0] = 0;
    }
    if ( crooked >= -7 && crooked < 8 )
    {
        judge[1] = 1;
    }
    else
    {
        judge[1] = 0;
    }
    if ( cruel >= -7 && cruel < 8 )
    {
        judge[2] = 1;
    }
    else
    {
        judge[2] = 0;
    }
    if ( iq >= -7 && iq < 8 )
    {
        judge[3] = 1;
    }
    else
    {
        judge[3] = 0;
    }
    if ( pure >= -7 && pure < 8 )
    {
        judge[4] = 1;
    }
    else
    {
        judge[4] = 0;
    }
}

// invented name: the magnitude of a short
static inline short ccAbsShort( short v )
{
    if ( v < 0 )
    {
        return -v;
    }
    return v;
}

// invented name: counts one more of a kind of guso raised, up to 10000
static inline void CountInu( ccSaveData *data, int n )
{
    data->inuCount[n]++;
    if ( data->inuCount[n] > 10000 )
    {
        data->inuCount[n] = 10000;
    }
}

// invented name: places a character
static inline void SetCharPos( ccChar *c, float *p )
{
    sceVu0CopyVector( c->pos, p );
}

// invented name: turns the player and the guso to each other
static inline void FaceEachOther( ccPGuso *inu )
{
    float dirc[4];
    float heading;

    heading = ccGetDirc0( playerPos[inu->discNum], inuPos[inu->discNum] );
    sceVu0CopyVector( dirc, plw.pw->dirc );
    dirc[2] = heading;
    sceVu0CopyVector( plw.pw->dirc, dirc );
    heading = ccGetDirc0( inuPos[inu->discNum], playerPos[inu->discNum] );
    sceVu0CopyVector( dirc, inu->dirc );
    dirc[2] = heading;
    sceVu0CopyVector( inu->dirc, dirc );
}

static void ccDestPGuso( ccEntryObj *obj );
static void dogAction( ccChar *p );
static void dogAction2( ccChar *p );
static void dogActionAdult( ccChar *p );
static void inuCheckNote( ccAnmNote *note );

/*
================
ccAddRequestFileListInu
================
*/
void ccAddRequestFileListInu()
{
    switch ( game->town )
    {
    case 0:
        break;

    case 1:
        ccAddFileList( chibiFileList );
        ccAddFileListName( 11, "cdogbod2.ccs" );
        ccAddFileListName( 11, "cdogbod3.ccs" );
        break;

    case 2:
        ccAddFileList( chibiFileList );
        ccAddFileListName( 11, "cdogbod4.ccs" );
        ccAddFileListName( 11, "cdogbod5.ccs" );
        break;

    case 3:
        ccAddFileList( chibiFileList );
        ccAddFileListName( 11, "cdogbod6.ccs" );
        ccAddFileListName( 11, "cdogbod7.ccs" );
        break;

    case 4:
        ccAddFileList( chibiFileList );
        ccAddFileListName( 11, "cdogbod8.ccs" );
        ccAddFileListName( 11, "cdogbod9.ccs" );
        break;
    }
}

/*
================
ccRegisterInu
================
*/
void ccRegisterInu()
{
    int i;
    GROWTH_PARAM *gp;

    gp = GetTownGrowth( saveData, game->GetTown() );
    switch ( game->town )
    {
    case 0:
        break;

    case 1:
        ccRegisterNpc( 141 );
        ccRegisterNpc( 142 );
        ccRegisterNpc( 143 );
        ccRegisterNpc( 144 );
        for ( i = 0; i < 3; i++ )
        {
            if ( gp->type[i] )
            {
                switch ( i )
                {
                case 0:
                    ccRegisterNpc( 145 );
                    break;

                case 1:
                    ccRegisterNpc( 146 );
                    break;

                case 2:
                    ccRegisterNpc( 147 );
                    break;
                }
            }
        }
        if ( gp->level == 4 )
        {
            ccRegisterNpc( 154 );
        }
        switch ( gp->level )
        {
        case 0:
            ccRegisterNpc( 154 );
            break;

        case 1:
            ccRegisterNpc( 155 );
            break;

        case 2:
            ccRegisterNpc( 156 );
            break;

        case 3:
            ccRegisterNpc( 157 );
            break;
        }
        ccRegisterNpc( 10 );
        break;

    case 2:
        for ( i = 0; i < 3; i++ )
        {
            if ( gp->type[i] )
            {
                switch ( i )
                {
                case 0:
                    ccRegisterNpc( 145 );
                    break;

                case 1:
                    ccRegisterNpc( 148 );
                    break;

                case 2:
                    ccRegisterNpc( 149 );
                    break;
                }
            }
        }
        if ( gp->level == 4 )
        {
            ccRegisterNpc( 154 );
        }
        switch ( gp->level )
        {
        case 0:
            ccRegisterNpc( 154 );
            break;

        case 1:
            ccRegisterNpc( 155 );
            break;

        case 2:
            ccRegisterNpc( 156 );
            break;

        case 3:
            ccRegisterNpc( 157 );
            break;
        }
        ccRegisterNpc( 16 );
        break;

    case 3:
        for ( i = 0; i < 3; i++ )
        {
            if ( gp->type[i] )
            {
                switch ( i )
                {
                case 0:
                    ccRegisterNpc( 145 );
                    break;

                case 1:
                    ccRegisterNpc( 150 );
                    break;

                case 2:
                    ccRegisterNpc( 151 );
                    break;
                }
            }
        }
        if ( gp->level == 4 )
        {
            ccRegisterNpc( 154 );
        }
        switch ( gp->level )
        {
        case 0:
            ccRegisterNpc( 154 );
            break;

        case 1:
            ccRegisterNpc( 155 );
            break;

        case 2:
            ccRegisterNpc( 156 );
            break;

        case 3:
            ccRegisterNpc( 157 );
            break;
        }
        ccRegisterNpc( 22 );
        break;

    case 4:
        for ( i = 0; i < 3; i++ )
        {
            if ( gp->type[i] )
            {
                switch ( i )
                {
                case 0:
                    ccRegisterNpc( 145 );
                    break;

                case 1:
                    ccRegisterNpc( 152 );
                    break;

                case 2:
                    ccRegisterNpc( 153 );
                    break;
                }
            }
        }
        if ( gp->level == 4 )
        {
            ccRegisterNpc( 154 );
        }
        switch ( gp->level )
        {
        case 0:
            ccRegisterNpc( 154 );
            break;

        case 1:
            ccRegisterNpc( 155 );
            break;

        case 2:
            ccRegisterNpc( 156 );
            break;

        case 3:
            ccRegisterNpc( 157 );
            break;
        }
        ccRegisterNpc( 28 );
        break;
    }
}

/*
================
ccEntryChibiGuso
================
*/
ccChar *ccEntryChibiGuso( ccEntry *ent )
{
    ccPGuso *inu;

    inu = new ccPGuso( ent );
    return inu;
}

/*
================
ccPGuso::ccPGuso
================
*/
ccPGuso::ccPGuso( ccEntry *ent )
{
    ccDummyPosChunk *dmy;
    ccEntryParam *lep;

    lep = ent->ep;
    ccEntryParamCopy( &entParam, lep );
    sceVu0CopyVector( pos, lep->pos );
    sceVu0CopyVector( dirc, lep->dirc );
    inuID = lep->id;
    if ( inuID > 153 )
    {
        affectFunc = dogAction;
    }
    else
    {
        affectFunc = dogAction2;
    }
    SetBaseParam( ccGetNpcParam( inuID ) );
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 65.0f;
    bodyHit.height = 60.0f;
    bodyHit.type = 2;
    bodyHit.HitEnable();
    gSaveParam = GetTownGrowth( saveData, game->GetTown() );
    grow = *gSaveParam;
    if ( inuID > 153 )
    {
        anmTbl = pgAnmPtr[grow.level];
    }
    else
    {
        anmTbl = GetAdultAnmTbl( inuID - 145 );
    }
    ccsc = ent->ccsc;
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_trall", 0 ) );
    ccscB = ccStream::GetCCSAdrs( "cdogbodb" );
    clumpB = new ccClump( (ccClumpChunk *)ccscB->GetChunkAdrsF( "CMP_trall", 0 ) );
    anmNum = 0;
    anm = new ccAnm;
    anmB = new ccAnm;
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[anmNum], 0 ), 0 );
    anm->SetNoteProcess( inuCheckNote );
    anmB->SetAnm( (ccAnmChunk *)ccscB->GetChunkAdrsF( pgAnmTblB[anmNum], 0 ), 0 );
    anmB->SetNoteProcess( inuCheckNote );
    actChange = -1;
    actProcess = 0;
    bodyHitFlag = 0;
    bodyHitCnt = 0;
    actCnt = 0;
    if ( inuID > 153 )
    {
        markPos = GetMarkPos( game->town - 1 );
        markPosRes = markPos;
        markPos++;
        dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( *markPos );
        sceVu0CopyVector( nextPos, dmy->pos );
        dirc[2] = ccGetDirc( pos, nextPos );
        actNum = actNumOld = 3;
        switch ( grow.level )
        {
        case 0:
            pgScale = 1.0f;
            break;

        case 1:
            pgScale = 1.5f;
            break;

        case 2:
            pgScale = 1.0f;
            break;

        case 3:
            pgScale = 1.2f;
            break;
        }
    }
    else
    {
        actNum = actNumOld = 9;
        pgScale = 1.0f;
    }
    camFlag = 0;
    delFlag = 0;
    scale[0] = pgScale;
    scale[1] = pgScale;
    scale[2] = pgScale;
    scale[3] = 1.0f;
    growthNum = 0;
    msgNum = 0;
    adultType = -1;
    dmylevel = grow.level;
    evoflag = 0;
    exist = 0;
    chatcnt = 0;
    chatFlag = 0;
    foodMode = 0;
    switch ( game->town )
    {
    case 1:
        discNum = 0;
        break;

    case 2:
        discNum = 1;
        break;

    case 3:
        discNum = 2;
        break;

    case 4:
        discNum = 3;
        break;
    }
    selFood = 0;
    testScale = 1.0f;
    pgPtr = this;
    gpSub[0] = adultGusoParam[0].smell - grow.smell;
    gpSub[1] = adultGusoParam[0].crooked - grow.crooked;
    gpSub[2] = adultGusoParam[0].cruel - grow.cruel;
    gpSub[3] = adultGusoParam[0].iq - grow.iq;
    gpSub[4] = adultGusoParam[0].pure - grow.pure;
    destFunc = ccDestPGuso;
}

/*
================
ccDestPGuso
================
*/
static void ccDestPGuso( ccEntryObj *obj )
{
    ccPGuso *pg;

    pg = (ccPGuso *)obj;
    delete pg->anmB;
    delete pg->clumpB;
    if ( pg->delFlag )
    {
        delete pg->anmC;
        delete pg->clumpC;
    }
}

/*
================
ccPGuso::main
================
*/
unsigned char ccPGuso::main()
{
    ccTransPosW2P( posP, pos );
    ccTransPosP2W( pos, posP );
    switch ( actNum )
    {
    case 0:
        switch ( actProcess )
        {
        case 0:
            changeAnmPG( 0, grow.level );
            actProcess++;
            break;
        }
        ccSetDirc( &dirc[2], plDirc, 64 );
        break;

    case 2:
        switch ( actProcess )
        {
        case 0:
            if ( anmNum )
            {
                changeAnmPG( 0, grow.level );
            }
            actProcess++;
            break;
        }
        ccSetDirc( &dirc[2], plDirc, 64 );
        break;

    case 3:
        move();
        if ( actNum == 3 )
        {
            switch ( actProcess )
            {
            case 0:
                changeAnmPG( 3, grow.level );
                actProcess++;
                actNumOld = actNum;
                break;
            }
            testDisp();
        }
        break;

    case 1:
        switch ( actProcess )
        {
        case 0:
            if ( actNum != actNumOld )
            {
                changeAnmPG( 0, grow.level );
            }
            actProcess++;
            actNumOld = actNum;
            break;
        }
        if ( actCnt > 150 )
        {
            actNum = 3;
            actProcess = 0;
            actCnt = 0;
        }
        else
        {
            actCnt++;
        }
        break;

    case 4:
        testDisp();
        break;

    case 6:
        switch ( actProcess )
        {
        case 0:
            changeAnmPG( 2, dmylevel );
            actProcess++;
            actNumOld = actNum;
            break;

        case 1:
        {
            ccAnm *anmNow;

            moveCam();
            if ( grow.level < 2 )
            {
                anmNow = anm;
            }
            else
            {
                anmNow = anmB;
            }
            if ( anmNow->frameNow == 110 || anmNow->frameNow == 115 || anmNow->frameNow == 120 )
            {
                burpEff();
            }
            if ( anmNow->frameNow >= 130 )
            {
                actProcess = 3;
                paramCalc();
            }
            break;
        }

        case 2:
            evoAct();
            break;

        case 3:
            growthNum = 0;
            ccSetDist( &camView[0], camViewDef[discNum][0], 0.1f );
            ccSetDist( &camView[1], camViewDef[discNum][1], 0.1f );
            ccSetDist( &camView[2], camViewDef[discNum][2], 0.1f );
            cameraSetView( camView, camID );
            chatFlag = 1;
            break;

        case 4:
            break;
        }
        testDisp();
        break;

    case 7:
        evoActAdult();
        break;

    case 9:
        adultMain();
        return 0;
    }
    sceVu0CopyVector( bodyHit.pos, pos );
    if ( bodyHit.CollisionDetection() )
    {
        sceVu0AddVector( pos, pos, bodyHit.offset );
        sceVu0AddVector( posP, posP, bodyHit.offset );
        sceVu0CopyVector( bodyHit.pos, pos );
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else
    {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }
    if ( !evoflag )
    {
        worldman->SetActiveLayer( 5 );
        switch ( dmylevel )
        {
        case 0:
        case 1:
            anm->Animate();
            anm->SetMatrix_PosRotZYXScale( pos, dirc, scale );
            anm->NoteProcess();
            Draw();
            break;

        case 2:
        case 3:
            anmB->Animate();
            anmB->SetMatrix_PosRotZYXScale( pos, dirc, scale );
            anmB->NoteProcess();
            if ( hitAttribute & 0x40000 )
            {
                float amb[4];
                float ambs[4];

                ccDrawEnv::active->GetAmbient( amb );
                ambs[0] = amb[0];
                ambs[1] = amb[1];
                ambs[2] = amb[2];
                ccDrawEnv::active->SetAmbient( ambs );
                worldman->SleepDistantLight();
                anmB->Draw();
                worldman->AwakeDistantLight();
                ccDrawEnv::active->SetAmbient( amb );
            }
            else
            {
                anmB->Draw();
            }
            if ( foodMode && chatFlag )
            {
                if ( !chatcnt && msgNum >= 3 )
                {
                    ccOpenChat( this, pgChatTbl[( msgNum - 3 ) / 2] );
                }
                chatcnt++;
                if ( chatcnt > 210 )
                {
                    chatcnt = 0;
                }
            }
            break;

        case 4:
            anmC->NoteProcess();
            anmC->Animate();
            anmC->SetMatrix_PosRotZYXScale( pos, dirc, scale );
            if ( hitAttribute & 0x40000 )
            {
                float amb[4];
                float ambs[4];

                ccDrawEnv::active->GetAmbient( amb );
                ambs[0] = amb[0];
                ambs[1] = amb[1];
                ambs[2] = amb[2];
                ccDrawEnv::active->SetAmbient( ambs );
                worldman->SleepDistantLight();
                anmC->Draw();
                worldman->AwakeDistantLight();
                ccDrawEnv::active->SetAmbient( amb );
            }
            else
            {
                anmC->Draw();
            }
            break;
        }
        worldman->SetActiveLayer( 0 );
    }
    if ( evonum == 7 && grow.level == 4 )
    {
        return 0;
    }
    return 0;
}

/*
================
ccPGuso::adultMain
================
*/
void ccPGuso::adultMain()
{
    sceVu0CopyVector( bodyHit.pos, pos );
    if ( bodyHit.CollisionDetection() )
    {
        sceVu0AddVector( pos, pos, bodyHit.offset );
        sceVu0AddVector( posP, posP, bodyHit.offset );
        sceVu0CopyVector( bodyHit.pos, pos );
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else
    {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }
    anm->NoteProcess();
    anm->Animate();
    anm->SetMatrix_PosRotZYX( pos, dirc );
    Draw();
    worldman->SetActiveLayer( 0 );
}

/*
================
ccPGuso::move
================
*/
void ccPGuso::move()
{
    float ds;
    float deg;
    unsigned short deg0;
    unsigned short deg1;
    float tp[4];
    int randpos;
    int i;
    ccDummyPosChunk *dmy;

    ds = ccGetDist3D( pos, nextPos );
    deg = ccGetDirc( pos, nextPos );
    deg0 = RAD2DEG( dirc[2] );
    deg1 = RAD2DEG( deg );
    deg0 += ccGetDircChg( deg0, deg1, 256 );
    dirc[2] = DEG2RAD( deg0 );
    if ( (unsigned short)( deg1 - deg0 + 4096 ) < 8192 )
    {
        if ( ds > 80.0f && posCnt < 121 )
        {
            if ( bodyHitFlag )
            {
                if ( bodyHitCnt < 40 )
                {
                    deg -= 0.5f;
                }
                else if ( bodyHitCnt < 100 && bodyHitCnt >= 60 )
                {
                    deg += 0.5f;
                }
                else if ( bodyHitCnt >= 120 )
                {
                    bodyHitCnt = 0;
                }
            }
            if ( actNum == 3 )
            {
                pos[0] += 1.5f * sinf( deg );
                pos[1] -= 1.5f * cosf( deg );
            }
            else
            {
                pos[0] += 12.0f * sinf( deg );
                pos[1] -= 12.0f * cosf( deg );
            }
        }
        else
        {
            randpos = rand() & 3;
            if ( randpos == 0 || randpos == 3 )
            {
                actNum = 1;
                actProcess = 0;
                actCnt = 0;
            }
            else
            {
                for ( i = 0; i < randpos; i++ )
                {
                    markPos++;
                    if ( *markPos == 0 )
                    {
                        markPos = markPosRes;
                    }
                }
            }
            dmy = (ccDummyPosChunk *)worldman->roottown->ccs->GetChunk( *markPos );
            sceVu0CopyVector( nextPos, dmy->pos );
            posCnt = 0;
        }
    }
    ccTransPosW2M( tp, pos );
    pos[2] = ccLandHitCheck( tp, 0x20000002 );
    hitAttribute = checkHitResultAttlibute();
    if ( posCnt == 120 )
    {
        ds = pos[0] - oldPos[0];
        if ( ds > 50.0f || ds < -50.0f )
        {
            posCnt = 0;
        }
        ds = pos[1] - oldPos[1];
        if ( ds > 50.0f || ds < -50.0f )
        {
            posCnt = 0;
        }
        ds = pos[2] - oldPos[2];
        if ( ds > 50.0f || ds < -50.0f )
        {
            posCnt = 0;
        }
    }
    if ( !posCnt )
    {
        sceVu0CopyVector( oldPos, pos );
    }
    posCnt++;
}

/*
================
ccPGuso::paramCalc
================
*/
void ccPGuso::paramCalc()
{
    FOOD_PARAM *fp;
    GROWTH_PARAM *gp;
    short food[6];
    short tmp;
    short tmp2;
    int i;
    int needFood;
    short judge[6];
    int typeSel = 0;
    char pgSize[4];

    fp = &foodTbl[foodKind];
    grow.size += fp->size * foodNum;
    grow.smell += fp->smell * foodNum;
    grow.crooked += fp->crooked * foodNum;
    grow.cruel += fp->cruel * foodNum;
    grow.iq += fp->iq * foodNum;
    grow.pure += fp->pure * foodNum;
    switch ( game->town )
    {
    case 0:
        break;

    case 1:
        gp = &adultGusoParam[0];
        for ( i = 0; i < 4; i++ )
        {
            pgSize[i] = pgSizeParam[0][i];
        }
        break;

    case 2:
        gp = &adultGusoParam[1];
        for ( i = 0; i < 4; i++ )
        {
            pgSize[i] = pgSizeParam[1][i];
        }
        break;

    case 3:
        gp = &adultGusoParam[2];
        for ( i = 0; i < 4; i++ )
        {
            pgSize[i] = pgSizeParam[2][i];
        }
        break;

    case 4:
        gp = &adultGusoParam[3];
        for ( i = 0; i < 4; i++ )
        {
            pgSize[i] = pgSizeParam[3][i];
        }
        break;
    }
    gpSub[0] = gp->smell - grow.smell;
    gpSub[1] = gp->crooked - grow.crooked;
    gpSub[2] = gp->cruel - grow.cruel;
    gpSub[3] = gp->iq - grow.iq;
    gpSub[4] = gp->pure - grow.pure;
    changeAnmPG( 0, dmylevel );
    if ( grow.size >= pgSize[0] && grow.size < pgSize[1] )
    {
        if ( grow.level <= 0 )
        {
            evolevel = 1;
            evonum = 0;
            evocnt = 0;
            actProcess = 2;
        }
    }
    else if ( grow.size >= pgSize[1] && grow.size < pgSize[2] )
    {
        if ( grow.level < 2 )
        {
            evolevel = 2;
            evonum = 0;
            evocnt = 0;
            actProcess = 2;
        }
    }
    else if ( grow.size >= pgSize[2] && grow.size < pgSize[3] )
    {
        if ( grow.level < 3 )
        {
            evolevel = 3;
            evonum = 0;
            evocnt = 0;
            actProcess = 2;
        }
    }
    else if ( grow.size >= pgSize[3] )
    {
        JudgeGrowth( judge, gp, &grow );
        judge[5] = 0;
        for ( i = 0; i < 5; i++ )
        {
            judge[5] += judge[i];
        }
        if ( judge[5] == 5 )
        {
            adultType = 1;
            adultSetup();
        }
        else
        {
            for ( i = 0; i < 5; i++ )
            {
                if ( gpSub[i] < -10 || gpSub[i] > 10 )
                {
                    typeSel++;
                    break;
                }
            }
            if ( typeSel )
            {
                adultType = 0;
            }
            else
            {
                adultType = 2;
            }
            adultSetup();
        }
        actProcess = 0;
        actNum = 7;
        evonum = 0;
    }
    food[0] = gp->smell - grow.smell;
    food[1] = gp->crooked - grow.crooked;
    food[2] = gp->cruel - grow.cruel;
    food[3] = gp->iq - grow.iq;
    food[4] = gp->pure - grow.pure;
    tmp = ccAbsShort( food[0] );
    needFood = 0;
    for ( i = 0; i < 4; i++ )
    {
        tmp2 = ccAbsShort( food[i + 1] );
        if ( tmp < tmp2 )
        {
            tmp = tmp2;
            needFood = i + 1;
        }
    }
    if ( tmp < 7 )
    {
        msgNum = 33;
    }
    else
    {
        msgNum = 3;
        if ( food[needFood] < 0 )
        {
            msgNum += ( needFoodTbl2[needFood][rand() & 3] - 1 ) * 2;
        }
        else
        {
            msgNum += ( needFoodTbl1[needFood][rand() & 3] - 1 ) * 2;
        }
    }
    grow.foodNum = msgNum;
    *gSaveParam = grow;
}

/*
================
ccPGuso::evoAct
================
*/
void ccPGuso::evoAct()
{
    switch ( evolevel )
    {
    case 1:
        evoActChibi2();
        break;

    case 2:
        evoActPon1();
        break;

    case 3:
        evoActPon2();
        break;
    }
}

/*
================
ccPGuso::evoActChibi2
================
*/
void ccPGuso::evoActChibi2()
{
    switch ( evonum )
    {
    case 0:
        dmylevel = 1;
        SetBaseParam( ccGetNpcParam( 155 ) );
        inuID = 155;
        changeAnmPG( 4, pgPtr->dmylevel );
        evonum++;
        ccVoiceRequest( -2, 37 );
        break;

    case 1:
        if ( anm->frameNow >= 60 )
        {
            grow.level = dmylevel;
            changeAnmPG( 0, dmylevel );
            scale[0] = pgScale = 1.5f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evonum++;
            evocnt = 0;
        }
        else
        {
            if ( anm->frameNow < 30 )
            {
                scale[1] += 0.01f;
                scale[2] += 0.04f;
            }
            else
            {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }
            if ( anm->frameNow == 30 )
            {
                effEvolvePG( this );
            }
        }
        break;

    case 2:
        if ( evocnt++ > 90 )
        {
            actProcess = 3;
            evonum++;
        }
        break;
    }
}

/*
================
ccPGuso::evoActPon1
================
*/
#ifdef NON_MATCHING // 0050cbb0 evoActPon1__7ccPGusoFv OPEN: 460 of 634 words, register/schedule: retail keeps deg in a saved register and computes deg - 512 again for each use, passing it to DEG2RAD without the extension; ours keeps the difference
void ccPGuso::evoActPon1()
{
    short deg;
    float pos1[4];

    switch ( evonum )
    {
    case 0:
        SetBaseParam( ccGetNpcParam( 156 ) );
        inuID = 156;
        anmTbl = pgAnmPtr[0];
        changeAnmPG( 4, 0 );
        evonum++;
        transrate[0] = transparency;
        transrate[1] = 0.0f;
        changeAnmPG( 4, 2 );
        evocnt = 11;
        evoflag = 1;
        ccVoiceRequest( -3, 37 );
        break;

    case 1:
        if ( anm->frameNow >= 60 )
        {
            evonum = 3;
            dmylevel = 2;
            grow.level = 2;
            changeAnmPG( 0, dmylevel );
            scale[0] = pgScale = 1.0f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evocnt = 0;
            transrate[0] = 0.0f;
            transrate[1] = 1.0f;
        }
        else
        {
            if ( anm->frameNow < 30 )
            {
                scale[1] += 0.01f;
                scale[2] += 0.02f;
            }
            else
            {
                scale[1] += 0.01f;
                scale[2] -= 0.01f;
            }
            if ( anm->frameNow > 35 && !( anm->frameNow % 3 ) )
            {
                evoEff();
            }
            if ( anm->frameNow == 30 )
            {
                effEvolvePG( this );
            }
        }
        break;

    case 2:
        if ( camdist > 220.0f )
        {
            camdist -= 2.0f;
        }
        deg = RAD2DEG( camdeg );
        camdeg = DEG2RAD( deg - 512 );
        pos1[0] = pos[0] + camdist * sin( camdeg );
        pos1[1] = pos[1] - camdist * cos( camdeg );
        pos1[2] = camPos[2];
        pos1[3] = 1.0f;
        cameraSetPos( pos1, camID );
        if ( camView[2] < 140.0f )
        {
            camView[2] += 0.5f;
        }
        cameraSetView( camView, camID );
        sceVu0CopyVector( camPos, pos1 );
        font->SetType( 0 );
        SetFontColor( font, 7 );
        SetFontCell( font, 4.0f, 13.0f );
        font->MakePacketStr( (char *)"DEG  :", 0 );
        font->MakeNum( 4, 4, (short)( deg - 512 ) );
        evocnt++;
        if ( evocnt > 128 )
        {
            evonum++;
            dmylevel = 2;
            grow.level = 2;
            changeAnmPG( 0, dmylevel );
            scale[0] = pgScale = 1.0f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evocnt = 0;
        }
        break;

    case 3:
        if ( evocnt++ > 90 )
        {
            evonum++;
        }
        break;

    case 4:
        ccSetDist( &camView[0], camViewDef[discNum][0], 0.1f );
        ccSetDist( &camView[1], camViewDef[discNum][1], 0.1f );
        ccSetDist( &camView[2], camViewDef[discNum][2], 0.1f );
        cameraSetView( camView, camID );
        ccSetDist( &camPos[0], camPosDef[discNum][0], 0.1f );
        ccSetDist( &camPos[1], camPosDef[discNum][1], 0.1f );
        ccSetDist( &camPos[2], camPosDef[discNum][2], 0.1f );
        cameraSetPos( camPos, camID );
        evoflag = 0;
        growthNum = 0;
        actProcess = 3;
        chatFlag = 1;
        break;
    }
    worldman->SetActiveLayer( 5 );
    anm->Animate();
    anm->SetMatrix_PosRotZYXScale( pos, dirc, scale );
    anm->NoteProcess();
    anmB->Animate();
    anmB->SetMatrix_PosRotZYX( pos, dirc );
    anmB->NoteProcess();
    switch ( evonum )
    {
    case 0:
        Draw();
        break;

    case 1:
        if ( hitAttribute & 0x40000 )
        {
            float amb[4];
            float ambs[4];

            ccDrawEnv::active->GetAmbient( amb );
            ambs[0] = amb[0];
            ambs[1] = amb[1];
            ambs[2] = amb[2];
            ccDrawEnv::active->SetAmbient( ambs );
            worldman->SleepDistantLight();
            anm->localtp = transrate[0];
            anm->Draw();
            if ( !( evocnt % 5 ) )
            {
                ccDrawEnv::active->SetShadowAlpha( transrate[1] );
                anmB->localtp = transrate[1];
                anmB->Draw();
            }
            worldman->AwakeDistantLight();
            ccDrawEnv::active->SetAmbient( amb );
        }
        else
        {
            anm->localtp = transrate[0];
            anm->Draw();
            if ( !( evocnt % 5 ) )
            {
                ccDrawEnv::active->SetShadowAlpha( transrate[1] );
                anmB->localtp = transrate[1];
                anmB->Draw();
            }
        }
        evocnt++;
        evocnt = (unsigned char)evocnt;    // the count wraps at 256
        break;

    case 2:
    case 3:
    case 4:
        anmB->localtp = transrate[1];
        anmB->Draw();
        break;
    }
    worldman->SetActiveLayer( 0 );
}
#endif

/*
================
ccPGuso::evoActPon2
================
*/
void ccPGuso::evoActPon2()
{
    ccAnm *anmNow;

    switch ( evonum )
    {
    case 0:
        SetBaseParam( ccGetNpcParam( 157 ) );
        inuID = 157;
        if ( grow.level < 2 )
        {
            anmTbl = pgAnmPtr[0];
            changeAnmPG( 4, 0 );
            evoflag = 1;
            evonum = 10;
        }
        else
        {
            anmTbl = pgAnmPtr[2];
            changeAnmPG( 4, 2 );
            evonum++;
        }
        transrate[0] = transparency;
        transrate[1] = 0.0f;
        changeAnmPG( 4, 2 );
        evocnt = 11;
        ccVoiceRequest( -3, 37 );
        break;

    case 1:
        if ( grow.level < 2 )
        {
            anmNow = anm;
        }
        else
        {
            anmNow = anmB;
        }
        if ( anmNow->frameNow >= 60 )
        {
            dmylevel = 3;
            grow.level = 3;
            changeAnmPG( 0, dmylevel );
            scale[0] = pgScale = 1.2f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evonum++;
            evocnt = 0;
        }
        else
        {
            if ( anmNow->frameNow < 30 )
            {
                scale[1] += 0.01f;
                scale[2] += 0.04f;
            }
            else
            {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }
            if ( anmNow->frameNow > 30 && ( anmNow->frameNow % 2 ) )
            {
                evoEff();
            }
            if ( anmNow->frameNow == 30 )
            {
                effEvolvePG( this );
            }
        }
        break;

    case 2:
        if ( evocnt++ > 90 )
        {
            actProcess = 3;
            evonum++;
        }
        break;

    case 10:
        anmNow = anm;
        if ( anmNow->frameNow >= 60 )
        {
            evonum = 20;
            dmylevel = 3;
            grow.level = 3;
            changeAnmPG( 0, dmylevel );
            scale[0] = pgScale = 1.2f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evoflag = 0;
            transrate[0] = 0.0f;
            transrate[1] = 1.0f;
            anmB->SetLocalTp( 1.0f );
        }
        else
        {
            if ( anmNow->frameNow < 30 )
            {
                scale[1] += 0.02f;
                scale[2] += 0.05f;
            }
            else
            {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }
            if ( anmNow->frameNow > 30 && ( anmNow->frameNow % 2 ) )
            {
                evoEff();
            }
            if ( anmNow->frameNow == 30 )
            {
                effEvolvePG( this );
            }
        }
        break;

    case 20:
        evoflag = 0;
        growthNum = 0;
        actProcess = 3;
        chatFlag = 1;
        return;
    }
    if ( evoflag )
    {
        worldman->SetActiveLayer( 5 );
        anm->Animate();
        anm->SetMatrix_PosRotZYXScale( pos, dirc, scale );
        anm->NoteProcess();
        anmB->Animate();
        anmB->SetMatrix_PosRotZYX( pos, dirc );
        anmB->NoteProcess();
        switch ( evonum )
        {
        case 0:
            Draw();
            break;

        case 10:
            if ( hitAttribute & 0x40000 )
            {
                float amb[4];
                float ambs[4];

                ccDrawEnv::active->GetAmbient( amb );
                ambs[0] = amb[0];
                ambs[1] = amb[1];
                ambs[2] = amb[2];
                ccDrawEnv::active->SetAmbient( ambs );
                worldman->SleepDistantLight();
                anm->localtp = transrate[0];
                anm->Draw();
                if ( !( evocnt % 5 ) )
                {
                    ccDrawEnv::active->SetShadowAlpha( transrate[1] );
                    anmB->localtp = transrate[1];
                    anmB->Draw();
                }
                worldman->AwakeDistantLight();
                ccDrawEnv::active->SetAmbient( amb );
            }
            else
            {
                anm->localtp = transrate[0];
                anm->Draw();
                if ( !( evocnt % 5 ) )
                {
                    ccDrawEnv::active->SetShadowAlpha( transrate[1] );
                    anmB->localtp = transrate[1];
                    anmB->Draw();
                }
            }
            evocnt++;
            evocnt = (unsigned char)evocnt;    // the count wraps at 256
            break;

        case 2:
        case 3:
            anmB->localtp = transrate[1];
            anmB->Draw();
            break;
        }
        worldman->SetActiveLayer( 0 );
    }
}

/*
================
ccPGuso::evoActAdult
================
*/
void ccPGuso::evoActAdult()
{
    unsigned short deg2;
    unsigned short deg1;
    unsigned short deg0;
    float deg;
    int pgItemMsg[9] = { 14, 11, 13, 11, 12, 13, 11, 11, 16 };
    ccAnm *anmNow;

    switch ( evonum )
    {
    case 0:
        if ( grow.level < 2 )
        {
            changeAnmPG( 0, 0 );
            evonum++;
        }
        else
        {
            changeAnmPG( 0, 2 );
            evonum++;
        }
        evocnt = 0;
        break;

    case 1:
        if ( evocnt == 30 )
        {
            growthNum = 2;
        }
        if ( evocnt > 120 )
        {
            if ( grow.level < 2 )
            {
                changeAnmPG( 4, 0 );
                evonum++;
            }
            else
            {
                changeAnmPG( 4, 2 );
                evonum++;
            }
            switch ( localID )
            {
            case 0:
                ccVoiceRequest( ccCheckVoiceGrp( 145 ), 23 );
                break;

            case 1:
                ccVoiceRequest( ccCheckVoiceGrp( 146 ), 20 );
                break;

            case 2:
                ccVoiceRequest( ccCheckVoiceGrp( 147 ), 23 );
                break;

            case 3:
                ccVoiceRequest( ccCheckVoiceGrp( 148 ), 21 );
                break;

            case 4:
                ccVoiceRequest( ccCheckVoiceGrp( 149 ), 25 );
                break;

            case 5:
                ccVoiceRequest( ccCheckVoiceGrp( 150 ), 23 );
                break;

            case 6:
                ccVoiceRequest( ccCheckVoiceGrp( 151 ), 21 );
                break;

            case 7:
                ccVoiceRequest( ccCheckVoiceGrp( 152 ), 21 );
                break;

            case 8:
                ccVoiceRequest( ccCheckVoiceGrp( 153 ), 26 );
                break;
            }
        }
        if ( evocnt == 20 )
        {
            effGrowPG( this );
        }
        evocnt++;
        break;

    case 2:
        if ( grow.level < 2 )
        {
            anmNow = anm;
        }
        else
        {
            anmNow = anmB;
        }
        if ( anmNow->frameNow >= 60 )
        {
            dmylevel = 4;
            grow.level = 4;
            changeAnmPG( 0, dmylevel );
            scale[0] = pgScale = 1.0f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            evonum++;
            if ( exist )
            {
                msgNum = 5;
            }
            else if ( saveData->GetItemNum( 0, 15, 49 ) > 0 )
            {
                msgNum = pgItemMsg[localID];
            }
            else
            {
                msgNum = 1;
            }
            ccEvVoiceStop();
            growthNum = 3;
            evocnt = 0;
            *gSaveParam = grow;
        }
        else
        {
            if ( anmNow->frameNow < 30 )
            {
                scale[1] += 0.01f;
                scale[2] += 0.04f;
            }
            else
            {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }
            if ( anmNow->frameNow == 50 )
            {
                effEvolvePG( this );
            }
        }
        break;

    case 3:
        if ( evocnt++ > 15 )
        {
            evonum++;
        }
        break;

    case 4:
        if ( growthNum == 4 )
        {
            msgNum = 0;
            if ( exist )
            {
                evonum++;
                switch ( game->town )
                {
                case 0:
                case 1:
                case 2:
                case 4:
                    nextPos[0] = -1036.42f;
                    nextPos[1] = -8516.26f;
                    nextPos[2] = 1198.51f;
                    break;

                case 3:
                    nextPos[0] = 3389.29f;
                    nextPos[1] = -8353.67f;
                    nextPos[2] = 1198.51f;
                    break;
                }
                evocnt = 0;
                changeAnmPG( 3, grow.level );
            }
            else
            {
                actNum = 3;
                affectFunc = dogActionAdult;
            }
        }
        break;

    case 5:
        deg = ccGetDirc( pos, nextPos );
        deg0 = RAD2DEG( dirc[2] );
        deg1 = RAD2DEG( deg );
        deg2 = ccGetDircChg( deg0, deg1, 256 );
        deg0 += deg2;
        dirc[2] = DEG2RAD( deg0 );
        evocnt++;
        if ( evocnt == 60 )
        {
            changeAnmPG( 1, grow.level );
            switch ( localID )
            {
            case 0:
                ccVoiceRequest( ccCheckVoiceGrp( 145 ), 20 );
                break;

            case 1:
                ccVoiceRequest( ccCheckVoiceGrp( 146 ), 17 );
                break;

            case 2:
                ccVoiceRequest( ccCheckVoiceGrp( 147 ), 19 );
                break;

            case 3:
                ccVoiceRequest( ccCheckVoiceGrp( 148 ), 17 );
                break;

            case 4:
                ccVoiceRequest( ccCheckVoiceGrp( 149 ), 18 );
                break;

            case 5:
                ccVoiceRequest( ccCheckVoiceGrp( 150 ), 19 );
                break;

            case 6:
                ccVoiceRequest( ccCheckVoiceGrp( 151 ), 17 );
                break;

            case 7:
                ccVoiceRequest( ccCheckVoiceGrp( 152 ), 17 );
                break;

            case 8:
                ccVoiceRequest( ccCheckVoiceGrp( 153 ), 22 );
                break;
            }
        }
        if ( evocnt > 150 )
        {
            evonum++;
            changeAnmPG( 2, grow.level );
            evocnt = 0;
            spdeg = 0;
        }
        break;

    case 6:
        runAway();
        ccSetDist( &camView[0], pos[0], 0.1f );
        ccSetDist( &camView[1], pos[1], 0.1f );
        ccSetDist( &camView[2], pos[2], 0.1f );
        cameraSetView( camView, camID );
        if ( evocnt > 80 )
        {
            scale[1] -= 0.1f;
            if ( scale[1] < 0.0f )
            {
                scale[1] = 0.0f;
                if ( !( evocnt % 4 ) )
                {
                    pgDead();
                }
            }
        }
        if ( evocnt == 50 )
        {
            switch ( localID )
            {
            case 0:
                ccVoiceRequest( ccCheckVoiceGrp( 145 ), 26 );
                break;

            case 1:
                ccVoiceRequest( ccCheckVoiceGrp( 146 ), 23 );
                break;

            case 2:
                ccVoiceRequest( ccCheckVoiceGrp( 147 ), 25 );
                break;

            case 3:
                ccVoiceRequest( ccCheckVoiceGrp( 148 ), 23 );
                break;

            case 4:
                ccVoiceRequest( ccCheckVoiceGrp( 149 ), 27 );
                break;

            case 5:
                ccVoiceRequest( ccCheckVoiceGrp( 150 ), 25 );
                break;

            case 6:
                ccVoiceRequest( ccCheckVoiceGrp( 151 ), 23 );
                break;

            case 7:
                ccVoiceRequest( ccCheckVoiceGrp( 152 ), 23 );
                break;

            case 8:
                ccVoiceRequest( ccCheckVoiceGrp( 153 ), 28 );
                break;
            }
        }
        if ( evocnt++ > 120 )
        {
            evonum++;
            growthNum = 5;
            evocnt = 0;
        }
        break;

    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
}

/*
================
ccPGuso::runAway
================
*/
void ccPGuso::runAway()
{
    unsigned short deg1;
    unsigned short deg0;
    float deg3;
    float deg;
    float ds;

    // the debug info records ds and deg3; nothing reads them
    deg3 = 0.0f;
    ds = ccGetDist3D( pos, nextPos );
    deg = ccGetDirc( pos, nextPos );
    deg0 = RAD2DEG( dirc[2] );
    deg1 = RAD2DEG( deg );
    deg0 += ccGetDircChg( deg0, deg1, 256 );
    dirc[2] = DEG2RAD( deg0 );
    pos[0] += 12.0f * sinf( deg );
    pos[1] -= 12.0f * cosf( deg );
    pos[2] += 20.0f * sinf( DEG2RAD( spdeg ) );
    spdeg += 64;
    if ( spdeg > 0x8000 )
    {
        spdeg = 0x8000;
    }
    hitAttribute = checkHitResultAttlibute();
}

/*
================
ccPGuso::pgDead
================
*/
void ccPGuso::pgDead()
{
    float p[4];
    float s[4];
    float m[4][4];

    sceVu0UnitMatrix( m );
    sceVu0RotMatrixZ( m, m, dirc[2] );
    sceVu0CopyVector( p, pos );
    p[2] += 40.0f;
    p[3] = 1.0f;
    ccVu0ClearVector( s );
    s[1] = 0.1f * ( 0.075f * ( -1.0f * speed ) * ( 10 - rand() % 5 ) );
    sceVu0ApplyMatrix( s, m, s );
    effSmoke( p, s, 10.0f, 30, 1, 512, 32 );
}

/*
================
ccPGuso::adultSetup
================
*/
void ccPGuso::adultSetup()
{
    char *ccsname;

    switch ( adultType )
    {
    case 0:
        localID = 0;
        SetBaseParam( ccGetNpcParam( 145 ) );
        grow.type[0] = 1;
        if ( gSaveParam->type[0] == 1 )
        {
            exist = 1;
        }
        break;

    case 1:
        localID = game->town * 2 - 1;
        SetBaseParam( ccGetNpcParam( localID + 145 ) );
        grow.type[1] = 1;
        if ( gSaveParam->type[1] == 1 )
        {
            exist = 1;
        }
        break;

    case 2:
        localID = game->town * 2;
        SetBaseParam( ccGetNpcParam( localID + 145 ) );
        grow.type[2] = 1;
        if ( gSaveParam->type[2] == 1 )
        {
            exist = 1;
        }
        break;
    }
    ccsname = ccsTblPG[localID];
    ccscC = ccStream::GetCCSAdrs( ccsname );
    clumpC = new ccClump( (ccClumpChunk *)ccscC->GetChunkAdrsF( "CMP_trall", 0 ) );
    anmC = new ccAnm;
    anmTbl = pgAnmPtrAdult[localID];
    anmC->SetAnm( (ccAnmChunk *)ccscC->GetChunkAdrsF( anmTbl[0], 0 ), 0 );
    anmC->SetNoteProcess( inuCheckNote );
    delFlag = 1;
    *gSaveParam = grow;
    CountInu( saveData, localID );
}

/*
================
ccPGuso::changeAnmPG
================
*/
void ccPGuso::changeAnmPG( int anmNo, int level )
{
    switch ( level )
    {
    case 0:
    case 1:
        anmTbl = pgAnmPtr[level];
        anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( anmTbl[anmNo], 0 ), 0 );
        break;

    case 2:
    case 3:
        anmTbl = pgAnmPtr[level];
        anmB->SetAnm( (ccAnmChunk *)ccscB->GetChunkAdrsF( anmTbl[anmNo], 0 ), 0 );
        break;

    case 4:
        anmTbl = pgAnmPtrAdult[localID];
        anmC->SetAnm( (ccAnmChunk *)ccscC->GetChunkAdrsF( anmTbl[anmNo], 0 ), 0 );
        break;
    }
    anmNum = anmNo;
}

/*
================
setDog
================
*/
static void setDog( int id )
{
    ccEntryParam ep;
    ccDummyPosRotChunk *dmy;
    char **markPos;
    GROWTH_PARAM *gp = 0;    // the debug info records it and nothing reads it
    int townNum;
    float deg[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int inuID;

    ccEntryParamClear( &ep );
    ep.type = 2;
    ep.id = id;
    ep.area = 0;
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;
    ep.param[0] = 0;
    townNum = game->town;
    if ( id > 153 )
    {
        townNum--;
        markPos = markPosTbl[townNum][0];
        dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markPos[0] );
        sceVu0CopyVector( ep.pos, dmy->pos );
        sceVu0CopyVector( ep.dirc, deg );
    }
    else
    {
        townNum--;
        markPos = markPosTbl[townNum][1];
        if ( id > 145 )
        {
            inuID = id - 146;
            if ( !( inuID % 2 ) )
            {
                markPos += 1;
            }
            else
            {
                markPos += 2;
            }
        }
        dmy = (ccDummyPosRotChunk *)worldman->roottown->ccs->GetChunk( markPos[0] );
        sceVu0CopyVector( ep.pos, dmy->pos );
        sceVu0CopyVector( ep.dirc, dmy->rot );
    }
    g_entCtrl->entryObject( &ep );
}

/*
================
ccSetChibiGuso
================
*/
void ccSetChibiGuso()
{
    int i;
    GROWTH_PARAM *gp;

    if ( game->area != 0 )
    {
        return;
    }
    gp = GetTownGrowth( saveData, game->GetTown() );
    if ( game->town > 0 )
    {
        for ( i = 0; i < 3; i++ )
        {
            if ( gp->type[i] != 0 )
            {
                switch ( i )
                {
                case 0:
                    setDog( 145 );
                    break;

                case 1:
                    switch ( game->town )
                    {
                    case 1:
                        setDog( 146 );
                        break;

                    case 2:
                        setDog( 148 );
                        break;

                    case 3:
                        setDog( 150 );
                        break;

                    case 4:
                        setDog( 152 );
                        break;
                    }
                    break;

                case 2:
                    switch ( game->town )
                    {
                    case 1:
                        setDog( 147 );
                        break;

                    case 2:
                        setDog( 149 );
                        break;

                    case 3:
                        setDog( 151 );
                        break;

                    case 4:
                        setDog( 153 );
                        break;
                    }
                    break;
                }
            }
        }
        if ( gp->level == 4 )
        {
            if ( gp->type[0] && gp->type[1] && gp->type[2] )
            {
                return;
            }
            gp->level = 0;
            gp->size = 0;
            gp->smell = 0;
            gp->crooked = 0;
            gp->cruel = 0;
            gp->iq = 0;
            gp->pure = 0;
        }
        switch ( gp->level )
        {
        case 0:
            setDog( 154 );
            break;

        case 1:
            setDog( 155 );
            break;

        case 2:
            setDog( 156 );
            break;

        case 3:
            setDog( 157 );
            break;
        }
    }
}

/*
================
dogAction
================
*/
static void dogAction( ccChar *p )
{
    ccPGuso *inu;

    inu = (ccPGuso *)p;
    switch ( inu->affectType )
    {
    case 15:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 2;
            inu->actProcess = 0;
            if ( inu->grow.level == 4 )
            {
                inu->msgNum = 7;
            }
            else if ( inu->grow.size == 0 )
            {
                inu->msgNum = 2;
            }
            else
            {
                inu->msgNum = inu->grow.foodNum;
            }
            inu->chatFlag = 0;
            ccChat->CloseChat();
        }
        break;

    case 14:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 0;
            inu->actProcess = 0;
            inu->selFood = 0;
            if ( inu->grow.level == 4 )
            {
                inu->msgNum = 0;
            }
            inu->chatFlag = 0;
        }
        break;

    case 0:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 3;
            inu->actProcess = 0;
            ccChat->CloseChat();
            inu->msgNum = 0;
        }
        break;

    case 11:
        if ( !inu->camFlag )
        {
            sceVu0CopyVector( inu->camPos, camPosDef[inu->discNum] );
            sceVu0CopyVector( inu->camView, camViewDef[inu->discNum] );
            changeCamera( 3 );
            cameraSetPos( inu->camPos, camID );
            cameraSetView( inu->camView, camID );
            inu->camFlag = 1;
            inu->actNum = 4;
            sceVu0CopyVector( inu->pos, inuPos[inu->discNum] );
            sceVu0CopyVector( inu->bodyHit.pos, inu->pos );
            SetCharPos( plw.pw, playerPos[inu->discNum] );
            FaceEachOther( inu );
        }
        else
        {
            changeCamera( 1 );
            inu->camFlag = 0;
            if ( inu->evonum == 7 && inu->grow.level == 4 )
            {
                inu->deleteCmnd( 1 );
            }
        }
        break;

    case 19:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 6;
            inu->actProcess = 0;
            inu->foodKind = inu->affectParam[0];
            inu->foodNum = inu->affectParam[1];
            inu->growthNum = 1;
            inu->chatFlag = 0;
            ccChat->CloseChat();
            inu->chatcnt = 0;
        }
        break;
    }
}

/*
================
dogAction2
================
*/
static void dogAction2( ccChar *p )
{
    ccPGuso *inu;

    inu = (ccPGuso *)p;
    switch ( inu->affectType )
    {
    case 15:
        switch ( inu->inuID )
        {
        case 145:
        {
            int randMsg0[4] = { 7, 9, 10, 12 };

            inu->msgNum = randMsg0[ccRand() & 3];
            break;
        }

        case 146:
        {
            int randMsg2[4] = { 7, 8, 9, 10 };

            inu->msgNum = randMsg2[ccRand() & 3];
            break;
        }

        case 147:
        {
            int randMsg3[4] = { 7, 8, 10, 12 };

            inu->msgNum = randMsg3[ccRand() & 3];
            break;
        }

        case 148:
        {
            int randMsg4[4] = { 7, 8, 9, 10 };

            inu->msgNum = randMsg4[ccRand() & 3];
            break;
        }

        case 149:
        {
            int randMsg5[4] = { 7, 8, 9, 10 };

            inu->msgNum = randMsg5[ccRand() & 3];
            break;
        }

        case 150:
        {
            int randMsg6[4] = { 7, 8, 9, 10 };

            inu->msgNum = randMsg6[ccRand() & 3];
            break;
        }

        case 151:
        {
            int randMsg7[4] = { 7, 8, 9, 10 };

            inu->msgNum = randMsg7[ccRand() & 3];
            break;
        }

        case 152:
        {
            int randMsg8[4] = { 7, 8, 9, 10 };

            inu->msgNum = randMsg8[ccRand() & 3];
            break;
        }

        case 153:
        {
            int randMsg9[4] = { 7, 8, 10, 14 };

            inu->msgNum = randMsg9[ccRand() & 3];
            break;
        }

        default:
            inu->msgNum = 7;
            break;
        }
        break;

    case 14:
        inu->msgNum = 7;
        break;

    case 0:
    case 11:
    case 19:
        break;
    }
}

/*
================
dogActionAdult
================
*/
static void dogActionAdult( ccChar *p )
{
    ccPGuso *inu;

    inu = (ccPGuso *)p;
    switch ( inu->affectType )
    {
    case 15:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 2;
            inu->actProcess = 0;
            switch ( inu->localID )
            {
            case 0:
            {
                int randMsg0[4] = { 7, 9, 10, 12 };

                inu->msgNum = randMsg0[ccRand() & 3];
                break;
            }

            case 1:
            {
                int randMsg2[4] = { 7, 8, 9, 10 };

                inu->msgNum = randMsg2[ccRand() & 3];
                break;
            }

            case 2:
            {
                int randMsg3[4] = { 7, 8, 10, 12 };

                inu->msgNum = randMsg3[ccRand() & 3];
                break;
            }

            case 3:
            {
                int randMsg4[4] = { 7, 8, 9, 10 };

                inu->msgNum = randMsg4[ccRand() & 3];
                break;
            }

            case 4:
            {
                int randMsg5[4] = { 7, 8, 9, 10 };

                inu->msgNum = randMsg5[ccRand() & 3];
                break;
            }

            case 5:
            {
                int randMsg6[4] = { 7, 8, 9, 10 };

                inu->msgNum = randMsg6[ccRand() & 3];
                break;
            }

            case 6:
            {
                int randMsg7[4] = { 7, 8, 9, 10 };

                inu->msgNum = randMsg7[ccRand() & 3];
                break;
            }

            case 7:
            {
                int randMsg8[4] = { 7, 8, 9, 10 };

                inu->msgNum = randMsg8[ccRand() & 3];
                break;
            }

            case 8:
            {
                int randMsg9[4] = { 7, 8, 10, 14 };

                inu->msgNum = randMsg9[ccRand() & 3];
                break;
            }

            default:
                inu->msgNum = 7;
                break;
            }
        }
        break;

    case 14:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 0;
            inu->actProcess = 0;
            inu->selFood = 0;
            inu->msgNum = 7;
        }
        break;

    case 0:
        if ( inu->actNum != 8 )
        {
            inu->actNum = 3;
            inu->actProcess = 0;
        }
        break;

    case 11:
        if ( !inu->camFlag )
        {
            sceVu0CopyVector( inu->camPos, camPosDef[inu->discNum] );
            sceVu0CopyVector( inu->camView, camViewDef[inu->discNum] );
            changeCamera( 3 );
            cameraSetPos( inu->camPos, camID );
            cameraSetView( inu->camView, camID );
            inu->camFlag = 1;
            inu->actNum = 4;
            sceVu0CopyVector( inu->pos, inuPos[inu->discNum] );
            sceVu0CopyVector( inu->bodyHit.pos, inu->pos );
            SetCharPos( plw.pw, playerPos[inu->discNum] );
            FaceEachOther( inu );
        }
        else
        {
            changeCamera( 1 );
            inu->camFlag = 0;
            if ( inu->evonum == 7 && inu->grow.level == 4 )
            {
                inu->deleteCmnd( 1 );
            }
        }
        break;
    }
}

/*
================
inuCheckNote
================
*/
static void inuCheckNote( ccAnmNote *note )
{
    switch ( note->event )
    {
    case 1:
    case 2:
        if ( note->param < 2 )
        {
            pgPtr->effect();
        }
        else
        {
            ccSeSetParamInu( note->param, pgPtr );
        }
        break;
    }
}

/*
================
ccPGuso::burpEff
================
*/
void ccPGuso::burpEff()
{
    float p[4];
    float s[4];
    float offset[4];
    float m[4][4];
    float burpSize;

    sceVu0UnitMatrix( m );
    sceVu0RotMatrixZ( m, m, dirc[2] );
    ccVu0ClearVector( offset );
    switch ( grow.level )
    {
    case 0:
        offset[1] = -50.0f;
        offset[2] = 45.0f;
        burpSize = 1.0f;
        break;

    case 1:
        offset[1] = -80.0f;
        offset[2] = 55.0f;
        burpSize = 1.2f;
        break;

    case 2:
        offset[1] = -80.0f;
        offset[2] = 65.0f;
        burpSize = 2.0f;
        break;

    case 3:
        offset[1] = -100.0f;
        offset[2] = 85.0f;
        burpSize = 2.5f;
        break;
    }
    sceVu0CopyVector( p, pos );
    sceVu0ApplyMatrix( offset, m, offset );
    p[0] += offset[0];
    p[1] += offset[1];
    p[2] += offset[2];
    p[3] = 1.0f;
    ccVu0ClearVector( s );
    s[1] = -2.0f;
    s[2] = 0.5f;
    sceVu0ApplyMatrix( s, m, s );
    effSmoke( p, s, burpSize, 5, 114, 512, 32 );
}

/*
================
ccPGuso::evoEff
================
*/
void ccPGuso::evoEff()
{
    float p[4];
    float s[4];
    float offset[4];
    float m[4][4];

    sceVu0UnitMatrix( m );
    sceVu0RotMatrixZ( m, m, dirc[2] );
    ccVu0ClearVector( offset );
    switch ( grow.level )
    {
    case 0:
        offset[1] = -100.0f;
        offset[2] = 25.0f;
        break;

    case 1:
        offset[1] = -100.0f;
        offset[2] = 50.0f;
        break;

    case 2:
        offset[1] = -120.0f;
        offset[2] = 70.0f;
        break;

    case 3:
        offset[1] = -170.0f;
        offset[2] = 70.0f;
        break;
    }
    offset[0] = ccRandF( 63.0f, 31.0f ) - 32.0f;
    sceVu0CopyVector( p, pos );
    sceVu0ApplyMatrix( offset, m, offset );
    p[0] += offset[0];
    p[1] += offset[1];
    p[2] += offset[2];
    p[3] = 1.0f;
    ccVu0ClearVector( s );
    s[1] = 0.5f;
    s[2] = 3.0f;
    sceVu0ApplyMatrix( s, m, s );
    effSmoke( p, s, 4.0f, 10, 109, 512, 32 );
}

/*
================
ccPGuso::effect
================
*/
void ccPGuso::effect()
{
    ccObj *op;
    float p[4];
    float s[4];
    float offset[4];
    float m[4][4];

    if ( transparency > 0.05f && grow.level >= 4 && evonum == 6 )
    {
        speed = 10.0f;
        sceVu0UnitMatrix( m );
        sceVu0RotMatrixZ( m, m, dirc[2] );
        ccVu0ClearVector( offset );
        offset[0] = 0.0f;
        offset[1] = 200.0f;
        offset[2] = 50.0f;
        sceVu0ApplyMatrix( offset, m, offset );
        op = (ccObj *)clump->GetObjAdrsF( "OBJ_t0 fl leg2", 0, 0 );
        sceVu0CopyVector( p, pos );
        p[0] += offset[0];
        p[1] += offset[1];
        p[2] += offset[2];
        p[3] = 1.0f;
        ccVu0ClearVector( s );
        s[1] = 0.1f * ( 0.075f * ( -1.0f * speed ) * ( 10 - rand() % 5 ) );
        sceVu0ApplyMatrix( s, m, s );
        effSmoke( p, s, 3.0f, 10, 1, 512, 32 );
        ccSeOn3D( 53, pos );
    }
}

/*
================
ccPGuso::moveCam
================
*/
void ccPGuso::moveCam()
{
    switch ( grow.level )
    {
    case 0:
        ccSetDist( &camView[0], pos[0], 0.1f );
        ccSetDist( &camView[1], pos[1], 0.1f );
        ccSetDist( &camView[2], 50.0f + pos[2], 0.1f );
        // falls through: the first stage then aims as the second does

    case 1:
        ccSetDist( &camView[0], pos[0] - 10.0f, 0.1f );
        ccSetDist( &camView[1], pos[1], 0.1f );
        ccSetDist( &camView[2], 50.0f + pos[2], 0.1f );
        break;

    case 2:
    case 3:
        ccSetDist( &camView[0], pos[0] - 20.0f, 0.1f );
        ccSetDist( &camView[1], pos[1], 0.1f );
        ccSetDist( &camView[2], 80.0f + pos[2], 0.1f );
        break;
    }
    cameraSetView( camView, camID );
}

/*
================
ccPgAdultCheck
================
*/
int ccPgAdultCheck( int townNum, int pgType )
{
    int result = -1;
    GROWTH_PARAM *gp;

    if ( townNum == 0 )
    {
        return result;
    }
    if ( pgType > 2 )
    {
        return result;
    }
    gp = GetTownGrowth( saveData, townNum );
    switch ( townNum )
    {
    case 1:
        if ( gp->type[pgType] )
        {
            switch ( pgType )
            {
            case 0:
                result = 145;
                break;

            case 1:
                result = 146;
                break;

            case 2:
                result = 147;
                break;
            }
        }
        else
        {
            return -1;
        }
        break;

    case 2:
        if ( gp->type[pgType] )
        {
            switch ( pgType )
            {
            case 0:
                result = 145;
                break;

            case 1:
                result = 148;
                break;

            case 2:
                result = 149;
                break;
            }
        }
        else
        {
            return -1;
        }
        break;

    case 3:
        if ( gp->type[pgType] )
        {
            switch ( pgType )
            {
            case 0:
                result = 145;
                break;

            case 1:
                result = 150;
                break;

            case 2:
                result = 151;
                break;
            }
        }
        else
        {
            return -1;
        }
        break;

    case 4:
        if ( gp->type[pgType] )
        {
            switch ( pgType )
            {
            case 0:
                result = 145;
                break;

            case 1:
                result = 152;
                break;

            case 2:
                result = 153;
                break;
            }
        }
        else
        {
            return -1;
        }
        break;
    }
    return result - 145;
}

/*
================
ccPGuso::testDisp
================
*/
void ccPGuso::testDisp()
{
}


// gamectrl.cpp -- the command lists and targeting, the numbers that fly up, recovery requests and the game
// control thread

#include "source/gamectrl.h"
#include "source/spc.h"
#include "source/player.h"
#include "source/camera.h"
#include "system/font.h"
#include "source/uprollstr.h"
#include "source/common.h"
#include "source/party.h"
#include "system/system.h"
#include "system/sysview.h"
#include "source/mother.h"
#include "source/calc.h"
#include <math.h>
#include <string.h>

ccList2 ccDamUprStr::root;

ccChar *cmndPcRoot;
ccChar *cmndPcLast;
ccChar *cmndEneRoot;
ccChar *cmndEneLast;
ccChar *cmndObjRoot;
ccChar *cmndObjLast;
ccChar *cmndSortRoot;
ccChar *cmndTarget;
ccChar *cmndTargetPrev;
int cmndTargetFix;
int cmndTargetPriNum;
int compulsionGameOver;
int menuClrWait;

static ccRecoveryReq recoveryReq[16];
static ccFlyFont flyFontCtrl[16];

static const char ffstrLEVELDOWN[10] = { '1', '.', '2', '.', '1', ' ', '3', '4', '5', '6' };
static const char ffstrMISS[4] = { '+', ',', '-', '-' };
static const char ffstrEXP[3] = { '.', '/', '0' };
static char ffMissStr[5] = "MISS";

static void ccSortCmnd( ccChar *cmnd );
static ccChar *ccSelectTarget( int f );
static int ccCheckTargetRange( ccChar *cmnd );
static int ccCheckInAreaCmnd( ccChar *ch, int type, int dcon, float lim );
static int Int2StrFF( char *str, int r, int k );

// invented name: how far from the player the character in a command list lies
static inline float ccGetCmndDist( ccChar *cmnd )
{
    return cmnd->cmndDist;
}

// invented name: stores where the character lies from the player, for the command lists
static inline void SetCmndDist( ccChar *cmnd, float dist, float dirc )
{
    cmnd->cmndDist = dist;
    cmnd->cmndDirc = dirc;
}

/*
================
ccThGameCtrl
================
*/
#ifdef NON_MATCHING // 00517800 ccThGameCtrl__FP6ccTscb
void ccThGameCtrl( ccTscb *tsm )
{
    int ct;                                  // v0
    int fn;                                  // v0
    int i;                                   // s3
    ccCondition *con;                        // v0
    int f;                                   // v0
    int an;                                  // v0
    // int i;                                   // s2 (listed again: an inner block's local of the same name)
    int ib;                                  // s1
    ccCharBaseParam *b;                      // v0
    int df;                                  // v0
    ccSpcChar *ch;                           // v0
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    ccTscb *tscbG;                           // v0
    // int df;                                  // v0 (listed again: an inner block's local of the same name)
    // ccSpcChar *ch;                           // v0 (listed again: an inner block's local of the same name)
    // int i;                                   // s0 (listed again: an inner block's local of the same name)
    int powOld;                              // s1
    int pow;                                 // s6
    int startCnt;                            // s7
    ccPlayer *pl;                            // v0
    ccChar *cmnd;                            // v0
    int cmndNum;                             // s0
    // TODO
}
#endif

/*
================
ccSortCmnd
================
*/
static void ccSortCmnd( ccChar *cmnd )
{
    struct S
    {
        float dist;
        float dirc;
        sceVu0FVECTOR pos;
        sceVu0FVECTOR posPl;
    };
    ccChar *cmndn;
    ccChar *cmnds;
    S *s;
    ccPlayer *pl;

    pl = (ccPlayer *)ccGetPartyChar( 0 );
    if ( !pl )
    {
        return;
    }
    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->posPl, pl->posP );
    for ( ; cmnd; cmnd = cmnd->cmndLink )
    {
        if ( cmnd != pl )
        {
            sceVu0CopyVector( s->pos, cmnd->posP );
            s->pos[0] -= s->posPl[0];
            s->pos[1] -= s->posPl[1];
            s->pos[2] = 0.0f;
            s->pos[3] = 1.0f;
            s->dist = sqrtf( sceVu0InnerProduct( s->pos, s->pos ) );
            s->dirc = atan2f( s->pos[1], s->pos[0] );
            SetCmndDist( cmnd, s->dist, s->dirc );
            if ( s->dist <= 3000.0f )
            {
                cmnds = cmndSortRoot;
                if ( !cmnds )
                {
                    cmndSortRoot = cmnd;
                    cmnd->cmndSort = 0;
                }
                else if ( cmnds->cmndDist > s->dist )
                {
                    cmnd->cmndSort = cmnds;
                    cmndSortRoot = cmnd;
                }
                else
                {
                    while ( 1 )
                    {
                        cmndn = cmnds->cmndSort;
                        if ( !cmndn )
                        {
                            cmnds->cmndSort = cmnd;
                            cmnd->cmndSort = 0;
                            break;
                        }
                        if ( cmndn->cmndDist > s->dist )
                        {
                            cmnds->cmndSort = cmnd;
                            cmnd->cmndSort = cmndn;
                            break;
                        }
                        cmnds = cmndn;
                    }
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
ccSelectTarget
================
*/
#ifdef NON_MATCHING // 00518cc0 ccSelectTarget__Fi
static ccChar *ccSelectTarget( int f )
{
    int cn;
    int cia;
    ccSpcChar *spc;
    int fn;
    int cset;
    int tr;
    int ci2;
    int ci1;
    ccChar *cmnd;
    ccChar *ct1[8];
    ccChar *ct2[8];
    ccCondition *con;

    if ( ccCheckTarget( plw.pw ) )
    {
        con = &plw.pw->condition;
        if ( !con->dead && !con->sleep && !con->confusion && !con->charm && !con->paralysis )
        {
            for ( int i = 0; i < 8; i++ )
            {
                ct1[i] = ct2[i] = 0;
            }
            cmnd = cmndSortRoot;
            ci1 = 0;
            ci2 = 0;
            for ( ; cmnd; cmnd = cmnd->cmndSort )
            {
                if ( !cmnd->condition.dead )
                {
                    tr = ccCheckTargetRange( cmnd );
                    if ( tr )
                    {
                        cset = 1;
                        cia = cmnd->base->type;
                        if ( cia & 0x0700000f )
                        {
                            if ( game->inBattle )
                            {
                                cset = 0;
                            }
                            if ( game->field > 0 && game->field < 13 )
                            {
                                cset = 0;
                            }
                            if ( cmnd->condition.confusion || cmnd->condition.charm || cmnd->condition.sleep
                                || cmnd->condition.paralysis )
                            {
                                cset = 0;
                            }
                            if ( cia & 0x4 )
                            {
                                spc = (ccSpcChar *)cmnd;
                                if ( spc->actNum == 12 || spc->actNum == 13 || spc->actNum == 14 )
                            {
                                cset = 0;
                            }
                            }
                        }
                        else if ( cia & 0xe0 )
                        {
                            cset = 1;
                        }
                        else if ( cia )
                        {
                            if ( !game->inBattle || f < 2 )
                            {
                                cset = 1;
                            }
                        }
                        if ( cset )
                        {
                            if ( tr == 1 )
                            {
                                ct1[ci1++] = cmnd;
                            }
                            else if ( tr == 2 )
                            {
                                ct2[ci2++] = cmnd;
                            }
                        }
                    }
                }
            }
            cn = ci1 + ci2;
            if ( f == 2 && cn )
            {
                cmndTargetPriNum++;
                if ( cmndTargetPriNum >= cn )
                {
                    cmndTargetPriNum = 0;
                }
            }
            fn = 0;
            for ( int i = 0; i < ci1; i++ )
            {
                if ( ct1[i] && ( ct1[i]->base->type & 0xe0 ) )
                {
                    if ( fn >= cmndTargetPriNum )
                    {
                        return ct1[i];
                    }
                    fn++;
                }
            }
            if ( f )
            {
                for ( int i = 0; i < ci2; i++ )
                {
                    if ( ct2[i] && ( ct2[i]->base->type & 0xe0 ) )
                    {
                        if ( fn >= cmndTargetPriNum )
                        {
                            return ct2[i];
                        }
                        fn++;
                    }
                }
            }
            for ( int i = 0; i < ci1; i++ )
            {
                if ( ct1[i] && !( ct1[i]->base->type & 0x070000ef ) )
                {
                    if ( fn >= cmndTargetPriNum )
                    {
                        return ct1[i];
                    }
                    fn++;
                }
            }
            if ( f )
            {
                for ( int i = 0; i < ci2; i++ )
                {
                    if ( ct2[i] && !( ct2[i]->base->type & 0x070000ef ) )
                    {
                        if ( fn >= cmndTargetPriNum )
                        {
                            return ct2[i];
                        }
                        fn++;
                    }
                }
            }
            for ( int i = 0; i < ci1; i++ )
            {
                if ( ct1[i] && ( ct1[i]->base->type & 0x0700000f ) )
                {
                    if ( fn >= cmndTargetPriNum )
                    {
                        return ct1[i];
                    }
                    fn++;
                }
            }
            if ( f )
            {
                for ( int i = 0; i < ci2; i++ )
                {
                    if ( ct2[i] && ( ct2[i]->base->type & 0x0700000f ) )
                    {
                        if ( fn >= cmndTargetPriNum )
                        {
                            return ct2[i];
                        }
                        fn++;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/*
================
ccCheckTargetRange
================
*/
static int ccCheckTargetRange( ccChar *cmnd )
{
    int ret;
    ccCharBaseParam *plbase;
    ccCharBaseParam *base;
    ccPlayer *pl;

    ret = 0;
    pl = plw.pw;
    if ( pl && cmnd )
    {
        plbase = pl->base;
        base = cmnd->base;
        if ( checkCameraType() != 1 )
        {
            float rd;
            float dirc;
            sceVu0FVECTOR dircPl;
            float ds;

            rd = 300.0f;
            if ( game->inBattle )
            {
                if ( cmnd->base->type & 0x8000 )
                {
                    return 0;
                }
                if ( !( cmnd->base->type & 0x078400ef ) )
                {
                    rd = 60.0f;
                }
                else
                {
                    rd = 150.0f;
                }
            }
            if ( ccGetCmndDist( cmnd ) <= 60.0f + plbase->width + base->width )
            {
                ret = 1;
            }
            else if ( ccGetCmndDist( cmnd ) <= rd + plbase->width + base->width )
            {
                sceVu0CopyVector( dircPl, pl->dirc );
                dirc = cmnd->cmndDirc - dircPl[2];
                dirc = 1.5707964f + dirc;
                if ( dirc > PI )
                {
                    dirc -= 6.2831855f;
                }
                else if ( dirc < -PI )
                {
                    dirc += 6.2831855f;
                }
                ds = 1.2f;
                if ( dirc <= ds && dirc >= -ds )
                {
                    ret = 1;
                }
                else if ( game->inBattle )
                {
                    ds = 2.0f;
                    if ( dirc <= ds && dirc >= -ds )
                    {
                        ret = 2;
                    }
                }
            }
        }
        else
        {
            float rd;
            float dirc;
            sceVu0FVECTOR dircPl;
            float ds;

            rd = 500.0f;
            if ( game->inBattle )
            {
                if ( cmnd->base->type & 0x8000 )
                {
                    return 0;
                }
                if ( !( cmnd->base->type & 0x078400ef ) )
                {
                    rd = 60.0f;
                }
                else
                {
                    rd = 400.0f;
                }
            }
            else if ( cmnd->base->type & 0x08001f00 )
            {
                rd = 300.0f;
            }
            if ( ccGetCmndDist( cmnd ) <= rd + plbase->width + base->width )
            {
                sceVu0CopyVector( dircPl, pl->dirc );
                dirc = cmnd->cmndDirc - dircPl[2];
                dirc = 1.5707964f + dirc;
                if ( dirc > PI )
                {
                    dirc -= 6.2831855f;
                }
                else if ( dirc < -PI )
                {
                    dirc += 6.2831855f;
                }
                ds = 0.49f;
                if ( dirc <= ds && dirc >= -ds )
                {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/*
================
ccEntryCmnd
================
*/
void ccEntryCmnd( ccChar *cmnd )
{
    int ct;

    if ( ccCheckTarget( cmnd ) )
    {
        return;
    }
    ct = cmnd->base->type;
    if ( ct & 0x7 )
    {
        if ( !cmndPcLast )
        {
            cmndPcRoot = cmnd;
        }
        else
        {
            cmndPcLast->cmndLink = cmnd;
        }
        cmndPcLast = cmnd;
    }
    else if ( ct & 0xe0 )
    {
        if ( !cmndEneLast )
        {
            cmndEneRoot = cmnd;
        }
        else
        {
            cmndEneLast->cmndLink = cmnd;
        }
        cmndEneLast = cmnd;
    }
    else
    {
        if ( !cmndObjLast )
        {
            cmndObjRoot = cmnd;
        }
        else
        {
            cmndObjLast->cmndLink = cmnd;
        }
        cmndObjLast = cmnd;
    }
    cmnd->cmndLink = 0;
}

/*
================
ccDeleteCmnd
================
*/
#ifdef NON_MATCHING // 00519700 ccDeleteCmnd__FP6ccChar
void ccDeleteCmnd( ccChar *cmnd )
{
    int ct;
    ccChar *cmndt;

    if ( !ccCheckTarget( cmnd ) )
    {
        return;
    }
    ct = cmnd->base->type;
    if ( ct & 0x7 )
    {
        cmndt = cmndPcRoot;
        if ( cmndt == cmnd )
        {
            if ( !( cmndPcRoot = cmnd->cmndLink ) )
            {
                cmndPcRoot = 0;
                cmndPcLast = 0;
            }
        }
        else
        {
            for ( ; cmndt; cmndt = cmndt->cmndLink )
            {
                if ( cmndt->cmndLink == cmnd )
                {
                    cmndt->cmndLink = cmnd->cmndLink;
                    if ( !cmndt->cmndLink )
                    {
                        cmndPcLast = cmndt;
                    }
                    break;
                }
            }
        }
    }
    else if ( ct & 0xe0 )
    {
        cmndt = cmndEneRoot;
        if ( cmndt == cmnd )
        {
            if ( !( cmndEneRoot = cmnd->cmndLink ) )
            {
                cmndEneRoot = 0;
                cmndEneLast = 0;
            }
        }
        else
        {
            for ( ; cmndt; cmndt = cmndt->cmndLink )
            {
                if ( cmndt->cmndLink == cmnd )
                {
                    cmndt->cmndLink = cmnd->cmndLink;
                    if ( !cmndt->cmndLink )
                    {
                        cmndEneLast = cmndt;
                    }
                    break;
                }
            }
        }
    }
    else
    {
        cmndt = cmndObjRoot;
        if ( cmndt == cmnd )
        {
            if ( !( cmndObjRoot = cmnd->cmndLink ) )
            {
                cmndObjRoot = 0;
                cmndObjLast = 0;
            }
        }
        else
        {
            for ( ; cmndt; cmndt = cmndt->cmndLink )
            {
                if ( cmndt->cmndLink == cmnd )
                {
                    cmndt->cmndLink = cmnd->cmndLink;
                    if ( !cmndt->cmndLink )
                    {
                        cmndObjLast = cmndt;
                    }
                    break;
                }
            }
        }
    }
    if ( cmnd == cmndTarget )
    {
        ccChangeCmndTarget( 0 );
    }
}
#endif

/*
================
ccChangeCmndTarget
================
*/
void ccChangeCmndTarget( ccChar *cmnd )
{
    if ( cmnd != cmndTarget )
    {
        cmndTargetPrev = cmndTarget;
        if ( ccCheckTarget( cmnd ) )
        {
            cmndTarget = cmnd;
        }
        else
        {
            cmndTarget = 0;
        }
    }
}

/*
================
ccCheckTarget
================
*/
unsigned char ccCheckTarget( ccChar *cmnd )
{
    ccChar *cmndt;

    if ( !cmnd )
    {
        return 0;
    }
    for ( cmndt = cmndPcRoot; cmndt; cmndt = cmndt->cmndLink )
    {
        if ( cmndt == cmnd )
        {
            return 1;
        }
    }
    for ( cmndt = cmndEneRoot; cmndt; cmndt = cmndt->cmndLink )
    {
        if ( cmndt == cmnd )
        {
            return 1;
        }
    }
    for ( cmndt = cmndObjRoot; cmndt; cmndt = cmndt->cmndLink )
    {
        if ( cmndt == cmnd )
        {
            return 1;
        }
    }
    return 0;
}

/*
================
ccCheckTargetTypeId
================
*/
ccChar *ccCheckTargetTypeId( int type, int id )
{
    ccChar *cmnd;

    if ( type & 0x7 )
    {
        for ( cmnd = cmndPcRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            ccCharBaseParam *base = cmnd->base;
            if ( ( type & base->type ) && base->id == id )
            {
                return cmnd;
            }
        }
    }
    if ( type & 0xe0 )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            ccCharBaseParam *base = cmnd->base;
            if ( ( type & base->type ) && base->id == id )
            {
                return cmnd;
            }
        }
    }
    if ( type & ~0xe7 )
    {
        for ( cmnd = cmndObjRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            ccCharBaseParam *base = cmnd->base;
            if ( ( type & base->type ) && base->id == id )
            {
                return cmnd;
            }
        }
    }
    return 0;
}

/*
================
ccSearchNearPerson
================
*/
ccChar *ccSearchNearPerson( ccChar *ch, int type, int dcon, float lim )
{
    struct S
    {
        float dist;
        float distm;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    ccCondition *con;
    ccCharBaseParam *b;
    ccPlayer *pl;
    ccChar *ret;
    ccChar *cmnd;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    ret = 0;
    sceVu0CopyVector( s->pos0, ch->posP );
    s->distm = -1.0f;
    if ( type & 0x1 )
    {
        pl = (ccPlayer *)ccGetPartyChar( 0 );
        if ( pl )
        {
            b = pl->base;
            if ( ccCheckTargetTypeId( b->type, b->id ) )
            {
                if ( dcon == 6 || ( dcon == 0 && !pl->condition.dead ) || ( dcon == 2 && pl->condition.dead == 2 ) )
                {
                    sceVu0CopyVector( s->pos1, pl->posP );
                    sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                    if ( s->dist < lim )
                    {
                        if ( s->distm >= s->dist || s->distm < 0.0f )
                        {
                            ret = pl;
                            s->distm = s->dist;
                        }
                    }
                }
            }
        }
    }
    if ( type & 0x6 )
    {
        if ( cmndPcRoot )
        {
            for ( cmnd = cmndPcRoot; cmnd; cmnd = cmnd->cmndLink )
            {
                if ( ( type & cmnd->base->type ) && cmnd != ch )
                {
                    if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                    {
                        sceVu0CopyVector( s->pos1, cmnd->posP );
                        sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                        s->pos1[2] = 0.0f;
                        s->pos1[3] = 1.0f;
                        s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                        if ( s->dist < lim )
                        {
                            if ( s->distm >= s->dist || s->distm < 0.0f )
                            {
                                ret = cmnd;
                                s->distm = s->dist;
                            }
                        }
                    }
                }
            }
        }
    }
    if ( type & 0xe0 )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( type & cmnd->base->type ) && cmnd != ch )
            {
                if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                {
                    sceVu0CopyVector( s->pos1, cmnd->posP );
                    sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                    if ( s->dist < lim )
                    {
                        if ( s->distm >= s->dist || s->distm < 0.0f )
                        {
                            ret = cmnd;
                            s->distm = s->dist;
                        }
                    }
                }
            }
        }
    }
    if ( type & ~0xe7 )
    {
        for ( cmnd = cmndObjRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( type & cmnd->base->type ) && cmnd != ch )
            {
                if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                {
                    sceVu0CopyVector( s->pos1, cmnd->posP );
                    sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                    if ( s->dist < lim )
                    {
                        if ( s->distm >= s->dist || s->distm < 0.0f )
                        {
                            ret = cmnd;
                            s->distm = s->dist;
                        }
                    }
                }
            }
        }
    }
    if ( !ret )
    {
        con = &ch->condition;
        if ( con->charm || con->confusion )
        {
            ret = ch;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}

/*
================
ccCheckInAreaCmnd
================
*/
static int ccCheckInAreaCmnd( ccChar *ch, int type, int dcon, float lim )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    ccCharBaseParam *b;
    ccChar *cmnd;
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    sceVu0CopyVector( s->pos0, ch->posP );
    if ( type & 0x1 )
    {
        cmnd = ccGetPartyChar( 0 );
        if ( cmnd )
        {
            b = cmnd->base;
            if ( ccCheckTargetTypeId( b->type, b->id ) )
            {
                if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                {
                    sceVu0CopyVector( s->pos1, cmnd->posP );
                    s->pos1[0] -= s->pos0[0];
                    s->pos1[1] -= s->pos0[1];
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                    if ( lim < 0.0f || s->dist < lim )
                    {
                        ccSys->spadAdrs = (unsigned int)s;
                        return 1;
                    }
                }
            }
        }
    }
    if ( type & 0x6 )
    {
        if ( cmndPcRoot )
        {
            for ( cmnd = ccNextCmnd( cmndPcRoot ); cmnd; cmnd = cmnd->cmndLink )
            {
                if ( ( type & cmnd->base->type ) && cmnd != ch )
                {
                    if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                    {
                        sceVu0CopyVector( s->pos1, cmnd->posP );
                        s->pos1[0] -= s->pos0[0];
                        s->pos1[1] -= s->pos0[1];
                        s->pos1[2] = 0.0f;
                        s->pos1[3] = 1.0f;
                        s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                        if ( lim < 0.0f || s->dist < lim )
                        {
                            ccSys->spadAdrs = (unsigned int)s;
                            return 1;
                        }
                    }
                }
            }
        }
    }
    if ( type & 0xe0 )
    {
        for ( cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( type & cmnd->base->type ) && cmnd != ch )
            {
                if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                {
                    sceVu0CopyVector( s->pos1, cmnd->posP );
                    s->pos1[0] -= s->pos0[0];
                    s->pos1[1] -= s->pos0[1];
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                    if ( lim < 0.0f || s->dist < lim )
                    {
                        ccSys->spadAdrs = (unsigned int)s;
                        return 1;
                    }
                }
            }
        }
    }
    if ( type & ~0xe7 )
    {
        for ( cmnd = cmndObjRoot; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( type & cmnd->base->type ) && cmnd != ch )
            {
                if ( dcon == 6 || ( dcon == 0 && !cmnd->condition.dead ) || ( dcon == 2 && cmnd->condition.dead == 2 ) )
                {
                    sceVu0CopyVector( s->pos1, cmnd->posP );
                    s->pos1[0] -= s->pos0[0];
                    s->pos1[1] -= s->pos0[1];
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) );
                    if ( lim < 0.0f || s->dist < lim )
                    {
                        ccSys->spadAdrs = (unsigned int)s;
                        return 1;
                    }
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return 0;
}

/*
================
ccCalcTagPosChar
================
*/
int ccCalcTagPosChar( ccChar *cmnd, int (&hv)[4], float *ofs, int fl )
{
    struct S
    {
        sceVu0FVECTOR pos;
        sceVu0IVECTOR hv;
    };
    int ret;
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    ret = 0;
    sceVu0CopyVector( s->pos, cmnd->pos );
    if ( ccCalcTagPos( s->pos, s->hv, ofs ) )
    {
        hv[0] = s->hv[0];
        hv[1] = s->hv[1];
        if ( !fl )
        {
            if ( s->hv[0] > -128 && s->hv[0] < 640 && s->hv[1] > -32 && s->hv[1] < 480 )
            {
                ret = 1;
            }
        }
        else
        {
            if ( s->hv[0] > -20 && s->hv[0] < 532 && s->hv[1] > -16 && s->hv[1] < 464 )
            {
                ret = 1;
            }
            else
            {
                ret = 2;
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}

/*
================
ccCalcTagPos
================
*/
int ccCalcTagPos( float (&pos)[4], int (&hv)[4], float *ofs )
{
    int ret;

    ret = 0;
    sceVu0AddVector( pos, pos, ofs );
    pos[3] = 1.0f;
    sceVu0RotTransPers( hv, sysLayer.view->world_screen, pos, 0 );
    if ( (unsigned int)hv[2] < 0x0fffffff && hv[2] > 0 )
    {
        hv[0] = (int)( (float)hv[0] - 28672.0f );
        hv[0] /= 16;
        hv[1] -= 32768;
        hv[1] += 3584;
        hv[1] /= 16;
        ret = 1;
    }
    return ret;
}

/*
================
ccInitRecoveryReq
================
*/
void ccInitRecoveryReq()
{
    ccRecoveryReq *rr;
    int i;

    rr = recoveryReq;
    for ( i = 0; i < 16; i++, rr++ )
    {
        rr->cmnd = 0;
    }
}

/*
================
ccEntryRecoveryReq
================
*/
void ccEntryRecoveryReq( ccChar *c, int r )
{
    ccRecoveryReq *rr;
    int i;

    rr = recoveryReq;
    for ( i = 0; i < 16; i++, rr++ )
    {
        if ( !rr->cmnd )
        {
            rr->cmnd = c;
            rr->recovery = r;
            rr->cnt = 10;
            break;
        }
    }
}

/*
================
ccCtrlRecoveryReq
================
*/
void ccCtrlRecoveryReq()
{
    ccRecoveryReq *rr;
    int i;

    rr = recoveryReq;
    for ( i = 0; i < 16; i++, rr++ )
    {
        if ( rr->cmnd )
        {
            if ( ccCheckTarget( rr->cmnd ) && !rr->cmnd->condition.dead )
            {
                rr->cnt--;
                if ( rr->cnt <= 0 )
                {
                    rr->cmnd->EntryAffect( rr->cmnd, 7, rr->recovery, 0, 0 );
                    rr->cmnd = 0;
                }
            }
            else
            {
                rr->cmnd = 0;
            }
        }
    }
}

/*
================
ccInitFlyFont
================
*/
void ccInitFlyFont()
{
    ccFlyFont *ff;
    int i;

    ff = flyFontCtrl;
    for ( i = 0; i < 16; i++, ff++ )
    {
        ff->cnt = 0;
    }
}

/*
================
ccEntryFlyFontNum
================
*/
void ccEntryFlyFontNum( int col, int num, float *pos, float x, float y, int xofs )
{
    int i;
    ccFlyFont *ff;

    ff = flyFontCtrl;
    for ( i = 0; i < 16; i++, ff++ )
    {
        if ( !ff->cnt )
        {
            ff->cnt = 40;
            ff->color = col;
            if ( num == -1 )
            {
                strcpy( ff->str, ffMissStr );
            }
            else
            {
                ff->num = num;
                ff->str[0] = 0;
            }
            sceVu0CopyVector( ff->pos, pos );
            ff->pos[2] += 140.0f;
            ff->sx = x;
            ff->sy = y;
            ff->xofs = xofs;
            break;
        }
    }
}

/*
================
ccCtrlFlyFont
================
*/
void ccCtrlFlyFont( int t )
{
    struct S
    {
        sceVu0IVECTOR hv;
    };
    ccFlyFont *ff;
    int i;
    int sn;
    S *s;

    s = (S *)ccSpadAlloc( sizeof( S ) );
    ff = flyFontCtrl;
    for ( i = 0; i < 16; i++, ff++ )
    {
        if ( ff->cnt )
        {
            if ( !t )
            {
                ff->cnt--;
            }
            if ( ccCalcTagPos( ff->pos, s->hv, FZeroVector ) )
            {
                s->hv[0] += ff->xofs;
                s->hv[1] += -( 40 - ff->cnt ) * 3 / 2;
                if ( s->hv[0] > -64 && s->hv[0] < 576 )
                {
                    font->SetType( 2 );
                    font->Scale( ff->sx, ff->sy );
                    SetFontColor( font, ff->color );
                    SetFontPos( font, s->hv[0], s->hv[1] );
                    if ( ff->cnt < 20 )
                    {
                        SetFontAlpha( font, ff->cnt * 128 / 20 );
                    }
                    else
                    {
                        SetFontAlpha( font, 128 );
                    }
                    font->ctrl |= 0x10;
                    if ( !ff->str[0] )
                    {
                        sn = 4;
                        if ( ff->num < 10 )
                        {
                            sn = 1;
                        }
                        else if ( ff->num < 100 )
                        {
                            sn = 2;
                        }
                        else if ( ff->num < 1000 )
                        {
                            sn = 3;
                        }
                        font->MakeSignedNum( sn, ff->num );
                    }
                    else
                    {
                        font->MakePacketStr( (char *)ff->str, 0 );
                    }
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}

/*
================
Int2StrFF
================
*/
static int Int2StrFF( char *str, int r, int k )
{
    int i = 0;
    int f = 0;
    int digTbl[9] = { 0, 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000 };
    int kk;
    int rr;

    if ( r < 0 )
    {
        r = -r;
        str[i] = '7';
        i++;
    }
    for ( ; k; k-- )
    {
        kk = digTbl[k];
        rr = r / kk;
        if ( f || rr || k == 1 )
        {
            str[i] = rr + '!';
            i++;
            f = 1;
        }
        r -= rr * kk;
    }
    str[i] = 0;
    return i;
}

/*
================
ccEntryFlyFontNewExp
================
*/
ccDamUprStr *ccEntryFlyFontNewExp( int col, int exp, float *, ccChar *ch )
{
    int i;
    char str[16];

    i = Int2StrFF( str, exp, 5 );
    strcat( &str[i], ffstrEXP );
    return ccDamUprStr::AddStr( str, col, 3, ch, 1.0f, 1.0f );
}

/*
================
ccEntryFlyFontNewLevelDown
================
*/
ccDamUprStr *ccEntryFlyFontNewLevelDown( int col, float *, ccChar *ch )
{
    return ccDamUprStr::AddStr( ffstrLEVELDOWN, col, 3, ch, 1.0f, 1.0f );
}

/*
================
ccEntryFlyFontNewMiss
================
*/
ccDamUprStr *ccEntryFlyFontNewMiss( float *, ccChar *ch )
{
    return ccDamUprStr::AddStr( ffstrMISS, 0, 3, ch, 1.0f, 1.0f );
}

/*
================
ccEntryFlyFontNew
================
*/
ccDamUprStr *ccEntryFlyFontNew( int col, int num, float *, ccChar *ch, float sx, float sy )
{
    char str[16];

    if ( num == -1 )
    {
        return ccDamUprStr::AddStr( ffstrMISS, 0, 3, ch, 1.0f, 1.0f );
    }
    Int2StrFF( str, num, 5 );
    if ( num >= 1000 )
    {
        sy = sx = 1.6f;
    }
    else if ( num >= 100 )
    {
        sy = sx = 1.3f;
    }
    else
    {
        sy = sx = 1.0f;
    }
    return ccDamUprStr::AddStr( str, col, 3, ch, sx, sy );
}

// __sinit_gamectrl.cpp: the compiler's static initializer for this unit's globals


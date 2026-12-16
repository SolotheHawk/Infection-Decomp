// particle.cpp -- TODO: one-line purpose

#include "source/particle.h"
#include "system/thread.h"
#include "source/effect.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "source/common.h"
#include "source/camera.h"
#include "source/gamectrl.h"
#include "source/world_man.h"
#include "system/font.h"
#include <math.h>
#include <stdlib.h>
#include "source/calc.h"
#include "source/player.h"
#include "system/libhit.h"

static ccParticleCtrl *particleSystem;
static ccParticleCtrl *particleSystemStr;
static unsigned int generatorSerialNum;
static int particleSerialNum;
static unsigned short particleThreadStrFlag;
static unsigned short p2Num;
static float oneVector[4] = { 1.0f, 1.0f, 1.0f, 0.0f };

// Unit-private type: the debug info records it under the name S.
/*
================
SyncChar

Invented name: retail's inlined helper that ties a generator to a
character's position.
================
*/
static inline void SyncChar( ccChar *c, ccParticleGenerator *g )
{
    float *p = c->pos;
    g->syncPosType = 0;
    g->syncPos = p;
}

struct S
{
    sceVu0FVECTOR tt;
    float dist;
    float tRate;
    sceVu0FVECTOR camPos;
};

/*
================
ccThParticle
================
*/
void ccThParticle( void *data )
{
    int strFlag;
    int num = 0;                             // recorded by the debug info; nothing reads it
    ccParticleCtrl *pcp;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    strFlag = tsm->param[0];
    pcp = new ccParticleCtrl( strFlag );
    if ( strFlag != 0 )
    {
        particleSystemStr = pcp;
        tsm->name = "PARTICLE(STR)";
        tsm->func = ccThParticleStrDelete;
        tsm->tmng = 0;
        particleThreadStrFlag = 1;
    }
    else
    {
        particleSystem = pcp;
        tsm->name = "PARTICLE";
        tsm->func = ccThParticleDelete;
        tsm->tmng = 0;
    }
    for ( ;; )
    {
        tsm->Breath( 1 );
        pcp->Main();
    }
}

/*
================
ccThParticleDelete
================
*/
void ccThParticleDelete( void * )
{
    delete particleSystem;
    particleSystem = 0;
}

/*
================
ccThParticleStrDelete
================
*/
void ccThParticleStrDelete( void * )
{
    delete particleSystemStr;
    particleSystemStr = 0;
    particleThreadStrFlag = 0;
}

/*
================
ccParticleHitMark
================
*/
void ccParticleHitMark( float *pos )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[1], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    ccParticleCtrlAddGenerator( gp );
}

/*
================
ccParticleHeal
================
*/
void ccParticleHeal( ccChar *target, int )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[2], 0, 0, 0, 0 );
    SyncChar( target, gp );
    ccParticleCtrlAddGenerator( gp );
}

/*
================
ccParticleCritical
================
*/
#ifdef NON_MATCHING // 001bc540 ccParticleCritical__FP6ccChar OPEN: 1 of 99 words, register/schedule: retail clears pos with sq zero; ccVu0ClearVector emits sqc2, a u_long128 store (ccVu0ZeroVector) type-puns pos (99 of 103); an asm `sq $0, 0(%0)` clear (a probe; R18 allows only VU0 instructions) matches exactly: awaits an R18 ruling
void ccParticleCritical( ccChar *target )
{
    float pos[4];
    ccEffect *eff;
    ccParticleGenerator *gp;

    ccVu0ClearVector( pos );
    pos[2] = target->base->height * 0.5f;
    gp = new ccParticleGenerator( &particleGeneratorTbl[59], 0, 0, 0, 0 );
    SyncChar( target, gp );
    sceVu0CopyVector( gp->offset, pos );
    ccParticleCtrlAddGenerator( gp );
    eff = ccNewEffect( 151 );
    if ( eff )
    {
        sceVu0CopyVector( pos, target->pos );
        pos[2] += target->base->height * 0.5f;
        sceVu0CopyVector( eff->offset, pos );
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].i = 0;
        ( (ccEff *)eff->effPtr )->SetRenderState( S_ZENABLE, 0 );
        eff->layer = effSBL;
    }
    sceVu0CopyVector( pos, target->pos );
    if ( checkCameraShakeRange( pos ) )
    {
        cameraShake( 0, 2, 2, 0 );
    }
}
#endif

/*
================
ccParticleDying
================
*/
#ifdef NON_MATCHING // 001bc6d0 ccParticleDying__FP6ccChar OPEN: 2 of 124 words, register/schedule: retail clears pos (2 times) with sq zero; ccVu0ClearVector emits sqc2, ccVu0ZeroVector type-puns pos (127 of 129); an asm `sq $0, 0(%0)` clear (a probe; R18 allows only VU0 instructions) matches exactly: awaits an R18 ruling
void ccParticleDying( ccChar *target )
{
    float pos[4];
    ccEffect *eff;
    ccParticleGenerator *gp;

    ccVu0ClearVector( pos );
    pos[2] = target->base->height + 15.0f;
    gp = new ccParticleGenerator( &particleGeneratorTbl[60], 0, 0, 0, 0 );
    SyncChar( target, gp );
    sceVu0CopyVector( gp->offset, pos );
    ccParticleCtrlAddGenerator( gp );
    ccVu0ClearVector( pos );
    pos[2] = target->base->height * 0.5f;
    gp = new ccParticleGenerator( &particleGeneratorTbl[206], 0, 0, 0, 0 );
    SyncChar( target, gp );
    sceVu0CopyVector( gp->offset, pos );
    ccParticleCtrlAddGenerator( gp );
    eff = ccNewEffect( 150 );
    if ( eff )
    {
        sceVu0CopyVector( pos, target->pos );
        pos[2] += target->base->height * 0.5f;
        sceVu0CopyVector( eff->offset, pos );
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].i = 0;
        ( (ccEff *)eff->effPtr )->SetRenderState( S_ZENABLE, 0 );
        eff->layer = effSBL;
    }
}
#endif

/*
================
ccParticleNoDamage
================
*/
#ifdef NON_MATCHING // 001bc8c0 ccParticleNoDamage__FP6ccChar OPEN: 1 of 116 words, register/schedule: retail clears pos with sq zero; ccVu0ClearVector emits sqc2, ccVu0ZeroVector type-puns pos (118 of 121); an asm `sq $0, 0(%0)` clear (a probe; R18 allows only VU0 instructions) matches exactly: awaits an R18 ruling
void ccParticleNoDamage( ccChar *target )
{
    float pos[4];
    ccEffect *eff;
    ccParticleGenerator *gp;

    ccVu0ClearVector( pos );
    pos[2] = target->base->height + 15.0f;
    gp = new ccParticleGenerator( &particleGeneratorTbl[207], 0, 0, 0, 0 );
    SyncChar( target, gp );
    sceVu0CopyVector( gp->offset, pos );
    ccParticleCtrlAddGenerator( gp );
    gp = new ccParticleGenerator( &particleGeneratorTbl[208], 0, 0, 0, 0 );
    SyncChar( target, gp );
    sceVu0CopyVector( gp->offset, pos );
    ccParticleCtrlAddGenerator( gp );
    eff = ccNewEffect( 152 );
    if ( eff )
    {
        sceVu0CopyVector( pos, target->pos );
        pos[2] += target->base->height * 0.5f;
        sceVu0CopyVector( eff->offset, pos );
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].i = 0;
        ( (ccEff *)eff->effPtr )->SetRenderState( S_ZENABLE, 0 );
        eff->layer = effSBL;
    }
}
#endif

/*
================
ccParticleAttributeCritical
================
*/
#ifdef NON_MATCHING // 001bca90 ccParticleAttributeCritical__FP6ccChar OPEN: 1 of 108 words, register/schedule: retail clears pos with sq zero; ccVu0ClearVector emits sqc2, ccVu0ZeroVector type-puns pos (63 of 109); an asm `sq $0, 0(%0)` clear (a probe; R18 allows only VU0 instructions) matches exactly: awaits an R18 ruling
void ccParticleAttributeCritical( ccChar *target )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float pos[4];
    int col1;
    int col2;

    col1 = target->CheckCharAttribute( 1 );
    switch ( col1 )
    {
    case 2:
        col2 = 209;
        break;
    case 3:
        col2 = 205;
        break;
    case 4:
        col2 = 44;
        break;
    case 5:
        col2 = 207;
        break;
    case 6:
        col2 = 206;
        break;
    case 7:
        col2 = 208;
        break;
    default:
        col2 = 209;
        break;
    }
    ccVu0ClearVector( pos );
    eff = effAttributeCritical( target );
    if ( eff )
    {
        pos[2] = target->base->height * 0.5f;
        gp = new ccParticleGenerator( &particleGeneratorTbl[59], 0, 0, 0, 0 );
        gp->SyncPos( eff->posT );
        sceVu0CopyVector( gp->offset, pos );
        gp->pTexMod = col2;
        ccParticleCtrlAddGenerator( gp );
        sceVu0CopyVector( pos, target->pos );
        if ( checkCameraShakeRange( pos ) )
        {
            cameraShake( 0, 2, 2, 0 );
        }
    }
}
#endif

/*
================
ccParticleAttributeGuard
================
*/
void ccParticleAttributeGuard( ccChar *target, ccChar *attacker )
{
    ccEffect *eff;

    if ( ccCheckTarget( target ) && ccCheckTarget( attacker )
        && effCheckAttributeGuardEntry( target ) == -1 )
    {
        eff = effAttributeGuard( target, attacker );
        if ( eff )
        {
            effAddAttributeGuardEntry( target );
        }
    }
}

/*
================
ccParticleExplode
================
*/
void ccParticleExplode( float *pos, float *speed, float scale, int type )
{
    int pt;
    ccParticle *pp;

    switch ( type )
    {
    case 0:
        pt = 10;
        break;
    case 1:
        pt = 155;
        break;
    case 2:
        pt = 44;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        pt = type + 202;
        break;
    }
    pp = ccParticleSetup( pt, pos, -1, 0, 0 );
    if ( pp )
    {
        sceVu0CopyVector( pp->velocity, speed );
        pp->speed = fabs(
            sqrtf( sceVu0InnerProduct( pp->velocity, pp->velocity ) ) );
        pp->scale[1] = scale;
        pp->scale[0] = scale;
    }
}

/*
================
ccParticleForceField::Calc
================
*/
#ifdef NON_MATCHING // 001bcde0 Calc__20ccParticleForceFieldFPv OPEN: 675 of 718 words, size/frame: retail keeps n[3] on the stack and reloads this->param after every call (frame 224); ours promotes n to registers and holds param in a saved register (frame 256)
int ccParticleForceField::Calc( void *p )
{
    float rr;
    int nf;
    int ff;
    int n[3];
    int k;
    int j;
    int i;
    short ss;
    float f2;
    float f1;
    float mm[4][4];
    float qq[4];
    float nv[4];
    float tt[4];
    ccParticleGenerator *gp;
    ccParticle *p2;

    p2 = (ccParticle *)p;
    gp = p2->gene;
    switch ( param->fieldType )
    {
    case 0:
    case 1:
    case 2:
    case 3:
        switch ( param->forceType )
        {
        case 0:
            if ( param->calcType == 1 )
            {
                sceVu0ScaleVector( tt, p2->dirc, param->force[0] );
                sceVu0AddVector( p2->pos, p2->pos, tt );
            }
            else if ( param->calcType == 0 )
            {
                sceVu0AddVector( p2->pos, p2->pos, param->force );
            }
            break;
        case 1:
            if ( param->calcType == 1 )
            {
                p2->speed += param->force[0];
                sceVu0ScaleVector( tt, p2->dirc, param->force[0] );
                sceVu0AddVector( p2->velocity, p2->velocity, tt );
            }
            else if ( param->calcType == 0 )
            {
                sceVu0AddVector( p2->velocity, p2->velocity, param->force );
            }
            break;
        case 2:
            if ( param->calcType == 1 )
            {
                p2->rotate[1] += param->rotate;
                f1 = DEG2RAD( p2->rotate[1] );
                p2->offset[0] = param->radius * cosf( f1 );
                p2->offset[1] = param->radius * sinf( f1 );
            }
            else if ( param->calcType == 0 )
            {
                if ( p2->syncFlag )
                {
                    sceVu0SubVector( tt, FZeroVector, p2->pos );
                }
                else
                {
                    sceVu0SubVector( tt, p2->gene->pos, p2->pos );
                }
                tt[2] = 0.0f;
                p2->rotate[1] += param->rotate;
                ss = RAD2DEG( atan2f( tt[1], tt[0] ) );
                f1 = DEG2RAD( p2->rotate[1] + ss );
                rr = sqrtf( sceVu0InnerProduct( tt, tt ) );
                p2->offset[0] = tt[0] + rr * cosf( f1 );
                p2->offset[1] = tt[1] + rr * sinf( f1 );
            }
            break;
        case 3:
            if ( p2->style == 1 )
            {
                for ( i = 0; i < 3; i++ )
                {
                    ss = RAD2DEG( p2->rot[i] );
                    p2->rot[i] = DEG2RAD( ss + RAD2DEG( param->force[i] ) );
                }
            }
            break;
        case 4:
            sceVu0AddVector( p2->pos, p2->pos, param->force );
            break;
        case 6:
        case 7:
        case 8:
            f1 = (float)p2->cnt;
            if ( f1 > param->force[2] )
            {
                f1 = param->force[2];
            }
            f1 = f1 * ( param->force[1] - param->force[0] ) / param->force[2] + param->force[0];
            if ( param->forceType == 6 )
            {
                sceVu0ScaleVector( p2->scale, oneVector, f1 );
                sceVu0ScaleVector( p2->scale, p2->scale, p2->size );
                sceVu0CopyVector( tt, oneVector );
                if ( param->force[3] < 1.0f )
                {
                    tt[0] = param->force[3];
                }
                else
                {
                    tt[1] = 1.0f / param->force[3];
                }
                sceVu0MulVector( p2->scale, p2->scale, tt );
                p2->scale[3] = 1.0f;
            }
            else if ( param->forceType == 7 )
            {
                p2->scale[0] = p2->size * f1;
            }
            else if ( param->forceType == 8 )
            {
                p2->scale[1] = p2->size * f1;
            }
            break;
        case 9:
            sceVu0CopyVector( p2->scale, param->force );
            sceVu0CopyVector( tt, oneVector );
            if ( param->force[3] < 1.0f )
            {
                tt[0] = param->force[3];
            }
            else
            {
                tt[1] = 1.0f / param->force[3];
            }
            sceVu0MulVector( p2->scale, p2->scale, tt );
            p2->scale[3] = 1.0f;
            break;
        case 10:
            if ( (int)param->force[3] == 0 )
            {
                i = p2->cnt;
                j = (int)param->force[2];
                k = i / ( j / 2 );
                i = i % ( j / 2 );
                if ( k & 1 )
                {
                    i = j / 2 - i;
                }
                f1 = param->force[0] + (float)i * ( param->force[1] - param->force[0] ) / param->force[2];
            }
            sceVu0ScaleVector( p2->scale, oneVector, f1 );
            p2->scale[3] = 1.0f;
            break;
        case 11:
            p2->rotate[3] += param->rotate;
            break;
        case 12:
            p2->rotate[3] = param->rotate;
            break;
        case 13:
            sceVu0CopyVector( p2->rot, param->force );
            p2->rot[3] = 1.0f;
            break;
        case 14:
            sceVu0SubVector( tt, gp->pos2, gp->pos );
            rr = sqrtf( sceVu0InnerProduct( tt, tt ) );
            sceVu0Normalize( tt, tt );
            sceVu0ScaleVectorXYZ( p2->pos, tt, p2->temp );
            p2->pos[3] = 1.0f;
            break;
        case 15:
            nf = (int)( param->force[0] + param->force[1] + param->force[2] + param->force[3] );
            n[0] = (int)param->force[0];
            n[1] = (int)param->force[1];
            n[1] = n[0] + n[1];
            n[2] = (int)param->force[2];
            n[2] = n[1] + n[2];
            ff = p2->cnt % nf;
            if ( (int)param->force[0] != 0 && ff < n[0] )
            {
                p2->transparency = (float)ff / param->force[0];
            }
            else if ( (int)param->force[1] != 0 && ff < n[1] )
            {
                p2->transparency = 1.0f;
            }
            else if ( (int)param->force[2] != 0 && ff < n[2] )
            {
                p2->transparency = ( param->force[2] - (float)( ff - n[1] ) ) / param->force[2];
            }
            else
            {
                p2->transparency = 0.0f;
            }
            break;
        case 16:
            if ( param->calcType == 1 && gp )
            {
                sceVu0SubVector( tt, gp->pos2, gp->pos );
                rr = sqrtf( sceVu0InnerProduct( tt, tt ) );
                sceVu0Normalize( nv, tt );
                normal2Angle( tt, nv );
                sceVu0UnitMatrix( mm );
                sceVu0RotMatrixX( mm, mm, tt[0] );
                sceVu0RotMatrixZ( mm, mm, tt[2] );
                f2 = gp->param ? gp->param->gRadius : 0.0f;
                tt[1] = rr * (float)p2->ofstD * -0.01f;
                tt[0] = (float)p2->ofstR * f2 * 0.01f;
                sceVu0ApplyMatrix( tt, mm, tt );
                p2->rotate[1] += param->rotate;
                ccSetQuaternion( qq, nv, DEG2RAD( p2->rotate[1] ) );
                ccQuaternionToMatrix( mm, qq );
                sceVu0ApplyMatrix( p2->pos, mm, tt );
                p2->pos[3] = 1.0f;
            }
            break;
        }
        if ( param->forceType == 1 )
        {
            if ( param->force[0] < 0.0f && p2->speed <= 0.0f )
            {
                p2->speed = 0.0f;
                ccVu0ZeroVector( p2->velocity );
                return 1;
            }
            if ( param->fieldType == 3 )
            {
                sceVu0SubVector( tt, p2->pos, p2->gene->pos );
                f1 = sqrtf( sceVu0InnerProduct( tt, tt ) );
                f2 = sqrtf( sceVu0InnerProduct( p2->velocity, p2->velocity ) );
                if ( f1 <= f2 * 2.0f )
                {
                    p2->endFlag = 1;
                }
            }
        }
        break;
    }
    return 0;
}
#endif

/*
================
ccParticleGenerator::ccParticleGenerator
================
*/
ccParticleGenerator::ccParticleGenerator( ccParticleGeneratorParam *p, ccParticleForceFieldParam *f1, ccParticleForceFieldParam *f2, ccParticleForceFieldParam *f3, ccParticleForceFieldParam *f4 )
{
    int i;
    ccParticleForceFieldParam *f;

    param = p;
    pCnt = 0;
    gAge = 0;
    pNum = 0;
    regularlyOfst = 0;
    distSW = 1;
    syncRot = 0;
    syncPos = 0;
    syncPos2 = 0;
    syncSW = 0;
    if ( p )
    {
        gRate = param->pGenRate / 30.0f;
    }
    else
    {
        gRate = 0;
    }
    if ( gRate < 1.0f )
    {
        gRateCnt = 1.0f - gRate;
    }
    else
    {
        gRateCnt = 0;
    }
    syncPosType = 0;
    syncPosType2 = 0;
    strFlag = 0;
    pauseFlag = 0;
    next = 0;
    if ( param )
    {
        for ( i = 0; i < 4; i++ )
        {
            f = 0;
            switch ( i )
            {
            case 0:
                f = f1;
                break;
            case 1:
                f = f2;
                break;
            case 2:
                f = f3;
                break;
            case 3:
                f = f4;
                break;
            }
            if ( !f && param->ffNum[i] != -1 )
            {
                f = &particleForceFieldTbl[param->ffNum[i]];
            }
            if ( f )
            {
                ff[i] = new ccParticleForceField( f );
            }
            else
            {
                ff[i] = 0;
            }
        }
        gSyncFlag = param->gSync;
        pSyncFlag = param->pSync;
        gLife = param->gLife;
        pLife = param->pLife;
    }
    else
    {
        for ( i = 0; i < 4; i++ )
        {
            ff[i] = 0;
        }
        gSyncFlag = 0;
        pSyncFlag = 0;
        gLife = -999;
        pLife = -999;
    }
    layer = 0;
    pStopFlag = 0;
    ccVu0ZeroVector( rot );
    ccVu0ClearVector( pos );
    ccVu0ClearVector( pos2 );
    ccVu0ClearVector( offset );
    ccVu0ClearVector( offset2 );
    killFlag = 0;
    endFlag = 0;
    sn = generatorSerialNum;
    generatorSerialNum++;
    pTexMod = -1;
}

/*
================
ccParticleGenerator::~ccParticleGenerator
================
*/
ccParticleGenerator::~ccParticleGenerator()
{
    int i;

    for ( i = 0; i < 4; i++ )
    {
        if ( ff[i] )
        {
            delete ff[i];
        }
    }
}

/*
================
ccParticleGenerator::Generate
================
*/
void *ccParticleGenerator::Generate()
{
    int n;
    int i;
    float f;
    float r;
    float rr;
    float fc[4];
    float tt[4];
    float mm[4][4];
    ccParticle *pp;

    pp = ccParticleCtrlGenerateParticle();
    if ( !pp )
    {
        return 0;
    }
    n = rand() >> 3;
    i = pTexMod;
    if ( i == -1 )
    {
        i = param->pTex;
    }
    pp->Setup( this, i, param->pPatRnd, distSW );
    ccParticleCtrlParticleCountUp();
    p2Num++;
    pCnt++;
    pNum++;
    switch ( param->rType )
    {
    case 0:
        if ( param->pSync )
        {
            ccVu0ClearVector( pp->pos );
        }
        else
        {
            sceVu0CopyVector( pp->pos, pos );
            pp->pos[3] = 1.0f;
        }
        break;
    case 1:
        rr = param->gRadius - param->gRadius * param->gRadiusRR * (float)( n % 101 ) / 100.0f;
        if ( param->dType == 3 )
        {
            i = param->pGenRate;
            i = regularlyOfst + param->pDirc + pNum * 65536 / i;
            f = DEG2RAD( i );
            fc[0] = rr * sinf( f );
            fc[1] = -rr * cosf( f );
            fc[2] = 0.0f;
        }
        else
        {
            f = DEG2RAD( n << 8 & 0xff00 );
            fc[0] = rr * sinf( f );
            fc[1] = -rr * cosf( f );
            fc[2] = 0.0f;
        }
        if ( param->pSync )
        {
            sceVu0CopyVector( pp->pos, fc );
        }
        else
        {
            sceVu0AddVector( pp->pos, pos, fc );
            pp->pos[3] = 1.0f;
        }
        break;
    case 2:
        r = param->gRadius - param->gRadius * param->gRadiusRR * (float)( n % 101 ) / 100.0f;
        f = DEG2RAD( n % 28672 - 12288 );
        fc[2] = r * sinf( f );
        r = r * cosf( f );
        f = DEG2RAD( n << 8 & 0xff00 );
        fc[0] = r * sinf( f );
        fc[1] = -r * cosf( f );
        if ( param->pSync )
        {
            sceVu0CopyVector( pp->pos, fc );
        }
        else
        {
            sceVu0AddVector( pp->pos, pos, fc );
            pp->pos[3] = 1.0f;
        }
        break;
    case 3:
        r = param->gRadius - param->gRadius * param->gRadiusRR * (float)( n % 101 ) / 100.0f;
        sceVu0ScaleVector( fc, Polyhedron82Table[( n >> 5 ) % 42], r );
        if ( param->pSync )
        {
            sceVu0CopyVector( pp->pos, fc );
        }
        else
        {
            sceVu0AddVector( pp->pos, pos, fc );
            pp->pos[3] = 1.0f;
        }
        break;
    case 4:
        sceVu0SubVector( fc, pos2, pos );
        rr = sqrtf( sceVu0InnerProduct( fc, fc ) );
        sceVu0Normalize( fc, fc );
        if ( param->dType == 3 )
        {
            pp->temp = rr * pNum / ( 1.0f + param->pGenRate );
        }
        else
        {
            i = n & 0x3f00;
            pp->temp = rr * i / 16128.0f;
        }
        sceVu0ScaleVectorXYZ( fc, fc, pp->temp );
        if ( param->pSync )
        {
            sceVu0CopyVector( pp->pos, fc );
        }
        else
        {
            sceVu0AddVector( pp->pos, pos, fc );
            pp->pos[3] = 1.0f;
        }
        break;
    case 5:
        sceVu0SubVector( fc, pos2, pos );
        sceVu0CopyVector( tt, fc );
        sceVu0Normalize( fc, fc );
        normal2Angle( fc, fc );
        sceVu0UnitMatrix( mm );
        sceVu0RotMatrixX( mm, mm, fc[0] );
        sceVu0RotMatrixZ( mm, mm, fc[2] );
        i = param->gRadiusRR * ( n % 101 );
        rr = param->gRadius - param->gRadius * i / 100.0f;
        f = DEG2RAD( n << 8 & 0xff00 );
        fc[0] = rr * sinf( f );
        fc[1] = 0.0f;
        fc[2] = -rr * cosf( f );
        fc[3] = 1.0f;
        sceVu0ApplyMatrix( fc, mm, fc );
        r = sqrtf( sceVu0InnerProduct( tt, tt ) );
        sceVu0Normalize( tt, tt );
        if ( param->dType == 3 )
        {
            f = r * pNum / ( 1.0f + param->pGenRate );
        }
        else
        {
            f = r * ( n & 0x3f00 ) / 16128.0f;
        }
        sceVu0ScaleVectorXYZ( tt, tt, f );
        sceVu0AddVector( fc, fc, tt );
        fc[3] = 1.0f;
        if ( param->pSync )
        {
            sceVu0CopyVector( pp->pos, fc );
            pp->rotate[1] = rand() & 0xfc00;
            pp->ofstR = 100 - i;
            pp->ofstD = f * 100.0f / r;
        }
        else
        {
            sceVu0AddVector( pp->pos, pos, fc );
            pp->pos[3] = 1.0f;
        }
        break;
    }
    n = rand() >> 3;
    switch ( param->dType )
    {
    case 0:
    case 5:
        f = DEG2RAD( param->pRange - param->pRangeRR / 2 + param->pRangeRR * ( n & 0xff ) / 256 );
        fc[2] = sinf( f );
        r = cosf( f );
        f = DEG2RAD( param->pDirc - param->pDircRR / 2 + param->pDircRR * ( n >> 12 & 0xff ) / 256 );
        fc[0] = r * sinf( f );
        fc[1] = -r * cosf( f );
        sceVu0Normalize( pp->dirc, fc );
        pp->dirc[3] = 1.0f;
        sceVu0ApplyMatrix( pp->dirc, mat, pp->dirc );
        pp->dirc[3] = 1.0f;
        if ( param->dType == 5 )
        {
            normal2Angle( pp->rot, pp->dirc );
        }
        pp->speed = param->pIV - param->pIV * param->pIVRR * (float)( n % 101 ) / 100.0f;
        sceVu0ScaleVector( pp->velocity, pp->dirc, pp->speed );
        break;
    case 1:
        if ( param->rType == 5 )
        {
            if ( param->pSync )
            {
                sceVu0SubVector( pp->dirc, pp->pos, tt );
                sceVu0Normalize( pp->dirc, pp->dirc );
            }
            else
            {
                sceVu0AddVector( tt, tt, pos );
                sceVu0SubVector( pp->dirc, pp->pos, tt );
                sceVu0Normalize( pp->dirc, pp->dirc );
            }
            pp->dirc[3] = 1.0f;
        }
        else
        {
            if ( param->pSync )
            {
                sceVu0Normalize( pp->dirc, pp->pos );
            }
            else
            {
                sceVu0SubVector( pp->dirc, pp->pos, pos );
                sceVu0Normalize( pp->dirc, pp->dirc );
            }
            pp->dirc[3] = 1.0f;
        }
        sceVu0ApplyMatrix( pp->dirc, mat, pp->dirc );
        pp->dirc[3] = 1.0f;
        pp->speed = param->pIV - param->pIV * param->pIVRR * (float)( ( n >> 16 ) % 101 ) / 100.0f;
        sceVu0ScaleVector( pp->velocity, pp->dirc, pp->speed );
        break;
    case 2:
        if ( param->pSync )
        {
            sceVu0SubVector( pp->dirc, FZeroVector, pp->pos );
            sceVu0Normalize( pp->dirc, pp->dirc );
        }
        else
        {
            sceVu0SubVector( pp->dirc, pos, pp->pos );
            sceVu0Normalize( pp->dirc, pp->dirc );
        }
        pp->dirc[3] = 1.0f;
        sceVu0ApplyMatrix( pp->dirc, mat, pp->dirc );
        pp->dirc[3] = 1.0f;
        pp->speed = param->pIV - param->pIV * param->pIVRR * (float)( ( n >> 16 ) % 101 ) / 100.0f;
        sceVu0ScaleVector( pp->velocity, pp->dirc, pp->speed );
        break;
    case 4:
        f = DEG2RAD( ( n & 0x7f00 ) - 0x4000 );
        fc[2] = sinf( f );
        r = cosf( f );
        f = DEG2RAD( n >> 5 & 0xff00 );
        fc[0] = r * sinf( f );
        fc[1] = -r * cosf( f );
        sceVu0Normalize( pp->dirc, fc );
        pp->dirc[3] = 1.0f;
        sceVu0ApplyMatrix( pp->dirc, mat, pp->dirc );
        pp->dirc[3] = 1.0f;
        pp->speed = param->pIV - param->pIV * param->pIVRR * (float)( n % 101 ) / 100.0f;
        sceVu0ScaleVector( pp->velocity, pp->dirc, pp->speed );
        break;
    }
    n = rand() >> 3;
    if ( param->pRotRnd == 1 && pp->style == 0 )
    {
        pp->rotate[3] = n & 0xfff0;
    }
    n = rand() >> 3;
    pp->lifeTime = param->pLife - param->pLife * param->pLifeRR * (float)( n % 101 ) / 100.0f;
    pp->layer = layer;
    pp->strFlag = strFlag;
    return pp;
}

/*
================
ccParticleGenerator::Main
================
*/
void ccParticleGenerator::Main()
{
    int a;
    int b;

    if ( strEffectStopFlag && strFlag )
    {
        return;
    }
    if ( gSyncFlag && syncRot )
    {
        sceVu0CopyVector( rot, syncRot );
    }
    if ( syncPosType )
    {
        if ( gSyncFlag && syncPos )
        {
            sceVu0AddVector( pos, offset, syncPos + 4 );
            pos[3] = 1.0f;
        }
    }
    else if ( gSyncFlag && syncPos )
    {
        sceVu0AddVector( pos, offset, syncPos );
        pos[3] = 1.0f;
    }
    if ( syncPosType2 )
    {
        if ( gSyncFlag && syncPos2 )
        {
            sceVu0AddVector( pos2, offset2, syncPos2 + 4 );
            pos2[3] = 1.0f;
        }
    }
    else if ( gSyncFlag && syncPos2 )
    {
        sceVu0AddVector( pos2, offset2, syncPos2 );
        pos2[3] = 1.0f;
    }
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrix( mat, mat, rot );
    if ( pauseFlag )
    {
        return;
    }
    if ( killFlag >= 2 || ( syncSW && !*syncSW ) || ( gLife != -1 && gAge >= gLife ) )
    {
        if ( killFlag < 2 )
        {
            ParticleKill();
        }
        if ( pCnt <= 0 )
        {
            endFlag = 1;
        }
    }
    else
    {
        a = (int)gRateCnt;
        gRateCnt += gRate;
        b = (int)gRateCnt;
        switch ( param->gType )
        {
        case 0:
            if ( a != b )
            {
                b = b - a;
                for ( a = 0; a < b; a++ )
                {
                    Generate();
                }
            }
            break;
        case 1:
            Generate();
            break;
        case 2:
            if ( pNum == 0 )
            {
                for ( a = 0; (float)a < param->pGenRate; a++ )
                {
                    Generate();
                }
            }
            break;
        }
    }
    if ( param->gLife != -1 && gAge >= 0 )
    {
        gAge++;
    }
}

/*
================
ccParticleGenerator::ParticleKill
================
*/
void ccParticleGenerator::ParticleKill()
{
    if ( ccCheckParticleGenerator( this ) )
    {
        killFlag = 2;
    }
}

/*
================
ccParticleGenerator::ParticleDelete
================
*/
void ccParticleGenerator::ParticleDelete()
{
    if ( ccCheckParticleGenerator( this ) )
    {
        killFlag = 3;
    }
}

/*
================
ccParticle::Setup
================
*/
#ifdef NON_MATCHING // 001bf0f0 Setup__10ccParticleFP19ccParticleGeneratoriii OPEN: 78 of 508 words, size/frame: retail clears dirc, rot, offset, velocity with sq zero and recomputes the particleTbl address after each call; ccVu0ClearVector emits sqc2, ccVu0ZeroVector lets the compiler keep the address in a saved register (457 of 504); with an asm `sq $0` clear (a probe; R18) 10 of 504 words remain: retail loads pChar before color for the final transparency store
void ccParticle::Setup( ccParticleGenerator *genPtr, int pTex, int patNum, int distCheck )
{
    int texture;
    int orgCLUT;
    int texOffset;
    int rt;
    ccEff *tex;

    rt = 0;
    gene = genPtr;
    dispSW = 1;
    distSW = distCheck != 0;
    strFlag = 0;
    if ( gene )
    {
        killFlag = gene->killFlag != 0;
        syncFlag = gene->pSyncFlag;
    }
    else
    {
        killFlag = 0;
        syncFlag = 0;
    }
retry:
    switch ( pTex )
    {
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
        texture = 0;
        orgCLUT = 101;
        break;
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
        texture = 1;
        orgCLUT = 109;
        break;
    case 118:
    case 119:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
        texture = 2;
        orgCLUT = 118;
        break;
    case 125:
    case 126:
    case 127:
    case 128:
    case 129:
    case 130:
    case 131:
        texture = 3;
        orgCLUT = 125;
        break;
    case 132:
    case 133:
        texture = 4;
        orgCLUT = 132;
        break;
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 140:
        texture = 5;
        orgCLUT = 134;
        break;
    case 141:
    case 142:
        texture = 6;
        orgCLUT = 141;
        break;
    case 143:
    case 144:
    case 145:
    case 146:
    case 147:
        texture = 7;
        orgCLUT = 143;
        break;
    case 148:
    case 149:
        texture = 8;
        orgCLUT = 148;
        break;
    case 150:
    case 151:
    case 152:
    case 153:
        texture = 9;
        orgCLUT = 150;
        break;
    case 154:
    case 155:
        texture = 10;
        orgCLUT = 154;
        break;
    case 156:
    case 157:
    case 158:
        texture = 11;
        orgCLUT = 156;
        break;
    case 159:
    case 160:
        texture = 12;
        orgCLUT = 159;
        break;
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
    case 167:
        texture = 32;
        orgCLUT = 161;
        break;
    case 168:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
        texture = 33;
        orgCLUT = 168;
        break;
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case 181:
        texture = 35;
        orgCLUT = 175;
        break;
    case 182:
    case 183:
        texture = 38;
        orgCLUT = 182;
        break;
    case 184:
    case 185:
        texture = 39;
        orgCLUT = 184;
        break;
    case 186:
    case 187:
        texture = 40;
        orgCLUT = 186;
        break;
    case 188:
    case 189:
        texture = 41;
        orgCLUT = 188;
        break;
    case 190:
    case 191:
    case 192:
    case 193:
    case 194:
    case 195:
    case 196:
        texture = 42;
        orgCLUT = 190;
        break;
    case 197:
    case 198:
    case 199:
    case 200:
    case 201:
    case 202:
    case 203:
        texture = 43;
        orgCLUT = 197;
        break;
    case 204:
    case 205:
    case 206:
    case 207:
    case 208:
    case 209:
        texture = 44;
        orgCLUT = 204;
        break;
    case 210:
    case 211:
    case 212:
    case 213:
    case 214:
    case 215:
    case 216:
        texture = 46;
        orgCLUT = 210;
        break;
    case 217:
    case 218:
    case 219:
    case 220:
    case 221:
    case 222:
    case 223:
        texture = 47;
        orgCLUT = 217;
        break;
    case 224:
    case 225:
    case 226:
    case 227:
    case 228:
    case 229:
    case 230:
        texture = 50;
        orgCLUT = 224;
        break;
    case 231:
    case 232:
    case 233:
    case 234:
    case 235:
    case 236:
        texture = 57;
        orgCLUT = 143;
        break;
    case 238:
    case 239:
    case 240:
    case 241:
    case 242:
        texture = 59;
        orgCLUT = 237;
        break;
    case 243:
    case 244:
        texture = 84;
        orgCLUT = 243;
        break;
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 237:
    default:
        texture = pTex;
        orgCLUT = 0;
        break;
    }
    if ( rt == 0 && patNum != 0 )
    {
        texOffset = rand() % patNum;
        if ( particleTbl[texture].style == 0 )
        {
            if ( particleTbl[texture].anm == 0 || particleTbl[texture].anm == 1 )
            {
                pTex += texOffset;
            }
        }
        else
        {
            pTex += texOffset;
        }
        rt = 1;
        goto retry;
    }
    anmPat = 0;
    texID = pTex;
    SetStyle( particleTbl[texture].style );
    SetAnmType( particleTbl[texture].anm );
    switch ( style )
    {
    case 0:
        tex = new ccEff;
        if ( tex )
        {
            tex->Init( (ccEffChunk *)particleCcsAdrs[texture], 1 );
        }
        pChar = tex;
        ( (ccEff *)pChar )->SetFogSw( 0 );
        if ( orgCLUT )
        {
            ( (ccEff *)pChar )->tex.clutChunk = (ccClutChunk *)particleCcsAdrs[pTex];
        }
        break;
    case 1:
        pChar = new ccClump( (ccClumpChunk *)particleCcsAdrs[texture] );
        ( (ccClump *)pChar )->Duplicate( 0x3800 );
        ( (ccClump *)pChar )->SetFogSw( 0 );
        if ( orgCLUT )
        {
            ( (ccClump *)pChar )->ChangeClut( (ccClutChunk *)particleCcsAdrs[pTex], (ccClutChunk *)particleCcsAdrs[orgCLUT] );
        }
        break;
    case 2:
        pChar = new ccAnm;
        ( (ccAnm *)pChar )->SetAnm( (ccAnmChunk *)particleCcsAdrs[texture], 0 );
        ( (ccAnm *)pChar )->SetFogSw( 0 );
        if ( orgCLUT )
        {
            ( (ccAnm *)pChar )->ChangeClut( (ccClutChunk *)particleCcsAdrs[pTex], (ccClutChunk *)particleCcsAdrs[orgCLUT] );
        }
        break;
    }
    if ( particleTbl[texture].pat != 0 )
    {
        if ( particleTbl[texture].anm == 3 || ( particleTbl[texture].style == 0 && particleTbl[texture].anm != 0 ) )
        {
            anmPat = rand() % ( (ccEff *)pChar )->patNum;
        }
    }
    sn = particleSerialNum++;
    ccVu0ClearVector( dirc );
    ccVu0ClearVector( rot );
    ccVu0ClearVector( offset );
    ccVu0ClearVector( velocity );
    scale[2] = 1.0f;
    scale[1] = 1.0f;
    scale[0] = 1.0f;
    scale[3] = 1.0f;
    transparency = 1.0f;
    speed = 0.0f;
    size = 1.0f;
    color = 0;
    if ( gene )
    {
        fadeInD = gene->param ? gene->param->pFadeIn : 512;
        fadeOutD = gene->param ? gene->param->pFadeOut : 256;
    }
    else
    {
        fadeInD = 512;
        fadeOutD = 256;
    }
    lifeTime = 1;
    age = 0;
    cnt = 0;
    rotate[0] = 0;
    rotate[1] = 0;
    rotate[2] = 0;
    rotate[3] = 0;
    ofstD = 0;
    ofstR = 0;
    layer = 0;
    if ( style == 0 )
    {
        ( (ccEff *)pChar )->transparency = (float)color / 2048.0f;
    }
}
#endif

/*
================
ccParticle::Main
================
*/
void ccParticle::Main()
{
    float DISP_FC = 7000.0f;
    float RANGE_T = 2000.0f;
    float NO_DISP_FC = 5000.0f;
    ccEff *tex = 0;
    ccClump *clump = 0;
    ccAnm *anm = 0;
    int i;
    S *s;

    if ( killFlag )
    {
        if ( gene->killFlag == 2 )
        {
            if ( fadeFlag == 3 )
            {
                age = lifeTime;
            }
            else
            {
                fadeFlag = 2;
            }
        }
        else if ( gene->killFlag == 3 )
        {
            age = lifeTime;
            fadeFlag = 3;
        }
    }
    if ( age >= lifeTime && fadeFlag == 3 )
    {
        endFlag = 1;
    }
    if ( endFlag == 1 )
    {
        texID = -1;
        switch ( style )
        {
        case 0:
            delete pChar;
            break;
        case 1:
            delete (ccClump *)pChar;
            break;
        case 2:
            delete (ccAnm *)pChar;
            break;
        }
        pChar = 0;
    }
    else
    {
        s = (S *)ccSys->spadAdrs;
        ccSys->spadAdrs = (unsigned int)( s + 1 );
        switch ( style )
        {
        case 0:
            tex = (ccEff *)pChar;
            break;
        case 1:
            clump = (ccClump *)pChar;
            break;
        case 2:
            anm = (ccAnm *)pChar;
            break;
        }
        if ( gene )
        {
            for ( i = 0; i < 4; i++ )
            {
                if ( gene->ff[i] && gene->ff[i]->Calc( this ) )
                {
                    lifeTime = -1;
                    fadeFlag = 2;
                }
            }
        }
        sceVu0AddVector( pos, pos, velocity );
        pos[3] = 1.0f;
        cameraGetPos( s->camPos, camID );
        if ( tex )
        {
            tex->rotate = DEG2RAD( rotate[3] );
            tex->scaleX = scale[0];
            tex->scaleY = scale[1];
            sceVu0AddVector( s->tt, pos, offset );
            if ( syncFlag && gene )
            {
                sceVu0AddVector( s->tt, s->tt, gene->pos );
            }
            ccTransPosFW2LW( tex->pos, s->tt );
            if ( ccCheckCameraDeg( tex->pos, 0x3000 ) )
            {
                dispSW = 1;
            }
            else
            {
                dispSW = 0;
            }
            if ( distSW )
            {
                sceVu0SubVector( s->camPos, s->camPos, tex->pos );
                s->dist = sqrtf( sceVu0InnerProduct( s->camPos, s->camPos ) );
                if ( s->dist < DISP_FC )
                {
                    s->tRate = ( NO_DISP_FC - s->dist ) / RANGE_T;
                    if ( s->tRate < 0.0f )
                    {
                        s->tRate = 0.0f;
                    }
                    if ( s->tRate > 1.0f )
                    {
                        s->tRate = 1.0f;
                    }
                    if ( dispSW && s->tRate != 0.0f )
                    {
                        dispSW = 1;
                        tex->transparency = s->tRate * ( transparency * ( (float)color / 2048.0f ) );
                        tex->Draw( anmPat );
                    }
                    else
                    {
                        dispSW = 0;
                    }
                }
                else
                {
                    dispSW = 0;
                }
            }
            else if ( dispSW )
            {
                tex->transparency = transparency * ( (float)color / 2048.0f );
                tex->Draw( anmPat );
            }
        }
        if ( clump )
        {
            sceVu0AddVector( s->tt, pos, offset );
            if ( syncFlag && gene )
            {
                sceVu0AddVector( s->tt, s->tt, gene->pos );
            }
            ccTransPosFW2LW( s->tt, s->tt );
            clump->SetMatrix_PosRotZYXScale( s->tt, rot, scale );
            if ( ccCheckCameraDeg( s->tt, 0x3000 ) )
            {
                dispSW = 1;
            }
            else
            {
                dispSW = 0;
            }
            if ( distSW )
            {
                sceVu0SubVector( s->camPos, s->camPos, s->tt );
                s->dist = sqrtf( sceVu0InnerProduct( s->camPos, s->camPos ) );
                if ( s->dist < DISP_FC )
                {
                    s->tRate = ( NO_DISP_FC - s->dist ) / RANGE_T;
                    if ( s->tRate < 0.0f )
                    {
                        s->tRate = 0.0f;
                    }
                    if ( s->tRate > 1.0f )
                    {
                        s->tRate = 1.0f;
                    }
                    if ( dispSW && s->tRate != 0.0f )
                    {
                        dispSW = 1;
                        clump->SetTransparency( s->tRate * ( transparency * ( (float)color / 2048.0f ) ) );
                        clump->Draw();
                    }
                    else
                    {
                        dispSW = 0;
                    }
                }
                else
                {
                    dispSW = 0;
                }
            }
            else if ( dispSW )
            {
                clump->SetTransparency( transparency * ( (float)color / 2048.0f ) );
                clump->Draw();
            }
        }
        if ( anm )
        {
            sceVu0AddVector( s->tt, pos, offset );
            if ( syncFlag && gene )
            {
                sceVu0AddVector( s->tt, s->tt, gene->pos );
            }
            ccTransPosFW2LW( s->tt, s->tt );
            anm->SetMatrix_PosRotZYXScale( s->tt, rot, scale );
            if ( !endFlag )
            {
                endFlag = ( anm->AnimateForward() ? 1 : 0 ) != 0;
            }
            if ( ccCheckCameraDeg( s->tt, 0x3000 ) )
            {
                dispSW = 1;
            }
            else
            {
                dispSW = 0;
            }
            if ( distSW )
            {
                sceVu0SubVector( s->camPos, s->camPos, s->tt );
                s->dist = sqrtf( sceVu0InnerProduct( s->camPos, s->camPos ) );
                if ( s->dist < DISP_FC )
                {
                    s->tRate = ( NO_DISP_FC - s->dist ) / RANGE_T;
                    if ( s->tRate < 0.0f )
                    {
                        s->tRate = 0.0f;
                    }
                    if ( s->tRate > 1.0f )
                    {
                        s->tRate = 1.0f;
                    }
                    if ( dispSW && s->tRate != 0.0f )
                    {
                        dispSW = 1;
                        anm->localtp = s->tRate * ( transparency * ( (float)color / 2048.0f ) );
                        anm->Draw();
                    }
                    else
                    {
                        dispSW = 0;
                    }
                }
                else
                {
                    dispSW = 0;
                }
            }
            else if ( dispSW )
            {
                anm->localtp = transparency * ( (float)color / 2048.0f );
                anm->Draw();
            }
        }
        if ( lifeTime != -1 )
        {
            age++;
            if ( age >= lifeTime )
            {
                lifeTime = -1;
                fadeFlag = 2;
            }
        }
        if ( tex && !endFlag && ( anmType == 2 || anmType == 3 ) )
        {
            anmPat++;
            if ( anmPat >= tex->patNum )
            {
                if ( anmType == 3 )
                {
                    anmPat = 0;
                }
                else
                {
                    endFlag = 1;
                }
            }
        }
        switch ( fadeFlag )
        {
        case 0:
            color += fadeInD;
            if ( color >= 0x800 )
            {
                color = 0x800;
                fadeFlag++;
            }
            break;
        case 1:
        case 3:
            break;
        case 2:
            color -= fadeOutD;
            if ( color <= 0 )
            {
                color = 1;
                fadeFlag++;
            }
            break;
        }
        cnt++;
        ccSys->spadAdrs = (unsigned int)s;
    }
}

/*
================
ccParticle::MainStr
================
*/
void ccParticle::MainStr()
{
    float DISP_FC = 0.0f; // recorded by the debug info; nothing reads it
    float RANGE_T = 0.0f; // recorded by the debug info; nothing reads it
    float NO_DISP_FC = 0.0f; // recorded by the debug info; nothing reads it
    ccEff *tex = 0;
    ccClump *clump = 0;
    ccAnm *anm = 0;
    int i;
    S *s;

    if ( !strEffectStopFlag || !strFlag )
    {
        if ( killFlag )
        {
            if ( gene->killFlag == 2 )
            {
                if ( fadeFlag == 3 )
                {
                    age = lifeTime;
                }
                else
                {
                    fadeFlag = 2;
                }
            }
            else if ( gene->killFlag == 3 )
            {
                age = lifeTime;
                fadeFlag = 3;
            }
        }
        if ( age >= lifeTime && fadeFlag == 3 )
        {
            endFlag = 1;
        }
        if ( endFlag == 1 )
        {
            texID = -1;
            switch ( style )
            {
            case 0:
                delete pChar;
                break;
            case 1:
                delete (ccClump *)pChar;
                break;
            case 2:
                delete (ccAnm *)pChar;
                break;
            }
            pChar = 0;
        }
        else
        {
            s = (S *)ccSys->spadAdrs;
            ccSys->spadAdrs = (unsigned int)( s + 1 );
            switch ( style )
            {
            case 0:
                tex = (ccEff *)pChar;
                break;
            case 1:
                clump = (ccClump *)pChar;
                break;
            case 2:
                anm = (ccAnm *)pChar;
                break;
            }
            if ( gene )
            {
                for ( i = 0; i < 4; i++ )
                {
                    if ( gene->ff[i] && gene->ff[i]->Calc( this ) )
                    {
                        lifeTime = -1;
                        fadeFlag = 2;
                    }
                }
            }
            sceVu0AddVector( pos, pos, velocity );
            pos[3] = 1.0f;
            if ( tex )
            {
                tex->rotate = DEG2RAD( rotate[3] );
                tex->scaleX = scale[0];
                tex->scaleY = scale[1];
                sceVu0AddVector( s->tt, pos, offset );
                if ( syncFlag && gene )
                {
                    sceVu0AddVector( s->tt, s->tt, gene->pos );
                }
                sceVu0CopyVector( tex->pos, s->tt );
                if ( dispSW )
                {
                    tex->transparency = transparency * ( (float)color / 2048.0f );
                    tex->Draw( anmPat );
                }
            }
            if ( clump )
            {
                sceVu0AddVector( s->tt, pos, offset );
                if ( syncFlag && gene )
                {
                    sceVu0AddVector( s->tt, s->tt, gene->pos );
                }
                clump->SetMatrix_PosRotZYXScale( s->tt, rot, scale );
                if ( dispSW )
                {
                    clump->SetTransparency( transparency * ( (float)color / 2048.0f ) );
                    clump->Draw();
                }
            }
            if ( anm )
            {
                sceVu0AddVector( s->tt, pos, offset );
                if ( syncFlag && gene )
                {
                    sceVu0AddVector( s->tt, s->tt, gene->pos );
                }
                anm->SetMatrix_PosRotZYXScale( s->tt, rot, scale );
                if ( !endFlag )
                {
                    endFlag = ( anm->AnimateForward() ? 1 : 0 ) != 0;
                }
                if ( dispSW )
                {
                    anm->localtp = transparency * ( (float)color / 2048.0f );
                    anm->Draw();
                }
            }
            if ( lifeTime != -1 )
            {
                age++;
                if ( age >= lifeTime )
                {
                    lifeTime = -1;
                    fadeFlag = 2;
                }
            }
            if ( tex && !endFlag && ( anmType == 2 || anmType == 3 ) )
            {
                anmPat++;
                if ( anmPat >= tex->patNum )
                {
                    if ( anmType == 3 )
                    {
                        anmPat = 0;
                    }
                    else
                    {
                        endFlag = 1;
                    }
                }
            }
            switch ( fadeFlag )
            {
            case 0:
                color += fadeInD;
                if ( color >= 0x800 )
                {
                    color = 0x800;
                    fadeFlag++;
                }
                break;
            case 1:
            case 3:
                break;
            case 2:
                color -= fadeOutD;
                if ( color <= 0 )
                {
                    color = 1;
                    fadeFlag++;
                }
                break;
            }
            cnt++;
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
}

/*
================
ccParticleCtrl::ccParticleCtrl
================
*/
ccParticleCtrl::ccParticleCtrl( int n )
{
    InitParticleCtrl( n );
}

/*
================
ccParticleCtrl::~ccParticleCtrl
================
*/
ccParticleCtrl::~ccParticleCtrl()
{
    FreeParticleCtrl();
}

/*
================
ccParticleCtrl::InitParticleCtrl
================
*/
void ccParticleCtrl::InitParticleCtrl( int sw )
{
    ccParticle *p2;
    ccStream *ccs;
    int i;

    for ( i = 0; i < 245; i++ )
    {
        ccs = ccStream::GetCCSAdrs( particleCcsAnmTbl[i].ccs );
        particleCcsAdrs[i] = ccs->GetChunkAdrsF( particleCcsAnmTbl[i].anm, 0 );
    }
    gTop = 0;
    gTail = 0;
    strFlag = sw;
    if ( sw )
    {
        pWork = particlesStr;
        pMax = 150;
    }
    else
    {
        pWork = particles;
        pMax = 2000;
    }
    gNum = 0;
    pNum = 0;
    particleSearch = 0;
    for ( i = 0, p2 = pWork; i < pMax; i++, p2++ )
    {
        p2->texID = -1;
    }
}

/*
================
ccParticleCtrl::FreeParticleCtrl
================
*/
void ccParticleCtrl::FreeParticleCtrl()
{
    int i;
    ccParticle *p2;
    ccParticleGenerator *gp;
    ccParticleGenerator *gpNext;

    gp = gTop;
    while ( gp )
    {
        gpNext = gp->next;
        DelGenerator( gp );
        delete gp;
        gp = gpNext;
    }
    p2 = pWork;
    for ( i = 0; i < pMax; i++, p2++ )
    {
        if ( pWork[i].texID != -1 && p2->pChar )
        {
            switch ( p2->style )
            {
            case 0:
                delete p2->pChar;
                break;
            case 1:
                delete (ccClump *)p2->pChar;
                break;
            case 2:
                delete (ccAnm *)p2->pChar;
                break;
            }
            p2->pChar = 0;
        }
    }
}

/*
================
ccParticleCtrl::GenerateParticle
================
*/
ccParticle *ccParticleCtrl::GenerateParticle()
{
    ccParticle *p2;
    int i;

    // retail narrows the toggled value to 16 bits
    particleSearch = (unsigned short)( particleSearch ? 0 : 1 );
    if ( particleSearch )
    {
        p2 = pWork;
        for ( i = 0; i < pMax; i++, p2++ )
        {
            if ( p2->texID == -1 )
            {
                return p2;
            }
        }
    }
    else
    {
        for ( i = pMax - 1, p2 = &pWork[i]; i > -1; i--, p2-- )
        {
            if ( p2->texID == -1 )
            {
                return p2;
            }
        }
    }
    return 0;
}

/*
================
ccParticleCtrl::DelGenerator
================
*/
void ccParticleCtrl::DelGenerator( ccParticleGenerator *p )
{
    ccParticleGenerator *gp;

    gp = gTop;
    if ( gp )
    {
        if ( gp == p )
        {
            gTop = gp->next;
            if ( !gTop )
            {
                gTail = 0;
            }
        }
        else
        {
            while ( gp->next != p )
            {
                gp = gp->next;
            }
            gp->next = gp->next->next;
            if ( !gp->next )
            {
                gTail = gp;
            }
        }
        gNum--;
    }
}

/*
================
ccParticleCtrl::Main
================
*/
#ifdef NON_MATCHING // 001c1230 Main__14ccParticleCtrlFv OPEN: 115 of 137 words, call set: retail calls DelGenerator out of line; ours expands it (-inline auto), and the body is byte-exact only with Main defined above DelGenerator (AGENTS.md, inline context)
void ccParticleCtrl::Main()
{
    int i;
    ccParticle *p2;
    ccParticleGenerator *gp;
    ccParticleGenerator *gpNext;
    ccLayer *alp;

    gp = gTop;
    while ( gp )
    {
        gp->Main();
        gpNext = gp->next;
        if ( gp->endFlag )
        {
            DelGenerator( gp );
            delete gp;
        }
        gp = gpNext;
    }
    alp = ccLayer::active;
    p2 = pWork;
    for ( i = 0; i < pMax; i++, p2++ )
    {
        if ( p2->texID != -1 )
        {
            if ( p2->layer )
            {
                ccLayer::active = p2->layer;
            }
            else
            {
                ccLayer::active = worldman->effLayer;
            }
            if ( p2->strFlag )
            {
                p2->MainStr();
            }
            else
            {
                p2->Main();
            }
            if ( p2->texID == -1 )
            {
                if ( p2->gene )
                {
                    p2->gene->pCnt--;
                }
                pNum--;
            }
        }
    }
    ccLayer::active = alp;
}
#endif

// invented: one generator of a condition effect: row idx of the generator
// table, texture tx (-1 keeps the row's), raised h over the character it
// follows (retail repeats the sequence for every generator, gp the
// constructor's own local)
#define CE_ADD_GENE( n, idx, tx, h )                                        \
    gp = new ccParticleGenerator( &particleGeneratorTbl[idx], 0, 0, 0, 0 ); \
    if ( ( tx ) != -1 )                                                     \
    {                                                                       \
        gp->pTexMod = tx;                                                   \
    }                                                                       \
    ccVu0ClearVector( pos );                                                \
    pos[2] += h;                                                            \
    sceVu0CopyVector( gp->offset, pos );                                    \
    SyncChar( cp, gp );                                                     \
    if ( !ccCheckParticleGenerator( gp ) )                                  \
    {                                                                       \
        gp->killFlag = 1;                                                   \
    }                                                                       \
    ccParticleCtrlAddGenerator( gp );                                       \
    gene[n] = gp

/*
================
ccConditionEffect::ccConditionEffect
================
*/
#ifdef NON_MATCHING // 001c13f0 __ct__17ccConditionEffectFP6ccChari OPEN: 78 of 988 words, register/schedule: tx1 takes s5 and ep/gp2 s1 where retail has them the other way round (68 words); the ten pos clears are sq zero in retail, sqc2 here (an asm `sq $0` clear, a probe R18 does not allow, gives them)
ccConditionEffect::ccConditionEffect( ccChar *cp, int num )
{
    int i;
    int tx1;
    int tx2;
    // the debug info records tx3, tx4 and ffp0-ffp3; nothing reads them
    int tx3 = 0;
    int tx4 = 0;
    int gp1;
    int gp2;
    ccParticleEffectParam *ep;
    ccParticleGenerator *gp;
    float pos[4];
    float head;
    ccParticleForceFieldParam *ffp0 = 0;
    ccParticleForceFieldParam *ffp1 = 0;
    ccParticleForceFieldParam *ffp2 = 0;
    ccParticleForceFieldParam *ffp3 = 0;

    tx1 = -1;
    tx2 = -1;
    now = num;
    for ( i = 0; i < 5; i++ )
    {
        gene[i] = 0;
    }
    eff = 0;
    head = cp->base->height;
    ep = &particleEffectTbl[num];
    switch ( num )
    {
    case 5:
        gp1 = 199;
        tx2 = 145;
        goto typeA;
    case 3:
        tx1 = 17;
        tx2 = 144;
    case 0:
        gp1 = 197;
    typeA:
        CE_ADD_GENE( 0, gp1, tx1, head );
        CE_ADD_GENE( 1, 198, tx2, 0.5f * head );
        break;
    case 1:
        tx1 = 158;
        tx2 = 143;
        CE_ADD_GENE( 0, 198, tx1, 0.5f * head );
        CE_ADD_GENE( 1, 198, tx2, 0.5f * head );
        break;
    case 22:
        gp2 = 202;
        tx1 = 16;
        tx2 = 145;
        goto typeC;
    case 6:
        gp2 = 201;
        tx1 = 36;
        tx2 = 147;
        goto typeC;
    case 4:
        gp2 = 201;
        tx1 = 18;
        tx2 = 145;
        goto typeC;
    case 2:
        gp2 = 201;
        tx1 = 16;
        tx2 = 145;
    typeC:
        CE_ADD_GENE( 0, 200, tx1, head );
        for ( i = 0; i < 3; i++ )
        {
            CE_ADD_GENE( i + 1, gp2, tx1, head );
        }
        CE_ADD_GENE( 4, 198, tx2, 0.5f * head );
        break;
    case 13:
        gp1 = 31;
        gp2 = 204;
        tx1 = 107;
        tx2 = 202;
        goto typeD;
    case 14:
        gp1 = 31;
        gp2 = 204;
        tx1 = 0;
        tx2 = 198;
        goto typeD;
    case 15:
        gp1 = 31;
        gp2 = 204;
        tx1 = 102;
        tx2 = 199;
        goto typeD;
    case 16:
        gp1 = 31;
        gp2 = 204;
        tx1 = 104;
        tx2 = 43;
        goto typeD;
    case 17:
        gp1 = 31;
        gp2 = 204;
        tx1 = 103;
        tx2 = 200;
        goto typeD;
    case 18:
        gp1 = 31;
        gp2 = 204;
        tx1 = 105;
        tx2 = 201;
        goto typeD;
    case 29:
        gp1 = 37;
        gp2 = 203;
        tx1 = 107;
        tx2 = 202;
        goto typeD;
    case 30:
        gp1 = 37;
        gp2 = 203;
        tx1 = 0;
        tx2 = 198;
        goto typeD;
    case 31:
        gp1 = 37;
        gp2 = 203;
        tx1 = 102;
        tx2 = 199;
        goto typeD;
    case 32:
        gp1 = 37;
        gp2 = 203;
        tx1 = 104;
        tx2 = 43;
        goto typeD;
    case 33:
        gp1 = 37;
        gp2 = 203;
        tx1 = 103;
        tx2 = 200;
        goto typeD;
    case 34:
        gp1 = 37;
        gp2 = 203;
        tx1 = 105;
        tx2 = 201;
    typeD:
        CE_ADD_GENE( 0, gp1, tx1, 0.5f * head );
        CE_ADD_GENE( 1, gp2, tx2, 0.5f * head );
        break;
    case 21:
        tx1 = 118;
        goto typeE;
    case 20:
        tx1 = 119;
    typeE:
        CE_ADD_GENE( 4, 205, tx1, head );
        break;
    case -1:
        for ( i = 0; i < 2; i++ )
        {
            gp = new ccParticleGenerator( &particleGeneratorTbl[209], &particleForceFieldTbl[105 + i],
                                          &particleForceFieldTbl[107 + i], 0, 0 );
            ccVu0ClearVector( pos );
            pos[2] += head;
            sceVu0CopyVector( gp->offset, pos );
            SyncChar( cp, gp );
            if ( !ccCheckParticleGenerator( gp ) )
            {
                gp->killFlag = 1;
            }
            ccParticleCtrlAddGenerator( gp );
            gene[i] = gp;
        }
        gp = new ccParticleGenerator( &particleGeneratorTbl[210], 0, 0, 0, 0 );
        ccVu0ClearVector( pos );
        pos[2] += 50.0f + head;
        sceVu0CopyVector( gp->offset, pos );
        SyncChar( cp, gp );
        if ( !ccCheckParticleGenerator( gp ) )
        {
            gp->killFlag = 1;
        }
        ccParticleCtrlAddGenerator( gp );
        gene[2] = gp;
        break;
    default:
        for ( i = 0; i < 4; i++ )
        {
            if ( ep->geneNum[i] != -1 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[ep->geneNum[i]], 0, 0, 0, 0 );
                if ( gp->gSyncFlag )
                {
                    ccVu0ClearVector( pos );
                    pos[2] = ep->offset[i];
                    if ( ep->sync[i] == 2 )
                    {
                        pos[2] += head;
                    }
                    sceVu0CopyVector( gp->offset, pos );
                    SyncChar( cp, gp );
                }
                else
                {
                    sceVu0CopyVector( pos, cp->pos );
                    pos[2] += ep->offset[i];
                    sceVu0CopyVector( gp->pos, pos );
                }
                if ( !ccCheckParticleGenerator( gp ) )
                {
                    gp->killFlag = 1;
                }
                ccParticleCtrlAddGenerator( gp );
                gene[i] = gp;
            }
        }
        break;
    }
    switch ( num )
    {
    case 0:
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
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        eff = effAbilityDown( cp, num );
        if ( eff )
        {
            effSN = ( (ccEffect *)eff )->sn;
        }
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        eff = effAbilityUp( cp, num );
        if ( eff )
        {
            effSN = ( (ccEffect *)eff )->sn;
        }
        break;
    }
}
#endif

/*
================
ccConditionEffect::~ccConditionEffect
================
*/
ccConditionEffect::~ccConditionEffect()
{
    int i;
    ccEffect *ep;

    for ( i = 0; i < 5; i++ )
    {
        if ( gene[i] )
        {
            if ( now == 0 )
            {
                gene[i]->ParticleKill();
            }
            else if ( now == -1 )
            {
                gene[i]->ParticleDelete();
            }
            gene[i] = 0;
        }
    }
    ep = (ccEffect *)eff;
    if ( ep && effSN == ep->sn )
    {
        ep->endFlag = 1;
    }
}

/*
================
setConditionEffect
================
*/
ccConditionEffect *setConditionEffect( ccChar *cp )
{
    ccConditionEffect *ep;

    ep = new ccConditionEffect( cp, cp->GetConditionNum() );
    return ep;
}

/*
================
killConditionEffect
================
*/
void killConditionEffect( ccConditionEffect *ep )
{
    if ( ep )
    {
        ep->now = 0;
        delete ep;
    }
}

/*
================
deleteConditionEffect
================
*/
void deleteConditionEffect( ccConditionEffect *ep )
{
    if ( ep )
    {
        ep->now = -1;
        delete ep;
    }
}

/*
================
startParticleEffect
================
*/
#ifdef NON_MATCHING // 001c2560 startParticleEffect__FP6ccChari OPEN: 102 of 131 words, size/frame: retail recomputes i*2 and the geneNum address and uses s0-s3 (frame 112); ours keeps them in s3-s5 (frame 144); with an asm `sq $0` clear of pos (a probe; R18 allows only VU0 instructions) it matches exactly: awaits an R18 ruling
void startParticleEffect( ccChar *cp, int num )
{
    int i;
    ccParticleGenerator *gp;
    float pos[4];
    float head;
    float half;
    ccParticleEffectParam *ep;

    head = cp->base->height;
    half = 0.5f * head;
    ep = &particleEffectTbl[num];
    for ( i = 0; i < 4; i++ )
    {
        if ( ep->geneNum[i] != -1 )
        {
            gp = new ccParticleGenerator( &particleGeneratorTbl[ep->geneNum[i]], 0, 0, 0, 0 );
            if ( gp->gSyncFlag )
            {
                ccVu0ZeroVector( pos );
                pos[2] = ep->offset[i];
                if ( ep->sync[i] == 2 )
                {
                    pos[2] += head;
                }
                else if ( ep->sync[i] == 3 )
                {
                    pos[2] += half;
                }
                sceVu0CopyVector( gp->offset, pos );
                SyncChar( cp, gp );
            }
            else
            {
                sceVu0CopyVector( pos, cp->pos );
                pos[2] += ep->offset[i];
                sceVu0CopyVector( gp->pos, pos );
            }
            ccParticleCtrlAddGenerator( gp );
        }
    }
}
#endif

/*
================
startParticleEffect2
================
*/
void startParticleEffect2( float (*s)[4], float (*e)[4], int num, int *sw )
{
    int i;
    ccParticleEffectParam *ep;
    ccParticleGenerator *gp;

    ep = &particleEffectTbl[num];
    for ( i = 0; i < 4; i++ )
    {
        if ( ep->geneNum[i] != -1 )
        {
            gp = new ccParticleGenerator( &particleGeneratorTbl[ep->geneNum[i]], 0, 0, 0, 0 );
            gp->syncSW = sw;
            if ( gp->gSyncFlag )
            {
                gp->syncPosType = 0;
                gp->syncPos = (float *)s;
                gp->syncPosType2 = 0;
                gp->syncPos2 = (float *)e;
            }
            else
            {
                sceVu0CopyVector( gp->pos, (float *)s );
                sceVu0CopyVector( gp->pos2, (float *)e );
            }
            if ( !ccCheckParticleGenerator( gp ) )
            {
                gp->killFlag = 1;
            }
            ccParticleCtrlAddGenerator( gp );
        }
    }
}

/*
================
startParticleGenerator
================
*/
void startParticleGenerator( ccParticleGenerator *gp )
{
    ccParticleCtrlAddGenerator( gp );
}

/*
================
ccParticleSetup
================
*/
ccParticle *ccParticleSetup( int t, float *p, int life, int pat, ccParticleGenerator *gp )
{
    ccParticle *pp;

    pp = ccParticleCtrlGenerateParticle();
    if ( pp )
    {
        pp->Setup( gp, t, pat, 1 );
        sceVu0CopyVector( pp->pos, p );
        pp->lifeTime = life;
        ccParticleCtrlParticleCountUp();
        p2Num++;
    }
    return pp;
}

/*
================
ccParticleAdrs
================
*/
void *ccParticleAdrs( int t )
{
    return particleCcsAdrs[t];
}

/*
================
ccParticleCtrlAddGenerator
================
*/
void ccParticleCtrlAddGenerator( ccParticleGenerator *gp )
{
    if ( particleThreadStrFlag )
    {
        particleSystemStr->AddGenerator( gp );
    }
    else
    {
        particleSystem->AddGenerator( gp );
    }
}

/*
================
ccParticleCtrlParticleCountUp
================
*/
void ccParticleCtrlParticleCountUp()
{
    if ( particleThreadStrFlag )
    {
        particleSystemStr->pNum++;
    }
    else
    {
        particleSystem->pNum++;
    }
}

/*
================
ccParticleCtrlGenerateParticle
================
*/
ccParticle *ccParticleCtrlGenerateParticle()
{
    ccParticle *result;

    if ( particleThreadStrFlag )
    {
        result = particleSystemStr->GenerateParticle();
    }
    else
    {
        result = particleSystem->GenerateParticle();
    }
    return result;
}

/*
================
ccCheckParticleGenerator
================
*/
int ccCheckParticleGenerator( ccParticleGenerator *gp )
{
    if ( particleSystem && particleSystem->HasGenerator( gp ) )
    {
        return 1;
    }
    if ( particleSystemStr && particleSystemStr->HasGenerator( gp ) )
    {
        return 1;
    }
    return 0;
}

